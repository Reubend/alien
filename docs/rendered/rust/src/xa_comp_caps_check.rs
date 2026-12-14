// [Alien pure view (rust) | 168 fns, 0 structs | 0 effectful]
// effects: pmap=2
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
fn al_vec_push<T: Clone>(v: &[T], x: T) -> Vec<T> { if v.len() >= 33554432 { panic!("vector size limit exceeded"); } let mut out = v.to_vec(); out.push(x); out }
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Seeds candidate non-`!dyn` indirect-calling functions whose only dynamic calls target unshadowed parameters
/// (a function passing an unchecked `'dyn` value to an effect-typed callback parameter never qualifies).
pub fn xa_fncap_init_cands(names: Val, fncaps: Val, funs: Val, info: Val, globs: Val, stypes: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let rec = xa_sb_get_val(fn_, info);
        if (rec.is_none() ||
            (nth(1, rec)).is_none() ||
            al_truthy(&(xa_fncap_targs_has_dyn_p(nth(10, rec))))) {
            xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
        } else {
            let chit = xa_sb_get(fn_, fncaps);
            let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
            let dcaps = (if cspec.is_none() { None } else { head(cspec) });
            let hasdyn = xa_str_in_list_p("dyn", dcaps);
            if al_truthy(&(hasdyn)) {
                xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
            } else {
                let frec = xa_sb_get_val(fn_, funs);
                if (frec.is_none() || (nth(3, frec)).is_none()) {
                    xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
                } else {
                    let pnames = xa_pure_param_names(nth(2, frec), None);
                    let pmap = xa_fncap_param_idx_map(pnames, 0, None);
                    let pidxs = xa_fncap_param_ind_loop(
                        xa_push_exprs_with(None, None, nth(3, frec)),
                        pmap,
                        pnames,
                        funs,
                        info,
                        globs,
                        stypes,
                        None
                    );
                    if (al_eq(pidxs, sym("bad")) || pidxs.is_none()) {
                        xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, acc)
                    } else {
                        xa_fncap_init_cands(tail(names), fncaps, funs, info, globs, stypes, xa_sb_put(fn_, cons(true, pidxs), acc))
                    }
                }
            }
        }
    }
}

/// Pushes a list of expressions tagged with `(sh . all-lex)` onto the call-site verification stack.
pub fn xa_fncap_s_push(exprs: Val, sh: Val, all_lex: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else {
        xa_fncap_s_push(tail(exprs), sh, all_lex, cons(vec![head(exprs), sh, all_lex], stk))
    }
}

/// Pushes `let` RHS expressions onto the call-site verification stack.
pub fn xa_fncap_s_push_let_rhss(bnds: Val, sh: Val, all_lex: Val, stk: Val) -> Val {
    if bnds.is_none() {
        stk
    } else {
        let b = head(bnds);
        let s1 = (if (pairp(b) && pairp(tail(b))) { cons(vec![nth(1, b), sh, all_lex], stk) } else { stk });
        xa_fncap_s_push_let_rhss(tail(bnds), sh, all_lex, s1)
    }
}

/// Pushes sequential `let*` RHS expressions onto the call-site verification stack, returning `(final-sh final-lex . stk)`.
pub fn xa_fncap_s_push_letstar(bnds: Val, sh: Val, all_lex: Val, stk: Val) -> Val {
    if bnds.is_none() {
        cons(cons(sh, all_lex), stk)
    } else {
        let b = head(bnds);
        let s1 = (if (pairp(b) && pairp(tail(b))) { cons(vec![nth(1, b), sh, all_lex], stk) } else { stk });
        let bns = xa_o2_let_bnd_names(vec![b], None);
        let nsh = xa_sym_set_add_list(bns, sh);
        let nlex = xa_sym_set_add_list(bns, all_lex);
        xa_fncap_s_push_letstar(tail(bnds), nsh, nlex, s1)
    }
}

/// Pushes `cond` clause expressions onto the call-site verification stack.
pub fn xa_fncap_s_push_cond(cls: Val, sh: Val, all_lex: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_fncap_s_push(cl, sh, all_lex, stk) } else { stk });
        xa_fncap_s_push_cond(tail(cls), sh, all_lex, s1)
    }
}

/// Pushes `case` arm bodies onto the call-site verification stack.
pub fn xa_fncap_s_push_case(cls: Val, sh: Val, all_lex: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let cl = head(cls);
        let s1 = (if pairp(cl) { xa_fncap_s_push(tail(cl), sh, all_lex, stk) } else { stk });
        xa_fncap_s_push_case(tail(cls), sh, all_lex, s1)
    }
}

/// Tests whether one argument passed to a candidate pure HO function is statically pure and indirection-free (a function
/// with effect-typed callback parameters never is: the candidate calls it with unchecked arguments).
pub fn xa_fncap_pure_ho_arg_p(arg: Val, sh: Val, all_lex: Val, cur_fn: Val, cur_pmap: Val, target_fn: Val, target_idx: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val) -> Val {
    if ((!cur_fn.is_none()) &&
        (cur_fn == target_fn) &&
        symbolp(arg) &&
        (xa_sb_has_p(arg.to_string(), sh)).is_none()) {
        let ph = xa_avl_get(arg.to_string(), cur_pmap);
        ((!ph.is_none()) && (tail(ph) == target_idx))
    } else if al_truthy(&(xa_fncap_is_inline_lam_p(arg))) {
        let lh = xa_parse_lambda_hdr(tail(arg));
        let nbnd = xa_sym_set_add_list(nth(1, lh), all_lex);
        let lr = xa_fncap_analyze_lam_work(
            vec![vec![nbnd, nth(4, lh)]],
            funs,
            0,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            0,
            None,
            None,
            None,
            vec![stypes, (if cur_fn.is_none() { "<top-level>" } else { cur_fn }), None]
        );
        (
            (nth(1, lr)).is_none() &&
            (
                (xa_fncap_lam_eff_p(lr, funs, info, globs, fncaps, stypes)).is_none() &&
                (xa_fncap_has_unknown_ext_p(nth(3, lr), funs, globs)).is_none()
            )
        )
    } else if (symbolp(arg) && (xa_sb_has_p(arg.to_string(), all_lex)).is_none()) {
        let anm = arg.to_string();
        if al_truthy(&(xa_sb_has_p(anm, funs))) {
            let arec = xa_sb_get_val(anm, info);
            (
                (xa_fncap_fn_mask(anm, info, globs) == 0) &&
                (
                    (xa_fncap_unknown_ext_p(anm, funs, info, globs)).is_none() &&
                    (
                        (xa_fncap_fn_hasdyn_p(anm, fncaps, info, globs)).is_none() &&
                        (
                            (stypes.is_none() || (xa_sb_get_val(concat(" ?fneffdecl:", anm), stypes)).is_none()) &&
                            (
                                (!arec.is_none()) &&
                                ((nth(1, arec)).is_none() && (xa_fncap_callee_eff_params(anm, stypes)).is_none())
                            )
                        )
                    )
                )
            )
        } else {
            (
                (!xa_builtin_info(xa_bi_name(anm)).is_none()) &&
                (
                    (xa_extern_c_p(anm, stypes)).is_none() &&
                    (xa_op_required_cap(anm).is_none() && xa_fncap_ho_kind(anm).is_none())
                )
            )
        }
    } else {
        None
    }
}

/// Verifies every dynamically-called parameter index of `target-fn` receives a statically pure argument at one call site.
pub fn xa_fncap_cand_args_ok_p(pidxs: Val, args: Val, sh: Val, all_lex: Val, cur_fn: Val, cur_pmap: Val, target_fn: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val) -> Val {
    if pidxs.is_none() {
        true
    } else if al_truthy(&(xa_fncap_pure_ho_arg_p(nth(head(pidxs), args), sh, all_lex, cur_fn, cur_pmap, target_fn, head(pidxs), funs, info, globs, fncaps, stypes))) {
        xa_fncap_cand_args_ok_p(tail(pidxs), args, sh, all_lex, cur_fn, cur_pmap, target_fn, funs, info, globs, fncaps, stypes)
    } else {
        None
    }
}

