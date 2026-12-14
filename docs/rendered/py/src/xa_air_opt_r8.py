# [Alien pure view (python) | 25 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Seed `s61-m` with every `i64` param whose `(range lo hi)` fact lies inside signed 61-bit `[-2^60, 2^60-1]`.
# local
def xa_air_r22_seed_s61_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        rg = xa_air_r18rf_range_fact(xa_air_v_param_facts(p))
        return xa_air_r22_seed_s61_ps(tail(ps), (
            map_put(m, nm, True)
            if (al_equal(ty, "i64") and
                pairp(rg) and
                (head(rg) >= -1152921504606846976) and
                (tail(rg) <= 1152921504606846975))
            else m
        ))

# Scan instructions of one block to mark every `i64` value guaranteed in `[-2^60, 2^60-1]` (`l.sar >= 3`, `l.sext`/`l.zext i32`).
# local
def xa_air_r22_s61_iv(iv: list[Any], i: int, n: int, vt, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        ok = (
            (
                (
                    (
                        al_or(
                            (
                                (
                                    (
                                        (
                                            al_bool((xa_air_v_op_arg1(nth(1, as_)) >= 3)) and
                                            al_bool((xa_air_v_op_arg1(nth(1, as_)) <= 63))
                                        )
                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
                                    else None
                                )
                                if al_equal(op, "l.sar")
                                else None
                            ),
                            lambda: (
                                (al_equal(op, "l.sext") or al_equal(op, "l.zext")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                                    (
                                        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                            al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32")
                                        )
                                    )
                                )
                            )
                        )
                        if al_num_eq(xa_list_len(as_), 2)
                        else None
                    )
                    if al_equal(str(xa_air_v_param_type(head(ds))), "i64")
                    else None
                )
                if (tail(ds) is None)
                else None
            )
            if pairp(ds)
            else None
        )
        return xa_air_r22_s61_iv(iv, al_wrap((i + 1)), n, vt, (map_put(m, xa_air_v_dst_name(head(ds)), True) if al_truthy(ok) else m))

# Scan all blocks to collect initial `s61-m` and all block names targeted by any instruction-level `blk-ref`.
# local
def xa_air_r22_s61_blks(blks: list[Any], b: int, nb: int, vt, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        m1 = xa_air_r22_seed_s61_ps(xa_air_blk_params(blk), m)
        return xa_air_r22_s61_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r22_s61_iv(iv, 0, al_len(iv), vt, m1))

# Collect instruction-level `blk-ref` targets across `ops`.
# local
def xa_air_r22_iref_ops(ops, m):
    if (ops is None):
        return m
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        return xa_air_r22_iref_ops(tail(ops), map_put(m, str(xa_air_v_op_arg1(head(ops))), True))
    else:
        return xa_air_r22_iref_ops(tail(ops), m)

# Collect instruction-level `blk-ref` targets across one block's instructions.
# local
def xa_air_r22_iref_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_r22_iref_iv(iv, al_wrap((i + 1)), n, xa_air_r22_iref_ops(xa_air_inst_args(al_vec_ref(iv, i)), m))

# Collect instruction-level `blk-ref` targets across all blocks.
# local
def xa_air_r22_iref_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r22_iref_blks(blks, al_wrap((b + 1)), nb, xa_air_r22_iref_iv(iv, 0, al_len(iv), m))

# Check whether every incoming terminator edge to `(bnm, pidx)` passes a value in `s61-m` (or fixnum imm or self `pnm`).
# Returns `(cons ok-p non-self-p)`.
# local
def xa_air_r22_in_ops(ops, bnm: str, pidx: int, pnm: str, s61_m, ok, nself):
    if ((not al_truthy(ok)) or (ops is None)):
        return cons(ok, nself)
    else:
        a = head(ops)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), bnm)):
            ea = xa_air_v_op_arg2(a)
            if (xa_list_len(ea) <= pidx):
                return cons(None, None)
            else:
                v = nth(pidx, ea)
                tg = xa_air_v_op_tag(v)
                if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(v), pnm)):
                    return xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, nself)
                elif (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(v) in s61_m)):
                    return xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, True)
                elif (al_eq(tg, sym("imm-i")) and al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v)))):
                    return xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, True)
                else:
                    return cons(None, None)
        elif al_eq(xa_air_v_op_tag(a), sym("sw-arm")):
            return xa_air_r22_in_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, s61_m, ok, nself)
        else:
            return xa_air_r22_in_ops(tail(ops), bnm, pidx, pnm, s61_m, ok, nself)

