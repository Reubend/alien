// [Alien pure view (rust) | 180 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Explicit-stack symbol collector gathering all existing names in scope so SRA temporaries never collide.
pub fn xa_o2_sra_used_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xa_o2_sra_used_loop(rem, xa_avl_put(x.to_string(), true, acc))
        } else if pairp(x) {
            xa_o2_sra_used_loop(cons(head(x), cons(tail(x), rem)), acc)
        } else {
            xa_o2_sra_used_loop(rem, acc)
        }
    }
}

/// Initializes the collision-avoidance symbol set for `-O2` scalar replacement of aggregates (SRA).
pub fn xa_o2_sra_used_init(exprs: Val, bnds: Val, kept: Val) -> Val {
    xa_o2_sra_used_loop(vec![exprs, bnds, kept], None)
}

/// Allocates a fresh `__sra_<n>` temporary symbol disjoint from local names, functions, and globals.
pub fn xa_o2_sra_fresh_sym(ctr: Val, used: Val, eshad: Val, funs: Val, globs: Val) -> Val {
    let nm = concat("__sra_", ctr.to_string());
    if ((!((xa_sb_has_p(nm, used)).is_none())) ||
        (!((xa_sb_has_p(nm, eshad)).is_none())) ||
        (!((xa_sb_get(nm, funs)).is_none())) ||
        (!((xa_sb_get(nm, globs)).is_none())) ||
        (!((xa_sb_get(string_downcase(nm), globs)).is_none()))) {
        xa_o2_sra_fresh_sym((ctr + 1), used, eshad, funs, globs)
    } else {
        cons(string_to_symbol(nm), cons((ctr + 1), xa_avl_put(nm, true, used)))
    }
}

/// Allocates one `__sra_<n>` binding per field of a scalar-replaced `cons`, `vec`, or raw struct constructor.
pub fn xa_o2_sra_mk_syms(elems: Val, ctr: Val, used: Val, eshad: Val, funs: Val, globs: Val, syms_acc: Val, rev_bnds: Val) -> Val {
    if elems.is_none() {
        vec![reverse(syms_acc), rev_bnds, ctr, used]
    } else {
        let fr = xa_o2_sra_fresh_sym(ctr, used, eshad, funs, globs);
        let s = head(fr);
        let nctr = head(tail(fr));
        let nused = tail(tail(fr));
        xa_o2_sra_mk_syms(tail(elems), nctr, nused, eshad, funs, globs, cons(s, syms_acc), cons(vec![s, head(elems)], rev_bnds))
    }
}

/// Runs gradual type inference inside the `-O2` AST rewriter using the current `tenv`, `mset`, and `ctxinfo`.
pub fn xa_o2_rw_infer_typ(expr: Val, tenv: Val, mset: Val, ctxinfo: Val) -> Val {
    let typtbl = nth(3, ctxinfo);
    let ftypes = (if typtbl.is_none() { None } else { head(typtbl) });
    let stypes = (if typtbl.is_none() { None } else { head(tail(typtbl)) });
    xa_typ_infer_val(
        expr,
        tenv,
        vec![nth(0, ctxinfo), ftypes, stypes, mset, sym("sound"), nth(1, ctxinfo)]
    )
}

/// Verifies every field expression of a raw-f64/raw-i64 struct has the exact required element type before
/// SRA eliminates its tag check.
pub fn xa_o2_sra_all_typ_p(es: Val, want: Val, tenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if es.is_none() {
        true
    } else if (xa_o2_rw_infer_typ(head(es), tenv, mset, ctxinfo) == want) {
        xa_o2_sra_all_typ_p(tail(es), want, tenv, mset, ctxinfo)
    } else {
        None
    }
}

/// Verifies slot 0 of a raw struct constructor is a constant quoted symbol or symbol before SRA.
pub fn xa_o2_sra_tag_const_p(e: Val) -> Val {
    ((!xa_o2_eq_sym_q(e).is_none()) || symbolp(e))
}

/// Recognizes an SRA-eligible constructor RHS (`cons`, `vec`, or type-verified raw-f64/raw-i64 struct) and
/// returns its layout spec.
pub fn xa_o2_sra_rhs_spec(rhs: Val, shad: Val, rhs_tenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if (pairp(rhs).is_none() || symbolp(head(rhs)).is_none()) {
        None
    } else {
        let hn = head(rhs).to_string();
        let args = tail(rhs);
        if (!((xa_o2_shadowed_p(hn, shad)).is_none())) {
            None
        } else if ((hn == "cons") && (xa_list_len(args) == 2)) {
            vec![sym("cons"), 0, 2, args]
        } else if (hn == "vec") {
            vec![sym("vec"), 0, xa_list_len(args), args]
        } else if (hn == "__xa_raw_f64_struct") {
            let nlen = xa_list_len(args);
            if ((nlen >= 2) &&
                (nlen <= 7) &&
                al_truthy(&(xa_o2_sra_tag_const_p(head(args)))) &&
                al_truthy(&(xa_o2_sra_all_typ_p(tail(args), "f64", rhs_tenv, mset, ctxinfo)))) {
                vec![sym("__xa_raw_f64_struct"), 0, nlen, args]
            } else {
                None
            }
        } else if (hn == "__xa_raw_i64_struct") {
            let nlen = xa_list_len(args);
            if ((nlen >= 2) &&
                (nlen <= 7) &&
                al_truthy(&(xa_o2_sra_tag_const_p(head(args)))) &&
                al_truthy(&(xa_o2_sra_all_typ_p(tail(args), 1, rhs_tenv, mset, ctxinfo)))) {
                vec![sym("__xa_raw_i64_struct"), 0, nlen, args]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Checks whether a consumer call on an SRA candidate is a statically in-bounds field read, length, or type predicate.
pub fn xa_o2_sra_valid_read_p(kind: Val, minidx: Val, n: Val, elems_or_cnt: Val, hn: Val, args: Val, argc: Val) -> Val {
    if al_eq(kind, sym("cons")) {
        (
            (argc == 1) &&
            ((hn == "car") || ((hn == "cdr") || ((hn == "pairp") || ((hn == "null") || (hn == "not")))))
        )
    } else if ((argc == 1) && ((hn == "vecp") || (hn == "null") || (hn == "not"))) {
        true
    } else if ((argc == 1) && ((hn == "vec-len") || (hn == "len"))) {
        true
    } else if ((argc == 2) && ((hn == "vec-ref") || (hn == "at"))) {
        let ci = nth(1, args);
        (numberp(ci) && ((ci >= minidx) && (ci < elems_or_cnt)))
    } else {
        if (argc == 2) {
            if ((al_eq(kind, sym("__xa_raw_f64_struct")) && (hn == "__xa_raw_f64_ref")) ||
                    (al_eq(kind, sym("__xa_raw_i64_struct")) && (hn == "__xa_raw_i64_ref"))) {
                {
                    let ci = nth(1, args);
                    (numberp(ci) && ((ci >= 1) && (ci < elems_or_cnt)))
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Pushes expressions with `(imm-shad op-shad in-lam)` onto the `-O2` SRA non-escape verifier stack.
pub fn xa_o2_sra_push_check(es: Val, imm: Val, op: Val, in_lam: Val, stk: Val) -> Val {
    if es.is_none() {
        stk
    } else {
        xa_o2_sra_push_check(tail(es), imm, op, in_lam, cons(vec![head(es), imm, op, in_lam], stk))
    }
}

/// Queues all `cond` test and body expressions onto the SRA non-escape check stack.
pub fn xa_o2_sra_push_cond_chk(cls: Val, imm: Val, op: Val, in_lam: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_o2_sra_push_cond_chk(tail(cls), imm, op, in_lam, xa_o2_sra_push_check(cl, imm, op, in_lam, stk))
        } else {
            xa_o2_sra_push_cond_chk(tail(cls), imm, op, in_lam, stk)
        }
    }
}

/// Queues all `case` clause bodies onto the SRA non-escape check stack.
pub fn xa_o2_sra_push_case_chk(cls: Val, imm: Val, op: Val, in_lam: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        if pairp(cl) {
            xa_o2_sra_push_case_chk(tail(cls), imm, op, in_lam, xa_o2_sra_push_check(tail(cl), imm, op, in_lam, stk))
        } else {
            xa_o2_sra_push_case_chk(tail(cls), imm, op, in_lam, stk)
        }
    }
}

/// Queues `let*` initializers and body with incrementally updated shadow sets for SRA non-escape checking.
pub fn xa_o2_sra_letstar_chk(bnds: Val, body: Val, imm: Val, op: Val, in_lam: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(true, xa_o2_sra_push_check(body, imm, op, in_lam, stk))
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || symbolp(head(b0)).is_none() || pairp(tail(b0)).is_none()) {
            None
        } else {
            let bnm = head(b0).to_string();
            let nimm = xa_avl_put(bnm, true, imm);
            let nop = xa_avl_put(bnm, true, op);
            xa_o2_sra_letstar_chk(tail(bnds), body, nimm, nop, in_lam, cons(vec![nth(1, b0), imm, op, in_lam], stk))
        }
    }
}

/// Explicit-stack non-escape check proving an aggregate binding is only used in valid non-escaping reads,
/// predicates, or `if` truthiness.
pub fn xa_o2_sra_check_loop(stk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = nth(0, it);
        let imm = nth(1, it);
        let op = nth(2, it);
        let in_lam = nth(3, it);
        if symbolp(expr) {
            if ((expr.to_string() == vname) && (xa_sb_has_p(vname, imm)).is_none()) {
                None
            } else {
                xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
            }
        } else if pairp(expr).is_none() {
            xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_o2_sra_check_loop(xa_o2_sra_push_check(expr, imm, op, in_lam, rem), vname, kind, minidx, nlen)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
                } else if ((hn == vname) && (xa_sb_has_p(vname, imm)).is_none()) {
                    None
                } else if (hn == "lambda") {
                    if (pairp(args).is_none() || xa_o2_sc_all_syms_p(head(args)).is_none()) {
                        None
                    } else {
                        let nimm = xa_sym_set_add_list(head(args), imm);
                        let nop = xa_sym_set_add_list(head(args), op);
                        xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), nimm, nop, true, rem), vname, kind, minidx, nlen)
                    }
                } else if (hn == "let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        xa_o2_sc_let_bnds_ok_p(head(args)).is_none()) {
                        None
                    } else {
                        let bnds = head(args);
                        let bnames = xa_o2_let_bnd_names(bnds, None);
                        let nimm = xa_sym_set_add_list(bnames, imm);
                        let nop = xa_sym_set_add_list(bnames, op);
                        let s1 = xa_o2_sra_push_check(tail(args), nimm, nop, in_lam, rem);
                        xa_o2_sra_check_loop(xa_o2_sra_push_check(xa_o2_collect_rhss(bnds, None), imm, op, in_lam, s1), vname, kind, minidx, nlen)
                    }
                } else if (hn == "let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        let lr = xa_o2_sra_letstar_chk(head(args), tail(args), imm, op, in_lam, rem);
                        if lr.is_none() {
                            None
                        } else {
                            xa_o2_sra_check_loop(tail(lr), vname, kind, minidx, nlen)
                        }
                    }
                } else if (hn == "mv-let") {
                    if (pairp(args).is_none() ||
                        pairp(tail(args)).is_none() ||
                        pairp(tail(tail(args))).is_none() ||
                        xa_o2_sc_all_syms_p(head(args)).is_none()) {
                        None
                    } else {
                        let nimm = xa_sym_set_add_list(head(args), imm);
                        let nop = xa_sym_set_add_list(head(args), op);
                        let s1 = xa_o2_sra_push_check(tail(tail(args)), nimm, nop, in_lam, rem);
                        xa_o2_sra_check_loop(cons(vec![nth(1, args), imm, op, in_lam], s1), vname, kind, minidx, nlen)
                    }
                } else if (hn == "cond") {
                    xa_o2_sra_check_loop(xa_o2_sra_push_cond_chk(args, imm, op, in_lam, rem), vname, kind, minidx, nlen)
                } else if (hn == "case") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else {
                        xa_o2_sra_check_loop(cons(vec![head(args), imm, op, in_lam], xa_o2_sra_push_case_chk(tail(args), imm, op, in_lam, rem)), vname, kind, minidx, nlen)
                    }
                } else if (hn == "__xa_setq") {
                    if (pairp(args).is_none() || symbolp(head(args)).is_none() || pairp(tail(args)).is_none()) {
                        None
                    } else if ((head(args).to_string() == vname) && (xa_sb_has_p(vname, imm)).is_none()) {
                        None
                    } else {
                        xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), imm, op, in_lam, rem), vname, kind, minidx, nlen)
                    }
                } else {
                    let argc = xa_list_len(args);
                    if (in_lam.is_none() &&
                        (xa_sb_has_p(vname, imm)).is_none() &&
                        (hn == "if") &&
                        ((argc == 2) || (argc == 3)) &&
                        al_truthy(&(xa_o2_is_var_p(head(args), vname)))) {
                        xa_o2_sra_check_loop(xa_o2_sra_push_check(tail(args), imm, op, in_lam, rem), vname, kind, minidx, nlen)
                    } else if (in_lam.is_none() &&
                        (xa_sb_has_p(vname, imm)).is_none() &&
                        (xa_o2_shadowed_p(hn, op)).is_none() &&
                        pairp(args) &&
                        al_truthy(&(xa_o2_is_var_p(head(args), vname))) &&
                        al_truthy(&(xa_o2_sra_valid_read_p(kind, minidx, nlen, nlen, hn, args, argc)))) {
                        xa_o2_sra_check_loop(rem, vname, kind, minidx, nlen)
                    } else {
                        xa_o2_sra_check_loop(xa_o2_sra_push_check(args, imm, op, in_lam, rem), vname, kind, minidx, nlen)
                    }
                }
            }
        }
    }
}

/// Maps each SRA-eligible read (`car`/`cdr`/`vec-ref`/`len`/`pairp`/`vecp`/`null`) to its replacement scalar
/// temp or constant.
pub fn xa_o2_sra_repl_val(hn: Val, args: Val, kind: Val, nlen: Val, syms: Val) -> Val {
    if al_eq(kind, sym("cons")) {
        if (hn == "car") {
            nth(0, syms)
        } else if (hn == "cdr") {
            nth(1, syms)
        } else if (hn == "pairp") {
            vec![sym("quote"), true]
        } else {
            None
        }
    } else if (hn == "vecp") {
        vec![sym("quote"), true]
    } else if ((hn == "null") || (hn == "not")) {
        None
    } else if ((hn == "vec-len") || (hn == "len")) {
        nlen
    } else {
        nth(nth(1, args), syms)
    }
}

/// Explicit-stack list rewriter replacing reads of a scalar-replaced aggregate with scalar temps or constants.
pub fn xa_o2_sra_rw_list(xs: Val, imm: Val, op: Val, kstk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val, syms: Val) -> Val {
    if xs.is_none() {
        xa_o2_sra_rw_cont(None, kstk, vname, kind, minidx, nlen, syms)
    } else {
        xa_o2_sra_rw_eval(head(xs), imm, op, cons(vec![0, None, tail(xs), imm, op], kstk), vname, kind, minidx, nlen, syms)
    }
}

/// Explicit-stack SRA rewriter processing `case` clause bodies.
pub fn xa_o2_sra_rw_clauses(cls: Val, imm: Val, op: Val, kstk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val, syms: Val) -> Val {
    if cls.is_none() {
        xa_o2_sra_rw_cont(None, kstk, vname, kind, minidx, nlen, syms)
    } else {
        let cl0 = head(cls);
        xa_o2_sra_rw_list(tail(cl0), imm, op, cons(vec![4, None, tail(cls), head(cl0), imm, op], kstk), vname, kind, minidx, nlen, syms)
    }
}

/// Explicit-stack SRA rewriter threading shadow sets across `let*` bindings and body.
pub fn xa_o2_sra_rw_letstar(bnds: Val, body: Val, imm: Val, op: Val, kstk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val, syms: Val) -> Val {
    if bnds.is_none() {
        xa_o2_sra_rw_list(body, imm, op, cons(vec![1, vec![sym("let*"), None]], kstk), vname, kind, minidx, nlen, syms)
    } else {
        let b0 = head(bnds);
        xa_o2_sra_rw_eval(nth(1, b0), imm, op, cons(vec![2, sym("let*"), None, tail(bnds), body, head(b0), imm, op, true], kstk), vname, kind, minidx, nlen, syms)
    }
}

/// Explicit-stack SRA AST rewriter replacing field reads with `__sra_*` temps and `(if v ...)` tests with `(if 't ...)`.
pub fn xa_o2_sra_rw_eval(expr: Val, imm: Val, op: Val, kstk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val, syms: Val) -> Val {
    if pairp(expr).is_none() {
        xa_o2_sra_rw_cont(expr, kstk, vname, kind, minidx, nlen, syms)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_sra_rw_list(expr, imm, op, kstk, vname, kind, minidx, nlen, syms)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_o2_sra_rw_cont(expr, kstk, vname, kind, minidx, nlen, syms)
            } else {
                let argc = xa_list_len(args);
                if ((xa_sb_has_p(vname, imm)).is_none() &&
                    (xa_o2_shadowed_p(hn, op)).is_none() &&
                    pairp(args) &&
                    al_truthy(&(xa_o2_is_var_p(head(args), vname))) &&
                    al_truthy(&(xa_o2_sra_valid_read_p(kind, minidx, nlen, nlen, hn, args, argc)))) {
                    xa_o2_sra_rw_cont(xa_o2_sra_repl_val(hn, args, kind, nlen, syms), kstk, vname, kind, minidx, nlen, syms)
                } else if ((xa_sb_has_p(vname, imm)).is_none() &&
                    (hn == "if") &&
                    ((argc == 2) || (argc == 3)) &&
                    al_truthy(&(xa_o2_is_var_p(head(args), vname)))) {
                    xa_o2_sra_rw_list(tail(args), imm, op, cons(vec![1, vec![sym("if"), vec![sym("quote"), true]]], kstk), vname, kind, minidx, nlen, syms)
                } else if (hn == "let") {
                    let bnds = head(args);
                    if bnds.is_none() {
                        xa_o2_sra_rw_list(tail(args), imm, op, cons(vec![1, vec![hd, None]], kstk), vname, kind, minidx, nlen, syms)
                    } else {
                        let b0 = head(bnds);
                        xa_o2_sra_rw_eval(nth(1, b0), imm, op, cons(vec![2, hd, None, tail(bnds), tail(args), head(b0), imm, op, None], kstk), vname, kind, minidx, nlen, syms)
                    }
                } else if (hn == "let*") {
                    xa_o2_sra_rw_letstar(head(args), tail(args), imm, op, kstk, vname, kind, minidx, nlen, syms)
                } else if (hn == "cond") {
                    if args.is_none() {
                        xa_o2_sra_rw_cont(vec![hd], kstk, vname, kind, minidx, nlen, syms)
                    } else {
                        xa_o2_sra_rw_list(head(args), imm, op, cons(vec![3, None, tail(args), imm, op], cons(vec![1, vec![hd]], kstk)), vname, kind, minidx, nlen, syms)
                    }
                } else if (hn == "case") {
                    xa_o2_sra_rw_eval(head(args), imm, op, cons(vec![5, hd, tail(args), imm, op], kstk), vname, kind, minidx, nlen, syms)
                } else if (hn == "mv-let") {
                    let vars = head(args);
                    let nimm = xa_sym_set_add_list(vars, imm);
                    let nop = xa_sym_set_add_list(vars, op);
                    xa_o2_sra_rw_eval(nth(1, args), imm, op, cons(vec![8, vars, tail(tail(args)), nimm, nop], kstk), vname, kind, minidx, nlen, syms)
                } else if (hn == "lambda") {
                    let nimm = xa_sym_set_add_list(head(args), imm);
                    let nop = xa_sym_set_add_list(head(args), op);
                    xa_o2_sra_rw_list(tail(args), nimm, nop, cons(vec![1, vec![hd, head(args)]], kstk), vname, kind, minidx, nlen, syms)
                } else if (hn == "__xa_setq") {
                    xa_o2_sra_rw_list(tail(args), imm, op, cons(vec![1, vec![hd, head(args)]], kstk), vname, kind, minidx, nlen, syms)
                } else {
                    xa_o2_sra_rw_list(args, imm, op, cons(vec![1, vec![hd]], kstk), vname, kind, minidx, nlen, syms)
                }
            }
        }
    }
}

/// Continuation handler for `xa-o2-sra-rw-eval` rebuilding rewritten forms after scalar replacement.
pub fn xa_o2_sra_rw_cont(val: Val, kstk: Val, vname: Val, kind: Val, minidx: Val, nlen: Val, syms: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let fk = head(fr);
        if (fk == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            } else {
                xa_o2_sra_rw_eval(head(todo), nth(3, fr), nth(4, fr), cons(vec![0, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), vname, kind, minidx, nlen, syms)
            }
        } else if (fk == 1) {
            xa_o2_sra_rw_cont(xa_append_fast(nth(1, fr), val), rem, vname, kind, minidx, nlen, syms)
        } else if (fk == 2) {
            let hd = nth(1, fr);
            let vsym = nth(5, fr);
            let ndone = cons(vec![vsym, val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let cimm = nth(6, fr);
            let cop = nth(7, fr);
            let isstar = nth(8, fr);
            let bnm = (xa_mac_bnd_var(vec![vsym, None])).to_string();
            let nimm = (if al_truthy(&(isstar)) { xa_avl_put(bnm, true, cimm) } else { cimm });
            let nop = (if al_truthy(&(isstar)) { xa_avl_put(bnm, true, cop) } else { cop });
            if btodo.is_none() {
                let rbnds = reverse(ndone);
                let bnames = xa_o2_let_bnd_names(rbnds, None);
                let fimm = (if al_truthy(&(isstar)) { nimm } else { xa_sym_set_add_list(bnames, cimm) });
                let fop = (if al_truthy(&(isstar)) { nop } else { xa_sym_set_add_list(bnames, cop) });
                xa_o2_sra_rw_list(body, fimm, fop, cons(vec![1, vec![hd, rbnds]], rem), vname, kind, minidx, nlen, syms)
            } else {
                let bn = head(btodo);
                xa_o2_sra_rw_eval(nth(1, bn), nimm, nop, cons(vec![2, hd, ndone, tail(btodo), body, head(bn), nimm, nop, isstar], rem), vname, kind, minidx, nlen, syms)
            }
        } else if (fk == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            } else {
                xa_o2_sra_rw_list(head(todo), nth(3, fr), nth(4, fr), cons(vec![3, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), vname, kind, minidx, nlen, syms)
            }
        } else if (fk == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_o2_sra_rw_cont(reverse(ndone), rem, vname, kind, minidx, nlen, syms)
            } else {
                let nxt = head(todo);
                xa_o2_sra_rw_list(tail(nxt), nth(4, fr), nth(5, fr), cons(vec![4, ndone, tail(todo), head(nxt), nth(4, fr), nth(5, fr)], rem), vname, kind, minidx, nlen, syms)
            }
        } else if (fk == 5) {
            xa_o2_sra_rw_clauses(nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![1, vec![nth(1, fr), val]], rem), vname, kind, minidx, nlen, syms)
        } else {
            xa_o2_sra_rw_list(nth(2, fr), nth(3, fr), nth(4, fr), cons(vec![1, vec![sym("mv-let"), nth(1, fr), val]], rem), vname, kind, minidx, nlen, syms)
        }
    }
}

/// Attempts `-O2` SRA on a `cons`/`vec`/raw-struct binding: checks non-escape, allocates scalar temps, and
/// rewrites all reads.
pub fn xa_o2_try_sra(vname: Val, rhs: Val, scope: Val, allb: Val, kept: Val, mset: Val, globs: Val, rhs_shad: Val, body_shad: Val, rhs_tenv: Val, ctxinfo: Val) -> Val {
    if (!((xa_sb_has_p(vname, mset)).is_none())) {
        None
    } else {
        let sp = xa_o2_sra_rhs_spec(rhs, rhs_shad, rhs_tenv, mset, ctxinfo);
        if sp.is_none() {
            None
        } else {
            let kind = nth(0, sp);
            let minidx = nth(1, sp);
            let nlen = nth(2, sp);
            let elems = nth(3, sp);
            if (xa_o2_sra_check_loop(xa_o2_sra_push_check(scope, None, body_shad, None, None), vname, kind, minidx, nlen)).is_none() {
                None
            } else {
                let used = xa_o2_sra_used_init(scope, allb, kept);
                let funs = (if ctxinfo.is_none() { None } else { nth(1, ctxinfo) });
                let mk = xa_o2_sra_mk_syms(elems, 0, used, body_shad, funs, globs, None, None);
                let syms = nth(0, mk);
                let rev_bnds_2 = nth(1, mk);
                let rw = xa_o2_sra_rw_list(scope, None, body_shad, None, vname, kind, minidx, nlen, syms);
                cons(rev_bnds_2, rw)
            }
        }
    }
}

/// Wrapper invoking `xa-o2-strict-fixnum-p` inside the `-O2` AST rewriter from `ctxinfo`.
pub fn xa_o2_rw_strict_fixnum_p(expr: Val, sfenv: Val, shad: Val, tenv: Val, mset: Val, ctxinfo: Val) -> Val {
    let curfn = nth(0, ctxinfo);
    let funs = nth(1, ctxinfo);
    let typtbl = nth(3, ctxinfo);
    let totalset = xa_nth_safe(4, ctxinfo);
    let globs = xa_nth_safe(7, ctxinfo);
    let ftypes = (if typtbl.is_none() { None } else { head(typtbl) });
    let stypes = (if typtbl.is_none() { None } else { head(tail(typtbl)) });
    let tstate = vec![curfn, ftypes, stypes, mset, sym("sound"), funs];
    xa_o2_strict_fixnum_p(expr, sfenv, shad, tenv, tstate, totalset, globs)
}

/// Evaluates sound gradual types for each element of a `(vec ...)` constructor expression.
pub fn xa_o2_rw_elem_types_loop(xs: Val, tenv: Val, mset: Val, ctxinfo: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_o2_rw_elem_types_loop(tail(xs), tenv, mset, ctxinfo, cons(xa_o2_rw_infer_typ(head(xs), tenv, mset, ctxinfo), acc))
    }
}

