# [Alien pure view (python) | 149 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Joins opaque `"__unk__"` with `other`, preserving closed union only when `other` carries a negative effect obligation or typed pid.
def xa_gtyp_join_unk(d1, d2, subst):
    if (al_truthy(xa_gtyp_eff_claim_neg_p(d1, subst)) or
        al_truthy(xa_gtyp_eff_claim_neg_p(d2, subst)) or
        al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) or
        al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst))):
        return xa_gtyp_mk_or_in([d1, d2], subst)
    else:
        return "__unk__"

# True when two `"fn"` types should route through `xa-gtyp-join-fn`: always for matching arities, and under
# `--strict-types` for mismatched arities so incompatible joins fail closed instead of erasing to `any`.
# local
def xa_gtyp_join_fn_ok_p(d1, d2, subst):
    return (
        (
            (
                (
                    (
                        True
                        if al_equal(xa_list_len(nth(1, d1)), xa_list_len(nth(1, d2)))
                        else xa_gtyp_subst_strict_p(subst)
                    )
                    if al_equal(head(d2), "fn")
                    else None
                )
                if al_equal(head(d1), "fn")
                else None
            )
            if pairp(d2)
            else None
        )
        if pairp(d1)
        else None
    )

# Explicit-stack gradual join of two types (bounded by 4x `xa-gtyp-size-lim` visited nodes): widens `(any, T)` to `any`,
# preserves explicit `(? T)`, joins `"nil"` via `xa-gtyp-join-nil-with`, joins `"values"`, `"g"`, `"fn"` and same-length
# heterogeneous vector literal slots element-wise, unifies `"uv"`s, rejects two differing nominal effect arguments outright
# (invariant), splits differing `(pid M)` to a closed union (`xa-gtyp-pid-split-p`), merges heterogeneous list literal
# element types (`xa-gtyp-het-list-join`), and otherwise keeps the side the other unifies into, bottom-filled.
def xa_gtyp_join_eval(t1, t2, kstk, dyn, n, strict_p):
    n1 = (n + 1)
    _c = xa_gtyp_size_chk_in(n1, (4 * xa_gtyp_size_lim()), head(dyn))
    subst = head(dyn)
    d1 = xa_gtyp_deref_raw(t1, subst)
    d2 = xa_gtyp_deref_raw(t2, subst)
    if al_equal(d1, "__err__"):
        return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p)
    elif al_equal(d2, "__err__"):
        return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p)
    elif (al_equal(d1, "__unk__") or al_equal(d2, "__unk__")):
        return xa_gtyp_join_cont(xa_gtyp_join_unk(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (((d1 is None) or al_truthy(xa_gtyp_ea_p(d1))) and pairp(d2) and al_equal(head(d2), "eff")):
        return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p)
    elif (((d2 is None) or al_truthy(xa_gtyp_ea_p(d2))) and pairp(d1) and al_equal(head(d1), "eff")):
        return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_ea_p(d1)) or al_truthy(xa_gtyp_ea_p(d2))):
        return xa_gtyp_join_cont(xa_gtyp_join_ea(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif ((d1 is None) or (d2 is None)):
        return xa_gtyp_join_cont(xa_gtyp_join_any_claim(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_ja_p(d1)) or al_truthy(xa_gtyp_ja_p(d2))):
        return xa_gtyp_join_cont(xa_gtyp_join_ja(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif al_equal(d1, "nil"):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d2, strict_p), d1, d2, subst), kstk, dyn, n1, strict_p)
    elif al_equal(d2, "nil"):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_nil_with(d1, strict_p), d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and al_equal(head(d1), "?") and pairp(d2) and al_equal(head(d2), "?")):
        return xa_gtyp_join_eval(nth(1, d1), nth(1, d2), cons([4, (xa_nth_safe(2, d2) if al_truthy(xa_nth_safe(2, d1)) else None)], kstk), dyn, n1, strict_p)
    elif (pairp(d1) and al_equal(head(d1), "?")):
        return xa_gtyp_join_eval(nth(1, d1), d2, cons([4, xa_nth_safe(2, d1)], kstk), dyn, n1, strict_p)
    elif (pairp(d2) and al_equal(head(d2), "?")):
        return xa_gtyp_join_eval(d1, nth(1, d2), cons([4, xa_nth_safe(2, d2)], kstk), dyn, n1, strict_p)
    elif (pairp(d1) and al_equal(head(d1), "values") and pairp(d2) and al_equal(head(d2), "values")):
        a1 = nth(1, d1)
        a2 = nth(1, d2)
        expl = (al_bool((not (xa_nth_safe(2, d1) is None))) or al_bool((not (xa_nth_safe(2, d2) is None))))
        if ((a1 is None) and (a2 is None)):
            return xa_gtyp_join_cont((["values", None, True] if al_truthy(expl) else ["values", None]), kstk, dyn, n1, strict_p)
        elif (pairp(a1) and al_equal(xa_list_len(a1), xa_list_len(a2))):
            return xa_gtyp_join_eval(head(a1), head(a2), cons([3, None, tail(a1), tail(a2), expl], kstk), dyn, n1, strict_p)
        else:
            return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn, n1, strict_p)
    elif ((pairp(d1) and al_equal(head(d1), "values")) or (pairp(d2) and al_equal(head(d2), "values"))):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn, n1, strict_p)
    elif ((pairp(d1) and al_equal(head(d1), "uv")) or (pairp(d2) and al_equal(head(d2), "uv"))):
        ur = xa_gtyp_unify_one(d1, d2, dyn)
        if al_truthy(head(ur)):
            return xa_gtyp_join_cont(xa_gtyp_resolve_eval(d1, head(tail(ur)), None), kstk, tail(ur), n1, strict_p)
        else:
            return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(None, d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtrec_term_p(d1)) or al_truthy(xa_gtrec_term_p(d2))):
        jr = xa_gtrec_join(d1, d2, dyn, strict_p)
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(head(jr), d1, d2, head(tail(jr))), kstk, tail(jr), n1, strict_p)
    elif (pairp(d1) and al_equal(head(d1), "eff") and pairp(d2) and al_equal(head(d2), "eff")):
        if al_equal(xa_gtyp_fmt_eff(d1), xa_gtyp_fmt_eff(d2)):
            return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p)
        else:
            raise RuntimeError(("Type error: branches disagree on the invariant effect argument " + (xa_gtyp_fmt_eff(d1) + (" vs " + xa_gtyp_fmt_eff(d2)))))
    elif (al_truthy(strict_p) and al_truthy(xa_gtyp_pid_gradual_pair_p(d1, d2))):
        return xa_gtyp_join_cont(xa_gtyp_pid_strict_join(d1, d2), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_or_p(d1)) or
        al_truthy(xa_gtyp_or_p(d2)) or
        (not (xa_sym_join_gen(d1, d2) is None))):
        return xa_gtyp_join_cont(xa_sym_join_or(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_vn_p(d1)) or al_truthy(xa_gtyp_vn_p(d2))):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_vn(d1, d2, subst), d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (stringp(d1) and stringp(d2)):
        return xa_gtyp_join_cont(xa_gtyp_join_strs_strict(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and pairp(d2) and al_equal(head(d1), "tp") and al_equal(head(d2), "tp")):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(xa_gtyp_join_tp_tp(d1, d2, subst), d1, d2, subst), kstk, dyn, n1, strict_p)
    elif ((xa_gtyp_subst_strict_p(subst) is None) and
        ((al_truthy(xa_gtyp_vec_tp_p(d1)) and al_truthy(xa_gtyp_vec_any_p(d2, subst))) or
            (al_truthy(xa_gtyp_vec_tp_p(d2)) and al_truthy(xa_gtyp_vec_any_p(d1, subst))))):
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg("vec", d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d1))) and
        al_equal(xa_gtyp_tp_ref_kind(d1), d2)):
        return xa_gtyp_join_cont(d2, kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_tp_scalar_ref_p(xa_gtyp_tp_ref_kind(d2))) and
        al_equal(xa_gtyp_tp_ref_kind(d2), d1)):
        return xa_gtyp_join_cont(d1, kstk, dyn, n1, strict_p)
    elif al_truthy(xa_gtyp_pid_split_p(d1, d2, subst)):
        return xa_gtyp_join_cont(xa_gtyp_mk_or_in([d1, d2], subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        (al_equal(head(d1), "g") or al_equal(head(d1), "m")) and
        (al_equal(head(d2), "g") or al_equal(head(d2), "m")) and
        al_equal(nth(1, d1), nth(1, d2)) and
        al_equal(xa_list_len(nth(2, d1)), xa_list_len(nth(2, d2))) and
        pairp(nth(2, d1))):
        a1 = xa_gtyp_join_ev_args(nth(1, d1), nth(2, d1), nth(2, d2), 0, subst, None)
        a2 = xa_gtyp_join_ev_args(nth(1, d1), nth(2, d2), nth(2, d1), 0, subst, None)
        knd = (5 if (al_equal(head(d1), "m") and al_equal(head(d2), "m")) else 0)
        return xa_gtyp_join_eval(head(a1), head(a2), cons([knd, nth(1, d1), None, tail(a1), tail(a2)], kstk), dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "g") and
        al_equal(head(d2), "g") and
        al_equal(nth(1, d1), "list") and
        al_equal(xa_list_len(nth(2, d1)), 1) and
        al_equal(nth(1, d2), "pair") and
        al_equal(xa_list_len(nth(2, d2)), 2) and
        al_equal(xa_gtyp_deref(nth(1, nth(2, d2)), subst), "nil")):
        return xa_gtyp_join_eval(head(nth(2, d1)), head(nth(2, d2)), cons([0, "list", None, None, None], kstk), dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "g") and
        al_equal(head(d2), "g") and
        al_equal(nth(1, d1), "pair") and
        al_equal(xa_list_len(nth(2, d1)), 2) and
        al_equal(xa_gtyp_deref(nth(1, nth(2, d1)), subst), "nil") and
        al_equal(nth(1, d2), "list") and
        al_equal(xa_list_len(nth(2, d2)), 1)):
        return xa_gtyp_join_eval(head(nth(2, d1)), head(nth(2, d2)), cons([0, "list", None, None, None], kstk), dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "g") and
        al_equal(head(d2), "g") and
        al_equal(nth(1, d1), "list") and
        al_equal(xa_list_len(nth(2, d1)), 1) and
        al_equal(nth(1, d2), "pair") and
        al_equal(xa_list_len(nth(2, d2)), 2)):
        return xa_gtyp_join_eval(["g", "pair", [head(nth(2, d1)), d1]], d2, kstk, dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "g") and
        al_equal(head(d2), "g") and
        al_equal(nth(1, d1), "pair") and
        al_equal(xa_list_len(nth(2, d1)), 2) and
        al_equal(nth(1, d2), "list") and
        al_equal(xa_list_len(nth(2, d2)), 1)):
        return xa_gtyp_join_eval(d1, ["g", "pair", [head(nth(2, d2)), d2]], kstk, dyn, n1, strict_p)
    elif al_truthy(xa_gtyp_join_fn_ok_p(d1, d2, subst)):
        return xa_gtyp_join_fn(d1, d2, subst, kstk, dyn, n1, strict_p)
    elif (stringp(d2) and
        pairp(d1) and
        (al_equal(head(d1), "g") or al_equal(head(d1), "m")) and
        al_truthy(xa_gtyp_gradual_compat_p(d1, d2))):
        return xa_gtyp_join_cont((xa_gtyp_mk_or_in([d1, xa_gtyp_norm_base(d2)], subst) if al_truthy(xa_gtyp_eff_erase_bad_p(d1, subst)) else (d1 if ((not (strict_p is None)) and
            al_eq(xa_gtyp_inv_mode(nth(1, d1)), sym("strict")) and
            (xa_gtyp_claim_bot_p([d1], subst) is None)) else xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d2), d1, d2, subst))), kstk, dyn, n1, strict_p)
    elif (stringp(d1) and
        pairp(d2) and
        (al_equal(head(d2), "g") or al_equal(head(d2), "m")) and
        al_truthy(xa_gtyp_gradual_compat_p(d2, d1))):
        return xa_gtyp_join_cont((xa_gtyp_mk_or_in([xa_gtyp_norm_base(d1), d2], subst) if al_truthy(xa_gtyp_eff_erase_bad_p(d2, subst)) else (d2 if ((not (strict_p is None)) and
            al_eq(xa_gtyp_inv_mode(nth(1, d2)), sym("strict")) and
            (xa_gtyp_claim_bot_p([d2], subst) is None)) else xa_gtyp_join_keep_neg(xa_gtyp_norm_base(d1), d1, d2, subst))), kstk, dyn, n1, strict_p)
    elif (stringp(d2) and
        pairp(d1) and
        al_equal(head(d1), "h") and
        al_truthy(xa_gtyp_het_compat_str_p(d1, d2))):
        return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d1, xa_gtyp_norm_base(d2), subst), kstk, dyn, n1, strict_p)
    elif (stringp(d1) and
        pairp(d2) and
        al_equal(head(d2), "h") and
        al_truthy(xa_gtyp_het_compat_str_p(d2, d1))):
        return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d2, xa_gtyp_norm_base(d1), subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "h") and
        (al_equal(head(d2), "g") or al_equal(head(d2), "m")) and
        al_truthy(xa_gtyp_het_compat_g_p(d1, d2, head(dyn)))):
        return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d2), "h") and
        (al_equal(head(d1), "g") or al_equal(head(d1), "m")) and
        al_truthy(xa_gtyp_het_compat_g_p(d2, d1, head(dyn)))):
        return xa_gtyp_join_cont(xa_gtyp_join_het_keep(d2, d1, subst), kstk, dyn, n1, strict_p)
    elif (pairp(d1) and
        pairp(d2) and
        al_equal(head(d1), "h") and
        al_equal(head(d2), "h") and
        al_equal(nth(1, d1), "list") and
        al_equal(nth(1, d2), "list")):
        return xa_gtyp_join_cont(xa_gtyp_het_list_join(d1, d2, subst), kstk, dyn, n1, strict_p)
    elif (al_truthy(xa_gtyp_het_vec_slots_p(d1)) and
        al_truthy(xa_gtyp_het_vec_slots_p(d2)) and
        al_equal(xa_list_len(nth(2, d1)), xa_list_len(nth(2, d2)))):
        l1 = nth(2, d1)
        l2 = nth(2, d2)
        return xa_gtyp_join_eval(head(l1), head(l2), cons([6, None, tail(l1), tail(l2)], kstk), dyn, n1, strict_p)
    else:
        jr = xa_gtyp_join_eval_fallback(d1, d2, subst, dyn, strict_p)
        return xa_gtyp_join_cont(xa_gtyp_join_keep_neg(head(jr), d1, d2, subst), kstk, tail(jr), n1, strict_p)

# Join arm for two bare type names: numeric lattice, pair/list -> list, vec/struct -> vec, else nil.
# local
def xa_gtyp_join_strs(d1, d2):
    s1 = xa_gtyp_norm_base(d1)
    s2 = xa_gtyp_norm_base(d2)
    if al_equal(s1, s2):
        return s1
    elif (not (xa_gtyp_num_join_base(s1, s2) is None)):
        return xa_gtyp_num_join_base(s1, s2)
    elif ((al_equal(s1, "pair") and al_equal(s2, "list")) or
        (al_equal(s2, "pair") and al_equal(s1, "list"))):
        return "list"
    elif ((al_equal(s1, "vec") and al_truthy(xa_typ_is_struct_p(s2)) and (xa_trdyn_cty_name(s2) is None)) or
        (al_equal(s2, "vec") and al_truthy(xa_typ_is_struct_p(s1)) and (xa_trdyn_cty_name(s1) is None))):
        return "vec"
    else:
        return None

# Join arm for two `(tp ...)` type parameters: identical name keeps matching refined kind, otherwise closes
# to a union under `--strict-types` or bottoms to `nil` in gradual mode.
# local
def xa_gtyp_join_tp_tp(d1, d2, subst):
    if (not al_equal(nth(1, d1), nth(1, d2))):
        if al_truthy(xa_gtyp_subst_strict_p(subst)):
            return xa_gtyp_mk_or_in([xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)], subst)
        else:
            return None
    elif ((not (xa_gtyp_tp_ref_kind(d1) is None)) and
        al_equal(xa_gtyp_tp_ref_kind(d1), xa_gtyp_tp_ref_kind(d2))):
        return d1
    else:
        return ["tp", nth(1, d1)]

# Fallback join arm: try to unify each side into the other and keep the winner's bottom slots filled, or a closed
# union under `--strict-types` when a typed pid or rigid type parameter would otherwise erase to `any`.
# local
def xa_gtyp_join_eval_fallback(d1, d2, subst, dyn, strict_p):
    if al_truthy(xa_gtyp_ja_wash_p(d1, d2, subst)):
        return cons(None, dyn)
    else:
        ur = xa_gtyp_unify_one(d1, d2, dyn)
        if al_truthy(head(ur)):
            return cons(xa_gtyp_bot_keep(d1, d2, head(tail(ur))), tail(ur))
        else:
            ur2 = xa_gtyp_unify_one(d2, d1, dyn)
            if al_truthy(head(ur2)):
                return cons(xa_gtyp_bot_keep(d2, d1, head(tail(ur2))), tail(ur2))
            else:
                return cons(
                    (
                        xa_gtyp_mk_or_in([xa_gtyp_strip_vec_tp(d1), xa_gtyp_strip_vec_tp(d2)], subst)
                        if ((al_truthy(strict_p) and
                                (al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) or
                                    al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst)))) or
                            al_truthy(xa_gtyp_strict_nt_split_p(d1, d2, subst)) or
                            (al_truthy(xa_gtyp_subst_strict_p(subst)) and
                                (al_truthy(xa_gtyp_tp_closed_join_p(d1)) or
                                    al_truthy(xa_gtyp_tp_closed_join_p(d2)) or
                                    (al_truthy(xa_gtyp_type_has_tp_p(d1, subst)) and
                                        al_truthy(xa_gtyp_type_has_bare_pid_p(d2, subst))) or
                                    (al_truthy(xa_gtyp_type_has_tp_p(d2, subst)) and
                                        al_truthy(xa_gtyp_type_has_bare_pid_p(d1, subst))))))
                        else None
                    ),
                    dyn
                )

# Branch join `r` of a heterogeneous type `h` with a bare or `any`-element container, kept when `h` owes a negative
# effect obligation that `r` no longer does: a list joins as an element-less list owing both sides' obligations, any
# other container as the closed union of both sides, so the obligation survives the join.
def xa_gtyp_join_het_keep(h, r, subst):
    if ((xa_gtyp_eff_claim_neg_p(h, subst) is None) or al_truthy(xa_gtyp_eff_claim_neg_p(r, subst))):
        return r
    elif al_equal(nth(1, h), "list"):
        return xa_gtyp_mk_h("list", None, xa_gtyp_het_own_obl(h, subst))
    else:
        return xa_gtyp_mk_or_in([h, r], subst)

# Continuation step of `xa-gtyp-join-eval` rebuilding joined `"g"`, `"m"`, `"fn"`, `"values"`, heterogeneous vector and
# `"?"` type terms while threading node count `n`.
def xa_gtyp_join_cont(val, kstk, dyn, n, strict_p):
    if (kstk is None):
        return cons(val, dyn)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if (al_equal(kind, 0) or al_equal(kind, 5)):
            ndone = cons(val, nth(2, fr))
            r1 = nth(3, fr)
            r2 = nth(4, fr)
            if (r1 is None):
                return xa_gtyp_join_cont([("m" if al_equal(kind, 5) else "g"), nth(1, fr), reverse(ndone)], rem, dyn, n, strict_p)
            else:
                return xa_gtyp_join_eval(head(r1), head(r2), cons([kind, nth(1, fr), ndone, tail(r1), tail(r2)], rem), dyn, n, strict_p)
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            r1 = nth(2, fr)
            r2 = nth(3, fr)
            if (r1 is None):
                return xa_gtyp_join_eval(nth(4, fr), nth(5, fr), cons([2, reverse(ndone), nth(6, fr)], rem), dyn, n, strict_p)
            else:
                return xa_gtyp_join_eval(head(r1), head(r2), cons([1, ndone, tail(r1), tail(r2), nth(4, fr), nth(5, fr), nth(6, fr)], rem), dyn, n, strict_p)
        elif al_equal(kind, 2):
            return xa_gtyp_join_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), rem, dyn, n, strict_p)
        elif al_equal(kind, 3):
            ndone = cons(val, nth(1, fr))
            r1 = nth(2, fr)
            r2 = nth(3, fr)
            expl = nth(4, fr)
            if (r1 is None):
                return xa_gtyp_join_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), rem, dyn, n, strict_p)
            else:
                return xa_gtyp_join_eval(head(r1), head(r2), cons([3, ndone, tail(r1), tail(r2), expl], rem), dyn, n, strict_p)
        elif al_equal(kind, 6):
            ndone = cons(val, nth(1, fr))
            r1 = nth(2, fr)
            r2 = nth(3, fr)
            if (r1 is None):
                return xa_gtyp_join_cont(["h", "vec", reverse(ndone)], rem, dyn, n, strict_p)
            else:
                return xa_gtyp_join_eval(head(r1), head(r2), cons([6, ndone, tail(r1), tail(r2)], rem), dyn, n, strict_p)
        else:
            return xa_gtyp_join_cont(xa_gtyp_mk_opt_k(val, nth(1, fr)), rem, dyn, n, strict_p)

# Joins two branch types during generic inference: ignores `"__err__"`, unifies UVs, and widens gradual mismatches,
# except that a side owing a negative effect obligation keeps it (`xa-gtyp-join-top-keep-neg`).
def xa_gtyp_join2(t1, t2, dyn):
    return xa_gtyp_join_top_keep_neg(t1, t2, xa_gtyp_join_eval(t1, t2, None, dyn, 0, None))

# Joins two branch types with explicit strictness flag `strict-p` (`t` promotes `"nil"` + `T` to `(? T)`), keeping a
# negative effect obligation as `xa-gtyp-join2` does.
def xa_gtyp_join2_strict(t1, t2, dyn, strict_p):
    return xa_gtyp_join_top_keep_neg(t1, t2, xa_gtyp_join_eval(t1, t2, None, dyn, 0, strict_p))

# Rebinds a local and replaces its variant/alias facts while advancing the binding version; a fresh (non-shadowing)
# name skips the metadata updates, but a shadowing rebind always advances the version so stale aliases stay dead.
def xa_gtyp_env_rebind(vn, tp, alias, env):
    tm0 = head(env)
    shd = (xa_sb_has_p(vn, tm0) if (not (tm0 is None)) else None)
    tm = xa_avl_put(vn, tp, tm0)
    vt0 = tail(env)
    vempty = (al_bool((vt0 is None)) or al_bool(al_num_eq(al_len(vt0), 0)))
    if (not al_truthy(shd)):
        return cons(
            tm,
            (xa_avl_put((" ?al:" + vn), alias, vt0) if (not (alias is None)) else ({} if (vt0 is None) else vt0))
        )
    elif al_truthy(vempty):
        return cons(
            tm,
            map_put(({} if (alias is None) else xa_avl_put((" ?al:" + vn), alias, {})), (" ?ver:" + vn), 1)
        )
    else:
        vkey = (" ?ver:" + vn)
        ver = xa_sb_get_val(vkey, vt0)
        nver = ((ver + 1) if (al_truthy(ver) or al_truthy(xa_sb_has_p(vkey, vt0))) else 1)
        vt1 = (map_put(vt0, vn, None) if al_truthy(xa_sb_has_p(vn, vt0)) else vt0)
        akey = (" ?al:" + vn)
        vt2 = (
            map_put(vt1, akey, alias)
            if ((not (alias is None)) or al_truthy(xa_sb_has_p(akey, vt1)))
            else vt1
        )
        lkey = (" ?le:" + vn)
        vt3 = (map_put(vt2, lkey, None) if al_truthy(xa_sb_has_p(lkey, vt2)) else vt2)
        return cons(tm, map_put(vt3, vkey, nver))

# Updates a variable's generic type and invalidates variant facts or aliases from its old binding.
def xa_gtyp_env_put(vn, tp, env):
    return xa_gtyp_env_rebind(vn, tp, None, env)

# Binds `vn` to `tp` and records a version-checked immutable alias to `rhs` when `rhs` is an unmutated local symbol.
def xa_gtyp_env_put_alias(vn, tp, rhs, evalenv, mset, cenv):
    alias = (
        (
            lambda rnm:
                (
                    (
                        lambda vt:
                            (
                                cons(rnm, 0)
                                if ((vt is None) or al_num_eq(al_len(vt), 0))
                                else (lambda evh: cons(rnm, (0 if (evh is None) else tail(evh))))(xa_sb_get((" ?ver:" + rnm), vt))
                            )
                    )(tail(evalenv))
                    if ((not al_equal(rnm, vn)) and
                        (xa_sb_has_p(rnm, mset) is None) and
                        al_truthy(xa_sb_has_p(rnm, head(evalenv))))
                    else None
                )
        )(str(rhs))
        if (symbolp(rhs) and (not (rhs is None)) and (xa_sb_has_p(vn, mset) is None))
        else None
    )
    return xa_gtyp_env_rebind(vn, tp, alias, cenv)

