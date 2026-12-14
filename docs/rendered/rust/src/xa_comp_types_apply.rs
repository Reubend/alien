// [Alien pure view (rust) | 73 fns, 0 structs | 0 effectful]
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

/// Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
/// its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
pub fn xa_gtyp_eval_ho_bi(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    xa_gtyp_eval_ho_bi_core(hn, argc, args_orig, arg_vals, env, state, xa_gtyp_chk_apply_unk_callee(hn, arg_vals, args_orig, env, state, dyn_))
}

/// Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`.
// local
fn xa_gtyp_chk_fn_eff_list(hn: Val, ms: Val, state: Val, subst: Val) -> Val {
    if ms.is_none() {
        true
    } else {
        let _ok = xa_gtyp_chk_fn_eff_val(hn, head(ms), state, subst);
        xa_gtyp_chk_fn_eff_list(hn, tail(ms), state, subst)
    }
}

/// Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`.
// local
fn xa_gtyp_chk_fn_eff_val(hn: Val, ft: Val, state: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(ft, subst);
    if (pairp(d) && (head(d) == "fn")) {
        xa_gtyp_chk_call_eff_allowed(hn, xa_gtyp_fn_eff(d), state)
    } else if al_truthy(&(xa_gtyp_or_p(d))) {
        xa_gtyp_chk_fn_eff_list(hn, nth(1, d), state, subst)
    } else {
        true
    }
}

/// Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
/// enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
/// `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
// local
fn xa_gtyp_apply_map_fold(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let gid = tail(dyn_);
    let uk = vec!["uv", gid];
    let uv = vec!["uv", (gid + 1)];
    let uacc = vec!["uv", (gid + 2)];
    let uret = vec!["uv", (gid + 3)];
    let fexp = vec!["fn", vec![uacc, uk, uv], uret];
    let dyn0 = cons(head(dyn_), (gid + 4));
    let tm = xa_gtyp_vn_unindex(xa_gtyp_deref(nth(2, arg_vals), head(dyn0)));
    let is_gmap = (pairp(tm) && (((head(tm) == "g") || (head(tm) == "m")) && (nth(1, tm) == "map")));
    let is_rec = xa_gtrec_term_p(tm);
    let is_unk_m = (tm.is_none() || ((tm == "map") || (pairp(tm) && (head(tm) == "uv"))));
    let dyn1 = (if al_truthy(&(is_rec)) { {
        let fv = xa_gtrec_flat(tm, head(dyn0));
        let rr = xa_gtyp_rec_val_type(tm, dyn0, state[10]);
        let rv = head(rr);
        let rdyn = tail(rr);
        if ((al_eq(rv, sym("open")) || al_eq(rv, sym("het"))) &&
            al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), head(rdyn))))) {
            panic!("{}", concat("Type error in ", concat(state[0], ": map-fold cannot widen a record whose fields make a negative effect claim to any")));
        } else if al_eq(rv, sym("open")) {
            if al_truthy(&(state[10])) {
                panic!("{}", concat("Type error in ", concat(state[0], ": map-fold on an open record leaves extra keys untyped under --strict-types")));
            } else {
                cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))), tail(rdyn))
            }
        } else if al_eq(rv, sym("empty")) {
            cons(xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn)), tail(rdyn))
        } else if al_eq(rv, sym("het")) {
            cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))), tail(rdyn))
        } else {
            cons(
                xa_avl_put(xa_gtyp_uv_key((gid + 1)), rv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))),
                tail(rdyn)
            )
        }
    } } else { (if al_truthy(&(is_unk_m)) { cons(xa_gtyp_absorb_unk_deep(uv, xa_gtyp_absorb_unk_deep(uk, head(dyn0))), tail(dyn0)) } else { (if (al_truthy(&(is_gmap)) || (tm == "__err__")) { dyn0 } else { panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to map-fold expected map, got ", xa_gtyp_fmt_eval(tm, head(dyn0), None))))) }) }) });
    let mexp = (if al_truthy(&(is_gmap)) { vec!["g", "map", vec![uk, uv]] } else { None });
    let exps = vec![fexp, uacc, mexp];
    let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1);
    let _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2);
    let _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2);
    let dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2);
    let ft = xa_gtyp_deref(nth(0, arg_vals), head(dyn3));
    let _efok = xa_gtyp_chk_fn_eff_val(hn, ft, state, head(dyn3));
    let tinit = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(uacc, head(dyn3), None), (gid + 2));
    let tret = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(uret, head(dyn3), None), (gid + 3));
    let dyn4 = if ((!tret.is_none()) && (!(tret == "__err__"))) {
        {
            let gid4 = tail(dyn3);
            let uret2 = vec!["uv", gid4];
            let rk = xa_gtyp_resolve_eval(uk, head(dyn3), None);
            let rv = xa_gtyp_resolve_eval(uv, head(dyn3), None);
            let fexp2 = vec!["fn", vec![tret, rk, rv], uret2];
            let f0 = nth(0, args_orig);
            let dyn4a = cons(head(dyn3), (gid4 + 1));
            if (pairp(f0) && symbolp(head(f0)) && (head(f0).to_string() == "lambda")) {
                xa_gtyp_refine_lambda_args(hn, vec![f0], vec![nth(0, arg_vals)], vec![fexp2], env, state, dyn4a)
            } else {
                xa_gtyp_chk_arg_pairs(hn, vec![nth(0, arg_vals)], vec![fexp2], state, dyn4a)
            }
        }
    } else {
        dyn3
    };
    xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, state[10])
}

/// Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
/// `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
/// every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
/// direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
/// thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
pub fn xa_gtyp_eval_ho_bi_core(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if ((hn == "map-fold") && (argc == 3)) {
        xa_gtyp_apply_map_fold(hn, args_orig, arg_vals, env, state, dyn_)
    } else if ((hn == "funcall") && pairp(arg_vals)) {
        let _sl0 = if pairp(args_orig) {
            xa_gtyp_chk_strict_lam_args(vec![head(args_orig)], None, state, dyn_)
        } else {
            true
        };
        xa_gtyp_call_fn_type(
            "funcall",
            head(arg_vals),
            tail(arg_vals),
            (if pairp(args_orig) { tail(args_orig) } else { None }),
            env,
            state,
            dyn_
        )
    } else if ((hn == "apply") &&
        (argc == 2) &&
        (!((xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, head(dyn_))).is_none()))) {
        cons(
            vec!["g", "vec", vec![head(xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, head(dyn_)))]],
            dyn_
        )
    } else if ((hn == "apply") && pairp(arg_vals)) {
        xa_gtyp_eval_apply_like("apply", args_orig, arg_vals, env, state, dyn_)
    } else if ((hn == "spawn") && (argc == 2) && pairp(arg_vals)) {
        xa_gtyp_eval_apply_like("spawn", args_orig, arg_vals, env, state, dyn_)
    } else if ((hn == "xa-try") && (argc == 1)) {
        let _tk = xa_gtyp_chk_xatry_thunk(head(arg_vals), state, head(dyn_));
        let dyn1 = xa_gtyp_chk_any_args(hn, arg_vals, state, dyn_);
        cons(xa_gtyp_xatry_ret(head(arg_vals), state, head(dyn1)), dyn1)
    } else if (((hn == "pmap-vec") || (hn == "pmap")) && (argc == 2)) {
        let ctor = (if (hn == "pmap-vec") { "vec" } else { "list" });
        let gid = tail(dyn_);
        let ua = vec!["uv", gid];
        let ub = vec!["uv", (gid + 1)];
        let fexp = vec!["fn", vec![ua], ub];
        let cexp = vec!["g", ctor, vec![ua]];
        let dyn1 = xa_gtyp_ho_het_chk(hn, nth(1, arg_vals), state, cons(head(dyn_), (gid + 2)));
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, vec![fexp, cexp], state, dyn1);
        let _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, vec![fexp, cexp], state, dyn2);
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, vec![fexp, cexp], state, dyn2);
        let dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, vec![fexp, cexp], env, state, dyn2);
        let _wp = xa_gtyp_chk_worker_pure(hn, head(arg_vals), state, dyn3);
        let rb = xa_gtyp_resolve_eval(ub, head(dyn3), None);
        if (rb.is_none() || (xa_gtyp_own_uv_or_nil(rb, (gid + 1))).is_none()) {
            cons(ctor, dyn3)
        } else {
            cons(vec!["g", ctor, vec![rb]], dyn3)
        }
    } else if ((hn == "pfold") && (argc == 4)) {
        let gid = tail(dyn_);
        let ua = vec!["uv", gid];
        let ub = vec!["uv", (gid + 1)];
        let uacc = vec!["uv", (gid + 2)];
        let uret = vec!["uv", (gid + 3)];
        let fexp = vec!["fn", vec![ua], ub];
        let cexp = vec!["fn", vec![uacc, ub], uret];
        let dyn0 = xa_gtyp_ho_het_chk(hn, nth(3, arg_vals), state, cons(head(dyn_), (gid + 4)));
        let txs = xa_gtyp_vn_unindex(xa_gtyp_deref(nth(3, arg_vals), head(dyn0)));
        let dyn1 = (if ((txs == "i64-vec") || (txs == "i32-vec") || (txs == "u8-vec")) { xa_gtyp_chk_arg_pairs(hn, vec!["i64"], vec![ua], state, dyn0) } else { (if ((txs == "f64-vec") || (txs == "f32-vec")) { xa_gtyp_chk_arg_pairs(hn, vec!["f64"], vec![ua], state, dyn0) } else { (if (txs.is_none() || (pairp(txs) && (head(txs) == "uv"))) { cons(xa_gtyp_absorb_unk_deep(ua, head(dyn0)), tail(dyn0)) } else { dyn0 }) }) });
        let xexp = (if ((txs == "vec") ||
            (pairp(txs) && (head(txs) == "h") && (nth(1, txs) == "vec")) ||
            (pairp(txs) && (head(txs) == "g") && ((nth(1, txs) == "vec") || (nth(1, txs) == "tuple")))) { vec!["g", "vec", vec![ua]] } else { (if ((txs == "list") ||
            (txs == "pair") ||
            (txs == "nil") ||
            (pairp(txs) && (head(txs) == "h") && (nth(1, txs) == "list")) ||
            (pairp(txs) && (head(txs) == "g") && ((nth(1, txs) == "list") || (nth(1, txs) == "pair")))) { vec!["g", "list", vec![ua]] } else { (if (al_truthy(&(xa_gtyp_packed_vec_str_p(txs))) ||
            txs.is_none() ||
            (txs == "__err__") ||
            (pairp(txs) && (head(txs) == "uv"))) { None } else { panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to pfold expected vec/list/packed-vec, got ", xa_gtyp_fmt_eval(txs, head(dyn1), None))))) }) }) });
        let exps = vec![fexp, cexp, uacc, xexp];
        let dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1);
        let _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2);
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2);
        let dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2);
        let _wp = xa_gtyp_chk_workers_pure(hn, vec![nth(0, arg_vals), nth(1, arg_vals)], state, dyn3);
        let tinit0 = xa_gtyp_resolve_eval(uacc, head(dyn3), None);
        let tinit = xa_gtyp_own_uv_or_nil(tinit0, (gid + 2));
        let tret0 = xa_gtyp_resolve_eval(uret, head(dyn3), None);
        let tret = xa_gtyp_own_uv_or_nil(tret0, (gid + 3));
        let dyn4 = if ((!tret.is_none()) && (!(tret == "__err__"))) {
            {
                let gid4 = tail(dyn3);
                let uret2 = vec!["uv", gid4];
                let cexp2 = vec!["fn", vec![tret, xa_gtyp_resolve_eval(ub, head(dyn3), None)], uret2];
                let c0 = nth(1, args_orig);
                let dyn4a = cons(head(dyn3), (gid4 + 1));
                if (pairp(c0) && symbolp(head(c0)) && (head(c0).to_string() == "lambda")) {
                    xa_gtyp_refine_lambda_args(hn, vec![c0], vec![nth(1, arg_vals)], vec![cexp2], env, state, dyn4a)
                } else {
                    xa_gtyp_chk_arg_pairs(hn, vec![nth(1, arg_vals)], vec![cexp2], state, dyn4a)
                }
            }
        } else {
            dyn3
        };
        xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, state[10])
    } else {
        None
    }
}

/// Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
/// `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
/// collection of a higher-order builtin, whose callback would receive its elements as `any`
/// (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
pub fn xa_gtyp_ho_het_chk(hn: Val, tc: Val, state: Val, dyn_: Val) -> Val {
    let d = xa_gtyp_deref(tc, head(dyn_));
    if ((pairp(d) && (head(d) == "h") && xa_gtyp_het_elems(d).is_none()) ||
        (pairp(d) && (head(d) == "tp") && state[10].is_none())) {
        tail(xa_gtyp_vecref_neg_chk(hn, d, None, state, cons(None, dyn_)))
    } else {
        dyn_
    }
}

/// Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation.
pub fn xa_gtyp_apply_call(hn: Val, args_orig: Val, arg_vals: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let res = xa_gtyp_apply_call_val(hn, args_orig, arg_vals, env, state, dyn_);
    if (kstk.is_none() && state[8].is_none()) {
        res
    } else {
        xa_gtyp_cont(head(res), env, kstk, state, tail(res))
    }
}

/// Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set.
pub fn xa_gtyp_collect_uvs_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_gtyp_collect_uvs_loop(rem, acc)
        } else if (head(x) == "uv") {
            xa_gtyp_collect_uvs_loop(rem, xa_avl_put((nth(1, x)).to_string(), true, acc))
        } else {
            xa_gtyp_collect_uvs_loop(cons(head(x), cons(tail(x), rem)), acc)
        }
    }
}

/// Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type.
pub fn xa_gtyp_erase_uvset_eval(t0: Val, uvset: Val, kstk: Val) -> Val {
    if (!pairp(t0)) {
        xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
    } else if (head(t0) == "uv") {
        xa_gtyp_erase_uvset_cont((if al_truthy(&(xa_sb_has_p((nth(1, t0)).to_string(), uvset))) { None } else { t0 }), uvset, kstk)
    } else if ((head(t0) == "g") || (head(t0) == "m")) {
        let as_ = nth(2, t0);
        if as_.is_none() {
            xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
        } else {
            xa_gtyp_erase_uvset_eval(head(as_), uvset, cons(vec![0, head(t0), nth(1, t0), None, tail(as_)], kstk))
        }
    } else if (head(t0) == "fn") {
        let ps = nth(1, t0);
        let rt = nth(2, t0);
        let ef = xa_gtyp_fn_eff(t0);
        if ps.is_none() {
            xa_gtyp_erase_uvset_eval(rt, uvset, cons(vec![2, None, ef], kstk))
        } else {
            xa_gtyp_erase_uvset_eval(head(ps), uvset, cons(vec![1, None, tail(ps), rt, ef], kstk))
        }
    } else if (head(t0) == "values") {
        let ts = nth(1, t0);
        if ts.is_none() {
            xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
        } else {
            xa_gtyp_erase_uvset_eval(head(ts), uvset, cons(vec![5, None, tail(ts), xa_nth_safe(2, t0)], kstk))
        }
    } else if (head(t0) == "?") {
        xa_gtyp_erase_uvset_eval(nth(1, t0), uvset, cons(vec![6], kstk))
    } else if al_truthy(&(xa_gtyp_or_p(t0))) {
        let ms = nth(1, t0);
        xa_gtyp_erase_uvset_eval(head(ms), uvset, cons(vec![9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    } else if (head(t0) == "u") {
        xa_gtyp_erase_uvset_eval(nth(1, t0), uvset, cons(vec![3, nth(2, t0)], kstk))
    } else if (head(t0) == "vn") {
        let len0 = (if al_truthy(&(xa_vlu_len_has_uv_in_p(nth(3, t0), uvset))) { None } else { nth(3, t0) });
        xa_gtyp_erase_uvset_eval(nth(2, t0), uvset, cons(vec![10, nth(1, t0), len0, xa_nth_safe(4, t0)], kstk))
    } else {
        xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
    }
}

/// Continuation dispatcher for `xa-gtyp-erase-uvset-eval`.
pub fn xa_gtyp_erase_uvset_cont(val: Val, uvset: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let kind = head(fr);
        if (kind == 0) {
            let ndone = cons(val, nth(3, fr));
            let rest = nth(4, fr);
            if rest.is_none() {
                xa_gtyp_erase_uvset_cont(vec![nth(1, fr), nth(2, fr), reverse(ndone)], uvset, rem)
            } else {
                xa_gtyp_erase_uvset_eval(head(rest), uvset, cons(vec![0, nth(1, fr), nth(2, fr), ndone, tail(rest)], rem))
            }
        } else if (kind == 1) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            if rest.is_none() {
                xa_gtyp_erase_uvset_eval(nth(3, fr), uvset, cons(vec![2, reverse(ndone), nth(4, fr)], rem))
            } else {
                xa_gtyp_erase_uvset_eval(head(rest), uvset, cons(vec![1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
            }
        } else if (kind == 2) {
            xa_gtyp_erase_uvset_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), uvset, rem)
        } else if (kind == 3) {
            xa_gtyp_erase_uvset_eval(nth(1, fr), uvset, cons(vec![4, val], rem))
        } else if (kind == 4) {
            xa_gtyp_erase_uvset_cont(vec!["u", nth(1, fr), val], uvset, rem)
        } else if (kind == 5) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let expl = nth(3, fr);
            if rest.is_none() {
                xa_gtyp_erase_uvset_cont(if al_truthy(&(expl)) {
                    vec!["values", reverse(ndone), true]
                } else {
                    vec!["values", reverse(ndone)]
                }, uvset, rem)
            } else {
                xa_gtyp_erase_uvset_eval(head(rest), uvset, cons(vec![5, ndone, tail(rest), expl], rem))
            }
        } else if (kind == 9) {
            let ndone = cons(val, nth(1, fr));
            let rest = nth(2, fr);
            let inf = nth(3, fr);
            if rest.is_none() {
                xa_gtyp_erase_uvset_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), uvset, rem)
            } else {
                xa_gtyp_erase_uvset_eval(head(rest), uvset, cons(vec![9, ndone, tail(rest), inf], rem))
            }
        } else if (kind == 10) {
            xa_gtyp_erase_uvset_cont(if (nth(2, fr)).is_none() {
                (if (nth(1, fr) == "vec") { vec!["g", "vec", vec![val]] } else { nth(1, fr) })
            } else {
                xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            }, uvset, rem)
        } else {
            xa_gtyp_erase_uvset_cont(xa_gtyp_mk_opt(val), uvset, rem)
        }
    }
}

/// Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
/// unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
/// Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
pub fn xa_gtyp_occ_bot_loop(stk: Val, uid: Val, subst: Val, st: Val) -> Val {
    if (stk.is_none() || (st == 2)) {
        st
    } else {
        let pt = head(head(stk));
        let at = tail(head(stk));
        let rem = tail(stk);
        if (pairp(pt) && (head(pt) == "uv")) {
            if (nth(1, pt) == uid) {
                xa_gtyp_occ_bot_loop(rem, uid, subst, (if (xa_gtyp_deref(at, subst) == "__err__") { (if (st == 0) { 1 } else { st }) } else { 2 }))
            } else {
                xa_gtyp_occ_bot_loop(rem, uid, subst, st)
            }
        } else if (pairp(pt) && (head(pt) == "?")) {
            let d = xa_gtyp_deref(at, subst);
            if ((d == "__err__") || (d == "nil")) {
                xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), "__err__"), rem), uid, subst, st)
            } else if (pairp(d) && (head(d) == "?")) {
                xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), nth(1, d)), rem), uid, subst, st)
            } else {
                xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), d), rem), uid, subst, st)
            }
        } else if (pairp(pt) && (head(pt) == "g")) {
            let d = xa_gtyp_deref(at, subst);
            let pargs = nth(2, pt);
            if (d == "__err__") {
                xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(pargs, pargs, rem), uid, subst, st)
            } else if (pairp(d) &&
                (head(d) == "g") &&
                (nth(1, d) == nth(1, pt)) &&
                (xa_list_len(nth(2, d)) == xa_list_len(pargs))) {
                xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(pargs, nth(2, d), rem), uid, subst, st)
            } else {
                xa_gtyp_occ_bot_loop(xa_gtyp_occ_unknown(pargs, rem), uid, subst, st)
            }
        } else if (pairp(pt) && al_truthy(&(xa_gtyp_occurs_p(uid, vec![pt], None)))) {
            2
        } else {
            xa_gtyp_occ_bot_loop(rem, uid, subst, st)
        }
    }
}

/// Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`.
pub fn xa_gtyp_occ_unknown(pts: Val, stk: Val) -> Val {
    if pts.is_none() {
        stk
    } else {
        xa_gtyp_occ_unknown(tail(pts), cons(cons(head(pts), None), stk))
    }
}

/// Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
/// of an inferred body type.
pub fn xa_gtyp_bot_qs(qs: Val, template: Val, inf: Val, acc: Val) -> Val {
    if qs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_bot_qs(tail(qs), template, inf, if (xa_gtyp_occ_bot_loop(vec![cons(template, inf)], concat("p:", head(qs)), None, 0) == 1) {
            cons(head(qs), acc)
        } else {
            acc
        })
    }
}

/// Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates.
pub fn xa_gtyp_marker_tmap(qs: Val, tmap: Val) -> Val {
    if qs.is_none() {
        tmap
    } else {
        xa_gtyp_marker_tmap(tail(qs), xa_avl_put(head(qs), vec!["uv", concat("p:", head(qs))], tmap))
    }
}

/// Lists the type parameter names bound in a (possibly empty) type-parameter map.
pub fn xa_gtyp_tmap_names(tmap: Val) -> Val {
    if tmap.is_none() {
        None
    } else {
        map_keys(tmap)
    }
}

/// Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
/// explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
/// shadows (or that it uses as a length or row variable).
pub fn xa_gtyp_fn_tparam_tmap(fn_: Val, rawps: Val, rawret: Val, st0: Val) -> Val {
    let sig = vec![rawps, rawret];
    let fr = xa_gtyp_fresh_tmap_loop(
        sig,
        xa_str_list_to_avl(xa_sb_get_val(concat(" ?gfntp:", fn_), st0), None),
        None,
        0,
        None
    );
    head(xa_gtyp_fresh_tmap_loop(sig, xa_sb_get_val(" ?all_tparams", st0), head(fr), tail(fr), st0))
}

/// Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
/// probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
pub fn xa_gtyp_probe_body(fn_: Val, funs: Val, ft2: Val, st0: Val, msets: Val, grtbl: Val, tmap: Val, wlim: Val, w: Val) -> Val {
    let frec = xa_sb_get_val(fn_, funs);
    let rawps = head(xa_sb_get_val(concat(" ?gfn:", fn_), st0));
    let body = nth(3, frec);
    let sktmap = xa_gtyp_skolem_tmap(xa_sb_get_val(concat(" ?gfntp:", fn_), st0), None);
    let ptmap = xa_gtyp_tmap_merge(xa_gtyp_tmap_names(tmap), tmap, sktmap);
    let ptypes = xa_gtyp_raw_list(rawps, ptmap, st0, None);
    let env0 = xa_gtyp_env_bind_params(nth(2, frec), ptypes, cons(None, None));
    let state = xa_gtyp_make_state(fn_, funs, ft2, st0, msets.get(fn_), grtbl, true, sktmap, wlim);
    let d0 = xa_gtyp_with_fn(fn_, xa_gtyp_init_dyn(st0, wlim, w));
    let er = xa_gtyp_eval(
        xa_typ_last_expr(body),
        env0,
        None,
        state,
        cons(xa_avl_put(" ?probe", true, head(d0)), tail(d0))
    );
    cons(
        xa_gtyp_resolve_eval(head(er), head(tail(er)), None),
        (if wlim.is_none() { w } else { tail(tail(er)) })
    )
}