/// Walks expressions to disqualify any candidate HO function that escapes as a value or receives a non-pure arg.
pub fn xa_fncap_verify_sites_loop(stk: Val, cur_fn: Val, cur_pmap: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val, cands: Val) -> Val {
    if (stk.is_none() || cands.is_none()) {
        cands
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let expr = nth(0, it);
        let sh = nth(1, it);
        let all_lex = nth(2, it);
        if symbolp(expr) {
            let nm = expr.to_string();
            if ((xa_sb_has_p(nm, all_lex)).is_none() && (!((xa_sb_get_val(nm, cands)).is_none()))) {
                xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, xa_sb_put(nm, None, cands))
            } else {
                xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
            }
        } else if pairp(expr).is_none() {
            xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_fncap_verify_sites_loop(xa_fncap_s_push(expr, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                } else if __xar_case_k == sym("let") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else {
                        let bnds = head(args);
                        let s1 = xa_fncap_s_push_let_rhss(bnds, sh, all_lex, rem);
                        let bns = xa_o2_let_bnd_names(bnds, None);
                        let nsh = xa_sym_set_add_list(bns, sh);
                        let nlex = xa_sym_set_add_list(bns, all_lex);
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(tail(args), nsh, nlex, s1), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                } else if __xar_case_k == sym("let*") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else {
                        let lr = xa_fncap_s_push_letstar(head(args), sh, all_lex, rem);
                        let nsh = head(head(lr));
                        let nlex = tail(head(lr));
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(tail(args), nsh, nlex, tail(lr)), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                } else if __xar_case_k == sym("mv-let") || __xar_case_k == sym("bind") {
                    if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else {
                        let pns = xa_pure_param_names(head(args), None);
                        let nsh = xa_sym_set_add_list(pns, sh);
                        let nlex = xa_sym_set_add_list(pns, all_lex);
                        let s1 = cons(vec![nth(1, args), sh, all_lex], xa_fncap_s_push(tail(tail(args)), nsh, nlex, rem));
                        xa_fncap_verify_sites_loop(s1, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                } else if __xar_case_k == sym("lambda") {
                    if pairp(args).is_none() {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else {
                        let lh = xa_parse_lambda_hdr(args);
                        let pns = nth(1, lh);
                        let nsh = xa_sym_set_add_list(pns, sh);
                        let nlex = xa_sym_set_add_list(pns, all_lex);
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(nth(4, lh), nsh, nlex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                } else if __xar_case_k == sym("cond") {
                    xa_fncap_verify_sites_loop(xa_fncap_s_push_cond(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                } else if __xar_case_k == sym("case") {
                    if pairp(args).is_none() {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else {
                        xa_fncap_verify_sites_loop(cons(vec![head(args), sh, all_lex], xa_fncap_s_push_case(tail(args), sh, all_lex, rem)), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                } else if __xar_case_k == sym("if") || __xar_case_k == sym("and") || __xar_case_k == sym("or") || __xar_case_k == sym("progn") || __xar_case_k == sym("catch-return") || __xar_case_k == sym("return-val") || __xar_case_k == sym("values") || __xar_case_k == sym("with-arena") {
                    xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                } else {
                    let hn = hd.to_string();
                    if (hn == "__xa_vec_lit") {
                        xa_fncap_verify_sites_loop(rem, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else if ((hn == "__xa_setq") || (hn == "__xa_uniq")) {
                        let s1 = (if pairp(tail(args)) { cons(vec![nth(1, args), sh, all_lex], rem) } else { rem });
                        xa_fncap_verify_sites_loop(s1, cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else if (hn == "__xa_while") {
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    } else if ((xa_sb_has_p(hn, all_lex)).is_none() && (!((xa_sb_get_val(hn, cands)).is_none()))) {
                        let ce = xa_sb_get_val(hn, cands);
                        let frec = xa_sb_get_val(hn, funs);
                        let ok = if (!frec.is_none()) {
                            if (xa_list_len(args) == nth(1, frec)) {
                                xa_fncap_cand_args_ok_p(tail(ce), args, sh, all_lex, cur_fn, cur_pmap, hn, funs, info, globs, fncaps, stypes)
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let cands1 = (if al_truthy(&(ok)) { cands } else { xa_sb_put(hn, None, cands) });
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands1)
                    } else {
                        xa_fncap_verify_sites_loop(xa_fncap_s_push(args, sh, all_lex, rem), cur_fn, cur_pmap, funs, info, globs, fncaps, stypes, cands)
                    }
                }
            }
        }
    }
}

/// Runs call-site and escape verification for candidate pure HO functions across all module function bodies.
pub fn xa_fncap_verify_all_fns(names: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val, cands: Val) -> Val {
    if (names.is_none() || cands.is_none()) {
        cands
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if (frec.is_none() || (nth(3, frec)).is_none()) {
            xa_fncap_verify_all_fns(tail(names), funs, info, globs, fncaps, stypes, cands)
        } else {
            let pnames = xa_pure_param_names(nth(2, frec), None);
            let pmap = xa_fncap_param_idx_map(pnames, 0, None);
            let plex = xa_sym_set_add_list(pnames, None);
            let cands1 = xa_fncap_verify_sites_loop(xa_fncap_s_push(nth(3, frec), None, plex, None), fn_, pmap, funs, info, globs, fncaps, stypes, cands);
            xa_fncap_verify_all_fns(tail(names), funs, info, globs, fncaps, stypes, cands1)
        }
    }
}

/// Computes verified pure-HO candidates for whole-program `has-ee` builds (functions whose only dynamic calls
/// target unshadowed parameters, never escape as values, and receive only statically pure indirection-free args).
pub fn xa_fncap_safe_ind_info(names: Val, funs: Val, info: Val, globs: Val, fncaps: Val, stypes: Val, xcmtops: Val) -> Val {
    let __th_1 = None;
    let __th_2 = xa_fncap_init_cands(names, fncaps, funs, info, globs, stypes, __th_1);
    let __th_3 = xa_fncap_verify_all_fns(names, funs, info, globs, fncaps, stypes, __th_2);
    xa_fncap_verify_sites_loop(xa_fncap_s_push(xcmtops, None, None, None), None, None, funs, info, globs, fncaps, stypes, __th_3)
}

/// Pass 2 of capability enforcement: requires `!dyn` on any function making an UNACCOUNTED dynamic closure
/// call when `has-ee` is set. A call whose target the effect checker already charges (`'tracked`, a callback
/// read out of an effect-parameterized container or struct field) is exempt, and never counts as the
/// `PURE_IND_CALL` an escaping effectful closure may not be linked against.
pub fn xa_fncap_pass2_loop(names: Val, fncaps: Val, info: Val, stypes: Val, has_ee: Val, has_pi: Val, safe_info: Val) -> Val {
    if names.is_none() {
        has_pi
    } else {
        let fn_ = head(names);
        let rec = xa_sb_get_val(fn_, info);
        if rec.is_none() {
            xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, has_pi, safe_info)
        } else {
            let pi0 = xa_fncap_check_pmap_ind(fn_, nth(6, rec), nth(7, rec), info, stypes, has_ee, has_pi);
            if (nth(1, rec)).is_none() {
                xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, pi0, safe_info)
            } else {
                let chit = xa_sb_get(fn_, fncaps);
                let cspec = (if (chit.is_none() || tail(chit).is_none()) { None } else { tail(chit) });
                let dcaps = (if cspec.is_none() { None } else { head(cspec) });
                let trkd = al_eq(nth(1, rec), sym("tracked"));
                let hasdyn = xa_str_in_list_p("dyn", dcaps);
                if al_truthy(&(has_ee)) {
                    if (al_truthy(&(hasdyn)) ||
                        al_truthy(&(trkd)) ||
                        ((!safe_info.is_none()) && (!((xa_sb_get_val(fn_, safe_info)).is_none())))) {
                        xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, pi0, safe_info)
                    } else {
                        panic!("{}", concat("Capability error in ", concat(fn_, ": dynamic closure call requires !dyn when module has escaping effectful closures")));
                    }
                } else {
                    xa_fncap_pass2_loop(tail(names), fncaps, info, stypes, has_ee, (if al_truthy(&(pi0)) { pi0 } else { (hasdyn.is_none() && trkd.is_none()) }), safe_info)
                }
            }
        }
    }
}

/// Collects verified non-escaping `'fn` target names from `targs` (recursing into `'lamrec`) into `globs` as `" ?xcok <name>" -> mask`.
pub fn xa_fncap_mark_targs_clo_ok(stk: Val, info: Val, globs: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let ta = head(stk);
        let rem = tail(stk);
        let kind = nth(3, ta);
        let aval = nth(4, ta);
        if al_eq(kind, sym("fn")) {
            let m = xa_fncap_fn_mask(aval, info, globs);
            xa_fncap_mark_targs_clo_ok(rem, info, globs, (if (!(m == 0)) { xa_sb_put(concat(" ?xcok ", string_downcase(aval)), m, acc) } else { acc }))
        } else if al_eq(kind, sym("lamrec")) {
            xa_fncap_mark_targs_clo_ok(xa_append_fast(nth(9, aval), rem), info, globs, acc)
        } else {
            xa_fncap_mark_targs_clo_ok(rem, info, globs, acc)
        }
    }
}

/// Records `" ?xcok <name>"` for every verified effect-typed/effect-poly `'fn` argument across all functions in `info`.
pub fn xa_fncap_mark_all_clo_ok(names: Val, info: Val, globs: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let rec = xa_sb_get_val(head(names), info);
        xa_fncap_mark_all_clo_ok(tail(names), info, globs, if (rec.is_none() || (nth(10, rec)).is_none()) {
            acc
        } else {
            xa_fncap_mark_targs_clo_ok(nth(10, rec), info, globs, acc)
        })
    }
}

/// Records `" ?xsafe <fn>" -> pidxs` in `globs` for every verified pure higher-order candidate in `safe-info` (its
/// dynamically called parameter indices), so `xa-gtyp-chk-pure-ho-args` checks each argument passed there against the
/// types the checker inferred, including the parameters of an unannotated lambda, which this pass cannot see.
pub fn xa_fncap_mark_safe(names: Val, safe_info: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let ce = xa_sb_get_val(head(names), safe_info);
        xa_fncap_mark_safe(tail(names), safe_info, if (pairp(ce) && pairp(tail(ce))) {
            xa_sb_put(concat(" ?xsafe ", string_downcase(head(names))), tail(ce), acc)
        } else {
            acc
        })
    }
}

/// Top-level per-function capability verifier enforcing pure-by-default, effect-annotated/polymorphic function
/// bounds, `!dyn` isolation, worker purity, and `.xao2` ` ?xf`/` ?xe`/` ?xi` metadata.
pub fn xa_check_fn_caps_mod(mod_: Val, check_mod_p: Val) -> Val {
    "Enforce pure-by-default functions, effect-checked closures, !dyn, and cross-XAO2 caps across module.";
    let _cbv = xa_ffi_check_callbacks_early(mod_);
    let names = xa_cmod_xcmfunord(mod_);
    let funs = xa_cmod_xcmfuns(mod_);
    let globs0 = xa_cmod_xcmglobs(mod_);
    let fncaps = xa_cmod_fncaps(mod_);
    let tt0 = xa_cmod_typtbl(mod_);
    let stypes = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let modcaps = xa_cmod_caps(mod_);
    let hasmc = (!modcaps.is_none());
    let allowed = (if al_truthy(&(hasmc)) { tail(modcaps) } else { None });
    let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod_))).is_none()));
    let ut_pre = xa_uq_build_tbl(funs, xa_cmod_utbl(mod_), globs0);
    let upstr = xa_fncap_build_upstr(ut_pre);
    let fidx = xa_fncap_build_idx(stypes, upstr);
    let ir = xa_fncap_init_info_par(names, fncaps, funs, globs0, stypes, notc, fidx, xa_cmod_sandbox_p(mod_));
    let info0 = nth(0, ir);
    let depnames = nth(1, ir);
    let hasu0 = nth(2, ir);
    let uqfns = nth(3, ir);
    let lafns = nth(4, ir);
    let sqfns = nth(5, ir);
    let info1 = xa_fncap_fp_loop(depnames, fncaps, info0, globs0, stypes);
    let trec = xa_fncap_scan_exprs(
        xa_cmod_xcmtops(mod_),
        None,
        funs,
        globs0,
        vec![stypes, "<top-level>", None, notc, None, None, fidx]
    );
    let hasu = (hasu0 | nth(9, trec));
    let p1 = xa_fncap_pass1_loop(names, fncaps, funs, info1, globs0, stypes, check_mod_p, allowed, hasmc, None);
    let ee1 = head(p1);
    let globs1 = tail(p1);
    let _ttg = xa_fncap_check_targs_loop("<top-level>", None, nth(10, trec), funs, fncaps, info1, globs0, stypes);
    let _tpf = xa_fncap_check_pmapfns("<top-level>", nth(6, trec), funs, info1, globs0);
    let _tpl = xa_fncap_check_pelams("<top-level>", nth(7, trec), funs, info1, globs0, fncaps, stypes);
    let ee2 = xa_fncap_check_escbis("<top-level>", None, true, nth(8, trec), ee1);
    let ee3 = xa_fncap_check_escfns("<top-level>", None, true, nth(4, trec), funs, info1, globs0, ee2);
    let ee4 = xa_fncap_check_elams(
        "<top-level>",
        None,
        true,
        nth(5, trec),
        funs,
        info1,
        globs0,
        fncaps,
        stypes,
        ee3
    );
    let has_ee = if al_truthy(&(ee4)) {
        ee4
    } else {
        al_or(
            xa_fncap_targs_dyn_ee_p(nth(10, trec), funs, fncaps, info1, globs0, stypes),
            || al_or(
                xa_fncap_deps_ext_dyneff_p(nth(2, trec), info1, globs0),
                || al_or(
                    xa_fncap_targs_cont_ee_p(nth(10, trec), None, funs, info1, globs0, stypes),
                    || xa_fncap_any_cont_ee_p(names, funs, info1, globs0, stypes)
                )
            )
        )
    };
    let pi0 = xa_fncap_check_pmap_ind("<top-level>", nth(6, trec), nth(7, trec), info1, stypes, has_ee, None);
    let _tind = if (al_eq(nth(1, trec), true) && al_truthy(&(has_ee))) {
        panic!("{}", "Capability error: top-level dynamic closure call not allowed when module has escaping effectful closures")
    } else {
        {
            let tmask0 = xa_fncap_merge_deps(nth(2, trec), info1, globs0, nth(0, trec));
            let tmask = xa_fncap_merge_targs(nth(10, trec), fncaps, info1, globs0, stypes, tmask0);
            if (!((tmask & 256) == 0)) {
                panic!("{}", "Capability error in <top-level>: requires !dyn (top-level has no !dyn declaration)");
            } else {
                true
            }
        }
    };
    let safe_info = if (al_truthy(&(has_ee)) && (xa_cmod_xcmobjpfx(mod_) == "")) {
        xa_fncap_safe_ind_info(names, funs, info1, globs0, fncaps, stypes, xa_cmod_xcmtops(mod_))
    } else {
        None
    };
    let pi1 = xa_fncap_pass2_loop(names, fncaps, info1, stypes, has_ee, pi0, safe_info);
    let has_pi = (if al_truthy(&(pi1)) { pi1 } else { al_eq(nth(1, trec), true) });
    let globs1b = xa_fncap_mark_targs_clo_ok(nth(10, trec), info1, globs0, xa_fncap_mark_all_clo_ok(names, info1, globs0, globs1));
    let globs1c = if safe_info.is_none() {
        globs1b
    } else {
        xa_fncap_mark_safe(map_keys(safe_info), safe_info, globs1b)
    };
    let globs2 = xa_sb_put(
        " ?xi ",
        (if al_truthy(&(has_pi)) { 1 } else { 0 }),
        xa_sb_put(" ?xe ", (if al_truthy(&(has_ee)) { 1 } else { 0 }), globs1c)
    );
    let mod1 = xa_cmod_with_v(mod_, map_put(tail(tail(tail(mod_))), 2, globs2));
    let has_real_u = (!((hasu & 1) == 0));
    let has_let_ann = (!((hasu & 2) == 0));
    let ut0 = xa_cmod_utbl(mod1);
    let ut1 = if al_truthy(&(xa_sb_has_p(" ?saw_uq_scan", ut0))) {
        ut0
    } else {
        xa_sb_put(" ?saw_uq_scan", true, ut0)
    };
    let ut2 = if (al_truthy(&(has_real_u)) && (xa_sb_has_p(" ?has_uniq_use", ut1)).is_none()) {
        xa_sb_put(" ?has_uniq_use", true, ut1)
    } else {
        ut1
    };
    let ut3 = if (globs0.is_none() && (xa_sb_has_p(" ?no_xu", ut2)).is_none()) {
        xa_sb_put(" ?no_xu", true, ut2)
    } else {
        ut2
    };
    let ut4 = xa_sb_put(
        " ?saw_uq_mentions",
        true,
        xa_sb_put(
            " ?uq_hasu_funs",
            (if (uqfns.len() == 0) { None } else { uqfns }),
            xa_sb_put(
                " ?saw_uq_hasu",
                true,
                xa_sb_put(" ?setq_fns", sqfns, xa_sb_put(" ?saw_setq_scan", true, ut3))
            )
        )
    );
    let mod2 = xa_cmod_set_utbl(mod1, ut4);
    if al_truthy(&(has_let_ann)) {
        let tt = xa_cmod_typtbl(mod2);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let __th_1 = (if tt.is_none() { None } else { head(tail(tt)) });
        let __th_2 = xa_sb_put(" ?has_gen", true, __th_1);
        let __th_3 = xa_sb_put(" ?has_let_ann", true, __th_2);
        let __th_4 = xa_sb_put(" ?let_ann_fns", lafns, __th_3);
        let __th_5 = vec![ft, __th_4];
        xa_cmod_set_typtbl(mod2, __th_5)
    } else {
        mod2
    }
}

/// Tests whether unique variable id `uid` has already been consumed in the `dead` state `(map . uid-list)`.
pub fn xa_uq_dead_has_p(uid: Val, dead: Val) -> Val {
    xa_sb_has_p(uid, head(dead))
}

/// Marks unique variable id `uid` as consumed in `dead` (idempotently recording it in both map and branch log).
pub fn xa_uq_dead_mark(uid: Val, dead: Val) -> Val {
    if al_truthy(&(xa_uq_dead_has_p(uid, dead))) {
        dead
    } else {
        cons(xa_sb_put(uid, true, head(dead)), cons(uid, tail(dead)))
    }
}

/// Joins consumed uids produced inside a branch (stopping at pre-branch tail) into acc.
pub fn xa_uq_dead_join(br_uids: Val, stop_uids: Val, acc: Val) -> Val {
    if (br_uids.is_none() || al_eq(br_uids, stop_uids)) {
        acc
    } else {
        xa_uq_dead_join(tail(br_uids), stop_uids, xa_uq_dead_mark(head(br_uids), acc))
    }
}

/// Extracts the lexical variable ownership AVL map from slot 0 of a uniqueness environment.
pub fn xa_uq_env_vars(env: Val) -> Val {
    nth(0, env)
}

/// Extracts the enclosing `__xa_while` loop nesting depth from slot 1 of a uniqueness environment.
pub fn xa_uq_env_ldepth(env: Val) -> Val {
    nth(1, env)
}

/// Extracts the enclosing `with-arena` nesting depth from slot 2 of a uniqueness environment.
pub fn xa_uq_env_adepth(env: Val) -> Val {
    nth(2, env)
}

/// Extracts the closure-entry `uid` floor from slot 3 of a uniqueness environment: the first uid the innermost closure
/// binds, so only an outer `!T` variable (uid below it) counts as captured.
pub fn xa_uq_env_lamfloor(env: Val) -> Val {
    nth(3, env)
}

/// Replaces slot 0 (`vars`) in a uniqueness environment while preserving loop/arena/lambda depths.
pub fn xa_uq_env_set_vars(env: Val, nvars: Val) -> Val {
    vec![nvars, xa_uq_env_ldepth(env), xa_uq_env_adepth(env), xa_uq_env_lamfloor(env)]
}

/// Binds a list of non-unique (shared) variables into `vars` with monotonically increasing uids.
pub fn xa_uq_bind_shared_list(syms: Val, vars: Val, ld: Val, ad: Val, uid: Val) -> Val {
    if syms.is_none() {
        cons(vars, uid)
    } else {
        let nm = head(syms).to_string();
        xa_uq_bind_shared_list(tail(syms), xa_avl_put(nm, vec![None, ld, ad, uid], vars), ld, ad, (uid + 1))
    }
}

/// Binds a function's formal parameters with their optional `!T` unique container base types at depth 0.
pub fn xa_uq_bind_params(params: Val, puniques: Val, vars: Val, uid: Val) -> Val {
    if params.is_none() {
        cons(vars, uid)
    } else {
        let nm = head(params).to_string();
        let ub = (if puniques.is_none() { None } else { head(puniques) });
        let rpu = (if puniques.is_none() { None } else { tail(puniques) });
        let ent = vec![ub, 0, 0, uid];
        xa_uq_bind_params(tail(params), rpu, xa_avl_put(nm, ent, vars), (uid + 1))
    }
}

/// Consumes a `'uvar` ownership token into `'ufresh` (rejecting double-use or consuming outer unique vars inside loops).
pub fn xa_uq_consume_any(val: Val, env: Val, dead: Val, fn_: Val) -> Val {
    if (pairp(val) && al_eq(head(val), sym("uvar"))) {
        let ubase = nth(1, val);
        let vuid = nth(2, val);
        let vnm = nth(3, val);
        let vbld = nth(4, val);
        if al_truthy(&(xa_uq_dead_has_p(vuid, dead))) {
            panic!("{}", concat("Uniqueness error: aliased/double use of unique variable ", vnm));
        } else if (vbld < xa_uq_env_ldepth(env)) {
            panic!("{}", concat("Uniqueness error: cannot consume outer unique variable ", concat(vnm, " inside loop")));
        } else {
            cons(vec![sym("ufresh"), ubase], xa_uq_dead_mark(vuid, dead))
        }
    } else {
        cons(val, dead)
    }
}

/// True when `base` is one of the six vector container bases produced by the family-polymorphic `vec-*` builtins.
pub fn xa_uq_vecx_base_p(base: Val) -> Val {
    xa_str_in(base, "vec", "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec")
}

/// Exact vector family base of a polymorphic `vec-*` call's first argument when it is a `!T`/`&T` variable, else `"!vecx"`.
pub fn xa_uq_vecx_res_base(args: Val, env: Val) -> Val {
    if (pairp(args) && symbolp(head(args))) {
        let hit = xa_avl_get(head(args).to_string(), xa_uq_env_vars(env));
        if hit.is_none() {
            "!vecx"
        } else {
            let slot = nth(0, tail(hit));
            let b = (if stringp(slot) { slot } else { (if al_truthy(&(xa_bor_slot_p(slot))) { nth(1, slot) } else { None }) });
            if (stringp(b) && al_truthy(&(xa_uq_vecx_base_p(b)))) {
                b
            } else {
                "!vecx"
            }
        }
    } else {
        "!vecx"
    }
}

/// Requires a value to be an unconsumed unique handle matching `want` (or `"!any"`), consuming `'uvar` and
/// verifying container base type.
pub fn xa_uq_consume_to_uniq(val: Val, want: Val, msg: Val, env: Val, dead: Val) -> Val {
    if al_eq(val, sym("err")) {
        cons((if (want == "!any") { sym("err") } else { vec![sym("ufresh"), want] }), dead)
    } else if (pairp(val) && al_eq(head(val), sym("uvar"))) {
        let ubase = nth(1, val);
        let vuid = nth(2, val);
        let vnm = nth(3, val);
        let vbld = nth(4, val);
        if (!((want == "!any") || (ubase == want))) {
            panic!("{}", concat(msg, concat(" (expected !", concat(want, concat(", got !", concat(ubase, ")"))))));
        } else if al_truthy(&(xa_uq_dead_has_p(vuid, dead))) {
            panic!("{}", concat("Uniqueness error: aliased/double use of unique variable ", vnm));
        } else if (vbld < xa_uq_env_ldepth(env)) {
            panic!("{}", concat("Uniqueness error: cannot consume outer unique variable ", concat(vnm, " inside loop")));
        } else {
            cons(vec![sym("ufresh"), ubase], xa_uq_dead_mark(vuid, dead))
        }
    } else if (pairp(val) && al_eq(head(val), sym("ufresh"))) {
        let ubase = nth(1, val);
        if ((want == "!any") || (ubase == want)) {
            cons(val, dead)
        } else if ((ubase == "!vecx") && al_truthy(&(xa_uq_vecx_base_p(want)))) {
            cons(vec![sym("ufresh"), want], dead)
        } else {
            panic!("{}", concat(msg, concat(" (expected !", concat(want, concat(", got !", concat(ubase, ")"))))));
        }
    } else {
        panic!("{}", msg);
    }
}

/// Joins uniqueness ownership results across control-flow branches: preserves `'ufresh` only when both
/// reachable branches yield the same `!T`; a borrowed (`ubor`) arm makes the whole join borrowed.
pub fn xa_uq_join_vals(v1: Val, v2: Val) -> Val {
    if al_truthy(&(xa_bor_val_p(v1))) {
        v1
    } else if al_truthy(&(xa_bor_val_p(v2))) {
        v2
    } else if al_eq(v1, sym("err")) {
        v2
    } else if al_eq(v2, sym("err")) {
        v1
    } else if (pairp(v1) && pairp(v2) && al_eq(head(v1), sym("ufresh")) && al_eq(head(v2), sym("ufresh"))) {
        let b1 = nth(1, v1);
        let b2 = nth(1, v2);
        if (b1 == b2) {
            v1
        } else if ((b1 == "!vecx") && al_truthy(&(xa_uq_vecx_base_p(b2)))) {
            v2
        } else if ((b2 == "!vecx") && al_truthy(&(xa_uq_vecx_base_p(b1)))) {
            v1
        } else {
            sym("shared")
        }
    } else {
        sym("shared")
    }
}

/// Unary read-only builtins (predicates, lengths, sums) that borrow a `!T` argument without consuming ownership.
pub fn xa_uq_ro_1arg_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "functionp",
        "futurep",
        "vecp",
        "pvecp",
        "__xa_plain_vec_p",
        "mapp",
        "pidp",
        "slicep",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "len",
        "length",
        "vec-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "map-len",
        "map-keys",
        "strbuf-len",
        "strbuf-to-str",
        "strbufp",
        "i64-vec-sum",
        "f64-vec-sum",
        "f32-vec-sum",
        "i32-vec-sum",
        "u8-vec-sum"
    )
}

/// Binary read-only builtins (indexing, map lookups, equality, dot products) that borrow `!T` arguments
/// without consuming ownership.
pub fn xa_uq_ro_2arg_p(hn: Val) -> Val {
    xa_str_in(
        hn,
        "vec-ref",
        "__xa_par_ref",
        "i64-vec-ref",
        "f64-vec-ref",
        "f32-vec-ref",
        "i32-vec-ref",
        "u8-vec-ref",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "at",
        "get",
        "has",
        "map-get",
        "map-has",
        "eq",
        "equal",
        "f64-vec-dot",
        "f32-vec-dot",
        "i32-vec-dot",
        "__xa_raw_f64_ref",
        "__xa_raw_i64_ref"
    )
}

/// Maps fresh-allocating container constructors (`vec`, `make-map`, non-empty `map` literals,
/// `*-vec-make`/`from-list`/`add`/`scale`) to their `!T` base type.
pub fn xa_uq_fresh_prod_type(hn: Val, argc: Val) -> Val {
    if ((argc == 1) && (hn == "strbuf-new")) {
        "strbuf"
    } else if al_truthy(&(xa_str_in(hn, "vec", "__xa_par_vec"))) {
        "vec"
    } else if ((hn == "make-map") && (argc == 0)) {
        "map"
    } else if ((hn == "map") && (al_mod(argc, 2) == 0)) {
        "map"
    } else if (((argc == 2) && al_truthy(&(xa_str_in(hn, "i64-vec-make", "ffi-read-i64-vec")))) ||
        ((argc == 1) && (hn == "i64-vec-from-list"))) {
        "i64-vec"
    } else if (((argc == 1) && (hn == "f64-vec-from-list")) ||
        ((argc == 2) &&
            al_truthy(&(xa_str_in(hn, "f64-vec-make", "f64-vec-add", "f64-vec-mul", "f64-vec-scale", "ffi-read-f64-vec"))))) {
        "f64-vec"
    } else if (((argc == 1) && (hn == "f32-vec-from-list")) ||
        ((argc == 2) && al_truthy(&(xa_str_in(hn, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))))) {
        "f32-vec"
    } else if (((argc == 1) && (hn == "i32-vec-from-list")) ||
        ((argc == 2) && al_truthy(&(xa_str_in(hn, "i32-vec-make", "i32-vec-add"))))) {
        "i32-vec"
    } else if (((argc == 1) && (hn == "u8-vec-from-list")) ||
        ((argc == 2) &&
            al_truthy(&(xa_str_in(hn, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))))) {
        "u8-vec"
    } else if (((argc == 2) && al_truthy(&(xa_str_in(hn, "vec-append", "vec-push", "vec-take", "vec-drop")))) ||
        ((argc == 3) && (hn == "vec-sub")) ||
        ((argc == 1) && (hn == "vec-tail"))) {
        "!vecx"
    } else {
        None
    }
}

/// Recognizes fresh-allocating vector/SIMD builtins that only borrow all their input arguments read-only.
pub fn xa_uq_fresh_ro_p(hn: Val, argc: Val) -> Val {
    al_or(
        if (argc == 2) {
            xa_str_in(
                hn,
                "f64-vec-add",
                "f64-vec-mul",
                "f64-vec-scale",
                "f32-vec-add",
                "f32-vec-scale",
                "i32-vec-add",
                "vec-append",
                "vec-take",
                "vec-drop"
            )
        } else {
            None
        },
        || (((argc == 3) && (hn == "vec-sub")) || ((argc == 1) && (hn == "vec-tail")))
    )
}

/// Index of the packed vector an in-place SIMD builtin updates while only borrowing its other arguments (the f32
/// gather-dot builtins update their trailing out f64-vec, the f64 beam builtins and beam step their leading f64-vec,
/// the diversity selection its leading i32-vec and `u8-vec-blit-2d` its destination u8-vec), else -1.
pub fn xa_uq_ro_upd_idx(hn: Val, argc: Val) -> Val {
    if ((argc == 8) && (hn == "f32-vec-dot-batch")) {
        7
    } else if ((argc == 9) && (hn == "ext-bytes-f32-dot-batch")) {
        8
    } else if ((argc == 4) && (hn == "ext-bytes-f32-beam-search")) {
        3
    } else if ((argc == 9) && (hn == "u8-vec-png-unfilter-row")) {
        2
    } else if (((argc == 8) && (hn == "u8-vec-byte-op")) ||
        ((argc == 6) && al_truthy(&(xa_str_in(hn, "i32-vec-vp8l-xform", "u8-vec-vp8-lpf"))))) {
        1
    } else if (((argc == 8) &&
            al_truthy(&(xa_str_in(hn, "u8-vec-blit-2d", "u8-vec-macc-u8", "u8-vec-resample-h", "u8-vec-resample-v16")))) ||
        ((argc == 7) &&
            al_truthy(&(xa_str_in(
                hn,
                "u8-vec-deinterleave",
                "u8-vec-interleave",
                "secret-slot-aead-seal-into",
                "secret-slot-aead-open-into",
                "i32-vec-argon2-fill-block",
                "i64-vec-jpeg-fdct8x8"
            )))) ||
        ((argc == 6) && al_truthy(&(xa_str_in(hn, "u8-vec-lut256", "u8-vec-swizzle4")))) ||
        ((argc == 5) && al_truthy(&(xa_str_in(hn, "u8-vec-copy", "i32-vec-jpeg-idct8x8"))))) {
        0
    } else if ((argc == 7) && (hn == "f32-vec-dot-rows")) {
        6
    } else if ((argc == 6) && al_truthy(&(xa_str_in(hn, "u8-vec-hamming-rows", "u8-vec-adc-rows")))) {
        5
    } else if (((argc == 4) && (hn == "f64-beam-reset")) ||
        ((argc == 7) && (hn == "f64-beam-merge")) ||
        ((argc == 2) && (hn == "f64-beam-pop")) ||
        ((argc == 3) && (hn == "f64-beam-sort")) ||
        ((argc == 10) && (hn == "f32-vec-rng-select")) ||
        ((argc == 10) && (hn == "f32-beam-step")) ||
        ((argc == 10) && (hn == "f32-beam-search")) ||
        ((argc == 4) && al_truthy(&(xa_str_in(hn, "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))))) {
        0
    } else {
        -1
    }
}

/// Arguments of a call except the one at index tidx, in order.
pub fn xa_uq_drop_nth(args: Val, tidx: Val, i: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else if (i == tidx) {
        xa_uq_drop_nth(tail(args), tidx, (i + 1), acc)
    } else {
        xa_uq_drop_nth(tail(args), tidx, (i + 1), cons(head(args), acc))
    }
}

/// Borrow pairs `bs` without those naming variable `nm`, in order.
pub fn xa_uq_drop_borrow_nm(bs: Val, nm: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else if (tail(head(bs)) == nm) {
        xa_uq_drop_borrow_nm(tail(bs), nm, acc)
    } else {
        xa_uq_drop_borrow_nm(tail(bs), nm, cons(head(bs), acc))
    }
}

/// Borrows the sibling arguments `ro` of an xa-uq-ro-upd-idx updater must keep alive. `u8-vec-blit-2d` and
/// `u8-vec-copy` may also read their own bare-symbol destination as the source (an in-place move/scroll): the runtime
/// reads every source byte before the call's writes reach it, so that borrow is exempt from the consumed-in-sibling check.
pub fn xa_uq_ro_upd_borrows(hn: Val, ro: Val, targ: Val, env: Val) -> Val {
    let bs = xa_uq_collect_ro_borrows(ro, env, None);
    if (al_truthy(&(xa_str_in(
            hn,
            "u8-vec-blit-2d",
            "u8-vec-copy",
            "u8-vec-byte-op",
            "u8-vec-lut256",
            "u8-vec-swizzle4",
            "u8-vec-deinterleave",
            "u8-vec-interleave",
            "u8-vec-macc-u8",
            "u8-vec-png-unfilter-row",
            "i32-vec-vp8l-xform",
            "i64-vec-jpeg-fdct8x8",
            "secret-slot-aead-seal-into",
            "secret-slot-aead-open-into",
            "i32-vec-argon2-fill-block"
        ))) &&
        symbolp(targ) &&
        (!targ.is_none())) {
        xa_uq_drop_borrow_nm(bs, targ.to_string(), None)
    } else {
        bs
    }
}

/// Evaluates an xa-uq-ro-upd-idx updater: borrow the other arguments read-only, then consume the updated packed vector
/// (uniqueness flows to the result, as for `f64-vec-axpy`) and reject a borrowed `!T` consumed by that target.
pub fn xa_uq_eval_ro_upd(hn: Val, args: Val, tidx: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    let ro = xa_uq_drop_nth(args, tidx, 0, None);
    let targ = nth(tidx, args);
    let bs = xa_uq_ro_upd_borrows(hn, ro, targ, env);
    let k3 = (if bs.is_none() { kstk } else { cons(vec![sym("chk-borrows"), bs], kstk) });
    let k2 = cons(vec![sym("ro-upd-done"), env, xa_air_l_ro_upd_base(hn), hn], k3);
    xa_uq_eval_ro_args_loop(ro, env, dead, uid, cons(vec![sym("ro-upd-target"), targ, env], k2), state)
}

/// Maps an in-place container updater (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`) to the `!T`
/// base type it returns.
pub fn xa_uq_upd_result_base(hn: Val, vbase: Val) -> Val {
    if (hn == "i64-vec-set") {
        "i64-vec"
    } else if ((hn == "f64-vec-set") || (hn == "f64-vec-axpy") || (hn == "ffi-read-f64-vec-into!")) {
        "f64-vec"
    } else if (hn == "f32-vec-set") {
        "f32-vec"
    } else if (hn == "i32-vec-set") {
        "i32-vec"
    } else if al_truthy(&(xa_str_in(
        hn,
        "u8-vec-set",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "u8-vec-copy-str",
        "u8-vec-copy-str-2d",
        "u8-vec-fill"
    ))) {
        "u8-vec"
    } else if (hn == "vec-set") {
        "vec"
    } else if ((hn == "map-put") || (hn == "map-del") || (hn == "del")) {
        "map"
    } else {
        vbase
    }
}

/// Returns the argument index of the consumed container target for an in-place updater (`2` for
/// `f64-vec-axpy`, `0` for `*-set`/`put`/`del`, else `-1`).
pub fn xa_uq_upd_target_idx(hn: Val, argc: Val) -> Val {
    if (al_truthy(&(xa_strbuf_update_p(hn, argc))) || ((argc == 1) && (hn == "strbuf-clear!"))) {
        0
    } else if ((argc == 3) && (hn == "f64-vec-axpy")) {
        2
    } else if (((argc == 3) &&
            ((hn == "put") ||
                (hn == "vec-set") ||
                (hn == "i64-vec-set") ||
                (hn == "f64-vec-set") ||
                (hn == "f32-vec-set") ||
                (hn == "i32-vec-set") ||
                (hn == "u8-vec-set") ||
                (hn == "u8-vec-set-u16") ||
                (hn == "u8-vec-set-u32") ||
                (hn == "u8-vec-set-u56") ||
                (hn == "u8-vec-copy-str") ||
                (hn == "map-put") ||
                (hn == "ffi-read-f64-vec-into!"))) ||
        ((argc == 4) && (hn == "u8-vec-fill")) ||
        ((argc == 5) && (hn == "u8-vec-copy-str-2d")) ||
        ((argc == 2) && ((hn == "map-del") || (hn == "del")))) {
        0
    } else {
        -1
    }
}

/// Looks up a variable in the uniqueness env, rejecting use-after-consume and closure capture, returning
/// `'shared` on borrow or `'uvar` on move.
pub fn xa_uq_sym_readable_ent(nm: Val, borrow_p: Val, env: Val, dead: Val) -> Val {
    let hit = xa_avl_get(nm, xa_uq_env_vars(env));
    if hit.is_none() {
        sym("shared")
    } else {
        let ent = tail(hit);
        let ubase = nth(0, ent);
        if (ubase.is_none() || al_truthy(&(xa_bor_slot_p(ubase)))) {
            if ubase.is_none() {
                sym("shared")
            } else {
                xa_bor_read(nm, ubase, nth(3, ent), borrow_p, env)
            }
        } else {
            let vbld = nth(1, ent);
            let vbad = nth(2, ent);
            let vuid = nth(3, ent);
            if al_truthy(&(xa_uq_dead_has_p(vuid, dead))) {
                panic!("{}", concat(if al_truthy(&(borrow_p)) {
    "Uniqueness error: use after consume of "
} else {
    "Uniqueness error: aliased/double use of unique variable "
}, nm));
            } else if (vuid < xa_uq_env_lamfloor(env)) {
                panic!("{}", concat("Uniqueness error: cannot capture unique variable in closure: ", nm));
            } else if al_truthy(&(borrow_p)) {
                sym("shared")
            } else {
                vec![sym("uvar"), ubase, vuid, nm, vbld, vbad]
            }
        }
    }
}

/// Tests whether a function's parameter-uniqueness list contains at least one `!T` parameter (a base string; a
/// `(bor . base)` borrow slot never counts, so a borrowing function stays first-class and host-callable).
pub fn xa_uq_any_nonnull_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if stringp(head(xs)) {
        true
    } else {
        xa_uq_any_nonnull_p(tail(xs))
    }
}

/// Looks up a function's uniqueness signature in `utbl` (trying exact name then lowercased name).
pub fn xa_uq_utbl_get(fname: Val, utbl: Val) -> Val {
    let h = xa_sb_get(fname, utbl);
    if h.is_none() {
        xa_sb_get(string_downcase(fname), utbl)
    } else {
        h
    }
}

/// Checks whether a named function requires any `!unique` parameter in `utbl`.
pub fn xa_uq_has_uniq_param_p(fname: Val, state: Val) -> Val {
    let uhit = xa_uq_utbl_get(fname, nth(1, state));
    if (!uhit.is_none()) {
        (if (!tail(uhit).is_none()) { xa_uq_any_nonnull_p(head(tail(uhit))) } else { None })
    } else {
        None
    }
}

/// Rejects first-class value references to functions with `!unique` parameters (which cannot be checked
/// across `funcall`/`apply`).
pub fn xa_uq_chk_fn_val(sym_2: Val, env: Val, state: Val) -> Val {
    let nm = sym_2.to_string();
    if ((xa_sb_has_p(nm, xa_uq_env_vars(env))).is_none() &&
        al_truthy(&(xa_uq_has_uniq_param_p(nm, state)))) {
        panic!("{}", concat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", nm));
    } else {
        true
    }
}

/// Rejects `(function 'fn)` references to functions with `!unique` parameters.
pub fn xa_uq_chk_quote_fn(arg: Val, env: Val, state: Val) -> Val {
    if (pairp(arg) &&
        symbolp(head(arg)) &&
        (head(arg).to_string() == "quote") &&
        pairp(tail(arg)) &&
        symbolp(nth(1, arg))) {
        let qnm = (nth(1, arg)).to_string();
        if al_truthy(&(xa_uq_has_uniq_param_p(qnm, state))) {
            panic!("{}", concat("Uniqueness error: function with !unique parameter cannot escape as a first-class value or be called via funcall/apply: ", qnm));
        } else {
            true
        }
    } else {
        true
    }
}

/// Evaluates a sequence of forms in the uniqueness checker, forwarding only the final form's ownership result.
pub fn xa_uq_eval_seq(forms: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if forms.is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else if tail(forms).is_none() {
        xa_uq_eval(head(forms), None, env, dead, uid, kstk, state)
    } else {
        xa_uq_eval(head(forms), None, env, dead, uid, cons(vec![sym("seq"), tail(forms), env], kstk), state)
    }
}

/// Core explicit-stack affine/linear uniqueness checker evaluating literals, variable borrows/moves, and
/// special/call forms.
pub fn xa_uq_eval(expr: Val, borrow_p: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if (expr.is_none() || numberp(expr) || stringp(expr) || al_eq(expr, true)) {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else if symbolp(expr) {
        let _fchk = xa_uq_chk_fn_val(expr, env, state);
        xa_uq_cont(xa_uq_sym_readable_ent(expr.to_string(), borrow_p, env, dead), dead, uid, kstk, state)
    } else if pairp(expr).is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_uq_eval_fn_args(expr, 0, None, None, env, dead, uid, kstk, state)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_uq_cont(sym("shared"), dead, uid, kstk, state)
            } else {
                xa_uq_eval_form(hn, args, borrow_p, env, dead, uid, kstk, state)
            }
        }
    }
}

/// Recognizes compiler-generated `(__xa_par_ref gsym idx)` extraction forms inside `par-let` to restore `!T`
/// fresh ownership.
pub fn xa_uq_par_ref_form_p(rhs: Val) -> Val {
    (
        pairp(rhs) &&
        (
            symbolp(head(rhs)) &&
            (
                (head(rhs).to_string() == "__xa_par_ref") &&
                (
                    pairp(tail(rhs)) &&
                    (
                        symbolp(head(tail(rhs))) &&
                        (pairp(tail(tail(rhs))) && (numberp(head(tail(tail(rhs)))) && tail(tail(tail(rhs))).is_none()))
                    )
                )
            )
        )
    )
}

/// Special-form dispatcher for the uniqueness checker handling `__xa_uniq`, `with-arena`, `let*`, `mv-let`,
/// `lambda`, loops, branches, and calls.
pub fn xa_uq_eval_form(hn: Val, args: Val, borrow_p: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if (hn == "__xa_uniq") {
        let ubase = (if pairp(args) { head(args) } else { None });
        let rhs = (if pairp(tail(args)) { nth(1, args) } else { None });
        if al_truthy(&(xa_cc_copy_tag_p(xa_nth_safe(2, args)))) {
            xa_uq_eval(rhs, None, env, dead, uid, cons(vec![sym("ret-fresh"), ubase], kstk), state)
        } else if (ubase.is_none() && al_eq(xa_nth_safe(2, args), sym("cc-borrow"))) {
            xa_uq_eval(rhs, true, env, dead, uid, cons(vec![sym("ret-shared")], kstk), state)
        } else if ubase.is_none() {
            if pairp(tail(args)) {
                xa_uq_eval(rhs, borrow_p, env, dead, uid, kstk, state)
            } else {
                xa_uq_cont(sym("shared"), dead, uid, kstk, state)
            }
        } else if (pairp(tail(args)) && al_truthy(&(xa_uq_par_ref_form_p(rhs)))) {
            xa_uq_eval_ro_args(tail(rhs), env, dead, uid, cons(vec![sym("ret-fresh"), ubase], kstk), state)
        } else {
            xa_uq_eval(rhs, None, env, dead, uid, cons(vec![sym("uniq-cast"), ubase, env], kstk), state)
        }
    } else if (hn == "progn") {
        xa_uq_eval_seq(args, env, dead, uid, kstk, state)
    } else if (hn == "with-arena") {
        let aenv = vec![
            xa_uq_env_vars(env),
            xa_uq_env_ldepth(env),
            (xa_uq_env_adepth(env) + 1),
            xa_uq_env_lamfloor(env)
        ];
        xa_uq_eval_seq(args, aenv, dead, uid, kstk, state)
    } else if (hn == "let") {
        if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        } else {
            xa_uq_eval_let(head(args), tail(args), env, dead, uid, kstk, state)
        }
    } else if (hn == "let*") {
        if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        } else {
            xa_uq_eval_letstar(head(args), tail(args), env, dead, uid, kstk, state)
        }
    } else if (hn == "mv-let") {
        if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        } else {
            xa_uq_eval(nth(1, args), None, env, dead, uid, cons(vec![sym("mvlet"), head(args), tail(tail(args)), env], kstk), state)
        }
    } else if (hn == "lambda") {
        if pairp(args).is_none() {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        } else {
            let lh = xa_parse_lambda_hdr(args);
            let ps = nth(0, lh);
            let _lchk = if al_truthy(&(tail(xa_parse_param_uniques(ps, None, None)))) {
                panic!("{}", "Uniqueness error: lambda cannot have !unique parameters")
            } else {
                true
            };
            let pnames = nth(1, lh);
            let pr = xa_uq_bind_shared_list(pnames, xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid);
            let lenv = vec![head(pr), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid];
            xa_uq_eval_seq(nth(4, lh), lenv, dead, tail(pr), cons(vec![sym("lambda-done")], kstk), state)
        }
    } else if (hn == "__xa_while") {
        let wenv = vec![
            xa_uq_env_vars(env),
            (xa_uq_env_ldepth(env) + 1),
            xa_uq_env_adepth(env),
            xa_uq_env_lamfloor(env)
        ];
        if pairp(args).is_none() {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        } else {
            let tst = head(args);
            xa_uq_eval(tst, symbolp(tst), wenv, dead, uid, cons(vec![sym("while-body"), tail(args), wenv], kstk), state)
        }
    } else if (hn == "if") {
        xa_uq_eval_if(args, env, dead, uid, kstk, state)
    } else if (hn == "cond") {
        xa_uq_eval_cond(args, env, dead, tail(dead), None, sym("err"), uid, kstk, state)
    } else if (hn == "case") {
        xa_uq_eval_case(args, env, dead, uid, kstk, state)
    } else if (hn == "and") {
        xa_uq_eval_andor(true, args, borrow_p, env, dead, uid, kstk, state)
    } else if (hn == "or") {
        xa_uq_eval_andor(None, args, None, env, dead, uid, kstk, state)
    } else if (hn == "__xa_setq") {
        xa_uq_eval_setq(args, env, dead, uid, kstk, state)
    } else if (hn == "function") {
        let _fnchk = if pairp(args) {
            if symbolp(head(args)) {
                xa_uq_chk_fn_val(head(args), env, state)
            } else {
                xa_uq_chk_quote_fn(head(args), env, state)
            }
        } else {
            true
        };
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else if ((hn == "catch-return") || (hn == "return-val") || (hn == "values")) {
        if (hn == "return-val") {
            xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons(vec![sym("ret-err")], kstk), state)
        } else {
            xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons(vec![sym("drop-shared"), env], kstk), state)
        }
    } else {
        xa_uq_eval_call(hn, args, borrow_p, env, dead, uid, kstk, state)
    }
}