# Walk all blocks' terminators checking incoming args for param `(bnm, pidx, pnm)`.
# local
def xa_air_r22_param_s61_p(blks: list[Any], b: int, nb: int, bnm: str, pidx: int, pnm: str, s61_m, nself) -> bool:
    if (b >= nb):
        return nself
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        r = (
            cons(True, nself)
            if (tm is None)
            else xa_air_r22_in_ops(xa_air_term_args(tm), bnm, pidx, pnm, s61_m, True, nself)
        )
        if (not al_truthy(head(r))):
            return None
        else:
            return xa_air_r22_param_s61_p(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, s61_m, tail(r))

# Promote block params of `blk` whose every incoming edge is already in `s61-m`.
# local
def xa_air_r22_s61_blk_ps(ps, pidx: int, bnm: str, blks: list[Any], nb: int, s61_m):
    if (ps is None):
        return s61_m
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        return xa_air_r22_s61_blk_ps(tail(ps), al_wrap((pidx + 1)), bnm, blks, nb, (
            map_put(s61_m, nm, True)
            if (al_equal(ty, "i64") and
                (not (nm in s61_m)) and
                al_truthy(xa_air_r22_param_s61_p(blks, 0, nb, bnm, pidx, nm, s61_m, None)))
            else s61_m
        ))

# Promote `s61-m` across all non-handler blocks without instruction-level `blk-ref`s.
# local
def xa_air_r22_s61_params(blks: list[Any], b: int, nb: int, iref_m, s61_m):
    if (b >= nb):
        return s61_m
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        s1 = (
            s61_m
            if (al_num_eq(b, 0) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (bnm in iref_m))
            else xa_air_r22_s61_blk_ps(xa_air_blk_params(blk), 0, bnm, blks, nb, s61_m)
        )
        return xa_air_r22_s61_params(blks, al_wrap((b + 1)), nb, iref_m, s1)

# True when `T` is a scalar memory type supported by alias-free `l.store -> l.load` forwarding / self-store DSE.
# local
def xa_air_r22_mty_p(ty: str) -> bool:
    return (
        al_equal(ty, "i8") or
        (
            al_equal(ty, "i16") or
            (al_equal(ty, "i32") or (al_equal(ty, "i64") or (al_equal(ty, "f64") or al_equal(ty, "val"))))
        )
    )

# Derive sole-predecessor edge state `(list eq-m ne-m nn-m ld-m st-m)` for block `b` from `out-m`.
# Inherits `eq-m`/`ne-m`/`nn-m` from `idom[b]`; inherits `ld-m`/`st-m` ONLY along a sole non-handler pred edge.
# local
def xa_air_r22_edge_st(b: int, blks: list[Any], bi, preds_m, def_m, vt, iref_m, out_m, idom):
    idb = idom.get(b)
    id_st = (out_m.get(idb) if ((b > 0) and (not (idb is None)) and (idb in out_m)) else None)
    eq0 = ({} if (id_st is None) else nth(0, id_st))
    ne0 = ({} if (id_st is None) else nth(1, id_st))
    nn0 = ({} if (id_st is None) else nth(2, id_st))
    ps = preds_m.get(b)
    bblk = (al_vec_ref(blks, b) if (b > 0) else None)
    bnm = ("" if (bblk is None) else str(xa_air_blk_name(bblk)))
    sole_p = (
        al_bool((b > 0)) and
        (
            pairp(ps) and
            (
                al_bool((tail(ps) is None)) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(bblk), "handler")))) and
                    al_bool((not (bnm in iref_m)))
                )
            )
        )
    )
    p_st = (out_m.get(head(ps)) if (al_truthy(sole_p) and (head(ps) in out_m)) else None)
    ld0 = ({} if (p_st is None) else nth(3, p_st))
    st0 = ({} if (p_st is None) else nth(4, p_st))
    if (not al_truthy(sole_p)):
        return [eq0, ne0, nn0, ld0, st0]
    else:
        p = head(ps)
        pblk = al_vec_ref(blks, p)
        tm = xa_air_blk_term(pblk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (not ((not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return [eq0, ne0, nn0, ld0, st0]
        else:
            tb = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fb = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((tb is None) or
                (fb is None) or
                al_num_eq(tb, fb) or
                ((not al_num_eq(b, tb)) and (not al_num_eq(b, fb)))):
                return [eq0, ne0, nn0, ld0, st0]
            else:
                is_t = al_bool(al_num_eq(b, tb))
                ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
                cas = (None if (ci is None) else xa_air_inst_args(ci))
                if (not (al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(0, cas), vt)), "i64") and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))):
                    return [eq0, ne0, nn0, ld0, st0]
                else:
                    x = xa_air_v_op_arg1(nth(0, cas))
                    k = xa_air_v_op_arg1(nth(1, cas))
                    eq1 = (
                        map_put(eq0, x, k)
                        if ((al_equal(cop, "l.eq") and al_truthy(is_t)) or
                            (al_equal(cop, "l.ne") and (not al_truthy(is_t))))
                        else eq0
                    )
                    ne_old = ne0.get(x)
                    ne1 = (
                        map_put(ne0, x, cons(k, ne_old))
                        if (((al_equal(cop, "l.eq") and (not al_truthy(is_t))) or
                                (al_equal(cop, "l.ne") and al_truthy(is_t))) and
                            (not al_truthy(xa_air_r17sp_mem_i(ne_old, k))) and
                            (xa_list_len(ne_old) < 8))
                        else ne0
                    )
                    nn1 = (
                        map_put(nn0, x, True)
                        if ((al_equal(cop, "l.lt") and (not al_truthy(is_t)) and (k >= 0)) or
                            (al_equal(cop, "l.ge") and al_truthy(is_t) and (k >= 0)) or
                            (al_equal(cop, "l.le") and (not al_truthy(is_t)) and (k >= -1)) or
                            (al_equal(cop, "l.gt") and al_truthy(is_t) and (k >= -1)) or
                            (al_equal(cop, "l.ult") and al_truthy(is_t) and (k > 0)) or
                            (al_equal(cop, "l.ule") and al_truthy(is_t) and (k >= 0)))
                        else nn0
                    )
                    return [eq1, ne1, nn1, ld0, st0]