/// Copies the entries named in `ks` from `src` over `dst`.
pub fn xa_gtyp_tmap_merge(ks: Val, src: Val, dst: Val) -> Val {
    if ks.is_none() {
        dst
    } else {
        xa_gtyp_tmap_merge(tail(ks), src, xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), dst))
    }
}

/// Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom.
pub fn xa_gtyp_pres_qs(qs: Val, bot: Val, template: Val, fn_: Val, funs: Val, ft2: Val, st0: Val, msets: Val, grtbl: Val, acc: Val, wlim: Val, w: Val) -> Val {
    if qs.is_none() {
        cons(reverse(acc), w)
    } else if al_truthy(&(member(head(qs), bot))) {
        xa_gtyp_pres_qs(tail(qs), bot, template, fn_, funs, ft2, st0, msets, grtbl, cons(head(qs), acc), wlim, w)
    } else {
        let pr = xa_gtyp_probe_body(fn_, funs, ft2, st0, msets, grtbl, xa_avl_put(head(qs), "__err__", None), wlim, w);
        let inf = head(pr);
        xa_gtyp_pres_qs(tail(qs), bot, template, fn_, funs, ft2, st0, msets, grtbl, if (xa_gtyp_occ_bot_loop(vec![cons(template, inf)], concat("p:", head(qs)), None, 0) == 1) {
            cons(head(qs), acc)
        } else {
            acc
        }, wlim, tail(pr))
    }
}

/// Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries.
pub fn xa_gtyp_flags_round(cands: Val, funs: Val, ft2: Val, st0: Val, msets: Val, grtbl: Val, changed: Val, wlim: Val, w: Val) -> Val {
    if cands.is_none() {
        vec![grtbl, changed, w]
    } else {
        let c = head(cands);
        let fn_ = nth(0, c);
        let template = nth(1, c);
        let bkey = nth(3, c);
        let pkey = nth(4, c);
        let bot0 = xa_sb_get_val(bkey, grtbl);
        let pres0 = xa_sb_get_val(pkey, grtbl);
        if (bot0.is_none() && pres0.is_none()) {
            xa_gtyp_flags_round(tail(cands), funs, ft2, st0, msets, grtbl, changed, wlim, w)
        } else {
            let bp = if bot0.is_none() {
                cons(None, w)
            } else {
                xa_gtyp_probe_body(fn_, funs, ft2, st0, msets, grtbl, None, wlim, w)
            };
            let bot1 = (if bot0.is_none() { None } else { xa_gtyp_bot_qs(bot0, template, head(bp), None) });
            let pr = xa_gtyp_pres_qs(pres0, bot1, template, fn_, funs, ft2, st0, msets, grtbl, None, wlim, tail(bp));
            let pres1 = head(pr);
            let bchg = (!(bot0 == bot1));
            let pchg = (!(pres0 == pres1));
            let gr1 = (if al_truthy(&(bchg)) { xa_sb_put(bkey, bot1, grtbl) } else { grtbl });
            let gr2 = (if al_truthy(&(pchg)) { xa_sb_put(pkey, pres1, gr1) } else { gr1 });
            xa_gtyp_flags_round(tail(cands), funs, ft2, st0, msets, gr2, (if al_truthy(&(changed)) { changed } else { (if al_truthy(&(bchg)) { bchg } else { pchg }) }), wlim, tail(pr))
        }
    }
}

/// Iterates optimistic bottom flags to convergence, or drops all flags at the round cap.
pub fn xa_gtyp_flags_fix(cands: Val, funs: Val, ft2: Val, st0: Val, msets: Val, grtbl: Val, rounds: Val, wlim: Val, w: Val) -> Val {
    if (rounds > 64) {
        cons(xa_gtyp_flags_clear(cands, grtbl), w)
    } else {
        let r = xa_gtyp_flags_round(cands, funs, ft2, st0, msets, grtbl, None, wlim, w);
        if al_truthy(&(nth(1, r))) {
            xa_gtyp_flags_fix(cands, funs, ft2, st0, msets, nth(0, r), (rounds + 1), wlim, nth(2, r))
        } else {
            cons(nth(0, r), nth(2, r))
        }
    }
}

/// Drops the bottom flags of every candidate when the fixpoint fails to converge.
pub fn xa_gtyp_flags_clear(cands: Val, grtbl: Val) -> Val {
    if cands.is_none() {
        grtbl
    } else {
        let c = head(cands);
        xa_gtyp_flags_clear(tail(cands), xa_sb_put(nth(4, c), None, xa_sb_put(nth(3, c), None, grtbl)))
    }
}

/// Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving.
pub fn xa_gtyp_flags_seed(cands: Val, grtbl: Val) -> Val {
    if cands.is_none() {
        grtbl
    } else {
        let c = head(cands);
        xa_gtyp_flags_seed(tail(cands), xa_sb_put(nth(4, c), nth(2, c), xa_sb_put(nth(3, c), nth(2, c), grtbl)))
    }
}

/// Collects polymorphic return templates and their flag keys in declaration order.
pub fn xa_gtyp_flag_cands(names: Val, funs: Val, st0: Val, grtbl: Val, decl: Val, acc: Val) -> Val {
    xa_gtyp_flag_cands_idx(names, funs, st0, xa_sb_get_val(" ?gfn-index", st0), grtbl, decl, acc)
}

/// Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation.
pub fn xa_gtyp_flag_cands_idx(names: Val, funs: Val, st0: Val, gidx: Val, grtbl: Val, decl: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(names);
        let ghit = (if gidx.is_none() { xa_sb_get_val(concat(" ?gfn:", fn_), st0) } else { gidx.get(fn_) });
        let rawret = (if ghit.is_none() { None } else { tail(ghit) });
        let inf = (if (al_truthy(&(decl)) || al_truthy(&(rawret))) { None } else { xa_sb_get_val(fn_, grtbl) });
        let raw = (if al_truthy(&(decl)) { rawret } else { (if al_truthy(&(inf)) { head(ghit) } else { None }) });
        if (ghit.is_none() || raw.is_none() || (nth(3, funs.get(fn_))).is_none()) {
            xa_gtyp_flag_cands_idx(tail(names), funs, st0, gidx, grtbl, decl, acc)
        } else {
            let qs = xa_gtyp_tmap_names(xa_gtyp_fn_tparam_tmap(fn_, (if al_truthy(&(decl)) { None } else { raw }), (if al_truthy(&(decl)) { raw } else { None }), st0));
            let c = if qs.is_none() {
                None
            } else {
                {
                    let tm = xa_gtyp_marker_tmap(qs, None);
                    let tpl = if al_truthy(&(decl)) {
                        xa_gtyp_raw_eval(raw, tm, st0, None)
                    } else {
                        nth(0, xa_gtyp_fresh_uvs_eval(inf, tm, None, None, 0))
                    };
                    vec![fn_, tpl, qs, concat(" ?bot:", fn_), concat(" ?pres:", fn_)]
                }
            };
            xa_gtyp_flag_cands_idx(tail(names), funs, st0, gidx, grtbl, decl, (if c.is_none() { acc } else { cons(c, acc) }))
        }
    }
}

/// Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
/// and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
pub fn xa_gtyp_call_ret_tmap(hn: Val, tmap: Val, iptypes: Val, arg_vals: Val, subst: Val, grtbl: Val) -> Val {
    if tmap.is_none() {
        None
    } else {
        let bot = xa_sb_get_val(concat(" ?bot:", hn), grtbl);
        let pres = xa_sb_get_val(concat(" ?pres:", hn), grtbl);
        xa_gtyp_call_ret_pres(pres, iptypes, arg_vals, subst, xa_gtyp_call_ret_bot(bot, tmap))
    }
}

/// Binds every body-proven bottom parameter to "__err__".
pub fn xa_gtyp_call_ret_bot(qs: Val, tmap: Val) -> Val {
    if qs.is_none() {
        tmap
    } else {
        xa_gtyp_call_ret_bot(tail(qs), xa_avl_put(head(qs), "__err__", tmap))
    }
}

/// Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
/// are bottom.
pub fn xa_gtyp_call_ret_pres(qs: Val, iptypes: Val, arg_vals: Val, subst: Val, tmap: Val) -> Val {
    if qs.is_none() {
        tmap
    } else {
        let hit = xa_avl_get(head(qs), tmap);
        let u = (if hit.is_none() { None } else { tail(hit) });
        let d = (if (pairp(u) && (head(u) == "uv")) { xa_gtyp_deref(u, subst) } else { None });
        let allbot = (
            pairp(d) &&
            (
                (head(d) == "uv") &&
                (xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(iptypes, arg_vals, None), nth(1, u), subst, 0) == 1)
            )
        );
        xa_gtyp_call_ret_pres(tail(qs), iptypes, arg_vals, subst, (if al_truthy(&(allbot)) { xa_avl_put(head(qs), "__err__", tmap) } else { tmap }))
    }
}

/// Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
/// the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
pub fn xa_gtyp_erase_call_uvs(r0: Val, terms: Val) -> Val {
    if (!pairp(r0)) {
        r0
    } else {
        let uvset = xa_gtyp_collect_uvs_loop(terms, None);
        if uvset.is_none() {
            r0
        } else {
            xa_gtyp_erase_uvset_eval(r0, uvset, None)
        }
    }
}

/// Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple.
pub fn xa_gtyp_par_vec_slots(arg_vals: Val, subst: Val, acc: Val) -> Val {
    if arg_vals.is_none() {
        vec!["g", "tuple", reverse(acc)]
    } else {
        let da = xa_gtyp_deref(head(arg_vals), subst);
        xa_gtyp_par_vec_slots(tail(arg_vals), subst, cons(
            (if (pairp(da) && (head(da) == "fn")) { xa_gtyp_primary_type(nth(2, da), subst) } else { None }),
            acc
        ))
    }
}

/// Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots.
pub fn xa_gtyp_vecset_strict_exps(args_orig: Val, arg_vals: Val, subst: Val) -> Val {
    let t0 = xa_gtyp_deref(nth(0, arg_vals), subst);
    if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "vec") && (xa_list_len(nth(2, t0)) == 1)) {
        vec![None, None, head(nth(2, t0))]
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "map") && (xa_list_len(nth(2, t0)) == 2)) {
        vec![None, nth(0, nth(2, t0)), nth(1, nth(2, t0))]
    } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "tuple")) {
        let idx = nth(1, args_orig);
        let ts = nth(2, t0);
        let n = xa_list_len(ts);
        if (numberp(idx) && (!f64p(idx))) {
            let ridx = (if (idx < 0) { (n + idx) } else { idx });
            if ((ridx >= 0) && (ridx < n)) {
                vec![None, None, nth(ridx, ts)]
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

/// True when every return type in `xs` is bottom (`"__err__"`).
pub fn xa_gtyp_gen_union_all_err_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (head(xs) == "__err__") {
        xa_gtyp_gen_union_all_err_p(tail(xs))
    } else {
        None
    }
}

/// True when any return type in `xs` is a multi-value `("values" ...)` term.
pub fn xa_gtyp_gen_union_has_vals_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) && (head(head(xs)) == "values")) {
        true
    } else {
        xa_gtyp_gen_union_has_vals_p(tail(xs))
    }
}