# Propagates an ADT variant refinement along version-checked immutable `let` aliases (e.g., `match` scrutinee temps).
def xa_gtyp_refine_alias_chain(cur, rt, vfields, env1, vt1, steps):
    env2 = (env1 if (rt is None) else xa_avl_put(cur, rt, env1))
    vt2 = xa_avl_put(cur, vfields, vt1)
    ahit = (None if (steps <= 0) else xa_avl_get((" ?al:" + cur), vt2))
    if ((ahit is None) or (tail(ahit) is None)):
        return cons(env2, vt2)
    else:
        tgt = head(tail(ahit))
        ever = tail(tail(ahit))
        vh = xa_avl_get((" ?ver:" + tgt), vt2)
        aver = (0 if (vh is None) else tail(vh))
        if al_equal(aver, ever):
            return xa_gtyp_refine_alias_chain(tgt, rt, vfields, env2, vt2, (steps - 1))
        else:
            return cons(env2, vt2)

# In-place `!map` fast builder for initial function parameter environments when `env` starts empty.
# local
# !unique: tm: !map, -> !map
def xa_gtyp_env_bind_params_u(params, ptypes, tm: dict[Any, Any]) -> dict[Any, Any]:
    if (params is None):
        return tm
    else:
        return xa_gtyp_env_bind_params_u(tail(params), (None if (ptypes is None) else tail(ptypes)), map_put(tm, str(head(params)), (None if (ptypes is None) else head(ptypes))))

# Binds formal parameters to their instantiated generic types in the local generic type environment.
def xa_gtyp_env_bind_params(params, ptypes, env):
    if (params is None):
        return env
    elif ((head(env) is None) and (tail(env) is None)):
        return cons(xa_gtyp_env_bind_params_u(params, ptypes, {}), {})
    else:
        tp = (None if (ptypes is None) else head(ptypes))
        rp = (None if (ptypes is None) else tail(ptypes))
        return xa_gtyp_env_bind_params(tail(params), rp, xa_gtyp_env_put(str(head(params)), tp, env))

# Tests whether union member `m` is an instance of the ADT `dstr` (`"struct:<name>"`) a variant tag belongs to.
def xa_gtyp_adt_of_tag_p(m, dstr):
    return (
        (stringp(m) and al_equal(m, dstr)) or
        (pairp(m) and (al_equal(head(m), "g") and al_equal(("struct:" + nth(1, m)), dstr)))
    )

# Tests whether a closed-union member other than the matched ADT can never pass that ADT's `match` discriminant
# test (a vector holding the variant's tag fixnum in slot 0): non-vectors fail `vecp`, a struct keeps a header symbol
# in slot 0, and another ADT's variants carry other tags. A plain vector or tuple may hold that fixnum and a `pvec` is
# opaque to the test's flat-vector reads (rejected on it), so they (or a member of unknown kind) block narrowing.
def xa_gtyp_adt_tag_other_safe_p(m):
    k = xa_gtyp_member_kind(m)
    return (al_bool((not (k is None))) and al_bool((not al_truthy(xa_str_in(k, "vec", "tuple", "pvec")))))

# Scans a closed union's members for the single instance of ADT `dstr`, returning it when every other member
# is safe per `xa-gtyp-adt-tag-other-safe-p`, else nil. A newtype member is judged by its erased base, so one over
# `dstr` itself (which passes the discriminant test) keeps the union whole.
def xa_gtyp_adt_tag_member_loop(ms, dstr, subst, hit, st0):
    if (ms is None):
        return hit
    else:
        m = xa_gtyp_deref(head(ms), subst)
        nt = xa_mty_nt_member_p(m, st0)
        rm = (xa_mty_nt_rt_member(m, st0) if al_truthy(nt) else m)
        if (al_truthy(nt) and al_truthy(xa_gtyp_adt_of_tag_p(rm, dstr))):
            return None
        elif al_truthy(xa_gtyp_adt_of_tag_p(m, dstr)):
            if (hit is None):
                return xa_gtyp_adt_tag_member_loop(tail(ms), dstr, subst, m, st0)
            else:
                return None
        elif al_truthy((
            xa_gtyp_adt_tag_other_safe_p(xa_mty_nt_base_str(rm))
            if al_truthy(nt)
            else xa_gtyp_adt_tag_other_safe_p(m)
        )):
            return xa_gtyp_adt_tag_member_loop(tail(ms), dstr, subst, hit, st0)
        else:
            return None

# Member of a closed-union or nullable scrutinee type `vt` that a passed discriminant test for variant tag
# `tagk` proves the value has (`(? (Opt i64))` or `(or (Opt i64) str)` -> `(Opt i64)`), or nil when `vt`
# is neither or the tag cannot single one member out soundly.
def xa_gtyp_adt_tag_member(vt, tagk, st0, subst):
    dstr = xa_sb_get_val(("datatag:" + str(tagk)), st0)
    isopt = (pairp(vt) and al_equal(head(vt), "?"))
    inner = (xa_gtyp_deref(nth(1, vt), subst) if al_truthy(isopt) else vt)
    if (not stringp(dstr)):
        return None
    elif al_truthy(xa_gtyp_or_p(inner)):
        return xa_gtyp_adt_tag_member_loop(nth(1, inner), dstr, subst, None, st0)
    elif (al_truthy(isopt) and al_truthy(xa_gtyp_adt_of_tag_p(inner, dstr))):
        return inner
    else:
        return None

# Refines a generic or concrete ADT variable's per-field types in `env` for discriminant `tagk` via `__xa_data_meta`.
# A nullable or closed-union variable is first narrowed to the ADT member the passed tag test proves.
def xa_gtyp_refine_adt_var(vnm, tagk, env0, state, dyn):
    vhit = xa_avl_get(vnm, head(env0))
    if (vhit is None):
        return env0
    else:
        vt0 = xa_gtyp_deref(tail(vhit), head(dyn))
        um = xa_gtyp_adt_tag_member(vt0, tagk, state[3], head(dyn))
        vt = (vt0 if (um is None) else um)
        env = (env0 if (um is None) else xa_gtyp_env_put(vnm, um, env0))
        if ((pairp(vt) and al_equal(head(vt), "g")) or (stringp(vt) and al_truthy(xa_typ_is_struct_p(vt)))):
            isgen = (pairp(vt) and al_equal(head(vt), "g"))
            tname = (nth(1, vt) if al_truthy(isgen) else al_sub(vt, 7, al_len(vt)))
            targs = (nth(2, vt) if al_truthy(isgen) else None)
            st0 = state[3]
            dthit = xa_sb_get_val(("datatag:" + str(tagk)), st0)
            if ((not (dthit is None)) and al_equal(dthit, ("struct:" + tname))):
                dhit = xa_sb_get_val(("data:" + tname), st0)
                tm = xa_sb_get_val((" ?typmeta:" + tname), st0)
                if ((not (dhit is None)) and (not (tm is None))):
                    base = head(dhit)
                    idx = (tagk - base)
                    tparams = nth(1, tm)
                    rawvars = nth(2, tm)
                    if ((idx >= 0) and (idx < xa_list_len(rawvars))):
                        rawfields = tail(nth(idx, rawvars))
                        tmap = (xa_gtyp_bind_tmap(tparams, targs, None) if al_truthy(isgen) else None)
                        vfields = xa_gtyp_raw_list(rawfields, tmap, st0, None)
                        rt = (
                            (
                                lambda vtmap:
                                    (lambda ntargs: ["g", tname, ntargs])(xa_gtyp_uvs_from_tmap(tparams, vtmap, None))
                            )(xa_gtyp_variant_tmap(tparams, rawfields, tmap))
                            if al_truthy(isgen)
                            else None
                        )
                        return xa_gtyp_refine_alias_chain(vnm, rt, vfields, head(env), tail(env), 16)
                    else:
                        return env
                else:
                    return env
            else:
                return env
        else:
            return env

# Verifies a builtin operator symbol in a refinement guard is unshadowed (either a `__xa_b_` alias or absent
# from lexical `env` and module `funs`).
def xa_gtyp_unshadowed_bi_p(raw_hn, env, state):
    return al_or(
        xa_bi_alias_p(raw_hn),
        lambda: (
            al_bool((xa_avl_get(raw_hn, head(env)) is None)) and
            al_bool((xa_sb_get(raw_hn, state[1]) is None))
        )
    )

# Extracts `(var-name . tag-int)` from an unshadowed ADT discriminant equality test `(eq|fx=|= (vec-ref v 0) k)`.
def xa_gtyp_tag_eq_pair(condexpr, env, state):
    if (pairp(condexpr) and symbolp(head(condexpr)) and al_equal(xa_list_len(tail(condexpr)), 2)):
        rhn = str(head(condexpr))
        hn = xa_bi_name(rhn)
        if ((al_equal(hn, "eq") or al_equal(hn, "fx=") or al_equal(hn, "=")) and
            al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state))):
            a = nth(1, condexpr)
            b = nth(2, condexpr)
            if (pairp(a) and
                symbolp(head(a)) and
                al_equal(xa_bi_name(str(head(a))), "vec-ref") and
                al_truthy(xa_gtyp_unshadowed_bi_p(str(head(a)), env, state)) and
                al_equal(xa_list_len(tail(a)), 2) and
                symbolp(nth(1, a)) and
                al_equal(nth(2, a), 0) and
                numberp(b)):
                return cons(str(nth(1, a)), b)
            elif (pairp(b) and
                symbolp(head(b)) and
                al_equal(xa_bi_name(str(head(b))), "vec-ref") and
                al_truthy(xa_gtyp_unshadowed_bi_p(str(head(b)), env, state)) and
                al_equal(xa_list_len(tail(b)), 2) and
                symbolp(nth(1, b)) and
                al_equal(nth(2, b), 0) and
                numberp(a)):
                return cons(str(nth(1, b)), a)
            else:
                return None
        else:
            return None
    else:
        return None

# Tests whether a type is a function type with at least one parameter (never a valid `xa-try` thunk).
def xa_gtyp_fn_arity_pos_p(tp, dyn):
    d = xa_gtyp_deref(tp, head(dyn))
    return (pairp(d) and (al_equal(head(d), "fn") and (pairp(tail(d)) and pairp(nth(1, d)))))

# A call head still names the builtin (no local binding or module function shadows it), so a type test through it
# may narrow its argument.
def xa_gtyp_builtin_head_p(hs, env, state):
    return (al_bool((xa_sb_has_p(hs, head(env)) is None)) and al_bool((xa_sb_has_p(hs, state[1]) is None)))

# Maps a canonical union member type to the runtime kind name predicate narrowing reasons about (a record is a
# `map`), or `nil` when the member's runtime kind is not statically known (rigid type parameters, unification variables).
def xa_gtyp_member_kind(m):
    if al_equal(m, "__unk__"):
        return None
    elif stringp(m):
        if al_truthy(xa_typ_is_struct_p(m)):
            return "struct"
        elif al_truthy(xa_sym_lit_p(m)):
            return "sym"
        elif al_equal(m, "i64b"):
            return "int"
        else:
            return m
    elif (pairp(m) is None):
        return None
    elif al_equal(head(m), "fn"):
        return "fn"
    elif al_equal(head(m), "vn"):
        return nth(1, m)
    elif al_truthy(xa_gtrec_term_p(m)):
        return "map"
    elif (al_equal(head(m), "g") or al_equal(head(m), "m") or al_equal(head(m), "h")):
        c = nth(1, m)
        if al_truthy(xa_str_in(c, "list", "vec", "pvec", "map", "pair", "future", "pid", "tuple")):
            return c
        else:
            return "struct"
    else:
        return None

# `xa-gtyp-member-kind` as the runtime tests see a member: a newtype member (`xa-mty-nt-member-p`) has the kind of
# its erased base (resolved through `st0`, a record base a `map` and a tuple a `tuple` by `xa-mty-nt-base-str`; `nil`
# when the base is not known), since every test of the base passes the newtype's values as it passes the base's own.
def xa_gtyp_member_kind_st(m, st0):
    if al_truthy(xa_mty_nt_member_p(m, st0)):
        s = xa_mty_nt_base_str(xa_mty_nt_rt_member(m, st0))
        if (s is None):
            return None
        else:
            return xa_gtyp_member_kind(s)
    else:
        return xa_gtyp_member_kind(m)

