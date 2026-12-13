# [Alien pure view (python) | 140 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Evaluate all expressions in a (decreases ...) tuple into non-negative integer measure term IDs.
def xan_vc_eval_measures(decs, env, st, genv, acc):
    if (decs is None):
        return cons(True, cons(reverse(acc), st))
    else:
        return xan_let_ok(
            (r(xan_vc_eval_measure_expr(head(decs), env, st, genv)))(),
            xan_vc_eval_measures(tail(decs), env, tail(r), genv, cons(head(r), acc))
        )

# Build lexicographic strict decrease negated states:
# Must prove: all cur_j >= 0, all arg_j >= 0, AND (arg_0 < cur_0 \/ (arg_0 = cur_0 /\ arg_1 < cur_1) \/ ...)
def xan_vc_prove_all_nonneg(ids, st, desc):
    if (ids is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (r(xan_vc_prove_le(st, xan_lin_var_c(head(ids), -1), (desc + " >= 0"))))(),
            xan_vc_prove_all_nonneg(tail(ids), r, desc)
        )

# V-06: the compiled `decreases` check traps unless every int measure is >= 0 on entry, so prove that under the
# requires for recursive and non-recursive functions alike (list/vector lengths and ADT sizes are never negative).
def xan_vc_prove_entry_measures(decs, env, st, genv, nm):
    if (decs is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (er(xan_vc_eval(head(decs), env, st, genv, None)))(),
            (
                cons(None, "decreases measure must be deterministic (single branch)")
                if (not al_num_eq(xan_proper_list_len(er), 1))
                else (
                    lambda b:
                        (
                            lambda id:
                                (
                                    lambda k:
                                        (
                                            lambda s1:
                                                (
                                                    xan_let_ok(
                                                        (s2(xan_vc_prove_le(s1, xan_lin_var_c(id, -1), ("decreases measure >= 0 on entry to " + str(nm)))))(),
                                                        xan_vc_prove_entry_measures(tail(decs), env, s2, genv, nm)
                                                    )
                                                    if al_truthy(xan_int_k_p(k))
                                                    else xan_vc_prove_entry_measures(tail(decs), env, s1, genv, nm)
                                                )
                                        )(al_at(b, 2))
                                )(al_at(b, 1))
                        )(al_at(b, 0))
                )(head(er))
            )
        )

# Preserve updated VC and certificate counters from a sub-proof without leaking temporary path hypotheses.
def xan_st_with_counts(st, n_vc, n_cert):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3),
        al_at(st, 4),
        al_at(st, 5),
        n_vc,
        n_cert,
        xan_st_evs(st),
        xan_st_mode(st)
    ]

# Lex decrease check: cur-ids and arg-ids (non-empty same length).
# To prove (a0 < c0 \/ (a0 = c0 /\ rest)):
# Refute (a0 > c0) AND refute (a0 = c0 /\ ~rest), NEVER leaking temporary a0 = c0 into returned state!
def xan_vc_prove_lex_dec(cur_ids, arg_ids, st):
    if (cur_ids is None):
        return cons(None, "Verification failed: decreases measure did not strictly decrease")
    else:
        c0 = head(cur_ids)
        a0 = head(arg_ids)
        return xan_let_ok(
            (st1(xan_vc_prove_le(st, xan_lin_diff(a0, c0), "decreases measure <= previous")))(),
            (
                lambda st_eq:
                    (
                        (
                            lambda dr:
                                (cons(True, xan_st_bump_vc(st1, 1, 1)) if al_eq(head(dr), sym("dead")) else (cons(None, tail(dr)) if al_eq(head(dr), sym("kernel-err")) else cons(None, "Verification failed: decreases measure not strictly smaller")))
                        )(xan_st_check_dead(st_eq))
                        if (tail(cur_ids) is None)
                        else xan_let_ok(
                            (r2(xan_vc_prove_lex_dec(tail(cur_ids), tail(arg_ids), st_eq)))(),
                            cons(True, xan_st_with_counts(st1, al_at(r2, 6), al_at(r2, 7)))
                        )
                    )
            )(xan_st_add_eq_int(st1, xan_lin_diff(a0, c0)))
        )

# Collect entry and recursive-call sizeof term IDs for all ADT parameters in fixed parameter order.
def xan_vc_collect_adt_sizes(adt_ps, arg_ids, st, c_acc, a_acc):
    if (adt_ps is None):
        return [reverse(c_acc), reverse(a_acc), st]
    else:
        p = head(adt_ps)
        pidx = head(p)
        pvid = tail(p)
        avid = nth(pidx, arg_ids)
        sr1 = xan_st_sizeof(st, pvid)
        sr2 = xan_st_sizeof(tail(sr1), avid)
        return xan_vc_collect_adt_sizes(tail(adt_ps), arg_ids, tail(sr2), cons(head(sr1), c_acc), cons(head(sr2), a_acc))

# Structural ADT termination: FIXED global lexicographic order over (sizeof(adt_0), ..., sizeof(adt_{k-1})).
# Every sizeof(t) >= 1 >= 0, so lex order over Nat^k is strictly well-founded across all call sites!
def xan_vc_prove_adt_dec(adt_ps, arg_ids, st):
    if (adt_ps is None):
        return cons(None, "Verification failed: recursive call requires (decreases ...) or ADT structural param")
    else:
        sv = xan_vc_collect_adt_sizes(adt_ps, arg_ids, st, None, None)
        cids = al_at(sv, 0)
        aids = al_at(sv, 1)
        st1 = al_at(sv, 2)
        return xan_vc_prove_lex_dec(cids, aids, st1)

# Return true if any type expression in a list mentions a symbol from tps.
def xan_type_list_has_tparam_p(xs, tps):
    if (xs is None):
        return None
    elif al_truthy(xan_type_has_tparam_p(head(xs), tps)):
        return True
    else:
        return xan_type_list_has_tparam_p(tail(xs), tps)

# Return true if a type expression mentions any function type parameter from tps (recursively).
def xan_type_has_tparam_p(ty, tps):
    if (tps is None):
        return None
    elif symbolp(ty):
        return al_bool((not (member(ty, tps) is None)))
    elif (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty))):
        hd = head(ty)
        s = string_downcase(str(head(ty)))
        if (al_eq(hd, sym("__xan_nom")) or al_equal(s, "struct")):
            return None
        elif (al_equal(s, "fn") and
            (al_num_eq(xan_proper_list_len(ty), 3) or al_num_eq(xan_proper_list_len(ty), 4)) and
            al_truthy(xan_proper_list_p(head(tail(ty))))):
            return al_or(
                xan_type_list_has_tparam_p(head(tail(ty)), tps),
                lambda: xan_type_has_tparam_p(nth(2, ty), tps)
            )
        else:
            return xan_type_list_has_tparam_p(tail(ty), tps)
    else:
        return None

# Apply per-slot utd wrapping to a polymorphic (values ...) return kind for slots mentioning tps.
def xan_mark_poly_ret_list(raw_tys, inst_ks, tps, acc):
    if ((raw_tys is None) or (inst_ks is None)):
        return reverse(acc)
    else:
        return xan_mark_poly_ret_list(tail(raw_tys), tail(inst_ks), tps, cons(xan_mark_poly_ret_kind(head(raw_tys), head(inst_ks), tps), acc))

# Return true if any semantic kind in a list contains an abstract (tparam . sym) kind.
def xan_kind_list_has_tparam_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_kind_has_tparam_p(head(ks))):
        return True
    else:
        return xan_kind_list_has_tparam_p(tail(ks))

# Return true if a semantic kind contains an abstract (tparam . sym) kind.
def xan_kind_has_tparam_p(k):
    if (not pairp(k)):
        return None
    elif al_eq(head(k), sym("tparam")):
        return True
    elif (al_eq(head(k), sym("utd")) or
        al_eq(head(k), sym("list")) or
        al_eq(head(k), sym("vec")) or
        al_eq(head(k), sym("pvec")) or
        al_eq(head(k), sym("opt")) or
        al_eq(head(k), sym("pid"))):
        return xan_kind_has_tparam_p(tail(k))
    elif (al_eq(head(k), sym("tuple")) or al_eq(head(k), sym("values")) or al_eq(head(k), sym("union"))):
        return xan_kind_list_has_tparam_p(tail(k))
    elif (al_eq(head(k), sym("map")) or al_eq(head(k), sym("pair"))):
        return al_or(xan_kind_has_tparam_p(head(tail(k))), lambda: xan_kind_has_tparam_p(tail(tail(k))))
    elif al_eq(head(k), sym("fn")):
        return al_or(xan_kind_list_has_tparam_p(head(tail(k))), lambda: xan_kind_has_tparam_p(tail(tail(k))))
    elif al_eq(head(k), sym("fn-eff")):
        return al_or(
            xan_kind_list_has_tparam_p(head(tail(tail(k)))),
            lambda: xan_kind_has_tparam_p(tail(tail(tail(k))))
        )
    elif (al_eq(head(k), sym("struct")) or al_eq(head(k), sym("data"))):
        return xan_kind_list_has_tparam_p(tail(tail(k)))
    else:
        return None

# Mark instantiated return kinds (and individual (values ...) slots) mentioning unguarded type parameters as utd (C6).
def xan_mark_poly_ret_kind(raw_rt, inst_k, tps):
    if (tps is None):
        return inst_k
    elif (al_truthy(xan_values_kind_p(inst_k)) and
        pairp(raw_rt) and
        symbolp(head(raw_rt)) and
        al_equal(string_downcase(str(head(raw_rt))), "values")):
        return cons(sym("values"), xan_mark_poly_ret_list(tail(raw_rt), tail(inst_k), tps, None))
    elif (al_truthy(xan_type_has_tparam_p(raw_rt, tps)) and
        (not al_truthy(xan_kind_has_tparam_p(inst_k)))):
        return xan_utd_kind(inst_k)
    else:
        return inst_k

# Bind callee params to argument ids/kinds: a guarded scalar/non-bool/non-opt/non-tuple param (gs flag) binds an
# unvalidated argument with the formal kind; polymorphic, bool, (? T), and tuple params keep their actual kind.
def xan_vc_bind_call_env(pnames, aids, aks, pks, gs, env):
    if (pnames is None):
        return env
    else:
        ak = head(aks)
        pk = head(pks)
        bk = (
            pk
            if (al_truthy(xan_utd_p(ak)) and
                al_truthy(head(gs)) and
                (not (pk is None)) and
                (not al_truthy(xan_bool_or_opt_bool_p(pk))) and
                (not al_truthy(xan_opt_kind_p(pk))) and
                (not al_truthy(xan_union_kind_p(pk))) and
                (not al_truthy(xan_tuple_kind_p(pk))))
            else ak
        )
        return xan_vc_bind_call_env(tail(pnames), tail(aids), tail(aks), tail(pks), tail(gs), map_put(env, head(pnames), cons(head(aids), bk)))

# Per-parameter validation flags of a signature (xan-vc-bind-call-env, xan-vc-guard-int-args): a parameter mentioning a
# function type parameter is never trusted as its formal kind, since its guard checks only the outer shape.
def xan_sig_param_guards(sig):
    tps = al_at(sig, 8)
    ptys = al_at(sig, 9)
    if (tps is None):
        return xan_repeat_kind(xan_proper_list_len(al_at(sig, 0)), True, None)
    else:
        return xan_list_map((lambda pt: al_bool((not al_truthy(xan_type_has_tparam_p(pt, tps))))), ptys)

# Per-parameter runtime-guard flags of a signature for xan-vc-contract-guard-check: the compiler emits an entry guard for
# every parameter whose declared type has a checked code (xan-field-type-guarded-p mirrors xa-norm-type-in), so a
# polymorphic `(list a)`, `(vec a)`, `(G a)`, `(tuple a i64)`, `(map k v)`, `(pair a b)` or `(fn (a) b)` parameter is
# guarded too; only a bare type parameter, `any`, `bool` and their `(? T)` forms are not.
def xan_sig_param_guarded_p(sig):
    tps = al_at(sig, 8)
    ptys = al_at(sig, 9)
    if (tps is None):
        return xan_repeat_kind(xan_proper_list_len(al_at(sig, 0)), True, None)
    else:
        return xan_list_map((lambda pt: xan_field_type_guarded_p(pt, tps)), ptys)

# Does a signature's return type mention any function type parameter (unguarded polymorphic return, C6)?
def xan_sig_ret_bare_tparam_p(sig):
    return xan_type_has_tparam_p(al_at(sig, 10), al_at(sig, 8))

# Trap-event kind of a runtime return/field guard check: fix61 for i64, else the guarded kind's printed form.
def xan_ev_guard_kind(k):
    if al_eq(k, sym("int")):
        return sym("fix")
    elif al_eq(k, sym("exint")):
        return sym("int")
    else:
        return cons(sym("ret"), format_sexp(k))

# Apply an inlined callee's runtime return guard to its result branches: an unvalidated result of a guarded concrete
# non-values/non-bool/non-opt/non-tuple kind is validated by the return guard (a trap event); unguarded, values, bool,
# (? T) and tuple results, and every result inside a contract (mode 'off, where no guard runs), stay utd.
def xan_vc_guard_ret_brs(brs, ret_k, guarded, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        k = al_at(b, 1)
        eff_ret = xan_unwrap_single_val(ret_k)
        if (al_truthy(guarded) and
            (not al_truthy(xan_values_kind_p(ret_k))) and
            al_truthy(xan_utd_p(k)) and
            (not al_eq(xan_st_mode(al_at(b, 2)), sym("off"))) and
            (not al_truthy(xan_bool_or_opt_bool_p(eff_ret))) and
            (not al_truthy(xan_opt_kind_p(eff_ret))) and
            (not al_truthy(xan_union_kind_p(eff_ret))) and
            (not al_truthy(xan_tuple_kind_p(eff_ret))) and
            al_truthy(xan_kind_compat_p(tail(k), eff_ret))):
            return xan_let_ok(
                (se(xan_st_event(al_at(b, 2), xan_ev_guard_kind(eff_ret), [al_at(b, 0)])))(),
                xan_vc_guard_ret_brs(tail(brs), ret_k, guarded, cons(
                    [
                        al_at(b, 0),
                        eff_ret,
                        (
                            xan_st_assume_range(se, al_at(b, 0), xan_fx_min(), xan_fx_max())
                            if al_eq(eff_ret, sym("int"))
                            else se
                        )
                    ],
                    acc
                ))
            )
        else:
            return xan_vc_guard_ret_brs(tail(brs), ret_k, guarded, cons(b, acc))

# Verify call argument count and kind compatibility against a function or constructor signature; the callee's
# or constructor's runtime guard re-validates an unvalidated (utd) argument's top-level shape.
def xan_vc_check_arg_kinds(aks, pkinds, fn_nm):
    if ((aks is None) and (pkinds is None)):
        return cons(True, None)
    elif ((aks is None) or (pkinds is None)):
        return xan_err_cat("Arity mismatch in call to ", str(fn_nm))
    elif (not al_truthy(xan_kind_guard_compat_p(head(aks), head(pkinds), True))):
        return cons(
            None,
            ("Type mismatch in call to " + str(fn_nm) + ": expected " + str(head(pkinds)) + ", got " + str(head(aks)))
        )
    else:
        return xan_vc_check_arg_kinds(tail(aks), tail(pkinds), fn_nm)

# Constant vector literals #(...) / (__xa_vec_lit ...) have kind 'vec and exact length n.
# Elements can be heterogeneous quoted datums, so do NOT assert element types.
def xan_vc_eval_vec_lit(st, n):
    ar = xan_st_alloc_fresh(st, [sym("var"), "__vec_lit", sym("vec")])
    return cons(True, [[head(ar), sym("vec"), xan_st_assume_vlen(tail(ar), head(ar), n)]])

# Evaluate one quoted datum inside a vector literal against an expected tuple slot kind.
def xan_vc_eval_vec_lit_datum(el, ek, st):
    if numberp(el):
        cr = xan_st_int_const(st, el)
        id = head(cr)
        s1 = tail(cr)
        if (not al_truthy(xan_kind_compat_p(sym("int"), ek))):
            return cons(None, ("Tuple literal element type mismatch: expected " + str(ek) + ", got int"))
        else:
            return xan_let_ok(
                (s2(
                    (
                        xan_vc_prove_range(s1, id, xan_fx_min(), xan_fx_max(), "tuple literal i64 element fix61")
                        if (al_eq(ek, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ek)))
                        else cons(True, s1)
                    )
                ))(),
                cons(True, cons(id, s2))
            )
    elif stringp(el):
        if (not al_truthy(xan_kind_compat_p(sym("str"), ek))):
            return cons(None, ("Tuple literal element type mismatch: expected " + str(ek) + ", got str"))
        else:
            ar = xan_st_lit(st, el, sym("str"))
            lr = xan_st_vlen(tail(ar), head(ar))
            s2 = xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - al_len(el)))))
            return cons(True, cons(head(ar), s2))
    elif al_eq(el, True):
        if (not al_truthy(xan_kind_compat_p(sym("bool"), ek))):
            return cons(None, ("Tuple literal element type mismatch: expected " + str(ek) + ", got bool"))
        else:
            return cons(True, cons(xan_st_true_id(), st))
    elif (el is None):
        if al_truthy(xan_list_kind_p(ek)):
            ar = xan_st_lit(st, None, ek)
            lr = xan_st_vlen(tail(ar), head(ar))
            s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)))
            return cons(True, cons(head(ar), s2))
        elif al_truthy(xan_opt_kind_p(ek)):
            ar = xan_st_lit(st, None, ek)
            return cons(True, cons(head(ar), tail(ar)))
        elif al_eq(ek, sym("bool")):
            return cons(True, cons(xan_st_false_id(), st))
        else:
            return cons(None, ("Tuple literal element type mismatch: expected " + str(ek) + ", got nil"))
    elif symbolp(el):
        if (not al_truthy(xan_kind_compat_p(sym("sym"), ek))):
            return cons(None, ("Tuple literal element type mismatch: expected " + str(ek) + ", got sym"))
        else:
            ar = xan_st_lit(st, el, sym("sym"))
            return cons(True, cons(head(ar), tail(ar)))
    elif vecp(el):
        return xan_let_ok(
            (brs(xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(el), ek)))(),
            (
                lambda b:
                    (
                        cons(
                            None,
                            ("Tuple literal nested vector mismatch: expected " + str(ek) + ", got " + str(al_at(b, 1)))
                        )
                        if (not al_truthy(xan_kind_compat_p(al_at(b, 1), ek)))
                        else cons(True, cons(al_at(b, 0), al_at(b, 2)))
                    )
            )(head(brs))
        )
    else:
        return cons(None, "Unsupported datum in tuple vector literal")

# Check all quoted elements of a vector literal against expected tuple element kinds.
def xan_vc_eval_tuple_lit_elems(els, eks, st, acc):
    if ((els is None) and (eks is None)):
        return cons(True, cons(reverse(acc), st))
    elif ((els is None) or (eks is None)):
        return cons(None, "Tuple literal arity mismatch")
    else:
        return xan_let_ok(
            (r(xan_vc_eval_vec_lit_datum(head(els), head(eks), st)))(),
            xan_vc_eval_tuple_lit_elems(tail(els), tail(eks), tail(r), cons(head(r), acc))
        )

# Evaluate a vector literal against an optional expected tuple kind, verifying arity and per-slot types.
def xan_vc_eval_vec_lit_typed(st, els, exp_k):
    tup_k = (exp_k if al_truthy(xan_tuple_kind_p(exp_k)) else (tail(exp_k) if (al_truthy(xan_opt_kind_p(exp_k)) and al_truthy(xan_tuple_kind_p(tail(exp_k)))) else None))
    if (tup_k is None):
        return xan_vc_eval_vec_lit(st, xan_proper_list_len(els))
    else:
        eks = tail(tup_k)
        m = xan_proper_list_len(eks)
        n = xan_proper_list_len(els)
        if (not al_num_eq(n, m)):
            return cons(None, ("Tuple literal arity mismatch: expected " + str(m) + ", got " + str(n)))
        else:
            return xan_let_ok(
                (er(xan_vc_eval_tuple_lit_elems(els, eks, st, None)))(),
                (
                    lambda ids:
                        (
                            lambda s1:
                                (
                                    lambda ar:
                                        (
                                            lambda tid:
                                                (lambda s2: cons(True, [[tid, tup_k, s2]]))(xan_st_assume_tuple_len(tail(ar), tid, tup_k))
                                        )(head(ar))
                                )(xan_st_app(s1, "tuple", sym("tuple"), ids, tup_k))
                        )(tail(er))
                )(head(er))
            )

# Verify every element kind in a (vec ...) construction fits an expected homogeneous element kind and fix61 bounds.
def xan_vc_check_vec_homog_elems(aids, aks, ek, st):
    if (aids is None):
        return cons(True, st)
    else:
        aid = head(aids)
        ak = head(aks)
        if (not al_truthy(xan_kind_guard_compat_p(ak, ek, True))):
            return cons(None, ("vec element type mismatch: expected " + str(ek) + ", got " + str(ak)))
        else:
            return xan_let_ok(
                (s1(
                    (
                        xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "vec i64 element fix61")
                        if (al_eq(ak, sym("int")) and
                            (al_eq(ek, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ek))))
                        else cons(True, st)
                    )
                ))(),
                xan_vc_check_vec_homog_elems(tail(aids), tail(aks), ek, s1)
            )

# Check whether any kind in a list is unvalidated (utd) or invalid for an inferred tuple slot.
def xan_vc_infer_tuple_kinds(aks, has_utd, acc):
    if (aks is None):
        return cons(True, cons(reverse(acc), has_utd))
    else:
        ak = head(aks)
        if (al_truthy(xan_kind_has_any_p(ak)) or al_truthy(xan_values_kind_p(ak))):
            return cons(None, "vec element has unmodeled/multi-value kind")
        else:
            return xan_vc_infer_tuple_kinds(tail(aks), (has_utd if al_truthy(has_utd) else xan_utd_p(ak)), cons(xan_strip_utd(ak), acc))

# Prove fix61 bounds on every validated int slot of a constructed tuple.
def xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st):
    if (aids is None):
        return cons(True, st)
    else:
        aid = head(aids)
        ak = head(aks)
        ek = head(eks)
        return xan_let_ok(
            (s1(
                (
                    xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), "tuple i64 element fix61")
                    if (al_eq(ak, sym("int")) and
                        (al_eq(ek, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ek))))
                    else cons(True, st)
                )
            ))(),
            xan_vc_prove_tuple_slot_ranges(tail(aids), tail(aks), tail(eks), s1)
        )

# Return true if any semantic kind in a list is unvalidated (utd).
def xan_any_utd_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_utd_p(head(ks))):
        return True
    else:
        return xan_any_utd_p(tail(ks))