/// Joins a list of multi-value return types with `xa-gtyp-join2-strict`.
pub fn xa_gtyp_gen_union_join_vals(xs: Val, acc: Val, dyn_: Val) -> Val {
    if xs.is_none() {
        cons(acc, dyn_)
    } else {
        let jr = xa_gtyp_join2_strict(acc, head(xs), dyn_, true);
        xa_gtyp_gen_union_join_vals(tail(xs), head(jr), tail(jr))
    }
}

/// Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
/// instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
pub fn xa_gtyp_gen_union_fits_p(ms: Val, spec: Val, dyn_: Val) -> Val {
    if ms.is_none() {
        true
    } else {
        let dm = xa_gtyp_deref(head(ms), head(dyn_));
        if (dm.is_none() || (pairp(dm) && (head(dm) == "uv"))) {
            None
        } else {
            let rawps = spec[1];
            let rawret = spec[2];
            let fntps = spec[4];
            let fneff = spec[5];
            let alltp = spec[6];
            let st0 = spec[11];
            let fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn_));
            let fr = xa_gtyp_fresh_tmap_loop(vec![rawps, rawret], alltp, head(fr0), tail(fr0), st0);
            let tmap1 = head(fr);
            let dyn1 = cons(head(dyn_), tail(fr));
            let iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None);
            let iptypes = (if fneff.is_none() { iptypes0 } else { xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None) });
            let fit = xa_gtyp_arg_pairs_fit(vec![dm], iptypes, dyn1, 0);
            if (head(fit) < 0) {
                xa_gtyp_gen_union_fits_p(tail(ms), spec, tail(fit))
            } else {
                None
            }
        }
    }
}

/// Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
/// `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
/// return types into a canonical closed union (or strict join for multi-value returns).
pub fn xa_gtyp_gen_union_eval(ms: Val, spec: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if ms.is_none() {
        let rets = reverse(acc);
        if rets.is_none() {
            cons(None, dyn_)
        } else if al_truthy(&(xa_gtyp_gen_union_has_vals_p(rets))) {
            xa_gtyp_gen_union_join_vals(tail(rets), head(rets), dyn_)
        } else if al_truthy(&(xa_gtyp_gen_union_all_err_p(rets))) {
            cons("__err__", dyn_)
        } else {
            cons(xa_gtyp_mk_or(rets), dyn_)
        }
    } else {
        let hn = spec[0];
        let rawps = spec[1];
        let rawret = spec[2];
        let fhit = spec[3];
        let fntps = spec[4];
        let fneff = spec[5];
        let alltp = spec[6];
        let grhit = spec[7];
        let isinf = spec[8];
        let curfn = spec[9];
        let ft2 = spec[10];
        let st0 = spec[11];
        let grtbl = spec[12];
        let dm = xa_gtyp_deref(head(ms), head(dyn_));
        let av = vec![dm];
        let fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn_));
        let fr = xa_gtyp_fresh_tmap_loop(vec![rawps, rawret], alltp, head(fr0), tail(fr0), st0);
        let tmap1 = head(fr);
        let dyn1 = cons(head(dyn_), tail(fr));
        let iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None);
        let iptypes = (if fneff.is_none() { iptypes0 } else { xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None) });
        let dyn2a = xa_gtyp_strict_pid_fix(hn, av, iptypes, state, tail(xa_gtyp_arg_pairs_fit(av, iptypes, dyn1, 0)));
        let _pe = xa_gtyp_strict_pid_chk_erasure(hn, av, iptypes, state, dyn2a);
        let dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2a);
        let emap = if fneff.is_none() {
            None
        } else {
            xa_gtyp_bind_ret_only(
                hn,
                rawps,
                fneff,
                st0,
                xa_gtyp_bind_eff_work(
                    xa_gtyp_push_eff_pairs(iptypes0, av, None, None),
                    fneff,
                    head(dyn2),
                    None,
                    None
                )
            )
        };
        let _effok = if fneff.is_none() {
            true
        } else {
            xa_gtyp_chk_call_eff_allowed(
                hn,
                xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(hn, st0), fneff, emap, sym("subst"), None),
                state
            )
        };
        let rr = (if (!rawret.is_none()) { {
            let rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, head(dyn2), grtbl);
            let iret0 = xa_gtyp_raw_eval(rawret, rtmap, st0, None);
            let iret = if fneff.is_none() {
                iret0
            } else {
                xa_gtyp_rw_eff_eval(iret0, fneff, emap, sym("substt"), None)
            };
            let r0 = xa_gtyp_resolve_eval(iret, head(dyn2), None);
            cons(xa_gtyp_erase_call_uvs(r0, cons(iret, iptypes)), dyn2)
        } } else { (if al_truthy(&(xa_gtyp_widened_p(grhit))) { cons(None, dyn2) } else { (if (!grhit.is_none()) { {
            let rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, head(dyn2), grtbl);
            let ufr = xa_gtyp_fresh_uvs_eval(grhit, rtmap, None, None, tail(dyn2));
            let dyn3 = cons(head(dyn2), nth(2, ufr));
            let iret = if fneff.is_none() {
                nth(0, ufr)
            } else {
                xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, emap, sym("substt"), None)
            };
            let r0 = xa_gtyp_resolve_eval(iret, head(dyn3), None);
            cons(xa_gtyp_erase_call_uvs(r0, vec![iret]), dyn3)
        } } else { (if (al_truthy(&(isinf)) && (hn == curfn)) { cons("__err__", dyn2) } else { {
            let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
            let iret = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
            cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)
        } }) }) }) });
        xa_gtyp_gen_union_eval(tail(ms), spec, state, tail(rr), cons(head(rr), acc))
    }
}

/// Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
/// when every member fits or `nil` to fall back to the normal raising path.
pub fn xa_gtyp_gen_union_try(ms: Val, spec: Val, state: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_gtyp_gen_union_fits_p(ms, spec, dyn_))) {
        xa_gtyp_gen_union_eval(ms, spec, state, dyn_, None)
    } else {
        None
    }
}

/// Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
/// parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
/// `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
pub fn xa_gtyp_chk_bot_sinks(callee: Val, args: Val, fps: Val, state: Val, dyn_: Val) -> Val {
    if (pairp(args).is_none() || pairp(fps).is_none()) {
        true
    } else if al_truthy(&(xa_gtyp_bot_sink_bad_p(head(args), head(fps), head(dyn_)))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": argument to ", concat(callee, concat(" expected ", concat(xa_gtyp_fmt_eval(head(fps), head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(head(args), head(dyn_), None)))))))));
    } else {
        xa_gtyp_chk_bot_sinks(callee, tail(args), tail(fps), state, dyn_)
    }
}

/// Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
/// `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
pub fn xa_gtyp_apply_call_val(hn: Val, args_orig: Val, arg_vals0: Val, env: Val, state: Val, dyn_: Val) -> Val {
    let arg_vals = xa_gtyp_primary_list(arg_vals0, head(dyn_), None);
    let hlen = hn.len();
    let hc0 = (if (hlen > 0) { al_at(hn, 0) } else { 0 });
    if (hlen == 0) {
        if pairp(arg_vals) {
            xa_gtyp_call_fn_type(
                "<expr>",
                head(arg_vals),
                tail(arg_vals),
                (if pairp(args_orig) { tail(args_orig) } else { None }),
                env,
                state,
                dyn_
            )
        } else {
            cons(None, dyn_)
        }
    } else if ((hc0 == 95) && al_truthy(&(xa_gtyp_apcv_sys_head_p(hn, arg_vals, env, state, dyn_)))) {
        xa_gtyp_apply_call_val_sys(hn, args_orig, arg_vals, state, dyn_)
    } else if ((hc0 == 120) &&
        (hn == "xa-try") &&
        pairp(arg_vals) &&
        tail(arg_vals).is_none() &&
        al_truthy(&(xa_gtyp_builtin_head_p(hn, env, state))) &&
        al_truthy(&(xa_gtyp_fn_arity_pos_p(head(arg_vals), dyn_)))) {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": xa-try expects a 0-argument thunk, got ", concat((xa_list_len(nth(1, xa_gtyp_deref(head(arg_vals), head(dyn_))))).to_string(), "-arg function")))));
    } else {
        let ebh = xa_avl_get(hn, head(env));
        if (!ebh.is_none()) {
            let ir = xa_gtyp_env_lookup_inst(tail(ebh), dyn_);
            xa_gtyp_call_fn_type(hn, head(ir), arg_vals, args_orig, env, state, tail(ir))
        } else {
            let argc = arg_vals.len();
            let curfn = state[0];
            let funs = state[1];
            let ft2 = state[2];
            let st0 = state[3];
            let isinf = state[6];
            let ghit = xa_gtyp_raw_signature(hn, state);
            let is_sp = xa_gtyp_std_poly_p(hn);
            let ustd = if al_truthy(&(is_sp)) {
                ((!state[13].is_none()) && (!((xa_sb_get_val(concat(" ?user_std:", hn), st0)).is_none())))
            } else {
                None
            };
            let is_ufn = if al_truthy(&(is_sp)) {
                None
            } else {
                (if (!ghit.is_none()) { true } else { xa_sb_has_p(hn, funs) })
            };
            if al_truthy(&(xa_gtrec_op_site_p(
                hn,
                argc,
                args_orig,
                arg_vals,
                (if al_truthy(&(is_sp)) { ustd } else { is_ufn }),
                head(dyn_)
            ))) {
                let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
                xa_gtyp_rec_upd_keep_neg(hn, arg_vals, xa_gtrec_op(hn, args_orig, arg_vals, state, dyn_), state)
            } else if (al_truthy(&(is_sp)) && (!al_truthy(&(ustd))) && al_truthy(&(xa_gtyp_rawsig_untyped_p(ghit)))) {
                let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
                xa_gtyp_eval_std_poly(hn, argc, args_orig, arg_vals, state, dyn_)
            } else if (al_truthy(&(is_ufn)) ||
                (al_truthy(&(is_sp)) && ((!ghit.is_none()) || al_truthy(&(xa_sb_has_p(hn, funs)))))) {
                xa_gtyp_apcv_user(hn, args_orig, arg_vals, env, state, dyn_, argc, ghit, curfn, ft2, st0, isinf)
            } else {
                xa_gtyp_apcv_bi(hn, args_orig, arg_vals, env, state, dyn_, argc)
            }
        }
    }
}

/// Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
/// splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
// local
fn xa_gtyp_apcv_sys_head_p(hn: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val) -> Val {
    if (hn == "__xa_par_vec") {
        true
    } else if (hn == "__xa_par_run") {
        true
    } else if (hn == "__xa_par_ref") {
        true
    } else if (hn == "__xa_future") {
        true
    } else if ((hn == "__xa_b_xa-try") &&
        pairp(arg_vals) &&
        tail(arg_vals).is_none() &&
        al_truthy(&(xa_gtyp_builtin_head_p(hn, env, state))) &&
        al_truthy(&(xa_gtyp_fn_arity_pos_p(head(arg_vals), dyn_)))) {
        true
    } else {
        None
    }
}

/// Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
/// thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
/// without a 0-arg thunk raises.
// local
fn xa_gtyp_apply_call_val_sys(hn: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    if (hn == "__xa_par_vec") {
        let _wp = xa_gtyp_chk_workers_pure("par-let", arg_vals, state, dyn_);
        cons(xa_gtyp_par_vec_slots(arg_vals, head(dyn_), None), dyn_)
    } else if (hn == "__xa_par_run") {
        cons((if pairp(arg_vals) { xa_gtyp_deref(head(arg_vals), head(dyn_)) } else { "vec" }), dyn_)
    } else if (hn == "__xa_par_ref") {
        if ((xa_list_len(arg_vals) == 2) && numberp(nth(1, args_orig)) && (!(f64p(nth(1, args_orig))))) {
            let pv = xa_gtyp_deref(nth(0, arg_vals), head(dyn_));
            let idx = nth(1, args_orig);
            if (pairp(pv) &&
                (head(pv) == "g") &&
                (nth(1, pv) == "tuple") &&
                (idx >= 0) &&
                (idx < xa_list_len(nth(2, pv)))) {
                cons(xa_gtyp_resolve_eval(nth(idx, nth(2, pv)), head(dyn_), None), dyn_)
            } else {
                cons(None, dyn_)
            }
        } else {
            cons(None, dyn_)
        }
    } else if (hn == "__xa_future") {
        let t0 = (if pairp(arg_vals) { xa_gtyp_deref(head(arg_vals), head(dyn_)) } else { None });
        let _wp = xa_gtyp_chk_worker_pure("future", t0, state, dyn_);
        if (pairp(t0) && (head(t0) == "fn")) {
            cons(vec!["g", "future", vec![xa_gtyp_primary_type(nth(2, t0), head(dyn_))]], dyn_)
        } else {
            cons("future", dyn_)
        }
    } else {
        panic!("{}", concat("Type error in ", concat(state[0], concat(": xa-try expects a 0-argument thunk, got ", concat((xa_list_len(nth(1, xa_gtyp_deref(head(arg_vals), head(dyn_))))).to_string(), "-arg function")))));
    }
}

/// `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
/// `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
/// polymorphism.
// local
fn xa_gtyp_apcv_user(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val, ghit: Val, curfn: Val, ft2: Val, st0: Val, isinf: Val) -> Val {
    let grhit = xa_sb_get_val(hn, state[5]);
    let _ph = xa_gtyp_chk_pure_ho_args(hn, arg_vals, state, dyn_);
    let midx = state[11];
    let mono = (if (al_truthy(&(ghit)) && al_truthy(&(midx))) { midx.get(hn) } else { None });
    if (!mono.is_none()) {
        xa_gtyp_apcv_mono(hn, args_orig, arg_vals, env, state, dyn_, argc, grhit, curfn, ft2, st0, isinf, mono)
    } else if ghit.is_none() {
        xa_gtyp_apcv_plain(hn, args_orig, arg_vals, env, state, dyn_, argc, grhit, curfn, ft2, st0, isinf)
    } else {
        xa_gtyp_apcv_gen(hn, args_orig, arg_vals, env, state, dyn_, argc, ghit, grhit, curfn, ft2, st0, isinf, state[5])
    }
}

/// `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
/// counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
/// concrete signature's result.
// local
fn xa_gtyp_apcv_mono(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val, grhit: Val, curfn: Val, ft2: Val, st0: Val, isinf: Val, mono: Val) -> Val {
    if (!(argc == al_at(mono, 0))) {
        cons(None, dyn_)
    } else {
        let iptypes = al_at(mono, 1);
        let dyn2 = if al_truthy(&(al_at(mono, 5))) {
            {
                let dyn2a = xa_gtyp_chk_any_args(hn, arg_vals, state, dyn_);
                let _sl = if al_truthy(&(state[10])) {
                    xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a)
                } else {
                    true
                };
                dyn2a
            }
        } else {
            {
                let hasc = al_at(mono, 4);
                let la = if al_truthy(&(hasc)) {
                    xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn_, None)
                } else {
                    cons(arg_vals, dyn_)
                };
                let dyn2a = xa_gtyp_chk_arg_pairs(hn, head(la), iptypes, state, tail(la));
                let _pe = xa_gtyp_strict_pid_chk_erasure(hn, head(la), iptypes, state, dyn2a);
                let _sl = if al_truthy(&(state[10])) {
                    xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a)
                } else {
                    true
                };
                if al_truthy(&(hasc)) {
                    xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a)
                } else {
                    dyn2a
                }
            }
        };
        if al_truthy(&(al_at(mono, 2))) {
            cons(al_at(mono, 3), dyn2)
        } else if al_truthy(&(xa_gtyp_widened_p(grhit))) {
            cons(None, dyn2)
        } else if (!grhit.is_none()) {
            let ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn2));
            let dyn3 = cons(head(dyn2), nth(2, ufr));
            let r0 = xa_gtyp_resolve_eval(nth(0, ufr), head(dyn3), None);
            cons(xa_gtyp_erase_call_uvs(r0, vec![nth(0, ufr)]), dyn3)
        } else if (al_truthy(&(isinf)) && (hn == curfn)) {
            cons("__err__", dyn2)
        } else {
            let fhit = xa_sb_get_val(hn, ft2);
            let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
            let iret = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
            cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)
        }
    }
}

/// `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
/// concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
/// uvar) back.
// local
fn xa_gtyp_apcv_plain(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val, grhit: Val, curfn: Val, ft2: Val, st0: Val, isinf: Val) -> Val {
    let fnidx = state[12];
    let fnent = (if fnidx.is_none() { None } else { fnidx.get(hn) });
    let fhit = (if (!fnent.is_none()) { None } else { xa_sb_get_val(hn, ft2) });
    let ptypes = (if (!fnent.is_none()) { al_at(fnent, 1) } else { (if fhit.is_none() { None } else { xa_gtyp_norm_list(head(fhit), None) }) });
    let hasf = ((!fnent.is_none()) || (!fhit.is_none()));
    let par = (if (!fnent.is_none()) { al_at(fnent, 0) } else { xa_list_len(ptypes) });
    let _sl = if al_truthy(&(state[10])) {
        xa_gtyp_chk_strict_lam_args(args_orig, ptypes, state, dyn_)
    } else {
        true
    };
    let _nt = xa_nt_gchk_call(hn, argc, arg_vals, state, dyn_);
    let dyn1 = (if al_truthy(&(xa_gtyp_gen_pred_call_p(hn, argc, state))) { dyn_ } else { (if (al_truthy(&(hasf)) && (argc == par) && (fnent.is_none() || (al_at(fnent, 4)).is_none())) { {
        let la = if (fnent.is_none() || al_truthy(&(al_at(fnent, 3)))) {
            xa_gtyp_lit_args(args_orig, arg_vals, ptypes, env, state, dyn_, None)
        } else {
            cons(arg_vals, dyn_)
        };
        let dn = xa_gtyp_chk_arg_pairs(hn, head(la), ptypes, state, tail(la));
        let _pe = xa_gtyp_strict_pid_chk_erasure(hn, head(la), ptypes, state, dn);
        dn
    } } else { (if (hasf.is_none() || (argc == par)) { xa_gtyp_chk_any_args(hn, arg_vals, state, dyn_) } else { dyn_ }) }) });
    if al_truthy(&(xa_gtyp_widened_p(grhit))) {
        cons(None, dyn1)
    } else if (!grhit.is_none()) {
        let fr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn1));
        let rt = xa_gtyp_resolve_eval(nth(0, fr), head(dyn1), None);
        cons(rt, cons(head(dyn1), nth(2, fr)))
    } else if (al_truthy(&(isinf)) && (hn == curfn)) {
        cons("__err__", dyn1)
    } else if (!fnent.is_none()) {
        cons(al_at(fnent, 2), dyn1)
    } else {
        let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
        let rt = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
        cons(rt, dyn1)
    }
}

/// `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
/// threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
/// before computing the return value.
// local
fn xa_gtyp_apcv_gen(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val, ghit: Val, grhit: Val, curfn: Val, ft2: Val, st0: Val, isinf: Val, grtbl: Val) -> Val {
    let rawps = head(ghit);
    let rawret = tail(ghit);
    if (!(argc == xa_list_len(rawps))) {
        cons(None, dyn_)
    } else {
        let fhit = xa_sb_get_val(hn, ft2);
        let fntps = xa_sb_get_val(concat(" ?gfntp:", hn), st0);
        let fneff = xa_sb_get_val(concat(" ?gfneff:", hn), st0);
        let fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn_));
        let alltp = xa_sb_get_val(" ?all_tparams", st0);
        let fr = xa_gtyp_fresh_tmap_loop(vec![rawps, rawret], alltp, head(fr0), tail(fr0), st0);
        let tmap1 = head(fr);
        let dyn1 = cons(head(dyn_), tail(fr));
        let iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None);
        let iptypes = (if fneff.is_none() { iptypes0 } else { xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None) });
        let la = xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn1, None);
        let d0 = (if (argc == 1) { xa_gtyp_deref(head(head(la)), head(tail(la))) } else { None });
        let ucheck = if ((argc == 1) &&
                al_truthy(&(xa_gtyp_or_p(d0))) &&
                pairp(nth(1, d0)) &&
                pairp(tail(nth(1, d0))) &&
                (xa_list_len(nth(1, d0)) <= xa_gtyp_or_lim()) &&
                (head(xa_gtyp_arg_pairs_fit(head(la), iptypes, tail(la), 0)) >= 0)) {
            xa_gtyp_gen_union_try(nth(1, d0), vec![hn, rawps, rawret, fhit, fntps, fneff, alltp, grhit, isinf, curfn, ft2, st0, grtbl], state, dyn_)
        } else {
            None
        };
        if (!ucheck.is_none()) {
            ucheck
        } else {
            xa_gtyp_apcv_gen_check(hn, args_orig, arg_vals, env, state, dyn_, argc, rawps, rawret, fhit, fneff, tmap1, iptypes0, iptypes, la, grhit, curfn, ft2, st0, isinf, grtbl)
        }
    }
}

/// Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
/// through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
/// concrete fn-type return.
// local
fn xa_gtyp_apcv_gen_check(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val, rawps: Val, rawret: Val, fhit: Val, fneff: Val, tmap1: Val, iptypes0: Val, iptypes: Val, la: Val, grhit: Val, curfn: Val, ft2: Val, st0: Val, isinf: Val, grtbl: Val) -> Val {
    let dyn2a = xa_vlu_chk_arg_pairs_tmap(hn, head(la), iptypes, tmap1, state, tail(la));
    let _pe = xa_gtyp_strict_pid_chk_erasure(hn, head(la), iptypes, state, dyn2a);
    let _sl = xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a);
    let dyn2b = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a);
    let dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2b);
    let emap = if fneff.is_none() {
        None
    } else {
        xa_gtyp_bind_ret_only(
            hn,
            rawps,
            fneff,
            st0,
            xa_gtyp_bind_eff_work(
                xa_gtyp_push_eff_pairs(iptypes0, arg_vals, None, None),
                fneff,
                head(dyn2),
                None,
                None
            )
        )
    };
    let _effok = if fneff.is_none() {
        true
    } else {
        xa_gtyp_chk_call_eff_allowed(
            hn,
            xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(hn, st0), fneff, emap, sym("subst"), None),
            state
        )
    };
    if (!rawret.is_none()) {
        let rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl);
        let iret0 = xa_gtyp_raw_eval(rawret, rtmap, st0, None);
        let iret = if fneff.is_none() {
            iret0
        } else {
            xa_gtyp_rw_eff_eval(iret0, fneff, emap, sym("substt"), None)
        };
        let r0 = xa_gtyp_resolve_eval(iret, head(dyn2), None);
        cons(xa_gtyp_erase_call_uvs(r0, cons(iret, iptypes)), dyn2)
    } else if al_truthy(&(xa_gtyp_widened_p(grhit))) {
        cons(None, dyn2)
    } else if (!grhit.is_none()) {
        let rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl);
        let ufr = xa_gtyp_fresh_uvs_eval(grhit, rtmap, None, None, tail(dyn2));
        let dyn3 = cons(head(dyn2), nth(2, ufr));
        let iret = if fneff.is_none() {
            nth(0, ufr)
        } else {
            xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, emap, sym("substt"), None)
        };
        let r0 = xa_gtyp_resolve_eval(iret, head(dyn3), None);
        cons(xa_gtyp_erase_call_uvs(r0, vec![iret]), dyn3)
    } else if (al_truthy(&(isinf)) && (hn == curfn)) {
        cons("__err__", dyn2)
    } else {
        let rbase = (if fhit.is_none() { None } else { xa_gtyp_norm_base(tail(fhit)) });
        let iret = (if al_truthy(&(xa_typ_stypes_generic_p(rbase, st0))) { None } else { rbase });
        cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)
    }
}