# Tests whether 1-arg builtin predicate `bn` is GUARANTEED true for every value of runtime kind `k`; the
# conservative gaps (`numberp` vs `f64`, `fixnump` vs a 61..64-bit `allowbig` `i64`, `symbolp` vs `bool`, `pairp`
# vs a `list`/`pair` that may be the empty list, `vecp` vs `pvec`, `__xa_plain_vec_p` vs raw `f64`/`i64` structs)
# are what keeps false-branch union narrowing sound.
def xa_gtyp_pred_kind_must_p(bn, k):
    if (k is None):
        return None
    elif al_equal(bn, "stringp"):
        return al_equal(k, "str")
    elif al_equal(bn, "f64p"):
        return al_equal(k, "f64")
    elif al_equal(bn, "numberp"):
        return (al_equal(k, "i64") or al_equal(k, "int"))
    elif al_equal(bn, "integerp"):
        return (al_equal(k, "i64") or al_equal(k, "int"))
    elif al_equal(bn, "symbolp"):
        return al_equal(k, "sym")
    elif al_equal(bn, "slicep"):
        return al_equal(k, "slice")
    elif al_equal(bn, "strbufp"):
        return al_equal(k, "strbuf")
    elif al_equal(bn, "ext-bytes-p"):
        return al_equal(k, "ext-bytes")
    elif al_equal(bn, "mut-bytes-p"):
        return al_equal(k, "mut-bytes")
    elif al_equal(bn, "pidp"):
        return al_equal(k, "pid")
    elif al_equal(bn, "pairp"):
        return None
    elif al_equal(bn, "mapp"):
        return al_equal(k, "map")
    elif al_equal(bn, "pvecp"):
        return al_equal(k, "pvec")
    elif al_equal(bn, "functionp"):
        return al_equal(k, "fn")
    elif al_equal(bn, "futurep"):
        return al_equal(k, "future")
    elif al_equal(bn, "vecp"):
        return xa_str_in(k, "vec", "tuple", "struct")
    elif al_equal(bn, "__xa_plain_vec_p"):
        return xa_str_in(k, "vec", "tuple")
    elif al_truthy(xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp")):
        return al_equal(k, al_sub(bn, 0, (al_len(bn) - 1)))
    else:
        return None

# Tests whether 1-arg builtin predicate `bn` CAN hold for some value of runtime kind `k` (unknown kinds always can).
def xa_gtyp_pred_kind_may_p(bn, k):
    if (k is None):
        return True
    elif al_equal(bn, "numberp"):
        return xa_str_in(k, "i64", "int", "num", "f64")
    elif al_equal(bn, "integerp"):
        return xa_str_in(k, "i64", "int", "num")
    elif al_equal(bn, "fixnump"):
        return xa_str_in(k, "i64", "int", "num")
    elif al_equal(bn, "f64p"):
        return (al_equal(k, "f64") or al_equal(k, "num"))
    elif al_equal(bn, "symbolp"):
        return (al_equal(k, "sym") or al_equal(k, "bool"))
    elif al_equal(bn, "pairp"):
        return (al_equal(k, "pair") or al_equal(k, "list"))
    elif (al_equal(bn, "vecp") or al_equal(bn, "__xa_plain_vec_p")):
        return xa_str_in(k, "vec", "tuple", "struct", "pvec")
    else:
        return xa_gtyp_pred_kind_must_p(bn, k)

# Keeps every union member whose runtime kind (`xa-gtyp-member-kind-st`) can satisfy `bn` (the true-branch partition).
def xa_gtyp_or_filter_may(bn, ms, st0, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtyp_or_filter_may(bn, tail(ms), st0, (
            cons(xa_gtyp_or_refine_mem(bn, head(ms), True), acc)
            if al_truthy(xa_gtyp_pred_kind_may_p(bn, xa_gtyp_member_kind_st(head(ms), st0)))
            else acc
        ))

# Keeps every union member for which `bn` is not guaranteed true (the sound false-branch partition), refining a kept
# `num` member to the half a failed numeric predicate leaves.
def xa_gtyp_or_filter_keep(bn, ms, st0, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtyp_or_filter_keep(bn, tail(ms), st0, (
            acc
            if al_truthy(xa_gtyp_pred_kind_must_p(bn, xa_gtyp_member_kind_st(head(ms), st0)))
            else cons(xa_gtyp_or_refine_mem(bn, head(ms), None), acc)
        ))

# Narrows a closed-union local through a 1-arg builtin predicate, returning `(t . narrowed)` or `nil` when
# the branch learns nothing; `isopt` re-adds `"nil"` on the false branch because no such predicate holds for `nil`.
def xa_gtyp_narrow_or_pred(bn, ms, isopt, truth, st0):
    if al_truthy(truth):
        sel = xa_gtyp_or_filter_may(bn, ms, st0, None)
        if (sel is None):
            return None
        elif ((tail(sel) is None) and pairp(head(sel)) and al_equal(head(head(sel)), "tp")):
            rk = xa_gtyp_tp_pred_kind(bn)
            return cons(True, (head(sel) if (rk is None) else ["tp", nth(1, head(sel)), rk]))
        else:
            return cons(True, xa_gtyp_mk_or(sel))
    else:
        sel = xa_gtyp_or_filter_keep(bn, ms, st0, None)
        if al_equal(sel, ms):
            return None
        elif ((sel is None) and (isopt is None)):
            return None
        else:
            return cons(True, xa_gtyp_mk_or((cons("nil", sel) if al_truthy(isopt) else sel)))

# Tests whether a union member is exactly the concrete or generic struct/ADT named `base`.
def xa_gtyp_sp_member_must_p(base, m):
    return (
        al_equal(m, ("struct:" + base)) or
        (pairp(m) and (al_equal(head(m), "g") and al_equal(nth(1, m), base)))
    )

# Tests whether a union member could be the struct/ADT named `base`: an exact match (a newtype over `base`
# included, read through its erased base), an unknown runtime kind, or (for a BOXED struct only) a vector/tuple
# member whose slot-0 header kind can actually hold `base`'s tag (`xa-mty-vec-sym-p`).
def xa_gtyp_sp_member_may_p(base, m, boxed, subst, st0):
    k = xa_gtyp_member_kind_st(m, st0)
    rm = xa_mty_nt_rt_member(m, st0)
    return al_or(
        xa_gtyp_sp_member_must_p(base, rm),
        lambda: (
            True
            if (k is None)
            else (
                (
                    (lambda cx: xa_mty_vec_sym_p(rm, xa_mty_hdr_kind(base, cx), cx))([subst, st0])
                    if (al_equal(k, "vec") or al_equal(k, "tuple"))
                    else None
                )
                if (not (boxed is None))
                else None
            )
        )
    )

# Reports whether the struct/ADT named `base` is BOXED (a tagged vector) rather than an unboxed raw
# all-`i64` / all-`f64` struct; unknown names stay boxed, the conservative answer.
def xa_gtyp_struct_boxed_p(base, st0):
    srec = xa_sb_get_val(("struct:" + base), st0)
    if ((srec is None) or (numberp(head(srec)) is None)):
        return True
    else:
        isgen = al_bool((not (xa_sb_get_val((" ?gstruct:" + base), st0) is None)))
        isf64 = (xa_typ_all_f64_fields_p(tail(srec)) if (isgen is None) else None)
        isi64 = (
            (xa_typ_all_i64_fields_p(tail(srec)) if (isf64 is None) else None)
            if (isgen is None)
            else None
        )
        return (al_bool((isf64 is None)) and al_bool((isi64 is None)))

# True-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate. On an unboxed raw struct, which no
# plain vector can spoof, an opaque `"__unk__"` member becomes the struct itself: the test proves its value is one,
# but not that it is a value of a newtype member over the struct, so it must not merge into one.
def xa_gtyp_or_filter_sp_may(base, ms, boxed, subst, st0, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtyp_or_filter_sp_may(base, tail(ms), boxed, subst, st0, (cons(("struct:" + base), acc) if ((boxed is None) and al_equal(head(ms), "__unk__")) else (cons(head(ms), acc) if al_truthy(xa_gtyp_sp_member_may_p(base, head(ms), boxed, subst, st0)) else acc)))

# False-branch partition of a union under a `<Struct>-p` / `<Data>-p` predicate.
def xa_gtyp_or_filter_sp_keep(base, ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_gtyp_or_filter_sp_keep(base, tail(ms), (acc if al_truthy(xa_gtyp_sp_member_must_p(base, head(ms))) else cons(head(ms), acc)))

# Narrows a closed-union local through a compiler-generated struct/ADT predicate; `boxed` says whether
# the struct is a tagged vector, which decides if anonymous vector-shaped members survive the true branch.
def xa_gtyp_narrow_or_sp(base, ms, isopt, truth, boxed, subst, st0):
    if al_truthy(truth):
        sel = xa_gtyp_or_filter_sp_may(base, ms, boxed, subst, st0, None)
        if (sel is None):
            return None
        else:
            return cons(True, xa_gtyp_mk_or(sel))
    else:
        sel = xa_gtyp_or_filter_sp_keep(base, ms, None)
        if al_equal(xa_list_len(sel), xa_list_len(ms)):
            return None
        elif ((sel is None) and (isopt is None)):
            return None
        else:
            return cons(True, xa_gtyp_mk_or((cons("nil", sel) if al_truthy(isopt) else sel)))

# Narrows a local's generic type under a genuine `<Struct>-p` / `<Data>-p` test, covering nullable, closed-union (a
# fold's two-sided union included, member by member), and rigid `("tp" a)` / `("tp" a "vec")` locals; `strict`
# requires an admissible source-level positive narrowing, `boxed` marks a tagged-vector layout (which does not narrow
# rigid params under `--strict-types` because `<base>-p` is a tag-and-length check), and structs with effect claims
# (or pids/closures/generics for rigid params) are never narrowed into.
def xa_gtyp_narrow_struct_type(base, cur, truth, strict, boxed, subst, st0):
    isopt = (pairp(cur) and al_equal(head(cur), "?"))
    inner0 = (nth(1, cur) if al_truthy(isopt) else cur)
    inner = (None if al_truthy(xa_gtyp_ea_p(inner0)) else inner0)
    if al_truthy(xa_gtyp_or_p(inner)):
        return xa_gtyp_narrow_or_sp(base, nth(1, inner), isopt, truth, boxed, subst, st0)
    elif al_truthy(xa_gtyp_ja_p(inner)):
        if (al_truthy(xa_gtyp_nom_claim_p(("struct:" + base), subst)) or
            al_truthy(xa_gtyp_nom_negclaim_p(("struct:" + base), subst))):
            return None
        else:
            return xa_gtyp_narrow_struct_type(base, None, truth, strict, boxed, subst, st0)
    elif (pairp(inner) and al_equal(head(inner), "u")):
        ms = xa_gtyp_u_members([inner], None)
        if al_truthy(xa_gtyp_u_unk_member_p(ms)):
            return None
        else:
            return xa_gtyp_narrow_or_sp(base, ms, isopt, truth, boxed, subst, st0)
    elif al_truthy(truth):
        if al_truthy(xa_gtyp_sp_member_must_p(base, inner)):
            return cons(True, inner)
        elif (pairp(inner) and al_equal(head(inner), "tp")):
            rk = xa_gtyp_tp_ref_kind(inner)
            sstr = ("struct:" + base)
            if al_equal(rk, sstr):
                return cons(True, inner)
            elif (((rk is None) or al_equal(rk, "vec")) and
                (xa_gtyp_nom_claim_p(sstr, subst) is None) and
                ((strict is None) or
                    (((boxed is None) or (xa_gtyp_subst_strict_p(subst) is None)) and
                        al_truthy(xa_gtyp_struct_tp_narrow_ok_p(base, st0, subst))))):
                return cons(True, ["tp", nth(1, inner), sstr])
            else:
                return None
        elif (al_truthy(xa_gtyp_nom_claim_p(("struct:" + base), subst)) or
            al_truthy(xa_gtyp_nom_negclaim_p(("struct:" + base), subst))):
            return None
        elif (al_truthy(boxed) and
            (not (strict is None)) and
            al_truthy(xa_gtyp_subst_strict_p(subst)) and
            (not al_equal(inner, "__err__"))):
            return None
        elif ((strict is None) or
            (inner is None) or
            ((boxed is None) and al_equal(inner, "__unk__")) or
            al_equal(inner, "vec") or
            al_equal(inner, "__err__") or
            (pairp(inner) and (al_equal(head(inner), "uv") or al_equal(head(inner), "u")))):
            return cons(True, ("struct:" + base))
        else:
            return None
    elif (al_truthy(isopt) and al_truthy(xa_gtyp_sp_member_must_p(base, inner))):
        return cons(True, "nil")
    else:
        return None

# Reports whether `inner` is unknown (`any`/`__unk__`/`uv`/`u`/`__err__`) or already equal to `target` for safe positive narrowing.
def xa_gtyp_narrow_scalar_ok_p(inner, target):
    return (
        al_bool((inner is None)) or
        (
            al_equal(inner, target) or
            (
                al_equal(inner, "__err__") or
                (
                    al_equal(inner, "__unk__") or
                    (pairp(inner) and (al_equal(head(inner), "uv") or al_equal(head(inner), "u")))
                )
            )
        )
    )

# Tests whether 1-arg builtin predicate `bn` is exactly the kind test of a length-indexed vector term, so
# narrowing keeps the length index instead of collapsing to the unindexed kind.
def xa_gtyp_vn_pred_match_p(bn, inner):
    return (
        (
            al_equal(bn, (nth(1, inner) + "p")) or
            (al_equal(nth(1, inner), "vec") and al_equal(bn, "__xa_plain_vec_p"))
        )
        if al_truthy(xa_gtyp_vn_p(inner))
        else None
    )

# Names the 1-argument builtins `xa-gtyp-narrow-pred-type` actually narrows on. Every other builtin
# (`len`, `f64-vec-len`, `vec-len`, ...) only reads its argument, so a truthy result says nothing about
# the argument's type and must never narrow it (least of all to the bottom type `"__err__"`).
def xa_gtyp_narrow_pred_bn_p(bn):
    return (
        True
        if al_equal(bn, "strbufp")
        else al_or(
            xa_str_in(bn, "stringp", "f64p", "numberp", "integerp", "fixnump", "symbolp", "slicep", "pidp"),
            lambda: al_or(
                xa_str_in(bn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
                lambda: al_or(
                    xa_str_in(bn, "pvecp", "mapp", "pairp", "functionp", "futurep"),
                    lambda: xa_str_in(bn, "vecp", "__xa_plain_vec_p")
                )
            )
        )
    )

# Members of the two-sided union `("u" a b)` a fold builds (`map-fold`, `pfold`), nested two-sided and closed unions
# flattened in order.
def xa_gtyp_u_members(stk, acc):
    if (stk is None):
        return reverse(acc)
    elif (pairp(head(stk)) and al_equal(head(head(stk)), "u")):
        return xa_gtyp_u_members(cons(nth(1, head(stk)), cons(nth(2, head(stk)), tail(stk))), acc)
    elif al_truthy(xa_gtyp_or_p(head(stk))):
        return xa_gtyp_u_members(xa_rev_prepend(reverse(nth(1, head(stk))), tail(stk)), acc)
    else:
        return xa_gtyp_u_members(tail(stk), cons(head(stk), acc))

# True when a member list holds an unknown member (`any`), which would absorb a narrowed union into `any`.
def xa_gtyp_u_unk_member_p(ms):
    if (ms is None):
        return None
    elif (head(ms) is None):
        return True
    else:
        return xa_gtyp_u_unk_member_p(tail(ms))

# Narrows a fold's two-sided union `u` through 1-arg builtin predicate `bn` member by member, as a closed union narrows
# (`xa-gtyp-narrow-or-pred`): a held `functionp` keeps `(fn (Port) i64)` rather than the bare `fn` that accepts every
# argument, and a held test no member can pass leaves the branch dead (bottom). A union with an unknown member stays
# as it is, so every use still checks it member by member.
def xa_gtyp_narrow_u_pred(bn, u, isopt, truth, st0):
    ms = xa_gtyp_u_members([u], None)
    if al_truthy(xa_gtyp_u_unk_member_p(ms)):
        return None
    elif (al_truthy(truth) and (xa_gtyp_or_filter_may(bn, ms, st0, None) is None)):
        return cons(True, "__err__")
    else:
        return xa_gtyp_narrow_or_pred(bn, ms, isopt, truth, st0)

# Narrows a nominal newtype local `inner` (`"nt:<n>:<rk>"` or a generic newtype term) through 1-arg builtin predicate
# `bn` by the runtime kind of its erased base (`xa-gtyp-member-kind-st`), as a closed union narrows a newtype member: a
# held test keeps the newtype, its identity and the obligations its base owes, unless no base value can pass the test,
# which leaves the branch dead (bottom); a failed test on `(? N)` leaves `nil` only when every base value passes it.
def xa_gtyp_narrow_nt_pred(bn, inner, isopt, truth, st0):
    k = xa_gtyp_member_kind_st(inner, st0)
    if al_truthy(truth):
        return cons(True, (inner if al_truthy(xa_gtyp_pred_kind_may_p(bn, k)) else "__err__"))
    elif (al_truthy(isopt) and al_truthy(xa_gtyp_pred_kind_must_p(bn, k))):
        return cons(True, "nil")
    else:
        return None

# Narrows a local variable's type `cur` when a 1-arg builtin predicate `bn` holds (`truth=t`) or fails (`truth=nil` on `(? T)`
# or a closed union), refining rigid `("tp" a)` to `("tp" a kind)` under non-`pid` positive predicates (through a nullable
# `(? ("tp" a))` too) while keeping `pidp` closed against `(pid M)` erasure. A fold's two-sided union is filtered
# member by member and a newtype is read through its erased base (`xa-gtyp-narrow-u-pred`, `xa-gtyp-narrow-nt-pred`),
# never traded for the predicate's bare kind. A non-predicate builtin narrows nothing.
def xa_gtyp_narrow_pred_type(bn, cur, truth, st0):
    isopt = (pairp(cur) and al_equal(head(cur), "?"))
    inner0 = (nth(1, cur) if al_truthy(isopt) else cur)
    inner = (None if al_truthy(xa_gtyp_ea_p(inner0)) else inner0)
    if (xa_gtyp_narrow_pred_bn_p(bn) is None):
        return None
    elif al_truthy(xa_gtyp_or_p(inner)):
        return xa_gtyp_narrow_or_pred(bn, nth(1, inner), isopt, truth, st0)
    elif al_truthy(xa_gtyp_ja_p(inner)):
        return xa_gtyp_narrow_ja_pred(bn, inner, isopt, truth, st0)
    elif (pairp(inner) and al_equal(head(inner), "u")):
        return xa_gtyp_narrow_u_pred(bn, inner, isopt, truth, st0)
    elif al_truthy(xa_mty_nt_member_p(inner, st0)):
        return xa_gtyp_narrow_nt_pred(bn, inner, isopt, truth, st0)
    elif (pairp(inner) and al_equal(head(inner), "tp")):
        rk = (xa_gtyp_tp_pred_kind(bn) if al_truthy(truth) else None)
        if (not (rk is None)):
            return cons(True, ["tp", nth(1, inner), rk])
        else:
            return None
    elif (truth is None):
        if (al_truthy(isopt) and
            ((al_equal(bn, "stringp") and al_equal(inner, "str")) or
                (al_equal(bn, "f64p") and al_equal(inner, "f64")) or
                (al_equal(bn, "numberp") and al_truthy(xa_str_in(inner, "i64", "i64b", "int"))) or
                (al_equal(bn, "integerp") and al_truthy(xa_str_in(inner, "i64", "i64b", "int"))) or
                (al_equal(bn, "symbolp") and (al_equal(inner, "sym") or al_truthy(xa_sym_lit_p(inner)))) or
                (al_equal(bn, "slicep") and al_equal(inner, "slice")) or
                (al_equal(bn, "strbufp") and al_equal(inner, "strbuf")) or
                (al_equal(bn, "ext-bytes-p") and al_equal(inner, "ext-bytes")) or
                (al_equal(bn, "mut-bytes-p") and al_equal(inner, "mut-bytes")) or
                (al_equal(bn, "pidp") and
                    (al_equal(inner, "pid") or
                        (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "pid")))) or
                al_truthy(xa_gtyp_vn_pred_match_p(bn, inner)) or
                (al_equal(bn, "i64-vecp") and al_equal(inner, "i64-vec")) or
                (al_equal(bn, "f64-vecp") and al_equal(inner, "f64-vec")) or
                (al_equal(bn, "f32-vecp") and al_equal(inner, "f32-vec")) or
                (al_equal(bn, "i32-vecp") and al_equal(inner, "i32-vec")) or
                (al_equal(bn, "u8-vecp") and al_equal(inner, "u8-vec")) or
                (al_equal(bn, "pvecp") and
                    (al_equal(inner, "pvec") or
                        (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "pvec")))) or
                (al_equal(bn, "mapp") and
                    (al_equal(inner, "map") or
                        al_truthy(xa_gtrec_term_p(inner)) or
                        (pairp(inner) and
                            (al_equal(head(inner), "g") or al_equal(head(inner), "m")) and
                            al_equal(nth(1, inner), "map")))) or
                (al_equal(bn, "pairp") and
                    (al_equal(inner, "pair") or
                        (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "pair")))) or
                (al_equal(bn, "functionp") and
                    (al_equal(inner, "fn") or (pairp(inner) and al_equal(head(inner), "fn")))) or
                (al_equal(bn, "futurep") and
                    (al_equal(inner, "future") or
                        (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "future")))) or
                (al_equal(bn, "vecp") and
                    (al_equal(inner, "vec") or
                        (stringp(inner) and al_truthy(xa_typ_is_struct_p(inner))) or
                        (pairp(inner) and al_equal(head(inner), "h") and al_equal(nth(1, inner), "vec")) or
                        (pairp(inner) and
                            al_equal(head(inner), "g") and
                            (not al_truthy(xa_gtrec_name_p(nth(1, inner)))) and
                            (not al_truthy(xa_str_in(nth(1, inner), "list", "pair", "map", "pvec", "future", "pid")))))))):
            return cons(True, "nil")
        else:
            return None
    elif al_truthy(xa_gtyp_vn_p(inner)):
        if al_truthy(xa_gtyp_vn_pred_match_p(bn, inner)):
            return cons(True, inner)
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "stringp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "str")):
            return cons(True, "str")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "f64p"):
        if (al_equal(inner, "num") or al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f64"))):
            return cons(True, "f64")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "numberp"):
        if al_truthy(xa_str_in(inner, "i64", "i64b", "int", "num", "f64")):
            return cons(True, inner)
        elif al_equal(inner, "__unk__"):
            return cons(True, "int")
        else:
            return None
    elif al_equal(bn, "integerp"):
        if al_equal(inner, "i64"):
            return cons(True, "i64")
        elif al_truthy(xa_str_in(inner, "i64b", "int", "num")):
            return cons(True, "int")
        elif al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "int")):
            return cons(True, "int")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "fixnump"):
        if (al_truthy(xa_str_in(inner, "i64", "i64b", "int", "num")) or
            al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i64"))):
            return cons(True, "i64")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "symbolp"):
        if (al_equal(inner, "bool") or al_equal(inner, "nil")):
            return None
        elif al_truthy(xa_sym_lit_p(inner)):
            return cons(True, inner)
        elif al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "sym")):
            return cons(True, "sym")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "slicep"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "slice")):
            return cons(True, "slice")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "strbufp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "strbuf")):
            return cons(True, "strbuf")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "ext-bytes-p"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "ext-bytes")):
            return cons(True, "ext-bytes")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "mut-bytes-p"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "mut-bytes")):
            return cons(True, "mut-bytes")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "pidp"):
        if al_equal(inner, "__unk__"):
            return cons(True, "__unk__")
        elif (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "pid")):
            return cons(True, inner)
        elif al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "pid")):
            return cons(True, "pid")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "i64-vecp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i64-vec")):
            return cons(True, "i64-vec")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "f64-vecp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f64-vec")):
            return cons(True, "f64-vec")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "f32-vecp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "f32-vec")):
            return cons(True, "f32-vec")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "i32-vecp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "i32-vec")):
            return cons(True, "i32-vec")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "u8-vecp"):
        if al_truthy(xa_gtyp_narrow_scalar_ok_p(inner, "u8-vec")):
            return cons(True, "u8-vec")
        else:
            return cons(True, "__err__")
    elif al_equal(bn, "pvecp"):
        if al_equal(inner, "__unk__"):
            return cons(True, ["g", "pvec", ["__unk__"]])
        elif (al_equal(inner, "pvec") or
            (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "pvec"))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "pvec")
    elif al_equal(bn, "mapp"):
        if al_equal(inner, "__unk__"):
            return cons(True, ["g", "map", ["__unk__", "__unk__"]])
        elif (al_equal(inner, "map") or
            al_truthy(xa_gtrec_term_p(inner)) or
            (pairp(inner) and
                (al_equal(head(inner), "g") or al_equal(head(inner), "m")) and
                al_equal(nth(1, inner), "map"))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "map")
    elif al_equal(bn, "pairp"):
        if al_equal(inner, "__unk__"):
            return cons(True, ["g", "pair", ["__unk__", "__unk__"]])
        elif (al_equal(inner, "pair") or
            al_equal(inner, "list") or
            (pairp(inner) and
                (al_equal(head(inner), "g") or al_equal(head(inner), "h")) and
                (al_equal(nth(1, inner), "pair") or al_equal(nth(1, inner), "list")))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "pair")
    elif al_equal(bn, "functionp"):
        if al_equal(inner, "__unk__"):
            return cons(True, "__unk__")
        elif (al_equal(inner, "fn") or (pairp(inner) and al_equal(head(inner), "fn"))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "fn")
    elif al_equal(bn, "futurep"):
        if al_equal(inner, "__unk__"):
            return cons(True, ["g", "future", ["__unk__"]])
        elif (al_equal(inner, "future") or
            (pairp(inner) and al_equal(head(inner), "g") and al_equal(nth(1, inner), "future"))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "future")
    elif (al_equal(bn, "vecp") or al_equal(bn, "__xa_plain_vec_p")):
        if al_equal(inner, "__unk__"):
            return cons(True, ["g", "vec", ["__unk__"]])
        elif (al_equal(inner, "vec") or
            al_equal(inner, "pvec") or
            (stringp(inner) and al_truthy(xa_typ_is_struct_p(inner))) or
            (pairp(inner) and al_equal(head(inner), "h") and al_equal(nth(1, inner), "vec")) or
            (pairp(inner) and
                al_equal(head(inner), "g") and
                (not al_truthy(xa_gtrec_name_p(nth(1, inner)))) and
                (not al_truthy(xa_str_in(nth(1, inner), "list", "pair", "map", "future", "pid"))))):
            return cons(True, inner)
        elif (inner0 is None):
            return None
        else:
            return cons(True, "vec")
    else:
        return None

# Verifies that top-level `<base>-p` is the unmodified compiler-generated struct or ADT predicate (not a user redef).
def xa_gtyp_gen_pred_p(rhn, base, funs, st0):
    frec = xa_sb_get_val(rhn, funs)
    if ((frec is None) or
        (not al_equal(nth(1, frec), 1)) or
        (pairp(nth(3, frec)) is None) or
        (not (tail(nth(3, frec)) is None))):
        return None
    else:
        b0 = head(nth(3, frec))
        srec = xa_sb_get_val(("struct:" + base), st0)
        if ((not (srec is None)) and numberp(head(srec)) and (head(srec) >= 0)):
            nf = head(srec)
            tag = string_to_symbol(("__struct_" + base))
            isgen = al_bool((not (xa_sb_get_val((" ?gstruct:" + base), st0) is None)))
            isf64 = (xa_typ_all_f64_fields_p(tail(srec)) if (isgen is None) else None)
            isi64 = (
                (xa_typ_all_i64_fields_p(tail(srec)) if (isf64 is None) else None)
                if (isgen is None)
                else None
            )
            if al_truthy(isf64):
                return al_equal(b0, [sym("__xa_raw_f64_struct_p"), sym("v"), nf, [sym("quote"), tag]])
            elif al_truthy(isi64):
                return al_equal(b0, [sym("__xa_raw_i64_struct_p"), sym("v"), nf, [sym("quote"), tag]])
            else:
                return (
                    (
                        (
                            (
                                lambda p1, p2:
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        lambda p2a, p2b:
                                                                            (
                                                                                pairp(p2a) and
                                                                                (
                                                                                    symbolp(head(p2a)) and
                                                                                    (
                                                                                        al_equal(xa_bi_name(str(head(p2a))), "fx=") and
                                                                                        (
                                                                                            al_equal(xa_list_len(tail(p2a)), 2) and
                                                                                            (
                                                                                                al_equal(nth(2, p2a), (nf + 1)) and
                                                                                                (
                                                                                                    pairp(nth(1, p2a)) and
                                                                                                    (
                                                                                                        symbolp(head(nth(1, p2a))) and
                                                                                                        (
                                                                                                            al_equal(xa_bi_name(str(head(nth(1, p2a)))), "vec-len") and
                                                                                                            (
                                                                                                                al_equal(xa_list_len(tail(nth(1, p2a))), 1) and
                                                                                                                (
                                                                                                                    al_equal(nth(1, nth(1, p2a)), sym("v")) and
                                                                                                                    (
                                                                                                                        pairp(p2b) and
                                                                                                                        (
                                                                                                                            symbolp(head(p2b)) and
                                                                                                                            (
                                                                                                                                al_equal(xa_bi_name(str(head(p2b))), "eq") and
                                                                                                                                (
                                                                                                                                    al_equal(xa_list_len(tail(p2b)), 2) and
                                                                                                                                    (
                                                                                                                                        al_equal(nth(2, p2b), [sym("quote"), tag]) and
                                                                                                                                        (
                                                                                                                                            pairp(nth(1, p2b)) and
                                                                                                                                            (
                                                                                                                                                symbolp(head(nth(1, p2b))) and
                                                                                                                                                (
                                                                                                                                                    al_equal(xa_bi_name(str(head(nth(1, p2b)))), "vec-ref") and
                                                                                                                                                    (
                                                                                                                                                        al_equal(xa_list_len(tail(nth(1, p2b))), 2) and
                                                                                                                                                        (al_equal(nth(1, nth(1, p2b)), sym("v")) and al_equal(nth(2, nth(1, p2b)), 0))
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
                                                                    )(nth(1, p2), nth(2, p2))
                                                                    if al_equal(xa_list_len(tail(p2)), 2)
                                                                    else None
                                                                )
                                                                if al_equal(head(p2), sym("and"))
                                                                else None
                                                            )
                                                            if pairp(p2)
                                                            else None
                                                        )
                                                        if (al_equal(str(head(p1)), "__xa_plain_vec_p") or al_equal(xa_bi_name(str(head(p1))), "vecp"))
                                                        else None
                                                    )
                                                    if al_equal(nth(1, p1), sym("v"))
                                                    else None
                                                )
                                                if al_equal(xa_list_len(tail(p1)), 1)
                                                else None
                                            )
                                            if symbolp(head(p1))
                                            else None
                                        )
                                        if pairp(p1)
                                        else None
                                    )
                            )(nth(1, b0), nth(2, b0))
                            if al_equal(xa_list_len(tail(b0)), 2)
                            else None
                        )
                        if al_equal(head(b0), sym("and"))
                        else None
                    )
                    if pairp(b0)
                    else None
                )
        elif ((not (srec is None)) and
            numberp(head(srec)) and
            al_equal(head(srec), -1) and
            pairp(tail(srec))):
            drec = tail(srec)
            dbase = head(drec)
            dhi = (dbase + xa_list_len(nth(1, drec)))
            return al_equal(b0, [
                sym("if"),
                [sym("vecp"), sym("x")],
                [
                    sym("if"),
                    [sym(">="), [sym("vec-len"), sym("x")], 1],
                    [
                        sym("let"),
                        [[sym("__dt"), [sym("vec-ref"), sym("x"), 0]]],
                        [
                            sym("if"),
                            [sym("numberp"), sym("__dt")],
                            [sym("if"), [sym(">="), sym("__dt"), dbase], [sym("<"), sym("__dt"), dhi], None],
                            None
                        ]
                    ],
                    None
                ],
                None
            ])
        else:
            return None

# Pushes every condition in `xs` paired with polarity `truth` onto narrowing worklist `stk`.
def xa_gtyp_narrow_push(xs, truth, stk):
    if (xs is None):
        return stk
    else:
        return xa_gtyp_narrow_push(tail(xs), truth, cons(cons(head(xs), truth), stk))

# Polarity-aware flow-sensitive type narrowing for `if`, `cond`, `and`, `or` handling nullable vars,
# `(null x)`, `(not c)`, builtin type predicates, genuine `<struct>-p`/`<data>-p` predicates, and ADT tags.
def xa_gtyp_narrow_env_loop(stk, env, state, dyn):
    if (stk is None):
        return env
    else:
        it = head(stk)
        c = head(it)
        truth = tail(it)
        rem = tail(stk)
        mset = state[4]
        if (symbolp(c) and (not (c is None))):
            vnm = str(c)
            hit = (None if al_truthy(xa_sb_has_p(vnm, mset)) else xa_avl_get(vnm, head(env)))
            if (hit is None):
                return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
            else:
                cur = xa_gtyp_deref(tail(hit), head(dyn))
                if (pairp(cur) and al_equal(head(cur), "?")):
                    return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, (nth(1, cur) if al_truthy(truth) else "nil"), env), state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
        elif (not (pairp(c) and symbolp(head(c)))):
            return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
        else:
            hd = head(c)
            args = tail(c)
            __xar_case_k = hd
            if al_equal(__xar_case_k, sym("and")):
                if al_truthy(truth):
                    return xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(reverse(args), True, rem), env, state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
            elif al_equal(__xar_case_k, sym("or")):
                if (truth is None):
                    return xa_gtyp_narrow_env_loop(xa_gtyp_narrow_push(reverse(args), None, rem), env, state, dyn)
                elif (pairp(args) and (tail(args) is None)):
                    return xa_gtyp_narrow_env_loop(cons(cons(head(args), True), rem), env, state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
            elif al_equal(__xar_case_k, sym("not")):
                if (al_truthy(xa_gtyp_unshadowed_bi_p("not", env, state)) and pairp(args) and (tail(args) is None)):
                    return xa_gtyp_narrow_env_loop(cons(cons(head(args), al_bool((not al_truthy(truth)))), rem), env, state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
            elif al_equal(__xar_case_k, sym("null")):
                if (al_truthy(xa_gtyp_unshadowed_bi_p("null", env, state)) and
                    pairp(args) and
                    (tail(args) is None) and
                    symbolp(head(args)) and
                    (not (head(args) is None))):
                    vnm = str(head(args))
                    hit = (None if al_truthy(xa_sb_has_p(vnm, mset)) else xa_avl_get(vnm, head(env)))
                    if (hit is None):
                        return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                    else:
                        cur = xa_gtyp_deref(tail(hit), head(dyn))
                        if (al_truthy(truth) and
                            ((cur is None) or
                                al_equal(cur, "nil") or
                                al_equal(cur, "bool") or
                                al_equal(cur, "__err__") or
                                (pairp(cur) and
                                    (al_equal(head(cur), "?") or al_equal(head(cur), "uv") or al_equal(head(cur), "u"))))):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn)
                        elif (al_truthy(truth) and pairp(cur) and al_equal(head(cur), "tp")):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, ["tp", nth(1, cur), "nil"], env), state, dyn)
                        elif ((truth is None) and pairp(cur) and al_equal(head(cur), "?")):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, nth(1, cur), env), state, dyn)
                        else:
                            return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
            else:
                rhn = str(hd)
                bn = xa_bi_name(rhn)
                if (al_equal(bn, "not") and
                    al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) and
                    pairp(args) and
                    (tail(args) is None)):
                    return xa_gtyp_narrow_env_loop(cons(cons(head(args), al_bool((not al_truthy(truth)))), rem), env, state, dyn)
                elif (al_equal(bn, "null") and
                    al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) and
                    pairp(args) and
                    (tail(args) is None) and
                    symbolp(head(args)) and
                    (not (head(args) is None))):
                    vnm = str(head(args))
                    hit = (None if al_truthy(xa_sb_has_p(vnm, mset)) else xa_avl_get(vnm, head(env)))
                    if (hit is None):
                        return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                    else:
                        cur = xa_gtyp_deref(tail(hit), head(dyn))
                        if (al_truthy(truth) and
                            ((cur is None) or
                                al_equal(cur, "nil") or
                                al_equal(cur, "bool") or
                                al_equal(cur, "__err__") or
                                (pairp(cur) and
                                    (al_equal(head(cur), "?") or al_equal(head(cur), "uv") or al_equal(head(cur), "u"))))):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, "nil", env), state, dyn)
                        elif (al_truthy(truth) and pairp(cur) and al_equal(head(cur), "tp")):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, ["tp", nth(1, cur), "nil"], env), state, dyn)
                        elif ((truth is None) and pairp(cur) and al_equal(head(cur), "?")):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, nth(1, cur), env), state, dyn)
                        else:
                            return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                elif (pairp(args) and (tail(args) is None) and symbolp(head(args)) and (not (head(args) is None))):
                    vnm = str(head(args))
                    hit = (None if al_truthy(xa_sb_has_p(vnm, mset)) else xa_avl_get(vnm, head(env)))
                    if (hit is None):
                        return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                    else:
                        cur = xa_gtyp_deref_raw(tail(hit), head(dyn))
                        is_std_pvecp = (
                            al_equal(rhn, "pvecp") and
                            (
                                al_bool((xa_avl_get("pvecp", head(env)) is None)) and
                                (al_bool((state[13] is None)) or al_bool((xa_sb_get_val(" ?user_std:pvecp", state[3]) is None)))
                            )
                        )
                        bi_res = (
                            xa_gtyp_narrow_pred_num(bn, cur, truth, state[3])
                            if (al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) or al_truthy(is_std_pvecp))
                            else None
                        )
                        if (not (bi_res is None)):
                            return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(bi_res), env), state, dyn)
                        else:
                            rlen = al_len(rhn)
                            if (al_truthy(state[14]) and
                                (rlen > 2) and
                                al_num_eq(al_at(rhn, al_wrap((rlen - 2))), 45) and
                                (al_num_eq(al_at(rhn, al_wrap((rlen - 1))), 112) or
                                    al_num_eq(al_at(rhn, al_wrap((rlen - 1))), 80)) and
                                (xa_avl_get(rhn, head(env)) is None)):
                                low = string_downcase(rhn)
                                st0 = state[3]
                                base = al_sub(low, 0, al_wrap((rlen - 2)))
                                if ((al_truthy(xa_sb_has_p(("struct:" + base), st0)) or
                                        al_truthy(xa_sb_has_p(("data:" + base), st0))) and
                                    al_truthy(xa_gtyp_gen_pred_p(rhn, base, state[1], st0))):
                                    sres = xa_gtyp_narrow_struct_type(base, cur, truth, True, xa_gtyp_struct_boxed_p(base, st0), head(dyn), st0)
                                    if (sres is None):
                                        return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                                    else:
                                        return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(sres), env), state, dyn)
                                else:
                                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                            else:
                                return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                elif (al_truthy(truth) and
                    al_truthy(xa_str_in(bn, "has", "map-has")) and
                    al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) and
                    pairp(args) and
                    pairp(tail(args)) and
                    (tail(tail(args)) is None) and
                    symbolp(head(args)) and
                    (not (head(args) is None)) and
                    al_truthy(xa_rec_kw_lit_p(nth(1, args))) and
                    (xa_sb_has_p(str(head(args)), mset) is None)):
                    return xa_gtyp_narrow_env_loop(rem, xa_gtrec_narrow_has_env(str(head(args)), str(nth(1, nth(1, args))), env, dyn), state, dyn)
                elif (al_truthy(xa_str_in(bn, "eq", "equal")) and
                    al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) and
                    pairp(args) and
                    pairp(tail(args)) and
                    (tail(tail(args)) is None) and
                    (not (xa_sym_eq_test_pair(args, state[4]) is None))):
                    return xa_gtyp_narrow_env_loop(rem, xa_sym_narrow_eq_env(args, env, state, dyn, truth), state, dyn)
                elif (al_equal(rhn, "__xa_raw_f64_struct_p") or al_equal(rhn, "__xa_raw_i64_struct_p")):
                    spr = xa_struct_match_test_pair(c)
                    if ((spr is None) or al_truthy(xa_sb_has_p(head(spr), mset))):
                        return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                    else:
                        vnm = head(spr)
                        base = tail(spr)
                        hit = xa_avl_get(vnm, head(env))
                        if (hit is None):
                            return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                        else:
                            cur = xa_gtyp_deref_raw(tail(hit), head(dyn))
                            sres = xa_gtyp_narrow_struct_type(base, cur, truth, None, None, head(dyn), state[3])
                            if (sres is None):
                                return xa_gtyp_narrow_env_loop(rem, env, state, dyn)
                            else:
                                return xa_gtyp_narrow_env_loop(rem, xa_gtyp_env_put(vnm, tail(sres), env), state, dyn)
                elif (al_truthy(truth) and (al_truthy(state[14]) or al_equal(bn, "eq"))):
                    pr = (xa_gtyp_tag_eq_pair(c, env, state) if al_truthy(state[14]) else None)
                    if (not (pr is None)):
                        return xa_gtyp_narrow_env_loop(rem, xa_gtyp_refine_adt_var(head(pr), tail(pr), env, state, dyn), state, dyn)
                    else:
                        return xa_gtyp_narrow_env_loop(rem, xa_gtyp_narrow_struct_tag_env(c, mset, env, state, dyn), state, dyn)
                else:
                    return xa_gtyp_narrow_env_loop(rem, env, state, dyn)