# Build symbolic tuple or vector terms across all branches of a (vec e1 ... eN) call.
def xan_vc_eval_vec_ctor_brs(brs, mode, target_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st = al_at(b, 2)
        n = xan_proper_list_len(aids)
        if al_eq(mode, sym("tuple")):
            eks = tail(target_k)
            return xan_let_ok(
                (_tc(xan_vc_check_arg_kinds(aks, eks, sym("tuple"))))(s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st))),
                (
                    lambda ar:
                        (
                            lambda tid:
                                (
                                    lambda s2:
                                        (
                                            lambda rk:
                                                xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons([tid, rk, s2], acc))
                                        )((xan_utd_kind(target_k) if al_truthy(xan_any_utd_p(aks)) else target_k))
                                )(xan_st_assume_tuple_len(tail(ar), tid, target_k))
                        )(head(ar))
                )(xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "tuple", sym("tuple"), aids, target_k))
            )
        elif al_eq(mode, sym("pvec-typed")):
            ek = tail(target_k)
            return xan_let_ok(
                (s1(xan_vc_check_vec_homog_elems(aids, aks, ek, st)))(),
                (
                    lambda ar:
                        xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons([head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
                )(xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "vec", sym("vec"), aids, target_k))
            )
        elif al_eq(mode, sym("raw-vec")):
            ar = xan_st_alloc_fresh(st, [sym("var"), "__vec", sym("vec")])
            return xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons([head(ar), sym("vec"), xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
        else:
            return xan_let_ok(
                (ir(xan_vc_infer_tuple_kinds(aks, None, None)))(),
                (
                    lambda eks:
                        (
                            lambda has_utd:
                                (
                                    lambda tup_k:
                                        xan_let_ok(
                                            (s1(xan_vc_prove_tuple_slot_ranges(aids, aks, eks, st)))(),
                                            (
                                                lambda ar:
                                                    (
                                                        lambda tid:
                                                            (
                                                                lambda s2:
                                                                    (
                                                                        lambda rk:
                                                                            xan_vc_eval_vec_ctor_brs(tail(brs), mode, target_k, cons([tid, rk, s2], acc))
                                                                    )((xan_utd_kind(tup_k) if al_truthy(has_utd) else tup_k))
                                                            )(xan_st_assume_tuple_len(tail(ar), tid, tup_k))
                                                    )(head(ar))
                                            )(xan_st_app(xan_t12_add_utd_facts(s1, aids, aks), "tuple", sym("tuple"), aids, tup_k))
                                        )
                                )(cons(sym("tuple"), eks))
                        )(tail(ir))
                )(head(ir))
            )

# Symbolically evaluate (vec e1 ... eN), validating tuple arity/slots when expected or inferring a tuple/vec kind.
def xan_vc_eval_vec_ctor(args, env, st, genv, exp_k):
    alen = xan_proper_list_len(args)
    inner_ek = (tail(exp_k) if al_truthy(xan_opt_kind_p(exp_k)) else exp_k)
    if al_truthy(xan_tuple_kind_p(inner_ek)):
        m = xan_proper_list_len(tail(inner_ek))
        if (not al_num_eq(alen, m)):
            return cons(None, ("Tuple arity mismatch: expected " + str(m) + " elements, got " + str(alen)))
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, tail(inner_ek), env, st, genv)))(),
                xan_vc_eval_vec_ctor_brs(ar, sym("tuple"), inner_ek, None)
            )
    elif (pairp(inner_ek) and al_eq(head(inner_ek), sym("vec"))):
        if al_truthy(xan_t18_ref_container_kind_p(inner_ek)):
            return xan_t18_eval_vec_ctor_ref(args, env, st, genv, inner_ek)
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, xan_repeat_kind(alen, tail(inner_ek), None), env, st, genv)))(),
                xan_vc_eval_vec_ctor_brs(ar, sym("pvec-typed"), inner_ek, None)
            )
    elif (al_eq(inner_ek, sym("vec")) or al_num_eq(alen, 0)):
        return xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_vc_eval_vec_ctor_brs(ar, sym("raw-vec"), sym("vec"), None)
        )
    else:
        return xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_vc_eval_vec_ctor_brs(ar, sym("infer"), None, None)
        )

# Peel any synthetic narrowing wrapper (opt-unwrap / union-narrow) to obtain the underlying symbolic root term ID.
def xan_vc_narrow_root_vid(vid, terms):
    if (not (vid in terms)):
        return vid
    else:
        d = terms.get(vid)
        if (al_eq(al_at(d, 0), sym("app")) and
            (al_eq(al_at(d, 1), sym("opt-unwrap")) or
                (pairp(al_at(d, 1)) and al_eq(head(al_at(d, 1)), sym("union-narrow")))) and
            pairp(al_at(d, 2))):
            return head(al_at(d, 2))
        else:
            return vid

# Narrow a union or nullable (? T) variable binding under predicate op with branch polarity across (env . state) pairs.
def xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        if (not (sym_2 in env1)):
            return xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
        else:
            bk = env1.get(sym_2)
            vid = head(bk)
            k = tail(bk)
            was_utd = xan_utd_p(k)
            base_k = xan_strip_utd(k)
            if (not (al_truthy(xan_opt_kind_p(base_k)) or al_truthy(xan_union_kind_p(base_k)))):
                return xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
            else:
                new_k = xan_narrow_kind_by_pred(op, polarity, base_k)
                if ((new_k is None) or al_equal(new_k, base_k)):
                    return xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(es, acc))
                else:
                    eff_utd = (was_utd if al_truthy(was_utd) else xan_bool_or_opt_bool_p(new_k))
                    nk = (xan_utd_kind(new_k) if al_truthy(eff_utd) else new_k)
                    root_vid = xan_vc_narrow_root_vid(vid, al_at(st1, 1))
                    uid_pair = (
                        cons(vid, st1)
                        if al_eq(new_k, sym("null"))
                        else xan_st_app(st1, ("union-narrow:" + str(new_k)), cons(sym("union-narrow"), new_k), [root_vid], new_k)
                    )
                    uid = head(uid_pair)
                    s2 = tail(uid_pair)
                    s3 = (xan_st_assume_range(s2, uid, xan_fx_min(), xan_fx_max()) if ((not al_truthy(eff_utd)) and al_eq(new_k, sym("int"))) else (xan_st_assume_tuple_len(s2, uid, new_k) if ((not al_truthy(eff_utd)) and al_truthy(xan_tuple_kind_p(new_k))) else ((
                        lambda lr:
                            xan_st_add_le(tail(lr), xan_lin_add(xan_lin_var_c(head(lr), -1), xan_lin_const(1)))
                    )(xan_st_vlen(s2, uid)) if ((not al_truthy(eff_utd)) and
                        al_truthy(xan_list_kind_p(new_k)) and
                        ((al_eq(op, sym("pairp")) and al_truthy(polarity)) or
                            (al_eq(op, sym("null")) and (not al_truthy(polarity))))) else ((lambda lr: xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr))))(xan_st_vlen(s2, uid)) if ((not al_truthy(eff_utd)) and
                        al_truthy(xan_list_kind_p(new_k)) and
                        al_eq(op, sym("null")) and
                        al_truthy(polarity)) else s2))))
                    return xan_vc_narrow_var_pred_in_ests(sym_2, op, polarity, tail(ests), cons(cons(map_put(env1, sym_2, cons(uid, nk)), s3), acc))

# Narrow one `(env . state)` pair under `(fixnump x)`. In the TRUE branch an `int`, `num` or
# untyped receiver becomes the bounded `i64` kind, carrying the tagged-fixnum range and (when the
# receiver was already an exact integer) an equality with the value it narrows. The FALSE branch is
# returned untouched: `(not (fixnump x))` proves nothing about a value that need not be an integer.
def xan_vc_narrow_fixnum_in_ests(sym_2, polarity, ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        if ((not al_truthy(polarity)) or (not (sym_2 in env1))):
            return xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(es, acc))
        else:
            bk = env1.get(sym_2)
            vid = head(bk)
            k = tail(bk)
            new_k = xan_fixnump_true_kind(k)
            if (new_k is None):
                return xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(es, acc))
            else:
                root_vid = xan_vc_narrow_root_vid(vid, al_at(st1, 1))
                ur = xan_st_app(st1, "fixnum-narrow", cons(sym("fixnum-narrow"), new_k), [root_vid], new_k)
                uid = head(ur)
                s2 = xan_st_assume_range(tail(ur), uid, xan_fx_min(), xan_fx_max())
                s3 = (
                    xan_st_add_eq_int(s2, xan_lin_add(xan_lin_var(uid), xan_lin_var_c(vid, -1)))
                    if al_truthy(xan_fixnump_int_src_p(k))
                    else s2
                )
                return xan_vc_narrow_fixnum_in_ests(sym_2, polarity, tail(ests), cons(cons(map_put(env1, sym_2, cons(uid, new_k)), s3), acc))

# Fold flow-sensitive narrowing over conjuncts of (and c1 c2 ...).
def xan_vc_narrow_nonnull_and(cs, ests):
    if (cs is None):
        return ests
    else:
        return xan_vc_narrow_nonnull_and(tail(cs), xan_vc_narrow_nonnull_ests(head(cs), True, ests))

# Fold flow-sensitive narrowing over falsy disjuncts of (or c1 c2 ...).
def xan_vc_narrow_nonnull_or_false(cs, ests):
    if (cs is None):
        return ests
    else:
        return xan_vc_narrow_nonnull_or_false(tail(cs), xan_vc_narrow_nonnull_ests(head(cs), None, ests))

# Narrow union (or ...) and nullable (? T) variables in (env . state) pairs under discriminating predicates and boolean connectives.
def xan_vc_narrow_nonnull_ests(cond_e, polarity, ests):
    if ((ests is None) or
        (not pairp(cond_e)) or
        (not al_truthy(xan_proper_list_p(cond_e))) or
        (not symbolp(head(cond_e)))):
        return ests
    else:
        hd = head(cond_e)
        args = tail(cond_e)
        n = xan_proper_list_len(args)
        env0 = head(head(ests))
        if (al_eq(hd, sym("not")) and al_num_eq(n, 1) and (not (sym("not") in env0))):
            return xan_vc_narrow_nonnull_ests(head(args), al_bool((not al_truthy(polarity))), ests)
        elif (al_eq(hd, sym("and")) and al_truthy(polarity) and (not (sym("and") in env0))):
            return xan_vc_narrow_nonnull_and(args, ests)
        elif (al_eq(hd, sym("or")) and (not al_truthy(polarity)) and (not (sym("or") in env0))):
            return xan_vc_narrow_nonnull_or_false(args, ests)
        elif (al_truthy(xan_narrow_pred_op_p(hd)) and
            al_num_eq(n, 1) and
            symbolp(head(args)) and
            (not (hd in env0))):
            if al_eq(hd, sym("fixnump")):
                return xan_vc_narrow_fixnum_in_ests(head(args), polarity, ests, None)
            else:
                return xan_vc_narrow_var_pred_in_ests(head(args), hd, polarity, ests, None)
        elif ((al_eq(hd, sym("eq")) or al_eq(hd, sym("equal"))) and al_num_eq(n, 2) and (not (hd in env0))):
            return xan_t12_narrow_sym_eq_ests(head(args), head(tail(args)), polarity, ests, None)
        else:
            return ests

# Return true if any kind in a list is a multi-value (values ...) kind (nested values are forbidden).
def xan_vc_has_values_kind_p(ks):
    if (ks is None):
        return None
    elif al_truthy(xan_values_kind_p(head(ks))):
        return True
    else:
        return xan_vc_has_values_kind_p(tail(ks))

# Ensure every branch produced by a 1-arg (values e) wrapper is a single value (never forwarding multi-value (values ...)).
def xan_vc_check_single_value_brs(brs):
    if (brs is None):
        return cons(True, None)
    elif al_truthy(xan_values_kind_p(al_at(head(brs), 1))):
        return cons(None, "Nested multi-value (values ...) cannot be wrapped inside 1-arg (values ...)")
    else:
        return xan_vc_check_single_value_brs(tail(brs))

# Pack evaluated multi-arg (values e1 ... eN) branches into symbolic (app 'values aids (values k1 ... kN)) terms.
def xan_vc_eval_values_brs(brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st = al_at(b, 2)
        if al_truthy(xan_vc_has_values_kind_p(aks)):
            return cons(None, "Nested (values ...) is not allowed inside (values ...)")
        else:
            vk = cons(sym("values"), aks)
            ar = xan_st_app(st, "values", sym("values"), aids, vk)
            return xan_vc_eval_values_brs(tail(brs), cons([head(ar), vk, tail(ar)], acc))

# Resolve typed bind/mv-let binder specs into expected kinds (nil for bare binders), rejecting unique '!' and future.
def xan_vc_resolve_bind_specs(pspecs, genv, ctx, acc):
    if (pspecs is None):
        return cons(True, reverse(acc))
    else:
        sp = head(pspecs)
        if (not al_truthy(al_at(sp, 1))):
            return xan_vc_resolve_bind_specs(tail(pspecs), genv, ctx, cons(None, acc))
        else:
            return xan_let_ok(
                (rk(xan_vc_resolve_local_kind(al_at(sp, 2), genv, None, (ctx + " binder '" + str(al_at(sp, 0)) + "'"))))(),
                (
                    cons(None, ("Unique '!' type is forbidden in " + ctx + " binder '" + str(al_at(sp, 0)) + "'"))
                    if al_truthy(xan_type_is_unique_p(head(rk)))
                    else xan_vc_resolve_bind_specs(tail(pspecs), genv, ctx, cons(tail(rk), acc))
                )
            )

# Return true if every entry in a binder-kind list carries an explicit resolved kind.
def xan_vc_all_nonnull_p(xs):
    if (xs is None):
        return True
    elif (head(xs) is None):
        return None
    else:
        return xan_vc_all_nonnull_p(tail(xs))

# Project opaque multi-value return slots into deterministic (val-slot i) symbolic terms, preserving utd/bool/opt-bool.
# Inside a contract (mode 'off) the producing call never runs, so no slot inherits the callee's verified fix61/tuple
# facts: each slot is an unvalidated term (an actual bind of the same call in a body hash-conses to that term and adds
# its facts there).
def xan_vc_project_val_slots(vid, slot_ks, idx, st, ids_acc, ks_acc):
    if (slot_ks is None):
        return [reverse(ids_acc), reverse(ks_acc), st]
    else:
        sk = head(slot_ks)
        base_sk = xan_strip_utd(sk)
        in_contract = al_eq(xan_st_mode(st), sym("off"))
        bk = (sk if al_truthy(xan_utd_p(sk)) else (xan_utd_kind(base_sk) if al_truthy(in_contract) else (xan_utd_kind(sk) if al_truthy(xan_bool_or_opt_bool_p(sk)) else sk)))
        ar = xan_st_app(st, ("val-slot:" + str(idx)), cons(sym("val-slot"), idx), [vid], base_sk)
        sid = head(ar)
        s1 = tail(ar)
        s2 = (s1 if al_truthy(in_contract) else (xan_st_assume_range(s1, sid, xan_fx_min(), xan_fx_max()) if al_eq(bk, sym("int")) else (xan_st_assume_tuple_len(s1, sid, bk) if al_truthy(xan_tuple_kind_p(bk)) else s1)))
        return xan_vc_project_val_slots(vid, tail(slot_ks), al_wrap((idx + 1)), s2, cons(sid, ids_acc), cons(bk, ks_acc))

# Bind extracted multi-value slot terms into env while checking explicit binder type annotations and fix61 bounds.
def xan_vc_bind_one_slot_list(names, bks, slot_ids, slot_ks, env, st, ctx):
    if ((names is None) and (slot_ids is None)):
        return cons(True, cons(env, st))
    elif ((names is None) or (slot_ids is None)):
        return cons(None, ("Arity mismatch in " + ctx))
    else:
        nm = head(names)
        bk = head(bks)
        sid = head(slot_ids)
        sk = head(slot_ks)
        if (bk is None):
            return xan_vc_bind_one_slot_list(tail(names), tail(bks), tail(slot_ids), tail(slot_ks), map_put(env, nm, cons(sid, sk)), st, ctx)
        elif (not al_truthy(xan_kind_guard_compat_p(sk, bk, True))):
            return cons(
                None,
                ("Type mismatch in " + ctx + " for binder '" + str(nm) + "': expected " + str(bk) + ", got " + str(sk))
            )
        else:
            return xan_let_ok(
                (s1(
                    (
                        xan_vc_prove_range(st, sid, xan_fx_min(), xan_fx_max(), (ctx + " i64 binder fix61"))
                        if (al_eq(sk, sym("int")) and
                            (al_eq(bk, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(bk))))
                        else cons(True, st)
                    )
                ))(),
                (
                    lambda bound_k:
                        xan_vc_bind_one_slot_list(tail(names), tail(bks), tail(slot_ids), tail(slot_ks), map_put(env, nm, cons(sid, bound_k)), s1, ctx)
                )(((cons(sym("utd"), bk) if al_truthy(xan_utd_p(sk)) else bk) if (al_eq(bk, sym("exint")) or al_eq(bk, sym("num"))) else (sk if al_truthy(xan_utd_p(sk)) else (bk if (al_truthy(xan_opt_kind_p(bk)) or al_truthy(xan_union_kind_p(bk))) else ((sym("bool") if al_eq(sk, sym("null")) else sk) if al_eq(bk, sym("bool")) else sk)))))
            )

# Convert direct (values ...) producer arg branches into bound (env . state) pairs for bind/mv-let.
def xan_vc_bind_from_arg_brs(names, bks, abrs, env, ctx, acc):
    if (abrs is None):
        return cons(True, reverse(acc))
    else:
        b = head(abrs)
        return xan_let_ok(
            (es(xan_vc_bind_one_slot_list(names, bks, al_at(b, 0), al_at(b, 1), env, al_at(b, 2), ctx)))(),
            xan_vc_bind_from_arg_brs(names, bks, tail(abrs), env, ctx, cons(es, acc))
        )

# Convert general producer evaluation branches into bound (env . state) pairs for bind/mv-let.
def xan_vc_bind_from_prod_brs(names, bks, pbrs, env, ctx, acc):
    if (pbrs is None):
        return cons(True, reverse(acc))
    else:
        b = head(pbrs)
        pid = al_at(b, 0)
        pk = al_at(b, 1)
        st = al_at(b, 2)
        pd = (al_at(st, 1)).get(pid)
        pv = ([al_at(pd, 2), tail(pk), st] if (al_eq(al_at(pd, 0), sym("app")) and
            al_eq(al_at(pd, 1), sym("values")) and
            al_truthy(xan_values_kind_p(pk))) else (xan_vc_project_val_slots(pid, tail(pk), 0, st, None, None) if al_truthy(xan_values_kind_p(pk)) else [[pid], [pk], st]))
        return xan_let_ok(
            (es(xan_vc_bind_one_slot_list(names, bks, al_at(pv, 0), al_at(pv, 1), env, al_at(pv, 2), ctx)))(),
            xan_vc_bind_from_prod_brs(names, bks, tail(pbrs), env, ctx, cons(es, acc))
        )

# Symbolically evaluate (bind specs prod body...) and (mv-let specs prod body...) with full (values ...) propagation.
def xan_vc_eval_bind(hd, args, env, st, genv, exp_k):
    if (xan_proper_list_len(args) < 3):
        return xan_err_cat("Malformed ", str(hd))
    else:
        ctx = str(hd)
        raw_specs = nth(0, args)
        prod = nth(1, args)
        body = tail(tail(args))
        return xan_let_ok(
            (bv(xan_parse_bind_specs(raw_specs, ctx)))(bks(xan_vc_resolve_bind_specs(al_at(bv, 1), genv, ctx, None))),
            (
                lambda names:
                    (
                        lambda nb:
                            (
                                (
                                    cons(
                                        None,
                                        ("Arity mismatch in " + ctx + ": expected " + str(nb) + " value(s), got " + str(xan_proper_list_len(tail(prod))))
                                    )
                                    if (not al_num_eq(xan_proper_list_len(tail(prod)), nb))
                                    else xan_let_ok(
                                        (abrs(xan_vc_eval_args_typed(tail(prod), bks, env, st, genv)))(ests(xan_vc_bind_from_arg_brs(names, bks, abrs, env, ctx, None))),
                                        xan_vc_eval_over_ests(body, ests, genv, exp_k, None)
                                    )
                                )
                                if (pairp(prod) and al_truthy(xan_proper_list_p(prod)) and al_eq(head(prod), sym("values")))
                                else (
                                    lambda prod_ek:
                                        xan_let_ok(
                                            (pbrs(xan_vc_eval(prod, env, st, genv, prod_ek)))(ests(xan_vc_bind_from_prod_brs(names, bks, pbrs, env, ctx, None))),
                                            xan_vc_eval_over_ests(body, ests, genv, exp_k, None)
                                        )
                                )((
                                        (head(bks) if al_num_eq(nb, 1) else cons(sym("values"), bks))
                                        if al_truthy(xan_vc_all_nonnull_p(bks))
                                        else None
                                    ))
                            )
                    )(xan_proper_list_len(names))
            )(al_at(bv, 0))
        )

# Resolve mixed bare/typed lambda parameter specs against optional expected fn parameter kinds, rejecting unique '!'.
# Returns `(cons t (cons fn-pkinds env-pkinds))`: unannotated params emit zero AOT entry guard, so `env-pkinds` binds them as unvalidated (`utd`).
def xan_vc_resolve_lambda_params(pspecs, exp_pks, genv, fn_acc, env_acc):
    if (pspecs is None):
        return cons(True, cons(reverse(fn_acc), reverse(env_acc)))
    else:
        sp = head(pspecs)
        epk = (head(exp_pks) if pairp(exp_pks) else None)
        next_epks = (tail(exp_pks) if pairp(exp_pks) else None)
        if al_truthy(al_at(sp, 1)):
            return xan_let_ok(
                (rk(
                    xan_vc_resolve_local_kind(
                        al_at(sp, 2),
                        genv,
                        None,
                        ("lambda parameter '" + str(al_at(sp, 0)) + "'")
                    )
                ))(),
                (
                    cons(None, ("Unique '!' type is forbidden in lambda parameter '" + str(al_at(sp, 0)) + "'"))
                    if al_truthy(xan_type_is_unique_p(head(rk)))
                    else xan_vc_resolve_lambda_params(tail(pspecs), next_epks, genv, cons(tail(rk), fn_acc), cons(tail(rk), env_acc))
                )
            )
        else:
            fk = (sym("any") if (epk is None) else epk)
            ek = (sym("any") if (epk is None) else xan_utd_kind(epk))
            return xan_vc_resolve_lambda_params(tail(pspecs), next_epks, genv, cons(fk, fn_acc), cons(ek, env_acc))

# Return per-parameter runtime-guard booleans for lambda specs (t only for explicitly annotated ((x T)) params).
def xan_vc_lambda_param_guards(pspecs, acc):
    if (pspecs is None):
        return reverse(acc)
    else:
        return xan_vc_lambda_param_guards(tail(pspecs), cons(al_bool((not (al_at(head(pspecs), 1) is None))), acc))

# Validate one exit branch against an expected return kind (handling 1-arg/multi-arg values, (? i64), utd, and fix61).
# `guarded-ret-p` is true only when AOT emits a runtime return guard (`def` non-`values` return or `lambda` with explicit
# `-> RetType`); without it an unvalidated (utd) result is rejected instead of being promoted.
# True when `body` is a synthesized erased bool-newtype identity helper `((__xan_nt_bool_id x))`.
# local
def xan_vc_bool_nt_id_body_p(body) -> bool:
    return (
        pairp(body) and
        (
            al_bool((tail(body) is None)) and
            (pairp(head(body)) and al_eq(head(head(body)), sym("__xan_nt_bool_id")))
        )
    )

# Check return-value compatibility, runtime return-guard trap events, and fix61 bounds against `ret-k`.
def xan_vc_check_ret_value_ex(rid, rk, ret_k, guarded_ret_p, allow_bool_id, st, nm):
    eff_ret = xan_unwrap_single_val(ret_k)
    eff_rk = xan_unwrap_single_val(rk)
    if ((guarded_ret_p is None) and
        (al_truthy(xan_utd_p(eff_rk)) or
            (al_truthy(xan_values_kind_p(eff_rk)) and al_truthy(xan_any_utd_p(tail(eff_rk)))))):
        return cons(
            None,
            ("Unvalidated value cannot be returned across unguarded return in " + nm + ": " + str(rk))
        )
    elif (not al_truthy(xan_kind_guard_compat_p(
        eff_rk,
        eff_ret,
        (xan_bool_or_opt_bool_p(eff_ret) if al_truthy(allow_bool_id) else None)
    ))):
        return cons(None, ("Return type mismatch in " + nm + ": expected " + str(ret_k) + ", got " + str(rk)))
    elif (al_truthy(xan_values_kind_p(eff_ret)) and al_truthy(xan_values_kind_p(eff_rk))):
        rd = (al_at(st, 1)).get(rid)
        if (al_eq(al_at(rd, 0), sym("app")) and al_eq(al_at(rd, 1), sym("values"))):
            return xan_vc_check_values_ret_ranges(al_at(rd, 2), tail(eff_rk), tail(eff_ret), guarded_ret_p, st, nm)
        elif ((guarded_ret_p is None) and al_truthy(xan_any_utd_p(tail(eff_rk)))):
            return cons(None, ("Unvalidated value cannot be returned in unguarded (values ...) in " + nm))
        elif al_truthy(guarded_ret_p):
            pv = xan_vc_project_val_slots(rid, tail(eff_rk), 0, st, None, None)
            return xan_vc_check_values_ret_ranges(al_at(pv, 0), al_at(pv, 1), tail(eff_ret), guarded_ret_p, al_at(pv, 2), nm)
        else:
            return cons(True, st)
    elif al_truthy(xan_kind_opt_or_union_has_int_p(eff_ret)):
        if al_eq(eff_rk, sym("int")):
            return xan_vc_prove_range(
                st,
                rid,
                xan_fx_min(),
                xan_fx_max(),
                ("return " + str(eff_ret) + " fix61 in " + nm)
            )
        elif al_truthy(xan_utd_p(eff_rk)):
            return cons(None, ("Unvalidated value cannot be returned as " + str(eff_ret) + " in " + nm))
        else:
            return cons(True, st)
    elif ((guarded_ret_p is None) and
        al_truthy(xan_utd_p(eff_rk)) and
        (not al_truthy(xan_bool_or_opt_bool_p(eff_ret)))):
        return cons(None, ("Unvalidated value cannot be returned without runtime return guard in " + nm))
    elif (not al_eq(eff_ret, sym("int"))):
        if (al_truthy(guarded_ret_p) and
            al_truthy(xan_utd_p(eff_rk)) and
            (not al_truthy(xan_bool_or_opt_bool_p(eff_ret)))):
            return xan_st_event(st, xan_ev_guard_kind(eff_ret), [rid])
        else:
            return cons(True, st)
    elif al_truthy(xan_utd_p(eff_rk)):
        if al_truthy(guarded_ret_p):
            return xan_let_ok(
                (se(xan_st_event(st, sym("fix"), [rid])))(),
                cons(True, xan_st_assume_range(se, rid, xan_fx_min(), xan_fx_max()))
            )
        else:
            return cons(None, ("Unvalidated value cannot be returned across unguarded i64 return in " + nm))
    else:
        return xan_vc_prove_range(st, rid, xan_fx_min(), xan_fx_max(), ("return i64 fix61 in " + nm))

# Wrapper preserving the 6-argument `xan-vc-check-ret-value` signature with `allow-bool-id = nil`.
def xan_vc_check_ret_value(rid, rk, ret_k, guarded_ret_p, st, nm):
    return xan_vc_check_ret_value_ex(rid, rk, ret_k, guarded_ret_p, None, st, nm)

# Verify all exit branches of a lambda body against an explicit or inferred return kind, utd soundness, and fix61 bounds.
def xan_vc_check_lambda_brs(brs, ret_k, has_ret, inf_k, vc_acc, cert_acc):
    if (brs is None):
        if (inf_k is None):
            return cons(None, "Lambda body produced no reachable branches")
        else:
            return cons(True, [inf_k, vc_acc, cert_acc])
    else:
        b = head(brs)
        rid = al_at(b, 0)
        rk = al_at(b, 1)
        st = al_at(b, 2)
        if (not (ret_k is None)):
            return xan_let_ok(
                (st_r(xan_vc_check_ret_value(rid, rk, ret_k, has_ret, st, "lambda")))(),
                xan_vc_check_lambda_brs(tail(brs), ret_k, has_ret, ret_k, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7))))
            )
        else:
            eff_rk = xan_unwrap_single_val(rk)
            if (al_truthy(xan_utd_p(eff_rk)) or
                (al_truthy(xan_values_kind_p(eff_rk)) and al_truthy(xan_any_utd_p(tail(eff_rk))))):
                return cons(None, ("Unvalidated value cannot be returned from unannotated lambda: " + str(rk)))
            else:
                next_k = (eff_rk if (inf_k is None) else (inf_k if al_truthy(xan_kind_compat_p(eff_rk, inf_k)) else (eff_rk if al_truthy(xan_kind_compat_p(inf_k, eff_rk)) else None)))
                if ((next_k is None) or al_truthy(xan_kind_has_any_p(next_k))):
                    return cons(
                        None,
                        ("Lambda branches have incompatible or unmodeled return types: " + str(inf_k) + " vs " + str(rk))
                    )
                else:
                    return xan_let_ok(
                        (st_r(xan_vc_check_ret_value(rid, eff_rk, next_k, None, st, "lambda")))(),
                        xan_vc_check_lambda_brs(tail(brs), None, None, next_k, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7))))
                    )

