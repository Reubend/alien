# [Alien pure view (python) | 60 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when `ty` is a top-level refined-element container: (list P), (pvec P), (vec P [N]), (!vec P [N]),
# (map K P), or (!map K P) where P is a bare refined alias and K mentions no refined alias.
def xan_t18_ref_container_app_p(ty, norm_amap, tp_set):
    if (not (pairp(ty) and al_truthy(xan_proper_list_p(ty)) and symbolp(head(ty)))):
        return None
    else:
        bs = xan_unbang_type_str(head(ty))
        n = xan_proper_list_len(tail(ty))
        if ((al_equal(bs, "list") or al_equal(bs, "pvec")) and al_num_eq(n, 1)):
            return al_bool((not (xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set) is None)))
        elif (al_equal(bs, "vec") and (al_num_eq(n, 1) or al_num_eq(n, 2))):
            return (
                al_bool((not (xan_t12_type_refine_in(head(tail(ty)), norm_amap, tp_set) is None))) and
                (
                    al_bool(al_num_eq(n, 1)) or
                    al_bool((not al_truthy(xan_t12_mentions_refine_loop([nth(2, ty)], norm_amap, tp_set))))
                )
            )
        elif (al_equal(bs, "map") and al_num_eq(n, 2)):
            return (
                al_bool((not al_truthy(xan_t12_mentions_refine_loop([head(tail(ty))], norm_amap, tp_set)))) and
                al_bool((not (xan_t12_type_refine_in(nth(2, ty), norm_amap, tp_set) is None)))
            )
        else:
            return None

# Expand a validated top-level refined-element container type, keeping its refined element as `(__xan_ref ...)`.
def xan_t18_expand_container_type(ty, norm_amap, tp_set):
    bs = xan_unbang_type_str(head(ty))
    n = xan_proper_list_len(tail(ty))
    if (al_equal(bs, "map") and al_num_eq(n, 2)):
        return xan_let_ok(
            (ek(xan_expand_type(head(tail(ty)), norm_amap, tp_set)))(ev(xan_t12_expand_data_arg(nth(2, ty), norm_amap, tp_set))),
            cons(True, [head(ty), ek, ev])
        )
    elif (al_equal(bs, "vec") and al_num_eq(n, 2)):
        return xan_let_ok(
            (ee(xan_t12_expand_data_arg(head(tail(ty)), norm_amap, tp_set)))(),
            cons(True, [head(ty), ee, nth(2, ty)])
        )
    else:
        return xan_let_ok(
            (ee(xan_t12_expand_data_arg(head(tail(ty)), norm_amap, tp_set)))(),
            cons(True, [head(ty), ee])
        )

# Convert a container element type to its semantic kind, preserving `(ref ...)` only on top-level containers.
def xan_t18_type_kind_container_elem(elem, smap, dmap, tp_bind, intarg):
    ref = (None if al_truthy(intarg) else xan_t12_fty_ref(elem))
    if (ref is None):
        return xan_type_kind_in(elem, smap, dmap, tp_bind, True)
    else:
        bk = xan_type_kind_in(head(tail(elem)), smap, dmap, tp_bind, None)
        if ((bk is None) or al_truthy(xan_kind_has_any_p(bk))):
            return None
        else:
            return xan_t12_ref_k_make(bk, al_at(ref, 0), al_at(ref, 1))

# Return the `(ref base-k binder preds...)` element refinement of a non-utd refined-element container kind, or nil.
def xan_t18_ref_container_elem_ref(k):
    if (not pairp(k)):
        return None
    elif (al_eq(head(k), sym("list")) or al_eq(head(k), sym("vec")) or al_eq(head(k), sym("pvec"))):
        if al_truthy(xan_t12_ref_k_p(tail(k))):
            return tail(k)
        else:
            return None
    elif (al_eq(head(k), sym("map")) and pairp(tail(k))):
        if al_truthy(xan_t12_ref_k_p(tail(tail(k)))):
            return tail(tail(k))
        else:
            return None
    else:
        return None

# True when `k` is a non-utd container kind carrying a refined element predicate.
def xan_t18_ref_container_kind_p(k):
    return al_bool((not (xan_t18_ref_container_elem_ref(k) is None)))

# Sound widening from refined containers to their unrefined base containers, plus empty-pvec and empty-map literals.
def xan_t18_container_widen_compat_p(actual, expected):
    if (al_eq(actual, sym("empty-pvec")) and
        (al_eq(expected, sym("pvec")) or (pairp(expected) and al_eq(head(expected), sym("pvec"))))):
        return True
    elif (al_eq(actual, sym("empty-map")) and
        (al_eq(expected, sym("map")) or (pairp(expected) and al_eq(head(expected), sym("map"))))):
        return True
    elif (not (pairp(actual) and pairp(expected) and al_eq(head(actual), head(expected)))):
        return None
    elif (al_eq(head(actual), sym("list")) or
        al_eq(head(actual), sym("vec")) or
        al_eq(head(actual), sym("pvec"))):
        return (
            (
                xan_kind_compat_p(xan_t12_ref_k_base(tail(actual)), tail(expected))
                if (not al_truthy(xan_t12_ref_k_p(tail(expected))))
                else None
            )
            if al_truthy(xan_t12_ref_k_p(tail(actual)))
            else None
        )
    elif (al_eq(head(actual), sym("map")) and pairp(tail(actual)) and pairp(tail(expected))):
        return (
            (
                (
                    (
                        xan_kind_compat_p(xan_t12_ref_k_base(tail(tail(actual))), tail(tail(expected)))
                        if al_truthy(xan_kind_compat_p(head(tail(expected)), head(tail(actual))))
                        else None
                    )
                    if al_truthy(xan_kind_compat_p(head(tail(actual)), head(tail(expected))))
                    else None
                )
                if (not al_truthy(xan_t12_ref_k_p(tail(tail(expected)))))
                else None
            )
            if al_truthy(xan_t12_ref_k_p(tail(tail(actual))))
            else None
        )
    else:
        return None

# True when a validated value kind `vk` can satisfy refinement base kind `base-k` (including exint -> int with fix61).
# local
def xan_t18_elem_base_ok_p(vk, base_k):
    return (
        al_or(
            xan_kind_compat_p(vk, base_k),
            lambda: (al_eq(base_k, sym("int")) and al_eq(vk, sym("exint")))
        )
        if (not al_truthy(xan_utd_p(vk)))
        else None
    )

# Prove that validated term `(vid, vk)` satisfies element refinement `ref-k` (base kind, fix61 if i64, and predicates).
def xan_t18_prove_elem_ref(ref_k, vid, vk, st, genv, desc):
    base_k = xan_t12_ref_k_base(ref_k)
    ref = xan_t12_ref_k_ref(ref_k)
    if al_truthy(xan_utd_p(vk)):
        return cons(None, ("Unvalidated value cannot satisfy element refinement in " + desc + ": got " + str(vk)))
    elif (not al_truthy(xan_t18_elem_base_ok_p(vk, base_k))):
        return cons(None, ("Element type mismatch in " + desc + ": expected " + str(base_k) + ", got " + str(vk)))
    else:
        return xan_let_ok(
            (s1(
                (
                    xan_vc_prove_range(st, vid, xan_fx_min(), xan_fx_max(), (desc + " i64 fix61"))
                    if al_eq(base_k, sym("int"))
                    else cons(True, st)
                )
            ))(
                s2(
                    xan_vc_prove_preds_on_st(
                        al_at(ref, 1),
                        map_put({}, al_at(ref, 0), cons(vid, base_k)),
                        xan_st_ev_off(s1),
                        genv,
                        desc
                    )
                )
            ),
            cons(True, xan_st_ev_restore(s2, s1))
        )

# Assume element refinement `ref-k` on term `vid` (fix61 range if i64, plus all predicates); returns `(cons t sts)`.
def xan_t18_assume_elem_ref(ref_k, vid, st, genv):
    base_k = xan_t12_ref_k_base(ref_k)
    ref = xan_t12_ref_k_ref(ref_k)
    s1 = (xan_st_assume_range(st, vid, xan_fx_min(), xan_fx_max()) if al_eq(base_k, sym("int")) else st)
    return xan_let_ok(
        (sts(
            xan_vc_assume_preds(
                al_at(ref, 1),
                map_put({}, al_at(ref, 0), cons(vid, base_k)),
                [xan_st_ev_off(s1)],
                genv
            )
        ))(),
        cons(True, xan_st_ev_restore_list(sts, s1, None))
    )

# Prove `exp-ref` on term `eid` across every state in `sts`, returning total `(vc-delta . cert-delta)`.
# local
def xan_t18_prove_ref_on_sts(exp_ref, eid, ek, sts, genv, desc, vc_acc, cert_acc):
    if (sts is None):
        return cons(True, cons(vc_acc, cert_acc))
    else:
        s = head(sts)
        return xan_let_ok(
            (s1(xan_t18_prove_elem_ref(exp_ref, eid, ek, s, genv, desc)))(),
            xan_t18_prove_ref_on_sts(exp_ref, eid, ek, tail(sts), genv, desc, al_wrap((vc_acc + al_wrap((al_at(s1, 6) - al_at(s, 6))))), al_wrap((cert_acc + al_wrap((al_at(s1, 7) - al_at(s, 7))))))
        )