/// Initiates parallel `let` uniqueness checking by evaluating initializers sequentially under outer `env`
/// before binding all vars.
pub fn xa_uq_eval_let(bnds: Val, body: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if bnds.is_none() {
        xa_uq_eval_seq(body, env, dead, uid, kstk, state)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none()) {
            xa_uq_eval_let(tail(bnds), body, env, dead, uid, kstk, state)
        } else {
            xa_uq_eval(nth(1, b0), None, env, dead, uid, cons(vec![sym("let-bnd"), b0, None, tail(bnds), body, env], kstk), state)
        }
    }
}

/// Initiates sequential `let*` uniqueness checking binding each initializer's ownership before evaluating the next.
pub fn xa_uq_eval_letstar(bnds: Val, body: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if bnds.is_none() {
        xa_uq_eval_seq(body, env, dead, uid, kstk, state)
    } else {
        let b0 = head(bnds);
        if (pairp(b0).is_none() || pairp(tail(b0)).is_none()) {
            xa_uq_eval_letstar(tail(bnds), body, env, dead, uid, kstk, state)
        } else {
            xa_uq_eval(nth(1, b0), None, env, dead, uid, cons(vec![sym("letstar-bnd"), b0, tail(bnds), body, env], kstk), state)
        }
    }
}

/// Uniqueness checker step for `if`: borrows bare-symbol conditions and branches on the pre-branch `dead` state.
pub fn xa_uq_eval_if(args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    let argc = xa_list_len(args);
    if ((argc < 2) || (argc > 3)) {
        xa_uq_eval_fn_args(args, 0, None, None, env, dead, uid, cons(vec![sym("drop-shared"), env], kstk), state)
    } else {
        let tst = head(args);
        let els = (if (argc == 3) { nth(2, args) } else { None });
        xa_uq_eval(tst, symbolp(tst), env, dead, uid, cons(vec![sym("if-thn"), nth(1, args), els, (argc == 3), env], kstk), state)
    }
}

/// Uniqueness checker driver for `cond` threading test-consumed `dead` states and joining consumed uids across arms.
pub fn xa_uq_eval_cond(cls: Val, env: Val, tdead: Val, rootuids: Val, accdead: Val, accval: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if cls.is_none() {
        let fdead = (if accdead.is_none() { tdead } else { xa_uq_dead_join(tail(tdead), rootuids, accdead) });
        xa_uq_cont((if accdead.is_none() { sym("shared") } else { xa_uq_join_vals(accval, sym("shared")) }), fdead, uid, kstk, state)
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_uq_eval_cond(tail(cls), env, tdead, rootuids, accdead, accval, uid, kstk, state)
        } else {
            let tst = head(cl);
            let hasb = pairp(tail(cl));
            let isdef = if al_truthy(&(hasb)) {
                if tail(cls).is_none() {
                    xa_typ_cond_catch_all_p(tst, xa_uq_env_vars(env), nth(0, state))
                } else {
                    None
                }
            } else {
                None
            };
            xa_uq_eval(tst, (if al_truthy(&(hasb)) { symbolp(tst) } else { None }), env, tdead, uid, cons(vec![sym("cond-tst"), cl, tail(cls), isdef, env, rootuids, accdead, accval], kstk), state)
        }
    }
}

/// Uniqueness checker entry for `case`: borrows bare-symbol keys before branching across arms via `xa-uq-eval-case-cls`.
pub fn xa_uq_eval_case(args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if pairp(args).is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else {
        let keye = head(args);
        xa_uq_eval(keye, symbolp(keye), env, dead, uid, cons(vec![sym("case-key"), tail(args), env], kstk), state)
    }
}

/// Evaluates every `case` clause against the pre-branch `dead` state and joins their consumed sets and ownership values.
pub fn xa_uq_eval_case_cls(cls: Val, hasdef: Val, predead: Val, accdead: Val, accval: Val, env: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if cls.is_none() {
        let fdead = (if accdead.is_none() { predead } else { (if al_truthy(&(hasdef)) { accdead } else { xa_uq_dead_join(tail(predead), tail(predead), accdead) }) });
        let fval = (if accdead.is_none() { sym("shared") } else { (if al_truthy(&(hasdef)) { accval } else { xa_uq_join_vals(accval, sym("shared")) }) });
        xa_uq_cont(fval, fdead, uid, kstk, state)
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            xa_uq_eval_case_cls(tail(cls), hasdef, predead, accdead, accval, env, uid, kstk, state)
        } else {
            let nd = (if al_truthy(&(hasdef)) { hasdef } else { xa_case_is_def_head_p(head(cl)) });
            xa_uq_eval_seq(tail(cl), env, predead, uid, cons(vec![sym("case-cl"), tail(cls), nd, predead, accdead, accval, env], kstk), state)
        }
    }
}