# Symbolically verify (lambda params [-> RetType] body...) and return a pure fn-typed term without leaking inner hyps.
def xan_vc_eval_lambda(expr, env, st, genv, exp_k):
    return xan_let_ok(
        (lv(xan_split_lambda(expr, "verified function")))(),
        (
            cons(
                None,
                "Verification error: variadic &rest lambda is not modeled in verified pure code (fails closed)"
            )
            if al_truthy(al_at(lv, 6))
            else (
                lambda pnames:
                    (
                        lambda pspecs:
                            (
                                lambda has_ret:
                                    (
                                        lambda raw_ret:
                                            (
                                                lambda body:
                                                    (
                                                        lambda np:
                                                            (
                                                                lambda pguards:
                                                                    (
                                                                        lambda inner_ek:
                                                                            (
                                                                                lambda ek_body:
                                                                                    (
                                                                                        lambda exp_pks:
                                                                                            (
                                                                                                lambda exp_rk:
                                                                                                    xan_let_ok(
                                                                                                        (pk_pair(xan_vc_resolve_lambda_params(pspecs, exp_pks, genv, None, None)))(
                                                                                                            ret_k(
                                                                                                                (
                                                                                                                    xan_let_ok(
                                                                                                                        (rk(xan_vc_resolve_local_kind(raw_ret, genv, True, "lambda return type")))(),
                                                                                                                        (
                                                                                                                            cons(None, ("Unique '!' type is forbidden in lambda return type: " + str(head(rk))))
                                                                                                                            if al_truthy(xan_type_is_unique_p(head(rk)))
                                                                                                                            else cons(True, tail(rk))
                                                                                                                        )
                                                                                                                    )
                                                                                                                    if al_truthy(has_ret)
                                                                                                                    else cons(True, exp_rk)
                                                                                                                )
                                                                                                            )
                                                                                                        ),
                                                                                                        (
                                                                                                            lambda pkinds:
                                                                                                                (
                                                                                                                    lambda env_pkinds:
                                                                                                                        (
                                                                                                                            lambda base_vc:
                                                                                                                                (
                                                                                                                                    lambda base_cert:
                                                                                                                                        (
                                                                                                                                            lambda st_in:
                                                                                                                                                (
                                                                                                                                                    lambda pv:
                                                                                                                                                        (
                                                                                                                                                            lambda st1:
                                                                                                                                                                (
                                                                                                                                                                    lambda lam_env:
                                                                                                                                                                        (
                                                                                                                                                                            lambda g_lam:
                                                                                                                                                                                xan_let_ok(
                                                                                                                                                                                    (brs(xan_vc_eval_progn(body, lam_env, st1, g_lam, ret_k)))(chk(xan_vc_check_lambda_brs(brs, ret_k, has_ret, None, 0, 0))),
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda final_rk:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda fn_k:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda st_cnt:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda lam_desc:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda ar:
                                                                                                                                                                                                                            cons(True, [[head(ar), fn_k, tail(ar)]])
                                                                                                                                                                                                                    )(xan_st_alloc_fresh(st_cnt, [sym("var"), "__lambda", xan_t12_term_kind_view(fn_k), lam_desc]))
                                                                                                                                                                                                            )([pnames, pkinds, pguards, has_ret, final_rk, body, env])
                                                                                                                                                                                                    )(xan_st_with_counts(st, al_wrap((base_vc + al_at(chk, 1))), al_wrap((base_cert + al_at(chk, 2)))))
                                                                                                                                                                                            )(cons(sym("fn"), cons(pkinds, final_rk)))
                                                                                                                                                                                    )(al_at(chk, 0))
                                                                                                                                                                                )
                                                                                                                                                                        )(xan_ge_for_lambda(genv))
                                                                                                                                                                )(al_at(pv, 1))
                                                                                                                                                        )(al_at(pv, 0))
                                                                                                                                                )(xan_vc_alloc_params_g(pnames, env_pkinds, pguards, 0, st_in, env, None, None, True))
                                                                                                                                        )(xan_st_with_evs(xan_st_with_counts(st, 0, 0), None, None))
                                                                                                                                )(al_at(st, 7))
                                                                                                                        )(al_at(st, 6))
                                                                                                                )(tail(pk_pair))
                                                                                                        )(head(pk_pair))
                                                                                                    )
                                                                                            )((tail(ek_body) if pairp(ek_body) else None))
                                                                                    )((
                                                                                            head(ek_body)
                                                                                            if (pairp(ek_body) and al_num_eq(xan_proper_list_len(head(ek_body)), np))
                                                                                            else None
                                                                                        ))
                                                                            )((tail(inner_ek) if (pairp(inner_ek) and al_eq(head(inner_ek), sym("fn"))) else (tail(tail(inner_ek)) if (pairp(inner_ek) and al_eq(head(inner_ek), sym("fn-eff"))) else None)))
                                                                    )((tail(exp_k) if al_truthy(xan_opt_kind_p(exp_k)) else exp_k))
                                                            )(xan_vc_lambda_param_guards(pspecs, None))
                                                    )(xan_proper_list_len(pnames))
                                            )(al_at(lv, 5))
                                    )(al_at(lv, 4))
                            )(al_at(lv, 3))
                    )(al_at(lv, 1))
            )(al_at(lv, 0))
        )
    )

# Partition symbolic `or` operand branches into truthy short-circuit results and falsy continuation states.
def xan_vc_eval_or_split_brs(brs, tbr_acc, fst_acc):
    if (brs is None):
        return cons(True, cons(reverse(tbr_acc), reverse(fst_acc)))
    else:
        b = head(brs)
        vid = al_at(b, 0)
        k = al_at(b, 1)
        s1 = al_at(b, 2)
        if (not al_truthy(xan_boolish_kind_p(k))):
            return xan_err_cat("Expected bool operand in value-position 'or', got ", str(k))
        else:
            return xan_let_ok(
                (t_pr(xan_vc_prune_states([xan_st_add_tne(s1, vid, xan_st_false_id())], None)))(f_pr(xan_vc_prune_states([xan_st_add_teq(s1, vid, xan_st_false_id())], None))),
                (
                    lambda tbrs:
                        xan_vc_eval_or_split_brs(tail(brs), xan_rev_append(tbrs, tbr_acc), xan_rev_append(f_pr, fst_acc))
                )(xan_vc_sts_to_brs(t_pr, vid, k, None))
            )

# Evaluate remaining value-position `or` operands across every narrowed falsy (env . state) pair.
def xan_vc_eval_or_on_ests(args, ests, genv, exp_k, acc):
    if (ests is None):
        return cons(True, reverse(acc))
    else:
        es = head(ests)
        return xan_let_ok(
            (r(xan_vc_eval_or(args, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_or_on_ests(args, tail(ests), genv, exp_k, xan_rev_append(r, acc))
        )

# Symbolically evaluate short-circuiting value-position `(or ...)` without duplicating operand effects or capturing temps.
def xan_vc_eval_or(args, env, st, genv, exp_k):
    if (args is None):
        return cons(True, [[xan_st_false_id(), sym("bool"), st]])
    elif (tail(args) is None):
        return xan_vc_eval(head(args), env, st, genv, exp_k)
    else:
        return xan_let_ok(
            (er(xan_vc_eval(head(args), env, st, genv, None)))(
                sp(xan_vc_eval_or_split_brs(er, None, None)),
                fbrs(xan_vc_eval_or_on_ests(tail(args), xan_vc_narrow_nonnull_ests(head(args), None, xan_vc_tag_env(env, tail(sp), None)), genv, exp_k, None))
            ),
            cons(True, xan_append_fast(head(sp), fbrs))
        )

# Evaluate remaining value-position `and` operands across every narrowed truthy (env . state) pair.
def xan_vc_eval_and_on_ests(args, ests, genv, exp_k, acc):
    if (ests is None):
        return cons(True, reverse(acc))
    else:
        es = head(ests)
        return xan_let_ok(
            (r(xan_vc_eval_and(args, head(es), tail(es), genv, exp_k)))(),
            xan_vc_eval_and_on_ests(args, tail(ests), genv, exp_k, xan_rev_append(r, acc))
        )

# Symbolically evaluate short-circuiting value-position `(and ...)` returning the final operand or false on short-circuit.
def xan_vc_eval_and(args, env, st, genv, exp_k):
    if (args is None):
        return cons(True, [[xan_st_true_id(), sym("bool"), st]])
    elif (tail(args) is None):
        return xan_vc_eval(head(args), env, st, genv, exp_k)
    else:
        return xan_let_ok(
            (cr(xan_vc_eval_cond(head(args), env, st, genv)))(
                tbrs(xan_vc_eval_and_on_ests(tail(args), xan_vc_narrow_nonnull_ests(head(args), True, xan_vc_tag_env(env, head(cr), None)), genv, exp_k, None)),
                fbrs(xan_vc_eval_on_sts(None, env, tail(cr), genv, exp_k, None))
            ),
            cons(True, xan_append_fast(tbrs, fbrs))
        )

# Main Symbolic Expression Evaluator -> (cons t (list (vec val-id kind st))) | (cons nil err)
def xan_vc_eval(expr, env, st, genv, exp_k):
    if numberp(expr):
        cr = xan_st_int_const(st, expr)
        return cons(True, [[head(cr), sym("int"), tail(cr)]])
    elif al_eq(expr, True):
        return cons(True, [[xan_st_true_id(), sym("bool"), st]])
    elif (expr is None):
        if ((not (exp_k is None)) and al_truthy(xan_list_kind_p(exp_k))):
            ar = xan_st_lit(st, None, exp_k)
            lr = xan_st_vlen(tail(ar), head(ar))
            s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)))
            return cons(True, [[head(ar), exp_k, s2]])
        elif ((not (exp_k is None)) and al_truthy(xan_opt_kind_p(exp_k))):
            ar = xan_st_lit(st, None, exp_k)
            return cons(True, [[head(ar), exp_k, tail(ar)]])
        elif al_eq(exp_k, sym("bool")):
            return cons(True, [[xan_st_false_id(), sym("bool"), st]])
        else:
            return cons(True, [[xan_st_false_id(), sym("null"), st]])
    elif stringp(expr):
        ar = xan_st_lit(st, expr, sym("str"))
        lr = xan_st_vlen(tail(ar), head(ar))
        s2 = xan_st_add_eq_int(tail(lr), xan_lin_add(xan_lin_var(head(lr)), xan_lin_const((0 - al_len(expr)))))
        return cons(True, [[head(ar), sym("str"), s2]])
    elif vecp(expr):
        if (pairp(exp_k) and
            al_eq(head(exp_k), sym("vec")) and
            al_truthy(xan_t18_ref_container_kind_p(exp_k))):
            return xan_t18_eval_vec_lit_ref(st, xan_vec_to_list(expr), exp_k, genv)
        else:
            return xan_vc_eval_vec_lit_typed(st, xan_vec_to_list(expr), exp_k)
    elif symbolp(expr):
        if (expr in env):
            bk = env.get(expr)
            return cons(True, [[head(bk), tail(bk), st]])
        elif ((expr in xan_ge_vmap(genv)) and (al_at(xan_ge_vmap(genv).get(expr), 2) is None)):
            return cons(
                None,
                ("Nullary ADT constructor '" + str(expr) + "' must be called as (" + str(expr) + ") in expression position")
            )
        else:
            return xan_err_cat("Unbound variable in verified function: ", str(expr))
    elif (pairp(expr) and al_truthy(xan_proper_list_p(expr)) and symbolp(head(expr))):
        return xan_vc_eval_app(head(expr), tail(expr), xan_proper_list_len(tail(expr)), expr, env, st, genv, exp_k)
    else:
        return cons(None, "Unsupported expression in verified function")

# Symbolically evaluate a two-way `(if c then [else])`, narrowing each arm and inferring a shared kind when exp-k is nil.
def xan_vc_eval_if(args, alen, env, st, genv, exp_k):
    cond_e = nth(0, args)
    t_e = nth(1, args)
    e_e = (nth(2, args) if al_num_eq(alen, 3) else None)
    return xan_let_ok(
        (cr(xan_vc_eval_cond(cond_e, env, st, genv)))(),
        (
            lambda t_ests:
                (
                    lambda f_ests:
                        (
                            lambda tr0:
                                ((
                                    lambda tk:
                                        (
                                            lambda er0:
                                                (
                                                    lambda er1:
                                                        (cons(True, xan_append_fast(tail(tr0), tail(er1))) if al_truthy(head(er1)) else er1)
                                                )((
                                                        xan_vc_eval_over_ests([e_e], f_ests, genv, None, None)
                                                        if ((head(er0) is None) and (exp_k is None) and (not (tk is None)))
                                                        else er0
                                                    ))
                                        )(xan_vc_eval_over_ests([e_e], f_ests, genv, tk, None))
                                )((
                                        xan_strip_utd(al_at(head(tail(tr0)), 1))
                                        if ((exp_k is None) and
                                            pairp(tail(tr0)) and
                                            (not al_eq(al_at(head(tail(tr0)), 1), sym("empty-list"))))
                                        else exp_k
                                    )) if al_truthy(head(tr0)) else (tr0 if (not (exp_k is None)) else xan_let_ok(
                                    (er0(xan_vc_eval_over_ests([e_e], f_ests, genv, None, None)))(),
                                    (
                                        lambda ek:
                                            (
                                                tr0
                                                if (ek is None)
                                                else xan_let_ok(
                                                    (tr1(xan_vc_eval_over_ests([t_e], t_ests, genv, ek, None)))(),
                                                    cons(True, xan_append_fast(tr1, er0))
                                                )
                                            )
                                    )((
                                            xan_strip_utd(al_at(head(er0), 1))
                                            if (pairp(er0) and (not al_eq(al_at(head(er0), 1), sym("empty-list"))))
                                            else None
                                        ))
                                )))
                        )(xan_vc_eval_over_ests([t_e], t_ests, genv, exp_k, None))
                )(xan_vc_narrow_nonnull_ests(cond_e, None, xan_vc_tag_env(env, tail(cr), None)))
        )(xan_vc_narrow_nonnull_ests(cond_e, True, xan_vc_tag_env(env, head(cr), None)))
    )

# Evaluate an application whose head is a symbol: literals, and/or, conditions, arithmetic and control flow.
def xan_vc_eval_app(hd, args, alen, expr, env, st, genv, exp_k):
    if (hd in env):
        return cons(None, ("Hygiene violation: cannot call local variable '" + str(hd) + "'"))
    elif al_eq(hd, sym("__xan_float")):
        return cons(None, "Unsupported float literal syntax in Alien")
    elif (al_eq(hd, sym("__xan_nt_bool_id")) and al_num_eq(alen, 1)):
        return xan_vc_eval(head(args), env, st, genv, exp_k)
    elif ((al_eq(hd, sym("vec-set")) or al_eq(hd, sym("pvec-set")) or al_eq(hd, sym("put"))) and
        (alen >= 1) and
        al_truthy(xan_t12_struct_valued_p(head(args), env, xan_ge_smap(genv), xan_ge_dmap(genv)))):
        return cons(
            None,
            ("Raw positional write (" + str(hd) + ") on a declared struct/ADT value is rejected: " + "it could install a field violating that type's declared invariant")
        )
    elif (al_eq(hd, sym("quote")) and al_num_eq(alen, 1)):
        qv = head(args)
        if symbolp(qv):
            ar = xan_st_lit(st, qv, sym("sym"))
            return cons(True, [[head(ar), xan_t12_sym_lit_kind(qv), tail(ar)]])
        elif (qv is None):
            lk = (exp_k if ((not (exp_k is None)) and al_truthy(xan_list_kind_p(exp_k))) else sym("empty-list"))
            ar = xan_st_lit(st, None, lk)
            lr = xan_st_vlen(tail(ar), head(ar))
            s2 = xan_st_add_eq_int(tail(lr), xan_lin_var(head(lr)))
            return cons(True, [[head(ar), lk, s2]])
        else:
            return cons(None, "Unsupported quoted literal in verified contract")
    elif al_eq(hd, sym("__xa_vec_lit")):
        if (pairp(exp_k) and
            al_eq(head(exp_k), sym("vec")) and
            al_truthy(xan_t18_ref_container_kind_p(exp_k))):
            return xan_t18_eval_vec_lit_ref(st, args, exp_k, genv)
        else:
            return xan_vc_eval_vec_lit_typed(st, args, exp_k)
    elif al_eq(hd, sym("and")):
        return xan_vc_eval_and(args, env, st, genv, exp_k)
    elif al_eq(hd, sym("or")):
        return xan_vc_eval_or(args, env, st, genv, exp_k)
    elif (al_eq(hd, sym("<")) or
        al_eq(hd, sym("<=")) or
        al_eq(hd, sym(">")) or
        al_eq(hd, sym(">=")) or
        al_eq(hd, sym("=")) or
        al_eq(hd, sym("fx<")) or
        al_eq(hd, sym("fx<=")) or
        al_eq(hd, sym("fx>")) or
        al_eq(hd, sym("fx>=")) or
        al_eq(hd, sym("fx=")) or
        al_eq(hd, sym("equal")) or
        al_eq(hd, sym("eq")) or
        al_eq(hd, sym("not")) or
        al_eq(hd, sym("null")) or
        al_eq(hd, sym("pairp")) or
        al_eq(hd, sym("fixnump")) or
        al_truthy(xan_type_pred_op_p(hd))):
        return xan_let_ok(
            (cr(xan_vc_eval_cond(expr, env, st, genv)))(),
            (
                lambda tbrs, fbrs:
                    cons(True, xan_append_fast(tbrs, fbrs))
            )(xan_vc_sts_to_brs(head(cr), xan_st_true_id(), sym("bool"), None), xan_vc_sts_to_brs(tail(cr), xan_st_false_id(), sym("bool"), None))
        )
    elif (al_eq(hd, sym("-")) and al_num_eq(alen, 1)):
        return xan_vc_eval([sym("-"), 0, head(args)], env, st, genv, exp_k)
    elif ((al_eq(hd, sym("+")) or al_eq(hd, sym("*")) or al_eq(hd, sym("-"))) and (alen >= 2)):
        if al_num_eq(alen, 2):
            return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, None, ar, None))
        else:
            return xan_vc_eval(cons(hd, cons([hd, nth(0, args), nth(1, args)], tail(tail(args)))), env, st, genv, exp_k)
    elif ((al_eq(hd, sym("/")) or al_eq(hd, sym("mod"))) and al_num_eq(alen, 2)):
        return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, None, ar, None))
    elif ((al_eq(hd, sym("fx+")) or
            al_eq(hd, sym("fx-")) or
            al_eq(hd, sym("fx*")) or
            al_eq(hd, sym("fx/")) or
            al_eq(hd, sym("fxmod")) or
            al_eq(hd, sym("fxshl"))) and
        al_num_eq(alen, 2)):
        return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_arith_op(hd, True, ar, None))
    elif (al_eq(hd, sym("if")) and (al_num_eq(alen, 2) or al_num_eq(alen, 3))):
        return xan_vc_eval_if(args, alen, env, st, genv, exp_k)
    elif al_eq(hd, sym("cond")):
        return xan_vc_eval_cond_clauses(args, [cons(env, st)], genv, exp_k, None)
    elif (al_eq(hd, sym("case")) and (alen >= 2)):
        return xan_let_ok(
            (ccr(xan_case_validate_clauses(tail(args), None, None)))(sr(xan_vc_eval(head(args), env, st, genv, None))),
            xan_vc_eval_case_brs(tail(args), sr, env, genv, exp_k, None)
        )
    elif (al_eq(hd, sym("match")) and (alen >= 2)):
        return xan_let_ok(
            (sr(xan_vc_eval(head(args), env, st, genv, None)))(),
            xan_vc_eval_match_brs(tail(args), sr, env, genv, exp_k, None)
        )
    else:
        return xan_vc_eval_app_b(hd, args, alen, expr, env, st, genv, exp_k)