# Entry point refining `env` along the truthy branch of `condexpr`.
def xa_gtyp_if_then_env(condexpr, env, state, dyn):
    return xa_gtyp_narrow_env_loop([cons(condexpr, True)], env, state, dyn)

# Entry point refining `env` along the falsy branch of `condexpr` (else-branch of `if`, subsequent `cond` arms, later `or` operands).
def xa_gtyp_if_else_env(condexpr, env, state, dyn):
    return xa_gtyp_narrow_env_loop([cons(condexpr, None)], env, state, dyn)

# Refines a generic or concrete ADT scrutinee's per-field types inside a `case` arm (supporting unshadowed
# `(vec-ref v 0)` and `match`-generated `(if _ (__xa_b_vec-ref v 0) -1)` scrutinees with non-negative tag).
def xa_gtyp_case_arm_env(scrut, cl, env, state, dyn):
    if (pairp(head(cl)) and (tail(head(cl)) is None) and numberp(head(head(cl)))):
        tagk = head(head(cl))
        is_if = (
            pairp(scrut) and
            (
                symbolp(head(scrut)) and
                (al_equal(str(head(scrut)), "if") and al_equal(xa_list_len(tail(scrut)), 3))
            )
        )
        s0 = (
            (nth(2, scrut) if ((tagk >= 0) and al_equal(nth(3, scrut), -1)) else None)
            if al_truthy(is_if)
            else scrut
        )
        rhn = (str(head(s0)) if (pairp(s0) and symbolp(head(s0))) else "")
        shn = xa_bi_name(rhn)
        if (al_equal(shn, "vec-ref") and
            al_truthy(xa_gtyp_unshadowed_bi_p(rhn, env, state)) and
            al_equal(xa_list_len(tail(s0)), 2) and
            symbolp(nth(1, s0)) and
            al_equal(nth(2, s0), 0)):
            return xa_gtyp_refine_adt_var(str(nth(1, s0)), tagk, env, state, dyn)
        else:
            return env
    else:
        return env

# True when any type-argument position `idx .. n-1` of `name` is non-covariant (`'strict`, `'inv`, or `'contra`).
def xa_gtyp_has_noncov_pos_p(name, mode, idx, n, subst):
    if (idx >= n):
        return None
    elif (not al_eq(xa_gtyp_inv_mode_at(name, mode, idx, subst), sym("cov"))):
        return True
    else:
        return xa_gtyp_has_noncov_pos_p(name, mode, (idx + 1), n, subst)

# Non-raising pass of `xa-gtyp-chk-arg-pairs` wrapped in a call-level length transaction: returns
# `(-1 . dyn')` when every argument fits and the length system commits, else `(i . dyn)` rolled back.
def xa_gtyp_arg_pairs_fit(args, exps, dyn, i):
    r = xa_gtyp_arg_pairs_fit_loop(args, exps, xa_vlu_tx_open(dyn), i)
    if (head(r) < 0):
        cr = xa_vlu_tx_commit(tail(r))
        if al_truthy(head(cr)):
            return cons(-1, tail(cr))
        else:
            return cons(0, dyn)
    else:
        return cons(head(r), dyn)

# Worker of `xa-gtyp-arg-pairs-fit` collecting length equations and gradual absorptions per argument.
def xa_gtyp_arg_pairs_fit_loop(args, exps, dyn, i):
    if ((args is None) or (exps is None)):
        return cons(-1, dyn)
    else:
        ta = head(args)
        tk = head(exps)
        if al_truthy(xa_gtyp_arg_skip_p(ta, tk, dyn)):
            return xa_gtyp_arg_pairs_fit_loop(tail(args), tail(exps), (
                cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, head(dyn))), tail(dyn))
                if (ta is None)
                else dyn
            ), (i + 1))
        else:
            ur = xa_gtyp_compat_one(ta, tk, dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_arg_pairs_fit_loop(tail(args), tail(exps), tail(ur), (i + 1))
            else:
                return cons(i, dyn)

# Moves the 0-based element `i` of `xs` to the front while keeping all other elements in their original order.
def xa_gtyp_nth_front(i, xs):
    return xa_gtyp_nth_front_loop(i, xs, None)

# Tail-recursive worker of `xa-gtyp-nth-front`.
def xa_gtyp_nth_front_loop(i, xs, acc):
    if (pairp(xs) is None):
        return xa_rev_prepend(acc, xs)
    elif (i <= 0):
        return cons(head(xs), xa_rev_prepend(acc, tail(xs)))
    else:
        return xa_gtyp_nth_front_loop((i - 1), tail(xs), cons(head(xs), acc))

# Unifies actual call argument types against expected parameter types during generic checking, raising capability
# errors on function sub-effect mismatches and type errors on all other mismatches. A gradual `any` argument skips
# the check unless the parameter makes a definite effect claim (`xa-gtyp-eff-cast-bad-p`), which it never satisfies;
# the open parameter variables it meets become `any` (`xa-gtyp-absorb-unk-deep`). Arguments unify left to right; when
# a failing argument's expected type contains an invariant, contravariant, or function parameter (directly or inside
# `(? ...)`, `(list ...)`, `(vec ...)`, `(pvec ...)`, `(or ...)`, `(values ...)`), the call is retried from the
# original substitution first with the failing argument moved to the front (handling e.g. `(two-s (Sink (? i64)) (Sink i64))`)
# and then with all non-covariant arguments partitioned first. Under `--strict-types` a successful fit then goes through
# `xa-gtyp-strict-pid-fix`, so a type variable bound to `(self)` first still takes a later `(pid M)` protocol. Message
# 18 (`xa-nt-gchk-refined-args`) runs on the original substitution and again on the one the left-to-right fit reaches,
# so an `any` argument also meets the refined newtype a later argument binds its parameter's variable to.
def xa_gtyp_chk_arg_pairs(hn, args, exps, state, dyn):
    r = (
        xa_gtyp_arg_pairs_fit(args, exps, dyn, 0)
        if al_truthy(xa_nt_gchk_refined_args(args, exps, state, dyn))
        else None
    )
    _nt = xa_nt_gchk_refined_args(args, exps, state, tail(r))
    if (head(r) < 0):
        return xa_gtyp_strict_pid_fix(hn, args, exps, state, tail(r))
    else:
        r2 = (
            (
                lambda rf:
                    (
                        rf
                        if (head(rf) < 0)
                        else (
                            lambda part:
                                xa_gtyp_arg_pairs_fit(head(part), tail(part), dyn, 0)
                        )(xa_gtyp_partition_inv_args(args, exps, head(dyn), None, None, None, None))
                    )
            )(xa_gtyp_arg_pairs_fit(xa_gtyp_nth_front(head(r), args), xa_gtyp_nth_front(head(r), exps), dyn, 0))
            if ((head(r) > 0) and al_truthy(xa_gtyp_has_inv_container_p(nth(head(r), exps), head(tail(r)))))
            else r
        )
        if (head(r2) < 0):
            return xa_gtyp_strict_pid_fix(hn, args, exps, state, tail(r2))
        else:
            return xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn)

# Raising left-to-right pass of `xa-gtyp-chk-arg-pairs`: raises capability errors on function sub-effect
# mismatches, type errors on argument mismatches (message 18 first, on the substitution the earlier arguments
# reached), and C4/C5/C6/C7 diagnostics on length transaction failure.
def xa_gtyp_chk_arg_pairs_raise(hn, args, exps, state, dyn):
    return xa_gtyp_chk_arg_pairs_raise_loop(hn, args, exps, state, xa_vlu_tx_open(dyn))

# Worker of `xa-gtyp-chk-arg-pairs-raise` running inside the opened call length transaction.
def xa_gtyp_chk_arg_pairs_raise_loop(hn, args, exps, state, dyn):
    if ((args is None) or (exps is None)):
        return xa_vlu_tx_commit_or_raise(dyn)
    else:
        ta = head(args)
        tk = head(exps)
        if al_truthy(xa_gtyp_arg_skip_p(ta, tk, dyn)):
            return xa_gtyp_chk_arg_pairs_raise_loop(hn, tail(args), tail(exps), state, (
                cons(xa_vlu_tx_absorb_type(tk, xa_gtyp_absorb_unk_deep(tk, head(dyn))), tail(dyn))
                if (ta is None)
                else dyn
            ))
        else:
            ur = xa_gtyp_compat_one(ta, tk, dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_chk_arg_pairs_raise_loop(hn, tail(args), tail(exps), state, tail(ur))
            else:
                da = xa_gtyp_deref(ta, head(dyn))
                dk = xa_gtyp_deref(tk, head(dyn))
                if (pairp(da) and
                    al_equal(head(da), "fn") and
                    pairp(dk) and
                    al_equal(head(dk), "fn") and
                    al_equal(xa_list_len(nth(1, da)), xa_list_len(nth(1, dk))) and
                    (not al_truthy(xa_gtyp_eff_sub_p(xa_gtyp_fn_eff(da), xa_gtyp_fn_eff(dk))))):
                    raise RuntimeError(("Capability error in " + (state[0] + (": function effect " + (xa_gtyp_fmt_eff(xa_gtyp_fn_eff(da)) + (" exceeds expected " + xa_gtyp_fmt_eff(xa_gtyp_fn_eff(dk))))))))
                else:
                    _nt = xa_nt_gchk_refined(ta, tk, state, dyn)
                    _w = xa_gtrec_raise_why(state, ta, tk, head(dyn))
                    raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected " + (xa_gtyp_fmt_eval(tk, head(dyn), None) + (", got " + (xa_gtyp_fmt_eval(ta, head(dyn), None) + xa_vecn_arg_len_note(da, dk, head(dyn)))))))))))

# Recognizes an unshadowed list/vector literal constructor (`(list ...)`, `(vec ...)`, a quoted proper list or
# vector, or a `#(...)` literal). The type the checker infers for such an expression lists exactly the element
# types it is built from, so a heterogeneous one may be checked element by element against its expected type.
def xa_gtyp_lit_ctor_expr_p(e, env, state):
    return (
        (
            (
                (
                    (
                        lambda hs:
                            (xa_gtyp_builtin_head_p(hs, env, state) if (al_equal(hs, "list") or al_equal(hs, "vec")) else (((xa_proper_list_p(nth(1, e)) if pairp(nth(1, e)) else None) if pairp(tail(e)) else None) if al_equal(hs, "quote") else (True if al_equal(hs, "__xa_vec_lit") else None)))
                    )(string_downcase(str(head(e))))
                    if (not (head(e) is None))
                    else None
                )
                if symbolp(head(e))
                else None
            )
            if al_truthy(xa_proper_list_p(e))
            else None
        )
        if pairp(e)
        else None
    )

# Checks a heterogeneous literal's element types `es` one by one against the element type `u` of its expected
# immutable `(list u)` / `(vec u)` container, returning `(ok . dyn)`.
def xa_gtyp_lit_elems_fit(es, u, dyn):
    if (es is None):
        return cons(True, dyn)
    else:
        ur = xa_gtyp_lit_elem_fit(head(es), u, dyn)
        if al_truthy(head(ur)):
            return xa_gtyp_lit_elems_fit(tail(es), u, tail(ur))
        else:
            return cons(None, dyn)

# One literal element type `te` against the expected element type `u` (`(ok . dyn)`): an element owing a negative
# effect obligation fits only an element type that owes one too (never `any`, a bare container or a bare `fn`, which
# would erase it); any other element meets `u` as usual (`xa-gtyp-compat-one`).
def xa_gtyp_lit_elem_fit(te, u, dyn):
    if (al_truthy(xa_gtyp_eff_claim_neg_p(te, head(dyn))) and
        (xa_gtyp_eff_claim_neg_p(u, head(dyn)) is None)):
        return cons(None, dyn)
    else:
        return xa_gtyp_compat_one(te, u, dyn)

# Accepts the list/vector literal `e`, whose inferred heterogeneous type is `ta`, as the expected `(list U)` /
# `(vec U)` type `tk` of the same constructor when every element fits `U`, so `(list 1 "a")` is a
# `(list (or i64 str))`. Only a literal qualifies: a bound variable's heterogeneous type may come from a join
# that kept one branch's element types. Returns `(ok . dyn)`, `ok` nil when the rule does not apply.
def xa_gtyp_lit_fit(e, ta, tk, env, state, dyn):
    da = xa_gtyp_deref(ta, head(dyn))
    dk = xa_gtyp_deref(tk, head(dyn))
    if (pairp(da) and
        al_equal(head(da), "h") and
        (not (xa_gtyp_het_elems(da) is None)) and
        pairp(dk) and
        al_equal(head(dk), "g") and
        al_equal(nth(1, da), nth(1, dk)) and
        (al_equal(nth(1, da), "list") or
            (al_equal(nth(1, da), "vec") and
                (not (xa_gtyp_het_distinct(xa_gtyp_het_elems(da), head(dyn), None, 0) is None)))) and
        al_equal(xa_list_len(nth(2, dk)), 1) and
        al_truthy(xa_gtyp_lit_ctor_expr_p(e, env, state))):
        return xa_gtyp_lit_elems_fit(xa_gtyp_het_elems(da), head(nth(2, dk)), dyn)
    else:
        return xa_gtyp_lit_fit_obl_list(e, da, dk, env, state, dyn)

# `xa-gtyp-lit-fit` for a `(list ...)` literal `e` whose inferred type `da` is an element-less heterogeneous list
# owing obligations (slot 3) against an expected `(list U)` `dk` (xa-gtyp-lit-fit-obl), else `(nil . dyn)`.
def xa_gtyp_lit_fit_obl_list(e, da, dk, env, state, dyn):
    if (pairp(da) and
        al_equal(head(da), "h") and
        al_equal(nth(1, da), "list") and
        pairp(xa_gtyp_het_obl(da)) and
        pairp(dk) and
        al_equal(head(dk), "g") and
        al_equal(nth(1, dk), "list") and
        al_equal(xa_list_len(nth(2, dk)), 1) and
        al_truthy(xa_gtyp_lit_ctor_expr_p(e, env, state)) and
        al_equal(xa_bi_name(string_downcase(str(head(e)))), "list")):
        return xa_gtyp_lit_fit_obl(tail(e), head(nth(2, dk)), env, state, dyn)
    else:
        return cons(None, dyn)

# `xa-gtyp-lit-fit` for an element-less `(list e1 ... en)` literal owing obligations (`("h" "list" nil obl)`): the
# element forms `es` are typed again one by one and each must fit `u`, so a declared `(list (or i64 (fn ...)))`
# binder keeps the claim of every element. Returns `(ok . dyn)`.
def xa_gtyp_lit_fit_obl(es, u, env, state, dyn):
    if (es is None):
        return cons(True, dyn)
    else:
        er = xa_gtyp_eval(head(es), env, None, state, dyn)
        ur = xa_gtyp_lit_elem_fit(head(er), u, tail(er))
        if al_truthy(head(ur)):
            return xa_gtyp_lit_fit_obl(tail(es), u, env, state, tail(ur))
        else:
            return cons(None, dyn)

# Replaces the type of every list/vector literal argument that `xa-gtyp-lit-fit` accepts with its expected type,
# so the ordinary argument check that follows sees a fitting container (under `--strict-types` any typed `(pid M)`
# inside the literal still updates bare-`pid` type variables before replacement and keeps the original literal type
# when an un-rebound bare `pid` erasure remains so the call check rejects it), and gives an inline `lambda` argument
# a provisional result variable (`xa-gtyp-lam-arg-provisional`); returns `(arg-types . dyn)`.
def xa_gtyp_lit_args(exprs, tas, tks, env, state, dyn, acc):
    if ((pairp(exprs) is None) or (tas is None) or (tks is None)):
        return cons(xa_append_fast(reverse(acc), tas), dyn)
    else:
        fr = xa_gtyp_lit_fit(head(exprs), head(tas), head(tks), env, state, dyn)
        if al_truthy(head(fr)):
            dyn1 = tail(fr)
            dyn2 = (
                (
                    lambda rb:
                        (tail(rb) if al_truthy(head(rb)) else dyn1)
                )(xa_gtyp_strict_pid_rebind_loop([cons(head(tas), head(tks))], dyn1, 0, None))
                if (al_truthy(state[10]) and al_truthy(xa_gtyp_type_has_typed_pid_p(head(tas), head(dyn1))))
                else dyn1
            )
            keep_orig = (
                xa_gtyp_strict_pid_bare_erasure_loop([cons(head(tas), head(tks))], dyn2, 0)
                if al_truthy(state[10])
                else None
            )
            return xa_gtyp_lit_args(tail(exprs), tail(tas), tail(tks), env, state, dyn2, cons((head(tas) if al_truthy(keep_orig) else head(tks)), acc))
        else:
            pr = xa_gtyp_lam_arg_provisional(head(exprs), head(tas), head(tks), dyn)
            return xa_gtyp_lit_args(tail(exprs), tail(tas), tail(tks), env, state, tail(pr), cons(head(pr), acc))

# Gives an inline `lambda` argument `e` without a declared return type, whose body's type is still unknown (`nil`),
# a fresh result variable while it meets an expected function type `tk` of its arity: `xa-gtyp-refine-lambda-args`
# re-checks that body against the expected result right after the call's arguments unify, so the provisional `nil`
# must not absorb the expected result's variables into `any` (`xa-gtyp-absorb-unk-deep`) the way a function value
# of unknown result type does. Returns `(type . dyn)`.
def xa_gtyp_lam_arg_provisional(e, ta, tk, dyn):
    da = xa_gtyp_deref(ta, head(dyn))
    dk = xa_gtyp_unwrap_opt(tk, head(dyn))
    if (pairp(e) and
        symbolp(head(e)) and
        al_equal(str(head(e)), "lambda") and
        pairp(tail(e)) and
        pairp(tail(tail(e))) and
        pairp(da) and
        al_equal(head(da), "fn") and
        (nth(2, da) is None) and
        pairp(dk) and
        al_equal(head(dk), "fn") and
        al_equal(xa_list_len(nth(1, e)), xa_list_len(nth(1, dk))) and
        (nth(2, xa_parse_lambda_hdr(tail(e))) is None)):
        gid = tail(dyn)
        return cons(xa_gtyp_mk_fn(nth(1, da), ["uv", gid], xa_gtyp_fn_eff(da)), cons(head(dyn), (gid + 1)))
    else:
        return cons(ta, dyn)

# Unifies builtin call arguments, skipping unconstrained actuals before consulting the signature table.
# `symbol-to-string` also accepts the bool and nil singletons alongside symbols, and open unification
# variables stay unbound against widening numeric supertypes (`int`/`num`) so they are not over-widened.
def xa_gtyp_chk_bi_args(hn, argc, args, idx, state, dyn):
    if (args is None):
        return dyn
    else:
        ta = head(args)
        tk = (None if (ta is None) else xa_gtyp_norm_base(xa_typ_builtin_arg_type(hn, argc, idx)))
        da = (None if (tk is None) else xa_gtyp_deref(ta, head(dyn)))
        if ((tk is None) or
            ((al_equal(tk, "int") or al_equal(tk, "num")) and pairp(da) and al_equal(head(da), "uv")) or
            (al_equal(hn, "symbol-to-string") and
                al_equal(argc, 1) and
                (al_equal(da, "bool") or al_equal(da, "nil")))):
            return xa_gtyp_chk_bi_args(hn, argc, tail(args), (idx + 1), state, dyn)
        else:
            ur = xa_gtyp_compat_one(ta, tk, dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_chk_bi_args(hn, argc, tail(args), (idx + 1), state, tail(ur))
            else:
                raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected " + (xa_gtyp_fmt_eval(tk, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(ta, head(dyn), None)))))))))

# Tests whether a dereferenced type term is any kind of list (`"list"`, `("g" "list" _)`, `("h" "list")`).
def xa_gtyp_is_list_like_p(t0):
    return (
        al_equal(t0, "list") or
        (
            pairp(t0) and
            ((al_equal(head(t0), "g") or al_equal(head(t0), "h")) and al_equal(nth(1, t0), "list"))
        )
    )

# Tests whether a dereferenced type term is any kind of vector (`"vec"`, `("g" "vec"|"tuple" _)`, `("h" "vec" _)`).
def xa_gtyp_is_vec_like_p(t0):
    return (
        al_equal(t0, "vec") or
        (
            (pairp(t0) and (al_equal(head(t0), "h") and al_equal(nth(1, t0), "vec"))) or
            (
                pairp(t0) and
                (al_equal(head(t0), "g") and (al_equal(nth(1, t0), "vec") or al_equal(nth(1, t0), "tuple")))
            )
        )
    )

# Joins a non-empty list of element types under `dyn`, promoting `nil` + `T` to `(? T)`, widening mixed
# list-of-lists / vec-of-vecs to `"list"` / `"vec"`, keeping typed pids of differing protocols apart as their
# closed union, and returning `"__het__"` on unrelated concrete conflicts. A kept element type has its bottom slots
# filled from the other (`xa-gtyp-bot-keep`), and under `--strict-types` (`strict-p`) a typed pid joined with a bare
# lifecycle-only `pid` keeps its protocol at top level and recursively across nested containers whichever comes first.
def xa_gtyp_join_list_loop(xs, acc, hasany, dyn, strict_p):
    if (xs is None):
        return cons((["ea"] if al_eq(hasany, sym("ea")) else (None if al_truthy(hasany) else acc)), dyn)
    else:
        subst = head(dyn)
        d1 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(acc, subst)))
        d2 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(head(xs), subst)))
        if al_equal(d2, "__err__"):
            return xa_gtyp_join_list_loop(tail(xs), d1, hasany, dyn, strict_p)
        elif al_equal(d1, "__err__"):
            return xa_gtyp_join_list_loop(tail(xs), d2, hasany, dyn, strict_p)
        elif al_truthy(xa_gtyp_ea_p(d2)):
            return xa_gtyp_join_list_loop(tail(xs), d1, sym("ea"), dyn, strict_p)
        elif al_truthy(xa_gtyp_ea_p(d1)):
            return xa_gtyp_join_list_loop(tail(xs), d2, sym("ea"), dyn, strict_p)
        elif (d2 is None):
            return xa_gtyp_join_list_loop(tail(xs), d1, (sym("ea") if al_eq(hasany, sym("ea")) else True), dyn, strict_p)
        elif (d1 is None):
            return xa_gtyp_join_list_loop(tail(xs), d2, (sym("ea") if al_eq(hasany, sym("ea")) else True), dyn, strict_p)
        elif al_truthy(xa_gtyp_ja_wash_p(d1, d2, subst)):
            jr = xa_gtyp_join2_strict(d1, d2, dyn, strict_p)
            if ((head(jr) is None) or al_truthy(xa_gtyp_ja_p(head(jr)))):
                return cons("__het__", tail(jr))
            else:
                return xa_gtyp_join_list_loop(tail(xs), head(jr), hasany, tail(jr), strict_p)
        elif (al_truthy(xa_gtyp_ja_p(d1)) or al_truthy(xa_gtyp_ja_p(d2))):
            return xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_ja([d1, d2]), hasany, dyn, strict_p)
        elif (al_equal(d1, "nil") and al_equal(d2, "nil")):
            return xa_gtyp_join_list_loop(tail(xs), "nil", hasany, dyn, strict_p)
        elif al_equal(d1, "nil"):
            return xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_opt_k(d2, True), hasany, dyn, strict_p)
        elif al_equal(d2, "nil"):
            return xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_opt_k(d1, True), hasany, dyn, strict_p)
        elif (((pairp(d1) and al_equal(head(d1), "uv")) or (pairp(d2) and al_equal(head(d2), "uv"))) and
            (not al_equal(d1, d2))):
            return xa_gtyp_join_list_loop(tail(xs), d1, (sym("ea") if al_eq(hasany, sym("ea")) else True), dyn, strict_p)
        elif (al_truthy(strict_p) and al_truthy(xa_gtyp_pid_gradual_pair_p(d1, d2))):
            return xa_gtyp_join_list_loop(tail(xs), xa_gtyp_pid_strict_join(d1, d2), hasany, dyn, strict_p)
        else:
            ur = xa_gtyp_unify_one(d1, d2, dyn)
            if al_truthy(head(ur)):
                mr = xa_gtyp_strict_pid_merge2(d1, d2, d2, tail(ur), strict_p)
                return xa_gtyp_join_list_loop(tail(xs), head(mr), hasany, tail(mr), strict_p)
            else:
                ur2 = xa_gtyp_unify_one(d2, d1, dyn)
                if al_truthy(head(ur2)):
                    mr = xa_gtyp_strict_pid_merge2(d1, d2, d1, tail(ur2), strict_p)
                    return xa_gtyp_join_list_loop(tail(xs), head(mr), hasany, tail(mr), strict_p)
                elif (al_truthy(strict_p) and
                    al_truthy(xa_gtyp_type_has_typed_pid_p(d1, subst)) and
                    al_truthy(xa_gtyp_type_has_typed_pid_p(d2, subst))):
                    jr = xa_gtyp_join_eval(d1, d2, None, dyn, 0, True)
                    if ((not (head(jr) is None)) and
                        (not al_truthy(xa_gtyp_ja_p(head(jr)))) and
                        al_truthy(xa_gtyp_type_has_typed_pid_p(head(jr), head(tail(jr))))):
                        return xa_gtyp_join_list_loop(tail(xs), head(jr), hasany, tail(jr), strict_p)
                    elif (al_truthy(xa_gtyp_is_list_like_p(d1)) and al_truthy(xa_gtyp_is_list_like_p(d2))):
                        return xa_gtyp_join_list_loop(tail(xs), "list", hasany, dyn, strict_p)
                    elif (al_truthy(xa_gtyp_is_vec_like_p(d1)) and al_truthy(xa_gtyp_is_vec_like_p(d2))):
                        return xa_gtyp_join_list_loop(tail(xs), "vec", hasany, dyn, strict_p)
                    else:
                        return cons("__het__", dyn)
                elif (al_truthy(xa_gtyp_is_list_like_p(d1)) and al_truthy(xa_gtyp_is_list_like_p(d2))):
                    return xa_gtyp_join_list_loop(tail(xs), "list", hasany, dyn, strict_p)
                elif (al_truthy(xa_gtyp_is_vec_like_p(d1)) and al_truthy(xa_gtyp_is_vec_like_p(d2))):
                    return xa_gtyp_join_list_loop(tail(xs), "vec", hasany, dyn, strict_p)
                elif (al_truthy(xa_gtyp_typed_pids_p(d1)) and al_truthy(xa_gtyp_typed_pids_p(d2))):
                    return xa_gtyp_join_list_loop(tail(xs), xa_gtyp_mk_or_in([d1, d2], subst), hasany, dyn, strict_p)
                else:
                    return cons("__het__", dyn)

