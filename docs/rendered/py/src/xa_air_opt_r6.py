# [Alien pure view (python) | 217 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# local
def xa_air_r9bm_chk(r: int, m: int, lut: int, c: int, th: int, is_uge):
    if (r > m):
        return True
    else:
        want = al_bool((not al_num_eq(((lut >> (r & 63)) & 1), 0)))
        u = (r ^ c)
        got = (al_bool((u >= th)) if al_truthy(is_uge) else al_bool((u < th)))
        if al_eq(want, got):
            return xa_air_r9bm_chk(al_wrap((r + 1)), m, lut, c, th, is_uge)
        else:
            return None

# local
def xa_air_r9bm_pop(r: int, m: int, lut: int, acc: int) -> int:
    if (r > m):
        return acc
    else:
        return xa_air_r9bm_pop(al_wrap((r + 1)), m, lut, (al_wrap((acc + 1)) if (not al_num_eq(((lut >> (r & 63)) & 1), 0)) else acc))

# local
def xa_air_r9bm_find_c(c: int, m: int, lut: int, pop: int):
    if (c > m):
        return None
    else:
        th_ge = al_wrap((al_wrap((m + 1)) - pop))
        if ((th_ge >= 1) and (th_ge <= m) and al_truthy(xa_air_r9bm_chk(0, m, lut, c, th_ge, True))):
            return [c, th_ge, True]
        elif ((pop >= 1) and (pop <= m) and al_truthy(xa_air_r9bm_chk(0, m, lut, c, pop, None))):
            return [c, pop, None]
        else:
            return xa_air_r9bm_find_c(al_wrap((c + 1)), m, lut, pop)

# Returns `(cons nc add-is)` emitting either XOR-threshold (2-3 insts) or general shift-LUT (4 insts).
def xa_air_r9bm_emit(x, m_all: int, lut: int, vt):
    pow2m1 = (
        al_bool((m_all >= 1)) and
        (al_bool((m_all <= 30)) and al_bool(al_num_eq((m_all & al_wrap((m_all + 1))), 0)))
    )
    pop = (xa_air_r9bm_pop(0, m_all, lut, 0) if al_truthy(pow2m1) else 0)
    hit = (
        xa_air_r9bm_find_c(0, m_all, lut, pop)
        if (al_truthy(pow2m1) and (pop >= 1) and (pop <= m_all))
        else None
    )
    n1 = xa_air_opt_loop_fresh_blk("_r7bm_i_", "", 0, vt, {})
    tk1 = map_put({}, n1, True)
    if (not (hit is None)):
        c = nth(0, hit)
        th = nth(1, hit)
        is_uge = nth(2, hit)
        cop = ("l.uge" if al_truthy(is_uge) else "l.ult")
        if al_num_eq(c, 0):
            nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, tk1)
            return cons(
                nc,
                [
                    xa_air_mk_inst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), m_all]], None, None, None),
                    xa_air_mk_inst([[nc, "b1"]], cop, [[sym("var"), n1], [sym("imm-i"), th]], None, None, None)
                ]
            )
        else:
            nx = xa_air_opt_loop_fresh_blk("_r7bm_x_", "", 0, vt, tk1)
            nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, map_put(tk1, nx, True))
            return cons(
                nc,
                [
                    xa_air_mk_inst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), m_all]], None, None, None),
                    xa_air_mk_inst([[nx, "i64"]], "l.xor", [[sym("var"), n1], [sym("imm-i"), c]], None, None, None),
                    xa_air_mk_inst([[nc, "b1"]], cop, [[sym("var"), nx], [sym("imm-i"), th]], None, None, None)
                ]
            )
    else:
        n2 = xa_air_opt_loop_fresh_blk("_r7bm_s_", "", 0, vt, tk1)
        tk2 = map_put(tk1, n2, True)
        n3 = xa_air_opt_loop_fresh_blk("_r7bm_b_", "", 0, vt, tk2)
        tk3 = map_put(tk2, n3, True)
        nc = xa_air_opt_loop_fresh_blk("_r7bm_c_", "", 0, vt, tk3)
        return cons(
            nc,
            [
                xa_air_mk_inst([[n1, "i64"]], "l.and", [[sym("var"), x], [sym("imm-i"), m_all]], None, None, None),
                xa_air_mk_inst([[n2, "i64"]], "l.shr", [[sym("imm-i"), lut], [sym("var"), n1]], None, None, None),
                xa_air_mk_inst([[n3, "i64"]], "l.and", [[sym("var"), n2], [sym("imm-i"), 1]], None, None, None),
                xa_air_mk_inst([[nc, "b1"]], "l.ne", [[sym("var"), n3], [sym("imm-i"), 0]], None, None, None)
            ]
        )

# local
def xa_air_r9td_pure_op_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.shl") or
                (
                    al_equal(op, "l.shr") or
                    (
                        al_equal(op, "l.sar") or
                        (
                            al_equal(op, "l.and") or
                            (
                                al_equal(op, "l.or") or
                                (
                                    al_equal(op, "l.xor") or
                                    (
                                        al_equal(op, "l.sext") or
                                        (
                                            al_equal(op, "l.zext") or
                                            (
                                                al_equal(op, "l.trunc") or
                                                (
                                                    al_equal(op, "l.val.bits") or
                                                    (
                                                        al_equal(op, "l.fix.word") or
                                                        (
                                                            al_equal(op, "l.eq") or
                                                            (
                                                                al_equal(op, "l.ne") or
                                                                (
                                                                    al_equal(op, "l.lt") or
                                                                    (
                                                                        al_equal(op, "l.le") or
                                                                        (
                                                                            al_equal(op, "l.gt") or
                                                                            (
                                                                                al_equal(op, "l.ge") or
                                                                                (
                                                                                    al_equal(op, "l.ult") or
                                                                                    (
                                                                                        al_equal(op, "l.ule") or
                                                                                        (al_equal(op, "l.ugt") or (al_equal(op, "l.uge") or al_equal(op, "l.select")))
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

# local
def xa_air_r9td_insts_ok_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        if (al_truthy(xa_air_r9td_pure_op_p(op)) and pairp(ds) and (tail(ds) is None)):
            return xa_air_r9td_insts_ok_p(iv, al_wrap((i + 1)), n)
        else:
            return None

# local
def xa_air_r9td_mark_ext_args(as_, b: int, db_m, ext_m):
    if (as_ is None):
        return ext_m
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            db = db_m.get(xa_air_v_op_arg1(a))
            return xa_air_r9td_mark_ext_args(tail(as_), b, db_m, (map_put(ext_m, db, True) if ((not (db is None)) and (not al_num_eq(db, b))) else ext_m))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r9td_mark_ext_args(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), b, db_m, ext_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r9td_mark_ext_args(cons(nth(2, a), tail(as_)), b, db_m, ext_m)
        else:
            return xa_air_r9td_mark_ext_args(tail(as_), b, db_m, ext_m)

# Mark defining blocks of any SSA names referenced inside fact S-exprs (`len-of`, `len-lin`, etc.) when `db != b`.
# local
def xa_air_r9td_mark_ext_facts(stk, b: int, db_m, ext_m):
    if (stk is None):
        return ext_m
    else:
        x = head(stk)
        r = tail(stk)
        if (stringp(x) or (symbolp(x) and (not (x is None)))):
            db = db_m.get((x if stringp(x) else str(x)))
            return xa_air_r9td_mark_ext_facts(r, b, db_m, (map_put(ext_m, db, True) if ((not (db is None)) and (not al_num_eq(db, b))) else ext_m))
        elif pairp(x):
            return xa_air_r9td_mark_ext_facts(cons(head(x), cons(tail(x), r)), b, db_m, ext_m)
        else:
            return xa_air_r9td_mark_ext_facts(r, b, db_m, ext_m)

# Mark defining blocks of any SSA names referenced inside block-parameter facts of block `b`.
# local
def xa_air_r9td_mark_ext_pfacts(ps, b: int, db_m, ext_m):
    if (ps is None):
        return ext_m
    else:
        return xa_air_r9td_mark_ext_pfacts(tail(ps), b, db_m, xa_air_r9td_mark_ext_facts(xa_air_v_param_facts(head(ps)), b, db_m, ext_m))

# local
def xa_air_r9td_mark_ext_iv(iv: list[Any], i: int, n: int, b: int, db_m, ext_m):
    if (i >= n):
        return ext_m
    else:
        ins = al_vec_ref(iv, i)
        e1 = xa_air_r9td_mark_ext_args(xa_air_inst_args(ins), b, db_m, ext_m)
        e2 = xa_air_r9td_mark_ext_facts(xa_air_inst_facts(ins), b, db_m, e1)
        return xa_air_r9td_mark_ext_iv(iv, al_wrap((i + 1)), n, b, db_m, e2)

# local
def xa_air_r9td_ext_blks(blks: list[Any], b: int, nb: int, db_m, ext_m):
    if (b >= nb):
        return ext_m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        e0 = xa_air_r9td_mark_ext_pfacts(xa_air_blk_params(blk), b, db_m, ext_m)
        e1 = xa_air_r9td_mark_ext_iv(iv, 0, al_len(iv), b, db_m, e0)
        tm = xa_air_blk_term(blk)
        e2 = (e1 if (tm is None) else xa_air_r9td_mark_ext_args(xa_air_term_args(tm), b, db_m, e1))
        return xa_air_r9td_ext_blks(blks, al_wrap((b + 1)), nb, db_m, e2)

# local
def xa_air_r9td_rpo_pos(rpo, k: int, m):
    if (rpo is None):
        return m
    else:
        return xa_air_r9td_rpo_pos(tail(rpo), al_wrap((k + 1)), map_put(m, head(rpo), k))

# local
def xa_air_r9td_lh_ref_p(ref, m: int, bi, blks: list[Any], rp_m):
    if (not al_eq(xa_air_v_op_tag(ref), sym("blk-ref"))):
        return None
    else:
        ti = bi.get(str(xa_air_v_op_arg1(ref)))
        return (
            (
                al_or(
                    xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header"),
                    lambda: (al_bool((ti in rp_m)) and (al_bool((m in rp_m)) and al_bool((rp_m.get(ti) <= rp_m.get(m)))))
                )
                if (not al_num_eq(ti, m))
                else None
            )
            if (not (ti is None))
            else None
        )

# local
def xa_air_r9td_term_ok_p(tm, m: int, bi, blks: list[Any], rp_m):
    if (tm is None):
        return None
    else:
        top = str(xa_air_term_op(tm))
        tas = xa_air_term_args(tm)
        if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)):
            return xa_air_r9td_lh_ref_p(nth(0, tas), m, bi, blks, rp_m)
        elif (al_equal(top, "br") and
            al_num_eq(xa_list_len(tas), 3) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))):
            t1 = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            t2 = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            return (
                (
                    (
                        (
                            al_or(
                                xa_air_r9td_lh_ref_p(nth(1, tas), m, bi, blks, rp_m),
                                lambda: xa_air_r9td_lh_ref_p(nth(2, tas), m, bi, blks, rp_m)
                            )
                            if (not al_num_eq(t2, m))
                            else None
                        )
                        if (not al_num_eq(t1, m))
                        else None
                    )
                    if (not (t2 is None))
                    else None
                )
                if (not (t1 is None))
                else None
            )
        elif al_equal(top, "ret"):
            return True
        else:
            return None

# True when no block parameter name in `ps` is referenced by any relational fact in `frefs`.
# local
def xa_air_r9td_ps_clean_p(ps, frefs):
    if (ps is None):
        return True
    elif (xa_air_v_param_name(head(ps)) in frefs):
        return None
    else:
        return xa_air_r9td_ps_clean_p(tail(ps), frefs)

# True when no single-dst instruction in `iv[i..n-1]` is referenced by any relational fact in `frefs`.
# local
def xa_air_r9td_iv_clean_p(iv: list[Any], i: int, n: int, frefs):
    if (i >= n):
        return True
    else:
        d = xa_air_r4_one_dst(al_vec_ref(iv, i))
        if ((not (d is None)) and (d in frefs)):
            return None
        else:
            return xa_air_r9td_iv_clean_p(iv, al_wrap((i + 1)), n, frefs)

# local
def xa_air_r9td_blk_ok_p(blks: list[Any], b: int, bi, pc, it, ext_m, rp_m, frefs):
    blk = al_vec_ref(blks, b)
    ats = xa_air_blk_attrs(blk)
    iv = xa_air_blk_insts(blk)
    ni = al_len(iv)
    bnm = str(xa_air_blk_name(blk))
    pv = pc.get(b)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    xa_air_r9td_term_ok_p(xa_air_blk_term(blk), b, bi, blks, rp_m)
                                                                    if al_truthy(xa_air_r9td_insts_ok_p(iv, 0, ni))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_r9td_iv_clean_p(iv, 0, ni, frefs))
                                                                else None
                                                            )
                                                            if al_truthy(xa_air_r9td_ps_clean_p(xa_air_blk_params(blk), frefs))
                                                            else None
                                                        )
                                                        if (ni <= 3)
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_air_v_has_attr_p(ats, "lv-wfh")))
                                                    else None
                                                )
                                                if (not al_truthy(xa_air_v_has_attr_p(ats, "lv-wdisp")))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_v_has_attr_p(ats, "lv-avx2")))
                                            else None
                                        )
                                        if (not al_truthy(xa_air_v_has_attr_p(ats, "loop-header")))
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(ats, "handler")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(ats, "cold")))
                            else None
                        )
                        if (not (b in ext_m))
                        else None
                    )
                    if (not (bnm in it))
                    else None
                )
                if (pv >= 2)
                else None
            )
            if (not (pv is None))
            else None
        )
        if (b > 0)
        else None
    )

# local
def xa_air_r9td_collect_preds(blks: list[Any], p: int, nb: int, m: int, mnm: str, np: int, bi, acc):
    if (p >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blks, p)
        ats = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        if ((not al_num_eq(p, m)) and
            (not (tm is None)) and
            (not al_truthy(xa_air_v_has_attr_p(ats, "cold"))) and
            (not al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold"))) and
            (not al_truthy(xa_air_v_has_attr_p(ats, "handler"))) and
            al_equal(str(xa_air_term_op(tm)), "jump") and
            al_num_eq(xa_list_len(xa_air_term_args(tm)), 1) and
            al_truthy((
                lambda ref:
                    (
                        al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(ref)), mnm) and
                            al_bool(al_num_eq(xa_list_len(xa_air_v_op_arg2(ref)), np))
                        )
                    )
            )(head(xa_air_term_args(tm))))):
            return xa_air_r9td_collect_preds(blks, al_wrap((p + 1)), nb, m, mnm, np, bi, cons(p, acc))
        else:
            return xa_air_r9td_collect_preds(blks, al_wrap((p + 1)), nb, m, mnm, np, bi, acc)

# local
def xa_air_r9td_bind_ps(ps, args, sub):
    if ((ps is None) or (args is None)):
        return sub
    else:
        return xa_air_r9td_bind_ps(tail(ps), tail(args), map_put(sub, xa_air_v_param_name(head(ps)), head(args)))

# local
def xa_air_r9td_clone_iv(iv: list[Any], i: int, n: int, pfx: str, sub, vt, tk, acc):
    if (i >= n):
        return [reverse(acc), sub, tk]
    else:
        ins = al_vec_ref(iv, i)
        d0 = head(xa_air_inst_dsts(ins))
        dnm = xa_air_v_param_name(d0)
        op = str(xa_air_inst_op(ins))
        nnm = xa_air_opt_loop_fresh_blk(pfx, dnm, 0, vt, tk)
        tk1 = map_put(tk, nnm, True)
        nas = xa_air_opt_subst_ops(xa_air_inst_args(ins), sub, None)
        nats = (xa_air_inst_attrs(ins) if al_equal(op, "l.fix.word") else None)
        ni = xa_air_mk_inst([[nnm, xa_air_v_dst_type(d0)]], op, nas, None, xa_air_inst_src(ins), nats)
        return xa_air_r9td_clone_iv(iv, al_wrap((i + 1)), n, pfx, map_put(sub, dnm, [sym("var"), nnm]), vt, tk1, cons(ni, acc))

# local
def xa_air_r9td_dup_preds(preds, blks: list[Any], mblk, vt, tk, edits):
    if (preds is None):
        return cons(edits, tk)
    else:
        p = head(preds)
        pblk = al_vec_ref(blks, p)
        ptm = xa_air_blk_term(pblk)
        jargs = xa_air_v_op_arg2(head(xa_air_term_args(ptm)))
        sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), jargs, {})
        miv = xa_air_blk_insts(mblk)
        pfx = ("_r9td" + str(p) + "_")
        cl = xa_air_r9td_clone_iv(miv, 0, al_len(miv), pfx, sub0, vt, tk, None)
        cis = nth(0, cl)
        sub1 = nth(1, cl)
        tk1 = nth(2, cl)
        mtm = xa_air_blk_term(mblk)
        ntm = xa_air_mk_term(
            xa_air_term_op(mtm),
            xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, None),
            xa_air_term_src(mtm),
            xa_air_term_attrs(mtm)
        )
        piv = xa_air_blk_insts(pblk)
        niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, al_len(piv), None)), cis))
        npblk = xa_air_mk_blk(p, xa_air_blk_name(pblk), xa_air_blk_params(pblk), niv, ntm, xa_air_blk_attrs(pblk))
        return xa_air_r9td_dup_preds(tail(preds), blks, mblk, vt, tk1, map_put(edits, p, npblk))

# local
def xa_air_r9td_find(blks: list[Any], b: int, nb: int, bi, pc, it, ext_m, rp_m, frefs):
    if (b >= nb):
        return None
    elif (not al_truthy(xa_air_r9td_blk_ok_p(blks, b, bi, pc, it, ext_m, rp_m, frefs))):
        return xa_air_r9td_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, rp_m, frefs)
    else:
        mblk = al_vec_ref(blks, b)
        mnm = str(xa_air_blk_name(mblk))
        np = xa_list_len(xa_air_blk_params(mblk))
        preds = xa_air_r9td_collect_preds(blks, 0, nb, b, mnm, np, bi, None)
        k = xa_list_len(preds)
        if ((k >= 2) and (k <= 36)):
            return [b, preds]
        else:
            return xa_air_r9td_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, rp_m, frefs)

# local
def xa_air_r9td_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 4) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            rp_m = xa_air_r9td_rpo_pos(rpo, 0, {})
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            db_m = xa_air_r5ca_def_blks(blks, 0, nb, {})
            ext_m = xa_air_r9td_ext_blks(blks, 0, nb, db_m, {})
            frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            hit = xa_air_r9td_find(blks, 1, nb, bi, pc, it, ext_m, rp_m, frefs)
            if (hit is None):
                return fn
            else:
                m = nth(0, hit)
                preds = nth(1, hit)
                mblk = al_vec_ref(blks, m)
                dr = xa_air_r9td_dup_preds(preds, blks, mblk, vt, {}, {})
                nblks = xa_air_r2_apply_edits(blks, 0, nb, head(dr), None)
                f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks)))
                return xa_air_r9td_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r9_tail_dup_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_r9td_rounds(fn, 4)
        if al_eq(f1, fn):
            return fn
        else:
            __th_1 = f1
            __th_2 = xa_air_opt_r5_untag_affine_fn(__th_1)
            __th_3 = xa_air_opt_r4_i32_sar3_fn(__th_2)
            __th_4 = xa_air_opt_r5_cast_addr_fn(__th_3)
            return xa_air_opt_l_cfg_dce(__th_4)

# local
def xa_air_r9um_simple_leaf_p(node):
    return (al_eq(head(node), sym("imm")) or al_eq(head(node), sym("shl")))

# local
def xa_air_r9um_simple_node_p(node):
    if al_eq(head(node), sym("imm")):
        return True
    elif al_eq(head(node), sym("shl")):
        return True
    elif al_eq(head(node), sym("bin")):
        return (
            xa_air_r9um_simple_leaf_p(nth(3, node))
            if al_truthy(xa_air_r9um_simple_leaf_p(nth(2, node)))
            else None
        )
    else:
        return None

# local
def xa_air_r9um_arg_ok_p(a, sw_m, ut_m):
    tg = xa_air_v_op_tag(a)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(a)
        return (al_bool(al_num_eq((k & 7), 0)) if al_truthy(xa_air_s3_fixnum_p(k)) else None)
    elif al_eq(tg, sym("var")):
        v = xa_air_v_op_arg1(a)
        w = sw_m.get(v)
        nd = ut_m.get(v)
        return (
            ((xa_air_r9um_simple_node_p(nd) if (not (nd is None)) else None) if (w <= 56) else None)
            if (not (w is None))
            else None
        )
    else:
        return None

# local
def xa_air_r9um_emit_leaf(node, vt, tk):
    if al_eq(head(node), sym("imm")):
        return [[sym("imm-i"), nth(1, node)], None, tk]
    else:
        x = nth(1, node)
        k = nth(2, node)
        if al_num_eq(k, 3):
            return [[sym("var"), x], None, tk]
        else:
            nv = xa_air_opt_loop_fresh_blk("_r9um_s_", "", 0, vt, tk)
            ins = xa_air_mk_inst(
                [[nv, "i64"]],
                "l.shl",
                [[sym("var"), x], [sym("imm-i"), al_wrap((k - 3))]],
                None,
                None,
                None
            )
            return [[sym("var"), nv], [ins], map_put(tk, nv, True)]

# local
def xa_air_r9um_emit_arg(a, ut_m, vt, tk):
    if al_eq(xa_air_v_op_tag(a), sym("imm-i")):
        return [[sym("imm-i"), al_div(xa_air_v_op_arg1(a), 8)], None, tk]
    else:
        nd = ut_m.get(xa_air_v_op_arg1(a))
        if (not al_eq(head(nd), sym("bin"))):
            return xa_air_r9um_emit_leaf(nd, vt, tk)
        else:
            e0 = xa_air_r9um_emit_leaf(nth(2, nd), vt, tk)
            e1 = xa_air_r9um_emit_leaf(nth(3, nd), vt, nth(2, e0))
            nv = xa_air_opt_loop_fresh_blk("_r9um_b_", "", 0, vt, nth(2, e1))
            ins = xa_air_mk_inst([[nv, "i64"]], nth(1, nd), [nth(0, e0), nth(0, e1)], None, None, None)
            return [
                [sym("var"), nv],
                xa_append_fast(nth(1, e0), xa_append_fast(nth(1, e1), [ins])),
                map_put(nth(2, e1), nv, True)
            ]

# local
def xa_air_r9um_arg_uses_p(as_, pnm: str):
    if (as_ is None):
        return None
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return True
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r9um_arg_uses_p(xa_append_fast(xa_air_v_op_arg2(a), tail(as_)), pnm)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r9um_arg_uses_p(cons(nth(2, a), tail(as_)), pnm)
        else:
            return xa_air_r9um_arg_uses_p(tail(as_), pnm)

# Scan all uses of `pnm`: returns `(list ok sar-cnt cold-blks-map)`.
# local
def xa_air_r9um_scan_uses_iv(iv: list[Any], i: int, n: int, b: int, cold_p, pnm: str, sc: int, cb_m, frefs):
    if (i >= n):
        return [True, sc, cb_m]
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_r9um_arg_uses_p(as_, pnm))):
            return xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, sc, cb_m, frefs)
        else:
            op = str(xa_air_inst_op(ins))
            d = xa_air_r4_one_dst(ins)
            if (al_equal(op, "l.sar") and
                al_num_eq(xa_list_len(as_), 2) and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                (not (d in frefs)) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), pnm) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
                return xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, al_wrap((sc + 1)), cb_m, frefs)
            elif (al_truthy(cold_p) and
                (not (al_equal(op, "l.sar") and
                    al_num_eq(xa_list_len(as_), 2) and
                    (not (d is None)) and
                    (xa_air_inst_facts(ins) is None) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as_)), pnm) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)))):
                return xa_air_r9um_scan_uses_iv(iv, al_wrap((i + 1)), n, b, cold_p, pnm, sc, map_put(cb_m, b, True), frefs)
            else:
                return [None, 0, cb_m]

# local
def xa_air_r9um_scan_uses_blks(blks: list[Any], b: int, nb: int, pnm: str, sc: int, cb_m, frefs):
    if (b >= nb):
        return [True, sc, cb_m]
    else:
        blk = al_vec_ref(blks, b)
        ats = xa_air_blk_attrs(blk)
        cold_p = al_or(xa_air_v_has_attr_p(ats, "cold"), lambda: xa_air_v_has_attr_p(ats, "pwf-cold"))
        iv = xa_air_blk_insts(blk)
        r = xa_air_r9um_scan_uses_iv(iv, 0, al_len(iv), b, cold_p, pnm, sc, cb_m, frefs)
        if (not al_truthy(nth(0, r))):
            return r
        else:
            tm = xa_air_blk_term(blk)
            t_hit = (xa_air_r9um_arg_uses_p(xa_air_term_args(tm), pnm) if (not (tm is None)) else None)
            if (al_truthy(t_hit) and (not al_truthy(cold_p))):
                return [None, 0, cb_m]
            else:
                return xa_air_r9um_scan_uses_blks(blks, al_wrap((b + 1)), nb, pnm, nth(1, r), (map_put(nth(2, r), b, True) if al_truthy(t_hit) else nth(2, r)), frefs)

