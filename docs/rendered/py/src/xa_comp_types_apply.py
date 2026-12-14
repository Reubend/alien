# [Alien pure view (python) | 73 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))

# Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
# its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
def xa_gtyp_eval_ho_bi(hn, argc, args_orig, arg_vals, env, state, dyn):
    return xa_gtyp_eval_ho_bi_core(hn, argc, args_orig, arg_vals, env, state, xa_gtyp_chk_apply_unk_callee(hn, arg_vals, args_orig, env, state, dyn))

# Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`.
# local
def xa_gtyp_chk_fn_eff_list(hn, ms, state, subst):
    if (ms is None):
        return True
    else:
        _ok = xa_gtyp_chk_fn_eff_val(hn, head(ms), state, subst)
        return xa_gtyp_chk_fn_eff_list(hn, tail(ms), state, subst)

# Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`.
# local
def xa_gtyp_chk_fn_eff_val(hn, ft, state, subst):
    d = xa_gtyp_deref(ft, subst)
    if (pairp(d) and al_equal(head(d), "fn")):
        return xa_gtyp_chk_call_eff_allowed(hn, xa_gtyp_fn_eff(d), state)
    elif al_truthy(xa_gtyp_or_p(d)):
        return xa_gtyp_chk_fn_eff_list(hn, nth(1, d), state, subst)
    else:
        return True

# Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
# enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
# `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
# local
def xa_gtyp_apply_map_fold(hn, args_orig, arg_vals, env, state, dyn):
    gid = tail(dyn)
    uk = ["uv", gid]
    uv = ["uv", (gid + 1)]
    uacc = ["uv", (gid + 2)]
    uret = ["uv", (gid + 3)]
    fexp = ["fn", [uacc, uk, uv], uret]
    dyn0 = cons(head(dyn), (gid + 4))
    tm = xa_gtyp_vn_unindex(xa_gtyp_deref(nth(2, arg_vals), head(dyn0)))
    is_gmap = (
        pairp(tm) and
        ((al_equal(head(tm), "g") or al_equal(head(tm), "m")) and al_equal(nth(1, tm), "map"))
    )
    is_rec = xa_gtrec_term_p(tm)
    is_unk_m = (al_bool((tm is None)) or (al_equal(tm, "map") or (pairp(tm) and al_equal(head(tm), "uv"))))
    dyn1 = ((
        lambda fv:
            (
                lambda rr:
                    (
                        lambda rv:
                            (
                                lambda rdyn:
                                    (raise_err(("Type error in " + (state[0] + ": map-fold cannot widen a record whose fields make a negative effect claim to any"))) if ((al_eq(rv, sym("open")) or al_eq(rv, sym("het"))) and
                                        al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), head(rdyn)))) else ((
                                        raise_err(("Type error in " + (state[0] + ": map-fold on an open record leaves extra keys untyped under --strict-types")))
                                        if al_truthy(state[10])
                                        else cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))), tail(rdyn))
                                    ) if al_eq(rv, sym("open")) else (cons(xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn)), tail(rdyn)) if al_eq(rv, sym("empty")) else (cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))), tail(rdyn)) if al_eq(rv, sym("het")) else cons(
                                        xa_avl_put(xa_gtyp_uv_key((gid + 1)), rv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", head(rdyn))),
                                        tail(rdyn)
                                    )))))
                            )(tail(rr))
                    )(head(rr))
            )(xa_gtyp_rec_val_type(tm, dyn0, state[10]))
    )(xa_gtrec_flat(tm, head(dyn0))) if al_truthy(is_rec) else (cons(xa_gtyp_absorb_unk_deep(uv, xa_gtyp_absorb_unk_deep(uk, head(dyn0))), tail(dyn0)) if al_truthy(is_unk_m) else (dyn0 if (al_truthy(is_gmap) or al_equal(tm, "__err__")) else raise_err(("Type error in " + (state[0] + (": argument to map-fold expected map, got " + xa_gtyp_fmt_eval(tm, head(dyn0), None))))))))
    mexp = (["g", "map", [uk, uv]] if al_truthy(is_gmap) else None)
    exps = [fexp, uacc, mexp]
    dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1)
    _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2)
    _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2)
    dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2)
    ft = xa_gtyp_deref(nth(0, arg_vals), head(dyn3))
    _efok = xa_gtyp_chk_fn_eff_val(hn, ft, state, head(dyn3))
    tinit = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(uacc, head(dyn3), None), (gid + 2))
    tret = xa_gtyp_own_uv_or_nil(xa_gtyp_resolve_eval(uret, head(dyn3), None), (gid + 3))
    dyn4 = (
        (
            lambda gid4:
                (
                    lambda uret2:
                        (
                            lambda rk:
                                (
                                    lambda rv:
                                        (
                                            lambda fexp2:
                                                (
                                                    lambda f0:
                                                        (
                                                            lambda dyn4a:
                                                                (
                                                                    xa_gtyp_refine_lambda_args(hn, [f0], [nth(0, arg_vals)], [fexp2], env, state, dyn4a)
                                                                    if (pairp(f0) and symbolp(head(f0)) and al_equal(str(head(f0)), "lambda"))
                                                                    else xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], [fexp2], state, dyn4a)
                                                                )
                                                        )(cons(head(dyn3), (gid4 + 1)))
                                                )(nth(0, args_orig))
                                        )(["fn", [tret, rk, rv], uret2])
                                )(xa_gtyp_resolve_eval(uv, head(dyn3), None))
                        )(xa_gtyp_resolve_eval(uk, head(dyn3), None))
                )(["uv", gid4])
        )(tail(dyn3))
        if ((not (tret is None)) and (not al_equal(tret, "__err__")))
        else dyn3
    )
    return xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, state[10])

# Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
# `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
# every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
# direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
# thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
def xa_gtyp_eval_ho_bi_core(hn, argc, args_orig, arg_vals, env, state, dyn):
    if (al_equal(hn, "map-fold") and al_equal(argc, 3)):
        return xa_gtyp_apply_map_fold(hn, args_orig, arg_vals, env, state, dyn)
    elif (al_equal(hn, "funcall") and pairp(arg_vals)):
        _sl0 = (xa_gtyp_chk_strict_lam_args([head(args_orig)], None, state, dyn) if pairp(args_orig) else True)
        return xa_gtyp_call_fn_type(
            "funcall",
            head(arg_vals),
            tail(arg_vals),
            (tail(args_orig) if pairp(args_orig) else None),
            env,
            state,
            dyn
        )
    elif (al_equal(hn, "apply") and
        al_equal(argc, 2) and
        (not (xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, head(dyn)) is None))):
        return cons(["g", "vec", [head(xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, head(dyn)))]], dyn)
    elif (al_equal(hn, "apply") and pairp(arg_vals)):
        return xa_gtyp_eval_apply_like("apply", args_orig, arg_vals, env, state, dyn)
    elif (al_equal(hn, "spawn") and al_equal(argc, 2) and pairp(arg_vals)):
        return xa_gtyp_eval_apply_like("spawn", args_orig, arg_vals, env, state, dyn)
    elif (al_equal(hn, "xa-try") and al_equal(argc, 1)):
        _tk = xa_gtyp_chk_xatry_thunk(head(arg_vals), state, head(dyn))
        dyn1 = xa_gtyp_chk_any_args(hn, arg_vals, state, dyn)
        return cons(xa_gtyp_xatry_ret(head(arg_vals), state, head(dyn1)), dyn1)
    elif ((al_equal(hn, "pmap-vec") or al_equal(hn, "pmap")) and al_equal(argc, 2)):
        ctor = ("vec" if al_equal(hn, "pmap-vec") else "list")
        gid = tail(dyn)
        ua = ["uv", gid]
        ub = ["uv", (gid + 1)]
        fexp = ["fn", [ua], ub]
        cexp = ["g", ctor, [ua]]
        dyn1 = xa_gtyp_ho_het_chk(hn, nth(1, arg_vals), state, cons(head(dyn), (gid + 2)))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [fexp, cexp], state, dyn1)
        _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, [fexp, cexp], state, dyn2)
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, [fexp, cexp], state, dyn2)
        dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, [fexp, cexp], env, state, dyn2)
        _wp = xa_gtyp_chk_worker_pure(hn, head(arg_vals), state, dyn3)
        rb = xa_gtyp_resolve_eval(ub, head(dyn3), None)
        if ((rb is None) or (xa_gtyp_own_uv_or_nil(rb, (gid + 1)) is None)):
            return cons(ctor, dyn3)
        else:
            return cons(["g", ctor, [rb]], dyn3)
    elif (al_equal(hn, "pfold") and al_equal(argc, 4)):
        gid = tail(dyn)
        ua = ["uv", gid]
        ub = ["uv", (gid + 1)]
        uacc = ["uv", (gid + 2)]
        uret = ["uv", (gid + 3)]
        fexp = ["fn", [ua], ub]
        cexp = ["fn", [uacc, ub], uret]
        dyn0 = xa_gtyp_ho_het_chk(hn, nth(3, arg_vals), state, cons(head(dyn), (gid + 4)))
        txs = xa_gtyp_vn_unindex(xa_gtyp_deref(nth(3, arg_vals), head(dyn0)))
        dyn1 = (xa_gtyp_chk_arg_pairs(hn, ["i64"], [ua], state, dyn0) if (al_equal(txs, "i64-vec") or al_equal(txs, "i32-vec") or al_equal(txs, "u8-vec")) else (xa_gtyp_chk_arg_pairs(hn, ["f64"], [ua], state, dyn0) if (al_equal(txs, "f64-vec") or al_equal(txs, "f32-vec")) else (cons(xa_gtyp_absorb_unk_deep(ua, head(dyn0)), tail(dyn0)) if ((txs is None) or (pairp(txs) and al_equal(head(txs), "uv"))) else dyn0)))
        xexp = (["g", "vec", [ua]] if (al_equal(txs, "vec") or
            (pairp(txs) and al_equal(head(txs), "h") and al_equal(nth(1, txs), "vec")) or
            (pairp(txs) and
                al_equal(head(txs), "g") and
                (al_equal(nth(1, txs), "vec") or al_equal(nth(1, txs), "tuple")))) else (["g", "list", [ua]] if (al_equal(txs, "list") or
            al_equal(txs, "pair") or
            al_equal(txs, "nil") or
            (pairp(txs) and al_equal(head(txs), "h") and al_equal(nth(1, txs), "list")) or
            (pairp(txs) and
                al_equal(head(txs), "g") and
                (al_equal(nth(1, txs), "list") or al_equal(nth(1, txs), "pair")))) else (None if (al_truthy(xa_gtyp_packed_vec_str_p(txs)) or
            (txs is None) or
            al_equal(txs, "__err__") or
            (pairp(txs) and al_equal(head(txs), "uv"))) else raise_err(("Type error in " + (state[0] + (": argument to pfold expected vec/list/packed-vec, got " + xa_gtyp_fmt_eval(txs, head(dyn1), None))))))))
        exps = [fexp, cexp, uacc, xexp]
        dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1)
        _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2)
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2)
        dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2)
        _wp = xa_gtyp_chk_workers_pure(hn, [nth(0, arg_vals), nth(1, arg_vals)], state, dyn3)
        tinit0 = xa_gtyp_resolve_eval(uacc, head(dyn3), None)
        tinit = xa_gtyp_own_uv_or_nil(tinit0, (gid + 2))
        tret0 = xa_gtyp_resolve_eval(uret, head(dyn3), None)
        tret = xa_gtyp_own_uv_or_nil(tret0, (gid + 3))
        dyn4 = (
            (
                lambda gid4:
                    (
                        lambda uret2:
                            (
                                lambda cexp2:
                                    (
                                        lambda c0:
                                            (
                                                lambda dyn4a:
                                                    (
                                                        xa_gtyp_refine_lambda_args(hn, [c0], [nth(1, arg_vals)], [cexp2], env, state, dyn4a)
                                                        if (pairp(c0) and symbolp(head(c0)) and al_equal(str(head(c0)), "lambda"))
                                                        else xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], [cexp2], state, dyn4a)
                                                    )
                                            )(cons(head(dyn3), (gid4 + 1)))
                                    )(nth(1, args_orig))
                            )(["fn", [tret, xa_gtyp_resolve_eval(ub, head(dyn3), None)], uret2])
                    )(["uv", gid4])
            )(tail(dyn3))
            if ((not (tret is None)) and (not al_equal(tret, "__err__")))
            else dyn3
        )
        return xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, state[10])
    else:
        return None

# Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
# `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
# collection of a higher-order builtin, whose callback would receive its elements as `any`
# (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
def xa_gtyp_ho_het_chk(hn, tc, state, dyn):
    d = xa_gtyp_deref(tc, head(dyn))
    if ((pairp(d) and al_equal(head(d), "h") and (xa_gtyp_het_elems(d) is None)) or
        (pairp(d) and al_equal(head(d), "tp") and (state[10] is None))):
        return tail(xa_gtyp_vecref_neg_chk(hn, d, None, state, cons(None, dyn)))
    else:
        return dyn

# Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation.
def xa_gtyp_apply_call(hn, args_orig, arg_vals, env, kstk, state, dyn):
    res = xa_gtyp_apply_call_val(hn, args_orig, arg_vals, env, state, dyn)
    if ((kstk is None) and (state[8] is None)):
        return res
    else:
        return xa_gtyp_cont(head(res), env, kstk, state, tail(res))

# Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set.
def xa_gtyp_collect_uvs_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_gtyp_collect_uvs_loop(rem, acc)
        elif al_equal(head(x), "uv"):
            return xa_gtyp_collect_uvs_loop(rem, xa_avl_put(str(nth(1, x)), True, acc))
        else:
            return xa_gtyp_collect_uvs_loop(cons(head(x), cons(tail(x), rem)), acc)

# Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type.
def xa_gtyp_erase_uvset_eval(t0, uvset, kstk):
    if (not pairp(t0)):
        return xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
    elif al_equal(head(t0), "uv"):
        return xa_gtyp_erase_uvset_cont((None if al_truthy(xa_sb_has_p(str(nth(1, t0)), uvset)) else t0), uvset, kstk)
    elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
        as_ = nth(2, t0)
        if (as_ is None):
            return xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
        else:
            return xa_gtyp_erase_uvset_eval(head(as_), uvset, cons([0, head(t0), nth(1, t0), None, tail(as_)], kstk))
    elif al_equal(head(t0), "fn"):
        ps = nth(1, t0)
        rt = nth(2, t0)
        ef = xa_gtyp_fn_eff(t0)
        if (ps is None):
            return xa_gtyp_erase_uvset_eval(rt, uvset, cons([2, None, ef], kstk))
        else:
            return xa_gtyp_erase_uvset_eval(head(ps), uvset, cons([1, None, tail(ps), rt, ef], kstk))
    elif al_equal(head(t0), "values"):
        ts = nth(1, t0)
        if (ts is None):
            return xa_gtyp_erase_uvset_cont(t0, uvset, kstk)
        else:
            return xa_gtyp_erase_uvset_eval(head(ts), uvset, cons([5, None, tail(ts), xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "?"):
        return xa_gtyp_erase_uvset_eval(nth(1, t0), uvset, cons([6], kstk))
    elif al_truthy(xa_gtyp_or_p(t0)):
        ms = nth(1, t0)
        return xa_gtyp_erase_uvset_eval(head(ms), uvset, cons([9, None, tail(ms), xa_nth_safe(2, t0)], kstk))
    elif al_equal(head(t0), "u"):
        return xa_gtyp_erase_uvset_eval(nth(1, t0), uvset, cons([3, nth(2, t0)], kstk))
    elif al_equal(head(t0), "vn"):
        len0 = (None if al_truthy(xa_vlu_len_has_uv_in_p(nth(3, t0), uvset)) else nth(3, t0))
        return xa_gtyp_erase_uvset_eval(nth(2, t0), uvset, cons([10, nth(1, t0), len0, xa_nth_safe(4, t0)], kstk))
    else:
        return xa_gtyp_erase_uvset_cont(t0, uvset, kstk)

# Continuation dispatcher for `xa-gtyp-erase-uvset-eval`.
def xa_gtyp_erase_uvset_cont(val, uvset, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            rest = nth(4, fr)
            if (rest is None):
                return xa_gtyp_erase_uvset_cont([nth(1, fr), nth(2, fr), reverse(ndone)], uvset, rem)
            else:
                return xa_gtyp_erase_uvset_eval(head(rest), uvset, cons([0, nth(1, fr), nth(2, fr), ndone, tail(rest)], rem))
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            if (rest is None):
                return xa_gtyp_erase_uvset_eval(nth(3, fr), uvset, cons([2, reverse(ndone), nth(4, fr)], rem))
            else:
                return xa_gtyp_erase_uvset_eval(head(rest), uvset, cons([1, ndone, tail(rest), nth(3, fr), nth(4, fr)], rem))
        elif al_equal(kind, 2):
            return xa_gtyp_erase_uvset_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), uvset, rem)
        elif al_equal(kind, 3):
            return xa_gtyp_erase_uvset_eval(nth(1, fr), uvset, cons([4, val], rem))
        elif al_equal(kind, 4):
            return xa_gtyp_erase_uvset_cont(["u", nth(1, fr), val], uvset, rem)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            expl = nth(3, fr)
            if (rest is None):
                return xa_gtyp_erase_uvset_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), uvset, rem)
            else:
                return xa_gtyp_erase_uvset_eval(head(rest), uvset, cons([5, ndone, tail(rest), expl], rem))
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            rest = nth(2, fr)
            inf = nth(3, fr)
            if (rest is None):
                return xa_gtyp_erase_uvset_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), uvset, rem)
            else:
                return xa_gtyp_erase_uvset_eval(head(rest), uvset, cons([9, ndone, tail(rest), inf], rem))
        elif al_equal(kind, 10):
            return xa_gtyp_erase_uvset_cont((
                (["g", "vec", [val]] if al_equal(nth(1, fr), "vec") else nth(1, fr))
                if (nth(2, fr) is None)
                else xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            ), uvset, rem)
        else:
            return xa_gtyp_erase_uvset_cont(xa_gtyp_mk_opt(val), uvset, rem)

# Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
# unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
# Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
def xa_gtyp_occ_bot_loop(stk, uid, subst, st):
    if ((stk is None) or al_equal(st, 2)):
        return st
    else:
        pt = head(head(stk))
        at = tail(head(stk))
        rem = tail(stk)
        if (pairp(pt) and al_equal(head(pt), "uv")):
            if al_equal(nth(1, pt), uid):
                return xa_gtyp_occ_bot_loop(rem, uid, subst, ((1 if al_equal(st, 0) else st) if al_equal(xa_gtyp_deref(at, subst), "__err__") else 2))
            else:
                return xa_gtyp_occ_bot_loop(rem, uid, subst, st)
        elif (pairp(pt) and al_equal(head(pt), "?")):
            d = xa_gtyp_deref(at, subst)
            if (al_equal(d, "__err__") or al_equal(d, "nil")):
                return xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), "__err__"), rem), uid, subst, st)
            elif (pairp(d) and al_equal(head(d), "?")):
                return xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), nth(1, d)), rem), uid, subst, st)
            else:
                return xa_gtyp_occ_bot_loop(cons(cons(nth(1, pt), d), rem), uid, subst, st)
        elif (pairp(pt) and al_equal(head(pt), "g")):
            d = xa_gtyp_deref(at, subst)
            pargs = nth(2, pt)
            if al_equal(d, "__err__"):
                return xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(pargs, pargs, rem), uid, subst, st)
            elif (pairp(d) and
                al_equal(head(d), "g") and
                al_equal(nth(1, d), nth(1, pt)) and
                al_equal(xa_list_len(nth(2, d)), xa_list_len(pargs))):
                return xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(pargs, nth(2, d), rem), uid, subst, st)
            else:
                return xa_gtyp_occ_bot_loop(xa_gtyp_occ_unknown(pargs, rem), uid, subst, st)
        elif (pairp(pt) and al_truthy(xa_gtyp_occurs_p(uid, [pt], None))):
            return 2
        else:
            return xa_gtyp_occ_bot_loop(rem, uid, subst, st)

# Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`.
def xa_gtyp_occ_unknown(pts, stk):
    if (pts is None):
        return stk
    else:
        return xa_gtyp_occ_unknown(tail(pts), cons(cons(head(pts), None), stk))

# Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
# of an inferred body type.
def xa_gtyp_bot_qs(qs, template, inf, acc):
    if (qs is None):
        return reverse(acc)
    else:
        return xa_gtyp_bot_qs(tail(qs), template, inf, (
            cons(head(qs), acc)
            if al_equal(xa_gtyp_occ_bot_loop([cons(template, inf)], ("p:" + head(qs)), None, 0), 1)
            else acc
        ))

# Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates.
def xa_gtyp_marker_tmap(qs, tmap):
    if (qs is None):
        return tmap
    else:
        return xa_gtyp_marker_tmap(tail(qs), xa_avl_put(head(qs), ["uv", ("p:" + head(qs))], tmap))

# Lists the type parameter names bound in a (possibly empty) type-parameter map.
def xa_gtyp_tmap_names(tmap):
    if (tmap is None):
        return None
    else:
        return map_keys(tmap)

# Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
# explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
# shadows (or that it uses as a length or row variable).
def xa_gtyp_fn_tparam_tmap(fn, rawps, rawret, st0):
    sig = [rawps, rawret]
    fr = xa_gtyp_fresh_tmap_loop(
        sig,
        xa_str_list_to_avl(xa_sb_get_val((" ?gfntp:" + fn), st0), None),
        None,
        0,
        None
    )
    return head(xa_gtyp_fresh_tmap_loop(sig, xa_sb_get_val(" ?all_tparams", st0), head(fr), tail(fr), st0))

# Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
# probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
def xa_gtyp_probe_body(fn, funs, ft2, st0, msets, grtbl, tmap, wlim, w):
    frec = xa_sb_get_val(fn, funs)
    rawps = head(xa_sb_get_val((" ?gfn:" + fn), st0))
    body = nth(3, frec)
    sktmap = xa_gtyp_skolem_tmap(xa_sb_get_val((" ?gfntp:" + fn), st0), None)
    ptmap = xa_gtyp_tmap_merge(xa_gtyp_tmap_names(tmap), tmap, sktmap)
    ptypes = xa_gtyp_raw_list(rawps, ptmap, st0, None)
    env0 = xa_gtyp_env_bind_params(nth(2, frec), ptypes, cons(None, None))
    state = xa_gtyp_make_state(fn, funs, ft2, st0, msets.get(fn), grtbl, True, sktmap, wlim)
    d0 = xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w))
    er = xa_gtyp_eval(
        xa_typ_last_expr(body),
        env0,
        None,
        state,
        cons(xa_avl_put(" ?probe", True, head(d0)), tail(d0))
    )
    return cons(
        xa_gtyp_resolve_eval(head(er), head(tail(er)), None),
        (w if (wlim is None) else tail(tail(er)))
    )

# Copies the entries named in `ks` from `src` over `dst`.
def xa_gtyp_tmap_merge(ks, src, dst):
    if (ks is None):
        return dst
    else:
        return xa_gtyp_tmap_merge(tail(ks), src, xa_avl_put(head(ks), tail(xa_avl_get(head(ks), src)), dst))

# Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom.
def xa_gtyp_pres_qs(qs, bot, template, fn, funs, ft2, st0, msets, grtbl, acc, wlim, w):
    if (qs is None):
        return cons(reverse(acc), w)
    elif al_truthy(member(head(qs), bot)):
        return xa_gtyp_pres_qs(tail(qs), bot, template, fn, funs, ft2, st0, msets, grtbl, cons(head(qs), acc), wlim, w)
    else:
        pr = xa_gtyp_probe_body(fn, funs, ft2, st0, msets, grtbl, xa_avl_put(head(qs), "__err__", None), wlim, w)
        inf = head(pr)
        return xa_gtyp_pres_qs(tail(qs), bot, template, fn, funs, ft2, st0, msets, grtbl, (
            cons(head(qs), acc)
            if al_equal(xa_gtyp_occ_bot_loop([cons(template, inf)], ("p:" + head(qs)), None, 0), 1)
            else acc
        ), wlim, tail(pr))

# Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries.
def xa_gtyp_flags_round(cands, funs, ft2, st0, msets, grtbl, changed, wlim, w):
    if (cands is None):
        return [grtbl, changed, w]
    else:
        c = head(cands)
        fn = nth(0, c)
        template = nth(1, c)
        bkey = nth(3, c)
        pkey = nth(4, c)
        bot0 = xa_sb_get_val(bkey, grtbl)
        pres0 = xa_sb_get_val(pkey, grtbl)
        if ((bot0 is None) and (pres0 is None)):
            return xa_gtyp_flags_round(tail(cands), funs, ft2, st0, msets, grtbl, changed, wlim, w)
        else:
            bp = (
                cons(None, w)
                if (bot0 is None)
                else xa_gtyp_probe_body(fn, funs, ft2, st0, msets, grtbl, None, wlim, w)
            )
            bot1 = (None if (bot0 is None) else xa_gtyp_bot_qs(bot0, template, head(bp), None))
            pr = xa_gtyp_pres_qs(pres0, bot1, template, fn, funs, ft2, st0, msets, grtbl, None, wlim, tail(bp))
            pres1 = head(pr)
            bchg = al_bool((not al_equal(bot0, bot1)))
            pchg = al_bool((not al_equal(pres0, pres1)))
            gr1 = (xa_sb_put(bkey, bot1, grtbl) if al_truthy(bchg) else grtbl)
            gr2 = (xa_sb_put(pkey, pres1, gr1) if al_truthy(pchg) else gr1)
            return xa_gtyp_flags_round(tail(cands), funs, ft2, st0, msets, gr2, (changed if al_truthy(changed) else (bchg if al_truthy(bchg) else pchg)), wlim, tail(pr))

# Iterates optimistic bottom flags to convergence, or drops all flags at the round cap.
def xa_gtyp_flags_fix(cands, funs, ft2, st0, msets, grtbl, rounds, wlim, w):
    if (rounds > 64):
        return cons(xa_gtyp_flags_clear(cands, grtbl), w)
    else:
        r = xa_gtyp_flags_round(cands, funs, ft2, st0, msets, grtbl, None, wlim, w)
        if al_truthy(nth(1, r)):
            return xa_gtyp_flags_fix(cands, funs, ft2, st0, msets, nth(0, r), (rounds + 1), wlim, nth(2, r))
        else:
            return cons(nth(0, r), nth(2, r))

# Drops the bottom flags of every candidate when the fixpoint fails to converge.
def xa_gtyp_flags_clear(cands, grtbl):
    if (cands is None):
        return grtbl
    else:
        c = head(cands)
        return xa_gtyp_flags_clear(tail(cands), xa_sb_put(nth(4, c), None, xa_sb_put(nth(3, c), None, grtbl)))

# Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving.
def xa_gtyp_flags_seed(cands, grtbl):
    if (cands is None):
        return grtbl
    else:
        c = head(cands)
        return xa_gtyp_flags_seed(tail(cands), xa_sb_put(nth(4, c), nth(2, c), xa_sb_put(nth(3, c), nth(2, c), grtbl)))

# Collects polymorphic return templates and their flag keys in declaration order.
def xa_gtyp_flag_cands(names, funs, st0, grtbl, decl, acc):
    return xa_gtyp_flag_cands_idx(names, funs, st0, xa_sb_get_val(" ?gfn-index", st0), grtbl, decl, acc)

# Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation.
def xa_gtyp_flag_cands_idx(names, funs, st0, gidx, grtbl, decl, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        ghit = (xa_sb_get_val((" ?gfn:" + fn), st0) if (gidx is None) else gidx.get(fn))
        rawret = (None if (ghit is None) else tail(ghit))
        inf = (None if (al_truthy(decl) or al_truthy(rawret)) else xa_sb_get_val(fn, grtbl))
        raw = (rawret if al_truthy(decl) else (head(ghit) if al_truthy(inf) else None))
        if ((ghit is None) or (raw is None) or (nth(3, funs.get(fn)) is None)):
            return xa_gtyp_flag_cands_idx(tail(names), funs, st0, gidx, grtbl, decl, acc)
        else:
            qs = xa_gtyp_tmap_names(xa_gtyp_fn_tparam_tmap(fn, (None if al_truthy(decl) else raw), (raw if al_truthy(decl) else None), st0))
            c = (
                None
                if (qs is None)
                else (
                    lambda tm:
                        (
                            lambda tpl:
                                [fn, tpl, qs, (" ?bot:" + fn), (" ?pres:" + fn)]
                        )((
                                xa_gtyp_raw_eval(raw, tm, st0, None)
                                if al_truthy(decl)
                                else nth(0, xa_gtyp_fresh_uvs_eval(inf, tm, None, None, 0))
                            ))
                )(xa_gtyp_marker_tmap(qs, None))
            )
            return xa_gtyp_flag_cands_idx(tail(names), funs, st0, gidx, grtbl, decl, (acc if (c is None) else cons(c, acc)))

# Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
# and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
def xa_gtyp_call_ret_tmap(hn, tmap, iptypes, arg_vals, subst, grtbl):
    if (tmap is None):
        return None
    else:
        bot = xa_sb_get_val((" ?bot:" + hn), grtbl)
        pres = xa_sb_get_val((" ?pres:" + hn), grtbl)
        return xa_gtyp_call_ret_pres(pres, iptypes, arg_vals, subst, xa_gtyp_call_ret_bot(bot, tmap))

# Binds every body-proven bottom parameter to "__err__".
def xa_gtyp_call_ret_bot(qs, tmap):
    if (qs is None):
        return tmap
    else:
        return xa_gtyp_call_ret_bot(tail(qs), xa_avl_put(head(qs), "__err__", tmap))

# Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
# are bottom.
def xa_gtyp_call_ret_pres(qs, iptypes, arg_vals, subst, tmap):
    if (qs is None):
        return tmap
    else:
        hit = xa_avl_get(head(qs), tmap)
        u = (None if (hit is None) else tail(hit))
        d = (xa_gtyp_deref(u, subst) if (pairp(u) and al_equal(head(u), "uv")) else None)
        allbot = (
            pairp(d) and
            (
                al_equal(head(d), "uv") and
                al_equal(xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(iptypes, arg_vals, None), nth(1, u), subst, 0), 1)
            )
        )
        return xa_gtyp_call_ret_pres(tail(qs), iptypes, arg_vals, subst, (xa_avl_put(head(qs), "__err__", tmap) if al_truthy(allbot) else tmap))

# Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
# the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
def xa_gtyp_erase_call_uvs(r0, terms):
    if (not pairp(r0)):
        return r0
    else:
        uvset = xa_gtyp_collect_uvs_loop(terms, None)
        if (uvset is None):
            return r0
        else:
            return xa_gtyp_erase_uvset_eval(r0, uvset, None)

# Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple.
def xa_gtyp_par_vec_slots(arg_vals, subst, acc):
    if (arg_vals is None):
        return ["g", "tuple", reverse(acc)]
    else:
        da = xa_gtyp_deref(head(arg_vals), subst)
        return xa_gtyp_par_vec_slots(tail(arg_vals), subst, cons(
            (xa_gtyp_primary_type(nth(2, da), subst) if (pairp(da) and al_equal(head(da), "fn")) else None),
            acc
        ))

# Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots.
def xa_gtyp_vecset_strict_exps(args_orig, arg_vals, subst):
    t0 = xa_gtyp_deref(nth(0, arg_vals), subst)
    if (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(nth(1, t0), "vec") and
        al_equal(xa_list_len(nth(2, t0)), 1)):
        return [None, None, head(nth(2, t0))]
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(nth(1, t0), "map") and
        al_equal(xa_list_len(nth(2, t0)), 2)):
        return [None, nth(0, nth(2, t0)), nth(1, nth(2, t0))]
    elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")):
        idx = nth(1, args_orig)
        ts = nth(2, t0)
        n = xa_list_len(ts)
        if (numberp(idx) and (not f64p(idx))):
            ridx = ((n + idx) if (idx < 0) else idx)
            if ((ridx >= 0) and (ridx < n)):
                return [None, None, nth(ridx, ts)]
            else:
                return None
        else:
            return None
    else:
        return None

# True when every return type in `xs` is bottom (`"__err__"`).
def xa_gtyp_gen_union_all_err_p(xs):
    if (xs is None):
        return True
    elif al_equal(head(xs), "__err__"):
        return xa_gtyp_gen_union_all_err_p(tail(xs))
    else:
        return None

# True when any return type in `xs` is a multi-value `("values" ...)` term.
def xa_gtyp_gen_union_has_vals_p(xs):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_equal(head(head(xs)), "values")):
        return True
    else:
        return xa_gtyp_gen_union_has_vals_p(tail(xs))

# Joins a list of multi-value return types with `xa-gtyp-join2-strict`.
def xa_gtyp_gen_union_join_vals(xs, acc, dyn):
    if (xs is None):
        return cons(acc, dyn)
    else:
        jr = xa_gtyp_join2_strict(acc, head(xs), dyn, True)
        return xa_gtyp_gen_union_join_vals(tail(xs), head(jr), tail(jr))

# Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
# instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
def xa_gtyp_gen_union_fits_p(ms, spec, dyn):
    if (ms is None):
        return True
    else:
        dm = xa_gtyp_deref(head(ms), head(dyn))
        if ((dm is None) or (pairp(dm) and al_equal(head(dm), "uv"))):
            return None
        else:
            rawps = spec[1]
            rawret = spec[2]
            fntps = spec[4]
            fneff = spec[5]
            alltp = spec[6]
            st0 = spec[11]
            fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn))
            fr = xa_gtyp_fresh_tmap_loop([rawps, rawret], alltp, head(fr0), tail(fr0), st0)
            tmap1 = head(fr)
            dyn1 = cons(head(dyn), tail(fr))
            iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None)
            iptypes = (iptypes0 if (fneff is None) else xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None))
            fit = xa_gtyp_arg_pairs_fit([dm], iptypes, dyn1, 0)
            if (head(fit) < 0):
                return xa_gtyp_gen_union_fits_p(tail(ms), spec, tail(fit))
            else:
                return None

# Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
# `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
# return types into a canonical closed union (or strict join for multi-value returns).
def xa_gtyp_gen_union_eval(ms, spec, state, dyn, acc):
    if (ms is None):
        rets = reverse(acc)
        if (rets is None):
            return cons(None, dyn)
        elif al_truthy(xa_gtyp_gen_union_has_vals_p(rets)):
            return xa_gtyp_gen_union_join_vals(tail(rets), head(rets), dyn)
        elif al_truthy(xa_gtyp_gen_union_all_err_p(rets)):
            return cons("__err__", dyn)
        else:
            return cons(xa_gtyp_mk_or(rets), dyn)
    else:
        hn = spec[0]
        rawps = spec[1]
        rawret = spec[2]
        fhit = spec[3]
        fntps = spec[4]
        fneff = spec[5]
        alltp = spec[6]
        grhit = spec[7]
        isinf = spec[8]
        curfn = spec[9]
        ft2 = spec[10]
        st0 = spec[11]
        grtbl = spec[12]
        dm = xa_gtyp_deref(head(ms), head(dyn))
        av = [dm]
        fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn))
        fr = xa_gtyp_fresh_tmap_loop([rawps, rawret], alltp, head(fr0), tail(fr0), st0)
        tmap1 = head(fr)
        dyn1 = cons(head(dyn), tail(fr))
        iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None)
        iptypes = (iptypes0 if (fneff is None) else xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None))
        dyn2a = xa_gtyp_strict_pid_fix(hn, av, iptypes, state, tail(xa_gtyp_arg_pairs_fit(av, iptypes, dyn1, 0)))
        _pe = xa_gtyp_strict_pid_chk_erasure(hn, av, iptypes, state, dyn2a)
        dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2a)
        emap = (
            None
            if (fneff is None)
            else xa_gtyp_bind_ret_only(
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
        )
        _effok = (
            True
            if (fneff is None)
            else xa_gtyp_chk_call_eff_allowed(
                hn,
                xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(hn, st0), fneff, emap, sym("subst"), None),
                state
            )
        )
        rr = ((
            lambda rtmap:
                (
                    lambda iret0:
                        (
                            lambda iret:
                                (
                                    lambda r0:
                                        cons(xa_gtyp_erase_call_uvs(r0, cons(iret, iptypes)), dyn2)
                                )(xa_gtyp_resolve_eval(iret, head(dyn2), None))
                        )((iret0 if (fneff is None) else xa_gtyp_rw_eff_eval(iret0, fneff, emap, sym("substt"), None)))
                )(xa_gtyp_raw_eval(rawret, rtmap, st0, None))
        )(xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, head(dyn2), grtbl)) if (not (rawret is None)) else (cons(None, dyn2) if al_truthy(xa_gtyp_widened_p(grhit)) else ((
            lambda rtmap:
                (
                    lambda ufr:
                        (
                            lambda dyn3:
                                (
                                    lambda iret:
                                        (
                                            lambda r0:
                                                cons(xa_gtyp_erase_call_uvs(r0, [iret]), dyn3)
                                        )(xa_gtyp_resolve_eval(iret, head(dyn3), None))
                                )((
                                        nth(0, ufr)
                                        if (fneff is None)
                                        else xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, emap, sym("substt"), None)
                                    ))
                        )(cons(head(dyn2), nth(2, ufr)))
                )(xa_gtyp_fresh_uvs_eval(grhit, rtmap, None, None, tail(dyn2)))
        )(xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, head(dyn2), grtbl)) if (not (grhit is None)) else (cons("__err__", dyn2) if (al_truthy(isinf) and al_equal(hn, curfn)) else (
            lambda rbase:
                (
                    lambda iret:
                        cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)
                )((None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase))
        )((None if (fhit is None) else xa_gtyp_norm_base(tail(fhit))))))))
        return xa_gtyp_gen_union_eval(tail(ms), spec, state, tail(rr), cons(head(rr), acc))

# Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
# when every member fits or `nil` to fall back to the normal raising path.
def xa_gtyp_gen_union_try(ms, spec, state, dyn):
    if al_truthy(xa_gtyp_gen_union_fits_p(ms, spec, dyn)):
        return xa_gtyp_gen_union_eval(ms, spec, state, dyn, None)
    else:
        return None

# Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
# parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
# `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
def xa_gtyp_chk_bot_sinks(callee, args, fps, state, dyn):
    if ((pairp(args) is None) or (pairp(fps) is None)):
        return True
    elif al_truthy(xa_gtyp_bot_sink_bad_p(head(args), head(fps), head(dyn))):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (callee + (" expected " + (xa_gtyp_fmt_eval(head(fps), head(dyn), None) + (", got " + xa_gtyp_fmt_eval(head(args), head(dyn), None)))))))))
    else:
        return xa_gtyp_chk_bot_sinks(callee, tail(args), tail(fps), state, dyn)

# Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
# `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
def xa_gtyp_apply_call_val(hn, args_orig, arg_vals0, env, state, dyn):
    arg_vals = xa_gtyp_primary_list(arg_vals0, head(dyn), None)
    hlen = al_len(hn)
    hc0 = (al_at(hn, 0) if (hlen > 0) else 0)
    if al_num_eq(hlen, 0):
        if pairp(arg_vals):
            return xa_gtyp_call_fn_type(
                "<expr>",
                head(arg_vals),
                tail(arg_vals),
                (tail(args_orig) if pairp(args_orig) else None),
                env,
                state,
                dyn
            )
        else:
            return cons(None, dyn)
    elif (al_num_eq(hc0, 95) and al_truthy(xa_gtyp_apcv_sys_head_p(hn, arg_vals, env, state, dyn))):
        return xa_gtyp_apply_call_val_sys(hn, args_orig, arg_vals, state, dyn)
    elif (al_num_eq(hc0, 120) and
        al_equal(hn, "xa-try") and
        pairp(arg_vals) and
        (tail(arg_vals) is None) and
        al_truthy(xa_gtyp_builtin_head_p(hn, env, state)) and
        al_truthy(xa_gtyp_fn_arity_pos_p(head(arg_vals), dyn))):
        raise RuntimeError(("Type error in " + (state[0] + (": xa-try expects a 0-argument thunk, got " + (str(xa_list_len(nth(1, xa_gtyp_deref(head(arg_vals), head(dyn))))) + "-arg function")))))
    else:
        ebh = xa_avl_get(hn, head(env))
        if (not (ebh is None)):
            ir = xa_gtyp_env_lookup_inst(tail(ebh), dyn)
            return xa_gtyp_call_fn_type(hn, head(ir), arg_vals, args_orig, env, state, tail(ir))
        else:
            argc = al_len(arg_vals)
            curfn = state[0]
            funs = state[1]
            ft2 = state[2]
            st0 = state[3]
            isinf = state[6]
            ghit = xa_gtyp_raw_signature(hn, state)
            is_sp = xa_gtyp_std_poly_p(hn)
            ustd = (
                (
                    al_bool((not (state[13] is None))) and
                    al_bool((not (xa_sb_get_val((" ?user_std:" + hn), st0) is None)))
                )
                if al_truthy(is_sp)
                else None
            )
            is_ufn = (None if al_truthy(is_sp) else (True if (not (ghit is None)) else xa_sb_has_p(hn, funs)))
            if al_truthy(xa_gtrec_op_site_p(hn, argc, args_orig, arg_vals, (ustd if al_truthy(is_sp) else is_ufn), head(dyn))):
                _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
                return xa_gtyp_rec_upd_keep_neg(hn, arg_vals, xa_gtrec_op(hn, args_orig, arg_vals, state, dyn), state)
            elif (al_truthy(is_sp) and (not al_truthy(ustd)) and al_truthy(xa_gtyp_rawsig_untyped_p(ghit))):
                _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
                return xa_gtyp_eval_std_poly(hn, argc, args_orig, arg_vals, state, dyn)
            elif (al_truthy(is_ufn) or
                (al_truthy(is_sp) and ((not (ghit is None)) or al_truthy(xa_sb_has_p(hn, funs))))):
                return xa_gtyp_apcv_user(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, curfn, ft2, st0, isinf)
            else:
                return xa_gtyp_apcv_bi(hn, args_orig, arg_vals, env, state, dyn, argc)

# Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
# splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
# local
def xa_gtyp_apcv_sys_head_p(hn, arg_vals, env, state, dyn):
    if al_equal(hn, "__xa_par_vec"):
        return True
    elif al_equal(hn, "__xa_par_run"):
        return True
    elif al_equal(hn, "__xa_par_ref"):
        return True
    elif al_equal(hn, "__xa_future"):
        return True
    elif (al_equal(hn, "__xa_b_xa-try") and
        pairp(arg_vals) and
        (tail(arg_vals) is None) and
        al_truthy(xa_gtyp_builtin_head_p(hn, env, state)) and
        al_truthy(xa_gtyp_fn_arity_pos_p(head(arg_vals), dyn))):
        return True
    else:
        return None

# Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
# thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
# without a 0-arg thunk raises.
# local
def xa_gtyp_apply_call_val_sys(hn, args_orig, arg_vals, state, dyn):
    if al_equal(hn, "__xa_par_vec"):
        _wp = xa_gtyp_chk_workers_pure("par-let", arg_vals, state, dyn)
        return cons(xa_gtyp_par_vec_slots(arg_vals, head(dyn), None), dyn)
    elif al_equal(hn, "__xa_par_run"):
        return cons((xa_gtyp_deref(head(arg_vals), head(dyn)) if pairp(arg_vals) else "vec"), dyn)
    elif al_equal(hn, "__xa_par_ref"):
        if (al_equal(xa_list_len(arg_vals), 2) and
            numberp(nth(1, args_orig)) and
            (not f64p(nth(1, args_orig)))):
            pv = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
            idx = nth(1, args_orig)
            if (pairp(pv) and
                al_equal(head(pv), "g") and
                al_equal(nth(1, pv), "tuple") and
                (idx >= 0) and
                (idx < xa_list_len(nth(2, pv)))):
                return cons(xa_gtyp_resolve_eval(nth(idx, nth(2, pv)), head(dyn), None), dyn)
            else:
                return cons(None, dyn)
        else:
            return cons(None, dyn)
    elif al_equal(hn, "__xa_future"):
        t0 = (xa_gtyp_deref(head(arg_vals), head(dyn)) if pairp(arg_vals) else None)
        _wp = xa_gtyp_chk_worker_pure("future", t0, state, dyn)
        if (pairp(t0) and al_equal(head(t0), "fn")):
            return cons(["g", "future", [xa_gtyp_primary_type(nth(2, t0), head(dyn))]], dyn)
        else:
            return cons("future", dyn)
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": xa-try expects a 0-argument thunk, got " + (str(xa_list_len(nth(1, xa_gtyp_deref(head(arg_vals), head(dyn))))) + "-arg function")))))