# Tests whether a dereferenced type is a typed pid `(pid M)`, a closed union of typed pids, or a nullable one
# (a `nil` element joined first), so a container literal mixing protocols types its elements as their union
# instead of the gradual heterogeneous `any`.
def xa_gtyp_typed_pids_p(d):
    if al_truthy(xa_gtyp_or_p(d)):
        return xa_gtyp_typed_pid_all_p(nth(1, d))
    elif (pairp(d) and al_equal(head(d), "?") and pairp(tail(d))):
        return xa_gtyp_typed_pids_p(nth(1, d))
    else:
        return (pairp(d) and (al_equal(head(d), "g") and al_equal(nth(1, d), "pid")))

# Tests whether every closed-union member is a typed pid `(pid M)`.
def xa_gtyp_typed_pid_all_p(ms):
    if (ms is None):
        return True
    elif (pairp(head(ms)) and al_equal(head(head(ms)), "g") and al_equal(nth(1, head(ms)), "pid")):
        return xa_gtyp_typed_pid_all_p(tail(ms))
    else:
        return None

# Entry point joining element types of a container literal into a single element type, `nil`, or `"__het__"`;
# `strict-p` is the module's `--strict-types` flag (see `xa-gtyp-join-list-loop`).
def xa_gtyp_join_list(xs, dyn, strict_p):
    if (xs is None):
        return cons(None, dyn)
    else:
        d0 = xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref_raw(head(xs), head(dyn))))
        return xa_gtyp_join_list_keep_neg(xs, xa_gtyp_join_list_loop(tail(xs), d0, (sym("ea") if al_truthy(xa_gtyp_ea_p(d0)) else (True if (d0 is None) else None)), dyn, strict_p))

# Join answer `jr` of the element types `xs`, made `"__het__"` when an element owes a negative effect obligation the
# joined type no longer owes (an `any` sibling, or two list-like or vec-like elements widened to a bare container),
# so the literal keeps each element's type (`xa-gtyp-mk-het-list` collects the obligation, a vector its slots).
def xa_gtyp_join_list_keep_neg(xs, jr):
    r = head(jr)
    subst = head(tail(jr))
    if (al_equal(r, "__het__") or
        al_equal(r, "__err__") or
        al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) or
        (xa_gtyp_any_neg_p(xs, subst) is None)):
        return jr
    else:
        return cons("__het__", tail(jr))

# Infers the container type of an untagged `(vec ...)` call from its element types (`("g" "vec" (T) arg_vals)`
# or `("h" "vec" arg_vals)`), preserving per-slot literal types for fixed-arity `(tuple ...)` checking; `strict-p`
# is the `--strict-types` flag of the element join.
def xa_gtyp_eval_vec_elems(arg_vals, dyn, strict_p):
    if (arg_vals is None):
        gid = tail(dyn)
        return cons(["g", "vec", [["uv", gid]], sym("empty")], cons(head(dyn), (gid + 1)))
    else:
        jr = xa_gtyp_join_list(arg_vals, dyn, strict_p)
        jt = head(jr)
        dyn1 = tail(jr)
        if al_equal(jt, "__het__"):
            return cons(["h", "vec", arg_vals], dyn1)
        elif al_equal(jt, "__err__"):
            gid = tail(dyn1)
            return cons(["g", "vec", [["uv", gid]], arg_vals], cons(head(dyn1), (gid + 1)))
        elif (jt is None):
            return cons(["g", "vec", [None], arg_vals], dyn1)
        else:
            return cons(["g", "vec", [jt], arg_vals], dyn1)

# Replaces any unbound unification variables `("uv" ...)` left after constructor argument unification with
# `nil` (`any`) while preserving phantom bottom `"__err__"` slots (e.g. `None`) and concrete types.
def xa_gtyp_erase_unbound_uvs(uvs, subst, acc):
    if (uvs is None):
        return reverse(acc)
    else:
        d = xa_gtyp_deref(head(uvs), subst)
        return xa_gtyp_erase_unbound_uvs(tail(uvs), subst, cons((None if (pairp(d) and al_equal(head(d), "uv")) else d), acc))

# Checks element-wise whether a candidate `(vec tag ...)` argument type list statically satisfies expected
# field types without throwing on mismatch; returns `(ok . updated-dyn)`.
def xa_gtyp_vec_fields_fit_loop(vals, exps, dyn):
    if (vals is None):
        return cons(True, dyn)
    else:
        subst = head(dyn)
        da = xa_gtyp_deref(head(vals), subst)
        dk = xa_gtyp_deref(head(exps), subst)
        if ((dk is None) or al_equal(dk, "bool")):
            return xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), dyn)
        elif (pairp(dk) and al_equal(head(dk), "uv")):
            if (da is None):
                return xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), cons(xa_gtyp_absorb_unk_deep(dk, subst), tail(dyn)))
            else:
                ur = xa_gtyp_unify_one(da, dk, dyn)
                if al_truthy(head(ur)):
                    return xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), tail(ur))
                else:
                    return cons(None, dyn)
        elif ((da is None) or al_equal(da, "__err__")):
            return cons(None, dyn)
        elif (stringp(dk) and stringp(da) and (not al_equal(dk, da))):
            return cons(None, dyn)
        else:
            ur = xa_gtyp_compat_one(da, dk, dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_vec_fields_fit_loop(tail(vals), tail(exps), tail(ur))
            else:
                return cons(None, dyn)

# Verifies length parity and element-wise static type fit for a candidate struct/ADT `(vec ...)` call.
def xa_gtyp_vec_fields_fit_p(vals, exps, dyn):
    if (not al_equal(xa_list_len(vals), xa_list_len(exps))):
        return cons(None, dyn)
    else:
        return xa_gtyp_vec_fields_fit_loop(vals, exps, dyn)

# Infers struct/ADT/`pvec` types for `(vec tag ...)` and raw struct constructors only when arity, layout,
# and every element statically fit declared field types; otherwise infers untagged vector element types.
def xa_gtyp_eval_vec(hn, args_orig, arg_vals, state, dyn):
    st0 = state[3]
    fb = ("vec" if al_equal(hn, "vec") else None)
    if (pairp(args_orig) and
        pairp(head(args_orig)) and
        symbolp(head(head(args_orig))) and
        al_equal(str(head(head(args_orig))), "quote") and
        pairp(tail(head(args_orig))) and
        (tail(tail(head(args_orig))) is None) and
        symbolp(nth(1, head(args_orig)))):
        qs = string_downcase(str(nth(1, head(args_orig))))
        if (al_equal(qs, "__pvec") and al_equal(hn, "vec") and al_equal(xa_list_len(args_orig), 5)):
            return cons("pvec", dyn)
        elif ((al_len(qs) >= 10) and al_equal(al_sub(qs, 0, 9), "__struct_")):
            sname = al_sub(qs, 9, al_len(qs))
            st = ("struct:" + sname)
            rec = xa_sb_get_val(st, st0)
            tm = xa_sb_get_val((" ?typmeta:" + sname), st0)
            if ((rec is None) or (head(rec) < 0) or (tm is None)):
                if al_equal(hn, "vec"):
                    return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                else:
                    return cons(None, dyn)
            else:
                nt = nth(0, tm)
                isgen = al_bool((nt > 0))
                israwf64 = (xa_typ_all_f64_fields_p(tail(rec)) if (isgen is None) else None)
                israwi64 = (
                    (xa_typ_all_i64_fields_p(tail(rec)) if (isgen is None) else None)
                    if (israwf64 is None)
                    else None
                )
                repok = ((al_bool((israwf64 is None)) and al_bool((israwi64 is None))) if al_equal(hn, "vec") else (israwf64 if al_equal(hn, "__xa_raw_f64_struct") else israwi64))
                if (repok is None):
                    if al_equal(hn, "vec"):
                        return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                    else:
                        return cons(None, dyn)
                elif (isgen is None):
                    exps = xa_gtyp_raw_list(nth(2, tm), None, st0, None)
                    fit = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn)
                    if al_truthy(head(fit)):
                        return cons(st, tail(fit))
                    elif al_equal(hn, "vec"):
                        return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                    else:
                        return cons(None, dyn)
                else:
                    tps = nth(1, tm)
                    fr = xa_gtyp_fresh_from_list(tps, None, tail(dyn))
                    tmap1 = head(fr)
                    dyn1 = cons(head(dyn), tail(fr))
                    uvs = xa_gtyp_uvs_from_tmap(tps, xa_gtyp_variant_tmap(tps, nth(2, tm), tmap1), None)
                    exps = xa_gtyp_raw_list(nth(2, tm), tmap1, st0, None)
                    fit0 = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn1)
                    fit = (
                        (
                            lambda rb:
                                (xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, tail(rb)) if al_truthy(head(rb)) else fit0)
                        )(xa_gtyp_strict_pid_rebind_loop(
                                reverse(xa_gtyp_push_pairs(tail(arg_vals), exps, None)),
                                tail(fit0),
                                0,
                                None
                            ))
                        if (al_truthy(head(fit0)) and
                            al_truthy(state[10]) and
                            al_truthy(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(tail(fit0)))))
                        else fit0
                    )
                    if al_truthy(head(fit)):
                        dyn2 = tail(fit)
                        euvs = xa_gtyp_erase_unbound_uvs(uvs, head(dyn2), None)
                        return cons(xa_gtyp_resolve_eval(["g", sname, euvs], head(dyn2), None), dyn2)
                    elif al_equal(hn, "vec"):
                        return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                    else:
                        return cons(None, dyn)
        else:
            if al_equal(hn, "vec"):
                return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
            else:
                return cons(None, dyn)
    elif (al_equal(hn, "vec") and pairp(args_orig) and numberp(head(args_orig))):
        tagk = head(args_orig)
        dstr = xa_sb_get_val(("datatag:" + str(tagk)), st0)
        if (dstr is None):
            return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
        else:
            tname = al_sub(dstr, 7, al_len(dstr))
            dhit = xa_sb_get_val(("data:" + tname), st0)
            tm = xa_sb_get_val((" ?typmeta:" + tname), st0)
            if ((dhit is None) or (tm is None)):
                return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
            else:
                base = head(dhit)
                vmeta = nth(1, dhit)
                idx = (tagk - base)
                rawvars = nth(2, tm)
                if ((idx < 0) or (idx >= xa_list_len(vmeta)) or (idx >= xa_list_len(rawvars))):
                    return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                else:
                    nt = nth(0, tm)
                    if (nt <= 0):
                        exps = xa_gtyp_raw_list(tail(nth(idx, rawvars)), None, st0, None)
                        fit = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn)
                        if al_truthy(head(fit)):
                            return cons(dstr, tail(fit))
                        else:
                            return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
                    else:
                        tps = nth(1, tm)
                        fr = xa_gtyp_fresh_from_list(tps, None, tail(dyn))
                        tmap1 = head(fr)
                        dyn1 = cons(head(dyn), tail(fr))
                        fields = tail(nth(idx, rawvars))
                        uvs = xa_gtyp_uvs_from_tmap(tps, xa_gtyp_variant_tmap(tps, fields, tmap1), None)
                        exps = xa_gtyp_raw_list(fields, tmap1, st0, None)
                        fit0 = xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, dyn1)
                        fit = (
                            (
                                lambda rb:
                                    (xa_gtyp_vec_fields_fit_p(tail(arg_vals), exps, tail(rb)) if al_truthy(head(rb)) else fit0)
                            )(xa_gtyp_strict_pid_rebind_loop(
                                    reverse(xa_gtyp_push_pairs(tail(arg_vals), exps, None)),
                                    tail(fit0),
                                    0,
                                    None
                                ))
                            if (al_truthy(head(fit0)) and
                                al_truthy(state[10]) and
                                al_truthy(xa_gtyp_any_typed_pid_p(tail(arg_vals), head(tail(fit0)))))
                            else fit0
                        )
                        if al_truthy(head(fit)):
                            dyn2 = tail(fit)
                            euvs = xa_gtyp_erase_unbound_uvs(uvs, head(dyn2), None)
                            return cons(xa_gtyp_resolve_eval(["g", tname, euvs], head(dyn2), None), dyn2)
                        else:
                            return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
    else:
        if al_equal(hn, "vec"):
            return xa_gtyp_eval_vec_elems(arg_vals, dyn, state[10])
        else:
            return cons(fb, dyn)

# Returns the element type (`"i64"` or `"f64"`) for `at`/`vec-ref` on primitive indexable types
# (`str`, `slice`, and packed typed vectors), `("ja" slots)` for dynamic reads of heterogeneous vector literals,
# or `nil` otherwise.
def xa_gtyp_eval_vecref_prim(t0, dyn):
    if (stringp(t0) and
        (al_equal(t0, "str") or
            al_equal(t0, "slice") or
            al_equal(t0, "i64-vec") or
            al_equal(t0, "i32-vec") or
            al_equal(t0, "u8-vec"))):
        return cons("i64", dyn)
    elif (al_equal(t0, "f64-vec") or al_equal(t0, "f32-vec")):
        return cons("f64", dyn)
    elif (pairp(t0) and
        al_equal(head(t0), "h") and
        al_equal(nth(1, t0), "vec") and
        pairp(xa_nth_safe(2, t0))):
        return cons(xa_gtyp_mk_ja(xa_gtyp_resolve_list(nth(2, t0), head(dyn), None)), dyn)
    else:
        return cons(None, dyn)

# Merges one key or value slot `t0` into an inferred map builder slot `m0`, preserving join-synthesized `"ja"`
# provenance on an empty builder's open variable and closing any `"ja"`-vs-negative-obligation slot via join.
# local
def xa_gtyp_put_inferred_slot(t0, m0, dyn, strict_p):
    subst = head(dyn)
    dm = xa_gtyp_deref_raw(m0, subst)
    if al_equal(m0, "__het__"):
        return cons("__het__", dyn)
    elif (al_truthy(xa_gtyp_open_uv_p(dm)) and
        (al_truthy(xa_gtyp_ja_p(t0)) or al_truthy(xa_gtyp_ea_p(t0)))):
        return cons(t0, cons(xa_avl_put(xa_gtyp_uv_key(nth(1, dm)), t0, subst), tail(dyn)))
    elif al_truthy(xa_gtyp_ja_wash_p(t0, m0, subst)):
        jr = xa_gtyp_join2_strict(t0, m0, dyn, True)
        if ((head(jr) is None) or al_truthy(xa_gtyp_ja_p(head(jr)))):
            return cons("__het__", tail(jr))
        else:
            return jr
    else:
        ur = xa_gtyp_unify_one(t0, m0, dyn)
        if al_truthy(head(ur)):
            return xa_gtyp_strict_pid_merge2(t0, m0, m0, tail(ur), strict_p)
        else:
            jr = xa_gtyp_join2_strict(t0, m0, dyn, True)
            if ((head(jr) is None) or al_truthy(xa_gtyp_ja_p(head(jr)))):
                return cons("__het__", tail(jr))
            else:
                return jr

# Widens an inferred map-literal builder `("m" "map" (K V))` on `put`/`map-put`, promoting `nil` + `T` to `(? T)`,
# preserving typed `(pid M)` protocols recursively under `--strict-types` (`strict-p`), and marking concrete
# mismatches as `"__het__"` so heterogeneous option maps remain valid as `map` / `(map K any)`.
def xa_gtyp_put_inferred_map(margs, tk0, tv0, dyn, strict_p):
    tk = xa_sym_widen_deep(xa_gtyp_deref_raw(tk0, head(dyn)))
    tv = xa_sym_widen_deep(xa_gtyp_deref_raw(tv0, head(dyn)))
    rk = xa_gtyp_put_inferred_slot(tk, nth(0, margs), dyn, strict_p)
    nk = head(rk)
    dyn1 = tail(rk)
    rv = xa_gtyp_put_inferred_slot(tv, nth(1, margs), dyn1, strict_p)
    nv = head(rv)
    dyn2 = tail(rv)
    return cons(xa_gtyp_resolve_eval(["m", "map", [nk, nv]], head(dyn2), None), dyn2)

# Tests whether a dereferenced type term is bare `"pvec"` or parameterized `("g" "pvec" ...)`.
def xa_gtyp_is_pvec_type_p(t0):
    return (
        al_equal(t0, "pvec") or
        (pairp(t0) and (al_equal(head(t0), "g") and al_equal(nth(1, t0), "pvec")))
    )

# Tests whether a base type string names a packed flat vector (`i64-vec`, `f64-vec`, `f32-vec`, `i32-vec`, `u8-vec`).
def xa_gtyp_packed_vec_str_p(t0):
    return (xa_str_in(t0, "i64-vec", "f64-vec", "f32-vec", "i32-vec", "u8-vec") if stringp(t0) else None)

# Tests whether a base type string names a non-container scalar type rejected by `vec-set`/`put`.
def xa_gtyp_scalar_str_p(t0):
    return (
        al_or(
            xa_sym_lit_p(t0),
            lambda: xa_str_in(
                t0,
                "i64",
                "f64",
                "bool",
                "str",
                "sym",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid",
                "fn",
                "future",
                "nil"
            )
        )
        if stringp(t0)
        else None
    )

# Length of a literal list argument (`(list e ...)`, `'(e ...)`, `nil`) written at a call site, or `nil`
# when the argument is anything else or `list` is shadowed by a local or user definition.
def xa_gtyp_lit_list_len(x, env, state):
    if (x is None):
        return 0
    elif al_equal(x, [sym("quote"), None]):
        return 0
    elif (pairp(x) is None):
        return None
    elif (symbolp(head(x)) and al_equal(str(head(x)), "quote") and al_equal(xa_list_len(tail(x)), 1)):
        q = nth(1, x)
        if (pairp(q) and al_truthy(xa_proper_list_p(q))):
            return xa_list_len(q)
        else:
            return None
    elif (symbolp(head(x)) and
        al_truthy(xa_proper_list_p(x)) and
        al_equal(xa_bi_name(str(head(x))), "list") and
        al_truthy(xa_gtyp_unshadowed_bi_p(str(head(x)), env, state))):
        return xa_list_len(tail(x))
    else:
        return None