# Map membership is an opaque boolean over already-validated map and key terms. It never reads a value slot.
# local
def xan_vc_map_membership(brs: Any, acc: list[Any]) -> XanRespair:
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        br = head(brs)
        ids = al_at(br, 0)
        ks = al_at(br, 1)
        mk = head(ks)
        kk = head(tail(ks))
        if (pairp(mk) and
            al_eq(head(mk), sym("map")) and
            pairp(tail(mk)) and
            (al_eq(kk, sym("str")) or al_eq(kk, sym("sym")) or al_eq(kk, sym("int"))) and
            al_equal(kk, head(tail(mk)))):
            ar = xan_st_app(al_at(br, 2), "map-has", sym("map-has"), ids, sym("bool"))
            return xan_vc_map_membership(tail(brs), cons([head(ar), sym("bool"), tail(ar)], acc))
        else:
            return cons(None, "map-has requires a typed map and a validated scalar key")

# Evaluate bindings, values, lambdas, constructors, vector/stdlib ops and user calls, rejecting unmodeled ops.
def xan_vc_eval_app_b(hd, args, alen, expr, env, st, genv, exp_k):
    if (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
        if (alen < 2):
            return xan_err_cat("Malformed ", str(hd))
        else:
            return xan_let_ok(
                (br(xan_vc_eval_let_binds(head(args), env, [cons(env, st)], al_eq(hd, sym("let*")), genv)))(),
                xan_vc_eval_over_ests(tail(args), br, genv, exp_k, None)
            )
    elif (al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))):
        return xan_vc_eval_bind(hd, args, env, st, genv, exp_k)
    elif al_eq(hd, sym("values")):
        if al_num_eq(alen, 0):
            return cons(None, "Malformed (values): requires at least 1 argument")
        elif al_num_eq(alen, 1):
            ek1 = (
                head(tail(exp_k))
                if (al_truthy(xan_values_kind_p(exp_k)) and al_num_eq(xan_proper_list_len(tail(exp_k)), 1))
                else exp_k
            )
            return xan_let_ok(
                (er(xan_vc_eval(head(args), env, st, genv, ek1)))(_sv(xan_vc_check_single_value_brs(er))),
                cons(True, er)
            )
        else:
            slot_eks = (
                tail(exp_k)
                if (al_truthy(xan_values_kind_p(exp_k)) and al_num_eq(xan_proper_list_len(tail(exp_k)), alen))
                else None
            )
            return xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, slot_eks, env, st, genv)))(),
                xan_vc_eval_values_brs(ar, None)
            )
    elif al_eq(hd, sym("lambda")):
        return xan_vc_eval_lambda(expr, env, st, genv, exp_k)
    elif (al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))):
        return xan_vc_eval_progn(args, env, st, genv, exp_k)
    elif (al_eq(hd, sym("cons")) and al_num_eq(alen, 2)):
        is_pair = (pairp(exp_k) and al_eq(head(exp_k), sym("pair")))
        head_ek = (head(tail(exp_k)) if al_truthy(is_pair) else ((xan_t12_ref_k_base(tail(exp_k)) if al_truthy(xan_t12_ref_k_p(tail(exp_k))) else tail(exp_k)) if (pairp(exp_k) and al_eq(head(exp_k), sym("list"))) else None))
        tail_ek = (tail(tail(exp_k)) if al_truthy(is_pair) else (exp_k if ((not (exp_k is None)) and al_truthy(xan_list_kind_p(exp_k))) else sym("empty-list")))
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, [head_ek, tail_ek], env, st, genv)))(),
            xan_t18_eval_cons_brs(ar, exp_k, genv, None)
        )
    elif al_eq(hd, sym("list")):
        if (args is None):
            return xan_vc_eval(None, env, st, genv, (exp_k if ((not (exp_k is None)) and al_truthy(xan_list_kind_p(exp_k))) else sym("empty-list")))
        else:
            return xan_vc_eval([sym("cons"), head(args), cons(sym("list"), tail(args))], env, st, genv, exp_k)
    elif al_eq(hd, sym("vec")):
        return xan_vc_eval_vec_ctor(args, env, st, genv, exp_k)
    elif (al_eq(hd, sym("i64-vec-len")) or
        al_eq(hd, sym("i32-vec-len")) or
        al_eq(hd, sym("u8-vec-len")) or
        al_eq(hd, sym("f32-vec-len")) or
        al_eq(hd, sym("i64-vec-make")) or
        al_eq(hd, sym("i32-vec-make")) or
        al_eq(hd, sym("u8-vec-make")) or
        al_eq(hd, sym("f32-vec-make")) or
        al_eq(hd, sym("i64-vec-ref")) or
        al_eq(hd, sym("i32-vec-ref")) or
        al_eq(hd, sym("u8-vec-ref")) or
        al_eq(hd, sym("f32-vec-ref")) or
        al_eq(hd, sym("i64-vec-set")) or
        al_eq(hd, sym("i32-vec-set")) or
        al_eq(hd, sym("u8-vec-set")) or
        al_eq(hd, sym("f32-vec-set")) or
        al_eq(hd, sym("i32-vec-add")) or
        al_eq(hd, sym("f32-vec-add")) or
        al_eq(hd, sym("i32-vec-dot")) or
        al_eq(hd, sym("f32-vec-scale")) or
        al_eq(hd, sym("u8-vec-find")) or
        al_eq(hd, sym("i64-vec-sum")) or
        al_eq(hd, sym("i32-vec-sum")) or
        al_eq(hd, sym("u8-vec-sum")) or
        al_eq(hd, sym("vec-len")) or
        al_eq(hd, sym("len")) or
        al_eq(hd, sym("length"))):
        return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_vec_op(hd, ar, None))
    elif al_truthy(xan_t21c_vecx_op_p(hd)):
        return xan_t21c_eval_vecx(hd, args, alen, env, st, genv, exp_k)
    elif (al_eq(hd, sym("vec-ref")) or
        al_eq(hd, sym("at")) or
        al_eq(hd, sym("vec-make")) or
        al_eq(hd, sym("vec-set")) or
        al_eq(hd, sym("car")) or
        al_eq(hd, sym("cdr")) or
        al_eq(hd, sym("nth")) or
        al_eq(hd, sym("pvec-empty")) or
        al_eq(hd, sym("pvec-len")) or
        al_eq(hd, sym("pvec-ref")) or
        al_eq(hd, sym("pvec-set")) or
        al_eq(hd, sym("pvec-push")) or
        al_eq(hd, sym("make-map")) or
        al_eq(hd, sym("map")) or
        al_eq(hd, sym("has")) or
        al_eq(hd, sym("map-has")) or
        al_eq(hd, sym("get")) or
        al_eq(hd, sym("map-get")) or
        al_eq(hd, sym("put")) or
        al_eq(hd, sym("map-put")) or
        al_eq(hd, sym("del")) or
        al_eq(hd, sym("map-del"))):
        return xan_t18_eval_op(hd, args, alen, env, st, genv, exp_k)
    elif ((al_eq(hd, sym("has")) or al_eq(hd, sym("map-has"))) and al_num_eq(alen, 2)):
        return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_map_membership(ar, None))
    elif (al_eq(hd, sym("map-get-or")) or
        al_eq(hd, sym("get-or")) or
        al_eq(hd, sym("vec-get-or")) or
        al_eq(hd, sym("pvec-get-or"))):
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, [None, None, exp_k], env, st, genv)))(),
            xan_t18_eval_get_or_ref(hd, ar, genv, None)
        )
    elif al_eq(hd, sym("list-head-or")):
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, [sym("empty-list"), exp_k], env, st, genv)))(),
            xan_t18_eval_get_or_ref(hd, ar, genv, None)
        )
    elif al_eq(hd, sym("try-parse-lisp")):
        return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_vc_eval_safe_stdlib(hd, ar, None))
    elif (hd in xan_ge_vmap(genv)):
        eks = xan_vc_expected_adt_arg_ks(hd, genv, exp_k)
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
            xan_vc_eval_adt_ctor(hd, ar, genv, exp_k, None)
        )
    elif (hd in xan_ge_sopmap(genv)):
        sinfo = xan_ge_sopmap(genv).get(hd)
        eks = xan_vc_expected_struct_arg_ks(sinfo, genv, exp_k)
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, eks, env, st, genv)))(),
            xan_vc_eval_struct_op(sinfo, ar, genv, exp_k, None)
        )
    elif (hd in xan_ge_tsigs(genv)):
        sig = xan_ge_tsigs(genv).get(hd)
        pkinds = (al_at(sig, 1) if (al_at(sig, 8) is None) else None)
        return xan_let_ok(
            (ar(xan_vc_eval_args_typed(args, pkinds, env, st, genv)))(),
            xan_vc_eval_fn_call(hd, ar, genv, exp_k, None)
        )
    elif (al_num_eq(alen, 1) and
        (not (xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv)) is None))):
        return xan_t21a_eval_nom_pred(
            xan_t21a_nom_pred_target(hd, xan_ge_smap(genv), xan_ge_dmap(genv)),
            hd,
            args,
            env,
            st,
            genv
        )
    else:
        return cons(None, ("Unsupported or unmodeled op in verified contract/body: (" + str(hd) + " ...)"))

# Wrap each path state in a list with a shared symbolic result term ID and kind.
def xan_vc_sts_to_brs(sts, vid, k, acc):
    if (sts is None):
        return reverse(acc)
    else:
        return xan_vc_sts_to_brs(tail(sts), vid, k, cons([vid, k, head(sts)], acc))

# Symbolically evaluate an expression on every state in a list while enforcing the 128-branch cap.
def xan_vc_eval_on_sts(expr, env, sts, genv, exp_k, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        return xan_let_ok(
            (r(xan_vc_eval(expr, env, head(sts), genv, exp_k)))(),
            (
                lambda nacc:
                    (
                        cons(None, "Verification failed: branch limit (128) exceeded")
                        if (xan_proper_list_len(nacc) > 128)
                        else xan_vc_eval_on_sts(expr, env, tail(sts), genv, exp_k, nacc)
                    )
            )(xan_rev_append(r, acc))
        )

# Evaluate a cond test predicate across (env . state) pairs, returning narrowed true and false (env . state) lists.
def xan_vc_cond_map_ests(pred, ests, genv, tacc, facc):
    if (ests is None):
        return cons(True, cons(reverse(tacc), reverse(facc)))
    else:
        es = head(ests)
        env1 = head(es)
        st1 = tail(es)
        return xan_let_ok(
            (r(xan_vc_eval_cond(pred, env1, st1, genv)))(),
            xan_vc_cond_map_ests(pred, tail(ests), genv, xan_rev_append(xan_vc_narrow_nonnull_ests(pred, True, xan_vc_tag_env(env1, head(r), None)), tacc), xan_rev_append(xan_vc_narrow_nonnull_ests(pred, None, xan_vc_tag_env(env1, tail(r), None)), facc))
        )

# Convert fallthrough (env . state) pairs of a cond expression into nil/false return branches.
def xan_vc_ests_to_false_brs(ests, acc):
    if (ests is None):
        return reverse(acc)
    else:
        return xan_vc_ests_to_false_brs(tail(ests), cons([xan_st_false_id(), sym("bool"), tail(head(ests))], acc))

# Symbolically evaluate cond clauses sequentially with nullable narrowing, returning false/nil on fallthrough.
def xan_vc_eval_cond_clauses(cls, ests, genv, exp_k, acc):
    if (ests is None):
        return cons(True, reverse(acc))
    elif (cls is None):
        if ((not (exp_k is None)) and
            (al_truthy(xan_list_kind_p(exp_k)) or al_truthy(xan_opt_kind_p(exp_k)))):
            return xan_let_ok(
                (fr(xan_vc_eval_over_ests([None], ests, genv, exp_k, None)))(),
                cons(True, xan_rev_append(acc, fr))
            )
        else:
            return cons(True, xan_rev_append(acc, xan_vc_ests_to_false_brs(ests, None)))
    else:
        cl = head(cls)
        test = head(cl)
        body = tail(cl)
        return xan_let_ok(
            (cr(xan_vc_cond_map_ests(test, ests, genv, None, None)))(),
            (
                lambda tests:
                    (
                        lambda fests:
                            xan_let_ok(
                                (tr(xan_vc_eval_over_ests(body, tests, genv, exp_k, None)))(),
                                xan_vc_eval_cond_clauses(tail(cls), fests, genv, exp_k, xan_rev_append(tr, acc))
                            )
                    )(tail(cr))
            )(head(cr))
        )

# Validate case clause structure and reject duplicate default (t/else) branches or improper datum lists.
def xan_case_validate_clauses(cls, seen_def, seen_keys):
    if (cls is None):
        return cons(True, None)
    else:
        cl = head(cls)
        if (not (pairp(cl) and al_truthy(xan_proper_list_p(cl)) and (xan_proper_list_len(cl) >= 2))):
            return cons(None, "Malformed case clause")
        else:
            keys = head(cl)
            if (al_eq(keys, sym("else")) or al_eq(keys, True)):
                if al_truthy(seen_def):
                    return cons(None, "Duplicate else clause in case")
                else:
                    return xan_case_validate_clauses(tail(cls), True, seen_keys)
            elif (pairp(keys) and (not al_truthy(xan_proper_list_p(keys)))):
                return cons(None, "Malformed case datum list")
            else:
                return xan_let_ok(
                    (sk2(xan_case_add_keys((keys if pairp(keys) else (None if (keys is None) else [keys])), seen_keys)))(),
                    xan_case_validate_clauses(tail(cls), seen_def, sk2)
                )

# Type-prefixed tag of a case datum (compiler parity with xa-chk-case-key-tag: distinct types never collide).
def xan_case_key_tag(k):
    if (k is None):
        return "o:nil"
    elif symbolp(k):
        return ("y:" + string_downcase(str(k)))
    elif numberp(k):
        return ("n:" + str(k))
    elif stringp(k):
        return ("s:" + k)
    else:
        return ("o:" + format_sexp(k))

# Add a clause's datums to the seen tags, failing like the compiler on any key repeated across or within arms.
def xan_case_add_keys(ks, seen):
    if (not pairp(ks)):
        return cons(True, seen)
    else:
        tag = xan_case_key_tag(head(ks))
        if al_truthy(member(tag, seen)):
            return cons(None, ("Duplicate case key " + ("nil" if (head(ks) is None) else str(head(ks)))))
        else:
            return xan_case_add_keys(tail(ks), cons(tag, seen))

# Split a state across a case clause's default marker, single datum, or datum list.
def xan_vc_case_match_keys(keys, sv, sk, st):
    if (al_eq(keys, sym("else")) or al_eq(keys, True)):
        return cons(True, cons([st], None))
    elif (keys is None):
        return cons(True, cons(None, [st]))
    elif (pairp(keys) and al_truthy(xan_proper_list_p(keys))):
        return xan_vc_case_match_key_list(keys, sv, sk, [st], None)
    else:
        return xan_vc_case_match_key_list([keys], sv, sk, [st], None)

# Match a case clause's list of literal datums sequentially, accumulating matched and unmatched states.
def xan_vc_case_match_key_list(ks, sv, sk, rem_sts, macc):
    if ((ks is None) or (rem_sts is None)):
        return cons(True, cons(reverse(macc), rem_sts))
    else:
        k = head(ks)
        return xan_let_ok(
            (r(xan_vc_case_one_key(k, sv, sk, rem_sts, None, None)))(),
            xan_vc_case_match_key_list(tail(ks), sv, sk, tail(r), xan_rev_append(head(r), macc))
        )

# Split states on equality/disequality against one integer, symbol, or string case datum.
def xan_vc_case_one_key(k, sv, sk, sts, macc, facc):
    if (sts is None):
        return xan_let_ok(
            (mp(xan_vc_prune_states(reverse(macc), None)))(fp(xan_vc_prune_states(reverse(facc), None))),
            cons(True, cons(mp, fp))
        )
    else:
        st = head(sts)
        if (numberp(k) and al_truthy(xan_int_k_p(sk))):
            return xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((0 - k)))), macc), cons(
                xan_st_add_le(st, xan_lin_add(xan_lin_var_c(sv, -1), xan_lin_const((k + 1)))),
                cons(xan_st_add_le(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((1 + (0 - k))))), facc)
            ))
        elif (symbolp(k) and al_eq(xan_t12_sym_view(xan_strip_utd(sk)), sym("sym"))):
            lr = xan_st_lit(st, k, sym("sym"))
            return xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_teq(tail(lr), sv, head(lr)), macc), cons(xan_st_add_tne(tail(lr), sv, head(lr)), facc))
        elif (stringp(k) and al_eq(sk, sym("str"))):
            lr = xan_st_lit(st, k, sym("str"))
            return xan_vc_case_one_key(k, sv, sk, tail(sts), cons(xan_st_add_teq(tail(lr), sv, head(lr)), macc), cons(xan_st_add_tne(tail(lr), sv, head(lr)), facc))
        else:
            return cons(None, "Unsupported case key type in verified function")