/// Uniqueness checker step for short-circuiting `and`/`or` (borrowing prefix symbol tests in `and` and
/// joining consumed sets).
pub fn xa_uq_eval_andor(isand: Val, args: Val, borrow_p: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if args.is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else if tail(args).is_none() {
        xa_uq_eval(head(args), (if al_truthy(&(isand)) { borrow_p } else { None }), env, dead, uid, kstk, state)
    } else {
        let e0 = head(args);
        xa_uq_eval(e0, (if al_truthy(&(isand)) { symbolp(e0) } else { None }), env, dead, uid, cons(
            vec![sym("andor"), isand, tail(args), (if al_truthy(&(isand)) { borrow_p } else { None }), env],
            kstk
        ), state)
    }
}

/// Enforces `with-arena` outer-mutation bans and rejects assigning to `!unique` variables in `__xa_setq`.
pub fn xa_uq_eval_setq(args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if pairp(args).is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else {
        let v = head(args);
        if symbolp(v) {
            let vn = v.to_string();
            let hit = xa_avl_get(vn, xa_uq_env_vars(env));
            let _pchk = xa_borp_chk_setq(vn, hit, kstk);
            if ((xa_uq_env_adepth(env) > 0) && (hit.is_none() || (nth(2, tail(hit)) < xa_uq_env_adepth(env)))) {
                panic!("{}", "with-arena forbids mutating outer/global state");
            } else if ((!hit.is_none()) && al_truthy(&(xa_bor_slot_p(nth(0, tail(hit)))))) {
                xa_bor_err_slot(vn, nth(0, tail(hit)), "be assigned")
            } else if ((!hit.is_none()) && (!((nth(0, tail(hit))).is_none()))) {
                panic!("{}", concat("Uniqueness error: cannot assign to unique variable ", vn));
            } else if pairp(tail(args)) {
                xa_uq_eval(nth(1, args), None, env, dead, uid, cons(vec![sym("drop-shared"), env, sym("setq")], kstk), state)
            } else {
                xa_uq_cont(sym("shared"), dead, uid, kstk, state)
            }
        } else if pairp(tail(args)) {
            xa_uq_eval(nth(1, args), None, env, dead, uid, cons(vec![sym("drop-shared"), env, sym("setq")], kstk), state)
        } else {
            xa_uq_cont(sym("shared"), dead, uid, kstk, state)
        }
    }
}

/// Evaluates call arguments left-to-right in the uniqueness checker, validating each `!T` parameter slot via `call-arg`;
/// a bare symbol lent to a `&` borrow slot is read in borrow mode, so a lent `!T` variable stays owned.
pub fn xa_uq_eval_fn_args(args: Val, idx: Val, pu: Val, fname: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if args.is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else {
        let pt = (if pu.is_none() { None } else { head(pu) });
        let rpu = (if pu.is_none() { None } else { tail(pu) });
        let a0 = if al_truthy(&(xa_bor_slot_p(pt))) {
            head(xa_nt_unproj_args(vec![head(args)], xa_nth_safe(4, state), xa_uq_env_vars(env), None))
        } else {
            head(args)
        };
        xa_uq_eval(a0, (if al_truthy(&(xa_bor_slot_p(pt))) { symbolp(a0) } else { None }), env, dead, uid, cons(vec![sym("call-arg"), pt, tail(args), (idx + 1), rpu, fname, env], kstk), state)
    }
}

/// Collects `(vuid . var-name)` pairs for every bare-symbol `!T` argument borrowed by a call so sibling args cannot consume them.
pub fn xa_uq_collect_ro_borrows(args: Val, env: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let a0 = head(args);
        if symbolp(a0) {
            let nm = a0.to_string();
            let hit = xa_avl_get(nm, xa_uq_env_vars(env));
            if ((!hit.is_none()) && (!((nth(0, tail(hit))).is_none()))) {
                xa_uq_collect_ro_borrows(tail(args), env, cons(cons(nth(3, tail(hit)), nm), acc))
            } else {
                xa_uq_collect_ro_borrows(tail(args), env, acc)
            }
        } else {
            xa_uq_collect_ro_borrows(tail(args), env, acc)
        }
    }
}

/// Verifies that no `!T` variable borrowed by an earlier argument of a call was consumed by a later sibling argument.
pub fn xa_uq_check_borrows(borrows: Val, dead: Val) -> Val {
    if borrows.is_none() {
        true
    } else {
        let b = head(borrows);
        if al_truthy(&(xa_uq_dead_has_p(head(b), dead))) {
            panic!("{}", concat("Uniqueness error: cannot consume borrowed unique variable ", concat(tail(b), " in sibling argument")));
        } else {
            xa_uq_check_borrows(tail(borrows), dead)
        }
    }
}

/// Evaluates read-only builtin arguments, borrowing bare-symbol `!T` variables while rejecting consumption in sibling args.
pub fn xa_uq_eval_ro_args_loop(args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if args.is_none() {
        xa_uq_cont(sym("shared"), dead, uid, kstk, state)
    } else {
        let a0 = head(args);
        xa_uq_eval(a0, symbolp(a0), env, dead, uid, cons(vec![sym("ro-arg"), tail(args), env], kstk), state)
    }
}

/// Entry point for read-only builtin argument evaluation that guards all borrowed `!T` symbols against sibling consumption.
pub fn xa_uq_eval_ro_args(args0: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    let args = xa_nt_unproj_args(args0, xa_nth_safe(4, state), xa_uq_env_vars(env), None);
    let bs = xa_uq_collect_ro_borrows(args, env, None);
    xa_uq_eval_ro_args_loop(args, env, dead, uid, (if bs.is_none() { kstk } else { cons(vec![sym("chk-borrows"), bs], kstk) }), state)
}

/// Evaluates `(vec-push v x)`: borrows only the receiver `v` read-only (a newtype field projection `(buf-val b)`
/// borrows its owner `b`), treats the pushed element `x` as a storing position (rejecting `&T` borrows and consuming
/// `!T` owners), guards `v` against sibling consumption, and returns fresh.
pub fn xa_uq_eval_vec_push(bhn: Val, args: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    let ro_arg = xa_nt_unproj_args(vec![nth(0, args)], xa_nth_safe(4, state), xa_uq_env_vars(env), None);
    let bs = xa_uq_collect_ro_borrows(ro_arg, env, None);
    let rbase = xa_uq_vecx_res_base(args, env);
    let k1 = cons(vec![sym("ret-fresh"), rbase], kstk);
    let k2 = (if bs.is_none() { k1 } else { cons(vec![sym("chk-borrows"), bs], k1) });
    xa_uq_eval_ro_args_loop(ro_arg, env, dead, uid, cons(vec![sym("call-arg"), None, vec![nth(1, args)], 1, None, bhn, env], k2), state)
}