# local
def xa_air_r9um_check_ref(ref, mnm: str, pidx: int, sw_m, ut_m, ec: int) -> int:
    if (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm)):
        jargs = xa_air_v_op_arg2(ref)
        if ((pidx < xa_list_len(jargs)) and al_truthy(xa_air_r9um_arg_ok_p(nth(pidx, jargs), sw_m, ut_m))):
            return al_wrap((ec + 1))
        else:
            return -1
    else:
        return ec

# local
def xa_air_r9um_refs_blk_p(as_, mnm: str):
    if (as_ is None):
        return None
    else:
        a = head(as_)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), mnm)):
            return True
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r9um_refs_blk_p(cons(nth(2, a), tail(as_)), mnm)
        else:
            return xa_air_r9um_refs_blk_p(tail(as_), mnm)

# Check ALL incoming edges to `mnm` across `blks`: returns edge count (> 0) if all OK, else -1.
# Rejects self-edges (`b == mb`) and any non-jump/br terminator that mentions `mnm`.
# local
def xa_air_r9um_check_edges(blks: list[Any], b: int, nb: int, mb: int, mnm: str, pidx: int, sw_m, ut_m, ec: int) -> int:
    if (b >= nb):
        return ec
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, ec)
        else:
            top = str(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if (al_num_eq(b, mb) and al_truthy(xa_air_r9um_refs_blk_p(tas, mnm))):
                return -1
            elif (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)):
                e1 = xa_air_r9um_check_ref(nth(0, tas), mnm, pidx, sw_m, ut_m, ec)
                if (e1 < 0):
                    return -1
                else:
                    return xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, e1)
            elif (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)):
                e1 = xa_air_r9um_check_ref(nth(1, tas), mnm, pidx, sw_m, ut_m, ec)
                e2 = (-1 if (e1 < 0) else xa_air_r9um_check_ref(nth(2, tas), mnm, pidx, sw_m, ut_m, e1))
                if (e2 < 0):
                    return -1
                else:
                    return xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, e2)
            elif al_truthy(xa_air_r9um_refs_blk_p(tas, mnm)):
                return -1
            else:
                return xa_air_r9um_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, sw_m, ut_m, ec)

# local
def xa_air_r9um_find_param(ps, idx: int, b: int, mnm: str, blks: list[Any], nb: int, sw_m, ut_m, frefs):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        pfs = xa_air_v_param_facts(p)
        if (al_equal(pty, "i64") and (pfs is None) and (not (pnm in frefs))):
            ec = xa_air_r9um_check_edges(blks, 0, nb, b, mnm, idx, sw_m, ut_m, 0)
            if (ec >= 2):
                ur = xa_air_r9um_scan_uses_blks(blks, 0, nb, pnm, 0, {}, frefs)
                if (al_truthy(nth(0, ur)) and (nth(1, ur) >= 1)):
                    return [b, mnm, idx, pnm, nth(2, ur)]
                else:
                    return xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)
            else:
                return xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)
        else:
            return xa_air_r9um_find_param(tail(ps), al_wrap((idx + 1)), b, mnm, blks, nb, sw_m, ut_m, frefs)

# local
def xa_air_r9um_find(blks: list[Any], b: int, nb: int, pc, it, sw_m, ut_m, frefs):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        ats = xa_air_blk_attrs(blk)
        bnm = str(xa_air_blk_name(blk))
        pv = pc.get(b)
        if ((b > 0) and
            (not (pv is None)) and
            (pv >= 2) and
            (not (bnm in it)) and
            (not al_truthy(xa_air_v_has_attr_p(ats, "handler"))) and
            (not al_truthy(xa_air_v_has_attr_p(ats, "loop-header"))) and
            pairp(xa_air_blk_params(blk))):
            hit = xa_air_r9um_find_param(xa_air_blk_params(blk), 0, b, bnm, blks, nb, sw_m, ut_m, frefs)
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r9um_find(blks, al_wrap((b + 1)), nb, pc, it, sw_m, ut_m, frefs)
        else:
            return xa_air_r9um_find(blks, al_wrap((b + 1)), nb, pc, it, sw_m, ut_m, frefs)

# local
def xa_air_r9um_set_nth(xs, i: int, nv, k: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_r9um_set_nth(tail(xs), i, nv, al_wrap((k + 1)), cons((nv if al_num_eq(k, i) else head(xs)), acc))

# local
def xa_air_r9um_rw_ref(ref, mnm: str, pidx: int, ut_m, vt, tk):
    if (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm)):
        jargs = xa_air_v_op_arg2(ref)
        em = xa_air_r9um_emit_arg(nth(pidx, jargs), ut_m, vt, tk)
        nj = xa_air_r9um_set_nth(jargs, pidx, nth(0, em), 0, None)
        return [[sym("blk-ref"), xa_air_v_op_arg1(ref), nj], nth(1, em), nth(2, em)]
    else:
        return [ref, None, tk]

# local
def xa_air_r9um_rw_sar_iv(iv: list[Any], i: int, n: int, pnm: str, sub_m, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), pnm) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r9um_rw_sar_iv(iv, al_wrap((i + 1)), n, pnm, map_put(sub_m, d, [sym("var"), pnm]), acc)
        else:
            return xa_air_r9um_rw_sar_iv(iv, al_wrap((i + 1)), n, pnm, sub_m, cons(ins, acc))

# local
def xa_air_r9um_rw_blks(blks: list[Any], b: int, nb: int, mnm: str, pidx: int, pnm: str, cb_m, ut_m, vt, tk, sub_m, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        blk = al_vec_ref(blks, b)
        iv0 = xa_air_blk_insts(blk)
        sr = xa_air_r9um_rw_sar_iv(iv0, 0, al_len(iv0), pnm, sub_m, None)
        iv1 = head(sr)
        sub1 = tail(sr)
        tm0 = xa_air_blk_term(blk)
        er = (
            [tm0, None, tk]
            if (tm0 is None)
            else (
                lambda top, tas:
                    ((
                        lambda r0:
                            [
                                xa_air_mk_term(top, [nth(0, r0)], xa_air_term_src(tm0), xa_air_term_attrs(tm0)),
                                nth(1, r0),
                                nth(2, r0)
                            ]
                    )(xa_air_r9um_rw_ref(nth(0, tas), mnm, pidx, ut_m, vt, tk)) if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)) else ((
                        lambda r1:
                            (
                                lambda r2:
                                    [
                                        xa_air_mk_term(
                                            top,
                                            [nth(0, tas), nth(0, r1), nth(0, r2)],
                                            xa_air_term_src(tm0),
                                            xa_air_term_attrs(tm0)
                                        ),
                                        xa_append_fast(nth(1, r1), nth(1, r2)),
                                        nth(2, r2)
                                    ]
                            )(xa_air_r9um_rw_ref(nth(2, tas), mnm, pidx, ut_m, vt, nth(2, r1)))
                    )(xa_air_r9um_rw_ref(nth(1, tas), mnm, pidx, ut_m, vt, tk)) if (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)) else [tm0, None, tk]))
            )(str(xa_air_term_op(tm0)), xa_air_term_args(tm0))
        )
        tm1 = nth(0, er)
        add_end = nth(1, er)
        tk1 = nth(2, er)
        iv2 = (
            iv1
            if (add_end is None)
            else xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None)), add_end))
        )
        if (not (b in cb_m)):
            return xa_air_r9um_rw_blks(blks, al_wrap((b + 1)), nb, mnm, pidx, pnm, cb_m, ut_m, vt, tk1, sub1, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk)),
                acc
            ))
        else:
            rt = xa_air_opt_loop_fresh_blk("_r9um_rt_", "", 0, vt, tk1)
            tk2 = map_put(tk1, rt, True)
            csub = map_put({}, pnm, [sym("var"), rt])
            rti = xa_air_mk_inst([[rt, "i64"]], "l.shl", [[sym("var"), pnm], [sym("imm-i"), 3]], None, None, None)
            iv3 = xa_air_r2rl_sub_insts(iv2, csub)
            iv4 = xa_air_list_to_vec(cons(rti, reverse(xa_air_opt_gvn_prefix(iv3, 0, al_len(iv3), None))))
            tm2 = (
                None
                if (tm1 is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm1),
                    xa_air_opt_subst_ops(xa_air_term_args(tm1), csub, None),
                    xa_air_term_src(tm1),
                    xa_air_term_attrs(tm1)
                )
            )
            return xa_air_r9um_rw_blks(blks, al_wrap((b + 1)), nb, mnm, pidx, pnm, cb_m, ut_m, vt, tk2, sub1, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv4, tm2, xa_air_blk_attrs(blk)),
                acc
            ))

# local
def xa_air_r9um_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                sc = xa_air_r5ua_scan_rpo(rpo, blks, vt, {}, {}, {}, {})
                sw_m = nth(0, sc)
                ut_m = nth(1, sc)
                frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
                hit = xa_air_r9um_find(blks, 1, nb, pc, it, sw_m, ut_m, frefs)
                if (hit is None):
                    return fn
                else:
                    mnm = nth(1, hit)
                    pidx = nth(2, hit)
                    pnm = nth(3, hit)
                    cb_m = nth(4, hit)
                    rr = xa_air_r9um_rw_blks(blks, 0, nb, mnm, pidx, pnm, cb_m, ut_m, vt, {}, {}, None)
                    b1 = head(rr)
                    sub_m = tail(rr)
                    b2 = (b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r5_sub_blks(b1, 0, nb, sub_m, None))
                    f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2)))
                    return xa_air_r9um_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r9_untag_mparam_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r9um_rounds(fn, 6)

# local
def xa_air_r9lf_scan_add_iv(iv: list[Any], i: int, n: int, am):
    if (i >= n):
        return am
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            k = (xa_air_v_op_arg1(a1) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) else (xa_air_v_op_arg1(a0) if (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) else 0))
            return xa_air_r9lf_scan_add_iv(iv, al_wrap((i + 1)), n, (
                map_put(am, d, k)
                if ((not al_num_eq(k, 0)) and (k >= -268435456) and (k <= 268435455))
                else am
            ))
        else:
            return xa_air_r9lf_scan_add_iv(iv, al_wrap((i + 1)), n, am)

# local
def xa_air_r9lf_scan_add_blks(blks: list[Any], b: int, nb: int, am):
    if (b >= nb):
        return am
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r9lf_scan_add_blks(blks, al_wrap((b + 1)), nb, xa_air_r9lf_scan_add_iv(iv, 0, al_len(iv), am))

# local
def xa_air_r9lf_find(blks: list[Any], b: int, nb: int, bi, pc, it, uc_m, am, frefs):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        bats = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            al_truthy(xa_air_v_has_attr_p(bats, "cold")) or
            al_truthy(xa_air_v_has_attr_p(bats, "pwf-cold")) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
            return xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
        else:
            tas = xa_air_term_args(tm)
            tr = nth(1, tas)
            fr = nth(2, tas)
            if (not (al_eq(xa_air_v_op_tag(tr), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(fr), sym("blk-ref")) and
                al_num_eq(xa_list_len(xa_air_v_op_arg2(tr)), 1) and
                (xa_air_v_op_arg2(fr) is None))):
                return xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
            else:
                idx_op = head(xa_air_v_op_arg2(tr))
                fnm = str(xa_air_v_op_arg1(tr))
                snm = str(xa_air_v_op_arg1(fr))
                fi = bi.get(fnm)
                si = bi.get(snm)
                if ((not al_eq(xa_air_v_op_tag(idx_op), sym("var"))) or
                    (not (xa_air_v_op_arg1(idx_op) in am)) or
                    (fi is None) or
                    (si is None) or
                    (not al_num_eq(si, al_wrap((b + 1)))) or
                    (not al_num_eq(fi, al_wrap((b + 2)))) or
                    (not al_equal(pc.get(fi), 2)) or
                    (not al_equal(pc.get(si), 1)) or
                    (fnm in it) or
                    (snm in it)):
                    return xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)
                else:
                    fblk = al_vec_ref(blks, fi)
                    sblk = al_vec_ref(blks, si)
                    fats = xa_air_blk_attrs(fblk)
                    sats = xa_air_blk_attrs(sblk)
                    fps = xa_air_blk_params(fblk)
                    fiv = xa_air_blk_insts(fblk)
                    stm = xa_air_blk_term(sblk)
                    if (al_truthy(xa_air_v_has_attr_p(sats, "cold")) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "cold"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "pwf-cold"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "loop-header"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "handler"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "lv-avx2"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "lv-wdisp"))) and
                        (not al_truthy(xa_air_v_has_attr_p(fats, "lv-wfh"))) and
                        (not al_truthy(xa_air_v_has_attr_p(sats, "handler"))) and
                        al_num_eq(xa_list_len(fps), 1) and
                        al_equal(str(xa_air_v_param_type(head(fps))), "i64") and
                        (xa_air_v_param_facts(head(fps)) is None) and
                        (not (xa_air_v_param_name(head(fps)) in frefs)) and
                        (al_len(fiv) >= 1) and
                        (not (stm is None)) and
                        al_equal(str(xa_air_term_op(stm)), "br") and
                        al_num_eq(xa_list_len(xa_air_term_args(stm)), 3) and
                        al_truthy((
                            lambda str1, str2:
                                (
                                    al_eq(xa_air_v_op_tag(str1), sym("blk-ref")) and
                                    (
                                        al_equal(str(xa_air_v_op_arg1(str1)), fnm) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(xa_air_v_op_arg2(str1)), 1)) and
                                            al_bool((not (al_eq(xa_air_v_op_tag(str2), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(str2)), fnm))))
                                        )
                                    )
                                )
                        )(nth(1, xa_air_term_args(stm)), nth(2, xa_air_term_args(stm)))) and
                        al_truthy((
                            lambda pnm:
                                (
                                    lambda ld:
                                        (
                                            lambda las:
                                                (
                                                    lambda ldst:
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    lambda sc:
                                                                                                        (
                                                                                                            lambda d0:
                                                                                                                (
                                                                                                                    lambda k:
                                                                                                                        (
                                                                                                                            lambda d2:
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        al_bool(al_num_eq(sc, 1)) or
                                                                                                                                        (al_bool(al_num_eq(sc, 2)) or (al_bool(al_num_eq(sc, 4)) or al_bool(al_num_eq(sc, 8))))
                                                                                                                                    ) and
                                                                                                                                    (al_bool((d2 >= -2147483648)) and al_bool((d2 <= 2147483647)))
                                                                                                                                )
                                                                                                                        )(al_wrap((d0 + al_wrap((k * sc)))))
                                                                                                                )(am.get(xa_air_v_op_arg1(idx_op)))
                                                                                                        )(xa_air_v_op_arg1(nth(4, las)))
                                                                                                )(xa_air_v_op_arg1(nth(3, las)))
                                                                                                if al_eq(xa_air_v_op_tag(nth(4, las)), sym("imm-i"))
                                                                                                else None
                                                                                            )
                                                                                            if al_eq(xa_air_v_op_tag(nth(3, las)), sym("imm-i"))
                                                                                            else None
                                                                                        )
                                                                                        if (not (al_eq(xa_air_v_op_tag(nth(1, las)), sym("var")) and
                                                                                            al_equal(xa_air_v_op_arg1(nth(1, las)), pnm)))
                                                                                        else None
                                                                                    )
                                                                                    if al_equal(xa_air_v_op_arg1(nth(2, las)), pnm)
                                                                                    else None
                                                                                )
                                                                                if al_eq(xa_air_v_op_tag(nth(2, las)), sym("var"))
                                                                                else None
                                                                            )
                                                                            if al_equal(uc_m.get(pnm), 1)
                                                                            else None
                                                                        )
                                                                        if al_num_eq(xa_list_len(las), 5)
                                                                        else None
                                                                    )
                                                                    if al_equal(str(xa_air_inst_op(ld)), "l.loadx")
                                                                    else None
                                                                )
                                                                if (xa_air_inst_facts(ld) is None)
                                                                else None
                                                            )
                                                            if (not (ldst is None))
                                                            else None
                                                        )
                                                )(xa_air_r4_one_dst(ld))
                                        )(xa_air_inst_args(ld))
                                )(fiv[0])
                        )(xa_air_v_param_name(head(fps))))):
                        ld = fiv[0]
                        ldst = xa_air_r4_one_dst(ld)
                        has_sx = (
                            (
                                (
                                    (
                                        lambda s1:
                                            (
                                                lambda sas:
                                                    (
                                                        al_bool((not (xa_air_r4_one_dst(s1) is None))) and
                                                        (
                                                            al_bool((xa_air_inst_facts(s1) is None)) and
                                                            (
                                                                (al_equal(str(xa_air_inst_op(s1)), "l.sext") or al_equal(str(xa_air_inst_op(s1)), "l.zext")) and
                                                                (
                                                                    al_bool(al_num_eq(xa_list_len(sas), 2)) and
                                                                    (
                                                                        al_eq(xa_air_v_op_tag(nth(1, sas)), sym("var")) and
                                                                        al_equal(xa_air_v_op_arg1(nth(1, sas)), ldst)
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                            )(xa_air_inst_args(s1))
                                    )(fiv[1])
                                    if (not (ldst in frefs))
                                    else None
                                )
                                if al_equal(uc_m.get(ldst), 1)
                                else None
                            )
                            if (al_len(fiv) >= 2)
                            else None
                        )
                        return [b, fi, si, idx_op, has_sx]
                    else:
                        return xa_air_r9lf_find(blks, al_wrap((b + 1)), nb, bi, pc, it, uc_m, am, frefs)

# local
def xa_air_r9lf_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
            am = xa_air_r9lf_scan_add_blks(blks, 0, nb, {})
            frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            hit = xa_air_r9lf_find(blks, 0, nb, bi, pc, it, uc_m, am, frefs)
            if (hit is None):
                return fn
            else:
                b = nth(0, hit)
                fi = nth(1, hit)
                si = nth(2, hit)
                idx_op = nth(3, hit)
                has_sx = nth(4, hit)
                bblk = al_vec_ref(blks, b)
                fblk = al_vec_ref(blks, fi)
                sblk = al_vec_ref(blks, si)
                fnm = str(xa_air_blk_name(fblk))
                fiv = xa_air_blk_insts(fblk)
                ld = fiv[0]
                ld0 = head(xa_air_inst_dsts(ld))
                vty0 = xa_air_v_dst_type(ld0)
                las = xa_air_inst_args(ld)
                sx = (fiv[1] if al_truthy(has_sx) else None)
                out_d0 = (head(xa_air_inst_dsts(sx)) if al_truthy(has_sx) else ld0)
                out_nm = xa_air_v_param_name(out_d0)
                out_ty = xa_air_v_dst_type(out_d0)
                stm = xa_air_blk_term(sblk)
                stas = xa_air_term_args(stm)
                idx2_op = head(xa_air_v_op_arg2(nth(1, stas)))
                btm = xa_air_blk_term(bblk)
                btas = xa_air_term_args(btm)
                ffnm = xa_air_opt_loop_fresh_blk("_r9lf_f_", fnm, 0, bi, {})
                sonm = xa_air_opt_loop_fresh_blk("_r9lf_s_", fnm, 0, bi, map_put({}, ffnm, True))
                vf = xa_air_opt_loop_fresh_blk("_r9lv_f_", "", 0, vt, {})
                tk1 = map_put({}, vf, True)
                vs = xa_air_opt_loop_fresh_blk("_r9lv_s_", "", 0, vt, tk1)
                tk2 = map_put(tk1, vs, True)
                xf = (xa_air_opt_loop_fresh_blk("_r9lx_f_", "", 0, vt, tk2) if al_truthy(has_sx) else vf)
                tk3 = (map_put(tk2, xf, True) if al_truthy(has_sx) else tk2)
                xs = (xa_air_opt_loop_fresh_blk("_r9lx_s_", "", 0, vt, tk3) if al_truthy(has_sx) else vs)
                ldf = xa_air_mk_inst(
                    [[vf, vty0]],
                    "l.loadx",
                    [nth(0, las), nth(1, las), idx_op, nth(3, las), nth(4, las)],
                    None,
                    xa_air_inst_src(ld),
                    xa_air_inst_attrs(ld)
                )
                lds = xa_air_mk_inst(
                    [[vs, vty0]],
                    "l.loadx",
                    [nth(0, las), nth(1, las), idx2_op, nth(3, las), nth(4, las)],
                    None,
                    xa_air_inst_src(ld),
                    xa_air_inst_attrs(ld)
                )
                ff_is = (
                    [
                        ldf,
                        xa_air_mk_inst(
                            [[xf, out_ty]],
                            xa_air_inst_op(sx),
                            [nth(0, xa_air_inst_args(sx)), [sym("var"), vf]],
                            None,
                            xa_air_inst_src(sx),
                            xa_air_inst_attrs(sx)
                        )
                    ]
                    if al_truthy(has_sx)
                    else [ldf]
                )
                so_is = (
                    [
                        lds,
                        xa_air_mk_inst(
                            [[xs, out_ty]],
                            xa_air_inst_op(sx),
                            [nth(0, xa_air_inst_args(sx)), [sym("var"), vs]],
                            None,
                            xa_air_inst_src(sx),
                            xa_air_inst_attrs(sx)
                        )
                    ]
                    if al_truthy(has_sx)
                    else [lds]
                )
                nbtm = xa_air_mk_term(
                    "br",
                    [nth(0, btas), [sym("blk-ref"), ffnm, None], nth(2, btas)],
                    xa_air_term_src(btm),
                    xa_air_term_attrs(btm)
                )
                nstm = xa_air_mk_term(
                    "br",
                    [nth(0, stas), [sym("blk-ref"), sonm, None], nth(2, stas)],
                    xa_air_term_src(stm),
                    xa_air_term_attrs(stm)
                )
                nbblk = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(bblk),
                    xa_air_blk_params(bblk),
                    xa_air_blk_insts(bblk),
                    nbtm,
                    xa_air_blk_attrs(bblk)
                )
                nsblk = xa_air_mk_blk(
                    nb,
                    xa_air_blk_name(sblk),
                    xa_air_blk_params(sblk),
                    xa_air_blk_insts(sblk),
                    nstm,
                    xa_air_blk_attrs(sblk)
                )
                drop_k = (2 if al_truthy(has_sx) else 1)
                nfiv = xa_air_list_to_vec(reverse(xa_air_opt_gvn_prefix(fiv, drop_k, al_len(fiv), None)))
                nfblk = xa_air_mk_blk(
                    fi,
                    xa_air_blk_name(fblk),
                    [[out_nm, out_ty, None]],
                    nfiv,
                    xa_air_blk_term(fblk),
                    xa_air_blk_attrs(fblk)
                )
                ffblk = xa_air_mk_blk(
                    si,
                    ffnm,
                    None,
                    xa_air_list_to_vec(ff_is),
                    xa_air_mk_term("jump", [[sym("blk-ref"), fnm, [[sym("var"), xf]]]], xa_air_inst_src(ld), None),
                    None
                )
                soblk = xa_air_mk_blk(
                    al_wrap((nb + 1)),
                    sonm,
                    None,
                    xa_air_list_to_vec(so_is),
                    xa_air_mk_term("jump", [[sym("blk-ref"), fnm, [[sym("var"), xs]]]], xa_air_inst_src(ld), None),
                    xa_air_blk_attrs(sblk)
                )
                eds = map_put(map_put(map_put({}, b, nbblk), fi, nfblk), si, ffblk)
                b1 = xa_air_r2_apply_edits(blks, 0, nb, eds, None)
                b2 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(b1, 0, nb, None)), [nsblk, soblk]))
                return xa_air_r9lf_rounds(xa_air_opt_rebuild_fn(fn, b2), al_wrap((rem - 1)))

def xa_air_opt_r9_loadx_fast_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r9lf_rounds(fn, 64)

# local
def xa_air_r9al_esc_ops(ops, skip0, m):
    if (ops is None):
        return m
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_truthy(skip0):
            return xa_air_r9al_esc_ops(tail(ops), None, m)
        elif al_eq(tg, sym("imm-sym")):
            s = str(xa_air_v_op_arg1(a))
            pt = xa_air_wproof_partner(s)
            m1 = map_put(m, s, True)
            return xa_air_r9al_esc_ops(tail(ops), None, (m1 if (pt is None) else map_put(m1, pt, True)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r9al_esc_ops(xa_append_fast(xa_air_v_op_arg2(a), tail(ops)), None, m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r9al_esc_ops(cons(nth(2, a), tail(ops)), None, m)
        else:
            return xa_air_r9al_esc_ops(tail(ops), None, m)

# local
def xa_air_r9al_esc_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        is_dc = (al_equal(op, "call") and (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))))
        return xa_air_r9al_esc_iv(iv, al_wrap((i + 1)), n, xa_air_r9al_esc_ops(as_, is_dc, m))

# local
def xa_air_r9al_esc_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        m1 = xa_air_r9al_esc_iv(iv, 0, al_len(iv), m)
        m2 = (
            m1
            if (tm is None)
            else (
                lambda top:
                    (
                        lambda tas:
                            (
                                lambda is_dt:
                                    xa_air_r9al_esc_ops(tas, is_dt, m1)
                            )((
                                    al_equal(top, "tailcall") and
                                    (pairp(tas) and al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")))
                                ))
                    )(xa_air_term_args(tm))
            )(str(xa_air_term_op(tm)))
        )
        return xa_air_r9al_esc_blks(blks, al_wrap((b + 1)), nb, m2)

# local
def xa_air_r9al_esc_fns(fns, m):
    if (fns is None):
        return m
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        return xa_air_r9al_esc_fns(tail(fns), xa_air_r9al_esc_blks(blks, 0, al_len(blks), m))

# Extract integer `N` (`0 <= N <= 1048576`) from `(len-is N)` in fact list `fs`, else `-1`.
# local
def xa_air_r9al_len_val(fs) -> int:
    if (fs is None):
        return -1
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-is") and
        pairp(tail(head(fs))) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        (nth(1, head(fs)) >= 0) and
        (nth(1, head(fs)) <= 1048576)):
        return nth(1, head(fs))
    else:
        return xa_air_r9al_len_val(tail(fs))

# local
def xa_air_r9al_merge(acc_m, cnm: str, lv: int):
    old = acc_m.get(cnm)
    if (old is None):
        return map_put(acc_m, cnm, (lv if (lv >= 0) else -2))
    elif (old < 0):
        return acc_m
    elif al_num_eq(old, lv):
        return acc_m
    else:
        return map_put(acc_m, cnm, -2)

# local
def xa_air_r9al_scan_call(caller: str, p0nm: str, as_, vt, acc_m):
    if ((as_ is None) or
        (not al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) or
        (tail(as_) is None)):
        return acc_m
    else:
        cnm = str(xa_air_v_op_arg1(head(as_)))
        a0 = nth(1, as_)
        if (al_equal(cnm, caller) and
            al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_equal(xa_air_v_op_arg1(a0), p0nm)):
            return acc_m
        else:
            lv = (
                xa_air_r9al_len_val(xa_air_v_val_facts(xa_air_v_op_arg1(a0), vt))
                if al_eq(xa_air_v_op_tag(a0), sym("var"))
                else -1
            )
            return xa_air_r9al_merge(acc_m, cnm, lv)

# local
def xa_air_r9al_scan_iv(iv: list[Any], i: int, n: int, caller: str, p0nm: str, vt, acc_m):
    if (i >= n):
        return acc_m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        return xa_air_r9al_scan_iv(iv, al_wrap((i + 1)), n, caller, p0nm, vt, (
            xa_air_r9al_scan_call(caller, p0nm, xa_air_inst_args(ins), vt, acc_m)
            if al_equal(op, "call")
            else acc_m
        ))

# local
def xa_air_r9al_scan_blks(blks: list[Any], b: int, nb: int, caller: str, p0nm: str, vt, acc_m):
    if (b >= nb):
        return acc_m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        m1 = xa_air_r9al_scan_iv(iv, 0, al_len(iv), caller, p0nm, vt, acc_m)
        m2 = (
            xa_air_r9al_scan_call(caller, p0nm, xa_air_term_args(tm), vt, m1)
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "tailcall"))
            else m1
        )
        return xa_air_r9al_scan_blks(blks, al_wrap((b + 1)), nb, caller, p0nm, vt, m2)