# Universally prove `forall e. actual-ref(e) => exp-ref(e)` without polluting `st` with the quantified witness.
def xan_t18_prove_ref_implies(actual_ref, exp_ref, st, genv, desc):
    if al_equal(actual_ref, exp_ref):
        return cons(True, st)
    else:
        ab = xan_t12_ref_k_base(actual_ref)
        eb = xan_t12_ref_k_base(exp_ref)
        if (not al_truthy(xan_t18_elem_base_ok_p(ab, eb))):
            return cons(
                None,
                ("Container element refinement base mismatch in " + desc + ": expected " + str(eb) + ", got " + str(ab))
            )
        else:
            ar = xan_st_alloc_fresh(st, [sym("var"), "__xan_elem", xan_t12_term_kind_view(ab)])
            eid = head(ar)
            return xan_let_ok(
                (sts(xan_t18_assume_elem_ref(actual_ref, eid, tail(ar), genv)))(dc(xan_t18_prove_ref_on_sts(exp_ref, eid, ab, sts, genv, desc, 0, 0))),
                cons(True, xan_st_bump_vc(st, head(dc), tail(dc)))
            )

# Infer the validated kind of an element term ID inside a known finite container, failing on any `utd-arg` tag.
# local
def xan_t18_known_elem_kind(eid, fallback_k, st):
    if al_truthy(xan_t12_ev_utd_arg_p(eid, st)):
        return xan_utd_kind(fallback_k)
    else:
        tk = xan_term_kind(eid, al_at(st, 1))
        if (tk is None):
            return fallback_k
        else:
            return tk

# Prove `ref-k` on every term ID in a finite element list from a known container construction.
# local
def xan_t18_prove_known_elems(eids, fallback_k, ref_k, st, genv, desc):
    if (eids is None):
        return cons(True, st)
    else:
        eid = head(eids)
        ek = xan_t18_known_elem_kind(eid, fallback_k, st)
        return xan_let_ok(
            (s1(xan_t18_prove_elem_ref(ref_k, eid, ek, st, genv, desc)))(),
            xan_t18_prove_known_elems(tail(eids), fallback_k, ref_k, s1, genv, desc)
        )

# Walk a finite container term DAG in `st` and prove `ref-k` on every element; fails closed on opaque terms.
# local
def xan_t18_walk_known_container(vid, ak, exp_k, ref_k, st, genv, desc, fuel):
    if ((fuel <= 0) or (not (vid in al_at(st, 1)))):
        return cons(
            None,
            ("Cannot discharge element refinement in " + desc + ": container has unrefined type " + str(ak))
        )
    else:
        d = (al_at(st, 1)).get(vid)
        tag = al_at(d, 0)
        op = (al_at(d, 1) if al_eq(tag, sym("app")) else None)
        cargs = (al_at(d, 2) if al_eq(tag, sym("app")) else None)
        base_k = xan_t12_ref_k_base(ref_k)
        nf = al_wrap((fuel - 1))
        if (not al_eq(tag, sym("app"))):
            return cons(
                None,
                ("Cannot discharge element refinement in " + desc + ": unknown container of unrefined type " + str(ak))
            )
        elif (al_eq(head(exp_k), sym("list")) and
            pairp(op) and
            al_eq(head(op), sym("lit")) and
            al_eq(tail(op), None)):
            return cons(True, st)
        elif (al_eq(head(exp_k), sym("list")) and
            al_eq(op, sym("cons")) and
            al_num_eq(xan_proper_list_len(cargs), 2)):
            hid = nth(0, cargs)
            tid = nth(1, cargs)
            hk = xan_t18_known_elem_kind(hid, base_k, st)
            return xan_let_ok(
                (s1(xan_t18_prove_elem_ref(ref_k, hid, hk, st, genv, desc)))(),
                xan_t18_walk_known_container(tid, ak, exp_k, ref_k, s1, genv, desc, nf)
            )
        elif (al_eq(head(exp_k), sym("list")) and
            al_eq(op, sym("cdr")) and
            al_num_eq(xan_proper_list_len(cargs), 1)):
            return xan_t18_walk_known_container(head(cargs), ak, exp_k, ref_k, st, genv, desc, nf)
        elif (al_eq(head(exp_k), sym("vec")) and (al_eq(op, sym("vec")) or al_eq(op, sym("tuple")))):
            return xan_t18_prove_known_elems(cargs, base_k, ref_k, st, genv, desc)
        elif (al_eq(head(exp_k), sym("vec")) and
            al_eq(op, sym("vec-make")) and
            al_num_eq(xan_proper_list_len(cargs), 2)):
            return xan_t18_prove_known_elems([nth(1, cargs)], base_k, ref_k, st, genv, desc)
        elif (al_eq(head(exp_k), sym("vec")) and
            al_eq(op, sym("vec-set")) and
            al_num_eq(xan_proper_list_len(cargs), 3)):
            return xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems([nth(2, cargs)], base_k, ref_k, s1, genv, desc)
            )
        elif (al_eq(head(exp_k), sym("pvec")) and al_eq(op, sym("pvec-empty"))):
            return cons(True, st)
        elif (al_eq(head(exp_k), sym("pvec")) and
            al_eq(op, sym("pvec-push")) and
            al_num_eq(xan_proper_list_len(cargs), 2)):
            return xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems([nth(1, cargs)], base_k, ref_k, s1, genv, desc)
            )
        elif (al_eq(head(exp_k), sym("pvec")) and
            al_eq(op, sym("pvec-set")) and
            al_num_eq(xan_proper_list_len(cargs), 3)):
            return xan_let_ok(
                (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                xan_t18_prove_known_elems([nth(2, cargs)], base_k, ref_k, s1, genv, desc)
            )
        elif (al_eq(head(exp_k), sym("map")) and al_eq(op, sym("map-empty"))):
            return cons(True, st)
        elif (al_eq(head(exp_k), sym("map")) and
            al_eq(op, sym("map-put")) and
            al_num_eq(xan_proper_list_len(cargs), 3)):
            kk = head(tail(exp_k))
            ak_k = xan_t18_known_elem_kind(nth(1, cargs), head(tail(exp_k)), st)
            if (not al_truthy(xan_kind_compat_p(ak_k, kk))):
                return cons(None, ("Map key type mismatch in " + desc + ": expected " + str(kk) + ", got " + str(ak_k)))
            else:
                return xan_let_ok(
                    (s1(xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)))(),
                    xan_t18_prove_known_elems([nth(2, cargs)], base_k, ref_k, s1, genv, desc)
                )
        elif (al_eq(head(exp_k), sym("map")) and
            al_eq(op, sym("map-del")) and
            al_num_eq(xan_proper_list_len(cargs), 2)):
            return xan_t18_walk_known_container(nth(0, cargs), ak, exp_k, ref_k, st, genv, desc, nf)
        else:
            return cons(
                None,
                ("Cannot discharge element refinement in " + desc + ": container has unrefined type " + str(ak))
            )

# True when non-utd `ak` has the same outer container shape (and map key kind) as refined container `exp-k`.
# local
def xan_t18_same_outer_container_p(ak, exp_k):
    if al_eq(head(exp_k), sym("list")):
        return xan_list_kind_p(ak)
    elif al_eq(head(exp_k), sym("vec")):
        return al_or(xan_vec_kind_p(ak), lambda: xan_tuple_kind_p(ak))
    elif al_eq(head(exp_k), sym("pvec")):
        return (
            al_eq(ak, sym("pvec")) or
            (al_eq(ak, sym("empty-pvec")) or (pairp(ak) and al_eq(head(ak), sym("pvec"))))
        )
    elif al_eq(head(exp_k), sym("map")):
        return (
            True
            if al_eq(ak, sym("empty-map"))
            else (
                (
                    (
                        (
                            xan_kind_compat_p(head(tail(exp_k)), head(tail(ak)))
                            if al_truthy(xan_kind_compat_p(head(tail(ak)), head(tail(exp_k))))
                            else None
                        )
                        if pairp(tail(ak))
                        else None
                    )
                    if al_eq(head(ak), sym("map"))
                    else None
                )
                if pairp(ak)
                else None
            )
        )
    else:
        return None

# Discharge a refined-element container obligation at a call site or return; returns `(cons t (cons st1 kind))`.
def xan_t18_check_container_arg(aid, ak, pk, st, genv, desc):
    exp_ref = xan_t18_ref_container_elem_ref(pk)
    if (exp_ref is None):
        return cons(True, cons(st, ak))
    elif al_truthy(xan_utd_p(ak)):
        return cons(None, ("Unvalidated container cannot satisfy refined container " + str(pk) + " in " + desc))
    elif al_equal(ak, pk):
        return cons(True, cons(st, pk))
    elif (al_eq(head(pk), sym("list")) and (al_eq(ak, sym("empty-list")) or al_eq(ak, sym("null")))):
        return cons(True, cons(st, pk))
    elif (al_eq(head(pk), sym("pvec")) and al_eq(ak, sym("empty-pvec"))):
        return cons(True, cons(st, pk))
    elif (al_eq(head(pk), sym("map")) and al_eq(ak, sym("empty-map"))):
        return cons(True, cons(st, pk))
    elif (not al_truthy(xan_t18_same_outer_container_p(ak, pk))):
        return cons(None, ("Type mismatch in " + desc + ": expected " + str(pk) + ", got " + str(ak)))
    elif al_truthy(xan_t18_ref_container_kind_p(ak)):
        return xan_let_ok(
            (s1(xan_t18_prove_ref_implies(xan_t18_ref_container_elem_ref(ak), exp_ref, st, genv, desc)))(),
            cons(True, cons(s1, pk))
        )
    else:
        return xan_let_ok(
            (s1(xan_t18_walk_known_container(aid, ak, pk, exp_ref, st, genv, desc, 64)))(),
            cons(True, cons(s1, pk))
        )