# `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
# `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
# polymorphism.
# local
def xa_gtyp_apcv_user(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, curfn, ft2, st0, isinf):
    grhit = xa_sb_get_val(hn, state[5])
    _ph = xa_gtyp_chk_pure_ho_args(hn, arg_vals, state, dyn)
    midx = state[11]
    mono = (midx.get(hn) if (al_truthy(ghit) and al_truthy(midx)) else None)
    if (not (mono is None)):
        return xa_gtyp_apcv_mono(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf, mono)
    elif (ghit is None):
        return xa_gtyp_apcv_plain(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf)
    else:
        return xa_gtyp_apcv_gen(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, grhit, curfn, ft2, st0, isinf, state[5])

# `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
# counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
# concrete signature's result.
# local
def xa_gtyp_apcv_mono(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf, mono):
    if (not al_num_eq(argc, al_at(mono, 0))):
        return cons(None, dyn)
    else:
        iptypes = al_at(mono, 1)
        dyn2 = (
            (
                lambda dyn2a:
                    (
                        lambda _sl:
                            dyn2a
                    )((
                            xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a)
                            if al_truthy(state[10])
                            else True
                        ))
            )(xa_gtyp_chk_any_args(hn, arg_vals, state, dyn))
            if al_truthy(al_at(mono, 5))
            else (
                lambda hasc:
                    (
                        lambda la:
                            (
                                lambda dyn2a:
                                    (
                                        lambda _pe:
                                            (
                                                lambda _sl:
                                                    (
                                                        xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a)
                                                        if al_truthy(hasc)
                                                        else dyn2a
                                                    )
                                            )((
                                                    xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a)
                                                    if al_truthy(state[10])
                                                    else True
                                                ))
                                    )(xa_gtyp_strict_pid_chk_erasure(hn, head(la), iptypes, state, dyn2a))
                            )(xa_gtyp_chk_arg_pairs(hn, head(la), iptypes, state, tail(la)))
                    )((
                            xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn, None)
                            if al_truthy(hasc)
                            else cons(arg_vals, dyn)
                        ))
            )(al_at(mono, 4))
        )
        if al_truthy(al_at(mono, 2)):
            return cons(al_at(mono, 3), dyn2)
        elif al_truthy(xa_gtyp_widened_p(grhit)):
            return cons(None, dyn2)
        elif (not (grhit is None)):
            ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn2))
            dyn3 = cons(head(dyn2), nth(2, ufr))
            r0 = xa_gtyp_resolve_eval(nth(0, ufr), head(dyn3), None)
            return cons(xa_gtyp_erase_call_uvs(r0, [nth(0, ufr)]), dyn3)
        elif (al_truthy(isinf) and al_equal(hn, curfn)):
            return cons("__err__", dyn2)
        else:
            fhit = xa_sb_get_val(hn, ft2)
            rbase = (None if (fhit is None) else xa_gtyp_norm_base(tail(fhit)))
            iret = (None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase)
            return cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)

# `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
# concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
# uvar) back.
# local
def xa_gtyp_apcv_plain(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf):
    fnidx = state[12]
    fnent = (None if (fnidx is None) else fnidx.get(hn))
    fhit = (None if (not (fnent is None)) else xa_sb_get_val(hn, ft2))
    ptypes = (al_at(fnent, 1) if (not (fnent is None)) else (None if (fhit is None) else xa_gtyp_norm_list(head(fhit), None)))
    hasf = (al_bool((not (fnent is None))) or al_bool((not (fhit is None))))
    par = (al_at(fnent, 0) if (not (fnent is None)) else xa_list_len(ptypes))
    _sl = (xa_gtyp_chk_strict_lam_args(args_orig, ptypes, state, dyn) if al_truthy(state[10]) else True)
    _nt = xa_nt_gchk_call(hn, argc, arg_vals, state, dyn)
    dyn1 = (dyn if al_truthy(xa_gtyp_gen_pred_call_p(hn, argc, state)) else ((
        lambda la:
            (
                lambda dn:
                    (lambda _pe: dn)(xa_gtyp_strict_pid_chk_erasure(hn, head(la), ptypes, state, dn))
            )(xa_gtyp_chk_arg_pairs(hn, head(la), ptypes, state, tail(la)))
    )((
            xa_gtyp_lit_args(args_orig, arg_vals, ptypes, env, state, dyn, None)
            if ((fnent is None) or al_truthy(al_at(fnent, 3)))
            else cons(arg_vals, dyn)
        )) if (al_truthy(hasf) and al_num_eq(argc, par) and ((fnent is None) or (al_at(fnent, 4) is None))) else (xa_gtyp_chk_any_args(hn, arg_vals, state, dyn) if ((hasf is None) or al_num_eq(argc, par)) else dyn)))
    if al_truthy(xa_gtyp_widened_p(grhit)):
        return cons(None, dyn1)
    elif (not (grhit is None)):
        fr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn1))
        rt = xa_gtyp_resolve_eval(nth(0, fr), head(dyn1), None)
        return cons(rt, cons(head(dyn1), nth(2, fr)))
    elif (al_truthy(isinf) and al_equal(hn, curfn)):
        return cons("__err__", dyn1)
    elif (not (fnent is None)):
        return cons(al_at(fnent, 2), dyn1)
    else:
        rbase = (None if (fhit is None) else xa_gtyp_norm_base(tail(fhit)))
        rt = (None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase)
        return cons(rt, dyn1)

# `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
# threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
# before computing the return value.
# local
def xa_gtyp_apcv_gen(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, grhit, curfn, ft2, st0, isinf, grtbl):
    rawps = head(ghit)
    rawret = tail(ghit)
    if (not al_equal(argc, xa_list_len(rawps))):
        return cons(None, dyn)
    else:
        fhit = xa_sb_get_val(hn, ft2)
        fntps = xa_sb_get_val((" ?gfntp:" + hn), st0)
        fneff = xa_sb_get_val((" ?gfneff:" + hn), st0)
        fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn))
        alltp = xa_sb_get_val(" ?all_tparams", st0)
        fr = xa_gtyp_fresh_tmap_loop([rawps, rawret], alltp, head(fr0), tail(fr0), st0)
        tmap1 = head(fr)
        dyn1 = cons(head(dyn), tail(fr))
        iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None)
        iptypes = (iptypes0 if (fneff is None) else xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None))
        la = xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn1, None)
        d0 = (xa_gtyp_deref(head(head(la)), head(tail(la))) if al_equal(argc, 1) else None)
        ucheck = (
            xa_gtyp_gen_union_try(nth(1, d0), [hn, rawps, rawret, fhit, fntps, fneff, alltp, grhit, isinf, curfn, ft2, st0, grtbl], state, dyn)
            if (al_equal(argc, 1) and
                al_truthy(xa_gtyp_or_p(d0)) and
                pairp(nth(1, d0)) and
                pairp(tail(nth(1, d0))) and
                (xa_list_len(nth(1, d0)) <= xa_gtyp_or_lim()) and
                (head(xa_gtyp_arg_pairs_fit(head(la), iptypes, tail(la), 0)) >= 0))
            else None
        )
        if (not (ucheck is None)):
            return ucheck
        else:
            return xa_gtyp_apcv_gen_check(hn, args_orig, arg_vals, env, state, dyn, argc, rawps, rawret, fhit, fneff, tmap1, iptypes0, iptypes, la, grhit, curfn, ft2, st0, isinf, grtbl)

# Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
# through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
# concrete fn-type return.
# local
def xa_gtyp_apcv_gen_check(hn, args_orig, arg_vals, env, state, dyn, argc, rawps, rawret, fhit, fneff, tmap1, iptypes0, iptypes, la, grhit, curfn, ft2, st0, isinf, grtbl):
    dyn2a = xa_vlu_chk_arg_pairs_tmap(hn, head(la), iptypes, tmap1, state, tail(la))
    _pe = xa_gtyp_strict_pid_chk_erasure(hn, head(la), iptypes, state, dyn2a)
    _sl = xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a)
    dyn2b = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a)
    dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2b)
    emap = (
        None
        if (fneff is None)
        else xa_gtyp_bind_ret_only(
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
    )
    _effok = (
        True
        if (fneff is None)
        else xa_gtyp_chk_call_eff_allowed(
            hn,
            xa_gtyp_eff_subst_one(xa_gtyp_fn_cap_eff(hn, st0), fneff, emap, sym("subst"), None),
            state
        )
    )
    if (not (rawret is None)):
        rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl)
        iret0 = xa_gtyp_raw_eval(rawret, rtmap, st0, None)
        iret = (iret0 if (fneff is None) else xa_gtyp_rw_eff_eval(iret0, fneff, emap, sym("substt"), None))
        r0 = xa_gtyp_resolve_eval(iret, head(dyn2), None)
        return cons(xa_gtyp_erase_call_uvs(r0, cons(iret, iptypes)), dyn2)
    elif al_truthy(xa_gtyp_widened_p(grhit)):
        return cons(None, dyn2)
    elif (not (grhit is None)):
        rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, head(dyn2), grtbl)
        ufr = xa_gtyp_fresh_uvs_eval(grhit, rtmap, None, None, tail(dyn2))
        dyn3 = cons(head(dyn2), nth(2, ufr))
        iret = (
            nth(0, ufr)
            if (fneff is None)
            else xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, emap, sym("substt"), None)
        )
        r0 = xa_gtyp_resolve_eval(iret, head(dyn3), None)
        return cons(xa_gtyp_erase_call_uvs(r0, [iret]), dyn3)
    elif (al_truthy(isinf) and al_equal(hn, curfn)):
        return cons("__err__", dyn2)
    else:
        rbase = (None if (fhit is None) else xa_gtyp_norm_base(tail(fhit)))
        iret = (None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase)
        return cons(xa_gtyp_resolve_eval(iret, head(dyn2), None), dyn2)

