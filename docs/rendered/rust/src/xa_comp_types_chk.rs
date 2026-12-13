// [Alien pure view (rust) | 103 fns, 0 structs | 0 effectful]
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

/// Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
/// `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
pub fn xa_gtyp_eval(expr: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    if expr.is_none() {
        xa_gtyp_cont("nil", env, kstk, state, dyn_)
    } else if f64p(expr) {
        xa_gtyp_cont("f64", env, kstk, state, dyn_)
    } else if numberp(expr) {
        xa_gtyp_cont(xa_gtyp_int_lit_type(expr), env, kstk, state, dyn_)
    } else if stringp(expr) {
        xa_gtyp_cont("str", env, kstk, state, dyn_)
    } else if symbolp(expr) {
        let sr = xa_gtyp_eval_sym(expr, env, state, dyn_);
        xa_gtyp_cont(head(sr), env, kstk, state, tail(sr))
    } else if pairp(expr).is_none() {
        xa_gtyp_cont(None, env, kstk, state, dyn_)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_gtyp_eval(hd, env, cons(vec![0, "", expr, None, args, env], kstk), state, dyn_)
        } else {
            let __xar_case_k = hd;
            if __xar_case_k == sym("quote") {
                let qr = xa_gtyp_quote_eval(head(args), None, dyn_);
                xa_gtyp_cont(head(qr), env, kstk, state, tail(qr))
            } else if __xar_case_k == sym("progn") || __xar_case_k == sym("with-arena") {
                if args.is_none() {
                    xa_gtyp_cont(None, env, kstk, state, dyn_)
                } else if tail(args).is_none() {
                    xa_gtyp_eval(head(args), env, kstk, state, dyn_)
                } else {
                    xa_gtyp_eval(head(args), env, cons(vec![4, xa_gtyp_push_pairs_env(tail(args), env), true, None], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
                let bnds = head(args);
                let body = tail(args);
                if body.is_none() {
                    xa_gtyp_cont(None, env, kstk, state, dyn_)
                } else {
                    let bprog = xa_mac_mk_progn(body);
                    if bnds.is_none() {
                        xa_gtyp_eval(bprog, env, kstk, state, dyn_)
                    } else {
                        let b0 = head(bnds);
                        let v0 = xa_mac_bnd_var(b0).to_string();
                        let r0 = nth(1, b0);
                        let bgid = tail(dyn_);
                        let fr = if al_eq(hd, sym("let*")) {
                            vec![3, v0, tail(bnds), bprog, env, bgid, r0]
                        } else {
                            vec![2, v0, tail(bnds), bprog, env, env, bgid, r0]
                        };
                        xa_gtyp_eval(r0, env, cons(fr, kstk), state, dyn_)
                    }
                }
            } else if __xar_case_k == sym("mv-let") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_gtyp_cont(None, env, kstk, state, dyn_)
                } else {
                    xa_gtyp_eval(nth(1, args), env, cons(vec![14, head(args), tail(tail(args)), env], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("lambda") {
                xa_gtyp_eval_lambda_arm(args, env, kstk, state, dyn_)
            } else if __xar_case_k == sym("values") {
                if args.is_none() {
                    xa_gtyp_cont(vec!["values", None], env, kstk, state, dyn_)
                } else if tail(args).is_none() {
                    xa_gtyp_eval(head(args), env, kstk, state, dyn_)
                } else {
                    xa_gtyp_eval(head(args), env, cons(vec![13, None, tail(args), env], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("future") {
                if pairp(args) {
                    let _wp = xa_gtyp_chk_worker_eff(
                        "future",
                        xa_gtyp_lam_eff_body(vec![head(args)], env, state, head(dyn_)),
                        state
                    );
                    xa_gtyp_eval(head(args), env, cons(vec![15, env], kstk), state, dyn_)
                } else {
                    xa_gtyp_cont("future", env, kstk, state, dyn_)
                }
            } else if __xar_case_k == sym("if") {
                if args.is_none() {
                    xa_gtyp_cont(None, env, kstk, state, dyn_)
                } else if (!pairp(tail(args))) {
                    xa_gtyp_eval(head(args), env, cons(vec![4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk), state, dyn_)
                } else if tail(tail(args)).is_none() {
                    xa_gtyp_eval(head(args), env, cons(vec![5, vec![head(args), head(tail(args)), None], env, true], kstk), state, dyn_)
                } else if (pairp(tail(tail(args))) && tail(tail(tail(args))).is_none()) {
                    xa_gtyp_eval(head(args), env, cons(vec![5, args, env, None], kstk), state, dyn_)
                } else {
                    xa_gtyp_eval(head(args), env, cons(vec![4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("cond") {
                xa_gtyp_eval_cond(args, env, None, "__err__", kstk, state, dyn_, None)
            } else if __xar_case_k == sym("case") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_gtyp_cont(None, env, kstk, state, dyn_)
                } else {
                    let scrut = head(args);
                    let _lchk = if (pairp(scrut) && (head(scrut) == sym("if"))) {
                        xa_mty_chk_legacy_case(scrut, tail(args), env, state, dyn_)
                    } else {
                        true
                    };
                    let hasdef = xa_gtyp_case_has_def_p(tail(args), None);
                    xa_gtyp_eval(scrut, env, cons(vec![8, scrut, tail(args), hasdef, env], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("and") {
                if args.is_none() {
                    xa_gtyp_cont("bool", env, kstk, state, dyn_)
                } else if tail(args).is_none() {
                    xa_gtyp_eval(head(args), env, cons(vec![9, env, None], kstk), state, dyn_)
                } else {
                    let _lchk = if (pairp(head(args)) &&
                            symbolp(head(head(args))) &&
                            (head(head(args)).to_string() == "__xa_plain_vec_p")) {
                        xa_mty_chk_legacy_and(expr, env, state, dyn_)
                    } else {
                        true
                    };
                    let items = xa_gtyp_short_circuit_items(args, true, env, state, dyn_, None);
                    xa_gtyp_eval(head(args), env, cons(vec![4, tail(items), true, vec![9, env, true]], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("or") {
                if args.is_none() {
                    xa_gtyp_cont("nil", env, kstk, state, dyn_)
                } else {
                    let items = xa_gtyp_short_circuit_items(args, None, env, state, dyn_, None);
                    xa_gtyp_eval(head(args), env, cons(vec![1, "__err__", tail(items), sym("or")], kstk), state, dyn_)
                }
            } else if __xar_case_k == sym("catch-return") || __xar_case_k == sym("return-val") {
                xa_gtyp_eval_escape(hd.to_string(), args, env, kstk, state, dyn_)
            } else {
                xa_gtyp_eval_else_arm(hd, args, expr, env, kstk, state, dyn_)
            }
        }
    }
}

/// `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
/// generic type), returns `bool` for `t`, and otherwise looks up a function reference.
// local
fn xa_gtyp_eval_sym(expr: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let nm = expr.to_string();
    let bh = xa_avl_get(nm, head(env));
    if (!bh.is_none()) {
        let typ = tail(bh);
        if typ.is_none() {
            cons(None, dyn_)
        } else {
            xa_gtyp_env_lookup_inst(typ, dyn_)
        }
    } else if al_eq(expr, true) {
        cons("bool", dyn_)
    } else {
        let _n = xa_nt_chk_pred_value(nm, state[3]);
        xa_gtyp_fn_ref_type(nm, state, dyn_)
    }
}

/// `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
/// `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
/// `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
// local
fn xa_gtyp_eval_lambda_arm(args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let lh = xa_parse_lambda_hdr(args);
    let rawps = nth(0, lh);
    let hasret = nth(2, lh);
    let rawret = nth(3, lh);
    let lbody = nth(4, lh);
    if lbody.is_none() {
        xa_gtyp_cont(vec!["fn", xa_gtyp_mk_nils(xa_list_len(rawps), None), None], env, kstk, state, dyn_)
    } else {
        let is_call_arg = (pairp(kstk) && ((head(kstk)[0] == 0) && ((!(head(kstk)[1] == "")) || pairp(head(kstk)[3]))));
        let al = xa_gtyp_alloc_lam_params(rawps, env, tail(dyn_), None, state, (!al_truthy(&(is_call_arg))));
        let nenv = nth(0, al);
        let puvs = nth(1, al);
        let dyn1 = cons(head(dyn_), nth(2, al));
        let leff = xa_gtyp_lam_eff_body(lbody, nenv, state, head(dyn1));
        if al_truthy(&(hasret)) {
            let _rv = xa_gtyp_validate_body_type(rawret, state);
            let declret = xa_gtyp_raw_eval(rawret, state[7], state[3], None);
            let dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, None), state, dyn1);
            let subst2 = head(dyn2);
            let rparams = xa_gtyp_resolve_list(puvs, subst2, None);
            let rret = xa_gtyp_resolve_eval(declret, subst2, None);
            let cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, cons(rret, rparams), subst2, None);
            xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), env, kstk, state, dyn2)
        } else {
            xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, cons(vec![6, env, puvs, leff], kstk), state, dyn1)
        }
    }
}

/// `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
/// (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
/// `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
/// keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
// local
fn xa_gtyp_eval_else_arm(hd: Val, args: Val, expr: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let hn = hd.to_string();
    if (hn == "__xa_vec_lit") {
        let qr = if al_truthy(&(xa_typ_nullary_adt_literal(args, state[0], state[3]))) {
            xa_gtyp_eval_vec("vec", args, vec!["i64"], state, dyn_)
        } else {
            xa_gtyp_quote_eval(expr, None, dyn_)
        };
        xa_gtyp_cont(head(qr), env, kstk, state, tail(qr))
    } else if (hn == "__xa_uniq") {
        xa_gtyp_eval_uniq(args, env, kstk, state, dyn_)
    } else if (hn == "__xa_while") {
        xa_gtyp_eval_discard_args(args, env, kstk, state, dyn_)
    } else if (hn == "__xa_setq") {
        if pairp(tail(args)) {
            xa_gtyp_eval(nth(1, args), env, kstk, state, dyn_)
        } else {
            xa_gtyp_cont(None, env, kstk, state, dyn_)
        }
    } else if (((hn == "xa-try") || (hn == "__xa_b_xa-try")) &&
        (xa_sb_has_p(hn, head(env))).is_none() &&
        (xa_sb_has_p(hn, state[1])).is_none() &&
        pairp(args) &&
        tail(args).is_none() &&
        pairp(head(args)) &&
        symbolp(head(head(args))) &&
        (head(head(args)).to_string() == "lambda")) {
        let lps = (if pairp(tail(head(args))) { nth(1, head(args)) } else { None });
        if pairp(lps) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": xa-try expects a 0-argument thunk, got ", concat(xa_list_len(lps).to_string(), "-arg lambda")))));
        } else {
            xa_gtyp_eval(head(args), env, cons(vec![12, "vec", env, "xa-try"], kstk), state, dyn_)
        }
    } else if args.is_none() {
        xa_gtyp_apply_call(hn, None, None, env, kstk, state, dyn_)
    } else if state[8].is_none() {
        xa_gtyp_eval_fold_atoms(hn, args, env, kstk, state, dyn_)
    } else {
        xa_gtyp_eval(head(args), env, cons(vec![0, hn, args, None, tail(args), env], kstk), state, dyn_)
    }
}

/// Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
/// continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
/// fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
// local
fn xa_gtyp_eval_fold_atoms(hn: Val, args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let lex = head(env);
    let a0 = head(args);
    let r1 = tail(args);
    let v0 = xa_gtyp_try_atom_val(a0, lex);
    if v0.is_none() {
        xa_gtyp_eval(a0, env, cons(vec![0, hn, args, None, r1, env], kstk), state, dyn_)
    } else if r1.is_none() {
        xa_gtyp_apply_call(hn, args, vec![tail(v0)], env, kstk, state, dyn_)
    } else {
        let a1 = head(r1);
        let r2 = tail(r1);
        let v1 = xa_gtyp_try_atom_val(a1, lex);
        if v1.is_none() {
            xa_gtyp_eval(a1, env, cons(vec![0, hn, args, vec![tail(v0)], r2, env], kstk), state, dyn_)
        } else if r2.is_none() {
            xa_gtyp_apply_call(hn, args, vec![tail(v0), tail(v1)], env, kstk, state, dyn_)
        } else {
            let a2 = head(r2);
            let r3 = tail(r2);
            let v2 = xa_gtyp_try_atom_val(a2, lex);
            if v2.is_none() {
                xa_gtyp_eval(a2, env, cons(vec![0, hn, args, vec![tail(v1), tail(v0)], r3, env], kstk), state, dyn_)
            } else if r3.is_none() {
                xa_gtyp_apply_call(hn, args, vec![tail(v0), tail(v1), tail(v2)], env, kstk, state, dyn_)
            } else {
                xa_gtyp_eval(head(r3), env, cons(vec![0, hn, args, vec![tail(v2), tail(v1), tail(v0)], tail(r3), env], kstk), state, dyn_)
            }
        }
    }
}

/// Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
/// arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
pub fn xa_gtyp_cont(val: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let wlim = state[8];
    xa_gtyp_cont_at(val, env, kstk, state, (if wlim.is_none() { dyn_ } else { xa_gtyp_charge(val, wlim, dyn_) }))
}

/// Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
/// kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
/// `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
pub fn xa_gtyp_cont_at(val: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    if kstk.is_none() {
        cons(val, dyn_)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = fr[0];
        match kind {
            0 => {
                let done = fr[3];
                let todo = fr[4];
                let oenv = fr[5];
                let hn = fr[1];
                let args_orig = fr[2];
                if todo.is_none() {
                    let vals = (if done.is_none() { vec![val] } else { (if tail(done).is_none() { vec![head(done), val] } else { xa_rev_prepend(done, vec![val]) }) });
                    xa_gtyp_apply_call(hn, args_orig, vals, oenv, rem, state, dyn_)
                } else {
                    xa_gtyp_eval(head(todo), oenv, cons(vec![0, hn, args_orig, cons(val, done), tail(todo), oenv], rem), state, dyn_)
                }
            }
            1 => {
                xa_gtyp_cont_at_1(val, env, fr, rem, state, dyn_)
            }
            2 => {
                xa_gtyp_cont_at_2(val, fr, rem, state, dyn_)
            }
            3 => {
                xa_gtyp_cont_at_3(val, fr, rem, state, dyn_)
            }
            4 => {
                let todo = fr[1];
                let keep = fr[2];
                let after = fr[3];
                if todo.is_none() {
                    if (!after.is_none()) {
                        xa_gtyp_cont(val, env, cons(after, rem), state, dyn_)
                    } else {
                        xa_gtyp_cont((if al_truthy(&(keep)) { val } else { None }), env, rem, state, dyn_)
                    }
                } else {
                    let nx = head(todo);
                    if (tail(todo).is_none() && al_truthy(&(keep)) && after.is_none()) {
                        xa_gtyp_eval(head(nx), tail(nx), rem, state, dyn_)
                    } else {
                        xa_gtyp_eval(head(nx), tail(nx), cons(vec![4, tail(todo), keep, after], rem), state, dyn_)
                    }
                }
            }
            5 => {
                let args = fr[1];
                let oenv = fr[2];
                let snil = fr[3];
                let c0 = head(args);
                let e1 = nth(1, args);
                let e2 = nth(2, args);
                let yes = xa_gtyp_f64_test_env(c0, true, oenv, state, head(dyn_));
                let no = xa_gtyp_f64_test_env(c0, None, oenv, state, head(dyn_));
                let tenv = (if al_truthy(&(yes)) { xa_gtyp_if_then_env(c0, tail(yes), state, dyn_) } else { None });
                let eenv = (if al_truthy(&(no)) { xa_gtyp_if_else_env(c0, tail(no), state, dyn_) } else { None });
                if yes.is_none() {
                    if al_truthy(&(no)) {
                        xa_gtyp_eval(e2, eenv, rem, state, dyn_)
                    } else {
                        xa_gtyp_cont("__err__", env, rem, state, dyn_)
                    }
                } else if no.is_none() {
                    xa_gtyp_eval(e1, tenv, rem, state, dyn_)
                } else {
                    xa_gtyp_eval(e1, tenv, cons(
                        vec![1, "__err__", vec![cons(e2, eenv)], (if al_truthy(&(snil)) { sym("if2") } else { true })],
                        rem
                    ), state, dyn_)
                }
            }
            6 => {
                let oenv = fr[1];
                let puvs = fr[2];
                let leff = fr[3];
                let subst = head(dyn_);
                let rparams = xa_gtyp_resolve_list(puvs, subst, None);
                let rret = (if (val == "__err__") { None } else { xa_gtyp_resolve_eval(val, subst, None) });
                let cparams = xa_gtyp_clean_orphan_uvs(puvs, rparams, cons(rret, rparams), subst, None);
                xa_gtyp_cont(xa_gtyp_mk_fn(cparams, rret, leff), oenv, rem, state, dyn_)
            }
            7 => {
                xa_gtyp_cont_at_7(val, fr, rem, state, dyn_)
            }
            8 => {
                let scrut = fr[1];
                let cls = fr[2];
                let hasdef = xa_sym_case_chk_eval(scrut, xa_gtyp_deref(val, head(dyn_)), cls, fr[3], state[6]);
                let oenv = fr[4];
                let arms = xa_gtyp_push_case_items(scrut, cls, oenv, state, dyn_, None);
                if arms.is_none() {
                    xa_gtyp_cont(None, oenv, rem, state, dyn_)
                } else {
                    let a0 = head(arms);
                    xa_gtyp_eval(head(a0), tail(a0), cons(vec![1, "__err__", tail(arms), hasdef], rem), state, dyn_)
                }
            }
            10 => {
                let vnm = fr[1];
                let vexp = fr[2];
                let oenv = fr[3];
                let _bc = if (val == "__err__") {
                    true
                } else {
                    xa_gtrec_chk_binder_cast(val, vexp, head(dyn_), "setq")
                };
                if ((val == "__err__") || (val.is_none() && (xa_gtyp_eff_cast_bad_p(vexp, head(dyn_))).is_none())) {
                    xa_gtyp_cont(val, oenv, rem, state, dyn_)
                } else {
                    let ur = xa_gtyp_compat_one(val, vexp, dyn_);
                    if al_truthy(&(head(ur))) {
                        xa_gtyp_cont(val, oenv, rem, state, tail(ur))
                    } else {
                        panic!("{}", concat("Type error in ", concat(state[0], concat(": setq ", concat(vnm, concat(" expected ", concat(xa_gtyp_fmt_eval(vexp, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(val, head(dyn_), None)))))))));
                    }
                }
            }
            11 => {
                xa_gtyp_cont_at_11(val, fr, rem, state, dyn_)
            }
            12 => {
                xa_gtyp_cont_at_12(val, fr, rem, state, dyn_)
            }
            13 => {
                let ndone = cons(xa_gtyp_primary_type(val, head(dyn_)), fr[1]);
                let todo = fr[2];
                let oenv = fr[3];
                if todo.is_none() {
                    xa_gtyp_cont(vec!["values", reverse(ndone)], oenv, rem, state, dyn_)
                } else {
                    xa_gtyp_eval(head(todo), oenv, cons(vec![13, ndone, tail(todo), oenv], rem), state, dyn_)
                }
            }
            14 => {
                let vars = fr[1];
                let body = fr[2];
                let oenv = fr[3];
                let br = xa_gtyp_bind_mvlet(vars, val, oenv, state, dyn_);
                let nenv = head(br);
                let dyn1 = tail(br);
                if body.is_none() {
                    xa_gtyp_cont(None, oenv, rem, state, dyn1)
                } else {
                    xa_gtyp_eval(xa_mac_mk_progn(body), nenv, rem, state, dyn1)
                }
            }
            15 => {
                xa_gtyp_cont(vec!["g", "future", vec![xa_gtyp_primary_type(val, head(dyn_))]], fr[1], rem, state, dyn_)
            }
            _ => {
                let dval = xa_gtyp_deref_raw(val, head(dyn_));
                let multi = fr[2];
                if ((dval == "bool") || (dval == "nil")) {
                    xa_gtyp_cont("bool", fr[1], rem, state, dyn_)
                } else if (al_truthy(&(multi)) && al_truthy(&(xa_gtyp_ea_p(dval)))) {
                    xa_gtyp_cont(vec!["ea"], fr[1], rem, state, dyn_)
                } else if (al_truthy(&(multi)) && al_truthy(&(xa_gtyp_ja_p(dval)))) {
                    xa_gtyp_cont(xa_gtyp_mk_ja(vec![dval, "nil"]), fr[1], rem, state, dyn_)
                } else if (al_truthy(&(multi)) && (!dval.is_none()) && (!(dval == "__err__"))) {
                    xa_gtyp_cont(xa_gtyp_mk_opt_k(dval, true), fr[1], rem, state, dyn_)
                } else {
                    xa_gtyp_cont((if al_truthy(&(multi)) { None } else { val }), fr[1], rem, state, dyn_)
                }
            }
        }
    }
}

/// `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
/// strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
/// `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
// local
fn xa_gtyp_cont_at_1(val: Val, env: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let todo = fr[2];
    let keep = fr[3];
    let jval = if (al_eq(keep, sym("or")) && (!todo.is_none())) {
        {
            let dv = xa_gtyp_deref_raw(val, head(dyn_));
            if (dv == "nil") {
                "__err__"
            } else if al_truthy(&(xa_gtyp_ja_p(dv))) {
                xa_gtyp_ja_strip_nil(dv)
            } else if (pairp(dv) && (head(dv) == "?")) {
                nth(1, dv)
            } else {
                val
            }
        }
    } else {
        val
    };
    let strict_p = al_or(state[10], || (al_eq(keep, sym("if2")) || (al_eq(keep, sym("or")) && todo.is_none())));
    let jr = xa_gtyp_join2_strict(fr[1], jval, dyn_, strict_p);
    let nacc = head(jr);
    let dyn1 = tail(jr);
    if todo.is_none() {
        xa_gtyp_cont(if al_truthy(&(keep)) {
            (if nacc.is_none() { None } else { nacc })
        } else {
            xa_gtyp_join_nonexh(nacc, head(dyn1))
        }, env, rem, state, dyn1)
    } else {
        let nx = head(todo);
        xa_gtyp_eval(head(nx), tail(nx), cons(vec![1, nacc, tail(todo), keep], rem), state, dyn1)
    }
}

/// `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
/// via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
// local
fn xa_gtyp_cont_at_2(val: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let vn = fr[1];
    let btodo = fr[2];
    let bprog = fr[3];
    let oenv = fr[4];
    let cenv = fr[5];
    let bgid = fr[6];
    let rhs0 = fr[7];
    let mset = state[4];
    let pval = xa_gtyp_primary_type(val, head(dyn_));
    let btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, head(dyn_), state);
    let nenv = xa_vlu_env_bind_len(
        vn,
        rhs0,
        oenv,
        mset,
        state,
        head(dyn_),
        xa_gtyp_env_put_alias(vn, btyp, rhs0, oenv, mset, cenv)
    );
    if btodo.is_none() {
        xa_gtyp_eval(bprog, nenv, rem, state, dyn_)
    } else {
        let bn = head(btodo);
        let nvn = xa_mac_bnd_var(bn).to_string();
        let nrhs = nth(1, bn);
        xa_gtyp_eval(nrhs, oenv, cons(vec![2, nvn, tail(btodo), bprog, oenv, nenv, tail(dyn_), nrhs], rem), state, dyn_)
    }
}

/// `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`.
// local
fn xa_gtyp_cont_at_3(val: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let vn = fr[1];
    let btodo = fr[2];
    let bprog = fr[3];
    let cenv = fr[4];
    let bgid = fr[5];
    let rhs0 = fr[6];
    let mset = state[4];
    let pval = xa_gtyp_primary_type(val, head(dyn_));
    let btyp = xa_gtyp_bind_val_type(vn, pval, bgid, mset, head(dyn_), state);
    let nenv = xa_vlu_env_bind_len(
        vn,
        rhs0,
        cenv,
        mset,
        state,
        head(dyn_),
        xa_gtyp_env_put_alias(vn, btyp, rhs0, cenv, mset, cenv)
    );
    if btodo.is_none() {
        xa_gtyp_eval(bprog, nenv, rem, state, dyn_)
    } else {
        let bn = head(btodo);
        let nvn = xa_mac_bnd_var(bn).to_string();
        let nrhs = nth(1, bn);
        xa_gtyp_eval(nrhs, nenv, cons(vec![3, nvn, tail(btodo), bprog, nenv, tail(dyn_), nrhs], rem), state, dyn_)
    }
}

/// `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
/// join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
/// finalizes via `xa-gtyp-join-cond-arms`.
// local
fn xa_gtyp_cont_at_7(val: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let cls = fr[1];
    let oenv = fr[2];
    let arms = fr[3];
    let oexh = fr[4];
    let tacc = fr[5];
    let cl = head(cls);
    let test = head(cl);
    let isdef = xa_typ_cond_catch_all_p(test, head(oenv), state[1]);
    let branch = xa_gtyp_f64_test_env(test, true, oenv, state, head(dyn_));
    let next = xa_gtyp_f64_test_env(test, None, oenv, state, head(dyn_));
    let tenv = (if al_truthy(&(branch)) { xa_gtyp_if_then_env(test, tail(branch), state, dyn_) } else { None });
    let eenv = (if al_truthy(&(next)) { xa_gtyp_if_else_env(test, tail(next), state, dyn_) } else { None });
    let tonly = (if al_truthy(&(branch)) { tail(cl).is_none() } else { None });
    let narms = if (al_truthy(&(branch)) && (!al_truthy(&(tonly)))) {
        cons(cons(xa_mac_mk_progn(tail(cl)), tenv), arms)
    } else {
        arms
    };
    let strict_p = state[10];
    let dt = xa_gtyp_deref_raw(xa_gtyp_primary_type(val, head(dyn_)), head(dyn_));
    let vt0 = (if al_truthy(&(isdef)) { "bool" } else { (if al_truthy(&(xa_gtyp_ja_p(dt))) { xa_gtyp_ja_strip_nil(dt) } else { (if (pairp(dt) && (head(dt) == "?") && pairp(tail(dt))) { xa_gtyp_deref_raw(nth(1, dt), head(dyn_)) } else { dt }) }) });
    let jr = if (tonly.is_none() || ((!al_truthy(&(isdef))) && (vt0 == "nil"))) {
        cons(tacc, dyn_)
    } else {
        xa_gtyp_join2_strict(tacc, vt0, dyn_, strict_p)
    };
    let ntacc = head(jr);
    let dyn1 = tail(jr);
    let closed = (if next.is_none() { true } else { isdef });
    let exh = if al_truthy(&(oexh)) {
        oexh
    } else {
        xa_gtyp_cond_local_never_nil_p(test, oenv, state, head(dyn1))
    };
    if (al_truthy(&(closed)) || tail(cls).is_none()) {
        xa_gtyp_join_cond_arms(
            narms,
            ntacc,
            (if al_truthy(&(closed)) { closed } else { exh }),
            oenv,
            rem,
            state,
            dyn1
        )
    } else {
        xa_gtyp_eval_cond(tail(cls), eenv, narms, ntacc, rem, state, dyn1, exh)
    }
}

/// `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
/// fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
// local
fn xa_gtyp_cont_at_11(val: Val, fr: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let declt = fr[1];
    let oenv = fr[2];
    let cval = xa_gtyp_primary_type(val, head(dyn_));
    if (declt.is_none() || al_truthy(&(xa_gtyp_ea_p(declt)))) {
        xa_gtyp_cont(if (al_truthy(&(xa_gtyp_ea_p(declt))) && (xa_gtyp_deref_raw(cval, head(dyn_))).is_none()) {
            declt
        } else {
            cval
        }, oenv, rem, state, dyn_)
    } else if (cval == "__err__") {
        xa_gtyp_cont(declt, oenv, rem, state, dyn_)
    } else {
        let _bc = xa_gtrec_chk_binder_cast(cval, declt, head(dyn_), "let binder");
        let _nt = xa_nt_gchk_refined(cval, declt, state, dyn_);
        let ur0 = xa_gtyp_compat_one(cval, declt, dyn_);
        let ur = if al_truthy(&(head(ur0))) {
            ur0
        } else {
            xa_gtyp_lit_fit(fr[3], cval, declt, oenv, state, dyn_)
        };
        if al_truthy(&(head(ur))) {
            let dyn1 = tail(ur);
            xa_gtyp_cont(if (stringp(declt) && al_truthy(&(xa_gtyp_eff_erase_bad_p(cval, head(dyn1))))) {
                xa_gtyp_resolve_eval(cval, head(dyn1), None)
            } else {
                xa_gtyp_resolve_eval(declt, head(dyn1), None)
            }, oenv, rem, state, dyn1)
        } else {
            let da = xa_gtyp_deref(cval, head(dyn_));
            let dk = xa_gtyp_deref(declt, head(dyn_));
            if (pairp(da) &&
                (head(da) == "fn") &&
                pairp(dk) &&
                (head(dk) == "fn") &&
                (xa_list_len(nth(1, da)) == xa_list_len(nth(1, dk))) &&
                (!(al_truthy(&(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk))))))) {
                panic!("{}", concat("Capability error in ", concat(state[0], concat(": function effect ", concat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)), concat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk))))))));
            } else {
                let _w = xa_gtrec_raise_why(state, cval, declt, head(dyn_));
                panic!("{}", concat("Type error in ", concat(state[0], concat(": let binding expected ", concat(xa_gtyp_fmt_eval(declt, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(cval, head(dyn_), None)))))));
            }
        }
    }
}

/// Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
/// supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
pub fn xa_gtyp_chk_ret(expr: Val, env: Val, exp: Val, state: Val, dyn_: Val) -> Val {
    let er = xa_gtyp_eval(expr, env, None, state, dyn_);
    let tr = head(er);
    let dyn1 = tail(er);
    let _nt = xa_nt_gchk_refined(tr, exp, state, dyn1);
    if ((exp.is_none() || al_truthy(&(xa_gtyp_ea_p(exp)))) &&
        (xa_gtyp_eff_claim_neg_p(tr, head(dyn1))).is_none()) {
        dyn1
    } else {
        let dtr = xa_gtyp_deref(tr, head(dyn1));
        let dexp = xa_gtyp_deref(exp, head(dyn1));
        let strict_p = state[10];
        let chk_tr = if (strict_p.is_none() &&
                pairp(dtr) &&
                (head(dtr) == "values") &&
                (xa_nth_safe(2, dtr)).is_none() &&
                (!(pairp(dexp) && (head(dexp) == "values")))) {
            (if pairp(nth(1, dtr)) { head(nth(1, dtr)) } else { "nil" })
        } else {
            tr
        };
        let ur0 = xa_gtyp_compat_one(chk_tr, exp, dyn1);
        let ur = if al_truthy(&(head(ur0))) {
            ur0
        } else {
            xa_gtyp_lit_fit(expr, chk_tr, exp, env, state, dyn1)
        };
        if al_truthy(&(head(ur))) {
            tail(ur)
        } else if (pairp(dtr) &&
            (head(dtr) == "fn") &&
            pairp(dexp) &&
            (head(dexp) == "fn") &&
            (xa_list_len(nth(1, dtr)) == xa_list_len(nth(1, dexp))) &&
            (!(al_truthy(&(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(dtr), xa_gtyp_fn_eff(dexp))))))) {
            panic!("{}", concat("Capability error in ", concat(state[0], concat(": function effect ", concat(xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dtr)), concat(" exceeds expected ", xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dexp))))))));
        } else {
            let _w = xa_gtrec_raise_why(state, tr, exp, head(dyn1));
            panic!("{}", concat("Type error in ", concat(state[0], concat(": return expected ", concat(xa_gtyp_fmt_eval(exp, head(dyn1), None), concat(", got ", xa_gtyp_fmt_eval(tr, head(dyn1), None)))))));
        }
    }
}

/// Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
/// variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
pub fn xa_gtyp_chk_push_seq(exprs: Val, env: Val, exp: Val, stk: Val) -> Val {
    if exprs.is_none() {
        stk
    } else if tail(exprs).is_none() {
        cons(vec![head(exprs), env, exp], stk)
    } else if symbolp(head(exprs)) {
        xa_gtyp_chk_push_seq(tail(exprs), env, exp, stk)
    } else {
        xa_gtyp_chk_push_seq(tail(exprs), env, exp, cons(vec![head(exprs), env, None], stk))
    }
}

/// Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types.
pub fn xa_gtyp_chk_let_bnds(bnds: Val, isstar: Val, oenv: Val, cenv: Val, state: Val, dyn_: Val) -> Val {
    if bnds.is_none() {
        cons(cenv, dyn_)
    } else {
        let b = head(bnds);
        let vn = xa_mac_bnd_var(b).to_string();
        let evalenv = (if al_truthy(&(isstar)) { cenv } else { oenv });
        let bgid = tail(dyn_);
        let er = xa_gtyp_eval(nth(1, b), evalenv, None, state, dyn_);
        let tb = xa_gtyp_primary_type(head(er), head(tail(er)));
        let dyn1 = tail(er);
        let tbind = xa_gtyp_bind_val_type(vn, tb, bgid, state[4], head(dyn1), state);
        let nenv = xa_vlu_env_bind_len(
            vn,
            nth(1, b),
            evalenv,
            state[4],
            state,
            head(dyn1),
            xa_gtyp_env_put_alias(vn, tbind, nth(1, b), evalenv, state[4], cenv)
        );
        xa_gtyp_chk_let_bnds(tail(bnds), isstar, oenv, nenv, state, dyn1)
    }
}

/// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
/// test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
/// returns as a refined newtype); a `nil`-typed test never takes the clause.
pub fn xa_gtyp_chk_test_only(tt: Val, exp: Val, state: Val, dyn_: Val) -> Val {
    let dt = xa_gtyp_deref(xa_gtyp_primary_type(tt, head(dyn_)), head(dyn_));
    if (exp.is_none() || (dt == "nil") || (dt == "__err__")) {
        dyn_
    } else {
        let vt = if (pairp(dt) && (head(dt) == "?") && pairp(tail(dt))) {
            xa_gtyp_deref(nth(1, dt), head(dyn_))
        } else {
            dt
        };
        let _nt = (if (vt == "nil") { true } else { xa_nt_gchk_refined(vt, exp, state, dyn_) });
        let ur = (if (vt == "nil") { cons(true, dyn_) } else { xa_gtyp_compat_one(vt, exp, dyn_) });
        if al_truthy(&(head(ur))) {
            tail(ur)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": return expected ", concat(xa_gtyp_fmt_eval(exp, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(vt, head(dyn_), None)))))));
        }
    }
}

/// Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
/// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
pub fn xa_gtyp_chk_cond_cls(cls: Val, env: Val, exp: Val, state: Val, dyn_: Val, stk: Val, exh: Val) -> Val {
    if cls.is_none() {
        cons(
            dyn_,
            (if (al_truthy(&(exh)) || exp.is_none()) { stk } else { cons(vec![None, env, exp], stk) })
        )
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_gtyp_chk_cond_cls(tail(cls), env, exp, state, dyn_, stk, exh)
        } else {
            let test = head(cl);
            let er = xa_gtyp_eval(test, env, None, state, dyn_);
            let dyn0 = tail(er);
            let isdef = xa_typ_cond_catch_all_p(test, head(env), state[1]);
            let branch = xa_gtyp_f64_test_env(test, true, env, state, head(dyn0));
            let next = xa_gtyp_f64_test_env(test, None, env, state, head(dyn0));
            let tenv = (if al_truthy(&(branch)) { xa_gtyp_if_then_env(test, tail(branch), state, dyn0) } else { None });
            let eenv = (if al_truthy(&(next)) { xa_gtyp_if_else_env(test, tail(next), state, dyn0) } else { None });
            let tonly = (if al_truthy(&(branch)) { tail(cl).is_none() } else { None });
            let dyn1 = if al_truthy(&(tonly)) {
                xa_gtyp_chk_test_only((if al_truthy(&(isdef)) { "bool" } else { head(er) }), exp, state, dyn0)
            } else {
                dyn0
            };
            let s1 = if (al_truthy(&(branch)) && (!al_truthy(&(tonly)))) {
                xa_gtyp_chk_push_seq(tail(cl), tenv, exp, stk)
            } else {
                stk
            };
            if (next.is_none() || al_truthy(&(isdef))) {
                cons(dyn1, s1)
            } else {
                xa_gtyp_chk_cond_cls(tail(cls), eenv, exp, state, dyn1, s1, if al_truthy(&(exh)) {
                    exh
                } else {
                    xa_gtyp_cond_local_never_nil_p(test, env, state, head(dyn1))
                })
            }
        }
    }
}

/// Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks.
pub fn xa_gtyp_chk_push_tuple_elems(args: Val, es: Val, env: Val, stk: Val) -> Val {
    if (args.is_none() || es.is_none()) {
        stk
    } else {
        xa_gtyp_chk_push_tuple_elems(tail(args), tail(es), env, cons(vec![head(args), env, head(es)], stk))
    }
}

/// Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
/// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
pub fn xa_gtyp_chk_case_cls(scrut: Val, cls: Val, hasdef: Val, env: Val, exp: Val, state: Val, dyn_: Val, stk: Val) -> Val {
    if cls.is_none() {
        if (al_truthy(&(hasdef)) || exp.is_none()) {
            stk
        } else {
            cons(vec![None, env, exp], stk)
        }
    } else {
        let cl = head(cls);
        if pairp(cl).is_none() {
            xa_gtyp_chk_case_cls(scrut, tail(cls), hasdef, env, exp, state, dyn_, stk)
        } else {
            let nd = if al_truthy(&(hasdef)) {
                hasdef
            } else {
                (if pairp(tail(cl)) { xa_case_is_def_head_p(head(cl)) } else { None })
            };
            let aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn_);
            let s1 = if tail(cl).is_none() {
                (if exp.is_none() { stk } else { cons(vec![None, aenv, exp], stk) })
            } else {
                xa_gtyp_chk_push_seq(tail(cl), aenv, exp, stk)
            };
            xa_gtyp_chk_case_cls(scrut, tail(cls), nd, env, exp, state, dyn_, s1)
        }
    }
}

/// Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`).
pub fn xa_gtyp_chk_push_any_list(xs: Val, env: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_gtyp_chk_push_any_list(tail(xs), env, cons(vec![head(xs), env, None], stk))
    }
}

/// Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
/// `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
pub fn xa_gtyp_chk_loop(stk: Val, state: Val, dyn_: Val) -> Val {
    if stk.is_none() {
        dyn_
    } else {
        let item = head(stk);
        let rem = tail(stk);
        let expr = head(item);
        let env = nth(1, item);
        let exp = nth(2, item);
        if pairp(expr).is_none() {
            if (exp.is_none() && state[8].is_none() && symbolp(expr).is_none()) {
                xa_gtyp_chk_loop(rem, state, dyn_)
            } else {
                xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
            }
        } else {
            let hd = head(expr);
            let args = tail(expr);
            if symbolp(hd).is_none() {
                xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
            } else {
                let __xar_case_k = hd;
                if __xar_case_k == sym("quote") {
                    if (exp.is_none() && state[8].is_none()) {
                        xa_gtyp_chk_loop(rem, state, dyn_)
                    } else {
                        xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                    }
                } else if __xar_case_k == sym("lambda") {
                    let cl = xa_gtyp_chk_lambda_arm(args, expr, env, exp, rem, state, dyn_);
                    xa_gtyp_chk_loop(head(cl), state, tail(cl))
                } else if __xar_case_k == sym("vec") {
                    let cv = xa_gtyp_chk_vec_arm(args, expr, env, exp, rem, state, dyn_);
                    xa_gtyp_chk_loop(head(cv), state, tail(cv))
                } else if __xar_case_k == sym("list") {
                    if (exp.is_none() &&
                        state[8].is_none() &&
                        state[10].is_none() &&
                        (xa_avl_get("list", head(env))).is_none() &&
                        (xa_sb_get("list", state[1])).is_none()) {
                        xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn_)
                    } else {
                        xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                    }
                } else if __xar_case_k == sym("cons") {
                    if (exp.is_none() &&
                        state[8].is_none() &&
                        state[10].is_none() &&
                        pairp(args) &&
                        pairp(tail(args)) &&
                        tail(tail(args)).is_none() &&
                        (xa_avl_get("cons", head(env))).is_none() &&
                        (xa_sb_get("cons", state[1])).is_none()) {
                        xa_gtyp_chk_loop(cons(vec![head(args), env, None], cons(vec![nth(1, args), env, None], rem)), state, dyn_)
                    } else {
                        xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                    }
                } else if __xar_case_k == sym("values") {
                    if (exp.is_none() && state[8].is_none() && state[10].is_none()) {
                        xa_gtyp_chk_loop(xa_gtyp_chk_push_any_list(args, env, rem), state, dyn_)
                    } else {
                        let dexp = (if exp.is_none() { None } else { xa_gtyp_deref(exp, head(dyn_)) });
                        if (pairp(dexp) && (head(dexp) == "values") && (xa_list_len(args) == xa_list_len(nth(1, dexp)))) {
                            xa_gtyp_chk_loop(xa_gtyp_chk_push_tuple_elems(args, nth(1, dexp), env, rem), state, dyn_)
                        } else {
                            xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                        }
                    }
                } else if __xar_case_k == sym("error") {
                    if ((xa_sb_has_p("error", head(env))).is_none() && (xa_sb_get("error", state[1])).is_none()) {
                        xa_gtyp_chk_loop(rem, state, tail(xa_gtyp_eval(expr, env, None, state, dyn_)))
                    } else {
                        xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                    }
                } else if __xar_case_k == sym("progn") || __xar_case_k == sym("with-arena") {
                    xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp, rem), state, dyn_)
                } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
                    let lr = xa_gtyp_chk_let_bnds(head(args), al_eq(hd, sym("let*")), env, env, state, dyn_);
                    xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tail(args), head(lr), exp, rem), state, tail(lr))
                } else if __xar_case_k == sym("mv-let") {
                    let pr = xa_gtyp_eval(nth(1, args), env, None, state, dyn_);
                    let br = xa_gtyp_bind_mvlet(head(args), head(pr), env, state, tail(pr));
                    xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tail(tail(args)), head(br), exp, rem), state, tail(br))
                } else if __xar_case_k == sym("if") {
                    let ci = xa_gtyp_chk_if_arm(args, env, exp, rem, state, dyn_);
                    xa_gtyp_chk_loop(head(ci), state, tail(ci))
                } else if __xar_case_k == sym("cond") {
                    let cr = xa_gtyp_chk_cond_cls(args, env, exp, state, dyn_, rem, None);
                    xa_gtyp_chk_loop(tail(cr), state, head(cr))
                } else if __xar_case_k == sym("case") {
                    let _lchk = if (pairp(args) && pairp(tail(args)) && pairp(head(args)) && (head(head(args)) == sym("if"))) {
                        xa_mty_chk_legacy_case(head(args), tail(args), env, state, dyn_)
                    } else {
                        true
                    };
                    let sr = (if pairp(args) { xa_gtyp_eval(head(args), env, None, state, dyn_) } else { cons(None, dyn_) });
                    let dyn1 = tail(sr);
                    let s1 = (if pairp(tail(args)) { xa_gtyp_chk_case_cls(head(args), tail(args), xa_sym_case_chk_gen(head(args), xa_gtyp_deref(head(sr), head(dyn1)), tail(args), None), env, exp, state, dyn1, rem) } else { (if exp.is_none() { rem } else { cons(vec![None, env, exp], rem) }) });
                    xa_gtyp_chk_loop(s1, state, dyn1)
                } else if __xar_case_k == sym("or") || __xar_case_k == sym("and") {
                    if (pairp(args) &&
                        (al_eq(hd, sym("or")) || tail(args).is_none()) &&
                        al_truthy(&(xa_gtyp_fn_exp_p(exp, dyn_)))) {
                        if al_eq(hd, sym("or")) {
                            xa_gtyp_chk_loop(xa_gtyp_chk_push_all(args, env, exp, rem), state, dyn_)
                        } else {
                            xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(args, env, exp, rem), state, dyn_)
                        }
                    } else {
                        xa_gtyp_chk_loop(rem, state, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
                    }
                } else {
                    let ce = xa_gtyp_chk_else_arm(hd, args, expr, env, exp, rem, state, dyn_);
                    xa_gtyp_chk_loop(head(ce), state, tail(ce))
                }
            }
        }
    }
}

/// `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
/// declared return and effect (`!e <= expected`), and queues the body under the expected return type.
// local
fn xa_gtyp_chk_lambda_arm(args: Val, expr: Val, env: Val, exp: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let dexp = xa_gtyp_unwrap_opt(exp, head(dyn_));
    if (pairp(dexp) && (head(dexp) == "fn") && pairp(args)) {
        let lh = xa_parse_lambda_hdr(args);
        let rawps = nth(0, lh);
        let hasret = nth(2, lh);
        let rawret = nth(3, lh);
        let lbody = nth(4, lh);
        let fps = nth(1, dexp);
        let fret = nth(2, dexp);
        let deff = xa_gtyp_fn_eff(dexp);
        if (!(xa_list_len(rawps) == xa_list_len(fps))) {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": return expected ", concat(xa_gtyp_fmt_eval(dexp, head(dyn_), None), concat(", got ", concat(xa_list_len(rawps).to_string(), "-arg lambda")))))));
        } else {
            let br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn_);
            let nenv = head(br);
            let dyn0 = tail(br);
            let leff = xa_gtyp_lam_eff_body(lbody, nenv, state, head(dyn0));
            let _efchk = if ((!deff.is_none()) && (!(al_truthy(&(xa_gtyp_eff_sub_p(leff, deff)))))) {
                panic!("{}", concat("Capability error in ", concat(state[0], concat(": function effect ", concat(xa_gtyp_fmt_eff(leff), concat(" exceeds expected ", xa_gtyp_fmt_eff(deff)))))))
            } else {
                true
            };
            if al_truthy(&(hasret)) {
                let _rv = xa_gtyp_validate_body_type(rawret, state);
                let dret = xa_gtyp_raw_eval(rawret, state[7], state[3], None);
                let ur = (if fret.is_none() { cons(true, dyn0) } else { xa_gtyp_unify_one(dret, fret, dyn0) });
                if al_truthy(&(head(ur))) {
                    cons(xa_gtyp_chk_push_seq(lbody, nenv, dret, rem), tail(ur))
                } else {
                    panic!("{}", concat("Type error in ", concat(state[0], concat(": return expected ", concat(xa_gtyp_fmt_eval(fret, head(dyn0), None), concat(", got ", xa_gtyp_fmt_eval(dret, head(dyn0), None)))))));
                }
            } else {
                cons(xa_gtyp_chk_push_seq(lbody, nenv, fret, rem), dyn0)
            }
        }
    } else {
        cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
    }
}

/// `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
/// and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
// local
fn xa_gtyp_chk_vec_arm(args: Val, expr: Val, env: Val, exp: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    if (exp.is_none() &&
        state[8].is_none() &&
        state[10].is_none() &&
        (xa_avl_get("vec", head(env))).is_none() &&
        (xa_sb_get("vec", state[1])).is_none()) {
        cons(xa_gtyp_chk_push_any_list(args, env, rem), dyn_)
    } else if ((!exp.is_none()) &&
        (xa_avl_get("vec", head(env))).is_none() &&
        (xa_sb_get("vec", state[1])).is_none() &&
        al_truthy(&({
            let dexp = xa_gtyp_unwrap_opt(exp, head(dyn_));
            (pairp(dexp) && ((head(dexp) == "g") && (nth(1, dexp) == "tuple")))
        }))) {
        let dexp = xa_gtyp_unwrap_opt(exp, head(dyn_));
        let es = nth(2, dexp);
        if (xa_list_len(args) == xa_list_len(es)) {
            cons(xa_gtyp_chk_push_tuple_elems(args, es, env, rem), dyn_)
        } else {
            panic!("{}", concat("Type error in ", concat(state[0], concat(": return expected ", concat(xa_gtyp_fmt_eval(dexp, head(dyn_), None), concat(", got ", concat(xa_list_len(args).to_string(), "-element vec")))))));
        }
    } else {
        cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
    }
}

/// `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
/// `then`/`else` refinement.
// local
fn xa_gtyp_chk_if_arm(args: Val, env: Val, exp: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let dyn1 = (if pairp(args) { tail(xa_gtyp_eval(head(args), env, None, state, dyn_)) } else { dyn_ });
    let yes = if pairp(args) {
        xa_gtyp_f64_test_env(head(args), true, env, state, head(dyn1))
    } else {
        cons(true, env)
    };
    let no = if pairp(args) {
        xa_gtyp_f64_test_env(head(args), None, env, state, head(dyn1))
    } else {
        cons(true, env)
    };
    let tenv = (if (al_truthy(&(yes)) && pairp(args)) { xa_gtyp_if_then_env(head(args), tail(yes), state, dyn1) } else { (if al_truthy(&(yes)) { tail(yes) } else { env }) });
    let eenv = (if (al_truthy(&(no)) && pairp(args)) { xa_gtyp_if_else_env(head(args), tail(no), state, dyn1) } else { (if al_truthy(&(no)) { tail(no) } else { env }) });
    let s1 = if al_truthy(&(no)) {
        cons(vec![(if pairp(tail(tail(args))) { nth(2, args) } else { None }), eenv, exp], rem)
    } else {
        rem
    };
    let s2 = if (al_truthy(&(yes)) && pairp(tail(args))) {
        cons(vec![nth(1, args), tenv, exp], s1)
    } else {
        s1
    };
    cons(s2, dyn1)
}

/// `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
/// `__xa_uniq`) specially and otherwise falls back to a normal return check.
// local
fn xa_gtyp_chk_else_arm(hd: Val, args: Val, expr: Val, env: Val, exp: Val, rem: Val, state: Val, dyn_: Val) -> Val {
    let hn = hd.to_string();
    if ((hn.len() > 0) && (al_at(hn, 0) == 95)) {
        if (hn == "__xa_vec_lit") {
            if (exp.is_none() && state[8].is_none()) {
                cons(rem, dyn_)
            } else {
                cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
            }
        } else if ((hn == "__xa_contract_fail") || (hn == "__xa_b_error")) {
            cons(rem, tail(xa_gtyp_eval(expr, env, None, state, dyn_)))
        } else if (hn == "__xa_uniq") {
            let mspec = xa_mty_marker_spec(args);
            if (pairp(mspec) && (head(mspec).to_string() == "__xa_mexh") && pairp(tail(args))) {
                let r = xa_mty_sync(nth(1, mspec), env, state, dyn_);
                let _a = xa_mty_analyze(head(r), nth(2, mspec), nth(3, mspec), xa_mty_cx(state, tail(r)));
                cons(cons(vec![nth(1, args), env, exp], rem), tail(r))
            } else if (pairp(tail(args)) && pairp(tail(tail(args)))) {
                cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
            } else {
                cons((if pairp(tail(args)) { cons(vec![nth(1, args), env, exp], rem) } else { rem }), dyn_)
            }
        } else {
            cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
        }
    } else {
        cons(rem, xa_gtyp_chk_ret(expr, env, exp, state, dyn_))
    }
}

/// Tests whether the expectation is a function type for bidirectional checking of short-circuit operands.
pub fn xa_gtyp_fn_exp_p(exp: Val, dyn_: Val) -> Val {
    let d = xa_gtyp_deref(exp, head(dyn_));
    (pairp(d) && (head(d) == "fn"))
}

/// Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
/// produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
pub fn xa_gtyp_chk_push_all(xs: Val, env: Val, exp: Val, rem: Val) -> Val {
    if pairp(xs).is_none() {
        rem
    } else if tail(xs).is_none() {
        cons(vec![head(xs), env, exp], rem)
    } else if head(xs).is_none() {
        xa_gtyp_chk_push_all(tail(xs), env, exp, rem)
    } else {
        xa_gtyp_chk_push_all(tail(xs), env, exp, cons(vec![head(xs), env, xa_gtyp_mk_opt(exp)], rem))
    }
}

/// Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
/// everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
pub fn xa_gtyp_widened_p(gr: Val) -> Val {
    (gr == "__any__")
}

/// Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
/// (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
pub fn xa_gtyp_alpha_eq_loop(stk: Val, m1: Val, m2: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let pr = head(stk);
        let a = head(pr);
        let b = tail(pr);
        let rem = tail(stk);
        if (pairp(a) &&
            pairp(b) &&
            (head(a) == "uv") &&
            (head(b) == "uv") &&
            pairp(tail(a)) &&
            pairp(tail(b))) {
            let ka = (nth(1, a)).to_string();
            let kb = (nth(1, b)).to_string();
            let ha = xa_avl_get(ka, m1);
            let hb = xa_avl_get(kb, m2);
            if (ha.is_none() && hb.is_none()) {
                xa_gtyp_alpha_eq_loop(rem, xa_avl_put(ka, kb, m1), xa_avl_put(kb, ka, m2))
            } else if ((!ha.is_none()) && (!hb.is_none()) && (tail(ha) == kb) && (tail(hb) == ka)) {
                xa_gtyp_alpha_eq_loop(rem, m1, m2)
            } else {
                None
            }
        } else if (pairp(a) && pairp(b)) {
            xa_gtyp_alpha_eq_loop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)), m1, m2)
        } else if (pairp(a) || pairp(b)) {
            None
        } else if (a == b) {
            xa_gtyp_alpha_eq_loop(rem, m1, m2)
        } else {
            None
        }
    }
}

/// Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
/// callee in `cs` has a change stamp in `ctm` later than `s`.
pub fn xa_gtyp_stale_p(cs: Val, ctm: Val, s: Val) -> Val {
    if s.is_none() {
        true
    } else if cs.is_none() {
        None
    } else {
        let c = ctm.get(head(cs));
        if ((!c.is_none()) && (c > s)) {
            true
        } else {
            xa_gtyp_stale_p(tail(cs), ctm, s)
        }
    }
}

/// Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
/// returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
/// function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
/// `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
/// With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
/// stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
/// callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
/// type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
pub fn xa_gtyp_infer_round(names: Val, funs: Val, ft2: Val, st0: Val, has_gen: Val, msets: Val, selfs: Val, grtbl: Val, wlim: Val, w: Val, chg: Val, full: Val, deps: Val, clk: Val, itm: Val, ctm: Val) -> Val {
    if names.is_none() {
        vec![grtbl, w, chg, clk, itm, ctm]
    } else {
        let fn_ = head(names);
        let old = xa_sb_get_val(fn_, grtbl);
        if (al_truthy(&(xa_gtyp_widened_p(old))) ||
            (full.is_none() && (xa_gtyp_stale_p(deps.get(fn_), ctm, itm.get(fn_))).is_none())) {
            xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, chg, full, deps, clk, itm, ctm)
        } else {
            let frec = funs.get(fn_);
            let params = nth(2, frec);
            let body = nth(3, frec);
            let midx = (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfn-mono", st0) } else { None });
            let mono = (if midx.is_none() { None } else { midx.get(fn_) });
            let fnidx = (if mono.is_none() { xa_sb_get_val(" ?ft2-norm", st0) } else { None });
            let fnent = (if fnidx.is_none() { None } else { fnidx.get(fn_) });
            let sktmap = (if (!mono.is_none()) { None } else { (if has_gen.is_none() { None } else { {
                let tpidx = xa_sb_get_val(" ?gfntp-index", st0);
                let fntps = (if tpidx.is_none() { None } else { tpidx.get(fn_) });
                if fntps.is_none() {
                    None
                } else {
                    xa_gtyp_skolem_tmap(fntps, None)
                }
            } }) });
            let ptypes0 = (if (!mono.is_none()) { al_at(mono, 1) } else { (if (!fnent.is_none()) { al_at(fnent, 1) } else { {
                let gidx = (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfn-index", st0) } else { None });
                let ghit = (if gidx.is_none() { None } else { gidx.get(fn_) });
                if ghit.is_none() {
                    let fhit = xa_sb_get_val(fn_, ft2);
                    if fhit.is_none() {
                        None
                    } else {
                        xa_gtyp_norm_list(head(fhit), None)
                    }
                } else {
                    xa_gtyp_raw_list(head(ghit), sktmap, st0, None)
                }
            } }) });
            let ptypes = xa_rest_fix_ptypes(fn_, st0, ptypes0);
            let mset = msets.get(fn_);
            let r1 = xa_gtyp_infer_one(fn_, params, body, ptypes, sktmap, funs, ft2, st0, mset, grtbl, wlim, w);
            let inf1 = head(r1);
            let good = ((!inf1.is_none()) && (!(inf1 == "__err__")));
            let fresh = if al_truthy(&(good)) {
                (old.is_none() || (xa_gtyp_alpha_eq_loop(vec![cons(old, inf1)], None, None)).is_none())
            } else {
                None
            };
            let selfr = (if al_truthy(&(fresh)) { xa_sb_has_p(fn_, selfs) } else { None });
            let r2 = if al_truthy(&(selfr)) {
                xa_gtyp_infer_one(fn_, params, body, ptypes, sktmap, funs, ft2, st0, mset, xa_sb_put(fn_, inf1, grtbl), wlim, tail(r1))
            } else {
                r1
            };
            let w1 = tail(r2);
            let inf = if (al_truthy(&(selfr)) &&
                    (xa_gtyp_alpha_eq_loop(vec![cons(inf1, head(r2))], None, None)).is_none()) {
                "__any__"
            } else {
                inf1
            };
            let itm1 = map_put(itm, fn_, clk);
            let clk1 = al_wrap((clk + 1));
            if good.is_none() {
                if old.is_none() {
                    xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm)
                } else {
                    xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, xa_sb_put(fn_, "__any__", grtbl), wlim, w1, cons(fn_, chg), full, deps, clk1, itm1, map_put(ctm, fn_, clk))
                }
            } else if fresh.is_none() {
                xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w1, chg, full, deps, clk1, itm1, ctm)
            } else {
                xa_gtyp_infer_round(tail(names), funs, ft2, st0, has_gen, msets, selfs, xa_sb_put(fn_, inf, grtbl), wlim, w1, cons(fn_, chg), full, deps, clk1, itm1, map_put(ctm, fn_, clk))
            }
        }
    }
}

/// Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
/// (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
pub fn xa_gtyp_infer_one(fn_: Val, params: Val, body: Val, ptypes: Val, sktmap: Val, funs: Val, ft2: Val, st0: Val, mset: Val, grtbl: Val, wlim: Val, w: Val) -> Val {
    let env0 = xa_gtyp_env_bind_params(params, ptypes, cons(None, None));
    let state = xa_gtyp_make_state(fn_, funs, ft2, st0, mset, grtbl, true, sktmap, wlim);
    let er = xa_gtyp_eval(xa_typ_last_expr(body), env0, None, state, xa_vlu_with_facts(xa_gtyp_with_fn(fn_, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, None));
    let w1 = (if wlim.is_none() { w } else { tail(tail(er)) });
    let inf0 = xa_gtyp_resolve_eval(head(er), head(tail(er)), None);
    let inf = (if (pairp(inf0) &&
        (head(inf0) == "fn") &&
        (xa_gtyp_fn_has_concrete_p(inf0, head(tail(er)))).is_none()) { "fn" } else { (if ((inf0 == "nil") || (pairp(inf0) && (head(inf0) == "?"))) { None } else { xa_gtyp_widen_inf_opt(inf0) }) });
    cons(inf, w1)
}

/// Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`.
// !unique: acc: !map, -> !map
pub fn xa_gtyp_name_sym_set(names: Val, nset: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if names.is_none() {
        acc
    } else {
        let fn_ = head(names);
        let low = string_downcase(fn_.to_string());
        let canon = nset.get(low);
        let a1: HashMap<Val, Val> = map_put(acc, string_to_symbol(fn_), canon); // !unique
        xa_gtyp_name_sym_set(tail(names), nset, (if (low == fn_) { a1 } else { map_put(a1, string_to_symbol(low), canon) }))
    }
}

/// Keeps the original case-insensitive vertex mapping, including collisions with declared functions.
// !unique: acc: !map, -> !map
pub fn xa_gtyp_name_set(names: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if names.is_none() {
        acc
    } else {
        xa_gtyp_name_set(tail(names), map_put(acc, string_downcase(head(names).to_string()), head(names)))
    }
}

/// Indexes bodies that participate in inference; declared returns and empty bodies have no inference step.
pub fn xa_gtyp_infer_names(names: Val, funs: Val, st0: Val, has_gen: Val, acc: Val) -> Val {
    xa_gtyp_infer_names_idx(names, funs, (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfn-index", st0) } else { None }), acc)
}

/// Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`.
pub fn xa_gtyp_infer_names_idx(names: Val, funs: Val, gidx: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let body = nth(3, funs.get(fn_));
        let rawret = (if gidx.is_none() { None } else { tail(gidx.get(fn_)) });
        xa_gtyp_infer_names_idx(tail(names), funs, gidx, (if (al_truthy(&(body)) && rawret.is_none()) { cons(fn_, acc) } else { acc }))
    }
}

/// Advance fused call-graph builder to the next non-empty function body in `ns`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
fn xa_gtyp_cg_next(ns: Val, nset: Val, funs: Val, fid: i64, nsym: HashMap<Val, Val>, seen: HashMap<Val, Val>, deps: HashMap<Val, Val>, selfs: HashMap<Val, Val>) -> Val {
    if ns.is_none() {
        cons(deps, selfs)
    } else {
        let fn_ = head(ns);
        let body = nth(3, funs.get(fn_));
        if body.is_none() {
            xa_gtyp_cg_next(tail(ns), nset, funs, fid, nsym, seen, deps, selfs)
        } else {
            let low = string_downcase(fn_);
            xa_gtyp_cg_walk(body, None, vec![tail(ns), nset, funs, fn_, low, string_to_symbol(fn_), string_to_symbol(low)], fid, None, None, nsym, seen, deps, selfs)
        }
    }
}

/// Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
/// module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
fn xa_gtyp_cg_walk(x: Val, stk: Val, info: Val, fid: i64, acc: Val, selfr: Val, nsym: HashMap<Val, Val>, seen: HashMap<Val, Val>, deps: HashMap<Val, Val>, selfs: HashMap<Val, Val>) -> Val {
    let has_tail = pairp(x);
    let hd = (if al_truthy(&(has_tail)) { head(x) } else { x });
    let tl = (if al_truthy(&(has_tail)) { tail(x) } else { None });
    if (al_truthy(&(has_tail)) && pairp(hd)) {
        xa_gtyp_cg_walk(hd, (if tl.is_none() { stk } else { cons(tl, stk) }), info, fid, acc, selfr, nsym, seen, deps, selfs)
    } else if (symbolp(hd) && (!hd.is_none())) {
        if (al_eq(hd, info[5]) || al_eq(hd, info[6])) {
            if al_truthy(&(tl)) {
                xa_gtyp_cg_walk(tl, stk, info, fid, acc, true, nsym, seen, deps, selfs)
            } else if stk.is_none() {
                let fn_ = info[3];
                xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (if al_truthy(&(acc)) { map_put(deps, fn_, acc) } else { deps }), map_put(selfs, fn_, true))
            } else {
                xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, true, nsym, seen, deps, selfs)
            }
        } else {
            let r0 = nsym.get(hd);
            if al_eq(r0, 0) {
                if al_truthy(&(tl)) {
                    xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
                } else if stk.is_none() {
                    let fn_ = info[3];
                    xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (if al_truthy(&(acc)) { map_put(deps, fn_, acc) } else { deps }), (if al_truthy(&(selfr)) { map_put(selfs, fn_, true) } else { selfs }))
                } else {
                    xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)
                }
            } else if (!r0.is_none()) {
                let add = (!(seen.get(r0) == fid));
                let a1 = (if al_truthy(&(add)) { cons(r0, acc) } else { acc });
                if al_truthy(&(tl)) {
                    xa_gtyp_cg_walk(tl, stk, info, fid, a1, selfr, nsym, (if al_truthy(&(add)) { map_put(seen, r0, fid) } else { seen }), deps, selfs)
                } else if stk.is_none() {
                    let fn_ = info[3];
                    xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, (if al_truthy(&(add)) { map_put(seen, r0, fid) } else { seen }), (if al_truthy(&(a1)) { map_put(deps, fn_, a1) } else { deps }), (if al_truthy(&(selfr)) { map_put(selfs, fn_, true) } else { selfs }))
                } else {
                    xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, a1, selfr, nsym, (if al_truthy(&(add)) { map_put(seen, r0, fid) } else { seen }), deps, selfs)
                }
            } else {
                let s = hd.to_string();
                let slen = s.len();
                if al_truthy(&(xa_str_has_upper_p(s, 0, slen))) {
                    let k = string_downcase(s);
                    let is_self = (k == info[4]);
                    let r = (if (!al_truthy(&(is_self))) { info[1].get(k) } else { None });
                    let add = (if al_truthy(&(r)) { (!(seen.get(r) == fid)) } else { None });
                    let a1 = (if al_truthy(&(add)) { cons(r, acc) } else { acc });
                    let s1 = (if al_truthy(&(selfr)) { selfr } else { is_self });
                    if al_truthy(&(tl)) {
                        xa_gtyp_cg_walk(tl, stk, info, fid, a1, s1, (if (al_truthy(&(is_self)) || al_truthy(&(r))) { nsym } else { map_put(nsym, hd, 0) }), (if al_truthy(&(add)) { map_put(seen, r, fid) } else { seen }), deps, selfs)
                    } else if stk.is_none() {
                        let fn_ = info[3];
                        xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), (if (al_truthy(&(is_self)) || al_truthy(&(r))) { nsym } else { map_put(nsym, hd, 0) }), (if al_truthy(&(add)) { map_put(seen, r, fid) } else { seen }), (if al_truthy(&(a1)) { map_put(deps, fn_, a1) } else { deps }), (if al_truthy(&(s1)) { map_put(selfs, fn_, true) } else { selfs }))
                    } else {
                        xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, a1, s1, (if (al_truthy(&(is_self)) || al_truthy(&(r))) { nsym } else { map_put(nsym, hd, 0) }), (if al_truthy(&(add)) { map_put(seen, r, fid) } else { seen }), deps, selfs)
                    }
                } else if al_truthy(&(tl)) {
                    xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, map_put(nsym, hd, 0), seen, deps, selfs)
                } else if stk.is_none() {
                    let fn_ = info[3];
                    xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), map_put(nsym, hd, 0), seen, (if al_truthy(&(acc)) { map_put(deps, fn_, acc) } else { deps }), (if al_truthy(&(selfr)) { map_put(selfs, fn_, true) } else { selfs }))
                } else {
                    xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, map_put(nsym, hd, 0), seen, deps, selfs)
                }
            }
        }
    } else if al_truthy(&(tl)) {
        xa_gtyp_cg_walk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
    } else if stk.is_none() {
        let fn_ = info[3];
        xa_gtyp_cg_next(info[0], info[1], info[2], al_wrap((fid + 1)), nsym, seen, (if al_truthy(&(acc)) { map_put(deps, fn_, acc) } else { deps }), (if al_truthy(&(selfr)) { map_put(selfs, fn_, true) } else { selfs }))
    } else {
        xa_gtyp_cg_walk(head(stk), tail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)
    }
}

/// Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
/// A dependency on a declared function can still order inferred functions through its body; the reverse map is
/// rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
// !unique: nsym: !map, deps: !map, selfs: !map
pub fn xa_gtyp_call_graph(ns: Val, nset: Val, nsym: HashMap<Val, Val>, funs: Val, deps: HashMap<Val, Val>, selfs: HashMap<Val, Val>) -> Val {
    xa_gtyp_cg_next(ns, nset, funs, 1, nsym, HashMap::new(), deps, selfs)
}

/// Records `fn` as a caller of every callee in `cs` in the reverse call map.
// !unique: rdeps: !map, -> !map
pub fn xa_gtyp_add_callers(cs: Val, fn_: Val, rdeps: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if cs.is_none() {
        rdeps
    } else {
        xa_gtyp_add_callers(tail(cs), fn_, map_put(rdeps, head(cs), cons(fn_, rdeps.get(head(cs)))))
    }
}

/// Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
/// order so every callee's caller list matches an eager build.
// !unique: rdeps: !map, -> !map
pub fn xa_gtyp_rdeps_loop(ns: Val, deps: Val, rdeps: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ns.is_none() {
        rdeps
    } else {
        xa_gtyp_rdeps_loop(tail(ns), deps, xa_gtyp_add_callers(deps.get(head(ns)), head(ns), rdeps))
    }
}

/// Marks the exact names to retain after touring the full dependency graph.
// !unique: acc: !map, -> !map
pub fn xa_gtyp_name_set_exact(names: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if names.is_none() {
        acc
    } else {
        xa_gtyp_name_set_exact(tail(names), map_put(acc, head(names), true))
    }
}

/// Explicit-stack DFS in the original edge order, yielding only vertices with an inference step.
// !unique: seen: !map
pub fn xa_gtyp_topo_loop(todo: Val, stk: Val, deps: Val, seen: HashMap<Val, Val>, active: Val, acc: Val) -> Val {
    if pairp(stk) {
        let fr = head(stk);
        let fn_ = head(fr);
        let rem = tail(fr);
        let rest = tail(stk);
        if rem.is_none() {
            xa_gtyp_topo_loop(todo, rest, deps, seen, active, (if (active.is_none() || active.contains_key(fn_)) { cons(fn_, acc) } else { acc }))
        } else if seen.contains_key(head(rem)) {
            xa_gtyp_topo_loop(todo, cons(cons(fn_, tail(rem)), rest), deps, seen, active, acc)
        } else {
            let c = head(rem);
            xa_gtyp_topo_loop(todo, cons(cons(c, deps.get(c)), cons(cons(fn_, tail(rem)), rest)), deps, map_put(seen, c, true), active, acc)
        }
    } else if todo.is_none() {
        reverse(acc)
    } else if seen.contains_key(head(todo)) {
        xa_gtyp_topo_loop(tail(todo), stk, deps, seen, active, acc)
    } else {
        xa_gtyp_topo_loop(tail(todo), vec![cons(head(todo), deps.get(head(todo)))], deps, map_put(seen, head(todo), true), active, acc)
    }
}

/// Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
/// them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
pub fn xa_gtyp_widen_deps(work: Val, rdeps: Val, grtbl: Val, seen: Val) -> Val {
    if work.is_none() {
        grtbl
    } else if al_truthy(&(xa_sb_has_p(head(work), seen))) {
        xa_gtyp_widen_deps(tail(work), rdeps, grtbl, seen)
    } else {
        let fn_ = head(work);
        let g2 = (if (xa_sb_get_val(fn_, grtbl)).is_none() { grtbl } else { xa_sb_put(fn_, "__any__", grtbl) });
        xa_gtyp_widen_deps(xa_rev_prepend(xa_sb_get_val(fn_, rdeps), tail(work)), rdeps, g2, xa_sb_put(fn_, true, seen))
    }
}

/// Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
/// point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
/// round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
/// Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
pub fn xa_gtyp_infer_fix(names: Val, funs: Val, ft2: Val, st0: Val, has_gen: Val, msets: Val, selfs: Val, grtbl: Val, wlim: Val, w: Val, left: Val, cgnames: Val, deps: Val, chg: Val, full: Val, clk: Val, itm: Val, ctm: Val) -> Val {
    if (left <= 0) {
        cons(xa_gtyp_widen_deps(chg, xa_gtyp_rdeps_loop(cgnames, deps, HashMap::new()), grtbl, None), w)
    } else {
        let r = xa_gtyp_infer_round(names, funs, ft2, st0, has_gen, msets, selfs, grtbl, wlim, w, None, full, deps, clk, itm, ctm);
        if (nth(2, r)).is_none() {
            cons(nth(0, r), nth(1, r))
        } else {
            xa_gtyp_infer_fix(names, funs, ft2, st0, has_gen, msets, selfs, nth(0, r), wlim, nth(1, r), (left - 1), cgnames, deps, nth(2, r), full, nth(3, r), nth(4, r), nth(5, r))
        }
    }
}

/// True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`.
pub fn xa_gtyp_list_has_pair_p(ts: Val) -> Val {
    if ts.is_none() {
        None
    } else if (pairp(head(ts)) && (!al_truthy(&(xa_gtyp_ea_p(head(ts)))))) {
        true
    } else {
        xa_gtyp_list_has_pair_p(tail(ts))
    }
}

/// Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`.
// local
fn xa_gtyp_all_any_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if ((!head(xs).is_none()) && (!al_truthy(&(xa_gtyp_ea_p(head(xs)))))) {
        None
    } else {
        xa_gtyp_all_any_p(tail(xs))
    }
}

/// Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
/// carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
pub fn xa_gtyp_chk_defuns(names: Val, funs: Val, ft2: Val, st0: Val, has_gen: Val, msets: Val, grtbl: Val, wlim: Val, w: Val) -> Val {
    xa_gtyp_chk_defuns_idx(names, funs, ft2, st0, has_gen, (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfn-index", st0) } else { None }), (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfn-mono", st0) } else { None }), (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfntp-index", st0) } else { None }), (if al_truthy(&(has_gen)) { xa_sb_get_val(" ?gfneff-index", st0) } else { None }), xa_sb_get_val(" ?ft2-norm", st0), msets, grtbl, wlim, w)
}

/// Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables.
pub fn xa_gtyp_chk_defuns_idx(names: Val, funs: Val, ft2: Val, st0: Val, has_gen: Val, gidx: Val, midx: Val, tpidx: Val, efidx: Val, fnidx: Val, msets: Val, grtbl: Val, wlim: Val, w: Val) -> Val {
    if names.is_none() {
        w
    } else {
        let fn_ = head(names);
        let frec = funs.get(fn_);
        let params = nth(2, frec);
        let body = nth(3, frec);
        if body.is_none() {
            xa_gtyp_chk_defuns_idx(tail(names), funs, ft2, st0, has_gen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, w)
        } else {
            let mono = (if midx.is_none() { None } else { midx.get(fn_) });
            let fnent = (if (mono.is_none() && (!fnidx.is_none())) { fnidx.get(fn_) } else { None });
            let ghit = (if ((!mono.is_none()) || gidx.is_none()) { None } else { gidx.get(fn_) });
            let rawps = (if ghit.is_none() { None } else { head(ghit) });
            let rawret = (if ghit.is_none() { None } else { tail(ghit) });
            let fntps = (if ((!mono.is_none()) || tpidx.is_none()) { None } else { tpidx.get(fn_) });
            let sktmap0 = (if fntps.is_none() { None } else { xa_gtyp_skolem_tmap(fntps, None) });
            let sktmap = if (mono.is_none() && (!efidx.is_none()) && efidx.contains_key(fn_)) {
                xa_gtyp_ret_only_tmap(fn_, rawps, st0, sktmap0)
            } else {
                sktmap0
            };
            let fhit = (if ((!mono.is_none()) || (!fnent.is_none())) { None } else { xa_sb_get_val(fn_, ft2) });
            let ptypes0 = (if (!mono.is_none()) { al_at(mono, 1) } else { (if (!fnent.is_none()) { al_at(fnent, 1) } else { (if ghit.is_none() { (if fhit.is_none() { None } else { xa_gtyp_norm_list(head(fhit), None) }) } else { xa_gtyp_raw_list(rawps, sktmap, st0, None) }) }) });
            let ptypes = xa_rest_fix_ptypes(fn_, st0, ptypes0);
            let ret = (if (!mono.is_none()) { if al_truthy(&(al_at(mono, 2))) {
                al_at(mono, 3)
            } else {
                {
                    let fh = xa_sb_get_val(fn_, ft2);
                    let rb = (if fh.is_none() { None } else { xa_gtyp_norm_base(tail(fh)) });
                    if (al_truthy(&(has_gen)) && al_truthy(&(xa_typ_stypes_generic_p(rb, st0)))) {
                        None
                    } else {
                        rb
                    }
                }
            } } else { (if (!fnent.is_none()) { al_at(fnent, 2) } else { (if (!rawret.is_none()) { xa_gtyp_raw_eval(rawret, sktmap, st0, None) } else { {
                let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
                if (al_truthy(&(has_gen)) && al_truthy(&(xa_typ_stypes_generic_p(rbase, st0)))) {
                    None
                } else {
                    rbase
                }
            } }) }) });
            let mset = msets.get(fn_);
            let env0 = xa_gtyp_env_bind_params(params, ptypes, cons(None, None));
            let state = xa_gtyp_make_state(fn_, funs, ft2, st0, mset, grtbl, None, sktmap, wlim);
            let dyn0 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(body, env0, ret, None), state, xa_vlu_with_facts(xa_gtyp_with_fn(fn_, xa_gtyp_init_dyn(st0, wlim, w)), ptypes, ret));
            let dyn_ = xa_gtyp_eff_tp_drain(state, dyn0);
            xa_gtyp_chk_defuns_idx(tail(names), funs, ft2, st0, has_gen, gidx, midx, tpidx, efidx, fnidx, msets, grtbl, wlim, (if wlim.is_none() { w } else { tail(dyn_) }))
        }
    }
}

/// Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
/// and whether any `struct:`/`data:` entries exist.
pub fn xa_gtyp_index_all(keys: Val, st0: Val, gidx: Val, tpidx: Val, efidx: Val, has_ustd: Val, has_sd: Val) -> Val {
    if keys.is_none() {
        vec![gidx, tpidx, efidx, has_ustd, has_sd]
    } else {
        let k = head(keys);
        let n = k.len();
        if ((n >= 6) && al_truthy(&(string_eq_at(k, 0, " ?gfn:")))) {
            xa_gtyp_index_all(tail(keys), st0, map_put(gidx, (&k[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), st0.get(k)), tpidx, efidx, has_ustd, has_sd)
        } else if ((n >= 8) && al_truthy(&(string_eq_at(k, 0, " ?gfntp:")))) {
            xa_gtyp_index_all(tail(keys), st0, gidx, map_put(tpidx, (&k[8..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), st0.get(k)), efidx, has_ustd, has_sd)
        } else if ((n >= 9) && al_truthy(&(string_eq_at(k, 0, " ?gfneff:")))) {
            xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, map_put(efidx, (&k[9..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), st0.get(k)), has_ustd, has_sd)
        } else if (has_ustd.is_none() && (n >= 11) && al_truthy(&(string_eq_at(k, 0, " ?user_std:")))) {
            xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, true, has_sd)
        } else if (has_sd.is_none() &&
            (((n >= 7) && al_truthy(&(string_eq_at(k, 0, "struct:")))) ||
                ((n >= 5) && al_truthy(&(string_eq_at(k, 0, "data:")))))) {
            xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, has_ustd, true)
        } else {
            xa_gtyp_index_all(tail(keys), st0, gidx, tpidx, efidx, has_ustd, has_sd)
        }
    }
}

/// Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
/// non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
pub fn xa_gtyp_build_mono(ks: Val, gidx: Val, tpidx: Val, efidx: Val, alltp: Val, st0: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let fn_ = head(ks);
        let ghit = gidx.get(fn_);
        let rawps = head(ghit);
        let rawret = tail(ghit);
        if ((al_truthy(&(tpidx)) && tpidx.contains_key(fn_)) ||
            (al_truthy(&(efidx)) && efidx.contains_key(fn_))) {
            xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
        } else if (rawret.is_none() && al_truthy(&(xa_gtyp_all_nil_p(rawps)))) {
            xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, map_put(acc, fn_, vec![xa_list_len(rawps), rawps, None, None, None, true]))
        } else if ((!alltp.is_none()) &&
            (!((head(xa_gtyp_fresh_tmap_loop(vec![rawps, rawret], alltp, None, 0, st0))).is_none()))) {
            xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
        } else {
            let iptypes = xa_gtyp_raw_list(rawps, None, st0, None);
            let hasret = (!rawret.is_none());
            let iret = (if al_truthy(&(hasret)) { xa_gtyp_raw_eval(rawret, None, st0, None) } else { None });
            let bigret = if al_truthy(&(hasret)) {
                (pairp(iret) && (xa_gtyp_size_n(vec![iret], None, 0, xa_gtyp_size_lim()) > xa_gtyp_size_lim()))
            } else {
                None
            };
            if al_truthy(&(bigret)) {
                xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, acc)
            } else {
                let hasc = xa_gtyp_list_has_pair_p(iptypes);
                let allnil = xa_gtyp_all_any_p(iptypes);
                xa_gtyp_build_mono(tail(ks), gidx, tpidx, efidx, alltp, st0, map_put(acc, fn_, vec![xa_list_len(rawps), iptypes, hasret, iret, hasc, allnil]))
            }
        }
    }
}

/// Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`.
pub fn xa_gtyp_build_ft2_norm(ks: Val, ft2: Val, gidx: Val, has_gen: Val, st0: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let fn_ = head(ks);
        if (al_truthy(&(gidx)) && gidx.contains_key(fn_)) {
            xa_gtyp_build_ft2_norm(tail(ks), ft2, gidx, has_gen, st0, acc)
        } else {
            let fhit = ft2.get(fn_);
            let ptypes = xa_gtyp_norm_list(head(fhit), None);
            let rbase = xa_gtyp_norm_base(tail(fhit));
            let rt = if (al_truthy(&(has_gen)) && al_truthy(&(xa_typ_stypes_generic_p(rbase, st0)))) {
                None
            } else {
                rbase
            };
            let hasc = xa_gtyp_list_has_pair_p(ptypes);
            let allnil = xa_gtyp_all_any_p(ptypes);
            xa_gtyp_build_ft2_norm(tail(ks), ft2, gidx, has_gen, st0, map_put(acc, fn_, vec![xa_list_len(ptypes), ptypes, rt, hasc, allnil]))
        }
    }
}

/// Pre-indexes raw signatures once for this checker invocation, including cross-module signatures.
pub fn xa_gtyp_index_raws(keys: Val, st0: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let n = k.len();
        let a1 = if ((n >= 6) && al_truthy(&(string_eq_at(k, 0, " ?gfn:")))) {
            xa_sb_put(
                (&k[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                st0.get(k),
                acc
            )
        } else {
            acc
        };
        xa_gtyp_index_raws(tail(keys), st0, a1)
    }
}

/// Runs postorder return inference and bottom-flag discovery before checking each definition.
/// The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
/// also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
pub fn xa_gtyp_check_mod_lim(names: Val, funs: Val, tops: Val, ft2: Val, st0: Val, msets: Val, wlim: Val) -> Val {
    let has_gen = xa_sb_has_p(" ?has_gen", st0);
    let st1 = (if st0.is_none() { HashMap::new() } else { st0 });
    let keys = map_keys(st1);
    let ix = xa_gtyp_index_all(keys, st1, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
    let gidx0 = nth(0, ix);
    let tpidx0 = nth(1, ix);
    let efidx0 = nth(2, ix);
    let has_ustd = nth(3, ix);
    let has_sd = nth(4, ix);
    let gidx = (if (al_truthy(&(has_gen)) && (gidx0.len() > 0)) { gidx0 } else { None });
    let tpidx = (if (al_truthy(&(has_gen)) && (tpidx0.len() > 0)) { tpidx0 } else { None });
    let efidx = (if (al_truthy(&(has_gen)) && (efidx0.len() > 0)) { efidx0 } else { None });
    let alltp = (if gidx.is_none() { None } else { xa_sb_get_val(" ?all_tparams", st1) });
    let midx = if gidx.is_none() {
        None
    } else {
        xa_gtyp_build_mono(map_keys(gidx), gidx, tpidx, efidx, alltp, st1, HashMap::new())
    };
    let fnidx = if ft2.is_none() {
        None
    } else {
        xa_gtyp_build_ft2_norm(map_keys(ft2), ft2, gidx, has_gen, st1, HashMap::new())
    };
    let st0a = map_put(map_put(map_put(map_put(map_put(map_put(map_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd);
    let st0b = xa_gtyp_with_nt_noms(
        keys,
        if al_truthy(&(has_gen)) {
            xa_gtyp_with_fn_noms(
                keys,
                xa_gtyp_with_pid_noms(
                    keys,
                    xa_gtyp_with_claim_noms(keys, xa_gtyp_with_tvar_noms(keys, map_put(st0a, " ?gtyp-msets", msets)))
                )
            )
        } else {
            st0a
        }
    );
    let evtbl = (if al_truthy(&(has_gen)) { xa_gtyp_effvar_tbl(keys, st0b) } else { None });
    let st0_2 = (if evtbl.is_none() { st0b } else { map_put(st0b, " ?effcov", evtbl) });
    let eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, None);
    let c1 = if al_truthy(&(has_gen)) {
        xa_gtyp_flag_cands(names, funs, st0_2, None, true, None)
    } else {
        None
    };
    let f1 = if c1.is_none() {
        cons(None, 1)
    } else {
        xa_gtyp_flags_fix(c1, funs, ft2, st0_2, msets, xa_gtyp_flags_seed(c1, None), 0, wlim, 1)
    };
    let r3 = if eligible.is_none() {
        f1
    } else {
        xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1)
    };
    let gr3 = head(r3);
    let w3 = xa_gtyp_chk_defuns(names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, tail(r3));
    if tops.is_none() {
        true
    } else {
        let tmset = xa_typ_scan_mset_loop(tops, None);
        let tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, None, None, wlim);
        let tdyn = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tops, cons(None, None), None, None), tstate, xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3)));
        let _dr = xa_gtyp_eff_tp_drain(tstate, tdyn);
        true
    }
}

/// Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
/// re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
/// charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
/// read entry).
pub fn xa_gtyp_infer_mod(names: Val, eligible: Val, funs: Val, ft2: Val, st0: Val, has_gen: Val, msets: Val, wlim: Val, f1: Val) -> Val {
    let nset = xa_gtyp_name_set(names, HashMap::new());
    let nsym: HashMap<Val, Val> = xa_gtyp_name_sym_set(names, nset, HashMap::new()); // !unique
    let nn = names.len();
    let cg = xa_gtyp_call_graph(names, nset, nsym, funs, HashMap::new(), HashMap::new());
    let deps = head(cg);
    let selfs = tail(cg);
    let full = ((!wlim.is_none()) || (!(nset.len() == nn)));
    let active = if al_eq(eligible.len(), nn) {
        None
    } else {
        xa_gtyp_name_set_exact(eligible, HashMap::new())
    };
    let inames = xa_gtyp_topo_loop(names, None, deps, HashMap::new(), active, None);
    let r1 = xa_gtyp_infer_round(inames, funs, ft2, st0, has_gen, msets, selfs, head(f1), wlim, tail(f1), None, true, deps, 0, HashMap::new(), HashMap::new());
    let gr1 = nth(0, r1);
    let ch1 = nth(2, r1);
    let r2 = if (gr1.is_none() || (wlim.is_none() && ch1.is_none())) {
        cons(gr1, nth(1, r1))
    } else {
        xa_gtyp_infer_fix(inames, funs, ft2, st0, has_gen, msets, selfs, gr1, wlim, nth(1, r1), 4, names, deps, ch1, full, nth(3, r1), nth(4, r1), nth(5, r1))
    };
    let gr2 = head(r2);
    let c2 = if (al_truthy(&(has_gen)) && al_truthy(&(gr2))) {
        xa_gtyp_flag_cands(eligible, funs, st0, gr2, None, None)
    } else {
        None
    };
    if c2.is_none() {
        r2
    } else {
        let f2 = xa_gtyp_flags_fix(c2, funs, ft2, st0, msets, xa_gtyp_flags_seed(c2, gr2), 0, wlim, tail(r2));
        let r3a = xa_gtyp_infer_round(inames, funs, ft2, st0, has_gen, msets, selfs, head(f2), wlim, tail(f2), None, true, deps, 0, HashMap::new(), HashMap::new());
        if (nth(2, r3a)).is_none() {
            cons(nth(0, r3a), nth(1, r3a))
        } else {
            xa_gtyp_infer_fix(inames, funs, ft2, st0, has_gen, msets, selfs, nth(0, r3a), wlim, nth(1, r3a), 4, names, deps, nth(2, r3a), full, nth(3, r3a), nth(4, r3a), nth(5, r3a))
        }
    }
}

/// `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error).
pub fn xa_typ_chk_chunk_worker(task: Val) -> Val {
    xa_typ_chk_defuns(al_at(task, 0), al_at(task, 1), al_at(task, 2), al_at(task, 3), al_at(task, 4))
}

/// Builds chunk task vector for parallel `xa-typ-chk-defuns-par`.
pub fn xa_typ_chk_mk_tasks(chunks: Val, funs: Val, ftypes: Val, stypes: Val, msets: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_typ_chk_mk_tasks(tail(chunks), funs, ftypes, stypes, msets, cons(vec![head(chunks), funs, ftypes, stypes, msets], acc))
    }
}

/// Verifies every worker chunk in `res-vec` returned non-nil.
pub fn xa_typ_chk_all_ok_p(rv: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(rv, i)).is_none() {
        None
    } else {
        xa_typ_chk_all_ok_p(rv, al_wrap((i + 1)), n)
    }
}

/// Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs).
pub fn xa_typ_chk_defuns_par(names: Val, funs: Val, ftypes: Val, stypes: Val, msets: Val, sb: Val) -> Val {
    let n = xa_list_len(names);
    if (sb.is_none() && (n >= 1024)) {
        let nw = 8;
        let chunks = xa_o2_split_names_loop(names, nw, al_wrap(al_div(n, nw)), al_mod(n, nw), None);
        let tasks = xa_typ_chk_mk_tasks(chunks, funs, ftypes, stypes, msets, None);
        let rv = pmap_vec(xa_typ_chk_chunk_worker, tasks);
        xa_typ_chk_all_ok_p(rv, 0, rv.len())
    } else {
        xa_typ_chk_defuns(names, funs, ftypes, stypes, msets)
    }
}

/// Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures.
pub fn xa_typ_chk_defuns(names: Val, funs: Val, ftypes: Val, stypes: Val, msets: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let params = nth(2, frec);
        let body = nth(3, frec);
        if body.is_none() {
            xa_typ_chk_defuns(tail(names), funs, ftypes, stypes, msets)
        } else {
            let fhit = xa_sb_get_val(fn_, ftypes);
            let ptypes = (if fhit.is_none() { None } else { head(fhit) });
            let ret = (if fhit.is_none() { 0 } else { tail(fhit) });
            let mset = msets.get(fn_);
            let env0 = xa_typ_env_bind_params(params, ptypes, None);
            let state = vec![fn_, ftypes, stypes, mset, None, funs];
            if al_truthy(&(xa_typ_chk_loop(xa_typ_chk_push_seq(body, env0, ret, None), state))) {
                xa_typ_chk_defuns(tail(names), funs, ftypes, stypes, msets)
            } else {
                None
            }
        }
    }
}

/// Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
/// `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
/// without `&rest`.
pub fn xa_typ_st_has_only_ho_p(st: Val) -> Val {
    (
        st.is_none() ||
        (
            mapp(st) &&
            (st.len() == ((if st.contains_key(" ?has_ho") { 1 } else { 0 }) + ((if st.contains_key(" ?has_ho_strong") { 1 } else { 0 }) + (if st.contains_key(" ?rest_none") { 1 } else { 0 }))))
        )
    )
}

/// Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags).
pub fn xa_typ_table_empty_p(tt: Val) -> Val {
    if tt.is_none() {
        true
    } else {
        (if head(tt).is_none() { xa_typ_st_has_only_ho_p(head(tail(tt))) } else { None })
    }
}

/// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
/// (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
pub fn xa_inline_type_guard_base(vsym: Val, pt: Val, st0: Val) -> Val {
    if (pt.is_none() || (pt == 0) || (pt == "bool")) {
        None
    } else if al_truthy(&(xa_norm_or_desc_p(pt))) {
        xa_inline_or_guard(tail(pt), vsym, st0, None)
    } else if (pt == 1) {
        vec![
            sym("and"),
            vec![sym("__xa_b_numberp"), vsym],
            vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), vsym]],
            vec![sym("__xa_b_>="), vsym, -1152921504606846976],
            vec![sym("__xa_b_<="), vsym, 1152921504606846975]
        ]
    } else if (pt == "f64") {
        vec![sym("__xa_b_f64p"), vsym]
    } else if (pt == "int") {
        vec![
            sym("and"),
            vec![sym("__xa_b_numberp"), vsym],
            vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), vsym]]
        ]
    } else if (pt == "num") {
        vec![sym("or"), vec![sym("__xa_b_numberp"), vsym], vec![sym("__xa_b_f64p"), vsym]]
    } else if (pt == "str") {
        vec![sym("__xa_b_stringp"), vsym]
    } else if (pt == "sym") {
        vec![sym("__xa_b_symbolp"), vsym]
    } else if al_truthy(&(xa_sym_lit_p(pt))) {
        xa_sym_guard_ast(vsym, xa_sym_lit_name(pt))
    } else if (pt == "pair") {
        vec![sym("__xa_b_pairp"), vsym]
    } else if (pt == "fn") {
        vec![sym("__xa_b_functionp"), vsym]
    } else if (pt == "list") {
        vec![sym("or"), vec![sym("__xa_b_null"), vsym], vec![sym("__xa_b_pairp"), vsym]]
    } else if (pt == "vec") {
        vec![sym("__xa_b_vecp"), vsym]
    } else if (pt == "map") {
        vec![sym("__xa_b_mapp"), vsym]
    } else if al_truthy(&(xa_typ_rec_code_p(pt))) {
        xa_rec_guard_ast(vsym, pt, sym("inline"), st0)
    } else if (pt == "slice") {
        vec![sym("__xa_b_slicep"), vsym]
    } else if (pt == "strbuf") {
        vec![sym("__xa_b_strbufp"), vsym]
    } else if (pt == "ext-bytes") {
        vec![sym("__xa_b_ext-bytes-p"), vsym]
    } else if (pt == "mut-bytes") {
        vec![sym("__xa_b_mut-bytes-p"), vsym]
    } else if (pt == "pid") {
        vec![sym("__xa_b_pidp"), vsym]
    } else if (pt == "future") {
        vec![sym("__xa_b_futurep"), vsym]
    } else if (pt == "i64-vec") {
        vec![sym("__xa_b_i64-vecp"), vsym]
    } else if (pt == "f64-vec") {
        vec![sym("__xa_b_f64-vecp"), vsym]
    } else if (pt == "f32-vec") {
        vec![sym("__xa_b_f32-vecp"), vsym]
    } else if (pt == "i32-vec") {
        vec![sym("__xa_b_i32-vecp"), vsym]
    } else if (pt == "u8-vec") {
        vec![sym("__xa_b_u8-vecp"), vsym]
    } else if (pt == "pvec") {
        vec![
            sym("and"),
            vec![sym("__xa_plain_vec_p"), vsym],
            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vsym], 5],
            vec![sym("__xa_b_symbolp"), vec![sym("__xa_b_vec-ref"), vsym, 0]],
            vec![sym("__xa_b_equal"), vec![sym("__xa_b_str"), vec![sym("__xa_b_vec-ref"), vsym, 0]], "__pvec"],
            vec![
                sym("let"),
                vec![
                    vec![sym("__xa_pv_c"), vec![sym("__xa_b_vec-ref"), vsym, 1]],
                    vec![sym("__xa_pv_s"), vec![sym("__xa_b_vec-ref"), vsym, 2]],
                    vec![sym("__xa_pv_r"), vec![sym("__xa_b_vec-ref"), vsym, 3]],
                    vec![sym("__xa_pv_t"), vec![sym("__xa_b_vec-ref"), vsym, 4]]
                ],
                vec![
                    sym("and"),
                    vec![sym("__xa_b_numberp"), sym("__xa_pv_c")],
                    vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), sym("__xa_pv_c")]],
                    vec![sym("__xa_b_>="), sym("__xa_pv_c"), 0],
                    vec![sym("__xa_b_<="), sym("__xa_pv_c"), 1152921504606846975],
                    vec![sym("__xa_b_numberp"), sym("__xa_pv_s")],
                    vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), sym("__xa_pv_s")]],
                    vec![sym("__xa_b_>="), sym("__xa_pv_s"), 5],
                    vec![sym("__xa_b_<="), sym("__xa_pv_s"), 60],
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_fxmod"), sym("__xa_pv_s"), 5], 0],
                    vec![sym("__xa_plain_vec_p"), sym("__xa_pv_t")],
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), sym("__xa_pv_t")], 32],
                    vec![
                        sym("or"),
                        vec![sym("__xa_b_null"), sym("__xa_pv_r")],
                        vec![
                            sym("and"),
                            vec![sym("__xa_plain_vec_p"), sym("__xa_pv_r")],
                            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), sym("__xa_pv_r")], 32]
                        ]
                    ]
                ]
            ]
        ]
    } else if al_truthy(&(xa_typ_is_vecn_p(pt))) {
        let k = xa_typ_vecn_kind(pt);
        let n = xa_typ_vecn_len(pt);
        if (k == "vec") {
            xa_vecn_guard_and_len(vec![sym("__xa_plain_vec_p"), vsym], vec![sym("__xa_b_vec-len"), vsym], n)
        } else if (k == "f64-vec") {
            xa_vecn_guard_and_len(vec![sym("__xa_b_f64-vecp"), vsym], vec![sym("__xa_b_f64-vec-len"), vsym], n)
        } else if (k == "i64-vec") {
            xa_vecn_guard_and_len(vec![sym("__xa_b_i64-vecp"), vsym], vec![sym("__xa_b_i64-vec-len"), vsym], n)
        } else if (k == "f32-vec") {
            xa_vecn_guard_and_len(vec![sym("__xa_b_f32-vecp"), vsym], vec![sym("__xa_b_f32-vec-len"), vsym], n)
        } else if (k == "i32-vec") {
            xa_vecn_guard_and_len(vec![sym("__xa_b_i32-vecp"), vsym], vec![sym("__xa_b_i32-vec-len"), vsym], n)
        } else {
            xa_vecn_guard_and_len(vec![sym("__xa_b_u8-vecp"), vsym], vec![sym("__xa_b_u8-vec-len"), vsym], n)
        }
    } else if al_truthy(&(xa_typ_is_tup_p(pt))) {
        let n = xa_parse_uint_str(
            (&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            0,
            0
        );
        vec![
            sym("and"),
            vec![sym("__xa_plain_vec_p"), vsym],
            vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vsym], n]
        ]
    } else if (stringp(pt) && al_truthy(&(xa_typ_is_struct_p(pt))) && (!st0.is_none())) {
        let srec = xa_sb_get_val(pt, st0);
        if srec.is_none() {
            None
        } else if (numberp(head(srec)) && (head(srec) >= 0)) {
            let sn = (&pt[7..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let tsym = string_to_symbol(concat("__struct_", sn));
            let tm = xa_sb_get_val(concat(" ?typmeta:", sn), st0);
            let ntp = (if tm.is_none() { 0 } else { nth(0, tm) });
            let isf64 = (if (ntp == 0) { xa_typ_all_f64_fields_p(tail(srec)) } else { None });
            let isi64 = if al_truthy(&(isf64)) {
                None
            } else {
                (if (ntp == 0) { xa_typ_all_i64_fields_p(tail(srec)) } else { None })
            };
            if al_truthy(&(isf64)) {
                vec![sym("__xa_raw_f64_struct_p"), vsym, head(srec), vec![sym("quote"), tsym]]
            } else if al_truthy(&(isi64)) {
                vec![sym("__xa_raw_i64_struct_p"), vsym, head(srec), vec![sym("quote"), tsym]]
            } else {
                vec![
                    sym("and"),
                    vec![sym("__xa_plain_vec_p"), vsym],
                    vec![sym("__xa_b_fx="), vec![sym("__xa_b_vec-len"), vsym], (head(srec) + 1)],
                    vec![sym("__xa_b_eq"), vec![sym("__xa_b_vec-ref"), vsym, 0], vec![sym("quote"), tsym]]
                ]
            }
        } else if (numberp(head(srec)) && (head(srec) == -1) && pairp(tail(srec))) {
            let drec = tail(srec);
            let base = head(drec);
            let nvars = xa_list_len(nth(1, drec));
            vec![
                sym("and"),
                vec![sym("__xa_plain_vec_p"), vsym],
                vec![sym("__xa_b_>="), vec![sym("__xa_b_vec-len"), vsym], 1],
                vec![
                    sym("let"),
                    vec![vec![sym("__xa_adt_t"), vec![sym("__xa_b_vec-ref"), vsym, 0]]],
                    vec![
                        sym("and"),
                        vec![sym("__xa_b_numberp"), sym("__xa_adt_t")],
                        vec![sym("__xa_b_not"), vec![sym("__xa_b_f64p"), sym("__xa_adt_t")]],
                        vec![sym("__xa_b_>="), sym("__xa_adt_t"), base],
                        vec![sym("__xa_b_<"), sym("__xa_adt_t"), (base + nvars)]
                    ]
                ]
            ]
        } else {
            None
        }
    } else {
        None
    }
}

/// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
/// (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
pub fn xa_inline_type_guard_core(vsym: Val, pt: Val, st0: Val) -> Val {
    if (stringp(pt) && al_truthy(&(xa_typ_is_opt_p(pt)))) {
        let ig = xa_inline_type_guard_base(vsym, xa_typ_opt_inner(pt), st0);
        if ig.is_none() {
            None
        } else {
            vec![sym("or"), vec![sym("__xa_b_null"), vsym], ig]
        }
    } else if (pairp(pt) && al_eq(head(pt), sym("opt"))) {
        let ig = xa_inline_type_guard_base(vsym, tail(pt), st0);
        if ig.is_none() {
            None
        } else {
            vec![sym("or"), vec![sym("__xa_b_null"), vsym], ig]
        }
    } else {
        xa_inline_type_guard_base(vsym, pt, st0)
    }
}

/// Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
/// is unguardable (an unguardable member makes the whole union unconstrained).
pub fn xa_inline_or_guard(ms: Val, vsym: Val, st0: Val, acc: Val) -> Val {
    if ms.is_none() {
        if acc.is_none() {
            None
        } else {
            cons(sym("or"), reverse(acc))
        }
    } else {
        let g = xa_inline_type_guard_core(vsym, head(ms), st0);
        if g.is_none() {
            None
        } else {
            xa_inline_or_guard(tail(ms), vsym, st0, cons(g, acc))
        }
    }
}

/// Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
/// (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
pub fn xa_inline_norm_lam_type(rawt: Val, st0: Val, tpset: Val) -> Val {
    xa_norm_type_in(rawt, st0, true, tpset, true)
}

/// Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained.
pub fn xa_inline_type_guard_stmt(vsym: Val, rawt: Val, msg: Val, st0: Val, tpset: Val) -> Val {
    let pt = xa_inline_norm_lam_type(rawt, st0, tpset);
    let pred = xa_inline_type_guard_core(vsym, pt, st0);
    if pred.is_none() {
        None
    } else {
        vec![sym("if"), pred, None, vec![sym("__xa_b_error"), msg]]
    }
}

/// Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`.
pub fn xa_wrap_lam_param_guards(rawps: Val, st0: Val, tpset: Val, acc: Val) -> Val {
    if rawps.is_none() {
        reverse(acc)
    } else {
        let p = head(rawps);
        if (pairp(p) && pairp(tail(p))) {
            let psym = head(p);
            let rawt = nth(1, p);
            let g = xa_inline_type_guard_stmt(psym, rawt, concat("Type error: lambda parameter ", concat(psym.to_string(), " failed runtime type check")), st0, tpset);
            xa_wrap_lam_param_guards(tail(rawps), st0, tpset, (if g.is_none() { acc } else { cons(g, acc) }))
        } else {
            xa_wrap_lam_param_guards(tail(rawps), st0, tpset, acc)
        }
    }
}

/// Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types.
pub fn xa_wrap_lam_mv_ret_loop(ts: Val, idx: Val, st0: Val, tpset: Val, syms: Val, guards: Val) -> Val {
    if ts.is_none() {
        cons(reverse(syms), reverse(guards))
    } else {
        let vs = string_to_symbol(concat("__xa_lr", idx.to_string()));
        let g = xa_inline_type_guard_stmt(vs, head(ts), concat("Type error: lambda return slot ", concat(idx.to_string(), " failed runtime type check")), st0, tpset);
        xa_wrap_lam_mv_ret_loop(tail(ts), (idx + 1), st0, tpset, cons(vs, syms), (if g.is_none() { guards } else { cons(g, guards) }))
    }
}

/// Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
/// (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
pub fn xa_lam_rt_tail_guard_kind(pt: Val) -> Val {
    if (pt.is_none() || (pt == 0) || (pt == "bool")) {
        "any"
    } else if (pt == 1) {
        "fix"
    } else if (pt == "str") {
        "string"
    } else if (pt == "sym") {
        "symbol"
    } else if (pt == "fn") {
        "closure"
    } else if (stringp(pt) &&
        al_truthy(&(xa_str_in(
            pt,
            "f64",
            "pair",
            "list",
            "vec",
            "map",
            "slice",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        )))) {
        pt
    } else {
        None
    }
}

/// Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
/// via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
pub fn xa_wrap_lam_single_ret_guard(body: Val, rawt: Val, st0: Val, tpset: Val) -> Val {
    let pt = xa_inline_norm_lam_type(rawt, st0, tpset);
    let tgk = xa_lam_rt_tail_guard_kind(pt);
    if (!tgk.is_none()) {
        cons(tgk, body)
    } else {
        let pred = xa_inline_type_guard_core(sym("__xa_lr"), pt, st0);
        if pred.is_none() {
            cons("any", body)
        } else {
            cons(
                None,
                vec![
                    vec![
                        sym("let"),
                        vec![vec![sym("__xa_lr"), xa_mac_mk_progn(body)]],
                        vec![sym("if"), pred, sym("__xa_lr"), vec![sym("__xa_b_error"), "Runtime type error\n"]]
                    ]
                ]
            )
        }
    }
}

/// Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
/// 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
/// guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
pub fn xa_wrap_lam_ret_guard(body: Val, hasret: Val, rawret: Val, st0: Val, tpset: Val) -> Val {
    if (hasret.is_none() || body.is_none()) {
        cons(None, body)
    } else if (pairp(rawret) &&
        symbolp(head(rawret)) &&
        (string_downcase(head(rawret).to_string()) == "values") &&
        pairp(tail(rawret))) {
        let slots = tail(rawret);
        if tail(slots).is_none() {
            xa_wrap_lam_single_ret_guard(body, head(slots), st0, tpset)
        } else {
            let mvr = xa_wrap_lam_mv_ret_loop(slots, 0, st0, tpset, None, None);
            let syms = head(mvr);
            let guards = tail(mvr);
            if guards.is_none() {
                cons(None, body)
            } else {
                cons(
                    None,
                    vec![
                        cons(
                            sym("mv-let"),
                            cons(syms, cons(xa_mac_mk_progn(body), xa_append_fast(guards, vec![cons(sym("values"), syms)])))
                        )
                    ]
                )
            }
        }
    } else {
        xa_wrap_lam_single_ret_guard(body, rawret, st0, tpset)
    }
}

/// Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations.
pub fn xa_strip_la_list(xs: Val, kstk: Val, st0: Val, tpset: Val) -> Val {
    if xs.is_none() {
        xa_strip_la_cont(None, kstk, st0, tpset)
    } else {
        xa_strip_la_eval(head(xs), cons(vec![0, None, tail(xs)], kstk), st0, tpset)
    }
}

/// Explicit-stack `case` clause walker helper for `xa-strip-la-eval`.
pub fn xa_strip_la_clauses(cls: Val, kstk: Val, st0: Val, tpset: Val) -> Val {
    if cls.is_none() {
        xa_strip_la_cont(None, kstk, st0, tpset)
    } else {
        let cl0 = head(cls);
        xa_strip_la_list(tail(cl0), cons(vec![4, None, tail(cls), head(cl0)], kstk), st0, tpset)
    }
}

/// Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
/// injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
/// rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
/// in-place ownership of the parameter an `ensures` reads after the body.
pub fn xa_strip_la_eval(expr: Val, kstk: Val, st0: Val, tpset: Val) -> Val {
    if pairp(expr).is_none() {
        xa_strip_la_cont(expr, kstk, st0, tpset)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_strip_la_list(expr, kstk, st0, tpset)
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_strip_la_cont(expr, kstk, st0, tpset)
            } else if (hn == "__xa_uniq") {
                if pairp(tail(args)).is_none() {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else if (head(args).is_none() || al_truthy(&(xa_cc_borrow_read_p(nth(1, args))))) {
                    xa_strip_la_eval(nth(1, args), kstk, st0, tpset)
                } else {
                    xa_strip_la_eval(nth(1, args), cons(vec![5, hd, head(args)], kstk), st0, tpset)
                }
            } else if ((hn == "let") || (hn == "let*")) {
                let bnds = head(args);
                let body = tail(args);
                if bnds.is_none() {
                    xa_strip_la_list(body, cons(vec![1, vec![hd, None]], kstk), st0, tpset)
                } else {
                    let b0 = head(bnds);
                    xa_strip_la_eval(nth(1, b0), cons(vec![2, hd, None, tail(bnds), body, head(b0)], kstk), st0, tpset)
                }
            } else if (hn == "cond") {
                if args.is_none() {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else {
                    xa_strip_la_list(head(args), cons(vec![3, None, tail(args)], cons(vec![1, vec![hd]], kstk)), st0, tpset)
                }
            } else if (hn == "case") {
                if pairp(args).is_none() {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else {
                    xa_strip_la_eval(head(args), cons(vec![6, hd, tail(args)], kstk), st0, tpset)
                }
            } else if (hn == "mv-let") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else {
                    let vnames = xa_pure_param_names(head(args), None);
                    xa_strip_la_eval(nth(1, args), cons(vec![7, hd, vnames, tail(tail(args))], kstk), st0, tpset)
                }
            } else if (hn == "lambda") {
                if pairp(args).is_none() {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else {
                    let lh = xa_parse_lambda_hdr(args);
                    let rawps = nth(0, lh);
                    let pnames = nth(1, lh);
                    let hasret = nth(2, lh);
                    let rawret = nth(3, lh);
                    let lbody = nth(4, lh);
                    xa_strip_la_list(lbody, cons(vec![8, hd, rawps, pnames, hasret, rawret], kstk), st0, tpset)
                }
            } else if (hn == "__xa_setq") {
                if pairp(tail(args)).is_none() {
                    xa_strip_la_cont(expr, kstk, st0, tpset)
                } else {
                    xa_strip_la_eval(nth(1, args), cons(vec![5, hd, head(args)], kstk), st0, tpset)
                }
            } else {
                xa_strip_la_list(args, cons(vec![1, vec![hd]], kstk), st0, tpset)
            }
        }
    }
}

/// Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`.
pub fn xa_strip_la_cont(val: Val, kstk: Val, st0: Val, tpset: Val) -> Val {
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
                xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            } else {
                xa_strip_la_eval(head(todo), cons(vec![0, ndone, tail(todo)], rem), st0, tpset)
            }
        } else if (kind == 1) {
            xa_strip_la_cont(xa_append_fast(nth(1, fr), val), rem, st0, tpset)
        } else if (kind == 2) {
            let hd = nth(1, fr);
            let ndone = cons(vec![nth(5, fr), val], nth(2, fr));
            let btodo = nth(3, fr);
            let body = nth(4, fr);
            if btodo.is_none() {
                xa_strip_la_list(body, cons(vec![1, vec![hd, reverse(ndone)]], rem), st0, tpset)
            } else {
                let bn = head(btodo);
                xa_strip_la_eval(nth(1, bn), cons(vec![2, hd, ndone, tail(btodo), body, head(bn)], rem), st0, tpset)
            }
        } else if (kind == 3) {
            let ndone = cons(val, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            } else {
                xa_strip_la_list(head(todo), cons(vec![3, ndone, tail(todo)], rem), st0, tpset)
            }
        } else if (kind == 4) {
            let ncl = cons(nth(3, fr), val);
            let ndone = cons(ncl, nth(1, fr));
            let todo = nth(2, fr);
            if todo.is_none() {
                xa_strip_la_cont(reverse(ndone), rem, st0, tpset)
            } else {
                let nxt = head(todo);
                xa_strip_la_list(tail(nxt), cons(vec![4, ndone, tail(todo), head(nxt)], rem), st0, tpset)
            }
        } else if (kind == 5) {
            xa_strip_la_cont(vec![nth(1, fr), nth(2, fr), val], rem, st0, tpset)
        } else if (kind == 6) {
            xa_strip_la_clauses(nth(2, fr), cons(vec![1, vec![nth(1, fr), val]], rem), st0, tpset)
        } else if (kind == 7) {
            xa_strip_la_list(nth(3, fr), cons(vec![1, vec![nth(1, fr), nth(2, fr), val]], rem), st0, tpset)
        } else {
            let hd = nth(1, fr);
            let rawps = nth(2, fr);
            let pnames = nth(3, fr);
            let hasret = nth(4, fr);
            let rawret = nth(5, fr);
            let rg = xa_wrap_lam_ret_guard(val, hasret, rawret, st0, tpset);
            let retgk = head(rg);
            let b1 = tail(rg);
            let pgs = xa_wrap_lam_param_guards(rawps, st0, tpset, None);
            let b2 = (if pgs.is_none() { b1 } else { xa_append_fast(pgs, b1) });
            let b3 = (if retgk.is_none() { b2 } else { cons(vec![sym("__xa_lam_ret"), retgk], b2) });
            xa_strip_la_cont(cons(hd, cons(pnames, b3)), rem, st0, tpset)
        }
    }
}

/// Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
/// 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
/// suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
/// `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
/// a shape it normalizes, or a malformed list it rejects).
pub fn xa_rw_need_loop(kind: Val, xs: Val, stk: Val, mode: Val) -> Val {
    if xs.is_none() {
        if stk.is_none() {
            None
        } else {
            let fr = head(stk);
            xa_rw_need_loop(head(fr), tail(fr), tail(stk), mode)
        }
    } else if pairp(xs).is_none() {
        true
    } else {
        let x = head(xs);
        let rest = tail(xs);
        if (kind == 1) {
            xa_rw_need_step(head(tail(x)), 1, rest, stk, mode)
        } else if (kind == 2) {
            if x.is_none() {
                xa_rw_need_loop(2, rest, stk, mode)
            } else if pairp(x) {
                xa_rw_need_loop(0, x, xa_rw_need_push(2, rest, stk), mode)
            } else {
                true
            }
        } else if (kind == 3) {
            if (pairp(x) && xa_mpat_rich_p(head(x)).is_none()) {
                xa_rw_need_loop(0, tail(x), xa_rw_need_push(3, rest, stk), mode)
            } else {
                true
            }
        } else if (kind == 4) {
            xa_rw_need_step(x, 3, rest, stk, mode)
        } else {
            xa_rw_need_step(x, 0, rest, stk, mode)
        }
    }
}

/// Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame).
pub fn xa_rw_need_push(kind: Val, rest: Val, stk: Val) -> Val {
    if rest.is_none() {
        stk
    } else {
        cons(cons(kind, rest), stk)
    }
}

/// Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`.
pub fn xa_rw_need_step(x: Val, kind: Val, rest: Val, stk: Val, mode: Val) -> Val {
    if pairp(x).is_none() {
        xa_rw_need_loop(kind, rest, stk, mode)
    } else if (mode == 0) {
        xa_strip_la_need_expr(x, kind, rest, stk)
    } else {
        xa_ta_rw_need_expr(x, kind, rest, stk)
    }
}

/// Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
/// (symbols are interned case-folded, so `case` keys match its name comparisons).
pub fn xa_strip_la_need_expr(x: Val, kind: Val, rest: Val, stk: Val) -> Val {
    let hd = head(x);
    let args = tail(x);
    if symbolp(hd).is_none() {
        xa_rw_need_loop(0, x, xa_rw_need_push(kind, rest, stk), 0)
    } else {
        let __xar_case_k = hd;
        if __xar_case_k == sym("quote") {
            xa_rw_need_loop(kind, rest, stk, 0)
        } else if __xar_case_k == sym("let") || __xar_case_k == sym("let*") {
            if (pairp(args) && al_truthy(&(xa_mod_bnds_pair_list_p(head(args))))) {
                xa_rw_need_loop(1, head(args), xa_rw_need_push(0, tail(args), xa_rw_need_push(kind, rest, stk)), 0)
            } else {
                true
            }
        } else if __xar_case_k == sym("cond") {
            if args.is_none() {
                xa_rw_need_loop(kind, rest, stk, 0)
            } else {
                xa_rw_need_loop(2, args, xa_rw_need_push(kind, rest, stk), 0)
            }
        } else if __xar_case_k == sym("case") {
            if pairp(args) {
                xa_rw_need_loop(4, args, xa_rw_need_push(kind, rest, stk), 0)
            } else {
                xa_rw_need_loop(kind, rest, stk, 0)
            }
        } else if __xar_case_k == sym("mv-let") {
            if (pairp(args) && pairp(tail(args))) {
                true
            } else {
                xa_rw_need_loop(kind, rest, stk, 0)
            }
        } else if __xar_case_k == sym("lambda") {
            if pairp(args) {
                true
            } else {
                xa_rw_need_loop(kind, rest, stk, 0)
            }
        } else {
            let hn = hd.to_string();
            if (hn == "__xa_vec_lit") {
                xa_rw_need_loop(kind, rest, stk, 0)
            } else if ((hn == "__xa_uniq") || (hn == "__xa_setq")) {
                if pairp(tail(args)) {
                    true
                } else {
                    xa_rw_need_loop(kind, rest, stk, 0)
                }
            } else {
                xa_rw_need_loop(0, args, xa_rw_need_push(kind, rest, stk), 0)
            }
        }
    }
}

/// Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
/// a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
pub fn xa_strip_la_defuns(names: Val, funs: Val, st0: Val) -> Val {
    if names.is_none() {
        funs
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if (frec.is_none() ||
            (nth(3, frec)).is_none() ||
            (tail(tail(tail(tail(frec)))).is_none() &&
                (xa_rw_need_loop(0, nth(3, frec), None, 0)).is_none())) {
            xa_strip_la_defuns(tail(names), funs, st0)
        } else {
            let fntps = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?gfntp:", fn_), st0) });
            let tpset = (if fntps.is_none() { None } else { xa_str_list_to_avl(fntps, None) });
            let nbody = xa_strip_la_list(nth(3, frec), None, st0, tpset);
            let nrec = vec![nth(0, frec), nth(1, frec), nth(2, frec), nbody];
            xa_strip_la_defuns(tail(names), xa_sb_put(fn_, nrec, funs), st0)
        }
    }
}

/// Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards.
pub fn xa_strip_let_ann_mod(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if (st.is_none() || (xa_sb_get_val(" ?has_let_ann", st)).is_none()) {
        mod_
    } else {
        let names = if al_truthy(&(xa_sb_has_p(" ?let_ann_fns", st))) {
            xa_sb_get_val(" ?let_ann_fns", st)
        } else {
            xa_cmod_xcmfunord(mod_)
        };
        let nfuns = xa_strip_la_defuns(names, xa_cmod_xcmfuns(mod_), st);
        let ntops = {
            let ts = xa_cmod_xcmtops(mod_);
            if (ts.is_none() || (xa_rw_need_loop(0, ts, None, 0)).is_none()) {
                ts
            } else {
                xa_strip_la_list(ts, None, st, None)
            }
        };
        let v = tail(tail(tail(mod_)));
        let mod1 = xa_cmod_with_v(mod_, map_put(map_put(v, 0, nfuns), 4, ntops));
        let nst = xa_sb_put(
            " ?has_let_ann",
            None,
            (if al_truthy(&(xa_sb_has_p(" ?let_ann_fns", st))) { map_del(st, " ?let_ann_fns") } else { st })
        );
        xa_cmod_set_typtbl(mod1, vec![head(tt), nst])
    }
}

/// Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
/// bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
pub fn xa_strict_check_raw_type_loop(stk: Val, st0: Val, ctx: Val, what: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let t0 = head(stk);
        let rem = tail(stk);
        if t0.is_none() {
            xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        } else if al_truthy(&(xa_bor_type_p(t0))) {
            xa_strict_check_raw_type_loop(cons(xa_bor_erase(t0), rem), st0, ctx, what)
        } else if (!xa_eff_token_name(t0).is_none()) {
            xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        } else if symbolp(t0) {
            let raws = string_downcase(t0.to_string());
            let low = (if al_truthy(&(xa_type_is_unique_p(t0))) { xa_type_unique_base(t0) } else { raws });
            if ((low == "any") || (low == "t")) {
                panic!("{}", concat("Strict type error in ", concat(ctx, concat(": explicit '", concat(low, concat("' is forbidden in ", what))))));
            } else if (low == "pid") {
                panic!("{}", concat("Strict type error in ", concat(ctx, concat(": bare pid requires a message type argument (pid M) in ", what))));
            } else if al_truthy(&(xa_str_in(low, "vec", "vector", "list", "map", "pair", "pvec", "fn", "function", "future", "tuple"))) {
                panic!("{}", concat("Strict type error in ", concat(ctx, concat(": unparameterized container '", concat(low, concat("' is forbidden in ", what))))));
            } else if al_truthy(&({
                let tm = (if st0.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", low), st0) });
                ((!tm.is_none()) && (nth(0, tm) > 0))
            })) {
                panic!("{}", concat("Strict type error in ", concat(ctx, concat(": unparameterized generic type '", concat(low, concat("' is forbidden in ", what))))));
            } else {
                xa_strict_check_raw_type_loop(rem, st0, ctx, what)
            }
        } else if (pairp(t0) && symbolp(head(t0))) {
            let hs = string_downcase(head(t0).to_string());
            if (hs == "quote") {
                xa_strict_check_raw_type_loop(rem, st0, ctx, what)
            } else if (hs == "fn") {
                let args = tail(t0);
                let fps = (if pairp(args) { head(args) } else { None });
                let fret = (if (pairp(args) && pairp(tail(args))) { nth(1, args) } else { None });
                let s1 = (if al_truthy(&(xa_proper_list_p(fps))) { xa_rev_prepend(fps, rem) } else { rem });
                xa_strict_check_raw_type_loop(cons(fret, s1), st0, ctx, what)
            } else {
                xa_strict_check_raw_type_loop(if al_truthy(&(xa_proper_list_p(tail(t0)))) {
                    xa_rev_prepend(tail(t0), rem)
                } else {
                    cons(tail(t0), rem)
                }, st0, ctx, what)
            }
        } else if pairp(t0) {
            xa_strict_check_raw_type_loop(cons(head(t0), cons(tail(t0), rem)), st0, ctx, what)
        } else {
            xa_strict_check_raw_type_loop(rem, st0, ctx, what)
        }
    }
}

/// Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
/// rejecting compiler-synthesized `__xa_*` bindings.
pub fn xa_strict_push_let_bnds(bnds: Val, rem: Val) -> Val {
    if pairp(bnds).is_none() {
        rem
    } else {
        let b = head(bnds);
        xa_strict_push_let_bnds(tail(bnds), (if (pairp(b) && pairp(tail(b))) { cons(nth(1, b), rem) } else { rem }))
    }
}

/// Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack.
pub fn xa_strict_push_case_cls(cls: Val, rem: Val) -> Val {
    if pairp(cls).is_none() {
        rem
    } else {
        let cl = head(cls);
        xa_strict_push_case_cls(tail(cls), (if pairp(cl) { xa_rev_prepend(tail(cl), rem) } else { rem }))
    }
}

/// Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack.
pub fn xa_strict_push_cond_cls(cls: Val, rem: Val) -> Val {
    if pairp(cls).is_none() {
        rem
    } else {
        let cl = head(cls);
        xa_strict_push_cond_cls(tail(cls), (if pairp(cl) { xa_rev_prepend(cl, rem) } else { rem }))
    }
}

/// Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`.
pub fn xa_strict_check_body_loop(stk: Val, st0: Val, fn_: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if pairp(e).is_none() {
            xa_strict_check_body_loop(rem, st0, fn_)
        } else {
            let hd = head(e);
            let args = tail(e);
            if symbolp(hd).is_none() {
                xa_strict_check_body_loop(xa_rev_prepend(e, rem), st0, fn_)
            } else {
                let hn = hd.to_string();
                if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                    xa_strict_check_body_loop(rem, st0, fn_)
                } else if ((hn == "__xa_uniq") &&
                    pairp(tail(args)) &&
                    pairp(tail(tail(args))) &&
                    pairp(nth(2, args)) &&
                    (head(nth(2, args)) == sym("quote")) &&
                    pairp(tail(nth(2, args)))) {
                    let _ok = xa_strict_check_raw_type_loop(vec![nth(1, nth(2, args))], st0, fn_, "let binding");
                    xa_strict_check_body_loop(cons(nth(1, args), rem), st0, fn_)
                } else if ((hn == "lambda") && pairp(args)) {
                    let lh = xa_parse_lambda_hdr(args);
                    let _pk = xa_strict_check_typed_binders(nth(0, lh), st0, fn_, "lambda parameter");
                    let _rk = if al_truthy(&(nth(2, lh))) {
                        xa_strict_check_raw_type_loop(vec![nth(3, lh)], st0, fn_, "lambda return type")
                    } else {
                        true
                    };
                    xa_strict_check_body_loop(xa_rev_prepend(nth(4, lh), rem), st0, fn_)
                } else if ((hn == "mv-let") && pairp(args) && pairp(tail(args))) {
                    let _bk = xa_strict_check_typed_binders(head(args), st0, fn_, "bind variable");
                    xa_strict_check_body_loop(cons(nth(1, args), xa_rev_prepend(tail(tail(args)), rem)), st0, fn_)
                } else if (((hn == "let") || (hn == "let*")) && pairp(args)) {
                    xa_strict_check_body_loop(xa_rev_prepend(tail(args), xa_strict_push_let_bnds(head(args), rem)), st0, fn_)
                } else if ((hn == "case") && pairp(args)) {
                    xa_strict_check_body_loop(cons(head(args), xa_strict_push_case_cls(tail(args), rem)), st0, fn_)
                } else if (hn == "cond") {
                    xa_strict_check_body_loop(xa_strict_push_cond_cls(args, rem), st0, fn_)
                } else {
                    xa_strict_check_body_loop(xa_rev_prepend(args, rem), st0, fn_)
                }
            }
        }
    }
}

/// Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
/// reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
pub fn xa_strict_check_typed_binders(bs: Val, st0: Val, fn_: Val, what: Val) -> Val {
    if pairp(bs).is_none() {
        true
    } else {
        let b = head(bs);
        if (pairp(b) && pairp(tail(b)) && (!(al_eq(head(b), sym("__xa_re"))))) {
            let _ok = xa_strict_check_raw_type_loop(vec![nth(1, b)], st0, fn_, concat(what, concat(" ", head(b).to_string())));
            xa_strict_check_typed_binders(tail(bs), st0, fn_, what)
        } else {
            xa_strict_check_typed_binders(tail(bs), st0, fn_, what)
        }
    }
}

/// Checks all parameter annotations of user function `fn` under `--strict-types`.
pub fn xa_strict_check_fn_params(fn_: Val, params: Val, rawps: Val, st0: Val) -> Val {
    if params.is_none() {
        true
    } else {
        let p = head(params);
        let rt = (if pairp(rawps) { head(rawps) } else { None });
        if al_truthy(&(xa_rest_marker_p(p))) {
            xa_strict_check_fn_params(fn_, tail(params), (if pairp(rawps) { tail(rawps) } else { None }), st0)
        } else if rt.is_none() {
            panic!("{}", concat("Strict type error in ", concat(fn_, concat(": missing type annotation for parameter ", p.to_string()))));
        } else {
            let _ok = xa_strict_check_raw_type_loop(vec![rt], st0, fn_, concat("parameter ", p.to_string()));
            xa_strict_check_fn_params(fn_, tail(params), (if pairp(rawps) { tail(rawps) } else { None }), st0)
        }
    }
}

/// Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`.
pub fn xa_strict_check_fields(fts: Val, st0: Val, ctx: Val) -> Val {
    if fts.is_none() {
        true
    } else if (head(fts).is_none() || (head(fts) == 0)) {
        panic!("{}", concat("Strict type error in ", concat(ctx, ": missing field type annotation")));
    } else {
        let _ok = xa_strict_check_raw_type_loop(vec![head(fts)], st0, ctx, "field");
        xa_strict_check_fields(tail(fts), st0, ctx)
    }
}

/// Checks every variant of a user `data` declaration under `--strict-types`.
pub fn xa_strict_check_data_vars(vars: Val, st0: Val, ctx: Val) -> Val {
    if vars.is_none() {
        true
    } else {
        let v = head(vars);
        let _ok = (if pairp(v) { xa_strict_check_fields(tail(v), st0, ctx) } else { true });
        xa_strict_check_data_vars(tail(vars), st0, ctx)
    }
}

/// Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
/// compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
pub fn xa_strict_check_user_types(names: Val, st0: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let nm = head(names);
        let tm = xa_sb_get_val(concat(" ?typmeta:", nm), st0);
        if (tm.is_none() || al_truthy(&(xa_trdyn_name_p(nm)))) {
            xa_strict_check_user_types(tail(names), st0)
        } else {
            let _ok = if al_truthy(&(nth(3, tm))) {
                xa_strict_check_data_vars(nth(2, tm), st0, concat("data ", nm))
            } else {
                xa_strict_check_fields(nth(2, tm), st0, concat("struct ", nm))
            };
            xa_strict_check_user_types(tail(names), st0)
        }
    }
}

/// Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`.
pub fn xa_strict_check_user_taliases(aliases: Val, st0: Val) -> Val {
    if aliases.is_none() {
        true
    } else {
        let al = head(aliases);
        let _ok = xa_strict_check_raw_type_loop(vec![tail(al)], st0, concat("type ", head(al)), "alias target");
        xa_strict_check_user_taliases(tail(aliases), st0)
    }
}

/// Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`.
pub fn xa_strict_check_defuns(names: Val, funs: Val, st0: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        let skip = (
            frec.is_none() ||
            (
                (nth(3, frec)).is_none() ||
                (
                    (
                        (fn_.len() >= 5) &&
                        ((&fn_[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")
                    ) ||
                    (
                        (!((xa_sb_get_val(concat(" ?std_fn:", fn_), st0)).is_none())) ||
                        (!((xa_sb_get_val(concat(" ?genfn:", fn_), st0)).is_none()))
                    )
                )
            )
        );
        if al_truthy(&(skip)) {
            xa_strict_check_defuns(tail(names), funs, st0)
        } else {
            let params = nth(2, frec);
            let body = nth(3, frec);
            let ghit = xa_sb_get_val(concat(" ?gfn:", fn_), st0);
            let rawps = (if ghit.is_none() { None } else { head(ghit) });
            let rawret = (if ghit.is_none() { None } else { tail(ghit) });
            let _pk = xa_strict_check_fn_params(fn_, params, rawps, st0);
            let _rk = if rawret.is_none() {
                panic!("{}", concat("Strict type error in ", concat(fn_, ": missing return type annotation")))
            } else {
                xa_strict_check_raw_type_loop(vec![rawret], st0, fn_, "return type")
            };
            let _bk = xa_strict_check_body_loop(body, st0, fn_);
            xa_strict_check_defuns(tail(names), funs, st0)
        }
    }
}

/// Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
/// `any` and bare unparameterized container types across user declarations and bodies.
pub fn xa_strict_check_mod(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let st0 = (if tt.is_none() { None } else { head(tail(tt)) });
    let _ut = xa_strict_check_user_types((if st0.is_none() { None } else { xa_sb_get_val(" ?user_types", st0) }), st0);
    let _ua = xa_strict_check_user_taliases((if st0.is_none() { None } else { xa_sb_get_val(" ?user_taliases", st0) }), st0);
    let _ud = xa_strict_check_defuns(xa_cmod_xcmfunord(mod_), xa_cmod_xcmfuns(mod_), st0);
    let tops = xa_cmod_xcmtops(mod_);
    if tops.is_none() {
        true
    } else {
        xa_strict_check_body_loop(tops, st0, "<top-level>")
    }
}

/// Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
/// closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
pub fn xa_infer_types_mod_chk_subset(mod_: Val, chk_names: Val) -> Val {
    let _cf = xa_check_strict_notc_conflict(mod_);
    let strict_p = xa_cmod_strict_types_p(mod_);
    let tt0 = xa_cmod_typtbl(mod_);
    let hasexp = (if al_truthy(&(strict_p)) { strict_p } else { (!al_truthy(&(xa_typ_table_empty_p(tt0)))) });
    let st0pre = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let untyped_ho = if hasexp.is_none() {
        if (!st0pre.is_none()) {
            if al_truthy(&(xa_sb_has_p(" ?has_ho_strong", st0pre))) {
                (xa_cmod_sandbox_p(mod_).is_none() && (xa_sb_has_p(" ?o2_transformed", st0pre)).is_none())
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if (hasexp.is_none() &&
        untyped_ho.is_none() &&
        xa_cmod_o2_p(mod_).is_none() &&
        xa_nte_needed_p(st0pre).is_none()) {
        true
    } else {
        let ft0 = (if tt0.is_none() { None } else { head(tt0) });
        let st0 = (if tt0.is_none() { None } else { head(tail(tt0)) });
        let names = xa_cmod_xcmfunord(mod_);
        let funs = xa_cmod_xcmfuns(mod_);
        let synced = xa_typ_sync_fix_loop(names, funs, ft0, xa_cmod_xcmfixparams(mod_));
        let ft0s = head(synced);
        let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod_))).is_none()));
        let _sck = if (al_truthy(&(strict_p)) &&
                notc.is_none() &&
                (st0.is_none() || (xa_sb_has_p(" ?o2_transformed", st0)).is_none())) {
            xa_strict_check_mod(mod_)
        } else {
            true
        };
        let run_gtyp = if notc.is_none() {
            if al_truthy(&(untyped_ho)) {
                untyped_ho
            } else {
                if al_truthy(&(hasexp)) {
                    if al_truthy(&(if al_truthy(&(strict_p)) {
                            strict_p
                        } else {
                            al_or(
                                xa_sb_has_p(" ?has_gen", st0),
                                || al_or(
                                    xa_sb_has_p(" ?has_ho", st0),
                                    || al_or(
                                        xa_sb_has_p(" ?has_ho_strong", st0),
                                        || if al_truthy(&(xa_nte_needed_p(st0))) {
                                            (xa_sb_has_p(" ?nt_erased", st0)).is_none()
                                        } else {
                                            None
                                        }
                                    )
                                )
                            )
                        })) {
                        (st0.is_none() || (xa_sb_has_p(" ?o2_transformed", st0)).is_none())
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        } else {
            None
        };
        let ut0 = xa_cmod_utbl(mod_);
        let msets = (if al_truthy(&(notc)) { HashMap::new() } else { (if ((!ut0.is_none()) && al_truthy(&(xa_sb_has_p(" ?saw_setq_scan", ut0)))) { {
            let sfns = xa_sb_get_val(" ?setq_fns", ut0);
            if sfns.is_none() {
                HashMap::new()
            } else {
                xa_typ_build_msets(sfns, funs, HashMap::new())
            }
        } } else { xa_typ_build_msets(names, funs, HashMap::new()) }) });
        let ft1 = (if al_truthy(&(notc)) { ft0s } else { xa_typ_infer_round(names, funs, ft0s, st0, msets) });
        let ft2 = if (al_truthy(&(notc)) || al_eq(ft1, ft0s)) {
            ft1
        } else {
            xa_typ_infer_round(names, funs, ft1, st0, msets)
        };
        let ftc0 = if (al_truthy(&(notc)) || al_eq(ft0s, ft0)) {
            ft2
        } else {
            {
                let fc1 = xa_typ_infer_round(names, funs, ft0, st0, msets);
                if al_eq(fc1, ft0) {
                    fc1
                } else {
                    xa_typ_infer_round(names, funs, fc1, st0, msets)
                }
            }
        };
        let ftc = (if al_truthy(&(notc)) { ft2 } else { xa_xif_merge_extft(ftc0, st0) });
        let stg0 = if al_truthy(&(run_gtyp)) {
            {
                let s1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod_), st0);
                if al_truthy(&(strict_p)) {
                    xa_sb_put(" ?strict_tc", true, s1)
                } else {
                    s1
                }
            }
        } else {
            st0
        };
        if (al_truthy(&(hasexp)) && notc.is_none()) {
            if al_truthy(&(xa_typ_chk_defuns_par(chk_names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod_)))) {
                if al_truthy(&(run_gtyp)) {
                    xa_gtyp_check_mod_lim_sub(names, chk_names, funs, None, ftc, stg0, msets, xa_gtyp_work_lim(mod_))
                } else {
                    true
                }
            } else {
                None
            }
        } else if al_truthy(&(run_gtyp)) {
            xa_gtyp_check_mod_lim_sub(names, chk_names, funs, None, ftc, stg0, msets, xa_gtyp_work_lim(mod_))
        } else {
            true
        }
    }
}

/// Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
/// enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
pub fn xa_infer_types_mod_opts(mod_: Val, do_chk: Val, do_f64abi: Val) -> Val {
    head(xa_infer_types_mod_core(mod_, do_chk, do_f64abi, None))
}

/// Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
/// check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
/// check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
/// (`wlim`) always checks inline.
pub fn xa_typ_gtyp_run_or_defer(defer: Val, names: Val, funs: Val, tops: Val, ft2: Val, st0: Val, msets: Val, wlim: Val) -> Val {
    if (al_truthy(&(defer)) && wlim.is_none()) {
        cons(true, vec![sym("gtyp"), names, funs, tops, ft2, st0, msets, wlim])
    } else {
        cons(xa_gtyp_check_mod_lim(names, funs, tops, ft2, st0, msets, wlim), None)
    }
}

/// `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
/// a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
/// check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
pub fn xa_infer_types_mod_core(mod_: Val, do_chk: Val, do_f64abi: Val, defer: Val) -> Val {
    let _cf = xa_check_strict_notc_conflict(mod_);
    let strict_p = xa_cmod_strict_types_p(mod_);
    let tt0 = xa_cmod_typtbl(mod_);
    let hasexp = (if al_truthy(&(strict_p)) { strict_p } else { (!al_truthy(&(xa_typ_table_empty_p(tt0)))) });
    let st0pre = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let untyped_ho = if hasexp.is_none() {
        if (!st0pre.is_none()) {
            if al_truthy(&(xa_sb_has_p(" ?has_ho_strong", st0pre))) {
                (xa_cmod_sandbox_p(mod_).is_none() && (xa_sb_has_p(" ?o2_transformed", st0pre)).is_none())
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let fixp0 = xa_cmod_xcmfixparams(mod_);
    if (hasexp.is_none() &&
        untyped_ho.is_none() &&
        xa_cmod_o2_p(mod_).is_none() &&
        xa_nte_needed_p(st0pre).is_none()) {
        if fixp0.is_none() {
            cons(mod_, None)
        } else {
            let names = xa_cmod_xcmfunord(mod_);
            let funs = xa_cmod_xcmfuns(mod_);
            let synced = xa_typ_sync_fix_loop(names, funs, None, fixp0);
            let v = tail(tail(tail(mod_)));
            let mod1 = xa_cmod_with_v(mod_, map_put(v, 17, tail(synced)));
            cons(xa_cmod_set_typtbl(mod1, vec![head(synced), None]), None)
        }
    } else {
        let ft0 = (if tt0.is_none() { None } else { head(tt0) });
        let st0 = (if tt0.is_none() { None } else { head(tail(tt0)) });
        let names = xa_cmod_xcmfunord(mod_);
        let funs = xa_cmod_xcmfuns(mod_);
        let synced = xa_typ_sync_fix_loop(names, funs, ft0, fixp0);
        let ft0s = head(synced);
        let notc = (!((xa_nth_safe(6, xa_cmod_cflags(mod_))).is_none()));
        let _sck = if (al_truthy(&(do_chk)) &&
                al_truthy(&(strict_p)) &&
                notc.is_none() &&
                (st0.is_none() || (xa_sb_has_p(" ?o2_transformed", st0)).is_none())) {
            xa_strict_check_mod(mod_)
        } else {
            true
        };
        let run_gtyp = if al_truthy(&(do_chk)) {
            if notc.is_none() {
                if al_truthy(&(untyped_ho)) {
                    untyped_ho
                } else {
                    if al_truthy(&(hasexp)) {
                        if al_truthy(&(if al_truthy(&(strict_p)) {
                                strict_p
                            } else {
                                al_or(
                                    xa_sb_has_p(" ?has_gen", st0),
                                    || al_or(
                                        xa_sb_has_p(" ?has_ho", st0),
                                        || al_or(
                                            xa_sb_has_p(" ?has_ho_strong", st0),
                                            || if al_truthy(&(xa_nte_needed_p(st0))) {
                                                (xa_sb_has_p(" ?nt_erased", st0)).is_none()
                                            } else {
                                                None
                                            }
                                        )
                                    )
                                )
                            })) {
                            (st0.is_none() || (xa_sb_has_p(" ?o2_transformed", st0)).is_none())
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
        };
        let ut0 = xa_cmod_utbl(mod_);
        let msets = (if al_truthy(&(notc)) { HashMap::new() } else { (if ((!ut0.is_none()) && al_truthy(&(xa_sb_has_p(" ?saw_setq_scan", ut0)))) { {
            let sfns = xa_sb_get_val(" ?setq_fns", ut0);
            if sfns.is_none() {
                HashMap::new()
            } else {
                xa_typ_build_msets(sfns, funs, HashMap::new())
            }
        } } else { xa_typ_build_msets(names, funs, HashMap::new()) }) });
        let ft1 = (if al_truthy(&(notc)) { ft0s } else { xa_typ_infer_round(names, funs, ft0s, st0, msets) });
        let ft2 = if (al_truthy(&(notc)) || al_eq(ft1, ft0s)) {
            ft1
        } else {
            xa_typ_infer_round(names, funs, ft1, st0, msets)
        };
        let ftc0 = if (al_truthy(&(notc)) || do_chk.is_none() || al_eq(ft0s, ft0)) {
            ft2
        } else {
            {
                let fc1 = xa_typ_infer_round(names, funs, ft0, st0, msets);
                if al_eq(fc1, ft0) {
                    fc1
                } else {
                    xa_typ_infer_round(names, funs, fc1, st0, msets)
                }
            }
        };
        let ftc = (if (al_truthy(&(notc)) || do_chk.is_none()) { ft2 } else { xa_xif_merge_extft(ftc0, st0) });
        let stg0 = if al_truthy(&(run_gtyp)) {
            {
                let s1 = xa_sb_put(" ?xfglobs", xa_cmod_xcmglobs(mod_), st0);
                if al_truthy(&(strict_p)) {
                    xa_sb_put(" ?strict_tc", true, s1)
                } else {
                    s1
                }
            }
        } else {
            st0
        };
        let okc = (if (al_truthy(&(do_chk)) && al_truthy(&(hasexp)) && notc.is_none()) { if al_truthy(&(xa_typ_chk_defuns_par(names, funs, ftc, st0, msets, xa_cmod_sandbox_p(mod_)))) {
            {
                let tops = xa_cmod_xcmtops(mod_);
                let oktop = if tops.is_none() {
                    true
                } else {
                    {
                        let tmset = xa_typ_scan_mset_loop(tops, None);
                        xa_typ_chk_loop(xa_typ_chk_push_all0(tops, None, None), vec!["<top>", ftc, st0, tmset, None, funs])
                    }
                };
                if (al_truthy(&(oktop)) && al_truthy(&(run_gtyp))) {
                    xa_typ_gtyp_run_or_defer(defer, names, funs, tops, ftc, stg0, msets, xa_gtyp_work_lim(mod_))
                } else {
                    cons(oktop, None)
                }
            }
        } else {
            cons(None, None)
        } } else { (if al_truthy(&(run_gtyp)) { xa_typ_gtyp_run_or_defer(defer, names, funs, xa_cmod_xcmtops(mod_), ftc, stg0, msets, xa_gtyp_work_lim(mod_)) } else { cons(true, None) }) });
        if al_truthy(&(head(okc))) {
            let v = tail(tail(tail(mod_)));
            let mod1 = xa_cmod_with_v(mod_, map_put(v, 17, tail(synced)));
            let mod2 = if (al_truthy(&(xa_nte_needed_p(st0))) && (xa_sb_has_p(" ?nt_erased", st0)).is_none()) {
                xa_nte_finish(xa_nte_cmod_with(mod1, ft2, st0))
            } else {
                xa_cmod_set_typtbl(mod1, vec![ft2, st0])
            };
            let mod3 = xa_strip_let_ann_mod(mod2);
            cons(
                xa_nte_assert_done((if (al_truthy(&(do_f64abi)) && notc.is_none()) { xa_o2_attach_f64abi(mod3) } else { mod3 })),
                tail(okc)
            )
        } else {
            cons(mod_, None)
        }
    }
}

/// Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
/// checking, and attaching `$f64` ABI.
pub fn xa_infer_types_mod(mod_: Val) -> Val {
    xa_infer_types_mod_opts(mod_, true, true)
}

/// Extern (sibling-module) function types recorded by the linker interface live
/// under " ?extft" in the struct table. They only feed the static type check (so
/// cross-module calls are checked like whole-program builds); they never enter
/// the fn-type table that drives code generation / calling conventions.
/// Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
/// overwriting local defs.
pub fn xa_xif_merge_extft_loop(es: Val, ft: Val) -> Val {
    if es.is_none() {
        ft
    } else {
        let e = head(es);
        xa_xif_merge_extft_loop(tail(es), (if (xa_sb_get(head(e), ft)).is_none() { xa_sb_put(head(e), tail(e), ft) } else { ft }))
    }
}

/// Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
/// codegen `ftypes` clean.
pub fn xa_xif_merge_extft(ft: Val, st: Val) -> Val {
    let h = xa_sb_get(" ?extft", st);
    if h.is_none() {
        ft
    } else {
        xa_xif_merge_extft_loop(tail(h), ft)
    }
}

/// Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all).
pub fn xa_gtyp_check_mod_lim_sub(names: Val, chk_names: Val, funs: Val, tops: Val, ft2: Val, st0: Val, msets: Val, wlim: Val) -> Val {
    let has_gen = xa_sb_has_p(" ?has_gen", st0);
    let st1 = (if st0.is_none() { HashMap::new() } else { st0 });
    let keys = map_keys(st1);
    let ix = xa_gtyp_index_all(keys, st1, HashMap::new(), HashMap::new(), HashMap::new(), None, None);
    let gidx0 = nth(0, ix);
    let tpidx0 = nth(1, ix);
    let efidx0 = nth(2, ix);
    let has_ustd = nth(3, ix);
    let has_sd = nth(4, ix);
    let gidx = (if (al_truthy(&(has_gen)) && (gidx0.len() > 0)) { gidx0 } else { None });
    let tpidx = (if (al_truthy(&(has_gen)) && (tpidx0.len() > 0)) { tpidx0 } else { None });
    let efidx = (if (al_truthy(&(has_gen)) && (efidx0.len() > 0)) { efidx0 } else { None });
    let alltp = (if gidx.is_none() { None } else { xa_sb_get_val(" ?all_tparams", st1) });
    let midx = if gidx.is_none() {
        None
    } else {
        xa_gtyp_build_mono(map_keys(gidx), gidx, tpidx, efidx, alltp, st1, HashMap::new())
    };
    let fnidx = if ft2.is_none() {
        None
    } else {
        xa_gtyp_build_ft2_norm(map_keys(ft2), ft2, gidx, has_gen, st1, HashMap::new())
    };
    let st0a = map_put(map_put(map_put(map_put(map_put(map_put(map_put(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", has_ustd), " ?has-struct-data", has_sd);
    let st0b = xa_gtyp_with_nt_noms(
        keys,
        if al_truthy(&(has_gen)) {
            xa_gtyp_with_fn_noms(
                keys,
                xa_gtyp_with_pid_noms(
                    keys,
                    xa_gtyp_with_claim_noms(keys, xa_gtyp_with_tvar_noms(keys, map_put(st0a, " ?gtyp-msets", msets)))
                )
            )
        } else {
            st0a
        }
    );
    let evtbl = (if al_truthy(&(has_gen)) { xa_gtyp_effvar_tbl(keys, st0b) } else { None });
    let st0_2 = (if evtbl.is_none() { st0b } else { map_put(st0b, " ?effcov", evtbl) });
    let eligible = xa_gtyp_infer_names(names, funs, st0_2, has_gen, None);
    let c1 = if al_truthy(&(has_gen)) {
        xa_gtyp_flag_cands(names, funs, st0_2, None, true, None)
    } else {
        None
    };
    let f1 = if c1.is_none() {
        cons(None, 1)
    } else {
        xa_gtyp_flags_fix(c1, funs, ft2, st0_2, msets, xa_gtyp_flags_seed(c1, None), 0, wlim, 1)
    };
    let r3 = if eligible.is_none() {
        f1
    } else {
        xa_gtyp_infer_mod(names, eligible, funs, ft2, st0_2, has_gen, msets, wlim, f1)
    };
    let gr3 = head(r3);
    let w3 = xa_gtyp_chk_defuns(chk_names, funs, ft2, st0_2, has_gen, msets, gr3, wlim, tail(r3));
    if tops.is_none() {
        true
    } else {
        let tmset = xa_typ_scan_mset_loop(tops, None);
        let tstate = xa_gtyp_make_state("<top>", funs, ft2, st0_2, tmset, gr3, None, None, wlim);
        let tdyn = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(tops, cons(None, None), None, None), tstate, xa_gtyp_with_fn("<top>", xa_gtyp_init_dyn(st0_2, wlim, w3)));
        let _dr = xa_gtyp_eff_tp_drain(tstate, tdyn);
        true
    }
}