/// Returns the list of sound element types when `rhs` is an unshadowed `(vec ...)` constructor, else nil.
pub fn xa_o2_rw_vec_elem_types(rhs: Val, shad: Val, tenv: Val, mset: Val, ctxinfo: Val) -> Val {
    if (pairp(rhs) &&
        symbolp(head(rhs)) &&
        (head(rhs).to_string() == "vec") &&
        (xa_o2_shadowed_p("vec", shad)).is_none() &&
        pairp(tail(rhs))) {
        xa_o2_rw_elem_types_loop(tail(rhs), tenv, mset, ctxinfo, None)
    } else {
        None
    }
}

/// Extends `cvenv` across parallel `let` bindings with sound `(vec ...)` element types for unmutated, non-duplicate bindings.
pub fn xa_o2_rw_bind_let_cvenv(rbnds: Val, allb: Val, oshad: Val, otenv: Val, ocv: Val, mset: Val, ctxinfo: Val, acc: Val) -> Val {
    if rbnds.is_none() {
        acc
    } else {
        let b = head(rbnds);
        let bnm = xa_mac_bnd_var(b).to_string();
        let cv = if ((!((xa_sb_has_p(bnm, mset)).is_none())) || (xa_o2_bce_count_bnd(allb, bnm, 0) > 1)) {
            None
        } else {
            xa_o2_rw_vec_elem_types(nth(1, b), oshad, otenv, mset, ctxinfo)
        };
        xa_o2_rw_bind_let_cvenv(tail(rbnds), allb, oshad, otenv, ocv, mset, ctxinfo, xa_avl_put(bnm, cv, acc))
    }
}

/// Extends `tenv` across parallel `let` bindings with inferred types of unmutated RHSs.
pub fn xa_o2_rw_bind_let_tenv(rbnds: Val, otenv: Val, mset: Val, ctxinfo: Val, acc: Val) -> Val {
    if rbnds.is_none() {
        acc
    } else {
        let b = head(rbnds);
        let bnm = xa_mac_bnd_var(b).to_string();
        let bt = if (!((xa_sb_has_p(bnm, mset)).is_none())) {
            0
        } else {
            xa_o2_rw_infer_typ(nth(1, b), otenv, mset, ctxinfo)
        };
        xa_o2_rw_bind_let_tenv(tail(rbnds), otenv, mset, ctxinfo, xa_avl_put(bnm, bt, acc))
    }
}

/// Extends `sfenv` across parallel `let` bindings with strict-fixnum proofs for unmutated, non-duplicate bindings.
pub fn xa_o2_rw_bind_let_sfenv(rbnds: Val, allb: Val, oshad: Val, otenv: Val, osf: Val, mset: Val, ctxinfo: Val, acc: Val) -> Val {
    if rbnds.is_none() {
        acc
    } else {
        let b = head(rbnds);
        let bnm = xa_mac_bnd_var(b).to_string();
        let ok = if ((!((xa_sb_has_p(bnm, mset)).is_none())) || (xa_o2_bce_count_bnd(allb, bnm, 0) > 1)) {
            None
        } else {
            xa_o2_rw_strict_fixnum_p(nth(1, b), osf, oshad, otenv, mset, ctxinfo)
        };
        xa_o2_rw_bind_let_sfenv(tail(rbnds), allb, oshad, otenv, osf, mset, ctxinfo, xa_avl_put(bnm, (if al_truthy(&(ok)) { true } else { None }), acc))
    }
}

/// Bottom-up `-O2` optimizer for parallel `let`: tries SRA, slice sinking, copy prop, CSE, and trap-free DCE
/// per binding.
pub fn xa_o2_simplify_let_loop(bnds: Val, allb: Val, idx: Val, body: Val, mset: Val, globs: Val, shad: Val, bshad: Val, otenv: Val, osf: Val, ctxinfo: Val, kept: Val) -> Val {
    if bnds.is_none() {
        let rk = reverse(kept);
        if rk.is_none() {
            xa_o2_wrap_body_exprs(body)
        } else {
            cons(sym("let"), cons(rk, body))
        }
    } else {
        let b = head(bnds);
        let vname = xa_mac_bnd_var(b).to_string();
        let rhs = nth(1, b);
        let keep = (if pairp(head(b)) { true } else { xa_o2_let_other_binds_p(allb, idx, 0, vname) });
        let sra = if al_truthy(&(keep)) {
            None
        } else {
            xa_o2_try_sra(vname, rhs, body, allb, kept, mset, globs, shad, bshad, otenv, ctxinfo)
        };
        if (!sra.is_none()) {
            xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), tail(sra), mset, globs, shad, bshad, otenv, osf, ctxinfo, xa_append_fast(head(sra), kept))
        } else {
            let sl = if (keep.is_none() && al_truthy(&(xa_o2_all_trapfree_pure_rhss_p(tail(bnds), shad)))) {
                xa_o2_slice_call_p(rhs)
            } else {
                None
            };
            let rw = if (sl.is_none() ||
                    al_truthy(&(xa_o2_let_other_binds_p(allb, idx, 0, vname))) ||
                    al_truthy(&(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(0, sl))))) ||
                    al_truthy(&(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(1, sl))))) ||
                    al_truthy(&(xa_o2_let_other_binds_p(allb, idx, 0, xa_o2_imm_name(nth(2, sl)))))) {
                None
            } else {
                xa_o2_try_sink_slice(vname, rhs, body, mset, globs, shad, bshad)
            };
            if (!rw.is_none()) {
                xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), rw, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
            } else {
                let cp = if (al_truthy(&(keep)) || al_truthy(&(xa_o2_uniq_sym_p(rhs, ctxinfo)))) {
                    None
                } else {
                    xa_o2_try_copy_prop_let(vname, rhs, allb, idx, body, mset, globs, xa_sb_has_p("t", shad), shad)
                };
                if (!cp.is_none()) {
                    xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), tail(cp), mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
                } else {
                    let cse = if al_truthy(&(keep)) {
                        None
                    } else {
                        xa_o2_try_cse_in(vname, rhs, body, allb, idx, None, shad, otenv, mset, globs, ctxinfo)
                    };
                    if (!cse.is_none()) {
                        xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), cse, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept))
                    } else if (keep.is_none() &&
                        (xa_sb_has_p(vname, mset)).is_none() &&
                        al_truthy(&(xa_o2_tf_pure_in_p(rhs, shad, otenv, osf, mset, ctxinfo))) &&
                        (xa_exprs_use_var_p(body, vname)).is_none()) {
                        xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, kept)
                    } else {
                        xa_o2_simplify_let_loop(tail(bnds), allb, (idx + 1), body, mset, globs, shad, bshad, otenv, osf, ctxinfo, cons(b, kept))
                    }
                }
            }
        }
    }
}

/// Bottom-up `-O2` optimizer for `let*` (right-to-left): tries SRA, slice sinking, copy prop, CSE, and trap-free DCE.
pub fn xa_o2_simplify_letstar_loop(rbnds: Val, renvs: Val, curbody: Val, kept: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if rbnds.is_none() {
        if kept.is_none() {
            xa_o2_wrap_body_exprs(curbody)
        } else {
            cons(sym("let*"), cons(kept, curbody))
        }
    } else {
        let b = head(rbnds);
        let env = head(renvs);
        let vname = xa_mac_bnd_var(b).to_string();
        let rhs = nth(1, b);
        let scope = (if kept.is_none() { curbody } else { vec![cons(sym("let*"), cons(kept, curbody))] });
        let shad = nth(0, env);
        let rhs_tenv = nth(1, env);
        let rhs_sfenv = nth(2, env);
        let sra = if pairp(head(b)) {
            None
        } else {
            xa_o2_try_sra(vname, rhs, scope, rbnds, kept, mset, globs, shad, shad, rhs_tenv, ctxinfo)
        };
        if (!sra.is_none()) {
            xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(sra), reverse(head(sra)), mset, globs, ctxinfo)
        } else {
            let rw = if pairp(head(b)) {
                None
            } else {
                xa_o2_try_sink_slice(vname, rhs, scope, mset, globs, shad, shad)
            };
            if (!rw.is_none()) {
                xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), rw, None, mset, globs, ctxinfo)
            } else {
                let cp = if (pairp(head(b)) || al_truthy(&(xa_o2_uniq_sym_p(rhs, ctxinfo)))) {
                    None
                } else {
                    xa_o2_try_copy_prop_letstar(vname, rhs, scope, mset, globs, xa_sb_has_p("t", shad), shad)
                };
                if (!cp.is_none()) {
                    xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(cp), None, mset, globs, ctxinfo)
                } else {
                    let cse = if pairp(head(b)) {
                        None
                    } else {
                        xa_o2_try_cse_in(vname, rhs, scope, rbnds, 0, true, shad, rhs_tenv, mset, globs, ctxinfo)
                    };
                    if (!cse.is_none()) {
                        if kept.is_none() {
                            xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), cse, vec![b], mset, globs, ctxinfo)
                        } else {
                            xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), tail(tail(head(cse))), cons(b, head(tail(head(cse)))), mset, globs, ctxinfo)
                        }
                    } else if (pairp(head(b)).is_none() &&
                        (xa_sb_has_p(vname, mset)).is_none() &&
                        al_truthy(&(xa_o2_tf_pure_in_p(rhs, shad, rhs_tenv, rhs_sfenv, mset, ctxinfo))) &&
                        (xa_exprs_use_var_p(scope, vname)).is_none()) {
                        xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), curbody, kept, mset, globs, ctxinfo)
                    } else {
                        xa_o2_simplify_letstar_loop(tail(rbnds), tail(renvs), curbody, cons(b, kept), mset, globs, ctxinfo)
                    }
                }
            }
        }
    }
}

/// Dispatches `-O2` binding-level simplification for `let` vs `let*`, reusing precomputed reversed `let*` env snapshots.
pub fn xa_o2_simplify_let_with(hd: Val, bnds: Val, rbnds: Val, renvs: Val, body: Val, mset: Val, globs: Val, shad: Val, otenv: Val, osf: Val, ctxinfo: Val) -> Val {
    if (hd.to_string() == "let*") {
        xa_o2_simplify_letstar_loop(rbnds, renvs, body, None, mset, globs, ctxinfo)
    } else {
        let bshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad);
        xa_o2_simplify_let_loop(bnds, bnds, 0, body, mset, globs, shad, bshad, otenv, osf, ctxinfo, None)
    }
}