# `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
# `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
# local
def xa_gtyp_apcv_bi(hn, args_orig, arg_vals, env, state, dyn, argc):
    hn_2 = xa_bi_name(hn)
    _dop = xa_trdyn_bi_opaque(hn_2, arg_vals, state, dyn)
    _nte = xa_nt_gchk_call(hn_2, argc, arg_vals, state, dyn)
    fast_bi = (
        sym("slow")
        if al_truthy(xa_nt_cast_head_p(hn_2))
        else xa_gtyp_apcv_fast_bi(hn_2, argc, arg_vals, state)
    )
    if al_truthy(xa_nt_cast_head_p(hn_2)):
        return cons(xa_nt_gcast_term(args_orig, state), dyn)
    elif (not al_eq(fast_bi, sym("slow"))):
        return cons(fast_bi, dyn)
    elif (al_equal(hn_2, "error") or al_equal(hn_2, "__xa_contract_fail")):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        return cons("__err__", dyn)
    elif al_equal(hn_2, "not"):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        return cons("bool", dyn)
    elif (al_equal(hn_2, "vec") or
        al_equal(hn_2, "__xa_raw_f64_struct") or
        al_equal(hn_2, "__xa_raw_i64_struct")):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        return xa_gtyp_eval_vec(hn_2, args_orig, arg_vals, state, dyn)
    elif al_equal(hn_2, "__xa_raw_f64_ref"):
        return cons("f64", dyn)
    elif al_equal(hn_2, "__xa_raw_i64_ref"):
        return cons("i64", dyn)
    elif (al_equal(hn_2, "__xa_plain_vec_p") or
        al_equal(hn_2, "__xa_raw_f64_struct_p") or
        al_equal(hn_2, "__xa_raw_i64_struct_p")):
        return cons("bool", dyn)
    elif ((al_equal(hn_2, "vec-ref") or al_equal(hn_2, "at")) and al_equal(argc, 2)):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        dyn1 = (xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, 0, state, dyn) if al_equal(hn_2, "at") else dyn)
        return xa_gtyp_eval_vecref(hn_2, args_orig, arg_vals, env, state, dyn1)
    elif ((al_equal(hn_2, "vec-set") or al_equal(hn_2, "put")) and al_equal(argc, 3)):
        _sl = xa_gtyp_chk_strict_lam_args(
            args_orig,
            xa_gtyp_vecset_strict_exps(args_orig, arg_vals, head(dyn)),
            state,
            dyn
        )
        return xa_gtyp_upd_keep_neg(
            hn_2,
            tail(arg_vals),
            xa_gtyp_eval_vecset(hn_2, args_orig, arg_vals, state, dyn),
            state
        )
    elif (al_equal(hn_2, "vec-make") and al_equal(argc, 2)):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        return xa_gtyp_eval_vec_make(args_orig, arg_vals, env, state, dyn)
    elif al_truthy(xa_vlu_bi_p(hn_2, argc)):
        _sl = (
            True
            if al_equal(hn_2, "vec-push")
            else xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        )
        return xa_vlu_eval_bi(hn_2, argc, args_orig, arg_vals, env, state, dyn)
    elif al_truthy(xa_gtyp_packed_bi_p(hn_2, argc)):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        pres = xa_gtyp_eval_packed_vecn(hn_2, argc, args_orig, arg_vals, env, state, dyn)
        if (not (pres is None)):
            return pres
        else:
            dyn1 = xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, 0, state, dyn)
            return cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn_2, argc)), dyn1)
    else:
        return xa_gtyp_apcv_bi_slow(hn_2, args_orig, arg_vals, env, state, dyn, argc)

# Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
# `'slow` to fall through.
# local
def xa_gtyp_apcv_fast_bi(hn, argc, arg_vals, state):
    if ((state[10] is None) and (al_len(hn) > 0)):
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 98):
            if (al_equal(argc, 2) and al_equal(hn, "byte")):
                t0 = nth(0, arg_vals)
                t1 = nth(1, arg_vals)
                if (((t0 is None) or al_equal(t0, "str")) and ((t1 is None) or al_equal(t1, "i64"))):
                    return "i64"
                else:
                    return sym("slow")
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 99):
            if (al_equal(argc, 2) and al_equal(hn, "cat")):
                t0 = nth(0, arg_vals)
                t1 = nth(1, arg_vals)
                if (((t0 is None) or al_equal(t0, "str")) and ((t1 is None) or al_equal(t1, "str"))):
                    return "str"
                else:
                    return sym("slow")
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 101):
            if (al_equal(argc, 2) and (al_equal(hn, "eq") or al_equal(hn, "equal"))):
                return xa_trdyn_eq_chk(arg_vals, state, "bool")
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 102):
            if (al_equal(argc, 1) and al_equal(hn, "f64p")):
                return "bool"
            elif (al_equal(argc, 2) and (al_len(hn) >= 3) and al_num_eq(al_at(hn, 1), 120)):
                t0 = nth(0, arg_vals)
                t1 = nth(1, arg_vals)
                if (((t0 is None) or al_equal(t0, "i64")) and ((t1 is None) or al_equal(t1, "i64"))):
                    if al_truthy(xa_str_in(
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
                    )):
                        return "i64"
                    elif al_truthy(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=")):
                        return "bool"
                    else:
                        return sym("slow")
                else:
                    return sym("slow")
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 109):
            if (al_equal(argc, 1) and al_equal(hn, "mapp")):
                return "bool"
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 110):
            if (al_equal(argc, 1) and (al_equal(hn, "null") or al_equal(hn, "not") or al_equal(hn, "numberp"))):
                return "bool"
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 112):
            if (al_equal(argc, 1) and al_equal(hn, "pairp")):
                return "bool"
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 115):
            if (al_equal(argc, 1) and al_equal(hn, "str")):
                return "str"
            elif (al_equal(argc, 1) and (al_equal(hn, "symbolp") or al_equal(hn, "stringp"))):
                return "bool"
            else:
                return sym("slow")
        elif al_equal(__xar_case_k, 118):
            if (al_equal(argc, 1) and al_equal(hn, "vecp")):
                return "bool"
            else:
                return sym("slow")
        else:
            return sym("slow")
    else:
        return sym("slow")

# `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
# finally the generic numeric/comparison/`int` bi result or the declared builtin return.
# local
def xa_gtyp_apcv_bi_slow(hn, args_orig, arg_vals, env, state, dyn, argc):
    hores = xa_gtyp_eval_ho_bi(hn, argc, args_orig, arg_vals, env, state, dyn)
    if (not (hores is None)):
        return hores
    else:
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        pres = xa_gtyp_eval_bi_poly(hn, argc, args_orig, arg_vals, state, dyn)
        if (not (pres is None)):
            return pres
        else:
            dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, 0, state, dyn)
            if (al_equal(hn, "int") and al_equal(argc, 1)):
                t0 = xa_gtyp_deref(head(arg_vals), head(dyn1))
                return cons(
                    ("i64" if (al_equal(t0, "f64") or al_equal(t0, "i64")) else ("int" if (al_equal(t0, "int") or al_equal(t0, "num")) else None)),
                    dyn1
                )
            elif al_truthy(xa_str_in(hn, "+", "-", "*", "/")):
                dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1)
                return cons((xa_gtyp_num_res_type(arg_vals, head(dyn2), "i64") if (argc > 0) else "i64"), dyn2)
            elif (al_equal(hn, "mod") and al_equal(argc, 2)):
                return cons(xa_gtyp_num_res_type(tail(arg_vals), head(dyn1), "i64"), dyn1)
            elif al_truthy(xa_str_in(hn, "<", "<=", ">", ">=", "=")):
                dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1)
                return cons("bool", dyn2)
            elif al_truthy(xa_str_in(hn, "assoc", "member")):
                return xa_gtyp_upd_keep_neg(
                    hn,
                    arg_vals,
                    cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc)), dyn1),
                    state
                )
            else:
                return cons(xa_gtyp_bi_ret_type(hn, argc), dyn1)

# Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`.
def xa_gtyp_push_case_items(scrut, cls, env, state, dyn, acc):
    if (cls is None):
        return reverse(acc)
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return xa_gtyp_push_case_items(scrut, tail(cls), env, state, dyn, acc)
        else:
            aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn)
            return xa_gtyp_push_case_items(scrut, tail(cls), env, state, dyn, cons(cons(xa_mac_mk_progn(tail(cl)), aenv), acc))

# Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`).
def xa_gtyp_case_has_def_p(cls, hasdef):
    if (cls is None):
        return hasdef
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
            return None
        else:
            return xa_gtyp_case_has_def_p(tail(cls), (hasdef if al_truthy(hasdef) else xa_case_is_def_head_p(head(cl))))

# Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any).
def xa_typ_mut_bytes_arg_type(hn, argc, idx):
    if (not al_truthy(string_eq_at(hn, 0, "mut-bytes-"))):
        return 0
    elif (al_equal(argc, 1) and al_equal(hn, "mut-bytes-len")):
        return "mut-bytes"
    elif (al_equal(argc, 2) and
        al_truthy(xa_str_in(hn, "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at", "mut-bytes-i64-at"))):
        if al_equal(idx, 0):
            return "mut-bytes"
        else:
            return 1
    elif (al_equal(argc, 3) and
        al_truthy(xa_str_in(hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!"))):
        if al_equal(idx, 0):
            return "mut-bytes"
        else:
            return 1
    elif (al_equal(argc, 3) and al_equal(hn, "mut-bytes-set-i64!")):
        if al_equal(idx, 0):
            return "mut-bytes"
        elif al_equal(idx, 1):
            return 1
        else:
            return "int"
    elif (al_equal(argc, 4) and al_equal(hn, "mut-bytes-fill!")):
        if al_equal(idx, 0):
            return "mut-bytes"
        else:
            return 1
    elif (al_equal(argc, 5) and al_equal(hn, "mut-bytes-copy-from!")):
        if al_equal(idx, 0):
            return "mut-bytes"
        elif al_equal(idx, 2):
            return 0
        else:
            return 1
    elif (al_equal(argc, 6) and al_equal(hn, "mut-bytes-swizzle4!")):
        if al_equal(idx, 0):
            return "mut-bytes"
        elif al_equal(idx, 2):
            return 0
        else:
            return 1
    elif (al_equal(argc, 9) and
        al_truthy(xa_str_in(hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!"))):
        if al_equal(idx, 2):
            return "mut-bytes"
        elif (al_equal(idx, 4) or al_equal(idx, 6)):
            return 0
        else:
            return 1
    elif (al_equal(argc, 9) and al_equal(hn, "mut-bytes-yuv420-to-rgba!")):
        if al_equal(idx, 0):
            return "mut-bytes"
        elif (al_equal(idx, 2) or al_equal(idx, 3) or al_equal(idx, 4)):
            return 0
        else:
            return 1
    else:
        return 0

# Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
# vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
def xa_gtyp_never_nil_p(tp):
    if stringp(tp):
        return al_or(
            xa_typ_is_struct_p(tp),
            lambda: al_or(
                xa_sym_lit_p(tp),
                lambda: xa_str_in(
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
    elif (pairp(tp) is None):
        return None
    elif al_equal(head(tp), "fn"):
        return True
    elif (al_equal(head(tp), "g") or al_equal(head(tp), "m")):
        return (stringp(nth(1, tp)) and al_bool((not al_equal(nth(1, tp), "list"))))
    elif al_equal(head(tp), "h"):
        return al_equal(nth(1, tp), "vec")
    elif al_equal(head(tp), "vn"):
        return True
    elif al_equal(head(tp), "or"):
        return xa_gtyp_never_nil_all_p(nth(1, tp))
    else:
        return None

# Tests whether every member of a closed union never holds `nil` at runtime.
def xa_gtyp_never_nil_all_p(ms):
    if (ms is None):
        return True
    elif al_truthy(xa_gtyp_never_nil_p(head(ms))):
        return xa_gtyp_never_nil_all_p(tail(ms))
    else:
        return None

# Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
# always runs (a nullable, `bool` or untyped local keeps the fallthrough).
def xa_gtyp_cond_local_never_nil_p(test, env, state, subst):
    if ((test is None) or (symbolp(test) is None)):
        return None
    else:
        nm = str(test)
        hit = xa_avl_get(nm, head(env))
        return (
            (
                xa_gtyp_never_nil_p(xa_gtyp_deref(tail(hit), subst))
                if (xa_sb_has_p(nm, state[4]) is None)
                else None
            )
            if (not (hit is None))
            else None
        )

# Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
# paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
# local
def xa_gtyp_ja_wash_push(a, b, rem, subst):
    if (pairp(a) and al_equal(head(a), "?") and pairp(b) and al_equal(head(b), "?")):
        return cons(cons(nth(1, a), nth(1, b)), rem)
    elif (pairp(a) and al_equal(head(a), "?")):
        return cons(cons(nth(1, a), b), rem)
    elif (pairp(b) and al_equal(head(b), "?")):
        return cons(cons(a, nth(1, b)), rem)
    elif (pairp(a) and al_equal(head(a), "u")):
        return cons(cons(nth(1, a), b), cons(cons(nth(2, a), b), rem))
    elif (pairp(b) and al_equal(head(b), "u")):
        return cons(cons(a, nth(1, b)), cons(cons(a, nth(2, b)), rem))
    elif ((pairp(a) is None) or (pairp(b) is None)):
        return rem
    elif (al_truthy(xa_gtrec_term_p(a)) and al_truthy(xa_gtrec_term_p(b))):
        return xa_gtrec_claim_pairs(a, b, rem)
    elif (al_equal(head(a), "values") and
        al_equal(head(b), "values") and
        al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b)))):
        return xa_gtyp_push_pairs(nth(1, a), nth(1, b), rem)
    elif ((al_equal(head(a), "g") or al_equal(head(a), "m")) and
        (al_equal(head(b), "g") or al_equal(head(b), "m")) and
        al_equal(nth(1, a), nth(1, b)) and
        al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    elif (al_equal(head(a), "g") and
        al_equal(head(b), "g") and
        al_equal(nth(1, a), "list") and
        al_equal(xa_list_len(nth(2, a)), 1) and
        al_equal(nth(1, b), "pair") and
        al_equal(xa_list_len(nth(2, b)), 2)):
        r1 = cons(cons(head(nth(2, a)), head(nth(2, b))), rem)
        if al_equal(xa_gtyp_deref(nth(1, nth(2, b)), subst), "nil"):
            return r1
        else:
            return cons(cons(a, nth(1, nth(2, b))), r1)
    elif (al_equal(head(a), "g") and
        al_equal(head(b), "g") and
        al_equal(nth(1, a), "pair") and
        al_equal(xa_list_len(nth(2, a)), 2) and
        al_equal(nth(1, b), "list") and
        al_equal(xa_list_len(nth(2, b)), 1)):
        r1 = cons(cons(head(nth(2, a)), head(nth(2, b))), rem)
        if al_equal(xa_gtyp_deref(nth(1, nth(2, a)), subst), "nil"):
            return r1
        else:
            return cons(cons(nth(1, nth(2, a)), b), r1)
    elif (al_equal(head(a), "fn") and
        al_equal(head(b), "fn") and
        al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b)))):
        return cons(cons(nth(2, a), nth(2, b)), rem)
    elif (al_truthy(xa_gtyp_het_vec_slots_p(a)) and
        al_truthy(xa_gtyp_het_vec_slots_p(b)) and
        al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    elif (al_truthy(xa_gtyp_het_vec_slots_p(a)) and
        al_equal(head(b), "g") and
        al_equal(nth(1, b), "tuple") and
        al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    elif (al_truthy(xa_gtyp_het_vec_slots_p(b)) and
        al_equal(head(a), "g") and
        al_equal(nth(1, a), "tuple") and
        al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(2, b), rem)
    elif (al_equal(head(a), "g") and
        al_equal(nth(1, a), "vec") and
        pairp(xa_nth_safe(3, a)) and
        al_equal(head(b), "g") and
        al_equal(nth(1, b), "tuple") and
        al_equal(xa_list_len(nth(3, a)), xa_list_len(nth(2, b)))):
        return xa_gtyp_push_pairs(nth(3, a), nth(2, b), rem)
    elif (al_equal(head(b), "g") and
        al_equal(nth(1, b), "vec") and
        pairp(xa_nth_safe(3, b)) and
        al_equal(head(a), "g") and
        al_equal(nth(1, a), "tuple") and
        al_equal(xa_list_len(nth(3, b)), xa_list_len(nth(2, a)))):
        return xa_gtyp_push_pairs(nth(2, a), nth(3, b), rem)
    else:
        return rem

# Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
# against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
# local
def xa_gtyp_ja_wash_loop(stk, subst, n):
    if (stk is None):
        return None
    else:
        pr = head(stk)
        a = xa_gtyp_deref_raw(head(pr), subst)
        b = xa_gtyp_deref_raw(tail(pr), subst)
        rem = tail(stk)
        if (n > (4 * xa_gtyp_size_lim())):
            return True
        elif (al_truthy(xa_gtyp_ea_p(a)) or
            al_truthy(xa_gtyp_ea_p(b)) or
            al_equal(a, "__err__") or
            al_equal(b, "__err__")):
            return xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        elif ((pairp(a) and al_equal(head(a), "eff")) or (pairp(b) and al_equal(head(b), "eff"))):
            return xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        elif (((a is None) or al_truthy(xa_gtyp_ja_p(a))) and al_truthy(xa_gtyp_eff_claim_neg_p(b, subst))):
            return True
        elif (((b is None) or al_truthy(xa_gtyp_ja_p(b))) and al_truthy(xa_gtyp_eff_claim_neg_p(a, subst))):
            return True
        elif ((a is None) or (b is None) or al_truthy(xa_gtyp_ja_p(a)) or al_truthy(xa_gtyp_ja_p(b))):
            return xa_gtyp_ja_wash_loop(rem, subst, (n + 1))
        else:
            return xa_gtyp_ja_wash_loop(xa_gtyp_ja_wash_push(a, b, rem, subst), subst, (n + 1))

# True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
# negative-obligation member at top level or inside a compound type.
def xa_gtyp_ja_wash_p(t1, t2, subst):
    return (
        xa_gtyp_ja_wash_loop([cons(t1, t2)], subst, 0)
        if al_truthy((
            True
            if pairp(t1)
            else (
                True
                if pairp(t2)
                else al_or(
                    (xa_typ_is_struct_p(t1) if stringp(t1) else None),
                    lambda: (xa_typ_is_struct_p(t2) if stringp(t2) else None)
                )
            )
        ))
        else None
    )

# Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
# the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
# provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
def xa_gtyp_join_nonexh(acc, subst):
    d = xa_gtyp_deref_raw(acc, subst)
    if al_truthy(xa_gtyp_ea_p(d)):
        return ["ea"]
    elif ((d is None) or al_equal(d, "__err__")):
        return None
    elif al_truthy(xa_gtyp_eff_claim_neg_p(d, subst)):
        return xa_gtyp_join_nil_with(d, True)
    else:
        return xa_gtyp_mk_ja([d, "nil"])

# Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
# that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
def xa_gtyp_eval_cond(cls, env, arms, tacc, kstk, state, dyn, exh):
    if (cls is None):
        return xa_gtyp_join_cond_arms(arms, tacc, exh, env, kstk, state, dyn)
    elif pairp(head(cls)):
        return xa_gtyp_eval(head(head(cls)), env, cons([7, cls, env, arms, exh, tacc], kstk), state, dyn)
    else:
        return xa_gtyp_eval_cond(tail(cls), env, arms, tacc, kstk, state, dyn, exh)

# Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
# test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
def xa_gtyp_join_cond_arms(arms, tacc, exhaustive, env, kstk, state, dyn):
    items = reverse(arms)
    if (items is None):
        return xa_gtyp_cont(
            (None if al_equal(tacc, "__err__") else (tacc if al_truthy(exhaustive) else xa_gtyp_join_nonexh(tacc, head(dyn)))),
            env,
            kstk,
            state,
            dyn
        )
    else:
        return xa_gtyp_eval(
            head(head(items)),
            tail(head(items)),
            cons([1, tacc, tail(items), exhaustive], kstk),
            state,
            dyn
        )

# Tail-recursive helper pairing each expression in a list with its active generic type environment.
def xa_gtyp_push_pairs_env_loop[A, B](xs: list[A], env: B, acc: XaCompAnaPairList[A, B]) -> XaCompAnaPairList[A, B]:
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_push_pairs_env_loop(tail(xs), env, cons(cons(head(xs), env), acc))

# Pairs a list of expressions with `env` for sequential generic type evaluation.
def xa_gtyp_push_pairs_env[A, B](xs: list[A], env: B) -> XaCompAnaPairList[A, B]:
    return xa_gtyp_push_pairs_env_loop(xs, env, None)

# Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements.
def xa_gtyp_short_circuit_items(args, truth, env, state, dyn, acc):
    if (args is None):
        return reverse(acc)
    else:
        val = head(args)
        done = cons(cons(val, env), acc)
        next = xa_gtyp_f64_test_env(val, truth, env, state, head(dyn))
        if al_truthy(next):
            nenv = (
                xa_gtyp_if_then_env(val, tail(next), state, dyn)
                if al_truthy(truth)
                else xa_gtyp_if_else_env(val, tail(next), state, dyn)
            )
            return xa_gtyp_short_circuit_items(tail(args), truth, nenv, state, dyn, done)
        else:
            return reverse(done)

# Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
# `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
def xa_gtyp_tail_lambda_p(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) and symbolp(head(e)) and al_truthy(xa_proper_list_p(e))):
            hn = str(head(e))
            args = tail(e)
            if al_equal(hn, "lambda"):
                return True
            elif al_equal(hn, "if"):
                return xa_gtyp_tail_lambda_p((xa_rev_prepend(tail(args), rem) if pairp(args) else rem))
            elif (al_equal(hn, "progn") or al_equal(hn, "let") or al_equal(hn, "let*")):
                body = (args if al_equal(hn, "progn") else (tail(args) if pairp(args) else None))
                return xa_gtyp_tail_lambda_p((cons(xa_gtyp_last_elt(body), rem) if pairp(body) else rem))
            elif (al_equal(hn, "cond") or al_equal(hn, "case")):
                return xa_gtyp_tail_lambda_p(xa_gtyp_push_clause_tails(((tail(args) if pairp(args) else None) if al_equal(hn, "case") else args), rem))
            elif al_equal(hn, "or"):
                return xa_gtyp_tail_lambda_p(xa_rev_prepend(args, rem))
            elif al_equal(hn, "and"):
                return xa_gtyp_tail_lambda_p((cons(xa_gtyp_last_elt(args), rem) if pairp(args) else rem))
            else:
                return xa_gtyp_tail_lambda_p(rem)
        else:
            return xa_gtyp_tail_lambda_p(rem)

# Returns the last element of a non-empty proper list.
def xa_gtyp_last_elt(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_gtyp_last_elt(tail(xs))

# Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`.
def xa_gtyp_push_clause_tails(cls, rem):
    if (pairp(cls) is None):
        return rem
    elif (pairp(head(cls)) and al_truthy(xa_proper_list_p(head(cls))) and pairp(tail(head(cls)))):
        return xa_gtyp_push_clause_tails(tail(cls), cons(xa_gtyp_last_elt(tail(head(cls))), rem))
    else:
        return xa_gtyp_push_clause_tails(tail(cls), rem)

# Evaluates sequence operands without propagating their final type, retaining each work charge.
def xa_gtyp_eval_discard_args(args, env, kstk, state, dyn):
    if (args is None):
        return xa_gtyp_cont(None, env, kstk, state, dyn)
    else:
        return xa_gtyp_eval(
            head(args),
            env,
            cons([4, xa_gtyp_push_pairs_env(tail(args), env), None, None], kstk),
            state,
            dyn
        )

# Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
# `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
# `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
# always checked as an `any` argument (`xa-gtyp-chk-any-args`).
def xa_gtyp_eval_escape(hn, args, env, kstk, state, dyn):
    ret = (("__err__" if al_equal(hn, "return-val") else "__unk__") if al_truthy(state[10]) else None)
    if (args is None):
        return xa_gtyp_cont(ret, env, kstk, state, dyn)
    else:
        return xa_gtyp_eval(
            head(args),
            env,
            cons([4, xa_gtyp_push_pairs_env(tail(args), env), True, [12, ret, env, hn]], kstk),
            state,
            dyn
        )

# `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
# emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
def xa_gtyp_mfld_spec(args):
    if (pairp(args) and
        (xa_mty_marker_spec(args) is None) and
        (head(args) is None) and
        pairp(tail(args)) and
        pairp(tail(tail(args))) and
        (nth(2, args) is None) and
        pairp(tail(tail(tail(args)))) and
        (tail(tail(tail(tail(args)))) is None)):
        q = nth(3, args)
        if (pairp(q) and
            al_equal(head(q), sym("quote")) and
            pairp(tail(q)) and
            pairp(nth(1, q)) and
            symbolp(head(nth(1, q))) and
            pairp(tail(nth(1, q))) and
            stringp(nth(1, nth(1, q))) and
            (xa_trdyn_mspec(args) is None)):
            return nth(1, q)
        else:
            return None
    else:
        return None

# Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
# bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
# the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
# or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
# ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
def xa_gtyp_eval_mfld(rhs, spec, env, kstk, state, dyn):
    vs = (
        nth(1, rhs)
        if (pairp(rhs) and pairp(tail(rhs)) and symbolp(nth(1, rhs)) and (not (nth(1, rhs) is None)))
        else None
    )
    acc = str(head(spec))
    tname = nth(1, spec)
    av = (None if (vs is None) else xa_gtyp_try_atom_val(vs, head(env)))
    vt = (None if (av is None) else xa_gtyp_deref(tail(av), head(dyn)))
    adt_p = (
        (stringp(vt) and al_equal(vt, ("struct:" + tname))) or
        (pairp(vt) and (al_equal(head(vt), "g") and al_equal(nth(1, vt), tname)))
    )
    strict_p = state[10]
    _nt = (
        True
        if (al_truthy(adt_p) or (vt is None))
        else xa_mty_chk_nom_member(vt, tname, xa_mty_cx(state, dyn))
    )
    if (al_truthy(strict_p) and pairp(vt) and al_equal(head(vt), "tp")):
        return xa_gtyp_eval(rhs, env, kstk, state, dyn)
    elif (al_truthy(strict_p) and (not (vt is None)) and (not al_truthy(adt_p))):
        gid = tail(dyn)
        return xa_gtyp_cont(["tp", cons(None, ("#mf:" + str(gid)))], env, kstk, state, cons(head(dyn), (gid + 1)))
    elif (vs is None):
        if al_truthy(strict_p):
            gid = tail(dyn)
            return xa_gtyp_cont(["tp", cons(None, ("#mf:" + str(gid)))], env, kstk, state, cons(head(dyn), (gid + 1)))
        else:
            return xa_gtyp_cont(None, env, kstk, state, dyn)
    else:
        ghit = xa_gtyp_raw_signature(acc, state)
        res = xa_gtyp_apcv_user(acc, [vs], [(vt if al_truthy(adt_p) else None)], env, state, dyn, 1, ghit, state[0], state[2], state[3], state[6])
        if ((kstk is None) and (state[8] is None)):
            return res
        else:
            return xa_gtyp_cont(head(res), env, kstk, state, tail(res))

# Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
# preserving parameter static types across contract snapshot wrappers.
def xa_gtyp_eval_uniq(args, env, kstk, state, dyn):
    if al_truthy(xa_mty_marker_spec(args)):
        return xa_mty_eval(xa_mty_marker_spec(args), args, env, kstk, state, dyn)
    elif al_truthy(xa_trdyn_mspec(args)):
        return xa_trdyn_eval_marker(args, env, kstk, state, dyn)
    elif al_truthy(xa_gtyp_mfld_spec(args)):
        return xa_gtyp_eval_mfld(nth(1, args), xa_gtyp_mfld_spec(args), env, kstk, state, dyn)
    elif (pairp(tail(args)) and pairp(tail(tail(args))) and al_truthy(xa_cc_copy_tag_p(nth(2, args)))):
        return xa_gtyp_eval(nth(1, nth(2, args)), env, kstk, state, dyn)
    elif (pairp(tail(args)) and
        pairp(tail(tail(args))) and
        pairp(nth(2, args)) and
        al_equal(head(nth(2, args)), sym("quote")) and
        pairp(tail(nth(2, args)))):
        rawt = nth(1, nth(2, args))
        declt = xa_gtyp_raw_eval(rawt, state[7], state[3], None)
        rhs = nth(1, args)
        if (pairp(declt) and
            al_equal(head(declt), "fn") and
            pairp(rhs) and
            symbolp(head(rhs)) and
            al_equal(str(head(rhs)), "lambda") and
            pairp(tail(rhs))):
            lh = xa_parse_lambda_hdr(tail(rhs))
            rawps = nth(0, lh)
            hasret = nth(2, lh)
            rawret = nth(3, lh)
            lbody = nth(4, lh)
            fps = nth(1, declt)
            fret = nth(2, declt)
            deff = xa_gtyp_fn_eff(declt)
            if (not al_equal(xa_list_len(rawps), xa_list_len(fps))):
                raise RuntimeError(("Type error in " + (state[0] + (": let binding expected " + (xa_gtyp_fmt_eval(declt, head(dyn), None) + (", got " + (str(xa_list_len(rawps)) + "-arg lambda")))))))
            else:
                br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn)
                nenv = head(br)
                dyn0 = tail(br)
                leff = xa_gtyp_lam_eff_body(lbody, nenv, state, head(dyn0))
                _efchk = (
                    raise_err(("Capability error in " + (state[0] + (": function effect " + (xa_gtyp_fmt_eff(leff) + (" exceeds expected " + xa_gtyp_fmt_eff(deff)))))))
                    if ((not (deff is None)) and (not al_truthy(xa_gtyp_eff_sub_p(leff, deff))))
                    else True
                )
                dyn1 = (
                    (
                        lambda _rv:
                            (
                                lambda dret:
                                    (
                                        lambda d1:
                                            (
                                                lambda ur:
                                                    (
                                                        tail(ur)
                                                        if al_truthy(head(ur))
                                                        else raise_err(("Type error in " + (state[0] + (": let binding expected return " + (xa_gtyp_fmt_eval(fret, head(d1), None) + (", got " + xa_gtyp_fmt_eval(dret, head(d1), None)))))))
                                                    )
                                            )(xa_gtyp_unify_one(dret, fret, d1))
                                    )(xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, dret, None), state, dyn0))
                            )(xa_gtyp_raw_eval(rawret, state[7], state[3], None))
                    )(xa_gtyp_validate_body_type(rawret, state))
                    if al_truthy(hasret)
                    else xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn0)
                )
                return xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
        elif (pairp(declt) and al_equal(head(declt), "fn") and al_truthy(xa_gtyp_tail_lambda_p([rhs]))):
            dyn1 = xa_gtyp_chk_loop([[rhs, env, declt]], state, dyn)
            return xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
        elif ((not (declt is None)) and
            pairp(rhs) and
            symbolp(head(rhs)) and
            (xa_gtrec_top_rec_p(declt, head(dyn)) is None) and
            (al_truthy(xa_str_in(str(head(rhs)), "if", "cond", "case", "progn", "let", "let*", "mv-let")) or
                (al_equal(str(head(rhs)), "lambda") and
                    al_truthy((lambda u: (pairp(u) and al_equal(head(u), "fn")))(xa_gtyp_unwrap_opt(declt, head(dyn))))) or
                (al_equal(str(head(rhs)), "vec") and
                    al_truthy((
                        lambda u:
                            (pairp(u) and (al_equal(head(u), "g") and al_equal(nth(1, u), "tuple")))
                    )(xa_gtyp_unwrap_opt(declt, head(dyn))))) or
                (al_equal(str(head(rhs)), "values") and pairp(declt) and al_equal(head(declt), "values")))):
            dyn1 = xa_gtyp_chk_loop([[rhs, env, declt]], state, dyn)
            return xa_gtyp_cont(xa_gtyp_resolve_eval(declt, head(dyn1), None), env, kstk, state, dyn1)
        else:
            return xa_gtyp_eval(rhs, env, cons([11, declt, env, rhs], kstk), state, dyn)
    elif pairp(tail(args)):
        return xa_gtyp_eval(nth(1, args), env, kstk, state, dyn)
    else:
        return xa_gtyp_cont(None, env, kstk, state, dyn)

# Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`.
def xa_gtyp_try_atom_val(e, lex):
    if (e is None):
        return cons(sym("ok"), "nil")
    elif f64p(e):
        return cons(sym("ok"), "f64")
    elif numberp(e):
        if al_truthy(xa_fixnum_fits(e)):
            return cons(sym("ok"), "i64")
        elif ((e >= -9223372036854775808) and (e <= 9223372036854775807)):
            return cons(sym("ok"), "i64b")
        else:
            return cons(sym("ok"), "int")
    elif stringp(e):
        return cons(sym("ok"), "str")
    elif symbolp(e):
        nm = str(e)
        bh = xa_avl_get(nm, lex)
        if (not (bh is None)):
            typ = tail(bh)
            if (pairp(typ) and al_equal(head(typ), "poly")):
                return None
            elif (typ is None):
                return [sym("ok")]
            else:
                return cons(sym("ok"), typ)
        elif al_eq(e, True):
            return cons(sym("ok"), "bool")
        else:
            return None
    elif (pairp(e) is None):
        return cons(sym("ok"), None)
    else:
        return None