# Symbolically evaluate case clauses across surviving scrutinee states, returning nil on fallthrough.
def xan_vc_eval_case_clauses(cls, sv, sk, env, sts, genv, exp_k, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    elif (cls is None):
        if ((not (exp_k is None)) and al_truthy(xan_list_kind_p(exp_k))):
            return xan_let_ok(
                (fr(xan_vc_eval_on_sts(None, env, sts, genv, exp_k, None)))(),
                cons(True, xan_rev_append(acc, fr))
            )
        else:
            return cons(True, xan_rev_append(acc, xan_vc_sts_to_brs(sts, xan_st_false_id(), sym("bool"), None)))
    else:
        cl = head(cls)
        keys = head(cl)
        body = tail(cl)
        return xan_let_ok(
            (mr(xan_vc_case_split_sts(keys, sv, sk, sts, None, None)))(br(xan_vc_eval_over_ests(body, xan_vc_tag_env(env, head(mr), None), genv, exp_k, None))),
            xan_vc_eval_case_clauses(tail(cls), sv, sk, env, tail(mr), genv, exp_k, xan_rev_append(br, acc))
        )

# Partition a list of scrutinee states into those matching a case clause's keys and those falling through.
def xan_vc_case_split_sts(keys, sv, sk, sts, macc, facc):
    if (sts is None):
        return cons(True, cons(reverse(macc), reverse(facc)))
    else:
        return xan_let_ok(
            (r(xan_vc_case_match_keys(keys, sv, sk, head(sts))))(),
            xan_vc_case_split_sts(keys, sv, sk, tail(sts), xan_rev_append(head(r), macc), xan_rev_append(tail(r), facc))
        )

# Dispatch symbolic case evaluation across every branch returned by evaluating the scrutinee.
# The Wave-T12 arm audit (closed-union membership and exhaustiveness) belongs to the scrutinee's DECLARED
# type, so it runs only at inline depth 0, on the function's own specification. Inside an inlined callee the
# scrutinee kind is narrowed by the call site (a literal `(idem 'get)` argument makes it the singleton
# `'get`), under which every arm for another member would read as unreachable; each callee is audited on its
# own spec pass instead, so nothing is lost by skipping it here.
def xan_vc_eval_case_brs(cls, sbrs, env, genv, exp_k, acc):
    if (sbrs is None):
        return cons(True, reverse(acc))
    else:
        b = head(sbrs)
        if al_truthy(xan_values_kind_p(al_at(b, 1))):
            return cons(None, "Multi-value (values ...) cannot be used as case scrutinee")
        else:
            return xan_let_ok(
                (_ex(
                    (
                        xan_t12_case_symset_check(cls, al_at(b, 1))
                        if al_num_eq(xan_ge_idepth(genv), 0)
                        else cons(True, None)
                    )
                ))(r(xan_vc_eval_case_clauses(cls, al_at(b, 0), al_at(b, 1), env, [al_at(b, 2)], genv, exp_k, None))),
                xan_vc_eval_case_brs(cls, tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
            )

# Dispatch symbolic match evaluation across every branch returned by evaluating the scrutinee.
def xan_vc_eval_match_brs(cls, sbrs, env, genv, exp_k, acc):
    if (sbrs is None):
        return cons(True, reverse(acc))
    else:
        b = head(sbrs)
        if al_truthy(xan_values_kind_p(al_at(b, 1))):
            return cons(None, "Multi-value (values ...) cannot be used as match scrutinee")
        else:
            return xan_let_ok(
                (r(xan_vc_eval_match_clauses(cls, al_at(b, 0), al_at(b, 1), env, [al_at(b, 2)], {}, genv, exp_k, None)))(),
                xan_vc_eval_match_brs(cls, tail(sbrs), env, genv, exp_k, xan_rev_append(r, acc))
            )

# Symbolically evaluate (cons h t), supporting typed `(pair A B)` construction as well as proper lists with vlen(cons) = vlen(t) + 1.
def xan_vc_eval_cons_brs(brs, exp_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        hid = nth(0, al_at(b, 0))
        tid = nth(1, al_at(b, 0))
        hk = nth(0, al_at(b, 1))
        tk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        if (pairp(exp_k) and al_eq(head(exp_k), sym("pair"))):
            ak = head(tail(exp_k))
            bk = tail(tail(exp_k))
            if (not al_truthy(xan_kind_compat_p(xan_strip_utd(hk), ak))):
                return cons(None, ("cons pair car type mismatch: expected " + str(ak) + ", got " + str(hk)))
            elif (not al_truthy(xan_kind_compat_p(xan_strip_utd(tk), bk))):
                return cons(None, ("cons pair cdr type mismatch: expected " + str(bk) + ", got " + str(tk)))
            else:
                return xan_let_ok(
                    (s0(
                        (
                            xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons pair car i64 fix61")
                            if (al_eq(hk, sym("int")) and
                                (al_eq(ak, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ak))))
                            else cons(True, st)
                        )
                    ))(
                        s1(
                            (
                                xan_vc_prove_range(s0, tid, xan_fx_min(), xan_fx_max(), "cons pair cdr i64 fix61")
                                if (al_eq(tk, sym("int")) and
                                    (al_eq(bk, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(bk))))
                                else cons(True, s0)
                            )
                        )
                    ),
                    (
                        lambda ar:
                            xan_vc_eval_cons_brs(tail(brs), exp_k, cons([head(ar), exp_k, tail(ar)], acc))
                    )(xan_st_app(s1, "cons", sym("cons"), [hid, tid], exp_k))
                )
        elif (not al_truthy(xan_list_kind_p(tk))):
            return xan_err_cat("cons tail must be a list in verified function, got ", str(tk))
        elif (pairp(tk) and
            al_eq(head(tk), sym("list")) and
            (not al_truthy(xan_kind_compat_p(xan_strip_utd(hk), tail(tk))))):
            return cons(None, ("cons element type mismatch: expected " + str(tail(tk)) + ", got " + str(hk)))
        else:
            lk = (cons(sym("list"), xan_strip_utd(hk)) if al_eq(tk, sym("empty-list")) else (sym("list") if al_eq(tk, sym("list")) else tk))
            return xan_let_ok(
                (s0(
                    (
                        xan_vc_prove_range(st, hid, xan_fx_min(), xan_fx_max(), "cons i64 element fix61")
                        if (pairp(lk) and
                            al_eq(head(lk), sym("list")) and
                            (al_eq(tail(lk), sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(tail(lk)))) and
                            al_eq(hk, sym("int")))
                        else cons(True, st)
                    )
                ))(),
                (
                    lambda ar:
                        (
                            lambda cid:
                                (
                                    lambda l1:
                                        (
                                            lambda l2:
                                                (
                                                    lambda s3:
                                                        xan_vc_eval_cons_brs(tail(brs), exp_k, cons([cid, lk, s3], acc))
                                                )(xan_st_add_eq_int(
                                                        tail(l2),
                                                        xan_lin_sub(xan_lin_var(head(l2)), xan_lin_add(xan_lin_var(head(l1)), xan_lin_const(1)))
                                                    ))
                                        )(xan_st_vlen(tail(l1), cid))
                                )(xan_st_vlen(tail(ar), tid))
                        )(head(ar))
                )(xan_st_app(s0, "cons", sym("cons"), [hid, tid], lk))
            )

# Does the compiler emit a runtime check for a declared struct/ADT field type (on the generated accessor's return, the
# constructor's parameter and the updater's new value)? Mirrors `xa-norm-type-in`: only a type parameter of the
# declaration, `any`/`val`, `bool` and their `(? T)` forms erase to an unchecked code; every other field type is checked,
# in generic declarations too (a concrete `i64`, `str`, `(list a)`, `(? i64)` or `(tuple ...)` field of `(G a)`).
def xan_field_type_guarded_p(ty0, tps):
    ty = xan_t12_fty_base(ty0)
    if symbolp(ty):
        s = string_downcase(str(ty))
        return al_bool((not ((not (member(ty, tps) is None)) or
            al_equal(s, "any") or
            al_equal(s, "val") or
            al_equal(s, "t") or
            al_equal(s, "nil") or
            al_equal(s, "bool") or
            al_equal(s, "boolean"))))
    elif (pairp(ty) and
        al_truthy(xan_proper_list_p(ty)) and
        symbolp(head(ty)) and
        al_num_eq(xan_proper_list_len(ty), 2) and
        al_equal(string_downcase(str(head(ty))), "?")):
        return xan_field_type_guarded_p(head(tail(ty)), tps)
    else:
        return True

# Per-field runtime-guard flags (`xan-field-type-guarded-p`) of a struct's or ADT variant's `(name . type)` field specs,
# used for constructor/updater range assumptions, contract fail-closed checks and accessor trap events.
def xan_field_guards(fspecs, tps, acc):
    if (fspecs is None):
        return reverse(acc)
    else:
        return xan_field_guards(tail(fspecs), tps, cons(xan_field_type_guarded_p(tail(head(fspecs)), tps), acc))

# ADT constructor call (C a1 ... ak)
def xan_vc_eval_adt_ctor(cname, brs, genv, exp_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st = al_at(b, 2)
        vrec = xan_ge_vmap(genv).get(cname)
        dname = al_at(vrec, 0)
        fspecs = al_at(vrec, 2)
        drec = xan_ge_dmap(genv).get(dname)
        tps = al_at(drec, 0)
        if al_truthy(xan_type_mentions_future_p(dname, xan_ge_smap(genv), xan_ge_dmap(genv), {})):
            return cons(
                None,
                ("Verification error: ADT '" + str(dname) + "' contains future/(future T) and fails closed in pure verification")
            )
        elif (not al_num_eq(xan_proper_list_len(aids), xan_proper_list_len(fspecs))):
            return xan_err_cat("Arity mismatch in ADT constructor ", str(cname))
        else:
            tp_set = xan_mod_bind_syms(tps, {})
            init_bind = (
                xan_bind_tparams(tps, tail(tail(exp_k)), {})
                if (pairp(exp_k) and al_eq(head(exp_k), sym("data")) and al_eq(head(tail(exp_k)), dname))
                else {}
            )
            ftys = xan_extract_field_types(fspecs, None)
            ur = xan_unify_list(ftys, aks, tp_set, init_bind)
            if (head(ur) is None):
                return xan_err_cat("Type mismatch in ADT constructor ", str(cname))
            else:
                tr = xan_resolve_tp_args(tps, tail(ur), None)
                if (head(tr) is None):
                    return xan_err_cat("Cannot infer type parameters for ADT constructor ", str(cname))
                else:
                    targs = tail(tr)
                    tp_bind = xan_bind_tparams(tps, targs, {})
                    fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
                    if ((head(fkr) is None) or (head(xan_vc_check_arg_kinds(aks, tail(fkr), cname)) is None)):
                        return xan_err_cat("Field type mismatch in ADT constructor ", str(cname))
                    else:
                        rk = cons(sym("data"), cons(dname, targs))
                        gs = xan_field_guards(fspecs, tps, None)
                        ar = xan_st_app(st, ("ctor:" + str(cname)), cons(sym("ctor"), cname), aids, rk)
                        cid = head(ar)
                        return xan_let_ok(
                            (_ul(
                                xan_t14_utd_inv_args(
                                    aks,
                                    aids,
                                    st,
                                    tail(fkr),
                                    xan_ge_smap(genv),
                                    xan_ge_dmap(genv),
                                    ("constructor " + str(cname))
                                )
                            ))(
                                cchk(
                                    (
                                        xan_vc_contract_guard_check(aks, tail(fkr), gs, cname)
                                        if al_eq(xan_st_mode(st), sym("off"))
                                        else cons(True, None)
                                    )
                                ),
                                se(
                                    (
                                        xan_st_event(tail(ar), sym("ctor"), [cid])
                                        if al_truthy(xan_any_utd_p(aks))
                                        else cons(True, tail(ar))
                                    )
                                ),
                                brng(
                                    xan_vc_guard_int_args(
                                        aids,
                                        aks,
                                        tail(fkr),
                                        gs,
                                        xan_fx_min(),
                                        xan_fx_max(),
                                        xan_t12_add_utd_facts(xan_st_add_int_facts(se, aids, aks), aids, aks),
                                        ("ADT " + str(cname) + " i64 field fix61")
                                    )
                                ),
                                finv(xan_t12_prove_field_invs_in(fspecs, tp_bind, aids, aks, brng, genv, str(cname)))
                            ),
                            (
                                lambda sr:
                                    (
                                        lambda s2:
                                            xan_vc_eval_adt_ctor(cname, tail(brs), genv, exp_k, cons([cid, rk, s2], acc))
                                    )(xan_vc_add_adt_sizeof_eq(head(sr), aids, xan_list_map((lambda k: xan_strip_utd(k)), aks), tail(sr)))
                            )(xan_st_sizeof(finv, cid))
                        )

# Struct ops: make-S, S-f, S-with-f
# Populate the struct-op lookup map with accessor ('get) and updater ('with) descriptors for a struct's fields.
def xan_build_sopmap_fields(sn, sstr, srec, fields, idx, m):
    if (fields is None):
        return m
    else:
        f = head(fields)
        fstr = string_downcase(str(head(f)))
        m1 = map_put(m, string_to_symbol((sstr + "-" + fstr)), [sym("get"), sn, srec, idx, tail(f)])
        m2 = map_put(m1, string_to_symbol((sstr + "-with-" + fstr)), [sym("with"), sn, srec, idx, tail(f)])
        return xan_build_sopmap_fields(sn, sstr, srec, tail(fields), al_wrap((idx + 1)), m2)

# Map every symbol alias in a list to a shared descriptor value.
def xan_put_sym_list(syms, val, m):
    if (syms is None):
        return m
    else:
        return xan_put_sym_list(tail(syms), val, map_put(m, head(syms), val))

# Build the complete struct-op lookup table mapping make-S, S-f, and S-with-f to their descriptors.
def xan_build_sopmap(snames, smap, m):
    if (snames is None):
        return m
    else:
        sn = head(snames)
        sstr = string_downcase(str(sn))
        srec = smap.get(sn)
        __th_1 = m
        __th_2 = xan_put_sym_list(xan_struct_make_syms(sn), [sym("make"), sn, srec], __th_1)
        __th_3 = xan_build_sopmap_fields(sn, sstr, srec, al_at(srec, 1), 0, __th_2)
        return xan_build_sopmap(tail(snames), smap, __th_3)

# Return true if every field of a struct has integer kind 'int.
def xan_struct_fields_all_int_p(fspecs, smap, dmap):
    if (fspecs is None):
        return True
    elif al_eq(xan_type_kind(tail(head(fspecs)), smap, dmap, None), sym("int")):
        return xan_struct_fields_all_int_p(tail(fspecs), smap, dmap)
    else:
        return None

# Detect monomorphic 1..6-field all-i64 structs that the compiler stores as raw 64-bit integers instead of fix61.
def xan_struct_is_raw_i64_p(srec, smap, dmap):
    tps = al_at(srec, 0)
    fspecs = al_at(srec, 1)
    nf = xan_proper_list_len(fspecs)
    return (
        (
            (xan_struct_fields_all_int_p(fspecs, smap, dmap) if (nf <= 6) else None)
            if (nf >= 1)
            else None
        )
        if (tps is None)
        else None
    )

# Symbolically evaluate make-S, S-f, and S-with-f (lowering updaters to make-S), checking field types and int bounds.
def xan_vc_eval_struct_op(sinfo, brs, genv, exp_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st = al_at(b, 2)
        kind = al_at(sinfo, 0)
        sn = al_at(sinfo, 1)
        srec = al_at(sinfo, 2)
        tps = al_at(srec, 0)
        fspecs = al_at(srec, 1)
        is_raw = (
            xan_struct_is_raw_i64_p(srec, xan_ge_smap(genv), xan_ge_dmap(genv))
            if (not al_truthy(string_eq_at(string_downcase(str(sn)), 0, xan_t15_rec_pfx())))
            else None
        )
        int_lo = (xan_i64_raw_min() if al_truthy(is_raw) else xan_fx_min())
        int_hi = (xan_i64_raw_max() if al_truthy(is_raw) else xan_fx_max())
        if al_truthy(xan_type_mentions_future_p(sn, xan_ge_smap(genv), xan_ge_dmap(genv), {})):
            return cons(
                None,
                ("Verification error: struct '" + str(sn) + "' contains future/(future T) and fails closed in pure verification")
            )
        elif al_eq(kind, sym("make")):
            if (not al_num_eq(xan_proper_list_len(aids), xan_proper_list_len(fspecs))):
                return xan_err_cat("Arity mismatch in make-", str(sn))
            else:
                tp_set = xan_mod_bind_syms(tps, {})
                init_bind = (
                    xan_bind_tparams(tps, tail(tail(exp_k)), {})
                    if (pairp(exp_k) and al_eq(head(exp_k), sym("struct")) and al_eq(head(tail(exp_k)), sn))
                    else {}
                )
                ftys = xan_extract_field_types(fspecs, None)
                ur = xan_unify_list(ftys, aks, tp_set, init_bind)
                if (head(ur) is None):
                    return xan_err_cat("Type mismatch in make-", str(sn))
                else:
                    tr = xan_resolve_tp_args(tps, tail(ur), None)
                    if (head(tr) is None):
                        return xan_err_cat("Cannot infer type params for make-", str(sn))
                    else:
                        targs = tail(tr)
                        tp_bind = xan_bind_tparams(tps, targs, {})
                        fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, None)
                        if ((head(fkr) is None) or (head(xan_vc_check_arg_kinds(aks, tail(fkr), sn)) is None)):
                            return xan_err_cat("Field type mismatch in make-", str(sn))
                        else:
                            rk = cons(sym("struct"), cons(sn, targs))
                            gs = xan_field_guards(fspecs, tps, None)
                            ar = xan_st_app(st, ("smake:" + str(sn)), cons(sym("smake"), sn), aids, rk)
                            return xan_let_ok(
                                (_ul(
                                    xan_t14_utd_inv_args(
                                        aks,
                                        aids,
                                        st,
                                        tail(fkr),
                                        xan_ge_smap(genv),
                                        xan_ge_dmap(genv),
                                        ("make-" + str(sn))
                                    )
                                ))(
                                    cchk(
                                        (
                                            xan_vc_contract_guard_check(aks, tail(fkr), gs, ("make-" + str(sn)))
                                            if al_eq(xan_st_mode(st), sym("off"))
                                            else cons(True, None)
                                        )
                                    ),
                                    se(
                                        (
                                            xan_st_event(tail(ar), sym("make"), [head(ar)])
                                            if al_truthy(xan_any_utd_p(aks))
                                            else cons(True, tail(ar))
                                        )
                                    ),
                                    brng(
                                        xan_vc_guard_int_args(
                                            aids,
                                            aks,
                                            tail(fkr),
                                            gs,
                                            int_lo,
                                            int_hi,
                                            xan_st_add_int_facts(se, aids, aks),
                                            ("make-" + str(sn) + (" i64 raw64" if al_truthy(is_raw) else " i64 fix61"))
                                        )
                                    ),
                                    finv(xan_t12_prove_field_invs(fspecs, aids, aks, brng, genv, ("make-" + str(sn))))
                                ),
                                xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, cons([head(ar), rk, finv], acc))
                            )
        elif al_eq(kind, sym("get")):
            if (not al_num_eq(xan_proper_list_len(aids), 1)):
                return xan_err_cat("Struct accessor expects 1 arg for ", str(sn))
            else:
                sk = xan_strip_utd(nth(0, aks))
                sid = nth(0, aids)
                fidx = al_at(sinfo, 3)
                fty = al_at(sinfo, 4)
                if (not (pairp(sk) and al_eq(head(sk), sym("struct")) and al_eq(head(tail(sk)), sn))):
                    return xan_err_cat("Struct accessor type mismatch for ", str(sn))
                else:
                    tp_bind = xan_bind_tparams(tps, tail(tail(sk)), {})
                    fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind)
                    if (fk is None):
                        return cons(None, "Could not resolve struct field type")
                    else:
                        in_contract = al_eq(xan_st_mode(st), sym("off"))
                        checked = (
                            al_bool((tps is None)) and
                            (
                                al_bool((not al_truthy(xan_bool_or_opt_bool_p(fk)))) and
                                (
                                    al_bool((not al_truthy(xan_opt_kind_p(fk)))) and
                                    (
                                        al_bool((not al_truthy(xan_union_kind_p(fk)))) and
                                        (
                                            al_bool((not al_truthy(xan_tuple_kind_p(fk)))) and
                                            al_bool((not (al_truthy(xan_utd_p(nth(0, aks))) and
                                                al_truthy(xan_t12_kind_has_inv_p(fk, xan_ge_smap(genv), xan_ge_dmap(genv))))))
                                        )
                                    )
                                )
                            )
                        )
                        field_guarded = xan_field_type_guarded_p(fty, tps)
                        rk = (fk if (al_truthy(checked) and (not al_truthy(in_contract))) else xan_utd_kind(fk))
                        ar = xan_st_app(st, ("sget:" + str(sn) + ":" + str(fidx)), cons(sym("sget"), cons(sn, fidx)), [sid], fk)
                        gid = head(ar)
                        s1 = tail(ar)
                        may_trap = al_or(
                            xan_utd_p(nth(0, aks)),
                            lambda: (al_bool((not al_truthy(is_raw))) if al_truthy(field_guarded) else None)
                        )
                        return xan_let_ok(
                            (s1e(
                                (
                                    xan_st_event(s1, cons(sym("acc"), (str(sn) + ":" + str(fidx))), [sid])
                                    if al_truthy(may_trap)
                                    else cons(True, s1)
                                )
                            ))(),
                            (
                                lambda s1b:
                                    (
                                        lambda sd:
                                            (
                                                lambda s2:
                                                    xan_let_ok(
                                                        (asts(xan_t12_accessor_sts((None if al_truthy(xan_utd_p(nth(0, aks))) else fty), gid, rk, s2, genv)))(),
                                                        xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(asts, gid, rk, None), acc))
                                                    )
                                            )((
                                                    xan_t18_link_opt_smake(s1b, gid, nth(fidx, al_at(sd, 2)), fk)
                                                    if (al_eq(al_at(sd, 0), sym("app")) and
                                                        pairp(al_at(sd, 1)) and
                                                        al_eq(head(al_at(sd, 1)), sym("smake")) and
                                                        al_eq(tail(al_at(sd, 1)), sn))
                                                    else s1b
                                                ))
                                    )((al_at(s1b, 1)).get(sid))
                            )((
                                    xan_st_assume_range(s1e, gid, int_lo, int_hi)
                                    if (al_truthy(checked) and al_eq(fk, sym("int")) and (not al_truthy(in_contract)))
                                    else s1e
                                ))
                        )
        elif al_eq(kind, sym("with")):
            return xan_vc_eval_struct_with(sinfo, brs, genv, exp_k, acc, aids, aks, st, sn, tps, fspecs, is_raw, int_lo, int_hi)
        else:
            return cons(None, "Unknown struct op")

# Symbolically evaluates one `S-with-f` updater branch for `xan-vc-eval-struct-op`, lowering it to `make-S` over the
# projected fields so every accessor keeps working.
def xan_vc_eval_struct_with(sinfo, brs, genv, exp_k, acc, aids, aks, st, sn, tps, fspecs, is_raw, int_lo, int_hi):
    if (not al_num_eq(xan_proper_list_len(aids), 2)):
        return xan_err_cat("Struct updater expects 2 args for ", str(sn))
    else:
        sk = xan_strip_utd(nth(0, aks))
        sid = nth(0, aids)
        vid = nth(1, aids)
        vk = nth(1, aks)
        fidx = al_at(sinfo, 3)
        fty = al_at(sinfo, 4)
        if (not (pairp(sk) and al_eq(head(sk), sym("struct")) and al_eq(head(tail(sk)), sn))):
            return xan_err_cat("Struct updater type mismatch for ", str(sn))
        else:
            tp_bind = xan_bind_tparams(tps, tail(tail(sk)), {})
            fk = xan_type_kind(fty, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind)
            fg = xan_field_type_guarded_p(fty, tps)
            if ((fk is None) or (not al_truthy(xan_kind_guard_compat_p(vk, fk, True)))):
                return xan_err_cat("Struct updater value type mismatch for ", str(sn))
            else:
                return xan_let_ok(
                    (_ul(
                        xan_t14_utd_inv_args(
                            [vk],
                            [vid],
                            st,
                            [fk],
                            xan_ge_smap(genv),
                            xan_ge_dmap(genv),
                            (str(sn) + "-with")
                        )
                    ))(
                        cchk(
                            (
                                xan_vc_contract_guard_check([nth(0, aks), vk], [sk, fk], [True, fg], (string_downcase(str(sn)) + "-with-" + str(head(nth(fidx, fspecs)))))
                                if al_eq(xan_st_mode(st), sym("off"))
                                else cons(True, None)
                            )
                        ),
                        se(
                            (
                                xan_st_event(st, cons(sym("with"), (str(sn) + ":" + str(fidx))), [sid, vid])
                                if (al_truthy(xan_utd_p(nth(0, aks))) or al_truthy(xan_utd_p(vk)))
                                else cons(True, st)
                            )
                        ),
                        brng(
                            xan_vc_guard_int_args(
                                [vid],
                                [vk],
                                [fk],
                                [fg],
                                int_lo,
                                int_hi,
                                se,
                                (str(sn) + "-with i64" + (" raw64" if al_truthy(is_raw) else " fix61"))
                            )
                        ),
                        finv(
                            xan_t12_prove_field_invs(
                                [nth(fidx, fspecs)],
                                [vid],
                                [vk],
                                brng,
                                genv,
                                (string_downcase(str(sn)) + "-with-" + str(head(nth(fidx, fspecs))))
                            )
                        ),
                        fr(xan_vc_build_updated_fields(sn, fspecs, tp_bind, sid, fidx, vid, 0, finv, genv, None))
                    ),
                    (
                        lambda fids:
                            (
                                lambda s1:
                                    (
                                        lambda rk2:
                                            (
                                                lambda ar:
                                                    xan_vc_eval_struct_op(sinfo, tail(brs), genv, exp_k, cons([head(ar), rk2, tail(ar)], acc))
                                            )(xan_st_app(s1, ("smake:" + str(sn)), cons(sym("smake"), sn), fids, sk))
                                    )((xan_utd_kind(sk) if al_truthy(xan_utd_p(nth(0, aks))) else sk))
                            )(tail(fr))
                    )(head(fr))
                )

# Build the field-ID vector for S-with-f(s, v) by projecting unchanged fields via sget and substituting v at fidx.
def xan_vc_build_updated_fields(sn, fspecs, tp_bind, sid, fidx, vid, cur, st, genv, acc):
    if (fspecs is None):
        return cons(True, cons(reverse(acc), st))
    elif al_num_eq(cur, fidx):
        return xan_vc_build_updated_fields(sn, tail(fspecs), tp_bind, sid, fidx, vid, al_wrap((cur + 1)), st, genv, cons(vid, acc))
    else:
        fk = xan_type_kind(tail(head(fspecs)), xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind)
        if (fk is None):
            return cons(None, "Could not resolve struct field type")
        else:
            ar = xan_st_app(st, ("sget:" + str(sn) + ":" + str(cur)), cons(sym("sget"), cons(sn, cur)), [sid], fk)
            return xan_vc_build_updated_fields(sn, tail(fspecs), tp_bind, sid, fidx, vid, al_wrap((cur + 1)), tail(ar), genv, cons(head(ar), acc))

# Instantiate a monomorphic or polymorphic function signature against call-site argument and expected return kinds.
def xan_vc_inst_fn_sig(sig, aks, exp_k, smap, dmap, fname):
    fn_tps = al_at(sig, 8)
    if (fn_tps is None):
        return cons(True, [al_at(sig, 1), al_at(sig, 2), None])
    else:
        ptypes = al_at(sig, 9)
        ret_ty = al_at(sig, 10)
        tp_set = xan_mod_bind_syms(fn_tps, {})
        ur0 = xan_unify_list(ptypes, aks, tp_set, {})
        if (head(ur0) is None):
            return xan_err_cat("Type mismatch in polymorphic call to ", str(fname))
        else:
            ur1 = (xan_unify_one(ret_ty, exp_k, tp_set, tail(ur0)) if (not (exp_k is None)) else ur0)
            if (head(ur1) is None):
                return xan_err_cat("Return type mismatch in polymorphic call to ", str(fname))
            else:
                tr = xan_resolve_tp_args(fn_tps, xan_t12_bind_length_tps(ptypes, ret_ty, fn_tps, tail(ur1)), None)
                if (head(tr) is None):
                    return xan_err_cat("Cannot infer type parameters in call to ", str(fname))
                elif al_truthy(xan_t12_kinds_have_ref_p(tail(tr))):
                    return xan_err_cat("Cannot instantiate polymorphic function with refined type argument: ", str(fname))
                else:
                    tp_bind = xan_bind_tparams(fn_tps, tail(tr), {})
                    pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, None)
                    rk = xan_type_kind(ret_ty, smap, dmap, tp_bind)
                    if ((head(pkr) is None) or (rk is None)):
                        return xan_err_cat("Could not instantiate polymorphic signature of ", str(fname))
                    else:
                        return cons(True, [tail(pkr), rk, tp_bind])

