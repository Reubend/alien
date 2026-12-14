// [Alien pure view (rust) | 113 fns, 0 structs | 30 effectful]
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

/// Skip the actor-state lookup below both non-tail stack limits.
pub fn xae_depth_limit_p(d: i64, genv: Vec<Val>) -> bool {
    (if (d >= 2500) { (if (d >= 12000) { true } else { al_at(genv, 4) }) } else { None })
}

/// Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper.
pub fn xae_sync_depth(genv: Vec<Val>, d: i64) -> Vec<Val> {
    if (d == xae_genv_depth(genv)) {
        genv
    } else {
        xae_genv_with_depth(genv, d)
    }
}

/// Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call.
pub fn xae_unsync_depth(genv: Vec<Val>, g_sync: Vec<Val>, ng: Vec<Val>) -> Vec<Val> {
    if al_eq(ng, g_sync) {
        genv
    } else {
        let d0 = xae_genv_depth(genv);
        if (d0 == xae_genv_depth(ng)) {
            ng
        } else {
            xae_genv_with_depth(ng, d0)
        }
    }
}

/// Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_nt_raw_d(expr: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if pairp(expr) {
        if al_truthy(&(xae_depth_limit_m(d, genv))) {
            xae_raise("Maximum recursion depth exceeded")
        } else {
            xae_eval_raw_d(expr, lenv, genv, al_wrap((d + 1)))
        }
    } else {
        xae_eval_raw_d(expr, lenv, genv, d)
    }
}

/// Non-tail evaluation: bounds native recursion depth (clean LispError instead of
/// SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_nt_raw(expr: Val, lenv: Val, genv: Val) -> Val {
    xae_eval_nt_raw_d(expr, lenv, genv, xae_genv_depth(genv))
}

/// Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_nt_d(expr: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if symbolp(expr) {
        if (pairp(lenv) && al_eq(head(head(lenv)), expr)) {
            (tail(head(lenv)), genv)
        } else if (pairp(lenv) && pairp(tail(lenv)) && al_eq(head(head(tail(lenv))), expr)) {
            (tail(head(tail(lenv))), genv)
        } else {
            let v = xae_env_lookup(expr, lenv, genv);
            ((if al_truthy(&(functionp(v))) { xae_chk_not_trait_value(expr, v) } else { v }), genv)
        }
    } else if pairp(expr) {
        if al_truthy(&(xae_depth_limit_m(d, genv))) {
            xae_raise("Maximum recursion depth exceeded")
        } else {
            let (v, ng) = xae_eval_raw_d(expr, lenv, genv, al_wrap((d + 1)));
            (xae_single_m(v), ng)
        }
    } else {
        (expr, genv)
    }
}

/// Evaluates atoms directly and truncates any multi-value expression result to its first value.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_nt(expr: Val, lenv: Val, genv: Val) -> Val {
    xae_eval_nt_d(expr, lenv, genv, xae_genv_depth(genv))
}

/// Non-tail closure application from a builtin (pmap, xa-try, ...).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_apply_nt(fn_: Val, args: Val, genv: Val) -> Val {
    let d = xae_genv_depth(genv);
    if al_truthy(&(xae_depth_limit_p(d, genv))) {
        xae_raise("Maximum recursion depth exceeded")
    } else {
        let (v, ng) = xae_apply_tail_d(fn_, args, genv, al_wrap((d + 1)));
        (xae_single(v), ng)
    }
}

/// Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
/// cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
/// the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
/// task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
/// a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_apply_task(fn_: Val, args: Val, genv: Val) -> Val {
    let b0 = xae_genv_barrier(genv);
    let a0 = xae_genv_arena_depth(genv);
    let c0 = xae_genv_caps(genv);
    let (v, ng) = xae_apply_tail(fn_, args, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(genv, true), 0), 0));
    (v, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0))
}

/// Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_apply_task_nt(fn_: Val, args: Val, genv: Val) -> Val {
    let d = xae_genv_depth(genv);
    if al_truthy(&(xae_depth_limit_p(d, genv))) {
        xae_raise("Maximum recursion depth exceeded")
    } else {
        let (v, ng) = xae_apply_task(fn_, args, xae_genv_with_depth(genv, al_wrap((d + 1))));
        (xae_single(v), xae_genv_with_depth(ng, d))
    }
}

/// Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_seq_d(forms: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if forms.is_none() {
        (None, genv)
    } else if tail(forms).is_none() {
        xae_eval_raw_d(head(forms), lenv, genv, d)
    } else {
        let (_v, ng) = xae_eval_nt_raw_d(head(forms), lenv, genv, d);
        xae_eval_seq_d(tail(forms), lenv, ng, d)
    }
}

/// Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_args_loop_d(exprs: Val, lenv: Val, genv: Val, d: i64, acc: Val) -> Val {
    if exprs.is_none() {
        (reverse(acc), genv)
    } else if pairp(exprs) {
        let (v, ng) = xae_eval_nt_d(head(exprs), lenv, genv, d);
        xae_eval_args_loop_d(tail(exprs), lenv, ng, d, cons(v, acc))
    } else {
        xae_raise("Malformed argument list")
    }
}

/// Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_args_d(exprs: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if exprs.is_none() {
        (None, genv)
    } else if pairp(exprs) {
        let (a, ng1) = xae_eval_nt_d(head(exprs), lenv, genv, d);
        let r1 = tail(exprs);
        if r1.is_none() {
            (vec![a], ng1)
        } else if pairp(r1) {
            let (b, ng2) = xae_eval_nt_d(head(r1), lenv, ng1, d);
            let r2 = tail(r1);
            if r2.is_none() {
                (vec![a, b], ng2)
            } else if pairp(r2) {
                let (c, ng3) = xae_eval_nt_d(head(r2), lenv, ng2, d);
                let r3 = tail(r2);
                if r3.is_none() {
                    (vec![a, b, c], ng3)
                } else {
                    xae_eval_args_loop_d(r3, lenv, ng3, d, vec![c, b, a])
                }
            } else {
                xae_raise("Malformed argument list")
            }
        } else {
            xae_raise("Malformed argument list")
        }
    } else {
        xae_raise("Malformed argument list")
    }
}

/// Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation.
pub fn xae_extract_bind_lhs(lhs: Val) -> Val {
    if symbolp(lhs) {
        lhs
    } else if (pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)) && tail(tail(lhs)).is_none()) {
        let _chk = xae_validate_type_expr_bangs(head(tail(lhs)));
        head(lhs)
    } else {
        None
    }
}

/// Bind parallel let initializers against the original lexical scope, while building
/// the body scope directly in reverse binding order. Duplicate names are case-insensitive.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_let_bnds_d(bnds: Val, lenv: Val, genv: Val, d: i64, body_env: XaeLenv, seen: Val, who: Val) -> Val {
    if bnds.is_none() {
        (body_env, genv)
    } else if pairp(bnds) {
        let b = head(bnds);
        let rest = tail(bnds);
        if (seen.is_none() &&
            rest.is_none() &&
            pairp(b) &&
            symbolp(head(b)) &&
            (!head(b).is_none()) &&
            pairp(tail(b)) &&
            tail(tail(b)).is_none()) {
            let vsym = head(b);
            let (v, ng0) = xae_eval_nt_d(head(tail(b)), lenv, genv, d);
            (cons(cons(vsym, v), body_env), xae_genv_mark_hot_if(vsym, ng0))
        } else {
            let lhs = (if pairp(b) { head(b) } else { None });
            let vsym = if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
                (if symbolp(lhs) { lhs } else { xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv)) })
            } else {
                None
            };
            if (!vsym.is_none()) {
                let key = string_downcase(vsym.to_string());
                if (al_truthy(&(seen)) && seen.contains_key(key)) {
                    xae_raise(concat("Duplicate binding ", vsym.to_string(), " in ", who))
                } else {
                    let (v, ng0) = xae_eval_nt_d(head(tail(b)), lenv, genv, d);
                    let ng1 = xae_genv_mark_hot_if(vsym, ng0);
                    let next_env = cons(cons(vsym, v), body_env);
                    if symbolp(lhs) {
                        if rest.is_none() {
                            (next_env, ng1)
                        } else {
                            xae_eval_let_bnds_d(rest, lenv, ng1, d, next_env, map_put((if al_truthy(&(seen)) { seen } else { HashMap::new() }), key, true), who)
                        }
                    } else {
                        let (_ok, ng) = xae_t12_check_typed_binder(lhs, cons(cons(vsym, v), lenv), ng1, who);
                        if rest.is_none() {
                            (next_env, ng)
                        } else {
                            xae_eval_let_bnds_d(rest, lenv, ng, d, next_env, map_put((if al_truthy(&(seen)) { seen } else { HashMap::new() }), key, true), who)
                        }
                    }
                }
            } else {
                xae_raise(concat("Invalid ", who, " binding: ", xae_format_sexp(b)))
            }
        }
    } else {
        xae_raise(concat("Malformed ", who, " bindings list"))
    }
}

/// Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_letstar_bnds_d(bnds: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if bnds.is_none() {
        (lenv, genv)
    } else if pairp(bnds) {
        let b = head(bnds);
        if (pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none()) {
            let lhs = head(b);
            let vsym = (if symbolp(lhs) { lhs } else { xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv)) });
            if (!vsym.is_none()) {
                let (v, ng0) = xae_eval_nt_d(head(tail(b)), lenv, genv, d);
                let nlenv = cons(cons(vsym, v), lenv);
                let ng1 = xae_genv_mark_hot_if(vsym, ng0);
                if symbolp(lhs) {
                    xae_eval_letstar_bnds_d(tail(bnds), nlenv, ng1, d)
                } else {
                    let (_ok, ng2) = xae_t12_check_typed_binder(lhs, nlenv, ng1, "let*");
                    xae_eval_letstar_bnds_d(tail(bnds), nlenv, ng2, d)
                }
            } else {
                xae_raise(concat("Invalid let* binding: ", xae_format_sexp(b)))
            }
        } else {
            xae_raise(concat("Invalid let* binding: ", xae_format_sexp(b)))
        }
    } else {
        xae_raise("Malformed let* bindings list")
    }
}

/// Binds mv-let/bind target variables to positional multi-values, padding missing values with nil.
pub fn xae_bind_mv_vars(vars: XaeSymList, mvals: Vec<Val>, lenv: XaeLenv) -> XaeLenv {
    if vars.is_none() {
        lenv
    } else {
        let v = al_list_head_or(mvals, None);
        let rm = (if pairp(mvals) { tail(mvals) } else { None });
        xae_bind_mv_vars(tail(vars), rm, cons(cons(head(vars), v), lenv))
    }
}

/// Checks whether a case key equals any datum in a clause's datum list.
pub fn xae_case_match_list(key: Val, datums: Val) -> Val {
    if datums.is_none() {
        None
    } else if pairp(datums) {
        if al_truthy(&(xae_equal(key, head(datums)))) {
            true
        } else {
            xae_case_match_list(key, tail(datums))
        }
    } else {
        xae_raise("Malformed case datum list")
    }
}

/// Validates that a case clause datum list is a proper list before matching.
pub fn xae_case_check_datums(ds: Val) -> Val {
    if al_truthy(&(xae_case_proper_p(ds))) {
        ds
    } else {
        xae_raise("Malformed case datum list")
    }
}

/// Proper-list predicate specialized for validating case clause datum lists.
pub fn xae_case_proper_p(ds: Val) -> Val {
    if ds.is_none() {
        true
    } else if pairp(ds) {
        xae_case_proper_p(tail(ds))
    } else {
        None
    }
}

/// Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity.
pub fn xae_case_float_key_p(chd: Val) -> Val {
    if f64p(chd) {
        true
    } else if pairp(chd) {
        if f64p(head(chd)) {
            true
        } else {
            xae_case_float_key_p(tail(chd))
        }
    } else {
        None
    }
}

/// Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally.
pub fn xae_cond_default_p(tst: Val, lenv: Val, genv: Val) -> Val {
    if al_eq(tst, true) {
        (xae_lenv_find(true, lenv)).is_none()
    } else if (al_eq(tst, sym("else")) || al_eq(tst, sym("otherwise"))) {
        ((xae_lenv_find(tst, lenv)).is_none() && (!xae_genv_bindings(genv).contains_key(tst)))
    } else {
        None
    }
}

/// Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
/// task with a fresh with-arena budget.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_par_let_bnds_d(bnds: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let b0 = xae_genv_barrier(genv);
    let a0 = xae_genv_arena_depth(genv);
    let c0 = xae_genv_caps(genv);
    let (body_env, ng) = xae_eval_let_bnds_d(bnds, lenv, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(genv, true), 0), 0), d, lenv, None, "par-let");
    (body_env, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0))
}

/// Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_catch(body: Val, lenv: Val, genv: Val) -> Val {
    let d0 = xae_genv_depth(genv);
    let c0 = xae_genv_chk(genv);
    let b0 = xae_genv_barrier(genv);
    let a0 = xae_genv_arena_depth(genv);
    let caught = catch_return(|| {
        let (v, ng) = xae_eval_nt_raw(cons(sym("progn"), body), lenv, xae_genv_with_barrier(genv, None));
        vec![xae_ok_sentinel, v, ng]
    });
    if (vecp(caught) &&
        (caught.len() == 3) &&
        (al_eq(al_at(caught, 0), xae_ok_sentinel) || al_eq(al_at(caught, 0), xae_ret_sentinel))) {
        (al_at(caught, 1), xae_genv_with_arena_depth(
            xae_genv_with_barrier(xae_genv_with_chk(xae_genv_with_depth(al_at(caught, 2), d0), c0), b0),
            a0
        ))
    } else {
        return caught;
    }
}

/// Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_with_arena_d(args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let ad = xae_genv_arena_depth(genv);
    if (ad >= 64) {
        xae_raise_nonl("with-arena nesting depth exceeded")
    } else {
        let deeper = xae_genv_with_arena_depth(genv, al_wrap((ad + 1)));
        let (v, ng) = xae_eval_seq_d(args, lenv, deeper, d);
        (v, (if al_eq(ng, deeper) { genv } else { xae_genv_with_arena_depth(ng, ad) }))
    }
}

/// Binds positional call arguments to parameter names while enforcing exact arity.
pub fn xae_bind_params_loop(params: XaeSymList, args: Vec<Val>, lenv: XaeLenv, fn_name: Val, n_done: i64) -> XaeLenv {
    if params.is_none() {
        if args.is_none() {
            lenv
        } else {
            xae_raise_arity(fn_name, n_done, al_wrap((n_done + xae_proper_list_len_loop(args, 0))))
        }
    } else if args.is_none() {
        xae_raise_arity(fn_name, al_wrap((n_done + xae_proper_list_len_loop(params, 0))), n_done)
    } else {
        xae_bind_params_loop(tail(params), tail(args), cons(cons(head(params), head(args)), lenv), fn_name, al_wrap((n_done + 1)))
    }
}

/// Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
/// and raising a minimum-arity error when fewer than k arguments are supplied.
pub fn xae_pack_rest_args_loop(args: Vec<Val>, k: i64, i: i64, acc: Vec<Val>, fn_name: Val) -> Vec<Val> {
    if (i >= k) {
        xae_rev_append(acc, vec![args])
    } else if args.is_none() {
        xae_raise_arity_min(fn_name, k, i)
    } else {
        xae_pack_rest_args_loop(tail(args), k, al_wrap((i + 1)), cons(head(args), acc), fn_name)
    }
}

/// Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args.
pub fn xae_pack_rest_args(args: Vec<Val>, k: i64, fn_name: Val) -> Vec<Val> {
    if (k == 0) {
        vec![args]
    } else {
        xae_pack_rest_args_loop(args, k, 0, None, fn_name)
    }
}

/// Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
/// append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
/// slot before the call, exactly as the compiled front end packs them.
pub fn xae_large_apply_builtin_p(fn_: Val) -> bool {
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        None
    } else {
        let desc = fn_();
        if al_eq(al_at(desc, 0), sym("xae-builtin")) {
            let bn = al_at(desc, 1);
            (
                al_eq(bn, sym("+")) ||
                (
                    al_eq(bn, sym("*")) ||
                    (
                        al_eq(bn, sym("list")) ||
                        (
                            al_eq(bn, sym("vec")) ||
                            (al_eq(bn, sym("append")) || (al_eq(bn, sym("string-append")) || al_eq(bn, sym("cat"))))
                        )
                    )
                )
            )
        } else if al_eq(al_at(desc, 0), sym("xae-clo")) {
            (al_vec_get_or(desc, 12, -1) >= 0)
        } else {
            None
        }
    }
}

/// Extracts the display name of an apply target for argument-limit mismatch diagnostics.
pub fn xae_callee_apply_name(fn_: XaeCallable) -> String {
    let desc = fn_();
    if al_eq(al_at(desc, 0), sym("xae-clo")) {
        xae_arity_display_name(al_at(desc, 5))
    } else if al_eq(al_at(desc, 0), sym("xae-raw-ctor")) {
        xae_arity_display_name(al_at(desc, 6))
    } else {
        "function"
    }
}

/// Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable.
pub fn xae_raise_apply_limit(fn_: Val) -> Val {
    if ((!al_truthy(&(functionp(fn_)))) || al_truthy(&(xae_futurep(fn_)))) {
        xae_raise("Not callable")
    } else {
        xae_raise(concat("Arity mismatch: apply of ", xae_callee_apply_name(fn_), " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"))
    }
}

/// Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031.
pub fn xae_walk_apply_tail(cur: Val, cnt: i64, fn_: Val) -> Val {
    if cur.is_none() {
        cnt
    } else if pairp(cur) {
        let ncnt = al_wrap((cnt + 1));
        if (ncnt == 1031) {
            if al_truthy(&(xae_large_apply_builtin_p(fn_))) {
                xae_walk_apply_tail_unbounded(tail(cur), ncnt)
            } else {
                xae_raise_apply_limit(fn_)
            }
        } else {
            xae_walk_apply_tail(tail(cur), ncnt, fn_)
        }
    } else {
        xae_raise(concat("apply expects a proper list as its last argument, got ", xae_type_name(cur)))
    }
}

/// Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins.
pub fn xae_walk_apply_tail_unbounded(cur: Val, cnt: i64) -> Val {
    if cur.is_none() {
        cnt
    } else if pairp(cur) {
        xae_walk_apply_tail_unbounded(tail(cur), al_wrap((cnt + 1)))
    } else {
        xae_raise(concat("apply expects a proper list as its last argument, got ", xae_type_name(cur)))
    }
}

/// Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args.
pub fn xae_flatten_apply_args(fn_: Val, xs: Val, acc: Val, npfx: i64) -> Val {
    if tail(xs).is_none() {
        let last_l = head(xs);
        let _chk0 = if ((npfx > 1030) && (!al_truthy(&(xae_large_apply_builtin_p(fn_))))) {
            xae_raise_apply_limit(fn_)
        } else {
            None
        };
        let _tot = if (npfx > 1030) {
            xae_walk_apply_tail_unbounded(last_l, npfx)
        } else {
            xae_walk_apply_tail(last_l, npfx, fn_)
        };
        if acc.is_none() {
            last_l
        } else if tail(acc).is_none() {
            cons(head(acc), last_l)
        } else {
            xae_rev_append(acc, last_l)
        }
    } else {
        xae_flatten_apply_args(fn_, tail(xs), cons(head(xs), acc), al_wrap((npfx + 1)))
    }
}

/// Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_check_contract_list(exprs: Val, lenv: Val, genv: Val, kind: Val, cname: Val) -> Val {
    if exprs.is_none() {
        (true, genv)
    } else {
        let e = head(exprs);
        let (v, ng) = xae_eval_nt(e, lenv, genv);
        if al_truthy(&(v)) {
            xae_check_contract_list(tail(exprs), lenv, ng, kind, cname)
        } else {
            xae_raise(concat("Contract violation (", kind, ") in ", cname, ": ", xae_format_sexp(e)))
        }
    }
}

/// Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_check_decreases_list(exprs: Val, lenv: Val, genv: Val, cname: Val) -> Val {
    if exprs.is_none() {
        (true, genv)
    } else {
        let e = head(exprs);
        let (v, ng) = xae_eval_nt(e, lenv, genv);
        if (numberp(v) && (v >= 0)) {
            xae_check_decreases_list(tail(exprs), lenv, ng, cname)
        } else {
            xae_raise(concat("Contract violation (decreases) in ", cname, ": ", xae_format_sexp(e)))
        }
    }
}

/// Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop.
pub fn xae_bind_params_fast(params: XaeSymList, args: Vec<Val>, lenv: XaeLenv, fn_name: Val) -> XaeLenv {
    if params.is_none() {
        if args.is_none() {
            lenv
        } else {
            xae_bind_params_loop(params, args, lenv, fn_name, 0)
        }
    } else if args.is_none() {
        xae_bind_params_loop(params, args, lenv, fn_name, 0)
    } else if tail(params).is_none() {
        if tail(args).is_none() {
            cons(cons(head(params), head(args)), lenv)
        } else {
            xae_bind_params_loop(params, args, lenv, fn_name, 0)
        }
    } else if tail(args).is_none() {
        xae_bind_params_loop(params, args, lenv, fn_name, 0)
    } else if tail(tail(params)).is_none() {
        if tail(tail(args)).is_none() {
            cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv))
        } else {
            xae_bind_params_loop(params, args, lenv, fn_name, 0)
        }
    } else if tail(tail(args)).is_none() {
        xae_bind_params_loop(params, args, lenv, fn_name, 0)
    } else if tail(tail(tail(params))).is_none() {
        if tail(tail(tail(args))).is_none() {
            cons(
                cons(head(tail(tail(params))), head(tail(tail(args)))),
                cons(cons(head(tail(params)), head(tail(args))), cons(cons(head(params), head(args)), lenv))
            )
        } else {
            xae_bind_params_loop(params, args, lenv, fn_name, 0)
        }
    } else {
        xae_bind_params_loop(params, args, lenv, fn_name, 0)
    }
}

/// Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_dispatch_builtin_d(bname: Symbol, arg_vals: Val, genv: Val, d: i64) -> Val {
    let __xar_case_k = bname;
    if __xar_case_k == sym("=") {
        (xae_b_num_eq(arg_vals, genv), genv)
    } else if __xar_case_k == sym("-") {
        (xae_b_sub(arg_vals, genv), genv)
    } else if __xar_case_k == sym("+") {
        (xae_b_add(arg_vals, genv), genv)
    } else if __xar_case_k == sym("*") {
        (xae_b_mul(arg_vals, genv), genv)
    } else if __xar_case_k == sym("cons") {
        (xae_b_cons(arg_vals, genv), genv)
    } else if __xar_case_k == sym("car") {
        (xae_b_car(arg_vals, genv), genv)
    } else if __xar_case_k == sym("cdr") {
        (xae_b_cdr(arg_vals, genv), genv)
    } else if __xar_case_k == sym("list") {
        (xae_b_list(arg_vals, genv), genv)
    } else if __xar_case_k == sym("null") {
        (xae_b_null(arg_vals, genv), genv)
    } else if __xar_case_k == sym("not") {
        (xae_b_not(arg_vals, genv), genv)
    } else if __xar_case_k == sym("eq") {
        (xae_b_eq(arg_vals, genv), genv)
    } else if __xar_case_k == sym("<") {
        (xae_b_lt(arg_vals, genv), genv)
    } else if __xar_case_k == sym(">") {
        (xae_b_gt(arg_vals, genv), genv)
    } else if __xar_case_k == sym("<=") {
        (xae_b_le(arg_vals, genv), genv)
    } else if __xar_case_k == sym(">=") {
        (xae_b_ge(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx+") {
        (xae_b_fx_add(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx-") {
        (xae_b_fx_sub(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx*") {
        (xae_b_fx_mul(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx=") {
        (xae_b_fx_eq(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx<") {
        (xae_b_fx_lt(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx>") {
        (xae_b_fx_gt(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx<=") {
        (xae_b_fx_le(arg_vals, genv), genv)
    } else if __xar_case_k == sym("fx>=") {
        (xae_b_fx_ge(arg_vals, genv), genv)
    } else if __xar_case_k == sym("pairp") {
        (xae_b_pairp(arg_vals, genv), genv)
    } else if __xar_case_k == sym("equal") {
        (xae_b_equal(arg_vals, genv), genv)
    } else if __xar_case_k == sym("cadr") {
        (xae_b_cadr(arg_vals, genv), genv)
    } else if __xar_case_k == sym("cddr") {
        (xae_b_cddr(arg_vals, genv), genv)
    } else if __xar_case_k == sym("mod") {
        (xae_b_mod(arg_vals, genv), genv)
    } else if __xar_case_k == sym("get") || __xar_case_k == sym("map-get") {
        (xae_b_map_get(arg_vals, genv), genv)
    } else if __xar_case_k == sym("put") {
        (xae_b_put(arg_vals, genv), genv)
    } else if __xar_case_k == sym("map-put") {
        (xae_b_map_put(arg_vals, genv), genv)
    } else if __xar_case_k == sym("numberp") || __xar_case_k == sym("integerp") {
        (xae_b_numberp(arg_vals, genv), genv)
    } else if __xar_case_k == sym("symbolp") {
        (xae_b_symbolp(arg_vals, genv), genv)
    } else {
        let g_sync = xae_sync_depth(genv, d);
        let (v, ng) = xae_dispatch_builtin(bname, arg_vals, g_sync);
        (v, xae_unsync_depth(genv, g_sync, ng))
    }
}

/// Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
/// narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
/// non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
/// stays a tail call.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_apply_clo_caps_d(desc: Val, arg_vals: Val, genv: Val, d: i64) -> Val {
    let dc = (if (desc.len() > 13) { al_at(desc, 13) } else { -1 });
    if (al_truthy(&(fixnump(dc))) && (dc < 0)) {
        xae_apply_clo_d(desc, arg_vals, genv, d)
    } else {
        let ctx = (if (genv.len() > 18) { al_at(genv, 18) } else { 767 });
        let nctx = xae_caps_narrow(
            ctx,
            (if al_truthy(&(fixnump(dc))) { dc } else { xae_caps_resolve(dc, arg_vals, genv) })
        );
        if (nctx == ctx) {
            xae_apply_clo_d(desc, arg_vals, genv, d)
        } else {
            let (res, ng) = xae_apply_clo_d(desc, arg_vals, map_put(genv, 18, nctx), d);
            (res, map_put(ng, 18, ctx))
        }
    }
}

/// Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_apply_desc_d(desc: Val, arg_vals: Val, genv: Val, d: i64) -> Val {
    let kind = al_at(desc, 0);
    if al_eq(kind, sym("xae-clo")) {
        xae_apply_clo_caps_d(desc, arg_vals, genv, d)
    } else {
        xae_apply_desc_other_d(kind, desc, arg_vals, genv, d)
    }
}

/// Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_apply_clo_d(desc: Val, arg_vals: Val, genv: Val, d: i64) -> Val {
    let params = al_at(desc, 1);
    let body = al_at(desc, 2);
    let clenv = al_at(desc, 3);
    let cgenv = al_at(desc, 4);
    let cname = al_at(desc, 5);
    let flags = al_at(desc, 11);
    let same_env = al_eq(al_at(cgenv, 7), al_at(genv, 7));
    if ((flags == 0) && al_truthy(&(same_env))) {
        let call_lenv = xae_bind_params_fast(params, arg_vals, clenv, cname);
        if (pairp(body) && tail(body).is_none()) {
            xae_eval_raw_d(head(body), call_lenv, genv, d)
        } else {
            xae_eval_seq_d(body, call_lenv, genv, d)
        }
    } else if (al_truthy(&(same_env)) && ((flags & -135) == 0)) {
        let call_lenv = xae_bind_params_fast(params, arg_vals, clenv, cname);
        if (!((flags & 2) == 0)) {
            xae_check_ptypes(al_at(desc, 9), arg_vals, al_at(genv, 5), cname);
        }
        xae_call_typed_body_d(body, call_lenv, genv, flags, al_at(desc, 10), cname, d)
    } else {
        let reqs = al_at(desc, 6);
        let ens = al_at(desc, 7);
        let decs = al_at(desc, 8);
        let ptypes = al_at(desc, 9);
        let raw_rt = al_at(desc, 10);
        let use_genv0 = if al_truthy(&(same_env)) {
            genv
        } else {
            xae_genv_with_caps(
                xae_genv_with_arena_depth(
                    xae_genv_with_nest_try(
                        xae_genv_with_try_depth(
                            xae_genv_with_barrier(xae_genv_with_depth(cgenv, d), xae_genv_barrier(genv)),
                            xae_genv_try_depth(genv)
                        ),
                        xae_genv_nest_try(genv)
                    ),
                    xae_genv_arena_depth(genv)
                ),
                xae_genv_caps(genv)
            )
        };
        let use_genv = if ((!((flags & 32) == 0)) && (al_at(use_genv0, 16) == 0)) {
            map_put(use_genv0, 16, 1)
        } else {
            use_genv0
        };
        let chk_ctr = xae_genv_ctr(use_genv);
        let has_rt = (!((flags & 4) == 0));
        let has_lg = (!((flags & 64) == 0));
        let eff_args = if ((flags & 16) == 0) {
            arg_vals
        } else {
            xae_pack_rest_args(arg_vals, al_at(desc, 12), cname)
        };
        let call_lenv = xae_bind_params_fast(params, eff_args, clenv, cname);
        let _ptchk = if (!((flags & 2) == 0)) {
            if ((flags & 8) == 0) {
                {
                    xae_check_ptypes(ptypes, eff_args, al_at(use_genv, 5), cname);
                    if al_truthy(&(has_lg)) {
                        xae_t21_check_entry_guards(ptypes, raw_rt, eff_args, cname)
                    } else {
                        true
                    }
                }
            } else {
                xae_check_lam_ptypes(params, ptypes, eff_args, al_at(use_genv, 5))
            }
        } else {
            None
        };
        let rt = if (al_truthy(&(has_rt)) && al_truthy(&(has_lg)) && ((flags & 8) == 0)) {
            xae_t21_rt_lenvar(raw_rt, ptypes, eff_args)
        } else {
            raw_rt
        };
        if ((chk_ctr.is_none() || ((flags & 1) == 0)) && al_truthy(&(same_env))) {
            if al_truthy(&(has_rt)) {
                xae_eval_seq_rt_d(body, call_lenv, use_genv, rt, cname, d)
            } else {
                xae_eval_seq_d(body, call_lenv, use_genv, d)
            }
        } else {
            let g_sync = xae_sync_depth(use_genv, d);
            let (_rq, ng1) = if (reqs.is_none() || chk_ctr.is_none()) {
    (true, g_sync)
} else {
    xae_check_contract_list(reqs, call_lenv, g_sync, "requires", cname)
};
            let (_dc, ng2) = if (decs.is_none() || chk_ctr.is_none()) {
    (true, ng1)
} else {
    xae_check_decreases_list(decs, call_lenv, ng1, cname)
};
            if (ens.is_none() || chk_ctr.is_none()) {
                if al_truthy(&(same_env)) {
                    let ng2u = xae_unsync_depth(use_genv, g_sync, ng2);
                    if al_truthy(&(has_rt)) {
                        xae_eval_seq_rt_d(body, call_lenv, ng2u, rt, cname, d)
                    } else {
                        xae_eval_seq_d(body, call_lenv, ng2u, d)
                    }
                } else {
                    let (res, _ng3) = if al_truthy(&(has_rt)) {
    xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d)
} else {
    xae_eval_seq_d(body, call_lenv, ng2, d)
};
                    (res, genv)
                }
            } else {
                let (res, ng3) = if al_truthy(&(has_rt)) {
    xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d)
} else {
    xae_eval_seq_d(body, call_lenv, ng2, d)
};
                let ens_lenv = xae_t12_bind_ens_results(res, call_lenv);
                let (_en, ng4) = xae_check_contract_list(ens, ens_lenv, ng3, "ensures", cname);
                (res, (if al_truthy(&(same_env)) { xae_unsync_depth(use_genv, g_sync, ng4) } else { genv }))
            }
        }
    }
}

/// Tail-applies a builtin, raw constructor or trait dispatcher descriptor.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_apply_desc_other_d(kind: Val, desc: Val, arg_vals: Val, genv: Val, d: i64) -> Val {
    if al_eq(kind, sym("xae-builtin")) {
        let bname = al_at(desc, 1);
        if al_eq(bname, sym("funcall")) {
            if arg_vals.is_none() {
                xae_raise_arity_min("funcall", 1, 0)
            } else {
                xae_apply_tail_d(head(arg_vals), tail(arg_vals), genv, d)
            }
        } else if al_eq(bname, sym("apply")) {
            if (arg_vals.is_none() || tail(arg_vals).is_none()) {
                xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(arg_vals, 0))
            } else {
                xae_apply_tail_d(head(arg_vals), xae_flatten_apply_args(head(arg_vals), tail(arg_vals), None, 0), genv, d)
            }
        } else {
            xae_dispatch_builtin_d(bname, arg_vals, genv, d)
        }
    } else if al_eq(kind, sym("xae-raw-ctor")) {
        let params = al_at(desc, 1);
        let tag = al_at(desc, 2);
        let rkind = al_at(desc, 3);
        let ptypes = al_at(desc, 4);
        let cgenv = al_at(desc, 5);
        let cname = al_at(desc, 6);
        let reqs = al_at(desc, 7);
        let same_env = al_eq(xae_genv_id(cgenv), xae_genv_id(genv));
        let smap = xae_genv_structs((if al_truthy(&(same_env)) { genv } else { cgenv }));
        let clenv = xae_bind_params_fast(params, arg_vals, None, cname);
        if (!ptypes.is_none()) {
            xae_check_ptypes(ptypes, arg_vals, smap, cname);
        }
        let (_rq, ng) = if (reqs.is_none() || xae_genv_ctr(genv).is_none()) {
    (true, genv)
} else {
    xae_check_contract_list(reqs, clenv, genv, "requires", cname)
};
        (xae_make_raw_struct(rkind, apply(vec, cons(tag, arg_vals))), ng)
    } else if al_eq(kind, sym("xae-trait-disp")) {
        let tr = al_at(desc, 1);
        let m = al_at(desc, 2);
        let self_ = al_at(desc, 3);
        let ar = al_at(desc, 4);
        let n = xae_proper_list_len_loop(arg_vals, 0);
        if (!(n == ar)) {
            xae_raise(concat("Type error: trait method ", m, " expects ", ar.to_string(), " arguments"))
        } else {
            let smap = al_at(genv, 5);
            let trec = smap.get((if (desc.len() > 5) { al_at(desc, 5) } else { xae_trait_key(tr) }));
            if ((self_ == 0) && pairp(arg_vals) && al_truthy(&(xae_t18b_dyn_val_p(head(arg_vals))))) {
                xae_t18b_disp_dyn(head(arg_vals), tr, m, arg_vals, smap, genv, d)
            } else if ((!trec.is_none()) && al_truthy(&(xae_t15_mp_trait_p(trec)))) {
                xae_t15_disp_mp(trec, tr, m, arg_vals, smap, genv, d)
            } else {
                let sv = nth(self_, arg_vals);
                let rty = xae_trait_disp_key_trec(trec, tr, m, self_, arg_vals, smap);
                let ty = (if rty.is_none() { xae_trait_val_tyname(sv, smap) } else { rty });
                let impl_ = (if rty.is_none() { None } else { xae_lookup_impl(tr, ty, smap) });
                if impl_.is_none() {
                    xae_raise(concat("Type error: type ", ty, " does not implement trait ", tr, " (calling trait method ", m, ")"))
                } else {
                    let msym = (if (desc.len() > 6) { al_at(desc, 6) } else { string_to_symbol(m) });
                    let fn_ = if impl_.get(msym).is_none() {
                        None
                    } else {
                        (al_at(genv, 0)).get(xae_impl_fn_sym(tr, ty, m))
                    };
                    if (!al_truthy(&(functionp(fn_)))) {
                        xae_raise(concat("Type error: impl of trait ", tr, " for type ", ty, " defines no method ", m))
                    } else {
                        let _at = xae_trait_chk_arg_tys_trec(trec, tr, m, ty, arg_vals, smap);
                        xae_apply_tail_d(fn_, arg_vals, genv, d)
                    }
                }
            }
        }
    } else {
        xae_raise("Not callable")
    }
}

/// Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_apply_tail_d(fn_: Val, arg_vals: Val, genv: Val, d: i64) -> Val {
    if (!al_truthy(&(functionp(fn_)))) {
        xae_raise("Not callable")
    } else {
        xae_apply_desc_d(fn_(), arg_vals, genv, d)
    }
}

/// Inlines the tail entry for a plain closure body, constructing its frame only once.
// macro
pub fn xae_call_plain_body(body: Val, frame: Val, genv: Val, depth: Val) -> Val {
    vec![sym("let"), vec![vec![sym("body#"), body], vec![sym("frame#"), frame]], vec![sym("if"), vec![sym("and"), vec![sym("pairp"), sym("body#")], vec![sym("null"), vec![sym("cdr"), sym("body#")]]], vec![sym("xae-eval-raw-d"), vec![sym("car"), sym("body#")], sym("frame#"), genv, depth], vec![sym("xae-eval-seq-d"), sym("body#"), sym("frame#"), genv, depth]]]
}

/// Evaluates argument expressions before applying a descriptor through the general call path.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_eval_call_args_d(desc: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let (arg_vals, ng) = xae_eval_args_d(args, lenv, genv, d);
    xae_apply_desc_d(desc, arg_vals, ng, d)
}

/// Walks the paired formal/actual spines up to four slots before any operand is evaluated.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_call_plain_d(desc: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let params = al_at(desc, 1);
    let body = al_at(desc, 2);
    let clenv = al_at(desc, 3);
    if (params.is_none() && args.is_none()) {
        xae_call_plain_body(body, clenv, genv, d)
    } else if (!(pairp(params) && pairp(args))) {
        xae_eval_call_args_d(desc, args, lenv, genv, d)
    } else {
        let p1 = tail(params);
        let a1 = tail(args);
        if (p1.is_none() && a1.is_none()) {
            let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
            xae_call_plain_body(body, cons(cons(head(params), v0), clenv), ng1, d)
        } else if (!(pairp(p1) && pairp(a1))) {
            xae_eval_call_args_d(desc, args, lenv, genv, d)
        } else {
            let p2 = tail(p1);
            let a2 = tail(a1);
            if (p2.is_none() && a2.is_none()) {
                let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
                let (v1, ng2) = xae_eval_nt_d(head(a1), lenv, ng1, d);
                xae_call_plain_body(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, d)
            } else if (!(pairp(p2) && pairp(a2))) {
                xae_eval_call_args_d(desc, args, lenv, genv, d)
            } else {
                let p3 = tail(p2);
                let a3 = tail(a2);
                if (p3.is_none() && a3.is_none()) {
                    let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
                    let (v1, ng2) = xae_eval_nt_d(head(a1), lenv, ng1, d);
                    let (v2, ng3) = xae_eval_nt_d(head(a2), lenv, ng2, d);
                    xae_call_plain_body(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, d)
                } else if (pairp(p3) && tail(p3).is_none() && pairp(a3) && tail(a3).is_none()) {
                    let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
                    let (v1, ng2) = xae_eval_nt_d(head(a1), lenv, ng1, d);
                    let (v2, ng3) = xae_eval_nt_d(head(a2), lenv, ng2, d);
                    let (v3, ng4) = xae_eval_nt_d(head(a3), lenv, ng3, d);
                    xae_call_plain_body(body, cons(
                        cons(head(p3), v3),
                        cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)))
                    ), ng4, d)
                } else {
                    xae_eval_call_args_d(desc, args, lenv, genv, d)
                }
            }
        }
    }
}

/// Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
/// hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_call_typed_body_d(body: Val, frame: Val, genv: Val, flags: i64, rt: Val, cname: Val, d: i64) -> Val {
    if ((flags & 4) == 0) {
        xae_call_plain_body(body, frame, genv, d)
    } else if ((!((flags & 128) == 0)) &&
        (al_at(genv, 16) == 0) &&
        al_truthy(&({
            let cur = al_at(genv, 10);
            (cur.is_none() || (!(head(cur) == d)))
        }))) {
        if al_truthy(&(xae_depth_limit_m(d, genv))) {
            xae_raise("Maximum recursion depth exceeded")
        } else {
            let (res, ng) = if (pairp(body) && tail(body).is_none()) {
    xae_eval_raw_d(head(body), frame, genv, al_wrap((d + 1)))
} else {
    xae_eval_seq_d(body, frame, genv, al_wrap((d + 1)))
};
            (if (al_eq(rt, 1) && al_truthy(&(fixnump(res)))) {
                res
            } else {
                xae_check_rets(vec![rt], res, al_at(ng, 5), cname)
            }, ng)
        }
    } else {
        xae_eval_seq_rt_d(body, frame, genv, rt, cname, d)
    }
}

/// Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors.
// macro
pub fn xae_pt_ok_fast(pt: Val, v: Val) -> Val {
    vec![sym("or"), vec![sym("eq"), pt, 0], vec![sym("and"), vec![sym("eq"), pt, 1], vec![sym("fixnump"), v]]]
}

/// Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
/// without allocating an argument list or calling `xae-apply-clo-d`.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_call_typed_d(desc: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    let params = al_at(desc, 1);
    let body = al_at(desc, 2);
    let clenv = al_at(desc, 3);
    let cname = al_at(desc, 5);
    let pts = al_at(desc, 9);
    let rt = al_at(desc, 10);
    let flags = al_at(desc, 11);
    if (params.is_none() && args.is_none()) {
        xae_call_typed_body_d(body, clenv, genv, flags, rt, cname, d)
    } else if (!(pairp(params) && pairp(args))) {
        xae_eval_call_args_d(desc, args, lenv, genv, d)
    } else {
        let p1 = tail(params);
        let a1 = tail(args);
        if (p1.is_none() && a1.is_none()) {
            let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
            if ((!((flags & 2) == 0)) && pairp(pts) && (!(al_truthy(&(xae_pt_ok_fast(head(pts), v0)))))) {
                xae_check_ptypes(pts, vec![v0], al_at(ng1, 5), cname);
            }
            xae_call_typed_body_d(body, cons(cons(head(params), v0), clenv), ng1, flags, rt, cname, d)
        } else if (!(pairp(p1) && pairp(a1))) {
            xae_eval_call_args_d(desc, args, lenv, genv, d)
        } else {
            let p2 = tail(p1);
            let a2 = tail(a1);
            if (p2.is_none() && a2.is_none()) {
                let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
                let (v1, ng2) = xae_eval_nt_d(head(a1), lenv, ng1, d);
                if ((!((flags & 2) == 0)) &&
                    pairp(pts) &&
                    ((!(al_truthy(&(xae_pt_ok_fast(head(pts), v0))))) ||
                        (pairp(tail(pts)) && (!(al_truthy(&(xae_pt_ok_fast(head(tail(pts)), v1)))))))) {
                    xae_check_ptypes(pts, vec![v0, v1], al_at(ng2, 5), cname);
                }
                xae_call_typed_body_d(body, cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv)), ng2, flags, rt, cname, d)
            } else if (pairp(p2) && tail(p2).is_none() && pairp(a2) && tail(a2).is_none()) {
                let (v0, ng1) = xae_eval_nt_d(head(args), lenv, genv, d);
                let (v1, ng2) = xae_eval_nt_d(head(a1), lenv, ng1, d);
                let (v2, ng3) = xae_eval_nt_d(head(a2), lenv, ng2, d);
                if (!((flags & 2) == 0)) {
                    xae_check_ptypes(pts, vec![v0, v1, v2], al_at(ng3, 5), cname);
                }
                xae_call_typed_body_d(body, cons(cons(head(p2), v2), cons(cons(head(p1), v1), cons(cons(head(params), v0), clenv))), ng3, flags, rt, cname, d)
            } else {
                xae_eval_call_args_d(desc, args, lenv, genv, d)
            }
        }
    }
}

/// Directly evaluates up to four arguments for a plain or simple-typed same-environment closure.
// local
// !caps: (!io !fs !net !exec !actors !jit !try)
fn xae_call_fn_direct_d(fn_: Val, args: Val, lenv: Val, genv: Val, d: i64) -> Val {
    if (!al_truthy(&(functionp(fn_)))) {
        let (_arg_vals, _ng) = xae_eval_args_d(args, lenv, genv, d);
        xae_raise("Not callable")
    } else {
        let desc = fn_();
        if (al_eq(al_at(desc, 0), sym("xae-clo")) &&
            al_eq(al_at(al_at(desc, 4), 7), al_at(genv, 7)) &&
            al_truthy(&({
                let dc = (if (desc.len() > 13) { al_at(desc, 13) } else { -1 });
                al_or(
                    (if al_truthy(&(fixnump(dc))) { (dc < 0) } else { None }),
                    || xae_caps_keeps_p((if (genv.len() > 18) { al_at(genv, 18) } else { 767 }), dc)
                )
            }))) {
            let fl = al_at(desc, 11);
            if (fl == 0) {
                xae_call_plain_d(desc, args, lenv, genv, d)
            } else if ((fl & -135) == 0) {
                xae_call_typed_d(desc, args, lenv, genv, d)
            } else {
                xae_eval_call_args_d(desc, args, lenv, genv, d)
            }
        } else {
            xae_eval_call_args_d(desc, args, lenv, genv, d)
        }
    }
}

/// Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_apply_tail(fn_: Val, arg_vals: Val, genv: Val) -> Val {
    xae_apply_tail_d(fn_, arg_vals, genv, xae_genv_depth(genv))
}

/// Matches a fixed-length (list ...) pattern element-by-element against a runtime list value.
pub fn xae_match_list_elems(pats: Val, val: Val, lenv: Val, genv: Val) -> Val {
    if pats.is_none() {
        if val.is_none() {
            cons(true, lenv)
        } else {
            None
        }
    } else if (!pairp(val)) {
        None
    } else {
        let r1 = xae_match_pat(head(pats), head(val), lenv, genv);
        if r1.is_none() {
            None
        } else {
            xae_match_list_elems(tail(pats), tail(val), tail(r1), genv)
        }
    }
}

/// Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index.
pub fn xae_match_vec_elems(pats: Val, val: Val, idx: Val, n: Val, lenv: Val, genv: Val) -> Val {
    if (idx >= n) {
        cons(true, lenv)
    } else {
        let r1 = xae_match_pat(head(pats), al_at(val, idx), lenv, genv);
        if r1.is_none() {
            None
        } else {
            xae_match_vec_elems(tail(pats), val, al_wrap((idx + 1)), n, tail(r1), genv)
        }
    }
}

/// Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative.
pub fn xae_match_or_pats(pats: Val, val: Val, lenv: Val, genv: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let r1 = xae_match_pat(head(pats), val, lenv, genv);
        if al_truthy(&(r1)) {
            r1
        } else {
            xae_match_or_pats(tail(pats), val, lenv, genv)
        }
    }
}

/// Looks up a struct descriptor in the registry with case-insensitive symbol fallback.
pub fn xae_struct_lookup(s: Val, smap: XaeSymMap) -> Val {
    al_or(
        smap.get(s),
        || (if symbolp(s) { smap.get(string_to_symbol(string_downcase(s.to_string()))) } else { None })
    )
}

/// Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace.
pub fn xae_dvar_lookup(s: Val, smap: XaeSymMap) -> Val {
    if symbolp(s) {
        smap.get(string_to_symbol(concat("__dvar:", string_downcase(s.to_string()))))
    } else {
        None
    }
}

/// Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide).
pub fn xae_is_adt_variant_sym_p(s: Val, smap: XaeSymMap) -> bool {
    (!((xae_dvar_lookup(s, smap)).is_none()))
}

/// Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT.
pub fn xae_is_adt_match_p(cls: Val, smap: XaeSymMap) -> bool {
    if (cls.is_none() || (!pairp(cls))) {
        None
    } else {
        let cl = head(cls);
        if (!pairp(cl)) {
            xae_is_adt_match_p(tail(cls), smap)
        } else {
            let pat = head(cl);
            if (pairp(pat) && symbolp(head(pat))) {
                if al_truthy(&(xae_is_adt_variant_sym_p(head(pat), smap))) {
                    true
                } else {
                    xae_is_adt_match_p(tail(cls), smap)
                }
            } else if symbolp(pat) {
                let sn = string_downcase(pat.to_string());
                if ((sn == "_") || (sn == "else") || (sn == "t") || (sn == "nil")) {
                    xae_is_adt_match_p(tail(cls), smap)
                } else if al_truthy(&(xae_is_adt_variant_sym_p(pat, smap))) {
                    true
                } else {
                    xae_is_adt_match_p(tail(cls), smap)
                }
            } else {
                xae_is_adt_match_p(tail(cls), smap)
            }
        }
    }
}

/// Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
/// (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
pub fn xae_norm_top_pat(pat: Val, is_adt: Val) -> Val {
    if (symbolp(pat) && (!pat.is_none()) && (string_downcase(pat.to_string()) == "else")) {
        sym("_")
    } else if (al_truthy(&(is_adt)) && al_eq(pat, true)) {
        sym("_")
    } else {
        pat
    }
}

/// Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors.
// local
fn xae_pattern_payload(val: Val, tag: Val, n: i64, smap: XaeSymMap) -> Val {
    if (!al_truthy(&(xae_vecp(val)))) {
        None
    } else if symbolp(tag) {
        let rk = al_map_get_or(smap, string_to_symbol(concat("__raw_tag:", tag.to_string())), None);
        let raw = xae_raw_struct_p(val);
        let payload = (if rk.is_none() { (if al_truthy(&(raw)) { None } else { val }) } else { (if (al_truthy(&(raw)) && al_eq(xae_raw_struct_rkind(val), rk)) { xae_raw_struct_inner(val) } else { None }) });
        if (al_truthy(&(payload)) && (payload.len() == n) && al_eq(al_at(payload, 0), tag)) {
            payload
        } else {
            None
        }
    } else if ((!al_truthy(&(xae_raw_struct_p(val)))) && (val.len() == n) && (al_at(val, 0) == tag)) {
        val
    } else {
        None
    }
}

/// Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee.
// local
fn xae_match_constructor(hd: Val, pargs: Val, val: Val, lenv: Val, genv: Val) -> Val {
    let smap = xae_genv_structs(genv);
    let st = al_or(xae_dvar_lookup(hd, smap), || xae_struct_lookup(hd, smap));
    if st.is_none() {
        xae_raise(concat("match: unknown pattern head: ", hd.to_string()))
    } else if (!(xae_proper_list_len_loop(pargs, 0) == tail(st))) {
        xae_raise(concat("match: wrong arity for struct ", hd.to_string()))
    } else {
        let n = al_wrap((tail(st) + 1));
        let payload = xae_pattern_payload(val, head(st), n, smap);
        if al_truthy(&(payload)) {
            xae_match_vec_elems(pargs, payload, 1, n, lenv, genv)
        } else {
            None
        }
    }
}

/// Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value.
pub fn xae_match_pat(pat: Val, val: Val, lenv: Val, genv: Val) -> Val {
    if pat.is_none() {
        if val.is_none() {
            cons(true, lenv)
        } else {
            None
        }
    } else if al_eq(pat, true) {
        if al_eq(val, true) {
            cons(true, lenv)
        } else {
            None
        }
    } else if (numberp(pat) || stringp(pat)) {
        if (val == pat) {
            cons(true, lenv)
        } else {
            None
        }
    } else if symbolp(pat) {
        if al_eq(pat, sym("_")) {
            cons(true, lenv)
        } else if al_eq(pat, None) {
            if val.is_none() {
                cons(true, lenv)
            } else {
                None
            }
        } else if al_eq(pat, true) {
            if al_eq(val, true) {
                cons(true, lenv)
            } else {
                None
            }
        } else {
            let st = xae_dvar_lookup(pat, xae_genv_structs(genv));
            if (!st.is_none()) {
                let vtag = head(st);
                let nf = tail(st);
                if (!(nf == 0)) {
                    xae_raise(concat("match: wrong arity for variant ", pat.to_string()))
                } else if (al_truthy(&(xae_plain_vec_p(val))) && (val.len() == 1) && al_eq(al_at(val, 0), vtag)) {
                    cons(true, lenv)
                } else {
                    None
                }
            } else {
                cons(true, cons(cons(pat, val), lenv))
            }
        }
    } else if (!pairp(pat)) {
        if al_truthy(&(xae_equal(val, pat))) {
            cons(true, lenv)
        } else {
            None
        }
    } else {
        let hd = head(pat);
        let pargs = tail(pat);
        if (!symbolp(hd)) {
            xae_raise("match: invalid pattern")
        } else if al_eq(hd, sym("quote")) {
            if (pairp(pargs) && al_truthy(&(xae_equal(val, head(pargs))))) {
                cons(true, lenv)
            } else {
                None
            }
        } else if al_eq(hd, sym("__xa_vec_lit")) {
            if al_truthy(&(xae_equal(val, apply(vec, pargs)))) {
                cons(true, lenv)
            } else {
                None
            }
        } else if al_eq(hd, sym("list")) {
            xae_match_list_elems(pargs, val, lenv, genv)
        } else if al_eq(hd, sym("cons")) {
            if (!(pairp(pargs) && pairp(tail(pargs)) && tail(tail(pargs)).is_none())) {
                xae_raise("match: cons pattern expects 2 args")
            } else if (!pairp(val)) {
                None
            } else {
                let r1 = xae_match_pat(head(pargs), head(val), lenv, genv);
                if r1.is_none() {
                    None
                } else {
                    xae_match_pat(head(tail(pargs)), tail(val), tail(r1), genv)
                }
            }
        } else if al_eq(hd, sym("vec")) {
            let k = xae_proper_list_len_loop(pargs, 0);
            if al_truthy(&(xae_vecp(val))) {
                let iv = xae_vec_unwrap(val);
                if (iv.len() == k) {
                    xae_match_vec_elems(pargs, iv, 0, k, lenv, genv)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(hd, sym("or")) {
            xae_match_or_pats(pargs, val, lenv, genv)
        } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
            xae_t18_match_record(pat, val, lenv, genv)
        } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
            xae_t18_match_type(pat, val, lenv, genv)
        } else {
            xae_match_constructor(hd, pargs, val, lenv, genv)
        }
    }
}

/// Checks a sequence of sub-patterns for duplicate bound variable names.
pub fn xae_pat_check_dups_list(pats: Val, genv: Val, seen: Val) -> Val {
    if pats.is_none() {
        seen
    } else if (!pairp(pats)) {
        xae_raise("match: invalid pattern list")
    } else {
        xae_pat_check_dups_list(tail(pats), genv, xae_pat_check_dups(head(pats), genv, seen))
    }
}

/// Checks duplicate variables within each (or ...) alternative against the shared outer seen set.
pub fn xae_pat_check_dups_or(pats: Val, genv: Val, base_seen: Val, merged_seen: Val) -> Val {
    if pats.is_none() {
        merged_seen
    } else if (!pairp(pats)) {
        xae_raise("match: invalid or pattern")
    } else {
        let bseen = xae_pat_check_dups(head(pats), genv, base_seen);
        xae_pat_check_dups_or(tail(pats), genv, base_seen, map_merge(merged_seen, bseen))
    }
}

/// Rejects duplicate pattern variable bindings within a match arm for compiler parity.
pub fn xae_pat_check_dups(pat: Val, genv: Val, seen: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        seen
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) || al_eq(pat, None) || al_eq(pat, true)) {
            seen
        } else {
            let st = xae_dvar_lookup(pat, xae_genv_structs(genv));
            if (!st.is_none()) {
                seen
            } else if seen.contains_key(pat) {
                xae_raise(concat("Match error: duplicate pattern variable ", pat.to_string()))
            } else {
                map_put(seen, pat, true)
            }
        }
    } else if (!pairp(pat)) {
        seen
    } else {
        let hd = head(pat);
        let pargs = tail(pat);
        if (!symbolp(hd)) {
            xae_raise("match: invalid pattern")
        } else if (al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit"))) {
            if al_truthy(&(xae_case_proper_p(pargs))) {
                seen
            } else {
                xae_raise("match: invalid pattern list")
            }
        } else if al_eq(hd, sym("or")) {
            xae_pat_check_dups_or(pargs, genv, seen, seen)
        } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
            xae_t18_pat_dups_rec(pat, genv, seen)
        } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
            xae_pat_check_dups(head(xae_t18_parse_ty_pat(pat)), genv, seen)
        } else {
            xae_pat_check_dups_list(pargs, genv, seen)
        }
    }
}

/// Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
/// alternative), mirroring the compiler's binder-consistency rule.
pub fn xae_pat_or_vars(pat: Val, genv: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        if (al_eq(pat, sym("_")) || al_eq(pat, None) || al_eq(pat, true)) {
            acc
        } else {
            let st = xae_dvar_lookup(pat, xae_genv_structs(genv));
            if (!st.is_none()) {
                acc
            } else {
                map_put(acc, pat, true)
            }
        }
    } else if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        acc
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        acc
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        xae_t18_pat_or_vars_rec(pat, genv, acc)
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if pairp(tail(pat)) {
            xae_pat_or_vars(head(tail(pat)), genv, acc)
        } else {
            acc
        }
    } else if al_eq(head(pat), sym("or")) {
        if pairp(tail(pat)) {
            xae_pat_or_vars(head(tail(pat)), genv, acc)
        } else {
            acc
        }
    } else {
        xae_pat_or_vars_list(tail(pat), genv, acc)
    }
}

/// Folds xae-pat-or-vars over the sub-patterns of a compound pattern.
pub fn xae_pat_or_vars_list(pats: Val, genv: Val, acc: Val) -> Val {
    if pairp(pats) {
        xae_pat_or_vars_list(tail(pats), genv, xae_pat_or_vars(head(pats), genv, acc))
    } else {
        acc
    }
}

/// Tests whether every key of a variable list is present in a variable map.
pub fn xae_var_keys_in_p(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        true
    } else if m.contains_key(head(ks)) {
        xae_var_keys_in_p(tail(ks), m)
    } else {
        None
    }
}

/// Rejects an or-pattern alternative whose bound variables differ from the first alternative's.
pub fn xae_pat_check_or_alts(alts: Val, genv: Val, ref_: Val) -> Val {
    if alts.is_none() {
        true
    } else {
        let vs = xae_pat_or_vars(head(alts), genv, HashMap::new());
        if ((vs.len() == ref_.len()) && al_truthy(&(xae_var_keys_in_p(map_keys(vs), ref_)))) {
            xae_pat_check_or_alts(tail(alts), genv, ref_)
        } else {
            xae_raise("Match error: or-pattern alternatives must bind identical variables")
        }
    }
}

/// Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
/// raising the compiler's diagnostics.
pub fn xae_pat_check_ors(pat: Val, genv: Val) -> Val {
    if ((!pairp(pat)) || (!symbolp(head(pat)))) {
        true
    } else if (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))) {
        true
    } else if al_truthy(&(xae_t18_ty_pat_p(pat))) {
        if pairp(tail(pat)) {
            xae_pat_check_ors(head(tail(pat)), genv)
        } else {
            true
        }
    } else if al_truthy(&(xae_t18_rec_pat_p(pat))) {
        xae_pat_check_ors_list(tail(xae_t18_rec_extract_items(tail(pat), None, None)), genv)
    } else {
        if al_eq(head(pat), sym("or")) {
            if (tail(pat).is_none() || (xae_proper_list_len_loop(tail(pat), 0) < 0)) {
                xae_raise("Match error: invalid or-pattern");
            } else {
                xae_pat_check_or_alts(tail(tail(pat)), genv, xae_pat_or_vars(head(tail(pat)), genv, HashMap::new()));
            }
        } else {
            true;
        }
        xae_pat_check_ors_list(tail(pat), genv)
    }
}

/// Applies xae-pat-check-ors to each sub-pattern of a compound pattern.
pub fn xae_pat_check_ors_list(pats: Val, genv: Val) -> Val {
    if pairp(pats) {
        xae_pat_check_ors(head(pats), genv);
        xae_pat_check_ors_list(tail(pats), genv)
    } else {
        true
    }
}

/// Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards.
pub fn xae_split_match_clause(cl: Val) -> Val {
    if ((!pairp(cl)) || (xae_proper_list_len_loop(cl, 0) < 0)) {
        xae_raise("Match error: invalid match clause")
    } else {
        let pat = head(cl);
        let crest = tail(cl);
        if (pairp(crest) && symbolp(head(crest)) && (string_downcase(head(crest).to_string()) == ":when")) {
            if (!pairp(tail(crest))) {
                xae_raise("Match error: :when expects guard expression")
            } else if (!pairp(tail(tail(crest)))) {
                xae_raise("Match error: missing body after :when guard")
            } else {
                vec![pat, true, head(tail(crest)), tail(tail(crest))]
            }
        } else {
            vec![pat, None, true, crest]
        }
    }
}

/// Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards.
pub fn xae_validate_match_clauses(cls: Val, genv: Val, is_adt: Val, tpset: Val) -> Val {
    if cls.is_none() {
        true
    } else if (!pairp(cls)) {
        xae_raise("Malformed match clauses")
    } else {
        let sc = xae_split_match_clause(head(cls));
        let pat = al_at(sc, 0);
        let npat = xae_norm_top_pat(pat, al_eq(is_adt, true));
        xae_pat_check_dups(npat, genv, HashMap::new());
        xae_pat_check_ors(npat, genv);
        xae_t18_validate_pat_rt(npat, xae_genv_structs(genv), tpset, None);
        if (al_eq(is_adt, true) &&
            (!(al_truthy(&(al_at(sc, 1))))) &&
            al_eq(npat, sym("_")) &&
            pairp(tail(cls))) {
            xae_raise("Match error: unreachable arm after wildcard")
        } else {
            xae_validate_match_clauses(tail(cls), genv, is_adt, tpset)
        }
    }
}

/// Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies.
// !caps: (!io !fs !net !exec !actors !jit !try)
pub fn xae_eval_match_clauses_d(scrut: Val, cls: Val, lenv: Val, genv: Val, is_adt: Val, d: i64) -> Val {
    if cls.is_none() {
        if al_truthy(&(is_adt)) {
            xae_raise_nonl("Match failure")
        } else {
            (None, genv)
        }
    } else if (!pairp(cls)) {
        xae_raise("Malformed match clauses")
    } else {
        let sc = xae_split_match_clause(head(cls));
        let pat = al_at(sc, 0);
        let hasg = al_at(sc, 1);
        let guard = al_at(sc, 2);
        let body = al_at(sc, 3);
        let res = xae_match_pat(xae_norm_top_pat(pat, al_eq(is_adt, true)), scrut, lenv, genv);
        if res.is_none() {
            xae_eval_match_clauses_d(scrut, tail(cls), lenv, genv, is_adt, d)
        } else {
            let (alenv, ng0) = xae_t18_finish_arm_d(tail(res), lenv, genv, d);
            let mg = if ((xae_genv_hot_redef(ng0) == 0) && al_truthy(&(xae_lenv_has_hot_bi_p(alenv, lenv)))) {
                map_put(ng0, 16, 1)
            } else {
                ng0
            };
            if (!al_truthy(&(hasg))) {
                if body.is_none() {
                    (None, mg)
                } else {
                    xae_eval_seq_d(body, alenv, mg, d)
                }
            } else {
                let (gv, ng) = xae_eval_nt_d(guard, alenv, mg, d);
                if al_truthy(&(gv)) {
                    if body.is_none() {
                        (None, ng)
                    } else {
                        xae_eval_seq_d(body, alenv, ng, d)
                    }
                } else {
                    xae_eval_match_clauses_d(scrut, tail(cls), lenv, ng, is_adt, d)
                }
            }
        }
    }
}

/// Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters.
pub fn xae_known_type_sym_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = string_downcase(sym_2.to_string());
        (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "fixnum") ||
                    (
                        (s == "num") ||
                        (
                            (s == "number") ||
                            (
                                (s == "f64") ||
                                (
                                    (s == "float") ||
                                    (
                                        (s == "bool") ||
                                        (
                                            (s == "boolean") ||
                                            (
                                                (s == "str") ||
                                                (
                                                    (s == "string") ||
                                                    (
                                                        (s == "sym") ||
                                                        (
                                                            (s == "symbol") ||
                                                            (
                                                                (s == "slice") ||
                                                                (
                                                                    (s == "strbuf") ||
                                                                    (
                                                                        (s == "f64-vec") ||
                                                                        (
                                                                            (s == "i64-vec") ||
                                                                            (
                                                                                (s == "f32-vec") ||
                                                                                (
                                                                                    (s == "i32-vec") ||
                                                                                    (
                                                                                        (s == "u8-vec") ||
                                                                                        (
                                                                                            (s == "vec") ||
                                                                                            (
                                                                                                (s == "vector") ||
                                                                                                (
                                                                                                    (s == "pvec") ||
                                                                                                    (
                                                                                                        (s == "map") ||
                                                                                                        (
                                                                                                            (s == "record") ||
                                                                                                            (
                                                                                                                (s == "pid") ||
                                                                                                                (
                                                                                                                    (s == "any") ||
                                                                                                                    (
                                                                                                                        (s == "t") ||
                                                                                                                        (
                                                                                                                            (s == "nil") ||
                                                                                                                            (
                                                                                                                                (s == "_") ||
                                                                                                                                (
                                                                                                                                    (s == "list") ||
                                                                                                                                    (
                                                                                                                                        (s == "pair") ||
                                                                                                                                        (
                                                                                                                                            (s == "fn") ||
                                                                                                                                            (
                                                                                                                                                (s == "function") ||
                                                                                                                                                (
                                                                                                                                                    (s == "values") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "future") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "tuple") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "?") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "struct") ||
                                                                                                                                                                    ((s == "dyn") || ((s == "data") || ((s == "type") || ((s == "module") || (s == "import")))))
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

/// Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors).
pub fn xae_atomic_type_sym_p(sym_2: Val) -> Val {
    if (!symbolp(sym_2)) {
        None
    } else {
        let s = string_downcase(sym_2.to_string());
        (
            (s == "i64") ||
            (
                (s == "int") ||
                (
                    (s == "fixnum") ||
                    (
                        (s == "num") ||
                        (
                            (s == "number") ||
                            (
                                (s == "f64") ||
                                (
                                    (s == "float") ||
                                    (
                                        (s == "bool") ||
                                        (
                                            (s == "boolean") ||
                                            (
                                                (s == "str") ||
                                                (
                                                    (s == "string") ||
                                                    (
                                                        (s == "sym") ||
                                                        (
                                                            (s == "symbol") ||
                                                            (
                                                                (s == "slice") ||
                                                                (
                                                                    (s == "f64-vec") ||
                                                                    (
                                                                        (s == "i64-vec") ||
                                                                        (
                                                                            (s == "f32-vec") ||
                                                                            (
                                                                                (s == "i32-vec") ||
                                                                                (
                                                                                    (s == "u8-vec") ||
                                                                                    (
                                                                                        (s == "vec") ||
                                                                                        (
                                                                                            (s == "vector") ||
                                                                                            (
                                                                                                (s == "pvec") ||
                                                                                                (
                                                                                                    (s == "map") ||
                                                                                                    (
                                                                                                        (s == "pid") ||
                                                                                                        (
                                                                                                            (s == "any") ||
                                                                                                            (
                                                                                                                (s == "t") ||
                                                                                                                (
                                                                                                                    (s == "nil") ||
                                                                                                                    (
                                                                                                                        (s == "_") ||
                                                                                                                        (
                                                                                                                            (s == "list") ||
                                                                                                                            ((s == "pair") || ((s == "fn") || ((s == "function") || ((s == "future") || (s == "strbuf")))))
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
        )
    }
}

/// Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
/// `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
/// list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
/// `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
pub fn xae_user_type_name_clash_p(sym_2: Val) -> bool {
    if al_truthy(&(xae_known_type_sym_p(sym_2))) {
        {
            let s = string_downcase(sym_2.to_string());
            (!((s == "num") || (s == "number")))
        }
    } else {
        None
    }
}

/// Lists the container base types eligible for ! uniqueness/FBIP annotations.
pub fn xae_type_fbip_base_p(s: Val) -> Val {
    (
        (s == "vec") ||
        (
            (s == "map") ||
            (
                (s == "record") ||
                (
                    (s == "strbuf") ||
                    (
                        (s == "i64-vec") ||
                        ((s == "f64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
                    )
                )
            )
        )
    )
}

/// Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations).
pub fn xae_sym_bang_p(x: Val) -> Val {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() > 0) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation.
pub fn xae_type_has_top_bang_p(texpr: Val) -> bool {
    al_or(xae_sym_bang_p(texpr), || (if pairp(texpr) { xae_sym_bang_p(head(texpr)) } else { None }))
}

/// Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2).
pub fn xae_fn_eff_sym_shape_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = x.to_string();
            ((s.len() >= 2) && (al_at(s, 0) == 33))
        }
    } else {
        None
    }
}

/// Checks whether a non-empty list is a proper list of !-prefixed effect symbols.
pub fn xae_fn_eff_list_shape_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && al_truthy(&(xae_fn_eff_sym_shape_p(head(xs))))) {
        xae_fn_eff_list_shape_p(tail(xs))
    } else {
        None
    }
}

/// Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax.
pub fn xae_fn_eff_shape_p(eff: Val) -> bool {
    if eff.is_none() {
        true
    } else if al_truthy(&(xae_fn_eff_sym_shape_p(eff))) {
        true
    } else if pairp(eff) {
        xae_fn_eff_list_shape_p(eff)
    } else {
        None
    }
}

/// Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation.
pub fn xae_validate_fn_eff_shape(eff: Val) -> Val {
    if al_truthy(&(xae_fn_eff_shape_p(eff))) {
        true
    } else {
        xae_raise(concat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)))
    }
}

/// Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset.
pub fn xae_validate_fn_eff_list(xs: Val, effset: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        xae_raise("Type error: invalid fn effect list")
    } else {
        let c = head(xs);
        if (!al_truthy(&(xae_fn_eff_sym_shape_p(c)))) {
            xae_raise(concat("Type error: invalid fn effect specifier ", xae_format_sexp(c)))
        } else {
            let low = string_downcase(c.to_string());
            let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (al_truthy(&(xae_cap_name_valid_p(base))) || effset.contains_key(low)) {
                xae_validate_fn_eff_list(tail(xs), effset)
            } else {
                xae_raise(concat("Type error: unknown effect ", low))
            }
        }
    }
}

/// Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e.
pub fn xae_validate_fn_eff(eff: Val, effset: Val) -> Val {
    if eff.is_none() {
        true
    } else if symbolp(eff) {
        if (!al_truthy(&(xae_fn_eff_sym_shape_p(eff)))) {
            xae_raise(concat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)))
        } else {
            let low = string_downcase(eff.to_string());
            let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((base == "pure") || al_truthy(&(xae_cap_name_valid_p(base))) || effset.contains_key(low)) {
                true
            } else {
                xae_raise(concat("Type error: unknown effect ", low))
            }
        }
    } else if pairp(eff) {
        xae_validate_fn_eff_list(eff, effset)
    } else {
        xae_raise(concat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)))
    }
}

/// Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name.
pub fn xae_check_bang_type(typ: Val) -> Val {
    let s = (if stringp(typ) { typ } else { typ.to_string() });
    let base = if (s.len() > 1) {
        string_downcase((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        ""
    };
    if al_truthy(&(xae_type_fbip_base_p(base))) {
        base
    } else {
        xae_raise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec")
    }
}

/// Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)).
pub fn xae_validate_type_expr_list(xs: Val, allow_bang: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_validate_type_expr_bangs_in(head(xs), allow_bang, None);
        xae_validate_type_expr_list(tail(xs), allow_bang)
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args.
pub fn xae_validate_type_expr_bangs_in(texpr: Val, allow_bang: Val, allow_val: Val) -> Val {
    if texpr.is_none() {
        if al_eq(allow_bang, true) {
            true
        } else {
            xae_raise("Type error: invalid type argument nil")
        }
    } else if symbolp(texpr) {
        let s = string_downcase(texpr.to_string());
        if al_truthy(&(xae_sym_bang_p(texpr))) {
            if al_eq(allow_bang, true) {
                xae_check_bang_type(texpr);
                true
            } else {
                xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            }
        } else if ((s == "?") || (s == "tuple") || (s == "dyn")) {
            xae_raise(concat("Type error: invalid type expression ", s))
        } else if (!(al_eq(allow_bang, true))) {
            if ((s == "values") ||
                (s == "struct") ||
                (s == "data") ||
                (s == "type") ||
                (s == "module") ||
                (s == "import") ||
                (s == "_") ||
                (s == "nil") ||
                (s == "t")) {
                xae_raise(concat("Type error: invalid type argument ", s))
            } else {
                true
            }
        } else {
            true
        }
    } else if pairp(texpr) {
        if (symbolp(head(texpr)) && (!head(texpr).is_none()) && (xae_proper_list_len_loop(texpr, 0) >= 0)) {
            let hd = head(texpr);
            let args = tail(texpr);
            let isb = xae_sym_bang_p(hd);
            let s = (if al_truthy(&(isb)) { xae_check_bang_type(hd) } else { string_downcase(hd.to_string()) });
            let n = xae_proper_list_len_loop(args, 0);
            if al_truthy(&(xae_t12_quote_type_p(texpr))) {
                xae_t12_chk_singleton(texpr);
                true
            } else if al_truthy(&(xae_t12_refine_shape_p(texpr))) {
                xae_validate_type_expr_bangs_in(head(texpr), None, None)
            } else if (al_truthy(&(isb)) && (!(al_eq(allow_bang, true)))) {
                xae_raise("Type error: uniqueness annotation ! is only allowed at top level")
            } else if (al_truthy(&(isb)) && (s == "vec")) {
                if (n == 1) {
                    xae_validate_type_expr_list(args, None)
                } else if al_truthy(&(xae_vec_len_form_p(args, n, "!vec"))) {
                    xae_validate_type_expr_bangs_in(head(args), None, None)
                } else {
                    xae_raise("Type error: !vec expects 1 type argument")
                }
            } else if (al_truthy(&(isb)) && (s == "map")) {
                if (!(n == 2)) {
                    xae_raise("Type error: !map expects 2 type arguments")
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if (al_truthy(&(isb)) && al_truthy(&(xae_typed_vec_head_p(s)))) {
                if al_truthy(&(xae_typed_vec_len_form_p(args, n, concat("!", s)))) {
                    true
                } else {
                    xae_raise(concat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
                }
            } else if al_truthy(&(isb)) {
                xae_raise(concat("Type error: uniqueness annotation !", s, " cannot be parameterized"))
            } else if (s == "vec") {
                if (n == 1) {
                    xae_validate_type_expr_list(args, None)
                } else if al_truthy(&(xae_vec_len_form_p(args, n, "vec"))) {
                    xae_validate_type_expr_bangs_in(head(args), None, None)
                } else {
                    xae_raise("Type error: vec expects 1 type argument")
                }
            } else if al_truthy(&(xae_typed_vec_head_p(s))) {
                if al_truthy(&(xae_typed_vec_len_form_p(args, n, s))) {
                    true
                } else {
                    xae_raise(concat("Type error: type ", s, " expects 0 type arguments, got ", n.to_string()))
                }
            } else if ((s == "list") || (s == "pvec") || (s == "?") || (s == "future")) {
                if (!(n == 1)) {
                    xae_raise(concat("Type error: ", s, " expects 1 type argument"))
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if ((s == "map") || (s == "pair")) {
                if (!(n == 2)) {
                    xae_raise(concat("Type error: ", s, " expects 2 type arguments"))
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if (s == "pid") {
                if (!(n == 1)) {
                    xae_raise("Type error: pid expects 1 type argument")
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if (s == "or") {
                if (n < 2) {
                    xae_raise("Type error: or expects at least 2 type arguments")
                } else if (!al_truthy(&(xae_union_has_nonnil_p(args)))) {
                    xae_raise("Type error: union type or cannot contain only nil")
                } else {
                    xae_validate_union_members_shape(args)
                }
            } else if (s == "values") {
                if (!al_truthy(&(allow_val))) {
                    xae_raise(concat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(texpr)))
                } else if (n < 1) {
                    xae_raise("Type error: values expects at least 1 type argument")
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if (s == "tuple") {
                if (n < 1) {
                    xae_raise("Type error: tuple expects at least 1 type argument")
                } else {
                    xae_validate_type_expr_list(args, None)
                }
            } else if (s == "struct") {
                if ((!(n == 1)) || (!symbolp(head(args))) || head(args).is_none()) {
                    xae_raise("Type error: invalid struct type specifier")
                } else {
                    true
                }
            } else if (s == "dyn") {
                xae_t18b_validate_dyn_bangs(texpr, args)
            } else if ((s == "fn") || (s == "function")) {
                if (((!(n == 2)) && (!(n == 3))) || (xae_proper_list_len_loop(head(args), 0) < 0)) {
                    xae_raise(concat("Type error: invalid ", s, " type specifier"))
                } else {
                    xae_validate_type_expr_list(head(args), None);
                    xae_validate_type_expr_bangs_in(head(tail(args)), None, true);
                    if (n == 3) {
                        xae_validate_fn_eff_shape(nth(2, args))
                    } else {
                        true
                    }
                }
            } else {
                xae_validate_targ_list_shape(args)
            }
        } else {
            xae_raise(concat("Type error: invalid type expression ", xae_format_sexp(texpr)))
        }
    } else {
        if al_eq(allow_bang, true) {
            xae_raise(concat("Type error: invalid type expression ", xae_format_sexp(texpr)))
        } else {
            xae_raise(concat("Type error: invalid type argument ", xae_format_sexp(texpr)))
        }
    }
}

/// Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments.
pub fn xae_validate_type_expr_bangs(texpr: Val) -> Val {
    xae_validate_type_expr_bangs_in(texpr, true, None)
}

/// Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or).
pub fn xae_builtin_type_ctor_p(s: Val) -> Val {
    (
        (s == "vec") ||
        (
            (s == "pvec") ||
            (
                (s == "list") ||
                (
                    (s == "map") ||
                    (
                        (s == "pair") ||
                        (
                            (s == "values") ||
                            (
                                (s == "fn") ||
                                (
                                    (s == "function") ||
                                    (
                                        (s == "struct") ||
                                        (
                                            (s == "dyn") ||
                                            ((s == "?") || ((s == "tuple") || ((s == "future") || ((s == "pid") || (s == "or")))))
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

/// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
pub fn xae_vec_len_max() -> i64 {
    1048576
}

/// Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
/// Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
/// error), and a range error for an out-of-bounds integer.
pub fn xae_vec_len_index_p(x: Val, disp: String) -> bool {
    if al_truthy(&(xae_t21_f64_lit_p(x))) {
        None
    } else if pairp(x) {
        xae_t21_parse_data(x, None);
        true
    } else if al_truthy(&(xae_t12_len_sym_p(x))) {
        true
    } else if ((!numberp(x)) || f64p(x)) {
        None
    } else if ((x >= 0) && (x <= xae_vec_len_max())) {
        true
    } else {
        xae_raise(concat("Type error: ", disp, " length index ", x.to_string(), " is out of range 0..", xae_vec_len_max().to_string()))
    }
}

/// Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation.
pub fn xae_vec_len_ok_p(x: Val) -> bool {
    al_or(
        xae_t12_len_sym_p(x),
        || al_or(
            xae_t21_len_shape_p(x),
            || (numberp(x) && ((!f64p(x)) && ((x >= 0) && (x <= xae_vec_len_max()))))
        )
    )
}

/// Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4).
pub fn xae_typed_vec_head_p(s: String) -> bool {
    (
        (s == "f64-vec") ||
        ((s == "i64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
    )
}

/// Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name.
pub fn xae_typed_vec_pfx(s: String) -> String {
    if (s == "f64-vec") {
        "f64vn:"
    } else if (s == "i64-vec") {
        "i64vn:"
    } else if (s == "f32-vec") {
        "f32vn:"
    } else if (s == "i32-vec") {
        "i32vn:"
    } else {
        "u8vn:"
    }
}

/// True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index.
pub fn xae_vec_len_form_p(args: Val, n: i64, disp: String) -> bool {
    (if (n == 2) { xae_vec_len_index_p(head(tail(args)), disp) } else { None })
}

/// True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index.
pub fn xae_typed_vec_len_form_p(args: Val, n: i64, disp: String) -> bool {
    (if (n == 1) { xae_vec_len_index_p(head(args), disp) } else { None })
}

/// Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
/// apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
pub fn xae_eff_sym_shape_p(x: Val) -> bool {
    if al_truthy(&(xae_sym_bang_p(x))) {
        {
            let base = xae_unbang_type_str(x);
            ((base.len() > 0) && (!al_truthy(&(xae_type_fbip_base_p(base)))))
        }
    } else {
        None
    }
}

/// True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`).
pub fn xae_eff_list_elems_shape_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        let h = head(xs);
        if al_truthy(&(xae_eff_sym_shape_p(h))) {
            if (!(xae_unbang_type_str(h) == "pure")) {
                xae_eff_list_elems_shape_p(tail(xs))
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

/// Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`.
pub fn xae_eff_arg_shape_p(x: Val) -> bool {
    al_or(xae_eff_sym_shape_p(x), || (if pairp(x) { xae_eff_list_elems_shape_p(x) } else { None }))
}

/// Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params.
pub fn xae_eff_list_type_arg_p(xs: Val, effset: Val) -> bool {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        let low = string_downcase(head(xs).to_string());
        let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if al_truthy(&(al_or(xae_cap_name_valid_p(base), || effset.contains_key(low)))) {
            xae_eff_list_type_arg_p(tail(xs), effset)
        } else {
            None
        }
    } else {
        None
    }
}

/// True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only).
pub fn xae_eff_list_shape_p(x: Val) -> bool {
    (if pairp(x) { xae_eff_list_elems_shape_p(x) } else { None })
}

/// True when a lowercased parameter string from a declaration header is an `!e` effect parameter.
pub fn xae_tparam_is_eff_p(s: String) -> bool {
    ((s.len() > 1) && (al_at(s, 0) == 33))
}

/// Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
/// a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
pub fn xae_eff_type_arg_p(x: Val, effset: Val) -> bool {
    if al_truthy(&(xae_eff_sym_shape_p(x))) {
        let low = string_downcase(x.to_string());
        let base = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (base == "pure") {
            true
        } else {
            al_or(xae_cap_name_valid_p(base), || effset.contains_key(low))
        }
    } else if (pairp(x) && al_truthy(&(xae_eff_list_elems_shape_p(x)))) {
        xae_eff_list_type_arg_p(x, effset)
    } else {
        None
    }
}

/// Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
/// Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
/// only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
/// expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
/// symbol or a non-empty effect list, and value slots reject every effect argument.
pub fn xae_validate_targ_pos(x: Val, fp: Val, is_alias: Val, tname: String, smap: Val, tpset: Val, effset: Val) -> Val {
    if fp.is_none() {
        if al_truthy(&(xae_eff_arg_shape_p(x))) {
            if al_truthy(&(xae_eff_type_arg_p(x, effset))) {
                true
            } else {
                xae_raise(concat("Type error: unknown effect ", string_downcase(x.to_string())))
            }
        } else {
            xae_validate_type_expr(x, smap, tpset, effset, true, None)
        }
    } else if al_truthy(&(xae_tparam_is_eff_p(fp))) {
        if al_truthy(&(is_alias)) {
            true
        } else if x.is_none() {
            xae_raise("Type error: invalid type argument nil")
        } else if al_truthy(&(xae_eff_arg_shape_p(x))) {
            if al_truthy(&(xae_eff_type_arg_p(x, effset))) {
                true
            } else {
                xae_raise(concat("Type error: unknown effect ", string_downcase(x.to_string())))
            }
        } else {
            xae_raise(concat("Type error: type ", tname, " expects an effect argument for ", fp, ", got ", xae_format_sexp(x)))
        }
    } else {
        xae_validate_type_expr(x, smap, tpset, effset, true, None)
    }
}

/// Validates every positional argument of a user-declared parameterized type against its formal parameters.
pub fn xae_validate_targ_list_pos(xs: Val, dparams: Val, is_alias: Val, tname: String, smap: Val, tpset: Val, effset: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        xae_validate_targ_pos(head(xs), (if pairp(dparams) { head(dparams) } else { None }), is_alias, tname, smap, tpset, effset);
        xae_validate_targ_list_pos(tail(xs), (if pairp(dparams) { tail(dparams) } else { None }), is_alias, tname, smap, tpset, effset)
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet.
pub fn xae_validate_targ_list_shape(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if (head(xs).is_none() ||
            al_truthy(&(xae_eff_arg_shape_p(head(xs)))) ||
            al_truthy(&(xae_eff_list_shape_p(head(xs))))) {
            true;
        } else {
            xae_validate_type_expr_bangs_in(head(xs), None, None);
        }
        xae_validate_targ_list_shape(tail(xs))
    } else {
        xae_raise("Type error: malformed type argument list")
    }
}

/// Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
/// rejecting reserved names, slashes, concrete capability binders, and duplicates.
pub fn xae_parse_tparams_loop(ps: Val, nstr: Val, seen: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        if (!symbolp(p)) {
            xae_raise(concat("Type error: invalid type parameter ", p.to_string(), " in ", nstr))
        } else {
            let raw = p.to_string();
            let low = string_downcase(raw);
            if al_truthy(&(xae_t15_kw_sym_p(low))) {
                xae_raise(concat("Type error: keyword ", low, " is not a type parameter"))
            } else if ((raw.len() == 0) || (string_find(raw, "/", 0) >= 0)) {
                xae_raise(concat("Type error: invalid type parameter ", raw, " in ", nstr))
            } else if (al_at(raw, 0) == 33) {
                let base = if (low.len() > 1) {
                    (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((base.len() == 0) ||
                    (base == "pure") ||
                    (base == "unique") ||
                    al_truthy(&(xae_cap_name_valid_p(base))) ||
                    al_truthy(&(xae_type_fbip_base_p(base)))) {
                    xae_raise(concat("Type error: invalid effect parameter ", raw, " in ", nstr))
                } else if seen.contains_key(low) {
                    xae_raise(concat("Type error: duplicate effect parameter ", low, " in ", nstr))
                } else {
                    xae_parse_tparams_loop(tail(ps), nstr, map_put(seen, low, true), cons(low, acc))
                }
            } else if al_truthy(&(xae_known_type_sym_p(p))) {
                xae_raise(concat("Type error: invalid type parameter ", raw, " in ", nstr))
            } else if seen.contains_key(low) {
                xae_raise(concat("Type error: duplicate type parameter ", low, " in ", nstr))
            } else {
                xae_parse_tparams_loop(tail(ps), nstr, map_put(seen, low, true), cons(low, acc))
            }
        }
    }
}

/// Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
/// reserved type names, and repeats.
pub fn xae_parse_tcon_traits(ts: Val, nstr: String, low: String, seen: Val, acc: Val) -> Val {
    if ts.is_none() {
        reverse(acc)
    } else {
        let tr = head(ts);
        if ((!symbolp(tr)) ||
            tr.is_none() ||
            al_eq(tr, true) ||
            al_truthy(&(xae_sym_bang_p(tr))) ||
            al_truthy(&(xae_user_type_name_clash_p(tr)))) {
            xae_raise(concat("Type error: invalid trait constraint on type parameter ", low, " in ", nstr))
        } else {
            let tlow = string_downcase(tr.to_string());
            if seen.contains_key(tlow) {
                xae_raise(concat("Type error: duplicate trait constraint ", tlow, " on type parameter ", low, " in ", nstr))
            } else {
                xae_parse_tcon_traits(tail(ts), nstr, low, map_put(seen, tlow, true), cons(tlow, acc))
            }
        }
    }
}

/// Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits).
pub fn xae_parse_tcon_entry(p: Val, nstr: String, seen: Val) -> Val {
    if ((xae_proper_list_len_loop(p, 0) < 2) || (!symbolp(head(p))) || head(p).is_none()) {
        xae_raise(concat("Type error: malformed trait constraint in ", nstr))
    } else {
        let raw = head(p).to_string();
        let low = string_downcase(raw);
        if ((raw.len() == 0) ||
            (string_find(raw, "/", 0) >= 0) ||
            (al_at(raw, 0) == 33) ||
            al_truthy(&(xae_known_type_sym_p(head(p))))) {
            xae_raise(concat("Type error: invalid type parameter ", raw, " in ", nstr))
        } else if seen.contains_key(low) {
            xae_raise(concat("Type error: duplicate type parameter ", low, " in ", nstr))
        } else {
            (low, xae_parse_tcon_traits(tail(p), nstr, low, HashMap::new(), None))
        }
    }
}

/// Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
/// parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
pub fn xae_parse_fn_tparams_loop(ps: Val, nstr: Val, seen: Val, tpacc: Val, epacc: Val, cacc: Val) -> Val {
    if ps.is_none() {
        (reverse(tpacc), reverse(epacc), reverse(cacc), None)
    } else {
        let p = head(ps);
        if pairp(p) {
            let (clow, ctraits) = xae_parse_tcon_entry(p, nstr, seen);
            xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, clow, true), cons(clow, tpacc), epacc, cons(cons(clow, ctraits), cacc))
        } else if (!symbolp(p)) {
            xae_raise(concat("Type error: invalid type parameter ", p.to_string(), " in ", nstr))
        } else {
            let raw = p.to_string();
            let low = string_downcase(raw);
            if (low == ":where") {
                let wc = xae_t15_parse_where_tail(tail(ps), nstr, seen);
                (reverse(tpacc), reverse(epacc), reverse(cacc), wc)
            } else if al_truthy(&(xae_t15_kw_sym_p(low))) {
                xae_raise(concat("Type error: keyword ", low, " is not a type parameter"))
            } else if ((raw.len() == 0) || (string_find(raw, "/", 0) >= 0)) {
                xae_raise(concat("Type error: invalid type parameter ", raw, " in ", nstr))
            } else if (al_at(raw, 0) == 33) {
                let base = if (low.len() > 1) {
                    (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                if ((base.len() == 0) ||
                    (base == "pure") ||
                    (base == "unique") ||
                    al_truthy(&(xae_cap_name_valid_p(base))) ||
                    al_truthy(&(xae_type_fbip_base_p(base)))) {
                    xae_raise(concat("Type error: invalid effect parameter ", raw, " in ", nstr))
                } else if seen.contains_key(low) {
                    xae_raise(concat("Type error: duplicate effect parameter ", low, " in ", nstr))
                } else {
                    xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, low, true), tpacc, cons(low, epacc), cacc)
                }
            } else if al_truthy(&(xae_known_type_sym_p(p))) {
                xae_raise(concat("Type error: invalid type parameter ", raw, " in ", nstr))
            } else if seen.contains_key(low) {
                xae_raise(concat("Type error: duplicate type parameter ", low, " in ", nstr))
            } else {
                xae_parse_fn_tparams_loop(tail(ps), nstr, map_put(seen, low, true), cons(low, tpacc), epacc, cacc)
            }
        }
    }
}

/// Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams).
pub fn xae_parse_type_hdr(hdr: Val, errpfx: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        let raw = hdr.to_string();
        let _chk = xae_t15_chk_decl_type_name(raw, errpfx);
        vec![string_downcase(raw), 0, None]
    } else if (pairp(hdr) &&
        (xae_proper_list_len_loop(hdr, 0) >= 0) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none())) {
        let raw = head(hdr).to_string();
        let _chk = xae_t15_chk_decl_type_name(raw, errpfx);
        let nstr = string_downcase(raw);
        if (!pairp(tail(hdr))) {
            xae_raise(concat("Type error: generic ", nstr, " expects at least 1 type parameter"))
        } else {
            let tps = xae_parse_tparams_loop(tail(hdr), nstr, HashMap::new(), None);
            vec![nstr, xae_proper_list_len_loop(tps, 0), tps]
        }
    } else {
        xae_raise(concat(errpfx, ": expected type name"))
    }
}

/// Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid.
pub fn xae_def_hdr_name(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        hdr
    } else if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) {
        head(hdr)
    } else {
        None
    }
}

/// Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
/// #(name-sym tparams tpset eparams effset constraints where-constraints).
pub fn xae_parse_fn_hdr(hdr: Val) -> Val {
    if (symbolp(hdr) && (!hdr.is_none())) {
        vec![hdr, None, HashMap::new(), None, HashMap::new(), None, None]
    } else if pairp(hdr) {
        if (xae_proper_list_len_loop(hdr, 0) < 0) {
            xae_raise("Type error: malformed generic function header")
        } else if ((!symbolp(head(hdr))) || head(hdr).is_none()) {
            xae_raise("Type error: invalid generic function header")
        } else if (!pairp(tail(hdr))) {
            xae_raise(concat("Type error: generic ", string_downcase(head(hdr).to_string()), " expects at least 1 type parameter"))
        } else {
            let nstr = string_downcase(head(hdr).to_string());
            let (tps, eps, cns, wcons) = xae_parse_fn_tparams_loop(tail(hdr), nstr, HashMap::new(), None, None, None);
            let tpset = xae_tparam_set(tps, HashMap::new());
            let cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
            vec![head(hdr), tps, tpset, eps, xae_tparam_set(eps, HashMap::new()), cns2, wcons]
        }
    } else {
        xae_raise("defun requires name, params, and body")
    }
}