# Discharge refined-element container arguments across a call site, returning `(cons t (cons st1 upgraded-aks))`.
def xan_t18_check_container_args(aids, aks, pkinds, st, genv, fname, acc):
    if ((aids is None) or (aks is None) or (pkinds is None)):
        return cons(True, cons(st, xan_append_fast(reverse(acc), aks)))
    else:
        return xan_let_ok(
            (r(xan_t18_check_container_arg(head(aids), head(aks), head(pkinds), st, genv, ("call to " + str(fname)))))(),
            xan_t18_check_container_args(tail(aids), tail(aks), tail(pkinds), head(r), genv, fname, cons(tail(r), acc))
        )

# Discharge a refined-element container return value before `xan-vc-check-ret-value`; returns `(cons t (cons st1 rk1))`.
def xan_t18_check_container_ret(rid, rk, ret_k, st, genv, nm):
    eff_ret = xan_unwrap_single_val(ret_k)
    eff_rk = xan_unwrap_single_val(rk)
    if (not al_truthy(xan_t18_ref_container_kind_p(eff_ret))):
        return cons(True, cons(st, rk))
    else:
        return xan_t18_check_container_arg(rid, eff_rk, eff_ret, st, genv, ("return of " + nm))

# Record an `utd-arg` fact when an unvalidated element is stored into a container so DAG walking never launders it.
# local
def xan_t18_mark_utd_elem(st, eid, ek):
    if al_truthy(xan_utd_p(ek)):
        return xan_st_add_ev_fact(st, sym("utd-arg"), [eid])
    else:
        return st

# Helper building a cons term with exact `vlen(cons) = vlen(tl) + 1`.
# local
def xan_t18_mk_cons_br(hid, tid, lk, st):
    ar = xan_st_app(st, "cons", sym("cons"), [hid, tid], lk)
    cid = head(ar)
    l1 = xan_st_vlen(tail(ar), tid)
    l2 = xan_st_vlen(tail(l1), cid)
    s3 = xan_st_add_eq_int(
        tail(l2),
        xan_lin_sub(xan_lin_var(head(l2)), xan_lin_add(xan_lin_var(head(l1)), xan_lin_const(1)))
    )
    return [cid, lk, s3]

# Evaluate `cons` branches when either `exp-k` or a tail has a refined list kind.
def xan_t18_eval_cons_brs(brs, exp_k, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        hid = nth(0, al_at(b, 0))
        tid = nth(1, al_at(b, 0))
        hk = nth(0, al_at(b, 1))
        tk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        exp_ref = (
            xan_t18_ref_container_elem_ref(exp_k)
            if (pairp(exp_k) and al_eq(head(exp_k), sym("list")))
            else None
        )
        tl_ref = (xan_t18_ref_container_elem_ref(tk) if (pairp(tk) and al_eq(head(tk), sym("list"))) else None)
        if (not (exp_ref is None)):
            return xan_let_ok(
                (tr(xan_t18_check_container_arg(tid, tk, exp_k, st, genv, "cons tail")))(s2(xan_t18_prove_elem_ref(exp_ref, hid, hk, head(tr), genv, "cons element"))),
                xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, exp_k, s2), acc))
            )
        elif (not (tl_ref is None)):
            base_k = xan_t12_ref_k_base(tl_ref)
            widen_exp = (pairp(exp_k) and (al_eq(head(exp_k), sym("list")) and al_bool((exp_ref is None))))
            if al_truthy(widen_exp):
                if (not al_truthy(xan_kind_compat_p(xan_strip_utd(hk), tail(exp_k)))):
                    return cons(None, ("cons element type mismatch: expected " + str(tail(exp_k)) + ", got " + str(hk)))
                else:
                    s0 = xan_t18_mark_utd_elem(st, hid, hk)
                    return xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, exp_k, s0), acc))
            else:
                pr = xan_t18_prove_elem_ref(tl_ref, hid, hk, st, genv, "cons element")
                if al_truthy(head(pr)):
                    return xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, tk, tail(pr)), acc))
                elif (not al_truthy(xan_kind_compat_p(xan_strip_utd(hk), base_k))):
                    return cons(None, ("cons element type mismatch: expected " + str(base_k) + ", got " + str(hk)))
                else:
                    s0 = xan_t18_mark_utd_elem(st, hid, hk)
                    return xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons(xan_t18_mk_cons_br(hid, tid, cons(sym("list"), base_k), s0), acc))
        else:
            return xan_let_ok(
                (one(xan_vc_eval_cons_brs([b], exp_k, None)))(),
                (
                    lambda ob:
                        xan_t18_eval_cons_brs(tail(brs), exp_k, genv, cons([al_at(ob, 0), al_at(ob, 1), xan_t18_mark_utd_elem(al_at(ob, 2), hid, hk)], acc))
                )(head(one))
            )

# Prove `ref-k` on every element of a `(vec e1 ... eN)` call into expected refined `(vec . ref-k)`.
# local
def xan_t18_prove_vec_elems(aids, aks, ref_k, st, genv):
    if (aids is None):
        return cons(True, st)
    else:
        return xan_let_ok(
            (s1(xan_t18_prove_elem_ref(ref_k, head(aids), head(aks), st, genv, "vec element")))(),
            xan_t18_prove_vec_elems(tail(aids), tail(aks), ref_k, s1, genv)
        )

# Build `(vec e1 ... eN)` branches when `target-k` is a refined `(vec . ref-k)`.
# local
def xan_t18_eval_vec_ctor_ref_brs(brs, target_k, ref_k, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        aids = al_at(b, 0)
        aks = al_at(b, 1)
        st = al_at(b, 2)
        n = xan_proper_list_len(aids)
        return xan_let_ok(
            (s1(xan_t18_prove_vec_elems(aids, aks, ref_k, st, genv)))(),
            (
                lambda ar:
                    xan_t18_eval_vec_ctor_ref_brs(tail(brs), target_k, ref_k, genv, cons([head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)], acc))
            )(xan_st_app(s1, "vec", sym("vec"), aids, target_k))
        )

# Evaluate `(vec e1 ... eN)` against expected refined `(vec . ref-k)`.
def xan_t18_eval_vec_ctor_ref(args, env, st, genv, target_k):
    ref_k = tail(target_k)
    base_k = xan_t12_ref_k_base(ref_k)
    alen = xan_proper_list_len(args)
    return xan_let_ok(
        (ar(xan_vc_eval_args_typed(args, xan_repeat_kind(alen, base_k, None), env, st, genv)))(),
        xan_t18_eval_vec_ctor_ref_brs(ar, target_k, ref_k, genv, None)
    )

# Evaluate quoted elements of `#(e1 ...)` against expected refined `(vec . ref-k)`.
# local
def xan_t18_eval_vec_lit_ref_loop(els, base_k, ref_k, st, genv, acc):
    if (els is None):
        return cons(True, cons(reverse(acc), st))
    else:
        return xan_let_ok(
            (r(xan_vc_eval_vec_lit_datum(head(els), base_k, st)))(s2(xan_t18_prove_elem_ref(ref_k, head(r), base_k, tail(r), genv, "vector literal element"))),
            xan_t18_eval_vec_lit_ref_loop(tail(els), base_k, ref_k, s2, genv, cons(head(r), acc))
        )

# Evaluate `#(e1 ...)` literal when expected kind is refined `(vec . ref-k)`.
def xan_t18_eval_vec_lit_ref(st, els, target_k, genv):
    ref_k = tail(target_k)
    base_k = xan_t12_ref_k_base(ref_k)
    n = xan_proper_list_len(els)
    return xan_let_ok(
        (er(xan_t18_eval_vec_lit_ref_loop(els, base_k, ref_k, st, genv, None)))(),
        (
            lambda ar:
                cons(True, [[head(ar), target_k, xan_st_assume_vlen(tail(ar), head(ar), n)]])
        )(xan_st_app(tail(er), "vec", sym("vec"), head(er), target_k))
    )

# Evaluate `(vec-make n init)` with cap `[0, 33554432]` and element refinement proof when expected.
# local
def xan_t18_eval_vec_make_brs(brs, exp_k, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        nid = nth(0, al_at(b, 0))
        vid = nth(1, al_at(b, 0))
        nk = nth(0, al_at(b, 1))
        vk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        exp_ref = (
            xan_t18_ref_container_elem_ref(exp_k)
            if (pairp(exp_k) and al_eq(head(exp_k), sym("vec")))
            else None
        )
        if (not al_eq(nk, sym("int"))):
            return cons(None, ("vec-make size must be i64, got " + str(nk)))
        else:
            return xan_let_ok(
                (s1(xan_vc_prove_range(st, nid, 0, 33554432, "vec-make length cap")))(),
                (
                    xan_let_ok(
                        (s2(xan_t18_prove_elem_ref(exp_ref, vid, vk, s1, genv, "vec-make element")))(),
                        (
                            lambda ar:
                                (
                                    lambda lr:
                                        (
                                            lambda s3:
                                                xan_t18_eval_vec_make_brs(tail(brs), exp_k, genv, cons([head(ar), exp_k, s3], acc))
                                        )(xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(nid))))
                                )(xan_st_vlen(tail(ar), head(ar)))
                        )(xan_st_app(s2, "vec-make", sym("vec-make"), [nid, vid], exp_k))
                    )
                    if (not (exp_ref is None))
                    else (
                        lambda ek:
                            (
                                lambda rk:
                                    (
                                        lambda s2:
                                            (
                                                lambda ar:
                                                    (
                                                        lambda lr:
                                                            (
                                                                lambda s3:
                                                                    xan_t18_eval_vec_make_brs(tail(brs), exp_k, genv, cons([head(ar), rk, s3], acc))
                                                            )(xan_st_add_eq_int(tail(lr), xan_lin_sub(xan_lin_var(head(lr)), xan_lin_var(nid))))
                                                    )(xan_st_vlen(tail(ar), head(ar)))
                                            )(xan_st_app(s2, "vec-make", sym("vec-make"), [nid, vid], rk))
                                    )(xan_t18_mark_utd_elem(s1, vid, vk))
                            )(cons(sym("vec"), ek))
                    )((tail(exp_k) if (pairp(exp_k) and al_eq(head(exp_k), sym("vec"))) else xan_strip_utd(vk)))
                )
            )