/// Explicit-stack list driver for `-O2` bottom-up AST simplification and constructor expansion.
pub fn xa_o2_rw_list(xs: Val, shad: Val, tenv: Val, sfenv: Val, cvenv: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if xs.is_none() {
        xa_o2_rw_cont(None, kstk, mset, globs, ctxinfo)
    } else {
        xa_o2_rw_eval(head(xs), shad, tenv, sfenv, cvenv, cons(vec![0, None, tail(xs), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)
    }
}

/// Explicit-stack rewriter simplifying `case` clause bodies while preserving key datums.
pub fn xa_o2_rw_clauses(cls: Val, shad: Val, tenv: Val, sfenv: Val, cvenv: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if cls.is_none() {
        xa_o2_rw_cont(None, kstk, mset, globs, ctxinfo)
    } else {
        let cl0 = head(cls);
        xa_o2_rw_list(tail(cl0), shad, tenv, sfenv, cvenv, cons(vec![4, None, tail(cls), head(cl0), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)
    }
}

/// Explicit-stack `-O2` rewriter evaluating `let`/`let*` RHSs and threading updated `shad`, `tenv`, `sfenv`, and `cvenv`.
pub fn xa_o2_rw_let(hd: Val, args: Val, shad: Val, tenv: Val, sfenv: Val, cvenv: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    let bnds = head(args);
    let body = tail(args);
    if bnds.is_none() {
        xa_o2_rw_list(body, shad, tenv, sfenv, cvenv, cons(vec![9, hd, None, shad, tenv, sfenv, None, None], kstk), mset, globs, ctxinfo)
    } else {
        let b0 = head(bnds);
        let isstar = al_eq(hd, sym("let*"));
        xa_o2_rw_eval(nth(1, b0), shad, tenv, sfenv, cvenv, cons(
            vec![
                2,
                hd,
                None,
                tail(bnds),
                body,
                head(b0),
                shad,
                isstar,
                shad,
                tenv,
                tenv,
                sfenv,
                sfenv,
                cvenv,
                cvenv,
                None
            ],
            kstk
        ), mset, globs, ctxinfo)
    }
}

/// Explicit-stack `-O2` rewriter simplifying every test and body expression of a `cond` form.
pub fn xa_o2_rw_cond(hd: Val, args: Val, shad: Val, tenv: Val, sfenv: Val, cvenv: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if args.is_none() {
        xa_o2_rw_cont(vec![hd], kstk, mset, globs, ctxinfo)
    } else {
        xa_o2_rw_list(head(args), shad, tenv, sfenv, cvenv, cons(vec![3, None, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)
    }
}

/// Core explicit-stack `-O2` bottom-up AST rewriter dispatching special forms, shadowing, and simplification.
pub fn xa_o2_rw_eval(expr: Val, shad: Val, tenv: Val, sfenv: Val, cvenv: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if pairp(expr).is_none() {
        xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_o2_rw_list(expr, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
        } else {
            let __xar_case_k = hd;
            if __xar_case_k == sym("quote") {
                xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
            } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
                xa_o2_rw_let(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
            } else if __xar_case_k == sym("cond") {
                xa_o2_rw_cond(hd, args, shad, tenv, sfenv, cvenv, kstk, mset, globs, ctxinfo)
            } else if __xar_case_k == sym("mv-let") {
                xa_o2_rw_eval(nth(1, args), shad, tenv, sfenv, cvenv, cons(
                    vec![
                        6,
                        head(args),
                        tail(tail(args)),
                        xa_sym_set_add_list(head(args), shad),
                        xa_typ_env_shadow(head(args), tenv),
                        xa_o2_sfenv_shadow(head(args), sfenv),
                        xa_o2_sfenv_shadow(head(args), cvenv)
                    ],
                    kstk
                ), mset, globs, ctxinfo)
            } else if __xar_case_k == sym("lambda") {
                let nshad = xa_sym_set_add_list(head(args), shad);
                let ntenv = xa_typ_env_shadow(head(args), tenv);
                let nsf = xa_o2_sfenv_shadow(head(args), sfenv);
                let ncv = xa_o2_sfenv_shadow(head(args), cvenv);
                xa_o2_rw_list(tail(args), nshad, ntenv, nsf, ncv, cons(vec![1, vec![hd, head(args)]], kstk), mset, globs, ctxinfo)
            } else if __xar_case_k == sym("case") {
                xa_o2_rw_eval(head(args), shad, tenv, sfenv, cvenv, cons(vec![5, hd, tail(args), shad, tenv, sfenv, cvenv], kstk), mset, globs, ctxinfo)
            } else {
                let hn = hd.to_string();
                if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
                    if (hn == "__xa_vec_lit") {
                        xa_o2_rw_cont(expr, kstk, mset, globs, ctxinfo)
                    } else if (hn == "__xa_setq") {
                        xa_o2_rw_list(tail(args), shad, tenv, sfenv, cvenv, cons(vec![1, vec![hd, head(args)]], kstk), mset, globs, ctxinfo)
                    } else {
                        if (args.is_none() ||
                            (pairp(head(args)).is_none() &&
                                (tail(args).is_none() || ((pairp(nth(1, args))).is_none() && tail(tail(args)).is_none())))) {
                            let c1 = xa_o2_simplify_call(hd, args, shad);
                            let exp = if (pairp(c1) && al_eq(head(c1), hd)) {
                                xa_o2_try_expand_ctor_call(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                            } else {
                                None
                            };
                            xa_o2_rw_cont((if exp.is_none() { c1 } else { tail(exp) }), kstk, mset, globs, ctxinfo)
                        } else {
                            xa_o2_rw_list(args, shad, tenv, sfenv, cvenv, cons(vec![8, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo)
                        }
                    }
                } else if (args.is_none() ||
                    (pairp(head(args)).is_none() &&
                        (tail(args).is_none() || ((pairp(nth(1, args))).is_none() && tail(tail(args)).is_none())))) {
                    let c1 = xa_o2_simplify_call(hd, args, shad);
                    let exp = if (pairp(c1) && al_eq(head(c1), hd)) {
                        xa_o2_try_expand_ctor_call(hn, args, shad, ctxinfo, tenv, cvenv, mset)
                    } else {
                        None
                    };
                    xa_o2_rw_cont((if exp.is_none() { c1 } else { tail(exp) }), kstk, mset, globs, ctxinfo)
                } else {
                    xa_o2_rw_list(args, shad, tenv, sfenv, cvenv, cons(vec![8, hd, shad, tenv, cvenv], kstk), mset, globs, ctxinfo)
                }
            }
        }
    }
}

/// Continuation handler for `xa-o2-rw-eval` applying call simplification, ctor expansion, `let`/`mv-let`/`case` folding.
pub fn xa_o2_rw_cont(val: Val, kstk: Val, mset: Val, globs: Val, ctxinfo: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = fr[0];
        match kind {
            0 => {
                let ndone = cons(val, fr[1]);
                let todo = fr[2];
                if todo.is_none() {
                    xa_o2_rw_cont(reverse(ndone), rem, mset, globs, ctxinfo)
                } else {
                    xa_o2_rw_eval(head(todo), fr[3], fr[4], fr[5], fr[6], cons(vec![0, ndone, tail(todo), fr[3], fr[4], fr[5], fr[6]], rem), mset, globs, ctxinfo)
                }
            }
            1 => {
                xa_o2_rw_cont(xa_append_fast(fr[1], val), rem, mset, globs, ctxinfo)
            }
            2 => {
                let hd = fr[1];
                let vsym = fr[5];
                let ndone = cons(vec![vsym, val], fr[2]);
                let btodo = fr[3];
                let body = fr[4];
                let cshad = fr[6];
                let isstar = fr[7];
                let oshad = fr[8];
                let ctenv = fr[9];
                let otenv = fr[10];
                let csf = fr[11];
                let osf = fr[12];
                let ccv = fr[13];
                let ocv = fr[14];
                let renvs = fr[15];
                let nrenvs = (if al_truthy(&(isstar)) { cons(vec![cshad, ctenv, csf], renvs) } else { renvs });
                let bnm = (if al_truthy(&(isstar)) { (xa_mac_bnd_var(vec![vsym, None])).to_string() } else { None });
                let inm = (if al_truthy(&(isstar)) { (!((xa_sb_has_p(bnm, mset)).is_none())) } else { None });
                let nshad = (if al_truthy(&(isstar)) { xa_avl_put(bnm, true, cshad) } else { cshad });
                let ntenv = if al_truthy(&(isstar)) {
                    xa_avl_put(
                        bnm,
                        (if al_truthy(&(inm)) { 0 } else { xa_o2_rw_infer_typ(val, ctenv, mset, ctxinfo) }),
                        ctenv
                    )
                } else {
                    ctenv
                };
                let nsf = if al_truthy(&(isstar)) {
                    xa_avl_put(
                        bnm,
                        if (inm.is_none() && al_truthy(&(xa_o2_rw_strict_fixnum_p(val, csf, cshad, ctenv, mset, ctxinfo)))) {
                            true
                        } else {
                            None
                        },
                        csf
                    )
                } else {
                    csf
                };
                let ncv = if al_truthy(&(isstar)) {
                    xa_avl_put(
                        bnm,
                        if al_truthy(&(inm)) {
                            None
                        } else {
                            xa_o2_rw_vec_elem_types(val, cshad, ctenv, mset, ctxinfo)
                        },
                        ccv
                    )
                } else {
                    ccv
                };
                if btodo.is_none() {
                    let rbnds = (if al_truthy(&(isstar)) { None } else { reverse(ndone) });
                    let fshad = if al_truthy(&(isstar)) {
                        nshad
                    } else {
                        xa_sym_set_add_list(xa_o2_let_bnd_names(rbnds, None), cshad)
                    };
                    let ftenv = if al_truthy(&(isstar)) {
                        ntenv
                    } else {
                        xa_o2_rw_bind_let_tenv(rbnds, otenv, mset, ctxinfo, otenv)
                    };
                    let fsf = if al_truthy(&(isstar)) {
                        nsf
                    } else {
                        xa_o2_rw_bind_let_sfenv(rbnds, rbnds, oshad, otenv, osf, mset, ctxinfo, osf)
                    };
                    let fcv = if al_truthy(&(isstar)) {
                        ncv
                    } else {
                        xa_o2_rw_bind_let_cvenv(rbnds, rbnds, oshad, otenv, ocv, mset, ctxinfo, ocv)
                    };
                    xa_o2_rw_list(body, fshad, ftenv, fsf, fcv, cons(vec![9, hd, rbnds, oshad, otenv, osf, ndone, nrenvs], rem), mset, globs, ctxinfo)
                } else {
                    let bn = head(btodo);
                    xa_o2_rw_eval(nth(1, bn), nshad, ntenv, nsf, ncv, cons(
                        vec![
                            2,
                            hd,
                            ndone,
                            tail(btodo),
                            body,
                            head(bn),
                            nshad,
                            isstar,
                            oshad,
                            ntenv,
                            otenv,
                            nsf,
                            osf,
                            ncv,
                            ocv,
                            nrenvs
                        ],
                        rem
                    ), mset, globs, ctxinfo)
                }
            }
            3 => {
                let ndone = cons(val, fr[1]);
                let todo = fr[2];
                if todo.is_none() {
                    xa_o2_rw_cont(cons(sym("cond"), reverse(ndone)), rem, mset, globs, ctxinfo)
                } else {
                    xa_o2_rw_list(head(todo), fr[3], fr[4], fr[5], fr[6], cons(vec![3, ndone, tail(todo), fr[3], fr[4], fr[5], fr[6]], rem), mset, globs, ctxinfo)
                }
            }
            4 => {
                let ncl = cons(fr[3], val);
                let ndone = cons(ncl, fr[1]);
                let todo = fr[2];
                if todo.is_none() {
                    xa_o2_rw_cont(reverse(ndone), rem, mset, globs, ctxinfo)
                } else {
                    let nxt = head(todo);
                    xa_o2_rw_list(tail(nxt), fr[4], fr[5], fr[6], fr[7], cons(vec![4, ndone, tail(todo), head(nxt), fr[4], fr[5], fr[6], fr[7]], rem), mset, globs, ctxinfo)
                }
            }
            5 => {
                xa_o2_rw_clauses(fr[2], fr[3], fr[4], fr[5], fr[6], cons(vec![10, fr[1], val, fr[3]], rem), mset, globs, ctxinfo)
            }
            6 => {
                xa_o2_rw_list(fr[2], fr[3], fr[4], fr[5], fr[6], cons(vec![7, fr[1], val], rem), mset, globs, ctxinfo)
            }
            7 => {
                xa_o2_rw_cont(xa_o2_simplify_mvlet(fr[1], fr[2], val), rem, mset, globs, ctxinfo)
            }
            8 => {
                let hd = fr[1];
                let shad = fr[2];
                let c1 = xa_o2_simplify_call(hd, val, shad);
                let exp = if (pairp(c1) && al_eq(head(c1), hd)) {
                    xa_o2_try_expand_ctor_call(hd.to_string(), val, shad, ctxinfo, fr[3], fr[4], mset)
                } else {
                    None
                };
                xa_o2_rw_cont((if exp.is_none() { c1 } else { tail(exp) }), rem, mset, globs, ctxinfo)
            }
            9 => {
                xa_o2_rw_cont(xa_o2_simplify_let_with(fr[1], fr[2], fr[6], fr[7], val, mset, globs, fr[3], fr[4], fr[5], ctxinfo), rem, mset, globs, ctxinfo)
            }
            _ => {
                xa_o2_rw_cont(xa_o2_simplify_case(fr[1], fr[2], val, fr[3]), rem, mset, globs, ctxinfo)
            }
        }
    }
}

/// Looks up a symbol's 0-based positional index in a constructor/accessor parameter list.
pub fn xa_o2_ctor_param_idx(s: Val, params: Val, idx: Val) -> Val {
    if params.is_none() {
        None
    } else if (s.to_string() == head(params).to_string()) {
        idx
    } else {
        xa_o2_ctor_param_idx(s, tail(params), (idx + 1))
    }
}

/// Explicit-stack parameter-to-argument substitution used when inlining generated struct/ADT constructors
/// and predicates.
pub fn xa_o2_ctor_subst_eval(expr: Val, params: Val, args: Val, kstk: Val) -> Val {
    if symbolp(expr) {
        let pi = xa_o2_ctor_param_idx(expr, params, 0);
        xa_o2_ctor_subst_cont((if pi.is_none() { expr } else { nth(pi, args) }), kstk, params, args)
    } else if pairp(expr).is_none() {
        xa_o2_ctor_subst_cont(expr, kstk, params, args)
    } else {
        let hd = head(expr);
        if (symbolp(hd) && ((hd.to_string() == "quote") || (hd.to_string() == "__xa_vec_lit"))) {
            xa_o2_ctor_subst_cont(expr, kstk, params, args)
        } else {
            xa_o2_ctor_subst_list(expr, kstk, params, args)
        }
    }
}

/// Explicit-stack list helper substituting constructor parameters across subexpressions.
pub fn xa_o2_ctor_subst_list(xs: Val, kstk: Val, params: Val, args: Val) -> Val {
    if xs.is_none() {
        xa_o2_ctor_subst_cont(None, kstk, params, args)
    } else {
        xa_o2_ctor_subst_eval(head(xs), params, args, cons(vec![None, tail(xs)], kstk))
    }
}

/// Continuation step of `xa-o2-ctor-subst-eval` rebuilding substituted lists.
pub fn xa_o2_ctor_subst_cont(val: Val, kstk: Val, params: Val, args: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let ndone = cons(val, head(fr));
        let todo = nth(1, fr);
        if todo.is_none() {
            xa_o2_ctor_subst_cont(reverse(ndone), rem, params, args)
        } else {
            xa_o2_ctor_subst_eval(head(todo), params, args, cons(vec![ndone, tail(todo)], rem))
        }
    }
}

/// Recognizes a 1-arg `(quote sym)` expression (struct tag marker).
pub fn xa_o2_quoted_sym_p(e: Val) -> Val {
    (
        pairp(e) &&
        (
            symbolp(head(e)) &&
            (
                (head(e).to_string() == "quote") &&
                (pairp(tail(e)) && (tail(tail(e)).is_none() && symbolp(nth(1, e))))
            )
        )
    )
}

/// Recognizes a unary call `(fnm pname)` inside generated struct/ADT predicate and accessor bodies.
pub fn xa_o2_var_call1_p(e: Val, fnm: Val, pname: Val) -> Val {
    if pairp(e) {
        if symbolp(head(e)) {
            if (head(e).to_string() == fnm) {
                if pairp(tail(e)) {
                    (if tail(tail(e)).is_none() { xa_o2_is_var_p(nth(1, e), pname) } else { None })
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

/// Recognizes `(vec-ref pname 0)` reading the discriminant tag slot inside generated predicate/accessor bodies.
pub fn xa_o2_vec_ref0_p(e: Val, pname: Val) -> Val {
    if pairp(e) {
        if symbolp(head(e)) {
            if (head(e).to_string() == "vec-ref") {
                if (xa_list_len(tail(e)) == 2) {
                    (if al_truthy(&(xa_o2_is_var_p(nth(1, e), pname))) { (nth(2, e) == 0) } else { None })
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

/// Verifies a struct/ADT constructor body passes tag slot 0 followed by formal parameters in exact order.
pub fn xa_o2_ctor_direct_elems_p(xs: Val, params: Val, idx: Val) -> Val {
    if xs.is_none() {
        params.is_none()
    } else {
        let x = head(xs);
        if ((idx == 0) && (numberp(x) || al_truthy(&(xa_o2_quoted_sym_p(x))))) {
            xa_o2_ctor_direct_elems_p(tail(xs), params, (idx + 1))
        } else if (pairp(params) && symbolp(x) && (x.to_string() == head(params).to_string())) {
            xa_o2_ctor_direct_elems_p(tail(xs), tail(params), (idx + 1))
        } else {
            None
        }
    }
}

/// Verifies a call-site argument statically matches a constructor/accessor parameter's exact gradual type
/// before inlining.
pub fn xa_o2_ctor_arg_match_p(arg: Val, pt: Val, tenv: Val, mset: Val, curfn: Val, ftypes: Val, stypes: Val, funs: Val) -> Val {
    if (pt.is_none() || (pt == 0) || (pt == "bool")) {
        true
    } else {
        let atyp = xa_typ_eval(arg, tenv, None, vec![curfn, ftypes, stypes, mset, sym("sound"), funs]);
        (atyp == pt)
    }
}

/// Verifies every call argument satisfies `xa-o2-ctor-arg-match-p` so inlining skips no required parameter type check.
pub fn xa_o2_ctor_args_ok_p(args: Val, ptypes: Val, tenv: Val, mset: Val, curfn: Val, ftypes: Val, stypes: Val, funs: Val) -> Val {
    if args.is_none() {
        true
    } else {
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        if al_truthy(&(xa_o2_ctor_arg_match_p(head(args), pt, tenv, mset, curfn, ftypes, stypes, funs))) {
            xa_o2_ctor_args_ok_p(tail(args), rpt, tenv, mset, curfn, ftypes, stypes, funs)
        } else {
            None
        }
    }
}

/// Checks that every builtin/special name required by an inlined body is unshadowed at the call site.
pub fn xa_o2_ctor_all_syms_unshad_p(names: Val, shad: Val) -> Val {
    if names.is_none() {
        true
    } else if al_truthy(&(xa_o2_shadowed_p(head(names), shad))) {
        None
    } else {
        xa_o2_ctor_all_syms_unshad_p(tail(names), shad)
    }
}

/// Checks that names are unshadowed in both `shad` and `tenv` before hygiene-sensitive constructor/predicate expansion.
pub fn xa_o2_ctor_syms_unshad_tenv_p(names: Val, shad: Val, tenv: Val) -> Val {
    if names.is_none() {
        true
    } else if (al_truthy(&(xa_o2_shadowed_p(head(names), shad))) ||
        (!((xa_sb_has_p(head(names), tenv)).is_none()))) {
        None
    } else {
        xa_o2_ctor_syms_unshad_tenv_p(tail(names), shad, tenv)
    }
}

/// Ensures none of the callee's own parameter names shadow the primitive ops used in its body.
pub fn xa_o2_ctor_no_param_collide_p(names: Val, params: Val) -> Val {
    if names.is_none() {
        true
    } else if (!((xa_o2_ctor_param_idx(string_to_symbol(head(names)), params, 0)).is_none())) {
        None
    } else {
        xa_o2_ctor_no_param_collide_p(tail(names), params)
    }
}

/// Verifies all free symbols and required ops in a constructor/accessor/predicate body are unshadowed at the call site.
pub fn xa_o2_ctor_body_hygienic_p(b0: Val, params: Val, ops: Val, shad: Val, tenv: Val) -> Val {
    let bnd = xa_sym_set_add_list(params, None);
    let frees = tail(xa_free_vars_loop(vec![cons(b0, bnd)], shad, None, None));
    if al_truthy(&(xa_o2_ctor_no_param_collide_p(ops, params))) {
        if al_truthy(&(xa_o2_ctor_syms_unshad_tenv_p(ops, shad, tenv))) {
            xa_o2_ctor_syms_unshad_tenv_p(frees, shad, tenv)
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognizes the `(and (fx= (vec-len x) k) (eq (vec-ref x 0) tag))` shape generated for struct/ADT predicates.
pub fn xa_o2_pred_tail_match_p(e: Val, pname: Val, numonly: Val) -> Val {
    if (pairp(e).is_none() || symbolp(head(e)).is_none() || (!(head(e).to_string() == "and"))) {
        None
    } else {
        let ea = tail(e);
        if (xa_list_len(ea) == 2) {
            {
                let c1 = nth(0, ea);
                let c2 = nth(1, ea);
                if pairp(c1) {
                    if symbolp(head(c1)) {
                        if (head(c1).to_string() == "fx=") {
                            if (xa_list_len(tail(c1)) == 2) {
                                if al_truthy(&(xa_o2_var_call1_p(nth(1, c1), "vec-len", pname))) {
                                    if numberp(nth(2, c1)) {
                                        if (nth(2, c1) >= 1) {
                                            if pairp(c2) {
                                                if symbolp(head(c2)) {
                                                    if (head(c2).to_string() == "eq") {
                                                        if (xa_list_len(tail(c2)) == 2) {
                                                            if al_truthy(&(xa_o2_vec_ref0_p(nth(1, c2), pname))) {
                                                                (if al_truthy(&(numonly)) { numberp(nth(2, c2)) } else { xa_o2_quoted_sym_p(nth(2, c2)) })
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
            }
        } else {
            None
        }
    }
}

/// Recognizes the tag-and-length-checked `if` shape generated for ADT variant field accessors.
pub fn xa_o2_adt_acc_body_p(b0: Val, pname: Val, shad: Val) -> Val {
    if (pairp(b0).is_none() || symbolp(head(b0)).is_none() || (!(head(b0).to_string() == "if"))) {
        None
    } else {
        let args = tail(b0);
        if ((!(xa_list_len(args) == 3)) ||
            (xa_o2_ctor_all_syms_unshad_p(vec!["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad)).is_none()) {
            None
        } else {
            let tst = nth(0, args);
            let thn = nth(1, args);
            let els = nth(2, args);
            let eh = (if (pairp(els) && symbolp(head(els))) { head(els).to_string() } else { "" });
            if pairp(tst) {
                if symbolp(head(tst)) {
                    if (head(tst).to_string() == "and") {
                        if (xa_list_len(tail(tst)) == 2) {
                            if al_truthy(&(xa_o2_var_call1_p(nth(1, tst), "vecp", pname))) {
                                if al_truthy(&(xa_o2_pred_tail_match_p(nth(2, tst), pname, true))) {
                                    if pairp(thn) {
                                        if symbolp(head(thn)) {
                                            if (head(thn).to_string() == "vec-ref") {
                                                if (xa_list_len(tail(thn)) == 2) {
                                                    if al_truthy(&(xa_o2_is_var_p(nth(1, thn), pname))) {
                                                        (
                                                            numberp(nth(2, thn)) &&
                                                            (
                                                                (nth(2, thn) >= 1) &&
                                                                (
                                                                    ((eh == "__xa_b_error") || ((eh == "error") && (xa_o2_shadowed_p("error", shad)).is_none())) &&
                                                                    (
                                                                        (xa_list_len(tail(els)) == 1) &&
                                                                        (
                                                                            stringp(nth(1, els)) &&
                                                                            (
                                                                                ((nth(1, els)).len() >= 27) &&
                                                                                ((&(nth(1, els))[0..27] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ADT accessor tag mismatch: ")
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
        }
    }
}

/// Recognizes generated struct (`__xa_raw_*_struct_p` or `and`) and ADT variant (`if`) predicate bodies eligible for AST-level inlining.
pub fn xa_o2_pred_body_p(b0: Val, pname: Val, shad: Val) -> Val {
    if (pairp(b0).is_none() || symbolp(head(b0)).is_none()) {
        None
    } else {
        let hn = head(b0).to_string();
        if ((hn == "__xa_raw_f64_struct_p") || (hn == "__xa_raw_i64_struct_p")) {
            if (xa_list_len(tail(b0)) == 3) {
                if al_truthy(&(xa_o2_is_var_p(nth(1, b0), pname))) {
                    if numberp(nth(2, b0)) {
                        (if (nth(2, b0) >= 1) { xa_o2_quoted_sym_p(nth(3, b0)) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else if (xa_o2_ctor_all_syms_unshad_p(vec!["and", "if", "vecp", "fx=", "vec-len", "eq", "vec-ref"], shad)).is_none() {
            None
        } else if (hn == "and") {
            if (xa_list_len(tail(b0)) == 2) {
                if al_truthy(&(al_or(
                        xa_o2_var_call1_p(nth(1, b0), "__xa_plain_vec_p", pname),
                        || xa_o2_var_call1_p(nth(1, b0), "vecp", pname)
                    ))) {
                    xa_o2_pred_tail_match_p(nth(2, b0), pname, None)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (hn == "if") {
            if (xa_list_len(tail(b0)) == 3) {
                if al_truthy(&(xa_o2_var_call1_p(nth(1, b0), "vecp", pname))) {
                    if (nth(3, b0)).is_none() {
                        {
                            let sub = nth(2, b0);
                            if pairp(sub) {
                                if symbolp(head(sub)) {
                                    if (head(sub).to_string() == "if") {
                                        if (xa_list_len(tail(sub)) == 3) {
                                            if (nth(3, sub)).is_none() {
                                                {
                                                    let c1 = nth(1, sub);
                                                    let c2 = nth(2, sub);
                                                    if pairp(c1) {
                                                        if symbolp(head(c1)) {
                                                            if (head(c1).to_string() == "fx=") {
                                                                if (xa_list_len(tail(c1)) == 2) {
                                                                    if al_truthy(&(xa_o2_var_call1_p(nth(1, c1), "vec-len", pname))) {
                                                                        if numberp(nth(2, c1)) {
                                                                            if (nth(2, c1) >= 1) {
                                                                                if pairp(c2) {
                                                                                    if symbolp(head(c2)) {
                                                                                        if (head(c2).to_string() == "eq") {
                                                                                            if (xa_list_len(tail(c2)) == 2) {
                                                                                                (if al_truthy(&(xa_o2_vec_ref0_p(nth(1, c2), pname))) { numberp(nth(2, c2)) } else { None })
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
}

/// Checks that an argument is an unmutated local variable so expanding a predicate/accessor evaluates it
/// without side effects.
pub fn xa_o2_ctor_local_immut_sym_p(a: Val, tenv: Val, mset: Val) -> Val {
    (
        symbolp(a) &&
        (
            (!((xa_sb_has_p(a.to_string(), tenv)).is_none())) &&
            (xa_sb_has_p(a.to_string(), mset)).is_none()
        )
    )
}

/// Confirms an expanded constructor/accessor expression statically preserves its declared return type
/// under sound type evaluation (never trusting unchecked boxed-struct fields).
pub fn xa_o2_ctor_ret_ok_p(hn: Val, bh: Val, b0: Val, params: Val, ptypes: Val, rtype: Val, ftypes: Val, stypes: Val, funs: Val) -> Val {
    if (rtype.is_none() || (rtype == 0) || (rtype == "bool")) {
        true
    } else if (bh == "vec-ref") {
        None
    } else if ((bh == "__xa_raw_i64_ref") && (rtype == 1)) {
        xa_typ_stypes_has_ri64_ref_p(hn, vec![b0], stypes)
    } else {
        let cenv = xa_typ_env_bind_params(params, ptypes, None);
        (xa_typ_eval(b0, cenv, None, vec![hn, ftypes, stypes, None, sym("sound"), funs]) == rtype)
    }
}

/// Checks whether an accessor's field at `idx` is statically proven to satisfy its declared return type
/// `rtype`, via a trivial return type, an unmutated local constructed via `(vec ...)`, or a direct `(vec ...)`.
pub fn xa_o2_ctor_field_proven_p(arg: Val, idx: Val, rtype: Val, shad: Val, tenv: Val, cvenv: Val, mset: Val, curfn: Val, ftypes: Val, stypes: Val, funs: Val) -> Val {
    if (rtype.is_none() || (rtype == 0) || (rtype == "bool")) {
        true
    } else if symbolp(arg) {
        if (!((xa_sb_has_p(arg.to_string(), mset)).is_none())) {
            None
        } else {
            let ets = xa_sb_get_val(arg.to_string(), cvenv);
            ((!ets.is_none()) && ((idx >= 0) && ((idx < xa_list_len(ets)) && (nth(idx, ets) == rtype))))
        }
    } else if (pairp(arg) &&
        symbolp(head(arg)) &&
        (head(arg).to_string() == "vec") &&
        (xa_o2_shadowed_p("vec", shad)).is_none()) {
        let elems = tail(arg);
        (
            (idx >= 0) &&
            (
                (idx < xa_list_len(elems)) &&
                (xa_typ_eval(nth(idx, elems), tenv, None, vec![curfn, ftypes, stypes, mset, sym("sound"), funs]) == rtype)
            )
        )
    } else {
        None
    }
}

/// Hygienically expands direct calls to generated struct/ADT constructors, accessors, and predicates so
/// `-O2` SRA/CSE can optimize them without dropping required field return guards on forged boxed structs/ADTs.
pub fn xa_o2_try_expand_ctor_call(hn: Val, args: Val, shad: Val, ctxinfo: Val, tenv: Val, cvenv: Val, mset: Val) -> Val {
    let curfn = nth(0, ctxinfo);
    let funs = nth(1, ctxinfo);
    let tfn = nth(2, ctxinfo);
    let typtbl = nth(3, ctxinfo);
    if (typtbl.is_none() ||
        (hn == curfn) ||
        (!((xa_o2_shadowed_p(hn, shad)).is_none())) ||
        (!xa_builtin_info(hn).is_none()) ||
        al_truthy(&(xa_trace_matches_p(tfn, hn)))) {
        None
    } else {
        let frec = xa_sb_get_val(hn, funs);
        if frec.is_none() {
            None
        } else {
            let arity = nth(1, frec);
            let params = nth(2, frec);
            let body = nth(3, frec);
            if (body.is_none() || (!tail(body).is_none()) || (!(xa_list_len(args) == arity))) {
                None
            } else {
                let b0 = head(body);
                if (pairp(b0).is_none() || symbolp(head(b0)).is_none()) {
                    None
                } else {
                    let bh = head(b0).to_string();
                    let ftypes = head(typtbl);
                    let stypes = head(tail(typtbl));
                    let fthit = xa_sb_get_val(hn, ftypes);
                    let ptypes = (if fthit.is_none() { None } else { head(fthit) });
                    let rtype = (if fthit.is_none() { 0 } else { tail(fthit) });
                    if (((bh == "vec") ||
                            (bh == "__xa_raw_f64_struct") ||
                            ((bh == "__xa_raw_i64_struct") && al_truthy(&(xa_typ_stypes_has_ri64_ctor_p(hn, body, stypes))))) &&
                        (!fthit.is_none()) &&
                        (xa_list_len(ptypes) == arity) &&
                        al_truthy(&(xa_o2_ctor_direct_elems_p(tail(b0), params, 0))) &&
                        al_truthy(&(xa_o2_ctor_body_hygienic_p(b0, params, vec![bh], shad, tenv))) &&
                        al_truthy(&(xa_o2_ctor_args_ok_p(args, ptypes, tenv, mset, curfn, ftypes, stypes, funs))) &&
                        al_truthy(&(xa_o2_ctor_ret_ok_p(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs)))) {
                        cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    } else if ((arity == 1) &&
                        (!fthit.is_none()) &&
                        (xa_list_len(ptypes) == 1) &&
                        al_truthy(&(xa_o2_ctor_local_immut_sym_p(head(args), tenv, mset))) &&
                        al_truthy(&(xa_o2_adt_acc_body_p(b0, head(params).to_string(), shad))) &&
                        al_truthy(&(xa_o2_ctor_body_hygienic_p(b0, params, if ((head(nth(3, b0))).to_string() == "__xa_b_error") {
                            vec!["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref"]
                        } else {
                            vec!["if", "and", "vecp", "fx=", "vec-len", "eq", "vec-ref", "error"]
                        }, shad, tenv))) &&
                        al_truthy(&(xa_o2_ctor_arg_match_p(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs))) &&
                        al_truthy(&(xa_o2_ctor_field_proven_p(head(args), nth(2, nth(2, b0)), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs)))) {
                        cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    } else if ((arity == 1) &&
                        (!fthit.is_none()) &&
                        (xa_list_len(ptypes) == 1) &&
                        (xa_list_len(tail(b0)) == 2) &&
                        ((bh == "vec-ref") || (bh == "__xa_raw_f64_ref") || (bh == "__xa_raw_i64_ref")) &&
                        al_truthy(&(xa_o2_is_var_p(nth(1, b0), head(params).to_string()))) &&
                        numberp(nth(2, b0)) &&
                        (nth(2, b0) >= 1) &&
                        al_truthy(&(xa_o2_ctor_body_hygienic_p(b0, params, vec![bh], shad, tenv))) &&
                        al_truthy(&(xa_o2_ctor_arg_match_p(head(args), head(ptypes), tenv, mset, curfn, ftypes, stypes, funs))) &&
                        (al_truthy(&(xa_o2_ctor_ret_ok_p(hn, bh, b0, params, ptypes, rtype, ftypes, stypes, funs))) ||
                            ((bh == "vec-ref") &&
                                al_truthy(&(xa_o2_ctor_field_proven_p(head(args), nth(2, b0), rtype, shad, tenv, cvenv, mset, curfn, ftypes, stypes, funs)))))) {
                        cons(sym("expanded"), vec![head(b0), head(args), nth(2, b0)])
                    } else if ((arity == 1) &&
                        (fthit.is_none() || (xa_list_len(ptypes) == 1)) &&
                        al_truthy(&(xa_o2_ctor_local_immut_sym_p(head(args), tenv, mset))) &&
                        al_truthy(&(xa_o2_pred_body_p(b0, head(params).to_string(), shad))) &&
                        al_truthy(&(xa_o2_ctor_body_hygienic_p(b0, params, vec![
                            "and",
                            "if",
                            "vecp",
                            "__xa_plain_vec_p",
                            "__xa_raw_f64_struct_p",
                            "__xa_raw_i64_struct_p",
                            "fx=",
                            "vec-len",
                            "eq",
                            "vec-ref"
                        ], shad, tenv))) &&
                        al_truthy(&(xa_o2_ctor_arg_match_p(head(args), (if ptypes.is_none() { 0 } else { head(ptypes) }), tenv, mset, curfn, ftypes, stypes, funs)))) {
                        cons(sym("expanded"), xa_o2_ctor_subst_eval(b0, params, args, None))
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Iterates `-O2` AST rewriting on one function body up to 5 rounds with precomputed parameter shadow set `pseed`, returning `(body . changed-p)`.
pub fn xa_o2_rw_fixpt_pseed(body: Val, pseed: Val, funs: Val, mset: Val, globs: Val, ctxinfo: Val, tenv0: Val, sfenv0: Val, iter: Val, chg: Val) -> Val {
    let nshad = xa_o2_bshad_loop(body, pseed);
    let nbody = xa_o2_rw_list(body, nshad, tenv0, sfenv0, None, None, mset, globs, ctxinfo);
    if al_truthy(&(xa_ast_equal_p(nbody, body))) {
        cons(nbody, chg)
    } else if (iter >= 4) {
        cons(nbody, true)
    } else {
        xa_o2_rw_fixpt_pseed(nbody, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, (iter + 1), true)
    }
}

/// Rewrites every module function under `-O2`, reusing and updating cached `mres-tbl` entries, and returns `(list updated-funs changed-p updated-mres-tbl)`.
pub fn xa_o2_rw_defuns_loop_mres(names: Val, funs: Val, globs: Val, fseed: Val, tfn: Val, typtbl: Val, totaltbl0: Val, noalloc0: Val, fncaps: Val, hasraw: Val, retcnts: Val, mres_tbl: Val, chg: Val, utbl: Val) -> Val {
    if names.is_none() {
        vec![funs, chg, mres_tbl]
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let params = nth(2, frec);
        let body = nth(3, frec);
        let ft0 = (if typtbl.is_none() { None } else { head(typtbl) });
        let fhit = xa_sb_get_val(fn_, ft0);
        let ptypes = (if fhit.is_none() { None } else { head(fhit) });
        let mhit = xa_sb_get_val(fn_, mres_tbl);
        let mres = (if (!mhit.is_none()) { mhit } else { xa_analyze_fn_body_with(params, body) });
        let mset = nth(2, mres);
        let allowbig = xa_o2_raw_i64_ctor_body_p(fn_, body, typtbl);
        let tenv0 = xa_typ_env_bind_params(params, ptypes, None);
        let sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, None);
        let ctxinfo = vec![
            fn_,
            funs,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            globs,
            hasraw,
            retcnts,
            xa_o2_fn_uniq_names(fn_, params, body, utbl)
        ];
        let pseed = xa_o2_bshad_names(params, xa_sym_set_add_list(params, fseed));
        let rw = xa_o2_rw_fixpt_pseed(body, pseed, funs, mset, globs, ctxinfo, tenv0, sfenv0, 0, None);
        let nbody = head(rw);
        let fchg = tail(rw);
        let nfuns = if al_truthy(&(fchg)) {
            xa_sb_put(fn_, vec![nth(0, frec), nth(1, frec), params, nbody], funs)
        } else {
            funs
        };
        let nmres = if al_truthy(&(fchg)) {
            xa_sb_put(fn_, xa_analyze_fn_body_with(params, nbody), mres_tbl)
        } else {
            mres_tbl
        };
        xa_o2_rw_defuns_loop_mres(tail(names), nfuns, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, nmres, (if al_truthy(&(chg)) { chg } else { fchg }), utbl)
    }
}

/// Recognizes `(cdr vname)` when tracking FBIP linear-spine list traversal.
pub fn xa_o2_is_cdr_of_p(expr: Val, vname: Val) -> Val {
    if pairp(expr) {
        if symbolp(head(expr)) {
            if (head(expr).to_string() == "cdr") {
                (if (xa_list_len(tail(expr)) == 1) { xa_o2_is_var_p(nth(1, expr), vname) } else { None })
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

/// Initializes `kenv` (`f64` vs `gpr` register class) and `tenv` from a function's formal parameters.
pub fn xa_o2_f64abi_bind_params(params: Val, ptypes: Val, kenv: Val, tenv: Val) -> Val {
    if params.is_none() {
        cons(kenv, tenv)
    } else {
        let p = head(params).to_string();
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        xa_o2_f64abi_bind_params(tail(params), rpt, xa_avl_put(p, (if (pt == "f64") { sym("f64") } else { sym("gpr") }), kenv), xa_avl_put(p, pt, tenv))
    }
}

/// Returns the field count (1-6) if a concrete struct uses unboxed raw-f64 layout, else `0`.
pub fn xa_o2_f64abi_st_raw_f64_nf(st: Val, stypes: Val) -> Val {
    if al_truthy(&(xa_typ_stypes_generic_p(st, stypes))) {
        0
    } else {
        let rec = xa_typ_stypes_rec(st, stypes);
        if rec.is_none() {
            0
        } else {
            let nf = head(rec);
            if ((nf >= 1) && (nf <= 6) && al_truthy(&(xa_typ_all_f64_fields_p(tail(rec))))) {
                nf
            } else {
                0
            }
        }
    }
}

/// Recognizes 1-arg generated `__xa_raw_f64_ref` struct accessors and returns `(struct-type . field-idx)`
/// for inline `$f64` lowering.
pub fn xa_o2_f64abi_raw_acc_fn_info(hn: Val, funs: Val, ftypes: Val, stypes: Val) -> Val {
    let frec = xa_sb_get_val(hn, funs);
    if frec.is_none() {
        None
    } else {
        let ps = nth(2, frec);
        let bd = nth(3, frec);
        if (pairp(ps) && tail(ps).is_none() && pairp(bd) && tail(bd).is_none()) {
            let b0 = head(bd);
            if (pairp(b0) && symbolp(head(b0)) && (xa_list_len(tail(b0)) == 2)) {
                let bh = head(b0).to_string();
                let ba0 = nth(1, b0);
                let ci = nth(2, b0);
                if ((bh == "__xa_raw_f64_ref") &&
                    symbolp(ba0) &&
                    (ba0.to_string() == head(ps).to_string()) &&
                    numberp(ci) &&
                    (ci >= 1) &&
                    (ci <= 6)) {
                    let fthit = xa_sb_get_val(hn, ftypes);
                    let pt = (if fthit.is_none() { 0 } else { head(fthit) });
                    if (stringp(pt) && (xa_o2_f64abi_st_raw_f64_nf(pt, stypes) >= ci)) {
                        cons(pt, ci)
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
}

/// Infers an expression's gradual type during `$f64` dual-entry ABI verification.
pub fn xa_o2_f64abi_expr_typ(expr: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val) -> Val {
    xa_typ_eval(expr, tenv, None, vec![fn_, ftypes, stypes, None, sym("sound"), funs])
}

/// Verifies an expression evaluates to a tagged fixnum in a GPR during `$f64` ABI checking.
pub fn xa_o2_f64abi_fixexpr_p(expr: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val) -> Val {
    if (numberp(expr) && al_truthy(&(xa_fixnum_fits(expr)))) {
        true
    } else if symbolp(expr) {
        let nm = expr.to_string();
        ((tail(xa_avl_get(nm, kenv)) == sym("gpr")) && (tail(xa_avl_get(nm, tenv)) == 1))
    } else {
        (xa_o2_f64abi_expr_typ(expr, tenv, ftypes, stypes, funs, fn_) == 1)
    }
}

/// Verifies a GPR argument expression matches a `$f64` callee's non-`f64` parameter type.
pub fn xa_o2_f64abi_gpr_arg_ok_p(arg: Val, pt: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val) -> Val {
    if (pt.is_none() || (pt == 0) || (pt == "bool")) {
        true
    } else if (pt == 1) {
        xa_o2_f64abi_fixexpr_p(arg, kenv, tenv, ftypes, stypes, funs, fn_)
    } else {
        let at = xa_o2_f64abi_expr_typ(arg, tenv, ftypes, stypes, funs, fn_);
        if (pt == "vec") {
            if (at == "vec") {
                true
            } else {
                if al_truthy(&(xa_typ_is_struct_p(at))) {
                    (!((xa_typ_stypes_rec(at, stypes)).is_none()))
                } else {
                    None
                }
            }
        } else if (pt == "list") {
            (
                (at == "list") ||
                (
                    (at == "pair") ||
                    (
                        arg.is_none() ||
                        (
                            pairp(arg) &&
                            (symbolp(head(arg)) && ((head(arg).to_string() == "quote") && (nth(1, arg)).is_none()))
                        )
                    )
                )
            )
        } else {
            (at == pt)
        }
    }
}

/// Pushes a list of subexpressions onto the `$f64` ABI check worklist without native recursion.
pub fn xa_o2_f64abi_push_exprs(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_o2_f64abi_push_exprs(tail(xs), cons(head(xs), stk))
    }
}

/// Explicit-stack verifier confirming every queued expression evaluates to an unboxed `f64` under `$f64` ABI rules.
pub fn xa_o2_f64abi_all_f64_loop(stk: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let expr = head(stk);
        let rem = tail(stk);
        if symbolp(expr) {
            if al_eq(tail(xa_avl_get(expr.to_string(), kenv)), sym("f64")) {
                xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn_, curset)
            } else {
                None
            }
        } else if (pairp(expr).is_none() || symbolp(head(expr)).is_none()) {
            None
        } else {
            let hn = head(expr).to_string();
            let args = tail(expr);
            let argc = xa_list_len(args);
            if (!((xa_sb_has_p(hn, kenv)).is_none())) {
                None
            } else if ((hn == "progn") || (hn == "let") || (hn == "let*") || (hn == "cond")) {
                if (xa_o2_f64abi_expr_typ(expr, tenv, ftypes, stypes, funs, fn_) == "f64") {
                    xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn_, curset)
                } else {
                    None
                }
            } else if ((hn == "if") && (argc == 3)) {
                xa_o2_f64abi_all_f64_loop(xa_o2_f64abi_push_exprs(tail(args), rem), kenv, tenv, ftypes, stypes, funs, fn_, curset)
            } else {
                let frec = xa_sb_get_val(hn, funs);
                if (!frec.is_none()) {
                    if ((argc == nth(1, frec)) &&
                        (al_truthy(&(xa_sb_has_p(hn, curset))) ||
                            (!((xa_o2_f64abi_raw_acc_fn_info(hn, funs, ftypes, stypes)).is_none())))) {
                        xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn_, curset)
                    } else {
                        None
                    }
                } else if ((argc >= 2) && ((hn == "+") || (hn == "-") || (hn == "*") || (hn == "/"))) {
                    xa_o2_f64abi_all_f64_loop(xa_o2_f64abi_push_exprs(args, rem), kenv, tenv, ftypes, stypes, funs, fn_, curset)
                } else if (((argc == 1) &&
                        ((hn == "f64") ||
                            (hn == "f64sqrt") ||
                            (hn == "f64-floor") ||
                            (hn == "f64-ceil") ||
                            (hn == "f64-trunc"))) ||
                    ((argc == 2) && ((hn == "f64+") || (hn == "f64-") || (hn == "f64*") || (hn == "f64/"))) ||
                    ((argc == 2) &&
                        (hn == "__xa_raw_f64_ref") &&
                        numberp(nth(1, args)) &&
                        (nth(1, args) >= 1) &&
                        (nth(1, args) <= xa_o2_f64abi_st_raw_f64_nf(xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_), stypes))) ||
                    ((argc == 2) &&
                        ((hn == "f64-vec-ref") || (hn == "at")) &&
                        (xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_) == "f64-vec")) ||
                    ((argc == 2) &&
                        al_truthy(&(xa_word_f64load_p(hn))) &&
                        (xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_) == "str"))) {
                    xa_o2_f64abi_all_f64_loop(rem, kenv, tenv, ftypes, stypes, funs, fn_, curset)
                } else {
                    None
                }
            }
        }
    }
}

/// Verifies every expression in an argument list evaluates to an unboxed `f64` under `$f64` ABI rules.
pub fn xa_o2_f64abi_all_f64_p(args: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    xa_o2_f64abi_all_f64_loop(args, kenv, tenv, ftypes, stypes, funs, fn_, curset)
}

/// Verifies a vector or struct type is boxed (not a raw-f64/raw-i64 struct) so `vec-ref`/`at` stays
/// allocation-free in `$f64` bodies.
pub fn xa_o2_f64abi_nonraw_vec_p(at: Val, stypes: Val, hasraw: Val) -> Val {
    if (at == "vec") {
        hasraw.is_none()
    } else if (stringp(at) && al_truthy(&(xa_typ_is_struct_p(at)))) {
        if al_truthy(&(xa_typ_stypes_generic_p(at, stypes))) {
            true
        } else {
            let rec = xa_typ_stypes_rec(at, stypes);
            if rec.is_none() {
                None
            } else {
                let nf = head(rec);
                if (nf < 0) {
                    true
                } else {
                    (!((nf >= 1) &&
                        (nf <= 6) &&
                        (al_truthy(&(xa_typ_all_f64_fields_p(tail(rec)))) ||
                            al_truthy(&(xa_typ_all_i64_fields_p(tail(rec)))))))
                }
            }
        }
    } else {
        None
    }
}

/// Decides whether an expression produces an unboxed `f64` (`xmm`) value under the `$f64` ABI rules.
pub fn xa_o2_f64abi_is_f64_expr_p(expr: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    xa_o2_f64abi_all_f64_loop(vec![expr], kenv, tenv, ftypes, stypes, funs, fn_, curset)
}

/// Builtins that execute strictly in GPRs without boxing or clobbering `$f64` dual-entry invariants.
pub fn xa_o2_f64abi_gpr_bi_p(hn: Val, args: Val, argc: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, hasraw: Val) -> Val {
    if (argc == 1) {
        xa_str_in(
            hn,
            "fx-",
            "not",
            "null",
            "car",
            "cdr",
            "pairp",
            "symbolp",
            "stringp",
            "numberp",
            "vecp",
            "__xa_plain_vec_p",
            "mapp",
            "slicep",
            "f64p",
            "i64-vecp",
            "f64-vecp",
            "f32-vecp",
            "i32-vecp",
            "u8-vecp",
            "string-length",
            "vec-len",
            "f64-vec-len",
            "i64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "u8-vec-sum",
            "slice-len",
            "len"
        )
    } else if (argc == 2) {
        al_or(
            xa_word_pure2_p(hn),
            || al_or(
                xa_str_in(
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
                    "fx<",
                    "fx>",
                    "fx<=",
                    "fx>=",
                    "fx=",
                    "eq",
                    "u8-vec-ref",
                    "i32-vec-ref",
                    "char-code-at",
                    "byte"
                ),
                || al_or(
                    if (hn == "vec-ref") {
                        {
                            let at = xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_);
                            xa_o2_f64abi_nonraw_vec_p(at, stypes, hasraw)
                        }
                    } else {
                        None
                    },
                    || if (hn == "at") {
                        {
                            let at = xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_);
                            al_or(
                                xa_str_in(at, "u8-vec", "i32-vec", "str", "slice", "list", "pair"),
                                || xa_o2_f64abi_nonraw_vec_p(at, stypes, hasraw)
                            )
                        }
                    } else {
                        None
                    }
                )
            )
        )
    } else {
        ((argc == 3) && (hn == "u8-vec-find"))
    }
}

/// Pushes expressions with uniform demand (`f64`/`gpr`/`cond`/`stmt`) onto the `$f64` ABI body checker stack.
pub fn xa_o2_f64abi_push_all(xs: Val, dem: Val, tail_2: Val, kenv: Val, tenv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_o2_f64abi_push_all(tail(xs), dem, tail_2, kenv, tenv, cons(vec![head(xs), dem, tail_2, kenv, tenv], stk))
    }
}

/// Pushes a sequence onto the `$f64` ABI stack, demanding `stmt` for intermediate forms and `dem` for the final form.
pub fn xa_o2_f64abi_push_seq(xs: Val, dem: Val, tail_2: Val, kenv: Val, tenv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if tail(xs).is_none() {
        cons(vec![head(xs), dem, tail_2, kenv, tenv], stk)
    } else {
        xa_o2_f64abi_push_seq(tail(xs), dem, tail_2, kenv, tenv, cons(vec![head(xs), sym("stmt"), None, kenv, tenv], stk))
    }
}

/// Pushes `and`/`or` operands onto the `$f64` ABI stack with `cond` demand on prefix tests.
pub fn xa_o2_f64abi_push_andor(xs: Val, dem: Val, kenv: Val, tenv: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if tail(xs).is_none() {
        cons(vec![head(xs), dem, None, kenv, tenv], stk)
    } else {
        xa_o2_f64abi_push_andor(tail(xs), dem, kenv, tenv, cons(vec![head(xs), sym("cond"), None, kenv, tenv], stk))
    }
}

/// Validates `cond` clauses for `$f64` ABI, requiring an unconditional default clause when `dem` is `f64`.
pub fn xa_o2_f64abi_push_cond(cls: Val, dem: Val, tail_2: Val, kenv: Val, tenv: Val, stk: Val, hasdef: Val) -> Val {
    if cls.is_none() {
        if (al_eq(dem, sym("f64")) && hasdef.is_none()) {
            None
        } else {
            cons(true, stk)
        }
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let isdef = xa_cond_is_default_p(head(cl), xa_avl_get("t", kenv));
            let s1 = xa_o2_f64abi_push_seq(tail(cl), dem, tail_2, kenv, tenv, stk);
            let s2 = (if al_truthy(&(isdef)) { s1 } else { cons(vec![head(cl), sym("cond"), None, kenv, tenv], s1) });
            xa_o2_f64abi_push_cond(tail(cls), dem, tail_2, kenv, tenv, s2, if al_truthy(&(hasdef)) {
                hasdef
            } else {
                (if al_truthy(&(isdef)) { tail(cls).is_none() } else { None })
            })
        }
    }
}

/// Classifies parallel `let` bindings into `f64` vs `gpr` register classes and queues their RHSs for `$f64`
/// ABI checking.
pub fn xa_o2_f64abi_bind_let(bnds: Val, okv: Val, otenv: Val, ckv: Val, ctenv: Val, stk: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    if bnds.is_none() {
        vec![ckv, ctenv, stk]
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() ||
            symbolp(head(b)).is_none() ||
            pairp(tail(b)).is_none() ||
            (!tail(tail(b)).is_none())) {
            None
        } else {
            let vnm = head(b).to_string();
            if ((vnm == "nil") || (vnm == "t")) {
                None
            } else {
                let rhs = nth(1, b);
                let isf = xa_o2_f64abi_is_f64_expr_p(rhs, okv, otenv, ftypes, stypes, funs, fn_, curset);
                let rdem = (if al_truthy(&(isf)) { sym("f64") } else { sym("gpr") });
                let rt = if al_truthy(&(isf)) {
                    "f64"
                } else {
                    xa_o2_f64abi_expr_typ(rhs, otenv, ftypes, stypes, funs, fn_)
                };
                xa_o2_f64abi_bind_let(tail(bnds), okv, otenv, xa_avl_put(vnm, rdem, ckv), xa_avl_put(vnm, rt, ctenv), cons(vec![rhs, rdem, None, okv, otenv], stk), ftypes, stypes, funs, fn_, curset)
            }
        }
    }
}

/// Sequentially classifies `let*` bindings into `f64` vs `gpr` register classes and queues their RHSs.
pub fn xa_o2_f64abi_bind_letstar(bnds: Val, ckv: Val, ctenv: Val, stk: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    if bnds.is_none() {
        vec![ckv, ctenv, stk]
    } else {
        let b = head(bnds);
        if (pairp(b).is_none() ||
            symbolp(head(b)).is_none() ||
            pairp(tail(b)).is_none() ||
            (!tail(tail(b)).is_none())) {
            None
        } else {
            let vnm = head(b).to_string();
            if ((vnm == "nil") || (vnm == "t")) {
                None
            } else {
                let rhs = nth(1, b);
                let isf = xa_o2_f64abi_is_f64_expr_p(rhs, ckv, ctenv, ftypes, stypes, funs, fn_, curset);
                let rdem = (if al_truthy(&(isf)) { sym("f64") } else { sym("gpr") });
                let rt = if al_truthy(&(isf)) {
                    "f64"
                } else {
                    xa_o2_f64abi_expr_typ(rhs, ctenv, ftypes, stypes, funs, fn_)
                };
                xa_o2_f64abi_bind_letstar(tail(bnds), xa_avl_put(vnm, rdem, ckv), xa_avl_put(vnm, rt, ctenv), cons(vec![rhs, rdem, None, ckv, ctenv], stk), ftypes, stypes, funs, fn_, curset)
            }
        }
    }
}

/// Validates and queues arguments to a `$f64` ABI callee, demanding `f64` or type-checked `gpr` per parameter.
pub fn xa_o2_f64abi_push_call_args(args: Val, ptypes: Val, kenv: Val, tenv: Val, stk: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val) -> Val {
    if args.is_none() {
        cons(true, stk)
    } else {
        let pt = (if ptypes.is_none() { 0 } else { head(ptypes) });
        let rpt = (if ptypes.is_none() { None } else { tail(ptypes) });
        if (pt == "f64") {
            xa_o2_f64abi_push_call_args(tail(args), rpt, kenv, tenv, cons(vec![head(args), sym("f64"), None, kenv, tenv], stk), ftypes, stypes, funs, fn_)
        } else if al_truthy(&(xa_o2_f64abi_gpr_arg_ok_p(head(args), pt, kenv, tenv, ftypes, stypes, funs, fn_))) {
            xa_o2_f64abi_push_call_args(tail(args), rpt, kenv, tenv, cons(vec![head(args), sym("gpr"), None, kenv, tenv], stk), ftypes, stypes, funs, fn_)
        } else {
            None
        }
    }
}

/// Dispatches `-O2` `$f64` ABI call-step handling when the callee demands `f64` (no funs entry): recognizes
/// `f64sqrt`/`f64`/`f64[+-*/]`/polymorphic arith/`__xa_raw_f64_ref`/`f64-vec-ref`/`at` on `f64-vec`. Returns
/// `(_ . nstk)` to continue, or nil to fail.
pub fn xa_o2_f64abi_step_call_f64(hn: Val, args: Val, argc: Val, rem: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val) -> Val {
    if ((argc == 1) &&
        ((hn == "f64sqrt") || (hn == "f64-floor") || (hn == "f64-ceil") || (hn == "f64-trunc"))) {
        cons(sym("ok"), cons(vec![head(args), sym("f64"), None, kenv, tenv], rem))
    } else if ((argc == 1) && (hn == "f64")) {
        if al_truthy(&(xa_o2_f64abi_is_f64_expr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn_, curset))) {
            cons(sym("ok"), cons(vec![head(args), sym("f64"), None, kenv, tenv], rem))
        } else if al_truthy(&(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn_))) {
            cons(sym("ok"), cons(vec![head(args), sym("gpr"), None, kenv, tenv], rem))
        } else {
            None
        }
    } else if ((argc == 2) && ((hn == "f64+") || (hn == "f64-") || (hn == "f64*") || (hn == "f64/"))) {
        cons(
            sym("ok"),
            cons(
                vec![head(args), sym("f64"), None, kenv, tenv],
                cons(vec![nth(1, args), sym("f64"), None, kenv, tenv], rem)
            )
        )
    } else if ((argc >= 2) && ((hn == "+") || (hn == "-") || (hn == "*") || (hn == "/"))) {
        if ((argc == 2) || (hn == "+") || (hn == "*")) {
            cons(sym("ok"), xa_o2_f64abi_push_all(args, sym("f64"), None, kenv, tenv, rem))
        } else {
            None
        }
    } else if ((argc == 2) && (hn == "__xa_raw_f64_ref")) {
        let ci = nth(1, args);
        if (numberp(ci) && (ci >= 1) && (ci <= 6)) {
            let at = xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_);
            if (stringp(at) && (xa_o2_f64abi_st_raw_f64_nf(at, stypes) >= ci)) {
                cons(sym("ok"), cons(vec![head(args), sym("gpr"), None, kenv, tenv], rem))
            } else {
                None
            }
        } else {
            None
        }
    } else if ((argc == 2) &&
        ((hn == "f64-vec-ref") ||
            ((hn == "at") &&
                (xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_) == "f64-vec"))) &&
        (xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_) == "f64-vec") &&
        al_truthy(&(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn_)))) {
        cons(
            sym("ok"),
            cons(
                vec![head(args), sym("gpr"), None, kenv, tenv],
                cons(vec![nth(1, args), sym("gpr"), None, kenv, tenv], rem)
            )
        )
    } else if ((argc == 2) &&
        al_truthy(&(xa_word_f64load_p(hn))) &&
        (xa_o2_f64abi_expr_typ(head(args), tenv, ftypes, stypes, funs, fn_) == "str") &&
        al_truthy(&(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn_)))) {
        cons(
            sym("ok"),
            cons(
                vec![head(args), sym("gpr"), None, kenv, tenv],
                cons(vec![nth(1, args), sym("gpr"), None, kenv, tenv], rem)
            )
        )
    } else {
        None
    }
}

/// Dispatches `-O2` `$f64` ABI call-step handling when the callee has no funs entry and the demand is not
/// `f64`: covers polymorphic numeric/boolean comparisons and non-allocating GPR builtins. Returns
/// `(_ . nstk)` to continue, or nil to fail.
pub fn xa_o2_f64abi_step_call_gpr(hn: Val, args: Val, argc: Val, rem: Val, kenv: Val, tenv: Val, ftypes: Val, stypes: Val, funs: Val, fn_: Val, curset: Val, hasraw: Val) -> Val {
    if ((argc == 2) && ((hn == "f64<") || (hn == "f64>") || (hn == "f64="))) {
        cons(
            sym("ok"),
            cons(
                vec![head(args), sym("f64"), None, kenv, tenv],
                cons(vec![nth(1, args), sym("f64"), None, kenv, tenv], rem)
            )
        )
    } else if ((argc == 2) && ((hn == "<") || (hn == ">") || (hn == "="))) {
        if (al_truthy(&(xa_o2_f64abi_is_f64_expr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn_, curset))) &&
            al_truthy(&(xa_o2_f64abi_is_f64_expr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn_, curset)))) {
            cons(
                sym("ok"),
                cons(
                    vec![head(args), sym("f64"), None, kenv, tenv],
                    cons(vec![nth(1, args), sym("f64"), None, kenv, tenv], rem)
                )
            )
        } else if (al_truthy(&(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn_))) &&
            al_truthy(&(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn_)))) {
            cons(
                sym("ok"),
                cons(
                    vec![head(args), sym("gpr"), None, kenv, tenv],
                    cons(vec![nth(1, args), sym("gpr"), None, kenv, tenv], rem)
                )
            )
        } else {
            None
        }
    } else if ((argc == 2) && ((hn == "<=") || (hn == ">="))) {
        if (al_truthy(&(xa_o2_f64abi_fixexpr_p(head(args), kenv, tenv, ftypes, stypes, funs, fn_))) &&
            al_truthy(&(xa_o2_f64abi_fixexpr_p(nth(1, args), kenv, tenv, ftypes, stypes, funs, fn_)))) {
            cons(
                sym("ok"),
                cons(
                    vec![head(args), sym("gpr"), None, kenv, tenv],
                    cons(vec![nth(1, args), sym("gpr"), None, kenv, tenv], rem)
                )
            )
        } else {
            None
        }
    } else if al_truthy(&(xa_o2_f64abi_gpr_bi_p(hn, args, argc, kenv, tenv, ftypes, stypes, funs, fn_, hasraw))) {
        cons(sym("ok"), xa_o2_f64abi_push_all(args, sym("gpr"), None, kenv, tenv, rem))
    } else {
        None
    }
}

/// Explicit-stack verifier confirming a function body can execute completely unboxed under the `$f64`
/// dual-entry calling convention.
pub fn xa_o2_f64abi_body_loop(stk: Val, fn_: Val, arity: Val, ftypes: Val, stypes: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = nth(0, it);
        let dem = nth(1, it);
        let tail_2 = nth(2, it);
        let kenv = nth(3, it);
        let tenv = nth(4, it);
        if (expr.is_none() || al_eq(expr, true)) {
            if al_eq(dem, sym("f64")) {
                None
            } else {
                xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
            }
        } else if numberp(expr) {
            if ((!(al_eq(dem, sym("f64")))) && al_truthy(&(xa_fixnum_fits(expr)))) {
                xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
            } else {
                None
            }
        } else if symbolp(expr) {
            let nm = expr.to_string();
            let khit = xa_avl_get(nm, kenv);
            if khit.is_none() {
                if ((!(al_eq(dem, sym("f64")))) && ((nm == "t") || (nm == "nil"))) {
                    xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                } else {
                    None
                }
            } else {
                let kd = tail(khit);
                if al_eq(kd, sym("f64")) {
                    if (al_eq(dem, sym("f64")) || al_eq(dem, sym("stmt"))) {
                        xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    } else {
                        None
                    }
                } else if al_eq(dem, sym("f64")) {
                    None
                } else {
                    xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                }
            }
        } else if (pairp(expr).is_none() || symbolp(head(expr)).is_none()) {
            None
        } else {
            let hn = head(expr).to_string();
            let args = tail(expr);
            let argc = xa_list_len(args);
            if (hn == "quote") {
                if al_eq(dem, sym("f64")) {
                    None
                } else {
                    let qv = head(args);
                    if (qv.is_none() || symbolp(qv) || (numberp(qv) && al_truthy(&(xa_fixnum_fits(qv))))) {
                        xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    } else {
                        None
                    }
                }
            } else if (hn == "if") {
                if (al_eq(dem, sym("f64")) && (!(argc == 3))) {
                    None
                } else if ((argc < 2) || (argc > 3)) {
                    None
                } else {
                    let s1 = (if (argc == 3) { cons(vec![nth(2, args), dem, tail_2, kenv, tenv], rem) } else { rem });
                    let s2 = cons(vec![nth(1, args), dem, tail_2, kenv, tenv], s1);
                    let s3 = cons(vec![head(args), sym("cond"), None, kenv, tenv], s2);
                    xa_o2_f64abi_body_loop(s3, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                }
            } else if (hn == "progn") {
                if args.is_none() {
                    if al_eq(dem, sym("f64")) {
                        None
                    } else {
                        xa_o2_f64abi_body_loop(rem, fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    }
                } else {
                    xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(args, dem, tail_2, kenv, tenv, rem), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                }
            } else if ((hn == "and") || (hn == "or")) {
                if al_eq(dem, sym("f64")) {
                    None
                } else {
                    let ad = (if al_eq(dem, sym("stmt")) { sym("cond") } else { dem });
                    xa_o2_f64abi_body_loop(xa_o2_f64abi_push_andor(args, ad, kenv, tenv, rem), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                }
            } else if (hn == "cond") {
                let cr = xa_o2_f64abi_push_cond(args, dem, tail_2, kenv, tenv, rem, None);
                if cr.is_none() {
                    None
                } else {
                    xa_o2_f64abi_body_loop(tail(cr), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                }
            } else if (hn == "let") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    None
                } else {
                    let lr = xa_o2_f64abi_bind_let(head(args), kenv, tenv, kenv, tenv, rem, ftypes, stypes, funs, fn_, curset);
                    if lr.is_none() {
                        None
                    } else {
                        xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(tail(args), dem, tail_2, nth(0, lr), nth(1, lr), nth(2, lr)), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    }
                }
            } else if (hn == "let*") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    None
                } else {
                    let lr = xa_o2_f64abi_bind_letstar(head(args), kenv, tenv, rem, ftypes, stypes, funs, fn_, curset);
                    if lr.is_none() {
                        None
                    } else {
                        xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(tail(args), dem, tail_2, nth(0, lr), nth(1, lr), nth(2, lr)), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    }
                }
            } else if (!((xa_sb_has_p(hn, kenv)).is_none())) {
                None
            } else {
                let cfrec = xa_sb_get_val(hn, funs);
                if (!cfrec.is_none()) {
                    if (!(argc == nth(1, cfrec))) {
                        None
                    } else if (al_truthy(&(xa_sb_has_p(hn, curset))) && (al_eq(dem, sym("f64")) || al_eq(dem, sym("stmt")))) {
                        let cfhit = xa_sb_get_val(hn, ftypes);
                        let cpt = (if cfhit.is_none() { None } else { head(cfhit) });
                        let pr = xa_o2_f64abi_push_call_args(args, cpt, kenv, tenv, rem, ftypes, stypes, funs, fn_);
                        if pr.is_none() {
                            None
                        } else {
                            xa_o2_f64abi_body_loop(tail(pr), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                        }
                    } else {
                        let rai = xa_o2_f64abi_raw_acc_fn_info(hn, funs, ftypes, stypes);
                        if (al_eq(dem, sym("f64")) &&
                            (!rai.is_none()) &&
                            al_truthy(&(xa_o2_f64abi_gpr_arg_ok_p(head(args), head(rai), kenv, tenv, ftypes, stypes, funs, fn_)))) {
                            xa_o2_f64abi_body_loop(cons(vec![head(args), sym("gpr"), None, kenv, tenv], rem), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                        } else {
                            None
                        }
                    }
                } else if al_eq(dem, sym("f64")) {
                    let sr = xa_o2_f64abi_step_call_f64(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn_, curset);
                    if sr.is_none() {
                        None
                    } else {
                        xa_o2_f64abi_body_loop(tail(sr), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    }
                } else {
                    let sr = xa_o2_f64abi_step_call_gpr(hn, args, argc, rem, kenv, tenv, ftypes, stypes, funs, fn_, curset, hasraw);
                    if sr.is_none() {
                        None
                    } else {
                        xa_o2_f64abi_body_loop(tail(sr), fn_, arity, ftypes, stypes, funs, curset, hasraw)
                    }
                }
            }
        }
    }
}

/// Checks whether a candidate function body satisfies `$f64` dual-entry ABI rules against `curset`.
pub fn xa_o2_f64abi_fn_ok_p(fn_: Val, ftypes: Val, stypes: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    let frec = xa_sb_get_val(fn_, funs);
    let arity = nth(1, frec);
    let params = nth(2, frec);
    let body = nth(3, frec);
    let fhit = xa_sb_get_val(fn_, ftypes);
    let ptypes = (if fhit.is_none() { None } else { head(fhit) });
    let ep = xa_o2_f64abi_bind_params(params, ptypes, None, None);
    xa_o2_f64abi_body_loop(xa_o2_f64abi_push_seq(body, sym("f64"), true, head(ep), tail(ep), None), fn_, arity, ftypes, stypes, funs, curset, hasraw)
}

/// Optimistically seeds unmutated, uncaptured `f64`-returning functions (1-6 params, 1-4 `f64` params) for
/// `$f64` ABI fixpoint.
pub fn xa_o2_f64abi_seed(names: Val, funs: Val, ftypes: Val, cands: Val, candlist: Val) -> Val {
    if names.is_none() {
        cons(cands, candlist)
    } else {
        let fn_ = head(names);
        if (fn_.len() == 0) {
            xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
        } else {
            let frec = xa_sb_get_val(fn_, funs);
            let arity = nth(1, frec);
            let params = nth(2, frec);
            let body = nth(3, frec);
            let fhit = xa_sb_get_val(fn_, ftypes);
            if ((head(frec) == 0) ||
                body.is_none() ||
                (arity < 1) ||
                (arity > 6) ||
                fhit.is_none() ||
                (!(tail(fhit) == "f64"))) {
                xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
            } else if (xa_o2_f64abi_count_f64(params, head(fhit), None, 0)).is_none() {
                xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
            } else {
                let mres = xa_analyze_fn_body_with(params, body);
                if (head(mres).is_none() && (nth(1, mres)).is_none() && (nth(2, mres)).is_none()) {
                    xa_o2_f64abi_seed(tail(names), funs, ftypes, xa_sb_put(fn_, true, cands), cons(fn_, candlist))
                } else {
                    xa_o2_f64abi_seed(tail(names), funs, ftypes, cands, candlist)
                }
            }
        }
    }
}

/// Prunes any `$f64` ABI candidate whose body fails verification under the current surviving set.
pub fn xa_o2_f64abi_fixpt_step(todo: Val, ftypes: Val, stypes: Val, funs: Val, curset: Val, hasraw: Val, nextset: Val, nextlist: Val, changed: Val) -> Val {
    if todo.is_none() {
        if al_truthy(&(changed)) {
            xa_o2_f64abi_fixpt(nextlist, ftypes, stypes, funs, nextset, hasraw)
        } else {
            curset
        }
    } else {
        let fn_ = head(todo);
        if al_truthy(&(xa_o2_f64abi_fn_ok_p(fn_, ftypes, stypes, funs, curset, hasraw))) {
            xa_o2_f64abi_fixpt_step(tail(todo), ftypes, stypes, funs, curset, hasraw, xa_sb_put(fn_, true, nextset), cons(fn_, nextlist), changed)
        } else {
            xa_o2_f64abi_fixpt_step(tail(todo), ftypes, stypes, funs, curset, hasraw, nextset, nextlist, true)
        }
    }
}

/// Greatest-fixpoint loop converging on the set of functions eligible for unboxed `$f64` cross-call entry points.
pub fn xa_o2_f64abi_fixpt(candlist: Val, ftypes: Val, stypes: Val, funs: Val, curset: Val, hasraw: Val) -> Val {
    if candlist.is_none() {
        None
    } else {
        xa_o2_f64abi_fixpt_step(candlist, ftypes, stypes, funs, curset, hasraw, None, None, None)
    }
}

/// Computes the `$f64` dual-entry ABI table (when whole-program `-O2`, untraced, non-sandbox, no
/// contracts/retguard) and stores it in `lintbl` slot 7.
pub fn xa_o2_attach_f64abi(mod_: Val) -> Val {
    if (xa_cmod_o2_p(mod_).is_none() ||
        (!(xa_cmod_xcmobjpfx(mod_).len() == 0)) ||
        (!xa_cmod_xcmprof(mod_).is_none()) ||
        al_truthy(&(xa_cmod_sandbox_p(mod_))) ||
        al_truthy(&({
            let tfn = xa_cmod_trace_fn(mod_);
            if tfn.is_none() {
                None
            } else {
                (tfn.len() > 0)
            }
        })) ||
        al_truthy(&(xa_cmod_contracts_p(mod_))) ||
        (!xa_cmod_retguard(mod_).is_none())) {
        mod_
    } else {
        let tt = xa_cmod_typtbl(mod_);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        let hasraw = xa_o2_mod_has_raw_struct_p(mod_);
        let sr = xa_o2_f64abi_seed(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), ft, None, None);
        let f64t = xa_o2_f64abi_fixpt(tail(sr), ft, st, xa_cmod_xcmfuns(mod_), head(sr), hasraw);
        if f64t.is_none() {
            mod_
        } else {
            let lt = xa_cmod_lintbl(mod_);
            let nlt = vec![
                xa_lintbl_cons(lt),
                xa_lintbl_vec(lt),
                xa_lintbl_map(lt),
                xa_lintbl_rev(lt),
                xa_lintbl_noalloc(lt),
                xa_lintbl_total(lt),
                xa_lintbl_bce(lt),
                f64t
            ];
            xa_cmod_set_lintbl(mod_, nlt)
        }
    }
}

/// --- -O2 Exact Multi-Value Producer Detector ---
/// Returns the tail (result-producing) expression of a non-empty sequence for multi-value return analysis.
pub fn xa_o2_mv_last_expr(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_o2_mv_last_expr(tail(xs))
    }
}

/// Recognizes an unshadowed `t` catch-all test in a `cond` clause.
pub fn xa_cond_is_default_p(test: Val, shadow_t: Val) -> Val {
    ((test == true) && shadow_t.is_none())
}

/// Recognizes an `else` or `t` default arm head in a `case` form.
pub fn xa_case_is_def_head_p(hd: Val) -> Val {
    if symbolp(hd).is_none() {
        None
    } else {
        let nm = hd.to_string();
        ((nm == "else") || (nm == "t"))
    }
}

/// Queues `cond` clause tail expressions for exact multi-value checking, failing if the final clause lacks `t`.
pub fn xa_o2_mv_push_cond(cls: Val, curfn: Val, depth: Val, shad: Val, stk: Val) -> Val {
    if cls.is_none() {
        None
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let nstk = cons(vec![xa_o2_mv_last_expr(tail(cl)), curfn, depth, shad], stk);
            if tail(cls).is_none() {
                if al_truthy(&(xa_cond_is_default_p(head(cl), xa_avl_get("t", shad)))) {
                    cons(true, nstk)
                } else {
                    None
                }
            } else {
                xa_o2_mv_push_cond(tail(cls), curfn, depth, shad, nstk)
            }
        }
    }
}

/// Queues `case` clause tail expressions for exact multi-value checking, failing if no `else`/`t` default arm exists.
pub fn xa_o2_mv_push_case(cls: Val, hasdef: Val, curfn: Val, depth: Val, shad: Val, stk: Val) -> Val {
    if cls.is_none() {
        if al_truthy(&(hasdef)) {
            cons(true, stk)
        } else {
            None
        }
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            let isdef = (if al_truthy(&(hasdef)) { hasdef } else { xa_case_is_def_head_p(head(cl)) });
            let nstk = cons(vec![xa_o2_mv_last_expr(tail(cl)), curfn, depth, shad], stk);
            xa_o2_mv_push_case(tail(cls), isdef, curfn, depth, shad, nstk)
        }
    }
}

/// Forms (`funcall`, `apply`, `catch-return`, `return-val`) treated as opaque/multi-value in single-return inference.
pub fn xa_o2_single_ret_opaque_p(hn: Val) -> Val {
    let bn = xa_bi_name(hn);
    ((bn == "funcall") || ((bn == "apply") || ((bn == "catch-return") || (bn == "return-val"))))
}

/// Checks whether a direct/known-fn tail call provably returns 1 value via declared arity or cycle-guarded body check.
pub fn xa_o2_single_ret_call_target(hn: Val, check_arity: Val, argc: Val, stk: Val, seen: Val, tables: Val) -> Val {
    let frec = xa_sb_get_val(hn, head(tables));
    let declared = xa_sb_get_val(hn, nth(2, tables));
    if frec.is_none() {
        if (!(al_truthy(&(xa_sb_has_p(string_downcase(hn), nth(1, tables)))))) {
            if al_truthy(&(xa_builtin_info(xa_bi_name(hn)))) {
                xa_o2_single_ret_loop(stk, seen, tables)
            } else {
                None
            }
        } else {
            None
        }
    } else if (!declared.is_none()) {
        if (declared == 1) {
            xa_o2_single_ret_loop(stk, seen, tables)
        } else {
            None
        }
    } else if (!((xa_sb_has_p(hn, seen)).is_none())) {
        xa_o2_single_ret_loop(stk, seen, tables)
    } else if ((check_arity.is_none() || (argc == nth(1, frec))) && pairp(nth(3, frec))) {
        xa_o2_single_ret_loop(cons(vec![xa_o2_mv_last_expr(nth(3, frec)), hn, 0, xa_sym_set_add_list(nth(2, frec), None)], stk), xa_avl_put(hn, true, seen), tables)
    } else {
        None
    }
}

/// Checks whether a direct tail call provably returns 1 value via declared arity or transitive body inspection.
pub fn xa_o2_single_ret_call(hn: Val, args: Val, stk: Val, seen: Val, tables: Val) -> Val {
    xa_o2_single_ret_call_target(hn, true, xa_list_len(args), stk, seen, tables)
}

/// Check every operand that short-circuit evaluation may return.
pub fn xa_o2_single_ret_push(args: Val, curfn: Val, shad: Val, stk: Val) -> Val {
    if args.is_none() {
        stk
    } else {
        xa_o2_single_ret_push(tail(args), curfn, shad, cons(vec![head(args), curfn, 0, shad], stk))
    }
}

/// Explicit-stack verifier proving every tail leaf of an undeclared callee returns 1 value (failing closed on opaque ops).
pub fn xa_o2_single_ret_loop(stk: Val, seen: Val, tables: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let item = head(stk);
        let rem = tail(stk);
        let expr = head(item);
        let curfn = nth(1, item);
        let shad = nth(3, item);
        if pairp(expr).is_none() {
            xa_o2_single_ret_loop(rem, seen, tables)
        } else if symbolp(head(expr)).is_none() {
            None
        } else {
            let hn = head(expr).to_string();
            let bn = xa_bi_name(hn);
            let args = tail(expr);
            if (!((xa_sb_has_p(hn, shad)).is_none())) {
                None
            } else if ((hn == "quote") || (hn == "lambda")) {
                xa_o2_single_ret_loop(rem, seen, tables)
            } else if (hn == "values") {
                if (xa_list_len(args) == 1) {
                    xa_o2_single_ret_loop(rem, seen, tables)
                } else {
                    None
                }
            } else if (hn == "__xa_uniq") {
                if pairp(tail(args)) {
                    xa_o2_single_ret_loop(cons(vec![nth(1, args), curfn, 0, shad], rem), seen, tables)
                } else {
                    None
                }
            } else if (((bn == "funcall") || (bn == "apply")) && (xa_sb_has_p(hn, head(tables))).is_none()) {
                if (pairp(args) && symbolp(head(args)) && (!head(args).is_none()) && (!(al_eq(head(args), true)))) {
                    let tnm = head(args).to_string();
                    let ta = xa_bi_alias_p(tnm);
                    let tb = (if al_truthy(&(ta)) { xa_bi_name(tnm) } else { tnm });
                    if ((tb == "funcall") || (tb == "apply")) {
                        None
                    } else if ((!al_truthy(&(ta))) && (!((xa_sb_has_p(tb, shad)).is_none()))) {
                        None
                    } else if al_truthy(&(ta)) {
                        if (!xa_builtin_info(tb).is_none()) {
                            xa_o2_single_ret_loop(rem, seen, tables)
                        } else {
                            None
                        }
                    } else if al_truthy(&(xa_sb_has_p(tb, head(tables)))) {
                        xa_o2_single_ret_call_target(tb, None, 0, rem, seen, tables)
                    } else if ((!(al_truthy(&(xa_sb_has_p(string_downcase(tb), nth(1, tables)))))) &&
                        (!xa_builtin_info(tb).is_none())) {
                        xa_o2_single_ret_loop(rem, seen, tables)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else if (al_truthy(&(xa_o2_single_ret_opaque_p(hn))) && (xa_sb_has_p(hn, head(tables))).is_none()) {
                None
            } else if (hn == "if") {
                if pairp(tail(args)).is_none() {
                    None
                } else {
                    let s1 = (if pairp(tail(tail(args))) { cons(vec![nth(2, args), curfn, 0, shad], rem) } else { rem });
                    let s2 = cons(vec![nth(1, args), curfn, 0, shad], s1);
                    xa_o2_single_ret_loop(s2, seen, tables)
                }
            } else if ((hn == "and") || (hn == "or")) {
                xa_o2_single_ret_loop(xa_o2_single_ret_push(args, curfn, shad, rem), seen, tables)
            } else if ((hn == "progn") || (hn == "with-arena")) {
                if pairp(args).is_none() {
                    xa_o2_single_ret_loop(rem, seen, tables)
                } else {
                    xa_o2_single_ret_loop(cons(vec![xa_o2_mv_last_expr(args), curfn, 0, shad], rem), seen, tables)
                }
            } else if ((hn == "let") || (hn == "let*")) {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    None
                } else {
                    let nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(head(args), None), shad);
                    xa_o2_single_ret_loop(cons(vec![xa_o2_mv_last_expr(tail(args)), curfn, 0, nshad], rem), seen, tables)
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                    None
                } else {
                    let nshad = xa_sym_set_add_list(head(args), shad);
                    xa_o2_single_ret_loop(cons(vec![xa_o2_mv_last_expr(tail(tail(args))), curfn, 0, nshad], rem), seen, tables)
                }
            } else if (hn == "cond") {
                let res = xa_o2_mv_push_cond(args, curfn, 0, shad, rem);
                if res.is_none() {
                    None
                } else {
                    xa_o2_single_ret_loop(tail(res), seen, tables)
                }
            } else if (hn == "case") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    None
                } else {
                    let res = xa_o2_mv_push_case(tail(args), None, curfn, 0, shad, rem);
                    if res.is_none() {
                        None
                    } else {
                        xa_o2_single_ret_loop(tail(res), seen, tables)
                    }
                }
            } else if (hn == "->>") {
                if pairp(args).is_none() {
                    None
                } else if tail(args).is_none() {
                    xa_o2_single_ret_loop(cons(vec![head(args), curfn, 0, shad], rem), seen, tables)
                } else {
                    let ls = xa_o2_mv_last_expr(tail(args));
                    if symbolp(ls) {
                        let lhn = ls.to_string();
                        if ((!((xa_sb_has_p(lhn, shad)).is_none())) ||
                            (al_truthy(&(xa_o2_single_ret_opaque_p(lhn))) && (xa_sb_has_p(lhn, head(tables))).is_none())) {
                            None
                        } else {
                            xa_o2_single_ret_call_target(lhn, None, 0, rem, seen, tables)
                        }
                    } else if (pairp(ls) && symbolp(head(ls))) {
                        let lhn = head(ls).to_string();
                        if ((!((xa_sb_has_p(lhn, shad)).is_none())) ||
                            (al_truthy(&(xa_o2_single_ret_opaque_p(lhn))) && (xa_sb_has_p(lhn, head(tables))).is_none())) {
                            None
                        } else {
                            xa_o2_single_ret_call_target(lhn, None, 0, rem, seen, tables)
                        }
                    } else {
                        None
                    }
                }
            } else {
                xa_o2_single_ret_call(hn, args, rem, seen, tables)
            }
        }
    }
}

/// Proves a direct call can replace its primary value with a scalar temporary without losing secondary values.
pub fn xa_o2_function_single_ret_p(callee: Val, funs: Val, globs: Val, retcnts: Val) -> Val {
    let declared = xa_sb_get_val(callee, retcnts);
    let frec = xa_sb_get_val(callee, funs);
    if (declared == 1) {
        true
    } else if (!declared.is_none()) {
        None
    } else if (frec.is_none() || (pairp(nth(3, frec))).is_none()) {
        None
    } else {
        xa_o2_single_ret_loop(vec![vec![xa_o2_mv_last_expr(nth(3, frec)), callee, 0, xa_sym_set_add_list(nth(2, frec), None)]], xa_avl_put(callee, true, None), vec![funs, globs, retcnts])
    }
}

/// === Post-PWF R1-D: Derived block-param elimination (`xa-air-opt-r1-dedup-phi-fn`) & loop-header fixnum unboxing (`xa-air-opt-r1-unbox-lh-fn`) ===
/// Drop element at index `drop-i` from list `xs`.
// local
fn xa_air_r1_drop_nth(xs: Val, i: i64, drop_i: i64, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_r1_drop_nth(tail(xs), al_wrap((i + 1)), drop_i, (if (i == drop_i) { acc } else { cons(head(xs), acc) }))
    }
}

/// Collect single-dst defs across all blocks into `def-m`.
// local
fn xa_air_r1_defm_insts(insts: Vec<Val>, i: i64, n: i64, def_m: Val) -> Val {
    if (i >= n) {
        def_m
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        xa_air_r1_defm_insts(insts, al_wrap((i + 1)), n, if (pairp(ds) && tail(ds).is_none()) {
            map_put(def_m, xa_air_v_dst_name(head(ds)), ins)
        } else {
            def_m
        })
    }
}

// local
fn xa_air_r1_defm_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val) -> Val {
    if (b >= nb) {
        def_m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_r1_defm_blks(blocks, al_wrap((b + 1)), nb, xa_air_r1_defm_insts(insts, 0, insts.len(), def_m))
    }
}

/// Classify `arg-j` as a pure derivation of `arg-k`: `('fixw)`, `('shl K)`, or `('fw-and-shl3 M)`, else nil.
// local
fn xa_air_r1_derive_kind(aj: Val, ak: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(aj), sym("var")) && al_eq(xa_air_v_op_tag(ak), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(aj));
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let kn = xa_air_v_op_arg1(ak);
            if ((op == "l.fix.word") &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
                let w0 = xa_air_v_op_arg1(nth(0, as_));
                if (w0 == kn) {
                    vec![sym("fixw")]
                } else {
                    let ai = def_m.get(w0);
                    if (ai.is_none() || (!(xa_air_inst_op(ai).to_string() == "l.and"))) {
                        None
                    } else {
                        let aas = xa_air_inst_args(ai);
                        if (!((xa_list_len(aas) == 2) &&
                            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))))) {
                            None
                        } else {
                            let si = def_m.get(xa_air_v_op_arg1(nth(0, aas)));
                            if ((!si.is_none()) &&
                                (xa_air_inst_op(si).to_string() == "l.shl") &&
                                (xa_list_len(xa_air_inst_args(si)) == 2) &&
                                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) &&
                                (xa_air_v_op_arg1(nth(0, xa_air_inst_args(si))) == kn) &&
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) &&
                                (xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))) == 3)) {
                                vec![sym("fw-and-shl3"), xa_air_v_op_arg1(nth(1, aas))]
                            } else {
                                None
                            }
                        }
                    }
                }
            } else if ((op == "l.shl") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == kn) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                (xa_air_v_op_arg1(nth(1, as_)) >= 1) &&
                (xa_air_v_op_arg1(nth(1, as_)) <= 63)) {
                vec![sym("shl"), xa_air_v_op_arg1(nth(1, as_))]
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r1_edges_derive(edges: Val, j: i64, k: i64, def_m: Val, spec: Val) -> Val {
    if edges.is_none() {
        spec
    } else {
        let es = head(edges);
        let n = xa_list_len(es);
        if ((j >= n) || (k >= n)) {
            None
        } else {
            let d = xa_air_r1_derive_kind(nth(j, es), nth(k, es), def_m);
            if d.is_none() {
                None
            } else if spec.is_none() {
                xa_air_r1_edges_derive(tail(edges), j, k, def_m, d)
            } else if (d == spec) {
                xa_air_r1_edges_derive(tail(edges), j, k, def_m, spec)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r1_find_k(k: i64, np: i64, j: i64, edges: Val, def_m: Val) -> Val {
    if (k >= np) {
        None
    } else if (k == j) {
        xa_air_r1_find_k(al_wrap((k + 1)), np, j, edges, def_m)
    } else {
        let d = xa_air_r1_edges_derive(edges, j, k, def_m, None);
        if (!d.is_none()) {
            cons(k, d)
        } else {
            xa_air_r1_find_k(al_wrap((k + 1)), np, j, edges, def_m)
        }
    }
}

// local
fn xa_air_r1_find_phi_pair(j: i64, np: i64, ps: Val, insts: Vec<Val>, edges: Val, def_m: Val) -> Val {
    if (j >= np) {
        None
    } else {
        let pjn = xa_air_v_dst_name(nth(j, ps));
        let hit = if al_truthy(&(xa_air_r1_pinned_uses_var_p(insts, 0, insts.len(), pjn))) {
            None
        } else {
            xa_air_r1_find_k(0, np, j, edges, def_m)
        };
        if (!hit.is_none()) {
            vec![j, head(hit), tail(hit)]
        } else {
            xa_air_r1_find_phi_pair(al_wrap((j + 1)), np, ps, insts, edges, def_m)
        }
    }
}

// local
fn xa_air_r1_dedup_ops(tas: Val, tnm: Val, drop_j: i64, acc: Val) -> Val {
    if tas.is_none() {
        reverse(acc)
    } else {
        let a = head(tas);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a) == tnm)) {
            xa_air_r1_dedup_ops(tail(tas), tnm, drop_j, cons(vec![sym("blk-ref"), tnm, xa_air_r1_drop_nth(xa_air_v_op_arg2(a), 0, drop_j, None)], acc))
        } else {
            xa_air_r1_dedup_ops(tail(tas), tnm, drop_j, cons(a, acc))
        }
    }
}

// local
fn xa_air_r1_dedup_apply(blocks: Vec<Val>, b: i64, nb: i64, tid: i64, tnm: Val, drop_j: i64, pins_list: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm0 = xa_air_blk_term(blk);
        let tm1 = if tm0.is_none() {
            None
        } else {
            xa_air_mk_term(
                xa_air_term_op(tm0),
                xa_air_r1_dedup_ops(xa_air_term_args(tm0), tnm, drop_j, None),
                xa_air_term_src(tm0),
                xa_air_term_attrs(tm0)
            )
        };
        let ps1 = if (b == tid) {
            xa_air_r1_drop_nth(xa_air_blk_params(blk), 0, drop_j, None)
        } else {
            xa_air_blk_params(blk)
        };
        let i0 = xa_air_blk_insts(blk);
        let i1 = if (b == tid) {
            xa_air_r1_prepend_vec(pins_list, i0, 0, i0.len(), reverse(pins_list))
        } else {
            i0
        };
        let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, i1, tm1, xa_air_blk_attrs(blk));
        xa_air_r1_dedup_apply(blocks, al_wrap((b + 1)), nb, tid, tnm, drop_j, pins_list, cons(nblk, acc))
    }
}

// local
fn xa_air_r1_dedup_scan(blocks: Vec<Val>, b: i64, nb: i64, in_m: Val, def_m: Val, vt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let np = xa_list_len(ps);
        let es = in_m.get(b);
        if ((b == 0) ||
            (np < 2) ||
            es.is_none() ||
            al_eq(es, sym("sw")) ||
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header")))) {
            xa_air_r1_dedup_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
        } else {
            let hit = xa_air_r1_find_phi_pair(0, np, ps, xa_air_blk_insts(blk), es, def_m);
            if hit.is_none() {
                xa_air_r1_dedup_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
            } else {
                let j = nth(0, hit);
                let k = nth(1, hit);
                let spec = nth(2, hit);
                let pj = nth(j, ps);
                let pk = nth(k, ps);
                let pjn = xa_air_v_dst_name(pj);
                let pkn = xa_air_v_dst_name(pk);
                let pins_l = (if al_eq(head(spec), sym("fixw")) { vec![
                    xa_air_mk_inst(
                        vec![vec![pjn, xa_air_v_dst_type(pj)]],
                        "l.fix.word",
                        vec![vec![sym("var"), pkn]],
                        None,
                        None,
                        None
                    )
                ] } else { (if al_eq(head(spec), sym("fw-and-shl3")) { {
                    let t0 = xa_air_opt_loop_fresh_blk(concat("_r1ds_", pjn, "_"), "", j, vt, HashMap::new());
                    let t1 = xa_air_opt_loop_fresh_blk(concat("_r1da_", pjn, "_"), "", j, vt, map_put(HashMap::new(), t0, true));
                    vec![
                        xa_air_mk_inst(
                            vec![vec![t0, "i64"]],
                            "l.shl",
                            vec![vec![sym("var"), pkn], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![t1, "i64"]],
                            "l.and",
                            vec![vec![sym("var"), t0], vec![sym("imm-i"), nth(1, spec)]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![pjn, xa_air_v_dst_type(pj)]],
                            "l.fix.word",
                            vec![vec![sym("var"), t1]],
                            None,
                            None,
                            None
                        )
                    ]
                } } else { vec![
                    xa_air_mk_inst(
                        vec![vec![pjn, xa_air_v_dst_type(pj)]],
                        "l.shl",
                        vec![vec![sym("var"), pkn], vec![sym("imm-i"), nth(1, spec)]],
                        None,
                        None,
                        None
                    )
                ] }) });
                vec![b, xa_air_blk_name(blk), j, pins_l]
            }
        }
    }
}

// local
fn xa_air_r1_dedup_loop(fn_: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, HashMap::new());
        let def_m = xa_air_r1_defm_blks(blocks, 0, nb, HashMap::new());
        let hit = xa_air_r1_dedup_scan(blocks, 1, nb, in_m, def_m, vt);
        if hit.is_none() {
            fn_
        } else {
            let nfn = xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_r1_dedup_apply(blocks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), None)
                )
            );
            xa_air_r1_dedup_loop(nfn, al_wrap((rounds - 1)))
        }
    }
}

/// Public entry: Eliminate redundant derived `l.shl` / `l.fix.word` / `fw-and-shl3` block parameters (up to 6 rounds).
pub fn xa_air_opt_r1_dedup_phi_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r1_dedup_loop(fn_, 6)
    }
}

/// --- General non-counted loop-header `val (fix)` -> `i64` raw parameter unboxer ---
/// Check that `pnm` is ONLY used in `l.val.bits pnm` or pass-through into `hnm` at any `fix`-typed slot in `ok-slots`.
// local
fn xa_air_r1_lh_ops_ok_p(as_: Val, pnm: Val, hnm: Val, ok_slots: Val) -> Val {
    if as_.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) && (xa_air_v_op_arg1(head(as_)) == pnm)) {
        None
    } else if al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) {
        let tn = xa_air_v_op_arg1(head(as_));
        let bargs = xa_air_v_op_arg2(head(as_));
        if al_truthy(&(xa_air_r1_lh_bargs_ok_p(bargs, 0, pnm, (tn == hnm), ok_slots))) {
            xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)
        } else {
            None
        }
    } else if al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")) {
        let br = xa_air_v_op_arg2(head(as_));
        if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
            if (!(al_truthy(&(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(br), map_put(HashMap::new(), pnm, true)))))) {
                xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        xa_air_r1_lh_ops_ok_p(tail(as_), pnm, hnm, ok_slots)
    }
}

// local
fn xa_air_r1_lh_bargs_ok_p(bargs: Val, i: i64, pnm: Val, same_h: Val, ok_slots: Val) -> Val {
    if bargs.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(bargs)), sym("var")) && (xa_air_v_op_arg1(head(bargs)) == pnm)) {
        if al_truthy(&(same_h)) {
            if ok_slots.contains_key(i) {
                xa_air_r1_lh_bargs_ok_p(tail(bargs), al_wrap((i + 1)), pnm, same_h, ok_slots)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        xa_air_r1_lh_bargs_ok_p(tail(bargs), al_wrap((i + 1)), pnm, same_h, ok_slots)
    }
}

// local
fn xa_air_r1_lh_scan_insts(insts: Vec<Val>, i: i64, n: i64, pnm: Val, hnm: Val, ok_slots: Val, bmap: Val) -> Val {
    if (i >= n) {
        cons(true, bmap)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.val.bits") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == pnm)) {
            xa_air_r1_lh_scan_insts(insts, al_wrap((i + 1)), n, pnm, hnm, ok_slots, map_put(bmap, xa_air_v_dst_name(head(ds)), true))
        } else if (!(al_truthy(&(xa_air_r1_lh_ops_ok_p(as_, pnm, hnm, ok_slots))))) {
            cons(None, bmap)
        } else {
            xa_air_r1_lh_scan_insts(insts, al_wrap((i + 1)), n, pnm, hnm, ok_slots, bmap)
        }
    }
}

// local
fn xa_air_r1_lh_check_p(blocks: Vec<Val>, b: i64, nb: i64, pnm: Val, hnm: Val, ok_slots: Val, bmap: Val) -> Val {
    if (b >= nb) {
        cons(true, bmap)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r = xa_air_r1_lh_scan_insts(insts, 0, insts.len(), pnm, hnm, ok_slots, bmap);
        if (!al_truthy(&(head(r)))) {
            r
        } else if ((!tm.is_none()) &&
            (!(al_truthy(&(xa_air_r1_lh_ops_ok_p(xa_air_term_args(tm), pnm, hnm, ok_slots)))))) {
            cons(None, tail(r))
        } else {
            xa_air_r1_lh_check_p(blocks, al_wrap((b + 1)), nb, pnm, hnm, ok_slots, tail(r))
        }
    }
}

/// Profitability: true if any `b in bmap` feeds `(l.sar b 3)`, or an incoming arg cancels `shl 3` with cmp/sar/and uses only.
// local
fn xa_air_r1_lh_arg_cancellable_p(arg: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(arg), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(arg));
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (op == "h.const") {
                true
            } else if ((op == "l.fix.word") &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
                let w = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
                if w.is_none() {
                    None
                } else {
                    let wop = xa_air_inst_op(w).to_string();
                    let was = xa_air_inst_args(w);
                    if (wop == "l.shl") {
                        true
                    } else {
                        if (wop == "l.and") {
                            if (xa_list_len(was) == 2) {
                                if al_eq(xa_air_v_op_tag(nth(0, was)), sym("var")) {
                                    {
                                        let z = def_m.get(xa_air_v_op_arg1(nth(0, was)));
                                        (
                                            (!z.is_none()) &&
                                            ((xa_air_inst_op(z).to_string() == "l.shl") || (xa_air_inst_op(z).to_string() == "l.sar"))
                                        )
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
                }
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r1_lh_edges_score(edges: Val, pi: i64, pnm: Val, def_m: Val, cancel: i64, non_self: i64) -> Val {
    if edges.is_none() {
        cons(cancel, non_self)
    } else {
        let es = head(edges);
        let a = (if (pi < xa_list_len(es)) { nth(pi, es) } else { None });
        if a.is_none() {
            cons(0, 99)
        } else if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            xa_air_r1_lh_edges_score(tail(edges), pi, pnm, def_m, cancel, non_self)
        } else {
            xa_air_r1_lh_edges_score(tail(edges), pi, pnm, def_m, if al_truthy(&(xa_air_r1_lh_arg_cancellable_p(a, def_m))) {
                al_wrap((cancel + 1))
            } else {
                cancel
            }, al_wrap((non_self + 1)))
        }
    }
}

/// Scan all uses of `bmap`: returns `(cons sc bc)` where `(l.add b (i 8*K))` counts as `sc` when small offset, not `bc`.
// local
fn xa_air_r1_lh_buse_insts(insts: Vec<Val>, i: i64, n: i64, bmap: Val, is_cold: Val, sc: i64, bc: i64) -> Val {
    if (i >= n) {
        cons(sc, bc)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let hit = xa_air_sbb_ops_uses_any_p(as_, bmap);
        if (!al_truthy(&(hit))) {
            xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, bc)
        } else if ((op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, al_wrap((sc + 1)), bc)
        } else if (al_truthy(&(xa_air_s3_cmp_op_p(op))) || (op == "l.and") || al_truthy(&(is_cold))) {
            xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, bc)
        } else {
            xa_air_r1_lh_buse_insts(insts, al_wrap((i + 1)), n, bmap, is_cold, sc, al_wrap((bc + 1)))
        }
    }
}

// local
fn xa_air_r1_lh_buse_blks(blocks: Vec<Val>, b: i64, nb: i64, bmap: Val, sc: i64, bc: i64) -> Val {
    if (b >= nb) {
        cons(sc, bc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let is_c = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold");
        let r = xa_air_r1_lh_buse_insts(insts, 0, insts.len(), bmap, is_c, sc, bc);
        let tm = xa_air_blk_term(blk);
        let bc1 = if ((!tm.is_none()) && al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), bmap)))) {
            al_wrap((tail(r) + 2))
        } else {
            tail(r)
        };
        xa_air_r1_lh_buse_blks(blocks, al_wrap((b + 1)), nb, bmap, head(r), bc1)
    }
}

/// Emit `(l.sar (l.val.bits arg) 3)` (or `(l.sar w 3)` / `(i K)`) at end of predecessor block for edge arg `a`.
// local
fn xa_air_r1_lh_unbox_arg(a: Val, pnm: Val, rnm: Val, def_m: Val, pfx: Val, vt: Val, taken: Val, ex_acc: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
        vec![vec![sym("var"), rnm], ex_acc, taken]
    } else if (al_eq(xa_air_v_op_tag(a), sym("var")) && (!def_m.get(xa_air_v_op_arg1(a)).is_none())) {
        let ins = def_m.get(xa_air_v_op_arg1(a));
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "h.const") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_)))))) {
            vec![vec![sym("imm-i"), xa_air_v_op_arg1(nth(0, as_))], ex_acc, taken]
        } else if ((op == "l.fix.word") &&
            (xa_list_len(as_) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let tn = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, taken);
            let i0 = xa_air_mk_inst(
                vec![vec![tn, "i64"]],
                "l.sar",
                vec![nth(0, as_), vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            vec![vec![sym("var"), tn], cons(i0, ex_acc), map_put(taken, tn, true)]
        } else {
            let t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, vt, taken);
            let t1 = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, map_put(taken, t0, true));
            let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], "l.val.bits", vec![a], None, None, None);
            let i1 = xa_air_mk_inst(
                vec![vec![t1, "i64"]],
                "l.sar",
                vec![vec![sym("var"), t0], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            vec![vec![sym("var"), t1], cons(i1, cons(i0, ex_acc)), map_put(map_put(taken, t0, true), t1, true)]
        }
    } else {
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, vt, taken);
        let t1 = xa_air_opt_loop_fresh_blk(pfx, "_u", 0, vt, map_put(taken, t0, true));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], "l.val.bits", vec![a], None, None, None);
        let i1 = xa_air_mk_inst(
            vec![vec![t1, "i64"]],
            "l.sar",
            vec![vec![sym("var"), t0], vec![sym("imm-i"), 3]],
            None,
            None,
            None
        );
        vec![vec![sym("var"), t1], cons(i1, cons(i0, ex_acc)), map_put(map_put(taken, t0, true), t1, true)]
    }
}

// local
fn xa_air_r1_lh_rep_nth(xs: Val, i: i64, ti: i64, nv: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_r1_lh_rep_nth(tail(xs), al_wrap((i + 1)), ti, nv, cons((if (i == ti) { nv } else { head(xs) }), acc))
    }
}

/// Rewrite every `blk-ref` to `hnm` for unboxed slot map `rmap` (`pi -> rnm`, `pmap`: `pnm -> rnm`).
// local
fn xa_air_r1_lh_unbox_bargs(bargs: Val, i: i64, rmap: Val, pmap: Val, def_m: Val, pfx: Val, vt: Val, taken: Val, ex_acc: Val, b_acc: Val) -> Val {
    if bargs.is_none() {
        vec![reverse(b_acc), ex_acc, taken]
    } else {
        let a = head(bargs);
        if rmap.contains_key(i) {
            let a_raw = if (al_eq(xa_air_v_op_tag(a), sym("var")) && pmap.contains_key(xa_air_v_op_arg1(a))) {
                vec![vec![sym("var"), pmap.get(xa_air_v_op_arg1(a))], ex_acc, taken]
            } else {
                xa_air_r1_lh_unbox_arg(a, "", "", def_m, concat(pfx, "_", number_to_string(i)), vt, taken, ex_acc)
            };
            xa_air_r1_lh_unbox_bargs(tail(bargs), al_wrap((i + 1)), rmap, pmap, def_m, pfx, vt, nth(2, a_raw), nth(1, a_raw), cons(nth(0, a_raw), b_acc))
        } else {
            xa_air_r1_lh_unbox_bargs(tail(bargs), al_wrap((i + 1)), rmap, pmap, def_m, pfx, vt, taken, ex_acc, cons(a, b_acc))
        }
    }
}

/// Rewrite `tas` for `hnm`, splitting conditional `br` arms that need unboxing `ex` into edge blocks off hot loop headers.
// local
fn xa_air_r1_lh_rw_tas_g(tas: Val, hnm: Val, rmap: Val, pmap: Val, def_m: Val, pfx: Val, ei: i64, is_br: Val, vt: Val, taken: Val, blkidx: Val, tb: Val, nid: i64, ex_acc: Val, t_acc: Val, eb_acc: Val) -> Val {
    if tas.is_none() {
        vec![reverse(t_acc), ex_acc, taken, tb, nid, eb_acc]
    } else {
        let a = head(tas);
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) && (xa_air_v_op_arg1(a) == hnm)) {
            let r = xa_air_r1_lh_unbox_bargs(xa_air_v_op_arg2(a), 0, rmap, pmap, def_m, concat(pfx, number_to_string(ei)), vt, taken, (if al_truthy(&(is_br)) { None } else { ex_acc }), None);
            let nb = vec![sym("blk-ref"), hnm, nth(0, r)];
            let rex = nth(1, r);
            if (al_truthy(&(is_br)) && pairp(rex)) {
                let enm = xa_air_opt_loop_fresh_blk(concat(pfx, "e"), "", ei, blkidx, tb);
                let eb = xa_air_mk_blk(
                    nid,
                    enm,
                    None,
                    xa_air_list_to_vec(reverse(rex)),
                    xa_air_mk_term("jump", vec![nb], None, None),
                    None
                );
                xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, nth(2, r), blkidx, map_put(tb, enm, true), al_wrap((nid + 1)), ex_acc, cons(vec![sym("blk-ref"), enm, None], t_acc), cons(eb, eb_acc))
            } else {
                xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, nth(2, r), blkidx, tb, nid, (if al_truthy(&(is_br)) { ex_acc } else { rex }), cons(nb, t_acc), eb_acc)
            }
        } else {
            xa_air_r1_lh_rw_tas_g(tail(tas), hnm, rmap, pmap, def_m, pfx, al_wrap((ei + 1)), is_br, vt, taken, blkidx, tb, nid, ex_acc, cons(a, t_acc), eb_acc)
        }
    }
}

// local
fn xa_air_r1_lh_rw_insts_g(insts: Vec<Val>, i: i64, n: i64, pmap: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let rnm = if ((op == "l.val.bits") &&
                (xa_list_len(as_) == 1) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            pmap.get(xa_air_v_op_arg1(nth(0, as_)))
        } else {
            None
        };
        let nins = if rnm.is_none() {
            ins
        } else {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.shl",
                vec![vec![sym("var"), rnm], vec![sym("imm-i"), 3]],
                None,
                xa_air_inst_src(ins),
                None
            )
        };
        xa_air_r1_lh_rw_insts_g(insts, al_wrap((i + 1)), n, pmap, cons(nins, acc))
    }
}

// local
fn xa_air_r1_lh_rep_ps(ps: Val, i: i64, rmap: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let rnm = rmap.get(i);
        xa_air_r1_lh_rep_ps(tail(ps), al_wrap((i + 1)), rmap, cons((if rnm.is_none() { head(ps) } else { vec![rnm, "i64"] }), acc))
    }
}

// local
fn xa_air_r1_lh_apply_g(blocks: Vec<Val>, b: i64, nb: i64, hid: i64, hnm: Val, rmap: Val, pmap: Val, def_m: Val, vt: Val, taken: Val, blkidx: Val, tb: Val, nid: i64, acc: Val, eb_acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(xa_append_fast(reverse(acc), reverse(eb_acc)))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm0 = xa_air_blk_term(blk);
        let is_br = ((!tm0.is_none()) && (xa_air_term_op(tm0).to_string() == "br"));
        let ps1 = if (b == hid) {
            xa_air_r1_lh_rep_ps(xa_air_blk_params(blk), 0, rmap, None)
        } else {
            xa_air_blk_params(blk)
        };
        let il0 = xa_air_r1_lh_rw_insts_g(insts, 0, insts.len(), pmap, None);
        let tr = if tm0.is_none() {
            vec![None, None, taken, tb, nid, eb_acc]
        } else {
            xa_air_r1_lh_rw_tas_g(xa_air_term_args(tm0), hnm, rmap, pmap, def_m, concat("_r1u_", number_to_string(b), "_"), 0, is_br, vt, taken, blkidx, tb, nid, None, None, eb_acc)
        };
        let tm1 = if tm0.is_none() {
            None
        } else {
            xa_air_mk_term(xa_air_term_op(tm0), nth(0, tr), xa_air_term_src(tm0), xa_air_term_attrs(tm0))
        };
        let ex = reverse(nth(1, tr));
        let i1 = xa_air_list_to_vec((if ex.is_none() { il0 } else { xa_append_fast(il0, ex) }));
        let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, i1, tm1, xa_air_blk_attrs(blk));
        xa_air_r1_lh_apply_g(blocks, al_wrap((b + 1)), nb, hid, hnm, rmap, pmap, def_m, vt, nth(2, tr), blkidx, nth(3, tr), nth(4, tr), cons(nblk, acc), nth(5, tr))
    }
}

/// Collect candidate `val (fix)` param slots of `H` that only use `l.val.bits` or pass into other `fix` slots of `H`.
// local
fn xa_air_r1_lh_fix_slots(ps: Val, pi: i64, vt: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_dst_name(p);
        let pty = xa_air_v_dst_type(p).to_string();
        let pfs = xa_air_v_val_facts(pnm, vt);
        xa_air_r1_lh_fix_slots(tail(ps), al_wrap((pi + 1)), vt, if ((pty == "val") && al_truthy(&(xa_air_opt_tags_has_p(pfs, "fix")))) {
            map_put(m, pi, pnm)
        } else {
            m
        })
    }
}

/// Filter `cand-m` (`pi -> pnm`) to the largest closed set where every `p in cand-m` only passes into slots in `cand-m`.
// local
fn xa_air_r1_lh_prune_one(blocks: Vec<Val>, nb: i64, hnm: Val, ks: Val, cand_m: Val, ncand: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(ncand, chg)
    } else {
        let pi = head(ks);
        let pnm = cand_m.get(pi);
        let chk = xa_air_r1_lh_check_p(blocks, 0, nb, pnm, hnm, cand_m, HashMap::new());
        if (al_truthy(&(head(chk))) && (tail(chk).len() > 0)) {
            xa_air_r1_lh_prune_one(blocks, nb, hnm, tail(ks), cand_m, map_put(ncand, pi, pnm), chg)
        } else {
            xa_air_r1_lh_prune_one(blocks, nb, hnm, tail(ks), cand_m, ncand, true)
        }
    }
}

/// Fail closed (return empty map) if closure does not reach fixpoint within fuel.
// local
fn xa_air_r1_lh_close(blocks: Vec<Val>, nb: i64, hnm: Val, cand_m: Val, fuel: i64) -> Val {
    if (cand_m.len() == 0) {
        cand_m
    } else if (fuel <= 0) {
        HashMap::new()
    } else {
        let r = xa_air_r1_lh_prune_one(blocks, nb, hnm, map_keys(cand_m), cand_m, HashMap::new(), None);
        if (!al_truthy(&(tail(r)))) {
            head(r)
        } else {
            xa_air_r1_lh_close(blocks, nb, hnm, head(r), al_wrap((fuel - 1)))
        }
    }
}

/// Check whether candidate group `cand-m` is closed and profitable (requires `(car chk)` for every candidate).
// local
fn xa_air_r1_lh_group_prof(blocks: Vec<Val>, nb: i64, hnm: Val, ks: Val, cand_m: Val, edges: Val, def_m: Val, tot_gain: i64, ok_all: bool) -> Val {
    if (ks.is_none() || (!al_truthy(&(ok_all)))) {
        (if al_truthy(&(ok_all)) { (tot_gain >= 1) } else { None })
    } else {
        let pi = head(ks);
        let pnm = cand_m.get(pi);
        let chk = xa_air_r1_lh_check_p(blocks, 0, nb, pnm, hnm, cand_m, HashMap::new());
        let bu = xa_air_r1_lh_buse_blks(blocks, 0, nb, tail(chk), 0, 0);
        let sc = head(bu);
        let bc = tail(bu);
        let es = xa_air_r1_lh_edges_score(edges, pi, pnm, def_m, 0, 0);
        let gain = al_wrap((sc + head(es)));
        let p_ok = if al_truthy(&(head(chk))) {
            ((sc >= 1) && ((bc <= 1) || ((bc <= 3) && (head(es) >= 2))))
        } else {
            None
        };
        xa_air_r1_lh_group_prof(blocks, nb, hnm, tail(ks), cand_m, edges, def_m, al_wrap((tot_gain + gain)), (if al_truthy(&(ok_all)) { p_ok } else { None }))
    }
}

// local
fn xa_air_r1_lh_build_rmaps(ks: Val, cand_m: Val, vt: Val, taken: Val, rmap: Val, pmap: Val) -> Val {
    if ks.is_none() {
        cons(rmap, pmap)
    } else {
        let pi = head(ks);
        let pnm = cand_m.get(pi);
        let rnm = xa_air_opt_loop_fresh_blk(concat(pnm, "_raw"), "", pi, vt, taken);
        xa_air_r1_lh_build_rmaps(tail(ks), cand_m, vt, map_put(taken, rnm, true), map_put(rmap, pi, rnm), map_put(pmap, pnm, rnm))
    }
}

// local
fn xa_air_r1_lh_scan(blocks: Vec<Val>, b: i64, nb: i64, in_m: Val, def_m: Val, vt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let ps = xa_air_blk_params(blk);
        let es = in_m.get(b);
        if ((b == 0) ||
            ps.is_none() ||
            es.is_none() ||
            al_eq(es, sym("sw")) ||
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header")))))) {
            xa_air_r1_lh_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
        } else {
            let hnm = xa_air_blk_name(blk);
            let c0 = xa_air_r1_lh_fix_slots(ps, 0, vt, HashMap::new());
            let cm = xa_air_r1_lh_close(blocks, nb, hnm, c0, al_wrap((c0.len() + 1)));
            if ((cm.len() > 0) &&
                al_truthy(&(xa_air_r1_lh_group_prof(blocks, nb, hnm, map_keys(cm), cm, es, def_m, 0, true)))) {
                let rm = xa_air_r1_lh_build_rmaps(map_keys(cm), cm, vt, HashMap::new(), HashMap::new(), HashMap::new());
                vec![b, hnm, head(rm), tail(rm)]
            } else {
                xa_air_r1_lh_scan(blocks, al_wrap((b + 1)), nb, in_m, def_m, vt)
            }
        }
    }
}

// local
fn xa_air_r1_lh_loop(fn_: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, HashMap::new());
        let def_m = xa_air_r1_defm_blks(blocks, 0, nb, HashMap::new());
        let hit = xa_air_r1_lh_scan(blocks, 1, nb, in_m, def_m, vt);
        if hit.is_none() {
            fn_
        } else {
            let nfn = xa_air_opt_rebuild_fn(
                fn_,
                xa_air_r1_lh_apply_g(blocks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), def_m, vt, HashMap::new(), blkidx, HashMap::new(), nb, None, None)
            );
            xa_air_r1_lh_loop(nfn, al_wrap((rounds - 1)))
        }
    }
}

/// Public entry: Unbox profitable `loop-header` `(p val (fix))` param groups into raw `i64` (`l.val.bits p -> l.shl p_raw 3`).
pub fn xa_air_opt_r1_unbox_lh_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r1_lh_loop(fn_, 4)
    }
}

/// === R1-E: LCA-dominator pure non-val-arg branch sinking (`xa-air-opt-r1-sink-br-fn`, sinks `l.shl/add/sub/and/fix.word` to use LCA) ===
// local
fn xa_air_r1_lca2(a: i64, b: i64, idom: Val, nb: i64) -> i64 {
    if (a == b) {
        a
    } else if al_truthy(&(xa_air_r1_dom_p(a, b, idom, nb))) {
        a
    } else if al_truthy(&(xa_air_r1_dom_p(b, a, idom, nb))) {
        b
    } else if (a <= 0) {
        0
    } else {
        let p = idom.get(a);
        if (p.is_none() || (p == a)) {
            0
        } else {
            xa_air_r1_lca2(p, b, idom, nb)
        }
    }
}

/// True when no block strictly below `top` up to and including `cur` carries `loop-header`.
// local
fn xa_air_r1_no_lh_path_p(cur: i64, top: i64, idom: Val, lh_m: Val, fuel: i64) -> Val {
    if (cur == top) {
        true
    } else if ((fuel <= 0) || (cur <= 0) || lh_m.contains_key(cur)) {
        None
    } else {
        let p = idom.get(cur);
        if (p.is_none() || (p == cur)) {
            None
        } else {
            xa_air_r1_no_lh_path_p(p, top, idom, lh_m, al_wrap((fuel - 1)))
        }
    }
}

// local
fn xa_air_r1_lca_mark(v: Val, b: i64, lm: Val, idom: Val, nb: i64) -> Val {
    let cur = lm.get(v);
    map_put(lm, v, (if cur.is_none() { b } else { xa_air_r1_lca2(cur, b, idom, nb) }))
}

// local
fn xa_air_r1_lca_bargs(as_: Val, b: i64, lm: Val, idom: Val, nb: i64) -> Val {
    if as_.is_none() {
        lm
    } else {
        let a = head(as_);
        xa_air_r1_lca_bargs(tail(as_), b, if al_eq(xa_air_v_op_tag(a), sym("var")) {
            xa_air_r1_lca_mark(xa_air_v_op_arg1(a), b, lm, idom, nb)
        } else {
            lm
        }, idom, nb)
    }
}

// local
fn xa_air_r1_lca_ops(as_: Val, b: i64, lm: Val, idom: Val, nb: i64) -> Val {
    if as_.is_none() {
        lm
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            xa_air_r1_lca_ops(tail(as_), b, xa_air_r1_lca_mark(xa_air_v_op_arg1(a), b, lm, idom, nb), idom, nb)
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r1_lca_ops(tail(as_), b, xa_air_r1_lca_bargs(xa_air_v_op_arg2(a), b, lm, idom, nb), idom, nb)
        } else if al_eq(tg, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(a);
            xa_air_r1_lca_ops(tail(as_), b, if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                xa_air_r1_lca_bargs(xa_air_v_op_arg2(br), b, lm, idom, nb)
            } else {
                lm
            }, idom, nb)
        } else {
            xa_air_r1_lca_ops(tail(as_), b, lm, idom, nb)
        }
    }
}

// local
fn xa_air_r1_lca_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, lm: Val, idom: Val, nb: i64) -> Val {
    if (i >= n) {
        lm
    } else {
        xa_air_r1_lca_insts(insts, al_wrap((i + 1)), n, b, xa_air_r1_lca_ops(xa_air_inst_args(al_vec_ref(insts, i)), b, lm, idom, nb), idom, nb)
    }
}

// local
fn xa_air_r1_lca_blks(blocks: Vec<Val>, b: i64, nb: i64, lm: Val, idom: Val) -> Val {
    if (b >= nb) {
        lm
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let lm1 = xa_air_r1_lca_insts(insts, 0, insts.len(), b, lm, idom, nb);
        let lm2 = (if tm.is_none() { lm1 } else { xa_air_r1_lca_ops(xa_air_term_args(tm), b, lm1, idom, nb) });
        xa_air_r1_lca_blks(blocks, al_wrap((b + 1)), nb, lm2, idom)
    }
}

// local
fn xa_air_r1_lh_set(blocks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let is_lh = xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header");
        xa_air_r1_lh_set(blocks, al_wrap((b + 1)), nb, (if al_truthy(&(is_lh)) { map_put(m, b, true) } else { m }))
    }
}

/// True when an inst in `tb` (`insts[i..n)`) reads `dset` and is itself a sink candidate with use LCA outside `tb`.
// local
fn xa_air_r1_sbr_user_moves_p(insts: Vec<Val>, i: i64, n: i64, tb: i64, dset: Val, lm: Val, vt: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let l = (if (pairp(ds) && tail(ds).is_none()) { lm.get(xa_air_v_dst_name(head(ds))) } else { None });
        if ((!l.is_none()) &&
            (!(l == tb)) &&
            al_truthy(&(xa_air_sbb_ops_uses_any_p(as_, dset))) &&
            al_truthy(&(xa_air_r1_pure_sink_op_p(xa_air_inst_op(ins).to_string()))) &&
            al_truthy(&(xa_air_r1_no_val_args_p(as_, vt)))) {
            true
        } else {
            xa_air_r1_sbr_user_moves_p(insts, al_wrap((i + 1)), n, tb, dset, lm, vt)
        }
    }
}

/// Also allow cloning `(l.shl x (i 3))` out of loop-header `B` when used solely in 2 strictly-dominated non-header blocks.
// local
fn xa_air_r1_sbr_scan(blocks: Vec<Val>, insts: Vec<Val>, i: i64, b: i64, lm: Val, um: Val, idom: Val, lh_m: Val, vt: Val, raw_m: Val, nb: i64, taken: Val, sink_m: Val, csub_m: Val, sunk_from: Val, kept: Val, chg: Val) -> Val {
    if (i < 0) {
        vec![xa_air_list_to_vec(kept), taken, sink_m, csub_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let op = xa_air_inst_op(ins).to_string();
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let lca = (if dn.is_none() { None } else { lm.get(dn) });
        let can = if (!dn.is_none()) {
            if (!csub_m.contains_key(b)) {
                if al_truthy(&(xa_air_r1_pure_sink_op_p(op))) {
                    if al_truthy(&(xa_air_r1_no_val_args_p(xa_air_inst_args(ins), vt))) {
                        (!(al_truthy(&(xa_air_r3sd_ops_in_p(xa_air_inst_args(ins), raw_m)))))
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
        if (al_truthy(&(can)) &&
            (!lca.is_none()) &&
            (!(lca == b)) &&
            (!csub_m.contains_key(lca)) &&
            al_truthy(&(xa_air_r1_dom_p(b, lca, idom, nb))) &&
            al_truthy(&(xa_air_r1_no_lh_path_p(lca, b, idom, lh_m, nb))) &&
            (!(al_truthy(&(xa_air_r1_blk_pinned_uses_p(blocks, lca, dn)))))) {
            xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, map_put(sink_m, lca, cons(ins, sink_m.get(lca))), csub_m, sunk_from, kept, true)
        } else if (al_truthy(&(can)) &&
            lh_m.contains_key(b) &&
            (op == "l.shl") &&
            al_truthy(&({
                let us = um.get(dn);
                if pairp(us) {
                    if (!(al_eq(us, sym("many")))) {
                        if pairp(tail(us)) {
                            if tail(tail(us)).is_none() {
                                if (!(head(us) == b)) {
                                    if (!(head(tail(us)) == b)) {
                                        if (!sunk_from.contains_key(head(us))) {
                                            if (!sunk_from.contains_key(head(tail(us)))) {
                                                if (!sink_m.contains_key(head(us))) {
                                                    if (!sink_m.contains_key(head(tail(us)))) {
                                                        if (!csub_m.contains_key(head(us))) {
                                                            if (!csub_m.contains_key(head(tail(us)))) {
                                                                if al_truthy(&(xa_air_r1_dom_p(b, head(us), idom, nb))) {
                                                                    if al_truthy(&(xa_air_r1_dom_p(b, head(tail(us)), idom, nb))) {
                                                                        if al_truthy(&(xa_air_r1_no_lh_path_p(head(us), b, idom, lh_m, nb))) {
                                                                            if al_truthy(&(xa_air_r1_no_lh_path_p(head(tail(us)), b, idom, lh_m, nb))) {
                                                                                if (!(al_truthy(&(xa_air_r1_blk_pinned_uses_p(blocks, head(us), dn))))) {
                                                                                    if (!(al_truthy(&(xa_air_r1_blk_pinned_uses_p(blocks, head(tail(us)), dn))))) {
                                                                                        {
                                                                                            let ti = xa_air_blk_insts(al_vec_ref(blocks, head(tail(us))));
                                                                                            (!(al_truthy(&(xa_air_r1_sbr_user_moves_p(ti, 0, ti.len(), head(tail(us)), map_put(HashMap::new(), dn, true), lm, vt)))))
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
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            }))) {
            let us = um.get(dn);
            let t0 = head(us);
            let t1 = head(tail(us));
            let dn2 = xa_air_opt_loop_fresh_blk(concat("_r1h_", dn, "_"), "", t1, vt, taken);
            let ins2 = xa_air_mk_inst(
                vec![vec![dn2, xa_air_v_dst_type(head(ds))]],
                op,
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            let sm1 = map_put(sink_m, t0, cons(ins, sink_m.get(t0)));
            let sm2 = map_put(sm1, t1, cons(ins2, sm1.get(t1)));
            let cs1 = map_put(csub_m, t1, map_put((if csub_m.contains_key(t1) { csub_m.get(t1) } else { HashMap::new() }), dn, vec![sym("var"), dn2]));
            xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, map_put(taken, dn2, true), sm2, cs1, sunk_from, kept, true)
        } else {
            xa_air_r1_sbr_scan(blocks, insts, al_wrap((i - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, sink_m, csub_m, sunk_from, cons(ins, kept), chg)
        }
    }
}

// local
fn xa_air_r1_sbr_blks(blocks: Vec<Val>, rrpo: Val, nb: i64, lm: Val, um: Val, idom: Val, lh_m: Val, vt: Val, raw_m: Val, taken: Val, sink_m: Val, csub_m: Val, sunk_from: Val, edits: Val, chg: Val) -> Val {
    if rrpo.is_none() {
        vec![edits, sink_m, csub_m, chg]
    } else {
        let b = head(rrpo);
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_r1_sbr_scan(blocks, insts, al_wrap((insts.len() - 1)), b, lm, um, idom, lh_m, vt, raw_m, nb, taken, sink_m, csub_m, sunk_from, None, None);
        let bchg = nth(4, r);
        let ed1 = if al_truthy(&(bchg)) {
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
        } else {
            edits
        };
        xa_air_r1_sbr_blks(blocks, tail(rrpo), nb, lm, um, idom, lh_m, vt, raw_m, nth(1, r), nth(2, r), nth(3, r), (if al_truthy(&(bchg)) { map_put(sunk_from, b, true) } else { sunk_from }), ed1, (if al_truthy(&(chg)) { chg } else { bchg }))
    }
}

// local
fn xa_air_opt_r1_sink_br_once(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    if (nb < 3) {
        fn_
    } else {
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        if (!(xa_list_len(rpo) == nb)) {
            fn_
        } else {
            let lh_m = xa_air_r1_lh_set(blocks, 0, nb, HashMap::new());
            let lm = xa_air_r1_lca_blks(blocks, 0, nb, HashMap::new(), idom);
            let um = xa_air_r1_uses_blks(blocks, 0, nb, HashMap::new());
            let raw_m = xa_air_r3sd_raw_blks(rpo, blocks, vt, HashMap::new());
            let r = xa_air_r1_sbr_blks(blocks, reverse(rpo), nb, lm, um, idom, lh_m, vt, raw_m, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(3, r))))) {
                fn_
            } else {
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_r1_sink_apply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None)
                )
            }
        }
    }
}

/// === R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))` for `sw(x)<=61, 1<=K<=16, lim<2^56` ===
/// True when `v` is proven in `[0, 2^56)` (directly in `len-m` or saturating `l.select (l.uge ln rhs) (l.sub ln rhs) 0`).
// local
fn xa_air_r1_lim56_p(v: Val, len_m: Val, def_m: Val) -> Val {
    if len_m.contains_key(v) {
        true
    } else {
        {
            let ins = def_m.get(v);
            if (ins.is_none() || (!(xa_air_inst_op(ins).to_string() == "l.select"))) {
                None
            } else {
                let as_ = xa_air_inst_args(ins);
                if (xa_list_len(as_) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                        if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                            if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) {
                                if (xa_air_v_op_arg1(nth(2, as_)) == 0) {
                                    {
                                        let ci = def_m.get(xa_air_v_op_arg1(nth(0, as_)));
                                        let si = def_m.get(xa_air_v_op_arg1(nth(1, as_)));
                                        if (!ci.is_none()) {
                                            if (xa_air_inst_op(ci).to_string() == "l.uge") {
                                                if (!si.is_none()) {
                                                    if (xa_air_inst_op(si).to_string() == "l.sub") {
                                                        {
                                                            let cas = xa_air_inst_args(ci);
                                                            let sas = xa_air_inst_args(si);
                                                            (
                                                                (xa_list_len(cas) == 2) &&
                                                                (
                                                                    (xa_list_len(sas) == 2) &&
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                                                                        (
                                                                            len_m.contains_key(xa_air_v_op_arg1(nth(0, sas))) &&
                                                                            ((nth(0, cas) == nth(0, sas)) && (nth(1, cas) == nth(1, sas)))
                                                                        )
                                                                    )
                                                                )
                                                            )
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
        }
    }
}

/// True when `b` only uses `dn` safely (dominated by `safe-m` or only in `l.ult dn lim56` / wrap-len check + true-arm pass).
// local
fn xa_air_r1_ua_blk_ok_p(blocks: Vec<Val>, nb: i64, blk: Vec<Val>, b: i64, dn: Val, safe_m: Val, len_m: Val, def_m: Val) -> Val {
    if safe_m.contains_key(b) {
        true
    } else {
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let tm = xa_air_blk_term(blk);
        let ok_i = xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, 0, n, tm, dn, len_m, def_m);
        if (!al_truthy(&(ok_i))) {
            None
        } else if (tm.is_none() ||
            (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), map_put(HashMap::new(), dn, true))))))) {
            true
        } else {
            let tas = xa_air_term_args(tm);
            if (xa_air_term_op(tm).to_string() == "br") {
                if (xa_list_len(tas) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) {
                        if al_truthy(&({
                                let ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)));
                                if (!ci.is_none()) {
                                    if (xa_air_inst_op(ci).to_string() == "l.ult") {
                                        if (xa_list_len(xa_air_inst_args(ci)) == 2) {
                                            if al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var")) {
                                                if (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci))) == dn) {
                                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ci))), sym("var")) {
                                                        xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ci))), len_m, def_m)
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
                            })) {
                            (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(vec![nth(2, tas)], map_put(HashMap::new(), dn, true))))))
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
    }
}

// local
fn xa_air_r1_ua_insts_ok_p(blocks: Vec<Val>, nb: i64, b: i64, insts: Vec<Val>, i: i64, n: i64, tm: Val, dn: Val, len_m: Val, def_m: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let as_ = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(as_, map_put(HashMap::new(), dn, true)))))) {
            xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let ds = xa_air_inst_dsts(ins);
            if ((op == "l.ult") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == dn) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                al_truthy(&(xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, as_)), len_m, def_m)))) {
                xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
            } else if ((i == 0) &&
                (n == 2) &&
                (!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "br") &&
                (op == "l.add") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == dn) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                len_m.contains_key(xa_air_v_op_arg1(nth(1, as_))) &&
                al_truthy(&({
                    let ad = xa_air_v_dst_name(head(ds));
                    let ln = xa_air_v_op_arg1(nth(1, as_));
                    let nx = insts[1];
                    let nds = xa_air_inst_dsts(nx);
                    let nas = xa_air_inst_args(nx);
                    let tas = xa_air_term_args(tm);
                    if (xa_air_inst_op(nx).to_string() == "l.ult") {
                        if pairp(nds) {
                            if tail(nds).is_none() {
                                if (xa_list_len(nas) == 2) {
                                    if al_eq(xa_air_v_op_tag(nth(0, nas)), sym("var")) {
                                        if (xa_air_v_op_arg1(nth(0, nas)) == ad) {
                                            if al_eq(xa_air_v_op_tag(nth(1, nas)), sym("var")) {
                                                if (xa_air_v_op_arg1(nth(1, nas)) == ln) {
                                                    if (xa_list_len(tas) == 3) {
                                                        if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) {
                                                            if (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(nds))) {
                                                                if (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(vec![nth(2, tas)], map_put(HashMap::new(), ad, true)))))) {
                                                                    xa_air_sbb_no_escape_p(
                                                                        blocks,
                                                                        0,
                                                                        nb,
                                                                        map_put(HashMap::new(), b, true),
                                                                        map_put(HashMap::new(), ad, true)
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
                }))) {
                xa_air_r1_ua_insts_ok_p(blocks, nb, b, insts, al_wrap((i + 1)), n, tm, dn, len_m, def_m)
            } else {
                None
            }
        }
    }
}

/// Mark all blocks strictly dominated by a single-pred true-arm of `(br (l.ult dn lim56) T F)`.
// local
fn xa_air_r1_ua_safe_blks(blocks: Vec<Val>, b: i64, nb: i64, tb: i64, idom: Val, sm: Val) -> Val {
    if (b >= nb) {
        sm
    } else {
        xa_air_r1_ua_safe_blks(blocks, al_wrap((b + 1)), nb, tb, idom, (if al_truthy(&(xa_air_r1_dom_p(tb, b, idom, nb))) { map_put(sm, b, true) } else { sm }))
    }
}

// local
fn xa_air_r1_ua_all_ok_p(blocks: Vec<Val>, b: i64, nb: i64, dn: Val, safe_m: Val, len_m: Val, def_m: Val) -> Val {
    if (b >= nb) {
        true
    } else if (!(al_truthy(&(xa_air_r1_ua_blk_ok_p(blocks, nb, al_vec_ref(blocks, b), b, dn, safe_m, len_m, def_m))))) {
        None
    } else {
        xa_air_r1_ua_all_ok_p(blocks, al_wrap((b + 1)), nb, dn, safe_m, len_m, def_m)
    }
}

/// Scan `b` for `dn = (l.sar (l.add (l.shl x 3) (i 8*K)) 3)` with `sw(x)<=61, 1<=K<=16` ending in `(br (l.ult dn lim56) T F)`.
// local
fn xa_air_r1_ua_rw_blk(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, idom: Val, len_m: Val, def_m: Val, sw_m: Val) -> Val {
    let blk = al_vec_ref(blocks, b);
    let insts = xa_air_blk_insts(blk);
    let n = insts.len();
    let tm = xa_air_blk_term(blk);
    if ((n < 2) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let last = al_vec_ref(insts, al_wrap((n - 1)));
        let ld = xa_air_inst_dsts(last);
        let la = xa_air_inst_args(last);
        let tas = xa_air_term_args(tm);
        let ok_t = if (xa_air_inst_op(last).to_string() == "l.ult") {
            if pairp(ld) {
                if tail(ld).is_none() {
                    if (xa_list_len(la) == 2) {
                        if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) {
                            if al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) {
                                if al_truthy(&(xa_air_r1_lim56_p(xa_air_v_op_arg1(nth(1, la)), len_m, def_m))) {
                                    (
                                        (xa_list_len(tas) == 3) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                            (
                                                (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(ld))) &&
                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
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
        if (!al_truthy(&(ok_t))) {
            None
        } else {
            let dn = xa_air_v_op_arg1(nth(0, la));
            let si = def_m.get(dn);
            let sas = if ((!si.is_none()) && (xa_air_inst_op(si).to_string() == "l.sar")) {
                xa_air_inst_args(si)
            } else {
                None
            };
            let ai = if ((xa_list_len(sas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, sas)) == 3)) {
                def_m.get(xa_air_v_op_arg1(nth(0, sas)))
            } else {
                None
            };
            let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.add")) {
                xa_air_inst_args(ai)
            } else {
                None
            };
            let k8 = if ((xa_list_len(aas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))) {
                xa_air_v_op_arg1(nth(1, aas))
            } else {
                -1
            };
            let x = if ((k8 >= 8) && (k8 <= 128) && ((k8 & 7) == 0)) {
                xa_air_r1_shl3_var(nth(0, aas), def_m, sw_m)
            } else {
                None
            };
            if x.is_none() {
                None
            } else {
                let tid = blkidx.get(xa_air_v_op_arg1(nth(1, tas)));
                let sm = if ((!tid.is_none()) && (pred_cnt.get(tid) == 1)) {
                    xa_air_r1_ua_safe_blks(blocks, 0, nb, tid, idom, HashMap::new())
                } else {
                    HashMap::new()
                };
                if (!(al_truthy(&(xa_air_r1_ua_all_ok_p(blocks, 0, nb, dn, sm, len_m, def_m))))) {
                    None
                } else {
                    let nins = xa_air_mk_inst(
                        xa_air_inst_dsts(si),
                        "l.add",
                        vec![vec![sym("var"), x], vec![sym("imm-i"), (k8 >> 3)]],
                        xa_air_inst_facts(si),
                        xa_air_inst_src(si),
                        xa_air_inst_attrs(si)
                    );
                    let ni = xa_air_r1_ua_rep_insts(insts, 0, n, dn, nins, None, None);
                    if (!al_truthy(&(tail(ni)))) {
                        None
                    } else {
                        xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), head(ni), tm, xa_air_blk_attrs(blk))
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r1_ua_rep_insts(insts: Vec<Val>, i: i64, n: i64, dn: Val, nins: Val, acc: Val, hitp: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), hitp)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let hit = (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == dn)));
        xa_air_r1_ua_rep_insts(insts, al_wrap((i + 1)), n, dn, nins, cons((if al_truthy(&(hit)) { nins } else { ins }), acc), (if al_truthy(&(hitp)) { hitp } else { hit }))
    }
}

// local
fn xa_air_r1_ua_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, idom: Val, len_m: Val, def_m: Val, sw_m: Val, edits: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(edits, chg)
    } else {
        let nb1 = xa_air_r1_ua_rw_blk(blocks, b, nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m);
        if nb1.is_none() {
            xa_air_r1_ua_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m, edits, chg)
        } else {
            xa_air_r1_ua_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, idom, len_m, def_m, sw_m, map_put(edits, b, nb1), true)
        }
    }
}

/// Public entry R1-F: Exact `l.ult`-guarded `(l.sar (l.add (l.shl x 3) (i 8*K)) 3) -> (l.add x (i K))`.
pub fn xa_air_opt_r1_ult_add_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
        if ((nb < 2) || (len_m.len() == 0)) {
            fn_
        } else {
            let pri = xa_air_opt_blks_pri(blocks, blkidx);
            let idom = nth(2, pri);
            let def_m = xa_air_r1_defm_blks(blocks, 0, nb, HashMap::new());
            let in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, HashMap::new());
            let p1 = xa_air_r1_prop_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), vt);
            let sw1 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1));
            let p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1, tail(p1), vt);
            let sw2 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2));
            let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
            let r = xa_air_r1_ua_scan(blocks, 0, nb, blkidx, pred_cnt, idom, len_m, def_m, sw2, HashMap::new(), None);
            if (!al_truthy(&(tail(r)))) {
                fn_
            } else {
                xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_opt_h_merge_blks(blocks, 0, nb, head(r), None)))
            }
        }
    }
}

/// Public entry R1-E: Sink pure non-val-arg instructions to lowest-common-dominator across non-loop branches (2 rounds).
pub fn xa_air_opt_r1_sink_br_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f1 = xa_air_opt_r1_sink_br_once(fn_);
        if al_eq(f1, fn_) {
            fn_
        } else {
            xa_air_opt_r1_sink_br_once(f1)
        }
    }
}

/// === R1-G: Multi-use untagged-mirror rewrite (`xa-air-opt-r1-untag-use-fn`, rewrites dominated `l.and/xor v 8*M` to `s=sar v 3`) ===
// local
fn xa_air_r1_ut_ok_insts(insts: Vec<Val>, i: i64, n: i64, v: Val, s: Val, b: i64, db: i64, idom: Val, nb: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let as_ = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(as_, map_put(HashMap::new(), v, true)))))) {
            xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
        } else {
            let ds = xa_air_inst_dsts(ins);
            let op = xa_air_inst_op(ins).to_string();
            if (pairp(ds) && tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == s)) {
                xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            } else if ((op == "l.sar") &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == v) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
                (!(b == db)) &&
                al_truthy(&(xa_air_r1_dom_p(db, b, idom, nb)))) {
                xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            } else if (((op == "l.and") || (op == "l.xor")) &&
                pairp(ds) &&
                tail(ds).is_none() &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == v) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0) &&
                (!(b == db)) &&
                al_truthy(&(xa_air_r1_dom_p(db, b, idom, nb)))) {
                xa_air_r1_ut_ok_insts(insts, al_wrap((i + 1)), n, v, s, b, db, idom, nb)
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_r1_ut_all_ok_p(blocks: Vec<Val>, b: i64, nb: i64, v: Val, s: Val, db: i64, idom: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (((!tm.is_none()) &&
                al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), map_put(HashMap::new(), v, true))))) ||
            (!(al_truthy(&(xa_air_r1_ut_ok_insts(insts, 0, insts.len(), v, s, b, db, idom, nb)))))) {
            None
        } else {
            xa_air_r1_ut_all_ok_p(blocks, al_wrap((b + 1)), nb, v, s, db, idom)
        }
    }
}