# local
def xa_air_r9al_scan_fns(fns, dead_m, acc_m):
    if (fns is None):
        return acc_m
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        if (nm in dead_m):
            return xa_air_r9al_scan_fns(tail(fns), dead_m, acc_m)
        else:
            ps = xa_air_fn_params(fn)
            p0nm = (xa_air_v_param_name(head(ps)) if pairp(ps) else "")
            blks = xa_air_fn_blocks(fn)
            return xa_air_r9al_scan_fns(tail(fns), dead_m, xa_air_r9al_scan_blks(blks, 0, al_len(blks), nm, p0nm, xa_air_fn_valtbl(fn), acc_m))

# Eligible callee: `__pwf` twin in `ptw-m` (`xa-air-r3-ptw-twins-map` maps `<base>__pwf -> t` ONLY for
# verifier-backed `mod-local`/`closed-world` non-`entry` non-`ffi-export` twins) OR `private`/`mod-local`/`closed-world`
# non-`entry` non-`ffi-export`, NOT escaped, param 0 has typed-vec `kind` fact and no existing `len-is` fact, and `b0`
# has 0 incoming CFG edges (`pc[0] <= 2`) or param 0 is unchanged across every backedge to `b0`.
# local
def xa_air_r9al_apply_fn(fn, lv: int):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    ps = xa_air_fn_params(fn)
    if ((nb < 1) or (ps is None)):
        return fn
    else:
        p0 = head(ps)
        p0fs = xa_air_v_param_facts(p0)
        b0 = blks[0]
        b0ps = xa_air_blk_params(b0)
        if ((b0ps is None) or (not al_equal(xa_air_v_param_name(head(b0ps)), xa_air_v_param_name(p0)))):
            return fn
        else:
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, xa_air_fn_blkidx(fn), {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            b0nm = str(xa_air_blk_name(b0))
            p0nm = xa_air_v_param_name(p0)
            if ((b0nm in it) or
                (((lambda c: (0 if (c is None) else c))(pc.get(0)) > 2) and
                    (not al_truthy(xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, 0, p0nm, p0nm))))):
                return fn
            else:
                lf = ["len-is", lv]
                np0 = [p0nm, xa_air_v_param_type(p0), cons(lf, p0fs)]
                nps = cons(np0, tail(ps))
                nb0p0 = [p0nm, xa_air_v_param_type(head(b0ps)), cons(lf, xa_air_v_param_facts(head(b0ps)))]
                nb0 = xa_air_mk_blk(
                    0,
                    b0nm,
                    cons(nb0p0, tail(b0ps)),
                    xa_air_blk_insts(b0),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                )
                nblks = xa_air_r2_apply_edits(blks, 0, nb, map_put({}, 0, nb0), None)
                nf0 = xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    nps,
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    nblks,
                    {},
                    None,
                    {},
                    xa_air_fn_attrs(fn)
                )
                nf1 = xa_air_opt_rebuild_fn(nf0, nblks)
                return xa_air_opt_l_cfg_dce(xa_air_opt_r5_stride_bce_fn(xa_air_opt_r6_vec_len_opt_fn(nf1)))

# local
def xa_air_r9al_vis_ok_p(at, pwf_m, nm: str):
    return (
        (
            (
                (
                    (
                        (
                            (
                                True
                                if (nm in pwf_m)
                                else al_or(
                                    xa_air_v_has_attr_p(at, "private"),
                                    lambda: al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world"))
                                )
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "noguard")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "no-tc")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "isr")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))
                else None
            )
            if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
            else None
        )
        if (not al_truthy(xa_air_v_has_attr_p(at, "entry")))
        else None
    )

# local
def xa_air_r9al_map_fns(fns, pwf_m, esc_m, len_m, acc, chg):
    if (fns is None):
        return cons((reverse(acc) if al_truthy(chg) else fns), chg)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        lv = len_m.get(nm)
        ps = xa_air_fn_params(fn)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            lambda pfs:
                                                (al_bool((xa_air_r9al_len_val(pfs) < 0)) and al_bool((not (xa_air_r6m_kind_fact(pfs) is None))))
                                        )(xa_air_v_param_facts(head(ps)))
                                        if al_equal(str(xa_air_v_param_type(head(ps))), "val")
                                        else None
                                    )
                                    if pairp(ps)
                                    else None
                                )
                                if al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn), pwf_m, nm))
                                else None
                            )
                            if al_truthy(xa_air_opt_loop_enabled_p(fn))
                            else None
                        )
                        if (not al_equal(nm, "main"))
                        else None
                    )
                    if (not (nm in esc_m))
                    else None
                )
                if (lv >= 0)
                else None
            )
            if (not (lv is None))
            else None
        )
        nfn = (xa_air_r9al_apply_fn(fn, lv) if al_truthy(ok) else fn)
        return xa_air_r9al_map_fns(tail(fns), pwf_m, esc_m, len_m, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# local
def xa_air_r9al_rounds(fns, pwf_m, esc_m, dead_m, rem: int):
    if (rem <= 0):
        return fns
    else:
        len_m = xa_air_r9al_scan_fns(fns, dead_m, {})
        if al_num_eq(al_len(len_m), 0):
            return fns
        else:
            r = xa_air_r9al_map_fns(fns, pwf_m, esc_m, len_m, None, None)
            if (not al_truthy(tail(r))):
                return fns
            else:
                return xa_air_r9al_rounds(head(r), pwf_m, esc_m, dead_m, al_wrap((rem - 1)))

# local
def xa_air_r9al_dead_priv(fns, pwf_m, ref_m, dead_m):
    if (fns is None):
        return dead_m
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        d1 = (
            map_put(dead_m, nm, True)
            if ((not (nm in dead_m)) and
                (not (nm in ref_m)) and
                (not al_equal(nm, "main")) and
                al_truthy(xa_air_r9al_vis_ok_p(xa_air_fn_attrs(fn), pwf_m, nm)))
            else dead_m
        )
        return xa_air_r9al_dead_priv(tail(fns), pwf_m, ref_m, d1)

# Propagate uniform `(len-is N)` to non-escaped module-local callees, seeding escapes/refs from `mod-data`.
def xa_air_opt_r9_prop_arg_len_fns_data(fns, ptw_m, dead_m, mod_data):
    dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
    esc_m = xa_air_r9al_esc_fns(fns, dref)
    dead2 = xa_air_r9al_dead_priv(fns, ptw_m, xa_air_r7m_ref_fns(fns, dref), dead_m)
    return xa_air_r9al_rounds(fns, ptw_m, esc_m, dead2, 4)

# Legacy 3-arg wrapper forwarding `nil` `mod-data` for callers without module data payloads.
def xa_air_opt_r9_prop_arg_len_fns(fns, ptw_m, dead_m):
    return xa_air_opt_r9_prop_arg_len_fns_data(fns, ptw_m, dead_m, None)

# Collect dead uncalled PTW wrapper names, seeding live references from `mod-data`.
def xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data):
    if al_num_eq(al_len(ptw_m), 0):
        return {}
    else:
        wr_m = xa_air_r7m_ptw_wrappers(map_keys(ptw_m), ptw_m, {})
        dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
        ref_m = xa_air_r7m_ref_fns(fns, dref)
        return xa_air_r7m_dead_wrappers(fns, wr_m, ref_m, {})

# Legacy 2-arg wrapper forwarding `nil` `mod-data`.
def xa_air_r7m_dead_ptw_map(fns, ptw_m):
    return xa_air_r7m_dead_ptw_map_data(fns, ptw_m, None)

# Module-wide R5/R9/R10 post-pass pipeline honoring `mod-data` symbol escapes and references.
def xa_air_opt_r5_post_mod_data(fns, mod_data):
    dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
    ptw_m0 = xa_air_r3_ptw_twins_map(fns)
    fns0 = xa_air_opt_r16_inl_leaf_pwf_fns(fns, ptw_m0)
    ptw_m = (ptw_m0 if al_eq(fns0, fns) else xa_air_r3_ptw_twins_map(fns0))
    bad0 = tail(xa_air_r3lp_scan_c_fns(fns0, {}, dref))
    lp_m = xa_air_r18lp_collect(fns0, ptw_m, bad0, {}, 8)
    dead_m = xa_air_r7m_dead_ptw_map_data(fns0, ptw_m, mod_data)
    f1a = (
        fns0
        if al_num_eq(al_len(lp_m), 0)
        else xa_air_r6m_rounds_data(fns0, ptw_m, lp_m, dead_m, dref, 4)
    )
    ptw_1 = (ptw_m if al_eq(f1a, fns0) else xa_air_r3_ptw_twins_map(f1a))
    f1 = xa_air_opt_r16_inl_leaf_pwf_fns(f1a, ptw_1)
    f2 = xa_air_opt_r18_prop_arg_len_fns_data(
        f1,
        (ptw_1 if al_eq(f1, f1a) else xa_air_r3_ptw_twins_map(f1)),
        lp_m,
        dead_m,
        mod_data
    )
    return xa_air_opt_r18_post_r10_len_data(
        xa_air_opt_r10_post_mod_fns(xa_air_opt_r17_ret_param_fns(f2), None),
        mod_data
    )

# Legacy 1-arg wrapper forwarding `nil` `mod-data`.
def xa_air_opt_r5_post_mod(fns):
    return xa_air_opt_r5_post_mod_data(fns, None)

# Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`.
# local
def xa_air_r10fm_scan_shl_iv(iv: list[Any], i: int, n: int, sw_m, sm):
    if (i >= n):
        return sm
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            u = xa_air_v_op_arg1(nth(0, as_))
            wu = sw_m.get(u)
            return xa_air_r10fm_scan_shl_iv(iv, al_wrap((i + 1)), n, sw_m, (map_put(sm, d, u) if ((not (wu is None)) and (wu > 0) and (wu <= 36)) else sm))
        else:
            return xa_air_r10fm_scan_shl_iv(iv, al_wrap((i + 1)), n, sw_m, sm)

# local
def xa_air_r10fm_scan_shl_blks(blks: list[Any], b: int, nb: int, sw_m, sm):
    if (b >= nb):
        return sm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r10fm_scan_shl_blks(blks, al_wrap((b + 1)), nb, sw_m, xa_air_r10fm_scan_shl_iv(iv, 0, al_len(iv), sw_m, sm))

# Map `v -> u` for every `v = (l.fix.word x)` (`tag0`) where `x = (l.shl u 3)` and `u` has `sw-m[u] <= 36`,
# AND also map `v -> (imm K)` for every `v = (h.const (i K))` with `K` in signed `i32` (`[-2^31, 2^31-1]`).
# local
def xa_air_r10fm_scan_fw_iv(iv: list[Any], i: int, n: int, shl_m, fm):
    if (i >= n):
        return fm
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(op, "l.fix.word") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) and
            (xa_air_v_op_arg1(head(as_)) in shl_m)):
            return xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(fm, d, [sym("var"), shl_m.get(xa_air_v_op_arg1(head(as_)))]))
        elif ((not (d is None)) and
            al_equal(op, "h.const") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_)))) and
            (xa_air_v_op_arg1(head(as_)) >= -2147483648) and
            (xa_air_v_op_arg1(head(as_)) <= 2147483647)):
            return xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(fm, d, [sym("imm-i"), xa_air_v_op_arg1(head(as_))]))
        else:
            return xa_air_r10fm_scan_fw_iv(iv, al_wrap((i + 1)), n, shl_m, fm)

# local
def xa_air_r10fm_scan_fw_blks(blks: list[Any], b: int, nb: int, shl_m, fm):
    if (b >= nb):
        return fm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r10fm_scan_fw_blks(blks, al_wrap((b + 1)), nb, shl_m, xa_air_r10fm_scan_fw_iv(iv, 0, al_len(iv), shl_m, fm))

# local
def xa_air_r10fm_check_ref(ref, mnm: str, pidx: int, fw_m, cnt: int):
    if (not (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm))):
        return cnt
    else:
        as_ = xa_air_v_op_arg2(ref)
        if (pidx >= xa_list_len(as_)):
            return -1
        else:
            a = nth(pidx, as_)
            if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in fw_m)):
                return al_wrap((cnt + 1))
            else:
                return -1

# local
def xa_air_r10fm_check_edges(blks: list[Any], b: int, nb: int, mb: int, mnm: str, pidx: int, fw_m, cnt: int):
    if (cnt < 0):
        return -1
    elif (b >= nb):
        return cnt
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, cnt)
        else:
            top = str(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)):
                r0 = nth(0, tas)
                hits = (al_eq(xa_air_v_op_tag(r0), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r0)), mnm))
                if (al_truthy(hits) and al_num_eq(b, mb)):
                    return -1
                else:
                    return xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, xa_air_r10fm_check_ref(r0, mnm, pidx, fw_m, cnt))
            elif (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)):
                r1 = nth(1, tas)
                r2 = nth(2, tas)
                h1 = (al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r1)), mnm))
                h2 = (al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r2)), mnm))
                if ((al_truthy(h1) or al_truthy(h2)) and al_num_eq(b, mb)):
                    return -1
                else:
                    c1 = xa_air_r10fm_check_ref(r1, mnm, pidx, fw_m, cnt)
                    c2 = (-1 if (c1 < 0) else xa_air_r10fm_check_ref(r2, mnm, pidx, fw_m, c1))
                    return xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, c2)
            else:
                if al_truthy(xa_air_r9um_refs_blk_p(tas, mnm)):
                    return -1
                else:
                    return xa_air_r10fm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, fw_m, cnt)

# Check whether `pnm` has at least one facts-clean `(l.val.bits pnm)` use, and whether any OTHER use exists!
# Returns `(cons has-vb has-other)`.
# local
def xa_air_r10fm_uses_iv(fn, blks: list[Any], iv: list[Any], i: int, n: int, pnm: str, hvb, hot):
    if (i >= n):
        return cons(hvb, hot)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), pnm) and
            (xa_air_inst_facts(ins) is None) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True)))):
            return xa_air_r10fm_uses_iv(fn, blks, iv, al_wrap((i + 1)), n, pnm, True, hot)
        else:
            u = al_bool((pnm in xa_air_r4_collect_vars_ops(as_, {})))
            return xa_air_r10fm_uses_iv(fn, blks, iv, al_wrap((i + 1)), n, pnm, hvb, (hot if al_truthy(hot) else u))

# local
def xa_air_r10fm_uses_blks(fn, blks: list[Any], b: int, nb: int, pnm: str, hvb, hot):
    if (b >= nb):
        return cons(hvb, hot)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r = xa_air_r10fm_uses_iv(fn, blks, iv, 0, al_len(iv), pnm, hvb, hot)
        tu = (
            None
            if (tm is None)
            else al_bool((pnm in xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))
        )
        return xa_air_r10fm_uses_blks(fn, blks, al_wrap((b + 1)), nb, pnm, head(r), al_or(tail(r), lambda: tu))

# local
def xa_air_r10fm_find_ps(fn, blks: list[Any], nb: int, mb: int, mnm: str, ps, pidx: int, fw_m):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        if (al_equal(str(xa_air_v_param_type(p)), "val") and
            (xa_air_v_param_facts(p) is None) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, pnm, True))) and
            (xa_air_r10fm_check_edges(blks, 0, nb, mb, mnm, pidx, fw_m, 0) >= 2)):
            ur = xa_air_r10fm_uses_blks(fn, blks, 0, nb, pnm, None, None)
            if al_truthy(head(ur)):
                return [mb, mnm, pidx, pnm, tail(ur)]
            else:
                return xa_air_r10fm_find_ps(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), fw_m)
        else:
            return xa_air_r10fm_find_ps(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), fw_m)

# local
def xa_air_r10fm_find(fn, blks: list[Any], b: int, nb: int, pc, it, fw_m):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        at = xa_air_blk_attrs(blk)
        ps = xa_air_blk_params(blk)
        k = (lambda c: (0 if (c is None) else c))(pc.get(b))
        if ((ps is None) or
            (k < 2) or
            al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (bnm in it)):
            return xa_air_r10fm_find(fn, blks, al_wrap((b + 1)), nb, pc, it, fw_m)
        else:
            hit = xa_air_r10fm_find_ps(fn, blks, nb, b, bnm, ps, 0, fw_m)
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r10fm_find(fn, blks, al_wrap((b + 1)), nb, pc, it, fw_m)

# local
def xa_air_r10fm_rw_ref(ref, mnm: str, pidx: int, fw_m):
    if (not (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm))):
        return ref
    else:
        as_ = xa_air_v_op_arg2(ref)
        v = xa_air_v_op_arg1(nth(pidx, as_))
        return [sym("blk-ref"), xa_air_v_op_arg1(ref), xa_air_r9um_set_nth(as_, pidx, fw_m.get(v), 0, None)]

# local
def xa_air_r10fm_rw_vb_iv(fn, blks: list[Any], iv: list[Any], i: int, n: int, pnm: str, psh: str, sub_m, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), pnm) and
            (xa_air_inst_facts(ins) is None) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True)))):
            return xa_air_r10fm_rw_vb_iv(fn, blks, iv, al_wrap((i + 1)), n, pnm, psh, map_put(sub_m, d, [sym("var"), psh]), acc)
        else:
            return xa_air_r10fm_rw_vb_iv(fn, blks, iv, al_wrap((i + 1)), n, pnm, psh, sub_m, cons(ins, acc))

# local
def xa_air_r10fm_rw_blks(fn, blks: list[Any], b: int, nb: int, mb: int, mnm: str, pidx: int, pnm: str, pu: str, psh: str, need_fw, fw_m, sub_m, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        blk = al_vec_ref(blks, b)
        iv0 = xa_air_blk_insts(blk)
        vr = xa_air_r10fm_rw_vb_iv(fn, blks, iv0, 0, al_len(iv0), pnm, psh, sub_m, None)
        iv1 = head(vr)
        sub1 = tail(vr)
        nps = (
            xa_air_r9um_set_nth(xa_air_blk_params(blk), pidx, [pu, "i64"], 0, None)
            if al_num_eq(b, mb)
            else xa_air_blk_params(blk)
        )
        iv2 = (
            iv1
            if (not al_num_eq(b, mb))
            else (
                lambda sh_i:
                    (
                        lambda hdr:
                            xa_air_list_to_vec(xa_append_fast(hdr, reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None))))
                    )((
                            [
                                sh_i,
                                xa_air_mk_inst([[pnm, "val"]], "l.fix.word", [[sym("var"), psh]], None, None, [["tag0", True]])
                            ]
                            if al_truthy(need_fw)
                            else [sh_i]
                        ))
            )(xa_air_mk_inst([[psh, "i64"]], "l.shl", [[sym("var"), pu], [sym("imm-i"), 3]], None, None, None))
        )
        tm0 = xa_air_blk_term(blk)
        tm1 = (
            None
            if (tm0 is None)
            else (
                lambda top, tas:
                    (xa_air_mk_term(
                        top,
                        [xa_air_r10fm_rw_ref(nth(0, tas), mnm, pidx, fw_m)],
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    ) if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)) else (xa_air_mk_term(
                        top,
                        [
                            nth(0, tas),
                            xa_air_r10fm_rw_ref(nth(1, tas), mnm, pidx, fw_m),
                            xa_air_r10fm_rw_ref(nth(2, tas), mnm, pidx, fw_m)
                        ],
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    ) if (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)) else tm0))
            )(str(xa_air_term_op(tm0)), xa_air_term_args(tm0))
        )
        return xa_air_r10fm_rw_blks(fn, blks, al_wrap((b + 1)), nb, mb, mnm, pidx, pnm, pu, psh, need_fw, fw_m, sub1, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv2, tm1, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r10fm_rounds(fn, rem: int, chg):
    if (rem <= 0):
        return cons(fn, chg)
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return cons(fn, chg)
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return cons(fn, chg)
            else:
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                sw_m = nth(0, xa_air_r5ua_scan_rpo(rpo, blks, vt, {}, {}, {}, {}))
                i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, {})
                i32_m = head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, {}, {}, 4))
                sw2 = xa_air_r12fs_i32_to_sw(map_keys(i32_m), sw_m)
                shl_m = xa_air_r10fm_scan_shl_blks(blks, 0, nb, sw2, {})
                fw_m = ({} if al_num_eq(al_len(shl_m), 0) else xa_air_r10fm_scan_fw_blks(blks, 0, nb, shl_m, {}))
                hit = (None if al_num_eq(al_len(fw_m), 0) else xa_air_r10fm_find(fn, blks, 1, nb, pc, it, fw_m))
                if (hit is None):
                    return cons(fn, chg)
                else:
                    pu = xa_air_opt_loop_fresh_blk("_r10fm_u_", "", 0, vt, {})
                    psh = xa_air_opt_loop_fresh_blk("_r10fm_s_", "", 0, vt, map_put({}, pu, True))
                    rr = xa_air_r10fm_rw_blks(fn, blks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(3, hit), pu, psh, nth(4, hit), fw_m, {}, None)
                    b1 = head(rr)
                    sub_m = tail(rr)
                    b2 = (b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r5_sub_blks(b1, 0, nb, sub_m, None))
                    f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2)))
                    return xa_air_r10fm_rounds(f1, al_wrap((rem - 1)), True)

def xa_air_opt_r10_unbox_fix_mparam_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        r = xa_air_r10fm_rounds(fn, 8, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            return xa_air_opt_l_cfg_dce(xa_air_opt_r5_cast_addr_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_opt_r5_untag_affine_fn(head(r)))))