/// Call dispatcher for the uniqueness checker handling parallel ops, user fns with `!T` params/returns,
/// read-only borrows, updaters, and fresh constructors.
pub fn xa_uq_eval_call(hn: Val, args: Val, borrow_p: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if (al_truthy(&(xa_nt_cast_head_p(hn))) && pairp(tail(args))) {
        xa_uq_eval(nth(1, args), borrow_p, env, dead, uid, kstk, state)
    } else if (hn == "__xa_par_vec") {
        xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons(vec![sym("ret-fresh"), "vec"], kstk), state)
    } else if (hn == "__xa_par_ref") {
        if (xa_list_len(args) == 2) {
            xa_uq_eval_ro_args(args, env, dead, uid, kstk, state)
        } else {
            xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons(vec![sym("ret-shared")], kstk), state)
        }
    } else if ((hn == "__xa_par_run") && al_truthy(&(xa_borp_shape_p(args)))) {
        xa_borp_eval(args, env, dead, uid, kstk, state)
    } else if ((hn == "__xa_par_run") || (hn == "__xa_future")) {
        xa_uq_eval_fn_args(args, 0, None, hn, env, dead, uid, cons(vec![sym("ret-shared")], kstk), state)
    } else {
        let is_bi = xa_bi_alias_p(hn);
        let bhn = (if al_truthy(&(is_bi)) { xa_bi_name(hn) } else { hn });
        let vars = xa_uq_env_vars(env);
        let funs = nth(0, state);
        if (is_bi.is_none() && (!((xa_sb_has_p(hn, vars)).is_none()))) {
            let _chk = xa_uq_sym_readable_ent(hn, None, env, dead);
            xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons(vec![sym("ret-shared")], kstk), state)
        } else {
            let stypes = xa_nth_safe(4, state);
            if (((bhn == "map-get-or") || (bhn == "get-or") || (bhn == "vec-get-or")) &&
                (xa_list_len(args) == 3) &&
                (al_truthy(&(is_bi)) ||
                    stypes.is_none() ||
                    (xa_sb_get_val(concat(" ?user_std:", bhn), stypes)).is_none())) {
                let ro_pair = cons(head(xa_nt_unproj_args(vec![nth(0, args)], stypes, vars, None)), vec![nth(1, args)]);
                let bs = xa_uq_collect_ro_borrows(ro_pair, env, None);
                let k1 = cons(vec![sym("ret-shared")], kstk);
                let k2 = (if bs.is_none() { k1 } else { cons(vec![sym("chk-borrows"), bs], k1) });
                xa_uq_eval_ro_args_loop(ro_pair, env, dead, uid, cons(vec![sym("call-arg"), None, vec![nth(2, args)], 2, None, bhn, env], k2), state)
            } else {
                let frec = if al_truthy(&(is_bi)) {
                    None
                } else {
                    {
                        let fh0 = xa_sb_get_val(hn, funs);
                        if fh0.is_none() {
                            xa_sb_get_val(string_downcase(hn), funs)
                        } else {
                            fh0
                        }
                    }
                };
                if (!frec.is_none()) {
                    let utbl = nth(1, state);
                    let uhit = xa_uq_utbl_get(hn, utbl);
                    let pu = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { head(tail(uhit)) });
                    let ru = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { tail(tail(uhit)) });
                    let bs = xa_bor_collect_lent(xa_nt_unproj_args(args, xa_nth_safe(4, state), vars, None), pu, env, None);
                    let k1 = cons(vec![sym("ret-fn"), ru], kstk);
                    xa_uq_eval_fn_args(args, 0, pu, hn, env, dead, uid, (if bs.is_none() { k1 } else { cons(vec![sym("chk-borrows"), bs], k1) }), state)
                } else {
                    let argc = xa_list_len(args);
                    if ((bhn == "error") || (bhn == "__xa_contract_fail")) {
                        xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons(vec![sym("ret-err")], kstk), state)
                    } else if ((argc == 2) && (bhn == "vec-make")) {
                        xa_uq_eval_fn_args(vec![head(args)], 0, None, bhn, env, dead, uid, cons(vec![sym("vmk-init"), nth(1, args), env], kstk), state)
                    } else if ((argc == 2) && (bhn == "vec-push")) {
                        xa_uq_eval_vec_push(bhn, args, env, dead, uid, kstk, state)
                    } else if al_truthy(&(xa_uq_apply_vec_p(bhn, args, env, state))) {
                        xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons(vec![sym("ret-fresh"), "vec"], kstk), state)
                    } else if (((argc == 1) && al_truthy(&(xa_uq_ro_1arg_p(bhn)))) ||
                        ((argc == 2) && al_truthy(&(xa_uq_ro_2arg_p(bhn)))) ||
                        ((argc == 3) &&
                            al_truthy(&(xa_str_in(bhn, "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")))) ||
                        ((argc == 4) &&
                            al_truthy(&(xa_str_in(
                                bhn,
                                "crc32c-u8-vec",
                                "crc32-ieee-u8-vec",
                                "adler32-update",
                                "ext-bytes-f32-dot-at",
                                "ext-bytes-f32-l2-at"
                            )))) ||
                        ((argc == 5) &&
                            al_truthy(&(xa_str_in(bhn, "fd-pwrite-u8", "fd-pwrite-u8-slice", "f32-vec-dot-at", "u8-vec-eq-range"))))) {
                        xa_uq_eval_ro_args(args, env, dead, uid, kstk, state)
                    } else if (xa_uq_ro_upd_idx(bhn, argc) >= 0) {
                        xa_uq_eval_ro_upd(bhn, args, xa_uq_ro_upd_idx(bhn, argc), env, dead, uid, kstk, state)
                    } else {
                        let tidx = xa_uq_upd_target_idx(bhn, argc);
                        if (tidx >= 0) {
                            xa_uq_eval_upd(bhn, args, argc, tidx, env, dead, uid, kstk, state)
                        } else {
                            let fprod = xa_uq_fresh_prod_type(bhn, argc);
                            if (!fprod.is_none()) {
                                let rbase = (if (fprod == "!vecx") { xa_uq_vecx_res_base(args, env) } else { fprod });
                                if al_truthy(&(xa_uq_fresh_ro_p(bhn, argc))) {
                                    xa_uq_eval_ro_args(args, env, dead, uid, cons(vec![sym("ret-fresh"), rbase], kstk), state)
                                } else {
                                    xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons(vec![sym("ret-fresh"), rbase], kstk), state)
                                }
                            } else {
                                let _qchk = if (((bhn == "funcall") || (bhn == "apply")) && pairp(args)) {
                                    xa_uq_chk_quote_fn(head(args), env, state)
                                } else {
                                    true
                                };
                                xa_uq_eval_fn_args(args, 0, None, bhn, env, dead, uid, cons(vec![sym("ret-shared")], kstk), state)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// `(apply vec ...)` whose callee is the builtin `vec` (the `__xa_b_vec` alias, or a bare `vec` no local, user
/// function or global shadows): rt_b_apply always returns a freshly allocated vector, an empty one included, and the
/// spread list's elements are shared values (a list never holds a live `!T` handle), so the result is a fresh `!vec`.
pub fn xa_uq_apply_vec_p(bhn: Val, args: Val, env: Val, state: Val) -> Val {
    if (bhn == "apply") {
        if pairp(args) {
            if pairp(tail(args)) {
                if symbolp(head(args)) {
                    {
                        let fnm = head(args).to_string();
                        (
                            (fnm == "__xa_b_vec") ||
                            (
                                (fnm == "vec") &&
                                (
                                    (xa_sb_has_p(fnm, xa_uq_env_vars(env))).is_none() &&
                                    ((xa_sb_get_val(fnm, nth(0, state))).is_none() && (xa_sb_has_p(fnm, nth(2, state))).is_none())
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

/// True when `e` is a direct call of a builtin fresh constructor (`vec`, `vec-make`, `(apply vec ...)`, `make-map`,
/// `*-vec-make` ...) no local or user function shadows: a plain-typed fresh value nobody else names, which a
/// vec-make fill may share across its slots (each slot then holds a shared, never `!T`, reference).
pub fn xa_uq_plain_fresh_call_p(e: Val, env: Val, state: Val) -> Val {
    if pairp(e) {
        if symbolp(head(e)) {
            if (!head(e).is_none()) {
                {
                    let hn = head(e).to_string();
                    let bhn = xa_bi_name(hn);
                    let args = tail(e);
                    let argc = xa_list_len(args);
                    if al_truthy(&(al_or(
                            xa_bi_alias_p(hn),
                            || (
                                (xa_sb_has_p(hn, xa_uq_env_vars(env))).is_none() &&
                                (xa_sb_get_val(hn, nth(0, state))).is_none()
                            )
                        ))) {
                        if (!((xa_uq_fresh_prod_type(bhn, argc)).is_none())) {
                            true
                        } else {
                            if ((argc == 2) && (bhn == "vec-make")) {
                                true
                            } else {
                                xa_uq_apply_vec_p(bhn, args, env, state)
                            }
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
}

/// `vec-make` continuations: after the count, evaluate the fill (`vmk-init`), then reject a fill of `!T` type (a
/// unique variable, an update of one or a `-> !T` call), since every one of the n slots would alias that unique
/// handle, and return a fresh `!vec` (`vmk-chk`). A direct builtin fresh-constructor fill stays allowed.
pub fn xa_uq_cont_vmk(kind: Val, fr: Val, val: Val, dead: Val, uid: Val, rem: Val, state: Val) -> Val {
    if al_eq(kind, sym("vmk-init")) {
        let c = xa_uq_consume_any(val, nth(2, fr), dead, nth(3, state));
        let plain = xa_uq_plain_fresh_call_p(nth(1, fr), nth(2, fr), state);
        xa_uq_eval(nth(1, fr), None, nth(2, fr), tail(c), uid, cons(vec![sym("vmk-chk"), nth(2, fr), plain], rem), state)
    } else if al_truthy(&(xa_bor_val_p(val))) {
        xa_bor_err(val, "be stored in vec-make")
    } else if (pairp(val) &&
        (al_eq(head(val), sym("uvar")) || (al_eq(head(val), sym("ufresh")) && (nth(2, fr)).is_none()))) {
        panic!("{}", concat("Uniqueness error: vec-make cannot replicate unique value !", concat((nth(1, val)).to_string(), " into every slot")));
    } else {
        let c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state));
        xa_uq_cont(vec![sym("ufresh"), "vec"], tail(c), uid, rem, state)
    }
}

/// Evaluates in-place container updaters (`*-vec-set`, `f64-vec-axpy`, `map-put`, `map-del`, `put`),
/// consuming the target and propagating `'ufresh`.
pub fn xa_uq_eval_upd(hn: Val, args: Val, argc: Val, tidx: Val, env: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    let targ = nth(tidx, args);
    if symbolp(targ) {
        let _fchk = xa_uq_chk_fn_val(targ, env, state);
        let _alive = xa_uq_sym_readable_ent(targ.to_string(), None, env, dead);
        let _bchk = if al_truthy(&(xa_bor_val_p(_alive))) {
            xa_bor_err(_alive, concat("be updated by ", hn))
        } else {
            true
        };
        if (hn == "f64-vec-axpy") {
            xa_uq_eval(nth(0, args), None, env, dead, uid, cons(vec![sym("upd-sym-axpy"), targ, nth(1, args), env], kstk), state)
        } else {
            xa_uq_eval_fn_args(tail(args), 0, None, hn, env, dead, uid, cons(vec![sym("upd-sym-finish"), hn, targ, env], kstk), state)
        }
    } else if (hn == "f64-vec-axpy") {
        xa_uq_eval(nth(0, args), None, env, dead, uid, cons(vec![sym("upd-cmpd-axpy"), nth(1, args), nth(2, args), env], kstk), state)
    } else {
        xa_uq_eval(head(args), None, env, dead, uid, cons(vec![sym("upd-cmpd-target"), hn, tail(args), env], kstk), state)
    }
}

/// Primary continuation handler for `xa-uq-eval` managing sequences, `__xa_uniq` casts, `let`/`let*`,
/// `mv-let`, `lambda`, and loops.
pub fn xa_uq_cont(val: Val, dead: Val, uid: Val, kstk: Val, state: Val) -> Val {
    if kstk.is_none() {
        vec![val, dead, uid]
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if al_eq(kind, sym("seq")) {
            let c = xa_uq_consume_any(val, nth(2, fr), dead, nth(3, state));
            xa_uq_eval_seq(nth(1, fr), nth(2, fr), tail(c), uid, rem, state)
        } else if al_eq(kind, sym("uniq-cast")) {
            let ubase = nth(1, fr);
            let msg = concat("Uniqueness error: non-unique value bound to !", ubase);
            let _bchk = if al_truthy(&(xa_bor_val_p(val))) {
                xa_bor_err(val, concat("be bound to the unique binder ", xa_bor_cast_binder(rem)))
            } else {
                true
            };
            let c = xa_uq_consume_to_uniq(val, ubase, msg, nth(2, fr), dead);
            xa_uq_cont(head(c), tail(c), uid, rem, state)
        } else if al_eq(kind, sym("let-bnd")) {
            let b0 = nth(1, fr);
            let done = nth(2, fr);
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let env = nth(5, fr);
            let c = xa_uq_consume_any(val, env, dead, nth(3, state));
            let vn = xa_mac_bnd_var(b0).to_string();
            let rhs = nth(1, b0);
            let isuniq = (pairp(rhs) && (symbolp(head(rhs)) && (head(rhs).to_string() == "__xa_uniq")));
            let ubase = (if al_truthy(&(isuniq)) { head(tail(rhs)) } else { None });
            let ndone = cons(vec![vn, (if al_truthy(&(xa_bor_val_p(val))) { xa_bor_alias_slot(val) } else { ubase })], done);
            if btodo.is_none() {
                let pr = xa_uq_bind_let_list(reverse(ndone), xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid);
                xa_uq_eval_seq(body, xa_uq_env_set_vars(env, head(pr)), tail(c), tail(pr), rem, state)
            } else {
                let bn = head(btodo);
                xa_uq_eval(nth(1, bn), None, env, tail(c), uid, cons(vec![sym("let-bnd"), bn, ndone, tail(btodo), body, env], rem), state)
            }
        } else if al_eq(kind, sym("letstar-bnd")) {
            let b0 = nth(1, fr);
            let btodo = nth(2, fr);
            let body = nth(3, fr);
            let env = nth(4, fr);
            let c = xa_uq_consume_any(val, env, dead, nth(3, state));
            let vn = xa_mac_bnd_var(b0).to_string();
            let rhs = nth(1, b0);
            let ubase = if (pairp(rhs) && symbolp(head(rhs)) && (head(rhs).to_string() == "__xa_uniq")) {
                head(tail(rhs))
            } else {
                None
            };
            let ent = vec![
                (if al_truthy(&(xa_bor_val_p(val))) { xa_bor_alias_slot(val) } else { ubase }),
                xa_uq_env_ldepth(env),
                xa_uq_env_adepth(env),
                uid
            ];
            let nenv = xa_uq_env_set_vars(env, xa_avl_put(vn, ent, xa_uq_env_vars(env)));
            xa_uq_eval_letstar(btodo, body, nenv, tail(c), (uid + 1), rem, state)
        } else if al_eq(kind, sym("mvlet")) {
            let env = nth(3, fr);
            let c = xa_uq_consume_any(val, env, dead, nth(3, state));
            let pnames = xa_pure_param_names(nth(1, fr), None);
            let pr = if al_truthy(&(xa_bor_val_p(val))) {
                xa_bor_bind_alias_list(
                    pnames,
                    xa_uq_env_vars(env),
                    xa_uq_env_ldepth(env),
                    xa_uq_env_adepth(env),
                    uid,
                    xa_bor_alias_slot(val)
                )
            } else {
                xa_uq_bind_shared_list(pnames, xa_uq_env_vars(env), xa_uq_env_ldepth(env), xa_uq_env_adepth(env), uid)
            };
            xa_uq_eval_seq(nth(2, fr), xa_uq_env_set_vars(env, head(pr)), tail(c), tail(pr), rem, state)
        } else if al_eq(kind, sym("lambda-done")) {
            xa_uq_cont(sym("shared"), dead, uid, rem, state)
        } else if al_eq(kind, sym("while-body")) {
            let wenv = nth(2, fr);
            let c = xa_uq_consume_any(val, wenv, dead, nth(3, state));
            xa_uq_eval_seq(nth(1, fr), wenv, tail(c), uid, cons(vec![sym("drop-shared"), wenv], rem), state)
        } else if al_eq(kind, sym("par-branch")) {
            xa_borp_cont(fr, val, dead, uid, rem, state)
        } else if al_eq(kind, sym("drop-shared")) {
            let c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state));
            xa_uq_cont(xa_bor_drop(val, xa_nth_safe(2, fr)), tail(c), uid, rem, state)
        } else {
            xa_uq_cont2(kind, fr, val, dead, uid, rem, state)
        }
    }
}

/// Branch continuation handler for `xa-uq-eval` joining consumed uid sets and ownership tokens across `if`,
/// `cond`, and `case` arms.
pub fn xa_uq_cont2(kind: Val, fr: Val, val: Val, dead: Val, uid: Val, rem: Val, state: Val) -> Val {
    if al_eq(kind, sym("if-thn")) {
        let env = nth(4, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let predead = tail(c);
        xa_uq_eval(nth(1, fr), None, env, predead, uid, cons(vec![sym("if-els"), nth(2, fr), nth(3, fr), predead, env], rem), state)
    } else if al_eq(kind, sym("if-els")) {
        let env = nth(4, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let predead = nth(3, fr);
        if al_truthy(&(nth(2, fr))) {
            xa_uq_eval(nth(1, fr), None, env, predead, uid, cons(vec![sym("if-done"), head(c), tail(c), predead, env], rem), state)
        } else {
            xa_uq_cont(xa_uq_join_vals(head(c), sym("shared")), tail(c), uid, rem, state)
        }
    } else if al_eq(kind, sym("if-done")) {
        let env = nth(4, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let predead = nth(3, fr);
        let jdead = xa_uq_dead_join(tail(tail(c)), tail(predead), nth(2, fr));
        xa_uq_cont(xa_uq_join_vals(nth(1, fr), head(c)), jdead, uid, rem, state)
    } else if al_eq(kind, sym("cond-tst")) {
        let cl = nth(1, fr);
        let rest = nth(2, fr);
        let isdef = nth(3, fr);
        let env = nth(4, fr);
        let rootuids = nth(5, fr);
        let accdead = nth(6, fr);
        let accval = nth(7, fr);
        let hasb = pairp(tail(cl));
        let ctst = if al_truthy(&(hasb)) {
            cons(val, dead)
        } else {
            xa_uq_consume_any(val, env, dead, nth(3, state))
        };
        let ntdead = tail(ctst);
        if al_truthy(&(hasb)) {
            xa_uq_eval_seq(tail(cl), env, ntdead, uid, cons(vec![sym("cond-arm"), rest, isdef, ntdead, rootuids, accdead, accval, env], rem), state)
        } else {
            let naccdead = (if accdead.is_none() { ntdead } else { xa_uq_dead_join(tail(ntdead), rootuids, accdead) });
            let naccval = (if accdead.is_none() { xa_bor_tv(val) } else { xa_uq_join_vals(accval, xa_bor_tv(val)) });
            xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
        }
    } else if al_eq(kind, sym("cond-arm")) {
        let rest = nth(1, fr);
        let isdef = nth(2, fr);
        let ntdead = nth(3, fr);
        let rootuids = nth(4, fr);
        let accdead = nth(5, fr);
        let accval = nth(6, fr);
        let env = nth(7, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let naccdead = (if accdead.is_none() { tail(c) } else { xa_uq_dead_join(tail(tail(c)), rootuids, accdead) });
        let naccval = (if accdead.is_none() { head(c) } else { xa_uq_join_vals(accval, head(c)) });
        if al_truthy(&(isdef)) {
            let fdead = xa_uq_dead_join(tail(ntdead), rootuids, naccdead);
            xa_uq_cont(naccval, fdead, uid, rem, state)
        } else {
            xa_uq_eval_cond(rest, env, ntdead, rootuids, naccdead, naccval, uid, rem, state)
        }
    } else if al_eq(kind, sym("case-key")) {
        let env = nth(2, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        xa_uq_eval_case_cls(nth(1, fr), None, tail(c), None, sym("err"), env, uid, rem, state)
    } else if al_eq(kind, sym("case-cl")) {
        let env = nth(6, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let predead = nth(3, fr);
        let accdead = nth(4, fr);
        let accval = nth(5, fr);
        let naccdead = if accdead.is_none() {
            tail(c)
        } else {
            xa_uq_dead_join(tail(tail(c)), tail(predead), accdead)
        };
        let naccval = (if accdead.is_none() { head(c) } else { xa_uq_join_vals(accval, head(c)) });
        xa_uq_eval_case_cls(nth(1, fr), nth(2, fr), predead, naccdead, naccval, env, uid, rem, state)
    } else {
        xa_uq_cont3(kind, fr, val, dead, uid, rem, state)
    }
}

/// Call/short-circuit continuation handler for `xa-uq-eval` managing `and`/`or`, `!T` call arguments,
/// borrows, and return-ownership frames.
pub fn xa_uq_cont3(kind: Val, fr: Val, val: Val, dead: Val, uid: Val, rem: Val, state: Val) -> Val {
    if al_eq(kind, sym("andor")) {
        let isand = nth(1, fr);
        let rest = nth(2, fr);
        let borrow_p = nth(3, fr);
        let env = nth(4, fr);
        let c = if al_truthy(&(isand)) {
            cons(val, dead)
        } else {
            xa_uq_consume_any(val, env, dead, nth(3, state))
        };
        let rem2 = if (isand.is_none() && al_truthy(&(xa_bor_val_p(val)))) {
            cons(vec![sym("bor-join"), val], rem)
        } else {
            rem
        };
        if tail(rest).is_none() {
            xa_uq_eval(head(rest), borrow_p, env, tail(c), uid, if al_truthy(&(borrow_p)) {
                rem2
            } else {
                cons(vec![sym("drop-shared"), env, sym("andor")], rem2)
            }, state)
        } else {
            xa_uq_eval_andor(isand, rest, borrow_p, env, tail(c), uid, rem2, state)
        }
    } else if al_eq(kind, sym("call-arg")) {
        let pt = nth(1, fr);
        let rest = nth(2, fr);
        let idx = nth(3, fr);
        let rpu = nth(4, fr);
        let fname = nth(5, fr);
        let env = nth(6, fr);
        let _bchk = (if al_truthy(&(xa_bor_val_p(val))) { xa_bor_call_arg(val, pt, idx, fname) } else { true });
        let c = if (pt.is_none() || al_truthy(&(xa_bor_slot_p(pt)))) {
            xa_uq_consume_any(val, env, dead, nth(3, state))
        } else {
            {
                let emsg = if (pt == "!any") {
                    concat("Uniqueness error: non-unique value passed to !T param of ", fname)
                } else {
                    concat("Uniqueness error: non-unique value passed to !param of ", concat(fname, concat(" (expected !", concat(pt, ")"))))
                };
                xa_uq_consume_to_uniq(val, pt, emsg, env, dead)
            }
        };
        xa_uq_eval_fn_args(rest, idx, rpu, fname, env, tail(c), uid, rem, state)
    } else if al_eq(kind, sym("ro-arg")) {
        let rest = nth(1, fr);
        let env = nth(2, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        xa_uq_eval_ro_args_loop(rest, env, tail(c), uid, rem, state)
    } else if al_eq(kind, sym("chk-borrows")) {
        let _ok = xa_uq_check_borrows(nth(1, fr), dead);
        xa_uq_cont(val, dead, uid, rem, state)
    } else if al_eq(kind, sym("ro-upd-target")) {
        xa_uq_eval(nth(1, fr), None, nth(2, fr), dead, uid, rem, state)
    } else if al_eq(kind, sym("ro-upd-done")) {
        let _bchk = if al_truthy(&(xa_bor_val_p(val))) {
            xa_bor_err(val, concat("be updated by ", nth(3, fr)))
        } else {
            true
        };
        let c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state));
        let wasu = (pairp(head(c)) && al_eq(head(head(c)), sym("ufresh")));
        xa_uq_cont((if al_truthy(&(wasu)) { vec![sym("ufresh"), nth(2, fr)] } else { sym("shared") }), tail(c), uid, rem, state)
    } else if al_eq(kind, sym("ret-shared")) {
        xa_uq_cont(sym("shared"), dead, uid, rem, state)
    } else if al_eq(kind, sym("bor-join")) {
        xa_uq_cont(xa_uq_join_vals(nth(1, fr), val), dead, uid, rem, state)
    } else if al_eq(kind, sym("ret-err")) {
        xa_uq_cont(sym("err"), dead, uid, rem, state)
    } else if al_eq(kind, sym("ret-fresh")) {
        xa_uq_cont(vec![sym("ufresh"), nth(1, fr)], dead, uid, rem, state)
    } else if al_eq(kind, sym("ret-fn")) {
        let ru = nth(1, fr);
        xa_uq_cont((if ru.is_none() { sym("shared") } else { vec![sym("ufresh"), ru] }), dead, uid, rem, state)
    } else {
        xa_uq_cont4(kind, fr, val, dead, uid, rem, state)
    }
}

/// Updater continuation handler for `xa-uq-eval` completing symbol and compound-target `f64-vec-axpy` and
/// `*-set`/`put` ownership transfers. An `f64-vec-axpy` result is always unique: a consumed unique `y` is updated in
/// place (`rt_fbip_f64_vec_axpy`), and a shared one is never written, since `rt_b_f64_vec_axpy` (the FBIP routine's
/// own fallback too) always returns a freshly allocated vector, an empty one included.
pub fn xa_uq_cont4(kind: Val, fr: Val, val: Val, dead: Val, uid: Val, rem: Val, state: Val) -> Val {
    if al_eq(kind, sym("upd-sym-axpy")) {
        let targ = nth(1, fr);
        let a1 = nth(2, fr);
        let env = nth(3, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        xa_uq_eval(a1, symbolp(a1), env, tail(c), uid, cons(vec![sym("upd-sym-finish"), "f64-vec-axpy", targ, env], rem), state)
    } else if al_eq(kind, sym("upd-sym-finish")) {
        let hn = nth(1, fr);
        let targ = nth(2, fr);
        let env = nth(3, fr);
        let cs = if (hn == "f64-vec-axpy") {
            cons(val, dead)
        } else {
            xa_uq_consume_any(val, env, dead, nth(3, state))
        };
        let c1 = xa_uq_sym_readable_ent(targ.to_string(), None, env, tail(cs));
        if (pairp(c1) && al_eq(head(c1), sym("uvar"))) {
            let cu = xa_uq_consume_any(c1, env, tail(cs), nth(3, state));
            xa_uq_cont(vec![sym("ufresh"), xa_uq_upd_result_base(hn, nth(1, c1))], tail(cu), uid, rem, state)
        } else if (hn == "f64-vec-axpy") {
            xa_uq_cont(vec![sym("ufresh"), "f64-vec"], tail(cs), uid, rem, state)
        } else {
            xa_uq_cont(sym("shared"), tail(cs), uid, rem, state)
        }
    } else if al_eq(kind, sym("upd-cmpd-axpy")) {
        let a1 = nth(1, fr);
        let a2 = nth(2, fr);
        let env = nth(3, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let bs = xa_uq_collect_ro_borrows(vec![a1], env, None);
        xa_uq_eval(a1, symbolp(a1), env, tail(c), uid, cons(vec![sym("upd-cmpd-axpy2"), a2, env, bs], rem), state)
    } else if al_eq(kind, sym("upd-cmpd-axpy2")) {
        let env = nth(2, fr);
        let bs = nth(3, fr);
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let k3 = cons(vec![sym("upd-cmpd-axpy3"), env], rem);
        xa_uq_eval(nth(1, fr), None, env, tail(c), uid, (if bs.is_none() { k3 } else { cons(vec![sym("chk-borrows"), bs], k3) }), state)
    } else if al_eq(kind, sym("upd-cmpd-axpy3")) {
        let c = xa_uq_consume_any(val, nth(1, fr), dead, nth(3, state));
        let _bchk = if al_truthy(&(xa_bor_val_p(val))) {
            xa_bor_err(val, "be updated by f64-vec-axpy")
        } else {
            true
        };
        xa_uq_cont(vec![sym("ufresh"), "f64-vec"], tail(c), uid, rem, state)
    } else if al_eq(kind, sym("upd-cmpd-target")) {
        let hn = nth(1, fr);
        let rest = nth(2, fr);
        let env = nth(3, fr);
        let _bchk = if al_truthy(&(xa_bor_val_p(val))) {
            xa_bor_err(val, concat("be updated by ", hn))
        } else {
            true
        };
        let c = xa_uq_consume_any(val, env, dead, nth(3, state));
        let v0 = head(c);
        let resbase = if (pairp(v0) && al_eq(head(v0), sym("ufresh"))) {
            xa_uq_upd_result_base(hn, nth(1, v0))
        } else {
            None
        };
        xa_uq_eval_fn_args(rest, 0, None, hn, env, tail(c), uid, cons(vec![sym("upd-cmpd-done"), resbase], rem), state)
    } else if (al_eq(kind, sym("vmk-init")) || al_eq(kind, sym("vmk-chk"))) {
        xa_uq_cont_vmk(kind, fr, val, dead, uid, rem, state)
    } else {
        let resbase = nth(1, fr);
        xa_uq_cont((if resbase.is_none() { sym("shared") } else { vec![sym("ufresh"), resbase] }), dead, uid, rem, state)
    }
}

/// Binds all parallel `let` variables (shared or `!T`) into `vars` with fresh monotonic uids.
pub fn xa_uq_bind_let_list(pairs: Val, vars: Val, ld: Val, ad: Val, uid: Val) -> Val {
    if pairs.is_none() {
        cons(vars, uid)
    } else {
        let p = head(pairs);
        let vn = nth(0, p);
        let ub = nth(1, p);
        let ent = vec![ub, ld, ad, uid];
        xa_uq_bind_let_list(tail(pairs), xa_avl_put(vn, ent, vars), ld, ad, (uid + 1))
    }
}

/// Checks whether a function name in `utbl` declares at least one `!unique` parameter.
pub fn xa_uq_fn_has_uparam_p(nm: Val, utbl: Val) -> Val {
    let uhit = xa_uq_utbl_get(nm, utbl);
    if (!uhit.is_none()) {
        (if (!tail(uhit).is_none()) { xa_uq_any_nonnull_p(head(tail(uhit))) } else { None })
    } else {
        None
    }
}

/// Inserts `nm` and its lowercased spelling into the `(sym-map . low-map)` lookup pair for `!unique`-param functions.
pub fn xa_uq_upset_add(nm: Val, sm: Val, lm: Val) -> Val {
    let low = string_downcase(nm);
    let sm1 = map_put(sm, string_to_symbol(nm), true);
    let sm2 = (if (low == nm) { sm1 } else { map_put(sm1, string_to_symbol(low), true) });
    cons(sm2, map_put(lm, low, true))
}

/// Builds the `(sym-map . low-map)` pair from an explicit list of candidate `!unique`-param function names.
pub fn xa_uq_upset_from_list(fns: Val, utbl: Val, sm: Val, lm: Val) -> Val {
    if fns.is_none() {
        if (sm.len() == 0) {
            None
        } else {
            cons(sm, lm)
        }
    } else {
        let fn_ = head(fns);
        if al_truthy(&(xa_uq_fn_has_uparam_p(fn_, utbl))) {
            let pr = xa_uq_upset_add(fn_, sm, lm);
            xa_uq_upset_from_list(tail(fns), utbl, head(pr), tail(pr))
        } else {
            xa_uq_upset_from_list(tail(fns), utbl, sm, lm)
        }
    }
}

/// Fallback builder scanning all non-metadata keys of `utbl` for `!unique`-param functions.
pub fn xa_uq_upset_from_keys(ks: Val, utbl: Val, sm: Val, lm: Val) -> Val {
    if ks.is_none() {
        if (sm.len() == 0) {
            None
        } else {
            cons(sm, lm)
        }
    } else {
        let k = head(ks);
        if (stringp(k) &&
            (!((k.len() >= 2) && al_truthy(&(string_eq_at(k, 0, " ?"))))) &&
            al_truthy(&(xa_uq_fn_has_uparam_p(k, utbl)))) {
            let pr = xa_uq_upset_add(k, sm, lm);
            xa_uq_upset_from_keys(tail(ks), utbl, head(pr), tail(pr))
        } else {
            xa_uq_upset_from_keys(tail(ks), utbl, sm, lm)
        }
    }
}

/// Builds the module's `(sym-map . low-map)` of `!unique`-param functions (or `nil` when none exist).
pub fn xa_uq_build_upset(utbl: Val) -> Val {
    if utbl.is_none() {
        None
    } else if al_truthy(&(xa_sb_has_p(" ?saw_fnmeta", utbl))) {
        xa_uq_upset_from_list(xa_sb_get_val(" ?uq_pfns", utbl), utbl, HashMap::new(), HashMap::new())
    } else {
        xa_uq_upset_from_keys(map_keys(utbl), utbl, HashMap::new(), HashMap::new())
    }
}

/// Tests whether symbol `a` matches any `!unique`-param function name (exact or case-folded).
pub fn xa_uq_sym_in_upset_p(a: Val, sm: Val, lm: Val) -> Val {
    if sm.contains_key(a) {
        true
    } else {
        let s = a.to_string();
        let n = s.len();
        if al_truthy(&(xa_str_has_upper_p(s, 0, n))) {
            lm.contains_key(string_downcase(s))
        } else {
            None
        }
    }
}

/// Spine-walking step testing whether any symbol in a non-datum expression list mentions a `!unique`-param function.
pub fn xa_uq_mentions_spine(e: Val, stk: Val, sm: Val, lm: Val) -> Val {
    if pairp(e) {
        let a = head(e);
        if pairp(a) {
            xa_uq_mentions_spine(tail(e), cons(a, stk), sm, lm)
        } else if symbolp(a) {
            if al_truthy(&(xa_uq_sym_in_upset_p(a, sm, lm))) {
                true
            } else {
                xa_uq_mentions_spine(tail(e), stk, sm, lm)
            }
        } else {
            xa_uq_mentions_spine(tail(e), stk, sm, lm)
        }
    } else if (symbolp(e) && al_truthy(&(xa_uq_sym_in_upset_p(e, sm, lm)))) {
        true
    } else {
        xa_uq_mentions_loop(stk, sm, lm)
    }
}

/// Explicit-stack scan testing whether an expression list mentions any `!unique`-param function (including `(quote f)`).
pub fn xa_uq_mentions_loop(stk: Val, sm: Val, lm: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if pairp(e).is_none() {
            if (symbolp(e) && al_truthy(&(xa_uq_sym_in_upset_p(e, sm, lm)))) {
                true
            } else {
                xa_uq_mentions_loop(tail(stk), sm, lm)
            }
        } else if al_eq(head(e), sym("quote")) {
            if (pairp(tail(e)) &&
                symbolp(head(tail(e))) &&
                al_truthy(&(xa_uq_sym_in_upset_p(head(tail(e)), sm, lm)))) {
                true
            } else {
                xa_uq_mentions_loop(tail(stk), sm, lm)
            }
        } else if al_eq(head(e), sym("__xa_vec_lit")) {
            xa_uq_mentions_loop(tail(stk), sm, lm)
        } else {
            xa_uq_mentions_spine(e, tail(stk), sm, lm)
        }
    }
}

/// Runs affine/linear uniqueness and `with-arena` purity checking on a slice of function names, skipping functions
/// proven free of `!unique` signatures, `with-arena`/`__xa_uniq`/unique lambdas, and `!unique`-param references.
pub fn xa_uq_check_funs_fast(names: Val, funs: Val, utbl: Val, globs: Val, stypes: Val, saw_hasu: Val, hasu_map: Val, upset: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if (frec.is_none() || (nth(3, frec)).is_none()) {
            xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
        } else {
            let params = nth(2, frec);
            let body = nth(3, frec);
            let uhit = xa_uq_utbl_get(fn_, utbl);
            let pu = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { head(tail(uhit)) });
            let ru = (if (uhit.is_none() || tail(uhit).is_none()) { None } else { tail(tail(uhit)) });
            let need = if (!pu.is_none()) {
                true
            } else {
                if (!ru.is_none()) {
                    true
                } else {
                    al_or(
                        if al_truthy(&(saw_hasu)) {
                            ((!hasu_map.is_none()) && hasu_map.contains_key(fn_))
                        } else {
                            xa_uq_scan_exprs_p(body)
                        },
                        || (if (!upset.is_none()) { xa_uq_mentions_loop(body, head(upset), tail(upset)) } else { None })
                    )
                }
            };
            if need.is_none() {
                xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
            } else {
                let bp = xa_uq_bind_params(params, xa_bor_env_pu(pu, fn_, None), None, 1);
                let env0 = vec![head(bp), 0, 0, 0];
                let res = xa_uq_eval_seq(body, env0, cons(None, None), tail(bp), None, vec![funs, utbl, globs, fn_, stypes]);
                let _bret = if al_truthy(&(xa_bor_val_p(nth(0, res)))) {
                    xa_bor_err(nth(0, res), "be returned")
                } else {
                    true
                };
                let _rchk = if ru.is_none() {
                    true
                } else {
                    xa_uq_consume_to_uniq(nth(0, res), ru, concat("Uniqueness error in ", concat(fn_, concat(": return must be unique !", ru))), env0, nth(1, res))
                };
                xa_uq_check_funs_fast(tail(names), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
            }
        }
    }
}

/// `pmap-vec` worker entry checking uniqueness over one slice of functions (returns `t` or raises on first error).
pub fn xa_uq_check_chunk_worker(task: Val) -> Val {
    xa_uq_check_funs_fast(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4), al_at(task, 5), al_at(task, 6), al_at(task, 7))
}

/// Builds the vector of chunk tasks for parallel `xa-uq-check-funs-par`.
pub fn xa_uq_mk_check_tasks(chunks: Val, funs: Val, utbl: Val, globs: Val, stypes: Val, saw_hasu: Val, hasu_map: Val, upset: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_uq_mk_check_tasks(tail(chunks), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset, cons(vec![head(chunks), funs, utbl, globs, stypes, saw_hasu, hasu_map, upset], acc))
    }
}

/// Runs uniqueness checking across `names`, parallelizing via `pmap-vec` only for large modules (>=1024 non-sandbox
/// functions) so smaller compiles never pay an early multicore promotion barrier.
pub fn xa_uq_check_funs_par(names: Val, funs: Val, utbl: Val, globs: Val, stypes: Val, sb: Val) -> Val {
    let saw_hasu = xa_sb_has_p(" ?saw_uq_hasu", utbl);
    let saw_ment = xa_sb_has_p(" ?saw_uq_mentions", utbl);
    let hasu_map = (if al_truthy(&(saw_hasu)) { xa_sb_get_val(" ?uq_hasu_funs", utbl) } else { None });
    let upset = (if al_truthy(&(saw_ment)) { None } else { xa_uq_build_upset(utbl) });
    let n = xa_list_len(names);
    if (sb.is_none() && (!upset.is_none()) && (n >= 1024)) {
        let nw = 8;
        let chunks = xa_o2_split_names_loop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), None);
        let tasks = xa_uq_mk_check_tasks(chunks, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset, None);
        let _rv = pmap_vec(xa_uq_check_chunk_worker, tasks);
        true
    } else {
        xa_uq_check_funs_fast(names, funs, utbl, globs, stypes, saw_hasu, hasu_map, upset)
    }
}

/// Runs affine/linear uniqueness and `with-arena` purity checking on every function body, verifying `!T`
/// return annotations.
pub fn xa_uq_check_funs_loop(names: Val, funs: Val, utbl: Val, globs: Val, stypes: Val) -> Val {
    xa_uq_check_funs_par(names, funs, utbl, globs, stypes, true)
}

/// Runs affine/linear uniqueness and `with-arena` purity checking across top-level expressions.
pub fn xa_uq_check_tops_loop(tops: Val, funs: Val, utbl: Val, globs: Val, stypes: Val, dead: Val, uid: Val) -> Val {
    if tops.is_none() {
        true
    } else {
        let e = head(tops);
        let res = xa_uq_eval(e, None, vec![None, 0, 0, 0], dead, uid, None, vec![funs, utbl, globs, "<top-level>", stypes]);
        let c = xa_uq_consume_any(nth(0, res), vec![None, 0, 0, 0], nth(1, res), "<top-level>");
        xa_uq_check_tops_loop(tail(tops), funs, utbl, globs, stypes, tail(c), nth(2, res))
    }
}

/// Decodes an external `.xao2` ` ?xu <fn>` bitmask into a parameter-uniqueness list (`"!any"` for set bits).
pub fn xa_uq_mask_to_pu(umask: Val, idx: Val, ar: Val, acc: Val) -> Val {
    if (idx >= ar) {
        reverse(acc)
    } else {
        let is_u = (if (idx < 60) { (!((umask & al_wrap((1 << (idx & 63)))) == 0)) } else { None });
        xa_uq_mask_to_pu(umask, (idx + 1), ar, cons((if al_truthy(&(is_u)) { "!any" } else { None }), acc))
    }
}

/// Populates `utbl` with external `.xao2` ` ?xu <fn>` uniqueness parameter masks so cross-module calls
/// enforce `!T` ownership.
pub fn xa_uq_build_tbl_loop(ks: Val, globs: Val, funs: Val, utbl: Val) -> Val {
    if ks.is_none() {
        utbl
    } else {
        let k = head(ks);
        if ((k.len() >= 6) && al_truthy(&(string_eq_at(k, 0, " ?xu ")))) {
            let nm = (&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let vhit = xa_sb_get(k, globs);
            let umask = (if vhit.is_none() { 0 } else { tail(vhit) });
            if (numberp(umask) && (umask > 0)) {
                let fhit = xa_sb_get(nm, funs);
                if ((!fhit.is_none()) && (xa_sb_has_p(nm, utbl)).is_none()) {
                    let ar = nth(1, tail(fhit));
                    if (ar > 0) {
                        let pu = xa_uq_mask_to_pu(umask, 0, ar, None);
                        let ut1 = xa_sb_put(" ?has_uniq", true, xa_sb_put(nm, cons(pu, None), utbl));
                        let ut2 = if al_truthy(&(xa_sb_has_p(" ?saw_fnmeta", ut1))) {
                            xa_sb_put(" ?uq_pfns", cons(nm, xa_sb_get_val(" ?uq_pfns", ut1)), ut1)
                        } else {
                            ut1
                        };
                        xa_uq_build_tbl_loop(tail(ks), globs, funs, ut2)
                    } else {
                        xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
                    }
                } else {
                    xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
                }
            } else {
                xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
            }
        } else {
            xa_uq_build_tbl_loop(tail(ks), globs, funs, utbl)
        }
    }
}

/// Augments the module's uniqueness table with external `.xao2` uniqueness metadata from `globs`.
pub fn xa_uq_build_tbl(funs: Val, utbl: Val, globs: Val) -> Val {
    if (globs.is_none() || al_truthy(&(xa_sb_has_p(" ?no_xu", utbl)))) {
        utbl
    } else {
        let ks = map_keys(globs);
        xa_bor_build_ext(ks, globs, funs, utbl, xa_uq_build_tbl_loop(ks, globs, funs, utbl))
    }
}

/// Fallback scan checking whether any entry in `utbl` holds a non-nil uniqueness signature.
pub fn xa_uq_utbl_any_nonnil_p(ks: Val, utbl: Val) -> Val {
    if ks.is_none() {
        None
    } else if (!((xa_sb_get_val(head(ks), utbl)).is_none())) {
        true
    } else {
        xa_uq_utbl_any_nonnil_p(tail(ks), utbl)
    }
}

/// Fast-path check testing whether the module has any `!T`-annotated function signatures.
pub fn xa_uq_utbl_nonempty_p(utbl: Val) -> Val {
    if utbl.is_none() {
        None
    } else if (al_truthy(&(xa_sb_has_p(" ?saw_fnmeta", utbl))) ||
        al_truthy(&(xa_sb_has_p(" ?saw_uq_scan", utbl)))) {
        xa_sb_has_p(" ?has_uniq", utbl)
    } else {
        xa_uq_utbl_any_nonnil_p(map_keys(utbl), utbl)
    }
}

/// Checks whether a `lambda` parameter list contains any `!T` uniqueness annotation (which triggers
/// uniqueness checking to reject it).
pub fn xa_uq_ps_has_uniq_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p)) && al_truthy(&(xa_type_is_unique_p(nth(1, p))))) {
            true
        } else {
            xa_uq_ps_has_uniq_p(tail(ps))
        }
    }
}

/// Fast-path scan detecting whether an expression tree uses `__xa_uniq`, `with-arena`, or `!T` lambda params.
pub fn xa_uq_scan_exprs_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_uq_scan_exprs_p(rem)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd) {
                let hn = hd.to_string();
                if ((hn == "with-arena") || (hn == "vec-make") || (hn == "__xa_b_vec-make")) {
                    true
                } else if (hn == "__xa_uniq") {
                    if (pairp(args) && (!head(args).is_none())) {
                        true
                    } else {
                        xa_uq_scan_exprs_p((if pairp(tail(args)) { cons(nth(1, args), rem) } else { rem }))
                    }
                } else if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_uq_scan_exprs_p(rem)
                } else if (hn == "lambda") {
                    if (pairp(args) && al_truthy(&(xa_uq_ps_has_uniq_p(head(args))))) {
                        true
                    } else {
                        let lbody = (if pairp(args) { nth(4, xa_parse_lambda_hdr(args)) } else { None });
                        xa_uq_scan_exprs_p((if pairp(lbody) { cons(lbody, rem) } else { rem }))
                    }
                } else {
                    xa_uq_scan_exprs_p((if pairp(args) { cons(args, rem) } else { rem }))
                }
            } else {
                let s1 = (if pairp(args) { cons(args, rem) } else { rem });
                let s2 = (if pairp(hd) { cons(hd, s1) } else { s1 });
                xa_uq_scan_exprs_p(s2)
            }
        }
    }
}

/// Fast-path scan checking whether any function body in the module requires running the uniqueness/arena checker.
pub fn xa_uq_scan_funs_uses_p(names: Val, funs: Val) -> Val {
    if names.is_none() {
        None
    } else {
        let frec = xa_sb_get_val(head(names), funs);
        if ((!frec.is_none()) &&
            (!((nth(3, frec)).is_none())) &&
            al_truthy(&(xa_uq_scan_exprs_p(nth(3, frec))))) {
            true
        } else {
            xa_uq_scan_funs_uses_p(tail(names), funs)
        }
    }
}

/// Top-level uniqueness (`!vec`/`!map`/`!*-vec`) and `with-arena` purity verifier, fast-skipping modules
/// with no unique or arena constructs.
pub fn xa_check_unique_mod(mod_: Val) -> Val {
    "Enforce linear uniqueness (!vec/!map/!*-vec) and with-arena purity across module.";
    let names = xa_cmod_xcmfunord(mod_);
    let funs = xa_cmod_xcmfuns(mod_);
    let globs = xa_cmod_xcmglobs(mod_);
    let utbl = xa_uq_build_tbl(funs, xa_cmod_utbl(mod_), globs);
    let tops = xa_cmod_xcmtops(mod_);
    if (xa_uq_utbl_nonempty_p(utbl).is_none() &&
        al_truthy(&(if al_truthy(&(xa_sb_has_p(" ?saw_uq_scan", utbl))) {
            (xa_sb_has_p(" ?has_uniq_use", utbl)).is_none()
        } else {
            ((xa_uq_scan_funs_uses_p(names, funs)).is_none() && xa_uq_scan_exprs_p(tops).is_none())
        }))) {
        mod_
    } else {
        let tt = xa_cmod_typtbl(mod_);
        let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
        let _ok1 = xa_uq_check_funs_par(names, funs, utbl, globs, stypes, xa_cmod_sandbox_p(mod_));
        let _ok2 = xa_uq_check_tops_loop(tops, funs, utbl, globs, stypes, cons(None, None), 1);
        mod_
    }
}

/// Rest-map entry of a name: `(fixed-count . lambda-p)`, or `nil` when the name is not a variadic callee.
pub fn xa_rstl_get(nm: Val, rmap: Val) -> Val {
    let hit = xa_sb_get(nm, rmap);
    if hit.is_none() {
        None
    } else {
        tail(hit)
    }
}

/// Fixed-parameter count of a rest-map entry, or `-1` for a plain or shadowed name.
pub fn xa_rstl_k(ent: Val) -> Val {
    if ent.is_none() {
        -1
    } else {
        head(ent)
    }
}

/// Shadows a binder name so a local binding of a variadic function name never packs its call sites.
pub fn xa_rstl_mask(nm: Val, rmap: Val) -> Val {
    xa_sb_put(nm, cons(-1, None), rmap)
}

/// Shadows one binder spec (bare `x` or typed `(x T)`) in the rest map.
pub fn xa_rstl_mask_binder(b: Val, rmap: Val) -> Val {
    let nm = xa_chk_binder_name(b);
    if nm.is_none() {
        rmap
    } else {
        xa_rstl_mask(nm.to_string(), rmap)
    }
}

/// Shadows every binder of a `lambda`, `bind`, or `mv-let` parameter list.
pub fn xa_rstl_mask_binders(bs: Val, rmap: Val) -> Val {
    if pairp(bs).is_none() {
        rmap
    } else {
        xa_rstl_mask_binders(tail(bs), xa_rstl_mask_binder(head(bs), rmap))
    }
}

/// Drops the `&rest` marker from a parameter list, leaving the rest binder as the final fixed parameter.
pub fn xa_rstl_strip_loop(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_rest_marker_p(head(ps)))) {
        xa_rstl_strip_loop(tail(ps), acc)
    } else {
        xa_rstl_strip_loop(tail(ps), cons(head(ps), acc))
    }
}

/// Compiled parameter list of a variadic function or lambda: the `&rest` marker names no slot of its own.
pub fn xa_rstl_strip_params(ps: Val) -> Val {
    if (xa_rest_marker_idx(ps, 0) < 0) {
        ps
    } else {
        xa_rstl_strip_loop(ps, None)
    }
}

/// Fixed-parameter count a `(lambda ...)` literal declares before `&rest`, or `-1` when it is not variadic.
pub fn xa_rstl_lam_ridx(e: Val) -> Val {
    if (pairp(e) &&
        al_truthy(&(xa_proper_list_p(e))) &&
        symbolp(head(e)) &&
        (string_downcase(head(e).to_string()) == "lambda") &&
        pairp(tail(e)) &&
        al_truthy(&(xa_proper_list_p(nth(1, e))))) {
        xa_rest_marker_idx(nth(1, e), 0)
    } else {
        -1
    }
}

/// Builds the rest list of one call site: `nil` for no extra arguments, else a shadow-proof `list` call.
pub fn xa_rstl_pack(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        cons(sym("__xa_b_list"), xs)
    }
}

/// Splits a call's argument list after the `k` fixed arguments, returning `(fixed . extra)`.
pub fn xa_rstl_split(args: Val, k: Val, acc: Val) -> Val {
    if ((k <= 0) || pairp(args).is_none()) {
        cons(reverse(acc), args)
    } else {
        xa_rstl_split(tail(args), (k - 1), cons(head(args), acc))
    }
}

/// Rebuilds a variadic call from its final argument list: `("d" . hd)` is a direct call and
/// `("f" hd . callee)` a `funcall`/`apply` head whose callee expression is already rewritten.
pub fn xa_rstl_rebuild(shape: Val, args: Val) -> Val {
    if (head(shape) == "d") {
        cons(tail(shape), args)
    } else {
        cons(head(tail(shape)), cons(tail(tail(shape)), args))
    }
}

/// True when a rewritten `apply` tail is syntactically a proper list, so the lowering can skip the runtime
/// check: the shadow-proof `__xa_b_list` the packer emits, a literal `nil`, a `list` call naming the builtin
/// (no local binder and no module function or global called `list`, see `xa-rstl-mask-user-builtins`), and
/// a quoted proper list are the only shapes proven here.
pub fn xa_rstl_tail_proper_p(e: Val, rmap: Val) -> Val {
    if e.is_none() {
        true
    } else if pairp(e).is_none() {
        None
    } else if xa_proper_list_p(e).is_none() {
        None
    } else if symbolp(head(e)).is_none() {
        None
    } else {
        let hn = string_downcase(head(e).to_string());
        if (hn == "__xa_b_list") {
            true
        } else if (hn == "quote") {
            (if pairp(tail(e)) { xa_proper_list_p(nth(1, e)) } else { None })
        } else if (hn == "list") {
            (xa_rstl_get("list", rmap)).is_none()
        } else {
            None
        }
    }
}

/// Re-raises `apply`'s own diagnostic for a tail the guard has just proved is not a proper list. The packed
/// call shape has no runtime `apply` op left to raise it, so the runtime one is called on a tail that is
/// certain to fail, which words the error exactly as the evaluator does. `error` and `str` never run: they
/// only give this branch the diverging type the call's result type needs.
pub fn xa_rstl_apply_raise() -> Val {
    vec![
        sym("__xa_b_error"),
        vec![sym("__xa_b_str"), vec![sym("__xa_b_apply"), sym("__xa_b_list"), sym("__xa_rest_apply_tail")]]
    ]
}

/// Wraps a lowered `apply` body in the proper-list guard, leaving a statically proven tail untouched.
pub fn xa_rstl_apply_guard(body: Val, proper: Val) -> Val {
    if al_truthy(&(proper)) {
        body
    } else {
        vec![
            sym("if"),
            vec![sym("xa-std-proper-list-p"), sym("__xa_rest_apply_tail")],
            body,
            xa_rstl_apply_raise()
        ]
    }
}

/// Rewrites `(apply f a1 ... an L)` when every fixed argument is supplied syntactically: the surplus
/// leading arguments are appended in front of `L` to form the packed rest list.
pub fn xa_rstl_apply_wide(shape: Val, lead: Val, k: Val, tail_2: Val) -> Val {
    let sp = xa_rstl_split(lead, k, None);
    let extra = tail(sp);
    let rst = (if extra.is_none() { tail_2 } else { vec![sym("__xa_b_append"), xa_rstl_pack(extra), tail_2] });
    xa_rstl_rebuild(shape, xa_append_fast(head(sp), vec![rst]))
}

/// Temporary name holding the i-th leading argument of a narrow `apply` rewrite.
pub fn xa_rstl_tmp_sym(i: Val) -> Val {
    string_to_symbol(concat("__xa_rest_apply_a", i.to_string()))
}

/// Binds each leading `apply` argument to its own temporary, in source order, so hoisting the rest list
/// out in front of them cannot reorder their side effects.
pub fn xa_rstl_apply_bnds(lead: Val, i: Val, acc: Val) -> Val {
    if pairp(lead).is_none() {
        reverse(acc)
    } else {
        xa_rstl_apply_bnds(tail(lead), (i + 1), cons(vec![xa_rstl_tmp_sym(i), head(lead)], acc))
    }
}

/// The temporaries standing in for the leading `apply` arguments, in order.
pub fn xa_rstl_apply_names(lead: Val, i: Val, acc: Val) -> Val {
    if pairp(lead).is_none() {
        reverse(acc)
    } else {
        xa_rstl_apply_names(tail(lead), (i + 1), cons(xa_rstl_tmp_sym(i), acc))
    }
}

/// Temporary symbol holding the i-th tail cursor (`__xa_rest_apply_tail` for 0, `__xa_rest_apply_t<i>` for i > 0).
pub fn xa_rstl_tail_sym(i: Val) -> Val {
    if (i == 0) {
        sym("__xa_rest_apply_tail")
    } else {
        string_to_symbol(concat("__xa_rest_apply_t", i.to_string()))
    }
}

/// Builds the fixed-argument extractions `(__xa_b_car t_0) ... (__xa_b_car t_{n-1})` from the narrowed tail cursors.
pub fn xa_rstl_step_cars(i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_rstl_step_cars((i + 1), n, cons(vec![sym("__xa_b_car"), xa_rstl_tail_sym(i)], acc))
    }
}

/// Diagnostic for an `apply` whose rest list is too short to cover the callee's fixed parameters, worded
/// exactly as the evaluator and the runtime's own arity errors word it, trailing newline included, so an
/// `xa-try` sees the same message in every mode. Using the constant count `got` avoids emitting a `len` call
/// on an un-narrowed non-list tail inside dead branches.
pub fn xa_rstl_apply_err_n(shape: Val, k: Val, got: Val) -> Val {
    vec![
        sym("__xa_b_error"),
        concat("Arity mismatch: ", concat((if (head(shape) == "d") { tail(shape).to_string() } else { "function" }), concat(" expects at least ", concat(k.to_string(), concat((if (k == 1) { " argument, got " } else { " arguments, got " }), concat(got.to_string(), "\n"))))))
    ]
}

/// Tail-recursively builds the nested `let` + `pairp` ladder from `i = need - 1` down to `0` so each cursor
/// variable is narrowed to `pair` before its `car`/`cdr` and short proper lists report exact constant count `nlead + i`.
pub fn xa_rstl_apply_short_loop(shape: Val, k: Val, nlead: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        let ti = xa_rstl_tail_sym(i);
        let chk = vec![sym("if"), vec![sym("__xa_b_pairp"), ti], acc, xa_rstl_apply_err_n(shape, k, (nlead + i))];
        let step = if (i > 0) {
            vec![sym("let"), vec![vec![ti, vec![sym("__xa_b_cdr"), xa_rstl_tail_sym((i - 1))]]], chk]
        } else {
            chk
        };
        xa_rstl_apply_short_loop(shape, k, nlead, (i - 1), step)
    }
}