/// Find first multi-use `(v, s, db)` where `v` is `l.add`/`l.sub` with `m8(v)`, `sw(v) <= 62`, `s = (l.sar v 3)` in `db`.
// local
fn xa_air_r1_ut_find_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, blocks: Val, nb: i64, def_m: Val, sw_m: Val, m8_m: Val, ucnt: Val, idom: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (!((xa_air_inst_op(ins).to_string() == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3))) {
            xa_air_r1_ut_find_insts(insts, al_wrap((i + 1)), n, b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom)
        } else {
            let v = xa_air_v_op_arg1(nth(0, as_));
            let s = xa_air_v_dst_name(head(ds));
            let vi = def_m.get(v);
            let vop = (if vi.is_none() { "" } else { xa_air_inst_op(vi).to_string() });
            let sw = sw_m.get(v);
            if (((vop == "l.add") || (vop == "l.sub")) &&
                m8_m.contains_key(v) &&
                (!sw.is_none()) &&
                (sw <= 62) &&
                (ucnt.get(v) == 2) &&
                al_truthy(&(xa_air_r1_ut_all_ok_p(blocks, 0, nb, v, s, b, idom)))) {
                vec![v, s, b]
            } else {
                xa_air_r1_ut_find_insts(insts, al_wrap((i + 1)), n, b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom)
            }
        }
    }
}