# Rewrite one block's instructions for R22-A (eq/ne folding, sub-zero fold, 61-bit sar-shl unbox, self-store DSE & fwd).
# local
def xa_air_r22_fold_iv(iv: list[Any], i: int, n: int, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), def_m, ld_m, st_m, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        plain = (al_bool((xa_air_inst_attrs(ins) is None)) and al_bool((xa_air_inst_facts(ins) is None)))
        one_d = ((pairp(ds) and al_bool((tail(ds) is None))) if al_truthy(plain) else None)
        dnm = (xa_air_v_dst_name(head(ds)) if al_truthy(one_d) else "")
        dty = (str(xa_air_v_param_type(head(ds))) if al_truthy(one_d) else "")
        if (al_truthy(plain) and
            al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_truthy(xa_air_r22_mty_p(str(xa_air_v_op_arg1(nth(0, as_))))) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
            ty = str(xa_air_v_op_arg1(nth(0, as_)))
            b = xa_air_v_op_arg1(nth(1, as_))
            off = xa_air_v_op_arg1(nth(2, as_))
            vop = xa_air_opt_subst_resolve(nth(3, as_), sub_m, 0)
            key = (ty + "|" + b + "|" + str(off))
            vnm = (xa_air_v_op_arg1(vop) if al_eq(xa_air_v_op_tag(vop), sym("var")) else "")
            v_ok = (al_bool((not al_equal(vnm, ""))) and al_equal(str(xa_air_v_op_type(vop, vt)), ty))
            if (al_truthy(v_ok) and al_equal(ld_m.get(vnm), key)):
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, acc, True)
            else:
                st1 = (map_put({}, key, cons(vop, ty)) if al_truthy(v_ok) else {})
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, {}, st1, sub_m, cons(ins, acc), chg)
        elif (al_truthy(one_d) and
            al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_truthy(xa_air_r22_mty_p(dty)) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), dty) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
            (xa_air_v_op_arg1(nth(2, as_)) >= 0)):
            key = (dty + "|" + xa_air_v_op_arg1(nth(1, as_)) + "|" + str(xa_air_v_op_arg1(nth(2, as_))))
            hit = st_m.get(key)
            if (pairp(hit) and al_equal(tail(hit), dty) and (not (dnm in href_m))):
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, map_put(sub_m, dnm, head(hit)), acc, True)
            else:
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, map_put(ld_m, dnm, key), map_put(st_m, key, cons([sym("var"), dnm], dty)), sub_m, cons(ins, acc), chg)
        elif (al_truthy(one_d) and
            (al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            al_equal(dty, "b1") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
            x0 = xa_air_v_op_arg1(nth(0, as_))
            k0 = xa_air_v_op_arg1(nth(1, as_))
            xi = (def_m.get(x0) if al_num_eq(k0, 0) else None)
            xop = ("" if (xi is None) else str(xa_air_inst_op(xi)))
            xas = (None if (xi is None) else xa_air_inst_args(xi))
            sub_ok = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xas)))
                                        if al_eq(xa_air_v_op_tag(nth(1, xas)), sym("imm-i"))
                                        else None
                                    )
                                    if al_equal(str(xa_air_v_op_type(nth(0, xas), vt)), "i64")
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(0, xas)), sym("var"))
                                else None
                            )
                            if al_num_eq(xa_list_len(xas), 2)
                            else None
                        )
                        if (xa_air_inst_facts(xi) is None)
                        else None
                    )
                    if (xa_air_inst_attrs(xi) is None)
                    else None
                )
                if al_equal(xop, "l.sub")
                else None
            )
            x = (xa_air_v_op_arg1(nth(0, xas)) if al_truthy(sub_ok) else x0)
            k = (xa_air_v_op_arg1(nth(1, xas)) if al_truthy(sub_ok) else k0)
            is_eq = al_equal(op, "l.eq")
            fold_v = ((sym("b1-t") if al_truthy(is_eq) else sym("b1-f")) if (((x in eq_m) and al_num_eq(eq_m.get(x), k)) or
                (al_truthy(sub_ok) and (x0 in eq_m) and al_num_eq(eq_m.get(x0), 0))) else ((sym("b1-f") if al_truthy(is_eq) else sym("b1-t")) if ((x in eq_m) or
                al_truthy(xa_air_r17sp_mem_i(ne_m.get(x), k)) or
                (al_truthy(sub_ok) and ((x0 in eq_m) or al_truthy(xa_air_r17sp_mem_i(ne_m.get(x0), 0))))) else None))
            if (not (fold_v is None)):
                ni = xa_air_mk_inst(
                    ds,
                    "l.eq",
                    (
                        [[sym("imm-i"), 0], [sym("imm-i"), 0]]
                        if al_eq(fold_v, sym("b1-t"))
                        else [[sym("imm-i"), 0], [sym("imm-i"), 1]]
                    ),
                    None,
                    xa_air_inst_src(ins),
                    None
                )
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), True)
            elif al_truthy(sub_ok):
                ni = xa_air_mk_inst(ds, op, [nth(0, xas), nth(1, xas)], None, xa_air_inst_src(ins), None)
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), True)
            else:
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
        elif (al_truthy(one_d) and
            al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            xi = def_m.get(xa_air_v_op_arg1(nth(0, as_)))
            xop = ("" if (xi is None) else str(xa_air_inst_op(xi)))
            xas = (None if (xi is None) else xa_air_inst_args(xi))
            ni = (
                (
                    lambda k2:
                        (
                            lambda shi:
                                (
                                    (
                                        lambda wnm:
                                            (
                                                lambda dk:
                                                    (
                                                        lambda delta:
                                                            (
                                                                xa_air_mk_inst(ds, xop, [[sym("var"), wnm], [sym("imm-i"), dk]], None, xa_air_inst_src(ins), None)
                                                                if ((wnm in s61_m) and
                                                                    (al_num_eq(delta, 0) or ((delta < 0) and (delta >= -1024) and (wnm in nn_m))))
                                                                else None
                                                            )
                                                    )((al_wrap((0 - dk)) if al_equal(xop, "l.sub") else dk))
                                            )((k2 >> 3))
                                    )(xa_air_v_op_arg1(nth(0, xa_air_inst_args(shi))))
                                    if (al_num_eq((k2 & 7), 0) and
                                        (k2 >= -8192) and
                                        (k2 <= 8192) and
                                        (not (shi is None)) and
                                        al_equal(str(xa_air_inst_op(shi)), "l.shl") and
                                        al_num_eq(xa_list_len(xa_air_inst_args(shi)), 2) and
                                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(shi))), sym("var")) and
                                        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(shi))), sym("imm-i")) and
                                        al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(shi))), 3))
                                    else None
                                )
                        )(def_m.get(xa_air_v_op_arg1(nth(0, xas))))
                )(xa_air_v_op_arg1(nth(1, xas)))
                if ((al_equal(xop, "l.sub") or al_equal(xop, "l.add")) and
                    al_num_eq(xa_list_len(xas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, xas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, xas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xas)))))
                else None
            )
            if (not (ni is None)):
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, map_put(def_m, dnm, ni), href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ni, acc), True)
            else:
                return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
        elif (al_truthy(xa_air_r17sp_pure_op_p(op)) or al_equal(op, "l.load") or al_equal(op, "l.loadx")):
            return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, ld_m, st_m, sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r22_fold_iv(iv, al_wrap((i + 1)), n, vt, def_m, href_m, s61_m, eq_m, ne_m, nn_m, {}, {}, sub_m, cons(ins, acc), chg)