# Contracts never run, so a call inside a requires/ensures/decreases/law predicate must not lean on its parameter guards:
# an unvalidated argument for a runtime-guarded (non-bool, non-any) parameter fails closed instead of being assumed.
def xan_vc_contract_guard_check(aks, pkinds, gs, fname):
    if ((aks is None) or (pkinds is None) or (gs is None)):
        return cons(True, None)
    elif (al_truthy(head(gs)) and
        al_truthy(xan_utd_p(head(aks))) and
        (not al_eq(head(pkinds), sym("any"))) and
        (not al_truthy(xan_bool_or_opt_bool_p(head(pkinds))))):
        return cons(
            None,
            ("Contract calls " + str(fname) + " with an unvalidated argument for a runtime-guarded parameter; " + "contracts never run that guard, so the call is unmodeled (validate the value first)")
        )
    else:
        return xan_vc_contract_guard_check(tail(aks), tail(pkinds), tail(gs), fname)

# User Function Call Evaluator (Preconditions, Termination, IH / Non-Rec Inlining)
def xan_vc_eval_fn_call(fname, brs, genv, exp_k, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st0 = al_at(b, 2)
        sig = xan_ge_tsigs(genv).get(fname)
        pnames = al_at(sig, 0)
        formal_ret_k = al_at(sig, 2)
        reqs = al_at(sig, 3)
        ens = al_at(sig, 4)
        decs = al_at(sig, 5)
        is_rec = al_at(sig, 6)
        return xan_let_ok(
            (inst(xan_vc_inst_fn_sig(sig, aks, exp_k, xan_ge_smap(genv), xan_ge_dmap(genv), fname)))(),
            (
                lambda pkinds:
                    (
                        lambda raw_ret_k:
                            (
                                lambda ret_k:
                                    (
                                        lambda inst_tp_bind:
                                            (
                                                lambda g_call:
                                                    (
                                                        lambda gs:
                                                            (
                                                                lambda ret_guarded:
                                                                    (
                                                                        lambda res_k:
                                                                            (
                                                                                lambda in_contract:
                                                                                    (
                                                                                        lambda bool_nt_id:
                                                                                            (
                                                                                                lambda out_k:
                                                                                                    xan_let_ok(
                                                                                                        (c_ar(xan_t18_check_container_args(aids, aks, pkinds, st0, g_call, fname, None)))(),
                                                                                                        (
                                                                                                            lambda st0_2, aks_2:
                                                                                                                xan_let_ok(
                                                                                                                    (tchk(xan_vc_check_arg_kinds(aks_2, pkinds, fname)))(
                                                                                                                        _ul(
                                                                                                                            xan_t14_utd_inv_args(
                                                                                                                                aks_2,
                                                                                                                                aids,
                                                                                                                                st0_2,
                                                                                                                                pkinds,
                                                                                                                                xan_ge_smap(genv),
                                                                                                                                xan_ge_dmap(genv),
                                                                                                                                ("call to " + str(fname))
                                                                                                                            )
                                                                                                                        ),
                                                                                                                        cchk(
                                                                                                                            (
                                                                                                                                xan_vc_contract_guard_check(aks_2, pkinds, xan_sig_param_guarded_p(sig), fname)
                                                                                                                                if al_truthy(in_contract)
                                                                                                                                else cons(True, None)
                                                                                                                            )
                                                                                                                        ),
                                                                                                                        st_a0(
                                                                                                                            xan_vc_guard_int_args(
                                                                                                                                aids,
                                                                                                                                aks_2,
                                                                                                                                pkinds,
                                                                                                                                gs,
                                                                                                                                xan_fx_min(),
                                                                                                                                xan_fx_max(),
                                                                                                                                st0_2,
                                                                                                                                ("call to " + str(fname) + " i64 arg fix61")
                                                                                                                            )
                                                                                                                        ),
                                                                                                                        st_a(
                                                                                                                            (
                                                                                                                                cons(True, st_a0)
                                                                                                                                if (inst_tp_bind is None)
                                                                                                                                else xan_t12_prove_symset_args(aids, aks_2, pkinds, st_a0, g_call, fname)
                                                                                                                            )
                                                                                                                        )
                                                                                                                    ),
                                                                                                                    (
                                                                                                                        lambda cenv:
                                                                                                                            xan_let_ok(
                                                                                                                                (st1r(xan_vc_prove_preds_on_st(reqs, cenv, xan_st_ev_off(st_a), g_call, ("requires of " + str(fname)))))(),
                                                                                                                                (
                                                                                                                                    lambda st1:
                                                                                                                                        (xan_let_ok(
                                                                                                                                            (s3r(
                                                                                                                                                (
                                                                                                                                                    xan_let_ok(
                                                                                                                                                        (mr(xan_vc_eval_measures(decs, cenv, xan_st_ev_off(st1), g_call, None)))(),
                                                                                                                                                        (
                                                                                                                                                            lambda arg_decs:
                                                                                                                                                                (
                                                                                                                                                                    lambda s2:
                                                                                                                                                                        xan_let_ok(
                                                                                                                                                                            (nn1(xan_vc_prove_all_nonneg(xan_ge_cur_decs(genv), s2, "decreases current")))(nn2(xan_vc_prove_all_nonneg(arg_decs, nn1, "decreases recursive"))),
                                                                                                                                                                            xan_vc_prove_lex_dec(xan_ge_cur_decs(genv), arg_decs, nn2)
                                                                                                                                                                        )
                                                                                                                                                                )(tail(mr))
                                                                                                                                                        )(head(mr))
                                                                                                                                                    )
                                                                                                                                                    if (not (xan_ge_cur_decs(genv) is None))
                                                                                                                                                    else xan_vc_prove_adt_dec(xan_ge_cur_adts(genv), aids, st1)
                                                                                                                                                )
                                                                                                                                            ))(),
                                                                                                                                            (
                                                                                                                                                lambda s3:
                                                                                                                                                    (
                                                                                                                                                        lambda ar:
                                                                                                                                                            (
                                                                                                                                                                lambda rid:
                                                                                                                                                                    xan_let_ok(
                                                                                                                                                                        (s4e(xan_st_event(tail(ar), cons(sym("call"), str(fname)), aids)))(),
                                                                                                                                                                        (
                                                                                                                                                                            lambda s4:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda ih_env:
                                                                                                                                                                                        xan_let_ok(
                                                                                                                                                                                            (ihr(xan_vc_assume_preds((None if al_truthy(in_contract) else ens), ih_env, [xan_st_ev_off(s4)], g_call)))(),
                                                                                                                                                                                            xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(ihr, s4, None), rid, out_k, None), acc))
                                                                                                                                                                                        )
                                                                                                                                                                                )(map_put(cenv, sym("result"), cons(rid, res_k)))
                                                                                                                                                                        )((s4e if al_truthy(in_contract) else (xan_st_assume_range(s4e, rid, xan_fx_min(), xan_fx_max()) if al_eq(xan_unwrap_single_val(formal_ret_k), sym("int")) else (xan_st_assume_tuple_len(s4e, rid, res_k) if (al_truthy(ret_guarded) and al_truthy(xan_tuple_kind_p(res_k))) else s4e))))
                                                                                                                                                                    )
                                                                                                                                                            )(head(ar))
                                                                                                                                                    )(xan_st_app(s3, ("fn:" + str(fname)), cons(sym("fn"), fname), aids, ret_k))
                                                                                                                                            )(xan_st_ev_restore(s3r, st1))
                                                                                                                                        ) if al_eq(fname, xan_ge_cur_fn(genv)) else ((
                                                                                                                                            lambda d:
                                                                                                                                                (
                                                                                                                                                    lambda genv_in:
                                                                                                                                                        xan_let_ok(
                                                                                                                                                            (ir(xan_vc_eval_progn(al_at(d, 9), cenv, st1, genv_in, ret_k)))(gr(xan_vc_guard_ret_brs(ir, ret_k, ret_guarded, None))),
                                                                                                                                                            xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(gr, acc))
                                                                                                                                                        )
                                                                                                                                                )(xan_ge_with_inline(g_call, al_wrap((xan_ge_idepth(genv) + 1)), xan_ge_tctx(g_call)))
                                                                                                                                        )(xan_ge_fnmap(genv).get(fname)) if ((not al_truthy(is_rec)) and (xan_ge_idepth(genv) < 4) and (fname in xan_ge_fnmap(genv))) else (
                                                                                                                                            lambda ar:
                                                                                                                                                (
                                                                                                                                                    lambda rid:
                                                                                                                                                        xan_let_ok(
                                                                                                                                                            (s2e(xan_st_event(tail(ar), cons(sym("call"), str(fname)), aids)))(),
                                                                                                                                                            (
                                                                                                                                                                lambda s2:
                                                                                                                                                                    (
                                                                                                                                                                        lambda e_env:
                                                                                                                                                                            xan_let_ok(
                                                                                                                                                                                (er(xan_vc_assume_preds((None if al_truthy(in_contract) else ens), e_env, [xan_st_ev_off(s2)], g_call)))(),
                                                                                                                                                                                xan_vc_eval_fn_call(fname, tail(brs), genv, exp_k, xan_rev_append(xan_vc_sts_to_brs(xan_st_ev_restore_list(er, s2, None), rid, out_k, None), acc))
                                                                                                                                                                            )
                                                                                                                                                                    )(map_put(cenv, sym("result"), cons(rid, res_k)))
                                                                                                                                                            )((s2e if al_truthy(in_contract) else (xan_st_assume_range(s2e, rid, xan_fx_min(), xan_fx_max()) if al_eq(xan_unwrap_single_val(formal_ret_k), sym("int")) else (xan_st_assume_tuple_len(s2e, rid, res_k) if (al_truthy(ret_guarded) and al_truthy(xan_tuple_kind_p(res_k))) else s2e))))
                                                                                                                                                        )
                                                                                                                                                )(head(ar))
                                                                                                                                        )(xan_st_app(st1, ("fn:" + str(fname)), cons(sym("fn"), fname), aids, ret_k))))
                                                                                                                                )(xan_st_ev_restore(st1r, st_a))
                                                                                                                            )
                                                                                                                    )(xan_vc_bind_call_env(pnames, aids, aks_2, pkinds, gs, {}))
                                                                                                                )
                                                                                                        )(head(c_ar), tail(c_ar))
                                                                                                    )
                                                                                            )((
                                                                                                    xan_utd_kind(res_k)
                                                                                                    if ((al_truthy(in_contract) and (not al_truthy(xan_values_kind_p(res_k)))) or
                                                                                                        (al_truthy(bool_nt_id) and (not al_truthy(xan_values_kind_p(res_k)))))
                                                                                                    else res_k
                                                                                                ))
                                                                                    )((
                                                                                            xan_vc_bool_nt_id_body_p(al_at(xan_ge_fnmap(genv).get(fname), 9))
                                                                                            if (fname in xan_ge_fnmap(genv))
                                                                                            else None
                                                                                        ))
                                                                            )(al_eq(xan_st_mode(st0), sym("off")))
                                                                    )(xan_unwrap_single_val(xan_mark_poly_ret_kind(al_at(sig, 10), raw_ret_k, al_at(sig, 8))))
                                                            )((
                                                                    al_bool((not al_truthy(xan_sig_ret_bare_tparam_p(sig)))) and
                                                                    al_bool((not al_truthy(xan_values_kind_p(formal_ret_k))))
                                                                ))
                                                    )(xan_sig_param_guards(sig))
                                            )((
                                                    (
                                                        lambda dc:
                                                            (
                                                                lambda otctx:
                                                                    (
                                                                        lambda ntctx:
                                                                            xan_ge_with_inline(genv, xan_ge_idepth(genv), ntctx)
                                                                    )([
                                                                            al_at(otctx, 0),
                                                                            al_at(otctx, 1),
                                                                            inst_tp_bind,
                                                                            xan_mod_bind_syms(al_at(dc, 10), {}),
                                                                            xan_mod_bind_syms(al_at(dc, 11), {})
                                                                        ])
                                                            )(xan_ge_tctx(genv))
                                                    )(xan_ge_fnmap(genv).get(fname))
                                                    if (fname in xan_ge_fnmap(genv))
                                                    else xan_ge_with_scope(genv, xan_ge_idepth(genv), inst_tp_bind)
                                                ))
                                    )(al_at(inst, 2))
                            )(xan_unwrap_single_val(raw_ret_k))
                    )(al_at(inst, 1))
            )(al_at(inst, 0))
        )

# Allocate fresh symbolic variables for a function's or lambda's parameters with per-param runtime-guard flags;
# unguarded (bare lambda) and bool/(? bool) parameters are bound as unvalidated (utd) without fix61/tuple assumptions.
def xan_vc_alloc_params_g(pnames, pkinds, pguards, idx, st, env, pids, adt_ps, bound_i64_p):
    if (pnames is None):
        return [st, env, reverse(pids), reverse(adt_ps)]
    else:
        pn = head(pnames)
        pk = head(pkinds)
        pg = (head(pguards) if pairp(pguards) else True)
        next_pgs = (tail(pguards) if pairp(pguards) else None)
        ar = xan_st_alloc_fresh(st, [sym("var"), str(pn), xan_t12_term_kind_view(xan_strip_utd(pk))])
        vid = head(ar)
        s1 = (xan_st_assume_range(tail(ar), vid, xan_fx_min(), xan_fx_max()) if (al_truthy(pg) and al_truthy(bound_i64_p) and al_eq(pk, sym("int"))) else (xan_st_assume_tuple_len(tail(ar), vid, pk) if (al_truthy(pg) and al_truthy(xan_tuple_kind_p(pk))) else tail(ar)))
        bk = (xan_utd_kind(pk) if (not al_truthy(pg)) else (xan_utd_kind(pk) if (al_truthy(xan_bool_or_opt_bool_p(pk)) or al_truthy(xan_kind_has_any_p(pk))) else pk))
        nadt = (
            cons(cons(idx, vid), adt_ps)
            if (al_truthy(pg) and pairp(pk) and al_eq(head(pk), sym("data")))
            else adt_ps
        )
        return xan_vc_alloc_params_g(tail(pnames), tail(pkinds), next_pgs, al_wrap((idx + 1)), s1, map_put(env, pn, cons(vid, bk)), cons(vid, pids), nadt, bound_i64_p)

# Allocate fresh symbolic variables for a function's parameters, assuming fix61 bounds on i64 and exact vlen on tuples;
# `bool` and `(? bool)` parameters are never canonicalized at entry, so they are bound as unvalidated (V-04/H2).
def xan_vc_alloc_params(pnames, pkinds, idx, st, env, pids, adt_ps, bound_i64_p):
    return xan_vc_alloc_params_g(pnames, pkinds, None, idx, st, env, pids, adt_ps, bound_i64_p)

# Discharge return compatibility and fix61 bounds across all slots of a multi-value (values T1 ... TN) return.
# Only guarded lambda `-> (values ...)` may promote `(utd . int)` via its runtime slot guard (a logged or justified 'fix
# trap event; any other checked slot's guard on an unvalidated value is a trap event too); unguarded
# `def -> (values ...)` rejects unvalidated slots.
def xan_vc_check_values_ret_ranges(aids, aks, rks, guarded_ret_p, st, nm):
    if ((aids is None) and (rks is None)):
        return cons(True, st)
    elif ((aids is None) or (rks is None)):
        return cons(None, ("Return values arity mismatch in " + nm))
    else:
        aid = head(aids)
        ak = head(aks)
        rk = head(rks)
        if (not al_truthy(xan_kind_guard_compat_p(ak, rk, None))):
            return cons(
                None,
                ("Return values slot type mismatch in " + nm + ": expected " + str(rk) + ", got " + str(ak))
            )
        elif (al_truthy(xan_kind_opt_or_union_has_int_p(rk)) and al_truthy(xan_utd_p(ak))):
            return cons(None, ("Unvalidated value cannot be returned as " + str(rk) + " in " + nm))
        elif ((guarded_ret_p is None) and al_truthy(xan_utd_p(ak))):
            return cons(None, ("Unvalidated value cannot be returned in unguarded (values ...) slot in " + nm))
        else:
            return xan_let_ok(
                (s1(
                    (xan_let_ok(
                        (se(xan_st_event(st, sym("fix"), [aid])))(),
                        cons(True, xan_st_assume_range(se, aid, xan_fx_min(), xan_fx_max()))
                    ) if (al_truthy(guarded_ret_p) and al_eq(rk, sym("int")) and al_truthy(xan_utd_p(ak))) else (xan_st_event(st, xan_ev_guard_kind(rk), [aid]) if (al_truthy(guarded_ret_p) and
                        al_truthy(xan_utd_p(ak)) and
                        (not al_eq(rk, sym("any"))) and
                        (not al_truthy(xan_bool_or_opt_bool_p(rk)))) else (xan_vc_prove_range(st, aid, xan_fx_min(), xan_fx_max(), ("return values i64 fix61 in " + nm)) if (al_eq(ak, sym("int")) and
                        (al_eq(rk, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(rk)))) else cons(True, st))))
                ))(),
                xan_vc_check_values_ret_ranges(tail(aids), tail(aks), tail(rks), guarded_ret_p, s1, nm)
            )

# Check return type, fix61 return bounds and ensures on every exit branch; rejects ensures on multi-value returns.
def xan_vc_check_ensures_on_brs(brs, ret_k, ens, base_env, genv, nm, allow_bool_id, vc_acc, cert_acc):
    if (brs is None):
        return cons(True, cons(vc_acc, cert_acc))
    else:
        b = head(brs)
        rid = al_at(b, 0)
        rk = al_at(b, 1)
        st = al_at(b, 2)
        eff_ret = xan_unwrap_single_val(ret_k)
        guarded_ret_p = al_bool((not al_truthy(xan_values_kind_p(ret_k))))
        return xan_let_ok(
            (c_rr(xan_t18_check_container_ret(rid, rk, ret_k, st, genv, str(nm))))(st_r(xan_vc_check_ret_value_ex(rid, tail(c_rr), ret_k, guarded_ret_p, allow_bool_id, head(c_rr), str(nm)))),
            (xan_vc_check_ensures_on_brs(tail(brs), ret_k, ens, base_env, genv, nm, allow_bool_id, al_wrap((vc_acc + al_at(st_r, 6))), al_wrap((cert_acc + al_at(st_r, 7)))) if (ens is None) else (cons(
                None,
                ("Verification error in " + str(nm) + ": ensures is not supported on multi-value (values ...) return")
            ) if al_truthy(xan_multi_values_kind_p(eff_ret)) else (
                lambda res_env_k:
                    (
                        lambda eenv:
                            xan_let_ok(
                                (sf(xan_vc_prove_preds_on_st(ens, eenv, xan_st_ev_off(st_r), genv, ("ensures in " + str(nm)))))(),
                                xan_vc_check_ensures_on_brs(tail(brs), ret_k, ens, base_env, genv, nm, allow_bool_id, al_wrap((vc_acc + al_at(sf, 6))), al_wrap((cert_acc + al_at(sf, 7))))
                            )
                    )(map_put(base_env, sym("result"), cons(rid, res_env_k)))
            )((rk if (al_truthy(xan_opt_kind_p(eff_ret)) and
                    (al_eq(rk, sym("null")) or al_truthy(xan_nonnull_validated_kind_p(rk)))) else (rk if (al_truthy(xan_union_kind_p(eff_ret)) and (not al_truthy(xan_utd_p(rk)))) else eff_ret)))))
        )

# Progressively assume requires predicates across (env . state) pairs while narrowing non-null (? T) vars.
def xan_vc_assume_preds_ests(preds, ests, genv):
    if (preds is None):
        return cons(True, ests)
    else:
        return xan_let_ok(
            (r(xan_vc_cond_map_ests(head(preds), ests, genv, None, None)))(),
            xan_vc_assume_preds_ests(tail(preds), head(r), genv)
        )

# Evaluate a function's own `requires` clauses as a contract (mode 'off: no guard is assumed and no trap event is
# logged, since compiled code never runs them), then reset every resulting (env . state) pair to an empty trap-event log
# in normal mode, so the body (or each --equiv-orig pass) starts from the facts alone and never from a requires event.
def xan_vc_assume_requires_ests(reqs, env0, st, genv):
    return xan_let_ok(
        (ests(xan_vc_assume_preds_ests(reqs, [cons(env0, xan_st_ev_off(st))], genv)))(),
        cons(True, xan_st_ev_reset_ests(ests, None))
    )

# Verify a single typed defun -> (cons t (vec has-spec vc-cnt cert-cnt)) | (cons nil err)
def xan_vc_verify_typed_defun(d, sig, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap):
    nm = al_at(d, 0)
    pnames = al_at(sig, 0)
    pkinds = al_at(sig, 1)
    ret_k = al_at(sig, 2)
    reqs = al_at(sig, 3)
    ens = al_at(sig, 4)
    decs = al_at(sig, 5)
    is_rec = al_at(sig, 6)
    in_mut = al_at(sig, 7)
    fn_tps = al_at(d, 10)
    fn_eps = al_at(d, 11)
    bnd = xan_mod_bind_syms(pnames, {})
    ebnd = map_put(bnd, sym("result"), True)
    c_calls = xan_collect_calls_list(
        reqs,
        fnmap,
        bnd,
        xan_collect_calls_list(ens, fnmap, ebnd, xan_collect_calls_list(decs, fnmap, bnd, None))
    )
    if (al_truthy(is_rec) and al_truthy(in_mut)):
        return cons(
            None,
            ("Verification error in " + str(nm) + ": mutually recursive typed function is not supported")
        )
    elif (al_truthy(is_rec) and (decs is None) and (not al_truthy(xan_has_adt_kind_p(pkinds)))):
        return cons(
            None,
            ("Verification error in " + str(nm) + ": recursive typed function requires (decreases ...) or ADT structural param")
        )
    elif al_truthy(member(nm, c_calls)):
        return cons(
            None,
            ("Verification error in " + str(nm) + ": function cannot call itself (or mutual cycle) inside requires/ensures/decreases")
        )
    else:
        st0 = xan_st_init()
        pv = xan_vc_alloc_params(pnames, pkinds, 0, st0, {}, None, None, True)
        st1 = al_at(pv, 0)
        env0 = al_at(pv, 1)
        pids = al_at(pv, 2)
        adt_ps = al_at(pv, 3)
        tp_bind = (None if (fn_tps is None) else xan_bind_fn_tparams(fn_tps, {}))
        tctx = [tmap, norm_amap, tp_bind, xan_mod_bind_syms(fn_tps, {}), xan_mod_bind_syms(fn_eps, {})]
        g_ct = [smap, dmap, vmap, fnmap, tsigs, cg, None, pids, None, adt_ps, 0, sopmap, tctx]
        g0 = [smap, dmap, vmap, fnmap, tsigs, cg, nm, pids, None, adt_ps, 0, sopmap, tctx]
        return xan_let_ok(
            (req_ests(xan_vc_assume_requires_ests(reqs, env0, st1, g_ct)))(),
            (
                cons(
                    None,
                    ("Verification error in " + str(nm) + ": requires precondition is unsatisfiable (vacuous contract rejected)")
                )
                if (req_ests is None)
                else xan_vc_verify_defun_on_req_sts(d, sig, req_ests, g0, g_ct, decs, ens, ret_k, 0, 0)
            )
        )

# Return true if any parameter kind in a list is an ADT ('data) eligible for structural recursion.
def xan_has_adt_kind_p(ks):
    if (ks is None):
        return None
    elif (pairp(head(ks)) and al_eq(head(head(ks)), sym("data"))):
        return True
    else:
        return xan_has_adt_kind_p(tail(ks))