# local
def xa_air_r10tu_ult_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        return xa_air_r10tu_ult_iv(iv, al_wrap((i + 1)), n, (
            map_put(m, d, as_)
            if ((not (d is None)) and
                al_equal(str(xa_air_inst_op(ins)), "l.ult") and
                al_num_eq(xa_list_len(as_), 2))
            else m
        ))

# local
def xa_air_r10tu_ult_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r10tu_ult_blks(blks, al_wrap((b + 1)), nb, xa_air_r10tu_ult_iv(iv, 0, al_len(iv), m))

# True when none of `ps` parameter names appear in `frefs`.
# local
def xa_air_r10tu_ps_fclean_p(ps, frefs):
    if (ps is None):
        return True
    elif (xa_air_v_param_name(head(ps)) in frefs):
        return None
    else:
        return xa_air_r10tu_ps_fclean_p(tail(ps), frefs)

# True when none of instruction destinations in `iv[i..n)` appear in `frefs`.
# local
def xa_air_r10tu_iv_fclean_p(iv: list[Any], i: int, n: int, frefs):
    if (i >= n):
        return True
    else:
        d = xa_air_r4_one_dst(al_vec_ref(iv, i))
        if ((not (d is None)) and (d in frefs)):
            return None
        else:
            return xa_air_r10tu_iv_fclean_p(iv, al_wrap((i + 1)), n, frefs)

# If block `ti` has `0` params, `pc[ti] == 1`, not handler/inst-tgt, and contains ONLY `c2 = (l.ult a0 a1)`
# (`uc[c2] == 1`, facts-clean, exact same `(a0, a1)` as `ult-as`) followed by `(br c2 refT refF)`, return `refT` else `nil`.
# local
def xa_air_r10tu_match_recheck(blks: list[Any], ti: int, pc, it, uc_m, frefs, ult_as):
    if ((ti <= 0) or (not al_equal(pc.get(ti), 1))):
        return None
    else:
        blk = al_vec_ref(blks, ti)
        bnm = str(xa_air_blk_name(blk))
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (pairp(xa_air_blk_params(blk)) or
            (not al_num_eq(al_len(iv), 1)) or
            (tm is None) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (bnm in it) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
            return None
        else:
            ins = iv[0]
            d = xa_air_r4_one_dst(ins)
            tas = xa_air_term_args(tm)
            if ((not (d is None)) and
                al_equal(uc_m.get(d), 1) and
                (not (d in frefs)) and
                al_equal(str(xa_air_inst_op(ins)), "l.ult") and
                al_equal(xa_air_inst_args(ins), ult_as) and
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, tas)), d) and
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(1, tas)) is None)):
                return nth(1, tas)
            else:
                return None

# local
def xa_air_r10tu_find(blks: list[Any], b: int, nb: int, bi, pc, it, ext_m, def_m, uc_m, frefs):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            al_truthy(xa_air_v_has_attr_p(at, "cold")) or
            al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
            return xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
        else:
            tas = xa_air_term_args(tm)
            c0 = nth(0, tas)
            rh = nth(1, tas)
            rs = nth(2, tas)
            uas = (def_m.get(xa_air_v_op_arg1(c0)) if al_eq(xa_air_v_op_tag(c0), sym("var")) else None)
            hi = (
                bi.get(str(xa_air_v_op_arg1(rh)))
                if ((not (uas is None)) and
                    al_eq(xa_air_v_op_tag(rh), sym("blk-ref")) and
                    (xa_air_v_op_arg2(rh) is None) and
                    ((not al_eq(xa_air_v_op_tag(rs), sym("blk-ref"))) or
                        (not al_equal(str(xa_air_v_op_arg1(rh)), str(xa_air_v_op_arg1(rs))))))
                else None
            )
            if ((hi is None) or (hi <= 0) or al_num_eq(hi, b) or (not al_equal(pc.get(hi), 1))):
                return xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
            else:
                hblk = al_vec_ref(blks, hi)
                hat = xa_air_blk_attrs(hblk)
                htm = xa_air_blk_term(hblk)
                hnm = str(xa_air_blk_name(hblk))
                mref = (
                    head(xa_air_term_args(htm))
                    if ((not (htm is None)) and
                        (not al_truthy(xa_air_v_has_attr_p(hat, "cold"))) and
                        (not al_truthy(xa_air_v_has_attr_p(hat, "handler"))) and
                        (not (hnm in it)) and
                        al_equal(str(xa_air_term_op(htm)), "jump") and
                        al_num_eq(xa_list_len(xa_air_term_args(htm)), 1) and
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(htm))), sym("blk-ref")))
                    else None
                )
                mi = (None if (mref is None) else bi.get(str(xa_air_v_op_arg1(mref))))
                if ((mi is None) or (mi <= 0) or al_num_eq(mi, hi) or al_num_eq(mi, b) or (mi in ext_m)):
                    return xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
                else:
                    mblk = al_vec_ref(blks, mi)
                    mat = xa_air_blk_attrs(mblk)
                    miv = xa_air_blk_insts(mblk)
                    mni = al_len(miv)
                    mtm = xa_air_blk_term(mblk)
                    mnm = str(xa_air_blk_name(mblk))
                    mpv = (lambda c: (0 if (c is None) else c))(pc.get(mi))
                    if ((mpv < 2) or
                        (mni > 3) or
                        (mtm is None) or
                        (mnm in it) or
                        al_truthy(xa_air_v_has_attr_p(mat, "cold")) or
                        al_truthy(xa_air_v_has_attr_p(mat, "handler")) or
                        al_truthy(xa_air_v_has_attr_p(mat, "loop-header")) or
                        al_truthy(xa_air_v_has_attr_p(mat, "lv-avx2")) or
                        al_truthy(xa_air_v_has_attr_p(mat, "lv-wdisp")) or
                        al_truthy(xa_air_v_has_attr_p(mat, "lv-wfh")) or
                        (not al_num_eq(xa_list_len(xa_air_blk_params(mblk)), xa_list_len(xa_air_v_op_arg2(mref)))) or
                        (not al_truthy(xa_air_r10tu_ps_fclean_p(xa_air_blk_params(mblk), frefs))) or
                        (not al_truthy(xa_air_r10tu_iv_fclean_p(miv, 0, mni, frefs))) or
                        (not al_truthy(xa_air_r9td_insts_ok_p(miv, 0, mni))) or
                        (not al_equal(str(xa_air_term_op(mtm)), "br")) or
                        (not al_num_eq(xa_list_len(xa_air_term_args(mtm)), 3))):
                        return xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
                    else:
                        mtas = xa_air_term_args(mtm)
                        rt = nth(1, mtas)
                        rf = nth(2, mtas)
                        ti = (
                            bi.get(str(xa_air_v_op_arg1(rt)))
                            if (al_eq(xa_air_v_op_tag(rt), sym("blk-ref")) and (xa_air_v_op_arg2(rt) is None))
                            else -1
                        )
                        fi = (
                            bi.get(str(xa_air_v_op_arg1(rf)))
                            if (al_eq(xa_air_v_op_tag(rf), sym("blk-ref")) and (xa_air_v_op_arg2(rf) is None))
                            else -1
                        )
                        t2 = (xa_air_r10tu_match_recheck(blks, ti, pc, it, uc_m, frefs, uas) if (ti > 0) else None)
                        f2 = (
                            xa_air_r10tu_match_recheck(blks, fi, pc, it, uc_m, frefs, uas)
                            if ((t2 is None) and (fi > 0))
                            else None
                        )
                        if (not (t2 is None)):
                            return [hi, mi, xa_air_v_op_arg2(mref), True, t2]
                        elif (not (f2 is None)):
                            return [hi, mi, xa_air_v_op_arg2(mref), None, f2]
                        else:
                            return xa_air_r10tu_find(blks, al_wrap((b + 1)), nb, bi, pc, it, ext_m, def_m, uc_m, frefs)

# local
def xa_air_r10tu_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 4) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            db_m = xa_air_r5ca_def_blks(blks, 0, nb, {})
            ext_m = xa_air_r9td_ext_blks(blks, 0, nb, db_m, {})
            def_m = xa_air_r10tu_ult_blks(blks, 0, nb, {})
            uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
            frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            hit = xa_air_r10tu_find(blks, 0, nb, bi, pc, it, ext_m, def_m, uc_m, frefs)
            if (hit is None):
                return fn
            else:
                hi = nth(0, hit)
                mi = nth(1, hit)
                margs = nth(2, hit)
                is_t = nth(3, hit)
                nref = nth(4, hit)
                hblk = al_vec_ref(blks, hi)
                mblk = al_vec_ref(blks, mi)
                hiv = xa_air_blk_insts(hblk)
                miv = xa_air_blk_insts(mblk)
                mtm = xa_air_blk_term(mblk)
                sub0 = xa_air_r9td_bind_ps(xa_air_blk_params(mblk), margs, {})
                cl = xa_air_r9td_clone_iv(miv, 0, al_len(miv), ("_r10tu_" + str(hi) + "_"), sub0, vt, {}, None)
                sub1 = nth(1, cl)
                mtas = xa_air_opt_subst_ops(xa_air_term_args(mtm), sub1, None)
                nref1 = head(xa_air_opt_subst_ops([nref], sub1, None))
                ntas = (
                    [nth(0, mtas), nref1, nth(2, mtas)]
                    if al_truthy(is_t)
                    else [nth(0, mtas), nth(1, mtas), nref1]
                )
                ntm = xa_air_mk_term("br", ntas, xa_air_term_src(mtm), xa_air_term_attrs(mtm))
                niv = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(hiv, 0, al_len(hiv), None)), nth(0, cl)))
                nhblk = xa_air_mk_blk(hi, xa_air_blk_name(hblk), xa_air_blk_params(hblk), niv, ntm, xa_air_blk_attrs(hblk))
                b1 = xa_air_r2_apply_edits(blks, 0, nb, map_put({}, hi, nhblk), None)
                f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1))
                return xa_air_r10tu_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r10_thread_hot_ult_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r10tu_rounds(fn, 6)

# local
def xa_air_r10se_find_inst(iv: list[Any], i: int, n: int, uc_m, frefs, cond_nm, t_vs, f_vs):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(uc_m.get(d), 1) and
            (not (d in frefs)) and
            (al_equal(op, "l.shl") or al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
            (not al_equal(d, cond_nm))):
            in_t = al_bool((d in t_vs))
            in_f = al_bool((d in f_vs))
            if (al_truthy(in_t) and (not al_truthy(in_f))):
                return [i, d, True]
            elif (al_truthy(in_f) and (not al_truthy(in_t))):
                return [i, d, None]
            else:
                return xa_air_r10se_find_inst(iv, al_wrap((i + 1)), n, uc_m, frefs, cond_nm, t_vs, f_vs)
        else:
            return xa_air_r10se_find_inst(iv, al_wrap((i + 1)), n, uc_m, frefs, cond_nm, t_vs, f_vs)

# True when block `b` has at least one non-cold predecessor (so we never split cold-only blocks into hot code!).
# local
def xa_air_r10se_has_hot_pred_p(blks: list[Any], p: int, nb: int, bnm: str):
    if (p >= nb):
        return None
    else:
        blk = al_vec_ref(blks, p)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and
            (not al_truthy(xa_air_v_has_attr_p(at, "cold"))) and
            (not al_truthy(xa_air_v_has_attr_p(at, "pwf-cold"))) and
            al_truthy(xa_air_r9um_refs_blk_p(xa_air_term_args(tm), bnm))):
            return True
        else:
            return xa_air_r10se_has_hot_pred_p(blks, al_wrap((p + 1)), nb, bnm)

# local
def xa_air_r10se_find(blks: list[Any], b: int, nb: int, bi, uc_m, frefs):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        bnm = str(xa_air_blk_name(blk))
        if ((tm is None) or
            al_truthy(xa_air_v_has_attr_p(at, "cold")) or
            al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) or
            ((b > 0) and (not al_truthy(xa_air_r10se_has_hot_pred_p(blks, 0, nb, bnm)))) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
            return xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
        else:
            tas = xa_air_term_args(tm)
            c0 = nth(0, tas)
            rt = nth(1, tas)
            rf = nth(2, tas)
            if ((not al_eq(xa_air_v_op_tag(rt), sym("blk-ref"))) or
                (not al_eq(xa_air_v_op_tag(rf), sym("blk-ref"))) or
                al_equal(str(xa_air_v_op_arg1(rt)), str(xa_air_v_op_arg1(rf)))):
                return xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
            else:
                cnm = (xa_air_v_op_arg1(c0) if al_eq(xa_air_v_op_tag(c0), sym("var")) else "")
                tvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rt), {})
                fvs = xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(rf), {})
                iv = xa_air_blk_insts(blk)
                ih = xa_air_r10se_find_inst(iv, 0, al_len(iv), uc_m, frefs, cnm, tvs, fvs)
                if (ih is None):
                    return xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)
                else:
                    is_t = nth(2, ih)
                    tgt_nm = str(xa_air_v_op_arg1((rt if al_truthy(is_t) else rf)))
                    ti = bi.get(tgt_nm)
                    if ((not (ti is None)) and
                        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, ti)), "loop-header"))):
                        return [b, nth(0, ih), is_t]
                    else:
                        return xa_air_r10se_find(blks, al_wrap((b + 1)), nb, bi, uc_m, frefs)

# local
def xa_air_r10se_ins_after(blks: list[Any], i: int, nb: int, at: int, nb1, nb2, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, at):
        return xa_air_r10se_ins_after(blks, al_wrap((i + 1)), nb, at, nb1, nb2, cons(nb2, cons(nb1, acc)))
    else:
        return xa_air_r10se_ins_after(blks, al_wrap((i + 1)), nb, at, nb1, nb2, cons(al_vec_ref(blks, i), acc))

# local
def xa_air_r10se_drop_i(iv: list[Any], i: int, n: int, di: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r10se_drop_i(iv, al_wrap((i + 1)), n, di, (acc if al_num_eq(i, di) else cons(al_vec_ref(iv, i), acc)))

# local
def xa_air_r10se_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 2) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
            frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            hit = xa_air_r10se_find(blks, 0, nb, bi, uc_m, frefs)
            if (hit is None):
                return fn
            else:
                b = nth(0, hit)
                di = nth(1, hit)
                is_t = nth(2, hit)
                blk = al_vec_ref(blks, b)
                iv = xa_air_blk_insts(blk)
                tm = xa_air_blk_term(blk)
                tas = xa_air_term_args(tm)
                sins = al_vec_ref(iv, di)
                enm = xa_air_opt_loop_fresh_blk("_r10se_", str(b), 0, bi, {})
                eref = [sym("blk-ref"), enm, None]
                tref = (nth(1, tas) if al_truthy(is_t) else nth(2, tas))
                ntas = ([nth(0, tas), eref, nth(2, tas)] if al_truthy(is_t) else [nth(0, tas), nth(1, tas), eref])
                nb1 = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_r10se_drop_i(iv, 0, al_len(iv), di, None),
                    xa_air_mk_term("br", ntas, xa_air_term_src(tm), xa_air_term_attrs(tm)),
                    xa_air_blk_attrs(blk)
                )
                nb2 = xa_air_mk_blk(
                    -1,
                    enm,
                    None,
                    xa_air_list_to_vec([sins]),
                    xa_air_mk_term("jump", [tref], xa_air_term_src(tm), None),
                    None
                )
                b1 = xa_air_r10se_ins_after(blks, 0, nb, b, nb1, nb2, None)
                return xa_air_r10se_rounds(xa_air_opt_rebuild_fn(fn, b1), al_wrap((rem - 1)))

def xa_air_opt_r10_sink_edge_alu_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r10se_rounds(fn, 4)

# local
def xa_air_r11uc_cmp_op_p(op: str):
    return (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (al_equal(op, "l.le") or (al_equal(op, "l.gt") or al_equal(op, "l.ge")))
            )
        )
    )

# Collect entry-block `b0` params carrying `(fix)` that are unchanged across every backedge to `b0` (or `pc[0] <= 2`).
# local
def xa_air_r11uc_inv_fix_ps(ps, idx: int, blks: list[Any], nb: int, b0nm: str, b0_np, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        ok = (
            (
                (
                    (b0_np if al_truthy(b0_np) else xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, idx, pnm, pnm))
                    if al_truthy(xa_air_r5sb_has_fix_p(nth(2, p)))
                    else None
                )
                if (xa_list_len(p) >= 3)
                else None
            )
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_r11uc_inv_fix_ps(tail(ps), al_wrap((idx + 1)), blks, nb, b0nm, b0_np, (map_put(m, pnm, True) if al_truthy(ok) else m))

# Scan `iv` for `i64` `d = (l.shl x 3)` (`x` also `i64` with `sw[x] <= 56`) -> `sh3-m[d] = x`,
# and `d = (l.val.bits p)` (`p` in `inv-m`) -> `vb-m[d] = p`.
# local
def xa_air_r11uc_scan_iv(iv: list[Any], i: int, n: int, vt, sw_m, inv_m, sh3_m, vb_m):
    if (i >= n):
        return cons(sh3_m, vb_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            x = xa_air_v_op_arg1(nth(0, as_))
            wx = sw_m.get(x)
            return xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, (map_put(sh3_m, d, x) if ((not (wx is None)) and (wx > 0) and (wx <= 56)) else sh3_m), vb_m)
        elif ((not (d is None)) and
            al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in inv_m)):
            return xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, sh3_m, map_put(vb_m, d, xa_air_v_op_arg1(head(as_))))
        else:
            return xa_air_r11uc_scan_iv(iv, al_wrap((i + 1)), n, vt, sw_m, inv_m, sh3_m, vb_m)

# local
def xa_air_r11uc_scan_blks(blks: list[Any], b: int, nb: int, vt, sw_m, inv_m, sh3_m, vb_m):
    if (b >= nb):
        return cons(sh3_m, vb_m)
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_r11uc_scan_iv(iv, 0, al_len(iv), vt, sw_m, inv_m, sh3_m, vb_m)
        return xa_air_r11uc_scan_blks(blks, al_wrap((b + 1)), nb, vt, sw_m, inv_m, head(r), tail(r))

# Reuse any existing `(l.sar (l.val.bits p) 3)` already in `b0`, storing `(cons s3-var def-idx)` so uses in `b0`
# only reuse it strictly after `def-idx` (guaranteeing SSA dominance in `b0` and across all `b >= 1`!).
# local
def xa_air_r11uc_b0_exist(iv: list[Any], i: int, n: int, inv_m, vb0_m, ex_m):
    if (i >= n):
        return ex_m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in inv_m)):
            return xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, map_put(vb0_m, d, xa_air_v_op_arg1(head(as_))), ex_m)
        elif ((not (d is None)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in vb0_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            p = vb0_m.get(xa_air_v_op_arg1(nth(0, as_)))
            return xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, vb0_m, (ex_m if (p in ex_m) else map_put(ex_m, p, cons(d, i))))
        else:
            return xa_air_r11uc_b0_exist(iv, al_wrap((i + 1)), n, inv_m, vb0_m, ex_m)

# local
def xa_air_r11uc_get_s3(p: str, b: int, cur_i: int, ex_m, hoist_m, vt, tk):
    ex = ex_m.get(p)
    if ((not (ex is None)) and ((b > 0) or (tail(ex) < cur_i))):
        return [head(ex), hoist_m, tk]
    elif (p in hoist_m):
        return [nth(1, hoist_m.get(p)), hoist_m, tk]
    else:
        hv = xa_air_opt_loop_fresh_blk("_r11cb_", "", al_len(tk), vt, tk)
        tk1 = map_put(tk, hv, True)
        hs = xa_air_opt_loop_fresh_blk("_r11cs_", "", al_len(tk1), vt, tk1)
        tk2 = map_put(tk1, hs, True)
        return [hs, map_put(hoist_m, p, [hv, hs]), tk2]

# local
def xa_air_r11uc_rw_iv(iv: list[Any], i: int, n: int, b: int, pe0: int, sh3_m, vb_m, ex_m, hoist_m, vt, tk, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), hoist_m, tk, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (not ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_truthy(xa_air_r11uc_cmp_op_p(op)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))):
            return xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ins, acc), chg)
        else:
            v0 = xa_air_v_op_arg1(nth(0, as_))
            v1 = xa_air_v_op_arg1(nth(1, as_))
            hoist_ok = (al_bool((b > 0)) or al_bool((i >= pe0)))
            if ((v0 in sh3_m) and (v1 in sh3_m)):
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), sh3_m.get(v0)], [sym("var"), sh3_m.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
                return xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ni, acc), True)
            elif (al_truthy(hoist_ok) and (v0 in sh3_m) and (v1 in vb_m)):
                sr = xa_air_r11uc_get_s3(vb_m.get(v1), b, i, ex_m, hoist_m, vt, tk)
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), sh3_m.get(v0)], [sym("var"), nth(0, sr)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
                return xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, nth(1, sr), vt, nth(2, sr), cons(ni, acc), True)
            elif (al_truthy(hoist_ok) and (v0 in vb_m) and (v1 in sh3_m)):
                sr = xa_air_r11uc_get_s3(vb_m.get(v0), b, i, ex_m, hoist_m, vt, tk)
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    [[sym("var"), nth(0, sr)], [sym("var"), sh3_m.get(v1)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
                return xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, nth(1, sr), vt, nth(2, sr), cons(ni, acc), True)
            else:
                return xa_air_r11uc_rw_iv(iv, al_wrap((i + 1)), n, b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, cons(ins, acc), chg)

# local
def xa_air_r11uc_rw_blks(blks: list[Any], b: int, nb: int, pe0: int, sh3_m, vb_m, ex_m, hoist_m, vt, tk, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), hoist_m, chg]
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r11uc_rw_iv(iv, 0, al_len(iv), b, pe0, sh3_m, vb_m, ex_m, hoist_m, vt, tk, None, None)
        if al_truthy(nth(3, r)):
            return xa_air_r11uc_rw_blks(blks, al_wrap((b + 1)), nb, pe0, sh3_m, vb_m, ex_m, nth(1, r), vt, nth(2, r), cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), True)
        else:
            return xa_air_r11uc_rw_blks(blks, al_wrap((b + 1)), nb, pe0, sh3_m, vb_m, ex_m, nth(1, r), vt, nth(2, r), cons(blk, acc), chg)

# local
def xa_air_r11uc_hoist_is(ks, hoist_m, acc):
    if (ks is None):
        return reverse(acc)
    else:
        pnm = head(ks)
        pr = hoist_m.get(pnm)
        hv = nth(0, pr)
        hs = nth(1, pr)
        i1 = xa_air_mk_inst([[hv, "i64"]], "l.val.bits", [[sym("var"), pnm]], None, None, None)
        i2 = xa_air_mk_inst([[hs, "i64"]], "l.sar", [[sym("var"), hv], [sym("imm-i"), 3]], None, None, None)
        return xa_air_r11uc_hoist_is(tail(ks), hoist_m, cons(i2, cons(i1, acc)))

# local
def xa_air_r11uc_prefix_end(iv: list[Any], i: int, n: int):
    if (i >= n):
        return i
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "h.refine") or al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")):
            return xa_air_r11uc_prefix_end(iv, al_wrap((i + 1)), n)
        else:
            return i

def xa_air_opt_r11_untag_cmp_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 1) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                b0 = blks[0]
                b0nm = str(xa_air_blk_name(b0))
                b0_np = al_bool(((lambda c: (0 if (c is None) else c))(pc.get(0)) <= 2))
                inv_m = (
                    xa_air_r11uc_inv_fix_ps(xa_air_blk_params(b0), 0, blks, nb, b0nm, True, {})
                    if al_truthy(b0_np)
                    else {}
                )
                sw_m = nth(0, xa_air_r5ua_scan_rpo(rpo, blks, vt, {}, {}, {}, {}))
                sr = xa_air_r11uc_scan_blks(blks, 0, nb, vt, sw_m, inv_m, {}, {})
                sh3_m = head(sr)
                vb_m = tail(sr)
                if al_num_eq(al_len(sh3_m), 0):
                    return fn
                else:
                    iv0 = xa_air_blk_insts(b0)
                    pe0 = xa_air_r11uc_prefix_end(iv0, 0, al_len(iv0))
                    ex_m = xa_air_r11uc_b0_exist(iv0, 0, al_len(iv0), inv_m, {}, {})
                    rr = xa_air_r11uc_rw_blks(blks, 0, nb, pe0, sh3_m, vb_m, ex_m, {}, vt, {}, None, None)
                    if (not al_truthy(nth(2, rr))):
                        return fn
                    else:
                        b1 = nth(0, rr)
                        hm = nth(1, rr)
                        b2 = (
                            b1
                            if al_num_eq(al_len(hm), 0)
                            else (
                                lambda nb0:
                                    (
                                        lambda niv0:
                                            (
                                                lambda pe:
                                                    (
                                                        lambda his:
                                                            (
                                                                lambda fiv:
                                                                    xa_air_r2_apply_edits(
                                                                        b1,
                                                                        0,
                                                                        nb,
                                                                        map_put({}, 0, xa_air_mk_blk(0, b0nm, xa_air_blk_params(nb0), fiv, xa_air_blk_term(nb0), xa_air_blk_attrs(nb0))),
                                                                        None
                                                                    )
                                                            )(xa_air_list_to_vec(
                                                                    xa_append_fast(
                                                                        reverse(xa_air_opt_gvn_prefix(niv0, 0, pe, None)),
                                                                        xa_append_fast(his, reverse(xa_air_opt_gvn_prefix(niv0, pe, al_len(niv0), None)))
                                                                    )
                                                                ))
                                                    )(xa_air_r11uc_hoist_is(map_keys(hm), hm, None))
                                            )(xa_air_r11uc_prefix_end(niv0, 0, al_len(niv0)))
                                    )(xa_air_blk_insts(nb0))
                            )(b1[0])
                        )
                        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2))