# Explicit-stack test for effect information anywhere inside an instantiated type term: a function type
# carrying a non-empty effect annotation, or a bare effect argument. Only such a slot needs the precise
# closed union below; every other slot keeps the gradual `any` the checker already produced, so inference
# elsewhere is untouched.
def xa_gtyp_type_has_eff_p(stk):
    if (stk is None):
        return None
    else:
        t0 = head(stk)
        rem = tail(stk)
        if (pairp(t0) is None):
            return xa_gtyp_type_has_eff_p(rem)
        elif al_equal(head(t0), "eff"):
            return True
        elif (al_equal(head(t0), "fn") and al_truthy(xa_gtyp_eff_nonempty_p(xa_gtyp_fn_eff(t0)))):
            return True
        else:
            return xa_gtyp_type_has_eff_p(cons(head(t0), cons(tail(t0), rem)))

# Reports whether a parsed `("eff" mask evars)` record constrains anything at all (a capability bit or an
# effect variable); `!pure` and a missing annotation both constrain nothing.
def xa_gtyp_eff_nonempty_p(ef):
    return (pairp(ef) and (al_bool((not al_equal(nth(1, ef), 0))) or pairp(nth(2, ef))))

# Slot-`idx` raw field type of every ADT variant, instantiated under `tmap`; `nil` when any variant lacks
# that slot, because then the read says nothing at all about the value.
def xa_gtyp_adt_slot_types(vars, idx, tmap, st0, acc):
    if (vars is None):
        return reverse(acc)
    elif (pairp(head(vars)) is None):
        return None
    elif (xa_list_len(tail(head(vars))) < idx):
        return None
    else:
        return xa_gtyp_adt_slot_types(tail(vars), idx, tmap, st0, cons(xa_gtyp_raw_eval(nth((idx - 1), tail(head(vars))), tmap, st0, None), acc))

# Type of `(at adt idx)` when the variant is not statically known: the closed union of that slot across
# every variant, so a callback read out of an effect-parameterized ADT keeps its effect instead of
# decaying to gradual `any` and smuggling the capability past the checker. Slots that carry no effect at
# all stay `any`, exactly as before, because `match` already refines them far more precisely.
def xa_gtyp_adt_slot_type(vars, idx, tmap, st0):
    ts = xa_gtyp_adt_slot_types(vars, idx, tmap, st0, None)
    if ((ts is None) or (xa_gtyp_type_has_eff_p(ts) is None)):
        return None
    else:
        return xa_gtyp_mk_or(ts)

# Tests whether a dereferenced type can never hold a flat vector, tuple, struct or ADT value (the only values the
# runtime `vec-len` accepts), so the call is rejected statically; unknown and rigid types stay gradual.
def xa_gtyp_nonvec_known_p(t0):
    if stringp(t0):
        return al_bool((not (al_equal(t0, "vec") or
            al_equal(t0, "__err__") or
            al_equal(t0, "__het__") or
            al_truthy(xa_typ_is_struct_p(t0)))))
    elif (pairp(t0) and al_equal(head(t0), "fn")):
        return True
    elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
        return xa_str_in(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid")
    elif (pairp(t0) and al_equal(head(t0), "h")):
        return al_bool((not al_equal(nth(1, t0), "vec")))
    elif al_truthy(xa_gtyp_vn_p(t0)):
        return al_bool((not al_equal(nth(1, t0), "vec")))
    else:
        return None

# Tests whether a dereferenced type (or a nullable type's payload) is a scalar, function, future or pid, or a closed
# union with such a member, which the runtime `len` may reject; strings, slices, lists, maps, vectors and packed
# vectors stay legal.
def xa_gtyp_nolen_known_p(t0):
    if (pairp(t0) and al_equal(head(t0), "?")):
        return xa_gtyp_nolen_known_p(nth(1, t0))
    elif stringp(t0):
        return xa_str_in(
            t0,
            "i64",
            "f64",
            "bool",
            "sym",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future"
        )
    elif (pairp(t0) and al_equal(head(t0), "fn")):
        return True
    elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
        return xa_str_in(nth(1, t0), "future", "pid")
    elif al_truthy(xa_gtyp_or_p(t0)):
        return xa_gtyp_or_non_len_p(nth(1, t0))
    else:
        return None

# Tests whether a dereferenced type is a scalar, function, future, pid or map, or a closed union with a member the
# runtime `at` never indexes (see `xa-gtyp-or-non-idx-p`); strings, slices, lists, pairs, vectors and packed
# vectors stay legal.
def xa_gtyp_noidx_known_p(t0):
    if stringp(t0):
        return xa_str_in(
            t0,
            "i64",
            "f64",
            "bool",
            "sym",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "fn",
            "future",
            "map"
        )
    elif (pairp(t0) and al_equal(head(t0), "fn")):
        return True
    elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
        return xa_str_in(nth(1, t0), "map", "future", "pid")
    elif al_truthy(xa_gtyp_or_p(t0)):
        return xa_gtyp_or_non_idx_p(nth(1, t0))
    else:
        return None

# Tests whether the module runs full generic checking (`--strict-types` or any parameterized annotation), where a
# builtin argument of a statically known wrong kind is rejected instead of left to the runtime check; untyped
# modules stay gradual even when inference derives a precise type.
def xa_gtyp_gen_ctx_p(state):
    return al_bool((not (xa_sb_has_p(" ?has_gen", state[3]) is None)))

# Infers element/field types of `vec-ref`/`at`, handling `(tuple T1 ... TN)` constant-index bounds and slot types,
# rejecting nullable `(? T)` and `pvec` (and non-vec targets on `vec-ref`), plus structs/ADTs/containers.
def xa_gtyp_eval_vecref(hn, args_orig, arg_vals, env, state, dyn):
    st0 = state[3]
    arg0 = head(args_orig)
    idx = nth(1, args_orig)
    t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
    _dop = xa_trdyn_opaque_chk(hn, t0, state)
    if al_equal(t0, "__err__"):
        return cons("__err__", dyn)
    elif al_truthy(xa_gtyp_is_pvec_type_p(t0)):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" does not support pvec (use pvec-ref), got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif (pairp(t0) and al_equal(head(t0), "?")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected non-nullable container, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif al_truthy(xa_gtyp_vn_p(t0)):
        if (al_equal(hn, "vec-ref") and (al_equal(nth(1, t0), "vec") is None)):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-ref expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        else:
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            _b = xa_gtyp_chk_vecn_idx(hn, (None if al_truthy(xa_gtyp_vn_inferred_p(t0)) else idx), nth(3, t0), state)
            return cons(xa_gtyp_resolve_eval(nth(2, t0), head(dyn1), None), dyn1)
    elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")):
        return xa_gtyp_eval_vecref_tuple(hn, idx, nth(2, t0), arg_vals, state, dyn)
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(xa_list_len(nth(2, t0)), 1) and
        al_equal(nth(1, t0), "vec")):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        return cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(xa_list_len(nth(2, t0)), 1) and
        al_equal(nth(1, t0), "list")):
        if al_equal(hn, "at"):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-ref expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (pairp(t0) and al_equal(head(t0), "h")):
        if (al_equal(nth(1, t0), "vec") or (al_equal(hn, "at") and al_equal(nth(1, t0), "list"))):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                idx,
                state,
                (
                    (
                        lambda n:
                            (
                                lambda ridx:
                                    (
                                        cons(xa_gtyp_resolve_eval(nth(ridx, lits), head(dyn1), None), dyn1)
                                        if ((ridx >= 0) and (ridx < n))
                                        else cons(None, dyn1)
                                    )
                            )(((n + idx) if (idx < 0) else idx))
                    )(xa_list_len(lits))
                    if (al_equal(nth(1, t0), "vec") and pairp(lits) and numberp(idx) and (not f64p(idx)))
                    else xa_gtyp_vecref_het_dyn(lits, state, dyn1)
                )
            )
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif (al_equal(hn, "at") and al_equal(t0, "nil")):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        return cons("nil", dyn1)
    elif al_equal(t0, "vec"):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        return xa_gtyp_vecref_neg_chk(hn, t0, idx, state, cons(None, dyn1))
    elif al_truthy(xa_gtyp_vec_tp_p(t0)):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        return xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            idx,
            state,
            cons((xa_gtyp_tp_elem(t0, "#e") if al_truthy(state[10]) else None), dyn1)
        )
    elif (stringp(xa_gtyp_tp_ref_kind(t0)) and al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0)))):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        rk = xa_gtyp_tp_ref_kind(t0)
        if (numberp(idx) and (idx >= 1)):
            tm = xa_sb_get_val((" ?typmeta:" + al_sub(rk, 7, al_len(rk))), st0)
            if ((not (tm is None)) and (nth(3, tm) is None) and (idx <= xa_list_len(nth(2, tm)))):
                return cons(xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), xa_gtyp_tm_own_tmap(tm), st0, None), dyn1)
            else:
                return cons(xa_gtyp_norm_base(xa_typ_st_field(rk, idx, st0)), dyn1)
        else:
            return xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                idx,
                state,
                cons((xa_gtyp_tp_elem(t0, "#e") if al_truthy(state[10]) else None), dyn1)
            )
    elif (al_equal(hn, "at") and al_equal(xa_gtyp_tp_ref_kind(t0), "pair")):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        return xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            idx,
            state,
            cons((xa_gtyp_tp_elem(t0, "#e") if al_truthy(state[10]) else None), dyn1)
        )
    elif (al_equal(hn, "at") and
        al_truthy(xa_str_in(
            xa_gtyp_tp_ref_kind(t0),
            "nil",
            "str",
            "slice",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ))):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        rk = xa_gtyp_tp_ref_kind(t0)
        if al_equal(rk, "nil"):
            return cons("nil", dyn1)
        else:
            return xa_gtyp_eval_vecref_prim(rk, dyn1)
    elif (pairp(t0) and al_equal(head(t0), "tp")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + ((" expected indexable, got " if al_equal(hn, "at") else " expected vec, got ") + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif (al_equal(hn, "at") and
        ((pairp(t0) and al_equal(head(t0), "fn")) or
            al_truthy(xa_gtyp_no_len_p(t0)) or
            (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_len_p(nth(1, t0)))) or
            (al_truthy(xa_gtyp_noidx_known_p(t0)) and al_truthy(xa_gtyp_gen_ctx_p(state))))):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to at expected str, list, vec, typed vec, or slice, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (al_equal(hn, "vec-ref") and
        ((pairp(t0) and al_equal(head(t0), "fn")) or
            (pairp(t0) and
                (al_equal(head(t0), "g") or al_equal(head(t0), "m")) and
                al_truthy(xa_str_in(nth(1, t0), "map", "pair", "future", "pid"))) or
            (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_vec_p(nth(1, t0)))) or
            (stringp(t0) and (not al_truthy(xa_typ_is_struct_p(t0)))))):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-ref expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (numberp(idx) and (idx >= 1)):
        return xa_gtyp_eval_vecref_slot(hn, arg0, idx, t0, args_orig, arg_vals, env, st0, state, dyn)
    else:
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
        if al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_eval_vecref_or(hn, nth(1, t0), t0, idx, args_orig, arg_vals, env, state, dyn1)
        else:
            return xa_gtyp_vecref_nom_dyn(hn, t0, idx, state, dyn1)

# Preserves a nominal struct only for a literal, in-bounds data slot and a value compatible with its field.
# `vec any` carries no nominal type or field information, including for ADTs whose variant is unknown, and is also
# the result when the field's type has a bottom slot (a phantom type argument) the stored value may fill.
def xa_gtyp_eval_vecset_struct(hn, tp, name, targs, idx, tidx, tval, state, dyn):
    st0 = state[3]
    tm = xa_sb_get_val((" ?typmeta:" + name), st0)
    _seal = (True if (tm is None) else xa_ref_vecset_seal(hn, name))
    dyn1 = xa_gtyp_chk_arg_pairs(hn, [tidx], ["i64"], state, dyn)
    wide = ["g", "vec", [None]]
    if ((not (tm is None)) and
        (nth(3, tm) is None) and
        numberp(idx) and
        al_truthy(xa_fixnum_fits(idx)) and
        (idx >= 1) and
        (idx <= xa_list_len(nth(2, tm)))):
        tmap = xa_gtyp_bind_tmap(nth(1, tm), targs, None)
        expf = xa_gtyp_raw_eval(nth((idx - 1), nth(2, tm)), tmap, st0, None)
        if ((not (xa_gtyp_deref(expf, head(dyn1)) is None)) and (xa_gtyp_deref(tval, head(dyn1)) is None)):
            return cons(wide, dyn1)
        else:
            dyn2 = xa_gtyp_chk_arg_pairs(hn, [tval], [expf], state, dyn1)
            return cons(
                (
                    wide
                    if al_truthy(xa_gtyp_has_bot_p(expf, head(dyn2)))
                    else xa_gtyp_resolve_eval(tp, head(dyn2), None)
                ),
                dyn2
            )
    else:
        return cons(wide, dyn1)

# Explicit-stack strict-fit check for variable-index tuple updates: ensures `tval` does not rely on gradual `any` or
# unparameterized container wildcards (`vec`, `list`, `fn`, `(vec any)`, etc.) to satisfy a more specific slot type.
def xa_gtyp_slot_strict_fit_p(stk, subst):
    if (stk is None):
        return True
    else:
        pr = head(stk)
        rem = tail(stk)
        a = xa_gtyp_deref(head(pr), subst)
        b = xa_gtyp_deref(tail(pr), subst)
        if ((b is None) or al_equal(b, "__err__") or al_equal(a, "__err__")):
            return xa_gtyp_slot_strict_fit_p(rem, subst)
        elif (a is None):
            return None
        elif (pairp(a) and al_equal(head(a), "uv")):
            return xa_gtyp_slot_strict_fit_p(rem, subst)
        elif (pairp(b) and al_equal(head(b), "uv")):
            return xa_gtyp_slot_strict_fit_p(rem, subst)
        elif (pairp(a) and al_equal(head(a), "u")):
            return xa_gtyp_slot_strict_fit_p(cons(cons(nth(1, a), b), cons(cons(nth(2, a), b), rem)), subst)
        elif (pairp(b) and al_equal(head(b), "u")):
            return xa_gtyp_slot_strict_fit_p(cons(cons(a, nth(1, b)), cons(cons(a, nth(2, b)), rem)), subst)
        elif (pairp(b) and al_equal(head(b), "?")):
            if al_equal(a, "nil"):
                return xa_gtyp_slot_strict_fit_p(rem, subst)
            elif (pairp(a) and al_equal(head(a), "?")):
                return xa_gtyp_slot_strict_fit_p(cons(cons(nth(1, a), nth(1, b)), rem), subst)
            else:
                return xa_gtyp_slot_strict_fit_p(cons(cons(a, nth(1, b)), rem), subst)
        elif (pairp(a) and al_equal(head(a), "?")):
            return None
        elif (stringp(a) and
            pairp(b) and
            (al_equal(head(b), "g") or al_equal(head(b), "m") or al_equal(head(b), "fn"))):
            if (al_equal(a, "nil") and al_equal(head(b), "g") and al_equal(nth(1, b), "list")):
                return xa_gtyp_slot_strict_fit_p(rem, subst)
            elif (al_truthy(xa_typ_is_struct_p(a)) and
                al_equal(head(b), "g") and
                al_equal(nth(1, b), "vec") and
                al_equal(xa_list_len(nth(2, b)), 1) and
                (xa_gtyp_deref(head(nth(2, b)), subst) is None)):
                return xa_gtyp_slot_strict_fit_p(rem, subst)
            else:
                return None
        elif (pairp(a) and al_equal(head(a), "h") and pairp(b) and al_equal(head(b), "g")):
            if (al_equal(nth(1, a), "vec") and al_equal(nth(1, b), "tuple")):
                lits = xa_nth_safe(2, a)
                es = nth(2, b)
                if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))):
                    return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst)
                else:
                    return None
            elif (al_equal(nth(1, a), nth(1, b)) and
                al_equal(xa_list_len(nth(2, b)), 1) and
                (xa_gtyp_deref(head(nth(2, b)), subst) is None)):
                return xa_gtyp_slot_strict_fit_p(rem, subst)
            else:
                return None
        elif (pairp(a) and al_equal(head(a), "fn") and pairp(b) and al_equal(head(b), "fn")):
            if al_equal(xa_list_len(nth(1, a)), xa_list_len(nth(1, b))):
                return xa_gtyp_slot_strict_fit_p(cons(cons(nth(2, a), nth(2, b)), xa_gtyp_push_pairs(nth(1, b), nth(1, a), rem)), subst)
            else:
                return None
        elif (pairp(a) and
            pairp(b) and
            (al_equal(head(a), "g") or al_equal(head(a), "m")) and
            (al_equal(head(b), "g") or al_equal(head(b), "m"))):
            if (al_equal(nth(1, a), nth(1, b)) and al_equal(xa_list_len(nth(2, a)), xa_list_len(nth(2, b)))):
                return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_g_args(nth(1, a), xa_gtyp_inv_mode(nth(1, a)), nth(2, a), nth(2, b), subst, 0, rem), subst)
            elif (al_equal(nth(1, a), "vec") and al_equal(nth(1, b), "tuple")):
                lits = xa_nth_safe(3, a)
                es = nth(2, b)
                if (pairp(lits) and al_equal(xa_list_len(lits), xa_list_len(es))):
                    return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_pairs(lits, es, rem), subst)
                else:
                    return None
            elif (al_equal(nth(1, a), "tuple") and
                al_equal(nth(1, b), "vec") and
                al_equal(xa_list_len(nth(2, b)), 1)):
                return xa_gtyp_slot_strict_fit_p(xa_gtyp_push_all_to_one(nth(2, a), head(nth(2, b)), rem), subst)
            elif (al_equal(nth(1, a), "pair") and
                al_equal(xa_list_len(nth(2, a)), 2) and
                al_equal(nth(1, b), "list") and
                al_equal(xa_list_len(nth(2, b)), 1)):
                return xa_gtyp_slot_strict_fit_p(cons(cons(nth(0, nth(2, a)), nth(0, nth(2, b))), cons(cons(nth(1, nth(2, a)), b), rem)), subst)
            else:
                return None
        else:
            return xa_gtyp_slot_strict_fit_p(rem, subst)

# Non-constant-index `vec-set`/`put` on a tuple: `(t . dyn')` when the value strictly fits every slot type without
# gradual wildcard downcasting (so no slot can be silently retyped), else `(nil . dyn)` to widen to `(vec any)`.
def xa_gtyp_fits_all_slots(ts, tval, dyn):
    if (ts is None):
        return cons(True, dyn)
    elif (xa_gtyp_slot_strict_fit_p([cons(tval, head(ts))], head(dyn)) is None):
        return cons(None, dyn)
    else:
        ur = xa_gtyp_compat_one(tval, xa_gtyp_bot_exp(tval, head(ts), head(dyn)), dyn)
        if al_truthy(head(ur)):
            return xa_gtyp_fits_all_slots(tail(ts), tval, tail(ur))
        else:
            return cons(None, dyn)

# Obligations a vector update keeps: those of the container `t0` (a heterogeneous vector's own, a tuple's obligated
# slots, or `t0` itself, as a type parameter marked owing one in a generic re-check) and of the stored value `tval`
# (`xa-gtyp-het-obl-collect`); nil when none owes a negative effect claim.
def xa_gtyp_vecset_obl(t0, tval, subst):
    own = (xa_gtyp_het_own_obl(t0, subst) if (pairp(t0) and al_equal(head(t0), "h")) else (xa_gtyp_het_obl_collect(nth(2, t0), subst, None) if (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")) else xa_gtyp_het_obl_collect([t0], subst, None)))
    return xa_gtyp_het_obl_union(own, xa_gtyp_het_obl_collect([tval], subst, None))

# Type of a `vec-set`/`put` that widens `t0` to the bare vector `wide`: an element-less heterogeneous vector owing
# the obligations `xa-gtyp-vecset-obl` collects, so `(vec-set (vec 1 "a") 0 pure-g)` reads back no `any`.
def xa_gtyp_vecset_widen(t0, tval, wide, subst):
    obl = xa_gtyp_vecset_obl(t0, tval, subst)
    if pairp(obl):
        return xa_gtyp_mk_h("vec", None, obl)
    else:
        return wide

# First type of `ts` owing a negative effect obligation (`xa-gtyp-eff-claim-neg-p`), else nil.
def xa_gtyp_first_neg(ts, subst):
    if (ts is None):
        return None
    elif al_truthy(xa_gtyp_eff_claim_neg_p(head(ts), subst)):
        return head(ts)
    else:
        return xa_gtyp_first_neg(tail(ts), subst)

# Refuses a container update `hn` storing the types `ts` into a slot of type `r` when one of them owes a negative
# effect obligation that `r` does not (a bare `map`, an `any` container or a `"__het__"` slot reads it back as `any`).
# A slot demanding bottom where the obligation was owed accepts nothing there, so it stands (`xa-gtyp-join-keep-neg`).
def xa_gtyp_neg_kept_chk(hn, ts, r, state, subst):
    bad = xa_gtyp_first_neg(ts, subst)
    if ((bad is None) or
        al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) or
        al_truthy(xa_gtyp_bot_pos_loop([cons(r, None)], subst, 0, None))):
        return True
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": " + (hn + (" would widen " + (xa_gtyp_fmt_eval(bad, subst, None) + ", which owes an effect obligation, to any (give the container a precise element type)")))))))

# Answer `res` (`(type . dyn)`) of a container update `hn` storing `ts`, checked by `xa-gtyp-neg-kept-chk` against
# the answer's own type (an `"__err__"` answer stands).
def xa_gtyp_upd_keep_neg(hn, ts, res, state):
    if (al_equal(head(res), "__err__") or al_truthy(xa_gtyp_has_err_p(ts))):
        return res
    else:
        _k = xa_gtyp_neg_kept_chk(hn, ts, head(res), state, head(tail(res)))
        return res

# True when a type of `ts` is the diverging `"__err__"`: the update never returns, so nothing is stored.
def xa_gtyp_has_err_p(ts):
    if (ts is None):
        return None
    elif al_equal(head(ts), "__err__"):
        return True
    else:
        return xa_gtyp_has_err_p(tail(ts))

# Record-site answer `res`: a `put`/`map-put`/`map-merge` is checked by `xa-gtyp-upd-keep-neg` over every argument, so
# a record widened to a bare `map` keeps no obligation it cannot owe, and a `get`/`get-or` read (dynamic key into an
# open record) by `xa-gtyp-neg-kept-chk` over the record and default, so neither is read back as `any`.
def xa_gtyp_rec_upd_keep_neg(hn, arg_vals, res, state):
    if al_truthy(xa_str_in(hn, "put", "map-put", "map-merge")):
        return xa_gtyp_upd_keep_neg(hn, arg_vals, res, state)
    elif (al_truthy(xa_str_in(hn, "get", "map-get", "get-or", "map-get-or")) and (head(res) is None)):
        _k = xa_gtyp_neg_kept_chk(hn, cons(head(arg_vals), tail(tail(arg_vals))), head(res), state, head(tail(res)))
        return res
    else:
        return res

# `xa-gtyp-put-inferred-map` with each new key and value slot checked (`xa-gtyp-neg-kept-chk`) against the stored
# key or value and the builder's old slot, so neither obligation is widened to `"__het__"`.
def xa_gtyp_put_inferred_map_chk(hn, margs, tk, tv, state, dyn):
    res = xa_gtyp_put_inferred_map(margs, tk, tv, dyn, state[10])
    r = head(res)
    subst = head(tail(res))
    sl = (
        nth(2, r)
        if (pairp(r) and al_truthy(xa_str_in(head(r), "m", "g")) and al_equal(xa_list_len(nth(2, r)), 2))
        else [r, r]
    )
    _k = xa_gtyp_neg_kept_chk(hn, [tk, nth(0, margs)], nth(0, sl), state, subst)
    _v = xa_gtyp_neg_kept_chk(hn, [tv, nth(1, margs)], nth(1, sl), state, subst)
    return res