# Evaluate `(vec-ref v i)` / `(at v i)` on refined `(vec . ref-k)`, yielding validated `base-k` with `ref-k` assumed.
def xan_t18_eval_vec_ref_br(v_id, i_id, ref_k, st, genv):
    base_k = xan_t12_ref_k_base(ref_k)
    lr = xan_st_vlen(st, v_id)
    lid = head(lr)
    s1 = tail(lr)
    return xan_let_ok(
        (r2(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "vec-ref index >= 0")))(r3(xan_vc_prove_le(r2, xan_lin_lt(i_id, lid), "vec-ref index < len"))),
        (
            lambda ar:
                xan_let_ok(
                    (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                    cons(True, xan_vc_sts_to_brs(sts, head(ar), base_k, None))
                )
        )(xan_st_app(r3, "vref:vec", cons(sym("vref"), sym("vec")), [v_id, i_id], base_k))
    )

# Evaluate `(vec-ref v i)` / `(at v i)` over argument branches, supporting refined `(vec . ref-k)` and plain vec/tuple.
# local
def xan_t18_eval_vec_ref_brs(op, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        if (not al_num_eq(xan_proper_list_len(ids), 2)):
            return cons(None, (str(op) + " requires 2 args"))
        else:
            k0 = nth(0, ks)
            k1 = nth(1, ks)
            ref_k = (xan_t18_ref_container_elem_ref(k0) if (pairp(k0) and al_eq(head(k0), sym("vec"))) else None)
            if (not (ref_k is None)):
                if (not al_eq(k1, sym("int"))):
                    return cons(None, (str(op) + " requires int index, got " + str(k1)))
                else:
                    return xan_let_ok(
                        (rbs(xan_t18_eval_vec_ref_br(nth(0, ids), nth(1, ids), ref_k, st, genv)))(),
                        xan_t18_eval_vec_ref_brs(op, tail(brs), genv, xan_rev_append(rbs, acc))
                    )
            else:
                return xan_let_ok(
                    (br(xan_vc_vec_op_ref_br(sym("vec-ref"), ids, ks, st, 2)))(),
                    xan_t18_eval_vec_ref_brs(op, tail(brs), genv, cons(br, acc))
                )

# Evaluate `(vec-set v i val)` / `(put v i val)` on a vector, proving index bounds and element refinement.
# local
def xan_t18_eval_vec_set_one(v_id, i_id, x_id, vk, ik, xk, st, genv, op):
    if (not (pairp(vk) and al_eq(head(vk), sym("vec")))):
        return cons(None, (str(op) + " requires parameterized (vec T), got " + str(vk)))
    elif (not al_eq(ik, sym("int"))):
        return cons(None, (str(op) + " requires i64 index, got " + str(ik)))
    else:
        ek = tail(vk)
        ref_k = xan_t18_ref_container_elem_ref(vk)
        lr = xan_st_vlen(st, v_id)
        lid = head(lr)
        s1 = tail(lr)
        return xan_let_ok(
            (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), (str(op) + " index >= 0"))))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), (str(op) + " index < len")))),
            (xan_let_ok(
                (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, (str(op) + " element"))))(),
                (
                    lambda ar:
                        (
                            lambda nid:
                                (
                                    lambda nlr:
                                        (
                                            lambda s4:
                                                (
                                                    lambda vr:
                                                        (lambda s5: cons(True, [nid, vk, s5]))(xan_st_add_teq(tail(vr), head(vr), x_id))
                                                )(xan_st_app(s4, "vref:vec", cons(sym("vref"), sym("vec")), [nid, i_id], xan_t12_ref_k_base(ref_k)))
                                        )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid))))
                                )(xan_st_vlen(tail(ar), nid))
                        )(head(ar))
                )(xan_st_app(r3, "vec-set", sym("vec-set"), [v_id, i_id, x_id], vk))
            ) if (not (ref_k is None)) else (cons(None, (str(op) + " element type mismatch: expected " + str(ek) + ", got " + str(xk))) if (not al_truthy(xan_kind_guard_compat_p(xk, ek, True))) else xan_let_ok(
                (r3(
                    (
                        xan_vc_prove_range(r2, x_id, xan_fx_min(), xan_fx_max(), (str(op) + " i64 fix61"))
                        if (al_eq(xk, sym("int")) and
                            (al_eq(ek, sym("int")) or al_truthy(xan_kind_opt_or_union_has_int_p(ek))))
                        else cons(True, r2)
                    )
                ))(),
                (
                    lambda r3b:
                        (
                            lambda ar:
                                (
                                    lambda nid:
                                        (
                                            lambda nlr:
                                                (
                                                    lambda s4:
                                                        cons(True, [nid, vk, s4])
                                                )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid))))
                                        )(xan_st_vlen(tail(ar), nid))
                                )(head(ar))
                        )(xan_st_app(r3b, "vec-set", sym("vec-set"), [v_id, i_id, x_id], vk))
                )(xan_t18_mark_utd_elem(r3, x_id, xk))
            )))
        )

# Evaluate `vec-set` across all argument branches.
# local
def xan_t18_eval_vec_set_brs(brs, genv, op, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        if (not al_num_eq(xan_proper_list_len(ids), 3)):
            return cons(None, (str(op) + " requires 3 args"))
        else:
            return xan_let_ok(
                (br(xan_t18_eval_vec_set_one(nth(0, ids), nth(1, ids), nth(2, ids), nth(0, ks), nth(1, ks), nth(2, ks), st, genv, op)))(),
                xan_t18_eval_vec_set_brs(tail(brs), genv, op, cons(br, acc))
            )

# Evaluate `car`, `cdr`, or `nth` on refined-element lists (failing closed on unrefined lists or unproven bounds).
# local
def xan_t18_eval_list_op_brs(op, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        if (al_eq(op, sym("car")) or al_eq(op, sym("cdr"))):
            xs_id = nth(0, ids)
            lk = nth(0, ks)
            ref_k = (xan_t18_ref_container_elem_ref(lk) if (pairp(lk) and al_eq(head(lk), sym("list"))) else None)
            if (ref_k is None):
                return cons(None, ("Unsupported or unmodeled op in verified contract/body: (" + str(op) + " ...)"))
            else:
                lr = xan_st_vlen(st, xs_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (s2(
                        xan_vc_prove_le(
                            s1,
                            xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)),
                            (str(op) + " requires non-empty list")
                        )
                    ))(),
                    (
                        lambda d:
                            (
                                (
                                    lambda base_k:
                                        (
                                            lambda hr:
                                                xan_let_ok(
                                                    (sts(xan_t18_assume_elem_ref(ref_k, head(hr), tail(hr), genv)))(),
                                                    xan_t18_eval_list_op_brs(op, tail(brs), genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(hr), base_k, None), acc))
                                                )
                                        )((
                                                cons(nth(0, al_at(d, 2)), s2)
                                                if ((not (d is None)) and al_eq(al_at(d, 0), sym("app")) and al_eq(al_at(d, 1), sym("cons")))
                                                else xan_st_app(s2, "car", sym("car"), [xs_id], base_k)
                                            ))
                                )(xan_t12_ref_k_base(ref_k))
                                if al_eq(op, sym("car"))
                                else (
                                    lambda tr:
                                        (
                                            lambda tid:
                                                (
                                                    lambda nlr:
                                                        (
                                                            lambda s3:
                                                                xan_t18_eval_list_op_brs(op, tail(brs), genv, cons([tid, lk, s3], acc))
                                                        )(xan_st_add_eq_int(
                                                                tail(nlr),
                                                                xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(-1)))
                                                            ))
                                                )(xan_st_vlen(tail(tr), tid))
                                        )(head(tr))
                                )((
                                        cons(nth(1, al_at(d, 2)), s2)
                                        if ((not (d is None)) and al_eq(al_at(d, 0), sym("app")) and al_eq(al_at(d, 1), sym("cons")))
                                        else xan_st_app(s2, "cdr", sym("cdr"), [xs_id], lk)
                                    ))
                            )
                    )(((al_at(s2, 1)).get(xs_id) if (xs_id in al_at(s2, 1)) else None))
                )
        else:
            i_id = nth(0, ids)
            xs_id = nth(1, ids)
            ik = nth(0, ks)
            lk = nth(1, ks)
            ref_k = (xan_t18_ref_container_elem_ref(lk) if (pairp(lk) and al_eq(head(lk), sym("list"))) else None)
            if (ref_k is None):
                return cons(None, "Unsupported or unmodeled op in verified contract/body: (nth ...)")
            elif (not al_eq(ik, sym("int"))):
                return cons(None, ("nth requires i64 index, got " + str(ik)))
            else:
                base_k = xan_t12_ref_k_base(ref_k)
                lr = xan_st_vlen(st, xs_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "nth index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "nth index < len"))),
                    (
                        lambda ar:
                            xan_let_ok(
                                (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                                xan_t18_eval_list_op_brs(op, tail(brs), genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(ar), base_k, None), acc))
                            )
                    )(xan_st_app(r2, "nth", sym("nth"), [i_id, xs_id], base_k))
                )