// local
fn xa_air_r1_ut_find_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, sw_m: Val, m8_m: Val, ucnt: Val, idom: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let hit = xa_air_r1_ut_find_insts(insts, 0, insts.len(), b, blocks, nb, def_m, sw_m, m8_m, ucnt, idom);
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_r1_ut_find_blks(blocks, al_wrap((b + 1)), nb, def_m, sw_m, m8_m, ucnt, idom)
        }
    }
}

// local
fn xa_air_r1_ut_rw_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, db: i64, v: Val, s: Val, vt: Val, taken: Val, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), taken, sub_m]
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let op = xa_air_inst_op(ins).to_string();
        if ((!(b == db)) &&
            (op == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == v) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, taken, map_put(sub_m, xa_air_v_dst_name(head(ds)), vec![sym("var"), s]), acc)
        } else if ((!(b == db)) &&
            ((op == "l.and") || (op == "l.xor")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == v) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
            ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0)) {
            let tn = xa_air_opt_loop_fresh_blk(concat("_r1ut_", number_to_string(b), "_"), "", i, vt, taken);
            let i0 = xa_air_mk_inst(
                vec![vec![tn, "i64"]],
                op,
                vec![vec![sym("var"), s], vec![sym("imm-i"), (xa_air_v_op_arg1(nth(1, as_)) >> 3)]],
                None,
                None,
                None
            );
            let i1 = xa_air_mk_inst(
                ds,
                "l.shl",
                vec![vec![sym("var"), tn], vec![sym("imm-i"), 3]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, map_put(taken, tn, true), sub_m, cons(i1, cons(i0, acc)))
        } else {
            xa_air_r1_ut_rw_insts(insts, al_wrap((i + 1)), n, b, db, v, s, vt, taken, sub_m, cons(ins, acc))
        }
    }
}