# RPO walk for R22-A across all blocks of a function.
# local
def xa_air_r22_rpo(rpo, blks: list[Any], bi, preds_m, idom, vt, def_m, href_m, iref_m, s61_m, nb: int, out_m, sub_m, edits, chg):
    if (rpo is None):
        return [xa_air_r2_apply_edits(blks, 0, nb, edits, None), sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        es = xa_air_r22_edge_st(b, blks, bi, preds_m, def_m, vt, iref_m, out_m, idom)
        r = xa_air_r22_fold_iv(iv, 0, al_len(iv), vt, def_m, href_m, s61_m, nth(0, es), nth(1, es), nth(2, es), nth(3, es), nth(4, es), sub_m, None, None)
        bchg = nth(5, r)
        edits1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        ost = [nth(0, es), nth(1, es), nth(2, es), nth(2, r), nth(3, r)]
        return xa_air_r22_rpo(tail(rpo), blks, bi, preds_m, idom, vt, nth(1, r), href_m, iref_m, s61_m, nb, map_put(out_m, b, ost), nth(4, r), edits1, (chg if al_truthy(chg) else bchg))

# Extract `(len-is N)` when facts list `fs` carries both `(kind i32-vec)` and `(len-is N)` (`N > 0`), else -1.
# local
def xa_air_r22_facts_i32len(fs, has_k, n: int) -> int:
    if (fs is None):
        if (al_truthy(has_k) and (n > 0)):
            return n
        else:
            return -1
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        al_equal(str(head(tail(head(fs)))), "i32-vec")):
        return xa_air_r22_facts_i32len(tail(fs), True, n)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-is") and
        pairp(tail(head(fs))) and
        al_truthy(xa_air_s3_fixnum_p(head(tail(head(fs))))) and
        (head(tail(head(fs))) > 0)):
        return xa_air_r22_facts_i32len(tail(fs), has_k, head(tail(head(fs))))
    else:
        return xa_air_r22_facts_i32len(tail(fs), has_k, n)