# local
def xa_air_r11ss_i32_op_p(op, i32_m):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return al_bool((xa_air_v_op_arg1(op) in i32_m))
    elif al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(op)
        return (
            (al_bool((v >= -2147483648)) and al_bool((v <= 2147483647)))
            if al_truthy(xa_air_s3_fixnum_p(v))
            else None
        )
    else:
        return None

# local
def xa_air_r11ss_x8_op_p(op, x8_m):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return al_bool((xa_air_v_op_arg1(op) in x8_m))
    elif al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(op)
        return (
            (
                al_bool(al_num_eq((v & 7), 0)) and
                (al_bool((v >= -17179869184)) and al_bool((v <= 17179869176)))
            )
            if al_truthy(xa_air_s3_fixnum_p(v))
            else None
        )
    else:
        return None

# local
def xa_air_r11ss_i32f_param_p(p):
    return (
        (xa_air_r11ss_i32f_fs(nth(2, p), None, None) if (xa_list_len(p) >= 3) else None)
        if al_equal(str(xa_air_v_param_type(p)), "val")
        else None
    )

# local
def xa_air_r11ss_i32f_fs(fs, hf, hr):
    if (fs is None):
        return (hr if al_truthy(hf) else None)
    elif al_equal(str(head(fs)), "fix"):
        return xa_air_r11ss_i32f_fs(tail(fs), True, hr)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) >= -2147483648) and
        (nth(2, head(fs)) <= 2147483647)):
        return xa_air_r11ss_i32f_fs(tail(fs), hf, True)
    else:
        return xa_air_r11ss_i32f_fs(tail(fs), hf, hr)

# local
def xa_air_r11ss_collect_i32f(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r11ss_collect_i32f(blks, al_wrap((b + 1)), nb, xa_air_r11ss_ci32f_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))

# local
def xa_air_r11ss_ci32f_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        return xa_air_r11ss_ci32f_ps(tail(ps), (map_put(m, xa_air_v_param_name(p), True) if al_truthy(xa_air_r11ss_i32f_param_p(p)) else m))

# local
def xa_air_r11ss_scan_iv(iv: list[Any], i: int, n: int, vt, i32f_m, i32_m, x8_m, chg):
    if (i >= n):
        return [i32_m, x8_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((d is None) or (not al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64"))):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, x8_m, chg)
        elif ((not (d in i32_m)) and
            al_equal(op, "l.sext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_truthy((
                lambda sty:
                    (al_equal(sty, "i32") or (al_equal(sty, "i16") or (al_equal(sty, "i8") or al_equal(sty, "b1"))))
            )(str(xa_air_v_op_type(nth(1, as_), vt))))):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, True), x8_m, True)
        elif ((not (d in i32_m)) and
            al_equal(op, "l.zext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_truthy((
                lambda sty:
                    (al_equal(sty, "i16") or (al_equal(sty, "i8") or al_equal(sty, "b1")))
            )(str(xa_air_v_op_type(nth(1, as_), vt))))):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, True), x8_m, True)
        elif ((not (d in i32_m)) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_truthy(xa_air_r11ss_i32_op_p(nth(1, as_), i32_m)) and
            al_truthy(xa_air_r11ss_i32_op_p(nth(2, as_), i32_m))):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, True), x8_m, True)
        elif ((not (d in i32_m)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in x8_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, map_put(i32_m, d, True), x8_m, True)
        elif ((not (d in x8_m)) and
            al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in i32f_m)):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, map_put(x8_m, d, True), True)
        elif ((not (d in x8_m)) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in i32_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, map_put(x8_m, d, True), True)
        else:
            return xa_air_r11ss_scan_iv(iv, al_wrap((i + 1)), n, vt, i32f_m, i32_m, x8_m, chg)

# local
def xa_air_r11ss_scan_blks(blks: list[Any], b: int, nb: int, vt, i32f_m, i32_m, x8_m, chg):
    if (b >= nb):
        return [i32_m, x8_m, chg]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_r11ss_scan_iv(iv, 0, al_len(iv), vt, i32f_m, i32_m, x8_m, chg)
        return xa_air_r11ss_scan_blks(blks, al_wrap((b + 1)), nb, vt, i32f_m, nth(0, r), nth(1, r), nth(2, r))

# local
def xa_air_r11ss_edges_ok(blks: list[Any], b: int, nb: int, tnm: str, pi: int, pn: str, m, is_x8, seen):
    if al_eq(seen, sym("bad")):
        return sym("bad")
    elif (b >= nb):
        return seen
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r11ss_edges_ok(blks, al_wrap((b + 1)), nb, tnm, pi, pn, m, is_x8, seen)
        else:
            r = xa_air_r11ss_ops_ok(xa_air_term_args(tm), tnm, pi, pn, m, is_x8, seen)
            return xa_air_r11ss_edges_ok(blks, al_wrap((b + 1)), nb, tnm, pi, pn, m, is_x8, r)

# local
def xa_air_r11ss_ops_ok(ops, tnm: str, pi: int, pn: str, m, is_x8, seen):
    if (al_eq(seen, sym("bad")) or (ops is None)):
        return seen
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), tnm)):
            as_ = xa_air_v_op_arg2(o)
            if (pi >= xa_list_len(as_)):
                return sym("bad")
            else:
                a = nth(pi, as_)
                if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pn)):
                    return xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, seen)
                elif al_truthy((xa_air_r11ss_x8_op_p(a, m) if al_truthy(is_x8) else xa_air_r11ss_i32_op_p(a, m))):
                    return xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, True)
                else:
                    return sym("bad")
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r11ss_ops_ok(cons(nth(2, o), tail(ops)), tnm, pi, pn, m, is_x8, seen)
        else:
            return xa_air_r11ss_ops_ok(tail(ops), tnm, pi, pn, m, is_x8, seen)

# local
def xa_air_r11ss_scan_ps(ps, pi: int, blks: list[Any], nb: int, tnm: str, i32_m, x8_m, chg):
    if (ps is None):
        return [i32_m, x8_m, chg]
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        if (not al_equal(str(xa_air_v_param_type(p)), "i64")):
            return xa_air_r11ss_scan_ps(tail(ps), al_wrap((pi + 1)), blks, nb, tnm, i32_m, x8_m, chg)
        else:
            ok32 = (
                al_bool((not (pn in i32_m))) and
                al_eq(xa_air_r11ss_edges_ok(blks, 0, nb, tnm, pi, pn, i32_m, None, None), True)
            )
            okx8 = (
                al_bool((not (pn in x8_m))) and
                al_eq(xa_air_r11ss_edges_ok(blks, 0, nb, tnm, pi, pn, x8_m, True, None), True)
            )
            return xa_air_r11ss_scan_ps(tail(ps), al_wrap((pi + 1)), blks, nb, tnm, (map_put(i32_m, pn, True) if al_truthy(ok32) else i32_m), (map_put(x8_m, pn, True) if al_truthy(okx8) else x8_m), (chg if al_truthy(chg) else (ok32 if al_truthy(ok32) else okx8)))

# local
def xa_air_r11ss_scan_pblks(blks: list[Any], b: int, nb: int, it, i32_m, x8_m, chg):
    if (b >= nb):
        return [i32_m, x8_m, chg]
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or (bnm in it)):
            return xa_air_r11ss_scan_pblks(blks, al_wrap((b + 1)), nb, it, i32_m, x8_m, chg)
        else:
            r = xa_air_r11ss_scan_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, i32_m, x8_m, chg)
            return xa_air_r11ss_scan_pblks(blks, al_wrap((b + 1)), nb, it, nth(0, r), nth(1, r), nth(2, r))

# local
def xa_air_r11ss_fix(blks: list[Any], nb: int, it, vt, i32f_m, i32_m, x8_m, rem: int):
    if (rem <= 0):
        return cons(i32_m, x8_m)
    else:
        r1 = xa_air_r11ss_scan_blks(blks, 0, nb, vt, i32f_m, i32_m, x8_m, None)
        r2 = xa_air_r11ss_scan_pblks(blks, 1, nb, it, nth(0, r1), nth(1, r1), nth(2, r1))
        if al_truthy(nth(2, r2)):
            return xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, nth(0, r2), nth(1, r2), al_wrap((rem - 1)))
        else:
            return cons(nth(0, r2), nth(1, r2))

# local
def xa_air_r11ss_collect_maps(blks: list[Any], b: int, nb: int, i32_m, m8, tr_m, sr_m):
    if (b >= nb):
        return cons(tr_m, sr_m)
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_r11ss_cm_iv(iv, 0, al_len(iv), i32_m, m8, tr_m, sr_m)
        return xa_air_r11ss_collect_maps(blks, al_wrap((b + 1)), nb, i32_m, m8, head(r), tail(r))

# local
def xa_air_r11ss_cm_iv(iv: list[Any], i: int, n: int, i32_m, m8, tr_m, sr_m):
    if (i >= n):
        return cons(tr_m, sr_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.trunc") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in i32_m)):
            return xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, map_put(tr_m, d, xa_air_v_op_arg1(nth(1, as_))), sr_m)
        elif ((not (d is None)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in m8) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, tr_m, map_put(sr_m, d, xa_air_v_op_arg1(nth(0, as_))))
        else:
            return xa_air_r11ss_cm_iv(iv, al_wrap((i + 1)), n, i32_m, m8, tr_m, sr_m)

# Collect all rewrite candidates `d -> rep` without deleting yet, transitively resolve chains (`d2 -> d1 -> x`)
# so NO surviving reference can ever name a deleted instruction, then drop only resolved keys and substitute!
# local
def xa_air_r11ss_find_iv(fn, blks: list[Any], iv: list[Any], i: int, n: int, tr_m, sr_m, sub_m):
    if (i >= n):
        return sub_m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        rep = (tr_m.get(xa_air_v_op_arg1(nth(1, as_))) if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(op, "l.sext") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in tr_m) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True)))) else (sr_m.get(xa_air_v_op_arg1(nth(0, as_))) if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in sr_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True)))) else None))
        return xa_air_r11ss_find_iv(fn, blks, iv, al_wrap((i + 1)), n, tr_m, sr_m, (map_put(sub_m, d, rep) if ((not (rep is None)) and (not al_equal(rep, d))) else sub_m))

# local
def xa_air_r11ss_find_blks(fn, blks: list[Any], b: int, nb: int, tr_m, sr_m, sub_m):
    if (b >= nb):
        return sub_m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r11ss_find_blks(fn, blks, al_wrap((b + 1)), nb, tr_m, sr_m, xa_air_r11ss_find_iv(fn, blks, iv, 0, al_len(iv), tr_m, sr_m, sub_m))

# local
def xa_air_r11ss_chase(v, raw_m, fuel: int):
    if (fuel <= 0):
        return None
    elif (v in raw_m):
        return xa_air_r11ss_chase(raw_m.get(v), raw_m, al_wrap((fuel - 1)))
    else:
        return v

# local
def xa_air_r11ss_resolve(ks, raw_m, out_m):
    if (ks is None):
        return out_m
    else:
        d = head(ks)
        fin = xa_air_r11ss_chase(raw_m.get(d), raw_m, 32)
        return xa_air_r11ss_resolve(tail(ks), raw_m, (
            map_put(out_m, d, [sym("var"), fin])
            if ((not (fin is None)) and (not al_equal(fin, d)))
            else out_m
        ))

# local
def xa_air_r11ss_drop_iv(iv: list[Any], i: int, n: int, drop_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and (d in drop_m)):
            return xa_air_r11ss_drop_iv(iv, al_wrap((i + 1)), n, drop_m, acc, True)
        else:
            return xa_air_r11ss_drop_iv(iv, al_wrap((i + 1)), n, drop_m, cons(ins, acc), chg)

# local
def xa_air_r11ss_drop_blks(blks: list[Any], b: int, nb: int, drop_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r11ss_drop_iv(iv, 0, al_len(iv), drop_m, None, None)
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(tail(r))
            else blk
        )
        return xa_air_r11ss_drop_blks(blks, al_wrap((b + 1)), nb, drop_m, cons(nbk, acc))

# local
def xa_air_r11ss_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 1) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            vt = xa_air_fn_valtbl(fn)
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, {})
            fx = xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, {}, {}, 4)
            m8 = xa_air_r6_r3lp_collect_m8(blks, nb, None, vt)
            cm = xa_air_r11ss_collect_maps(blks, 0, nb, head(fx), m8, {}, {})
            if (al_num_eq(al_len(head(cm)), 0) and al_num_eq(al_len(tail(cm)), 0)):
                return fn
            else:
                raw_m = xa_air_r11ss_find_blks(fn, blks, 0, nb, head(cm), tail(cm), {})
                sub_m = ({} if al_num_eq(al_len(raw_m), 0) else xa_air_r11ss_resolve(map_keys(raw_m), raw_m, {}))
                if al_num_eq(al_len(sub_m), 0):
                    return fn
                else:
                    b0 = xa_air_r11ss_drop_blks(blks, 0, nb, sub_m, None)
                    b1 = xa_air_r5_sub_blks(b0, 0, nb, sub_m, None)
                    f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b1)))
                    return xa_air_r11ss_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r11_i32_sext_shl_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r11ss_rounds(fn, 3)

# Map `v -> (untagged-i64-op)` for `(h.const (i K))` (`K` in `i32`) and `(l.fix.word (l.shl u 3)) (tag0)`.
# local
def xa_air_r12fs_scan_iv(iv: list[Any], i: int, n: int, shl_m, vm):
    if (i >= n):
        return vm
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(op, "h.const") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_)))) and
            (xa_air_v_op_arg1(head(as_)) >= -2147483648) and
            (xa_air_v_op_arg1(head(as_)) <= 2147483647)):
            return xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(vm, d, [sym("imm-i"), xa_air_v_op_arg1(head(as_))]))
        elif ((not (d is None)) and
            al_equal(op, "l.fix.word") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0")) and
            (xa_air_v_op_arg1(head(as_)) in shl_m)):
            return xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, map_put(vm, d, [sym("var"), shl_m.get(xa_air_v_op_arg1(head(as_)))]))
        else:
            return xa_air_r12fs_scan_iv(iv, al_wrap((i + 1)), n, shl_m, vm)

# local
def xa_air_r12fs_scan_blks(blks: list[Any], b: int, nb: int, shl_m, vm):
    if (b >= nb):
        return vm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r12fs_scan_blks(blks, al_wrap((b + 1)), nb, shl_m, xa_air_r12fs_scan_iv(iv, 0, al_len(iv), shl_m, vm))

# local
def xa_air_r12fs_facts_ok_p(fs):
    return (
        al_bool((fs is None)) or
        (pairp(fs) and (al_bool((tail(fs) is None)) and al_equal(str(head(fs)), "fix")))
    )

# local
def xa_air_r12fs_rw_iv(iv: list[Any], i: int, n: int, vm, vt, tk, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), tk, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "val") and
            al_truthy(xa_air_r12fs_facts_ok_p(xa_air_inst_facts(ins))) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in vm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(2, as_)) in vm)):
            u0 = vm.get(xa_air_v_op_arg1(nth(1, as_)))
            u1 = vm.get(xa_air_v_op_arg1(nth(2, as_)))
            du = xa_air_opt_loop_fresh_blk("_r12fs_u_", "", al_len(tk), vt, tk)
            tk1 = map_put(tk, du, True)
            ds = xa_air_opt_loop_fresh_blk("_r12fs_s_", "", al_len(tk1), vt, tk1)
            tk2 = map_put(tk1, ds, True)
            i_sel = xa_air_mk_inst([[du, "i64"]], "l.select", [nth(0, as_), u0, u1], None, xa_air_inst_src(ins), None)
            i_shl = xa_air_mk_inst(
                [[ds, "i64"]],
                "l.shl",
                [[sym("var"), du], [sym("imm-i"), 3]],
                None,
                xa_air_inst_src(ins),
                None
            )
            i_fw = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.fix.word",
                [[sym("var"), ds]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                [["tag0", True]]
            )
            return xa_air_r12fs_rw_iv(iv, al_wrap((i + 1)), n, vm, vt, tk2, cons(i_fw, cons(i_shl, cons(i_sel, acc))), True)
        else:
            return xa_air_r12fs_rw_iv(iv, al_wrap((i + 1)), n, vm, vt, tk, cons(ins, acc), chg)

# local
def xa_air_r12fs_rw_blks(blks: list[Any], b: int, nb: int, vm, vt, tk, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r12fs_rw_iv(iv, 0, al_len(iv), vm, vt, tk, None, None)
        if al_truthy(nth(2, r)):
            return xa_air_r12fs_rw_blks(blks, al_wrap((b + 1)), nb, vm, vt, nth(1, r), cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), True)
        else:
            return xa_air_r12fs_rw_blks(blks, al_wrap((b + 1)), nb, vm, vt, nth(1, r), cons(blk, acc), chg)

# local
def xa_air_r12fs_rounds(fn, rem: int, chg):
    if (rem <= 0):
        return cons(fn, chg)
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 1) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return cons(fn, chg)
        else:
            vt = xa_air_fn_valtbl(fn)
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            i32f_m = xa_air_r11ss_collect_i32f(blks, 0, nb, {})
            i32_m = head(xa_air_r11ss_fix(blks, nb, it, vt, i32f_m, {}, {}, 4))
            shl_m = xa_air_r10fm_scan_shl_blks(blks, 0, nb, xa_air_r12fs_i32_to_sw(map_keys(i32_m), {}), {})
            vm = xa_air_r12fs_scan_blks(blks, 0, nb, shl_m, {})
            if al_num_eq(al_len(vm), 0):
                return cons(fn, chg)
            else:
                rr = xa_air_r12fs_rw_blks(blks, 0, nb, vm, vt, {}, None, None)
                if (not al_truthy(tail(rr))):
                    return cons(fn, chg)
                else:
                    f1 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(rr))))
                    return xa_air_r12fs_rounds(f1, al_wrap((rem - 1)), True)

# local
def xa_air_r12fs_i32_to_sw(ks, m):
    if (ks is None):
        return m
    else:
        return xa_air_r12fs_i32_to_sw(tail(ks), map_put(m, head(ks), 32))

def xa_air_opt_r12_unbox_fix_sel_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return head(xa_air_r12fs_rounds(fn, 4, None))

# Classify `h.const` vars by truthiness: `nil -> 0`, `t` or `(i K)` -> `1`!
# local
def xa_air_r12nm_scan_c_iv(iv: list[Any], i: int, n: int, cm):
    if (i >= n):
        return cm
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and al_equal(op, "h.const") and al_num_eq(xa_list_len(as_), 1)):
            a = head(as_)
            tg = xa_air_v_op_tag(a)
            if al_eq(tg, sym("imm-nil")):
                return xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, map_put(cm, d, 0))
            elif (al_eq(tg, sym("imm-t")) or al_eq(tg, sym("imm-i"))):
                return xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, map_put(cm, d, 1))
            else:
                return xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, cm)
        else:
            return xa_air_r12nm_scan_c_iv(iv, al_wrap((i + 1)), n, cm)

# local
def xa_air_r12nm_scan_c_blks(blks: list[Any], b: int, nb: int, cm):
    if (b >= nb):
        return cm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r12nm_scan_c_blks(blks, al_wrap((b + 1)), nb, xa_air_r12nm_scan_c_iv(iv, 0, al_len(iv), cm))

# Also classify `(l.select cond a b)` where `a, b` are in `cm` with opposite nilness -> `(list cond a-nil b-nil)`!
# local
def xa_air_r12nm_scan_s_iv(iv: list[Any], i: int, n: int, cm, sm):
    if (i >= n):
        return sm
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in cm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(2, as_)) in cm)):
            return xa_air_r12nm_scan_s_iv(iv, al_wrap((i + 1)), n, cm, map_put(sm, d, [nth(0, as_), cm.get(xa_air_v_op_arg1(nth(1, as_))), cm.get(xa_air_v_op_arg1(nth(2, as_)))]))
        else:
            return xa_air_r12nm_scan_s_iv(iv, al_wrap((i + 1)), n, cm, sm)

# local
def xa_air_r12nm_scan_s_blks(blks: list[Any], b: int, nb: int, cm, sm):
    if (b >= nb):
        return sm
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r12nm_scan_s_blks(blks, al_wrap((b + 1)), nb, cm, xa_air_r12nm_scan_s_iv(iv, 0, al_len(iv), cm, sm))

# Verify `pnm` has `uc == 1` used ONLY in `vb = (l.val.bits pnm)` (`uc[vb] == 1`) used ONLY in `(l.eq|l.ne vb (i 7))`.
# local
def xa_air_r12nm_find_vb(blks: list[Any], b: int, nb: int, pnm: str):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        r = xa_air_r12nm_fvb_iv(iv, 0, al_len(iv), pnm)
        if (not (r is None)):
            return r
        else:
            return xa_air_r12nm_find_vb(blks, al_wrap((b + 1)), nb, pnm)

# local
def xa_air_r12nm_fvb_iv(iv: list[Any], i: int, n: int, pnm: str):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), pnm)):
            return d
        else:
            return xa_air_r12nm_fvb_iv(iv, al_wrap((i + 1)), n, pnm)

# local
def xa_air_r12nm_has_eq7_blks(blks: list[Any], b: int, nb: int, vb: str):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_r12nm_heq7_iv(iv, 0, al_len(iv), vb)):
            return True
        else:
            return xa_air_r12nm_has_eq7_blks(blks, al_wrap((b + 1)), nb, vb)

# local
def xa_air_r12nm_heq7_iv(iv: list[Any], i: int, n: int, vb: str):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as_)), vb) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 7)) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), vb) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as_)), 7)))):
            return True
        else:
            return xa_air_r12nm_heq7_iv(iv, al_wrap((i + 1)), n, vb)

# local
def xa_air_r12nm_check_ref(ref, mnm: str, pidx: int, cm, sm, cnt: int):
    if (not (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm))):
        return cnt
    else:
        as_ = xa_air_v_op_arg2(ref)
        if (pidx >= xa_list_len(as_)):
            return -1
        else:
            a = nth(pidx, as_)
            if (al_eq(xa_air_v_op_tag(a), sym("var")) and
                ((xa_air_v_op_arg1(a) in cm) or (xa_air_v_op_arg1(a) in sm))):
                return al_wrap((cnt + 1))
            else:
                return -1

# local
def xa_air_r12nm_check_edges(blks: list[Any], b: int, nb: int, mb: int, mnm: str, pidx: int, cm, sm, cnt: int):
    if (cnt < 0):
        return -1
    elif (b >= nb):
        return cnt
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)
        else:
            top = str(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)):
                r0 = nth(0, tas)
                h = (al_eq(xa_air_v_op_tag(r0), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r0)), mnm))
                if (al_truthy(h) and al_num_eq(b, mb)):
                    return -1
                else:
                    return xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, xa_air_r12nm_check_ref(r0, mnm, pidx, cm, sm, cnt))
            elif (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)):
                r1 = nth(1, tas)
                r2 = nth(2, tas)
                h1 = (al_eq(xa_air_v_op_tag(r1), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r1)), mnm))
                h2 = (al_eq(xa_air_v_op_tag(r2), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(r2)), mnm))
                if ((al_truthy(h1) or al_truthy(h2)) and al_num_eq(b, mb)):
                    return -1
                else:
                    c1 = xa_air_r12nm_check_ref(r1, mnm, pidx, cm, sm, cnt)
                    c2 = (-1 if (c1 < 0) else xa_air_r12nm_check_ref(r2, mnm, pidx, cm, sm, c1))
                    return xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, c2)
            else:
                if al_truthy(xa_air_r9um_refs_blk_p(tas, mnm)):
                    return -1
                else:
                    return xa_air_r12nm_check_edges(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, cm, sm, cnt)