# Evaluate `pvec-len`, `pvec-ref`, `pvec-set`, `pvec-push` over argument branches.
# local
def xan_t18_eval_pvec_op_brs(op, brs, exp_k, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        if al_eq(op, sym("pvec-len")):
            pk = nth(0, ks)
            if (not (al_eq(pk, sym("pvec")) or
                al_eq(pk, sym("empty-pvec")) or
                (pairp(pk) and al_eq(head(pk), sym("pvec"))))):
                return cons(None, ("pvec-len requires pvec, got " + str(pk)))
            else:
                lr = xan_st_vlen(st, nth(0, ids))
                return xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons([head(lr), sym("int"), tail(lr)], acc))
        elif al_eq(op, sym("pvec-ref")):
            pv_id = nth(0, ids)
            i_id = nth(1, ids)
            pk = nth(0, ks)
            ik = nth(1, ks)
            ref_k = (xan_t18_ref_container_elem_ref(pk) if (pairp(pk) and al_eq(head(pk), sym("pvec"))) else None)
            if (not (pairp(pk) and al_eq(head(pk), sym("pvec")) and al_eq(ik, sym("int")))):
                return cons(None, ("pvec-ref requires (pvec T) and i64 index, got " + str(pk) + " and " + str(ik)))
            else:
                lr = xan_st_vlen(st, pv_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "pvec-ref index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-ref index < len"))),
                    (
                        (
                            lambda base_k:
                                (
                                    lambda ar:
                                        xan_let_ok(
                                            (sts(xan_t18_assume_elem_ref(ref_k, head(ar), tail(ar), genv)))(),
                                            xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, xan_rev_append(xan_vc_sts_to_brs(sts, head(ar), base_k, None), acc))
                                        )
                                )(xan_st_app(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), [pv_id, i_id], base_k))
                        )(xan_t12_ref_k_base(ref_k))
                        if (not (ref_k is None))
                        else (
                            lambda ar:
                                xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons([head(ar), xan_utd_kind(tail(pk)), tail(ar)], acc))
                        )(xan_st_app(r2, "vref:pvec", cons(sym("vref"), sym("pvec")), [pv_id, i_id], tail(pk)))
                    )
                )
        elif al_eq(op, sym("pvec-set")):
            pv_id = nth(0, ids)
            i_id = nth(1, ids)
            x_id = nth(2, ids)
            pk = nth(0, ks)
            ik = nth(1, ks)
            xk = nth(2, ks)
            ref_k = (xan_t18_ref_container_elem_ref(pk) if (pairp(pk) and al_eq(head(pk), sym("pvec"))) else None)
            if (not (pairp(pk) and al_eq(head(pk), sym("pvec")) and al_eq(ik, sym("int")))):
                return cons(None, ("pvec-set requires (pvec T) and i64 index, got " + str(pk)))
            else:
                lr = xan_st_vlen(st, pv_id)
                lid = head(lr)
                s1 = tail(lr)
                return xan_let_ok(
                    (r1(xan_vc_prove_le(s1, xan_lin_var_c(i_id, -1), "pvec-set index >= 0")))(r2(xan_vc_prove_le(r1, xan_lin_lt(i_id, lid), "pvec-set index < len"))),
                    (xan_let_ok(
                        (r3(xan_t18_prove_elem_ref(ref_k, x_id, xk, r2, genv, "pvec-set element")))(),
                        (
                            lambda ar:
                                (
                                    lambda nid:
                                        (
                                            lambda nlr:
                                                (
                                                    lambda s4:
                                                        (
                                                            lambda vr:
                                                                (
                                                                    lambda s5:
                                                                        xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons([nid, pk, s5], acc))
                                                                )(xan_st_add_teq(tail(vr), head(vr), x_id))
                                                        )(xan_st_app(s4, "vref:pvec", cons(sym("vref"), sym("pvec")), [nid, i_id], xan_t12_ref_k_base(ref_k)))
                                                )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid))))
                                        )(xan_st_vlen(tail(ar), nid))
                                )(head(ar))
                        )(xan_st_app(r3, "pvec-set", sym("pvec-set"), [pv_id, i_id, x_id], pk))
                    ) if (not (ref_k is None)) else (cons(None, ("pvec-set element type mismatch: expected " + str(tail(pk)) + ", got " + str(xk))) if (not al_truthy(xan_kind_guard_compat_p(xk, tail(pk), True))) else (
                        lambda r3:
                            (
                                lambda ar:
                                    (
                                        lambda nid:
                                            (
                                                lambda nlr:
                                                    (
                                                        lambda s4:
                                                            xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons([nid, pk, s4], acc))
                                                    )(xan_st_add_eq_int(tail(nlr), xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_var(lid))))
                                            )(xan_st_vlen(tail(ar), nid))
                                    )(head(ar))
                            )(xan_st_app(r3, "pvec-set", sym("pvec-set"), [pv_id, i_id, x_id], pk))
                    )(xan_t18_mark_utd_elem(r2, x_id, xk))))
                )
        else:
            return xan_let_ok(
                (br(xan_t18_eval_pvec_push_one(nth(0, ids), nth(1, ids), nth(0, ks), nth(1, ks), st, exp_k, genv)))(),
                xan_t18_eval_pvec_op_brs(op, tail(brs), exp_k, genv, cons(br, acc))
            )

# Evaluate one branch of `(pvec-push pv val)`, promoting `'empty-pvec` and proving element refinements.
# local
def xan_t18_eval_pvec_push_one(pv_id, x_id, pk0, xk, st, exp_k, genv):
    pk = (exp_k if (al_eq(pk0, sym("empty-pvec")) and pairp(exp_k) and al_eq(head(exp_k), sym("pvec"))) else (cons(sym("pvec"), xan_t12_sym_view(xan_strip_utd(xk))) if al_eq(pk0, sym("empty-pvec")) else pk0))
    ref_k = (xan_t18_ref_container_elem_ref(pk) if (pairp(pk) and al_eq(head(pk), sym("pvec"))) else None)
    if (not (pairp(pk) and al_eq(head(pk), sym("pvec")))):
        return cons(None, ("pvec-push requires pvec, got " + str(pk0)))
    else:
        lr = xan_st_vlen(st, pv_id)
        lid = head(lr)
        s1 = tail(lr)
        if (not (ref_k is None)):
            return xan_let_ok(
                (s2(xan_t18_prove_elem_ref(ref_k, x_id, xk, s1, genv, "pvec-push element")))(),
                (
                    lambda ar:
                        (
                            lambda nid:
                                (
                                    lambda nlr:
                                        (
                                            lambda s3:
                                                (
                                                    lambda vr:
                                                        (lambda s4: cons(True, [nid, pk, s4]))(xan_st_add_teq(tail(vr), head(vr), x_id))
                                                )(xan_st_app(s3, "vref:pvec", cons(sym("vref"), sym("pvec")), [nid, lid], xan_t12_ref_k_base(ref_k)))
                                        )(xan_st_add_eq_int(
                                                tail(nlr),
                                                xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(1)))
                                            ))
                                )(xan_st_vlen(tail(ar), nid))
                        )(head(ar))
                )(xan_st_app(s2, "pvec-push", sym("pvec-push"), [pv_id, x_id], pk))
            )
        elif (not al_truthy(xan_kind_guard_compat_p(xk, tail(pk), True))):
            return cons(None, ("pvec-push element type mismatch: expected " + str(tail(pk)) + ", got " + str(xk)))
        else:
            s2 = xan_t18_mark_utd_elem(s1, x_id, xk)
            ar = xan_st_app(s2, "pvec-push", sym("pvec-push"), [pv_id, x_id], pk)
            nid = head(ar)
            nlr = xan_st_vlen(tail(ar), nid)
            s3 = xan_st_add_eq_int(
                tail(nlr),
                xan_lin_sub(xan_lin_var(head(nlr)), xan_lin_add(xan_lin_var(lid), xan_lin_const(1)))
            )
            return cons(True, [nid, pk, s3])

# Check map key compatibility and fix61 bounds when the declared map key type is `i64`.
# local
def xan_t18_check_map_key(k_id, kk0, want_kk, st, op):
    if (not al_truthy(xan_kind_compat_p(kk0, want_kk))):
        return cons(None, (str(op) + " key type mismatch: expected " + str(want_kk) + ", got " + str(kk0)))
    elif al_eq(want_kk, sym("int")):
        return xan_vc_prove_range(st, k_id, xan_fx_min(), xan_fx_max(), (str(op) + " key fix61"))
    else:
        return cons(True, st)

# Evaluate `(has m k)` / `(map-has m k)` over map branches.
# local
def xan_t18_eval_map_has_brs(op, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        m_id = nth(0, al_at(b, 0))
        k_id = nth(1, al_at(b, 0))
        mk = nth(0, al_at(b, 1))
        kk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        if al_eq(mk, sym("empty-map")):
            return xan_t18_eval_map_has_brs(op, tail(brs), cons([xan_st_false_id(), sym("bool"), st], acc))
        elif (not (pairp(mk) and al_eq(head(mk), sym("map")) and pairp(tail(mk)))):
            return cons(None, (str(op) + " requires parameterized (map K V), got " + str(mk)))
        else:
            return xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                (
                    lambda ar:
                        xan_t18_eval_map_has_brs(op, tail(brs), cons([head(ar), sym("bool"), tail(ar)], acc))
                )(xan_st_app(s1, "map-has", sym("map-has"), [m_id, k_id], sym("bool")))
            )