# `map-merge` of two inferred map builders with slot types `a0`/`a1` (key, value): joins each slot (`"__het__"`
# when the join fails) and refuses (`xa-gtyp-neg-kept-chk`) a slot whose join drops an obligation one side owes.
def xa_gtyp_merge_inferred_maps(hn, a0, a1, state, dyn):
    jk = xa_gtyp_join2_strict(nth(0, a0), nth(0, a1), dyn, True)
    nk = ("__het__" if ((head(jk) is None) or al_truthy(xa_gtyp_ja_p(head(jk)))) else head(jk))
    dyn1 = tail(jk)
    jv = xa_gtyp_join2_strict(nth(1, a0), nth(1, a1), dyn1, True)
    nv = ("__het__" if ((head(jv) is None) or al_truthy(xa_gtyp_ja_p(head(jv)))) else head(jv))
    dyn2 = tail(jv)
    _k = xa_gtyp_neg_kept_chk(hn, [nth(0, a0), nth(0, a1)], nk, state, head(dyn2))
    _v = xa_gtyp_neg_kept_chk(hn, [nth(1, a0), nth(1, a1)], nv, state, head(dyn2))
    return cons(xa_gtyp_resolve_eval(["m", "map", [nk, nv]], head(dyn2), None), dyn2)

# Types `vec-set`/`put` updates by collection kind, checking parameterized element types and struct fields; an updated
# element, slot, key or value type keeps its bottom slots filled from the stored value (`xa-gtyp-bot-keep`).
def xa_gtyp_eval_vecset(hn, args_orig, arg_vals, state, dyn):
    t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
    _dop = xa_trdyn_opaque_chk(hn, t0, state)
    _useal = xa_ref_vecset_or_seal(hn, t0, state[3])
    idx = nth(1, args_orig)
    t1 = nth(1, arg_vals)
    tval = nth(2, arg_vals)
    if al_equal(t0, "__err__"):
        return cons("__err__", dyn)
    elif al_truthy(xa_gtyp_is_pvec_type_p(t0)):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" does not support pvec (use pvec-set), got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif (pairp(t0) and al_equal(head(t0), "?")):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected non-nullable container, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif al_truthy(xa_gtyp_vn_p(t0)):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, [t1], ["i64"], state, dyn)
        _b = xa_gtyp_chk_vecn_idx(hn, (None if al_truthy(xa_gtyp_vn_inferred_p(t0)) else idx), nth(3, t0), state)
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [tval], [xa_gtyp_bot_exp(tval, nth(2, t0), head(dyn1))], state, dyn1)
        if (al_equal(hn, "vec-set") and (al_equal(nth(1, t0), "vec") is None)):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-set expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        else:
            return cons(
                xa_gtyp_resolve_eval(
                    xa_gtyp_mk_vn_k(
                        nth(1, t0),
                        xa_gtyp_bot_keep(tval, nth(2, t0), head(dyn2)),
                        nth(3, t0),
                        xa_nth_safe(4, t0)
                    ),
                    head(dyn2),
                    None
                ),
                dyn2
            )
    elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")):
        return xa_gtyp_eval_vecset_tuple(hn, t0, idx, t1, tval, state, dyn)
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(xa_list_len(nth(2, t0)), 1) and
        al_equal(nth(1, t0), "vec")):
        el0 = head(nth(2, t0))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1, tval], ["i64", xa_gtyp_bot_exp(tval, el0, head(dyn))], state, dyn)
        mr = xa_gtyp_strict_pid_merge2(tval, el0, el0, dyn2, state[10])
        return cons(["g", "vec", [head(mr)]], tail(mr))
    elif (al_equal(t0, "vec") or (pairp(t0) and al_equal(head(t0), "h") and al_equal(nth(1, t0), "vec"))):
        return xa_gtyp_vecset_het_arm(hn, t0, t1, tval, state, dyn)
    elif (al_truthy(xa_gtyp_vec_tp_p(t0)) or
        (stringp(xa_gtyp_tp_ref_kind(t0)) and al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0))))):
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1], ["i64"], state, dyn)
        return cons(
            (
                xa_gtyp_tp_derived(t0, "#s", "vec")
                if al_truthy(state[10])
                else xa_gtyp_vecset_widen(t0, tval, ["g", "vec", [None]], head(dyn2))
            ),
            dyn2
        )
    elif (pairp(t0) and
        al_equal(head(t0), "m") and
        al_equal(nth(1, t0), "map") and
        al_equal(xa_list_len(nth(2, t0)), 2)):
        if al_equal(hn, "put"):
            return xa_gtyp_put_inferred_map_chk(hn, nth(2, t0), t1, tval, state, dyn)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-set expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        al_equal(nth(1, t0), "map") and
        al_equal(xa_list_len(nth(2, t0)), 2)):
        if al_equal(hn, "put"):
            dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1, tval], [
                xa_gtyp_bot_exp(t1, nth(0, nth(2, t0)), head(dyn)),
                xa_gtyp_bot_exp(tval, nth(1, nth(2, t0)), head(dyn))
            ], state, dyn)
            return cons(
                [
                    "g",
                    "map",
                    [
                        xa_gtyp_bot_keep(t1, nth(0, nth(2, t0)), head(dyn2)),
                        xa_gtyp_bot_keep(tval, nth(1, nth(2, t0)), head(dyn2))
                    ]
                ],
                dyn2
            )
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-set expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif al_equal(t0, "map"):
        if al_equal(hn, "put"):
            return cons("map", dyn)
        else:
            raise RuntimeError(("Type error in " + (state[0] + ": argument to vec-set expected vec, got map")))
    elif (al_equal(hn, "put") and al_equal(xa_gtyp_tp_ref_kind(t0), "map")):
        return cons(xa_gtyp_tp_derived(t0, "#p", "map"), dyn)
    elif (al_equal(hn, "put") and al_truthy(xa_gtyp_packed_vec_str_p(xa_gtyp_tp_ref_kind(t0)))):
        rk = xa_gtyp_tp_ref_kind(t0)
        el = ("f64" if (al_equal(rk, "f64-vec") or al_equal(rk, "f32-vec")) else "i64")
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1, tval], ["i64", el], state, dyn)
        return cons(rk, dyn2)
    elif (al_equal(t0, "list") or
        al_equal(t0, "pair") or
        (pairp(t0) and al_equal(head(t0), "tp")) or
        (pairp(t0) and al_equal(head(t0), "fn")) or
        (pairp(t0) and al_equal(head(t0), "h") and al_equal(nth(1, t0), "list")) or
        (pairp(t0) and
            al_equal(head(t0), "g") and
            al_truthy(xa_str_in(nth(1, t0), "list", "pair", "future", "pid"))) or
        (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_vec_p(nth(1, t0)))) or
        al_truthy(xa_gtyp_scalar_str_p(t0))):
        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + ((" expected vec/map/packed-vec, got " if al_equal(hn, "put") else " expected vec, got ") + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
    elif al_truthy(xa_gtyp_or_p(t0)):
        return xa_gtyp_eval_vecset_or(hn, nth(1, t0), args_orig, arg_vals, state, dyn)
    elif al_truthy(xa_gtyp_packed_vec_str_p(t0)):
        if al_equal(hn, "put"):
            el = ("f64" if (al_equal(t0, "f64-vec") or al_equal(t0, "f32-vec")) else "i64")
            dyn2 = xa_gtyp_chk_arg_pairs(hn, [t1, tval], ["i64", el], state, dyn)
            return cons(t0, dyn2)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-set expected vec, got " + t0))))
    elif (pairp(t0) and al_equal(head(t0), "g")):
        return xa_gtyp_eval_vecset_struct(hn, t0, nth(1, t0), nth(2, t0), idx, t1, tval, state, dyn)
    elif al_truthy(xa_typ_is_struct_p(t0)):
        return xa_gtyp_eval_vecset_struct(hn, t0, al_sub(t0, 7, al_len(t0)), None, idx, t1, tval, state, dyn)
    else:
        return cons((xa_gtyp_vecset_widen(t0, tval, "vec", head(dyn)) if al_equal(hn, "vec-set") else t0), dyn)

# Maps a non-pair, non-vector quoted atom to its static type tag (`nil` for non-fixnum bignums or unknown atoms).
def xa_gtyp_quote_atom_type(x):
    if (x is None):
        return "nil"
    elif al_eq(x, True):
        return "bool"
    elif f64p(x):
        return "f64"
    elif numberp(x):
        return xa_gtyp_int_lit_type(x)
    elif stringp(x):
        return "str"
    elif symbolp(x):
        return "sym"
    else:
        return None

# Single-pass zero-frame type inference for a quoted proper list of atoms; returns `'fallback` if any element is
# compound (`pairp`/`vecp`) or the list is improper.
def xa_gtyp_quote_flat_list(cur, acc, hasany, hds):
    if (cur is None):
        if al_equal(acc, "__het__"):
            if al_eq(hds, sym("bad")):
                return ["h", "list"]
            else:
                return ["h", "list", reverse(hds)]
        elif al_truthy(hasany):
            return "list"
        else:
            return ["g", "list", [acc]]
    elif (not pairp(cur)):
        return sym("fallback")
    else:
        el = head(cur)
        if (pairp(el) or vecp(el)):
            return sym("fallback")
        else:
            t1 = xa_gtyp_quote_atom_type(el)
            nhds = (sym("bad") if al_eq(hds, sym("bad")) else (sym("bad") if (t1 is None) else (hds if al_truthy(xa_str_in_list_p(t1, hds)) else cons(t1, hds))))
            if al_eq(acc, sym("init")):
                return xa_gtyp_quote_flat_list(tail(cur), t1, al_bool((t1 is None)), nhds)
            elif al_equal(acc, "__het__"):
                return xa_gtyp_quote_flat_list(tail(cur), "__het__", hasany, nhds)
            elif (t1 is None):
                return xa_gtyp_quote_flat_list(tail(cur), acc, True, nhds)
            elif (acc is None):
                return xa_gtyp_quote_flat_list(tail(cur), t1, True, nhds)
            elif al_equal(acc, t1):
                return xa_gtyp_quote_flat_list(tail(cur), acc, hasany, nhds)
            elif al_equal(acc, "nil"):
                return xa_gtyp_quote_flat_list(tail(cur), xa_gtyp_mk_opt_k(t1, True), hasany, nhds)
            elif al_equal(t1, "nil"):
                return xa_gtyp_quote_flat_list(tail(cur), xa_gtyp_mk_opt_k(acc, True), hasany, nhds)
            elif (pairp(acc) and al_equal(head(acc), "?") and al_equal(nth(1, acc), t1)):
                return xa_gtyp_quote_flat_list(tail(cur), acc, hasany, nhds)
            else:
                return xa_gtyp_quote_flat_list(tail(cur), "__het__", hasany, nhds)

# Incrementally tracks distinct closed element types for heterogeneous quoted lists up to `xa-gtyp-or-lim`.
def xa_gtyp_quote_add_hds(val, subst, hds, hn):
    if al_eq(hds, sym("bad")):
        return cons(sym("bad"), hn)
    else:
        d = (val if (subst is None) else xa_gtyp_deref(val, subst))
        if (d is None):
            return cons(sym("bad"), hn)
        elif al_truthy(xa_gtyp_or_member_p(d, hds)):
            return cons(hds, hn)
        elif (hn >= xa_gtyp_or_lim()):
            return cons(sym("bad"), hn)
        elif ((not stringp(d)) and (xa_gtyp_het_closed_p([d], subst, 0) is None)):
            return cons(sym("bad"), hn)
        else:
            return cons(cons(d, hds), al_wrap((hn + 1)))

# Widened, vec-tp-stripped and dereferenced form in which a quoted list element (or the running join) is joined.
def xa_gtyp_quote_wd(val, subst):
    return xa_sym_widen_deep(xa_gtyp_strip_vec_tp(xa_gtyp_deref(val, subst)))

# One incremental join step matching `xa-gtyp-join-list-loop` for a quoted proper list element already widened to
# `d2` (xa-gtyp-quote-wd); `acc` is never `"__het__"` here. Returns `(nacc nhasany ndyn)`.
def xa_gtyp_quote_join1(acc, hasany, d2, dyn):
    subst = head(dyn)
    if al_eq(acc, sym("init")):
        return [d2, al_bool((d2 is None)), dyn]
    elif al_equal(d2, "__err__"):
        return [acc, hasany, dyn]
    elif al_equal(acc, "__err__"):
        return [d2, hasany, dyn]
    elif (d2 is None):
        return [acc, True, dyn]
    elif (acc is None):
        return [d2, True, dyn]
    else:
        d1 = xa_gtyp_quote_wd(acc, subst)
        if (al_equal(d1, "nil") and al_equal(d2, "nil")):
            return ["nil", hasany, dyn]
        elif al_equal(d1, "nil"):
            return [xa_gtyp_mk_opt_k(d2, True), hasany, dyn]
        elif al_equal(d2, "nil"):
            return [xa_gtyp_mk_opt_k(d1, True), hasany, dyn]
        elif (((pairp(d1) and al_equal(head(d1), "uv")) or (pairp(d2) and al_equal(head(d2), "uv"))) and
            (not al_equal(d1, d2))):
            return [d1, True, dyn]
        elif al_equal(d1, d2):
            return [d1, hasany, dyn]
        else:
            ur = xa_gtyp_unify_one(d1, d2, dyn)
            if al_truthy(head(ur)):
                dyn1 = tail(ur)
                return [xa_gtyp_resolve_eval(d2, head(dyn1), None), hasany, dyn1]
            else:
                ur2 = xa_gtyp_unify_one(d2, d1, dyn)
                if al_truthy(head(ur2)):
                    dyn1 = tail(ur2)
                    return [xa_gtyp_resolve_eval(d1, head(dyn1), None), hasany, dyn1]
                elif (al_truthy(xa_gtyp_is_list_like_p(d1)) and al_truthy(xa_gtyp_is_list_like_p(d2))):
                    return ["list", hasany, dyn]
                elif (al_truthy(xa_gtyp_is_vec_like_p(d1)) and al_truthy(xa_gtyp_is_vec_like_p(d2))):
                    return ["vec", hasany, dyn]
                elif (al_truthy(xa_gtyp_typed_pids_p(d1)) and al_truthy(xa_gtyp_typed_pids_p(d2))):
                    return [xa_gtyp_mk_or([d1, d2]), hasany, dyn]
                else:
                    return ["__het__", hasany, dyn]

# Explicit-stack type evaluator for quoted data literals (`'(...)`, `#(...)`, dotted pairs, atoms),
# inferring parameterized `(list T)`/`(vec T)`/`(pair A B)` or heterogeneous `("h" C)` types with exact vector slots.
def xa_gtyp_quote_eval(qv, kstk, dyn):
    if (qv is None):
        return xa_gtyp_quote_cont("nil", kstk, dyn)
    elif al_eq(qv, True):
        return xa_gtyp_quote_cont("bool", kstk, dyn)
    elif f64p(qv):
        return xa_gtyp_quote_cont("f64", kstk, dyn)
    elif numberp(qv):
        return xa_gtyp_quote_cont(xa_gtyp_int_lit_type(qv), kstk, dyn)
    elif stringp(qv):
        return xa_gtyp_quote_cont("str", kstk, dyn)
    elif symbolp(qv):
        return xa_gtyp_quote_cont(xa_sym_mk(str(qv)), kstk, dyn)
    elif pairp(qv):
        if (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
            elems = tail(qv)
            if (elems is None):
                gid = tail(dyn)
                return xa_gtyp_quote_cont(["g", "vec", [["uv", gid]], sym("empty")], kstk, cons(head(dyn), (gid + 1)))
            else:
                return xa_gtyp_quote_eval(head(elems), cons([0, "vec", None, tail(elems)], kstk), dyn)
        else:
            flat = xa_gtyp_quote_flat_list(qv, sym("init"), None, None)
            if (not al_eq(flat, sym("fallback"))):
                return xa_gtyp_quote_cont(flat, kstk, dyn)
            elif al_truthy(xa_proper_list_p(qv)):
                return xa_gtyp_quote_eval(head(qv), cons([3, sym("init"), None, None, 0, tail(qv), None], kstk), dyn)
            else:
                return xa_gtyp_quote_eval(head(qv), cons([1, tail(qv)], kstk), dyn)
    elif vecp(qv):
        return xa_gtyp_quote_cont("vec", kstk, dyn)
    else:
        return xa_gtyp_quote_cont(None, kstk, dyn)

# Lazily tracks up to `xa-gtyp-or-lim` distinct element types of a quoted list without calling `xa-gtyp-het-closed-p`
# until a conflict actually produces `"__het__"`.
def xa_gtyp_quote_add_hds_raw(val, subst, hds, hn):
    if al_eq(hds, sym("bad")):
        return cons(sym("bad"), hn)
    else:
        d = xa_gtyp_deref(val, subst)
        if (d is None):
            return cons(sym("bad"), hn)
        elif al_truthy(xa_gtyp_or_member_p(d, hds)):
            return cons(hds, hn)
        elif (hn >= xa_gtyp_or_lim()):
            return cons(sym("bad"), hn)
        else:
            return cons(cons(d, hds), al_wrap((hn + 1)))

# Validates every lazily collected distinct element type with `xa-gtyp-het-closed-p` once a quoted list turns `"__het__"`.
def xa_gtyp_quote_close_hds(xs, subst):
    if (xs is None):
        return True
    elif (xa_gtyp_het_closed_p([head(xs)], subst, 0) is None):
        return None
    else:
        return xa_gtyp_quote_close_hds(tail(xs), subst)

# Next step after a quoted list element left the running join `acc` unchanged: finish the list type or evaluate the
# next element. `nrm` is `(subst)` once `acc` is known to be its own xa-gtyp-quote-wd form under that substitution.
def xa_gtyp_quote_elem_next(acc, hasany, nhds, nhn, todo, rem, dyn, nrm):
    if (todo is None):
        return xa_gtyp_quote_cont((["g", "list", [["uv", tail(dyn)]]] if al_equal(acc, "__err__") else ("list" if (al_truthy(hasany) or (acc is None)) else ["g", "list", [acc]])), rem, (cons(head(dyn), (tail(dyn) + 1)) if al_equal(acc, "__err__") else dyn))
    else:
        return xa_gtyp_quote_eval(head(todo), cons([3, acc, hasany, nhds, nhn, tail(todo), nrm], rem), dyn)

# Joins one quoted proper-list element `val` into frame `fr` = `(3 acc hasany hds hn todo nrm)`. An element whose
# type already equals `acc`, or whose widened type does while `acc` is its own widened form (checked once per
# substitution), keeps `acc` without a join; `"__het__"` skips widening the element.
def xa_gtyp_quote_cont_elem(fr, rem, val, dyn):
    acc = nth(1, fr)
    hasany = nth(2, fr)
    hds = nth(3, fr)
    hn = nth(4, fr)
    todo = nth(5, fr)
    nrm = nth(6, fr)
    was_het = al_equal(acc, "__het__")
    sval = (None if (al_eq(acc, sym("init")) or al_truthy(was_het) or (val is None)) else (val if stringp(val) else xa_gtyp_strip_vec_tp(val)))
    if ((not (sval is None)) and al_equal(sval, acc)):
        hr = (
            cons(hds, hn)
            if (al_eq(hds, sym("bad")) or al_truthy(xa_gtyp_or_member_p(val, hds)))
            else xa_gtyp_quote_add_hds_raw(val, head(dyn), hds, hn)
        )
        return xa_gtyp_quote_elem_next(acc, hasany, head(hr), tail(hr), todo, rem, dyn, nrm)
    else:
        subst = head(dyn)
        d2 = (None if al_truthy(was_het) else (val if stringp(val) else xa_gtyp_quote_wd(val, subst)))
        if ((not al_truthy(was_het)) and
            (not al_eq(acc, sym("init"))) and
            (not (acc is None)) and
            (not al_equal(acc, "__err__")) and
            al_equal(d2, acc) and
            ((pairp(nrm) and al_eq(head(nrm), subst)) or al_equal(xa_gtyp_quote_wd(acc, subst), acc))):
            hr = (
                cons(sym("bad"), hn)
                if al_eq(hds, sym("bad"))
                else xa_gtyp_quote_add_hds_raw(val, subst, hds, hn)
            )
            return xa_gtyp_quote_elem_next(acc, hasany, head(hr), tail(hr), todo, rem, dyn, [subst])
        else:
            return xa_gtyp_quote_join_elem(acc, hasany, hds, hn, todo, rem, val, dyn, (["__het__", hasany, dyn] if al_truthy(was_het) else xa_gtyp_quote_join1(acc, hasany, d2, dyn)))

# Slow path of xa-gtyp-quote-cont-elem: folds the join result `jr` of one element into the distinct-type tracking
# and finishes the list type or evaluates the next element.
def xa_gtyp_quote_join_elem(acc, hasany, hds, hn, todo, rem, val, dyn, jr):
    was_het = al_equal(acc, "__het__")
    nacc = nth(0, jr)
    nhasany = nth(1, jr)
    dyn1 = nth(2, jr)
    hr = ((
        lambda h0:
            xa_gtyp_quote_add_hds(val, head(dyn1), h0, hn)
    )((
            hds
            if (al_truthy(was_het) or
                al_eq(hds, sym("bad")) or
                al_truthy(xa_gtyp_quote_close_hds(hds, head(dyn1))))
            else sym("bad")
        )) if al_equal(nacc, "__het__") else (cons(sym("bad"), hn) if al_eq(hds, sym("bad")) else xa_gtyp_quote_add_hds_raw(val, head(dyn1), hds, hn)))
    nhds = head(hr)
    nhn = tail(hr)
    if (al_equal(nacc, "__het__") and al_eq(nhds, sym("bad"))):
        return xa_gtyp_quote_cont(["h", "list"], rem, dyn1)
    elif (todo is None):
        if al_equal(nacc, "__het__"):
            return xa_gtyp_quote_cont(["h", "list", reverse(nhds)], rem, dyn1)
        elif al_equal(nacc, "__err__"):
            gid = tail(dyn1)
            return xa_gtyp_quote_cont(["g", "list", [["uv", gid]]], rem, cons(head(dyn1), (gid + 1)))
        elif (al_truthy(nhasany) or (nacc is None)):
            return xa_gtyp_quote_cont("list", rem, dyn1)
        else:
            return xa_gtyp_quote_cont(["g", "list", [nacc]], rem, dyn1)
    else:
        return xa_gtyp_quote_eval(head(todo), cons([3, nacc, nhasany, nhds, nhn, tail(todo), None], rem), dyn1)

# Continuation step for `xa-gtyp-quote-eval` joining quoted list/vector elements and assembling pair types.
def xa_gtyp_quote_cont(val, kstk, dyn):
    if (kstk is None):
        return cons(val, dyn)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 3):
            return xa_gtyp_quote_cont_elem(fr, rem, val, dyn)
        elif al_equal(kind, 0):
            ctor = nth(1, fr)
            ndone = cons(val, nth(2, fr))
            todo = nth(3, fr)
            if (todo is None):
                elems = reverse(ndone)
                jr = xa_gtyp_join_list(elems, dyn, None)
                jt = head(jr)
                dyn1 = tail(jr)
                if al_equal(jt, "__het__"):
                    return xa_gtyp_quote_cont((["h", ctor, elems] if al_equal(ctor, "vec") else xa_gtyp_mk_het_list(elems, head(dyn1))), rem, dyn1)
                elif al_equal(jt, "__err__"):
                    gid = tail(dyn1)
                    return xa_gtyp_quote_cont((["g", ctor, [["uv", gid]], elems] if al_equal(ctor, "vec") else ["g", ctor, [["uv", gid]]]), rem, cons(head(dyn1), (gid + 1)))
                elif (jt is None):
                    return xa_gtyp_quote_cont((["g", ctor, [None], elems] if al_equal(ctor, "vec") else ctor), rem, dyn1)
                else:
                    return xa_gtyp_quote_cont((["g", ctor, [jt], elems] if al_equal(ctor, "vec") else ["g", ctor, [jt]]), rem, dyn1)
            else:
                return xa_gtyp_quote_eval(head(todo), cons([0, ctor, ndone, tail(todo)], rem), dyn)
        elif al_equal(kind, 1):
            return xa_gtyp_quote_eval(nth(1, fr), cons([2, val], rem), dyn)
        else:
            return xa_gtyp_quote_cont(["g", "pair", [nth(1, fr), val]], rem, dyn)

# Predicate returning `t` when every element in a raw parameter type list is `nil` (unannotated).
def xa_gtyp_all_nil_p(xs):
    if (xs is None):
        return True
    elif (not (head(xs) is None)):
        return None
    else:
        return xa_gtyp_all_nil_p(tail(xs))

# Tests whether a recorded `" ?gfn:"` raw signature has no declared parameter or return type annotations.
def xa_gtyp_rawsig_untyped_p(ghit):
    return (True if (ghit is None) else (xa_gtyp_all_nil_p(head(ghit)) if (tail(ghit) is None) else None))

# Erases a freshly allocated unification variable `("uv" gid)` to `nil` (`any`) when it remained unconstrained.
def xa_gtyp_own_uv_or_nil(rt, gid):
    if (pairp(rt) and al_equal(head(rt), "uv") and al_equal(nth(1, rt), gid)):
        return None
    else:
        return rt

# Unifies each `append` argument against `("g" "list" (elem-uv))`, returning `(nil . dyn)` on element mismatch
# or heterogeneous list input.
def xa_gtyp_eval_append_loop(xs, elem_uv, dyn):
    if (xs is None):
        return cons(True, dyn)
    else:
        a0 = head(xs)
        d0 = xa_gtyp_deref(a0, head(dyn))
        if (pairp(d0) and al_equal(head(d0), "h")):
            return cons(None, dyn)
        else:
            ur = xa_gtyp_compat_one(a0, ["g", "list", [elem_uv]], dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_eval_append_loop(tail(xs), elem_uv, tail(ur))
            else:
                return cons(None, dyn)

# Infers the result type of `(append ...)`, returning `("g" "list" (T))` when homogeneous, `"list"` if
# unconstrained, or an element-less `("h" "list")` when operand element types conflict, which owes the union of the
# operands' obligations (`xa-gtyp-append-obl`). Under `--strict-types` (`strict-p`), typed `(pid M)` protocols and
# rigid type parameters survive recursively across operands regardless of order.
def xa_gtyp_eval_append(arg_vals, dyn, strict_p):
    if (arg_vals is None):
        return cons(None, dyn)
    else:
        se = (xa_gtyp_append_strict_elems(arg_vals, head(dyn), None, None) if al_truthy(strict_p) else None)
        if (pairp(se) and pairp(head(se))):
            elems = head(se)
            jr = xa_gtyp_join_list(elems, dyn, True)
            jt = head(jr)
            dyn1 = tail(jr)
            if al_equal(jt, "__het__"):
                uj = xa_gtyp_append_join_strict(tail(elems), head(elems), dyn)
                if ((head(uj) is None) or al_truthy(xa_gtyp_ja_p(head(uj)))):
                    closed = xa_gtyp_mk_or(xa_gtyp_resolve_list(elems, head(tail(uj)), None))
                    return cons(xa_gtyp_append_keep_neg(["g", "list", [closed]], arg_vals, head(tail(uj))), tail(uj))
                else:
                    return cons(xa_gtyp_append_keep_neg(["g", "list", [head(uj)]], arg_vals, head(tail(uj))), tail(uj))
            elif (jt is None):
                return cons(xa_gtyp_append_keep_neg("list", arg_vals, head(dyn1)), dyn1)
            else:
                return cons(xa_gtyp_append_keep_neg(["g", "list", [jt]], arg_vals, head(dyn1)), dyn1)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            dyn1 = cons(head(dyn), (gid + 1))
            res = xa_gtyp_eval_append_loop(arg_vals, uv, dyn1)
            if (head(res) is None):
                return cons(xa_gtyp_mk_h("list", None, xa_gtyp_append_obl(arg_vals, head(dyn), None)), dyn)
            else:
                dyn2 = tail(res)
                rt = xa_gtyp_resolve_eval(uv, head(dyn2), None)
                return cons(
                    xa_gtyp_append_keep_neg(("list" if ((rt is None) or (xa_gtyp_own_uv_or_nil(rt, gid) is None)) else ["g", "list", [rt]]), arg_vals, head(dyn2)),
                    dyn2
                )

# `append` result `r` kept as an element-less list owing the operands' obligations (`xa-gtyp-append-obl`) when an
# operand owes one that `r` no longer does (an `any` element slot or a bare `list` absorbed it).
def xa_gtyp_append_keep_neg(r, ts, subst):
    if al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)):
        return r
    else:
        obl = xa_gtyp_append_obl(ts, subst, None)
        if (obl is None):
            return r
        else:
            return xa_gtyp_mk_h("list", None, obl)