# local
def xa_air_r12nm_find_ps(fn, blks: list[Any], nb: int, mb: int, mnm: str, ps, pidx: int, uc_m, cm, sm):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        if (al_equal(str(xa_air_v_param_type(p)), "val") and
            (xa_air_v_param_facts(p) is None) and
            al_equal(uc_m.get(pnm), 1) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, pnm, True))) and
            (xa_air_r12nm_check_edges(blks, 0, nb, mb, mnm, pidx, cm, sm, 0) >= 2)):
            vb = xa_air_r12nm_find_vb(blks, 0, nb, pnm)
            if ((not (vb is None)) and
                al_equal(uc_m.get(vb), 1) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, vb, True))) and
                al_truthy(xa_air_r12nm_has_eq7_blks(blks, 0, nb, vb))):
                return [mb, mnm, pidx, pnm, vb]
            else:
                return xa_air_r12nm_find_ps(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), uc_m, cm, sm)
        else:
            return xa_air_r12nm_find_ps(fn, blks, nb, mb, mnm, tail(ps), al_wrap((pidx + 1)), uc_m, cm, sm)

# local
def xa_air_r12nm_find(fn, blks: list[Any], b: int, nb: int, pc, it, uc_m, cm, sm):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        at = xa_air_blk_attrs(blk)
        ps = xa_air_blk_params(blk)
        k = (lambda c: (0 if (c is None) else c))(pc.get(b))
        if ((ps is None) or
            (k < 2) or
            al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (bnm in it)):
            return xa_air_r12nm_find(fn, blks, al_wrap((b + 1)), nb, pc, it, uc_m, cm, sm)
        else:
            hit = xa_air_r12nm_find_ps(fn, blks, nb, b, bnm, ps, 0, uc_m, cm, sm)
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r12nm_find(fn, blks, al_wrap((b + 1)), nb, pc, it, uc_m, cm, sm)

# local
def xa_air_r12nm_rw_ref(ref, mnm: str, pidx: int, cm, sm, vt, tk):
    if (not (al_eq(xa_air_v_op_tag(ref), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(ref)), mnm))):
        return [ref, None, tk]
    else:
        as_ = xa_air_v_op_arg2(ref)
        v = xa_air_v_op_arg1(nth(pidx, as_))
        if (v in cm):
            return [
                [
                    sym("blk-ref"),
                    xa_air_v_op_arg1(ref),
                    xa_air_r9um_set_nth(as_, pidx, [sym("imm-i"), cm.get(v)], 0, None)
                ],
                None,
                tk
            ]
        else:
            sp = sm.get(v)
            dn = xa_air_opt_loop_fresh_blk("_r12nm_s_", "", al_len(tk), vt, tk)
            si = xa_air_mk_inst(
                [[dn, "i64"]],
                "l.select",
                [nth(0, sp), [sym("imm-i"), nth(1, sp)], [sym("imm-i"), nth(2, sp)]],
                None,
                None,
                None
            )
            return [
                [sym("blk-ref"), xa_air_v_op_arg1(ref), xa_air_r9um_set_nth(as_, pidx, [sym("var"), dn], 0, None)],
                [si],
                map_put(tk, dn, True)
            ]

# local
def xa_air_r12nm_rw_iv(iv: list[Any], i: int, n: int, vb: str, pn: str, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and al_equal(d, vb)):
            return xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, acc)
        elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as_)), vb) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 7)) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), vb) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(0, as_)), 7)))):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                [[sym("var"), pn], [sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, cons(ni, acc))
        else:
            return xa_air_r12nm_rw_iv(iv, al_wrap((i + 1)), n, vb, pn, cons(ins, acc))

# local
def xa_air_r12nm_rw_blks(blks: list[Any], b: int, nb: int, mb: int, mnm: str, pidx: int, vb: str, pn: str, cm, sm, vt, tk, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        iv1 = xa_air_r12nm_rw_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), vb, pn, None)
        nps = (
            xa_air_r9um_set_nth(xa_air_blk_params(blk), pidx, [pn, "i64"], 0, None)
            if al_num_eq(b, mb)
            else xa_air_blk_params(blk)
        )
        tm0 = xa_air_blk_term(blk)
        er = (
            [tm0, None, tk]
            if (tm0 is None)
            else (
                lambda top, tas:
                    ((
                        lambda r0:
                            [
                                xa_air_mk_term(top, [nth(0, r0)], xa_air_term_src(tm0), xa_air_term_attrs(tm0)),
                                nth(1, r0),
                                nth(2, r0)
                            ]
                    )(xa_air_r12nm_rw_ref(nth(0, tas), mnm, pidx, cm, sm, vt, tk)) if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)) else ((
                        lambda r1:
                            (
                                lambda r2:
                                    [
                                        xa_air_mk_term(
                                            top,
                                            [nth(0, tas), nth(0, r1), nth(0, r2)],
                                            xa_air_term_src(tm0),
                                            xa_air_term_attrs(tm0)
                                        ),
                                        xa_append_fast(nth(1, r1), nth(1, r2)),
                                        nth(2, r2)
                                    ]
                            )(xa_air_r12nm_rw_ref(nth(2, tas), mnm, pidx, cm, sm, vt, nth(2, r1)))
                    )(xa_air_r12nm_rw_ref(nth(1, tas), mnm, pidx, cm, sm, vt, tk)) if (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)) else [tm0, None, tk]))
            )(str(xa_air_term_op(tm0)), xa_air_term_args(tm0))
        )
        iv2 = (
            iv1
            if (nth(1, er) is None)
            else xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None)), nth(1, er)))
        )
        return xa_air_r12nm_rw_blks(blks, al_wrap((b + 1)), nb, mb, mnm, pidx, vb, pn, cm, sm, vt, nth(2, er), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv2, nth(0, er), xa_air_blk_attrs(blk)), acc))

# Simplify `(l.select (l.eq pn 0) 0 1)` -> `pn` (and `(l.select (l.ne pn 0) 1 0)` -> `pn`) when `pn` is known in `{0, 1}`!
# local
def xa_air_r12nm_fold_sel_iv(fn, blks: list[Any], iv: list[Any], i: int, n: int, pn: str, eq0_m, ne0_m, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), eq0_m, ne0_m, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.eq") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), pn) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)):
            return xa_air_r12nm_fold_sel_iv(fn, blks, iv, al_wrap((i + 1)), n, pn, map_put(eq0_m, d, True), ne0_m, sub_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.ne") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), pn) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)):
            return xa_air_r12nm_fold_sel_iv(fn, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, map_put(ne0_m, d, True), sub_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (((xa_air_v_op_arg1(nth(0, as_)) in eq0_m) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 0) and
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(2, as_)), 1)) or
                ((xa_air_v_op_arg1(nth(0, as_)) in ne0_m) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 1) and
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(2, as_)), 0))) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True)))):
            return xa_air_r12nm_fold_sel_iv(fn, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, ne0_m, map_put(sub_m, d, [sym("var"), pn]), acc, True)
        else:
            return xa_air_r12nm_fold_sel_iv(fn, blks, iv, al_wrap((i + 1)), n, pn, eq0_m, ne0_m, sub_m, cons(ins, acc), chg)

# local
def xa_air_r12nm_fold_sel_blks(fn, blks: list[Any], b: int, nb: int, pn: str, eq0_m, ne0_m, sub_m, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), sub_m, chg]
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r12nm_fold_sel_iv(fn, blks, iv, 0, al_len(iv), pn, eq0_m, ne0_m, sub_m, None, None)
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(nth(4, r))
            else blk
        )
        return xa_air_r12nm_fold_sel_blks(fn, blks, al_wrap((b + 1)), nb, pn, nth(1, r), nth(2, r), nth(3, r), cons(nbk, acc), (chg if al_truthy(chg) else nth(4, r)))

# local
def xa_air_r12nm_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
            cm = xa_air_r12nm_scan_c_blks(blks, 0, nb, {})
            sm = ({} if al_num_eq(al_len(cm), 0) else xa_air_r12nm_scan_s_blks(blks, 0, nb, cm, {}))
            hit = (None if al_num_eq(al_len(cm), 0) else xa_air_r12nm_find(fn, blks, 1, nb, pc, it, uc_m, cm, sm))
            if (hit is None):
                return fn
            else:
                pn = xa_air_opt_loop_fresh_blk("_r12nm_p_", "", 0, vt, {})
                b1 = xa_air_r12nm_rw_blks(blks, 0, nb, nth(0, hit), nth(1, hit), nth(2, hit), nth(4, hit), pn, cm, sm, vt, map_put({}, pn, True), None)
                f1 = xa_air_opt_rebuild_fn(fn, b1)
                b1v = xa_air_fn_blocks(f1)
                fr = xa_air_r12nm_fold_sel_blks(f1, b1v, 0, al_len(b1v), pn, {}, {}, {}, None, None)
                b2 = (
                    xa_air_r5_sub_blks(nth(0, fr), 0, al_len(b1v), nth(1, fr), None)
                    if al_truthy(nth(2, fr))
                    else b1v
                )
                f2 = xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2)))
                return xa_air_r12nm_rounds(f2, al_wrap((rem - 1)))

def xa_air_opt_r12_unbox_nil_mparam_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r12nm_rounds(fn, 4)

# local
def xa_air_r13_idom_get(idom, b: int):
    if vecp(idom):
        return al_vec_ref(idom, b)
    else:
        return idom.get(b)

# local
def xa_air_r13_dom_p(idom, a: int, b: int, fuel: int):
    if al_num_eq(a, b):
        return True
    elif ((b <= 0) or (fuel <= 0)):
        return None
    else:
        p = xa_air_r13_idom_get(idom, b)
        if ((p is None) or (p < 0) or al_num_eq(p, b)):
            return None
        else:
            return xa_air_r13_dom_p(idom, a, p, al_wrap((fuel - 1)))

# Collect natural-loop body blocks by backward DFS from each backedge `p -> h` (`dom(h, p)`).
# local
def xa_air_r13_loop_walk(wl, h: int, preds_m, seen):
    if (wl is None):
        return seen
    else:
        u = head(wl)
        if (al_num_eq(u, h) or (u in seen)):
            return xa_air_r13_loop_walk(tail(wl), h, preds_m, map_put(seen, u, True))
        else:
            return xa_air_r13_loop_walk(xa_append_fast(preds_m.get(u), tail(wl)), h, preds_m, map_put(seen, u, True))

# local
def xa_air_r13_loop_succs(tas, b: int, bi, idom, nb: int, preds_m, lm):
    if (tas is None):
        return lm
    else:
        op = head(tas)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("sw-arm")):
            return xa_air_r13_loop_succs(cons(nth(2, op), tail(tas)), b, bi, idom, nb, preds_m, lm)
        elif al_eq(tg, sym("blk-ref")):
            h = bi.get(str(xa_air_v_op_arg1(op)))
            return xa_air_r13_loop_succs(tail(tas), b, bi, idom, nb, preds_m, (
                xa_air_r13_loop_walk([b], h, preds_m, map_put(lm, h, True))
                if ((not (h is None)) and al_truthy(xa_air_r13_dom_p(idom, h, b, nb)))
                else lm
            ))
        else:
            return xa_air_r13_loop_succs(tail(tas), b, bi, idom, nb, preds_m, lm)

# local
def xa_air_r13_in_loop_m(blks: list[Any], b: int, nb: int, bi, idom, preds_m, lm):
    if (b >= nb):
        return lm
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        return xa_air_r13_in_loop_m(blks, al_wrap((b + 1)), nb, bi, idom, preds_m, (
            lm
            if (tm is None)
            else xa_air_r13_loop_succs(xa_air_term_args(tm), b, bi, idom, nb, preds_m, lm)
        ))

# local
def xa_air_r13_ops_cnt(ops, nm: str, acc: int):
    if (ops is None):
        return acc
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(op), nm)):
            return xa_air_r13_ops_cnt(tail(ops), nm, al_wrap((acc + 1)))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r13_ops_cnt(xa_append_fast(xa_air_v_op_arg2(op), tail(ops)), nm, acc)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r13_ops_cnt(cons(nth(2, op), tail(ops)), nm, acc)
        else:
            return xa_air_r13_ops_cnt(tail(ops), nm, acc)

# local
def xa_air_r13_blk_uc(iv: list[Any], i: int, n: int, nm: str, acc: int):
    if (i >= n):
        return acc
    else:
        return xa_air_r13_blk_uc(iv, al_wrap((i + 1)), n, nm, xa_air_r13_ops_cnt(xa_air_inst_args(al_vec_ref(iv, i)), nm, acc))

# local
def xa_air_r13_blk_uses_var_p(blk, nm: str):
    iv = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    c1 = xa_air_r13_blk_uc(iv, 0, al_len(iv), nm, 0)
    c2 = (c1 if (tm is None) else xa_air_r13_ops_cnt(xa_air_term_args(tm), nm, c1))
    return al_bool((c2 > 0))

# local
def xa_air_r13_uses_dom_p(blks: list[Any], k: int, nb: int, skip_b: int, dom_b: int, nm: str, idom):
    if (k >= nb):
        return True
    elif al_num_eq(k, skip_b):
        return xa_air_r13_uses_dom_p(blks, al_wrap((k + 1)), nb, skip_b, dom_b, nm, idom)
    elif (al_truthy(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), nm)) and
        (not al_truthy(xa_air_r13_dom_p(idom, dom_b, k, nb)))):
        return None
    else:
        return xa_air_r13_uses_dom_p(blks, al_wrap((k + 1)), nb, skip_b, dom_b, nm, idom)

# local
def xa_air_r13sg_find_def(iv: list[Any], i: int, n: int, nm: str):
    if (i >= n):
        return -1
    elif al_equal(xa_air_r4_one_dst(al_vec_ref(iv, i)), nm):
        return i
    else:
        return xa_air_r13sg_find_def(iv, al_wrap((i + 1)), n, nm)

# local
def xa_air_r13sg_match_chain(iv: list[Any], n: int, cnm: str, vt):
    ci = xa_air_r13sg_find_def(iv, 0, n, cnm)
    if (ci < 0):
        return None
    else:
        cins = al_vec_ref(iv, ci)
        cas = xa_air_inst_args(cins)
        if (not (al_equal(str(xa_air_inst_op(cins)), "l.ult") and
            (xa_air_inst_facts(cins) is None) and
            (xa_air_inst_attrs(cins) is None) and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")))):
            return None
        else:
            anm = xa_air_v_op_arg1(nth(0, cas))
            nop = nth(1, cas)
            ai = xa_air_r13sg_find_def(iv, 0, ci, anm)
            if (ai < 0):
                return None
            else:
                ains = al_vec_ref(iv, ai)
                aas = xa_air_inst_args(ains)
                if (not (al_equal(str(xa_air_inst_op(ains)), "l.add") and
                    (xa_air_inst_facts(ains) is None) and
                    (xa_air_inst_attrs(ains) is None) and
                    al_num_eq(xa_list_len(aas), 2))):
                    return None
                else:
                    a0 = nth(0, aas)
                    a1 = nth(1, aas)
                    kp = (cons(a0, a1) if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and al_eq(xa_air_v_op_tag(a1), sym("var"))) else (cons(a1, a0) if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and al_eq(xa_air_v_op_tag(a0), sym("var"))) else None))
                    if (kp is None):
                        return None
                    else:
                        kv = xa_air_v_op_arg1(head(kp))
                        snm = xa_air_v_op_arg1(tail(kp))
                        si = (
                            xa_air_r13sg_find_def(iv, 0, ai, snm)
                            if (al_truthy(xa_air_s3_fixnum_p(kv)) and (kv >= 1) and (kv <= 1048576))
                            else -1
                        )
                        if (si < 0):
                            return None
                        else:
                            sins = al_vec_ref(iv, si)
                            sas = xa_air_inst_args(sins)
                            if (al_equal(str(xa_air_inst_op(sins)), "l.shl") and
                                (xa_air_inst_facts(sins) is None) and
                                (xa_air_inst_attrs(sins) is None) and
                                al_num_eq(xa_list_len(sas), 2) and
                                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                                al_equal(str(xa_air_v_op_type(nth(0, sas), vt)), "i64") and
                                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, sas)))) and
                                (xa_air_v_op_arg1(nth(1, sas)) >= 1) and
                                (xa_air_v_op_arg1(nth(1, sas)) <= 16)):
                                return [ci, ai, si, anm, snm, xa_air_v_op_arg1(nth(0, sas)), xa_air_v_op_arg1(nth(1, sas)), kv, nop]
                            else:
                                return None

# local
def xa_air_r13sg_match_blk(fn, blks: list[Any], b: int, nb: int, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m):
    blk = al_vec_ref(blks, b)
    at = xa_air_blk_attrs(blk)
    tm = xa_air_blk_term(blk)
    bnm = str(xa_air_blk_name(blk))
    if ((tm is None) or
        (bnm in it) or
        al_truthy(xa_air_v_has_attr_p(at, "cold")) or
        al_truthy(xa_air_v_has_attr_p(at, "pwf-cold")) or
        ((b > 0) and (not al_truthy(xa_air_r10se_has_hot_pred_p(blks, 0, nb, bnm)))) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
        return None
    else:
        tas = xa_air_term_args(tm)
        c0 = nth(0, tas)
        rt = nth(1, tas)
        rf = nth(2, tas)
        if ((not al_eq(xa_air_v_op_tag(c0), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(rt), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(rf), sym("blk-ref"))) or
            (not (xa_air_v_op_arg2(rt) is None)) or
            (not (xa_air_v_op_arg2(rf) is None))):
            return None
        else:
            tnm = str(xa_air_v_op_arg1(rt))
            fnm = str(xa_air_v_op_arg1(rf))
            tb = bi.get(tnm)
            fb = bi.get(fnm)
            cnm = xa_air_v_op_arg1(c0)
            iv = xa_air_blk_insts(blk)
            n = al_len(iv)
            if ((tb is None) or
                (fb is None) or
                (tb <= 0) or
                (fb <= 0) or
                al_num_eq(tb, fb) or
                al_num_eq(tb, b) or
                al_num_eq(fb, b) or
                (tnm in it) or
                (fnm in it) or
                (not (xa_air_blk_params(al_vec_ref(blks, tb)) is None)) or
                (not (xa_air_blk_params(al_vec_ref(blks, fb)) is None)) or
                (not al_equal(uc_m.get(cnm), 1))):
                return None
            else:
                ch = xa_air_r13sg_match_chain(iv, n, cnm, vt)
                if (ch is None):
                    return None
                else:
                    ci = nth(0, ch)
                    ai = nth(1, ch)
                    si = nth(2, ch)
                    anm = nth(3, ch)
                    snm = nth(4, ch)
                    vnm = nth(5, ch)
                    sk = nth(6, ch)
                    kv = nth(7, ch)
                    nop = nth(8, ch)
                    auc_b = xa_air_r13_blk_uc(iv, 0, n, anm, 0)
                    a_ok = (
                        (
                            (
                                True
                                if al_equal(uc_m.get(anm), 1)
                                else (xa_air_r13_uses_dom_p(blks, 0, nb, b, fb, anm, idom) if al_equal(pc.get(fb), 1) else None)
                            )
                            if al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, anm, True)))
                            else None
                        )
                        if al_num_eq(auc_b, 1)
                        else None
                    )
                    suc_b = xa_air_r13_blk_uc(iv, 0, n, snm, 0)
                    sink_s = (
                        (
                            (
                                xa_air_r13_uses_dom_p(blks, 0, nb, b, tb, snm, idom)
                                if al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, snm, True)))
                                else None
                            )
                            if al_equal(pc.get(tb), 1)
                            else None
                        )
                        if al_num_eq(suc_b, 1)
                        else None
                    )
                    ntag = xa_air_v_op_tag(nop)
                    if (not al_truthy(a_ok)):
                        return None
                    elif (al_eq(ntag, sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nop))) and
                        (xa_air_v_op_arg1(nop) > kv)):
                        lm = al_wrap(((al_wrap((al_wrap((xa_air_v_op_arg1(nop) - kv)) - 1)) >> (sk & 63)) + 1))
                        return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, [sym("imm-i"), lm], -1, sink_s]
                    elif al_eq(ntag, sym("var")):
                        nv = xa_air_v_op_arg1(nop)
                        db = db_m.get(nv)
                        hkey = (nv + "#" + str(kv) + "#" + str(sk))
                        ex_lm = hoist_m.get(hkey)
                        if ((not (ex_lm is None)) and
                            (not (db is None)) and
                            (not al_num_eq(db, b)) and
                            al_truthy(xa_air_r13_dom_p(idom, db, b, nb))):
                            return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, [sym("var"), ex_lm], -1, sink_s]
                        elif ((not (db is None)) and
                            (not al_num_eq(db, b)) and
                            (not (str(xa_air_blk_name(al_vec_ref(blks, db))) in it)) and
                            (not (db in in_loop_m)) and
                            (b in in_loop_m) and
                            al_truthy(xa_air_r13_dom_p(idom, db, b, nb))):
                            return [b, tb, fb, ci, ai, si, vnm, sk, kv, nop, None, db, sink_s]
                        else:
                            return None
                    else:
                        return None

# local
def xa_air_r13sg_find(fn, blks: list[Any], b: int, nb: int, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m):
    if (b >= nb):
        return None
    else:
        hit = xa_air_r13sg_match_blk(fn, blks, b, nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m)
        if (not (hit is None)):
            return hit
        else:
            return xa_air_r13sg_find(fn, blks, al_wrap((b + 1)), nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m)

# local
def xa_air_r13sg_rw_iv(iv: list[Any], i: int, n: int, ci: int, ai: int, si: int, sink_s, nc, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, ai):
        return xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, acc)
    elif (al_truthy(sink_s) and al_num_eq(i, si)):
        return xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, acc)
    elif al_num_eq(i, ci):
        return xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, cons(nc, acc))
    else:
        return xa_air_r13sg_rw_iv(iv, al_wrap((i + 1)), n, ci, ai, si, sink_s, nc, cons(al_vec_ref(iv, i), acc))