# Find `(kind i32-vec) (len-is N)` in parameter list `ps` for `base`, else -1.
# local
def xa_air_r22_param_i32len(ps, base: str) -> int:
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), base):
        return xa_air_r22_facts_i32len(xa_air_v_param_facts(head(ps)), None, -1)
    else:
        return xa_air_r22_param_i32len(tail(ps), base)

# Proven `i32-vec` length of `base` dominating block `b1`, or -1.
# local
def xa_air_r22_i32v_len(fn, blks: list[Any], base: str, b1: int, vt, def_m, idom, nb: int) -> int:
    pl = xa_air_r22_param_i32len(xa_air_fn_params(fn), base)
    if (pl > 0):
        return pl
    else:
        ve = vt.get(base)
        db = (-1 if (ve is None) else nth(3, ve))
        if ((not numberp(db)) or
            (db < 0) or
            (not (al_num_eq(db, b1) or al_truthy(xa_air_r1_dom_p(db, b1, idom, nb))))):
            return -1
        else:
            bpl = xa_air_r22_param_i32len(xa_air_blk_params(al_vec_ref(blks, db)), base)
            if (bpl > 0):
                return bpl
            else:
                ins = def_m.get(base)
                if (ins is None):
                    return -1
                else:
                    return xa_air_r22_facts_i32len(xa_air_inst_facts(ins), None, -1)