# Union of the obligations the `append` operands `ts` owe: a heterogeneous operand's own (`xa-gtyp-het-own-obl`), the
# element type of an obligated `(list E)`, or any other obligated operand type itself.
def xa_gtyp_append_obl(ts, subst, acc):
    if (ts is None):
        return acc
    else:
        d = xa_gtyp_deref(head(ts), subst)
        return xa_gtyp_append_obl(tail(ts), subst, (xa_gtyp_het_obl_union(acc, xa_gtyp_het_own_obl(d, subst)) if (pairp(d) and al_equal(head(d), "h")) else (acc if (xa_gtyp_eff_claim_neg_p(d, subst) is None) else (xa_gtyp_het_obl_union(acc, [xa_gtyp_resolve_eval(head(nth(2, d)), subst, None)]) if (pairp(d) and
            al_equal(head(d), "g") and
            al_equal(nth(1, d), "list") and
            al_equal(xa_list_len(nth(2, d)), 1)) else xa_gtyp_het_obl_union(acc, [xa_gtyp_resolve_eval(d, subst, None)])))))

def xa_gtyp_non_pair_loop(stk):
    if (stk is None):
        return True
    else:
        t0 = head(stk)
        rem = tail(stk)
        if ((t0 is None) or
            al_equal(t0, "__err__") or
            al_equal(t0, "nil") or
            al_equal(t0, "pair") or
            al_equal(t0, "list")):
            return None
        elif (pairp(t0) and al_equal(head(t0), "uv")):
            return None
        elif (pairp(t0) and al_equal(head(t0), "tp")):
            if (al_equal(xa_gtyp_tp_ref_kind(t0), "pair") or al_equal(xa_gtyp_tp_ref_kind(t0), "nil")):
                return None
            else:
                return xa_gtyp_non_pair_loop(rem)
        elif (pairp(t0) and al_equal(head(t0), "?") and pairp(tail(t0))):
            return xa_gtyp_non_pair_loop(cons(nth(1, t0), rem))
        elif (pairp(t0) and al_equal(head(t0), "h")):
            if (al_equal(nth(1, t0), "list") or al_equal(nth(1, t0), "pair")):
                return None
            else:
                return xa_gtyp_non_pair_loop(rem)
        elif (pairp(t0) and al_equal(head(t0), "g")):
            if (al_equal(nth(1, t0), "list") or al_equal(nth(1, t0), "pair")):
                return None
            else:
                return xa_gtyp_non_pair_loop(rem)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_non_pair_loop(cons(nth(1, t0), cons(nth(2, t0), rem)))
        elif al_truthy(xa_gtyp_or_p(t0)):
            if al_truthy(xa_gtyp_non_pair_any_p(nth(1, t0))):
                return True
            else:
                return xa_gtyp_non_pair_loop(rem)
        else:
            return xa_gtyp_non_pair_loop(rem)

# Tests whether any member of a closed union is statically known not to be a pair or list, so an
# un-narrowed union never reaches `car` / `cdr`.
def xa_gtyp_non_pair_any_p(ms):
    if (ms is None):
        return None
    elif al_truthy(xa_gtyp_non_pair_p(head(ms))):
        return True
    else:
        return xa_gtyp_non_pair_any_p(tail(ms))

# Tests whether a dereferenced generic type term is statically known not to be a pair or list.
def xa_gtyp_non_pair_p(t0):
    return xa_gtyp_non_pair_loop([t0])

# Unwraps outer `("?" ...)` nullable wrappers through `subst`, returning `(inner . was-opt-p)`.
def xa_gtyp_unwrap_opt_loop(t0, subst, optp):
    d = xa_gtyp_deref(t0, subst)
    if (pairp(d) and al_equal(head(d), "?") and pairp(tail(d))):
        return xa_gtyp_unwrap_opt_loop(nth(1, d), subst, True)
    else:
        return cons(d, optp)

# Wraps a `car`/`cdr`/`cadr`/`cddr` element type with `nil` when its pair/list receiver was nullable (`optp`).
def xa_gtyp_opt_res(res, optp, subst):
    if al_truthy(optp):
        return xa_gtyp_join_nil_with(xa_gtyp_deref_raw(res, subst), True)
    else:
        return res

# Tail-recursive explicit-stack helper testing whether any branch of a union/type term is statically non-numeric.
def xa_gtyp_non_num_loop(stk):
    if (stk is None):
        return None
    else:
        t0 = head(stk)
        rem = tail(stk)
        if ((t0 is None) or
            al_equal(t0, "__err__") or
            al_equal(t0, "i64") or
            al_equal(t0, "i64b") or
            al_equal(t0, "f64") or
            al_equal(t0, "int") or
            al_equal(t0, "num") or
            al_truthy(xa_gtyp_num_base_p(xa_gtyp_tp_ref_kind(t0)))):
            return xa_gtyp_non_num_loop(rem)
        elif (pairp(t0) and al_equal(head(t0), "uv")):
            return xa_gtyp_non_num_loop(rem)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_non_num_loop(cons(nth(1, t0), cons(nth(2, t0), rem)))
        elif al_truthy(xa_gtyp_or_p(t0)):
            if al_truthy(xa_gtyp_non_num_all_p(nth(1, t0))):
                return True
            else:
                return xa_gtyp_non_num_loop(rem)
        else:
            return True

# Tests whether any member of a closed union is statically known to be non-numeric, so an un-narrowed
# union never reaches an arithmetic builtin.
def xa_gtyp_non_num_all_p(ms):
    if (ms is None):
        return None
    elif al_truthy(xa_gtyp_non_num_p(head(ms))):
        return True
    else:
        return xa_gtyp_non_num_all_p(tail(ms))

# Tests whether a dereferenced generic type term is statically known to be non-numeric.
def xa_gtyp_non_num_p(t0):
    return xa_gtyp_non_num_loop([t0])

# Rejects any known non-numeric argument (including rigid `"tp"` vars) to `+`/`-`/`*`/`/`/`<`/`<=`/`>`/`>=`.
def xa_gtyp_chk_num_args(hn, args, state, dyn):
    if (args is None):
        return dyn
    else:
        t0 = xa_gtyp_deref(head(args), head(dyn))
        if al_truthy(xa_gtyp_non_num_p(t0)):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected numeric, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))))
        else:
            return xa_gtyp_chk_num_args(hn, tail(args), state, dyn)

# Least upper bound of two numeric scalar result types; `i64` and `f64` keep their legacy `f64` join (f64
# wins on `+`/`-`/`*`/`/`), while any `int`/`num` operand mixed with `f64` widens to the exact-or-float `num`.
def xa_gtyp_num_res_join(a, b):
    if al_equal(a, b):
        return a
    elif al_truthy(xa_gtyp_num_widen_ok_p(a, b)):
        return b
    elif al_truthy(xa_gtyp_num_widen_ok_p(b, a)):
        return a
    elif ((al_equal(a, "i64") and al_equal(b, "f64")) or (al_equal(a, "f64") and al_equal(b, "i64"))):
        return "f64"
    else:
        return "num"

# Infers the numeric result type by folding `xa-gtyp-num-res-join` over the argument types, starting from the
# carried accumulator (`"i64"` for an empty argument list); any non-numeric argument makes the result gradual.
def xa_gtyp_num_res_type(args, subst, acc):
    if (args is None):
        return acc
    else:
        t0 = xa_gtyp_deref(head(args), subst)
        b0 = (t0 if al_truthy(xa_gtyp_num_base_p(t0)) else xa_gtyp_tp_ref_kind(t0))
        if al_truthy(xa_gtyp_num_base_p(b0)):
            return xa_gtyp_num_res_type(tail(args), subst, xa_gtyp_num_res_join(acc, b0))
        else:
            return None

# Identifies stdlib helpers with built-in polymorphic signatures, avoiding unrelated name comparisons.
def xa_gtyp_std_poly_p(hn):
    if (al_len(hn) < 5):
        return None
    else:
        __xar_case_k = al_at(hn, 0)
        if al_equal(__xar_case_k, 112):
            return xa_str_in(hn, "pvec-empty", "pvecp", "pvec-len", "pvec-ref", "pvec-set", "pvec-push", "pvec-get-or")
        elif al_equal(__xar_case_k, 109):
            return al_equal(hn, "map-get-or")
        elif al_equal(__xar_case_k, 103):
            return al_equal(hn, "get-or")
        elif al_equal(__xar_case_k, 118):
            return al_equal(hn, "vec-get-or")
        elif al_equal(__xar_case_k, 108):
            return al_equal(hn, "list-head-or")
        elif al_equal(__xar_case_k, 116):
            return al_equal(hn, "try-parse-lisp")
        else:
            return None

# Helper for `*-get-or` / `list-head-or`: checks whether container `t0` had a concrete element type (or was an
# empty literal `nil` / fresh-uv container) vs a gradual `any`/bare/container-of-`any` whose return stays `any`.
def xa_gtyp_getor_elem_any_p(t0, uv, subst0, subst1):
    d1 = xa_gtyp_deref(uv, subst1)
    return (
        pairp(d1) and
        (
            al_equal(head(d1), "uv") and
            (
                al_equal(nth(1, d1), nth(1, uv)) and
                (
                    al_bool((not al_equal(t0, "nil"))) and
                    al_bool((not (pairp(t0) and
                        al_equal(head(t0), "g") and
                        pairp(nth(2, t0)) and
                        al_truthy((lambda e0: (pairp(e0) and al_equal(head(e0), "uv")))(xa_gtyp_deref(head(nth(2, t0)), subst0))))))
                )
            )
        )
    )

# Checks the fallback argument of `*-get-or` / `list-head-or` against container element type `ev`:
# a `nil` fallback yields nullable `(? ev)` (via `xa-gtyp-join-nil-with`), while any other fallback
# must unify with `ev` (preserving type-mismatch diagnostics), and the result keeps `ev` with its bottom slots
# filled from the fallback (`xa-gtyp-bot-keep`), which the call returns when the element is missing.
def xa_gtyp_chk_getor_def(hn, tdef, ev, own_gid, state, dyn):
    ddef = xa_gtyp_deref(tdef, head(dyn))
    dev = (None if (ev is None) else xa_gtyp_deref(ev, head(dyn)))
    if (al_equal(ddef, "nil") and
        (not (dev is None)) and
        (not (pairp(dev) and al_equal(head(dev), "uv")))):
        return cons(xa_gtyp_join_nil_with(xa_gtyp_resolve_eval(dev, head(dyn), None), True), dyn)
    elif ((not (ev is None)) and al_truthy(xa_gtyp_ja_wash_p(tdef, ev, head(dyn)))):
        jr = xa_gtyp_join2_strict(ev, tdef, dyn, True)
        rt = head(jr)
        return cons((rt if (own_gid is None) else xa_gtyp_own_uv_or_nil(rt, own_gid)), tail(jr))
    else:
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [tdef], [xa_gtyp_bot_exp(tdef, ev, head(dyn))], state, dyn)
        rt0 = (None if (ev is None) else xa_gtyp_bot_keep(tdef, ev, head(dyn2)))
        mr = (
            cons(None, dyn2)
            if (rt0 is None)
            else xa_gtyp_strict_pid_merge2(tdef, rt0, rt0, dyn2, state[10])
        )
        rt = head(mr)
        return cons((rt if (own_gid is None) else xa_gtyp_own_uv_or_nil(rt, own_gid)), tail(mr))

# Types an in-bounds constant-index tuple `vec-get-or` as the exact slot type `tk`: the exact-length tuple guard means
# the default is never returned, but a non-`nil` default must still be compatible with `tk` (else a type error).
def xa_gtyp_tuple_getor_slot(hn, tdef, tk, state, dyn):
    if al_equal(xa_gtyp_deref(tdef, head(dyn)), "nil"):
        return cons(xa_gtyp_resolve_eval(tk, head(dyn), None), dyn)
    else:
        dyn2 = xa_gtyp_chk_arg_pairs(hn, [tdef], [tk], state, dyn)
        return cons(xa_gtyp_resolve_eval(tk, head(dyn2), None), dyn2)

# Polymorphic type inference and checking for embedded stdlib container helpers (`pvec-*`, `*-get-or`,
# `list-head-or`, `try-parse-lisp`) when not shadowed by user code. An element read as `any` from a container owing a
# negative effect obligation (a refined type parameter a generic re-check marks) is refused (`xa-gtyp-vecref-neg-chk`).
def xa_gtyp_eval_std_poly(hn, argc, args_orig, arg_vals, state, dyn):
    if (al_equal(hn, "pvec-empty") and al_equal(argc, 0)):
        gid = tail(dyn)
        return cons(["g", "pvec", [["uv", gid]]], cons(head(dyn), (gid + 1)))
    elif (al_equal(hn, "pvecp") and al_equal(argc, 1)):
        return cons("bool", dyn)
    elif (al_equal(hn, "pvec-len") and al_equal(argc, 1)):
        gid = tail(dyn)
        uv = ["uv", gid]
        __th_1 = cons(head(dyn), (gid + 1))
        __th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [["g", "pvec", [uv]]], state, __th_1)
        return cons("i64", __th_2)
    elif (al_equal(hn, "pvec-push") and al_equal(argc, 2)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if al_equal(xa_gtyp_tp_ref_kind(t0), "pvec"):
            return cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            pexp = ["g", "pvec", [uv]]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [pexp, uv], state, dyn1)
            rt = xa_gtyp_resolve_eval(uv, head(dyn2), None)
            mr = xa_gtyp_strict_pid_merge2(rt, nth(1, arg_vals), rt, dyn2, state[10])
            return cons(["g", "pvec", [head(mr)]], tail(mr))
    elif (al_equal(hn, "pvec-ref") and al_equal(argc, 2)):
        gid = tail(dyn)
        uv = ["uv", gid]
        pexp = ["g", "pvec", [uv]]
        dyn1 = cons(head(dyn), (gid + 1))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [pexp, "i64"], state, dyn1)
        rt = xa_gtyp_resolve_eval(uv, head(dyn2), None)
        return xa_gtyp_vecref_neg_chk(
            hn,
            xa_gtyp_deref(nth(0, arg_vals), head(dyn)),
            None,
            state,
            cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2)
        )
    elif (al_equal(hn, "pvec-set") and al_equal(argc, 3)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if al_equal(xa_gtyp_tp_ref_kind(t0), "pvec"):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons(xa_gtyp_tp_derived(t0, "#p", "pvec"), dyn1)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            pexp = ["g", "pvec", [uv]]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [pexp, "i64", uv], state, dyn1)
            rt = xa_gtyp_resolve_eval(uv, head(dyn2), None)
            mr = xa_gtyp_strict_pid_merge2(rt, nth(2, arg_vals), rt, dyn2, state[10])
            return cons(["g", "pvec", [head(mr)]], tail(mr))
    elif ((al_equal(hn, "map-get-or") or al_equal(hn, "get-or")) and al_equal(argc, 3)):
        tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if al_equal(xa_gtyp_tp_ref_kind(tm), "map"):
            if al_truthy(state[10]):
                ev = xa_gtyp_tp_elem(tm, "#v")
                tdef = xa_gtyp_deref(nth(2, arg_vals), head(dyn))
                if al_equal(tdef, "nil"):
                    return cons(xa_gtyp_join_nil_with(ev, True), dyn)
                else:
                    return xa_gtyp_join2_strict(ev, tdef, dyn, True)
            else:
                _k = xa_gtyp_neg_kept_chk(hn, [nth(2, arg_vals)], None, state, head(dyn))
                return xa_gtyp_vecref_neg_chk(hn, tm, None, state, cons(None, dyn))
        elif (pairp(tm) and
            (al_equal(head(tm), "m") or al_equal(head(tm), "g")) and
            al_equal(nth(1, tm), "map") and
            al_equal(xa_list_len(nth(2, tm)), 2)):
            mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn))
            mv0 = xa_gtyp_deref(nth(1, nth(2, tm)), head(dyn))
            ek = (None if al_equal(mk0, "__het__") else mk0)
            ev = (None if al_equal(mv0, "__het__") else mv0)
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], [ek], state, dyn)
            return xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), ev, None, state, dyn1)
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            mexp = ["g", "map", [uk, uv]]
            dyn1 = cons(head(dyn), (gid + 2))
            dyn1a = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals), nth(1, arg_vals)], [mexp, uk], state, dyn1)
            return xa_gtyp_vecref_neg_chk(
                hn,
                tm,
                None,
                state,
                (
                    (
                        lambda _k:
                            cons(None, dyn1a)
                    )(xa_gtyp_neg_kept_chk(hn, [nth(2, arg_vals)], None, state, head(dyn1a)))
                    if al_truthy(xa_gtyp_getor_elem_any_p(tm, uv, head(dyn), head(dyn1a)))
                    else xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, (gid + 1), state, dyn1a)
                )
            )
    elif (al_equal(hn, "vec-get-or") and al_equal(argc, 3)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            ts = nth(2, t0)
            n = xa_list_len(ts)
            idx = nth(1, args_orig)
            tdef = nth(2, arg_vals)
            if (numberp(idx) and (not f64p(idx))):
                ridx = ((n + idx) if (idx < 0) else idx)
                if ((ridx < 0) or (ridx >= n)):
                    return cons(xa_gtyp_resolve_eval(tdef, head(dyn1), None), dyn1)
                else:
                    return xa_gtyp_tuple_getor_slot(hn, tdef, nth(ridx, ts), state, dyn1)
            else:
                return xa_gtyp_tuple_getor_dyn(hn, t0, ts, tdef, state, dyn1)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            vexp = ["g", "vec", [uv]]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn1a = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals), nth(1, arg_vals)], [vexp, "i64"], state, dyn1)
            return xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                (
                    (
                        lambda _k:
                            cons(None, dyn1a)
                    )(xa_gtyp_neg_kept_chk(hn, [nth(2, arg_vals)], None, state, head(dyn1a)))
                    if al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn), head(dyn1a)))
                    else xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
                )
            )
    elif (al_equal(hn, "pvec-get-or") and al_equal(argc, 3)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        gid = tail(dyn)
        uv = ["uv", gid]
        pexp = ["g", "pvec", [uv]]
        dyn1 = cons(head(dyn), (gid + 1))
        dyn1a = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals), nth(1, arg_vals)], [pexp, "i64"], state, dyn1)
        return xa_gtyp_vecref_neg_chk(
            hn,
            t0,
            None,
            state,
            (
                (
                    lambda _k:
                        cons(None, dyn1a)
                )(xa_gtyp_neg_kept_chk(hn, [nth(2, arg_vals)], None, state, head(dyn1a)))
                if al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn), head(dyn1a)))
                else xa_gtyp_chk_getor_def(hn, nth(2, arg_vals), uv, gid, state, dyn1a)
            )
        )
    elif (al_equal(hn, "list-head-or") and al_equal(argc, 2)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "pair") and
            al_equal(xa_list_len(nth(2, t0)), 2)):
            return xa_gtyp_chk_getor_def(hn, nth(1, arg_vals), nth(0, nth(2, t0)), None, state, dyn)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            lexp = ["g", "list", [uv]]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn1a = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], [lexp], state, dyn1)
            return xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                (
                    (
                        lambda _k:
                            cons(None, dyn1a)
                    )(xa_gtyp_neg_kept_chk(hn, [nth(1, arg_vals)], None, state, head(dyn1a)))
                    if al_truthy(xa_gtyp_getor_elem_any_p(t0, uv, head(dyn), head(dyn1a)))
                    else xa_gtyp_chk_getor_def(hn, nth(1, arg_vals), uv, gid, state, dyn1a)
                )
            )
    elif (al_equal(hn, "try-parse-lisp") and al_equal(argc, 1)):
        dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, ["str"], state, dyn)
        return cons("vec", dyn1)
    else:
        return cons(None, dyn)

# Tests whether an AST expression is a literal empty list (`nil`, `'()`, or `(list)`).
def xa_gtyp_lit_nil_p(e):
    return (
        al_bool((e is None)) or
        (
            (
                pairp(e) and
                (al_equal(head(e), sym("quote")) and (pairp(tail(e)) and al_bool((nth(1, e) is None))))
            ) or
            (pairp(e) and (al_equal(head(e), sym("list")) and al_bool((tail(e) is None))))
        )
    )

# Tests whether every member of a closed union is a pid (bare or typed), so `send` / `monitor` accept it.
def xa_gtyp_all_pid_p(ms):
    if (ms is None):
        return True
    elif (al_equal(head(ms), "pid") or
        (pairp(head(ms)) and al_equal(head(head(ms)), "g") and al_equal(nth(1, head(ms)), "pid"))):
        return xa_gtyp_all_pid_p(tail(ms))
    else:
        return None

# Checks a sent message against the message type of every typed pid member of a union target.
def xa_gtyp_send_or_msg(ms, msg, state, dyn):
    if (ms is None):
        return dyn
    elif (pairp(head(ms)) and
        al_equal(head(head(ms)), "g") and
        al_equal(nth(1, head(ms)), "pid") and
        al_equal(xa_list_len(nth(2, head(ms))), 1)):
        return xa_gtyp_send_or_msg(tail(ms), msg, state, xa_gtyp_chk_arg_pairs("send", [msg], [head(nth(2, head(ms)))], state, dyn))
    else:
        return xa_gtyp_send_or_msg(tail(ms), msg, state, dyn)