// local
fn xa_air_r1_ut_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, db: i64, v: Val, s: Val, vt: Val, taken: Val, sub_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_r1_ut_rw_insts(insts, 0, insts.len(), b, db, v, s, vt, taken, sub_m, None);
        let nblk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            nth(0, r),
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        );
        xa_air_r1_ut_rw_blks(blocks, al_wrap((b + 1)), nb, db, v, s, vt, nth(1, r), nth(2, r), cons(nblk, acc))
    }
}

// local
fn xa_air_r1_ut_loop(fn_: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        if (nb < 3) {
            fn_
        } else {
            let pri = xa_air_opt_blks_pri(blocks, blkidx);
            let idom = nth(2, pri);
            let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
            let in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, HashMap::new());
            let p1 = xa_air_r1_prop_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), vt);
            let sw1 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1));
            let p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1, tail(p1), vt);
            let sw2 = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2));
            let ur = xa_air_r1_ucnt_blks(blocks, 0, nb, HashMap::new(), HashMap::new());
            let hit = xa_air_r1_ut_find_blks(blocks, 0, nb, nth(0, sc), sw2, tail(p2), head(ur), idom);
            if hit.is_none() {
                fn_
            } else {
                let r = xa_air_r1_ut_rw_blks(blocks, 0, nb, nth(2, hit), nth(0, hit), nth(1, hit), vt, HashMap::new(), HashMap::new(), None);
                let blks1 = head(r);
                let sm = tail(r);
                let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
                xa_air_r1_ut_loop(xa_air_opt_rebuild_fn(fn_, blks2), al_wrap((rounds - 1)))
            }
        }
    }
}