# Evaluate entry decreases measures, symbolically run a defun body, and prove ensures over each requires branch.
def xan_vc_verify_defun_on_req_sts(d, sig, req_ests, g0, g_ct, decs, ens, ret_k, vc_acc, cert_acc):
    if (req_ests is None):
        return cons(
            True,
            [
                (
                    al_bool((not (al_at(sig, 3) is None))) or
                    (al_bool((not (ens is None))) or al_bool((not (decs is None))))
                ),
                vc_acc,
                cert_acc
            ]
        )
    else:
        nm = al_at(d, 0)
        es = head(req_ests)
        env0 = head(es)
        st = tail(es)
        return xan_let_ok(
            (mr(
                (
                    xan_vc_eval_measures(decs, env0, xan_st_ev_off(st), g_ct, None)
                    if (not (decs is None))
                    else cons(True, cons(None, st))
                )
            ))(
                st_m0(
                    (
                        cons(True, tail(mr))
                        if (decs is None)
                        else xan_vc_prove_entry_measures(decs, env0, tail(mr), g_ct, nm)
                    )
                ),
                st_m(cons(True, xan_st_ev_restore(st_m0, st)))
            ),
            (
                lambda cur_decs:
                    (
                        lambda g1:
                            xan_let_ok(
                                (br(xan_vc_eval_progn(al_at(d, 9), env0, st_m, g1, ret_k)))(er(xan_vc_check_ensures_on_brs(br, ret_k, ens, env0, g_ct, nm, xan_vc_bool_nt_id_body_p(al_at(d, 9)), 0, 0))),
                                xan_vc_verify_defun_on_req_sts(d, sig, tail(req_ests), g0, g_ct, decs, ens, ret_k, al_wrap((vc_acc + head(er))), al_wrap((cert_acc + tail(er))))
                            )
                    )([
                            al_at(g0, 0),
                            al_at(g0, 1),
                            al_at(g0, 2),
                            al_at(g0, 3),
                            al_at(g0, 4),
                            al_at(g0, 5),
                            al_at(g0, 6),
                            al_at(g0, 7),
                            cur_decs,
                            al_at(g0, 9),
                            0,
                            al_at(g0, 11),
                            al_at(g0, 12)
                        ])
            )(head(mr))
        )

# Safety check for untyped pure functions (strict fail-closed whitelist: rejects trapping ops,
# unproved arithmetic/vec/fx ops, bare nullary ADTs, non-values bind, non-exhaustive match,
# recursion, and calls to typed/contracted functions)
# Remove shadowed variable names from the untyped safety checker's constant-vector environment.
def xan_del_syms(syms, env):
    if (syms is None):
        return env
    else:
        return xan_del_syms(tail(syms), map_del(env, head(syms)))

# Recognize a constant (f64 <number>) literal form in the untyped safety checker.
def xan_untyped_f64_lit_p(e):
    return (
        (
            (
                al_eq(head(e), sym("f64")) and
                (al_bool(al_num_eq(xan_proper_list_len(tail(e)), 1)) and numberp(head(tail(e))))
            )
            if al_truthy(xan_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Verify a compile-time constant vector element satisfies its typed-vector domain in untyped code.
def xan_untyped_elem_const_ok_p(vt, e):
    if al_eq(vt, sym("u8vec")):
        return (numberp(e) and (al_bool((e >= 0)) and al_bool((e <= 255))))
    elif al_eq(vt, sym("i32vec")):
        return (numberp(e) and (al_bool((e >= xan_i32_min())) and al_bool((e <= xan_i32_max()))))
    elif al_eq(vt, sym("i64vec")):
        return (numberp(e) and (al_bool((e >= xan_i64_raw_min())) and al_bool((e <= xan_i64_raw_max()))))
    elif (al_eq(vt, sym("f32vec")) or al_eq(vt, sym("f64vec"))):
        return (True if numberp(e) else xan_untyped_f64_lit_p(e))
    else:
        return None

# Verify every constant element in a literal list fits its target typed-vector domain.
def xan_untyped_elem_list_ok_p(vt, xs):
    if (xs is None):
        return True
    elif al_truthy(xan_untyped_elem_const_ok_p(vt, head(xs))):
        return xan_untyped_elem_list_ok_p(vt, tail(xs))
    else:
        return None

# Return true if a literal is an integer within signed 61-bit fixnum bounds.
def xan_untyped_is_fx_lit(x):
    return (numberp(x) and (al_bool((x >= xan_fx_min())) and al_bool((x <= xan_fx_max()))))

# Check that every argument in a list is a provably safe integer-constant expression.
def xan_untyped_int_const_list_p(xs):
    if (xs is None):
        return True
    elif al_truthy(xan_untyped_int_const_expr_p(head(xs))):
        return xan_untyped_int_const_list_p(tail(xs))
    else:
        return None

# Check that an untyped arithmetic expression consists solely of integer constants with non-zero divisors.
def xan_untyped_int_const_expr_p(e):
    if numberp(e):
        return True
    elif (pairp(e) and al_truthy(xan_proper_list_p(e)) and symbolp(head(e))):
        hd = head(e)
        args = tail(e)
        alen = xan_proper_list_len(tail(e))
        if ((al_eq(hd, sym("+")) or al_eq(hd, sym("*"))) and (alen >= 2)):
            return xan_untyped_int_const_list_p(args)
        elif (al_eq(hd, sym("-")) and (al_num_eq(alen, 1) or al_num_eq(alen, 2))):
            return xan_untyped_int_const_list_p(args)
        elif ((al_eq(hd, sym("/")) or al_eq(hd, sym("mod"))) and
            al_num_eq(alen, 2) and
            numberp(nth(1, args)) and
            (not al_num_eq(nth(1, args), 0))):
            return xan_untyped_int_const_expr_p(nth(0, args))
        else:
            return None
    else:
        return None

# Verify that a fixnum operation in untyped code operates on constant fixnums with no overflow or div-by-zero.
def xan_untyped_fx_const_ok_p(op, args):
    if (not al_num_eq(xan_proper_list_len(args), 2)):
        return None
    else:
        a = nth(0, args)
        b = nth(1, args)
        if (not (al_truthy(xan_untyped_is_fx_lit(a)) and al_truthy(xan_untyped_is_fx_lit(b)))):
            return None
        elif al_eq(op, sym("fx+")):
            return xan_untyped_is_fx_lit((a + b))
        elif al_eq(op, sym("fx-")):
            return xan_untyped_is_fx_lit((a - b))
        elif al_eq(op, sym("fx*")):
            return xan_untyped_is_fx_lit((a * b))
        elif al_eq(op, sym("fx/")):
            return (xan_untyped_is_fx_lit(al_div(a, b)) if (not al_num_eq(b, 0)) else None)
        elif al_eq(op, sym("fxmod")):
            return (xan_untyped_is_fx_lit((a % b)) if (not al_num_eq(b, 0)) else None)
        elif (al_eq(op, sym("fx<")) or
            al_eq(op, sym("fx<=")) or
            al_eq(op, sym("fx>")) or
            al_eq(op, sym("fx>=")) or
            al_eq(op, sym("fx=")) or
            al_eq(op, sym("fxand")) or
            al_eq(op, sym("fxor")) or
            al_eq(op, sym("fxxor"))):
            return True
        elif al_eq(op, sym("fxshl")):
            return (
                (xan_untyped_is_fx_lit((a * xan_pow2_loop(b, 1))) if (b <= 60) else None)
                if (b >= 0)
                else None
            )
        elif al_eq(op, sym("fxshr")):
            return (al_bool((b >= 0)) and al_bool((b <= 60)))
        else:
            return None

# Recognize any i64-vec-*, i32-vec-*, u8-vec-*, f32-vec-*, or f64-vec-* operator name.
def xan_is_typed_vec_op_p(hd):
    s = string_downcase(str(hd))
    return al_or(
        xan_str_starts_with_p(s, "i64-vec-"),
        lambda: al_or(
            xan_str_starts_with_p(s, "i32-vec-"),
            lambda: al_or(
                xan_str_starts_with_p(s, "u8-vec-"),
                lambda: al_or(xan_str_starts_with_p(s, "f32-vec-"), lambda: xan_str_starts_with_p(s, "f64-vec-"))
            )
        )
    )

# Returns (cons vec-kind len) or nil
def xan_untyped_const_vec_info(expr, env: dict[str, Any]):
    if symbolp(expr):
        return al_map_get_or(env, expr, None)
    elif (pairp(expr) and al_truthy(xan_proper_list_p(expr)) and symbolp(head(expr))):
        hd = head(expr)
        args = tail(expr)
        if ((al_eq(hd, sym("i64-vec-make")) or
                al_eq(hd, sym("i32-vec-make")) or
                al_eq(hd, sym("u8-vec-make")) or
                al_eq(hd, sym("f32-vec-make")) or
                al_eq(hd, sym("f64-vec-make"))) and
            al_num_eq(xan_proper_list_len(args), 2)):
            vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-make")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-make")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-make")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-make")) else sym("f64vec"))))))(hd)
            n = nth(0, args)
            v = nth(1, args)
            if (numberp(n) and
                (n >= 0) and
                (n <= xan_vc_vec_cap_for(vt)) and
                al_truthy(xan_untyped_elem_const_ok_p(vt, v))):
                return cons(vt, n)
            else:
                return None
        elif ((al_eq(hd, sym("i64-vec-set")) or
                al_eq(hd, sym("i32-vec-set")) or
                al_eq(hd, sym("u8-vec-set")) or
                al_eq(hd, sym("f32-vec-set")) or
                al_eq(hd, sym("f64-vec-set"))) and
            al_num_eq(xan_proper_list_len(args), 3)):
            want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-set")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-set")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-set")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-set")) else sym("f64vec"))))))(hd)
            vi = xan_untyped_const_vec_info(head(args), env)
            if ((not (vi is None)) and al_eq(head(vi), want)):
                return vi
            else:
                return None
        elif ((al_eq(hd, sym("i64-vec-from-list")) or
                al_eq(hd, sym("i32-vec-from-list")) or
                al_eq(hd, sym("u8-vec-from-list")) or
                al_eq(hd, sym("f32-vec-from-list")) or
                al_eq(hd, sym("f64-vec-from-list"))) and
            al_num_eq(xan_proper_list_len(args), 1)):
            vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-from-list")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-from-list")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-from-list")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-from-list")) else sym("f64vec"))))))(hd)
            a = head(args)
            els = (head(tail(a)) if (pairp(a) and al_eq(head(a), sym("quote")) and al_truthy(xan_proper_list_p(head(tail(a))))) else (tail(a) if (pairp(a) and al_eq(head(a), sym("list")) and al_truthy(xan_proper_list_p(tail(a)))) else sym("bad")))
            if ((not al_eq(els, sym("bad"))) and
                (xan_proper_list_len(els) <= xan_vc_vec_cap_for(vt)) and
                al_truthy(xan_untyped_elem_list_ok_p(vt, els))):
                return cons(vt, xan_proper_list_len(els))
            else:
                return None
        elif ((al_eq(hd, sym("i32-vec-add")) or
                al_eq(hd, sym("f32-vec-add")) or
                al_eq(hd, sym("f64-vec-add"))) and
            al_num_eq(xan_proper_list_len(args), 2)):
            want = (lambda __xar_k: (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-add")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-add")) else sym("f64vec"))))(hd)
            v1 = xan_untyped_const_vec_info(nth(0, args), env)
            v2 = xan_untyped_const_vec_info(nth(1, args), env)
            if ((not (v1 is None)) and
                (not (v2 is None)) and
                al_eq(head(v1), want) and
                al_eq(head(v2), want) and
                al_num_eq(tail(v1), tail(v2))):
                return v1
            else:
                return None
        elif ((al_eq(hd, sym("f32-vec-scale")) or al_eq(hd, sym("f64-vec-scale"))) and
            al_num_eq(xan_proper_list_len(args), 2)):
            want = (sym("f32vec") if al_eq(hd, sym("f32-vec-scale")) else sym("f64vec"))
            vi = xan_untyped_const_vec_info(nth(0, args), env)
            k = nth(1, args)
            if ((not (vi is None)) and al_eq(head(vi), want) and al_truthy(xan_untyped_f64_lit_p(k))):
                return vi
            else:
                return None
        else:
            return None
    else:
        return None

# Require untyped match expressions to include at least one unguarded irrefutable catch-all clause.
def xan_untyped_match_has_catchall_p(cls, vmap):
    if (cls is None):
        return None
    else:
        sr = xan_split_match_clause(head(cls))
        if (al_truthy(al_at(sr, 0)) and
            (not al_truthy(al_at(sr, 2))) and
            al_truthy(xan_pat_irrefutable_p(al_at(sr, 1), vmap))):
            return True
        else:
            return xan_untyped_match_has_catchall_p(tail(cls), vmap)