/// Rewrites `(apply f a1 ... an L)` when `L` still has to supply `need` fixed arguments: temporaries bind
/// the leading arguments and then `L`, the proper-list guard rejects a tail `apply` would reject, a nested
/// `pairp` ladder narrows each cursor and rejects a short list, and each cursor supplies one fixed argument
/// plus the final packed rest list.
pub fn xa_rstl_apply_narrow(shape: Val, lead: Val, need: Val, tail_2: Val, proper: Val) -> Val {
    let nlead = xa_list_len(lead);
    let bnds = xa_append_fast(xa_rstl_apply_bnds(lead, 0, None), vec![vec![sym("__xa_rest_apply_tail"), tail_2]]);
    let call = xa_rstl_rebuild(shape, xa_append_fast(
        xa_rstl_apply_names(lead, 0, None),
        xa_append_fast(
            xa_rstl_step_cars(0, need, None),
            vec![vec![sym("__xa_b_cdr"), xa_rstl_tail_sym((need - 1))]]
        )
    ));
    let short = xa_rstl_apply_short_loop(shape, (nlead + need), nlead, (need - 1), call);
    vec![sym("let*"), bnds, xa_rstl_apply_guard(short, proper)]
}

/// Rewrites one `apply` argument list `(a1 ... an L)` against a variadic callee with `k` fixed parameters.
/// A tail that is not statically a proper list is bound to a temporary and checked once before it is
/// sliced or forwarded: the packed call shape replaces the runtime `apply` op, so without that check a
/// non-list or dotted tail would silently land in the rest slot instead of raising.
pub fn xa_rstl_mk_apply(shape: Val, args: Val, k: Val, rmap: Val) -> Val {
    let n = (xa_list_len(args) - 1);
    let sp = xa_rstl_split(args, n, None);
    let lead = head(sp);
    let tl = head(tail(sp));
    let proper = xa_rstl_tail_proper_p(tl, rmap);
    if (al_truthy(&(proper)) &&
        pairp(tl) &&
        symbolp(head(tl)) &&
        (!(string_downcase(head(tl).to_string()) == "quote")) &&
        ((n + xa_list_len(tail(tl))) >= k)) {
        xa_rstl_mk_call(shape, xa_append_fast(lead, tail(tl)), k)
    } else if (n < k) {
        xa_rstl_apply_narrow(shape, lead, (k - n), tl, proper)
    } else if al_truthy(&(proper)) {
        xa_rstl_apply_wide(shape, lead, k, tl)
    } else {
        vec![
            sym("let*"),
            xa_append_fast(xa_rstl_apply_bnds(lead, 0, None), vec![vec![sym("__xa_rest_apply_tail"), tl]]),
            xa_rstl_apply_guard(xa_rstl_apply_wide(shape, xa_rstl_apply_names(lead, 0, None), k, sym("__xa_rest_apply_tail")), None)
        ]
    }
}