# Collect `d -> t` for every `(= (d i64) (l.sext (type i64) x:i32))` (`-2^31 <= d <= 2^31 - 1`).
# local
def xa_air_r13sg_sx32_iv(iv: list[Any], i: int, n: int, vt, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_bool((not (d is None))) and
            (
                al_equal(str(xa_air_inst_op(ins)), "l.sext") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (
                        al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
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
            )
        )
        return xa_air_r13sg_sx32_iv(iv, al_wrap((i + 1)), n, vt, (map_put(m, d, True) if al_truthy(ok) else m))

# local
def xa_air_r13sg_sx32_blks(blks: list[Any], b: int, nb: int, vt, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r13sg_sx32_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r13sg_sx32_iv(iv, 0, al_len(iv), vt, m))

# local
def xa_air_r13sg_rounds(fn, rem: int, hoist_m):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 4) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                if (al_len(it) > 0):
                    return fn
                else:
                    pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                    uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
                    db_m = xa_air_r5ca_def_blks(blks, 0, nb, {})
                    in_loop_m = xa_air_r13_in_loop_m(blks, 0, nb, bi, idom, preds_m, {})
                    hit = xa_air_r13sg_find(fn, blks, 0, nb, bi, vt, pc, it, uc_m, db_m, idom, in_loop_m, hoist_m)
                    if (hit is None):
                        return fn
                    else:
                        b = nth(0, hit)
                        tb = nth(1, hit)
                        fb = nth(2, hit)
                        ci = nth(3, hit)
                        ai = nth(4, hit)
                        si = nth(5, hit)
                        vnm = nth(6, hit)
                        sk = nth(7, hit)
                        kv = nth(8, hit)
                        nop = nth(9, hit)
                        lim_op0 = nth(10, hit)
                        hdb = nth(11, hit)
                        sink_s = nth(12, hit)
                        blk = al_vec_ref(blks, b)
                        iv = xa_air_blk_insts(blk)
                        tm = xa_air_blk_term(blk)
                        cins = al_vec_ref(iv, ci)
                        ains = al_vec_ref(iv, ai)
                        sins = al_vec_ref(iv, si)
                        anm = xa_air_r4_one_dst(ains)
                        sx32_m = xa_air_r13sg_sx32_blks(blks, 0, nb, vt, {})
                        wg_df = xa_air_r13sg_wg_direct_p(blks, b, tb, fb, pc)
                        sink_s_2 = (None if (al_truthy(wg_df) and (not al_equal(uc_m.get(anm), 1))) else nth(12, hit))
                        direct_f = (
                            wg_df
                            if al_truthy(wg_df)
                            else (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda vlm:
                                                            (
                                                                lambda cmpm:
                                                                    (
                                                                        lambda nno:
                                                                            (lambda nnb: (al_bool((not (nnb is None))) and al_bool((vnm in nnb))))(nno.get(b))
                                                                    )(nth(2, xa_air_r13nn_rpo(rpo, blks, vt, idom, pc, it, cmpm, vlm, {}, {}, {}, None)))
                                                            )(xa_air_r13nn_cmp_blks(blks, 0, nb, {}))
                                                    )(xa_air_r13nn_vlen_blks(blks, 0, nb, vt, {}))
                                                    if (sk <= 16)
                                                    else None
                                                )
                                                if (sk >= 1)
                                                else None
                                            )
                                            if (kv <= 1048576)
                                            else None
                                        )
                                        if (kv >= 1)
                                        else None
                                    )
                                    if al_equal(uc_m.get(anm), 1)
                                    else None
                                )
                                if (vnm in sx32_m)
                                else None
                            )
                        )
                        src0 = xa_air_inst_src(cins)
                        tk0 = {}
                        hr = (
                            [lim_op0, None, hoist_m, tk0]
                            if (not (lim_op0 is None))
                            else (
                                lambda nv:
                                    (
                                        lambda gn:
                                            (
                                                lambda t1:
                                                    (
                                                        lambda dn:
                                                            (
                                                                lambda t2:
                                                                    (
                                                                        lambda qn:
                                                                            (
                                                                                lambda t3:
                                                                                    (
                                                                                        lambda pn:
                                                                                            (
                                                                                                lambda t4:
                                                                                                    (
                                                                                                        lambda ln:
                                                                                                            (
                                                                                                                lambda t5:
                                                                                                                    (
                                                                                                                        lambda his:
                                                                                                                            (
                                                                                                                                lambda hkey:
                                                                                                                                    [[sym("var"), ln], his, map_put(hoist_m, hkey, ln), t5]
                                                                                                                            )((nv + "#" + str(kv) + "#" + str(sk)))
                                                                                                                    )([
                                                                                                                            xa_air_mk_inst([[gn, "b1"]], "l.ult", [[sym("imm-i"), kv], nop], None, src0, None),
                                                                                                                            xa_air_mk_inst([[dn, "i64"]], "l.sub", [nop, [sym("imm-i"), al_wrap((kv + 1))]], None, src0, None),
                                                                                                                            xa_air_mk_inst([[qn, "i64"]], "l.shr", [[sym("var"), dn], [sym("imm-i"), sk]], None, src0, None),
                                                                                                                            xa_air_mk_inst([[pn, "i64"]], "l.add", [[sym("var"), qn], [sym("imm-i"), 1]], None, src0, None),
                                                                                                                            xa_air_mk_inst(
                                                                                                                                [[ln, "i64"]],
                                                                                                                                "l.select",
                                                                                                                                [[sym("var"), gn], [sym("var"), pn], [sym("imm-i"), 0]],
                                                                                                                                None,
                                                                                                                                src0,
                                                                                                                                None
                                                                                                                            )
                                                                                                                        ])
                                                                                                            )(map_put(t4, ln, True))
                                                                                                    )(xa_air_opt_loop_fresh_blk("_r13sg_l_", "", 0, vt, t4))
                                                                                            )(map_put(t3, pn, True))
                                                                                    )(xa_air_opt_loop_fresh_blk("_r13sg_p_", "", 0, vt, t3))
                                                                            )(map_put(t2, qn, True))
                                                                    )(xa_air_opt_loop_fresh_blk("_r13sg_q_", "", 0, vt, t2))
                                                            )(map_put(t1, dn, True))
                                                    )(xa_air_opt_loop_fresh_blk("_r13sg_d_", "", 0, vt, t1))
                                            )(map_put(tk0, gn, True))
                                    )(xa_air_opt_loop_fresh_blk("_r13sg_g_", "", 0, vt, tk0))
                            )(xa_air_v_op_arg1(nop))
                        )
                        lim_op = nth(0, hr)
                        his = nth(1, hr)
                        hm1 = nth(2, hr)
                        tk1 = nth(3, hr)
                        cnm = xa_air_opt_loop_fresh_blk("_r13sg_c_", "", 0, bi, tk1)
                        tk2 = map_put(tk1, cnm, True)
                        ccn = xa_air_opt_loop_fresh_blk("_r13sg_cc_", "", 0, vt, tk2)
                        tk3 = map_put(tk2, ccn, True)
                        scn = (xa_air_opt_loop_fresh_blk("_r13sg_sc_", "", 0, vt, tk3) if al_truthy(sink_s_2) else None)
                        tas = xa_air_term_args(tm)
                        rt = nth(1, tas)
                        rf = nth(2, tas)
                        nc = xa_air_mk_inst(xa_air_inst_dsts(cins), "l.ult", [[sym("var"), vnm], lim_op], None, src0, None)
                        niv = xa_air_r13sg_rw_iv(iv, 0, al_len(iv), ci, ai, si, sink_s_2, nc, None)
                        ntm = (
                            tm
                            if al_truthy(direct_f)
                            else xa_air_mk_term(
                                "br",
                                [nth(0, tas), rt, [sym("blk-ref"), cnm, None]],
                                xa_air_term_src(tm),
                                xa_air_term_attrs(tm)
                            )
                        )
                        nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk))
                        cb_is = (
                            None
                            if al_truthy(direct_f)
                            else (
                                [
                                    xa_air_mk_inst(
                                        [[scn, "i64"]],
                                        "l.shl",
                                        [[sym("var"), vnm], [sym("imm-i"), sk]],
                                        None,
                                        xa_air_inst_src(sins),
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        xa_air_inst_dsts(ains),
                                        "l.add",
                                        [[sym("imm-i"), kv], [sym("var"), scn]],
                                        None,
                                        xa_air_inst_src(ains),
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        [[ccn, "b1"]],
                                        "l.ult",
                                        [[sym("var"), xa_air_r4_one_dst(ains)], nop],
                                        None,
                                        src0,
                                        None
                                    )
                                ]
                                if al_truthy(sink_s_2)
                                else [
                                    ains,
                                    xa_air_mk_inst(
                                        [[ccn, "b1"]],
                                        "l.ult",
                                        [[sym("var"), xa_air_r4_one_dst(ains)], nop],
                                        None,
                                        src0,
                                        None
                                    )
                                ]
                            )
                        )
                        cblk = (
                            None
                            if al_truthy(direct_f)
                            else xa_air_mk_blk(
                                nb,
                                cnm,
                                None,
                                xa_air_list_to_vec(cb_is),
                                xa_air_mk_term("br", [[sym("var"), ccn], rt, rf], src0, None),
                                ["cold"]
                            )
                        )
                        ed0 = (
                            xa_air_r13sg_sink_a_fb(map_put({}, b, nblk), blks, fb, ains)
                            if (al_truthy(direct_f) and (not al_equal(uc_m.get(anm), 1)))
                            else map_put({}, b, nblk)
                        )
                        ed1 = (
                            ed0
                            if (not al_truthy(sink_s_2))
                            else (
                                lambda tblk:
                                    (
                                        lambda tiv:
                                            (
                                                lambda ntiv:
                                                    map_put(ed0, tb, xa_air_mk_blk(
                                                        tb,
                                                        xa_air_blk_name(tblk),
                                                        xa_air_blk_params(tblk),
                                                        ntiv,
                                                        xa_air_blk_term(tblk),
                                                        xa_air_blk_attrs(tblk)
                                                    ))
                                            )(xa_air_list_to_vec(cons(sins, reverse(xa_air_opt_gvn_prefix(tiv, 0, al_len(tiv), None)))))
                                    )(xa_air_blk_insts(tblk))
                            )(al_vec_ref(blks, tb))
                        )
                        ed2 = (
                            ed1
                            if ((hdb < 0) or (his is None))
                            else (
                                lambda dblk:
                                    (
                                        lambda div:
                                            (
                                                lambda ndiv:
                                                    map_put(ed1, hdb, xa_air_mk_blk(
                                                        hdb,
                                                        xa_air_blk_name(dblk),
                                                        xa_air_blk_params(dblk),
                                                        ndiv,
                                                        xa_air_blk_term(dblk),
                                                        xa_air_blk_attrs(dblk)
                                                    ))
                                            )(xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(div, 0, al_len(div), None)), his)))
                                    )(xa_air_blk_insts(dblk))
                            )(al_vec_ref(blks, hdb))
                        )
                        b1 = xa_air_r2_apply_edits(blks, 0, nb, ed2, None)
                        b2 = (
                            b1
                            if al_truthy(direct_f)
                            else xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(b1, 0, nb, None)), [cblk]))
                        )
                        return xa_air_r13sg_rounds(xa_air_opt_rebuild_fn(fn, b2), al_wrap((rem - 1)), hm1)

def xa_air_opt_r13_scale_guard_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r13sg_rounds(fn, 24, {})

# Record `d` in `vlen-m` ONLY when `d = (l.load (type i64) base (i 3))` and `base` is a tagged `val` carrying an explicit
# typed-vector `(kind i32-vec|i64-vec|f32-vec|f64-vec)` fact in `vt` (so offset 3 is the non-negative length < 2^50).
# local
def xa_air_r13nn_scan_vlen(iv: list[Any], i: int, n: int, vt, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "val") and
            al_truthy((
                lambda kf:
                    (
                        (
                            lambda ks:
                                (
                                    al_equal(ks, "i32-vec") or
                                    (al_equal(ks, "i64-vec") or (al_equal(ks, "f32-vec") or al_equal(ks, "f64-vec")))
                                )
                        )(str(nth(1, kf)))
                        if (not (kf is None))
                        else None
                    )
            )(xa_air_r6m_kind_fact(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt)))) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)):
            return xa_air_r13nn_scan_vlen(iv, al_wrap((i + 1)), n, vt, map_put(m, d, True))
        else:
            return xa_air_r13nn_scan_vlen(iv, al_wrap((i + 1)), n, vt, m)

# local
def xa_air_r13nn_vlen_blks(blks: list[Any], b: int, nb: int, vt, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r13nn_vlen_blks(blks, al_wrap((b + 1)), nb, vt, xa_air_r13nn_scan_vlen(iv, 0, al_len(iv), vt, m))

# local
def xa_air_r13nn_scan_cmps(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            (al_equal(op, "l.ult") or
                al_equal(op, "l.ule") or
                al_equal(op, "l.uge") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.gt"))):
            return xa_air_r13nn_scan_cmps(iv, al_wrap((i + 1)), n, map_put(m, d, [op, nth(0, as_), nth(1, as_)]))
        else:
            return xa_air_r13nn_scan_cmps(iv, al_wrap((i + 1)), n, m)

# local
def xa_air_r13nn_cmp_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_r13nn_cmp_blks(blks, al_wrap((b + 1)), nb, xa_air_r13nn_scan_cmps(iv, 0, al_len(iv), m))

# local
def xa_air_r13nn_edge_add(p: int, bnm: str, blks: list[Any], vt, cmp_m, vlen_m, nn):
    tm = xa_air_blk_term(al_vec_ref(blks, p))
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
        return nn
    else:
        tas = xa_air_term_args(tm)
        c0 = nth(0, tas)
        rt = nth(1, tas)
        rf = nth(2, tas)
        if ((not al_eq(xa_air_v_op_tag(c0), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(rt), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(rf), sym("blk-ref"))) or
            al_equal(str(xa_air_v_op_arg1(rt)), str(xa_air_v_op_arg1(rf)))):
            return nn
        else:
            ci = cmp_m.get(xa_air_v_op_arg1(c0))
            is_t = al_equal(str(xa_air_v_op_arg1(rt)), bnm)
            is_f = al_equal(str(xa_air_v_op_arg1(rf)), bnm)
            if (ci is None):
                return nn
            else:
                cop = nth(0, ci)
                a0 = nth(1, ci)
                a1 = nth(2, ci)
                a0_i64 = (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_equal(str(xa_air_v_op_type(a0, vt)), "i64"))
                if (not al_truthy(a0_i64)):
                    return nn
                elif ((al_truthy(is_t) and al_equal(cop, "l.ult")) or (al_truthy(is_f) and al_equal(cop, "l.uge"))):
                    if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                        (xa_air_v_op_arg1(a1) > 0) and
                        (xa_air_v_op_arg1(a1) <= 576460752303423488)):
                        return map_put(nn, xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1))
                    elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and (xa_air_v_op_arg1(a1) in vlen_m)):
                        return map_put(nn, xa_air_v_op_arg1(a0), 1125899906842624)
                    else:
                        return nn
                elif (al_truthy(is_t) and
                    al_equal(cop, "l.ule") and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                    (xa_air_v_op_arg1(a1) >= 0) and
                    (xa_air_v_op_arg1(a1) < 576460752303423488)):
                    return map_put(nn, xa_air_v_op_arg1(a0), al_wrap((xa_air_v_op_arg1(a1) + 1)))
                elif (al_truthy(is_t) and
                    al_equal(cop, "l.ge") and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(a1), 0)):
                    if (xa_air_v_op_arg1(a0) in nn):
                        return nn
                    else:
                        return map_put(nn, xa_air_v_op_arg1(a0), 0)
                elif (al_truthy(is_f) and
                    al_equal(cop, "l.lt") and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(a1), 0)):
                    if (xa_air_v_op_arg1(a0) in nn):
                        return nn
                    else:
                        return map_put(nn, xa_air_v_op_arg1(a0), 0)
                else:
                    return nn

# local
def xa_air_r13nn_op_ub(op, nn):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        return nn.get(xa_air_v_op_arg1(op))
    elif (al_eq(tg, sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) and
        (xa_air_v_op_arg1(op) >= 0)):
        if (xa_air_v_op_arg1(op) < 576460752303423488):
            return al_wrap((xa_air_v_op_arg1(op) + 1))
        else:
            return 0
    else:
        return None

# local
def xa_air_r13nn_step_iv(iv: list[Any], i: int, n: int, vt, nn, tr_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), nn, tr_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        dty = ("" if (d is None) else str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            (al_equal(op, "l.ne") or al_equal(op, "l.eq")) and
            al_num_eq(xa_list_len(as_), 2) and
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
                    (xa_air_v_op_arg1(nth(0, as_)) in nn) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) < 0)) or
                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i64") and
                    (xa_air_v_op_arg1(nth(1, as_)) in nn) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_)))) and
                    (xa_air_v_op_arg1(nth(0, as_)) < 0)))):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                ("l.eq" if al_equal(op, "l.ne") else "l.ne"),
                [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ni, acc), True)
        elif ((not (d is None)) and
            (al_equal(op, "l.fix.word") or al_equal(op, "l.val.bits") or al_equal(op, "h.refine")) and
            (al_equal(dty, "i64") or al_equal(dty, "val")) and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy((
                lambda sty:
                    (al_equal(sty, "i64") or al_equal(sty, "val"))
            )(str(xa_air_v_op_type(head(as_), vt)))) and
            (xa_air_v_op_arg1(head(as_)) in nn)):
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, nn.get(xa_air_v_op_arg1(head(as_)))), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.trunc") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i64")):
            ux = nn.get(xa_air_v_op_arg1(nth(1, as_)))
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, (map_put(tr_m, d, ux) if ((not (ux is None)) and (ux > 0) and (ux <= 2147483648)) else tr_m), cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.sext") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in tr_m)):
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, tr_m.get(xa_air_v_op_arg1(nth(1, as_)))), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(0, as_)) in nn) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 62)):
            ux = nn.get(xa_air_v_op_arg1(nth(0, as_)))
            k = xa_air_v_op_arg1(nth(1, as_))
            u1 = (al_wrap(((al_wrap((ux - 1)) >> (k & 63)) + 1)) if (ux > 0) else 0)
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.shr") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 63)):
            k = xa_air_v_op_arg1(nth(1, as_))
            u1 = (al_wrap((1 << (al_wrap((64 - k)) & 63))) if (k >= 5) else 0)
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.shl") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            (xa_air_v_op_arg1(nth(0, as_)) in nn) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 16)):
            ux = nn.get(xa_air_v_op_arg1(nth(0, as_)))
            k = xa_air_v_op_arg1(nth(1, as_))
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, (
                map_put(nn, d, al_wrap((al_wrap((al_wrap((ux - 1)) << (k & 63))) + 1)))
                if ((ux > 0) and (ux <= (576460752303423488 >> (k & 63))))
                else nn
            ), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.and") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2)):
            m0 = (xa_air_v_op_arg1(nth(1, as_)) if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 1073741824)) else (xa_air_v_op_arg1(nth(0, as_)) if (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_)))) and
                (xa_air_v_op_arg1(nth(0, as_)) >= 0) and
                (xa_air_v_op_arg1(nth(0, as_)) <= 1073741824)) else -1))
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, (map_put(nn, d, al_wrap((m0 + 1))) if (m0 >= 0) else nn), tr_m, cons(ins, acc), chg)
        elif ((not (d is None)) and
            al_equal(op, "l.select") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 3)):
            ua = xa_air_r13nn_op_ub(nth(1, as_), nn)
            ub = xa_air_r13nn_op_ub(nth(2, as_), nn)
            if ((not (ua is None)) and (not (ub is None))):
                u1 = ((ua if (ua > ub) else ub) if ((ua > 0) and (ub > 0)) else 0)
                return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, map_put(nn, d, u1), tr_m, cons(ins, acc), chg)
            else:
                return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ins, acc), chg)
        else:
            return xa_air_r13nn_step_iv(iv, al_wrap((i + 1)), n, vt, nn, tr_m, cons(ins, acc), chg)

# local
def xa_air_r13nn_rpo(rpo, blks: list[Any], vt, idom, pc, it, cmp_m, vlen_m, nn_out, tr_out, ed, chg):
    if (rpo is None):
        return [ed, chg, nn_out]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        p = (-1 if al_num_eq(b, 0) else xa_air_r13_idom_get(idom, b))
        it_p = al_bool((bnm in it))
        nn0 = (
            {}
            if (al_truthy(it_p) or (b <= 0) or (p is None) or (p < 0))
            else al_or(nn_out.get(p), lambda: {})
        )
        tr0 = (
            {}
            if (al_truthy(it_p) or (b <= 0) or (p is None) or (p < 0))
            else al_or(tr_out.get(p), lambda: {})
        )
        nn1 = (
            xa_air_r13nn_edge_add(p, bnm, blks, vt, cmp_m, vlen_m, nn0)
            if ((not al_truthy(it_p)) and
                (b > 0) and
                (not (p is None)) and
                (p >= 0) and
                al_equal(pc.get(b), 1))
            else nn0
        )
        iv = xa_air_blk_insts(blk)
        st = xa_air_r13nn_step_iv(iv, 0, al_len(iv), vt, nn1, tr0, None, None)
        bchg = nth(3, st)
        ed1 = (
            map_put(ed, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, st),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else ed
        )
        return xa_air_r13nn_rpo(tail(rpo), blks, vt, idom, pc, it, cmp_m, vlen_m, map_put(nn_out, b, nth(1, st)), map_put(tr_out, b, nth(2, st)), ed1, (chg if al_truthy(chg) else bchg))

# local
def xa_air_r13bp_param_idx(ps, nm: str, idx: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return idx
    else:
        return xa_air_r13bp_param_idx(tail(ps), nm, al_wrap((idx + 1)))

# local
def xa_air_r13bp_match_hdr(blks: list[Any], h: int, nb: int, bi, pc, uc_m, it):
    blk = al_vec_ref(blks, h)
    hnm = str(xa_air_blk_name(blk))
    ats = xa_air_blk_attrs(blk)
    ps = xa_air_blk_params(blk)
    iv = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    if ((h <= 0) or
        (ps is None) or
        (not al_num_eq(al_len(iv), 1)) or
        (tm is None) or
        (hnm in it) or
        al_truthy(xa_air_v_has_attr_p(ats, "cold")) or
        al_truthy(xa_air_v_has_attr_p(ats, "pwf-cold")) or
        al_truthy(xa_air_v_has_attr_p(ats, "handler")) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not al_num_eq(xa_list_len(xa_air_term_args(tm)), 3))):
        return None
    else:
        ins = iv[0]
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        cd = xa_air_r4_one_dst(ins)
        tas = xa_air_term_args(tm)
        c0 = nth(0, tas)
        rt = nth(1, tas)
        rf = nth(2, tas)
        if ((cd is None) or
            (not (xa_air_inst_facts(ins) is None)) or
            (not al_equal(uc_m.get(cd), 1)) or
            (not al_eq(xa_air_v_op_tag(c0), sym("var"))) or
            (not al_equal(xa_air_v_op_arg1(c0), cd)) or
            (not al_eq(xa_air_v_op_tag(rt), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(rf), sym("blk-ref"))) or
            (not (xa_air_v_op_arg2(rt) is None)) or
            (not (xa_air_v_op_arg2(rf) is None)) or
            (not al_num_eq(xa_list_len(as_), 2)) or
            (not al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) or
            (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))):
            return None
        else:
            pidx = xa_air_r13bp_param_idx(ps, xa_air_v_op_arg1(nth(0, as_)), 0)
            kv = xa_air_v_op_arg1(nth(1, as_))
            tb = bi.get(str(xa_air_v_op_arg1(rt)))
            fb = bi.get(str(xa_air_v_op_arg1(rf)))
            if ((pidx < 0) or
                (not al_equal(str(xa_air_v_param_type(nth(pidx, ps))), "i64")) or
                (tb is None) or
                (fb is None) or
                (tb <= 0) or
                (fb <= 0) or
                al_num_eq(tb, fb) or
                al_num_eq(tb, h) or
                al_num_eq(fb, h)):
                return None
            else:
                spec = ([sym("nn"), fb, None, 0] if (al_equal(op, "l.eq") and (kv < 0)) else ([sym("nn"), tb, True, 0] if (al_equal(op, "l.ne") and (kv < 0)) else ([sym("ult"), tb, True, kv] if (al_equal(op, "l.ult") and (kv > 0) and (kv <= 576460752303423488)) else None)))
                if (spec is None):
                    return None
                else:
                    bb = nth(1, spec)
                    ob = (fb if al_truthy(nth(2, spec)) else tb)
                    bblk = al_vec_ref(blks, bb)
                    bbnm = str(xa_air_blk_name(bblk))
                    bats = xa_air_blk_attrs(bblk)
                    if (al_equal(pc.get(bb), 1) and
                        (not (bbnm in it)) and
                        (xa_air_blk_params(bblk) is None) and
                        (not al_truthy(xa_air_v_has_attr_p(bats, "handler"))) and
                        (not al_truthy(xa_air_v_has_attr_p(bats, "cold"))) and
                        (not al_truthy(xa_air_v_has_attr_p(bats, "pwf-cold")))):
                        return [h, bb, nth(0, spec), nth(2, spec), nth(3, spec), pidx, ob]
                    else:
                        return None

# local
def xa_air_r13bp_edge_ok_p(arg, kind, lim: int, nn):
    ub = xa_air_r13nn_op_ub(arg, nn)
    if (ub is None):
        return None
    elif al_eq(kind, sym("nn")):
        return True
    else:
        return (al_bool((ub > 0)) and al_bool((ub <= lim)))

# Only collect loop-backedge predecessors `p` strictly dominated by `h` so `h` stays reachable and dominating.
# local
def xa_air_r13bp_collect_preds(blks: list[Any], p: int, nb: int, h: int, hnm: str, np: int, pidx: int, kind, lim: int, idom, nn_out, acc):
    if (p >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blks, p)
        tm = xa_air_blk_term(blk)
        if ((not al_num_eq(p, h)) and
            al_truthy(xa_air_r13_dom_p(idom, h, p, nb)) and
            (not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "jump") and
            al_num_eq(xa_list_len(xa_air_term_args(tm)), 1) and
            al_truthy((
                lambda ref:
                    (
                        (
                            (
                                xa_air_r13bp_edge_ok_p(nth(pidx, xa_air_v_op_arg2(ref)), kind, lim, al_or(nn_out.get(p), lambda: {}))
                                if al_num_eq(xa_list_len(xa_air_v_op_arg2(ref)), np)
                                else None
                            )
                            if al_equal(str(xa_air_v_op_arg1(ref)), hnm)
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(ref), sym("blk-ref"))
                        else None
                    )
            )(head(xa_air_term_args(tm))))):
            return xa_air_r13bp_collect_preds(blks, al_wrap((p + 1)), nb, h, hnm, np, pidx, kind, lim, idom, nn_out, cons(p, acc))
        else:
            return xa_air_r13bp_collect_preds(blks, al_wrap((p + 1)), nb, h, hnm, np, pidx, kind, lim, idom, nn_out, acc)

# Verify every use of `pnm` outside `h` is either dominated by `bb` (so renamed to `bb`'s fresh param) or dominated
# by `ob` when `pc[ob] == 1` (sole pred `h`): since `ob` dominates `k` in the original CFG, no path from `bb` can
# reach `k` without visiting `ob`, and `pc[ob] == 1` forces every visit to `ob` through `h` (binding fresh `h` params).
# local
def xa_air_r13bp_var_uses_ok_p(blks: list[Any], k: int, nb: int, h: int, bb: int, ob: int, ob_sp_p, pnm: str, idom):
    if (k >= nb):
        return True
    elif al_num_eq(k, h):
        return xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    elif (not al_truthy(xa_air_r13_blk_uses_var_p(al_vec_ref(blks, k), pnm))):
        return xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    elif (al_truthy(xa_air_r13_dom_p(idom, bb, k, nb)) or
        (al_truthy(ob_sp_p) and al_truthy(xa_air_r13_dom_p(idom, ob, k, nb)))):
        return xa_air_r13bp_var_uses_ok_p(blks, al_wrap((k + 1)), nb, h, bb, ob, ob_sp_p, pnm, idom)
    else:
        return None