# Run the fail-closed untyped safety whitelist across a sequence of expressions.
def xan_untyped_safety_list(xs, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (xs is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (r(xan_untyped_safety_expr(head(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_list(tail(xs), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )

# Audit untyped let/let*/par-let bindings while tracking statically known constant-vector lengths.
def xan_untyped_safety_binds(bs, bvars, out_bvars, env, out_env, seq_p, tsigs, vmap, sopmap, fnmap, ctx):
    if (bs is None):
        return cons(True, cons(out_bvars, out_env))
    else:
        b = head(bs)
        lp = xan_let_lhs_parts(head(b))
        nm = head(lp)
        ty = tail(lp)
        rhs = head(tail(b))
        cur_bv = (out_bvars if al_truthy(seq_p) else bvars)
        cur_env = (out_env if al_truthy(seq_p) else env)
        return xan_let_ok(
            (r(xan_untyped_safety_expr(rhs, cur_bv, cur_env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            (
                lambda vi:
                    (
                        lambda want:
                            (
                                lambda got:
                                    (
                                        lambda nbv:
                                            (
                                                lambda nenv:
                                                    (
                                                        cons(None, ("Cannot verify typed let binding " + str(nm) + " in untyped " + ctx))
                                                        if (al_truthy(ty) and
                                                            (not (al_eq(want, sym("any")) or
                                                                (al_truthy(want) and al_truthy(got) and al_truthy(xan_kind_compat_p(got, want))))))
                                                        else xan_untyped_safety_binds(tail(bs), bvars, nbv, env, nenv, seq_p, tsigs, vmap, sopmap, fnmap, ctx)
                                                    )
                                            )((map_put(out_env, nm, vi) if (not (vi is None)) else map_del(out_env, nm)))
                                    )(map_put(out_bvars, nm, True))
                            )((head(vi) if (not (vi is None)) else (sym("str") if stringp(rhs) else (sym("bool") if ((rhs is None) or al_eq(rhs, True)) else (sym("int") if al_truthy(xan_untyped_int_const_expr_p(rhs)) else None)))))
                    )((xan_type_kind(ty, None, None, None) if al_truthy(ty) else None))
            )(xan_untyped_const_vec_info(rhs, cur_env))
        )

# Fail an untyped-function safety audit with a "Safety error in untyped <ctx>: <msg>" Result.
# local
def xan_us_fail(ctx, msg):
    return cons(None, ("Safety error in untyped " + ctx + ": " + msg))

# Strict fail-closed safety checker for untyped pure functions, rejecting trapping ops, recursion, and typed-callee calls.
def xan_untyped_safety_expr(expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (numberp(expr) or stringp(expr) or (expr is None) or al_eq(expr, True) or vecp(expr)):
        return cons(True, None)
    elif symbolp(expr):
        if (expr in bvars):
            return cons(True, None)
        elif (expr in vmap):
            return xan_us_fail(ctx, ("nullary/ADT constructor '" + str(expr) + "' cannot be used bare in expression position"))
        else:
            return xan_us_fail(ctx, ("unbound or unverified symbol '" + str(expr) + "'"))
    elif (not pairp(expr)):
        return xan_us_fail(ctx, "unsupported literal value")
    elif (not al_truthy(xan_proper_list_p(expr))):
        return xan_us_fail(ctx, "improper list expression")
    else:
        hd = head(expr)
        args = tail(expr)
        alen = xan_proper_list_len(args)
        if (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
            return cons(True, None)
        elif al_eq(hd, sym("__xan_float")):
            return xan_us_fail(ctx, "unsupported float literal syntax in Alien")
        elif (al_eq(hd, sym("let")) or al_eq(hd, sym("par-let")) or al_eq(hd, sym("let*"))):
            return xan_let_ok(
                (br(xan_untyped_safety_binds(head(args), bvars, bvars, env, env, al_eq(hd, sym("let*")), tsigs, vmap, sopmap, fnmap, ctx)))(),
                xan_untyped_safety_list(tail(args), head(br), tail(br), tsigs, vmap, sopmap, fnmap, ctx)
            )
        elif (al_eq(hd, sym("bind")) or al_eq(hd, sym("mv-let"))):
            raw_vars = head(args)
            prod = head(tail(args))
            body = tail(tail(args))
            return xan_let_ok(
                (bv(xan_parse_bind_specs(raw_vars, (str(hd) + " in " + ctx))))(),
                (xan_us_fail(ctx, ("typed " + str(hd) + " binders require type annotations on enclosing function")) if al_truthy(al_at(bv, 2)) else (xan_us_fail(ctx, (str(hd) + " requires (values ...) producer with matching arity")) if (not (pairp(prod) and
                    al_eq(head(prod), sym("values")) and
                    al_truthy(xan_proper_list_p(prod)) and
                    al_num_eq(xan_proper_list_len(al_at(bv, 0)), xan_proper_list_len(tail(prod))))) else xan_let_ok(
                    (pr(xan_untyped_safety_list(tail(prod), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
                    xan_untyped_safety_list(body, xan_mod_bind_syms(al_at(bv, 0), bvars), xan_del_syms(al_at(bv, 0), env), tsigs, vmap, sopmap, fnmap, ctx)
                )))
            )
        elif (al_eq(hd, sym("if")) and (al_num_eq(alen, 2) or al_num_eq(alen, 3))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif ((al_eq(hd, sym("progn")) or al_eq(hd, sym("with-arena"))) and (alen >= 1)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif (al_eq(hd, sym("and")) or al_eq(hd, sym("or"))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif (al_eq(hd, sym("not")) and al_num_eq(alen, 1)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif al_eq(hd, sym("cond")):
            return xan_untyped_safety_cond(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif (al_eq(hd, sym("case")) and (alen >= 2)):
            return xan_let_ok(
                (ccr(xan_case_validate_clauses(tail(args), None, None)))(sr(xan_untyped_safety_expr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx))),
                xan_untyped_safety_case(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            )
        elif (al_eq(hd, sym("match")) and (alen >= 2)):
            if (not al_truthy(xan_untyped_match_has_catchall_p(tail(args), vmap))):
                return xan_us_fail(ctx, "match requires an unconditional wildcard/variable catch-all clause")
            else:
                return xan_let_ok(
                    (sr(xan_untyped_safety_expr(head(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
                    xan_untyped_safety_match(tail(args), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
                )
        elif (hd in tsigs):
            sig = tsigs.get(hd)
            if ((al_at(sig, 0) is None) and
                (al_at(sig, 3) is None) and
                (al_at(sig, 8) is None) and
                al_num_eq(alen, 0)):
                return cons(True, None)
            else:
                return xan_us_fail(ctx, ("cannot call typed/contracted function '" + str(hd) + "' from untyped function (add type annotations to caller)"))
        elif ((al_eq(hd, sym("null")) or
                al_eq(hd, sym("pairp")) or
                al_eq(hd, sym("numberp")) or
                al_eq(hd, sym("fixnump")) or
                al_eq(hd, sym("stringp")) or
                al_eq(hd, sym("symbolp")) or
                al_eq(hd, sym("vecp")) or
                al_eq(hd, sym("pvecp")) or
                al_eq(hd, sym("mapp")) or
                al_eq(hd, sym("pidp")) or
                al_eq(hd, sym("f64p")) or
                al_eq(hd, sym("slicep")) or
                al_eq(hd, sym("strbufp")) or
                al_eq(hd, sym("ext-bytes-p")) or
                al_eq(hd, sym("mut-bytes-p")) or
                al_eq(hd, sym("functionp")) or
                al_eq(hd, sym("i64-vecp")) or
                al_eq(hd, sym("f64-vecp")) or
                al_eq(hd, sym("f32-vecp")) or
                al_eq(hd, sym("i32-vecp")) or
                al_eq(hd, sym("u8-vecp")) or
                al_eq(hd, sym("str"))) and
            al_num_eq(alen, 1)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif ((al_eq(hd, sym("equal")) or al_eq(hd, sym("cons"))) and al_num_eq(alen, 2)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif (al_eq(hd, sym("list")) or al_eq(hd, sym("vec"))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif (al_eq(hd, sym("map")) and al_num_eq((alen % 2), 0)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        elif ((al_eq(hd, sym("make-map")) or al_eq(hd, sym("pvec-empty"))) and al_num_eq(alen, 0)):
            return cons(True, None)
        elif (al_eq(hd, sym("f64")) and al_num_eq(alen, 1) and numberp(head(args))):
            return cons(True, None)
        elif (al_eq(hd, sym("fx+")) or
            al_eq(hd, sym("fx-")) or
            al_eq(hd, sym("fx*")) or
            al_eq(hd, sym("fx/")) or
            al_eq(hd, sym("fxmod")) or
            al_eq(hd, sym("fx<")) or
            al_eq(hd, sym("fx<=")) or
            al_eq(hd, sym("fx>")) or
            al_eq(hd, sym("fx>=")) or
            al_eq(hd, sym("fx=")) or
            al_eq(hd, sym("fxand")) or
            al_eq(hd, sym("fxor")) or
            al_eq(hd, sym("fxxor")) or
            al_eq(hd, sym("fxshl")) or
            al_eq(hd, sym("fxshr"))):
            if al_truthy(xan_untyped_fx_const_ok_p(hd, args)):
                return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            else:
                return xan_us_fail(ctx, ("unprovable fixnum bounds/overflow in (" + str(hd) + " ...)"))
        elif (al_eq(hd, sym("+")) or
            al_eq(hd, sym("-")) or
            al_eq(hd, sym("*")) or
            al_eq(hd, sym("/")) or
            al_eq(hd, sym("mod"))):
            if al_truthy(xan_untyped_int_const_expr_p(expr)):
                return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            else:
                return xan_us_fail(ctx, ("unprovable integer operands/divisor in (" + str(hd) + " ...)"))
        elif (al_eq(hd, sym("<")) or
            al_eq(hd, sym("<=")) or
            al_eq(hd, sym(">")) or
            al_eq(hd, sym(">=")) or
            al_eq(hd, sym("="))):
            if (al_num_eq(alen, 2) and al_truthy(xan_untyped_int_const_list_p(args))):
                return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            else:
                return xan_us_fail(ctx, ("unprovable integer comparison in (" + str(hd) + " ...)"))
        elif (al_eq(hd, sym("eq")) and al_num_eq(alen, 2)):
            a = nth(0, args)
            b = nth(1, args)
            if ((pairp(a) and al_eq(head(a), sym("quote")) and symbolp(head(tail(a)))) or
                (pairp(b) and al_eq(head(b), sym("quote")) and symbolp(head(tail(b)))) or
                (a is None) or
                (b is None) or
                al_eq(a, True) or
                al_eq(b, True) or
                al_truthy(xan_untyped_is_fx_lit(a)) or
                al_truthy(xan_untyped_is_fx_lit(b))):
                return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
            else:
                return xan_us_fail(ctx, "eq on potentially heap/bigint values")
        else:
            return xan_untyped_safety_ops(hd, args, alen, expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)

# Untyped safety audit of typed vector ops (constant caps, kinds and bounds) and arity-checked untyped user calls,
# failing closed on every other unverified or potentially trapping op.
def xan_untyped_safety_ops(hd, args, alen, expr, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (al_eq(hd, sym("i64-vec-make")) or
        al_eq(hd, sym("i32-vec-make")) or
        al_eq(hd, sym("u8-vec-make")) or
        al_eq(hd, sym("f32-vec-make")) or
        al_eq(hd, sym("f64-vec-make"))):
        vt = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-make")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-make")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-make")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-make")) else sym("f64vec"))))))(hd)
        if (al_num_eq(alen, 2) and
            numberp(nth(0, args)) and
            (nth(0, args) >= 0) and
            (nth(0, args) <= xan_vc_vec_cap_for(vt)) and
            al_truthy(xan_untyped_elem_const_ok_p(vt, nth(1, args)))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable cap/element domain in " + str(hd)))
    elif (al_eq(hd, sym("i64-vec-from-list")) or
        al_eq(hd, sym("i32-vec-from-list")) or
        al_eq(hd, sym("u8-vec-from-list")) or
        al_eq(hd, sym("f32-vec-from-list")) or
        al_eq(hd, sym("f64-vec-from-list"))):
        if (not (xan_untyped_const_vec_info(expr, env) is None)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable literal list/domain in " + str(hd)))
    elif (al_eq(hd, sym("i64-vec-len")) or
        al_eq(hd, sym("i32-vec-len")) or
        al_eq(hd, sym("u8-vec-len")) or
        al_eq(hd, sym("f32-vec-len")) or
        al_eq(hd, sym("f64-vec-len")) or
        al_eq(hd, sym("i64-vec-sum")) or
        al_eq(hd, sym("i32-vec-sum")) or
        al_eq(hd, sym("u8-vec-sum")) or
        al_eq(hd, sym("f32-vec-sum")) or
        al_eq(hd, sym("f64-vec-sum"))):
        want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-len")) or al_equal(__xar_k, sym("i64-vec-sum")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-len")) or al_equal(__xar_k, sym("i32-vec-sum")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-len")) or al_equal(__xar_k, sym("u8-vec-sum")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-len")) or al_equal(__xar_k, sym("f32-vec-sum")) else sym("f64vec"))))))(hd)
        vi = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 1) else None)
        if ((not (vi is None)) and al_eq(head(vi), want)):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable vector type in " + str(hd)))
    elif (al_eq(hd, sym("i64-vec-ref")) or
        al_eq(hd, sym("i32-vec-ref")) or
        al_eq(hd, sym("u8-vec-ref")) or
        al_eq(hd, sym("f32-vec-ref")) or
        al_eq(hd, sym("f64-vec-ref"))):
        want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-ref")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-ref")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-ref")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-ref")) else sym("f64vec"))))))(hd)
        vi = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 2) else None)
        idx = (nth(1, args) if al_num_eq(alen, 2) else None)
        if ((not (vi is None)) and
            al_eq(head(vi), want) and
            numberp(idx) and
            (idx >= 0) and
            (idx < tail(vi))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable kind/bounds in " + str(hd)))
    elif (al_eq(hd, sym("i64-vec-set")) or
        al_eq(hd, sym("i32-vec-set")) or
        al_eq(hd, sym("u8-vec-set")) or
        al_eq(hd, sym("f32-vec-set")) or
        al_eq(hd, sym("f64-vec-set"))):
        want = (lambda __xar_k: (sym("i64vec") if al_equal(__xar_k, sym("i64-vec-set")) else (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-set")) else (sym("u8vec") if al_equal(__xar_k, sym("u8-vec-set")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-set")) else sym("f64vec"))))))(hd)
        vi = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 3) else None)
        idx = (nth(1, args) if al_num_eq(alen, 3) else None)
        val = (nth(2, args) if al_num_eq(alen, 3) else None)
        if ((not (vi is None)) and
            al_eq(head(vi), want) and
            numberp(idx) and
            (idx >= 0) and
            (idx < tail(vi)) and
            al_truthy(xan_untyped_elem_const_ok_p(want, val))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable kind/bounds/domain in " + str(hd)))
    elif (al_eq(hd, sym("i32-vec-add")) or
        al_eq(hd, sym("f32-vec-add")) or
        al_eq(hd, sym("f64-vec-add")) or
        al_eq(hd, sym("i32-vec-dot")) or
        al_eq(hd, sym("f32-vec-dot")) or
        al_eq(hd, sym("f64-vec-dot"))):
        want = (lambda __xar_k: (sym("i32vec") if al_equal(__xar_k, sym("i32-vec-add")) or al_equal(__xar_k, sym("i32-vec-dot")) else (sym("f32vec") if al_equal(__xar_k, sym("f32-vec-add")) or al_equal(__xar_k, sym("f32-vec-dot")) else sym("f64vec"))))(hd)
        v1 = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 2) else None)
        v2 = (xan_untyped_const_vec_info(nth(1, args), env) if al_num_eq(alen, 2) else None)
        if ((not (v1 is None)) and
            (not (v2 is None)) and
            al_eq(head(v1), want) and
            al_eq(head(v2), want) and
            al_num_eq(tail(v1), tail(v2))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable kind/equal lengths in " + str(hd)))
    elif (al_eq(hd, sym("f32-vec-scale")) or al_eq(hd, sym("f64-vec-scale"))):
        want = (sym("f32vec") if al_eq(hd, sym("f32-vec-scale")) else sym("f64vec"))
        vi = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 2) else None)
        k = (nth(1, args) if al_num_eq(alen, 2) else None)
        if ((not (vi is None)) and al_eq(head(vi), want) and al_truthy(xan_untyped_f64_lit_p(k))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, ("unprovable kind/float scalar in " + str(hd)))
    elif al_eq(hd, sym("u8-vec-find")):
        vi = (xan_untyped_const_vec_info(nth(0, args), env) if al_num_eq(alen, 3) else None)
        b = (nth(1, args) if al_num_eq(alen, 3) else None)
        s = (nth(2, args) if al_num_eq(alen, 3) else None)
        if ((not (vi is None)) and
            al_eq(head(vi), sym("u8vec")) and
            numberp(b) and
            (b >= 0) and
            (b <= 255) and
            numberp(s) and
            (s >= 0) and
            (s <= tail(vi))):
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        else:
            return xan_us_fail(ctx, "unprovable kind/bounds in u8-vec-find")
    elif al_truthy(xan_is_typed_vec_op_p(hd)):
        return xan_us_fail(ctx, ("unverified typed vector op " + str(hd)))
    elif ((hd in fnmap) and (not (hd in tsigs)) and (not (hd in sopmap)) and (not (hd in vmap))):
        fd = fnmap.get(hd)
        want_n = xan_proper_list_len(al_at(fd, 1))
        if al_truthy(al_at(fd, 12)):
            return xan_us_fail(ctx, ("cannot call variadic &rest function " + str(hd)))
        elif (not al_num_eq(alen, want_n)):
            return xan_us_fail(ctx, ("arity mismatch calling " + str(hd)))
        else:
            return xan_untyped_safety_list(args, bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
    else:
        return xan_us_fail(ctx, ("unverified or potentially trapping op (" + str(hd) + " ...) requires type annotations"))

# Audit all cond clauses under the untyped safety whitelist.
def xan_untyped_safety_cond(cls, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (r(xan_untyped_safety_list(head(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_cond(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )

# Audit all case branch bodies under the untyped safety whitelist.
def xan_untyped_safety_case(cls, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        return xan_let_ok(
            (r(xan_untyped_safety_list(tail(head(cls)), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)))(),
            xan_untyped_safety_case(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )

# Audit match :when guards and bodies under the untyped safety whitelist while tracking shadowed pattern variables.
def xan_untyped_safety_match(cls, bvars, env, tsigs, vmap, sopmap, fnmap, ctx):
    if (cls is None):
        return cons(True, None)
    else:
        sr = xan_split_match_clause(head(cls))
        pvars = xan_pat_var_list(al_at(sr, 1), vmap, None)
        bv1 = xan_mod_bind_syms(pvars, bvars)
        env1 = xan_del_syms(pvars, env)
        return xan_let_ok(
            (gr(
                (
                    xan_untyped_safety_expr(al_at(sr, 3), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx)
                    if al_truthy(al_at(sr, 2))
                    else cons(True, None)
                )
            ))(br(xan_untyped_safety_list(al_at(sr, 4), bv1, env1, tsigs, vmap, sopmap, fnmap, ctx))),
            xan_untyped_safety_match(tail(cls), bvars, env, tsigs, vmap, sopmap, fnmap, ctx)
        )

# Verify a law / bidi-law / verify-theorem
def xan_vc_verify_law(law_form, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap):
    lnm = nth(1, law_form)
    lvars = nth(2, law_form)
    lhs = nth(3, law_form)
    rhs = nth(4, law_form)
    if al_truthy(xan_k_check_poly_law(lvars, lhs, rhs)):
        return cons(True, cons(1, 1))
    else:
        pkinds = xan_repeat_kind(xan_proper_list_len(lvars), sym("int"), None)
        st0 = xan_st_init()
        pv = xan_vc_alloc_params(lvars, pkinds, 0, st0, {}, None, None, None)
        st1 = al_at(pv, 0)
        env0 = al_at(pv, 1)
        tctx = [tmap, norm_amap, None, {}, {}]
        g0 = [smap, dmap, vmap, fnmap, tsigs, cg, None, al_at(pv, 2), None, None, 0, sopmap, tctx]
        return xan_let_ok(
            (sf(xan_vc_prove_pred([sym("equal"), lhs, rhs], env0, xan_st_ev_off(st1), g0, ("law " + str(lnm)))))(),
            cons(True, cons(al_at(sf, 6), al_at(sf, 7)))
        )

# Build a list repeating a single semantic kind n times (for universally quantified law variables).
def xan_repeat_kind(n, k, acc):
    if (n <= 0):
        return acc
    else:
        return xan_repeat_kind(al_wrap((n - 1)), k, cons(k, acc))

# Return true if any element in a parameter-type list carries an explicit type annotation.
def xan_has_any_nonnull_p(xs):
    if (xs is None):
        return None
    elif (not (head(xs) is None)):
        return True
    else:
        return xan_has_any_nonnull_p(tail(xs))

# Bind a function's explicit type parameters to distinct opaque (tparam . sym) kinds for parametric verification.
def xan_bind_fn_tparams(tps, m):
    if (tps is None):
        return m
    else:
        return xan_bind_fn_tparams(tail(tps), map_put(m, head(tps), cons(sym("tparam"), head(tps))))

# Resolve every parameter type annotation in a typed signature under a type-parameter binding map.
def xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, acc):
    if (ptypes is None):
        return cons(True, reverse(acc))
    else:
        k = xan_type_kind(head(ptypes), smap, dmap, tp_bind)
        if (k is None):
            return cons(None, None)
        else:
            return xan_typed_param_kinds_in(tail(ptypes), smap, dmap, tp_bind, cons(k, acc))

# Build typed signatures table for all fully-typed pure defuns (reject partially-typed signatures and pure future types!)
# Build a typed signature vector for a defun; when allow-eff-p is true, also builds signatures for typed !e functions.
def xan_try_build_tsig_core(d, smap, dmap, recursion, allow_eff_p):
    nm = al_at(d, 0)
    pnames = al_at(d, 1)
    ptypes = al_at(d, 2)
    ret_ty = al_at(d, 3)
    cap_mode = al_at(d, 4)
    reqs = al_at(d, 6)
    ens = al_at(d, 7)
    decs = al_at(d, 8)
    fn_tps = al_at(d, 10)
    fn_eps = al_at(d, 11)
    has_c = (
        al_bool((not (reqs is None))) or
        (al_bool((not (ens is None))) or al_bool((not (decs is None))))
    )
    has_t = (
        True
        if (not (ret_ty is None))
        else al_or(
            xan_has_any_nonnull_p(ptypes),
            lambda: (al_bool((not (fn_tps is None))) or al_bool((not (fn_eps is None))))
        )
    )
    if (((not al_truthy(allow_eff_p)) and al_eq(cap_mode, sym("effect"))) or
        (not (al_truthy(has_c) or al_truthy(has_t)))):
        return cons(True, None)
    elif al_truthy(al_at(d, 12)):
        return cons(
            None,
            ("Verification error in " + str(nm) + ": variadic &rest function is not modeled in pure verification (fails closed)")
        )
    elif (((not (ret_ty is None)) and al_truthy(xan_type_mentions_future_p(ret_ty, smap, dmap, {}))) or
        al_truthy(xan_type_list_mentions_future_p(ptypes, smap, dmap, {}))):
        return cons(
            None,
            ("Verification error in " + str(nm) + ": future / (future T) is impure concurrency and fails closed in pure verification")
        )
    else:
        tp_bind = (None if (fn_tps is None) else xan_bind_fn_tparams(fn_tps, {}))
        ret_k = (None if (ret_ty is None) else xan_type_kind(ret_ty, smap, dmap, tp_bind))
        pkr = xan_typed_param_kinds_in(ptypes, smap, dmap, tp_bind, None)
        if ((ret_k is None) or (head(pkr) is None)):
            return cons(
                None,
                ("Verification error in " + str(nm) + ": cannot verify contract or partially-typed/unmodeled signature")
            )
        else:
            kind = recursion.get(nm)
            return cons(
                True,
                [
                    pnames,
                    tail(pkr),
                    ret_k,
                    reqs,
                    ens,
                    decs,
                    (al_eq(kind, sym("self")) or al_eq(kind, sym("mutual"))),
                    al_eq(kind, sym("mutual")),
                    fn_tps,
                    ptypes,
                    ret_ty
                ]
            )

# Build a typed signature vector for a pure defun, skipping effectful and untyped functions.
def xan_try_build_tsig(d, smap, dmap, recursion):
    return xan_try_build_tsig_core(d, smap, dmap, recursion, None)

# Build the verified typed-signature table for all fully-typed pure defuns, rejecting partially-typed signatures.
def xan_build_tsigs(defuns, smap, dmap, recursion, tsigs):
    if (defuns is None):
        return cons(True, tsigs)
    else:
        d = head(defuns)
        return xan_let_ok(
            (r(xan_try_build_tsig(d, smap, dmap, recursion)))(),
            (
                lambda tsigs1:
                    xan_build_tsigs(tail(defuns), smap, dmap, recursion, tsigs1)
            )((tsigs if (r is None) else map_put(tsigs, al_at(d, 0), r)))
        )

# Audit all pure defuns for purity, caps, hygiene, typed bind/lambda, and match exhaustiveness (and validate typed bind/lambda in effectful bodies).
def xan_audit_all_defuns(defuns, allowed, effects, dmap, smap, vmap, tmap, norm_amap):
    if (defuns is None):
        return cons(True, None)
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        cap_mode = al_at(d, 4)
        name = str(nm)
        tctx = [tmap, norm_amap, xan_mod_bind_syms(al_at(d, 10), {}), xan_mod_bind_syms(al_at(d, 11), {})]
        if al_eq(cap_mode, sym("effect")):
            return xan_let_ok(
                (_er(xan_audit_eff_expr_list(al_at(d, 9), xan_mod_bind_syms(al_at(d, 1), {}), tctx, name)))(),
                xan_audit_all_defuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, norm_amap)
            )
        elif al_truthy(al_at(d, 12)):
            return cons(
                None,
                ("Verification error in " + name + ": variadic &rest function is not modeled in pure verification (fails closed)")
            )
        else:
            bnd = xan_mod_bind_syms(al_at(d, 1), {})
            reqs = al_at(d, 6)
            ens = al_at(d, 7)
            decs = al_at(d, 8)
            empty = cons(True, None)
            return xan_let_ok(
                (r1(
                    (
                        empty
                        if (reqs is None)
                        else xan_audit_expr_list(reqs, bnd, ("requires of " + name), allowed, effects, dmap, smap, vmap, tctx)
                    )
                ))(
                    r2(
                        (
                            empty
                            if (ens is None)
                            else xan_audit_expr_list(
                                ens,
                                map_put(bnd, sym("result"), True),
                                ("ensures of " + name),
                                allowed,
                                effects,
                                dmap,
                                smap,
                                vmap,
                                tctx
                            )
                        )
                    ),
                    r3(
                        (
                            empty
                            if (decs is None)
                            else xan_audit_expr_list(decs, bnd, ("decreases of " + name), allowed, effects, dmap, smap, vmap, tctx)
                        )
                    ),
                    r4(xan_audit_expr_list(al_at(d, 9), bnd, name, allowed, effects, dmap, smap, vmap, tctx))
                ),
                xan_audit_all_defuns(tail(defuns), allowed, effects, dmap, smap, vmap, tmap, norm_amap)
            )

# Audit all top-level law/bidi-law/verify-theorem forms for duplicate names, purity, and hygiene.
def xan_audit_all_laws(laws, allowed, effects, dmap, smap, vmap, seen, tmap, norm_amap):
    if (laws is None):
        return cons(True, None)
    else:
        f = head(laws)
        name = nth(1, f)
        lnm = str(name)
        bnd = xan_mod_bind_syms(nth(2, f), {})
        tctx = [tmap, norm_amap, {}, {}]
        if (name in seen):
            return cons(None, ("Duplicate law name '" + lnm + "'"))
        else:
            return xan_let_ok(
                (r1(xan_audit_expr(nth(3, f), bnd, ("law " + lnm), allowed, effects, dmap, smap, vmap, tctx)))(r2(xan_audit_expr(nth(4, f), bnd, ("law " + lnm), allowed, effects, dmap, smap, vmap, tctx))),
                xan_audit_all_laws(tail(laws), allowed, effects, dmap, smap, vmap, map_put(seen, name, True), tmap, norm_amap)
            )

# Verify every pure defun (full certifying VC verification for typed defuns; fail-closed whitelist for untyped).
def xan_verify_all_defuns(defuns, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, norm_amap, specs, vcs, certs):
    if (defuns is None):
        return cons(True, [specs, vcs, certs])
    else:
        d = head(defuns)
        nm = al_at(d, 0)
        cap_mode = al_at(d, 4)
        if al_eq(cap_mode, sym("effect")):
            return xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, norm_amap, specs, vcs, certs)
        elif (nm in tsigs):
            return xan_let_ok(
                (res(xan_vc_verify_typed_defun(d, tsigs.get(nm), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap)))(),
                xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, recursion, tmap, norm_amap, (al_wrap((specs + 1)) if al_truthy(al_at(res, 0)) else specs), al_wrap((vcs + al_at(res, 1))), al_wrap((certs + al_at(res, 2))))
            )
        else:
            known = recursion.get(nm)
            outgoing = (cg.get(nm) if (known is None) else None)
            direct_self = member(nm, outgoing)
            next = (
                recursion
                if ((outgoing is None) or al_truthy(direct_self))
                else xan_cg_scan_root(nm, outgoing, cg, recursion)
            )
            kind = (next.get(nm) if (known is None) else known)
            if (al_truthy(direct_self) or al_eq(kind, sym("self")) or al_eq(kind, sym("mutual"))):
                return cons(
                    None,
                    ("Verification error in " + str(nm) + ": recursive untyped pure function is not supported (add type annotations and decreases/ADT measure)")
                )
            else:
                bvars = xan_mod_bind_syms(al_at(d, 1), {})
                return xan_let_ok(
                    (sr(xan_untyped_safety_list(al_at(d, 9), bvars, {}, tsigs, vmap, sopmap, fnmap, str(nm))))(),
                    xan_verify_all_defuns(tail(defuns), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, next, tmap, norm_amap, specs, vcs, certs)
                )

# Verify every law, bidi-law, and verify-theorem via kernel polynomial equality or certifying LIA/CC VCs.
def xan_verify_all_laws(laws, smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, lcnt, vcs, certs):
    if (laws is None):
        return cons(True, [lcnt, vcs, certs])
    else:
        return xan_let_ok(
            (vr(xan_vc_verify_law(head(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap)))(),
            xan_verify_all_laws(tail(laws), smap, dmap, vmap, fnmap, tsigs, cg, sopmap, tmap, norm_amap, al_wrap((lcnt + 1)), al_wrap((vcs + head(vr))), al_wrap((certs + tail(vr))))
        )

# Normalize one struct/defstruct form's parenthesized field list `(struct S ((f T) ...))` (as emitted by the
# `newtype` macro) into the flat `(struct S (f T) ...)` shape, mirroring the compiler's field-list reader.
def xan_norm_struct_form(f):
    if (pairp(f) and
        (al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct"))) and
        pairp(tail(f)) and
        pairp(tail(tail(f))) and
        (tail(tail(tail(f))) is None)):
        f0 = head(tail(tail(f)))
        if (pairp(f0) and al_truthy(xan_proper_list_p(f0)) and pairp(head(f0))):
            return cons(head(f), cons(head(tail(f)), f0))
        else:
            return f
    else:
        return f

# Apply xan-norm-struct-form to every top-level form and to every form directly inside a module body.
def xan_norm_struct_forms(forms, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        return xan_norm_struct_forms(tail(forms), cons(
            (
                cons(sym("module"), cons(head(tail(f)), xan_norm_struct_forms(tail(tail(f)), None)))
                if (pairp(f) and
                    al_eq(head(f), sym("module")) and
                    pairp(tail(f)) and
                    al_truthy(xan_proper_list_p(f)))
                else xan_norm_struct_form(f)
            ),
            acc
        ))

# Compiler match semantics: a bare top-level `else` clause head is the non-binding catch-all, so it is rewritten to
# `_` once up front and every later pattern pass treats any remaining `else` as an ordinary binder.
def xan_mnorm_clauses(cls, racc):
    if (cls is None):
        return cons(True, reverse(racc))
    elif (not pairp(cls)):
        return cons(True, xan_rev_append(racc, cls))
    elif (pairp(head(cls)) and
        symbolp(head(head(cls))) and
        (not (head(head(cls)) is None)) and
        al_equal(string_downcase(str(head(head(cls)))), "else")):
        return xan_mnorm_clauses(tail(cls), cons(cons(sym("_"), tail(head(cls))), racc))
    else:
        return xan_mnorm_clauses(tail(cls), cons(head(cls), racc))

# Normalizes the clause heads of one `match`/`recv-match` form.
def xan_mnorm_match_form(e):
    if al_eq(head(e), sym("recv-match")):
        return xan_let_ok((ncls(xan_mnorm_clauses(tail(e), None)))(), cons(True, cons(head(e), ncls)))
    elif pairp(tail(e)):
        return xan_let_ok(
            (ncls(xan_mnorm_clauses(tail(tail(e)), None)))(),
            cons(True, cons(head(e), cons(head(tail(e)), ncls)))
        )
    else:
        return cons(True, e)

# Explicit-stack rewriter applying `xan-mnorm-match-form` to every `match`/`recv-match` in an expression tree;
# quoted data is left untouched. Returns `(t . expr)`.
def xan_mnorm_eval(e, kstk):
    if ((not pairp(e)) or
        (not al_truthy(xan_proper_list_p(e))) or
        al_eq(head(e), sym("quote")) or
        al_eq(head(e), sym("__xa_vec_lit")) or
        al_eq(head(e), sym("__xan_float")) or
        al_eq(head(e), sym("quasiquote"))):
        return xan_mnorm_cont(cons(True, e), kstk)
    else:
        r = (
            xan_mnorm_match_form(e)
            if (al_eq(head(e), sym("match")) or al_eq(head(e), sym("recv-match")))
            else cons(True, e)
        )
        if (head(r) is None):
            return r
        else:
            return xan_mnorm_eval(head(tail(r)), cons([None, tail(tail(r))], kstk))

# Continuation step of `xan-mnorm-eval` rebuilding normalized lists bottom-up.
def xan_mnorm_cont(res, kstk):
    if (head(res) is None):
        return res
    elif (kstk is None):
        return res
    else:
        fr = head(kstk)
        done = cons(tail(res), al_at(fr, 0))
        todo = al_at(fr, 1)
        if (todo is None):
            return xan_mnorm_cont(cons(True, reverse(done)), tail(kstk))
        else:
            return xan_mnorm_eval(head(todo), cons([done, tail(todo)], tail(kstk)))

# Most files have no match syntax; skip the rebuilding traversal unless a match head may be present.
# local
def xan_mnorm_needed_p(e, pending: list[Any]) -> bool:
    if pairp(e):
        hd = head(e)
        return (
            True
            if al_eq(hd, sym("match"))
            else (True if al_eq(hd, sym("recv-match")) else xan_mnorm_needed_p(hd, cons(tail(e), pending)))
        )
    elif (pending is None):
        return None
    else:
        return xan_mnorm_needed_p(head(pending), tail(pending))

