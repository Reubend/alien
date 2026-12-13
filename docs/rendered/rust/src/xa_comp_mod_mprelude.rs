// [Alien pure view (rust) | 220 fns, 0 structs | 39 effectful]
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

/// Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set.
pub fn xa_xao_add_mod_exps(mname: Val, syms: Val, acc: Val) -> Val {
    if pairp(syms).is_none() {
        acc
    } else {
        let s = head(syms);
        if symbolp(s) {
            xa_xao_add_mod_exps(mname, tail(syms), xa_avl_put(concat(mname, concat("/", string_downcase(s.to_string()))), true, acc))
        } else {
            xa_xao_add_mod_exps(mname, tail(syms), acc)
        }
    }
}

/// Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported.
pub fn xa_xao_scan_mod_exps(mname: Val, body: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            xa_xao_scan_mod_exps(mname, tail(body), xa_xao_add_mod_exps(mname, tail(f), acc))
        } else {
            xa_xao_scan_mod_exps(mname, tail(body), acc)
        }
    }
}

/// Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit.
pub fn xa_xao_unit_mod_exports(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f))) {
            xa_xao_unit_mod_exports(tail(forms), xa_xao_scan_mod_exps(string_downcase((nth(1, f)).to_string()), tail(tail(f)), acc))
        } else {
            xa_xao_unit_mod_exports(tail(forms), acc)
        }
    }
}

/// Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`).
pub fn xa_xao_collect_priv_rmap(forms: Val, uid: Val, rmap: Val) -> Val {
    if pairp(forms).is_none() {
        rmap
    } else {
        let f = head(forms);
        let fn_ = if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && (xa_list_len(f) >= 4)) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if (!fn_.is_none()) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "def-") || (hn == "defun-local")) {
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                let nm = string_downcase(fn_.to_string());
                if al_truthy(&(nth(2, sig))) {
                    xa_xao_collect_priv_rmap(tail(forms), uid, rmap)
                } else {
                    let mangled = string_to_symbol(concat("__xam_p", concat(uid.to_string(), concat("_", nm))));
                    xa_xao_collect_priv_rmap(tail(forms), uid, xa_avl_put(nm, mangled, rmap))
                }
            } else {
                xa_xao_collect_priv_rmap(tail(forms), uid, rmap)
            }
        } else {
            xa_xao_collect_priv_rmap(tail(forms), uid, rmap)
        }
    }
}

/// CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling.
pub fn xa_xao_arw_list(xs: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if xs.is_none() {
        xa_xao_arw_co(None, kstk)
    } else if pairp(xs) {
        xa_xao_arw_ev(head(xs), rmap, lex, cons(vec![0, None, tail(xs), rmap, lex], kstk))
    } else {
        xa_xao_arw_ev(xs, rmap, lex, kstk)
    }
}

/// Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates.
pub fn xa_xao_arw_qq_vec(xs: Val, depth: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if pairp(xs).is_none() {
        xa_xao_arw_co(xs, kstk)
    } else {
        xa_xao_arw_qq(head(xs), depth, rmap, lex, cons(vec![14, tail(xs), depth, rmap, lex], kstk))
    }
}

/// CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes.
pub fn xa_xao_arw_qq(form: Val, depth: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if pairp(form).is_none() {
        xa_xao_arw_co(form, kstk)
    } else {
        let hd = head(form);
        let tl = tail(form);
        if (symbolp(hd) && (string_downcase(hd.to_string()) == "__xa_vec_lit")) {
            xa_xao_arw_qq_vec(tl, depth, rmap, lex, cons(vec![4, hd], kstk))
        } else if (symbolp(hd) &&
            ((string_downcase(hd.to_string()) == "unquote") ||
                (string_downcase(hd.to_string()) == "unquote-splicing")) &&
            pairp(tl) &&
            tail(tl).is_none()) {
            if (depth == 0) {
                xa_xao_arw_ev(head(tl), rmap, lex, cons(vec![5, hd], kstk))
            } else {
                xa_xao_arw_qq(head(tl), (depth - 1), rmap, lex, cons(vec![5, hd], kstk))
            }
        } else if (symbolp(hd) &&
            (string_downcase(hd.to_string()) == "quasiquote") &&
            pairp(tl) &&
            tail(tl).is_none()) {
            xa_xao_arw_qq(head(tl), (depth + 1), rmap, lex, cons(vec![5, hd], kstk))
        } else {
            xa_xao_arw_qq(hd, depth, rmap, lex, cons(vec![3, tl, depth, rmap, lex], kstk))
        }
    }
}

/// CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing.
pub fn xa_xao_arw_let_step(hd: Val, nd: Val, td: Val, body: Val, blex: Val, is_st: Val, olex: Val, rmap: Val, kstk: Val) -> Val {
    if td.is_none() {
        xa_xao_arw_list(body, rmap, blex, cons(vec![1, vec![hd, reverse(nd)]], kstk))
    } else {
        let b0 = head(td);
        let nlex = (if al_truthy(&(is_st)) { blex } else { olex });
        if (pairp(b0) && pairp(tail(b0)) && tail(tail(b0)).is_none()) {
            xa_xao_arw_ev(nth(1, b0), rmap, nlex, cons(
                vec![2, hd, nd, tail(td), body, head(b0), xa_umac_bind_one_avl(head(b0), blex), is_st, olex, rmap],
                kstk
            ))
        } else if (pairp(b0) && tail(b0).is_none()) {
            xa_xao_arw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_bind_one_avl(head(b0), blex), is_st, olex, rmap, kstk)
        } else if symbolp(b0) {
            xa_xao_arw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_bind_one_avl(b0, blex), is_st, olex, rmap, kstk)
        } else {
            xa_xao_arw_list(body, rmap, blex, cons(vec![1, vec![hd, xa_append_fast(reverse(nd), td)]], kstk))
        }
    }
}

/// CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched.
pub fn xa_xao_arw_case(cls: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if pairp(cls).is_none() {
        xa_xao_arw_co(cls, kstk)
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_xao_arw_list(tail(cl), rmap, lex, cons(vec![6, None, tail(cls), head(cl), rmap, lex], kstk))
        } else {
            xa_xao_arw_co(cls, kstk)
        }
    }
}

/// CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables.
pub fn xa_xao_arw_match_cl(cl: Val, done: Val, rest: Val, isrecv: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
        xa_xao_arw_co(cl, cons(vec![8, done, rest, isrecv, rmap, lex], kstk))
    } else {
        let pat = head(cl);
        let crem = tail(cl);
        if (al_truthy(&(isrecv)) &&
            pairp(pat) &&
            symbolp(head(pat)) &&
            (string_downcase(head(pat).to_string()) == ":after") &&
            pairp(tail(pat))) {
            xa_xao_arw_ev(nth(1, pat), rmap, lex, cons(vec![9, done, rest, head(pat), crem, isrecv, rmap, lex], kstk))
        } else {
            let nlex = xa_umac_clause_pat_lex_avl(pat, lex);
            xa_xao_arw_list(crem, rmap, nlex, cons(vec![7, done, rest, pat, isrecv, rmap, lex], kstk))
        }
    }
}

/// CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies.
pub fn xa_xao_arw_ev(expr: Val, rmap: Val, lex: Val, kstk: Val) -> Val {
    if symbolp(expr) {
        let sn = string_downcase(expr.to_string());
        if (xa_avl_get(sn, lex)).is_none() {
            let hit = xa_avl_get(sn, rmap);
            xa_xao_arw_co((if hit.is_none() { expr } else { tail(hit) }), kstk)
        } else {
            xa_xao_arw_co(expr, kstk)
        }
    } else if pairp(expr).is_none() {
        xa_xao_arw_co(expr, kstk)
    } else if symbolp(head(expr)).is_none() {
        xa_xao_arw_list(expr, rmap, lex, kstk)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        let hn = string_downcase(head(expr).to_string());
        if ((hn == "quote") || (hn == "__xa_vec_lit")) {
            xa_xao_arw_co(expr, kstk)
        } else if ((hn == "quasiquote") && pairp(args) && tail(args).is_none()) {
            xa_xao_arw_qq(head(args), 0, rmap, lex, cons(vec![5, hd], kstk))
        } else if (((hn == "let") || (hn == "par-let") || (hn == "let*")) && pairp(args)) {
            if pairp(head(args)) {
                xa_xao_arw_let_step(hd, None, head(args), tail(args), lex, (hn == "let*"), lex, rmap, kstk)
            } else {
                xa_xao_arw_list(tail(args), rmap, lex, cons(vec![1, vec![hd, head(args)]], kstk))
            }
        } else if (((hn == "bind") || (hn == "mv-let")) && pairp(args) && pairp(tail(args))) {
            let nlex = xa_umac_bind_ps_avl(head(args), lex);
            xa_xao_arw_ev(nth(1, args), rmap, lex, cons(vec![10, hd, head(args), tail(tail(args)), rmap, nlex], kstk))
        } else if ((hn == "lambda") && pairp(args)) {
            let nlex = xa_umac_bind_ps_avl(head(args), lex);
            xa_xao_arw_list(tail(args), rmap, nlex, cons(vec![1, vec![hd, head(args)]], kstk))
        } else if ((hn == "case") && pairp(args)) {
            xa_xao_arw_ev(head(args), rmap, lex, cons(vec![11, hd, tail(args), rmap, lex], kstk))
        } else if ((hn == "match") && pairp(args)) {
            xa_xao_arw_ev(head(args), rmap, lex, cons(vec![12, hd, tail(args), rmap, lex], kstk))
        } else if (hn == "recv-match") {
            if pairp(args) {
                xa_xao_arw_match_cl(head(args), None, tail(args), true, rmap, lex, cons(vec![1, vec![hd]], kstk))
            } else {
                xa_xao_arw_co(expr, kstk)
            }
        } else {
            let hit = (if (xa_avl_get(hn, lex)).is_none() { xa_avl_get(hn, rmap) } else { None });
            let nhd = (if hit.is_none() { hd } else { tail(hit) });
            xa_xao_arw_list(args, rmap, lex, cons(vec![1, vec![nhd]], kstk))
        }
    }
}

/// Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer.
pub fn xa_xao_arw_co(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if td.is_none() {
                xa_xao_arw_co(reverse(nd), rem)
            } else if pairp(td) {
                xa_xao_arw_ev(head(td), nth(3, fr), nth(4, fr), cons(vec![0, nd, tail(td), nth(3, fr), nth(4, fr)], rem))
            } else {
                xa_xao_arw_ev(td, nth(3, fr), nth(4, fr), cons(vec![13, reverse(nd)], rem))
            }
        } else if (k == 1) {
            xa_xao_arw_co(xa_append_fast(nth(1, fr), val), rem)
        } else if (k == 2) {
            xa_xao_arw_let_step(nth(1, fr), cons(vec![nth(5, fr), val], nth(2, fr)), nth(3, fr), nth(4, fr), nth(6, fr), nth(7, fr), nth(8, fr), nth(9, fr), rem)
        } else if (k == 3) {
            xa_xao_arw_qq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![4, val], rem))
        } else if (k == 4) {
            xa_xao_arw_co(cons(nth(1, fr), val), rem)
        } else if (k == 5) {
            xa_xao_arw_co(vec![nth(1, fr), val], rem)
        } else if (k == 6) {
            let nd = cons(cons(nth(3, fr), val), nth(1, fr));
            let td = nth(2, fr);
            if pairp(td).is_none() {
                xa_xao_arw_co(reverse(nd), rem)
            } else {
                let cl = head(td);
                if pairp(cl) {
                    xa_xao_arw_list(tail(cl), nth(4, fr), nth(5, fr), cons(vec![6, nd, tail(td), head(cl), nth(4, fr), nth(5, fr)], rem))
                } else {
                    xa_xao_arw_co(xa_append_fast(reverse(nd), td), rem)
                }
            }
        } else if (k == 7) {
            let nd = cons(cons(nth(3, fr), val), nth(1, fr));
            let td = nth(2, fr);
            if pairp(td).is_none() {
                xa_xao_arw_co(reverse(nd), rem)
            } else {
                xa_xao_arw_match_cl(head(td), nd, tail(td), nth(4, fr), nth(5, fr), nth(6, fr), rem)
            }
        } else if (k == 8) {
            let nd = cons(val, nth(1, fr));
            let td = nth(2, fr);
            if pairp(td).is_none() {
                xa_xao_arw_co(reverse(nd), rem)
            } else {
                xa_xao_arw_match_cl(head(td), nd, tail(td), nth(3, fr), nth(4, fr), nth(5, fr), rem)
            }
        } else if (k == 9) {
            xa_xao_arw_list(nth(4, fr), nth(6, fr), nth(7, fr), cons(
                vec![7, nth(1, fr), nth(2, fr), vec![nth(3, fr), val], nth(5, fr), nth(6, fr), nth(7, fr)],
                rem
            ))
        } else if (k == 10) {
            xa_xao_arw_list(nth(3, fr), nth(4, fr), nth(5, fr), cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem))
        } else if (k == 11) {
            xa_xao_arw_case(nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![1, vec![nth(1, fr), val]], rem))
        } else if (k == 12) {
            let cls = nth(2, fr);
            if pairp(cls) {
                xa_xao_arw_match_cl(head(cls), None, tail(cls), None, nth(3, fr), nth(4, fr), cons(vec![1, vec![nth(1, fr), val]], rem))
            } else {
                xa_xao_arw_co(vec![nth(1, fr), val], rem)
            }
        } else if (k == 14) {
            xa_xao_arw_qq_vec(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![4, val], rem))
        } else {
            xa_xao_arw_co(xa_xao_append_dotted(nth(1, fr), val), rem)
        }
    }
}

/// Prepend a proper list prefix onto an arbitrary (possibly dotted) tail.
pub fn xa_xao_append_dotted(xs: Val, tl: Val) -> Val {
    xa_xao_rev_dotted(reverse(xs), tl)
}

/// Tail-recursive helper reversing a prefix onto a possibly improper tail.
pub fn xa_xao_rev_dotted(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_xao_rev_dotted(tail(rxs), cons(head(rxs), acc))
    }
}

/// Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope.
pub fn xa_xao_arw_exprs(exprs: Val, rmap: Val, lex: Val, acc: Val) -> Val {
    if exprs.is_none() {
        reverse(acc)
    } else {
        xa_xao_arw_exprs(tail(exprs), rmap, lex, cons(xa_xao_arw_ev(head(exprs), rmap, lex, None), acc))
    }
}

/// Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails.
pub fn xa_xao_arw_params_loop(ps: Val, rmap: Val, lex: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        if ps.is_none() {
            reverse(acc)
        } else {
            xa_xao_append_dotted(reverse(acc), ps)
        }
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) {
            let np = vec![head(p), nth(1, p), xa_xao_arw_ev(nth(2, p), rmap, lex, None)];
            xa_xao_arw_params_loop(tail(ps), rmap, lex, cons(np, acc))
        } else {
            xa_xao_arw_params_loop(tail(ps), rmap, lex, cons(p, acc))
        }
    }
}

/// Alpha-rename a return-type refinement predicate (with `result` shadowed).
pub fn xa_xao_arw_ret(rt: Val, rmap: Val, lex: Val) -> Val {
    if al_truthy(&(xa_umac_ret_ref_p(rt))) {
        vec![head(rt), xa_xao_arw_ev(nth(1, rt), rmap, xa_avl_put("result", true, lex), None)]
    } else {
        rt
    }
}

/// Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body.
pub fn xa_xao_arw_def_form(f: Val, rmap: Val) -> Val {
    if rmap.is_none() {
        f
    } else {
        let hdr = nth(1, f);
        let fn_ = xa_def_hdr_name(hdr);
        let nm = string_downcase(fn_.to_string());
        let hit = xa_avl_get(nm, rmap);
        let out_hd = (if hit.is_none() { head(f) } else { sym("def") });
        let out_hdr = (if hit.is_none() { hdr } else { (if pairp(hdr) { cons(tail(hit), tail(hdr)) } else { tail(hit) }) });
        let ps = nth(2, f);
        let lex = xa_umac_bind_ps_avl(ps, None);
        let nps = xa_xao_arw_params_loop(ps, rmap, lex, None);
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        let nret = (if al_truthy(&(head(sig))) { xa_xao_arw_ret(nth(1, sig), rmap, lex) } else { None });
        let nbody = xa_xao_arw_exprs(nth(4, sig), rmap, lex, None);
        let withcap = (if al_truthy(&(nth(2, sig))) { cons(nth(3, sig), nbody) } else { nbody });
        let nrest = (if al_truthy(&(head(sig))) { cons(sym("->"), cons(nret, withcap)) } else { withcap });
        cons(out_hd, cons(out_hdr, cons(nps, nrest)))
    }
}

/// Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies.
pub fn xa_xao_arw_mac_form(mf: Val, rmap: Val) -> Val {
    if rmap.is_none() {
        mf
    } else {
        let ps = nth(2, mf);
        let lex = xa_umac_bind_ps_avl(ps, None);
        let nbody = xa_xao_arw_exprs(tail(tail(tail(mf))), rmap, lex, None);
        cons(sym("defmacro"), cons(nth(1, mf), cons(ps, nbody)))
    }
}

/// Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`).
pub fn xa_xao_mac_exported_p(mf: Val, mod_exps: Val) -> Val {
    let mnm = string_downcase((nth(1, mf)).to_string());
    let sl = string_find(mnm, "/", 0);
    if (sl < 0) {
        true
    } else {
        (!((xa_avl_get(mnm, mod_exps)).is_none()))
    }
}

/// Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units.
pub fn xa_xao_collect_pub_rmap(forms: Val, uid: Val, rmap: Val) -> Val {
    if pairp(forms).is_none() {
        rmap
    } else {
        let f = head(forms);
        let fn_ = if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && (xa_list_len(f) >= 4)) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        if (!fn_.is_none()) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "def") || (hn == "defun")) {
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                let nm = string_downcase(fn_.to_string());
                if al_truthy(&(nth(2, sig))) {
                    xa_xao_collect_pub_rmap(tail(forms), uid, rmap)
                } else {
                    let mangled = string_to_symbol(concat("__xam_p", concat(uid.to_string(), concat("_", nm))));
                    xa_xao_collect_pub_rmap(tail(forms), uid, xa_avl_put(nm, mangled, rmap))
                }
            } else {
                xa_xao_collect_pub_rmap(tail(forms), uid, rmap)
            }
        } else {
            xa_xao_collect_pub_rmap(tail(forms), uid, rmap)
        }
    }
}

/// Copy entries for `ks` from one AVL map into another.
pub fn xa_xao_merge_avl_keys(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        let k = head(ks);
        let hit = xa_avl_get(k, src);
        xa_xao_merge_avl_keys(tail(ks), src, (if hit.is_none() { dst } else { xa_avl_put(k, tail(hit), dst) }))
    }
}

/// Overlay a unit's private mangling map on top of the shared public mangling map.
pub fn xa_xao_merge_avl(over: Val, base: Val) -> Val {
    if over.is_none() {
        base
    } else {
        xa_xao_merge_avl_keys(xa_avl_keys_stk(vec![over], None), over, base)
    }
}

/// Partition a unit's forms into module-private macros, exported macros, and non-macro forms.
pub fn xa_xao_split_unit_macs(forms: Val, mod_exps: Val, priv_macs: Val, exp_macs: Val, other_forms: Val) -> Val {
    if forms.is_none() {
        vec![reverse(priv_macs), reverse(exp_macs), reverse(other_forms)]
    } else {
        let f = head(forms);
        if (al_truthy(&(xa_umac_form_is_defmacro_p(f))) &&
            al_truthy(&(xa_proper_list_p(f))) &&
            (xa_list_len(f) >= 4) &&
            symbolp(nth(1, f))) {
            if al_truthy(&(xa_xao_mac_exported_p(f, mod_exps))) {
                xa_xao_split_unit_macs(tail(forms), mod_exps, priv_macs, cons(f, exp_macs), other_forms)
            } else {
                xa_xao_split_unit_macs(tail(forms), mod_exps, cons(f, priv_macs), exp_macs, other_forms)
            }
        } else {
            xa_xao_split_unit_macs(tail(forms), mod_exps, priv_macs, exp_macs, cons(f, other_forms))
        }
    }
}

/// Filter a form list down to `defmacro` forms whose names appear in `mset`.
pub fn xa_xao_pick_mset_macs(forms: Val, mset: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (al_truthy(&(xa_umac_form_is_defmacro_p(f))) &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            (!((xa_avl_get(string_downcase((nth(1, f)).to_string()), mset)).is_none()))) {
            xa_xao_pick_mset_macs(tail(forms), mset, cons(f, acc))
        } else {
            xa_xao_pick_mset_macs(tail(forms), mset, acc)
        }
    }
}

/// Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active.
// !caps: !jit
pub fn xa_xao_run_base_waves(forms: Val, base_mset: Val, start_id: Val, pass_num: Val, allow_pre: Val, left: Val) -> Val {
    let act_macs = xa_xao_pick_mset_macs(forms, base_mset, None);
    if act_macs.is_none() {
        cons(true, forms)
    } else if (pass_num >= 16) {
        cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    } else {
        let col = xa_umac_collect_macros(act_macs, None, None);
        let all_mset = head(col);
        let macs = tail(col);
        let hm = xa_umac_index_helpers_in(forms, None, None, allow_pre);
        let sp = xa_umac_split_ready(macs, all_mset, head(hm), tail(hm), None, None, cons(None, None), None);
        let ready = nth(0, sp);
        let helpers = nth(2, sp);
        if ready.is_none() {
            cons(
                None,
                "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
            )
        } else {
            let _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre);
            let _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre);
            let pm_info = xa_mod_find_privmeta(forms, None, None, None, None);
            let privmap = nth(1, pm_info);
            let hasauth = nth(2, pm_info);
            let authcounts = (if al_truthy(&(hasauth)) { nth(3, pm_info) } else { None });
            let pre_mset = (if al_truthy(&(allow_pre)) { xa_xao_before_sep_macs(forms, None) } else { None });
            let cr_macs = xa_umac_compile_ready(
                ready,
                0,
                None,
                None,
                None,
                None,
                privmap,
                hasauth,
                authcounts,
                pre_mset,
                None,
                xa_umac_mres_table(forms, ready, pre_mset)
            );
            let mac_fns = head(cr_macs);
            let forms2 = (if al_truthy(&(hasauth)) { xa_mod_update_privmeta(forms, tail(cr_macs), None) } else { forms });
            let walker = xa_std_parse_lisp(xa_umac_walker_src());
            let bundle = xa_append_fast(helpers, xa_append_fast(mac_fns, walker));
            let rset = xa_umac_ready_set(ready, None);
            let part = xa_umac_partition(forms2, rset, 0, None, None);
            let smgs = xa_umac_mg_uniq_loop(vec![forms], None, None);
            let bres = xa_umac_exec_batches(bundle, tail(part), start_id, 0, None, true, 512, left, rset, smgs);
            if head(bres).is_none() {
                bres
            } else {
                let bo = tail(bres);
                let nforms = xa_umac_splice_skel(head(part), nth(0, bo), None);
                let nid = nth(1, bo);
                xa_xao_run_base_waves(nforms, base_mset, nid, (pass_num + 1), allow_pre, nth(3, bo))
            }
        }
    }
}

/// Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound.
// !caps: !jit
pub fn xa_xao_expand_priv_mod_macs_with(um: Val, mod_exps: Val, sib_forms: Val) -> Val {
    let sp = xa_xao_split_unit_macs(um, mod_exps, None, None, None);
    let pmacs = nth(0, sp);
    let emacs = nth(1, sp);
    let others = nth(2, sp);
    if pmacs.is_none() {
        um
    } else {
        let pmset = head(xa_umac_collect_macros(pmacs, None, None));
        if (al_or(xa_umac_mentions_any(emacs, pmset), || xa_umac_mentions_any(others, pmset))).is_none() {
            um
        } else {
            let start_id = (xa_umac_max_mg_loop(vec![sib_forms, um], 0) + 1);
            let pre = (if sib_forms.is_none() { pmacs } else { xa_append_fast(sib_forms, pmacs) });
            let comb = xa_append_fast(pre, cons(vec![sym("__xa_xao_unit_sep__")], xa_append_fast(others, emacs)));
            let res = xa_xao_run_base_waves(comb, pmset, start_id, 0, (!sib_forms.is_none()), xa_umac_total_fuel());
            if head(res).is_none() {
                panic!("{}", concat("Macro expansion error: ", tail(res)));
            } else {
                let new_after = xa_xao_after_sep(tail(res));
                xa_append_fast(pmacs, new_after)
            }
        }
    }
}

/// Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units.
// !caps: !jit
pub fn xa_xao_expand_priv_mod_macs(um: Val, mod_exps: Val) -> Val {
    xa_xao_expand_priv_mod_macs_with(um, mod_exps, None)
}

/// Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction.
pub fn xa_xao_index_unit_helpers(forms: Val, uid: Val, rmap: Val, hmap: Val, tmap: Val, priv_raw: Val, pub_raw: Val) -> Val {
    if forms.is_none() {
        vec![hmap, tmap, cons(priv_raw, pub_raw)]
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (xa_list_len(f) >= 4) &&
                (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                let sig = xa_split_defun_sig(tail(tail(tail(f))));
                if al_truthy(&(nth(2, sig))) {
                    xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)
                } else {
                    let orig_nm = string_downcase((xa_def_hdr_name(nth(1, f))).to_string());
                    let is_pub = ((hn == "def") || (hn == "defun"));
                    let is_mod_priv = (is_pub.is_none() && (string_find(orig_nm, "/", 0) >= 0));
                    let nf = xa_xao_arw_def_form(f, rmap);
                    let nfn = xa_def_hdr_name(nth(1, nf));
                    let nm = string_downcase(nfn.to_string());
                    let entry = vec![uid, orig_nm, nth(2, f), nfn];
                    let pr1 = if (al_truthy(&(is_pub)) || al_truthy(&(is_mod_priv))) {
                        priv_raw
                    } else {
                        xa_avl_put(concat(uid.to_string(), concat(":", orig_nm)), entry, priv_raw)
                    };
                    let pu1 = (if al_truthy(&(is_pub)) { xa_avl_put(orig_nm, entry, pub_raw) } else { pub_raw });
                    xa_xao_index_unit_helpers(tail(forms), uid, rmap, xa_avl_put(nm, cons(uid, nf), hmap), tmap, pr1, pu1)
                }
            } else if (((hn == "struct") || (hn == "defstruct")) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sn = nth(0, hinfo);
                let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                let fields = xa_mac_struct_fields_in_with(f, None, tpset);
                let tagf = cons(uid, f);
                let h1 = xa_avl_put(concat("make-", sn), tagf, xa_avl_put(concat(sn, "-p"), tagf, hmap));
                let h2 = xa_umac_add_struct_ops(sn, fields, tagf, h1);
                let t1 = xa_avl_put(sn, tagf, tmap);
                xa_xao_index_unit_helpers(tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw)
            } else if ((hn == "data") &&
                (xa_list_len(f) >= 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tn = nth(0, hinfo);
                let tagf = cons(uid, f);
                let h1 = xa_avl_put(concat(tn, "-p"), tagf, hmap);
                let h2 = xa_umac_add_data_ops(tail(tail(f)), tagf, h1);
                let t1 = xa_avl_put(tn, tagf, tmap);
                xa_xao_index_unit_helpers(tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw)
            } else if ((hn == "type") &&
                (xa_list_len(f) == 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Type error");
                let tn = nth(0, hinfo);
                let tagf = cons(uid, f);
                let t1 = xa_avl_put(tn, tagf, tmap);
                xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, t1, priv_raw, pub_raw)
            } else {
                xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)
            }
        } else {
            xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)
        }
    }
}

/// Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed.
pub fn xa_xao_collect_unit_macs(forms: Val, uid: Val, mod_exps: Val, rmap: Val, mset: Val, macs_acc: Val) -> Val {
    if forms.is_none() {
        cons(mset, macs_acc)
    } else {
        let f = head(forms);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            if (xa_proper_list_p(f).is_none() || (xa_list_len(f) < 4) || (symbolp(nth(1, f))).is_none()) {
                panic!("{}", "Malformed defmacro: expected (defmacro name (params...) body...)");
            } else {
                let mnm = string_downcase((nth(1, f)).to_string());
                let body = tail(tail(tail(f)));
                if al_truthy(&(xa_umac_reserved_p(mnm))) {
                    panic!("{}", concat("Cannot define defmacro with reserved name: ", mnm));
                } else if (!((xa_avl_get(mnm, mset)).is_none())) {
                    panic!("{}", concat("Duplicate defmacro: ", mnm));
                } else if (pairp(tail(body)) && al_truthy(&(xa_umac_cap_spec_p(head(body))))) {
                    panic!("{}", concat("defmacro must be pure; capability annotations are not allowed on ", mnm));
                } else {
                    let _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm);
                    if al_truthy(&(xa_xao_mac_exported_p(f, mod_exps))) {
                        let nf = xa_xao_arw_mac_form(f, rmap);
                        xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, xa_avl_put(mnm, true, mset), cons(cons(uid, nf), macs_acc))
                    } else {
                        xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, mset, macs_acc)
                    }
                }
            }
        } else {
            xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, mset, macs_acc)
        }
    }
}

/// Collect global type headers before the macro pass flattens any unit's modules.
pub fn xa_xao_prescan_types(units: Val, acc: Val) -> Val {
    if units.is_none() {
        acc
    } else {
        xa_xao_prescan_types(tail(units), xa_mod_prescan_types(head(units), acc))
    }
}

/// Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols.
pub fn xa_xao_mod_metas_to_entries(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        xa_xao_mod_metas_to_entries(tail(ms), cons(tail(m), acc))
    }
}

/// Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names.
pub fn xa_xao_merge_unit_mods(ms: Val, seen: Val, acc: Val) -> Val {
    if ms.is_none() {
        cons(seen, acc)
    } else {
        let m = head(ms);
        let mnm = string_downcase(nth(1, m));
        if (!((xa_sb_has_p(mnm, seen)).is_none())) {
            panic!("{}", concat("Module error: duplicate module ", mnm));
        } else {
            xa_xao_merge_unit_mods(tail(ms), xa_avl_put(mnm, true, seen), cons(m, acc))
        }
    }
}

/// Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`.
pub fn xa_xao_prescan_mods(units: Val, seen: Val, acc: Val) -> Val {
    if units.is_none() {
        reverse(acc)
    } else {
        let u = head(units);
        if al_truthy(&(xa_mod_has_forms_p(u))) {
            let uif = xa_mod_unit_iface(u, None);
            let mr = xa_xao_merge_unit_mods(head(uif), seen, acc);
            xa_xao_prescan_mods(tail(units), head(mr), tail(mr))
        } else {
            xa_xao_prescan_mods(tail(units), seen, acc)
        }
    }
}

/// Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`.
pub fn xa_xao_other_mod_metas(forms: Val, all_mods: Val, acc: Val) -> Val {
    if all_mods.is_none() {
        reverse(acc)
    } else {
        let m = head(all_mods);
        let mnm = string_downcase(nth(1, m));
        if al_truthy(&(xa_xao_unit_defines_mod_p(forms, mnm))) {
            xa_xao_other_mod_metas(forms, tail(all_mods), acc)
        } else {
            xa_xao_other_mod_metas(forms, tail(all_mods), cons(m, acc))
        }
    }
}

/// Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`.
pub fn xa_xao_other_mods_for_unit(forms: Val, all_mods: Val, acc: Val) -> Val {
    xa_mod_ifm_mods(xa_xao_other_mod_metas(forms, all_mods, acc), None)
}

/// Check whether `forms` directly declares a top-level `(module <mnm> ...)`.
pub fn xa_xao_unit_defines_mod_p(forms: Val, mnm: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f)) &&
            (string_downcase((nth(1, f)).to_string()) == mnm)) {
            true
        } else {
            xa_xao_unit_defines_mod_p(tail(forms), mnm)
        }
    }
}

/// Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs.
pub fn xa_xao_collect_unit_priv_macs(forms: Val, uid: Val, mod_exps: Val, rmap: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (al_truthy(&(xa_umac_form_is_defmacro_p(f))) &&
            al_truthy(&(xa_proper_list_p(f))) &&
            (xa_list_len(f) >= 4) &&
            symbolp(nth(1, f)) &&
            (xa_xao_mac_exported_p(f, mod_exps)).is_none()) {
            xa_xao_collect_unit_priv_macs(tail(forms), uid, mod_exps, rmap, cons(cons(uid, xa_xao_arw_mac_form(f, rmap)), acc))
        } else {
            xa_xao_collect_unit_priv_macs(tail(forms), uid, mod_exps, rmap, acc)
        }
    }
}

/// Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`.
pub fn xa_xao_filter_other_uid(tforms: Val, self_uid: Val, acc: Val) -> Val {
    if tforms.is_none() {
        reverse(acc)
    } else {
        let it = head(tforms);
        xa_xao_filter_other_uid(tail(tforms), self_uid, (if (head(it) == self_uid) { acc } else { cons(it, acc) }))
    }
}

/// Extract the raw `def` form from each `(xao-pre-alias uid name form)` record.
pub fn xa_xao_strip_alias_defs(aliases: Val, acc: Val) -> Val {
    if aliases.is_none() {
        reverse(acc)
    } else {
        xa_xao_strip_alias_defs(tail(aliases), cons(nth(3, head(aliases)), acc))
    }
}

/// Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order.
pub fn xa_xao_dedup_tagged_helpers(tforms: Val, seen: Val, acc: Val) -> Val {
    if tforms.is_none() {
        cons(seen, reverse(acc))
    } else {
        let it = head(tforms);
        let uid = head(it);
        let hf = tail(it);
        let hhd = (if (pairp(hf) && symbolp(head(hf))) { string_downcase(head(hf).to_string()) } else { "" });
        let kind = if ((hhd == "struct") || (hhd == "defstruct") || (hhd == "data") || (hhd == "type")) {
            "T:"
        } else {
            "V:"
        };
        let hnm0 = if (pairp(hf) && pairp(tail(hf))) {
            {
                let h1 = nth(1, hf);
                string_downcase((if pairp(h1) { head(h1) } else { h1 }).to_string())
            }
        } else {
            ""
        };
        let k = concat(kind, concat(uid.to_string(), concat(":", hnm0)));
        if (!((xa_avl_get(k, seen)).is_none())) {
            xa_xao_dedup_tagged_helpers(tail(tforms), seen, acc)
        } else {
            xa_xao_dedup_tagged_helpers(tail(tforms), xa_avl_put(k, true, seen), cons(it, acc))
        }
    }
}

/// Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`.
pub fn xa_xao_sib_forms_for_unit(uid: Val, pmacs: Val, hmap: Val, tmap: Val, pub_raw: Val) -> Val {
    if pmacs.is_none() {
        None
    } else {
        let mmap = xa_xao_index_mac_map(pmacs, None);
        let todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None);
        let h0 = xa_xao_reach_all(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None);
        let sib_h = xa_xao_filter_other_uid(h0, uid, None);
        if sib_h.is_none() {
            None
        } else {
            let pal = tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, None, None));
            xa_append_fast(xa_xao_strip_tags(sib_h, None), xa_xao_strip_alias_defs(pal, None))
        }
    }
}

/// Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
/// expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
pub fn xa_xao_pass1a_units(units: Val, uid: Val, pub_rmap: Val, uinfo_acc: Val, outer_types: Val, outer_mods: Val) -> Val {
    if units.is_none() {
        cons(pub_rmap, reverse(uinfo_acc))
    } else {
        let u0 = xa_norm_vec_lits(head(units));
        let _chk1 = xa_check_no_internal_syms_only(u0);
        let _chk2 = xa_mod_chk_nested_modimp(u0);
        let _chk3 = xa_umac_chk_no_xam_pre_only(u0);
        let hasm = xa_mod_has_forms_p(u0);
        let mod_exps = (if al_truthy(&(hasm)) { xa_xao_unit_mod_exports(u0, None) } else { None });
        let seed_mods = if (al_truthy(&(hasm)) && (!outer_mods.is_none())) {
            xa_xao_other_mods_for_unit(u0, outer_mods, None)
        } else {
            None
        };
        let um0 = if al_truthy(&(hasm)) {
            xa_mod_enforce_privs(xa_expand_modules_with_mods_opt(u0, outer_types, seed_mods, None))
        } else {
            u0
        };
        let priv_rmap = xa_xao_collect_priv_rmap(um0, uid, None);
        let pub_rmap1 = xa_xao_collect_pub_rmap(um0, uid, pub_rmap);
        xa_xao_pass1a_units(tail(units), (uid + 1), pub_rmap1, cons(vec![uid, mod_exps, um0, priv_rmap, hasm], uinfo_acc), outer_types, outer_mods)
    }
}

/// Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers.
pub fn xa_xao_index_pass1a(uinfos: Val, pub_rmap: Val, hmap: Val, tmap: Val, pub_raw: Val) -> Val {
    if uinfos.is_none() {
        vec![hmap, tmap, pub_raw]
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let um0 = nth(2, ui);
        let rmap = xa_xao_merge_avl(nth(3, ui), pub_rmap);
        let hr = xa_xao_index_unit_helpers(um0, uid, rmap, hmap, tmap, None, pub_raw);
        xa_xao_index_pass1a(tail(uinfos), pub_rmap, nth(0, hr), nth(1, hr), tail(nth(2, hr)))
    }
}

/// Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private).
pub fn xa_xao_mark_uids(tforms: Val, self_uid: Val, acc: Val) -> Val {
    if tforms.is_none() {
        acc
    } else {
        let u = head(head(tforms));
        xa_xao_mark_uids(tail(tforms), self_uid, (if (u == self_uid) { acc } else { xa_avl_put(u.to_string(), true, acc) }))
    }
}

/// Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro.
pub fn xa_xao_pass1b_needed_uids(uinfos: Val, pub_rmap0: Val, hmap: Val, tmap: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        acc
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let um0 = nth(2, ui);
        let rmap = xa_xao_merge_avl(nth(3, ui), pub_rmap0);
        let sp = xa_xao_split_unit_macs(um0, mod_exps, None, None, None);
        let emacs_raw = nth(1, sp);
        let acc1 = (if emacs_raw.is_none() { acc } else { xa_avl_put(uid.to_string(), true, acc) });
        let pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, None);
        let emacs = xa_xao_arw_mac_list(emacs_raw, uid, rmap, None);
        let allm = xa_append_fast(pmacs, emacs);
        if allm.is_none() {
            xa_xao_pass1b_needed_uids(tail(uinfos), pub_rmap0, hmap, tmap, acc1)
        } else {
            let mmap = xa_xao_index_mac_map(allm, None);
            let todo = xa_xao_seed_mac_syms(allm, hmap, tmap, None);
            let h0 = xa_xao_reach_all(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None);
            xa_xao_pass1b_needed_uids(tail(uinfos), pub_rmap0, hmap, tmap, xa_xao_mark_uids(h0, uid, acc1))
        }
    }
}

/// Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`.
pub fn xa_xao_arw_mac_list(ms: Val, uid: Val, rmap: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_xao_arw_mac_list(tail(ms), uid, rmap, cons(cons(uid, xa_xao_arw_mac_form(head(ms), rmap)), acc))
    }
}

/// True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`).
pub fn xa_xao_has_pending_sib_p(tforms: Val, self_uid: Val, pending: Val) -> Val {
    if tforms.is_none() {
        None
    } else if ((!(head(head(tforms)) == self_uid)) &&
        (!((xa_avl_get(head(head(tforms)).to_string(), pending)).is_none()))) {
        true
    } else {
        xa_xao_has_pending_sib_p(tail(tforms), self_uid, pending)
    }
}

/// Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion.
pub fn xa_xao_pass1b_pending_init(uinfos: Val, need_uids: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        acc
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let um0 = nth(2, ui);
        let hasm = nth(4, ui);
        let has_pm = if al_truthy(&(hasm)) {
            (
                (!((xa_avl_get(uid.to_string(), need_uids)).is_none())) &&
                (!((nth(0, xa_xao_split_unit_macs(um0, mod_exps, None, None, None))).is_none()))
            )
        } else {
            None
        };
        xa_xao_pass1b_pending_init(tail(uinfos), need_uids, (if al_truthy(&(has_pm)) { xa_avl_put(uid.to_string(), true, acc) } else { acc }))
    }
}

/// One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
/// Returns `(list uinfos2 new-pending changed-p)`.
// !caps: !jit
pub fn xa_xao_pass1b_wave(uinfos: Val, pub_rmap0: Val, hmap: Val, tmap: Val, pub_raw: Val, pending: Val, force_2: Val, pend_acc: Val, chg: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        vec![reverse(acc), pend_acc, chg]
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let um0 = nth(2, ui);
        let priv_rmap0 = nth(3, ui);
        let hasm = nth(4, ui);
        if (xa_avl_get(uid.to_string(), pending)).is_none() {
            xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, pend_acc, chg, cons(ui, acc))
        } else {
            let rmap = xa_xao_merge_avl(priv_rmap0, pub_rmap0);
            let pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, None);
            let mmap = xa_xao_index_mac_map(pmacs, None);
            let todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None);
            let h0 = head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, rmap));
            let blocked = (if force_2.is_none() { xa_xao_has_pending_sib_p(h0, uid, pending) } else { None });
            if al_truthy(&(blocked)) {
                xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, xa_avl_put(uid.to_string(), true, pend_acc), chg, cons(ui, acc))
            } else {
                let sib_h = xa_xao_filter_other_uid(h0, uid, None);
                let sib_forms = if sib_h.is_none() {
                    None
                } else {
                    {
                        let pal = tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, None, None));
                        xa_append_fast(xa_xao_strip_tags(sib_h, None), xa_xao_strip_alias_defs(pal, None))
                    }
                };
                let um = xa_xao_expand_priv_mod_macs_with(um0, mod_exps, sib_forms);
                let priv_rmap1 = (if al_eq(um, um0) { priv_rmap0 } else { xa_xao_collect_priv_rmap(um, uid, None) });
                xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, pend_acc, true, cons(vec![uid, mod_exps, um, priv_rmap1, hasm], acc))
            }
        }
    }
}

/// Rebuild the shared public mangling map across all units after Pass 1b waves finish.
pub fn xa_xao_pass1b_finish(uinfos: Val, pub_rmap: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        cons(pub_rmap, reverse(acc))
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let um = nth(2, ui);
        xa_xao_pass1b_finish(tail(uinfos), xa_xao_collect_pub_rmap(um, uid, pub_rmap), cons(vec![uid, nth(1, ui), um, nth(3, ui)], acc))
    }
}

/// Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
/// can call a sibling helper whose own body relies on that sibling's private macro.
// !caps: !jit
pub fn xa_xao_pass1b_fixpt(uinfos: Val, pub_rmap0: Val, hmap: Val, tmap: Val, pub_raw: Val, pending: Val, round: Val) -> Val {
    if (pending.is_none() || (round >= 16)) {
        uinfos
    } else {
        let w = xa_xao_pass1b_wave(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, None, None, None, None);
        let uinfos1 = nth(0, w);
        let pend1 = nth(1, w);
        let chg = nth(2, w);
        if pend1.is_none() {
            uinfos1
        } else if chg.is_none() {
            nth(0, xa_xao_pass1b_wave(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, true, None, None, None))
        } else {
            let pub1 = head(xa_xao_pass1b_finish(uinfos1, None, None));
            let idx1 = xa_xao_index_pass1a(uinfos1, pub1, None, None, None);
            xa_xao_pass1b_fixpt(uinfos1, pub1, nth(0, idx1), nth(1, idx1), nth(2, idx1), pend1, (round + 1))
        }
    }
}

/// Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
/// (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
// !caps: !jit
pub fn xa_xao_pass1_units(units: Val, uid: Val, pub_rmap: Val, uinfo_acc: Val, outer_types: Val, outer_mods: Val) -> Val {
    let p1a = xa_xao_pass1a_units(units, uid, pub_rmap, None, outer_types, outer_mods);
    let pub0 = head(p1a);
    let uinfos0 = tail(p1a);
    let idx = xa_xao_index_pass1a(uinfos0, pub0, None, None, None);
    let need_uids = xa_xao_pass1b_needed_uids(uinfos0, pub0, nth(0, idx), nth(1, idx), None);
    let pending0 = xa_xao_pass1b_pending_init(uinfos0, need_uids, None);
    let uinfos1 = xa_xao_pass1b_fixpt(uinfos0, pub0, nth(0, idx), nth(1, idx), nth(2, idx), pending0, 0);
    let fin = xa_xao_pass1b_finish(uinfos1, pub_rmap, None);
    cons(head(fin), xa_append_fast(reverse(uinfo_acc), tail(fin)))
}

/// Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
/// exported macros (`emmap`) a private macro's helpers call while being defined.
pub fn xa_xao_collect_priv_ext_helpers(uinfos: Val, rmaps: Val, hmap: Val, tmap: Val, emmap: Val, seen: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        acc
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let um = nth(2, ui);
        let rhit = xa_avl_get(uid.to_string(), rmaps);
        let rmap = (if rhit.is_none() { None } else { tail(rhit) });
        let pmacs = xa_xao_collect_unit_priv_macs(um, uid, mod_exps, rmap, None);
        if pmacs.is_none() {
            xa_xao_collect_priv_ext_helpers(tail(uinfos), rmaps, hmap, tmap, emmap, seen, acc)
        } else {
            let mmap = xa_xao_merge_avl(xa_xao_index_mac_map(pmacs, None), emmap);
            let todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None);
            let h0 = head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, rmap));
            let sib_h = xa_xao_filter_other_uid(h0, uid, None);
            let dd = xa_xao_dedup_tagged_helpers(sib_h, seen, None);
            xa_xao_collect_priv_ext_helpers(tail(uinfos), rmaps, hmap, tmap, emmap, head(dd), xa_append_fast(acc, tail(dd)))
        }
    }
}

/// Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
/// local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
pub fn xa_xao_priv_mac_ext_refs(u0: Val, types_avl: Val) -> Val {
    let um0 = xa_expand_modules_with_mods_opt(u0, types_avl, None, true);
    let mod_exps = xa_xao_unit_mod_exports(u0, None);
    let hr = xa_xao_index_unit_helpers(um0, 0, None, None, None, None, None);
    let hmap = nth(0, hr);
    let tmap = nth(1, hr);
    let pmacs = xa_xao_collect_unit_priv_macs(um0, 0, mod_exps, None, None);
    if pmacs.is_none() {
        cons(None, None)
    } else {
        let mmap = xa_xao_index_mac_map(pmacs, None);
        let todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None);
        let rr = xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, None);
        let helpers = head(rr);
        let ext0 = xa_xao_collect_mac_type_ext_refs(pmacs, hmap, tmap, tail(rr));
        let ext_refs = xa_xao_collect_helpers_ext_refs(helpers, hmap, tmap, mmap, ext0);
        let need_full = if (!((xa_xao_macgen_set(pmacs, None)).is_none())) {
            true
        } else {
            (if (!ext_refs.is_none()) { xa_xao_unit_has_unqual_import_stk(vec![u0]) } else { None })
        };
        cons(ext_refs, need_full)
    }
}

/// Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias).
pub fn xa_xao_unit_has_unqual_import_stk(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_xao_unit_has_unqual_import_stk(tail(stk))
    } else {
        let f = head(head(stk));
        let rest = tail(head(stk));
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "import")) {
            if al_truthy(&(xa_xao_imp_has_as_p(tail(tail(f))))) {
                xa_xao_unit_has_unqual_import_stk(cons(rest, tail(stk)))
            } else {
                true
            }
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f))) {
            xa_xao_unit_has_unqual_import_stk(cons(tail(tail(f)), cons(rest, tail(stk))))
        } else {
            xa_xao_unit_has_unqual_import_stk(cons(rest, tail(stk)))
        }
    }
}

/// True when an `(import M ...)` option list carries `:as`.
pub fn xa_xao_imp_has_as_p(opts: Val) -> Val {
    if pairp(opts).is_none() {
        None
    } else if (symbolp(head(opts)) && (string_downcase(head(opts).to_string()) == ":as")) {
        true
    } else {
        xa_xao_imp_has_as_p(tail(opts))
    }
}

/// Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros.
pub fn xa_xao_pass2_units(uinfos: Val, pub_rmap: Val, mset: Val, macs_acc: Val, hmap: Val, tmap: Val, raw_pair: Val, rmaps_acc: Val) -> Val {
    if uinfos.is_none() {
        vec![reverse(macs_acc), hmap, tmap, raw_pair, rmaps_acc]
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let um = nth(2, ui);
        let priv_rmap = nth(3, ui);
        let rmap = xa_xao_merge_avl(priv_rmap, pub_rmap);
        let hr = xa_xao_index_unit_helpers(um, uid, rmap, hmap, tmap, head(raw_pair), tail(raw_pair));
        let mr = xa_xao_collect_unit_macs(um, uid, mod_exps, rmap, mset, macs_acc);
        xa_xao_pass2_units(tail(uinfos), pub_rmap, head(mr), tail(mr), nth(0, hr), nth(1, hr), nth(2, hr), xa_avl_put(uid.to_string(), rmap, rmaps_acc))
    }
}

/// Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map.
pub fn xa_xao_index_mac_map(tmacs: Val, acc: Val) -> Val {
    if tmacs.is_none() {
        acc
    } else {
        let mf = tail(head(tmacs));
        let mnm = string_downcase((nth(1, mf)).to_string());
        xa_xao_index_mac_map(tail(tmacs), xa_avl_put(mnm, mf, acc))
    }
}

/// Linear membership test checking whether `target` occurs in a list of lowercase symbol strings.
pub fn xa_xao_sym_in_list_p(target: String, xs: XaCompStrList) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == target) {
        true
    } else {
        xa_xao_sym_in_list_p(target, tail(xs))
    }
}

/// Filter symbols down to ADT constructors registered in the unit-tagged helper map.
pub fn xa_xao_filter_tagged_data_syms(syms: Val, hmap: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        let nm = head(syms);
        let hit = xa_avl_get(nm, hmap);
        if ((!hit.is_none()) &&
            pairp(tail(hit)) &&
            pairp(tail(tail(hit))) &&
            symbolp(head(tail(tail(hit)))) &&
            (string_downcase(head(tail(tail(hit))).to_string()) == "data")) {
            xa_xao_filter_tagged_data_syms(tail(syms), hmap, cons(cons(None, nm), acc))
        } else {
            xa_xao_filter_tagged_data_syms(tail(syms), hmap, acc)
        }
    }
}

/// Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`).
pub fn xa_xao_seed_mac_syms(tmacs: Val, hmap: Val, tmap: Val, acc: Val) -> Val {
    if tmacs.is_none() {
        acc
    } else {
        let mf = tail(head(tmacs));
        let body = tail(tail(tail(mf)));
        let mlex = xa_umac_bind_ps_avl(nth(2, mf), None);
        let bsyms = xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, None), None);
        let all_s = xa_umac_all_syms_loop(vec![body], None);
        let acc0 = xa_umac_tag_val_syms(bsyms, acc);
        let acc1 = xa_xao_filter_tagged_data_syms(all_s, hmap, acc0);
        let acc1b = xa_umac_filter_type_syms(all_s, tmap, acc1);
        let acc2 = if al_truthy(&(xa_xao_sym_in_list_p("defmacro", all_s))) {
            xa_umac_tag_val_syms(all_s, acc1b)
        } else {
            acc1b
        };
        xa_xao_seed_mac_syms(tail(tmacs), hmap, tmap, acc2)
    }
}

/// Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form.
pub fn xa_xao_tagged_extra_syms(hf: Val, hmap: Val) -> Val {
    let hhd = string_downcase(head(hf).to_string());
    if ((hhd == "struct") || (hhd == "defstruct")) {
        xa_umac_struct_field_type_syms(tail(tail(hf)), None)
    } else if (hhd == "data") {
        xa_umac_data_var_type_syms(tail(tail(hf)), None)
    } else if (hhd == "type") {
        xa_umac_tag_type_syms(xa_umac_all_syms_loop(vec![nth(2, hf)], None), None)
    } else if ((hhd == "def") || (hhd == "defun") || (hhd == "def-") || (hhd == "defun-local")) {
        let sig = xa_split_defun_sig(tail(tail(tail(hf))));
        let hlex = xa_umac_bind_ps_avl(nth(2, hf), None);
        let ts1 = xa_umac_param_type_syms(nth(2, hf), None);
        let ts2 = (if al_truthy(&(head(sig))) { xa_umac_ret_type_syms(nth(1, sig), ts1) } else { ts1 });
        let rstk0 = xa_umac_param_ref_evals(nth(2, hf), hlex, None);
        let rstk = (if al_truthy(&(head(sig))) { xa_umac_ret_ref_evals(nth(1, sig), hlex, rstk0) } else { rstk0 });
        let rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, None), ts2);
        let hbody = nth(4, sig);
        xa_xao_filter_tagged_data_syms(xa_umac_all_syms_loop(vec![hbody], None), hmap, rsyms)
    } else {
        None
    }
}

/// Record an unresolved type reference into `ext` unless it is a builtin type name.
// local
fn xa_xao_ext_put_type(nm: Val, ext: Val) -> Val {
    if al_truthy(&(xa_str_in(
        nm,
        "i64",
        "f64",
        "bool",
        "str",
        "sym",
        "any",
        "vec",
        "list",
        "map",
        "pair",
        "pvec",
        "slice",
        "fn"
    ))) {
        ext
    } else {
        xa_avl_put(nm, true, ext)
    }
}

/// Record an unresolved value reference into `ext` unless it is a non-overridable special form.
// local
fn xa_xao_ext_put_val(nm: Val, ext: Val) -> Val {
    if al_truthy(&(xa_xao_special_form_p(nm))) {
        ext
    } else {
        xa_avl_put(nm, true, ext)
    }
}

/// Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys.
// local
fn xa_xao_tag_mac_syms(syms: Val, mmap: Val, rmap: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        let nm = head(syms);
        let rhit = (if rmap.is_none() { None } else { xa_avl_get(nm, rmap) });
        if rhit.is_none() {
            xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, nm), acc))
        } else if (xa_avl_get(nm, mmap)).is_none() {
            xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, string_downcase(tail(rhit).to_string())), acc))
        } else {
            xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, string_downcase(tail(rhit).to_string())), cons(cons(None, nm), acc)))
        }
    }
}

/// Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
/// surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
pub fn xa_xao_reach_all_ext(todo: Val, hmap: Val, tmap: Val, mmap: Val, vseen: Val, tseen: Val, mseen: Val, facc: Val, ext: Val, rmap: Val) -> Val {
    if todo.is_none() {
        cons(reverse(facc), ext)
    } else {
        let it = head(todo);
        let is_treq = head(it);
        let nm = tail(it);
        let rem = tail(todo);
        if al_truthy(&(is_treq)) {
            let tvis = head(tseen);
            let temit = tail(tseen);
            if (!((xa_avl_get(nm, tvis)).is_none())) {
                xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
            } else {
                let hit = xa_avl_get(nm, tmap);
                if hit.is_none() {
                    xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, cons(xa_avl_put(nm, true, tvis), temit), mseen, facc, xa_xao_ext_put_type(nm, ext), rmap)
                } else {
                    let tagf = tail(hit);
                    let uid = head(tagf);
                    let hf = tail(tagf);
                    let hnm0 = string_downcase((if pairp(nth(1, hf)) { head(nth(1, hf)) } else { nth(1, hf) }).to_string());
                    let tkey = concat(uid.to_string(), concat(":", hnm0));
                    let already = (!((xa_avl_get(tkey, temit)).is_none()));
                    let tseen1 = cons(xa_avl_put(nm, true, tvis), xa_avl_put(tkey, true, temit));
                    let facc1 = (if al_truthy(&(already)) { facc } else { cons(tagf, facc) });
                    let hsyms = (if al_truthy(&(already)) { None } else { xa_xao_tagged_extra_syms(hf, hmap) });
                    xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen, tseen1, mseen, facc1, ext, rmap)
                }
            }
        } else {
            let vvis = head(vseen);
            let vemit = tail(vseen);
            if (!((xa_avl_get(nm, vvis)).is_none())) {
                xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
            } else {
                let mhit = xa_avl_get(nm, mmap);
                if ((!mhit.is_none()) && (xa_avl_get(nm, mseen)).is_none()) {
                    let mf = tail(mhit);
                    let msyms = xa_xao_tag_mac_syms(xa_umac_all_syms_loop(vec![tail(tail(tail(mf)))], None), mmap, rmap, None);
                    let dhit = xa_avl_get(nm, hmap);
                    let is_data = (
                        (!dhit.is_none()) &&
                        (
                            pairp(tail(dhit)) &&
                            (
                                pairp(tail(tail(dhit))) &&
                                (
                                    symbolp(head(tail(tail(dhit)))) &&
                                    (string_downcase(head(tail(tail(dhit))).to_string()) == "data")
                                )
                            )
                        )
                    );
                    let todo1 = xa_rev_prepend(msyms, rem);
                    xa_xao_reach_all_ext((if al_truthy(&(is_data)) { cons(it, todo1) } else { todo1 }), hmap, tmap, mmap, (if al_truthy(&(is_data)) { vseen } else { cons(xa_avl_put(nm, true, vvis), vemit) }), tseen, xa_avl_put(nm, true, mseen), facc, ext, rmap)
                } else {
                    let hit = xa_avl_get(nm, hmap);
                    if hit.is_none() {
                        xa_xao_reach_all_ext(rem, hmap, tmap, mmap, cons(xa_avl_put(nm, true, vvis), vemit), tseen, mseen, facc, xa_xao_ext_put_val(nm, ext), rmap)
                    } else {
                        let tagf = tail(hit);
                        let uid = head(tagf);
                        let hf = tail(tagf);
                        let hhd = string_downcase(head(hf).to_string());
                        let is_type = ((hhd == "struct") || ((hhd == "defstruct") || ((hhd == "data") || (hhd == "type"))));
                        let hnm0 = string_downcase((if pairp(nth(1, hf)) { head(nth(1, hf)) } else { nth(1, hf) }).to_string());
                        let fkey = concat(uid.to_string(), concat(":", hnm0));
                        if al_truthy(&(is_type)) {
                            let tvis = head(tseen);
                            let temit = tail(tseen);
                            let already = (!((xa_avl_get(fkey, temit)).is_none()));
                            let vseen1 = cons(xa_avl_put(nm, true, vvis), vemit);
                            let tseen1 = cons(tvis, xa_avl_put(fkey, true, temit));
                            let facc1 = (if al_truthy(&(already)) { facc } else { cons(tagf, facc) });
                            let hsyms = (if al_truthy(&(already)) { None } else { xa_xao_tagged_extra_syms(hf, hmap) });
                            xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen1, mseen, facc1, ext, rmap)
                        } else {
                            let already = (!((xa_avl_get(fkey, vemit)).is_none()));
                            let vseen1 = cons(xa_avl_put(nm, true, vvis), xa_avl_put(fkey, true, vemit));
                            let facc1 = (if al_truthy(&(already)) { facc } else { cons(tagf, facc) });
                            let is_def = ((hhd == "def") || ((hhd == "defun") || ((hhd == "def-") || (hhd == "defun-local"))));
                            let hbody = if (al_truthy(&(is_def)) && already.is_none()) {
                                nth(4, xa_split_defun_sig(tail(tail(tail(hf)))))
                            } else {
                                None
                            };
                            let hlex = if (al_truthy(&(is_def)) && already.is_none()) {
                                xa_umac_bind_ps_avl(nth(2, hf), None)
                            } else {
                                None
                            };
                            let hsyms0 = if al_truthy(&(already)) {
                                None
                            } else {
                                xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
                            };
                            let hsyms = if al_truthy(&(already)) {
                                None
                            } else {
                                xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0)
                            };
                            xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen, mseen, facc1, ext, rmap)
                        }
                    }
                }
            }
        }
    }
}

/// Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros.
pub fn xa_xao_reach_all(todo: Val, hmap: Val, tmap: Val, mmap: Val, vseen: Val, tseen: Val, mseen: Val, facc: Val) -> Val {
    head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc, None, None))
}

/// Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units.
pub fn xa_xao_macgen_set(tmacs: Val, acc: Val) -> Val {
    if tmacs.is_none() {
        acc
    } else {
        let mf = tail(head(tmacs));
        let mnm = string_downcase((nth(1, mf)).to_string());
        let all_s = xa_umac_all_syms_loop(vec![tail(tail(tail(mf)))], None);
        if al_truthy(&(xa_xao_sym_in_list_p("defmacro", all_s))) {
            xa_xao_macgen_set(tail(tmacs), xa_avl_put(mnm, true, acc))
        } else {
            xa_xao_macgen_set(tail(tmacs), acc)
        }
    }
}

/// Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested.
pub fn xa_xao_pick_top_calls(forms: Val, mgset: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (!((xa_avl_get(string_downcase(head(f).to_string()), mgset)).is_none()))) {
            xa_xao_pick_top_calls(tail(forms), mgset, cons(f, acc))
        } else {
            xa_xao_pick_top_calls(tail(forms), mgset, acc)
        }
    }
}

/// Strip leading unit-id tags from `(uid . form)` pairs.
pub fn xa_xao_strip_tags(tforms: Val, acc: Val) -> Val {
    if tforms.is_none() {
        reverse(acc)
    } else {
        xa_xao_strip_tags(tail(tforms), cons(tail(head(tforms)), acc))
    }
}

/// Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit.
pub fn xa_xao_pick_gen_macs(forms: Val, uid: Val, mod_exps: Val, rmap: Val, mset: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(mset, acc)
    } else {
        let f = head(forms);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            if (xa_proper_list_p(f).is_none() || (xa_list_len(f) < 4) || (symbolp(nth(1, f))).is_none()) {
                panic!("{}", "Malformed defmacro: expected (defmacro name (params...) body...)");
            } else {
                let mnm = string_downcase((nth(1, f)).to_string());
                let body = tail(tail(tail(f)));
                if al_truthy(&(xa_umac_reserved_p(mnm))) {
                    panic!("{}", concat("Cannot define defmacro with reserved name: ", mnm));
                } else if (!((xa_avl_get(mnm, mset)).is_none())) {
                    panic!("{}", concat("Duplicate defmacro: ", mnm));
                } else if (pairp(tail(body)) && al_truthy(&(xa_umac_cap_spec_p(head(body))))) {
                    panic!("{}", concat("defmacro must be pure; capability annotations are not allowed on ", mnm));
                } else {
                    let _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm);
                    if al_truthy(&(xa_xao_mac_exported_p(f, mod_exps))) {
                        let nf = xa_xao_arw_mac_form(f, rmap);
                        xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, xa_avl_put(mnm, true, mset), cons(cons(uid, nf), acc))
                    } else {
                        xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, mset, acc)
                    }
                }
            }
        } else {
            xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, mset, acc)
        }
    }
}

/// Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s.
// !caps: !jit
pub fn xa_xao_harvest_macgen_units(uinfos: Val, mgset: Val, base_forms: Val, base_mset: Val, rmaps: Val, mset: Val, acc: Val) -> Val {
    if uinfos.is_none() {
        acc
    } else {
        let ui = head(uinfos);
        let uid = nth(0, ui);
        let mod_exps = nth(1, ui);
        let uforms = nth(2, ui);
        let calls = xa_xao_pick_top_calls(uforms, mgset, None);
        if calls.is_none() {
            xa_xao_harvest_macgen_units(tail(uinfos), mgset, base_forms, base_mset, rmaps, mset, acc)
        } else {
            let start_id = (xa_umac_max_mg_loop(vec![base_forms, calls], 0) + 1);
            let combined = xa_append_fast(base_forms, cons(vec![sym("__xa_xao_unit_sep__")], calls));
            let res = xa_xao_run_base_waves(combined, base_mset, start_id, 0, true, xa_umac_total_fuel());
            if head(res).is_none() {
                panic!("{}", concat("Macro expansion error: ", tail(res)));
            } else {
                let out = xa_xao_after_sep(tail(res));
                let rhit = xa_avl_get(uid.to_string(), rmaps);
                let urmap = (if rhit.is_none() { None } else { tail(rhit) });
                let pk = xa_xao_pick_gen_macs(out, uid, mod_exps, urmap, mset, acc);
                xa_xao_harvest_macgen_units(tail(uinfos), mgset, base_forms, base_mset, rmaps, head(pk), tail(pk))
            }
        }
    }
}

/// Strip type/refinement wrappers from a parameter list to build forwarding alias definitions.
pub fn xa_xao_param_names_only(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_xao_param_names_only(tail(ps), cons((if pairp(p) { head(p) } else { p }), acc))
    }
}

/// Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
/// value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
/// (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
pub fn xa_xao_param_args_only(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_xif_rest_marker_p(head(ps)))) {
        xa_xao_param_args_only(tail(ps), acc)
    } else {
        let p = head(ps);
        xa_xao_param_args_only(tail(ps), cons((if pairp(p) { head(p) } else { p }), acc))
    }
}

/// Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
/// list it received is spread back into the target's rest slot; a plain call would hand that list on as
/// one more extra argument and the variadic lowering would pack it a second time.
pub fn xa_xao_alias_call(msym: Val, ps: Val, pargs: Val) -> Val {
    if (xa_rest_marker_idx(ps, 0) < 0) {
        cons(msym, pargs)
    } else {
        cons(sym("apply"), cons(msym, pargs))
    }
}

/// Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros.
pub fn xa_xao_collect_mg_pub_syms(syms: Val, pub_raw: Val, seen: Val, extra_todo: Val, aliases: Val) -> Val {
    if syms.is_none() {
        vec![seen, extra_todo, aliases]
    } else {
        let nm = head(syms);
        if (!((xa_avl_get(nm, seen)).is_none())) {
            xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, seen, extra_todo, aliases)
        } else {
            let hit = xa_avl_get(nm, pub_raw);
            if hit.is_none() {
                xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, seen, extra_todo, aliases)
            } else {
                let info = tail(hit);
                let huid = nth(0, info);
                let onm = nth(1, info);
                let ps = xa_xao_param_names_only(nth(2, info), None);
                let pargs = xa_xao_param_args_only(nth(2, info), None);
                let msym = nth(3, info);
                let fdef = vec![sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)];
                let aitem = vec![sym("xao-pre-alias"), huid, onm, fdef];
                xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, xa_avl_put(nm, true, seen), cons(cons(None, string_downcase(msym.to_string())), extra_todo), cons(aitem, aliases))
            }
        }
    }
}

/// Collect public helper forwarding aliases across all macro-generating macros.
pub fn xa_xao_collect_mg_pub(tmacs: Val, mgset: Val, pub_raw: Val, seen: Val, extra_todo: Val, aliases: Val) -> Val {
    if tmacs.is_none() {
        vec![seen, extra_todo, aliases]
    } else {
        let tm = head(tmacs);
        let mf = tail(tm);
        let mnm = string_downcase((nth(1, mf)).to_string());
        if (xa_avl_get(mnm, mgset)).is_none() {
            xa_xao_collect_mg_pub(tail(tmacs), mgset, pub_raw, seen, extra_todo, aliases)
        } else {
            let all_s = xa_umac_all_syms_loop(vec![tail(tail(tail(mf)))], None);
            let r = xa_xao_collect_mg_pub_syms(all_s, pub_raw, seen, extra_todo, aliases);
            xa_xao_collect_mg_pub(tail(tmacs), mgset, pub_raw, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros.
pub fn xa_xao_collect_mg_priv_syms(syms: Val, muid: Val, priv_raw: Val, pub_raw: Val, seen: Val, priv_owners: Val, extra_todo: Val, aliases: Val) -> Val {
    if syms.is_none() {
        vec![seen, priv_owners, extra_todo, aliases]
    } else {
        let nm = head(syms);
        let phit = xa_avl_get(concat(muid.to_string(), concat(":", nm)), priv_raw);
        if (phit.is_none() || (!((xa_avl_get(nm, pub_raw)).is_none()))) {
            xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
        } else {
            let info = tail(phit);
            let huid = nth(0, info);
            let ohit = xa_avl_get(nm, priv_owners);
            if ((!ohit.is_none()) && (!(tail(ohit) == huid))) {
                panic!("{}", concat("Ambiguous cross-unit private macro-generator helper: ", nm));
            } else if (!((xa_avl_get(nm, seen)).is_none())) {
                xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
            } else {
                let onm = nth(1, info);
                let ps = xa_xao_param_names_only(nth(2, info), None);
                let pargs = xa_xao_param_args_only(nth(2, info), None);
                let msym = nth(3, info);
                let fdef = vec![sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)];
                let aitem = vec![sym("xao-pre-alias"), huid, onm, fdef];
                xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, xa_avl_put(nm, true, seen), xa_avl_put(nm, huid, priv_owners), cons(cons(None, string_downcase(msym.to_string())), extra_todo), cons(aitem, aliases))
            }
        }
    }
}

/// Collect private helper forwarding aliases across all macro-generating macros.
pub fn xa_xao_collect_mg_priv(tmacs: Val, mgset: Val, priv_raw: Val, pub_raw: Val, seen: Val, priv_owners: Val, extra_todo: Val, aliases: Val) -> Val {
    if tmacs.is_none() {
        cons(extra_todo, reverse(aliases))
    } else {
        let tm = head(tmacs);
        let muid = head(tm);
        let mf = tail(tm);
        let mnm = string_downcase((nth(1, mf)).to_string());
        if (xa_avl_get(mnm, mgset)).is_none() {
            xa_xao_collect_mg_priv(tail(tmacs), mgset, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
        } else {
            let all_s = xa_umac_all_syms_loop(vec![tail(tail(tail(mf)))], None);
            let r = xa_xao_collect_mg_priv_syms(all_s, muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases);
            xa_xao_collect_mg_priv(tail(tmacs), mgset, priv_raw, pub_raw, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
        }
    }
}

/// Collect both public and private forwarding aliases needed by macro-generating macros.
pub fn xa_xao_collect_mg_aliases(tmacs: Val, mgset: Val, priv_raw: Val, pub_raw: Val) -> Val {
    let pr = xa_xao_collect_mg_pub(tmacs, mgset, pub_raw, None, None, None);
    xa_xao_collect_mg_priv(tmacs, mgset, priv_raw, pub_raw, nth(0, pr), None, nth(1, pr), nth(2, pr))
}

/// Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering.
pub fn xa_xao_wrap_pre_items(tforms: Val, acc: Val) -> Val {
    if tforms.is_none() {
        reverse(acc)
    } else {
        let it = head(tforms);
        xa_xao_wrap_pre_items(tail(tforms), cons(vec![sym("xao-pre-item"), head(it), tail(it)], acc))
    }
}

/// Build an AVL set of lowercase macro names from unit-tagged macro records.
pub fn xa_xao_mac_names_set(tmacs: Val, acc: Val) -> Val {
    if tmacs.is_none() {
        acc
    } else {
        let mnm = string_downcase((nth(1, tail(head(tmacs)))).to_string());
        xa_xao_mac_names_set(tail(tmacs), xa_avl_put(mnm, true, acc))
    }
}

/// Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol.
pub fn xa_xao_mangled_orig_name(s: Val) -> Val {
    let low = string_downcase(s);
    let n = low.len();
    if al_truthy(&(xa_umac_xam_pre_p(low))) {
        let us = string_find(low, "_", 7);
        if ((us > 7) && ((us + 1) < n)) {
            (&low[(us + 1)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    } else {
        None
    }
}

/// Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units.
pub fn xa_xao_collect_pub_aliases(helpers: Val, pub_raw: Val, seen: Val, acc: Val) -> Val {
    if helpers.is_none() {
        cons(seen, reverse(acc))
    } else {
        let it = head(helpers);
        let hf = tail(it);
        if al_truthy(&(xa_xao_is_mangled_helper_p(hf))) {
            let onm = xa_xao_mangled_orig_name((xa_def_hdr_name(nth(1, hf))).to_string());
            if (onm.is_none() || (!((xa_avl_get(onm, seen)).is_none()))) {
                xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)
            } else {
                let hit = xa_avl_get(onm, pub_raw);
                if (hit.is_none() || (!(nth(0, tail(hit)) == head(it)))) {
                    xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)
                } else {
                    let info = tail(hit);
                    let huid = nth(0, info);
                    let ps = xa_xao_param_names_only(nth(2, info), None);
                    let pargs = xa_xao_param_args_only(nth(2, info), None);
                    let msym = nth(3, info);
                    let fdef = vec![sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)];
                    let aitem = vec![sym("xao-pre-alias"), huid, onm, fdef];
                    xa_xao_collect_pub_aliases(tail(helpers), pub_raw, xa_avl_put(onm, true, seen), cons(aitem, acc))
                }
            }
        } else {
            xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)
        }
    }
}

/// Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object.
pub fn xa_xao_pre_type_entries(keys: Val, types: Val, acc: Val) -> Val {
    if keys.is_none() {
        reverse(acc)
    } else {
        let key = head(keys);
        xa_xao_pre_type_entries(tail(keys), types, cons(vec![key, tail(xa_avl_get(key, types))], acc))
    }
}

/// Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction.
// !caps: !jit
pub fn xa_xao_macro_prelude(units: Val) -> Val {
    let outer_types = xa_xao_prescan_types(units, None);
    let outer_mods = xa_xao_prescan_mods(units, None, None);
    let items0 = xa_xao_macro_prelude_with_types(units, outer_types, outer_mods);
    let items1 = if (al_truthy(&(items0)) && al_truthy(&(outer_mods))) {
        cons(vec![sym("xao-pre-mods"), xa_xao_mod_metas_to_entries(outer_mods, None)], items0)
    } else {
        items0
    };
    if (al_truthy(&(items1)) && al_truthy(&(outer_types))) {
        cons(
            vec![
                sym("xao-pre-types"),
                xa_xao_pre_type_entries(xa_avl_keys_stk(vec![outer_types], None), outer_types, None)
            ],
            items1
        )
    } else {
        items1
    }
}

/// Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
/// including cross-unit pure helpers called by module-private `defmacro`s.
// !caps: !jit
pub fn xa_xao_macro_prelude_with_types(units: Val, outer_types: Val, outer_mods: Val) -> Val {
    let p1 = xa_xao_pass1_units(units, 0, None, None, outer_types, outer_mods);
    let pub_rmap = head(p1);
    let uinfos = tail(p1);
    let p2 = xa_xao_pass2_units(uinfos, pub_rmap, None, None, None, None, cons(None, None), None);
    let tmacs0 = nth(0, p2);
    let hmap = nth(1, p2);
    let tmap = nth(2, p2);
    let raw_pair = nth(3, p2);
    let priv_raw = head(raw_pair);
    let pub_raw = tail(raw_pair);
    let rmaps = nth(4, p2);
    let mmap0 = xa_xao_index_mac_map(tmacs0, None);
    let priv_ext_h = xa_xao_collect_priv_ext_helpers(uinfos, rmaps, hmap, tmap, mmap0, None, None);
    if (tmacs0.is_none() && priv_ext_h.is_none()) {
        None
    } else {
        let todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, None);
        let helpers0a = head(xa_xao_reach_all_ext(todo0, hmap, tmap, mmap0, cons(None, None), cons(None, None), None, None, None, pub_rmap));
        let helpers0 = if priv_ext_h.is_none() {
            helpers0a
        } else {
            tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers0a, priv_ext_h), None, None))
        };
        let mgset = xa_xao_macgen_set(tmacs0, None);
        if mgset.is_none() {
            let pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, None, None);
            let items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), None);
            xa_append_fast(items, tail(pal))
        } else {
            let alr = xa_xao_collect_mg_aliases(tmacs0, mgset, priv_raw, pub_raw);
            let al_todo = head(alr);
            let mg_aliases = tail(alr);
            let base_forms = xa_append_fast(xa_xao_strip_tags(helpers0, None), xa_xao_strip_tags(tmacs0, None));
            let mset0 = xa_xao_mac_names_set(tmacs0, None);
            let extra_tmacs = xa_xao_harvest_macgen_units(uinfos, mgset, base_forms, mset0, rmaps, mset0, None);
            let tmacs1 = (if extra_tmacs.is_none() { tmacs0 } else { xa_append_fast(tmacs0, reverse(extra_tmacs)) });
            let mmap1 = xa_xao_index_mac_map(tmacs1, None);
            let todo1 = xa_rev_prepend(al_todo, xa_xao_seed_mac_syms(tmacs1, hmap, tmap, None));
            let helpers1a = head(xa_xao_reach_all_ext(todo1, hmap, tmap, mmap1, cons(None, None), cons(None, None), None, None, None, pub_rmap));
            let helpers1 = if priv_ext_h.is_none() {
                helpers1a
            } else {
                tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers1a, priv_ext_h), None, None))
            };
            let mg_seen = xa_xao_alias_names_set(mg_aliases, None);
            let pal = xa_xao_collect_pub_aliases(helpers1, pub_raw, mg_seen, None);
            let items = xa_xao_wrap_pre_items(xa_append_fast(helpers1, tmacs1), None);
            xa_append_fast(items, xa_append_fast(mg_aliases, tail(pal)))
        }
    }
}

/// Validate that every entry in `srcs` is a string and count the list length before parallel parsing.
pub fn xa_xao_check_unit_srcs(srcs: Val, n: Val) -> Val {
    if srcs.is_none() {
        n
    } else if pairp(srcs).is_none() {
        panic!("{}", "Malformed XAO unit source entry");
    } else if stringp(head(srcs)).is_none() {
        panic!("{}", "Malformed XAO unit source entry");
    } else {
        xa_xao_check_unit_srcs(tail(srcs), al_wrap((n + 1)))
    }
}

/// Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200.
pub fn xa_xao_parse_unit_worker(s: Val) -> Val {
    let parsed = xa_std_parse_lisp(s);
    if al_truthy(&(xa_ast_exceeds_depth_p(parsed, 200))) {
        sym("__xa_deep_unit")
    } else {
        parsed
    }
}

/// Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread.
pub fn xa_xao_vec_to_list_rev(v: Val, srcv: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let it = al_at(v, i);
        let val = (if al_eq(it, sym("__xa_deep_unit")) { xa_std_parse_lisp(al_at(srcv, i)) } else { it });
        xa_xao_vec_to_list_rev(v, srcv, al_wrap((i - 1)), cons(val, acc))
    }
}

/// Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units.
pub fn xa_xao_parse_unit_srcs(srcs: Val, acc: Val) -> Val {
    if (acc.is_none() && pairp(srcs)) {
        let n = xa_xao_check_unit_srcs(srcs, 0);
        if (n >= 4) {
            let srcv = xa_air_list_to_vec(srcs);
            let pv = pmap_vec(xa_xao_parse_unit_worker, srcv);
            xa_xao_vec_to_list_rev(pv, srcv, al_wrap((pv.len() - 1)), None)
        } else {
            xa_xao_parse_unit_srcs_seq(srcs, None)
        }
    } else {
        xa_xao_parse_unit_srcs_seq(srcs, acc)
    }
}

/// Sequential fallback parsing unit source strings into S-expression lists.
pub fn xa_xao_parse_unit_srcs_seq(srcs: Val, acc: Val) -> Val {
    if srcs.is_none() {
        reverse(acc)
    } else if pairp(srcs).is_none() {
        panic!("{}", "Malformed XAO unit source entry");
    } else {
        let s = head(srcs);
        if stringp(s).is_none() {
            panic!("{}", "Malformed XAO unit source entry");
        } else {
            xa_xao_parse_unit_srcs_seq(tail(srcs), cons(xa_std_parse_lisp(s), acc))
        }
    }
}

/// Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings.
// !caps: !jit
pub fn xa_xao_macro_prelude_srcs(unit_srcs: Val) -> Val {
    xa_xao_macro_prelude(xa_xao_parse_unit_srcs(unit_srcs, None))
}

/// Build an AVL set of original function names covered by a list of `xao-pre-alias` items.
pub fn xa_xao_alias_names_set(aliases: Val, acc: Val) -> Val {
    if aliases.is_none() {
        acc
    } else {
        xa_xao_alias_names_set(tail(aliases), xa_avl_put(nth(2, head(aliases)), true, acc))
    }
}

/// Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`.
pub fn xa_xao_after_sep(forms: Val) -> Val {
    if forms.is_none() {
        panic!("{}", "Internal error: XAO macro unit separator missing");
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "__xa_xao_unit_sep__")) {
            tail(forms)
        } else {
            xa_xao_after_sep(tail(forms))
        }
    }
}

/// Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases.
pub fn xa_xao_unit_fn_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                xa_xao_unit_fn_names(tail(forms), xa_avl_put(string_downcase((xa_def_hdr_name(nth(1, f))).to_string()), true, acc))
            } else if (((hn == "struct") || (hn == "defstruct")) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sn = nth(0, hinfo);
                let tpset = xa_str_list_to_avl(nth(2, hinfo), None);
                let fields = xa_mac_struct_fields_in_with(f, None, tpset);
                let __th_1 = xa_avl_put(concat("make-", sn), true, xa_avl_put(concat(sn, "-p"), true, acc));
                let __th_2 = xa_umac_add_struct_ops(sn, fields, true, __th_1);
                xa_xao_unit_fn_names(tail(forms), __th_2)
            } else if ((hn == "data") &&
                (xa_list_len(f) >= 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Data error");
                let tn = nth(0, hinfo);
                let __th_1 = acc;
                let __th_2 = xa_avl_put(concat(tn, "-p"), true, __th_1);
                let __th_3 = xa_umac_add_data_ops(tail(tail(f)), true, __th_2);
                xa_xao_unit_fn_names(tail(forms), __th_3)
            } else {
                xa_xao_unit_fn_names(tail(forms), acc)
            }
        } else {
            xa_xao_unit_fn_names(tail(forms), acc)
        }
    }
}

/// Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition.
pub fn xa_xao_is_mangled_helper_p(f: Val) -> Val {
    let fn_ = if (pairp(f) &&
            symbolp(head(f)) &&
            pairp(tail(f)) &&
            (string_downcase(head(f).to_string()) == "def")) {
        xa_def_hdr_name(nth(1, f))
    } else {
        None
    };
    (if (!fn_.is_none()) { xa_umac_xam_pre_p(fn_.to_string()) } else { None })
}

/// Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases.
pub fn xa_xao_extract_other_prelude(pitems: Val, uid_str: Val, ufn_names: Val, acc: Val) -> Val {
    if pitems.is_none() {
        reverse(acc)
    } else {
        let it = head(pitems);
        if (pairp(it) && al_truthy(&(xa_proper_list_p(it))) && symbolp(head(it))) {
            let tag = string_downcase(head(it).to_string());
            if ((tag == "xao-pre-item") && (xa_list_len(it) == 3)) {
                let form = nth(2, it);
                if (((nth(1, it)).to_string() == uid_str) && xa_xao_is_mangled_helper_p(form).is_none()) {
                    xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, acc)
                } else {
                    xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, cons(form, acc))
                }
            } else if ((tag == "xao-pre-alias") && (xa_list_len(it) == 4)) {
                if (((nth(1, it)).to_string() == uid_str) ||
                    (!((xa_avl_get(string_downcase((nth(2, it)).to_string()), ufn_names)).is_none()))) {
                    xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, acc)
                } else {
                    xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, cons(nth(3, it), acc))
                }
            } else {
                panic!("{}", "Malformed XAO macro prelude item");
            }
        } else {
            panic!("{}", "Malformed XAO macro prelude item");
        }
    }
}

/// Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation.
pub fn xa_xao_read_pre_types(entries: Val, acc: Val) -> Val {
    if entries.is_none() {
        acc
    } else if (!pairp(entries)) {
        panic!("{}", "Malformed XAO macro prelude type headers");
    } else {
        let e = head(entries);
        if (pairp(e) &&
            stringp(head(e)) &&
            pairp(tail(e)) &&
            tail(tail(e)).is_none() &&
            numberp(nth(1, e)) &&
            al_truthy(&(xa_fixnum_fits(nth(1, e)))) &&
            (nth(1, e) >= 0)) {
            xa_xao_read_pre_types(tail(entries), xa_avl_put(string_downcase(head(e)), nth(1, e), acc))
        } else {
            panic!("{}", "Malformed XAO macro prelude type header");
        }
    }
}

/// Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records.
pub fn xa_xao_read_pre_mods(entries: Val, acc: Val) -> Val {
    if entries.is_none() {
        reverse(acc)
    } else if (!pairp(entries)) {
        panic!("{}", "Malformed XAO macro prelude module headers");
    } else {
        let m = cons(sym("__xa_mod_meta"), head(entries));
        if al_truthy(&(xa_mod_valid_meta_p(m))) {
            xa_xao_read_pre_mods(tail(entries), cons(m, acc))
        } else {
            panic!("{}", "Malformed XAO macro prelude module header");
        }
    }
}

/// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
/// post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
// !caps: !jit
pub fn xa_xao_expand_unit_core(unit_forms: Val, prelude_items: Val, unit_idx_str: Val) -> Val {
    let uforms = xa_norm_vec_lits(unit_forms);
    let prelude = xa_norm_vec_lits(prelude_items);
    let _chk1 = xa_check_no_internal_syms_only(uforms);
    let _chk2 = xa_check_no_internal_syms_only(prelude);
    let has_types = (pairp(prelude) && (pairp(head(prelude)) && (head(head(prelude)) == sym("xao-pre-types"))));
    let _thdr = if (al_truthy(&(has_types)) &&
            (!(pairp(tail(head(prelude))) && tail(tail(head(prelude))).is_none()))) {
        panic!("{}", "Malformed XAO macro prelude type headers")
    } else {
        true
    };
    let outer_types = if al_truthy(&(has_types)) {
        xa_xao_read_pre_types(nth(1, head(prelude)), None)
    } else {
        None
    };
    let pitems0 = (if al_truthy(&(has_types)) { tail(prelude) } else { prelude });
    let has_mods = (pairp(pitems0) && (pairp(head(pitems0)) && (head(head(pitems0)) == sym("xao-pre-mods"))));
    let _mhdr = if (al_truthy(&(has_mods)) &&
            (!(pairp(tail(head(pitems0))) && tail(tail(head(pitems0))).is_none()))) {
        panic!("{}", "Malformed XAO macro prelude module headers")
    } else {
        true
    };
    let outer_mods = (if al_truthy(&(has_mods)) { xa_xao_read_pre_mods(nth(1, head(pitems0)), None) } else { None });
    let pitems = (if al_truthy(&(has_mods)) { tail(pitems0) } else { pitems0 });
    let _chk3 = xa_umac_chk_no_xam_pre_only(uforms);
    let _chk3b = xa_umac_chk_no_xam_defs(uforms);
    let _chk3p = xa_umac_chk_no_xam_in(pitems, true);
    let _nchk = xa_mod_chk_nested_modimp(uforms);
    let hasm = xa_mod_has_forms_p(uforms);
    let other_mods = if (al_truthy(&(hasm)) && (!outer_mods.is_none())) {
        xa_xao_other_mod_metas(uforms, outer_mods, None)
    } else {
        None
    };
    let seed_mods = (if other_mods.is_none() { None } else { xa_mod_ifm_mods(other_mods, None) });
    let mres = if al_truthy(&(hasm)) {
        xa_expand_modules_with_mods_ext(uforms, outer_types, seed_mods, None, None)
    } else {
        cons(uforms, None)
    };
    let umforms = head(mres);
    let top_unqual = tail(mres);
    let imp_names = (if top_unqual.is_none() { None } else { xa_avl_keys_stk(vec![top_unqual], None) });
    let umchk = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(umforms) } else { umforms });
    let ufn_names = xa_xao_unit_fn_names(umchk, None);
    let other_p = xa_xao_extract_other_prelude(pitems, unit_idx_str, ufn_names, None);
    let pcol = xa_umac_collect_macros(other_p, None, None);
    let pmset = head(pcol);
    if (xa_umac_has_defmacro_p(uforms).is_none() &&
        hasm.is_none() &&
        (xa_umac_mentions_any(uforms, pmset)).is_none()) {
        vec![uforms, None, None, None, None]
    } else {
        let _clash0 = xa_umac_chk_fn_macro_clash(umforms, xa_umac_top_macro_names(umforms, None));
        let start_id = (xa_umac_max_mg_loop(vec![other_p, umforms], 0) + 1);
        let combined = xa_append_fast(other_p, cons(vec![sym("__xa_xao_unit_sep__")], umforms));
        let res = xa_umac_run_pass_core(
            combined,
            start_id,
            0,
            true,
            None,
            xa_umac_total_fuel(),
            None,
            None,
            top_unqual
        );
        if head(res).is_none() {
            panic!("{}", concat("Macro expansion error: ", tail(res)));
        } else {
            let uout0 = xa_xao_after_sep(nth(0, tail(res)));
            let hset = nth(1, tail(res));
            let seen_unit = nth(2, tail(res));
            let mac_names = (if seen_unit.is_none() { None } else { xa_avl_keys_stk(vec![seen_unit], None) });
            let uout1 = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(xa_mh_strip(uout0)) } else { uout0 });
            let _chk4 = xa_check_no_internal_ops(uout1);
            vec![
                xa_umac_prune_dead_helpers(uout1, hset),
                mac_names,
                imp_names,
                xa_umac_out_privmap(hasm, uout0),
                (if al_truthy(&(hasm)) { head(xa_mod_unit_iface(uforms, other_mods)) } else { None })
            ]
        }
    }
}

/// Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
/// special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
/// A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
pub fn xa_xao_put_type_ext_syms(syms: Val, hmap: Val, tmap: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        let nm = head(syms);
        let thit = xa_avl_get(nm, tmap);
        let tag = (if (!((xa_avl_get(nm, hmap)).is_none())) { None } else { (if thit.is_none() { concat("@t:", nm) } else { (if al_truthy(&(xa_xao_alias_hit_p(thit))) { concat("@c:", nm) } else { None }) }) });
        xa_xao_put_type_ext_syms(tail(syms), hmap, tmap, (if tag.is_none() { acc } else { xa_avl_put(tag, true, acc) }))
    }
}

/// True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link).
pub fn xa_xao_alias_hit_p(hit: Val) -> Val {
    (
        pairp(hit) &&
        (
            pairp(tail(hit)) &&
            (
                pairp(tail(tail(hit))) &&
                (
                    symbolp(head(tail(tail(hit)))) &&
                    (string_downcase(head(tail(tail(hit))).to_string()) == "type")
                )
            )
        )
    )
}

/// Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching.
pub fn xa_xao_collect_mac_type_ext_refs(tmacs: Val, hmap: Val, tmap: Val, acc: Val) -> Val {
    if tmacs.is_none() {
        acc
    } else {
        let all_s = xa_umac_all_syms_loop(vec![tail(tail(tail(tail(head(tmacs)))))], None);
        xa_xao_collect_mac_type_ext_refs(tail(tmacs), hmap, tmap, xa_xao_put_type_ext_syms(all_s, hmap, tmap, acc))
    }
}

/// Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form.
pub fn xa_xao_add_data_type_tags(vars: Val, acc: Val) -> Val {
    if vars.is_none() {
        acc
    } else {
        let v = head(vars);
        let vn = string_downcase((if pairp(v) { head(v) } else { v }).to_string());
        xa_xao_add_data_type_tags(tail(vars), xa_avl_put(concat("@c:", vn), true, xa_avl_put(concat("@t:", vn), true, acc)))
    }
}

/// Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers.
// !caps: !jit
pub fn xa_xao_expand_unit(unit_forms: Val, prelude_items: Val, unit_idx_str: Val) -> Val {
    nth(0, xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str))
}

/// Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string.
pub fn xa_air_drv_join_errs(errs: Val, acc: Val) -> Val {
    if errs.is_none() {
        acc
    } else if pairp(errs) {
        let hd = head(errs);
        let s = (if stringp(hd) { hd } else { hd.to_string() });
        let nxt = (if (acc == "") { s } else { xa_cat3(acc, "; ", s) });
        xa_air_drv_join_errs(tail(errs), nxt)
    } else {
        let s = (if stringp(errs) { errs } else { errs.to_string() });
        if (acc == "") {
            s
        } else {
            xa_cat3(acc, "; ", s)
        }
    }
}

/// Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`.
pub fn xa_air_pick_top_fn(funs: Val, idx: Val) -> Val {
    let cand = (if (idx == 0) { "__air_top_init" } else { concat("__air_top_init_", idx.to_string()) });
    if (xa_sb_get(cand, funs)).is_none() {
        cand
    } else {
        xa_air_pick_top_fn(funs, al_wrap((idx + 1)))
    }
}

/// Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
/// and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
pub fn xa_air_pick_top_fn_pfx(funs: Val, ext_map: Val, pfx: Val, idx: Val) -> Val {
    let cand = (if (idx == 0) { pfx } else { concat(pfx, concat("_", idx.to_string())) });
    if ((xa_sb_get(cand, funs)).is_none() &&
        (ext_map.is_none() || (xa_sb_get(cand, ext_map)).is_none())) {
        cand
    } else {
        xa_air_pick_top_fn_pfx(funs, ext_map, pfx, al_wrap((idx + 1)))
    }
}

/// Build a map from function name to `(fn-label clo-label arity)` for AIR code generation.
pub fn xa_air_build_fn_lbl_map_loop(names: Val, cmod: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod));
        if fhit.is_none() {
            xa_air_build_fn_lbl_map_loop(tail(names), cmod, acc)
        } else {
            let frec = tail(fhit);
            let fid = head(frec);
            let arity = nth(1, frec);
            let flbl = xa_fn_lbl_of(fid, fname, cmod);
            let clbl = xa_clo_lbl_of(fid, fname, cmod);
            xa_air_build_fn_lbl_map_loop(tail(names), cmod, xa_sb_put(fname, vec![flbl, clbl, arity, fid], acc))
        }
    }
}

/// Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist.
pub fn xa_air_build_fn_lbl_map(cmod: Val, top_fn: Val) -> Val {
    let m0 = xa_air_build_fn_lbl_map_loop(xa_cmod_xcmfunord(cmod), cmod, HashMap::new());
    if xa_cmod_xcmtops(cmod).is_none() {
        m0
    } else {
        xa_sb_put(top_fn, vec![concat("xfn_", top_fn), concat("xclo_", top_fn), 0, None], m0)
    }
}

/// Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
/// `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
/// mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
pub fn xa_air_add_scan_def_lbls(sr: Val, lbl_map: Val) -> Val {
    if al_truthy(&(xa_air_err_p(sr))) {
        lbl_map
    } else {
        xa_air_add_def_lbls_loop(nth(1, tail(sr)), nth(0, tail(sr)), lbl_map)
    }
}

/// Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
/// `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
/// `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
/// name wherever the chunks place it.
pub fn xa_air_add_def_lbls_loop(defs: Val, sigs: Val, m: Val) -> Val {
    if defs.is_none() {
        m
    } else if al_truthy(&(xa_sb_has_p(nth(0, head(defs)), m))) {
        xa_air_add_def_lbls_loop(tail(defs), sigs, m)
    } else {
        let n = nth(0, head(defs));
        let o = (if stringp(n) { xa_air_lam_owner(n) } else { None });
        let oe = if (stringp(o) && (xa_air_l_dual_target(xa_sb_get_val(o, sigs)) == n)) {
            xa_sb_get_val(o, m)
        } else {
            None
        };
        let f = (if pairp(oe) { xa_air_l_nth_or_nil(oe, 3) } else { None });
        let k = (if numberp(f) { f.to_string() } else { None });
        xa_air_add_def_lbls_loop(tail(defs), sigs, xa_sb_put(
            n,
            vec![
                (if k.is_none() { concat("xfn_", n) } else { concat("xfn_lam_", k) }),
                (if k.is_none() { concat("xclo_", n) } else { xa_cat4("xclo_lam_f", k, "_", k) }),
                xa_list_len(nth(1, head(defs))),
                None
            ],
            m
        ))
    }
}

/// Index AIR module data items by label into `(kind payload)` entries for backend data lowering.
pub fn xa_air_build_data_map_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        let lbl = nth(0, it);
        let kind = nth(1, it);
        let payload = nth(2, it);
        xa_air_build_data_map_loop(tail(items), xa_sb_put(lbl, vec![kind, payload], acc))
    }
}

/// Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds.
pub fn xa_air_extra_pub_std_p(nm: Val) -> Val {
    (
        (nm == "map-get-or") ||
        (
            (nm == "get-or") ||
            (
                (nm == "vec-get-or") ||
                ((nm == "pvec-get-or") || ((nm == "list-head-or") || (nm == "try-parse-lisp")))
            )
        )
    )
}

/// Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
/// functions vs user-defined roots.
pub fn xa_air_embedded_std_fn_p(nm: Val, locals: Val) -> Val {
    let n = nm.len();
    if ((n >= 7) &&
            ((&nm[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")) {
        true
    } else {
        al_or(
            if (n >= 8) {
                if ((&nm[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-pvec-") {
                    xa_sb_get_val(nm, locals)
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(xa_std_twin_name_p(nm), || al_or(xa_pub_std_name_p(nm), || xa_air_extra_pub_std_p(nm)))
        )
    }
}

/// Collect non-stdlib user function names as reachability roots for AIR dead-function shaking.
pub fn xa_air_collect_user_roots(names: Val, locals: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        xa_air_collect_user_roots(tail(names), locals, (if al_truthy(&(xa_air_embedded_std_fn_p(nm, locals))) { acc } else { cons(nm, acc) }))
    }
}

/// Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
/// symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
pub fn xa_air_hook_mask_sym(sn0: Val, mask: Val) -> Val {
    let sn = xa_bi_name(sn0);
    if (sn == "parse-lisp") {
        (mask | 1)
    } else if (sn == "format-program") {
        (mask | 2)
    } else if (sn == "map-keys") {
        (mask | 4)
    } else if ((sn == "eval") ||
        ((sn.len() >= 7) &&
            ((&sn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-jit-"))) {
        (mask | 16)
    } else if ((sn == "try-parse-lisp") || (sn == "xa-std-parse-lisp-try")) {
        (mask | 33)
    } else if al_truthy(&(xa_std_twin_name_p(sn))) {
        (mask | 32)
    } else if (al_truthy(&(xa_pub_std_name_p(sn))) ||
        al_truthy(&(xa_air_extra_pub_std_p(sn))) ||
        (sn == "unquote-splicing")) {
        (mask | 32)
    } else if ((sn.len() >= 7) &&
        ((&sn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")) {
        (mask | 64)
    } else {
        mask
    }
}

/// Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`.
pub fn xa_air_hook_mask_walk(x: Val, stk: Val, mask: Val, want: Val, memo: Val) -> Val {
    if ((mask & want) == want) {
        mask
    } else if pairp(x) {
        xa_air_hook_mask_walk(head(x), cons(tail(x), stk), mask, want, memo)
    } else if vecp(x) {
        xa_air_hook_mask_walk(xa_qq_vec_to_list(x, (x.len() - 1), None), stk, mask, want, memo)
    } else {
        let hit = (if (symbolp(x) && (!x.is_none())) { memo.get(x) } else { 0 });
        let bits = (if hit.is_none() { xa_air_hook_mask_sym(x.to_string(), 0) } else { hit });
        if stk.is_none() {
            (mask | bits)
        } else {
            xa_air_hook_mask_walk(head(stk), tail(stk), (mask | bits), want, (if hit.is_none() { map_put(memo, x, bits) } else { memo }))
        }
    }
}

/// Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary.
pub fn xa_air_needed_hook_mask(forms: Val, no_std_hooks_p: Val, has_user_std: Val) -> Val {
    if al_truthy(&(has_user_std)) {
        0
    } else {
        xa_air_hook_mask_walk(forms, None, 0, (if al_truthy(&(no_std_hooks_p)) { 96 } else { 117 }), HashMap::new())
    }
}

/// Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
/// whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
/// elements, so raw vectors are searched too.
pub fn xa_air_has_apply_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if al_eq(e, sym("apply")) {
            true
        } else if pairp(e) {
            xa_air_has_apply_loop(cons(head(e), cons(tail(e), rem)))
        } else if vecp(e) {
            xa_air_has_apply_loop(cons(xa_qq_vec_to_list(e, (e.len() - 1), None), rem))
        } else {
            xa_air_has_apply_loop(rem)
        }
    }
}

/// True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
/// embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
/// lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
pub fn xa_air_rest_apply_plp_p(forms: Val) -> Val {
    if al_truthy(&(xa_rstl_has_rest_loop(vec![forms]))) {
        xa_air_has_apply_loop(vec![forms])
    } else {
        None
    }
}

/// Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking.
pub fn xa_air_std_roots(no_std_hooks_p: Val, mask: Val, tfn: Val) -> Val {
    let r0 = (if ((!tfn.is_none()) && (tfn.len() > 0)) { vec!["xa-std-json-str"] } else { None });
    let r1 = if (no_std_hooks_p.is_none() && ((!((mask & 4) == 0)) || (!((mask & 16) == 0)))) {
        cons("xa-std-sort-keys", r0)
    } else {
        r0
    };
    let r2 = (if no_std_hooks_p.is_none() { cons("xa-std-format-program", r1) } else { r1 });
    let r3 = if (no_std_hooks_p.is_none() && ((!((mask & 1) == 0)) || (!((mask & 16) == 0)))) {
        cons("xa-std-parse-lisp", r2)
    } else {
        r2
    };
    let r4 = if no_std_hooks_p.is_none() {
        cons("xa-std-f64-parse", cons("xa-std-format-sexp", r3))
    } else {
        r3
    };
    if (!((mask & 32) == 0)) {
        cons(
            "pvec-empty",
            cons(
                "pvecp",
                cons(
                    "pvec-len",
                    cons(
                        "pvec-ref",
                        cons(
                            "pvec-set",
                            cons(
                                "pvec-push",
                                cons(
                                    "map-get-or",
                                    cons(
                                        "get-or",
                                        cons("vec-get-or", cons("pvec-get-or", cons("list-head-or", cons("try-parse-lisp", r4))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        r4
    }
}

/// Seed and visit public roots, stopping when every definition is already proven reachable.
pub fn xa_air_shake_all_loop(work: Val, funs: Val, vis: Val, remaining: Val) -> Val {
    if (vis.len() == remaining) {
        None
    } else if work.is_none() {
        vis
    } else {
        let frec = xa_sb_get_val(head(work), funs);
        let res = xa_ref_scan_loop(nth(3, frec), funs, vis, tail(work));
        xa_air_shake_all_loop(tail(res), funs, head(res), remaining)
    }
}

/// Use a saturated reachable set to retain the original function order without walking every public body.
/// Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
pub fn xa_air_shake_all_std(mod_: Val) -> Val {
    let funs = xa_cmod_xcmfuns(mod_);
    if funs.is_none() {
        mod_
    } else {
        let names = xa_cmod_xcmfunord(mod_);
        let pubs = xa_append_fast(
            xa_shake_collect_pub(names, xa_cmod_xcmlocals(mod_), None),
            xa_trm_impl_roots(names, None)
        );
        let stds = vec![
            "xa-std-parse-lisp",
            "xa-std-format-sexp",
            "xa-std-format-program",
            "xa-std-sort-keys",
            "xa-std-f64-parse"
        ];
        let tfn = xa_cmod_trace_fn(mod_);
        let roots = (if ((!tfn.is_none()) && (tfn.len() > 0)) { cons("xa-std-json-str", stds) } else { stds });
        let vis = xa_air_shake_seed2_u(roots, pubs, xa_cmod_xcmtops(mod_), funs, HashMap::new(), None, funs.len());
        if vis.is_none() {
            mod_
        } else {
            let kept = xa_shake_filter_ord(names, vis, None);
            let v = tail(tail(tail(mod_)));
            xa_cmod_with_v(mod_, map_put(v, 1, kept))
        }
    }
}

/// Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
/// their definitions are public. A user override of a public stdlib name remains a normal export.
pub fn xa_air_shake_pub_roots(names: Val, locals: Val, st: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        let local_p = xa_sb_get_val(nm, locals);
        let keep = al_or(
            xa_trm_impl_fn_p(nm),
            || if local_p.is_none() {
                if (!(al_truthy(&(xa_air_embedded_std_fn_p(nm, locals))))) {
                    true
                } else {
                    if al_truthy(&(xa_pub_std_name_p(nm))) {
                        xa_sb_get_val(concat(" ?user_std:", nm), st)
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        );
        xa_air_shake_pub_roots(tail(names), locals, st, (if al_truthy(&(keep)) { cons(nm, acc) } else { acc }))
    }
}

/// Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
/// stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
pub fn xa_air_shake_mod(mod_: Val, force_2: Val, std_roots: Val, keep_all_std_p: Val) -> Val {
    let mod1 = xa_trm_keep_impls(mod_);
    if al_truthy(&(keep_all_std_p)) {
        if (al_truthy(&(force_2)) &&
            xa_cmod_xcmexports(mod1).is_none() &&
            (!xa_cmod_xcmfuns(mod1).is_none())) {
            xa_air_shake_all_std(mod1)
        } else {
            xa_shake_mod_opts(mod1, force_2, true)
        }
    } else {
        let exps = xa_cmod_xcmexports(mod1);
        if (exps.is_none() && force_2.is_none()) {
            xa_air_shake_finish_u(mod1, xa_air_collect_user_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), None), std_roots)
        } else if exps.is_none() {
            let tt = xa_cmod_typtbl(mod1);
            let st = (if tt.is_none() { None } else { head(tail(tt)) });
            let pubs = xa_air_shake_pub_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), st, None);
            xa_air_shake_finish_u(mod1, pubs, std_roots)
        } else {
            xa_air_shake_finish_u(mod1, exps, std_roots)
        }
    }
}

/// Collect, in source order, user functions missing from the retained subsequence. A user override of a
/// prelude name is still user code and must go through the same dead-definition checking.
pub fn xa_air_dropped_user_fns(names: Val, kept: Val, locals: Val, st: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if (pairp(kept) && (head(names) == head(kept))) {
        xa_air_dropped_user_fns(tail(names), tail(kept), locals, st, acc)
    } else if (al_truthy(&(xa_air_embedded_std_fn_p(head(names), locals))) &&
        (!(al_truthy(&(xa_sb_get_val(concat(" ?user_std:", head(names)), st)))))) {
        xa_air_dropped_user_fns(tail(names), kept, locals, st, acc)
    } else {
        xa_air_dropped_user_fns(tail(names), kept, locals, st, cons(head(names), acc))
    }
}

/// Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
/// `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
/// The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
/// results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
/// its error slot `any`, which no effect-annotated function type admits.
// !caps: !try
pub fn xa_air_check_dropped_user_fns(mod1u: Val, mod1s: Val) -> Val {
    let names = xa_cmod_xcmfunord(mod1u);
    let kept = xa_cmod_xcmfunord(mod1s);
    if (al_eq(names, kept) || (!xa_cmod_xcmexports(mod1u).is_none())) {
        true
    } else {
        let tt = xa_cmod_typtbl(mod1u);
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        let dead = xa_air_dropped_user_fns(names, kept, xa_cmod_xcmlocals(mod1u), st, None);
        if dead.is_none() {
            true
        } else {
            let funs = xa_cmod_xcmfuns(mod1u);
            let _pre = xa_o2_pre_check_defuns_with(dead, funs, xa_cmod_xcmglobs(mod1u), None, HashMap::new());
            let seed = xa_shake_seed_names(dead, funs, None, None);
            let reach = xa_shake_filter_ord(names, xa_shake_bfs_loop(tail(seed), funs, head(seed)), None);
            let v = tail(tail(tail(mod1u)));
            let rmod = xa_cmod_with_v(mod1u, map_put(map_put(v, 1, reach), 4, None));
            let r = xa_try(
                (|| {
                    xa_infer_types_mod_chk_subset(rmod, dead)
                })
            );
            if ((al_at(r, 0) == sym("ok")) && (!((al_at(r, 1)).is_none()))) {
                true
            } else {
                let _ty = xa_infer_types_mod_opts(rmod, true, None);
                true
            }
        }
    }
}

/// Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both.
// !caps: (!io !try)
pub fn xa_air_cli_tc_mode() -> Val {
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = xa_cli_strict_types_p();
    if (al_truthy(&(no_tc)) && al_truthy(&(strict_tc))) {
        panic!("{}", "CLI error: --strict-types cannot be combined with --no-typecheck");
    } else if al_truthy(&(no_tc)) {
        true
    } else if al_truthy(&(strict_tc)) {
        sym("strict")
    } else {
        None
    }
}

/// Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR.
// !caps: (!jit !io !try)
pub fn xa_air_prep_cmod_opts(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, no_std_hooks_p: Val) -> Val {
    xa_xao_cmod_fp_contract(xa_air_prep_cmod_tc(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, xa_air_cli_tc_mode(), None))
}

/// `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
/// instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
/// the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_tc(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, no_std_hooks_p: Val, tc_mode: Val, pre_p: Val) -> Val {
    xa_air_prep_cmod_core(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, None, None)
}

/// AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
/// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
/// `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_core(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, no_std_hooks_p: Val, tc_mode: Val, pre_p: Val, allow_stash: Val, mt_opts: Val) -> Val {
    let hd = xa_air_prep_cmod_head(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, allow_stash, mt_opts);
    xa_air_prep_cmod_canon_tail(al_at(hd, 0), al_at(hd, 1), o2)
}

/// Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
/// the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
/// that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_canon_tail(mod1c: Val, mres0: Val, o2: Val) -> Val {
    let prety = (if al_truthy(&(o2)) { xa_o2_precheck_types_with(mod1c, mres0) } else { None });
    head(xa_air_prep_cmod_tail(mod1c, mres0, o2, (!prety.is_none()), None))
}

/// Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
/// the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
/// the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
/// `xa-air-prep-cmod-mt`.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_head(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, no_std_hooks_p: Val, tc_mode: Val, pre_p: Val, allow_stash: Val, mt_opts: Val) -> Val {
    let cspec = xa_parse_caps_spec(caps_str);
    let tfn = (if (stringp(trace_fn) && (trace_fn.len() > 0)) { trace_fn } else { None });
    let cflags0 = if (al_truthy(&(contracts)) || (!cspec.is_none()) || (!tfn.is_none())) {
        vec![contracts, cspec, None, tfn]
    } else {
        None
    };
    let strict_tc = al_eq(tc_mode, sym("strict"));
    let no_tc = ((!al_truthy(&(strict_tc))) && (!tc_mode.is_none()));
    let cflags = xa_cflags_with_mt(xa_cflags_with_tc(cflags0, no_tc, strict_tc), mt_opts);
    let upm = if al_truthy(&(pre_p)) {
        cons(xa_nt_desugar_forms(forms), (if al_eq(pre_p, true) { None } else { pre_p }))
    } else {
        xa_expand_user_macros_pm(forms, allow_stash, None)
    };
    let uforms = head(upm);
    let has_user_std = (!((xa_prep_user_std_defs(uforms, None)).is_none()));
    let hmask = xa_air_needed_hook_mask(uforms, no_std_hooks_p, has_user_std);
    let needs_plp = xa_air_rest_apply_plp_p(uforms);
    let need_embed = if no_std_hooks_p.is_none() {
        true
    } else {
        if al_truthy(&(has_user_std)) {
            has_user_std
        } else {
            (if al_truthy(&(needs_plp)) { needs_plp } else { ((!tfn.is_none()) || (!((hmask & 96) == 0))) })
        }
    };
    let pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(uforms, need_embed, allow_stash), tail(upm));
    let std_roots0 = xa_air_std_roots(no_std_hooks_p, (if (al_truthy(&(shk)) && al_truthy(&(no_std_hooks_p))) { 0 } else { hmask }), tfn);
    let std_roots = (if al_truthy(&(needs_plp)) { cons("xa-std-proper-list-p", std_roots0) } else { std_roots0 });
    let mod0a = xa_cmod_new();
    let xcmo2 = (if (al_truthy(&(o2)) || (!cflags.is_none())) { vec![o2, None, None, cflags] } else { None });
    let mod0 = xa_cmod_upd(mod0a, _prof, prof, _pure, (if al_truthy(&(pure)) { true } else { true }), _o2, xcmo2);
    let mod1r = xa_scan_top_loop_pre(pforms, mod0);
    let mod1 = xa_rstl_lower_cmod(mod1r);
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, shk.is_none()));
    let mod1s = xa_air_shake_mod(mod1u, shk, xa_air_mt_std_roots(mt_opts, mod1, std_roots), has_user_std);
    let _dead = xa_air_check_dropped_user_fns(mod1u, mod1s);
    let mod1c = xa_check_caps_mod(
        if (shk.is_none() || xa_cmod_caps(mod1s).is_none()) {
            mod1s
        } else {
            xa_check_fn_caps_mod(mod1s, true)
        }
    );
    let mres0 = if al_truthy(&(o2)) {
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), None)
    } else {
        None
    };
    vec![mod1c, mres0]
}

/// Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
/// non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
pub fn xa_air_mt_std_roots(mt_opts: Val, mod_: Val, std_roots: Val) -> Val {
    if mt_opts.is_none() {
        std_roots
    } else {
        let ffi = xa_cmod_ffi(mod_);
        let exps = (if pairp(ffi) { tail(ffi) } else { None });
        let exp_roots = xa_obj_export_fn_names(exps, None);
        let cb_roots = xa_obj_cb_fn_names(xa_ffi_collect_callbacks(mod_), None);
        let ent_roots = (if (nth(2, mt_opts)).is_none() { vec!["xa-cli-main", "main"] } else { None });
        xa_append_fast(ent_roots, xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots)))
    }
}

/// Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
/// transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
/// final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
/// strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
// !caps: (!jit !try)
pub fn xa_air_prep_cmod_tail(mod1c: Val, mres0: Val, o2: Val, pre_done: Val, defer_gtyp: Val) -> Val {
    let tr = xa_nte_stage(mod1c, mres0, o2, pre_done, defer_gtyp);
    cons(xa_trace_cache_retcounts(head(tr)), tail(tr))
}

/// Standard AIR frontend preparation wrapper with stdlib hooks enabled.
// !caps: (!jit !io !try)
pub fn xa_air_prep_cmod(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val) -> Val {
    xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, None)
}

/// Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions.
pub fn xa_air_opt_hl_fns_loop(fns: Val, data_kinds: Val, kd_ctx: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_hl_fns_loop(tail(fns), data_kinds, kd_ctx, cons(
            xa_air_opt_l_fn_pre(
                xa_air_opt_kd_apply_one(
                    xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(head(fns), data_kinds), data_kinds),
                    kd_ctx
                )
            ),
            acc
        ))
    }
}

/// Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket.
// local
fn xa_air_opt_hl_par_loop(items: Val, dk: Val, kd_ctx: Val, acc: Val) -> Val {
    if items.is_none() {
        cons(true, reverse(acc))
    } else {
        let it = head(items);
        let nfn = xa_air_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk), kd_ctx));
        xa_air_opt_hl_par_loop(tail(items), dk, kd_ctx, cons(cons(head(it), nfn), acc))
    }
}

/// Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket.
pub fn xa_air_opt_hl_par_chunk(task: Val) -> Val {
    let sh = tail(task);
    xa_air_opt_hl_par_loop(head(task), head(sh), tail(sh), None)
}

/// Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`.
pub fn xa_air_opt_hl_split_loop(fns: Val, k: Val, nworkers: Val, q: Val, r: Val, shared: Val, acc: Val) -> Val {
    if (k >= nworkers) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ck = al_wrap((q + (if (k < r) { 1 } else { 0 })));
        let pr = xa_take_drop(fns, ck, None);
        xa_air_opt_hl_split_loop(tail(pr), al_wrap((k + 1)), nworkers, q, r, shared, cons(cons(head(pr), shared), acc))
    }
}

/// Flatten ordered chunk result lists back into module function order.
pub fn xa_air_opt_hl_merge_loop(res_vec: Val, idx: Val, n: Val, acc_rev: Val) -> Val {
    if (idx >= n) {
        reverse(acc_rev)
    } else {
        xa_air_opt_hl_merge_loop(res_vec, al_wrap((idx + 1)), n, xa_rev_prepend(al_at(res_vec, idx), acc_rev))
    }
}

/// True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
/// (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
pub fn xa_air_ptw_forbid_attr_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let fname = xa_air_fn_name(fn_);
    al_or(
        xa_air_v_has_attr_p(attrs, "raw-f64-v2"),
        || al_or(
            xa_air_v_has_attr_p(attrs, "raw-mv"),
            || al_or(
                xa_air_v_has_attr_p(attrs, "wproof-body"),
                || al_or(
                    xa_air_v_has_attr_p(attrs, "no-tc"),
                    || al_or(
                        xa_air_v_has_attr_p(attrs, "isr"),
                        || al_or(
                            xa_air_v_has_attr_p(attrs, "noguard"),
                            || al_or(
                                xa_air_v_has_attr_p(attrs, "abi-entry"),
                                || al_or(
                                    xa_air_v_has_attr_p(attrs, "prof"),
                                    || al_or(
                                        xa_air_v_has_attr_p(attrs, "prof-id"),
                                        || al_or(
                                            xa_air_v_has_attr_p(attrs, "prof-fid"),
                                            || al_or(xa_air_v_has_attr_p(attrs, "trace"), || xa_air_wproof_worker_sym_p(fname))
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

/// Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
/// `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
// local
fn xa_air_ptw_mask_fns(fns: Val, acc: Val, origs: Val) -> Val {
    if fns.is_none() {
        cons(reverse(acc), origs)
    } else {
        let fn_ = head(fns);
        let attrs = xa_air_fn_attrs(fn_);
        if (al_truthy(&(xa_air_ptw_forbid_attr_p(fn_))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export")))))) {
            let mfn = xa_air_mk_fn(
                xa_air_fn_name(fn_),
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                xa_air_fn_blocks(fn_),
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                cons("ffi-export", attrs)
            );
            xa_air_ptw_mask_fns(tail(fns), cons(mfn, acc), map_put(origs, xa_air_fn_name(fn_), fn_))
        } else {
            xa_air_ptw_mask_fns(tail(fns), cons(fn_, acc), origs)
        }
    }
}

/// Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`.
// local
fn xa_air_ptw_unmask_fns(fns: Val, origs: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let orig = origs.get(xa_air_fn_name(fn_));
        xa_air_ptw_unmask_fns(tail(fns), origs, cons((if orig.is_none() { fn_ } else { orig }), acc))
    }
}

/// Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
/// twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
pub fn xa_air_ptw_mod_pass_safe(fns: Val, mod_data: Val) -> Val {
    let mr = xa_air_ptw_mask_fns(fns, None, HashMap::new());
    let origs = tail(mr);
    if (origs.len() == 0) {
        xa_air_ptw_mod_pass(fns, mod_data)
    } else {
        xa_air_ptw_unmask_fns(xa_air_ptw_mod_pass(head(mr), mod_data), origs, None)
    }
}

/// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds.
pub fn xa_air_opt_hl_fns_opts(fns0: Val, data_kinds0: Val, mod_data: Val, min_n: i64, min_w: i64) -> Val {
    let wcr = xa_air_wproof_certify_fns_opt(fns0, data_kinds0);
    let fns = head(wcr);
    let data_kinds = tail(wcr);
    let kd_ctx = xa_air_opt_kd_collect_seeds(fns, mod_data);
    let tg = xa_air_opt_par_tag_all(fns, 0, None, 0);
    let n = nth(1, tg);
    let tw = nth(2, tg);
    let pre = if ((n < min_n) || (tw < min_w)) {
        xa_air_opt_hl_fns_loop(fns, data_kinds, kd_ctx, None)
    } else {
        {
            let buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None));
            let tasks = xa_air_opt_par_mk_tasks(buckets, cons(data_kinds, kd_ctx), None);
            let m = xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_hl_par_chunk, tasks));
            xa_air_opt_par_strip_idx(tail(m), None)
        }
    };
    xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(pre, mod_data), mod_data)
}

/// Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
/// the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
pub fn xa_air_opt_hl_fns(fns0: Val, data_kinds0: Val, mod_data: Val) -> Val {
    xa_air_opt_hl_fns_opts(fns0, data_kinds0, mod_data, 24, 200)
}

/// Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
/// The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
/// final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
/// before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
pub fn xa_air_opt_compile_hmod_opts(fast_p: Val, hmod: Val, no_inline_p: Val) -> Val {
    if al_truthy(&(fast_p)) {
        let hlr = xa_air_h2l_mod(hmod);
        if al_truthy(&(xa_air_err_p(hlr))) {
            panic!("{}", tail(hlr));
        } else {
            tail(hlr)
        }
    } else if (!(pairp(hmod) && al_eq(head(hmod), sym("air-mod")))) {
        panic!("{}", "xa-air-opt-h-mod: expected air-mod record");
    } else {
        let hmod1 = (if al_truthy(&(no_inline_p)) { hmod } else { xa_air_opt_h_inline_mod(hmod) });
        let data_kinds = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod1), HashMap::new());
        let priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged");
        let lfns = xa_air_l_fix_effects_opts(
            xa_air_opt_hl_fns(xa_air_mod_funcs(hmod1), data_kinds, xa_air_mod_data(hmod1)),
            priv_p
        );
        xa_air_mk_mod(xa_air_mod_name(hmod1), xa_air_mod_data(hmod1), lfns, xa_air_mod_attrs(hmod1))
    }
}

/// Optimize and lower an AIR-H module to AIR-L with inlining enabled.
pub fn xa_air_opt_compile_hmod(fast_p: Val, hmod: Val) -> Val {
    xa_air_opt_compile_hmod_opts(fast_p, hmod, None)
}

/// Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds).
pub fn xa_air_opt_verify_hmod_opts(sb: Val, hmod: Val, no_inline_p: Val) -> Val {
    let hor = (if al_truthy(&(sb)) { xa_air_ok(hmod) } else { xa_air_opt_h_mod_opts(hmod, no_inline_p) });
    if al_truthy(&(xa_air_err_p(hor))) {
        panic!("{}", tail(hor));
    } else {
        let hmod1 = tail(hor);
        let vr1 = xa_air_verify_mod(hmod1);
        if head(vr1).is_none() {
            panic!("{}", xa_air_drv_join_errs(nth(1, vr1), ""));
        } else {
            let hlr = xa_air_h2l_mod(hmod1);
            if al_truthy(&(xa_air_err_p(hlr))) {
                panic!("{}", tail(hlr));
            } else {
                let lor = (if al_truthy(&(sb)) { hlr } else { xa_air_opt_l_mod(tail(hlr)) });
                if al_truthy(&(xa_air_err_p(lor))) {
                    panic!("{}", tail(lor));
                } else {
                    let lmod = tail(lor);
                    let vr2 = xa_air_verify_mod(lmod);
                    if head(vr2).is_none() {
                        panic!("{}", xa_air_drv_join_errs(nth(1, vr2), ""));
                    } else {
                        lmod
                    }
                }
            }
        }
    }
}

/// Optimize, lower, and verify an AIR-H module with inlining enabled.
pub fn xa_air_opt_verify_hmod(sb: Val, hmod: Val) -> Val {
    xa_air_opt_verify_hmod_opts(sb, hmod, None)
}

/// Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent.
pub fn xa_str_last_byte(s: Val, ch: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == ch) {
        i
    } else {
        xa_str_last_byte(s, ch, (i - 1))
    }
}

/// True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`).
pub fn xa_str_digits_from_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c >= 48) && (c <= 57))
    })) {
        xa_str_digits_from_p(s, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name.
pub fn xa_air_strip_sroa_env(fname: Val) -> Val {
    let n = fname.len();
    let us = xa_str_last_byte(fname, 95, al_wrap((n - 1)));
    let p = al_wrap((us - 6));
    if ((p > 0) &&
        (al_wrap((us + 4)) < n) &&
        al_truthy(&(string_eq_at(fname, p, "__sroa_env"))) &&
        al_truthy(&(xa_str_digits_from_p(fname, al_wrap((us + 4)), n)))) {
        xa_air_strip_sroa_env((&fname[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        fname
    }
}

/// Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`.
pub fn xa_air_lam_owner(fname: Val) -> Val {
    let base = xa_air_strip_sroa_env(fname);
    let n = base.len();
    if ((n > 10) &&
        ((&base[0..10] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__air_lam_")) {
        let us = xa_str_last_byte(base, 95, al_wrap((n - 1)));
        if (us > 10) {
            (&base[10..us] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            None
        }
    } else {
        None
    }
}

/// Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`.
pub fn xa_air_lbl_user_fid(name: Val, fn_lbl_map: Val) -> Val {
    let hit = (if (name.is_none() || fn_lbl_map.is_none()) { None } else { xa_sb_get(name, fn_lbl_map) });
    if ((!hit.is_none()) && pairp(tail(tail(tail(tail(hit)))))) {
        nth(3, tail(hit))
    } else {
        None
    }
}

/// Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
/// name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
pub fn xa_air_fn_bt_owner(afn: Val, funs: Val) -> Val {
    let fname = xa_air_fn_name(afn);
    let a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner");
    let io = (if (pairp(a) && stringp(tail(a))) { tail(a) } else { None });
    if stringp(io) {
        if ((!funs.is_none()) && (!((xa_sb_get(io, funs)).is_none()))) {
            io
        } else {
            let lo = xa_air_lam_owner(io);
            if stringp(lo) {
                lo
            } else {
                io
            }
        }
    } else if ((!funs.is_none()) && (!((xa_sb_get(fname, funs)).is_none()))) {
        None
    } else {
        xa_air_lam_owner(fname)
    }
}

/// Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering.
pub fn xa_air_reg_lifted_lams_pfx_loop(funcs: Val, fn_lbl_map: Val, objpfx: Val, idx: Val) -> Val {
    if funcs.is_none() {
        fn_lbl_map
    } else {
        let afn = head(funcs);
        let fname = xa_air_fn_name(afn);
        if (xa_sb_get(fname, fn_lbl_map)).is_none() {
            let a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner");
            let io = (if (pairp(a) && stringp(tail(a))) { tail(a) } else { None });
            let ofid0 = (if stringp(io) { xa_air_lbl_user_fid(io, fn_lbl_map) } else { None });
            let owner = (if (!ofid0.is_none()) { io } else { (if stringp(io) { xa_air_lam_owner(io) } else { xa_air_lam_owner(fname) }) });
            let ofid = (if (!ofid0.is_none()) { ofid0 } else { xa_air_lbl_user_fid(owner, fn_lbl_map) });
            let flbl = xa_cat3(objpfx, "xfn_lam_", idx.to_string());
            let clbl = if ofid.is_none() {
                xa_cat3(objpfx, "xclo_lam_t_", idx.to_string())
            } else {
                xa_cat4(objpfx, "xclo_lam_f", ofid.to_string(), concat("_", idx.to_string()))
            };
            let arity = xa_list_len(xa_air_fn_params(afn));
            xa_air_reg_lifted_lams_pfx_loop(tail(funcs), xa_sb_put(fname, vec![flbl, clbl, arity], fn_lbl_map), objpfx, (idx + 1))
        } else {
            xa_air_reg_lifted_lams_pfx_loop(tail(funcs), fn_lbl_map, objpfx, idx)
        }
    }
}

/// Register lifted AIR lambda labels with an empty object prefix.
pub fn xa_air_reg_lifted_lams_loop(funcs: Val, fn_lbl_map: Val, idx: Val) -> Val {
    xa_air_reg_lifted_lams_pfx_loop(funcs, fn_lbl_map, "", idx)
}

/// Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
/// `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
pub fn xa_air_emit_lam_clos_loop(funcs: Val, fn_lbl_map: Val, top_fn: Val, funs: Val, dacc: Val) -> Val {
    if funcs.is_none() {
        dacc
    } else {
        let afn = head(funcs);
        let fname = xa_air_fn_name(afn);
        if (((xa_sb_get(fname, funs)).is_none() ||
                al_truthy(&(xa_air_lam_pair_p(xa_sb_get_val(fname, fn_lbl_map))))) &&
            (!(fname == top_fn))) {
            let hit = xa_sb_get(fname, fn_lbl_map);
            if hit.is_none() {
                xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, dacc)
            } else {
                let spec = tail(hit);
                let flbl = nth(0, spec);
                let clbl = nth(1, spec);
                let arity = nth(2, spec);
                xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, xa_rt_data_bclo(clbl, flbl, arity, dacc))
            }
        } else {
            xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, dacc)
        }
    }
}

/// True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label.
pub fn xa_air_lam_pair_p(e: Val) -> Val {
    if pairp(e) {
        if pairp(tail(e)) {
            if stringp(nth(1, e)) {
                (if ((nth(1, e)).len() > 10) { string_eq_at(nth(1, e), 0, "xclo_lam_f") } else { None })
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

/// Append static closure records for all lifted AIR lambdas onto `cmod`'s data section.
pub fn xa_air_emit_lam_clos(funcs: Val, fn_lbl_map: Val, top_fn: Val, cmod: Val) -> Val {
    let dacc = xa_air_emit_lam_clos_loop(funcs, fn_lbl_map, top_fn, xa_cmod_xcmfuns(cmod), xa_cmod_xcmdata(cmod));
    xa_cmod_upd(cmod, _data, dacc)
}

/// Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters.
pub fn xa_air_attach_prof_fid_one(afn: Val, funs: Val, top_fn: Val) -> Val {
    let fname = xa_air_fn_name(afn);
    let fhit = (if (fname == top_fn) { None } else { xa_sb_get(fname, funs) });
    if fhit.is_none() {
        afn
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(afn),
            xa_air_fn_params(afn),
            xa_air_fn_rets(afn),
            xa_air_fn_effects(afn),
            xa_air_fn_caps(afn),
            xa_air_fn_blocks(afn),
            xa_air_fn_valtbl(afn),
            xa_air_fn_valord(afn),
            xa_air_fn_blkidx(afn),
            cons(vec!["prof-fid", head(tail(fhit))], xa_air_fn_attrs(afn))
        )
    }
}

/// Attach profiling function IDs across a list of AIR functions.
pub fn xa_air_attach_prof_fids_loop(funcs: Val, funs: Val, top_fn: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse(acc)
    } else {
        xa_air_attach_prof_fids_loop(tail(funcs), funs, top_fn, cons(xa_air_attach_prof_fid_one(head(funcs), funs, top_fn), acc))
    }
}

/// Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork.
pub fn xa_air_preintern_data_loop(items: Val, mod_: Val) -> Val {
    if items.is_none() {
        mod_
    } else {
        let it = head(items);
        let kind = nth(1, it);
        let payload = nth(2, it);
        if ((kind == "string") || ((kind == "bytes") && stringp(payload))) {
            if (payload.len() > 0) {
                xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_str(payload, mod_)))
            } else {
                xa_air_preintern_data_loop(tail(items), mod_)
            }
        } else if (kind == "symbol") {
            let low = string_downcase(payload.to_string());
            if (low == "t") {
                xa_air_preintern_data_loop(tail(items), mod_)
            } else {
                xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_sym(low, mod_)))
            }
        } else if (kind == "bigint") {
            let dec = (if stringp(payload) { payload } else { number_to_string(payload) });
            xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_big(dec, mod_)))
        } else {
            xa_air_preintern_data_loop(tail(items), xa_cmod_prereg_quote_item(it, mod_))
        }
    }
}

/// Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`).
// !caps: (!jit !io !try)
pub fn xa_emit_air_text(forms: Val, caps_str: Val, shk: Val, o2: Val) -> Val {
    let cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, None, true, o2, None, None, true);
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None]);
    if al_truthy(&(xa_air_err_p(lr))) {
        panic!("{}", tail(lr));
    } else {
        let hmod = tail(lr);
        let vr = xa_air_verify_mod(hmod);
        if head(vr).is_none() {
            panic!("{}", xa_air_drv_join_errs(nth(1, vr), ""));
        } else {
            xa_air_print_mod(hmod)
        }
    }
}

/// Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`).
// !caps: (!jit !io !try)
pub fn xa_emit_air_l_text(forms: Val, caps_str: Val, shk: Val, o2: Val) -> Val {
    let cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, None, true, o2, None, None, true);
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, vec!["module", true, None]);
    if al_truthy(&(xa_air_err_p(lr))) {
        panic!("{}", tail(lr));
    } else {
        let lmod = xa_air_opt_verify_hmod(xa_cmod_sandbox_p(cmod), tail(lr));
        xa_air_print_mod(lmod)
    }
}

/// Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text.
pub fn xa_air_h2l_text(src: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if head(pr).is_none() {
        panic!("{}", tail(pr));
    } else {
        let hmod = tail(pr);
        let vr1 = xa_air_verify_mod(hmod);
        if head(vr1).is_none() {
            panic!("{}", xa_air_drv_join_errs(nth(1, vr1), ""));
        } else {
            let lr = xa_air_h2l_mod(hmod);
            if al_truthy(&(xa_air_err_p(lr))) {
                panic!("{}", tail(lr));
            } else {
                let lmod = tail(lr);
                let vr2 = xa_air_verify_mod(lmod);
                if head(vr2).is_none() {
                    panic!("{}", xa_air_drv_join_errs(nth(1, vr2), ""));
                } else {
                    xa_air_print_mod(lmod)
                }
            }
        }
    }
}

/// Convenience wrapper lowering raw Alien source text directly to textual AIR-H.
pub fn xa_air_lower_src_h_text(src: Val) -> Val {
    let r = xa_air_lower_to_text("src_mod", src);
    if al_truthy(&(xa_air_err_p(r))) {
        panic!("{}", tail(r));
    } else {
        tail(r)
    }
}

/// Convenience wrapper lowering raw Alien source text directly to textual AIR-L.
pub fn xa_air_lower_src_l_text(src: Val) -> Val {
    let r = xa_air_lower_to_l_text("src_mod", src);
    if al_truthy(&(xa_air_err_p(r))) {
        panic!("{}", tail(r));
    } else {
        tail(r)
    }
}

/// Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
/// jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
/// so `alien-ir-verify` derives exact table span from the slot manifest length.
pub fn xa_dump_air_mir_extract_jtbls(cur: Val, stop_tail: Val, tgts: Val, tseen: Val, acc: Val) -> Val {
    if (cur.is_none() || al_eq(cur, stop_tail)) {
        acc
    } else {
        let it = head(cur);
        let op = (if (pairp(it) && numberp(head(it))) { head(it) } else { -1 });
        if ((op == 47) && pairp(tail(it)) && stringp(nth(1, it))) {
            let tgt = nth(1, it);
            xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, cons(tgt, tgts), tseen, acc)
        } else if ((op == 0) &&
            pairp(tail(it)) &&
            stringp(nth(1, it)) &&
            al_truthy(&({
                let s = nth(1, it);
                (
                    (s.len() >= 6) &&
                    ((&s[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xjtbl_")
                )
            }))) {
            xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, None, HashMap::new(), cons(cons(nth(1, it), tgts), acc))
        } else {
            xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, None, HashMap::new(), acc)
        }
    }
}

/// Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`.
pub fn xa_dump_air_mir_jtbl_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        xa_dump_air_mir_jtbl_strs(tail(xs), cons(xa_ir_sexp_esc(head(xs)), cons(" ", acc)))
    }
}

/// Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry.
pub fn xa_dump_air_mir_jtbls_sexp_loop(jtbls: Val, acc: Val) -> Val {
    if jtbls.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        let jt = head(jtbls);
        let item = xa_cat3("(", xa_ir_sexp_esc(head(jt)), xa_dump_air_mir_jtbl_strs(tail(jt), None));
        xa_dump_air_mir_jtbls_sexp_loop(tail(jtbls), cons(item, (if tail(acc).is_none() { acc } else { cons(" ", acc) })))
    }
}

/// Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`.
pub fn xa_dump_air_mir_jtbls_sexp(jtbls: Val) -> Val {
    if jtbls.is_none() {
        "nil"
    } else {
        xa_dump_air_mir_jtbls_sexp_loop(jtbls, vec!["("])
    }
}

/// Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
/// Format:
///   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
pub fn xa_dump_air_mir_fns_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, facts: Val, ipra: Val, acc: Val) -> Val {
    if funcs.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        let afn = head(funcs);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = if facts.is_none() {
            xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, None, true)
        } else {
            xa_be_x64_compile_fn_with_facts_ipra(
                afn,
                fn_lbl_map,
                data_map,
                cmod,
                None,
                true,
                nth(0, facts),
                nth(1, facts),
                nth(2, facts),
                nth(3, facts),
                (if ipra.is_none() { None } else { al_at(ipra, 1) })
            )
        };
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_cmod = nth(1, payload);
            let meta = nth(2, payload);
            let n_gc_slots = nth(1, meta);
            let tot_bytes = nth(2, meta);
            let noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard");
            let opt = xa_peephole_for_mod(xa_be_x64_ipra_align(ipra, afn, ir_list), new_cmod);
            let ninsts = xa_norm_insts(opt);
            let flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
            let jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new(), None);
            let entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", n_gc_slots.to_string(), " "),
                tot_bytes.to_string(),
                (if al_truthy(&(noguard_p)) { " t\n" } else { " nil\n" }),
                xa_ir_sexp_list(ninsts),
                xa_cat4(
                    " ",
                    xa_dump_air_mir_jtbls_sexp(jtbls),
                    xa_be_x64_tier2_dump_ev_data(afn, ninsts, xa_cmod_xcmdata(new_cmod)),
                    ")\n"
                )
            );
            xa_dump_air_mir_fns_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, facts, xa_be_x64_ipra_record(ipra, afn, ir_list), cons(entry, acc))
        }
    }
}

/// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output.
// !caps: (!jit !io !try)
pub fn xa_dump_air_mir_sexp_chunks(forms: Val, m4b_p: Val, o2: Val) -> Val {
    let cmod0 = if al_truthy(&(m4b_p)) {
        xa_air_prep_cmod_opts(forms, "all", true, None, true, o2, None, None, true)
    } else {
        xa_air_prep_cmod(forms, "all", None, None, true, o2, None, None)
    };
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let lmod0 = xa_air_opt_compile_hmod(None, hmod);
    let lfuncs0 = xa_air_mod_funcs(lmod0);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0);
    let lmod = if (al_truthy(&(m4b_p)) &&
            xa_cmod_sandbox_p(cmod0b).is_none() &&
            (!(al_truthy(&(xa_air_m4b_mod_uses_jit_p(lmod0, xa_air_rt_collect_bclo_refs(lmod0, cmod0b))))))) {
        xa_air_opt_no_sb2_mod(lmod0)
    } else {
        lmod0
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let sh = xa_air_print_mod(hmod);
    let sl = xa_air_print_mod(lmod);
    let production_p = (if al_truthy(&(m4b_p)) { o2 } else { None });
    let target = xa_air_ra_target_x64();
    let nhr = (if al_truthy(&(production_p)) { xa_be_x64_mk_nhr_ctx(lfuncs, target) } else { None });
    let facts = if al_truthy(&(production_p)) {
        vec![target, xa_be_x64_compute_sv_lbls(lfuncs, fn_lbl_map), xa_be_x64_compute_nogc_fns(lfuncs), nhr]
    } else {
        None
    };
    let smir = xa_dump_air_mir_fns_loop(lfuncs, fn_lbl_map, data_map, cmod0b, facts, (if al_truthy(&(production_p)) { xa_be_x64_ipra_init(lfuncs, nhr) } else { None }), cons("(\n", None));
    let mode_str = (if al_truthy(&(m4b_p)) { (if al_truthy(&(o2)) { "\"air-m4b-o2\"" } else { "\"air-m4b\"" }) } else { (if al_truthy(&(o2)) { "\"air-o2\"" } else { "\"air\"" }) });
    vec![
        xa_cat5("(", xa_be_x64_mir_dump_root(), " ", mode_str, "\n"),
        sh,
        "\n",
        sl,
        "\n",
        smir,
        xa_be_x64_mir_dump_rt_air(lmod),
        ")\n"
    ]
}

/// Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string.
// !caps: (!jit !io !try)
pub fn xa_dump_air_mir_sexp_core(forms: Val, m4b_p: Val, o2: Val) -> Val {
    let cs = xa_dump_air_mir_sexp_chunks(forms, m4b_p, o2);
    xa_cat5(
        xa_cat3(nth(0, cs), nth(1, cs), nth(2, cs)),
        nth(3, cs),
        nth(4, cs),
        nth(5, cs),
        concat(nth(6, cs), nth(7, cs))
    )
}

/// Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`).
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_mir_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, None, None))
}

/// Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_mir_o2_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, None, true))
}

/// Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_m4b_mir_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, true, None))
}

/// Dump the shaken M4b -O2 path for independent production AIR/MIR checks.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_m4b_mir_o2_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, true, true))
}

/// Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression.
pub fn xa_dump_air_a64_inst(ins: Val) -> Val {
    let op = head(ins);
    let args = tail(ins);
    if args.is_none() {
        xa_cat3("(", op.to_string(), ")\n")
    } else {
        xa_ir_sexp_args_loop(args, cons(op.to_string(), cons("(", None)))
    }
}

/// Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body.
pub fn xa_dump_air_a64_insts_loop(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        xa_dump_air_a64_insts_loop(tail(insts), cons(xa_dump_air_a64_inst(head(insts)), acc))
    }
}

/// Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list.
pub fn xa_dump_air_a64_insts(insts: Val) -> Val {
    if insts.is_none() {
        "()"
    } else {
        xa_dump_air_a64_insts_loop(insts, cons("(\n", None))
    }
}

/// Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
/// serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
pub fn xa_dump_air_a64_fns_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, target: Val, sv_m: Val, nhr: Val, acc: Val) -> Val {
    if funcs.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        let afn = head(funcs);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = xa_be_a64_compile_fn_with_tgt_sv_nhr(afn, fn_lbl_map, data_map, cmod, None, true, target, sv_m, nhr);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_cmod = nth(1, payload);
            let meta = nth(2, payload);
            let n_gc_slots = nth(1, meta);
            let tot_bytes = nth(2, meta);
            let noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard");
            let flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
            let jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new(), None);
            let entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", n_gc_slots.to_string(), " "),
                tot_bytes.to_string(),
                (if al_truthy(&(noguard_p)) { " t\n" } else { " nil\n" }),
                xa_dump_air_a64_insts(ir_list),
                xa_cat4(
                    " ",
                    xa_dump_air_mir_jtbls_sexp(jtbls),
                    xa_be_a64_mir_dump_ev_data(afn, ir_list, xa_cmod_xcmdata(new_cmod)),
                    ")\n"
                )
            );
            xa_dump_air_a64_fns_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, target, sv_m, nhr, cons(entry, acc))
        }
    }
}

/// Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
/// xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
/// `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
pub fn xa_dump_air_a64_fns_ev_loop(funcs: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, target: Val, sv_m: Val, nhr: Val, acc: Val, fns: Val) -> Val {
    if funcs.is_none() {
        cons(acc, reverse(fns))
    } else {
        let afn = head(funcs);
        let old_data = xa_cmod_xcmdata(cmod);
        let res = xa_be_a64_compile_fn_ev(afn, fn_lbl_map, data_map, cmod, target, sv_m, nhr);
        if al_truthy(&(xa_air_err_p(res))) {
            panic!("{}", tail(res));
        } else {
            let payload = tail(res);
            let ir_list = nth(0, payload);
            let new_cmod = nth(1, payload);
            let flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map);
            let jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, HashMap::new(), None);
            let entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", (nth(1, nth(2, payload))).to_string(), " "),
                (nth(2, nth(2, payload))).to_string(),
                if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard"))) {
                    " t\n"
                } else {
                    " nil\n"
                },
                xa_dump_air_a64_insts(ir_list),
                xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jtbls), nth(3, payload), ")\n")
            );
            xa_dump_air_a64_fns_ev_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, target, sv_m, nhr, cons(entry, acc), cons(nth(4, payload), fns))
        }
    }
}

/// Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
/// `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
/// chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
// !caps: (!jit !io !try)
pub fn xa_dump_air_a64_mir_sexp_core(forms: Val, o2: Val) -> Val {
    let cmod0 = xa_air_prep_cmod_opts(forms, "all", true, None, true, o2, None, None, true);
    let top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0);
    let fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn);
    let lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, vec!["module", true, None]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let lmod = xa_air_opt_compile_hmod(None, hmod);
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0);
    let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0);
    let sv_m = xa_be_a64_compute_sv_lbls(lfuncs, fn_lbl_map);
    let sh = xa_air_print_mod(hmod);
    let er = xa_dump_air_a64_fns_ev_loop(lfuncs, fn_lbl_map, data_map, cmod0b, xa_air_ra_target_a64(), sv_m, xa_be_a64_user_nhr_fns(lfuncs, cmod0b), None, None);
    let sl = xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), tail(er), xa_air_mod_attrs(lmod)));
    let mode_str = (if al_truthy(&(o2)) { "\"a64-o2\"" } else { "\"a64\"" });
    cons(
        xa_cat5("(", xa_be_a64_mir_dump_root(), " ", mode_str, "\n"),
        cons(sh, cons("\n", cons(sl, cons("\n(\n", reverse(cons("))\n", head(er)))))))
    )
}

/// Write the dump text chunks `chunks` to `out-path` in order.
// !caps: (!fs-rw !io !try)
pub fn xa_dump_air_a64_write(out_path: Val, chunks: Val) -> Val {
    let _w = write_file(out_path, "");
    xa_dump_air_a64_append(out_path, chunks)
}

/// Append each chunk of `chunks` to `out-path`, returning "OK".
// !caps: (!fs-rw !io !try)
pub fn xa_dump_air_a64_append(out_path: Val, chunks: Val) -> Val {
    if chunks.is_none() {
        "OK"
    } else {
        let _a = append_file(out_path, head(chunks));
        xa_dump_air_a64_append(out_path, tail(chunks))
    }
}

/// Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`).
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_a64_mir_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, None))
}

/// Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_a64_mir_o2_to(forms: Val, out_path: Val) -> Val {
    xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, true))
}

/// Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list.
pub fn xa_dump_air_a64_s_lbls(routines: Val, m: Val) -> Val {
    if routines.is_none() {
        m
    } else {
        let hdr = xa_air_rt_parse_routine_hdr(head(routines));
        let nm = nth(0, hdr);
        let arity = xa_list_len(nth(1, hdr));
        xa_dump_air_a64_s_lbls(tail(routines), xa_sb_put(nm, vec![nm, None, arity], m))
    }
}

/// Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR.
// !caps: (!fs-rw !jit !io !try)
pub fn xa_dump_air_a64_s_mir_to(s_forms: Val, out_path: Val) -> Val {
    let routines = xa_air_rt_s_expand_mod(s_forms);
    let m0 = xa_air_rt_lower_mod("alien_s_a64", routines, "aarch64");
    let opt = xa_air_opt_l_mod(m0);
    let lmod = (if al_truthy(&(xa_air_err_p(opt))) { panic!("{}", tail(opt)) } else { tail(opt) });
    let vr = xa_air_verify_mod_opts(lmod, true);
    let _chk = (if head(vr).is_none() { panic!("{}", xa_air_drv_join_errs(nth(1, vr), "")) } else { true });
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_dump_air_a64_s_lbls(routines, HashMap::new());
    let smir = xa_dump_air_a64_fns_loop(lfuncs, fn_lbl_map, HashMap::new(), xa_cmod_new(), xa_air_ra_target_a64(), None, None, cons("(\n", None));
    let src = xa_cat3(xa_be_a64_mir_dump_head("a64-alien-s", None, lmod), smir, ")\n");
    let _ = write_file(out_path, src);
    "OK"
}

/// AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
/// selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
pub fn xa_w13_st_src(variant: Val) -> Val {
    concat("(air-module w13st (attrs privileged)\n", "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n", "    (attrs (effects read write) noguard", xa_w13_st_fn_attrs(variant), ")\n", "    (block b0 ((p ptr) (h i64) (x f32))\n", "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n", "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n", "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n", if (variant == 3) {
        "      (= (d (vec i32 4)) (v.sdot acc a b))\n"
    } else {
        "      (= (d (vec i32 4)) (v.sdot acc a a))\n"
    }, "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n", "      (= (n (vec i16 8)) (v.f16.narrow w w))\n", "      (v.store (type (vec i32 4)) p (i 48) d)\n", "      (v.store (type (vec i16 8)) p (i 64) n)\n", "      (= (s f32) (l.f16.widen h))\n", "      (= (r i64) (l.f16.narrow s)", xa_w13_st_ret_line(variant), ")\n", "      (ret r))))\n")
}

/// Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
/// 8: `wproof-body`), else none.
pub fn xa_w13_st_fn_attrs(variant: Val) -> Val {
    if (variant == 2) {
        " h-final"
    } else if (variant == 6) {
        " (h-final)"
    } else if (variant == 7) {
        " fpre"
    } else if (variant == 8) {
        " wproof-body"
    } else {
        ""
    }
}

/// Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`).
pub fn xa_w13_st_ret_line(variant: Val) -> Val {
    if (variant == 1) {
        " (abi (raw-mv))"
    } else if (variant == 4) {
        " (attr wproof (1))"
    } else if (variant == 5) {
        " (attr fma3 t)"
    } else {
        ""
    }
}

/// Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`.
pub fn xa_w13_st_reject_checks(cases: Val, bad: Val) -> Val {
    if cases.is_none() {
        bad
    } else {
        let c = head(cases);
        let p = xa_air_parse_str(xa_w13_st_src(nth(0, c)));
        xa_w13_st_reject_checks(tail(cases), if (al_truthy(&(xa_air_err_p(p))) && al_truthy(&(xa_w13_st_has_p(tail(p).to_string(), nth(1, c))))) {
            bad
        } else {
            cons(nth(2, c), bad)
        })
    }
}

/// Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`.
pub fn xa_w13_st_air_checks(bad: Val) -> Val {
    let ops = vec![
        cons("v.sdot", 3),
        cons("v.f16.widen", 2),
        cons("v.f16.narrow", 2),
        cons("l.f16.widen", 1),
        cons("l.f16.narrow", 1)
    ];
    let b0 = (if al_truthy(&(xa_w13_st_ops_ok_p(ops))) { bad } else { cons(sym("op-table"), bad) });
    let good = vec![vec!["len-lin", 3], vec!["len-lin", -4, vec![2, "n"], vec![1, "m"]], vec!["shape", "pt"]];
    let badf = vec![
        vec!["len-lin", -1],
        vec!["len-lin", 1099511627776],
        vec!["len-lin", 0, vec![0, "n"]],
        vec!["len-lin", 0, vec![1, "a"], vec![1, "b"], vec![1, "c"], vec![1, "d"], vec![1, "e"]],
        vec!["shape", ""]
    ];
    let b1 = if (al_truthy(&(xa_w13_st_all_p(good, true))) && al_truthy(&(xa_w13_st_all_p(badf, None)))) {
        b0
    } else {
        cons(sym("fact-schema"), b0)
    };
    let b2 = if (al_truthy(&(xa_air_fact_dyn_p(vec!["shape", "pt"]))) &&
            (!(al_truthy(&(xa_air_fact_dyn_p(vec!["len-lin", 3]))))) &&
            al_truthy(&(xa_air_fact_peer_p(vec!["len-lin", 0, vec![1, "n"]]))) &&
            (!(al_truthy(&(xa_air_fact_peer_p(vec!["len-lin", 3])))))) {
        b1
    } else {
        cons(sym("fact-dyn-peer"), b1)
    };
    let p0 = xa_air_parse_str(xa_w13_st_src(0));
    let b3 = if (al_truthy(&(head(p0))) && al_truthy(&(head(xa_air_verify_mod_opts(tail(p0), true))))) {
        b2
    } else {
        cons(sym("clean-fixture"), b2)
    };
    let b5 = xa_w13_st_reject_checks(vec![
        vec![1, "reserved (abi ...) clause", sym("abi-clause")],
        vec![2, "reserved (h-final ...) clause", sym("h-final")],
        vec![4, "reserved attr key wproof", sym("attr-wproof")],
        vec![5, "reserved attr key fma3", sym("attr-fma3")],
        vec![6, "reserved (h-final ...) clause", sym("h-final-list")],
        vec![7, "reserved (fpre ...) clause", sym("fpre-atom")],
        vec![8, "reserved (wproof-body ...) clause", sym("wproof-body-atom")]
    ], b3);
    let p3 = xa_air_parse_str(xa_w13_st_src(3));
    if (al_truthy(&(head(p3))) && (!(al_truthy(&(head(xa_air_verify_mod_opts(tail(p3), true))))))) {
        b5
    } else {
        cons(sym("sdot-typing"), b5)
    }
}

/// True when every reserved op of `ops` has its op-table arity.
pub fn xa_w13_st_ops_ok_p(ops: Val) -> Val {
    if ops.is_none() {
        true
    } else if al_truthy(&({
        let oi = xa_air_op_info(head(head(ops)));
        (pairp(oi) && (nth(2, oi) == tail(head(ops))))
    })) {
        xa_w13_st_ops_ok_p(tail(ops))
    } else {
        None
    }
}

/// True when every fact of `fs` has validity `want`.
pub fn xa_w13_st_all_p(fs: Val, want: Val) -> Val {
    if fs.is_none() {
        true
    } else if al_eq((!xa_air_fact_valid_p(head(fs)).is_none()), want) {
        xa_w13_st_all_p(tail(fs), want)
    } else {
        None
    }
}

/// True when `s` contains `needle`.
pub fn xa_w13_st_has_p(s: String, needle: String) -> bool {
    (string_find(s, needle, 0) >= 0)
}

/// True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs).
// !caps: (!try)
pub fn xa_w13_st_raises_p(f: Val, needle: String) -> Val {
    let r = xa_try(f);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        xa_w13_st_has_p((al_at(r, 1)).to_string(), needle)
    } else {
        None
    }
}

/// Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer.
pub fn xa_w13_st_mir_forms_p(forms: Val) -> Val {
    if forms.is_none() {
        true
    } else {
        let ins = head(forms);
        if (xa_be_x64_chk_one_inst(ins, 0, None)).is_none() {
            if (xa_inst_size(ins, 0) > 0) {
                if pairp(xa_enc_inst_raw(ins, 0, HashMap::new(), None)) {
                    (if (xa_gas_inst(ins).len() > 0) { xa_w13_st_mir_forms_p(tail(forms)) } else { None })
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

/// Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture.
// !caps: (!io !try)
pub fn xa_w13_st_be_checks(bad: Val) -> Val {
    let b2 = if ((xa_op_id("vfnmadd231sd-xxx") == 215) &&
            (xa_op_id("pmaddwd-xx") == 217) &&
            (xa_op_id("shufps-xxi") == 221) &&
            (xa_op_id("cmpps-xxi") == 223) &&
            (xa_op_id("vcvtps2ph-xxi") == 226)) {
        bad
    } else {
        cons(sym("mir-names"), bad)
    };
    let forms = vec![
        vec![215, 15, 8, 2],
        vec![216, 2, 9, 12],
        vec![217, 10, 1],
        vec![218, 11, 3],
        vec![219, 2, 12],
        vec![220, 13, 8],
        vec![221, 0, 15, 221],
        vec![222, 15, 14],
        vec![223, 8, 9, 3],
        vec![224, 9, 15],
        vec![225, 10, 2],
        vec![226, 15, 8, 0]
    ];
    let b3 = if (al_truthy(&(xa_w13_st_mir_forms_p(forms))) &&
            pairp(xa_be_x64_chk_one_inst(vec![215, 0, 1], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![217, 0, 16], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![220, 0, 256], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![221, 0, 1, -1], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![223, 0, 1, 3, 4], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(cons(225, cons(0, 1)), 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![226, 0, 1, 1], 0, None)) &&
            pairp(xa_be_x64_chk_one_inst(vec![999, 0, 1], 0, None))) {
        b2
    } else {
        cons(sym("mir-shapes"), b2)
    };
    let b4 = if (al_truthy(&(xa_w13_st_raises_p((|| {
                xa_inst_size(vec![999, 0, 1], 0)
            }), "Unknown x86-64 MIR opcode: 999"))) &&
            al_truthy(&(xa_w13_st_raises_p((|| {
                xa_enc_inst_raw(vec![999, 0, 1, 0], 0, HashMap::new(), None)
            }), "Unknown x86-64 MIR opcode"))) &&
            al_truthy(&(xa_w13_st_raises_p((|| {
                xa_enc_inst_raw(vec![146, 0, 1], 0, HashMap::new(), None)
            }), "Unknown x86-64 MIR opcode"))) &&
            al_truthy(&(xa_w13_st_raises_p((|| {
                xa_enc_inst_raw(vec![-1, 0], 0, HashMap::new(), None)
            }), "Unknown x86-64 MIR opcode"))) &&
            al_truthy(&(xa_w13_st_raises_p((|| {
                xa_gas_inst(vec![999, 0, 1, 2])
            }), "Unknown x86-64 MIR opcode"))) &&
            (xa_inst_size(vec![66, 1], 0) == 3) &&
            (xa_enc_chunks_len(xa_enc_inst_raw(vec![66, 1], 0, HashMap::new(), None), 0) == 3) &&
            (xa_gas_inst(vec![37, 1, 2]) == "  imul rcx, rdx\n")) {
        b3
    } else {
        cons(sym("mir-unknown"), b3)
    };
    xa_w13_st_hook_checks(xa_w13_st_layout_checks(b4))
}

/// Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`.
pub fn xa_w13_st_layout_checks(bad: Val) -> Val {
    let a64 = xa_air_ra_target_a64();
    let x64 = xa_air_ra_target_x64();
    let reps = vec![
        "val",
        "f64",
        "i64",
        "simd",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "simd",
        "f64",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val"
    ];
    let la = xa_air_int_arg_layout(a64, sym("legacy"), reps, vec!["val", "f64", "i64"]);
    let lx = xa_air_int_arg_layout(x64, sym("raw-f64-v2"), reps, vec!["val", "val", "val", "val", "val", "f64"]);
    let ok = if (xa_air_int_arg_slot(la, 0) == vec![sym("gpr"), 0]) {
        if (xa_air_int_arg_slot(la, 1) == vec![sym("fp"), "d0"]) {
            if (xa_air_int_arg_slot(la, 3) == vec![sym("fp"), "d1"]) {
                if (xa_air_int_arg_slot(la, 9) == vec![sym("fp"), "d7"]) {
                    if (xa_air_int_arg_slot(la, 10) == vec![sym("extra"), 0, sym("simd")]) {
                        if (xa_air_int_arg_slot(la, 11) == vec![sym("extra"), 2, sym("fp")]) {
                            if (xa_air_int_arg_slot(la, 17) == vec![sym("gpr"), 7]) {
                                if (xa_air_int_arg_slot(la, 18) == vec![sym("extra"), 3, sym("gpr")]) {
                                    if (xa_air_int_arg_slot(lx, 16) == vec![sym("extra"), 3, sym("gpr")]) {
                                        if (xa_air_int_arg_slot(lx, 18) == vec![sym("extra"), 5, sym("gpr")]) {
                                            if (xa_air_int_ret_slot(la, 1) == vec![sym("fp"), "d0"]) {
                                                if (xa_air_int_ret_slot(la, 2) == vec![sym("gpr"), "x1"]) {
                                                    if (xa_air_int_ret_slot(lx, 4) == vec![sym("mv-root"), 0]) {
                                                        if (xa_air_int_ret_slot(lx, 5) == vec![sym("fp"), "xmm0"]) {
                                                            if al_truthy(&(xa_air_int_fp_arg_reg_p(None, 7))) {
                                                                if (!(al_truthy(&(xa_air_int_fp_arg_reg_p(None, 8))))) {
                                                                    if al_truthy(&(xa_air_int_fp_arg_reg_p(la, 7))) {
                                                                        (
                                                                            (!(al_truthy(&(xa_air_int_fp_ret_reg_p(la, 8))))) &&
                                                                            (xa_air_int_call_layout(None, a64)).is_none()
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
        } else {
            None
        }
    } else {
        None
    };
    if al_truthy(&(ok)) {
        bad
    } else {
        cons(sym("legacy-layout"), bad)
    }
}

/// Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
/// slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
// !caps: (!io !try)
pub fn xa_w13_st_hook_checks(bad: Val) -> Val {
    let a64 = xa_air_ra_target_a64();
    let fn_ = head(xa_air_mod_funcs(tail(xa_air_parse_str(xa_w13_st_src(0)))));
    let fl = xa_air_int_fn_layout(fn_, a64);
    let w7 = xa_air_int_arg_layout(
        xa_air_ra_target_win64(),
        sym("legacy"),
        vec!["f64", "f64", "f64", "f64", "f64", "f64", "f64"],
        None
    );
    let fr26 = xa_air_list_to_vec(cons(sym("x64-frame"), xa_w13_st_nils(25, None)));
    let frs = xa_be_x64_fr_with_scratch(fr26, xa_air_ra_target_x64());
    let ok = (
        (xa_air_int_arg_slot(fl, 0) == vec![sym("gpr"), 0]) &&
        (
            (xa_air_int_arg_slot(fl, 2) == vec![sym("fp"), "d0"]) &&
            (
                (xa_air_int_ret_slot(fl, 0) == vec![sym("gpr"), "x0"]) &&
                (
                    (xa_air_int_fn_layout(fn_, None)).is_none() &&
                    (
                        al_eq(xa_air_int_term_layout(None, "ret", fl, a64), fl) &&
                        (
                            (xa_air_int_term_layout(None, "tailcall.rt", fl, a64)).is_none() &&
                            (
                                (xa_air_int_arg_slot(w7, 5) == vec![sym("fp"), "xmm5"]) &&
                                (
                                    (xa_air_int_arg_slot(w7, 6) == vec![sym("extra"), 0, sym("fp")]) &&
                                    (
                                        (xa_be_x64_fr_tier2_out_bytes(fr26) == 0) &&
                                        (
                                            (frs.len() == 29) &&
                                            (
                                                (frs[27] == 0) &&
                                                (
                                                    (xa_be_a64_fr_tier2_out_bytes(fr26) == 0) &&
                                                    (
                                                        (xa_cmod_fp_contract_key(xa_xao_cmod_fp_contract(xa_cmod_new())) == "") &&
                                                        (
                                                            (xa_nth_safe(11, xa_xao_cflags_put11(vec![1, 2], 0, "fp-contract=fast", None)) == "fp-contract=fast") &&
                                                            (
                                                                (xa_xao_abi_desc_emit(None, None, true, "obj") == "obj") &&
                                                                (xa_xao_abi_entry_stale_rebuild(vec![1, 2]) == vec![1, 2])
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
                )
            )
        )
    );
    xa_w13_st_cflags_checks((if al_truthy(&(ok)) { bad } else { cons(sym("hook-plumbing"), bad) }))
}

/// Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
/// strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
pub fn xa_w13_st_cflags_checks(bad: Val) -> Val {
    let fk = "fp-contract=fast";
    let cf = xa_xao_cflags_put11(None, 0, fk, None);
    let mf = xa_cmod_set_cflags(xa_cmod_new(), cf);
    let ma = xa_cmod_with_acr_preempt(xa_cmod_new());
    let ok = if (xa_cmod_fp_contract_key(xa_scan_record_declared_retcnt("f", true, sym("f64"), mf)) == fk) {
        if (xa_cmod_fp_contract_key(xa_scan_record_pending_contract("f", vec![None, None], mf)) == fk) {
            if al_truthy(&(xa_cmod_acr_preempt_p(xa_scan_record_declared_retcnt("f", true, sym("f64"), ma)))) {
                if al_truthy(&(xa_cmod_acr_preempt_p(xa_scan_record_pending_contract("f", vec![None, None], ma)))) {
                    (
                        (xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, true, None))) == fk) &&
                        (
                            (xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, None, true))) == fk) &&
                            (
                                (xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_mt(cf, vec![None]))) == fk) &&
                                (
                                    (xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_drop_strict(cf))) == fk) &&
                                    (
                                        (xa_cmod_fp_contract_key(xa_cmod_with_acr_preempt(mf)) == fk) &&
                                        (
                                            (xa_list_len(xa_cflags_with_tc(None, true, None)) == 7) &&
                                            (xa_list_len(xa_cflags_drop_strict(vec![1, 2])) == 8)
                                        )
                                    )
                                )
                            )
                        )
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
    } else {
        None
    };
    if al_truthy(&(ok)) {
        bad
    } else {
        cons(sym("cflags-slot11"), bad)
    }
}

/// `acc` with `n` nil elements prepended.
pub fn xa_w13_st_nils(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_w13_st_nils(al_wrap((n - 1)), cons(None, acc))
    }
}

/// W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
/// opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
/// Returns t or raises with the failing labels.
// !caps: (!io !try)
pub fn xa_w13_scaffold_selftest() -> Val {
    let bad = xa_w13_st_be_checks(xa_w13_st_air_checks(None));
    if bad.is_none() {
        true
    } else {
        panic!("{}", concat("W13-0 scaffold selftest failed: ", format_sexp(reverse(bad))));
    }
}

/// Push every element of `xs` onto `stk` without reversing (order-independent reachability walk).
// local
fn xa_air_shake_push_all(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_shake_push_all(tail(xs), cons(head(xs), stk))
    } else {
        stk
    }
}

/// Push `case` clause bodies onto `stk`, skipping datum keys.
// local
fn xa_air_shake_push_case(cls: Val, stk: Val) -> Val {
    if pairp(cls) {
        let cl = head(cls);
        xa_air_shake_push_case(tail(cls), (if pairp(cl) { xa_air_shake_push_all(tail(cl), stk) } else { stk }))
    } else {
        stk
    }
}

/// Push `cond` clause forms onto `stk`.
// local
fn xa_air_shake_push_cond(cls: Val, stk: Val) -> Val {
    if pairp(cls) {
        let cl = head(cls);
        xa_air_shake_push_cond(tail(cls), (if pairp(cl) { xa_air_shake_push_all(cl, stk) } else { stk }))
    } else {
        stk
    }
}

/// Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`.
// local
fn xa_air_shake_push_let_rhss(bnds: Val, stk: Val) -> Val {
    if pairp(bnds) {
        let b = head(bnds);
        xa_air_shake_push_let_rhss(tail(bnds), (if (pairp(b) && pairp(tail(b))) { cons(nth(1, b), stk) } else { stk }))
    } else {
        stk
    }
}

/// Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
/// undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
// local
// !unique: vis: !map, seen: !map
fn xa_air_shake_scan_u(stk: Val, work: Val, funs: Val, vis: HashMap<Val, Val>, seen: HashMap<Val, Val>, stop_at: i64) -> Val {
    if stk.is_none() {
        xa_air_shake_bfs_u(work, funs, vis, seen, stop_at)
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            if (expr.is_none() || seen.contains_key(expr)) {
                xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
            } else {
                let nm = symbol_to_string(expr);
                let ns: HashMap<Val, Val> = map_put(seen, expr, true); // !unique
                if (al_truthy(&(xa_sb_has_p(nm, funs))) && (!vis.contains_key(nm))) {
                    xa_air_shake_scan_u(rem, cons(nm, work), funs, map_put(vis, nm, true), ns, stop_at)
                } else {
                    xa_air_shake_scan_u(rem, work, funs, vis, ns, stop_at)
                }
            }
        } else if (!pairp(expr)) {
            xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if (!symbolp(hd)) {
                xa_air_shake_scan_u(xa_air_shake_push_all(expr, rem), work, funs, vis, seen, stop_at)
            } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
                xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
            } else if (al_eq(hd, sym("__xa_ffi_cb")) && pairp(args) && stringp(head(args))) {
                let nm = head(args);
                if (al_truthy(&(xa_sb_has_p(nm, funs))) && (!vis.contains_key(nm))) {
                    xa_air_shake_scan_u(rem, cons(nm, work), funs, map_put(vis, nm, true), seen, stop_at)
                } else {
                    xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
                }
            } else if al_eq(hd, sym("__xa_uniq")) {
                xa_air_shake_scan_u((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }), work, funs, vis, seen, stop_at)
            } else if al_eq(hd, sym("case")) {
                xa_air_shake_scan_u(cons(head(args), xa_air_shake_push_case(tail(args), rem)), work, funs, vis, seen, stop_at)
            } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) {
                xa_air_shake_scan_u(xa_air_shake_push_all(tail(args), xa_air_shake_push_let_rhss(head(args), rem)), work, funs, vis, seen, stop_at)
            } else if al_eq(hd, sym("mv-let")) {
                xa_air_shake_scan_u(xa_air_shake_push_all(tail(args), rem), work, funs, vis, seen, stop_at)
            } else if al_eq(hd, sym("lambda")) {
                xa_air_shake_scan_u(xa_air_shake_push_all(nth(4, xa_parse_lambda_hdr(args)), rem), work, funs, vis, seen, stop_at)
            } else if al_eq(hd, sym("cond")) {
                xa_air_shake_scan_u(xa_air_shake_push_cond(args, rem), work, funs, vis, seen, stop_at)
            } else {
                let s1 = xa_air_shake_push_all(args, rem);
                if (hd.is_none() || seen.contains_key(hd)) {
                    xa_air_shake_scan_u(s1, work, funs, vis, seen, stop_at)
                } else {
                    let nm = symbol_to_string(hd);
                    let ns: HashMap<Val, Val> = map_put(seen, hd, true); // !unique
                    if (al_truthy(&(xa_sb_has_p(nm, funs))) && (!vis.contains_key(nm))) {
                        xa_air_shake_scan_u(s1, cons(nm, work), funs, map_put(vis, nm, true), ns, stop_at)
                    } else {
                        xa_air_shake_scan_u(s1, work, funs, vis, ns, stop_at)
                    }
                }
            }
        }
    }
}

/// Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`.
// local
// !unique: vis: !map
fn xa_air_shake_seed2_u(names1: Val, names2: Val, tops: Val, funs: Val, vis: HashMap<Val, Val>, work: Val, stop_at: i64) -> Val {
    if pairp(names1) {
        let nm = head(names1);
        if (al_truthy(&(xa_sb_has_p(nm, funs))) && (!vis.contains_key(nm))) {
            xa_air_shake_seed2_u(tail(names1), names2, tops, funs, map_put(vis, nm, true), cons(nm, work), stop_at)
        } else {
            xa_air_shake_seed2_u(tail(names1), names2, tops, funs, vis, work, stop_at)
        }
    } else if pairp(names2) {
        let nm = head(names2);
        if (al_truthy(&(xa_sb_has_p(nm, funs))) && (!vis.contains_key(nm))) {
            xa_air_shake_seed2_u(None, tail(names2), tops, funs, map_put(vis, nm, true), cons(nm, work), stop_at)
        } else {
            xa_air_shake_seed2_u(None, tail(names2), tops, funs, vis, work, stop_at)
        }
    } else {
        xa_air_shake_scan_u(tops, work, funs, vis, HashMap::new(), stop_at)
    }
}

/// BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`).
// local
// !unique: vis: !map, seen: !map
fn xa_air_shake_bfs_u(work: Val, funs: Val, vis: HashMap<Val, Val>, seen: HashMap<Val, Val>, stop_at: i64) -> Val {
    if ((stop_at > 0) && (vis.len() == stop_at)) {
        None
    } else if work.is_none() {
        vis
    } else {
        let frec = xa_sb_get_val(head(work), funs);
        if frec.is_none() {
            xa_air_shake_bfs_u(tail(work), funs, vis, seen, stop_at)
        } else {
            xa_air_shake_scan_u(nth(3, frec), tail(work), funs, vis, seen, stop_at)
        }
    }
}

/// Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner.
// local
fn xa_air_shake_finish_u(mod_: Val, roots: Val, std_roots: Val) -> Val {
    let funs = xa_cmod_xcmfuns(mod_);
    if funs.is_none() {
        mod_
    } else {
        let names = xa_cmod_xcmfunord(mod_);
        let vis = xa_air_shake_seed2_u(std_roots, roots, xa_cmod_xcmtops(mod_), funs, HashMap::new(), None, funs.len());
        if vis.is_none() {
            mod_
        } else {
            let kept = xa_shake_filter_ord(names, vis, None);
            let v = tail(tail(tail(mod_)));
            xa_cmod_with_v(mod_, map_put(v, 1, kept))
        }
    }
}