# Evaluate `(get m k)` / `(map-get m k)` on refined `(map K P)`: present yields validated P, absent yields nil.
# local
def xan_t18_eval_map_get_brs(op, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        m_id = nth(0, al_at(b, 0))
        k_id = nth(1, al_at(b, 0))
        mk = nth(0, al_at(b, 1))
        kk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        ref_k = (xan_t18_ref_container_elem_ref(mk) if (pairp(mk) and al_eq(head(mk), sym("map"))) else None)
        if al_eq(mk, sym("empty-map")):
            return xan_t18_eval_map_get_brs(op, tail(brs), genv, cons([xan_st_false_id(), sym("null"), st], acc))
        elif (ref_k is None):
            return cons(None, ("Unsupported or unmodeled op in verified contract/body: (" + str(op) + " ...)"))
        else:
            return xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                (
                    lambda hr:
                        (
                            lambda hid:
                                (
                                    lambda s2:
                                        (
                                            lambda st_p:
                                                (
                                                    lambda st_a:
                                                        xan_let_ok(
                                                            (ps(xan_vc_prune_states([st_p], None)))(
                                                                as_(xan_vc_prune_states([st_a], None)),
                                                                pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, None))
                                                            ),
                                                            (
                                                                lambda abrs:
                                                                    xan_t18_eval_map_get_brs(op, tail(brs), genv, xan_rev_append(xan_append_fast(pbrs, abrs), acc))
                                                            )(xan_vc_sts_to_brs(as_, xan_st_false_id(), sym("null"), None))
                                                        )
                                                )(xan_st_add_teq(s2, hid, xan_st_false_id()))
                                        )(xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id()))
                                )(tail(hr))
                        )(head(hr))
                )(xan_st_app(s1, "map-has", sym("map-has"), [m_id, k_id], sym("bool")))
            )

# On surviving present states of a refined map lookup, intern `map-get(m, k)` and assume `ref-k`.
# local
def xan_t18_map_present_brs(sts, m_id, k_id, ref_k, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        base_k = xan_t12_ref_k_base(ref_k)
        vr = xan_st_app(head(sts), "map-get", sym("map-get"), [m_id, k_id], base_k)
        return xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_map_present_brs(tail(sts), m_id, k_id, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )

# Evaluate `(put m k v)` / `(map-put m k v)` on a map or vector (`put` dispatches to `vec-set` on vectors).
# local
def xan_t18_eval_put_brs(op, brs, exp_k, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        m_id = nth(0, al_at(b, 0))
        k_id = nth(1, al_at(b, 0))
        v_id = nth(2, al_at(b, 0))
        mk0 = nth(0, al_at(b, 1))
        kk = nth(1, al_at(b, 1))
        vk = nth(2, al_at(b, 1))
        st = al_at(b, 2)
        if (al_eq(op, sym("put")) and pairp(mk0) and al_eq(head(mk0), sym("vec"))):
            return xan_let_ok(
                (br(xan_t18_eval_vec_set_one(m_id, k_id, v_id, mk0, kk, vk, st, genv, op)))(),
                xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons(br, acc))
            )
        else:
            mk = (exp_k if (al_eq(mk0, sym("empty-map")) and pairp(exp_k) and al_eq(head(exp_k), sym("map"))) else (cons(sym("map"), cons(xan_t12_sym_view(xan_strip_utd(kk)), xan_t12_sym_view(xan_strip_utd(vk)))) if al_eq(mk0, sym("empty-map")) else mk0))
            ref_k = (xan_t18_ref_container_elem_ref(mk) if (pairp(mk) and al_eq(head(mk), sym("map"))) else None)
            if (not (pairp(mk) and al_eq(head(mk), sym("map")) and pairp(tail(mk)))):
                return cons(None, (str(op) + " requires parameterized (map K V) or (vec T), got " + str(mk0)))
            else:
                return xan_let_ok(
                    (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                    (xan_let_ok(
                        (s2(xan_t18_prove_elem_ref(ref_k, v_id, vk, s1, genv, (str(op) + " map value"))))(),
                        (
                            lambda ar:
                                (
                                    lambda nid:
                                        (
                                            lambda hr:
                                                (
                                                    lambda s3:
                                                        (
                                                            lambda vr:
                                                                (
                                                                    lambda s4:
                                                                        xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons([nid, mk, s4], acc))
                                                                )(xan_st_add_teq(tail(vr), head(vr), v_id))
                                                        )(xan_st_app(s3, "map-get", sym("map-get"), [nid, k_id], xan_t12_ref_k_base(ref_k)))
                                                )(xan_st_add_tne(xan_st_add_teq(tail(hr), head(hr), xan_st_true_id()), head(hr), xan_st_false_id()))
                                        )(xan_st_app(tail(ar), "map-has", sym("map-has"), [nid, k_id], sym("bool")))
                                )(head(ar))
                        )(xan_st_app(s2, "map-put", sym("map-put"), [m_id, k_id, v_id], mk))
                    ) if (not (ref_k is None)) else (cons(
                        None,
                        (str(op) + " map value type mismatch: expected " + str(tail(tail(mk))) + ", got " + str(vk))
                    ) if (not al_truthy(xan_kind_guard_compat_p(vk, tail(tail(mk)), True))) else (
                        lambda s2:
                            (
                                lambda ar:
                                    xan_t18_eval_put_brs(op, tail(brs), exp_k, genv, cons([head(ar), mk, tail(ar)], acc))
                            )(xan_st_app(s2, "map-put", sym("map-put"), [m_id, k_id, v_id], mk))
                    )(xan_t18_mark_utd_elem(s1, v_id, vk))))
                )

# Evaluate `(del m k)` / `(map-del m k)` on a refined map, preserving the universal element invariant.
# local
def xan_t18_eval_del_brs(op, brs, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        m_id = nth(0, al_at(b, 0))
        k_id = nth(1, al_at(b, 0))
        mk = nth(0, al_at(b, 1))
        kk = nth(1, al_at(b, 1))
        st = al_at(b, 2)
        if (not (pairp(mk) and
            al_eq(head(mk), sym("map")) and
            pairp(tail(mk)) and
            al_truthy(xan_t18_ref_container_kind_p(mk)))):
            return cons(None, ("Unsupported or unmodeled op in verified contract/body: (" + str(op) + " ...)"))
        else:
            return xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                (
                    lambda ar:
                        (
                            lambda nid:
                                (
                                    lambda hr:
                                        (
                                            lambda s2:
                                                xan_t18_eval_del_brs(op, tail(brs), cons([nid, mk, s2], acc))
                                        )(xan_st_add_teq(tail(hr), head(hr), xan_st_false_id()))
                                )(xan_st_app(tail(ar), "map-has", sym("map-has"), [nid, k_id], sym("bool")))
                        )(head(ar))
                )(xan_st_app(s1, "map-del", sym("map-del"), [m_id, k_id], mk))
            )

# Desugar `(map k1 v1 ... kN vN)` into nested `(map-put ... (make-map) k1 v1)` so duplicate keys never contradict.
# local
def xan_t18_desugar_map_lit(args, acc):
    if (args is None):
        return acc
    else:
        return xan_t18_desugar_map_lit(tail(tail(args)), [sym("map-put"), acc, head(args), head(tail(args))])

# Exact 2-branch evaluator for `get-or`/`map-get-or`/`vec-get-or`/`pvec-get-or`/`list-head-or` on refined containers.
def xan_t18_eval_get_or_ref(op, brs, genv, acc):
    if (brs is None):
        return cons(True, reverse(acc))
    else:
        b = head(brs)
        ids = al_at(b, 0)
        ks = al_at(b, 1)
        st = al_at(b, 2)
        if (al_eq(op, sym("map-get-or")) or al_eq(op, sym("get-or"))):
            return xan_let_ok(
                (rbs(xan_t18_get_or_map_one(op, ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )
        elif (al_eq(op, sym("vec-get-or")) or al_eq(op, sym("pvec-get-or"))):
            return xan_let_ok(
                (rbs(xan_t18_get_or_vec_one(op, ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )
        else:
            return xan_let_ok(
                (rbs(xan_t18_get_or_list_one(ids, ks, st, genv)))(),
                xan_t18_eval_get_or_ref(op, tail(brs), genv, xan_rev_append(rbs, acc))
            )

# Exact hit/miss branch split for `(get-or m k d)` on refined `(map K P)`.
# local
def xan_t18_get_or_map_one(op, ids, ks, st, genv):
    if (not al_num_eq(xan_proper_list_len(ids), 3)):
        return cons(None, (str(op) + " requires 3 args"))
    else:
        m_id = nth(0, ids)
        k_id = nth(1, ids)
        d_id = nth(2, ids)
        mk = nth(0, ks)
        kk = nth(1, ks)
        dk = nth(2, ks)
        ref_k = xan_t18_ref_container_elem_ref(mk)
        if (ref_k is None):
            return xan_vc_eval_safe_stdlib(op, [[ids, ks, st]], None)
        elif (not al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))):
            return cons(None, (str(op) + " default type mismatch"))
        else:
            return xan_let_ok(
                (s1(xan_t18_check_map_key(k_id, kk, head(tail(mk)), st, op)))(),
                (
                    lambda hr:
                        (
                            lambda hid:
                                (
                                    lambda s2:
                                        (
                                            lambda st_p:
                                                (
                                                    lambda st_a:
                                                        xan_let_ok(
                                                            (ps(xan_vc_prune_states([st_p], None)))(
                                                                as_(xan_vc_prune_states([st_a], None)),
                                                                pbrs(xan_t18_map_present_brs(ps, m_id, k_id, ref_k, genv, None))
                                                            ),
                                                            cons(True, xan_append_fast(pbrs, xan_vc_sts_to_brs(as_, d_id, dk, None)))
                                                        )
                                                )(xan_st_add_teq(s2, hid, xan_st_false_id()))
                                        )(xan_st_add_tne(xan_st_add_teq(s2, hid, xan_st_true_id()), hid, xan_st_false_id()))
                                )(tail(hr))
                        )(head(hr))
                )(xan_st_app(s1, "map-has", sym("map-has"), [m_id, k_id], sym("bool")))
            )

# Exact in-bounds, wrapped-negative, and out-of-bounds branch split for `vec-get-or` / `pvec-get-or` on refined
# `(vec P)` / `(pvec P)`, matching runtime negative-index wrap (`idx = if i < 0 then i + len else i`).
# local
def xan_t18_get_or_vec_one(op, ids, ks, st, genv):
    if (not al_num_eq(xan_proper_list_len(ids), 3)):
        return cons(None, (str(op) + " requires 3 args"))
    else:
        v_id = nth(0, ids)
        i_id = nth(1, ids)
        d_id = nth(2, ids)
        vk = nth(0, ks)
        ik = nth(1, ks)
        dk = nth(2, ks)
        tag = (sym("vec") if al_eq(op, sym("vec-get-or")) else sym("pvec"))
        ref_k = (xan_t18_ref_container_elem_ref(vk) if (pairp(vk) and al_eq(head(vk), tag)) else None)
        if (ref_k is None):
            return xan_vc_eval_safe_stdlib(op, [[ids, ks, st]], None)
        elif (not al_eq(ik, sym("int"))):
            return cons(None, (str(op) + " requires i64 index"))
        elif (not al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))):
            return cons(None, (str(op) + " default type mismatch"))
        else:
            lr = xan_st_vlen(st, v_id)
            lid = head(lr)
            s1 = tail(lr)
            st_in = xan_st_add_le(xan_st_add_le(s1, xan_lin_var_c(i_id, -1)), xan_lin_lt(i_id, lid))
            st_wr = xan_st_add_le(
                xan_st_add_le(s1, xan_lin_add(xan_lin_var(i_id), xan_lin_const(1))),
                xan_lin_add(xan_lin_var_c(i_id, -1), xan_lin_var_c(lid, -1))
            )
            st_lo = xan_st_add_le(s1, xan_lin_add(xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)), xan_lin_const(1)))
            st_hi = xan_st_add_le(s1, xan_lin_diff(lid, i_id))
            return xan_let_ok(
                (ins(xan_vc_prune_states([st_in], None)))(
                    wrs(xan_vc_prune_states([st_wr], None)),
                    outs(xan_vc_prune_states([st_lo, st_hi], None)),
                    ibrs(xan_t18_vref_inbounds_brs(ins, v_id, i_id, tag, ref_k, genv, None)),
                    wbrs(xan_t18_vref_wrapped_brs(wrs, v_id, i_id, lid, tag, ref_k, genv, None))
                ),
                cons(True, xan_append_fast(ibrs, xan_append_fast(wbrs, xan_vc_sts_to_brs(outs, d_id, dk, None))))
            )

# On surviving wrapped-negative states (`-len <= i < 0`), compute `w = i + len`, intern `vref(v, w)`, and assume `ref-k`.
# local
def xan_t18_vref_wrapped_brs(sts, v_id, i_id, lid, tag, ref_k, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        base_k = xan_t12_ref_k_base(ref_k)
        arw = xan_st_alloc_fresh(head(sts), [sym("var"), "__xan_widx", sym("int")])
        wid = head(arw)
        s1 = xan_st_add_eq_int(
            tail(arw),
            xan_lin_sub(xan_lin_var(wid), xan_lin_add(xan_lin_var(i_id), xan_lin_var(lid)))
        )
        wc = xan_vc_known_const(wid, al_at(s1, 3))
        ir = (cons(wid, s1) if (wc is None) else xan_st_int_const(s1, wc))
        vr = xan_st_app(tail(ir), ("vref:" + str(tag)), cons(sym("vref"), tag), [v_id, head(ir)], base_k)
        return xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_vref_wrapped_brs(tail(sts), v_id, i_id, lid, tag, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )

# On surviving in-bounds states of refined `vec-get-or` / `pvec-get-or`, intern `vref` and assume `ref-k`.
# local
def xan_t18_vref_inbounds_brs(sts, v_id, i_id, tag, ref_k, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        base_k = xan_t12_ref_k_base(ref_k)
        vr = xan_st_app(head(sts), ("vref:" + str(tag)), cons(sym("vref"), tag), [v_id, i_id], base_k)
        return xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(vr), tail(vr), genv)))(),
            xan_t18_vref_inbounds_brs(tail(sts), v_id, i_id, tag, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(vr), base_k, None), acc))
        )