# True when instruction `ins` in `B2` is safe to speculate into `B1` (pure non-trapping ALU/cast or proven-in-bounds `i32-vec` load).
# local
def xa_air_r22_za_inst_ok_p(ins, fn, blks: list[Any], b1: int, vt, def_m, idom, nb: int, rm) -> bool:
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    if ((not (xa_air_inst_attrs(ins) is None)) or (not (xa_air_inst_facts(ins) is None))):
        return None
    elif (al_equal(op, "l.sext") or
        al_equal(op, "l.zext") or
        al_equal(op, "l.trunc") or
        al_equal(op, "l.add") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.and") or
        al_equal(op, "l.or") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.shl") or
        al_equal(op, "l.sar") or
        al_equal(op, "l.shr") or
        al_equal(op, "l.eq") or
        al_equal(op, "l.ne")):
        return True
    elif (al_equal(op, "l.load") and
        al_num_eq(xa_list_len(as_), 3) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
        disp = xa_air_v_op_arg1(nth(2, as_))
        blen = xa_air_r22_i32v_len(fn, blks, xa_air_v_op_arg1(nth(1, as_)), b1, vt, def_m, idom, nb)
        return (
            al_bool((blen > 0)) and
            (
                al_bool((blen <= 268435455)) and
                (
                    al_bool((disp >= 11)) and
                    (
                        al_bool(al_num_eq((al_wrap((disp - 11)) & 3), 0)) and
                        al_bool(((al_wrap((disp - 11)) >> 2) < blen))
                    )
                )
            )
        )
    elif (al_equal(op, "l.loadx") and
        al_num_eq(xa_list_len(as_), 5) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
        disp = xa_air_v_op_arg1(nth(4, as_))
        blen = xa_air_r22_i32v_len(fn, blks, xa_air_v_op_arg1(nth(1, as_)), b1, vt, def_m, idom, nb)
        irg = rm.get(xa_air_v_op_arg1(nth(2, as_)))
        return (
            al_bool((blen > 0)) and
            (
                al_bool((blen <= 268435455)) and
                (
                    al_bool((disp >= 11)) and
                    (
                        al_bool(al_num_eq((al_wrap((disp - 11)) & 3), 0)) and
                        (
                            pairp(irg) and
                            (
                                al_bool((head(irg) >= 0)) and
                                (
                                    al_bool((tail(irg) <= 268435455)) and
                                    al_bool((al_wrap(((al_wrap((disp - 11)) >> 2) + tail(irg))) < blen))
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        return None

# Check all instructions `i..lim-1` in `iv` are safe to speculate into `b1`.
# local
def xa_air_r22_za_iv_ok_p(iv: list[Any], i: int, lim: int, fn, blks: list[Any], b1: int, vt, def_m, idom, nb: int, rm) -> bool:
    if (i >= lim):
        return True
    elif (not al_truthy(xa_air_r22_za_inst_ok_p(al_vec_ref(iv, i), fn, blks, b1, vt, def_m, idom, nb, rm))):
        return None
    else:
        return xa_air_r22_za_iv_ok_p(iv, al_wrap((i + 1)), lim, fn, blks, b1, vt, def_m, idom, nb, rm)

# Extract `v` when `ins` is plain `(= (cnm b1) (l.eq v (i 0)))` with `v` an `i64` var, else `""`.
# local
def xa_air_r22_za_eq0_var(ins, cnm: str, vt) -> str:
    ds = xa_air_inst_dsts(ins)
    as_ = xa_air_inst_args(ins)
    if ((xa_air_inst_attrs(ins) is None) and
        (xa_air_inst_facts(ins) is None) and
        al_equal(str(xa_air_inst_op(ins)), "l.eq") and
        pairp(ds) and
        (tail(ds) is None) and
        al_equal(xa_air_v_dst_name(head(ds)), cnm) and
        al_equal(str(xa_air_v_param_type(head(ds))), "b1") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)):
        return xa_air_v_op_arg1(nth(0, as_))
    else:
        return ""

# Collect elements `i..lim-1` of `iv` onto `acc`, replacing `(l.sext (type i64) x_i32)` with `(l.zext (type i64) x_i32)`
# in-place when its dest equals `ztarget` (and `ztarget` has single use, so x86-64 fuses directly into `op 42`/`135`!).
# local
def xa_air_r22_za_take_z(iv: list[Any], i: int, lim: int, ztarget: str, vt, acc):
    if (i >= lim):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ni = (
            xa_air_mk_inst(ds, "l.zext", as_, None, xa_air_inst_src(ins), None)
            if ((not al_equal(ztarget, "")) and
                (xa_air_inst_attrs(ins) is None) and
                (xa_air_inst_facts(ins) is None) and
                al_equal(str(xa_air_inst_op(ins)), "l.sext") and
                pairp(ds) and
                (tail(ds) is None) and
                al_equal(xa_air_v_dst_name(head(ds)), ztarget) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32"))
            else ins
        )
        return xa_air_r22_za_take_z(iv, al_wrap((i + 1)), lim, ztarget, vt, cons(ni, acc))

# True when `b1` is itself a non-entry continuation of a short-circuit chain targeting `f-op`
# (sole pred `p0` ends in `(br _ (blk b1) f-op)`), preserving the primary fast filter on `p0`.
# local
def xa_air_r22_za_chained_p(b1: int, blks: list[Any], preds_m, f_op) -> bool:
    ps1 = preds_m.get(b1)
    if (not (pairp(ps1) and (tail(ps1) is None))):
        return None
    else:
        p0 = head(ps1)
        tm0 = xa_air_blk_term(al_vec_ref(blks, p0))
        tas0 = (None if (tm0 is None) else xa_air_term_args(tm0))
        return (
            al_bool((not (tm0 is None))) and
            (
                al_equal(str(xa_air_term_op(tm0)), "br") and
                (al_bool(al_num_eq(xa_list_len(tas0), 3)) and al_equal(nth(2, tas0), f_op))
            )
        )

# RPO pass collapsing `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` across sole-pred pure/in-bounds `B1 -> B2`
# when `B1` is already a chained arm (`A && B && C` -> `A && ((B | C) == 0)`), rewriting single-use `l.sext(i32)`
# in-place to zero-extending `l.zext(i32)` so x86-64 emits 1-cycle zero-STLF `op 42`/`op 135`.
# local
def xa_air_r22_za_rpo(rpo, fn, blks: list[Any], bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb: int, rm_entry, out_rm_m, edits, merged, fid: int, chg):
    if (rpo is None):
        return cons((xa_air_r2_apply_edits(blks, 0, nb, edits, None) if al_truthy(chg) else blks), chg)
    else:
        b1 = head(rpo)
        blk1 = al_vec_ref(blks, b1)
        iv1 = xa_air_blk_insts(blk1)
        n1 = al_len(iv1)
        rm_in = (
            rm_entry
            if al_num_eq(b1, 0)
            else xa_air_r20_rf_edge_rm(b1, blks, bi, preds_m, def_m, vt, out_rm_m, idom)
        )
        rm0 = xa_air_r18rf_seed_params(xa_air_blk_params(blk1), rm_in)
        tm1 = xa_air_blk_term(blk1)
        tas1 = (None if (tm1 is None) else xa_air_term_args(tm1))
        ok1 = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_air_r22_za_chained_p(b1, blks, preds_m, nth(2, tas1))
                                            if al_eq(xa_air_v_op_tag(nth(2, tas1)), sym("blk-ref"))
                                            else None
                                        )
                                        if (xa_air_v_op_arg2(nth(1, tas1)) is None)
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(1, tas1)), sym("blk-ref"))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(0, tas1)), sym("var"))
                                else None
                            )
                            if al_num_eq(xa_list_len(tas1), 3)
                            else None
                        )
                        if al_equal(str(xa_air_term_op(tm1)), "br")
                        else None
                    )
                    if (not (tm1 is None))
                    else None
                )
                if (n1 >= 1)
                else None
            )
            if (not (b1 in merged))
            else None
        )
        c1nm = (xa_air_v_op_arg1(nth(0, tas1)) if al_truthy(ok1) else "")
        v1nm = (
            xa_air_r22_za_eq0_var(al_vec_ref(iv1, al_wrap((n1 - 1))), c1nm, vt)
            if (al_truthy(ok1) and al_equal(uc_m.get(c1nm), 1))
            else ""
        )
        b2 = (bi.get(str(xa_air_v_op_arg1(nth(1, tas1)))) if (not al_equal(v1nm, "")) else None)
        ps2 = (None if (b2 is None) else preds_m.get(b2))
        blk2 = (
            al_vec_ref(blks, b2)
            if ((not (b2 is None)) and
                (not al_num_eq(b2, b1)) and
                (not (b2 in merged)) and
                pairp(ps2) and
                (tail(ps2) is None) and
                al_num_eq(head(ps2), b1))
            else None
        )
        b2nm = ("" if (blk2 is None) else str(xa_air_blk_name(blk2)))
        iv2 = (None if (blk2 is None) else xa_air_blk_insts(blk2))
        n2 = (0 if (iv2 is None) else al_len(iv2))
        tm2 = (None if (blk2 is None) else xa_air_blk_term(blk2))
        tas2 = (None if (tm2 is None) else xa_air_term_args(tm2))
        ok2 = (
            al_bool((not (blk2 is None))) and
            (
                al_bool((xa_air_blk_params(blk2) is None)) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk2), "handler")))) and
                    (
                        al_bool((not (b2nm in iref_m))) and
                        (
                            al_bool((n2 >= 1)) and
                            (
                                al_bool((n2 <= 4)) and
                                (
                                    al_bool((not (tm2 is None))) and
                                    (
                                        al_equal(str(xa_air_term_op(tm2)), "br") and
                                        (
                                            al_bool(al_num_eq(xa_list_len(tas2), 3)) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas2)), sym("var")) and
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(1, tas2)), sym("blk-ref")) and
                                                    (
                                                        al_equal(nth(2, tas2), nth(2, tas1)) and
                                                        al_bool((not al_equal(str(xa_air_v_op_arg1(nth(1, tas2))), b2nm)))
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
        c2nm = (xa_air_v_op_arg1(nth(0, tas2)) if al_truthy(ok2) else "")
        v2nm = (
            xa_air_r22_za_eq0_var(al_vec_ref(iv2, al_wrap((n2 - 1))), c2nm, vt)
            if (al_truthy(ok2) and al_equal(uc_m.get(c2nm), 1))
            else ""
        )
        fire = (
            xa_air_r22_za_iv_ok_p(iv2, 0, al_wrap((n2 - 1)), fn, blks, b1, vt, def_m, idom, nb, rm0)
            if (not al_equal(v2nm, ""))
            else None
        )
        if (not al_truthy(fire)):
            return xa_air_r22_za_rpo(tail(rpo), fn, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm_entry, map_put(out_rm_m, b1, rm0), edits, merged, fid, chg)
        else:
            src2 = xa_air_inst_src(al_vec_ref(iv2, al_wrap((n2 - 1))))
            z1 = (v1nm if al_equal(uc_m.get(v1nm), 1) else "")
            z2 = (v2nm if al_equal(uc_m.get(v2nm), 1) else "")
            p1 = xa_air_r22_za_take_z(iv1, 0, al_wrap((n1 - 1)), z1, vt, None)
            p2 = xa_air_r22_za_take_z(iv2, 0, al_wrap((n2 - 1)), z2, vt, p1)
            fr = xa_air_opt_fresh_var("_r22zo_", fid, vt)
            ornm = head(fr)
            fid1 = tail(fr)
            i_or = xa_air_mk_inst([[ornm, "i64"]], "l.or", [[sym("var"), v1nm], [sym("var"), v2nm]], None, src2, None)
            i_eq = xa_air_mk_inst([[c2nm, "b1"]], "l.eq", [[sym("var"), ornm], [sym("imm-i"), 0]], None, src2, None)
            niv1 = xa_air_list_to_vec(reverse(cons(i_eq, cons(i_or, p2))))
            nb1 = xa_air_mk_blk(b1, xa_air_blk_name(blk1), xa_air_blk_params(blk1), niv1, tm2, xa_air_blk_attrs(blk1))
            return xa_air_r22_za_rpo(tail(rpo), fn, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm_entry, map_put(out_rm_m, b1, rm0), map_put(edits, b1, nb1), map_put(map_put(merged, b1, True), b2, True), fid1, True)

# General-purpose AIR-L branchless zero-and pass: collapses `(v1 == 0) && (v2 == 0)` -> `((v1 | v2) == 0)` when
# `B2` contains only pure ALU/cast or proven-in-bounds `i32-vec` loads (up to `rem` rounds).
# local
def xa_air_r22_za_rounds(fn, rem: int):
    if ((rem <= 0) or (not al_truthy(xa_air_opt_loop_enabled_p(fn)))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        vt = xa_air_fn_valtbl(fn)
        bi = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
            uc_m = xa_air_opt_count_uses_blks(blks, 0, nb, {})
            iref_m = xa_air_r22_iref_blks(blks, 0, nb, {})
            rm0 = xa_air_r18rf_seed_params(xa_air_fn_params(fn), {})
            r = xa_air_r22_za_rpo(rpo, fn, blks, bi, preds_m, idom, vt, def_m, uc_m, iref_m, nb, rm0, {}, {}, {}, 0, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                return xa_air_r22_za_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))), al_wrap((rem - 1)))