/// Public entry R1-G: Rewrite dominated `l.and`/`l.xor` uses of a multiple-of-8 `v` to use `s = (l.sar v 3)`.
pub fn xa_air_opt_r1_untag_use_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r1_ut_loop(fn_, 4)
    }
}

/// === R1-H: Speculative 2-load window fusion (`xa-air-opt-r1-load2-win-fn`, fuses B1->B2->B3 checks into `x <u max(len-K, 0)`) ===
/// Match `(ld = l.loadx ty m p S D; ex = l.sext/l.zext i64 ld)` at indices `off, off+1` of `insts`.
// local
fn xa_air_r1_l2_match_ld2_at(insts: Vec<Val>, off: i64, pnm: Val) -> Val {
    if (insts.len() < al_wrap((off + 2))) {
        None
    } else {
        let i0 = al_vec_ref(insts, off);
        let i1 = al_vec_ref(insts, al_wrap((off + 1)));
        let d0 = xa_air_inst_dsts(i0);
        let d1 = xa_air_inst_dsts(i1);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let op1 = xa_air_inst_op(i1).to_string();
        if ((xa_air_inst_op(i0).to_string() == "l.loadx") &&
            pairp(d0) &&
            tail(d0).is_none() &&
            (xa_list_len(a0) == 5) &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(2, a0)), sym("var")) &&
            (xa_air_v_op_arg1(nth(2, a0)) == pnm) &&
            al_eq(xa_air_v_op_tag(nth(3, a0)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, a0))))) &&
            al_eq(xa_air_v_op_tag(nth(4, a0)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, a0))))) &&
            ((op1 == "l.sext") || (op1 == "l.zext")) &&
            pairp(d1) &&
            tail(d1).is_none() &&
            (xa_list_len(a1) == 2) &&
            (xa_air_v_dst_type(head(d1)).to_string() == "i64") &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a1)) == xa_air_v_dst_name(head(d0)))) {
            vec![
                nth(0, a0),
                xa_air_v_op_arg1(nth(1, a0)),
                xa_air_v_op_arg1(nth(3, a0)),
                xa_air_v_op_arg1(nth(4, a0)),
                xa_air_v_dst_name(head(d0)),
                xa_air_v_dst_type(head(d0)),
                op1,
                nth(0, a1),
                xa_air_v_dst_name(head(d1)),
                off
            ]
        } else {
            None
        }
    }
}