# Exact non-empty/empty branch split for `(list-head-or xs d)` on refined `(list P)`.
# local
def xan_t18_get_or_list_one(ids, ks, st, genv):
    if (not al_num_eq(xan_proper_list_len(ids), 2)):
        return cons(None, "list-head-or requires 2 args")
    else:
        xs_id = nth(0, ids)
        d_id = nth(1, ids)
        lk = nth(0, ks)
        dk = nth(1, ks)
        ref_k = (xan_t18_ref_container_elem_ref(lk) if (pairp(lk) and al_eq(head(lk), sym("list"))) else None)
        if (ref_k is None):
            return xan_vc_eval_safe_stdlib(sym("list-head-or"), [[ids, ks, st]], None)
        elif (not al_truthy(xan_kind_compat_p(xan_strip_utd(dk), xan_t12_ref_k_base(ref_k)))):
            return cons(None, "list-head-or default type mismatch")
        else:
            lr = xan_st_vlen(st, xs_id)
            lid = head(lr)
            s1 = tail(lr)
            st_ne = xan_st_add_le(s1, xan_lin_add(xan_lin_var_c(lid, -1), xan_lin_const(1)))
            st_em = xan_st_add_eq_int(s1, xan_lin_var(lid))
            return xan_let_ok(
                (nes(xan_vc_prune_states([st_ne], None)))(
                    ems(xan_vc_prune_states([st_em], None)),
                    nbrs(xan_t18_car_nonempty_brs(nes, xs_id, ref_k, genv, None))
                ),
                cons(True, xan_append_fast(nbrs, xan_vc_sts_to_brs(ems, d_id, dk, None)))
            )

# On surviving non-empty states of refined `list-head-or`, intern `car` and assume `ref-k`.
# local
def xan_t18_car_nonempty_brs(sts, xs_id, ref_k, genv, acc):
    if (sts is None):
        return cons(True, reverse(acc))
    else:
        base_k = xan_t12_ref_k_base(ref_k)
        cr = xan_st_app(head(sts), "car", sym("car"), [xs_id], base_k)
        return xan_let_ok(
            (asts(xan_t18_assume_elem_ref(ref_k, head(cr), tail(cr), genv)))(),
            xan_t18_car_nonempty_brs(tail(sts), xs_id, ref_k, genv, xan_rev_append(xan_vc_sts_to_brs(asts, head(cr), base_k, None), acc))
        )

# Unified dispatch for Wave-T18 container operations invoked from `xan-vc-eval-app-b`.
def xan_t18_eval_op(hd, args, alen, env, st, genv, exp_k):
    if (al_eq(hd, sym("vec-ref")) or al_eq(hd, sym("at"))):
        return xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_vec_ref_brs(hd, ar, genv, None)
        )
    elif al_eq(hd, sym("vec-make")):
        if (not al_num_eq(alen, 2)):
            return cons(None, "vec-make requires 2 args")
        else:
            ref_k = (
                xan_t18_ref_container_elem_ref(exp_k)
                if (pairp(exp_k) and al_eq(head(exp_k), sym("vec")))
                else None
            )
            ek = (None if (ref_k is None) else xan_t12_ref_k_base(ref_k))
            return xan_let_ok(
                (ar(xan_vc_eval_args_typed(args, [sym("int"), ek], env, st, genv)))(),
                xan_t18_eval_vec_make_brs(ar, exp_k, genv, None)
            )
    elif al_eq(hd, sym("vec-set")):
        return xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_vec_set_brs(ar, genv, hd, None)
        )
    elif (al_eq(hd, sym("car")) or al_eq(hd, sym("cdr"))):
        if (not al_num_eq(alen, 1)):
            return cons(None, (str(hd) + " requires 1 arg"))
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_list_op_brs(hd, ar, genv, None)
            )
    elif al_eq(hd, sym("nth")):
        if (not al_num_eq(alen, 2)):
            return cons(None, "nth requires 2 args")
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_list_op_brs(hd, ar, genv, None)
            )
    elif al_eq(hd, sym("pvec-empty")):
        if (not al_num_eq(alen, 0)):
            return cons(None, "pvec-empty takes 0 args")
        else:
            pk = (exp_k if (pairp(exp_k) and al_eq(head(exp_k), sym("pvec"))) else sym("empty-pvec"))
            ar = xan_st_app(st, "pvec-empty", sym("pvec-empty"), None, pk)
            return cons(True, [[head(ar), pk, xan_st_assume_vlen(tail(ar), head(ar), 0)]])
    elif (al_eq(hd, sym("pvec-len")) or
        al_eq(hd, sym("pvec-ref")) or
        al_eq(hd, sym("pvec-set")) or
        al_eq(hd, sym("pvec-push"))):
        return xan_let_ok(
            (ar(xan_vc_eval_args(args, env, st, genv)))(),
            xan_t18_eval_pvec_op_brs(hd, ar, exp_k, genv, None)
        )
    elif al_eq(hd, sym("make-map")):
        if (not al_num_eq(alen, 0)):
            return cons(None, "make-map takes 0 args")
        else:
            mk = (exp_k if (pairp(exp_k) and al_eq(head(exp_k), sym("map"))) else sym("empty-map"))
            ar = xan_st_app(st, "map-empty", sym("map-empty"), None, mk)
            return cons(True, [[head(ar), mk, tail(ar)]])
    elif al_eq(hd, sym("map")):
        if (not al_num_eq((alen % 2), 0)):
            return cons(None, "map requires an even number of key/value arguments")
        else:
            return xan_vc_eval(xan_t18_desugar_map_lit(args, [sym("make-map")]), env, st, genv, exp_k)
    elif (al_eq(hd, sym("has")) or al_eq(hd, sym("map-has"))):
        if (not al_num_eq(alen, 2)):
            return cons(None, (str(hd) + " requires 2 args"))
        else:
            return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_t18_eval_map_has_brs(hd, ar, None))
    elif (al_eq(hd, sym("get")) or al_eq(hd, sym("map-get"))):
        if (not al_num_eq(alen, 2)):
            return cons(None, (str(hd) + " requires 2 args"))
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_map_get_brs(hd, ar, genv, None)
            )
    elif (al_eq(hd, sym("put")) or al_eq(hd, sym("map-put"))):
        if (not al_num_eq(alen, 3)):
            return cons(None, (str(hd) + " requires 3 args"))
        else:
            return xan_let_ok(
                (ar(xan_vc_eval_args(args, env, st, genv)))(),
                xan_t18_eval_put_brs(hd, ar, exp_k, genv, None)
            )
    elif (al_eq(hd, sym("del")) or al_eq(hd, sym("map-del"))):
        if (not al_num_eq(alen, 2)):
            return cons(None, (str(hd) + " requires 2 args"))
        else:
            return xan_let_ok((ar(xan_vc_eval_args(args, env, st, genv)))(), xan_t18_eval_del_brs(hd, ar, None))
    else:
        return cons(None, ("Unsupported or unmodeled op in verified contract/body: (" + str(hd) + " ...)"))