/// `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
/// `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
// local
fn xa_gtyp_apcv_bi(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val) -> Val {
    let hn_2 = xa_bi_name(hn);
    let _dop = xa_trdyn_bi_opaque(hn_2, arg_vals, state, dyn_);
    let _nte = xa_nt_gchk_call(hn_2, argc, arg_vals, state, dyn_);
    let fast_bi = if al_truthy(&(xa_nt_cast_head_p(hn_2))) {
        sym("slow")
    } else {
        xa_gtyp_apcv_fast_bi(hn_2, argc, arg_vals, state)
    };
    if al_truthy(&(xa_nt_cast_head_p(hn_2))) {
        cons(xa_nt_gcast_term(args_orig, state), dyn_)
    } else if (!(al_eq(fast_bi, sym("slow")))) {
        cons(fast_bi, dyn_)
    } else if ((hn_2 == "error") || (hn_2 == "__xa_contract_fail")) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        cons("__err__", dyn_)
    } else if (hn_2 == "not") {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        cons("bool", dyn_)
    } else if ((hn_2 == "vec") || (hn_2 == "__xa_raw_f64_struct") || (hn_2 == "__xa_raw_i64_struct")) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        xa_gtyp_eval_vec(hn_2, args_orig, arg_vals, state, dyn_)
    } else if (hn_2 == "__xa_raw_f64_ref") {
        cons("f64", dyn_)
    } else if (hn_2 == "__xa_raw_i64_ref") {
        cons("i64", dyn_)
    } else if ((hn_2 == "__xa_plain_vec_p") ||
        (hn_2 == "__xa_raw_f64_struct_p") ||
        (hn_2 == "__xa_raw_i64_struct_p")) {
        cons("bool", dyn_)
    } else if (((hn_2 == "vec-ref") || (hn_2 == "at")) && (argc == 2)) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        let dyn1 = (if (hn_2 == "at") { xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, 0, state, dyn_) } else { dyn_ });
        xa_gtyp_eval_vecref(hn_2, args_orig, arg_vals, env, state, dyn1)
    } else if (((hn_2 == "vec-set") || (hn_2 == "put")) && (argc == 3)) {
        let _sl = xa_gtyp_chk_strict_lam_args(
            args_orig,
            xa_gtyp_vecset_strict_exps(args_orig, arg_vals, head(dyn_)),
            state,
            dyn_
        );
        xa_gtyp_upd_keep_neg(
            hn_2,
            tail(arg_vals),
            xa_gtyp_eval_vecset(hn_2, args_orig, arg_vals, state, dyn_),
            state
        )
    } else if ((hn_2 == "vec-make") && (argc == 2)) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        xa_gtyp_eval_vec_make(args_orig, arg_vals, env, state, dyn_)
    } else if al_truthy(&(xa_vlu_bi_p(hn_2, argc))) {
        let _sl = if (hn_2 == "vec-push") {
            true
        } else {
            xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_)
        };
        xa_vlu_eval_bi(hn_2, argc, args_orig, arg_vals, env, state, dyn_)
    } else if al_truthy(&(xa_gtyp_packed_bi_p(hn_2, argc))) {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        let pres = xa_gtyp_eval_packed_vecn(hn_2, argc, args_orig, arg_vals, env, state, dyn_);
        if (!pres.is_none()) {
            pres
        } else {
            let dyn1 = xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, 0, state, dyn_);
            cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn_2, argc)), dyn1)
        }
    } else {
        xa_gtyp_apcv_bi_slow(hn_2, args_orig, arg_vals, env, state, dyn_, argc)
    }
}

/// Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
/// `'slow` to fall through.
// local
fn xa_gtyp_apcv_fast_bi(hn: Val, argc: Val, arg_vals: Val, state: Val) -> Val {
    if (state[10].is_none() && (hn.len() > 0)) {
        match al_at(hn, 0) {
            98 => {
                if ((argc == 2) && (hn == "byte")) {
                    let t0 = nth(0, arg_vals);
                    let t1 = nth(1, arg_vals);
                    if ((t0.is_none() || (t0 == "str")) && (t1.is_none() || (t1 == "i64"))) {
                        "i64"
                    } else {
                        sym("slow")
                    }
                } else {
                    sym("slow")
                }
            }
            99 => {
                if ((argc == 2) && (hn == "cat")) {
                    let t0 = nth(0, arg_vals);
                    let t1 = nth(1, arg_vals);
                    if ((t0.is_none() || (t0 == "str")) && (t1.is_none() || (t1 == "str"))) {
                        "str"
                    } else {
                        sym("slow")
                    }
                } else {
                    sym("slow")
                }
            }
            101 => {
                if ((argc == 2) && ((hn == "eq") || (hn == "equal"))) {
                    xa_trdyn_eq_chk(arg_vals, state, "bool")
                } else {
                    sym("slow")
                }
            }
            102 => {
                if ((argc == 1) && (hn == "f64p")) {
                    "bool"
                } else if ((argc == 2) && (hn.len() >= 3) && (al_at(hn, 1) == 120)) {
                    let t0 = nth(0, arg_vals);
                    let t1 = nth(1, arg_vals);
                    if ((t0.is_none() || (t0 == "i64")) && (t1.is_none() || (t1 == "i64"))) {
                        if al_truthy(&(xa_str_in(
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
                            "fxmulhi"
                        ))) {
                            "i64"
                        } else if al_truthy(&(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>="))) {
                            "bool"
                        } else {
                            sym("slow")
                        }
                    } else {
                        sym("slow")
                    }
                } else {
                    sym("slow")
                }
            }
            109 => {
                if ((argc == 1) && (hn == "mapp")) {
                    "bool"
                } else {
                    sym("slow")
                }
            }
            110 => {
                if ((argc == 1) && ((hn == "null") || (hn == "not") || (hn == "numberp"))) {
                    "bool"
                } else {
                    sym("slow")
                }
            }
            112 => {
                if ((argc == 1) && (hn == "pairp")) {
                    "bool"
                } else {
                    sym("slow")
                }
            }
            115 => {
                if ((argc == 1) && (hn == "str")) {
                    "str"
                } else if ((argc == 1) && ((hn == "symbolp") || (hn == "stringp"))) {
                    "bool"
                } else {
                    sym("slow")
                }
            }
            118 => {
                if ((argc == 1) && (hn == "vecp")) {
                    "bool"
                } else {
                    sym("slow")
                }
            }
            _ => {
                sym("slow")
            }
        }
    } else {
        sym("slow")
    }
}

/// `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
/// finally the generic numeric/comparison/`int` bi result or the declared builtin return.
// local
fn xa_gtyp_apcv_bi_slow(hn: Val, args_orig: Val, arg_vals: Val, env: Val, state: Val, dyn_: Val, argc: Val) -> Val {
    let hores = xa_gtyp_eval_ho_bi(hn, argc, args_orig, arg_vals, env, state, dyn_);
    if (!hores.is_none()) {
        hores
    } else {
        let _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn_);
        let pres = xa_gtyp_eval_bi_poly(hn, argc, args_orig, arg_vals, state, dyn_);
        if (!pres.is_none()) {
            pres
        } else {
            let dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn_);
            if ((hn == "int") && (argc == 1)) {
                let t0 = xa_gtyp_deref(head(arg_vals), head(dyn1));
                cons(
                    (if ((t0 == "f64") || (t0 == "i64")) { "i64" } else { (if ((t0 == "int") || (t0 == "num")) { "int" } else { None }) }),
                    dyn1
                )
            } else if al_truthy(&(xa_str_in(hn, "+", "-", "*", "/"))) {
                let dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1);
                cons((if (argc > 0) { xa_gtyp_num_res_type(arg_vals, head(dyn2), "i64") } else { "i64" }), dyn2)
            } else if ((hn == "mod") && (argc == 2)) {
                cons(xa_gtyp_num_res_type(tail(arg_vals), head(dyn1), "i64"), dyn1)
            } else if al_truthy(&(xa_str_in(hn, "<", "<=", ">", ">=", "="))) {
                let dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1);
                cons("bool", dyn2)
            } else if al_truthy(&(xa_str_in(hn, "assoc", "member"))) {
                xa_gtyp_upd_keep_neg(
                    hn,
                    arg_vals,
                    cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc)), dyn1),
                    state
                )
            } else {
                cons(xa_gtyp_bi_ret_type(hn, argc), dyn1)
            }
        }
    }
}

/// Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`.
pub fn xa_gtyp_push_case_items(scrut: Val, cls: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            xa_gtyp_push_case_items(scrut, tail(cls), env, state, dyn_, acc)
        } else {
            let aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn_);
            xa_gtyp_push_case_items(scrut, tail(cls), env, state, dyn_, cons(cons(xa_mac_mk_progn(tail(cl)), aenv), acc))
        }
    }
}

/// Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`).
pub fn xa_gtyp_case_has_def_p(cls: Val, hasdef: Val) -> Val {
    if cls.is_none() {
        hasdef
    } else {
        let cl = head(cls);
        if (pairp(cl).is_none() || pairp(tail(cl)).is_none()) {
            None
        } else {
            xa_gtyp_case_has_def_p(tail(cls), (if al_truthy(&(hasdef)) { hasdef } else { xa_case_is_def_head_p(head(cl)) }))
        }
    }
}

/// Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any).
pub fn xa_typ_mut_bytes_arg_type(hn: Val, argc: Val, idx: Val) -> Val {
    if (!(al_truthy(&(string_eq_at(hn, 0, "mut-bytes-"))))) {
        0
    } else if ((argc == 1) && (hn == "mut-bytes-len")) {
        "mut-bytes"
    } else if ((argc == 2) &&
        al_truthy(&(xa_str_in(hn, "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at", "mut-bytes-i64-at")))) {
        if (idx == 0) {
            "mut-bytes"
        } else {
            1
        }
    } else if ((argc == 3) &&
        al_truthy(&(xa_str_in(hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!")))) {
        if (idx == 0) {
            "mut-bytes"
        } else {
            1
        }
    } else if ((argc == 3) && (hn == "mut-bytes-set-i64!")) {
        if (idx == 0) {
            "mut-bytes"
        } else if (idx == 1) {
            1
        } else {
            "int"
        }
    } else if ((argc == 4) && (hn == "mut-bytes-fill!")) {
        if (idx == 0) {
            "mut-bytes"
        } else {
            1
        }
    } else if ((argc == 5) && (hn == "mut-bytes-copy-from!")) {
        if (idx == 0) {
            "mut-bytes"
        } else if (idx == 2) {
            0
        } else {
            1
        }
    } else if ((argc == 6) && (hn == "mut-bytes-swizzle4!")) {
        if (idx == 0) {
            "mut-bytes"
        } else if (idx == 2) {
            0
        } else {
            1
        }
    } else if ((argc == 9) &&
        al_truthy(&(xa_str_in(hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!")))) {
        if (idx == 2) {
            "mut-bytes"
        } else if ((idx == 4) || (idx == 6)) {
            0
        } else {
            1
        }
    } else if ((argc == 9) && (hn == "mut-bytes-yuv420-to-rgba!")) {
        if (idx == 0) {
            "mut-bytes"
        } else if ((idx == 2) || (idx == 3) || (idx == 4)) {
            0
        } else {
            1
        }
    } else {
        0
    }
}

/// Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
/// vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
pub fn xa_gtyp_never_nil_p(tp: Val) -> Val {
    if stringp(tp) {
        al_or(
            xa_typ_is_struct_p(tp),
            || al_or(
                xa_sym_lit_p(tp),
                || xa_str_in(
                    tp,
                    "i64",
                    "f64",
                    "str",
                    "sym",
                    "slice",
                    "strbuf",
                    "ext-bytes",
                    "mut-bytes",
                    "pid",
                    "vec",
                    "pvec",
                    "map",
                    "pair",
                    "fn",
                    "future",
                    "i64-vec",
                    "f64-vec",
                    "f32-vec",
                    "i32-vec",
                    "u8-vec"
                )
            )
        )
    } else if pairp(tp).is_none() {
        None
    } else if (head(tp) == "fn") {
        true
    } else if ((head(tp) == "g") || (head(tp) == "m")) {
        (stringp(nth(1, tp)) && (!(nth(1, tp) == "list")))
    } else if (head(tp) == "h") {
        (nth(1, tp) == "vec")
    } else if (head(tp) == "vn") {
        true
    } else if (head(tp) == "or") {
        xa_gtyp_never_nil_all_p(nth(1, tp))
    } else {
        None
    }
}

/// Tests whether every member of a closed union never holds `nil` at runtime.
pub fn xa_gtyp_never_nil_all_p(ms: Val) -> Val {
    if ms.is_none() {
        true
    } else if al_truthy(&(xa_gtyp_never_nil_p(head(ms)))) {
        xa_gtyp_never_nil_all_p(tail(ms))
    } else {
        None
    }
}

/// Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
/// always runs (a nullable, `bool` or untyped local keeps the fallthrough).
pub fn xa_gtyp_cond_local_never_nil_p(test: Val, env: Val, state: Val, subst: Val) -> Val {
    if (test.is_none() || symbolp(test).is_none()) {
        None
    } else {
        let nm = test.to_string();
        let hit = xa_avl_get(nm, head(env));
        if (!hit.is_none()) {
            if (xa_sb_has_p(nm, state[4])).is_none() {
                xa_gtyp_never_nil_p(xa_gtyp_deref(tail(hit), subst))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
/// paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
// local
fn xa_gtyp_ja_wash_push(a: Val, b: Val, rem: Val, subst: Val) -> Val {
    if (pairp(a) && (head(a) == "?") && pairp(b) && (head(b) == "?")) {
        cons(cons(nth(1, a), nth(1, b)), rem)
    } else if (pairp(a) && (head(a) == "?")) {
        cons(cons(nth(1, a), b), rem)
    } else if (pairp(b) && (head(b) == "?")) {
        cons(cons(a, nth(1, b)), rem)
    } else if (pairp(a) && (head(a) == "u")) {
        cons(cons(nth(1, a), b), cons(cons(nth(2, a), b), rem))
    } else if (pairp(b) && (head(b) == "u")) {
        cons(cons(a, nth(1, b)), cons(cons(a, nth(2, b)), rem))
    } else if (pairp(a).is_none() || pairp(b).is_none()) {
        rem
    } else if (al_truthy(&(xa_gtrec_term_p(a))) && al_truthy(&(xa_gtrec_term_p(b)))) {
        xa_gtrec_claim_pairs(a, b, rem)
    } else if ((head(a) == "values") &&
        (head(b) == "values") &&
        (xa_list_len(nth(1, a)) == xa_list_len(nth(1, b)))) {
        xa_gtyp_push_pairs(nth(1, a), nth(1, b), rem)
    } else if (((head(a) == "g") || (head(a) == "m")) &&
        ((head(b) == "g") || (head(b) == "m")) &&
        (nth(1, a) == nth(1, b)) &&
        (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
        xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    } else if ((head(a) == "g") &&
        (head(b) == "g") &&
        (nth(1, a) == "list") &&
        (xa_list_len(nth(2, a)) == 1) &&
        (nth(1, b) == "pair") &&
        (xa_list_len(nth(2, b)) == 2)) {
        let r1 = cons(cons(head(nth(2, a)), head(nth(2, b))), rem);
        if (xa_gtyp_deref(nth(1, nth(2, b)), subst) == "nil") {
            r1
        } else {
            cons(cons(a, nth(1, nth(2, b))), r1)
        }
    } else if ((head(a) == "g") &&
        (head(b) == "g") &&
        (nth(1, a) == "pair") &&
        (xa_list_len(nth(2, a)) == 2) &&
        (nth(1, b) == "list") &&
        (xa_list_len(nth(2, b)) == 1)) {
        let r1 = cons(cons(head(nth(2, a)), head(nth(2, b))), rem);
        if (xa_gtyp_deref(nth(1, nth(2, a)), subst) == "nil") {
            r1
        } else {
            cons(cons(nth(1, nth(2, a)), b), r1)
        }
    } else if ((head(a) == "fn") && (head(b) == "fn") && (xa_list_len(nth(1, a)) == xa_list_len(nth(1, b)))) {
        cons(cons(nth(2, a), nth(2, b)), rem)
    } else if (al_truthy(&(xa_gtyp_het_vec_slots_p(a))) &&
        al_truthy(&(xa_gtyp_het_vec_slots_p(b))) &&
        (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
        xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    } else if (al_truthy(&(xa_gtyp_het_vec_slots_p(a))) &&
        (head(b) == "g") &&
        (nth(1, b) == "tuple") &&
        (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
        xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    } else if (al_truthy(&(xa_gtyp_het_vec_slots_p(b))) &&
        (head(a) == "g") &&
        (nth(1, a) == "tuple") &&
        (xa_list_len(nth(2, a)) == xa_list_len(nth(2, b)))) {
        xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    } else if ((head(a) == "g") &&
        (nth(1, a) == "vec") &&
        pairp(xa_nth_safe(3, a)) &&
        (head(b) == "g") &&
        (nth(1, b) == "tuple") &&
        (xa_list_len(nth(3, a)) == xa_list_len(nth(2, b)))) {
        xa_gtyp_push_pairs(nth(3, a), nth(2, b), rem)
    } else if ((head(b) == "g") &&
        (nth(1, b) == "vec") &&
        pairp(xa_nth_safe(3, b)) &&
        (head(a) == "g") &&
        (nth(1, a) == "tuple") &&
        (xa_list_len(nth(3, b)) == xa_list_len(nth(2, a)))) {
        xa_gtyp_push_pairs(nth(2, a), nth(3, b), rem)
    } else {
        rem
    }
}

/// Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
/// against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
// local
fn xa_gtyp_ja_wash_loop(stk: Val, subst: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let pr = head(stk);
        let a = xa_gtyp_deref_raw(head(pr), subst);
        let b = xa_gtyp_deref_raw(tail(pr), subst);
        let rem = tail(stk);
        if (n > (4 * xa_gtyp_size_lim())) {
            true
        } else if (al_truthy(&(xa_gtyp_ea_p(a))) ||
            al_truthy(&(xa_gtyp_ea_p(b))) ||
            (a == "__err__") ||
            (b == "__err__")) {
            xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        } else if ((pairp(a) && (head(a) == "eff")) || (pairp(b) && (head(b) == "eff"))) {
            xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        } else if ((a.is_none() || al_truthy(&(xa_gtyp_ja_p(a)))) &&
            al_truthy(&(xa_gtyp_eff_claim_neg_p(b, subst)))) {
            true
        } else if ((b.is_none() || al_truthy(&(xa_gtyp_ja_p(b)))) &&
            al_truthy(&(xa_gtyp_eff_claim_neg_p(a, subst)))) {
            true
        } else if (a.is_none() || b.is_none() || al_truthy(&(xa_gtyp_ja_p(a))) || al_truthy(&(xa_gtyp_ja_p(b)))) {
            xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        } else {
            xa_gtyp_ja_wash_loop(xa_gtyp_ja_wash_push(a, b, rem, subst), subst, (n + 1))
        }
    }
}

/// True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
/// negative-obligation member at top level or inside a compound type.
pub fn xa_gtyp_ja_wash_p(t1: Val, t2: Val, subst: Val) -> Val {
    if al_truthy(&(if pairp(t1) {
            true
        } else {
            if pairp(t2) {
                true
            } else {
                al_or(
                    (if stringp(t1) { xa_typ_is_struct_p(t1) } else { None }),
                    || (if stringp(t2) { xa_typ_is_struct_p(t2) } else { None })
                )
            }
        })) {
        xa_gtyp_ja_wash_loop(vec![cons(t1, t2)], subst, 0)
    } else {
        None
    }
}

/// Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
/// the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
/// provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
pub fn xa_gtyp_join_nonexh(acc: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref_raw(acc, subst);
    if al_truthy(&(xa_gtyp_ea_p(d))) {
        vec!["ea"]
    } else if (d.is_none() || (d == "__err__")) {
        None
    } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(d, subst))) {
        xa_gtyp_join_nil_with(d, true)
    } else {
        xa_gtyp_mk_ja(vec![d, "nil"])
    }
}

/// Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
/// that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
pub fn xa_gtyp_eval_cond(cls: Val, env: Val, arms: Val, tacc: Val, kstk: Val, state: Val, dyn_: Val, exh: Val) -> Val {
    if cls.is_none() {
        xa_gtyp_join_cond_arms(arms, tacc, exh, env, kstk, state, dyn_)
    } else if pairp(head(cls)) {
        xa_gtyp_eval(head(head(cls)), env, cons(vec![7, cls, env, arms, exh, tacc], kstk), state, dyn_)
    } else {
        xa_gtyp_eval_cond(tail(cls), env, arms, tacc, kstk, state, dyn_, exh)
    }
}

/// Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
/// test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
pub fn xa_gtyp_join_cond_arms(arms: Val, tacc: Val, exhaustive: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let items = reverse(arms);
    if items.is_none() {
        xa_gtyp_cont(
            (if (tacc == "__err__") { None } else { (if al_truthy(&(exhaustive)) { tacc } else { xa_gtyp_join_nonexh(tacc, head(dyn_)) }) }),
            env,
            kstk,
            state,
            dyn_
        )
    } else {
        xa_gtyp_eval(
            head(head(items)),
            tail(head(items)),
            cons(vec![1, tacc, tail(items), exhaustive], kstk),
            state,
            dyn_
        )
    }
}

/// Tail-recursive helper pairing each expression in a list with its active generic type environment.
pub fn xa_gtyp_push_pairs_env_loop<A, B>(xs: Vec<A>, env: B, acc: XaCompAnaPairList<A, B>) -> XaCompAnaPairList<A, B> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_gtyp_push_pairs_env_loop(tail(xs), env, cons(cons(head(xs), env), acc))
    }
}

/// Pairs a list of expressions with `env` for sequential generic type evaluation.
pub fn xa_gtyp_push_pairs_env<A, B>(xs: Vec<A>, env: B) -> XaCompAnaPairList<A, B> {
    xa_gtyp_push_pairs_env_loop(xs, env, None)
}

/// Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements.
pub fn xa_gtyp_short_circuit_items(args: Val, truth: Val, env: Val, state: Val, dyn_: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let val = head(args);
        let done = cons(cons(val, env), acc);
        let next = xa_gtyp_f64_test_env(val, truth, env, state, head(dyn_));
        if al_truthy(&(next)) {
            let nenv = if al_truthy(&(truth)) {
                xa_gtyp_if_then_env(val, tail(next), state, dyn_)
            } else {
                xa_gtyp_if_else_env(val, tail(next), state, dyn_)
            };
            xa_gtyp_short_circuit_items(tail(args), truth, nenv, state, dyn_, done)
        } else {
            reverse(done)
        }
    }
}

/// Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
/// `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
pub fn xa_gtyp_tail_lambda_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (pairp(e) && symbolp(head(e)) && al_truthy(&(xa_proper_list_p(e)))) {
            let hn = head(e).to_string();
            let args = tail(e);
            if (hn == "lambda") {
                true
            } else if (hn == "if") {
                xa_gtyp_tail_lambda_p((if pairp(args) { xa_rev_prepend(tail(args), rem) } else { rem }))
            } else if ((hn == "progn") || (hn == "let") || (hn == "let*")) {
                let body = (if (hn == "progn") { args } else { (if pairp(args) { tail(args) } else { None }) });
                xa_gtyp_tail_lambda_p((if pairp(body) { cons(xa_gtyp_last_elt(body), rem) } else { rem }))
            } else if ((hn == "cond") || (hn == "case")) {
                xa_gtyp_tail_lambda_p(xa_gtyp_push_clause_tails((if (hn == "case") { (if pairp(args) { tail(args) } else { None }) } else { args }), rem))
            } else if (hn == "or") {
                xa_gtyp_tail_lambda_p(xa_rev_prepend(args, rem))
            } else if (hn == "and") {
                xa_gtyp_tail_lambda_p((if pairp(args) { cons(xa_gtyp_last_elt(args), rem) } else { rem }))
            } else {
                xa_gtyp_tail_lambda_p(rem)
            }
        } else {
            xa_gtyp_tail_lambda_p(rem)
        }
    }
}

/// Returns the last element of a non-empty proper list.
pub fn xa_gtyp_last_elt(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_gtyp_last_elt(tail(xs))
    }
}

/// Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`.
pub fn xa_gtyp_push_clause_tails(cls: Val, rem: Val) -> Val {
    if pairp(cls).is_none() {
        rem
    } else if (pairp(head(cls)) && al_truthy(&(xa_proper_list_p(head(cls)))) && pairp(tail(head(cls)))) {
        xa_gtyp_push_clause_tails(tail(cls), cons(xa_gtyp_last_elt(tail(head(cls))), rem))
    } else {
        xa_gtyp_push_clause_tails(tail(cls), rem)
    }
}

/// Evaluates sequence operands without propagating their final type, retaining each work charge.
pub fn xa_gtyp_eval_discard_args(args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    if args.is_none() {
        xa_gtyp_cont(None, env, kstk, state, dyn_)
    } else {
        xa_gtyp_eval(
            head(args),
            env,
            cons(vec![4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk),
            state,
            dyn_
        )
    }
}

/// Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
/// `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
/// `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
/// always checked as an `any` argument (`xa-gtyp-chk-any-args`).
pub fn xa_gtyp_eval_escape(hn: Val, args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let ret = if al_truthy(&(state[10])) {
        (if (hn == "return-val") { "__err__" } else { "__unk__" })
    } else {
        None
    };
    if args.is_none() {
        xa_gtyp_cont(ret, env, kstk, state, dyn_)
    } else {
        xa_gtyp_eval(
            head(args),
            env,
            cons(vec![4, xa_gtyp_push_pairs_env(tail(args), env), true, vec![12, ret, env, hn]], kstk),
            state,
            dyn_
        )
    }
}

/// `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
/// emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
pub fn xa_gtyp_mfld_spec(args: Val) -> Val {
    if (pairp(args) &&
        xa_mty_marker_spec(args).is_none() &&
        head(args).is_none() &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        (nth(2, args)).is_none() &&
        pairp(tail(tail(tail(args)))) &&
        tail(tail(tail(tail(args)))).is_none()) {
        let q = nth(3, args);
        if (pairp(q) &&
            (head(q) == sym("quote")) &&
            pairp(tail(q)) &&
            pairp(nth(1, q)) &&
            symbolp(head(nth(1, q))) &&
            pairp(tail(nth(1, q))) &&
            stringp(nth(1, nth(1, q))) &&
            xa_trdyn_mspec(args).is_none()) {
            nth(1, q)
        } else {
            None
        }
    } else {
        None
    }
}

/// Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
/// bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
/// the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
/// or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
/// ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
pub fn xa_gtyp_eval_mfld(rhs: Val, spec: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    let vs = if (pairp(rhs) && pairp(tail(rhs)) && symbolp(nth(1, rhs)) && (!((nth(1, rhs)).is_none()))) {
        nth(1, rhs)
    } else {
        None
    };
    let acc = head(spec).to_string();
    let tname = nth(1, spec);
    let av = (if vs.is_none() { None } else { xa_gtyp_try_atom_val(vs, head(env)) });
    let vt = (if av.is_none() { None } else { xa_gtyp_deref(tail(av), head(dyn_)) });
    let adt_p = (
        (stringp(vt) && (vt == concat("struct:", tname))) ||
        (pairp(vt) && ((head(vt) == "g") && (nth(1, vt) == tname)))
    );
    let strict_p = state[10];
    let _nt = if (al_truthy(&(adt_p)) || vt.is_none()) {
        true
    } else {
        xa_mty_chk_nom_member(vt, tname, xa_mty_cx(state, dyn_))
    };
    if (al_truthy(&(strict_p)) && pairp(vt) && (head(vt) == "tp")) {
        xa_gtyp_eval(rhs, env, kstk, state, dyn_)
    } else if (al_truthy(&(strict_p)) && (!vt.is_none()) && (!al_truthy(&(adt_p)))) {
        let gid = tail(dyn_);
        xa_gtyp_cont(
            vec!["tp", cons(None, concat("#mf:", gid.to_string()))],
            env,
            kstk,
            state,
            cons(head(dyn_), (gid + 1))
        )
    } else if vs.is_none() {
        if al_truthy(&(strict_p)) {
            let gid = tail(dyn_);
            xa_gtyp_cont(
                vec!["tp", cons(None, concat("#mf:", gid.to_string()))],
                env,
                kstk,
                state,
                cons(head(dyn_), (gid + 1))
            )
        } else {
            xa_gtyp_cont(None, env, kstk, state, dyn_)
        }
    } else {
        let ghit = xa_gtyp_raw_signature(acc, state);
        let res = xa_gtyp_apcv_user(acc, vec![vs], vec![(if al_truthy(&(adt_p)) { vt } else { None })], env, state, dyn_, 1, ghit, state[0], state[2], state[3], state[6]);
        if (kstk.is_none() && state[8].is_none()) {
            res
        } else {
            xa_gtyp_cont(head(res), env, kstk, state, tail(res))
        }
    }
}

/// Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
/// preserving parameter static types across contract snapshot wrappers.
pub fn xa_gtyp_eval_uniq(args: Val, env: Val, kstk: Val, state: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_mty_marker_spec(args))) {
        xa_mty_eval(xa_mty_marker_spec(args), args, env, kstk, state, dyn_)
    } else if al_truthy(&(xa_trdyn_mspec(args))) {
        xa_trdyn_eval_marker(args, env, kstk, state, dyn_)
    } else if al_truthy(&(xa_gtyp_mfld_spec(args))) {
        xa_gtyp_eval_mfld(nth(1, args), xa_gtyp_mfld_spec(args), env, kstk, state, dyn_)
    } else if (pairp(tail(args)) && pairp(tail(tail(args))) && al_truthy(&(xa_cc_copy_tag_p(nth(2, args))))) {
        xa_gtyp_eval(nth(1, nth(2, args)), env, kstk, state, dyn_)
    } else if (pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        pairp(nth(2, args)) &&
        (head(nth(2, args)) == sym("quote")) &&
        pairp(tail(nth(2, args)))) {
        let rawt = nth(1, nth(2, args));
        let declt = xa_gtyp_raw_eval(rawt, state[7], state[3], None);
        let rhs = nth(1, args);
        if (pairp(declt) &&
            (head(declt) == "fn") &&
            pairp(rhs) &&
            symbolp(head(rhs)) &&
            (head(rhs).to_string() == "lambda") &&
            pairp(tail(rhs))) {
            let lh = xa_parse_lambda_hdr(tail(rhs));
            let rawps = nth(0, lh);
            let hasret = nth(2, lh);
            let rawret = nth(3, lh);
            let lbody = nth(4, lh);
            let fps = nth(1, declt);
            let fret = nth(2, declt);
            let deff = xa_gtyp_fn_eff(declt);
            if (!(xa_list_len(rawps) == xa_list_len(fps))) {
                panic!("{}", concat("Type error in ", concat(state[0], concat(": let binding expected ", concat(xa_gtyp_fmt_eval(declt, head(dyn_), None), concat(", got ", concat(xa_list_len(rawps).to_string(), "-arg lambda")))))));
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
                let dyn1 = if al_truthy(&(hasret)) {
                    {
                        let _rv = xa_gtyp_validate_body_type(rawret, state);
                        let dret = xa_gtyp_raw_eval(rawret, state[7], state[3], None);
                        let d1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, dret, None), state, dyn0);
                        let ur = xa_gtyp_unify_one(dret, fret, d1);
                        if al_truthy(&(head(ur))) {
                            tail(ur)
                        } else {
                            panic!("{}", concat("Type error in ", concat(state[0], concat(": let binding expected return ", concat(xa_gtyp_fmt_eval(fret, head(d1), None), concat(", got ", xa_gtyp_fmt_eval(dret, head(d1), None)))))));
                        }
                    }
                } else {
                    xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn0)
                };
                xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
            }
        } else if (pairp(declt) && (head(declt) == "fn") && al_truthy(&(xa_gtyp_tail_lambda_p(vec![rhs])))) {
            let dyn1 = xa_gtyp_chk_loop(vec![vec![rhs, env, declt]], state, dyn_);
            xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
        } else if ((!declt.is_none()) &&
            pairp(rhs) &&
            symbolp(head(rhs)) &&
            (xa_gtrec_top_rec_p(declt, head(dyn_))).is_none() &&
            (al_truthy(&(xa_str_in(head(rhs).to_string(), "if", "cond", "case", "progn", "let", "let*", "mv-let"))) ||
                ((head(rhs).to_string() == "lambda") &&
                    al_truthy(&({
                        let u = xa_gtyp_unwrap_opt(declt, head(dyn_));
                        (pairp(u) && (head(u) == "fn"))
                    }))) ||
                ((head(rhs).to_string() == "vec") &&
                    al_truthy(&({
                        let u = xa_gtyp_unwrap_opt(declt, head(dyn_));
                        (pairp(u) && ((head(u) == "g") && (nth(1, u) == "tuple")))
                    }))) ||
                ((head(rhs).to_string() == "values") && pairp(declt) && (head(declt) == "values")))) {
            let dyn1 = xa_gtyp_chk_loop(vec![vec![rhs, env, declt]], state, dyn_);
            xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
        } else {
            xa_gtyp_eval(rhs, env, cons(vec![11, declt, env, rhs], kstk), state, dyn_)
        }
    } else if pairp(tail(args)) {
        xa_gtyp_eval(nth(1, args), env, kstk, state, dyn_)
    } else {
        xa_gtyp_cont(None, env, kstk, state, dyn_)
    }
}

/// Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`.
pub fn xa_gtyp_try_atom_val(e: Val, lex: Val) -> Val {
    if e.is_none() {
        cons(sym("ok"), "nil")
    } else if f64p(e) {
        cons(sym("ok"), "f64")
    } else if numberp(e) {
        if al_truthy(&(xa_fixnum_fits(e))) {
            cons(sym("ok"), "i64")
        } else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
            cons(sym("ok"), "i64b")
        } else {
            cons(sym("ok"), "int")
        }
    } else if stringp(e) {
        cons(sym("ok"), "str")
    } else if symbolp(e) {
        let nm = e.to_string();
        let bh = xa_avl_get(nm, lex);
        if (!bh.is_none()) {
            let typ = tail(bh);
            if (pairp(typ) && (head(typ) == "poly")) {
                None
            } else if typ.is_none() {
                vec![sym("ok")]
            } else {
                cons(sym("ok"), typ)
            }
        } else if al_eq(e, true) {
            cons(sym("ok"), "bool")
        } else {
            None
        }
    } else if pairp(e).is_none() {
        cons(sym("ok"), None)
    } else {
        None
    }
}