/// Packs a direct or `funcall` variadic call site from its rewritten argument list.
pub fn xa_rstl_mk_call(shape: Val, args: Val, k: Val) -> Val {
    let sp = xa_rstl_split(args, k, None);
    xa_rstl_rebuild(shape, xa_append_fast(head(sp), vec![xa_rstl_pack(tail(sp))]))
}

/// Raises the diagnostic for a `&rest` function or lambda value that leaves the statically packable call
/// positions. Its compiled signature is the packed `fixed + 1` one, so letting the reference escape would
/// call it against the un-packed source shape.
pub fn xa_rstl_escape_err() -> Val {
    panic!("{}", concat("Type error: a &rest function or lambda must be called directly, through funcall/apply, ", "or bound by let/let*; it cannot escape as a value"));
}

/// Rewrites a list of expressions, then hands the rebuilt list to the frame on top of the stack.
pub fn xa_rstl_list(xs: Val, rmap: Val, kstk: Val) -> Val {
    if pairp(xs).is_none() {
        xa_rstl_cont(None, kstk)
    } else {
        xa_rstl_expr(head(xs), rmap, cons(vec![0, None, tail(xs), rmap], kstk))
    }
}

/// Rewrites the callee of a `funcall`/`apply`, where a `&rest` lambda name or literal is a legal operand.
pub fn xa_rstl_callee(e: Val, rmap: Val, kstk: Val) -> Val {
    if symbolp(e) {
        xa_rstl_cont(e, kstk)
    } else if (xa_rstl_lam_ridx(e) >= 0) {
        xa_rstl_lambda(e, rmap, kstk)
    } else {
        xa_rstl_expr(e, rmap, kstk)
    }
}

/// Rewrites a `(lambda params . body)` literal, dropping its `&rest` marker and masking its parameters.
/// The marker is validated here because stripping it runs before the typechecker sees the lambda. The
/// `-> RetType` and capability prefixes are spliced back untouched: a type expression is not an expression,
/// so walking it would pack or reject a type whose head happens to name a variadic function.
pub fn xa_rstl_lambda(e: Val, rmap: Val, kstk: Val) -> Val {
    let ps = nth(1, e);
    let ridx = xa_rest_marker_idx(ps, 0);
    let _sh = (if (ridx < 0) { true } else { xa_chk_rest_tail(xa_nth_cdr_safe((ridx + 1), ps)) });
    let _ty = (if (ridx < 0) { true } else { xa_chk_rest_tail_type(xa_nth_cdr_safe((ridx + 1), ps)) });
    let sig = xa_split_defun_sig(tail(tail(e)));
    let pre0 = vec![head(e), xa_rstl_strip_params(ps)];
    let pre1 = if al_truthy(&(head(sig))) {
        xa_append_fast(pre0, vec![sym("->"), nth(1, sig)])
    } else {
        pre0
    };
    let pre = (if al_truthy(&(nth(2, sig))) { xa_append_fast(pre1, vec![nth(3, sig)]) } else { pre1 });
    xa_rstl_list(nth(4, sig), xa_rstl_mask_binders(ps, rmap), cons(vec![1, pre], kstk))
}

/// The `n`-th tail of a list, or `nil` when the list is shorter (used to reach a `&rest` tail).
pub fn xa_nth_cdr_safe(n: Val, xs: Val) -> Val {
    if (n <= 0) {
        xs
    } else if pairp(xs) {
        xa_nth_cdr_safe((n - 1), tail(xs))
    } else {
        None
    }
}

/// Rewrites `let`/`let*` bindings left to right, threading `&rest` lambda bindings into the body scope.
pub fn xa_rstl_let(hd: Val, bnds: Val, body: Val, rmap_init: Val, rmap_body: Val, star: Val, kstk: Val) -> Val {
    if pairp(bnds).is_none() {
        xa_rstl_list(body, rmap_body, cons(vec![1, vec![hd, None]], kstk))
    } else {
        let b0 = head(bnds);
        xa_rstl_init(nth(1, b0), rmap_init, cons(
            vec![
                2,
                hd,
                None,
                tail(bnds),
                body,
                rmap_init,
                rmap_body,
                star,
                head(b0),
                xa_rstl_init_ridx(nth(1, b0))
            ],
            kstk
        ))
    }
}

/// Unwraps the `__xa_uniq` tag the macro rewriter puts around a typed `let`/`let*` initializer, returning
/// the initializer it wraps or `nil` when the expression is not such a wrapper.
pub fn xa_rstl_uniq_inner(e: Val) -> Val {
    if (pairp(e) &&
        al_truthy(&(xa_proper_list_p(e))) &&
        symbolp(head(e)) &&
        (head(e).to_string() == "__xa_uniq") &&
        (xa_list_len(e) == 4)) {
        nth(2, e)
    } else {
        None
    }
}

/// Fixed-parameter count a `let`/`let*` initializer declares, seen through the `__xa_uniq` tag a typed
/// binder adds, or `-1` when the initializer is not a `&rest` lambda.
pub fn xa_rstl_init_ridx(e: Val) -> Val {
    let k = xa_rstl_lam_ridx(e);
    if (k >= 0) {
        k
    } else {
        xa_rstl_lam_ridx(xa_rstl_uniq_inner(e))
    }
}

/// Rewrites a `let` binding initializer, where a `&rest` lambda literal is a legal right-hand side, both
/// bare and inside the `__xa_uniq` tag a typed binder wraps it in.
pub fn xa_rstl_init(e: Val, rmap: Val, kstk: Val) -> Val {
    let inner = xa_rstl_uniq_inner(e);
    if (xa_rstl_lam_ridx(e) >= 0) {
        xa_rstl_lambda(e, rmap, kstk)
    } else if (xa_rstl_lam_ridx(inner) >= 0) {
        xa_rstl_lambda(inner, rmap, cons(vec![9, vec![head(e), nth(1, e)], vec![nth(3, e)]], kstk))
    } else {
        xa_rstl_expr(e, rmap, kstk)
    }
}

/// Binds one `let`/`let*` variable in the body scope: a `&rest` lambda initializer records its fixed
/// count so its call sites pack, every other initializer only shadows the name.
pub fn xa_rstl_bind_var(bvar: Val, k: Val, rmap: Val) -> Val {
    let nm = xa_chk_binder_name(bvar);
    if nm.is_none() {
        rmap
    } else if (k >= 0) {
        xa_sb_put(nm.to_string(), cons(k, true), rmap)
    } else {
        xa_rstl_mask(nm.to_string(), rmap)
    }
}

/// Rewrites `case` clause bodies, keeping each clause's datum head intact.
pub fn xa_rstl_case_cls(pfx: Val, done: Val, todo: Val, rmap: Val, kstk: Val) -> Val {
    if pairp(todo).is_none() {
        xa_rstl_cont(xa_append_fast(pfx, reverse(done)), kstk)
    } else {
        let cl = head(todo);
        if pairp(cl).is_none() {
            xa_rstl_case_cls(pfx, cons(cl, done), tail(todo), rmap, kstk)
        } else {
            xa_rstl_list(tail(cl), rmap, cons(vec![5, pfx, done, tail(todo), rmap, head(cl)], kstk))
        }
    }
}

/// Rewrites `cond` clauses, where the test and every body form is an ordinary expression.
pub fn xa_rstl_cond_cls(pfx: Val, done: Val, todo: Val, rmap: Val, kstk: Val) -> Val {
    if pairp(todo).is_none() {
        xa_rstl_cont(xa_append_fast(pfx, reverse(done)), kstk)
    } else {
        let cl = head(todo);
        if pairp(cl).is_none() {
            xa_rstl_cond_cls(pfx, cons(cl, done), tail(todo), rmap, kstk)
        } else {
            xa_rstl_list(cl, rmap, cons(vec![7, pfx, done, tail(todo), rmap], kstk))
        }
    }
}

/// Fixed-parameter count of a `funcall`/`apply` callee expression, or `-1` when it is not variadic.
pub fn xa_rstl_callee_k(e: Val, rmap: Val) -> Val {
    if symbolp(e) {
        xa_rstl_k(xa_rstl_get(e.to_string(), rmap))
    } else if pairp(e) {
        xa_rstl_lam_ridx(e)
    } else {
        -1
    }
}

/// Call shape a rewritten variadic callee rebuilds into: a direct call for a module function named by a
/// symbol, otherwise a shadow-proof `funcall` on the closure value.
pub fn xa_rstl_callee_shape(orig: Val, rewritten: Val, rmap: Val) -> Val {
    let ent = (if symbolp(orig) { xa_rstl_get(orig.to_string(), rmap) } else { None });
    if (symbolp(orig) && (!ent.is_none()) && tail(ent).is_none()) {
        cons("d", orig)
    } else {
        cons("f", cons(sym("__xa_b_funcall"), rewritten))
    }
}

/// Rejects a `&rest` function used as a `->>` pipeline step, where the threaded value would silently
/// become one more fixed argument instead of a packed rest element.
pub fn xa_rstl_thread_chk(steps: Val, rmap: Val) -> Val {
    if pairp(steps).is_none() {
        true
    } else {
        let s = head(steps);
        let nm = (if symbolp(s) { s.to_string() } else { (if (pairp(s) && symbolp(head(s))) { head(s).to_string() } else { None }) });
        if ((!nm.is_none()) && (xa_rstl_k(xa_rstl_get(nm, rmap)) >= 0)) {
            panic!("{}", concat("Type error: &rest function ", concat(nm, " cannot be a ->> pipeline step")));
        } else {
            xa_rstl_thread_chk(tail(steps), rmap)
        }
    }
}

/// Rewrites one expression, packing every statically known variadic call site it contains. A `&rest`
/// lambda literal in head position is an immediate application, so it packs like a `funcall` instead of
/// being walked as an escaping operand.
pub fn xa_rstl_expr(e: Val, rmap: Val, kstk: Val) -> Val {
    if symbolp(e) {
        if (xa_rstl_k(xa_rstl_get(e.to_string(), rmap)) >= 0) {
            xa_rstl_escape_err()
        } else {
            xa_rstl_cont(e, kstk)
        }
    } else if pairp(e).is_none() {
        xa_rstl_cont(e, kstk)
    } else if xa_proper_list_p(e).is_none() {
        xa_rstl_cont(e, kstk)
    } else if (xa_rstl_lam_ridx(head(e)) >= 0) {
        xa_rstl_callee(head(e), rmap, cons(vec![8, tail(e), rmap, xa_rstl_lam_ridx(head(e)), None, head(e)], kstk))
    } else if symbolp(head(e)).is_none() {
        xa_rstl_list(e, rmap, kstk)
    } else {
        xa_rstl_form(head(e), head(e).to_string(), tail(e), rmap, kstk)
    }
}

/// True when a name is bound by an enclosing binder or masked as a module definition, so a head spelled
/// `funcall` or `apply` names that value instead of the builtin.
pub fn xa_rstl_shadowed_p(nm: Val, rmap: Val) -> Val {
    (!((xa_sb_get(nm, rmap)).is_none()))
}

/// Dispatches one compound form: `quote` and `#(...)` literals are data and stay untouched, binding forms
/// rescope the rest map, an unshadowed `funcall`/`apply` resolves its callee first, and every other head
/// falls through to a plain argument rewrite. A shadowed `funcall`/`apply` (a local binder, or a module
/// function masked by `xa-rstl-mask-user-builtins`) names that value, not the builtin: the call is an
/// ordinary call whose operands are all ordinary arguments, so a `&rest` name among them escapes exactly
/// as it would into any other function.
pub fn xa_rstl_form(hd: Val, hn: Val, args: Val, rmap: Val, kstk: Val) -> Val {
    if ((hn == "quote") || (hn == "__xa_vec_lit")) {
        xa_rstl_cont(cons(hd, args), kstk)
    } else if (hn == "lambda") {
        if (xa_rest_marker_idx((if pairp(args) { head(args) } else { None }), 0) >= 0) {
            xa_rstl_escape_err()
        } else {
            xa_rstl_lambda(cons(hd, args), rmap, kstk)
        }
    } else if (((hn == "let") || (hn == "let*")) && pairp(args)) {
        xa_rstl_let(hd, head(args), tail(args), rmap, rmap, (hn == "let*"), kstk)
    } else if (((hn == "bind") || (hn == "mv-let")) && pairp(args) && pairp(tail(args))) {
        xa_rstl_expr(nth(1, args), rmap, cons(vec![6, hd, head(args), tail(tail(args)), rmap], kstk))
    } else if ((hn == "case") && pairp(args)) {
        xa_rstl_expr(head(args), rmap, cons(vec![4, hd, tail(args), rmap], kstk))
    } else if (hn == "cond") {
        xa_rstl_cond_cls(vec![hd], None, args, rmap, kstk)
    } else if (hn == "->>") {
        let _ok = xa_rstl_thread_chk((if pairp(args) { tail(args) } else { None }), rmap);
        xa_rstl_list(args, rmap, cons(vec![1, vec![hd]], kstk))
    } else if (((hn == "funcall") || (hn == "apply")) &&
        pairp(args) &&
        (xa_rstl_shadowed_p(hn, rmap)).is_none() &&
        (xa_rstl_callee_k(head(args), rmap) >= 0) &&
        ((hn == "funcall") || pairp(tail(args)))) {
        xa_rstl_callee(head(args), rmap, cons(
            vec![8, tail(args), rmap, xa_rstl_callee_k(head(args), rmap), (hn == "apply"), head(args)],
            kstk
        ))
    } else {
        let k = xa_rstl_k(xa_rstl_get(hn, rmap));
        if (k < 0) {
            xa_rstl_list(args, rmap, cons(vec![1, vec![hd]], kstk))
        } else {
            xa_rstl_list(args, rmap, cons(vec![3, cons("d", hd), k, None, rmap], kstk))
        }
    }
}