# local
def xa_air_r13bp_ps_uses_ok_p(ps, blks: list[Any], nb: int, h: int, bb: int, ob: int, ob_sp_p, idom):
    if (ps is None):
        return True
    elif al_truthy(xa_air_r13bp_var_uses_ok_p(blks, 0, nb, h, bb, ob, ob_sp_p, xa_air_v_param_name(head(ps)), idom)):
        return xa_air_r13bp_ps_uses_ok_p(tail(ps), blks, nb, h, bb, ob, ob_sp_p, idom)
    else:
        return None

# local
def xa_air_r13bp_mk_ps(ps, idx: int, vt, tk, nps, sub_m, vops):
    if (ps is None):
        return [reverse(nps), sub_m, reverse(vops)]
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        nnm = xa_air_opt_loop_fresh_blk("_r13bp_", (str(idx) + "_"), 0, vt, tk)
        np = (
            [nnm, xa_air_v_param_type(p), nth(2, p)]
            if (xa_list_len(p) >= 3)
            else [nnm, xa_air_v_param_type(p)]
        )
        return xa_air_r13bp_mk_ps(tail(ps), al_wrap((idx + 1)), vt, map_put(tk, nnm, True), cons(np, nps), map_put(sub_m, pnm, [sym("var"), nnm]), cons([sym("var"), pnm], vops))

# local
def xa_air_r13bp_dom_sub_blks(blks: list[Any], b: int, nb: int, bb: int, idom, sub_m, ed):
    if (b >= nb):
        return ed
    elif (not al_truthy(xa_air_r13_dom_p(idom, bb, b, nb))):
        return xa_air_r13bp_dom_sub_blks(blks, al_wrap((b + 1)), nb, bb, idom, sub_m, ed)
    else:
        blk = (ed.get(b) if (b in ed) else al_vec_ref(blks, b))
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        niv = xa_air_r2rl_sub_insts(iv, sub_m)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r13bp_dom_sub_blks(blks, al_wrap((b + 1)), nb, bb, idom, sub_m, map_put(ed, b, xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk))))

# local
def xa_air_r13bp_rw_preds(preds, blks: list[Any], bbnm: str, ed):
    if (preds is None):
        return ed
    else:
        p = head(preds)
        blk = (ed.get(p) if (p in ed) else al_vec_ref(blks, p))
        tm = xa_air_blk_term(blk)
        args = xa_air_v_op_arg2(head(xa_air_term_args(tm)))
        ntm = xa_air_mk_term("jump", [[sym("blk-ref"), bbnm, args]], xa_air_term_src(tm), xa_air_term_attrs(tm))
        return xa_air_r13bp_rw_preds(tail(preds), blks, bbnm, map_put(ed, p, xa_air_mk_blk(
            p,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            ntm,
            xa_air_blk_attrs(blk)
        )))

# local
def xa_air_r13bp_find(blks: list[Any], h: int, nb: int, bi, pc, uc_m, it, idom, nn_out):
    if (h >= nb):
        return None
    else:
        hm = xa_air_r13bp_match_hdr(blks, h, nb, bi, pc, uc_m, it)
        if (hm is None):
            return xa_air_r13bp_find(blks, al_wrap((h + 1)), nb, bi, pc, uc_m, it, idom, nn_out)
        else:
            hblk = al_vec_ref(blks, h)
            hnm = str(xa_air_blk_name(hblk))
            hps = xa_air_blk_params(hblk)
            np = xa_list_len(hps)
            bb = nth(1, hm)
            ob = nth(6, hm)
            ob_sp_p = al_equal(pc.get(ob), 1)
            preds = (
                xa_air_r13bp_collect_preds(blks, 0, nb, h, hnm, np, nth(5, hm), nth(2, hm), nth(4, hm), idom, nn_out, None)
                if al_truthy(xa_air_r13bp_ps_uses_ok_p(hps, blks, nb, h, bb, ob, ob_sp_p, idom))
                else None
            )
            if (preds is None):
                return xa_air_r13bp_find(blks, al_wrap((h + 1)), nb, bi, pc, uc_m, it, idom, nn_out)
            else:
                return cons(hm, preds)

# local
def xa_air_r13bp_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        f0 = xa_air_opt_l_cfg_dce(fn)
        blks = xa_air_fn_blocks(f0)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(f0)
            vt = xa_air_fn_valtbl(f0)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                if (al_len(it) > 0):
                    return fn
                else:
                    pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                    uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
                    vlen_m = xa_air_r13nn_vlen_blks(blks, 0, nb, vt, {})
                    cmp_m = xa_air_r13nn_cmp_blks(blks, 0, nb, {})
                    r0 = xa_air_r13nn_rpo(rpo, blks, vt, idom, pc, it, cmp_m, vlen_m, {}, {}, {}, None)
                    nn_out = nth(2, r0)
                    if al_truthy(nth(1, r0)):
                        return xa_air_r13bp_rounds(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f0, xa_air_r2_apply_edits(blks, 0, nb, nth(0, r0), None))), al_wrap((rem - 1)))
                    else:
                        hit = xa_air_r13bp_find(blks, 1, nb, bi, pc, uc_m, it, idom, nn_out)
                        if (hit is None):
                            return fn
                        else:
                            hm = head(hit)
                            preds = tail(hit)
                            h = nth(0, hm)
                            bb = nth(1, hm)
                            is_t = nth(3, hm)
                            hblk = al_vec_ref(blks, h)
                            bblk = al_vec_ref(blks, bb)
                            bbnm = str(xa_air_blk_name(bblk))
                            hps = xa_air_blk_params(hblk)
                            pr = xa_air_r13bp_mk_ps(hps, 0, vt, {}, None, {}, None)
                            nps = nth(0, pr)
                            sub_m = nth(1, pr)
                            vops = nth(2, pr)
                            if (not al_truthy(xa_air_r2u_facts_clean_p(f0, blks, sub_m))):
                                return fn
                            else:
                                htm = xa_air_blk_term(hblk)
                                htas = xa_air_term_args(htm)
                                bref = [sym("blk-ref"), bbnm, vops]
                                nhtas = ([nth(0, htas), bref, nth(2, htas)] if al_truthy(is_t) else [nth(0, htas), nth(1, htas), bref])
                                nhtm = xa_air_mk_term("br", nhtas, xa_air_term_src(htm), xa_air_term_attrs(htm))
                                nhblk = xa_air_mk_blk(h, xa_air_blk_name(hblk), hps, xa_air_blk_insts(hblk), nhtm, xa_air_blk_attrs(hblk))
                                bats0 = xa_air_blk_attrs(bblk)
                                bats1 = (
                                    cons("loop-header", bats0)
                                    if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(hblk), "loop-header")) and
                                        (not al_truthy(xa_air_v_has_attr_p(bats0, "loop-header"))))
                                    else bats0
                                )
                                nbblk0 = xa_air_mk_blk(bb, xa_air_blk_name(bblk), nps, xa_air_blk_insts(bblk), xa_air_blk_term(bblk), bats1)
                                ed0 = map_put(map_put({}, h, nhblk), bb, nbblk0)
                                ed1 = xa_air_r13bp_rw_preds(preds, blks, bbnm, ed0)
                                ed2 = xa_air_r13bp_dom_sub_blks(blks, 0, nb, bb, idom, sub_m, ed1)
                                b1 = xa_air_r2_apply_edits(blks, 0, nb, ed2, None)
                                return xa_air_r13bp_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(f0, b1)), al_wrap((rem - 1)))

def xa_air_opt_r13_nonneg_ne_neg_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r13bp_rounds(fn, 4)

def xa_air_opt_r13_nonneg_ne_neg_text(src: str):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        f = head(xa_air_mod_funcs(m))
        f1 = xa_air_opt_r13_nonneg_ne_neg_fn(f)
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [f1], xa_air_mod_attrs(m)))

# local
def xa_air_r14du_has_fix_p(fs):
    if (fs is None):
        return None
    elif ((not pairp(head(fs))) and al_equal(str(head(fs)), "fix")):
        return True
    else:
        return xa_air_r14du_has_fix_p(tail(fs))

# local
def xa_air_r14du_m8_op_p(op, m8_m):
    tg = xa_air_v_op_tag(op)
    return (
        True
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(op) in m8_m))
        else (
            (
                al_bool(al_num_eq((xa_air_v_op_arg1(op) & 7), 0))
                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))
                else None
            )
            if al_eq(tg, sym("imm-i"))
            else None
        )
    )

# local
def xa_air_r14du_lim_ok_p(op, vlen_m):
    tg = xa_air_v_op_tag(op)
    return (
        True
        if (al_eq(tg, sym("var")) and (xa_air_v_op_arg1(op) in vlen_m))
        else (
            (
                (al_bool((xa_air_v_op_arg1(op) >= 0)) and al_bool((xa_air_v_op_arg1(op) <= 72057594037927936)))
                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))
                else None
            )
            if al_eq(tg, sym("imm-i"))
            else None
        )
    )

# local
def xa_air_r14du_scan_iv(iv: list[Any], i: int, n: int, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m):
    if (i >= n):
        return [m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m]
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        dty = ("" if (d is None) else str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
        if (d is None):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        elif (al_equal(op, "l.val.bits") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_truthy(xa_air_r14du_has_fix_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(0, as_)), vt)))):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, map_put(m8_m, d, True), vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        elif (al_equal(op, "l.shl") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 3) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 63)):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, map_put(m8_m, d, True), vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2)):
            a0 = nth(0, as_)
            a1 = nth(1, as_)
            m81 = (
                map_put(m8_m, d, True)
                if (al_truthy(xa_air_r14du_m8_op_p(a0, m8_m)) and al_truthy(xa_air_r14du_m8_op_p(a1, m8_m)))
                else m8_m
            )
            sub1 = (
                map_put(sub_m, d, cons(xa_air_v_op_arg1(a0), xa_air_v_op_arg1(a1)))
                if (al_equal(op, "l.sub") and
                    al_eq(xa_air_v_op_tag(a0), sym("var")) and
                    (xa_air_v_op_arg1(a0) in vlen_m) and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                    (xa_air_v_op_arg1(a1) >= 0) and
                    (xa_air_v_op_arg1(a1) <= 1048576))
                else sub_m
            )
            a81 = (
                (map_put(add8_m, d, [xa_air_v_op_arg1(a0), (xa_air_v_op_arg1(a1) >> 3)]) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                    (xa_air_v_op_arg1(a0) in m8_m) and
                    al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1))) and
                    (xa_air_v_op_arg1(a1) >= 0) and
                    (xa_air_v_op_arg1(a1) <= 8388608) and
                    al_num_eq((xa_air_v_op_arg1(a1) & 7), 0)) else (map_put(add8_m, d, [xa_air_v_op_arg1(a1), (xa_air_v_op_arg1(a0) >> 3)]) if (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                    (xa_air_v_op_arg1(a1) in m8_m) and
                    al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
                    (xa_air_v_op_arg1(a0) >= 0) and
                    (xa_air_v_op_arg1(a0) <= 8388608) and
                    al_num_eq((xa_air_v_op_arg1(a0) & 7), 0)) else add8_m))
                if al_equal(op, "l.add")
                else add8_m
            )
            al1 = (
                (map_put(addl_m, d, [xa_air_v_op_arg1(a0), a1]) if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                    (xa_air_v_op_arg1(a0) in sar3_m) and
                    al_truthy(xa_air_r14du_lim_ok_p(a1, vlen_m))) else (map_put(addl_m, d, [xa_air_v_op_arg1(a1), a0]) if (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                    (xa_air_v_op_arg1(a1) in sar3_m) and
                    al_truthy(xa_air_r14du_lim_ok_p(a0, vlen_m))) else addl_m))
                if al_equal(op, "l.add")
                else addl_m
            )
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m81, vlen_m, uge_m, sub1, sar3_m, ult_m, a81, al1, ult2_m)
        elif (al_equal(op, "l.uge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in vlen_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, map_put(uge_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        elif (al_equal(op, "l.select") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in uge_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in sub_m) and
            al_equal(uge_m.get(xa_air_v_op_arg1(nth(0, as_))), sub_m.get(xa_air_v_op_arg1(nth(1, as_)))) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 0)):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, map_put(vlen_m, d, True), uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        elif (al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in m8_m) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, map_put(sar3_m, d, xa_air_v_op_arg1(nth(0, as_))), ult_m, add8_m, addl_m, ult2_m)
        elif (al_equal(op, "l.ult") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            a0nm = xa_air_v_op_arg1(nth(0, as_))
            o1 = nth(1, as_)
            u1 = (
                map_put(ult_m, d, [sar3_m.get(a0nm), a0nm, o1])
                if ((a0nm in sar3_m) and al_truthy(xa_air_r14du_lim_ok_p(o1, vlen_m)))
                else ult_m
            )
            al = addl_m.get(a0nm)
            u2 = (map_put(ult2_m, d, al) if ((not (al is None)) and al_equal(nth(1, al), o1)) else ult2_m)
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, u1, add8_m, addl_m, u2)
        else:
            return xa_air_r14du_scan_iv(iv, al_wrap((i + 1)), n, vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)

# local
def xa_air_r14du_scan_rpo(rpo, blks: list[Any], vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m):
    if (rpo is None):
        return [ult_m, add8_m, ult2_m]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)))
        r = xa_air_r14du_scan_iv(iv, 0, al_len(iv), vt, m8_m, vlen_m, uge_m, sub_m, sar3_m, ult_m, add8_m, addl_m, ult2_m)
        return xa_air_r14du_scan_rpo(tail(rpo), blks, vt, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r), nth(5, r), nth(6, r), nth(7, r), nth(8, r))

# Verify 2-pred negative-wrap diamond `p -> b` + `p -> neg -> b` proving `-L <= s < L <= 2^56` at `b`!
# local
def xa_air_r14du_neg_diamond_p(p: int, b: int, bnm: str, rf, blks: list[Any], bi, pc, ult2_m, snm: str, nop):
    nnm = str(xa_air_v_op_arg1(rf))
    neg = bi.get(nnm)
    if ((neg is None) or
        al_num_eq(neg, b) or
        al_num_eq(neg, p) or
        al_num_eq(b, p) or
        (not al_equal(pc.get(neg), 1)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "handler")) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, neg)), "handler"))):
        return None
    else:
        ntm = xa_air_blk_term(al_vec_ref(blks, neg))
        if ((ntm is None) or
            (not al_equal(str(xa_air_term_op(ntm)), "br")) or
            (not al_num_eq(xa_list_len(xa_air_term_args(ntm)), 3))):
            return None
        else:
            nas = xa_air_term_args(ntm)
            c2 = nth(0, nas)
            t2 = nth(1, nas)
            f2 = nth(2, nas)
            return (
                al_eq(xa_air_v_op_tag(c2), sym("var")) and
                (
                    al_eq(xa_air_v_op_tag(t2), sym("blk-ref")) and
                    (
                        al_eq(xa_air_v_op_tag(f2), sym("blk-ref")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(t2)), bnm) and
                            (
                                al_bool((not al_equal(str(xa_air_v_op_arg1(f2)), bnm))) and
                                al_equal(ult2_m.get(xa_air_v_op_arg1(c2)), [snm, nop])
                            )
                        )
                    )
                )
            )

# local
def xa_air_r14du_add_dom(dm, xnm: str, snm: str, add8_m):
    d1 = map_put(dm, xnm, cons(snm, 0))
    ent = add8_m.get(xnm)
    if ((ent is None) or (nth(0, ent) in d1)):
        return d1
    else:
        return map_put(d1, nth(0, ent), cons(snm, nth(1, ent)))

# local
def xa_air_r14du_rw_iv(iv: list[Any], i: int, n: int, vt, nn_m, bd_m, add8_m, frefs, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        dty = ("" if (d is None) else str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
        clean = (
            al_bool((not (d is None))) and
            (
                al_bool((xa_air_inst_facts(ins) is None)) and
                (al_bool((xa_air_inst_attrs(ins) is None)) and al_bool((not (d in frefs))))
            )
        )
        if (al_truthy(clean) and
            al_equal(op, "l.sar") and
            al_equal(dty, "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy((
                lambda ent:
                    (al_bool((not (ent is None))) and al_bool((nth(0, ent) in bd_m)))
            )(add8_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
            ent = add8_m.get(xa_air_v_op_arg1(nth(0, as_)))
            pr = bd_m.get(nth(0, ent))
            s = head(pr)
            dk = al_wrap((nth(1, ent) - tail(pr)))
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                [[sym("var"), s], [sym("imm-i"), dk]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ni, acc), True)
        elif (al_truthy(clean) and
            al_equal(op, "l.ge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), vt)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 0) and
            al_truthy((
                lambda a:
                    (
                        lambda p0:
                            (
                                lambda ent:
                                    (
                                        True
                                        if ((not (p0 is None)) and al_num_eq(tail(p0), 0))
                                        else (
                                            (
                                                lambda px:
                                                    (al_bool((not (px is None))) and al_bool((nth(1, ent) >= tail(px))))
                                            )(nn_m.get(nth(0, ent)))
                                            if (not (ent is None))
                                            else None
                                        )
                                    )
                            )(add8_m.get(a))
                    )(nn_m.get(a))
            )(xa_air_v_op_arg1(nth(0, as_))))):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ni, acc), True)
        else:
            return xa_air_r14du_rw_iv(iv, al_wrap((i + 1)), n, vt, nn_m, bd_m, add8_m, frefs, cons(ins, acc), chg)

# local
def xa_air_r14du_walk_rpo(rpo, blks: list[Any], bi, idom, pc, vt, ult_m, ult2_m, add8_m, frefs, nn_ms, bd_ms, edits, chg):
    if (rpo is None):
        return cons(edits, chg)
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        p = (-1 if al_num_eq(b, 0) else xa_air_r13_idom_get(idom, b))
        nn0 = (
            {}
            if (al_num_eq(b, 0) or (p is None) or (p < 0))
            else (lambda m: ({} if (m is None) else m))(nn_ms.get(p))
        )
        bd0 = (
            {}
            if (al_num_eq(b, 0) or (p is None) or (p < 0))
            else (lambda m: ({} if (m is None) else m))(bd_ms.get(p))
        )
        pbv = pc.get(b)
        ptm = (
            xa_air_blk_term(al_vec_ref(blks, p))
            if ((b > 0) and (not (p is None)) and (p >= 0) and (al_equal(pbv, 1) or al_equal(pbv, 2)))
            else None
        )
        hit = (
            ult_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm))))
            if ((not (ptm is None)) and
                al_equal(str(xa_air_term_op(ptm)), "br") and
                al_num_eq(xa_list_len(xa_air_term_args(ptm)), 3) and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) and
                al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))), bnm) and
                (not al_equal(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))), bnm)))
            else None
        )
        nn1 = (
            xa_air_r14du_add_dom(nn0, nth(0, hit), nth(1, hit), add8_m)
            if ((not (hit is None)) and
                al_equal(pbv, 1) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
            else nn0
        )
        bd1 = (xa_air_r14du_add_dom(bd0, nth(0, hit), nth(1, hit), add8_m) if ((not (hit is None)) and
            al_equal(pbv, 1) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) else (xa_air_r14du_add_dom(bd0, nth(0, hit), nth(1, hit), add8_m) if ((not (hit is None)) and
            al_equal(pbv, 2) and
            al_truthy(xa_air_r14du_neg_diamond_p(p, b, bnm, nth(2, xa_air_term_args(ptm)), blks, bi, pc, ult2_m, nth(1, hit), nth(2, hit)))) else bd0))
        iv = xa_air_blk_insts(blk)
        rr = (
            cons(iv, None)
            if (al_num_eq(al_len(nn1), 0) and al_num_eq(al_len(bd1), 0))
            else xa_air_r14du_rw_iv(iv, 0, al_len(iv), vt, nn1, bd1, add8_m, frefs, None, None)
        )
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(rr),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(tail(rr))
            else edits
        )
        return xa_air_r14du_walk_rpo(tail(rpo), blks, bi, idom, pc, vt, ult_m, ult2_m, add8_m, frefs, map_put(nn_ms, b, nn1), map_put(bd_ms, b, bd1), ed1, (chg if al_truthy(chg) else tail(rr)))

def xa_air_opt_r14_dom_untag_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 2) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                if (al_len(it) > 0):
                    return fn
                else:
                    vl0 = xa_air_r13nn_vlen_blks(blks, 0, nb, vt, {})
                    sc = xa_air_r14du_scan_rpo(rpo, blks, vt, {}, vl0, {}, {}, {}, {}, {}, {}, {})
                    ult_m = nth(0, sc)
                    add8_m = nth(1, sc)
                    ult2_m = nth(2, sc)
                    if al_num_eq(al_len(ult_m), 0):
                        return fn
                    else:
                        pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                        frefs = xa_air_uiv_fact_refs(fn, blks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
                        wr = xa_air_r14du_walk_rpo(rpo, blks, bi, idom, pc, vt, ult_m, ult2_m, add8_m, frefs, {}, {}, {}, None)
                        if (not al_truthy(tail(wr))):
                            return fn
                        else:
                            return xa_air_opt_l_cfg_dce(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_r2_apply_edits(blks, 0, nb, head(wr), None))))

# Direct AIR-L text harness for R14-2 soundness unit tests.
def xa_air_opt_r14_dom_untag_text(src: str):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        f = head(xa_air_mod_funcs(m))
        f1 = xa_air_opt_r14_dom_untag_fn(f)
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [f1], xa_air_mod_attrs(m)))

# Direct AIR-L text harness for R13-1/R15-A scale-guard soundness unit tests.
def xa_air_opt_r13_scale_guard_text(src: str):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        f = head(xa_air_mod_funcs(m))
        f1 = xa_air_opt_r13_scale_guard_fn(f)
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [f1], xa_air_mod_attrs(m)))

def xa_air_opt_r6_post_fn(fn):
    fdu0 = xa_air_opt_r14_dom_untag_fn(fn)
    fdu = (
        fn
        if al_eq(fdu0, fn)
        else (
            lambda u:
                xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, 16))))
        )(xa_air_opt_r5_untag_affine_fn(fdu0))
    )
    f0a = xa_air_opt_r12_unbox_fix_sel_fn(fdu)
    f0b = xa_air_opt_r12_unbox_nil_mparam_fn(f0a)
    f0 = xa_air_opt_r11_untag_cmp_fn(f0b)
    f1 = xa_air_opt_r10_unbox_fix_mparam_fn(f0)
    f2 = xa_air_opt_r9_untag_mparam_fn(f1)
    f3 = xa_air_opt_r9_tail_dup_fn(f2)
    f3b = xa_air_opt_r11_i32_sext_shl_fn(f3)
    f4 = xa_air_opt_r9_loadx_fast_fn(f3b)
    return f4

# Post-module-IPA final CFG cleanup (`R10-B2` hot `l.ult` threading + `R10-B1` ALU sinking ->
# `R11-1` untag-cmp -> `R13-1` scale-guard -> `R13-2` nonneg-ne-neg + loop-header guard bypass):
# runs strictly AFTER `xa-air-r6m-rounds` so length-preservation proofs on single-pred store guards stay intact!
def xa_air_opt_r10_post_mod_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        f1 = xa_air_opt_r10_sink_edge_alu_fn(xa_air_opt_r10_thread_hot_ult_fn(fn))
        f1b = xa_air_opt_r11_untag_cmp_fn(f1)
        f2 = xa_air_opt_r13_scale_guard_fn(f1b)
        f3 = xa_air_opt_r17_post_mod_fn(xa_air_opt_r13_nonneg_ne_neg_fn(f2))
        return xa_air_opt_r10_post_mod_fns(tail(fns), cons(f3, acc))

# Post-`r4-unbox-fix-param` cleanup: re-run `untag-affine` + `i32-sar3` + `win-guard` on unboxed functions!
def xa_air_opt_r6_post_r4uf_fn(fn):
    u = xa_air_opt_r5_untag_affine_fn(fn)
    if al_eq(u, fn):
        return fn
    else:
        return xa_air_opt_l_cfg_dce(xa_air_opt_r3_win_guard_fn(xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(u, 16))))

# Apply `xa-air-opt-r6-post-fn` to each function in `fns` (used by `xa-air-opt-r6-post-air-str`).
# local
def xa_air_opt_r6_post_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r6_post_fns(tail(fns), cons(xa_air_opt_r6_post_fn(head(fns)), acc))

# Parse an AIR-L module string, run `xa-air-opt-r6-post-fn` on every function, and return the printed AIR-L text.
def xa_air_opt_r6_post_air_str(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return ("ERR:" + str(tail(pr)))
    else:
        m = tail(pr)
        fns1 = xa_air_opt_r6_post_fns(xa_air_mod_funcs(m), None)
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)))

# Parse an AIR-L module string, run `xa-air-opt-r10-post-mod-fns` on its functions, and return the printed AIR-L text.
def xa_air_opt_r10_post_air_str(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return ("ERR:" + str(tail(pr)))
    else:
        m = tail(pr)
        fns1 = xa_air_opt_r10_post_mod_fns(xa_air_mod_funcs(m), None)
        return xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), fns1, xa_air_mod_attrs(m)))