# Follow a chain of plain type aliases to see whether a symbol resolves to a refinement shape `(Base b pred...)`.
def xan_t18_rec_follow_refine(ty, aliases, depth: int):
    if (depth > 32):
        return None
    elif (not (symbolp(ty) and (not (ty is None)) and (string_downcase(str(ty)) in aliases))):
        return None
    else:
        body = aliases.get(string_downcase(str(ty)))
        if (pairp(body) and
            al_truthy(xan_proper_list_p(body)) and
            (xan_proper_list_len(body) >= 3) and
            symbolp(head(body)) and
            al_truthy(xan_name_sym_p(head(tail(body)))) and
            (not al_truthy(xan_t15_kw_p(head(tail(body))))) and
            pairp(nth(2, body))):
            return [head(body), head(tail(body)), tail(tail(body))]
        elif (symbolp(body) and (not (body is None))):
            return xan_t18_rec_follow_refine(body, aliases, al_wrap((depth + 1)))
        else:
            return None

# Append an opaque `__xan_rest` field to open-record structs so extra keys are preserved and empty `&open` is valid.
def xan_t18_rec_open_struct_fields(ri, fs):
    if al_truthy(al_at(ri, 1)):
        return fs
    else:
        return xan_append_fast(fs, [[sym("__xan_rest"), sym("int")]])

# Append a trailing `0` argument for `__xan_rest` when constructing an open-record struct from a map literal.
def xan_t18_rec_open_lit_args(ri, args):
    if al_truthy(al_at(ri, 1)):
        return args
    else:
        return xan_append_fast(args, [0])

# Field types that can never hold nil (copied predicate to keep xa_verify_t18 self-contained).
# local
def xan_t18_rec_nonnil_p(ty) -> bool:
    return (
        symbolp(ty) and
        (
            al_bool((not (ty is None))) and
            al_bool((not (member(
                string_downcase(str(ty)),
                ["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
            ) is None)))
        )
    )

# Emit contract clauses for refined record fields, narrowing non-nil optional keys via `(null __xan_v)` and linking
# their presence flag on `requires` so both `get-or` and `has` discharge optional refined fields soundly.
def xan_t18_rec_ref_clauses(head_2, ri, subj, acc):
    return xan_t18_rec_ref_fields(al_at(ri, 2), head_2, ri, subj, acc)

# Per-field loop of `xan-t18-rec-ref-clauses`.
# local
def xan_t18_rec_ref_fields(fs, head_2, ri, subj, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        kacc = xan_t15_rec_op(al_at(ri, 0), ("k" + str(al_at(f, 3))))
        hacc = xan_t15_rec_op(al_at(ri, 0), ("h" + str(al_at(f, 3))))
        nonnil_opt = (xan_t18_rec_nonnil_p(al_at(f, 2)) if (not al_truthy(al_at(f, 1))) else None)
        acc2 = xan_t18_rec_ref_preds(al_at(f, 5), head_2, kacc, hacc, al_at(f, 1), nonnil_opt, subj, acc)
        return xan_t18_rec_ref_fields(tail(fs), head_2, ri, subj, acc2)

# Emit one contract clause per refinement predicate of a record field.
# local
def xan_t18_rec_ref_preds(ps, head_2, kacc, hacc, req: bool, nonnil_opt: bool, subj, acc):
    if (ps is None):
        return acc
    else:
        g = (xan_t15_subst_sym(head(ps), sym("__xan_fld"), [kacc, subj]) if al_truthy(req) else ([
            sym("let"),
            [[sym("__xan_v"), [kacc, subj]]],
            [
                sym("or"),
                [sym("null"), sym("__xan_v")],
                xan_t15_subst_sym(head(ps), sym("__xan_fld"), sym("__xan_v"))
            ]
        ] if al_truthy(nonnil_opt) else [sym("or"), [sym("not"), [hacc, subj]], xan_t15_subst_sym(head(ps), sym("__xan_fld"), [kacc, subj])]))
        return xan_t18_rec_ref_preds(tail(ps), head_2, kacc, hacc, req, nonnil_opt, subj, cons([head_2, g], acc))

# Look up a field record by key name in a field list.
# local
def xan_t18_rec_find_field(fs, k: str):
    if (fs is None):
        return None
    elif al_equal(al_at(head(fs), 0), k):
        return head(fs)
    else:
        return xan_t18_rec_find_field(tail(fs), k)

# Build projected constructor arguments from source record `__xan_src` into open destination `dst-ri`, or error string.
# local
def xan_t18_rec_proj_args(dfs, src_ri, acc):
    if (dfs is None):
        rest_arg = (
            0
            if al_truthy(al_at(src_ri, 1))
            else [xan_t15_rec_op(al_at(src_ri, 0), "__xan_rest"), sym("__xan_src")]
        )
        return xan_append_fast(reverse(acc), [rest_arg])
    else:
        df = head(dfs)
        k = al_at(df, 0)
        sf = xan_t18_rec_find_field(al_at(src_ri, 2), k)
        if (sf is None):
            if al_truthy(al_at(df, 1)):
                return ("Type error: record is missing required key " + k)
            elif (not al_truthy(al_at(src_ri, 1))):
                return ("Type error: open record may hold key " + k + " at another type")
            else:
                return xan_t18_rec_proj_args(tail(dfs), src_ri, cons(None, cons(None, acc)))
        elif (al_truthy(al_at(df, 1)) and (not al_truthy(al_at(sf, 1)))):
            return ("Type error: optional record key " + k + " cannot satisfy required key " + k)
        elif (not al_equal(al_at(sf, 2), al_at(df, 2))):
            return ("Type error: record key " + k + " expects " + format_sexp(al_at(df, 2)) + ", got " + format_sexp(al_at(sf, 2)))
        else:
            sk = [xan_t15_rec_op(al_at(src_ri, 0), ("k" + str(al_at(sf, 3)))), sym("__xan_src")]
            sh = (
                True
                if al_truthy(al_at(sf, 1))
                else [xan_t15_rec_op(al_at(src_ri, 0), ("h" + str(al_at(sf, 3)))), sym("__xan_src")]
            )
            return xan_t18_rec_proj_args(tail(dfs), src_ri, (cons(sk, acc) if al_truthy(al_at(df, 1)) else cons(sh, cons(sk, acc))))

# Link a direct `smake` field read `gid` to its constructor argument `farg`, and when an optional field `(? T)`
# holds a non-nil `T` value, link its `union-narrow` term to `farg` and mark `gid != nil`.
def xan_t18_link_opt_smake(st, gid, farg, fk):
    s1 = xan_st_add_teq(st, gid, farg)
    if (al_truthy(xan_opt_kind_p(fk)) and al_equal(xan_term_kind(farg, al_at(s1, 1)), tail(fk))):
        inner = tail(fk)
        un = xan_st_app(s1, ("union-narrow:" + str(inner)), cons(sym("union-narrow"), inner), [gid], inner)
        s2 = xan_st_add_teq(tail(un), head(un), farg)
        if al_truthy(xan_nonnull_validated_kind_p(inner)):
            nlr = xan_st_lit(s2, None, fk)
            return xan_st_add_tne(tail(nlr), gid, head(nlr))
        else:
            return s2
    else:
        return s1

# Sound width-subtyping projection of a closed or wider open record into an open record shape `dst-k`.
# Returns `(vec t projected-expr dst-k)` on success, `(vec nil msg nil)` on type error, or `nil` when `dst-k` is closed.
def xan_t18_rec_coerce_open(expr, src_k: str, dst_k: str, rc):
    src_ri = al_map_get_or(al_at(rc, 1), src_k, None)
    dst_ri = al_map_get_or(al_at(rc, 1), dst_k, None)
    if ((src_ri is None) or (dst_ri is None) or al_truthy(al_at(dst_ri, 1))):
        return None
    else:
        pargs = xan_t18_rec_proj_args(al_at(dst_ri, 2), src_ri, None)
        if stringp(pargs):
            return [None, pargs, None]
        else:
            return [
                True,
                [
                    sym("let"),
                    [[sym("__xan_src"), expr]],
                    cons(string_to_symbol(("make-" + string_downcase(dst_k))), pargs)
                ],
                dst_k
            ]