/// Continuation handler rebuilding each rewritten form and packing the variadic call sites.
pub fn xa_rstl_cont(val: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if pairp(todo).is_none() {
                xa_rstl_cont(reverse(ndone), rem)
            } else {
                xa_rstl_expr(head(todo), nth(3, fr), cons(vec![0, ndone, tail(todo), nth(3, fr)], rem))
            }
        } else if (kind == 1) {
            xa_rstl_cont(xa_append_fast(nth(1, fr), val), rem)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let bvar = nth(8, fr);
            let ndone = cons(vec![bvar, val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            let star = nth(7, fr);
            let nbody_map = xa_rstl_bind_var(bvar, nth(9, fr), nth(6, fr));
            let ninit_map = (if al_truthy(&(star)) { nbody_map } else { nth(5, fr) });
            if pairp(btodo).is_none() {
                xa_rstl_list(body, nbody_map, cons(vec![1, vec![hd, reverse(ndone)]], rem))
            } else {
                xa_rstl_init(nth(1, head(btodo)), ninit_map, cons(
                    vec![
                        2,
                        hd,
                        ndone,
                        tail(btodo),
                        body,
                        ninit_map,
                        nbody_map,
                        star,
                        head(head(btodo)),
                        xa_rstl_init_ridx(nth(1, head(btodo)))
                    ],
                    rem
                ))
            }
        } else if (kind == 3) {
            xa_rstl_cont(if (nth(3, fr)).is_none() {
                xa_rstl_mk_call(nth(1, fr), val, nth(2, fr))
            } else {
                xa_rstl_mk_apply(nth(1, fr), val, nth(2, fr), nth(4, fr))
            }, rem)
        } else if (kind == 4) {
            xa_rstl_case_cls(vec![nth(1, fr), val], None, nth(2, fr), nth(3, fr), rem)
        } else if (kind == 5) {
            xa_rstl_case_cls(nth(1, fr), cons(cons(nth(5, fr), val), nth(2, fr)), nth(3, fr), nth(4, fr), rem)
        } else if (kind == 6) {
            xa_rstl_list(nth(3, fr), xa_rstl_mask_binders(nth(2, fr), nth(4, fr)), cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem))
        } else if (kind == 7) {
            xa_rstl_cond_cls(nth(1, fr), cons(val, nth(2, fr)), nth(3, fr), nth(4, fr), rem)
        } else if (kind == 8) {
            xa_rstl_list(nth(1, fr), nth(2, fr), cons(
                vec![3, xa_rstl_callee_shape(nth(5, fr), val, nth(2, fr)), nth(3, fr), nth(4, fr), nth(2, fr)],
                rem
            ))
        } else {
            xa_rstl_cont(xa_append_fast(nth(1, fr), cons(val, nth(2, fr))), rem)
        }
    }
}

/// Rewrites one top-level expression or function body form list.
pub fn xa_rstl_body(body: Val, rmap: Val) -> Val {
    xa_rstl_list(body, rmap, None)
}

/// Collects variadic functions as rest-map entries keyed by function name, reading the fixed-parameter
/// counts `xa-scan-record-rest` (own definitions) and `xa-xif-apply-sig-if` (imported sibling signatures)
/// stored under `" ?rest:<name>"`. A name already in `acc` that carries no entry is masked, so a local
/// non-variadic definition shadows a same-named imported variadic one instead of packing its call sites.
pub fn xa_rstl_collect(names: Val, st0: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let rhit = xa_sb_get(concat(" ?rest:", fn_), st0);
        xa_rstl_collect(tail(names), st0, (if (!rhit.is_none()) { xa_sb_put(fn_, cons(tail(rhit), None), acc) } else { (if (xa_rstl_get(fn_, acc)).is_none() { acc } else { xa_rstl_mask(fn_, acc) }) }))
    }
}

/// Cheap structural pre-check for a `&rest` marker anywhere in code, so a module with no variadic function
/// and no `&rest` lambda skips the rewrite entirely. `quote` and `#(...)` data are skipped: a datum is never a
/// parameter list, and `quote` / `__xa_vec_lit` are rejected as binder names, so no parameter list starts
/// with them. A `quasiquote` template is not data (its unquoted operands are code), so `xa-rstl-has-rest-qq`
/// searches it whole. Atoms are tested in place by the spine walker below (the inline `eq` is
/// `xa-rest-marker-p`), so the scan allocates one stack cell per nested list rather than two per cons.
pub fn xa_rstl_has_rest_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if pairp(e).is_none() {
            if al_eq(e, sym("&rest")) {
                true
            } else {
                xa_rstl_has_rest_loop(tail(stk))
            }
        } else if al_truthy(&(xa_rstl_datum_form_p(e))) {
            xa_rstl_has_rest_loop(tail(stk))
        } else if al_eq(head(e), sym("quasiquote")) {
            xa_rstl_has_rest_qq(tail(e), None, tail(stk))
        } else if (al_eq(head(e), sym("case")) && pairp(tail(e))) {
            xa_rstl_has_rest_case(tail(tail(e)), cons(head(tail(e)), tail(stk)))
        } else {
            xa_rstl_has_rest_spine(e, tail(stk))
        }
    }
}

/// Searches an unexpanded `quasiquote` template for `xa-rstl-has-rest-loop`, then resumes its stack `stk`.
/// The pre-check of `xa-air-rest-apply-plp-p` runs before quasiquote expansion, and a `,`/`,@` operand is code
/// even inside a `quote` or `#(...)` sub-template (`` `#(,x) `` and `` `(quote ,x) `` both evaluate `x`), so
/// nothing in the template is skipped as a datum: every atom is tested, and nested lists and raw vectors wait on
/// the template's own worklist `qs`. A `&rest` symbol that is only template data is a harmless false positive.
pub fn xa_rstl_has_rest_qq(e: Val, qs: Val, stk: Val) -> Val {
    if pairp(e) {
        let a = head(e);
        if (pairp(a) || vecp(a)) {
            xa_rstl_has_rest_qq(tail(e), cons(a, qs), stk)
        } else if al_eq(a, sym("&rest")) {
            true
        } else {
            xa_rstl_has_rest_qq(tail(e), qs, stk)
        }
    } else if vecp(e) {
        xa_rstl_has_rest_qq(xa_qq_vec_to_list(e, (e.len() - 1), None), qs, stk)
    } else if al_eq(e, sym("&rest")) {
        true
    } else if pairp(qs) {
        xa_rstl_has_rest_qq(head(qs), tail(qs), stk)
    } else {
        xa_rstl_has_rest_loop(stk)
    }
}

/// Walks the clauses of a `case` form for `xa-rstl-has-rest-loop`, mirroring `xa-rstl-case-cls`: a clause head
/// is a datum, possibly the symbol `quote` (a clause written `'(...)` matches the symbol `quote`), so only that
/// head is skipped and every body form is pushed as code instead of the clause being skipped as a quoted list.
pub fn xa_rstl_has_rest_case(cls: Val, stk: Val) -> Val {
    if pairp(cls).is_none() {
        if al_eq(cls, sym("&rest")) {
            true
        } else {
            xa_rstl_has_rest_loop(stk)
        }
    } else if pairp(head(cls)) {
        xa_rstl_has_rest_case(tail(cls), xa_rstl_push_forms(tail(head(cls)), stk))
    } else if al_eq(head(cls), sym("&rest")) {
        true
    } else {
        xa_rstl_has_rest_case(tail(cls), stk)
    }
}

/// Pushes every form of a body list (and a dotted tail atom) onto the `xa-rstl-has-rest-loop` stack.
pub fn xa_rstl_push_forms(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_rstl_push_forms(tail(xs), cons(head(xs), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(xs, stk)
    }
}

/// Walks one list spine for `xa-rstl-has-rest-loop`: an atom element or dotted tail is tested on the spot and
/// every nested list is pushed for the outer loop.
pub fn xa_rstl_has_rest_spine(e: Val, stk: Val) -> Val {
    if pairp(e) {
        let a = head(e);
        if pairp(a) {
            xa_rstl_has_rest_spine(tail(e), cons(a, stk))
        } else if al_eq(a, sym("&rest")) {
            true
        } else {
            xa_rstl_has_rest_spine(tail(e), stk)
        }
    } else if al_eq(e, sym("&rest")) {
        true
    } else {
        xa_rstl_has_rest_loop(stk)
    }
}

/// True for a `(quote ...)` or `(__xa_vec_lit ...)` literal, whose contents are data rather than code.
pub fn xa_rstl_datum_form_p(e: Val) -> Val {
    let h = head(e);
    (al_eq(h, sym("quote")) || al_eq(h, sym("__xa_vec_lit")))
}

/// True when any function body or top-level form still contains a `&rest` lambda.
pub fn xa_rstl_any_lam_rest_p(names: Val, funs: Val, tops: Val) -> Val {
    if al_truthy(&(xa_rstl_has_rest_loop(tops))) {
        true
    } else if names.is_none() {
        None
    } else {
        let frec = xa_sb_get_val(head(names), funs);
        if ((!frec.is_none()) && al_truthy(&(xa_rstl_has_rest_loop(nth(3, frec))))) {
            true
        } else {
            xa_rstl_any_lam_rest_p(tail(names), funs, tops)
        }
    }
}

/// Lowers one function record: compiled parameters lose the `&rest` marker, the recorded arity becomes
/// `fixed + 1`, and the body's variadic call sites pack their extra arguments.
pub fn xa_rstl_fn_loop(names: Val, funs: Val, rmap: Val) -> Val {
    if names.is_none() {
        funs
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if frec.is_none() {
            xa_rstl_fn_loop(tail(names), funs, rmap)
        } else {
            let ps = xa_rstl_strip_params(nth(2, frec));
            let nbody = xa_rstl_body(nth(3, frec), xa_rstl_mask_binders(nth(2, frec), rmap));
            let nrec = vec![nth(0, frec), xa_list_len(ps), ps, nbody];
            xa_rstl_fn_loop(tail(names), xa_sb_put(fn_, nrec, funs), rmap)
        }
    }
}

/// Masks one builtin name the module redefines as a function or global (a variadic user definition keeps its
/// own rest-map entry).
pub fn xa_rstl_mask_user_name(nm: Val, funs: Val, globs: Val, rmap: Val) -> Val {
    if ((al_truthy(&(xa_sb_has_p(nm, funs))) || al_truthy(&(xa_sb_has_p(nm, globs)))) &&
        (xa_rstl_get(nm, rmap)).is_none()) {
        xa_rstl_mask(nm, rmap)
    } else {
        rmap
    }
}

/// Rest map the rewrite runs with: a module function or global named `list`, `apply` or `funcall` shadows
/// the builtin, so the name is masked. `xa-rstl-tail-proper-p` then stops taking a `(list ...)` tail of
/// `apply` as a proven proper list, and a call through a user `apply`/`funcall` is an ordinary call.
pub fn xa_rstl_mask_user_builtins(funs: Val, globs: Val, rmap: Val) -> Val {
    xa_rstl_mask_user_name("funcall", funs, globs, xa_rstl_mask_user_name("apply", funs, globs, xa_rstl_mask_user_name("list", funs, globs, rmap)))
}

/// Lowers every `&rest` function, lambda and call site of a scanned module to fixed arity, leaving the
/// module unchanged when it declares no variadic function, imports none, and contains no `&rest` lambda.
/// Imported variadic siblings (` ?rest_ext`, filled from their XIF1 stubs) are collected first so a
/// cross-unit call packs exactly like a same-file one; the module's own definitions override them. The
/// pass runs once per module: `" ?rest_lowered"` records that its variadic call sites are packed, so the
/// safety-net call in `xa-air-l-scan-cmod` never packs a second rest list around the first, and the soft
/// `" ?rest_none"` (which `xa-typ-st-has-only-ho-p` ignores, so no typing decision changes) records that the
/// scan found nothing, so that call does not rescan the module either.
pub fn xa_rstl_lower_cmod(cmod: Val) -> Val {
    let tt = xa_cmod_typtbl(cmod);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st0 = (if tt.is_none() { None } else { head(tail(tt)) });
    if (al_truthy(&(xa_sb_has_p(" ?rest_lowered", st0))) ||
        al_truthy(&(xa_sb_has_p(" ?rest_none", st0)))) {
        cmod
    } else {
        let names = xa_cmod_xcmfunord(cmod);
        let funs = xa_cmod_xcmfuns(cmod);
        let tops = xa_cmod_xcmtops(cmod);
        let rmap = if al_truthy(&(xa_rest_any_p(st0))) {
            xa_rstl_collect(names, st0, xa_rstl_collect(xa_sb_get_val(" ?rest_ext", st0), st0, None))
        } else {
            None
        };
        if ((!rmap.is_none()) || al_truthy(&(xa_rstl_any_lam_rest_p(names, funs, tops)))) {
            let rmap1 = xa_rstl_mask_user_builtins(funs, xa_cmod_xcmglobs(cmod), rmap);
            xa_cmod_upd(
                xa_cmod_set_typtbl(cmod, vec![ft, xa_sb_put(" ?rest_lowered", true, st0)]),
                _funs,
                xa_rstl_fn_loop(names, funs, rmap1),
                _tops,
                xa_rstl_body(tops, rmap1)
            )
        } else if st0.is_none() {
            cmod
        } else {
            xa_cmod_set_typtbl(cmod, vec![ft, xa_sb_put(" ?rest_none", true, st0)])
        }
    }
}

/// Splits a `(trait ...)` form's arguments for `xa-check-internal-loop`: validates the header, `:super` clauses
/// and body-less method headers with `xa-chk-decl-loop`, while pushing default `(def ...)` / `(defun ...)`
/// members onto `rem` as top-level forms so quoted literals (`'ok`) and expressions in their bodies are checked
/// as code rather than rejected as declaration binders.
pub fn xa_chk_trait_args(args: Val, rem: Val) -> Val {
    if pairp(args).is_none() {
        rem
    } else {
        let it = head(args);
        if (pairp(it) &&
            symbolp(head(it)) &&
            al_truthy(&({
                let h = string_downcase(head(it).to_string());
                ((h == "def") || (h == "defun"))
            }))) {
            xa_chk_trait_args(tail(args), cons(cons(it, true), rem))
        } else {
            let _dok = xa_chk_decl_loop(vec![it]);
            xa_chk_trait_args(tail(args), rem)
        }
    }
}

/// Counts the `!`-prefixed effect parameters of one declaration's type-parameter list.
pub fn xa_gtyp_ev_neff(tps: Val, n: Val) -> Val {
    if pairp(tps).is_none() {
        n
    } else {
        xa_gtyp_ev_neff(tail(tps), if (stringp(head(tps)) && (head(tps).len() > 1) && (al_at(head(tps), 0) == 33)) {
            (n + 1)
        } else {
            n
        })
    }
}

/// Total effect parameters across every variance declaration: each changing fixpoint pass demotes at least one of
/// them, so this count plus one bounds `xa-gtyp-ev-fix` without ever truncating a converging iteration.
pub fn xa_gtyp_ev_nparams(decls: Val, n: Val) -> Val {
    if decls.is_none() {
        n
    } else {
        xa_gtyp_ev_nparams(tail(decls), xa_gtyp_ev_neff(nth(1, head(decls)), n))
    }
}

/// Folds one normalized operand base into the exactness class of an arithmetic or comparison call: `exact` while
/// every known operand is `i64`/`int`, `f64` while every one is `f64`, nil while none is known, and `bad` on a
/// `num` operand or an exact-with-float mix, both of which the runtime, `alien-verify` and Lean 4 reject.
pub fn xa_num_exact_join(acc: Val, t0: Val) -> Val {
    if al_eq(acc, sym("bad")) {
        sym("bad")
    } else if (t0 == "num") {
        sym("bad")
    } else if al_truthy(&(xa_str_in(t0, "i64", "i64b", "int"))) {
        if (acc.is_none() || al_eq(acc, sym("exact"))) {
            sym("exact")
        } else {
            sym("bad")
        }
    } else if (t0 == "f64") {
        if (acc.is_none() || al_eq(acc, sym("f64"))) {
            sym("f64")
        } else {
            sym("bad")
        }
    } else {
        acc
    }
}

/// The one diagnostic both passes raise when an arithmetic or comparison call mixes exactness.
pub fn xa_num_exact_err(fname: Val, hn: Val) -> Val {
    panic!("{}", concat("Type error in ", concat(fname, concat(": operands of ", concat(hn, " must be all exact integers or all f64")))));
}

/// Exactness class of a generic-pass builtin call's already-inferred argument types (a flow-refined rigid
/// parameter `("tp" a kind)` counts as its refined kind, so a `numberp`-refined `int` never mixes with `f64`).
pub fn xa_gtyp_num_fold(args: Val, subst: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let t0 = xa_gtyp_deref(head(args), subst);
        xa_gtyp_num_fold(tail(args), subst, xa_num_exact_join(acc, al_or(xa_gtyp_tp_ref_kind(t0), || t0)))
    }
}

/// Argument gate of the generic arithmetic and comparison builtins: the exactness rule, then the known-non-numeric
/// check (`=` keeps its gradual argument contract and is held only to exactness).
pub fn xa_gtyp_chk_num_ops(hn: Val, args: Val, state: Val, dyn_: Val) -> Val {
    let _x = if al_eq(xa_gtyp_num_fold(args, head(dyn_), None), sym("bad")) {
        xa_num_exact_err(state[0], hn)
    } else {
        true
    };
    if (hn == "=") {
        dyn_
    } else {
        xa_gtyp_chk_num_args(hn, args, state, dyn_)
    }
}

/// Exactness class of a Pass A builtin call's operands, read through the generic checker's base normalization.
pub fn xa_typ_num_fold(args: Val, env: Val, state: Val, acc: Val) -> Val {
    if pairp(args).is_none() {
        acc
    } else {
        xa_typ_num_fold(tail(args), env, state, xa_num_exact_join(acc, xa_gtyp_norm_base(xa_typ_infer_val(head(args), env, state))))
    }
}

/// Expected argument type at position `idx` of a builtin call, gated by the all-operand exactness rule of the
/// arithmetic and comparison builtins: at position 0 a `num` operand or an exact-with-float mix is rejected
/// before any single position is checked, because the runtime traps on both.
pub fn xa_typ_bi_argk(hn: Val, argc: Val, args: Val, idx: Val, env: Val, state: Val) -> Val {
    let _x = if ((idx == 0) &&
            al_truthy(&(xa_str_in(hn, "+", "-", "*", "/", "<", "<=", ">", ">=", "="))) &&
            al_eq(xa_typ_num_fold(args, env, state, None), sym("bad"))) {
        xa_num_exact_err(head(state), hn)
    } else {
        true
    };
    xa_typ_builtin_arg_type(hn, argc, idx)
}

/// Lowercase names of a symbol list, dropping every element that is not a symbol.
pub fn xa_tr_lows(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_tr_lows(tail(xs), (if symbolp(head(xs)) { cons(string_downcase(head(xs).to_string()), acc) } else { acc }))
    }
}

/// Constraint slot of a blanket-impl coherence record: one `("<tparam>" "<trait>" ...)` entry per constrained type
/// parameter, the shape `xal-xif-impl-constraints-p` validates (an unconstrained parameter contributes none). The walk
/// stops at `:where`: a constraint there names its trait first, and the impl's transported templates carry it.
pub fn xa_tr_bimpl_cons(xs: Val, acc: Val) -> Val {
    if (pairp(xs).is_none() || al_truthy(&(xa_tref_where_kw_p(head(xs))))) {
        reverse(acc)
    } else {
        let e = if (pairp(head(xs)) && al_truthy(&(xa_proper_list_p(head(xs))))) {
            xa_tr_lows(head(xs), None)
        } else {
            None
        };
        xa_tr_bimpl_cons(tail(xs), (if (xa_list_len(e) >= 2) { cons(e, acc) } else { acc }))
    }
}

/// Validates the optional constraint slot of a seeded `__xa_impl_meta` record, mirroring
/// `xal-xif-impl-constraints-p` in `tools/xa_xao_linker.aln` so both ends accept the same records.
pub fn xa_tr_valid_impl_cons_p(cs: Val) -> Val {
    if cs.is_none() {
        true
    } else if pairp(cs).is_none() {
        None
    } else if (pairp(head(cs)) &&
        al_truthy(&(xa_proper_list_p(head(cs)))) &&
        (xa_list_len(head(cs)) >= 2) &&
        al_truthy(&(xa_tr_valid_supers_p(head(cs))))) {
        xa_tr_valid_impl_cons_p(tail(cs))
    } else {
        None
    }
}