# General-purpose AIR-L R22 pass: dominated `l.eq`/`l.ne` folding, `(l.sub x C) == 0 -> x == C`,
# 61-bit all-`sar-3` loop-param unbox, alias-free self-store DSE / forwarding, and branchless zero-and collapse.
def xa_air_opt_r22_fn(fn):
    f1 = (
        fn
        if (not al_truthy(xa_air_opt_loop_enabled_p(fn)))
        else (
            lambda blks:
                (
                    lambda nb:
                        (
                            lambda vt:
                                (
                                    lambda bi:
                                        (
                                            lambda pri:
                                                (
                                                    lambda preds_m:
                                                        (
                                                            lambda rpo:
                                                                (
                                                                    lambda idom:
                                                                        (
                                                                            fn
                                                                            if (not al_num_eq(xa_list_len(rpo), nb))
                                                                            else (
                                                                                lambda def_m:
                                                                                    (
                                                                                        lambda href_m:
                                                                                            (
                                                                                                lambda iref_m:
                                                                                                    (
                                                                                                        lambda s61_0:
                                                                                                            (
                                                                                                                lambda s61_m:
                                                                                                                    (
                                                                                                                        lambda r:
                                                                                                                            (
                                                                                                                                fn
                                                                                                                                if (not al_truthy(nth(2, r)))
                                                                                                                                else (
                                                                                                                                    lambda __th_1:
                                                                                                                                        (
                                                                                                                                            lambda __th_2:
                                                                                                                                                (lambda __th_3: xa_air_opt_l_cfg_dce(__th_3))(xa_air_opt_l_fn_core(__th_2))
                                                                                                                                        )(xa_air_opt_rebuild_fn(fn, __th_1))
                                                                                                                                )((
                                                                                                                                        nth(0, r)
                                                                                                                                        if al_num_eq(al_len(nth(1, r)), 0)
                                                                                                                                        else xa_air_opt_apply_subst_blks(nth(0, r), 0, nb, nth(1, r), None)
                                                                                                                                    ))
                                                                                                                            )
                                                                                                                    )(xa_air_r22_rpo(rpo, blks, bi, preds_m, idom, vt, def_m, href_m, iref_m, s61_m, nb, {}, {}, {}, None))
                                                                                                            )(xa_air_r22_s61_params(blks, 0, nb, iref_m, s61_0))
                                                                                                    )(xa_air_r22_s61_blks(blks, 0, nb, vt, xa_air_r22_seed_s61_ps(xa_air_fn_params(fn), {})))
                                                                                            )(xa_air_r22_iref_blks(blks, 0, nb, {}))
                                                                                    )(xa_air_r18_href_blks(blks, 0, nb, {}))
                                                                            )(nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {})))
                                                                        )
                                                                )(nth(2, pri))
                                                        )(nth(1, pri))
                                                )(nth(0, pri))
                                        )(xa_air_opt_blks_pri(blks, bi))
                                )(xa_air_fn_blkidx(fn))
                        )(xa_air_fn_valtbl(fn))
                )(al_len(blks))
        )(xa_air_fn_blocks(fn))
    )
    return xa_air_r22_za_rounds(f1, 2)