// local
fn xa_air_r1_l2_match_ld2(insts: Vec<Val>, pnm: Val) -> Val {
    xa_air_r1_l2_match_ld2_at(insts, 0, pnm)
}

/// Match `loadx; ext` in `B3` at index `0` or after 1 pure non-`pnm` prefix inst (e.g., sunk `l.shl` at index 0).
// local
fn xa_air_r1_l2_match_b3(insts: Vec<Val>, pnm: Val) -> Val {
    let m0 = xa_air_r1_l2_match_ld2_at(insts, 0, pnm);
    if (!m0.is_none()) {
        m0
    } else if ((insts.len() >= 3) &&
        al_truthy(&(xa_air_r1_pure_sink_op_p(xa_air_inst_op(insts[0]).to_string()))) &&
        (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(insts[0]), map_put(HashMap::new(), pnm, true))))))) {
        xa_air_r1_l2_match_ld2_at(insts, 1, pnm)
    } else {
        None
    }
}

/// Match `B2`: 1 param `(p1 i64)`, 4 insts (`loadx; ext; x2=add x K; c2=ult x2 ln`), `br c2 (B3 x2) F2`.
// local
fn xa_air_r1_l2_match_b2(blk: Val, x: Val, ln: Val) -> Val {
    let ps = xa_air_blk_params(blk);
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if ((!(xa_list_len(ps) == 1)) ||
        (!(xa_air_v_dst_type(head(ps)).to_string() == "i64")) ||
        (!(insts.len() == 4)) ||
        tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let p1 = xa_air_v_dst_name(head(ps));
        let ml = xa_air_r1_l2_match_ld2(insts, p1);
        let i2 = insts[2];
        let i3 = insts[3];
        let d2 = xa_air_inst_dsts(i2);
        let d3 = xa_air_inst_dsts(i3);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        let tas = xa_air_term_args(tm);
        if ((!ml.is_none()) &&
            (xa_air_inst_op(i2).to_string() == "l.add") &&
            pairp(d2) &&
            tail(d2).is_none() &&
            (xa_list_len(a2) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a2)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a2)) == x) &&
            al_eq(xa_air_v_op_tag(nth(1, a2)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, a2))))) &&
            (xa_air_v_op_arg1(nth(1, a2)) >= 1) &&
            (xa_air_v_op_arg1(nth(1, a2)) <= 8) &&
            (xa_air_inst_op(i3).to_string() == "l.ult") &&
            pairp(d3) &&
            tail(d3).is_none() &&
            (xa_list_len(a3) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a3)) == xa_air_v_dst_name(head(d2))) &&
            al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a3)) == ln) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(d3))) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_list_len(xa_air_v_op_arg2(nth(1, tas))) == 1) &&
            al_eq(xa_air_v_op_tag(head(xa_air_v_op_arg2(nth(1, tas)))), sym("var")) &&
            (xa_air_v_op_arg1(head(xa_air_v_op_arg2(nth(1, tas)))) == xa_air_v_dst_name(head(d2))) &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) {
            vec![
                p1,
                ml,
                xa_air_v_op_arg1(nth(1, a2)),
                xa_air_v_dst_name(head(d2)),
                xa_air_v_dst_name(head(d3)),
                xa_air_v_op_arg1(nth(1, tas)),
                nth(2, tas)
            ]
        } else {
            None
        }
    }
}

/// Slice vector `v` from index `i` to `n`.
// local
fn xa_air_r1_vec_slice(v: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_r1_vec_slice(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Map every SSA var (block params + inst dsts) to its defining block id.
// local
fn xa_air_r1_vdb_ps(ps: Val, b: i64, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xa_air_r1_vdb_ps(tail(ps), b, map_put(m, xa_air_v_dst_name(head(ps)), b))
    }
}

// local
fn xa_air_r1_vdb_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ds = xa_air_inst_dsts(al_vec_ref(insts, i));
        xa_air_r1_vdb_insts(insts, al_wrap((i + 1)), n, b, (if (pairp(ds) && tail(ds).is_none()) { map_put(m, xa_air_v_dst_name(head(ds)), b) } else { m }))
    }
}

// local
fn xa_air_r1_vdb_blks(blocks: Vec<Val>, b: i64, nb: i64, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, b);
        let m1 = xa_air_r1_vdb_ps(xa_air_blk_params(blk), b, m);
        let insts = xa_air_blk_insts(blk);
        xa_air_r1_vdb_blks(blocks, al_wrap((b + 1)), nb, xa_air_r1_vdb_insts(insts, 0, insts.len(), b, m1))
    }
}

/// True when no predecessor in `ps` lies inside `dom-m` (rejects backedges from `b3`'s dominated subtree into `b2`/`b3`).
// local
fn xa_air_r1_l2_no_back_p(ps: Val, dom_m: Val) -> Val {
    if ps.is_none() {
        true
    } else if dom_m.contains_key(head(ps)) {
        None
    } else {
        xa_air_r1_l2_no_back_p(tail(ps), dom_m)
    }
}

/// True when block `blk` is neither a loop header, exception handler, nor abnormal instruction-edge target.
// local
fn xa_air_r1_l2_plain_blk_p(blk: Val, inst_tgts: Val) -> Val {
    (
        (!blk.is_none()) &&
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header"))))) &&
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                (!inst_tgts.contains_key(xa_air_blk_name(blk).to_string()))
            )
        )
    )
}

/// Find one `B1 -> B2 -> B3` 2-load window candidate (dominance, non-loop/non-reentered B2/B3, and B3-dominated ex1/ex2 uses).
// local
fn xa_air_r1_l2_find(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, idom: Val, preds_m: Val, inst_tgts: Val, len_m: Val, vdb: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let tm = xa_air_blk_term(blk);
        if ((n < 1) ||
            tm.is_none() ||
            (!(xa_air_term_op(tm).to_string() == "br")) ||
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")))) {
            xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
        } else {
            let last = al_vec_ref(insts, al_wrap((n - 1)));
            let ld = xa_air_inst_dsts(last);
            let la = xa_air_inst_args(last);
            let tas = xa_air_term_args(tm);
            let ok1 = (
                (xa_air_inst_op(last).to_string() == "l.ult") &&
                (
                    pairp(ld) &&
                    (
                        tail(ld).is_none() &&
                        (
                            (xa_list_len(la) == 2) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) &&
                                    (
                                        len_m.contains_key(xa_air_v_op_arg1(nth(1, la))) &&
                                        (
                                            (xa_list_len(tas) == 3) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                                (
                                                    (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(ld))) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                                                        (
                                                            (xa_list_len(xa_air_v_op_arg2(nth(1, tas))) == 1) &&
                                                            (
                                                                al_eq(xa_air_v_op_tag(head(xa_air_v_op_arg2(nth(1, tas)))), sym("var")) &&
                                                                (
                                                                    (xa_air_v_op_arg1(head(xa_air_v_op_arg2(nth(1, tas)))) == xa_air_v_op_arg1(nth(0, la))) &&
                                                                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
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
            let x = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(0, la)) } else { None });
            let ln = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(1, la)) } else { None });
            let b2id = (if al_truthy(&(ok1)) { blkidx.get(xa_air_v_op_arg1(nth(1, tas))) } else { None });
            let b2 = if ((!b2id.is_none()) && (!(b2id == b)) && al_truthy(&(xa_air_r1_dom_p(b, b2id, idom, nb)))) {
                al_vec_ref(blocks, b2id)
            } else {
                None
            };
            let m2 = if al_truthy(&(xa_air_r1_l2_plain_blk_p(b2, inst_tgts))) {
                xa_air_r1_l2_match_b2(b2, x, ln)
            } else {
                None
            };
            let b3id = (if m2.is_none() { None } else { blkidx.get(nth(5, m2)) });
            let b3 = if ((!b3id.is_none()) &&
                    (!(b3id == b)) &&
                    (!(b3id == b2id)) &&
                    al_truthy(&(xa_air_r1_dom_p(b2id, b3id, idom, nb)))) {
                al_vec_ref(blocks, b3id)
            } else {
                None
            };
            let b3ps = if al_truthy(&(xa_air_r1_l2_plain_blk_p(b3, inst_tgts))) {
                xa_air_blk_params(b3)
            } else {
                None
            };
            let m3 = if ((xa_list_len(b3ps) == 1) &&
                    (xa_air_v_dst_type(head(b3ps)).to_string() == "i64") &&
                    (xa_air_blk_insts(b3).len() >= 2)) {
                xa_air_r1_l2_match_b3(xa_air_blk_insts(b3), xa_air_v_dst_name(head(b3ps)))
            } else {
                None
            };
            if m3.is_none() {
                xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
            } else {
                let ml1 = nth(1, m2);
                let k = nth(2, m2);
                let s1 = nth(2, ml1);
                let d1 = nth(3, ml1);
                let d2 = al_wrap((d1 + al_wrap((s1 * k))));
                let p2nm = xa_air_v_dst_name(head(b3ps));
                let o3 = nth(9, m3);
                let f2id = blkidx.get(xa_air_v_op_arg1(nth(6, m2)));
                let ex1 = nth(8, ml1);
                let ex2 = nth(8, m3);
                let mdb = vdb.get(nth(1, ml1));
                let b3dom = xa_air_r1_dom_set(blocks, 0, nb, b3id, idom, HashMap::new());
                let b3tail = xa_air_r1_vec_slice(xa_air_blk_insts(b3), al_wrap((o3 + 2)), xa_air_blk_insts(b3).len(), None);
                let b2f2 = if f2id.is_none() {
                    map_put(HashMap::new(), b2id, true)
                } else {
                    map_put(map_put(HashMap::new(), b2id, true), f2id, true)
                };
                let no_esc = if (nth(1, ml1) == nth(1, m3)) {
                    if (s1 == nth(2, m3)) {
                        if (d1 == nth(3, m3)) {
                            if (!mdb.is_none()) {
                                if al_truthy(&(xa_air_r1_dom_p(mdb, b, idom, nb))) {
                                    if al_truthy(&(xa_air_r1_l2_no_back_p(preds_m.get(b2id), b3dom))) {
                                        if al_truthy(&(xa_air_r1_l2_no_back_p(preds_m.get(b3id), b3dom))) {
                                            if ((s1 == 1) || (s1 == 2) || (s1 == 4) || (s1 == 8)) {
                                                if (d1 >= 0) {
                                                    if (d2 <= 255) {
                                                        if (!(al_truthy(&(xa_air_sbb_bref_uses_any_p(
                                                                xa_air_v_op_arg2(nth(2, tas)),
                                                                map_put(HashMap::new(), xa_air_v_dst_name(head(ld)), true)
                                                            ))))) {
                                                            if (!(al_truthy(&(xa_air_sbb_bref_uses_any_p(xa_air_v_op_arg2(nth(6, m2)), map_put(HashMap::new(), ex1, true)))))) {
                                                                if al_truthy(&(xa_air_sbb_no_escape_p(
                                                                        blocks,
                                                                        0,
                                                                        nb,
                                                                        map_put(HashMap::new(), b, true),
                                                                        map_put(HashMap::new(), xa_air_v_dst_name(head(ld)), true)
                                                                    ))) {
                                                                    if al_truthy(&(xa_air_sbb_no_escape_p(
                                                                            blocks,
                                                                            0,
                                                                            nb,
                                                                            map_put(HashMap::new(), b2id, true),
                                                                            map_put(map_put(map_put(HashMap::new(), nth(0, m2), true), nth(4, ml1), true), nth(4, m2), true)
                                                                        ))) {
                                                                        if al_truthy(&(xa_air_sbb_no_escape_p(blocks, 0, nb, b2f2, map_put(HashMap::new(), nth(3, m2), true)))) {
                                                                            if al_truthy(&(xa_air_sbb_no_escape_p(
                                                                                    blocks,
                                                                                    0,
                                                                                    nb,
                                                                                    map_put(HashMap::new(), b3id, true),
                                                                                    map_put(map_put(HashMap::new(), p2nm, true), nth(4, m3), true)
                                                                                ))) {
                                                                                if al_truthy(&(xa_air_sbb_no_escape_p(blocks, 0, nb, b3dom, map_put(map_put(HashMap::new(), ex1, true), ex2, true)))) {
                                                                                    (
                                                                                        (!(al_truthy(&(xa_air_sbb_insts_uses_any_p(
                                                                                            b3tail,
                                                                                            0,
                                                                                            b3tail.len(),
                                                                                            map_put(map_put(HashMap::new(), p2nm, true), nth(4, m3), true)
                                                                                        ))))) &&
                                                                                        (
                                                                                            xa_air_blk_term(b3).is_none() ||
                                                                                            (!(al_truthy(&(xa_air_sbb_ops_uses_any_p(
                                                                                                xa_air_term_args(xa_air_blk_term(b3)),
                                                                                                map_put(map_put(HashMap::new(), p2nm, true), nth(4, m3), true)
                                                                                            )))))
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
                if al_truthy(&(no_esc)) {
                    vec![b, b2id, b3id, x, ln, m2, m3, b3dom]
                } else {
                    xa_air_r1_l2_find(blocks, al_wrap((b + 1)), nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb)
                }
            }
        }
    }
}

/// Apply one 2-load window fusion `(b1 b2 b3 x ln m2 m3)`.
// local
fn xa_air_r1_l2_apply(fn_: Val, blocks: Vec<Val>, nb: i64, blkidx: Val, vt: Val, len_m: Val, hit: Val) -> Val {
    let b1id = nth(0, hit);
    let b2id = nth(1, hit);
    let b3id = nth(2, hit);
    let x = nth(3, hit);
    let ln = nth(4, hit);
    let m2 = nth(5, hit);
    let m3 = nth(6, hit);
    let ml1 = nth(1, m2);
    let k = nth(2, m2);
    let s1 = nth(2, ml1);
    let d1 = nth(3, ml1);
    let d2 = al_wrap((d1 + al_wrap((s1 * k))));
    let mvar = nth(1, ml1);
    let ex1 = nth(8, ml1);
    let ex2 = nth(8, m3);
    let b1 = al_vec_ref(blocks, b1id);
    let b3 = al_vec_ref(blocks, b3id);
    let i1 = xa_air_blk_insts(b1);
    let n1 = i1.len();
    let tm1 = xa_air_blk_term(b1);
    let tas1 = xa_air_term_args(tm1);
    let i3 = xa_air_blk_insts(b3);
    let n3 = i3.len();
    let ge_nm = xa_air_opt_loop_fresh_blk(concat("_r12g_", ln, "_"), "", k, vt, HashMap::new());
    let dm_nm = xa_air_opt_loop_fresh_blk(
        concat("_r12d_", ln, "_"),
        "",
        k,
        vt,
        map_put(HashMap::new(), ge_nm, true)
    );
    let lm_nm = xa_air_opt_loop_fresh_blk(
        concat("_r12l_", ln, "_"),
        "",
        k,
        vt,
        map_put(map_put(HashMap::new(), ge_nm, true), dm_nm, true)
    );
    let tk0 = map_put(map_put(map_put(HashMap::new(), ge_nm, true), dm_nm, true), lm_nm, true);
    let cf_nm = xa_air_opt_loop_fresh_blk(concat("_r12f_", number_to_string(b1id), "_"), "", k, vt, tk0);
    let cs_nm = xa_air_opt_loop_fresh_blk(
        concat("_r12s_", number_to_string(b1id), "_"),
        "",
        k,
        vt,
        map_put(tk0, cf_nm, true)
    );
    let fld1 = xa_air_opt_loop_fresh_blk(
        concat("_r12a_", number_to_string(b1id), "_"),
        "",
        k,
        vt,
        map_put(map_put(tk0, cf_nm, true), cs_nm, true)
    );
    let fex1 = xa_air_opt_loop_fresh_blk(
        concat("_r12b_", number_to_string(b1id), "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(tk0, cf_nm, true), cs_nm, true), fld1, true)
    );
    let fld2 = xa_air_opt_loop_fresh_blk(
        concat("_r12c_", number_to_string(b1id), "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(tk0, cf_nm, true), cs_nm, true), fld1, true), fex1, true)
    );
    let fex2 = xa_air_opt_loop_fresh_blk(
        concat("_r12e_", number_to_string(b1id), "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, true), cs_nm, true), fld1, true), fex1, true), fld2, true)
    );
    let p1j = xa_air_opt_loop_fresh_blk(
        concat("_r12p1_", number_to_string(b3id), "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, true), cs_nm, true), fld1, true), fex1, true), fld2, true), fex2, true)
    );
    let p2j = xa_air_opt_loop_fresh_blk(
        concat("_r12p2_", number_to_string(b3id), "_"),
        "",
        k,
        vt,
        map_put(map_put(map_put(map_put(map_put(map_put(map_put(tk0, cf_nm, true), cs_nm, true), fld1, true), fex1, true), fld2, true), fex2, true), p1j, true)
    );
    let bf_nm = xa_air_opt_loop_fresh_blk(
        concat("r12_f_", number_to_string(b1id), "_"),
        "",
        k,
        blkidx,
        HashMap::new()
    );
    let bs_nm = xa_air_opt_loop_fresh_blk(
        concat("r12_s_", number_to_string(b1id), "_"),
        "",
        k,
        blkidx,
        map_put(HashMap::new(), bf_nm, true)
    );
    let bj_nm = xa_air_opt_loop_fresh_blk(
        concat("r12_j_", number_to_string(b3id), "_"),
        "",
        k,
        blkidx,
        map_put(map_put(HashMap::new(), bf_nm, true), bs_nm, true)
    );
    let hoist = vec![
        xa_air_mk_inst(
            vec![vec![ge_nm, "b1"]],
            "l.uge",
            vec![vec![sym("var"), ln], vec![sym("imm-i"), k]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![dm_nm, "i64"]],
            "l.sub",
            vec![vec![sym("var"), ln], vec![sym("imm-i"), k]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec![lm_nm, "i64"]],
            "l.select",
            vec![vec![sym("var"), ge_nm], vec![sym("var"), dm_nm], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        )
    ];
    let nlast = xa_air_mk_inst(
        vec![vec![cf_nm, "b1"]],
        "l.ult",
        vec![vec![sym("var"), x], vec![sym("var"), lm_nm]],
        None,
        None,
        None
    );
    let hoist_local = (nb > 80);
    let nb1_i0 = reverse(
        cons(
            nlast,
            if al_truthy(&(hoist_local)) {
                xa_rev_prepend(hoist, xa_air_opt_gvn_prefix(i1, 0, al_wrap((n1 - 1)), None))
            } else {
                xa_air_opt_gvn_prefix(i1, 0, al_wrap((n1 - 1)), None)
            }
        )
    );
    let nb1 = xa_air_mk_blk(
        b1id,
        xa_air_blk_name(b1),
        xa_air_blk_params(b1),
        xa_air_list_to_vec(nb1_i0),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), cf_nm], vec![sym("blk-ref"), bf_nm, None], vec![sym("blk-ref"), bs_nm, None]],
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
        ),
        xa_air_blk_attrs(b1)
    );
    let o3 = nth(9, m3);
    let nb3 = xa_air_mk_blk(
        b3id,
        xa_air_blk_name(b3),
        xa_air_blk_params(b3),
        xa_air_list_to_vec(vec![al_vec_ref(i3, o3), al_vec_ref(i3, al_wrap((o3 + 1)))]),
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), bj_nm, vec![vec![sym("var"), ex1], vec![sym("var"), ex2]]]],
            None,
            None
        ),
        vec!["cold"]
    );
    let bf = xa_air_mk_blk(
        -1,
        bf_nm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![fld1, nth(5, ml1)]],
                    "l.loadx",
                    vec![
                        nth(0, ml1),
                        vec![sym("var"), mvar],
                        vec![sym("var"), x],
                        vec![sym("imm-i"), s1],
                        vec![sym("imm-i"), d1]
                    ],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![fex1, "i64"]],
                    nth(6, ml1),
                    vec![nth(7, ml1), vec![sym("var"), fld1]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![fld2, nth(5, m3)]],
                    "l.loadx",
                    vec![
                        nth(0, m3),
                        vec![sym("var"), mvar],
                        vec![sym("var"), x],
                        vec![sym("imm-i"), s1],
                        vec![sym("imm-i"), d2]
                    ],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec![fex2, "i64"]],
                    nth(6, m3),
                    vec![nth(7, m3), vec![sym("var"), fld2]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "jump",
            vec![vec![sym("blk-ref"), bj_nm, vec![vec![sym("var"), fex1], vec![sym("var"), fex2]]]],
            None,
            None
        ),
        None
    );
    let bs = xa_air_mk_blk(
        -1,
        bs_nm,
        None,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec![cs_nm, "b1"]],
                    "l.ult",
                    vec![vec![sym("var"), x], vec![sym("var"), ln]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), cs_nm], nth(1, tas1), nth(2, tas1)],
            xa_air_term_src(tm1),
            xa_air_term_attrs(tm1)
        ),
        vec!["cold"]
    );
    let sm = map_put(map_put(HashMap::new(), ex1, vec![sym("var"), p1j]), ex2, vec![sym("var"), p2j]);
    let bj_i = {
        let sl = xa_air_r1_vec_slice(i3, al_wrap((o3 + 2)), n3, None);
        if (o3 == 0) {
            sl
        } else {
            xa_air_r1_prepend_vec(vec![i3[0]], sl, 0, sl.len(), None)
        }
    };
    let bj = xa_air_r1_l2_subst_blk(xa_air_mk_blk(
        -1,
        bj_nm,
        vec![vec![p1j, "i64"], vec![p2j, "i64"]],
        bj_i,
        xa_air_blk_term(b3),
        xa_air_blk_attrs(b3)
    ), sm);
    let db = (if al_truthy(&(hoist_local)) { -1 } else { len_m.get(ln) });
    let blks1 = xa_air_r1_l2_subst_all(blocks, 0, nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, nth(7, hit), None);
    let blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, vec![bf, bs, bj], None);
    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, blks2))
}

// local
fn xa_air_r1_l2_subst_blk(blk: Val, sm: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    let ni = xa_air_r1_l2_sub_insts(insts, 0, insts.len(), sm, None);
    let nt = if tm.is_none() {
        None
    } else {
        xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
    };
    xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        ni,
        nt,
        xa_air_blk_attrs(blk)
    )
}

// local
fn xa_air_r1_l2_sub_insts(insts: Vec<Val>, i: i64, n: i64, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        xa_air_r1_l2_sub_insts(insts, al_wrap((i + 1)), n, sm, cons(
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))
    }
}

// local
fn xa_air_r1_l2_subst_all(blocks: Vec<Val>, b: i64, nb: i64, b1id: i64, b2id: i64, b3id: i64, nb1: Val, nb3: Val, db: i64, ln: Val, hoist: Val, sm: Val, b3dom: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b0 = (if (b == b1id) { nb1 } else { (if (b == b3id) { nb3 } else { (if (b == b2id) { {
            let bk = al_vec_ref(blocks, b);
            xa_air_mk_blk(
                b,
                xa_air_blk_name(bk),
                xa_air_blk_params(bk),
                xa_air_blk_insts(bk),
                xa_air_blk_term(bk),
                vec!["cold"]
            )
        } } else { (if b3dom.contains_key(b) { xa_air_r1_l2_subst_blk(al_vec_ref(blocks, b), sm) } else { al_vec_ref(blocks, b) }) }) }) });
        let b1 = if (!(b == db)) {
            b0
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_bp_apply_ins(xa_air_blk_insts(b0), vec![cons(ln, hoist)]),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        };
        xa_air_r1_l2_subst_all(blocks, al_wrap((b + 1)), nb, b1id, b2id, b3id, nb1, nb3, db, ln, hoist, sm, b3dom, cons(b1, acc))
    }
}

/// Public entry R1-H: Speculative 2-load window fusion (up to 3 rounds).
// local
fn xa_air_r1_l2_loop(fn_: Val, rounds: i64) -> Val {
    if (rounds <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
        if ((nb < 4) || (len_m.len() == 0)) {
            fn_
        } else {
            let pri = xa_air_opt_blks_pri(blocks, blkidx);
            let preds_m = nth(0, pri);
            let idom = nth(2, pri);
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let vdb = xa_air_r1_vdb_blks(blocks, 0, nb, HashMap::new());
            let hit = xa_air_r1_l2_find(blocks, 0, nb, blkidx, idom, preds_m, inst_tgts, len_m, vdb);
            if hit.is_none() {
                fn_
            } else {
                xa_air_r1_l2_loop(xa_air_r1_l2_apply(fn_, blocks, nb, blkidx, vt, len_m, hit), al_wrap((rounds - 1)))
            }
        }
    }
}

pub fn xa_air_opt_r1_load2_win_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        xa_air_r1_l2_loop(fn_, 3)
    }
}

