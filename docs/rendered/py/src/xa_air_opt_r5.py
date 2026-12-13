# [Alien pure view (python) | 135 fns, 0 structs | 0 effectful]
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

# Transitive operand lookup in `sub-m` (prevents multi-hop chains to deleted SSA defs).
# local
def xa_air_r5_resolve_sub(op, sub_m, fuel: int):
    if ((fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return op
    else:
        v = xa_air_v_op_arg1(op)
        if (v in sub_m):
            return xa_air_r5_resolve_sub(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        else:
            return op

# Apply `sub-m` across all instructions and terminators of `blocks`.
# local
def xa_air_r5_sub_blks(blocks: list[Any], b: int, nb: int, sub_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sub_m)
        tm1 = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_opt_subst_ops(xa_air_term_args(tm), sub_m, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r5_sub_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))

# local
def xa_air_r5ca_scan_iv(vt, iv: list[Any], i: int, n: int, sx_m, tr_m, ac_m):
    if (i >= n):
        return [sx_m, tr_m, ac_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (d is None):
            return xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx_m, tr_m, ac_m)
        else:
            sx1 = (
                map_put(sx_m, d, xa_air_v_op_arg1(nth(1, as_)))
                if (al_equal(op, "l.sext") and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32"))
                else sx_m
            )
            tr1 = (
                map_put(tr_m, d, xa_air_v_op_arg1(nth(1, as_)))
                if (al_equal(op, "l.trunc") and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i64"))
                else tr_m
            )
            ac1 = (
                (
                    lambda p0, p1:
                        (map_put(ac_m, d, cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1))) if (al_eq(xa_air_v_op_tag(p0), sym("var")) and
                            al_eq(xa_air_v_op_tag(p1), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) and
                            (xa_air_v_op_arg1(p1) >= -262144) and
                            (xa_air_v_op_arg1(p1) <= 262144)) else (map_put(ac_m, d, cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0))) if (al_eq(xa_air_v_op_tag(p1), sym("var")) and
                            al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) and
                            (xa_air_v_op_arg1(p0) >= -262144) and
                            (xa_air_v_op_arg1(p0) <= 262144)) else ac_m))
                )(nth(0, as_), nth(1, as_))
                if (al_equal(op, "l.add") and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64"))
                else ac_m
            )
            return xa_air_r5ca_scan_iv(vt, iv, al_wrap((i + 1)), n, sx1, tr1, ac1)

# local
def xa_air_r5ca_scan_rpo(rpo, blocks: list[Any], vt, sx_m, tr_m, ac_m):
    if (rpo is None):
        return [sx_m, tr_m, ac_m]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        r = xa_air_r5ca_scan_iv(vt, iv, 0, al_len(iv), sx_m, tr_m, ac_m)
        return xa_air_r5ca_scan_rpo(tail(rpo), blocks, vt, nth(0, r), nth(1, r), nth(2, r))

# Count uses of every SSA var across `blocks`.
# local
def xa_air_r5_uc_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        m1 = xa_air_r5_uc_iv(iv, 0, al_len(iv), m)
        m2 = (m1 if (tm is None) else xa_air_r4sc_count_ops(xa_air_term_args(tm), m1))
        return xa_air_r5_uc_blks(blks, al_wrap((b + 1)), nb, m2)

# local
def xa_air_r5_uc_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        return xa_air_r5_uc_iv(iv, al_wrap((i + 1)), n, xa_air_r4sc_count_ops(xa_air_inst_args(al_vec_ref(iv, i)), m))

# Reverse-unfold `(l.storex ty b s 4 (11+4*C) v)` -> `(l.storex ty b a 4 11 v)` when `a = (l.add s (i C))`
# dominates and `s` has ONLY 2 uses (`a` and this `l.storex`), killing `s` at `a` so `add $C` runs in-place!
# local
def xa_air_r5ca_addc_by_base(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
            p0 = nth(0, as_)
            p1 = nth(1, as_)
            if (al_eq(xa_air_v_op_tag(p0), sym("var")) and
                al_eq(xa_air_v_op_tag(p1), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) and
                (xa_air_v_op_arg1(p1) > 0) and
                (xa_air_v_op_arg1(p1) <= 1024)):
                return xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, map_put(m, (xa_air_v_op_arg1(p0) + ":" + str(xa_air_v_op_arg1(p1))), cons(d, xa_air_v_op_arg1(p0))))
            elif (al_eq(xa_air_v_op_tag(p1), sym("var")) and
                al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) and
                (xa_air_v_op_arg1(p0) > 0) and
                (xa_air_v_op_arg1(p0) <= 1024)):
                return xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, map_put(m, (xa_air_v_op_arg1(p1) + ":" + str(xa_air_v_op_arg1(p0))), cons(d, xa_air_v_op_arg1(p1))))
            else:
                return xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, m)
        else:
            return xa_air_r5ca_addc_by_base(iv, al_wrap((i + 1)), n, m)

# local
def xa_air_r5ca_def_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ca_def_blks(blks, al_wrap((b + 1)), nb, xa_air_r5ca_db_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), b, m))

# local
def xa_air_r5ca_db_iv(iv: list[Any], i: int, n: int, b: int, m):
    if (i >= n):
        return m
    else:
        d = xa_air_r4_one_dst(al_vec_ref(iv, i))
        return xa_air_r5ca_db_iv(iv, al_wrap((i + 1)), n, b, (m if (d is None) else map_put(m, d, b)))

# local
def xa_air_r5ca_scan_addb(rpo, blks: list[Any], m):
    if (rpo is None):
        return m
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, head(rpo)))
        return xa_air_r5ca_scan_addb(tail(rpo), blks, xa_air_r5ca_addc_by_base(iv, 0, al_len(iv), m))

# Rewrite block `iv` in RPO:
#  (1) `d = l.trunc i32 (l.sext i64 x32)` -> sub `d -> x32`
#  (2) `d = l.sext i64 (l.trunc i32 (l.sext i64 x32))` -> sub `d -> sext`
#  (3) `l.loadx / l.storex ty b (l.add base c) scale off` -> `base, off + scale*c` ONLY when `uc[idx] == 1`
#  (4) `l.storex i32 b s 4 (11 + 4*c) v` -> `l.storex i32 b a 4 11 v` when dominating `a = (l.add s c)` exists and `uc[s] == 2`!
# local
def xa_air_r5ca_rw_iv(iv: list[Any], i: int, n: int, b: int, idom, nb: int, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(op, "l.trunc") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in sx_m)):
            rep = xa_air_r5_resolve_sub([sym("var"), sx_m.get(xa_air_v_op_arg1(nth(1, as_)))], sub_m, 16)
            return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, True)
        elif (al_equal(op, "l.sext") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in tr_m) and
            (tr_m.get(xa_air_v_op_arg1(nth(1, as_))) in sx_m)):
            rep = xa_air_r5_resolve_sub([sym("var"), tr_m.get(xa_air_v_op_arg1(nth(1, as_)))], sub_m, 16)
            return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, map_put(sub_m, d, rep), acc, True)
        elif (al_equal(op, "l.storex") and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 6) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_equal(uc_m.get(xa_air_v_op_arg1(nth(2, as_))), 2) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))) and
            (xa_air_v_op_arg1(nth(4, as_)) > 11) and
            al_num_eq((al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)) & 3), 0) and
            al_truthy((
                lambda sv:
                    (
                        lambda c:
                            (
                                lambda hit:
                                    (
                                        (
                                            lambda adb:
                                                (
                                                    (xa_air_r1_dom_p(adb, b, idom, nb) if (not al_num_eq(adb, b)) else None)
                                                    if (not (adb is None))
                                                    else None
                                                )
                                        )(db_m.get(head(hit)))
                                        if (not (hit is None))
                                        else None
                                    )
                            )(ab_m.get((sv + ":" + str(c))))
                    )(al_div(al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)), 4))
            )(xa_air_v_op_arg1(nth(2, as_))))):
            sv = xa_air_v_op_arg1(nth(2, as_))
            c = al_div(al_wrap((xa_air_v_op_arg1(nth(4, as_)) - 11)), 4)
            anm = head(ab_m.get((sv + ":" + str(c))))
            ni = xa_air_mk_inst(
                None,
                "l.storex",
                [nth(0, as_), nth(1, as_), [sym("var"), anm], nth(3, as_), [sym("imm-i"), 11], nth(5, as_)],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), True)
        elif ((al_equal(op, "l.loadx") or al_equal(op, "l.storex")) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_list_len(as_) >= 5) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(2, as_)) in ac_m) and
            al_equal(uc_m.get(xa_air_v_op_arg1(nth(2, as_))), 1) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, as_)))) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
            sc = xa_air_v_op_arg1(nth(3, as_))
            off = xa_air_v_op_arg1(nth(4, as_))
            pr = ac_m.get(xa_air_v_op_arg1(nth(2, as_)))
            c = tail(pr)
            sc_ok = (
                al_bool(al_num_eq(sc, 1)) or
                (al_bool(al_num_eq(sc, 2)) or (al_bool(al_num_eq(sc, 4)) or al_bool(al_num_eq(sc, 8))))
            )
            off2 = (
                al_wrap((off + al_wrap((sc * c))))
                if (al_truthy(sc_ok) and (off >= -1048576) and (off <= 1048576))
                else -1
            )
            if (al_truthy(sc_ok) and (off2 >= 11) and (off2 <= 1048576)):
                as1 = (
                    [nth(0, as_), nth(1, as_), [sym("var"), head(pr)], nth(3, as_), [sym("imm-i"), off2]]
                    if al_equal(op, "l.loadx")
                    else [nth(0, as_), nth(1, as_), [sym("var"), head(pr)], nth(3, as_), [sym("imm-i"), off2], nth(5, as_)]
                )
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    as1,
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ni, acc), True)
            else:
                return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)
        else:
            return xa_air_r5ca_rw_iv(iv, al_wrap((i + 1)), n, b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, cons(ins, acc), chg)

# local
def xa_air_r5ca_rpo_loop(rpo, blocks: list[Any], idom, nb: int, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, edits, chg):
    if (rpo is None):
        return [edits, sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r5ca_rw_iv(iv, 0, al_len(iv), b, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, sub_m, None, None)
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(2, r))
            else edits
        )
        return xa_air_r5ca_rpo_loop(tail(rpo), blocks, idom, nb, sx_m, tr_m, ac_m, ab_m, db_m, uc_m, nth(1, r), ed1, (chg if al_truthy(chg) else nth(2, r)))

def xa_air_opt_r5_cast_addr_fn(fn):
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
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                sc = xa_air_r5ca_scan_rpo(rpo, blks, vt, {}, {}, {})
                ab_m = xa_air_r5ca_scan_addb(rpo, blks, {})
                db_m = xa_air_r5ca_def_blks(blks, 0, nb, {})
                uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
                rw = xa_air_r5ca_rpo_loop(rpo, blks, idom, nb, nth(0, sc), nth(1, sc), nth(2, sc), ab_m, db_m, uc_m, {}, {}, None)
                if (not al_truthy(nth(2, rw))):
                    return fn
                else:
                    sub_m = nth(1, rw)
                    if ((al_len(sub_m) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m)))):
                        return fn
                    else:
                        b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, rw), None)
                        b2 = (b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r5_sub_blks(b1, 0, nb, sub_m, None))
                        return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2))

# True when param `p` carries `(fix)` and `(range lo hi)` with `|lo|, |hi| <= 2^45`.
# local
def xa_air_r5ua_ranged_fix_p(p):
    if ((not al_equal(str(xa_air_v_param_type(p)), "val")) or (xa_list_len(p) < 3)):
        return None
    else:
        return xa_air_r5ua_rf_facts(nth(2, p), None, None)

# local
def xa_air_r5ua_rf_facts(fs, hf, hr):
    if (fs is None):
        return (hr if al_truthy(hf) else None)
    elif al_equal(str(head(fs)), "fix"):
        return xa_air_r5ua_rf_facts(tail(fs), True, hr)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) >= -35184372088832) and
        (nth(2, head(fs)) <= 35184372088832)):
        return xa_air_r5ua_rf_facts(tail(fs), hf, True)
    else:
        return xa_air_r5ua_rf_facts(tail(fs), hf, hr)

# True when block `tbid`'s param `pnm` at index `pidx` is passed ONLY `init-var` or `pnm` itself on every edge into `tbid`!
# local
def xa_air_r5ua_param_alias_of(blks: list[Any], b: int, nb: int, tnm, pidx: int, pnm, init_var):
    if (b >= nb):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if ((tm is None) or
            al_truthy(xa_air_r5ua_ops_alias_p(xa_air_term_args(tm), tnm, pidx, pnm, init_var))):
            return xa_air_r5ua_param_alias_of(blks, al_wrap((b + 1)), nb, tnm, pidx, pnm, init_var)
        else:
            return None

# local
def xa_air_r5ua_ops_alias_p(ops, tnm, pidx: int, pnm, init_var):
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), tnm)):
            as_ = xa_air_v_op_arg2(a)
            if ((pidx < xa_list_len(as_)) and
                al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var")) and
                (al_equal(xa_air_v_op_arg1(nth(pidx, as_)), pnm) or
                    al_equal(xa_air_v_op_arg1(nth(pidx, as_)), init_var))):
                return xa_air_r5ua_ops_alias_p(tail(ops), tnm, pidx, pnm, init_var)
            else:
                return None
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5ua_ops_alias_p(cons(nth(2, a), tail(ops)), tnm, pidx, pnm, init_var)
        else:
            return xa_air_r5ua_ops_alias_p(tail(ops), tnm, pidx, pnm, init_var)

# Collect map `inv-rf`: `vnm -> entry-param-name` for every loop-invariant ranged-fix entry param AND every
# loop-header block param proven identical to a loop-invariant ranged-fix entry param!
# local
def xa_air_r5ua_collect_inv(blks: list[Any], nb: int, preds_m, it):
    b0 = blks[0]
    b0nm = str(xa_air_blk_name(b0))
    b0_np = al_bool((preds_m.get(0) is None))
    m0 = xa_air_r5ua_b0_inv(xa_air_blk_params(b0), 0, blks, nb, b0nm, b0_np, {})
    return xa_air_r5ua_lh_inv(blks, 1, nb, it, m0)

# local
def xa_air_r5ua_b0_inv(ps, idx: int, blks: list[Any], nb: int, b0nm, b0_np, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        m1 = (
            map_put(m, pnm, pnm)
            if (al_truthy(xa_air_r5ua_ranged_fix_p(p)) and
                (al_truthy(b0_np) or al_truthy(xa_air_r5ua_param_alias_of(blks, 0, nb, b0nm, idx, pnm, pnm))))
            else m
        )
        return xa_air_r5ua_b0_inv(tail(ps), al_wrap((idx + 1)), blks, nb, b0nm, b0_np, m1)

# local
def xa_air_r5ua_lh_inv(blks: list[Any], b: int, nb: int, it, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or (bnm in it)):
            return xa_air_r5ua_lh_inv(blks, al_wrap((b + 1)), nb, it, m)
        else:
            return xa_air_r5ua_lh_inv(blks, al_wrap((b + 1)), nb, it, xa_air_r5ua_lh_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, m))

# Check whether block param `pnm` at `pidx` of `bnm` has all incoming args either `pnm` or one `ep` in `m`.
# local
def xa_air_r5ua_find_ep(blks: list[Any], b: int, nb: int, bnm, pidx: int, pnm, m, found):
    if (b >= nb):
        return found
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r5ua_find_ep(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, m, found)
        else:
            r = xa_air_r5ua_fep_ops(xa_air_term_args(tm), bnm, pidx, pnm, m, found)
            if al_eq(r, sym("bad")):
                return sym("bad")
            else:
                return xa_air_r5ua_find_ep(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, m, r)

# local
def xa_air_r5ua_fep_ops(ops, bnm, pidx: int, pnm, m, found):
    if (ops is None):
        return found
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), bnm)):
            as_ = xa_air_v_op_arg2(a)
            if ((pidx >= xa_list_len(as_)) or (not al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var")))):
                return sym("bad")
            else:
                vn = xa_air_v_op_arg1(nth(pidx, as_))
                if al_equal(vn, pnm):
                    return xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, found)
                elif (vn in m):
                    ep = m.get(vn)
                    if ((found is None) or al_equal(found, ep)):
                        return xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, ep)
                    else:
                        return sym("bad")
                else:
                    return sym("bad")
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5ua_fep_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, m, found)
        else:
            return xa_air_r5ua_fep_ops(tail(ops), bnm, pidx, pnm, m, found)

# local
def xa_air_r5ua_lh_ps(ps, idx: int, blks: list[Any], nb: int, bnm, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        ep = (
            xa_air_r5ua_find_ep(blks, 0, nb, bnm, idx, pnm, m, None)
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        m1 = (map_put(m, pnm, ep) if ((not (ep is None)) and (not al_eq(ep, sym("bad")))) else m)
        return xa_air_r5ua_lh_ps(tail(ps), al_wrap((idx + 1)), blks, nb, bnm, m1)

# Collect unboxed `i64` block params whose EVERY incoming arg is either `pnm`, `sext(i32)`, `sar (l.val.bits ranged-fix) 3`,
# or an `i32`-range immediate -> proven signed width `<= 49` (or `<= 32` if `[-2^31, 2^31-1]`)!
# local
def xa_air_r5ua_i32_bparams(blks: list[Any], nb: int, it, sw_m):
    return xa_air_r5ua_ibp_loop(blks, 1, nb, it, sw_m)

# local
def xa_air_r5ua_ibp_loop(blks: list[Any], b: int, nb: int, it, sw_m):
    if (b >= nb):
        return sw_m
    else:
        blk = al_vec_ref(blks, b)
        bnm = str(xa_air_blk_name(blk))
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or (bnm in it)):
            return xa_air_r5ua_ibp_loop(blks, al_wrap((b + 1)), nb, it, sw_m)
        else:
            return xa_air_r5ua_ibp_loop(blks, al_wrap((b + 1)), nb, it, xa_air_r5ua_ibp_ps(xa_air_blk_params(blk), 0, blks, nb, bnm, sw_m))

# local
def xa_air_r5ua_ibp_ps(ps, idx: int, blks: list[Any], nb: int, bnm, sw_m):
    if (ps is None):
        return sw_m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        w = (
            xa_air_r5ua_ibp_width(blks, 0, nb, bnm, idx, pnm, sw_m, 0)
            if al_equal(str(xa_air_v_param_type(p)), "i64")
            else -1
        )
        sw1 = (map_put(sw_m, pnm, w) if ((w > 0) and (w <= 36)) else sw_m)
        return xa_air_r5ua_ibp_ps(tail(ps), al_wrap((idx + 1)), blks, nb, bnm, sw1)

# local
def xa_air_r5ua_ibp_width(blks: list[Any], b: int, nb: int, bnm, pidx: int, pnm, sw_m, mx: int):
    if ((mx < 0) or (b >= nb)):
        return mx
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r5ua_ibp_width(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, sw_m, mx)
        else:
            r = xa_air_r5ua_ibp_ops(xa_air_term_args(tm), bnm, pidx, pnm, sw_m, mx)
            return xa_air_r5ua_ibp_width(blks, al_wrap((b + 1)), nb, bnm, pidx, pnm, sw_m, r)

# local
def xa_air_r5ua_ibp_ops(ops, bnm, pidx: int, pnm, sw_m, mx: int):
    if ((mx < 0) or (ops is None)):
        return mx
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), bnm)):
            as_ = xa_air_v_op_arg2(a)
            if (pidx >= xa_list_len(as_)):
                return -1
            else:
                op = nth(pidx, as_)
                otg = xa_air_v_op_tag(op)
                w = (1 if (al_eq(otg, sym("var")) and al_equal(xa_air_v_op_arg1(op), pnm)) else ((lambda vw: (-1 if (vw is None) else vw))(sw_m.get(xa_air_v_op_arg1(op))) if al_eq(otg, sym("var")) else ((
                    lambda v:
                        (32 if (al_truthy(xa_air_s3_fixnum_p(v)) and (v >= -2147483648) and (v <= 2147483647)) else -1)
                )(xa_air_v_op_arg1(op)) if al_eq(otg, sym("imm-i")) else -1)))
                if (w < 0):
                    return -1
                else:
                    return xa_air_r5ua_ibp_ops(tail(ops), bnm, pidx, pnm, sw_m, (w if (w > mx) else mx))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r5ua_ibp_ops(cons(nth(2, a), tail(ops)), bnm, pidx, pnm, sw_m, mx)
        else:
            return xa_air_r5ua_ibp_ops(tail(ops), bnm, pidx, pnm, sw_m, mx)

# Check whether an operand `op` has a ZERO-COST / HOISTED untagged representation in `ut-m` (`'imm`, `'shl`, `'vb-inv`, `'bin`)!
# local
def xa_air_r5ua_op_ut(op, sw_m, ut_m):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        v = xa_air_v_op_arg1(op)
        if (v in ut_m):
            return cons(sw_m.get(v), ut_m.get(v))
        else:
            return None
    elif al_eq(tg, sym("imm-i")):
        c = xa_air_v_op_arg1(op)
        if (al_truthy(xa_air_s3_fixnum_p(c)) and
            (c >= -1073741824) and
            (c <= 1073741824) and
            al_num_eq((c & 7), 0)):
            return cons(32, [sym("imm"), al_div(c, 8)])
        else:
            return None
    else:
        return None

# True when param `p` carries `(fix)` and `(range lo hi)` with `-2^31 <= lo <= hi <= 2^31-1`.
# local
def xa_air_r5ua_i32_fix_p(p):
    if ((not al_equal(str(xa_air_v_param_type(p)), "val")) or (xa_list_len(p) < 3)):
        return None
    else:
        return xa_air_r5ua_i32f_facts(nth(2, p), None, None)

# local
def xa_air_r5ua_i32f_facts(fs, hf, hr):
    if (fs is None):
        return (hr if al_truthy(hf) else None)
    elif al_equal(str(head(fs)), "fix"):
        return xa_air_r5ua_i32f_facts(tail(fs), True, hr)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) >= -2147483648) and
        (nth(2, head(fs)) <= 2147483647)):
        return xa_air_r5ua_i32f_facts(tail(fs), hf, True)
    else:
        return xa_air_r5ua_i32f_facts(tail(fs), hf, hr)

# local
def xa_air_r5ua_collect_i32f(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ua_collect_i32f(blks, al_wrap((b + 1)), nb, xa_air_r5ua_ci32_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))

# local
def xa_air_r5ua_ci32_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        m1 = (map_put(m, xa_air_v_param_name(p), True) if al_truthy(xa_air_r5ua_i32_fix_p(p)) else m)
        return xa_air_r5ua_ci32_ps(tail(ps), m1)

# local
def xa_air_r5ua_scan_iv(vt, iv: list[Any], i: int, n: int, inv_rf, i32f_m, sw_m, ut_m):
    if (i >= n):
        return [sw_m, ut_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        is_i64 = (
            al_bool((not (d is None))) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64")
        )
        if (not al_truthy(is_i64)):
            return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
        else:
            if (al_equal(op, "l.sext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_truthy((
                    lambda sty:
                        (al_equal(sty, "i32") or (al_equal(sty, "i16") or (al_equal(sty, "i8") or al_equal(sty, "b1"))))
                )(str(xa_air_v_op_type(nth(1, as_), vt))))):
                return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 32), ut_m)
            elif (al_equal(op, "l.sar") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
                al_truthy((
                    lambda w0:
                        (al_bool((not (w0 is None))) and (al_bool((w0 > 3)) and al_bool((w0 <= 39))))
                )(sw_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
                return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((sw_m.get(xa_air_v_op_arg1(nth(0, as_))) - 3))), ut_m)
            elif (al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                (xa_air_v_op_arg1(head(as_)) in inv_rf)):
                ep = inv_rf.get(xa_air_v_op_arg1(head(as_)))
                return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 49), map_put(ut_m, d, [sym("vb"), ep]))
            elif (al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                (xa_air_v_op_arg1(head(as_)) in i32f_m)):
                return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, 35), ut_m)
            elif (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
                x = xa_air_v_op_arg1(nth(0, as_))
                k = xa_air_v_op_arg1(nth(1, as_))
                wx = sw_m.get(x)
                if ((not (wx is None)) and (wx > 0) and (wx <= 36) and (k >= 3) and (k <= 16)):
                    return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((wx + k))), map_put(ut_m, d, [sym("shl"), x, k]))
                else:
                    return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
            elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)):
                u0 = xa_air_r5ua_op_ut(nth(0, as_), sw_m, ut_m)
                u1 = xa_air_r5ua_op_ut(nth(1, as_), sw_m, ut_m)
                if ((not (u0 is None)) and (not (u1 is None)) and (head(u0) <= 56) and (head(u1) <= 56)):
                    mx = (head(u0) if (head(u0) > head(u1)) else head(u1))
                    return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, map_put(sw_m, d, al_wrap((mx + 1))), map_put(ut_m, d, [sym("bin"), op, tail(u0), tail(u1)]))
                else:
                    return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)
            else:
                return xa_air_r5ua_scan_iv(vt, iv, al_wrap((i + 1)), n, inv_rf, i32f_m, sw_m, ut_m)

# local
def xa_air_r5ua_scan_rpo(rpo, blocks: list[Any], vt, inv_rf, i32f_m, sw_m, ut_m):
    if (rpo is None):
        return [sw_m, ut_m]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        r = xa_air_r5ua_scan_iv(vt, iv, 0, al_len(iv), inv_rf, i32f_m, sw_m, ut_m)
        return xa_air_r5ua_scan_rpo(tail(rpo), blocks, vt, inv_rf, i32f_m, nth(0, r), nth(1, r))

# local
def xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m):
    tg = head(node)
    if al_eq(tg, sym("imm")):
        return [[sym("imm-i"), nth(1, node)], None, taken, hoist_m]
    elif al_eq(tg, sym("shl")):
        x = nth(1, node)
        k = nth(2, node)
        if al_num_eq(k, 3):
            return [[sym("var"), x], None, taken, hoist_m]
        else:
            tn = xa_air_opt_loop_fresh_blk("_r5us_", "", al_len(taken), vt, taken)
            ins = xa_air_mk_inst(
                [[tn, "i64"]],
                "l.shl",
                [[sym("var"), x], [sym("imm-i"), al_wrap((k - 3))]],
                None,
                None,
                None
            )
            return [[sym("var"), tn], [ins], map_put(taken, tn, True), hoist_m]
    elif al_eq(tg, sym("vb")):
        ep = nth(1, node)
        if (ep in hoist_m):
            return [[sym("var"), nth(1, hoist_m.get(ep))], None, taken, hoist_m]
        else:
            hv = xa_air_opt_loop_fresh_blk("_r5hb_", "", al_len(taken), vt, taken)
            tk1 = map_put(taken, hv, True)
            hs = xa_air_opt_loop_fresh_blk("_r5hs_", "", al_len(tk1), vt, tk1)
            tk2 = map_put(tk1, hs, True)
            return [[sym("var"), hs], None, tk2, map_put(hoist_m, ep, [hv, hs])]
    else:
        return None

# local
def xa_air_r5ua_emit_sub(node, vt, taken, hoist_m):
    if (not al_eq(head(node), sym("bin"))):
        return xa_air_r5ua_emit_leaf(node, vt, taken, hoist_m)
    else:
        r0 = xa_air_r5ua_emit_leaf(nth(2, node), vt, taken, hoist_m)
        if (r0 is None):
            return None
        else:
            r1 = xa_air_r5ua_emit_leaf(nth(3, node), vt, nth(2, r0), nth(3, r0))
            if (r1 is None):
                return None
            else:
                tn = xa_air_opt_loop_fresh_blk("_r5ua_", "", al_len(nth(2, r1)), vt, nth(2, r1))
                ins = xa_air_mk_inst([[tn, "i64"]], nth(1, node), [nth(0, r0), nth(0, r1)], None, None, None)
                return [
                    [sym("var"), tn],
                    cons(ins, xa_append_fast(nth(1, r1), nth(1, r0))),
                    map_put(nth(2, r1), tn, True),
                    nth(3, r1)
                ]

# First pass on `blks`: fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) to TRUE when `d` is proven `sw <= 58`
# and a dominating single-pred true-edge checked `(l.ult s L)` where `s = (l.sar d 3)` (`0 <= s < L <= 2^58 => d >= 0`)!
# local
def xa_air_r5ua_collect_sar3(blks: list[Any], b: int, nb: int, sw_m, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ua_collect_sar3(blks, al_wrap((b + 1)), nb, sw_m, xa_air_r5ua_cs3_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), sw_m, m))

# local
def xa_air_r5ua_cs3_iv(iv: list[Any], i: int, n: int, sw_m, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy((
                lambda w:
                    (al_bool((not (w is None))) and al_bool((w <= 58)))
            )(sw_m.get(xa_air_v_op_arg1(nth(0, as_)))))):
            return xa_air_r5ua_cs3_iv(iv, al_wrap((i + 1)), n, sw_m, map_put(m, d, xa_air_v_op_arg1(nth(0, as_))))
        else:
            return xa_air_r5ua_cs3_iv(iv, al_wrap((i + 1)), n, sw_m, m)

# Collect set of `i64` vars proven to be `0 <= L <= 2^60`: vector lengths `(l.load i64 i32vec 3)` and
# `(l.select cond (l.sub len K) 0)` ONLY when `cond` is literally `(l.uge len (i K))` for the exact same `(len, K)`!
# local
def xa_air_r5ua_collect_pos_lim(fn, rpo, blks: list[Any], iv_set, lset):
    if (rpo is None):
        return lset
    else:
        return xa_air_r5ua_collect_pos_lim(fn, tail(rpo), blks, iv_set, xa_air_r5ua_cpl_iv(xa_air_blk_insts(al_vec_ref(blks, head(rpo))), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, head(rpo)))), iv_set, lset, {}, {}))

# local
def xa_air_r5ua_i32vec_params(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        ok = (head(xa_air_r4_pvec_facts(nth(2, p), None, -1)) if (xa_list_len(p) >= 3) else None)
        return xa_air_r5ua_i32vec_params(tail(ps), (map_put(m, pnm, True) if al_truthy(ok) else m))

# local
def xa_air_r5ua_cpl_iv(iv: list[Any], i: int, n: int, iv_set, lset, sub_m, uge_m):
    if (i >= n):
        return lset
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in iv_set) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)):
            return xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, map_put(lset, d, True), sub_m, uge_m)
        elif ((not (d is None)) and
            al_equal(op, "l.uge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in lset) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)):
            return xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, sub_m, map_put(uge_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))))
        elif ((not (d is None)) and
            al_equal(op, "l.sub") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in lset) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)):
            return xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, map_put(sub_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), uge_m)
        elif ((not (d is None)) and
            al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in uge_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in sub_m) and
            al_equal(uge_m.get(xa_air_v_op_arg1(nth(0, as_))), sub_m.get(xa_air_v_op_arg1(nth(1, as_)))) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), 0)):
            return xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, map_put(lset, d, True), sub_m, uge_m)
        else:
            return xa_air_r5ua_cpl_iv(iv, al_wrap((i + 1)), n, iv_set, lset, sub_m, uge_m)

# Collect `c -> d` for `(c = l.ult s L)` where `s = (l.sar d 3)`, `d` has `sw <= 58`, and `0 <= L < 2^63`!
# local
def xa_air_r5ua_collect_ult_d(blks: list[Any], b: int, nb: int, sar3_m, pos_lim, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ua_collect_ult_d(blks, al_wrap((b + 1)), nb, sar3_m, pos_lim, xa_air_r5ua_cud_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), sar3_m, pos_lim, m))

# local
def xa_air_r5ua_cud_iv(iv: list[Any], i: int, n: int, sar3_m, pos_lim, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and
            al_equal(op, "l.ult") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in sar3_m) and
            al_truthy((
                lambda op1:
                    (
                        True
                        if (al_eq(xa_air_v_op_tag(op1), sym("var")) and (xa_air_v_op_arg1(op1) in pos_lim))
                        else (
                            (
                                al_bool((xa_air_v_op_arg1(op1) >= 0))
                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op1)))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(op1), sym("imm-i"))
                            else None
                        )
                    )
            )(nth(1, as_)))):
            return xa_air_r5ua_cud_iv(iv, al_wrap((i + 1)), n, sar3_m, pos_lim, map_put(m, d, sar3_m.get(xa_air_v_op_arg1(nth(0, as_)))))
        else:
            return xa_air_r5ua_cud_iv(iv, al_wrap((i + 1)), n, sar3_m, pos_lim, m)

# local
def xa_air_r5ua_dom_nonneg_p(b: int, blocks: list[Any], idom, pc, it, ult_d, dnm, fuel: int):
    if ((b <= 0) or (fuel <= 0)):
        return None
    else:
        p = (al_vec_ref(idom, b) if vecp(idom) else idom.get(b))
        if ((p is None) or (p < 0) or al_num_eq(p, b)):
            return None
        else:
            pblk = al_vec_ref(blocks, p)
            ptm = xa_air_blk_term(pblk)
            bnm = str(xa_air_blk_name(al_vec_ref(blocks, b)))
            hit = (
                al_equal(pc.get(b), 1) and
                (
                    al_bool((not (bnm in it))) and
                    (
                        al_bool((not (ptm is None))) and
                        (
                            al_equal(str(xa_air_term_op(ptm)), "br") and
                            (
                                al_bool((xa_list_len(xa_air_term_args(ptm)) >= 3)) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var")) and
                                    (
                                        al_equal(ult_d.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm)))), dnm) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref")) and
                                            (
                                                al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))), bnm) and
                                                (
                                                    al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref")) and
                                                    al_bool((not al_equal(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))), bnm)))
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
            if al_truthy(hit):
                return True
            else:
                return xa_air_r5ua_dom_nonneg_p(p, blocks, idom, pc, it, ult_d, dnm, al_wrap((fuel - 1)))

# Fold `(l.ge (l.add d (i K)) (i 0))` (`0 <= K <= 1048576`) when `d` is proven `0 <= d <= 2^58` by dominating `l.ult (d>>3) L`!
# local
def xa_air_r5ua_fold_ge0_iv(iv: list[Any], i: int, n: int, b: int, blocks: list[Any], idom, pc, it, ult_d, add_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        add1 = (
            map_put(add_m, d, xa_air_v_op_arg1(nth(0, as_)))
            if ((not (d is None)) and
                al_equal(op, "l.add") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 1048576))
            else add_m
        )
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(op, "l.ge") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 0) and
            (xa_air_v_op_arg1(nth(0, as_)) in add1) and
            al_truthy(xa_air_r5ua_dom_nonneg_p(b, blocks, idom, pc, it, ult_d, add1.get(xa_air_v_op_arg1(nth(0, as_))), 24))):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r5ua_fold_ge0_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, ult_d, add1, cons(ni, acc), True)
        else:
            return xa_air_r5ua_fold_ge0_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, ult_d, add1, cons(ins, acc), chg)

# local
def xa_air_r5ua_fold_ge0_blks(blks: list[Any], b: int, nb: int, idom, pc, it, ult_d, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r5ua_fold_ge0_iv(iv, 0, al_len(iv), b, blks, idom, pc, it, ult_d, {}, None, None)
        if al_truthy(tail(r)):
            return xa_air_r5ua_fold_ge0_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, ult_d, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), True)
        else:
            return xa_air_r5ua_fold_ge0_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, ult_d, cons(blk, acc), chg)

# Count non-cold uses of every SSA var (and map `d -> s` for `s = l.sar d 3` so cold-block uses of `d` can be
# rematerialized as `(l.shl s 3)` right inside the cold block, completely killing `d` on the hot path!).
# local
def xa_air_r5ua_hot_uc(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")):
            return xa_air_r5ua_hot_uc(blks, al_wrap((b + 1)), nb, m)
        else:
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            m1 = xa_air_r5_uc_iv(iv, 0, al_len(iv), m)
            m2 = (m1 if (tm is None) else xa_air_r4sc_count_ops(xa_air_term_args(tm), m1))
            return xa_air_r5ua_hot_uc(blks, al_wrap((b + 1)), nb, m2)

# Verify every cold use of `d` lies in a block dominated by `s-blk` (so `(l.shl s 3)` is 100% SSA-valid!).
# local
def xa_air_r5ua_cold_dom_ok(blks: list[Any], b: int, nb: int, s_blk: int, idom, d):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) and
            al_truthy(xa_air_r4jp_uses_in_p([b], blks, d)) and
            (not al_truthy(xa_air_r1_dom_p(s_blk, b, idom, nb)))):
            return None
        else:
            return xa_air_r5ua_cold_dom_ok(blks, al_wrap((b + 1)), nb, s_blk, idom, d)

# Rematerialize `d` as `(l.shl s 3)` at top of each cold block that uses `d` (for every `(d -> s)` in `remat-m`)!
# local
def xa_air_r5ua_remat_cold(blks: list[Any], b: int, nb: int, remat_m, vt, taken, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))):
            return xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, taken, cons(blk, acc))
        else:
            rr = xa_air_r5ua_remat_one_blk(map_keys(remat_m), blk, b, remat_m, vt, taken, {}, None)
            if (nth(2, rr) is None):
                return xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, nth(0, rr), cons(blk, acc))
            else:
                sm = nth(1, rr)
                iv0 = xa_air_blk_insts(blk)
                tm0 = xa_air_blk_term(blk)
                iv1 = xa_air_r2rl_sub_insts(iv0, sm)
                tm1 = (
                    None
                    if (tm0 is None)
                    else xa_air_mk_term(
                        xa_air_term_op(tm0),
                        xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, None),
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    )
                )
                iv2 = xa_air_list_to_vec(xa_append_fast(reverse(nth(2, rr)), reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None))))
                nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk))
                return xa_air_r5ua_remat_cold(blks, al_wrap((b + 1)), nb, remat_m, vt, nth(0, rr), cons(nbk, acc))

# local
def xa_air_r5ua_remat_one_blk(ks, blk, b: int, remat_m, vt, taken, sm, ins_acc):
    if (ks is None):
        return [taken, sm, ins_acc]
    else:
        d = head(ks)
        s = remat_m.get(d)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        used = al_or(
            xa_air_r4jp_iv_uses(iv, 0, al_len(iv), d),
            lambda: (
                al_bool((not (tm is None))) and
                al_bool((d in xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))
            )
        )
        if (not al_truthy(used)):
            return xa_air_r5ua_remat_one_blk(tail(ks), blk, b, remat_m, vt, taken, sm, ins_acc)
        else:
            tn = xa_air_opt_loop_fresh_blk("_r5rm_", "", al_wrap((b + al_len(taken))), vt, taken)
            sh = xa_air_mk_inst([[tn, "i64"]], "l.shl", [[sym("var"), s], [sym("imm-i"), 3]], None, None, None)
            return xa_air_r5ua_remat_one_blk(tail(ks), blk, b, remat_m, vt, map_put(taken, tn, True), map_put(sm, d, [sym("var"), tn]), cons(sh, ins_acc))

# Rewrite `(l.sar x 3)` when `x` is a `'bin` node in `ut-m` AND either `uc[x] == 1` OR `hot-uc[x] == 1` with all cold
# uses dominated by `b` (rematerializing `x = s << 3` inside cold blocks so `x` dies 100% on the hot path!).
# local
def xa_air_r5ua_rw_iv(iv: list[Any], i: int, n: int, b: int, blks: list[Any], nb: int, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), taken, hoist_m, remat_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        x = (
            xa_air_v_op_arg1(nth(0, as_))
            if (al_equal(op, "l.sar") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
                (xa_air_v_op_arg1(nth(0, as_)) in ut_m) and
                al_eq(head(ut_m.get(xa_air_v_op_arg1(nth(0, as_)))), sym("bin")))
            else None
        )
        all_one = (al_bool((not (x is None))) and al_equal(uc_m.get(x), 1))
        cold_ok = (
            (
                (
                    (
                        (xa_air_r5ua_cold_dom_ok(blks, 0, nb, b, idom, x) if (not (x in remat_m)) else None)
                        if al_equal(huc_m.get(x), 1)
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, b)), "cold")))
                    else None
                )
                if (not al_truthy(all_one))
                else None
            )
            if (not (x is None))
            else None
        )
        if (not (al_truthy(all_one) or al_truthy(cold_ok))):
            return xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, cons(ins, acc), chg)
        else:
            node = ut_m.get(x)
            r0 = xa_air_r5ua_emit_sub(nth(2, node), vt, taken, hoist_m)
            r1 = (None if (r0 is None) else xa_air_r5ua_emit_sub(nth(3, node), vt, nth(2, r0), nth(3, r0)))
            if (r1 is None):
                return xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, cons(ins, acc), chg)
            else:
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    nth(1, node),
                    [nth(0, r0), nth(0, r1)],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                a1 = xa_append_fast(nth(1, r0), acc)
                a2 = xa_append_fast(nth(1, r1), a1)
                rm1 = (map_put(remat_m, x, d) if al_truthy(cold_ok) else remat_m)
                return xa_air_r5ua_rw_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ut_m, uc_m, huc_m, vt, nth(2, r1), nth(3, r1), rm1, cons(ni, a2), True)

# local
def xa_air_r5ua_rw_blks(blks: list[Any], b: int, nb: int, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, acc, chg):
    if (b >= nb):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), hoist_m, remat_m, chg]
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r5ua_rw_iv(iv, 0, al_len(iv), b, blks, nb, idom, ut_m, uc_m, huc_m, vt, taken, hoist_m, remat_m, None, None)
        if al_truthy(nth(4, r)):
            return xa_air_r5ua_rw_blks(blks, al_wrap((b + 1)), nb, idom, ut_m, uc_m, huc_m, vt, nth(1, r), nth(2, r), nth(3, r), cons(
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
            return xa_air_r5ua_rw_blks(blks, al_wrap((b + 1)), nb, idom, ut_m, uc_m, huc_m, vt, nth(1, r), nth(2, r), nth(3, r), cons(blk, acc), chg)

# local
def xa_air_r5ua_hoist_insts(ks, hoist_m, acc):
    if (ks is None):
        return reverse(acc)
    else:
        pnm = head(ks)
        pr = hoist_m.get(pnm)
        hv = nth(0, pr)
        hs = nth(1, pr)
        i1 = xa_air_mk_inst([[hv, "i64"]], "l.val.bits", [[sym("var"), pnm]], None, None, None)
        i2 = xa_air_mk_inst([[hs, "i64"]], "l.sar", [[sym("var"), hv], [sym("imm-i"), 3]], None, None, None)
        return xa_air_r5ua_hoist_insts(tail(ks), hoist_m, cons(i2, cons(i1, acc)))

# local
def xa_air_r5ua_prefix_end(iv: list[Any], i: int, n: int):
    if (i >= n):
        return i
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "h.refine") or al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")):
            return xa_air_r5ua_prefix_end(iv, al_wrap((i + 1)), n)
        else:
            return i

# local
def xa_air_r5ua_round(fn, rem: int):
    if (rem <= 0):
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
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                inv_rf = xa_air_r5ua_collect_inv(blks, nb, preds_m, it)
                i32f_m = xa_air_r5ua_collect_i32f(blks, 0, nb, {})
                sc0 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, {}, {})
                sw1 = xa_air_r5ua_i32_bparams(blks, nb, it, nth(0, sc0))
                sc1 = xa_air_r5ua_scan_rpo(rpo, blks, vt, inv_rf, i32f_m, sw1, {})
                iv_set = xa_air_r5ua_i32vec_params(xa_air_fn_params(fn), {})
                pos_lim = xa_air_r5ua_collect_pos_lim(fn, rpo, blks, iv_set, {})
                sar3_m = xa_air_r5ua_collect_sar3(blks, 0, nb, nth(0, sc1), {})
                ult_d = xa_air_r5ua_collect_ult_d(blks, 0, nb, sar3_m, pos_lim, {})
                gr = xa_air_r5ua_fold_ge0_blks(blks, 0, nb, idom, pc, it, ult_d, None, None)
                f_mid = (
                    xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(gr))))
                    if al_truthy(tail(gr))
                    else fn
                )
                blks1 = xa_air_fn_blocks(f_mid)
                nb1 = al_len(blks1)
                bi1 = xa_air_fn_blkidx(f_mid)
                vt1 = xa_air_fn_valtbl(f_mid)
                pri1 = xa_air_opt_blks_pri(blks1, bi1)
                preds1 = nth(0, pri1)
                rpo1 = nth(1, pri1)
                idom1 = nth(2, pri1)
                if (not al_num_eq(xa_list_len(rpo1), nb1)):
                    return f_mid
                else:
                    it1 = xa_air_dbp_inst_tgts_blks(blks1, 0, nb1, {})
                    inv1 = xa_air_r5ua_collect_inv(blks1, nb1, preds1, it1)
                    i32f1 = xa_air_r5ua_collect_i32f(blks1, 0, nb1, {})
                    sc2 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, {}, {})
                    sw2 = xa_air_r5ua_i32_bparams(blks1, nb1, it1, nth(0, sc2))
                    sc3 = xa_air_r5ua_scan_rpo(rpo1, blks1, vt1, inv1, i32f1, sw2, {})
                    uc_m = xa_air_r5_uc_blks(blks1, 0, nb1, {})
                    huc_m = xa_air_r5ua_hot_uc(blks1, 0, nb1, {})
                    rw = xa_air_r5ua_rw_blks(blks1, 0, nb1, idom1, nth(1, sc3), uc_m, huc_m, vt1, {}, {}, {}, None, None)
                    if (not al_truthy(nth(3, rw))):
                        return f_mid
                    else:
                        b1 = nth(0, rw)
                        hm = nth(1, rw)
                        rm = nth(2, rw)
                        b1b = (b1 if al_num_eq(al_len(rm), 0) else xa_air_r5ua_remat_cold(b1, 0, nb1, rm, vt1, {}, None))
                        b2 = (
                            b1b
                            if al_num_eq(al_len(hm), 0)
                            else (
                                lambda e0:
                                    (
                                        lambda iv0:
                                            (
                                                lambda n0:
                                                    (
                                                        lambda pe:
                                                            (
                                                                lambda pre:
                                                                    (
                                                                        lambda his:
                                                                            (
                                                                                lambda tail_2:
                                                                                    (
                                                                                        lambda iv1:
                                                                                            (
                                                                                                lambda ne0:
                                                                                                    xa_air_r2_apply_edits(b1b, 0, nb1, map_put({}, 0, ne0), None)
                                                                                            )(xa_air_mk_blk(
                                                                                                    0,
                                                                                                    xa_air_blk_name(e0),
                                                                                                    xa_air_blk_params(e0),
                                                                                                    iv1,
                                                                                                    xa_air_blk_term(e0),
                                                                                                    xa_air_blk_attrs(e0)
                                                                                                ))
                                                                                    )(xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(his, tail_2))))
                                                                            )(reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, None)))
                                                                    )(xa_air_r5ua_hoist_insts(map_keys(hm), hm, None))
                                                            )(reverse(xa_air_opt_gvn_prefix(iv0, 0, pe, None)))
                                                    )(xa_air_r5ua_prefix_end(iv0, 0, n0))
                                            )(al_len(iv0))
                                    )(xa_air_blk_insts(e0))
                            )(b1b[0])
                        )
                        f_next = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f_mid, b2))
                        return xa_air_r5ua_round(f_next, al_wrap((rem - 1)))

def xa_air_opt_r5_untag_affine_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r5ua_round(fn, 2)

# local
def xa_air_r5rf_match(blks: list[Any], b: int, nb: int, bi, pc, it, fn, vt):
    blk = al_vec_ref(blks, b)
    iv = xa_air_blk_insts(blk)
    n = al_len(iv)
    tm = xa_air_blk_term(blk)
    if ((n < 1) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None))):
        return None
    else:
        ci = al_vec_ref(iv, al_wrap((n - 1)))
        cd = xa_air_r4_one_dst(ci)
        cas = xa_air_inst_args(ci)
        tas = xa_air_term_args(tm)
        if (not ((not (cd is None)) and
            (xa_air_inst_facts(ci) is None) and
            al_equal(str(xa_air_inst_op(ci)), "l.ge") and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
            al_equal(str(xa_air_v_op_type(nth(0, cas), vt)), "i64") and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, cas)), -2147483648) and
            (xa_list_len(tas) >= 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), cd) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, tas)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
            return None
        else:
            x = xa_air_v_op_arg1(nth(0, cas))
            b2id = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fail_ref = nth(2, tas)
            if ((b2id is None) or
                al_num_eq(b2id, b) or
                al_num_eq(b2id, 0) or
                (not al_equal(pc.get(b2id), 1)) or
                (str(xa_air_blk_name(al_vec_ref(blks, b2id))) in it)):
                return None
            else:
                b2 = al_vec_ref(blks, b2id)
                iv2 = xa_air_blk_insts(b2)
                tm2 = xa_air_blk_term(b2)
                if (pairp(xa_air_blk_params(b2)) or
                    (not al_num_eq(al_len(iv2), 1)) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "handler")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b2), "loop-header")) or
                    (tm2 is None) or
                    (not al_equal(str(xa_air_term_op(tm2)), "br")) or
                    (not (xa_air_term_attrs(tm2) is None))):
                    return None
                else:
                    ci2 = iv2[0]
                    cd2 = xa_air_r4_one_dst(ci2)
                    cas2 = xa_air_inst_args(ci2)
                    tas2 = xa_air_term_args(tm2)
                    if ((not (cd2 is None)) and
                        (xa_air_inst_facts(ci2) is None) and
                        al_equal(str(xa_air_inst_op(ci2)), "l.le") and
                        al_num_eq(xa_list_len(cas2), 2) and
                        al_eq(xa_air_v_op_tag(nth(0, cas2)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, cas2)), x) and
                        al_eq(xa_air_v_op_tag(nth(1, cas2)), sym("imm-i")) and
                        al_equal(xa_air_v_op_arg1(nth(1, cas2)), 2147483647) and
                        (xa_list_len(tas2) >= 3) and
                        al_eq(xa_air_v_op_tag(nth(0, tas2)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, tas2)), cd2) and
                        al_eq(xa_air_v_op_tag(nth(1, tas2)), sym("blk-ref")) and
                        al_equal(nth(2, tas2), fail_ref) and
                        (not (cd2 in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(1, tas2)), {}))) and
                        (not (cd2 in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(2, tas2)), {}))) and
                        (not (cd in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(fail_ref), {}))) and
                        al_truthy(xa_air_r4jt_no_esc(blks, 0, nb, b, map_put({}, cd, True))) and
                        al_truthy(xa_air_r4jt_no_esc(blks, 0, nb, b2id, map_put({}, cd2, True))) and
                        al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put(map_put({}, cd, True), cd2, True)))):
                        return [x, nth(1, tas2), fail_ref]
                    else:
                        return None

# local
def xa_air_r5rf_scan(fn, blks: list[Any], b: int, nb: int, bi, pc, it, vt, taken, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        hit = xa_air_r5rf_match(blks, b, nb, bi, pc, it, fn, vt)
        if (hit is None):
            return xa_air_r5rf_scan(fn, blks, al_wrap((b + 1)), nb, bi, pc, it, vt, taken, cons(al_vec_ref(blks, b), acc), chg)
        else:
            blk = al_vec_ref(blks, b)
            iv = xa_air_blk_insts(blk)
            n = al_len(iv)
            x = nth(0, hit)
            ok_ref = nth(1, hit)
            fail_ref = nth(2, hit)
            tn = xa_air_opt_loop_fresh_blk("_r5rt_", "", b, vt, taken)
            tk1 = map_put(taken, tn, True)
            sn = xa_air_opt_loop_fresh_blk("_r5rs_", "", b, vt, tk1)
            tk2 = map_put(tk1, sn, True)
            cn = xa_air_opt_loop_fresh_blk("_r5rc_", "", b, vt, tk2)
            tk3 = map_put(tk2, cn, True)
            pre = reverse(xa_air_opt_gvn_prefix(iv, 0, al_wrap((n - 1)), None))
            i_tr = xa_air_mk_inst(
                [[tn, "i32"]],
                "l.trunc",
                [[sym("imm-type"), "i32"], [sym("var"), x]],
                None,
                None,
                None
            )
            i_sx = xa_air_mk_inst(
                [[sn, "i64"]],
                "l.sext",
                [[sym("imm-type"), "i64"], [sym("var"), tn]],
                None,
                None,
                None
            )
            i_eq = xa_air_mk_inst([[cn, "b1"]], "l.eq", [[sym("var"), sn], [sym("var"), x]], None, None, None)
            iv1 = xa_air_list_to_vec(xa_append_fast(pre, [i_tr, i_sx, i_eq]))
            tm1 = xa_air_mk_term(
                "br",
                [[sym("var"), cn], ok_ref, fail_ref],
                xa_air_term_src(xa_air_blk_term(blk)),
                None
            )
            nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk))
            return xa_air_r5rf_scan(fn, blks, al_wrap((b + 1)), nb, bi, pc, it, vt, tk3, cons(nbk, acc), True)

def xa_air_opt_r5_i32_range_fuse_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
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
            r = xa_air_r5rf_scan(fn, blks, 0, nb, bi, pc, it, vt, {}, None, None)
            if al_truthy(tail(r)):
                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(r)))
            else:
                return fn

# Scan `blocks` for:
#  - `sh-m`: `s -> M` (`M = 2^k`) for `s = (l.shl x k)` (`1 <= k <= 6`) OR `s = (l.val.bits p)` where `p` has `(fix)` (`M = 8`)!
#  - `ac-m`: `a -> (cons s c)` for `a = (l.add s (i c))` (`s in sh-m`, `0 <= c <= 1048576`)
#  - `ul-m`: `cd -> (list s c L)` for `cd = (l.ult (l.add s c) (i L))`
#  - `ne-m`: `cd -> (cons s K)` for `cd = (l.eq s (i K))` / `(l.ne s (i K))` (`('eq s K)` / `('ne s K)`)
# local
def xa_air_r5sb_fix_params(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5sb_fix_params(blks, al_wrap((b + 1)), nb, xa_air_r5sb_fp_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))

# local
def xa_air_r5sb_fp_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        is_fix = (
            (xa_air_r5sb_has_fix_p(nth(2, p)) if (xa_list_len(p) >= 3) else None)
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        return xa_air_r5sb_fp_ps(tail(ps), (map_put(m, pnm, True) if al_truthy(is_fix) else m))

# local
def xa_air_r5sb_has_fix_p(fs):
    if (fs is None):
        return None
    elif al_equal(str(head(fs)), "fix"):
        return True
    else:
        return xa_air_r5sb_has_fix_p(tail(fs))

# local
def xa_air_r5sb_scan_iv(iv: list[Any], i: int, n: int, fix_m, sh_m, ac_m, ul_m, eq_m):
    if (i >= n):
        return [sh_m, ac_m, ul_m, eq_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (d is None):
            return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
        else:
            if (al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                (xa_air_v_op_arg1(head(as_)) in fix_m)):
                return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, map_put(sh_m, d, 8), ac_m, ul_m, eq_m)
            elif (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 1) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 6)):
                return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, map_put(sh_m, d, al_wrap((1 << (xa_air_v_op_arg1(nth(1, as_)) & 63)))), ac_m, ul_m, eq_m)
            elif (al_equal(op, "l.add") and al_num_eq(xa_list_len(as_), 2)):
                p0 = nth(0, as_)
                p1 = nth(1, as_)
                if (al_eq(xa_air_v_op_tag(p0), sym("var")) and
                    (xa_air_v_op_arg1(p0) in sh_m) and
                    al_eq(xa_air_v_op_tag(p1), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p1))) and
                    (xa_air_v_op_arg1(p1) >= 0) and
                    (xa_air_v_op_arg1(p1) <= 1048576)):
                    return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, map_put(ac_m, d, cons(xa_air_v_op_arg1(p0), xa_air_v_op_arg1(p1))), ul_m, eq_m)
                elif (al_eq(xa_air_v_op_tag(p1), sym("var")) and
                    (xa_air_v_op_arg1(p1) in sh_m) and
                    al_eq(xa_air_v_op_tag(p0), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(p0))) and
                    (xa_air_v_op_arg1(p0) >= 0) and
                    (xa_air_v_op_arg1(p0) <= 1048576)):
                    return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, map_put(ac_m, d, cons(xa_air_v_op_arg1(p1), xa_air_v_op_arg1(p0))), ul_m, eq_m)
                else:
                    return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
            elif (al_equal(op, "l.ult") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(0, as_)) in ac_m) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) > 0) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)):
                pr = ac_m.get(xa_air_v_op_arg1(nth(0, as_)))
                lv = xa_air_v_op_arg1(nth(1, as_))
                if (tail(pr) < lv):
                    return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, map_put(ul_m, d, [head(pr), tail(pr), lv]), eq_m)
                else:
                    return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)
            elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
                return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, map_put(eq_m, d, [al_equal(op, "l.eq"), xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))]))
            else:
                return xa_air_r5sb_scan_iv(iv, al_wrap((i + 1)), n, fix_m, sh_m, ac_m, ul_m, eq_m)

# local
def xa_air_r5sb_scan_rpo(rpo, blocks: list[Any], fix_m, sh_m, ac_m, ul_m, eq_m):
    if (rpo is None):
        return [sh_m, ac_m, ul_m, eq_m]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(rpo)))
        r = xa_air_r5sb_scan_iv(iv, 0, al_len(iv), fix_m, sh_m, ac_m, ul_m, eq_m)
        return xa_air_r5sb_scan_rpo(tail(rpo), blocks, fix_m, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# local
def xa_air_r5sb_dom_covered_p(b: int, blocks: list[Any], idom, pc, it, ul_m, s, c2: int, lv: int, m: int, fuel: int):
    if ((b <= 0) or (fuel <= 0)):
        return None
    else:
        p = (al_vec_ref(idom, b) if vecp(idom) else idom.get(b))
        if ((p is None) or (p < 0) or al_num_eq(p, b)):
            return None
        else:
            pblk = al_vec_ref(blocks, p)
            ptm = xa_air_blk_term(pblk)
            bnm = str(xa_air_blk_name(al_vec_ref(blocks, b)))
            hit = (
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
                                                        lambda u:
                                                            (
                                                                al_bool((not (u is None))) and
                                                                (
                                                                    al_equal(nth(0, u), s) and
                                                                    (
                                                                        al_bool(al_num_eq(nth(2, u), lv)) and
                                                                        (
                                                                            al_bool((nth(1, u) <= c2)) and
                                                                            al_bool(al_num_eq(al_div(al_wrap((al_wrap((lv - 1)) - nth(1, u))), m), al_div(al_wrap((al_wrap((lv - 1)) - c2)), m)))
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                    )(ul_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm)))))
                                                    if (not al_equal(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))), bnm))
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref"))
                                                else None
                                            )
                                            if al_equal(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))), bnm)
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref"))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var"))
                                    else None
                                )
                                if (xa_list_len(xa_air_term_args(ptm)) >= 3)
                                else None
                            )
                            if al_equal(str(xa_air_term_op(ptm)), "br")
                            else None
                        )
                        if (not (ptm is None))
                        else None
                    )
                    if (not (bnm in it))
                    else None
                )
                if al_equal(pc.get(b), 1)
                else None
            )
            if al_truthy(hit):
                return True
            else:
                return xa_air_r5sb_dom_covered_p(p, blocks, idom, pc, it, ul_m, s, c2, lv, m, al_wrap((fuel - 1)))

# True when a dominating single-pred branch proves `s != kval`!
# local
def xa_air_r5sb_dom_ne_p(b: int, blocks: list[Any], idom, pc, it, eq_m, s, kval: int, fuel: int):
    if ((b <= 0) or (fuel <= 0)):
        return None
    else:
        p = (al_vec_ref(idom, b) if vecp(idom) else idom.get(b))
        if ((p is None) or (p < 0) or al_num_eq(p, b)):
            return None
        else:
            pblk = al_vec_ref(blocks, p)
            ptm = xa_air_blk_term(pblk)
            bnm = str(xa_air_blk_name(al_vec_ref(blocks, b)))
            hit = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda t_nm:
                                                    (
                                                        lambda f_nm:
                                                            (
                                                                lambda is_t:
                                                                    (
                                                                        lambda is_f:
                                                                            (
                                                                                lambda eqi:
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                al_or(
                                                                                                    (is_f if al_truthy(nth(0, eqi)) else None),
                                                                                                    lambda: (is_t if (not al_truthy(nth(0, eqi))) else None)
                                                                                                )
                                                                                                if al_equal(nth(2, eqi), kval)
                                                                                                else None
                                                                                            )
                                                                                            if al_equal(nth(1, eqi), s)
                                                                                            else None
                                                                                        )
                                                                                        if (not (eqi is None))
                                                                                        else None
                                                                                    )
                                                                            )(eq_m.get(xa_air_v_op_arg1(nth(0, xa_air_term_args(ptm)))))
                                                                    )((al_equal(f_nm, bnm) and al_bool((not al_equal(t_nm, bnm)))))
                                                            )((al_equal(t_nm, bnm) and al_bool((not al_equal(f_nm, bnm)))))
                                                    )(str(xa_air_v_op_arg1(nth(2, xa_air_term_args(ptm)))))
                                            )(str(xa_air_v_op_arg1(nth(1, xa_air_term_args(ptm)))))
                                            if al_eq(xa_air_v_op_tag(nth(2, xa_air_term_args(ptm))), sym("blk-ref"))
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(nth(1, xa_air_term_args(ptm))), sym("blk-ref"))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ptm))), sym("var"))
                                    else None
                                )
                                if (xa_list_len(xa_air_term_args(ptm)) >= 3)
                                else None
                            )
                            if al_equal(str(xa_air_term_op(ptm)), "br")
                            else None
                        )
                        if (not (ptm is None))
                        else None
                    )
                    if (not (bnm in it))
                    else None
                )
                if al_equal(pc.get(b), 1)
                else None
            )
            if al_truthy(hit):
                return True
            else:
                return xa_air_r5sb_dom_ne_p(p, blocks, idom, pc, it, eq_m, s, kval, al_wrap((fuel - 1)))

# Rewrite `(l.ult (l.add s c) (i L))`:
#   (R5-5) dominated same-bucket stride BCE -> `(l.eq (i 0) (i 0))` (TRUE)
#   (R5-6) `0 < c <= M` and (`c < M` or `s != -M` dominates) -> `(l.ult s (i (L - c)))` (drops `lea c(s)`!)
# local
def xa_air_r5sb_rw_iv(iv: list[Any], i: int, n: int, b: int, blocks: list[Any], idom, pc, it, sh_m, ul_m, eq_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        u = (None if (d is None) else ul_m.get(d))
        if ((u is None) or (not (xa_air_inst_facts(ins) is None))):
            return xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ins, acc), chg)
        else:
            s = nth(0, u)
            c = nth(1, u)
            lv = nth(2, u)
            m = sh_m.get(s)
            if al_truthy(xa_air_r5sb_dom_covered_p(b, blocks, idom, pc, it, ul_m, s, c, lv, m, 28)):
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.eq",
                    [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ni, acc), True)
            elif ((c > 0) and
                (c <= m) and
                (c < lv) and
                ((c < m) or
                    al_truthy(xa_air_r5sb_dom_ne_p(b, blocks, idom, pc, it, eq_m, s, al_wrap((0 - m)), 24)))):
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.ult",
                    [[sym("var"), s], [sym("imm-i"), al_wrap((lv - c))]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ni, acc), True)
            else:
                return xa_air_r5sb_rw_iv(iv, al_wrap((i + 1)), n, b, blocks, idom, pc, it, sh_m, ul_m, eq_m, cons(ins, acc), chg)

# local
def xa_air_r5sb_rw_blks(blks: list[Any], b: int, nb: int, idom, pc, it, sh_m, ul_m, eq_m, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r5sb_rw_iv(iv, 0, al_len(iv), b, blks, idom, pc, it, sh_m, ul_m, eq_m, None, None)
        if al_truthy(tail(r)):
            return xa_air_r5sb_rw_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, sh_m, ul_m, eq_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    head(r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                acc
            ), True)
        else:
            return xa_air_r5sb_rw_blks(blks, al_wrap((b + 1)), nb, idom, pc, it, sh_m, ul_m, eq_m, cons(blk, acc), chg)

def xa_air_opt_r5_stride_bce_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                fix_m = xa_air_r5sb_fix_params(blks, 0, nb, {})
                sc = xa_air_r5sb_scan_rpo(rpo, blks, fix_m, {}, {}, {}, {})
                r = xa_air_r5sb_rw_blks(blks, 0, nb, idom, pc, it, nth(0, sc), nth(2, sc), nth(3, sc), None, None)
                if al_truthy(tail(r)):
                    return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(r))))
                else:
                    return fn

# Collect `v -> w` for every `v = (l.fix.word w)` carrying `(attr tag0 t)` (where `l.val.bits(v) == w` identically!).
# local
def xa_air_r5ub_tag0_fws(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ub_tag0_fws(blks, al_wrap((b + 1)), nb, xa_air_r5ub_t0_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), m))

# Verify `(attr tag0 t)` explicitly (reject `(attr tag0 nil)`!).
# local
def xa_air_r5ub_tag0_true_p(attrs):
    if (attrs is None):
        return None
    elif (pairp(head(attrs)) and
        al_equal(str(head(head(attrs))), "tag0") and
        pairp(tail(head(attrs))) and
        al_eq(head(tail(head(attrs))), True)):
        return True
    else:
        return xa_air_r5ub_tag0_true_p(tail(attrs))

# local
def xa_air_r5ub_t0_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.fix.word") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy(xa_air_r5ub_tag0_true_p(xa_air_inst_attrs(ins)))):
            return xa_air_r5ub_t0_iv(iv, al_wrap((i + 1)), n, map_put(m, d, xa_air_v_op_arg1(head(as_))))
        else:
            return xa_air_r5ub_t0_iv(iv, al_wrap((i + 1)), n, m)

# Check every edge targeting `hnm` at param index `k`: every arg must be a `var`; backedges (dominated by `hbid`)
# MUST pass a `tag0` `l.fix.word` var (so zero `l.val.bits` is ever inserted inside the loop!).
# local
def xa_air_r5ub_edges_ok(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, idom, t0_m):
    if (b >= nb):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if ((tm is None) or
            al_truthy(xa_air_r5ub_ops_ok(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, t0_m))):
            return xa_air_r5ub_edges_ok(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, t0_m)
        else:
            return None

# local
def xa_air_r5ub_ops_ok(ops, b: int, hbid: int, hnm, k: int, idom, nb: int, t0_m):
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            as_ = xa_air_v_op_arg2(a)
            if ((k >= xa_list_len(as_)) or (not al_eq(xa_air_v_op_tag(nth(k, as_)), sym("var")))):
                return None
            else:
                vn = xa_air_v_op_arg1(nth(k, as_))
                if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)) and (not (vn in t0_m))):
                    return None
                else:
                    return xa_air_r5ub_ops_ok(tail(ops), b, hbid, hnm, k, idom, nb, t0_m)
        elif al_eq(tg, sym("sw-arm")):
            return None
        else:
            return xa_air_r5ub_ops_ok(tail(ops), b, hbid, hnm, k, idom, nb, t0_m)

# Find `(list vb-idx vb-nm)` if `iv` of `H` contains `vb = (l.val.bits pnm)` with `null facts/attrs`, else nil.
# local
def xa_air_r5ub_find_vb(iv: list[Any], i: int, n: int, pnm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(as_)), pnm)):
            return [i, d]
        else:
            return xa_air_r5ub_find_vb(iv, al_wrap((i + 1)), n, pnm)

# Check if `hbid`'s `k`-th param `pnm` is loop-invariant: every backedge passes `pnm` itself, and a single non-backedge
# preheader `pre-id` passes a `var` `init-var` (so `pnm` can be dropped from `H` and `vbnm = (l.val.bits init-var)`
# hoisted directly into `pre-id`, eliminating loop-header parallel copies and exposing `vbnm` to `R5-8B`!).
# local
def xa_air_r5ub_inv_pre(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, pnm, idom, found):
    if (b >= nb):
        return found
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r5ub_inv_pre(blks, al_wrap((b + 1)), nb, hbid, hnm, k, pnm, idom, found)
        else:
            r = xa_air_r5ub_ip_ops(xa_air_term_args(tm), b, hbid, hnm, k, pnm, idom, nb, found)
            if al_eq(r, sym("bad")):
                return sym("bad")
            else:
                return xa_air_r5ub_inv_pre(blks, al_wrap((b + 1)), nb, hbid, hnm, k, pnm, idom, r)

# local
def xa_air_r5ub_ip_ops(ops, b: int, hbid: int, hnm, k: int, pnm, idom, nb: int, found):
    if (ops is None):
        return found
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            as_ = xa_air_v_op_arg2(a)
            if ((k >= xa_list_len(as_)) or (not al_eq(xa_air_v_op_tag(nth(k, as_)), sym("var")))):
                return sym("bad")
            else:
                vn = xa_air_v_op_arg1(nth(k, as_))
                if al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)):
                    if al_equal(vn, pnm):
                        return xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found)
                    else:
                        return sym("bad")
                elif (not (found is None)):
                    return sym("bad")
                else:
                    return xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, cons(b, vn))
        elif al_eq(tg, sym("sw-arm")):
            return sym("bad")
        else:
            return xa_air_r5ub_ip_ops(tail(ops), b, hbid, hnm, k, pnm, idom, nb, found)

# Drop `k`-th arg on every `blk-ref` targeting `hnm`.
# local
def xa_air_r5ub_drop_k_ops(ops, hnm, k: int, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            return xa_air_r5ub_drop_k_ops(tail(ops), hnm, k, cons([sym("blk-ref"), hnm, xa_air_r4d2_drop_nth(xa_air_v_op_arg2(a), k, 0, None)], acc))
        else:
            return xa_air_r5ub_drop_k_ops(tail(ops), hnm, k, cons(a, acc))

# local
def xa_air_r5ub_hoist_inv_blks(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, vb_i: int, pre_id: int, pre_ins, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        iv0 = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        iv1 = (xa_air_r5ub_drop_idx(iv0, 0, al_len(iv0), vb_i, None) if al_num_eq(b, hbid) else (xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv0, 0, al_len(iv0), None)), [pre_ins])) if al_num_eq(b, pre_id) else iv0))
        ps1 = (
            xa_air_r4d2_drop_nth(xa_air_blk_params(blk), k, 0, None)
            if al_num_eq(b, hbid)
            else xa_air_blk_params(blk)
        )
        tm1 = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r5ub_drop_k_ops(xa_air_term_args(tm), hnm, k, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r5ub_hoist_inv_blks(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, pre_id, pre_ins, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))

# Find a qualifying `(list hbid k pnm vb-idx vb-nm inv-pre-or-nil)` on a loop-header block!
# Matches BOTH:
#  (a) loop-invariant `val` param (`hbid > 0`, `pre-id` dominates `hbid`, `pnm` passed unchanged on all backedges -> hoisted!), AND
#  (b) `tag0` `l.fix.word` loop-varying `val` param (unboxed in-place to `i64`!).
# local
def xa_air_r5ub_find(fn, blks: list[Any], b: int, nb: int, idom, it, uc_m, t0_m):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        bnm = str(xa_air_blk_name(blk))
        if ((al_num_eq(b, 0) and al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "raw-mv"))) or
            (not al_truthy(xa_air_v_has_attr_p(at, "loop-header"))) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (bnm in it)):
            return xa_air_r5ub_find(fn, blks, al_wrap((b + 1)), nb, idom, it, uc_m, t0_m)
        else:
            hit = xa_air_r5ub_find_ps(fn, blks, b, nb, bnm, xa_air_blk_params(blk), 0, xa_air_blk_insts(blk), idom, uc_m, t0_m)
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r5ub_find(fn, blks, al_wrap((b + 1)), nb, idom, it, uc_m, t0_m)

# True when any backedge to `hnm` at param `k` passes a `l.fix.word` wrapping `(l.add ...)` (counting IV at `b0`
# belongs to x86-64's AVX2 u64 loop vectorizer, so `R5-8A` leaves `b0` counting IVs intact while unboxing pointer/list IVs!).
# local
def xa_air_r5ub_is_add_var_p(blks: list[Any], b: int, nb: int, vnm):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_r5ub_iv_is_add(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), vnm)):
        return True
    else:
        return xa_air_r5ub_is_add_var_p(blks, al_wrap((b + 1)), nb, vnm)

# local
def xa_air_r5ub_iv_is_add(iv: list[Any], i: int, n: int, vnm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(d, vnm) and
            (al_equal(str(xa_air_inst_op(ins)), "l.add") or al_equal(str(xa_air_inst_op(ins)), "l.sub"))):
            return True
        else:
            return xa_air_r5ub_iv_is_add(iv, al_wrap((i + 1)), n, vnm)

# local
def xa_air_r5ub_b0_counting_p(blks: list[Any], b: int, nb: int, hnm, k: int, t0_m):
    if (b >= nb):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if ((not (tm is None)) and
            al_truthy(xa_air_r5ub_ops_cnt_p(xa_air_term_args(tm), blks, nb, hnm, k, t0_m))):
            return True
        else:
            return xa_air_r5ub_b0_counting_p(blks, al_wrap((b + 1)), nb, hnm, k, t0_m)

# local
def xa_air_r5ub_ops_cnt_p(ops, blks: list[Any], nb: int, hnm, k: int, t0_m):
    if (ops is None):
        return None
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            as_ = xa_air_v_op_arg2(a)
            vn = xa_air_v_op_arg1(nth(k, as_))
            if ((vn in t0_m) and al_truthy(xa_air_r5ub_is_add_var_p(blks, 0, nb, t0_m.get(vn)))):
                return True
            else:
                return xa_air_r5ub_ops_cnt_p(tail(ops), blks, nb, hnm, k, t0_m)
        else:
            return xa_air_r5ub_ops_cnt_p(tail(ops), blks, nb, hnm, k, t0_m)

# True when `fn` contains `l.shr` (unsigned 64-bit shift used by x86-64 AVX2 u64 loop vectorizer Mode 1/2,
# which expects its counting `val (fix)` IV at `+8` to stay intact for `add $0xc0, jo` lowering).
# local
def xa_air_r5ub_has_ushr_p(blks: list[Any], b: int, nb: int):
    if (b >= nb):
        return None
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_r5ub_iv_has_ushr(iv, 0, al_len(iv))):
            return True
        else:
            return xa_air_r5ub_has_ushr_p(blks, al_wrap((b + 1)), nb)

# local
def xa_air_r5ub_iv_has_ushr(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(al_vec_ref(iv, i))), "l.shr"):
        return True
    else:
        return xa_air_r5ub_iv_has_ushr(iv, al_wrap((i + 1)), n)

# Verify EVERY use of `pnm` across ALL instructions & terminators in `blks` is ONLY:
#  (1) instruction `vb-i` in `hbid` (`vb = (l.val.bits pnm)`), OR
#  (2) arg index `k` of a `(blk-ref hnm ...)` targeting `hnm` (never any other inst, arg index, or non-`hnm` target!).
# local
def xa_air_r5ub_inv_uses_ok(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, vb_i: int, pnm):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_r5ub_iu_iv(iv, 0, al_len(iv), al_bool(al_num_eq(b, hbid)), vb_i, pnm)) and
            ((tm is None) or al_truthy(xa_air_r5ub_iu_ops(xa_air_term_args(tm), hnm, k, pnm)))):
            return xa_air_r5ub_inv_uses_ok(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, pnm)
        else:
            return None

# local
def xa_air_r5ub_iu_iv(iv: list[Any], i: int, n: int, is_h, vb_i: int, pnm):
    if (i >= n):
        return True
    elif (al_truthy(is_h) and al_num_eq(i, vb_i)):
        return xa_air_r5ub_iu_iv(iv, al_wrap((i + 1)), n, is_h, vb_i, pnm)
    elif (pnm in xa_air_r4_inst_vars(al_vec_ref(iv, i), {})):
        return None
    else:
        return xa_air_r5ub_iu_iv(iv, al_wrap((i + 1)), n, is_h, vb_i, pnm)

# local
def xa_air_r5ub_iu_ops(ops, hnm, k: int, pnm):
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)):
            return None
        elif (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            if al_truthy(xa_air_r5ub_iu_bargs(xa_air_v_op_arg2(a), 0, k, pnm)):
                return xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)
            else:
                return None
        elif al_eq(tg, sym("blk-ref")):
            if (pnm in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(a), {})):
                return None
            else:
                return xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)
        elif al_eq(tg, sym("sw-arm")):
            return None
        else:
            return xa_air_r5ub_iu_ops(tail(ops), hnm, k, pnm)

# local
def xa_air_r5ub_iu_bargs(as_, i: int, k: int, pnm):
    if (as_ is None):
        return True
    elif ((not al_num_eq(i, k)) and
        al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(as_)), pnm)):
        return None
    else:
        return xa_air_r5ub_iu_bargs(tail(as_), al_wrap((i + 1)), k, pnm)

# local
def xa_air_r5ub_find_ps(fn, blks: list[Any], b: int, nb: int, bnm, ps, k: int, iv: list[Any], idom, uc_m, t0_m):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        is_fix = (
            (xa_air_r5sb_has_fix_p(nth(2, p)) if (xa_list_len(p) >= 3) else None)
            if al_equal(ty, "val")
            else None
        )
        if (al_truthy(is_fix) and al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, pnm, True)))):
            vb = xa_air_r5ub_find_vb(iv, 0, al_len(iv), pnm)
            if (vb is None):
                return xa_air_r5ub_find_ps(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)
            else:
                ip = (
                    xa_air_r5ub_inv_pre(blks, 0, nb, b, bnm, k, pnm, idom, None)
                    if ((b > 0) and al_truthy(xa_air_r5ub_inv_uses_ok(blks, 0, nb, b, bnm, k, nth(0, vb), pnm)))
                    else sym("bad")
                )
                if ((not (ip is None)) and
                    (not al_eq(ip, sym("bad"))) and
                    al_truthy(xa_air_r1_dom_p(head(ip), b, idom, nb))):
                    return [b, k, pnm, nth(0, vb), nth(1, vb), ip]
                elif (al_equal(uc_m.get(pnm), 1) and
                    al_truthy(xa_air_r5ub_edges_ok(blks, 0, nb, b, bnm, k, idom, t0_m)) and
                    ((not al_truthy(xa_air_r5ub_b0_counting_p(blks, 0, nb, bnm, k, t0_m))) or
                        ((b > 0) and (not al_truthy(xa_air_r5ub_has_ushr_p(blks, 0, nb)))))):
                    return [b, k, pnm, nth(0, vb), nth(1, vb), None]
                else:
                    return xa_air_r5ub_find_ps(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)
        else:
            return xa_air_r5ub_find_ps(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), iv, idom, uc_m, t0_m)

# Rewrite edges targeting `hnm` at param `k`: `tag0` `l.fix.word` passes `w` directly; preheader `val` inserts `l.val.bits`!
# local
def xa_air_r5ub_rw_ops(ops, hnm, k: int, t0_m, vt, taken, ins_acc, acc):
    if (ops is None):
        return [reverse(acc), reverse(ins_acc), taken]
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            as_ = xa_air_v_op_arg2(a)
            vn = xa_air_v_op_arg1(nth(k, as_))
            if (vn in t0_m):
                return xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, taken, ins_acc, cons([sym("blk-ref"), hnm, xa_air_r4uf_set_nth(as_, k, [sym("var"), t0_m.get(vn)], 0, None)], acc))
            else:
                bn = xa_air_opt_loop_fresh_blk("_r5ub_", "", al_len(taken), vt, taken)
                bi = xa_air_mk_inst([[bn, "i64"]], "l.val.bits", [[sym("var"), vn]], None, None, None)
                return xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, map_put(taken, bn, True), cons(bi, ins_acc), cons([sym("blk-ref"), hnm, xa_air_r4uf_set_nth(as_, k, [sym("var"), bn], 0, None)], acc))
        else:
            return xa_air_r5ub_rw_ops(tail(ops), hnm, k, t0_m, vt, taken, ins_acc, cons(a, acc))

# local
def xa_air_r5ub_drop_idx(iv: list[Any], i: int, n: int, drop_i: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_r5ub_drop_idx(iv, al_wrap((i + 1)), n, drop_i, (acc if al_num_eq(i, drop_i) else cons(al_vec_ref(iv, i), acc)))

# local
def xa_air_r5ub_rw_blks(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, vb_i: int, vbnm, t0_m, vt, taken, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        iv0 = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        iv1 = (xa_air_r5ub_drop_idx(iv0, 0, al_len(iv0), vb_i, None) if al_num_eq(b, hbid) else iv0)
        ps1 = (
            xa_air_r4uf_set_nth(xa_air_blk_params(blk), k, [vbnm, "i64"], 0, None)
            if al_num_eq(b, hbid)
            else xa_air_blk_params(blk)
        )
        rr = (
            [None, None, taken]
            if (tm is None)
            else xa_air_r5ub_rw_ops(xa_air_term_args(tm), hnm, k, t0_m, vt, taken, None, None)
        )
        iv2 = (
            iv1
            if (nth(1, rr) is None)
            else xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None)), nth(1, rr)))
        )
        tm1 = (
            None
            if (tm is None)
            else xa_air_mk_term(xa_air_term_op(tm), nth(0, rr), xa_air_term_src(tm), xa_air_term_attrs(tm))
        )
        nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv2, tm1, xa_air_blk_attrs(blk))
        return xa_air_r5ub_rw_blks(blks, al_wrap((b + 1)), nb, hbid, hnm, k, vb_i, vbnm, t0_m, vt, nth(2, rr), cons(nbk, acc))

# local
def xa_air_r5ub_param_vars(ps, k: int, i: int, rep_op, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_air_r5ub_param_vars(tail(ps), k, al_wrap((i + 1)), rep_op, cons((rep_op if al_num_eq(i, k) else [sym("var"), xa_air_v_param_name(head(ps))]), acc))

# local
def xa_air_r5ub_fresh_ps(ps, k: int, i: int, vbnm, vt, taken, ps_acc, sub_m):
    if (ps is None):
        return [reverse(ps_acc), sub_m, taken]
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        if al_num_eq(i, k):
            return xa_air_r5ub_fresh_ps(tail(ps), k, al_wrap((i + 1)), vbnm, vt, taken, cons([vbnm, "i64"], ps_acc), sub_m)
        else:
            nn = xa_air_opt_loop_fresh_blk("_r5lp_", "", i, vt, taken)
            np = ([nn, nth(1, p), nth(2, p)] if (xa_list_len(p) >= 3) else [nn, nth(1, p)])
            return xa_air_r5ub_fresh_ps(tail(ps), k, al_wrap((i + 1)), vbnm, vt, map_put(taken, nn, True), cons(np, ps_acc), map_put(sub_m, nm, [sym("var"), nn]))

# If `hbid == 0`, split a tiny entry preheader `pre0(fn-params) -> jump loop0(..., l.val.bits(p_k), ...)` and give
# `loop0` fresh block-param names (updating all uses in `loop0..end` via `sub-m`, zero duplicate SSA defs!).
# local
def xa_air_r5ub_apply(fn, blks: list[Any], nb: int, hit, t0_m):
    hbid = nth(0, hit)
    k = nth(1, hit)
    pnm = nth(2, hit)
    vb_i = nth(3, hit)
    vbnm = nth(4, hit)
    ip = nth(5, hit)
    vt = xa_air_fn_valtbl(fn)
    bi = xa_air_fn_blkidx(fn)
    hnm = str(xa_air_blk_name(al_vec_ref(blks, hbid)))
    if (not (ip is None)):
        pre_ins = xa_air_mk_inst([[vbnm, "i64"]], "l.val.bits", [[sym("var"), tail(ip)]], None, None, None)
        return xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
                fn,
                xa_air_r5ub_hoist_inv_blks(blks, 0, nb, hbid, hnm, k, vb_i, head(ip), pre_ins, None)
            )
        )
    elif (hbid > 0):
        return xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
                fn,
                xa_air_r5ub_rw_blks(blks, 0, nb, hbid, hnm, k, vb_i, vbnm, t0_m, vt, {}, None)
            )
        )
    else:
        b0 = blks[0]
        ps0 = xa_air_blk_params(b0)
        fp = xa_air_r5ub_fresh_ps(ps0, k, 0, vbnm, vt, {}, None, {})
        lp_ps = nth(0, fp)
        sub_m = nth(1, fp)
        tk0 = nth(2, fp)
        if ((al_len(sub_m) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m)))):
            return fn
        else:
            pre_nm = xa_air_opt_loop_fresh_blk("_r5pre_", "", 0, bi, {})
            pb_nm = xa_air_opt_loop_fresh_blk("_r5pb_", "", 0, vt, tk0)
            pre_i = xa_air_mk_inst([[pb_nm, "i64"]], "l.val.bits", [[sym("var"), pnm]], None, None, None)
            pre_args = xa_air_r5ub_param_vars(ps0, k, 0, [sym("var"), pb_nm], None)
            pre_blk = xa_air_mk_blk(
                0,
                pre_nm,
                ps0,
                xa_air_list_to_vec([pre_i]),
                xa_air_mk_term("jump", [[sym("blk-ref"), hnm, pre_args]], None, None),
                None
            )
            b1 = xa_air_r5ub_rw_blks(blks, 0, nb, 0, hnm, k, vb_i, vbnm, t0_m, vt, map_put(tk0, pb_nm, True), None)
            b1s = (b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r5_sub_blks(b1, 0, nb, sub_m, None))
            h0 = b1s[0]
            nh0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(h0),
                lp_ps,
                xa_air_blk_insts(h0),
                xa_air_blk_term(h0),
                xa_air_blk_attrs(h0)
            )
            b2 = xa_air_r2_apply_edits(b1s, 0, nb, map_put({}, 0, nh0), None)
            all = xa_air_list_to_vec(cons(pre_blk, reverse(xa_air_opt_gvn_prefix(b2, 0, nb, None))))
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, all))

# local
def xa_air_r5ub_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 2) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
                t0_m = xa_air_r5ub_tag0_fws(blks, 0, nb, {})
                hit = xa_air_r5ub_find(fn, blks, 0, nb, idom, it, uc_m, t0_m)
                if (hit is None):
                    return fn
                else:
                    f1 = xa_air_r5ub_apply(fn, blks, nb, hit, t0_m)
                    if al_eq(f1, fn):
                        return fn
                    else:
                        return xa_air_r5ub_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r5_unbox_bits_lh_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r5ub_rounds(fn, 4)

# local
def xa_air_r5ai_find_uses(blks: list[Any], b: int, nb: int, ivnm, add_m, cmp_m, inc_m, bad):
    if (al_truthy(bad) or (b >= nb)):
        return [al_bool((not al_truthy(bad))), add_m, cmp_m, inc_m]
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        tbad = (
            al_bool((not (tm is None))) and
            al_bool((ivnm in xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))
        )
        if al_truthy(tbad):
            return [None, add_m, cmp_m, inc_m]
        else:
            r = xa_air_r5ai_iv_uses(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), ivnm, add_m, cmp_m, inc_m)
            return xa_air_r5ai_find_uses(blks, al_wrap((b + 1)), nb, ivnm, nth(1, r), nth(2, r), nth(3, r), al_bool((not al_truthy(nth(0, r)))))

# local
def xa_air_r5ai_iv_uses(iv: list[Any], i: int, n: int, ivnm, add_m, cmp_m, inc_m):
    if (i >= n):
        return [True, add_m, cmp_m, inc_m]
    else:
        ins = al_vec_ref(iv, i)
        vs = xa_air_r4_inst_vars(ins, {})
        if (not (ivnm in vs)):
            return xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, cmp_m, inc_m)
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            d = xa_air_r4_one_dst(ins)
            if (al_equal(op, "l.ge") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), ivnm) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
                return xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, map_put(cmp_m, d, xa_air_v_op_arg1(nth(1, as_))), inc_m)
            elif (al_equal(op, "l.add") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), ivnm) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 8)):
                return xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, add_m, cmp_m, map_put(inc_m, d, True))
            elif (al_equal(op, "l.add") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (al_equal(xa_air_v_op_arg1(nth(0, as_)), ivnm) or al_equal(xa_air_v_op_arg1(nth(1, as_)), ivnm))):
                other = (
                    xa_air_v_op_arg1(nth(1, as_))
                    if al_equal(xa_air_v_op_arg1(nth(0, as_)), ivnm)
                    else xa_air_v_op_arg1(nth(0, as_))
                )
                return xa_air_r5ai_iv_uses(iv, al_wrap((i + 1)), n, ivnm, map_put(add_m, d, other), cmp_m, inc_m)
            else:
                return [None, add_m, cmp_m, inc_m]

# Verify every var `a` in `add-m` has `uc[a] == 1` and its sole use is `(l.sar a 3)` (collecting `sar-m: sar-dst -> a`),
# AND every var in `inc-m` is ONLY passed as backedge arg `k` to `H`, AND all `add-m` share one `base-vb`, all `cmp-m` share one `lim-vb`!
# local
def xa_air_r5ai_same_val(ks, m, val):
    if (ks is None):
        return val
    elif (val is None):
        return xa_air_r5ai_same_val(tail(ks), m, m.get(head(ks)))
    elif al_equal(m.get(head(ks)), val):
        return xa_air_r5ai_same_val(tail(ks), m, val)
    else:
        return None

# local
def xa_air_r5ai_scan_sars(blks: list[Any], b: int, nb: int, add_m, uc_m, sars):
    if (b >= nb):
        return sars
    else:
        return xa_air_r5ai_scan_sars(blks, al_wrap((b + 1)), nb, add_m, uc_m, xa_air_r5ai_ss_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), add_m, uc_m, sars))

# local
def xa_air_r5ai_ss_iv(iv: list[Any], i: int, n: int, add_m, uc_m, sars):
    if (i >= n):
        return sars
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in add_m) and
            al_equal(uc_m.get(xa_air_v_op_arg1(nth(0, as_))), 1) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r5ai_ss_iv(iv, al_wrap((i + 1)), n, add_m, uc_m, map_put(sars, d, xa_air_v_op_arg1(nth(0, as_))))
        else:
            return xa_air_r5ai_ss_iv(iv, al_wrap((i + 1)), n, add_m, uc_m, sars)

# Verify EVERY edge into `H` is either: (a) a backedge (dominated by `H`) passing a var in `inc-m` (with `uc == 1`),
# OR (b) the single non-backedge preheader `pre` passing a `var` `init-vb` (proven ranged-fix `l.val.bits`)!
# local
def xa_air_r5ai_check_edges(blks: list[Any], b: int, nb: int, hbid: int, hnm, k: int, idom, inc_m, uc_m, pre_acc):
    if (b >= nb):
        return pre_acc
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        if (tm is None):
            return xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, pre_acc)
        else:
            r = xa_air_r5ai_ce_ops(xa_air_term_args(tm), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc)
            if al_eq(r, sym("bad")):
                return sym("bad")
            else:
                return xa_air_r5ai_check_edges(blks, al_wrap((b + 1)), nb, hbid, hnm, k, idom, inc_m, uc_m, r)

# local
def xa_air_r5ai_ce_ops(ops, b: int, hbid: int, hnm, k: int, idom, nb: int, inc_m, uc_m, pre_acc):
    if (ops is None):
        return pre_acc
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            as_ = xa_air_v_op_arg2(a)
            if (k >= xa_list_len(as_)):
                return sym("bad")
            else:
                op = nth(k, as_)
                otg = xa_air_v_op_tag(op)
                if al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)):
                    if (al_eq(otg, sym("var")) and
                        (xa_air_v_op_arg1(op) in inc_m) and
                        al_equal(uc_m.get(xa_air_v_op_arg1(op)), 1)):
                        return xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc)
                    else:
                        return sym("bad")
                elif ((not (pre_acc is None)) or
                    (not (al_eq(otg, sym("var")) or
                        (al_eq(otg, sym("imm-i")) and
                            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op))) and
                            (xa_air_v_op_arg1(op) >= -17179869184) and
                            (xa_air_v_op_arg1(op) <= 17179869184) and
                            al_num_eq((xa_air_v_op_arg1(op) & 7), 0))))):
                    return sym("bad")
                else:
                    return xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, cons(b, op))
        elif al_eq(tg, sym("sw-arm")):
            return sym("bad")
        else:
            return xa_air_r5ai_ce_ops(tail(ops), b, hbid, hnm, k, idom, nb, inc_m, uc_m, pre_acc)

# Map `vb -> t` for every `vb = (l.val.bits p)` where `p` is a ranged-fix `[-2^31, 2^31-1]` param (in `i32f-m`)!
# local
def xa_air_r5ai_rfix_vbs(blks: list[Any], b: int, nb: int, i32f_m, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ai_rfix_vbs(blks, al_wrap((b + 1)), nb, i32f_m, xa_air_r5ai_rfv_iv(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), i32f_m, m))

# local
def xa_air_r5ai_rfv_iv(iv: list[Any], i: int, n: int, i32f_m, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in i32f_m)):
            return xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, i32f_m, map_put(m, d, True))
        else:
            return xa_air_r5ai_rfv_iv(iv, al_wrap((i + 1)), n, i32f_m, m)

# Verify `hblk` exits on `(l.ge ivnm lim-vb)` and its false successor `body-id` (sole pred `hbid`, `body != exit`)
# dominates EVERY block defining an increment in `inc-m` (proves `ivnm < lim-vb <= 2^48` before EVERY `ivnm + 8`,
# so `ivnm + 8` can NEVER wrap signed 64-bit on any reachable backedge!).
# local
def xa_air_r5ai_incs_dom_by(ks, db_m, body_id: int, idom, nb: int):
    if (ks is None):
        return True
    else:
        db = db_m.get(head(ks))
        if ((not (db is None)) and al_truthy(xa_air_r1_dom_p(body_id, db, idom, nb))):
            return xa_air_r5ai_incs_dom_by(tail(ks), db_m, body_id, idom, nb)
        else:
            return None

# local
def xa_air_r5ai_guard_ok(hblk, hbid: int, cmp_m, inc_m, bi, pc, it, db_m, idom, nb: int):
    tm = xa_air_blk_term(hblk)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None))):
        return None
    else:
        tas = xa_air_term_args(tm)
        c_ok = (
            al_bool((xa_list_len(tas) >= 3)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                (
                    al_bool((xa_air_v_op_arg1(nth(0, tas)) in cmp_m)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                    )
                )
            )
        )
        eid = (bi.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(c_ok) else None)
        bid = (bi.get(str(xa_air_v_op_arg1(nth(2, tas)))) if al_truthy(c_ok) else None)
        return (
            (
                (
                    (
                        (
                            (
                                xa_air_r5ai_incs_dom_by(map_keys(inc_m), db_m, bid, idom, nb)
                                if (not (str(xa_air_v_op_arg1(nth(2, tas))) in it))
                                else None
                            )
                            if al_equal(pc.get(bid), 1)
                            else None
                        )
                        if (not al_num_eq(bid, hbid))
                        else None
                    )
                    if (not al_num_eq(bid, eid))
                    else None
                )
                if (not (bid is None))
                else None
            )
            if (not (eid is None))
            else None
        )

# Require strict `ranged-fix` (`[-2^45, 2^45]`) for `base-vb`, `lim-vb`, and `init-vb` (never relaxes to full 61-bit fix!),
# plus guard domination proving `ivnm < lim-vb <= 2^48` before every `ivnm + 8` (zero 64-bit wrap ever!).
# local
def xa_air_r5ai_find(fn, blks: list[Any], b: int, nb: int, bi, pc, idom, it, uc_m, db_m, rfv_m):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        bnm = str(xa_air_blk_name(blk))
        if (al_num_eq(b, 0) or
            (not al_truthy(xa_air_v_has_attr_p(at, "loop-header"))) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (bnm in it)):
            return xa_air_r5ai_find(fn, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m)
        else:
            hit = xa_air_r5ai_try_ps(fn, blks, b, nb, bnm, xa_air_blk_params(blk), 0, bi, pc, idom, it, uc_m, db_m, rfv_m)
            if (not (hit is None)):
                return hit
            else:
                return xa_air_r5ai_find(fn, blks, al_wrap((b + 1)), nb, bi, pc, idom, it, uc_m, db_m, rfv_m)

# local
def xa_air_r5ai_try_ps(fn, blks: list[Any], b: int, nb: int, bnm, ps, k: int, bi, pc, idom, it, uc_m, db_m, rfv_m):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        if ((not al_equal(ty, "i64")) or (xa_list_len(p) >= 3)):
            return xa_air_r5ai_try_ps(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m)
        else:
            us = xa_air_r5ai_find_uses(blks, 0, nb, pnm, {}, {}, {}, None)
            add_m = nth(1, us)
            cmp_m = nth(2, us)
            inc_m = nth(3, us)
            base_vb = (
                xa_air_r5ai_same_val(map_keys(add_m), add_m, None)
                if (al_truthy(nth(0, us)) and (al_len(add_m) > 0) and (al_len(cmp_m) > 0) and (al_len(inc_m) > 0))
                else None
            )
            lim_vb = (None if (base_vb is None) else xa_air_r5ai_same_val(map_keys(cmp_m), cmp_m, None))
            sars = ({} if (lim_vb is None) else xa_air_r5ai_scan_sars(blks, 0, nb, add_m, uc_m, {}))
            pre = (
                xa_air_r5ai_check_edges(blks, 0, nb, b, bnm, k, idom, inc_m, uc_m, None)
                if ((not (lim_vb is None)) and
                    al_num_eq(al_len(sars), al_len(add_m)) and
                    (base_vb in rfv_m) and
                    (lim_vb in rfv_m))
                else sym("bad")
            )
            if ((not (pre is None)) and
                (not al_eq(pre, sym("bad"))) and
                al_truthy((
                    lambda iop:
                        (al_eq(xa_air_v_op_tag(iop), sym("imm-i")) or al_bool((xa_air_v_op_arg1(iop) in rfv_m)))
                )(tail(pre))) and
                al_truthy((
                    lambda bdb, ldb:
                        (
                            (
                                (
                                    xa_air_r1_dom_p(ldb, head(pre), idom, nb)
                                    if al_truthy(xa_air_r1_dom_p(bdb, head(pre), idom, nb))
                                    else None
                                )
                                if (not (ldb is None))
                                else None
                            )
                            if (not (bdb is None))
                            else None
                        )
                )(db_m.get(base_vb), db_m.get(lim_vb))) and
                al_truthy(xa_air_r5ai_guard_ok(al_vec_ref(blks, b), b, cmp_m, inc_m, bi, pc, it, db_m, idom, nb)) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, pnm, True))) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, inc_m)) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sars)) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, add_m))):
                return [b, k, pnm, head(pre), tail(pre), base_vb, lim_vb, add_m, cmp_m, inc_m, sars]
            else:
                return xa_air_r5ai_try_ps(fn, blks, b, nb, bnm, tail(ps), al_wrap((k + 1)), bi, pc, idom, it, uc_m, db_m, rfv_m)

# local
def xa_air_r5ai_rw_iv(iv: list[Any], i: int, n: int, ivnm, lim_new, add_m, cmp_m, inc_m, sars, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and ((d in add_m) or (d in sars))):
            return xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, acc)
        elif ((not (d is None)) and (d in inc_m)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                [[sym("var"), ivnm], [sym("imm-i"), 1]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ni, acc))
        elif ((not (d is None)) and (d in cmp_m)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                xa_air_inst_op(ins),
                [[sym("var"), ivnm], [sym("var"), lim_new]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ni, acc))
        else:
            return xa_air_r5ai_rw_iv(iv, al_wrap((i + 1)), n, ivnm, lim_new, add_m, cmp_m, inc_m, sars, cons(ins, acc))

# local
def xa_air_r5ai_rw_pre_ops(ops, hnm, k: int, init_new, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), hnm)):
            return xa_air_r5ai_rw_pre_ops(tail(ops), hnm, k, init_new, cons(
                [sym("blk-ref"), hnm, xa_air_r4uf_set_nth(xa_air_v_op_arg2(a), k, [sym("var"), init_new], 0, None)],
                acc
            ))
        else:
            return xa_air_r5ai_rw_pre_ops(tail(ops), hnm, k, init_new, cons(a, acc))

# local
def xa_air_r5ai_build_sub(ks, ivnm, m):
    if (ks is None):
        return m
    else:
        return xa_air_r5ai_build_sub(tail(ks), ivnm, map_put(m, head(ks), [sym("var"), ivnm]))

# local
def xa_air_r5ai_apply(fn, blks: list[Any], nb: int, hit):
    hbid = nth(0, hit)
    k = nth(1, hit)
    ivnm = nth(2, hit)
    pre_id = nth(3, hit)
    init_vb = nth(4, hit)
    base_vb = nth(5, hit)
    lim_vb = nth(6, hit)
    add_m = nth(7, hit)
    cmp_m = nth(8, hit)
    inc_m = nth(9, hit)
    sars = nth(10, hit)
    vt = xa_air_fn_valtbl(fn)
    hnm = str(xa_air_blk_name(al_vec_ref(blks, hbid)))
    bs = xa_air_opt_loop_fresh_blk("_r5ab_", "", 0, vt, {})
    tk1 = map_put({}, bs, True)
    is_ = xa_air_opt_loop_fresh_blk("_r5ai_", "", 0, vt, tk1)
    tk2 = map_put(tk1, is_, True)
    ls = xa_air_opt_loop_fresh_blk("_r5al_", "", 0, vt, tk2)
    tk3 = map_put(tk2, ls, True)
    in_ = xa_air_opt_loop_fresh_blk("_r5a0_", "", 0, vt, tk3)
    tk4 = map_put(tk3, in_, True)
    ln = xa_air_opt_loop_fresh_blk("_r5an_", "", 0, vt, tk4)
    pre_is = (
        [
            xa_air_mk_inst([[bs, "i64"]], "l.sar", [[sym("var"), base_vb], [sym("imm-i"), 3]], None, None, None),
            xa_air_mk_inst([[ls, "i64"]], "l.sar", [[sym("var"), lim_vb], [sym("imm-i"), 3]], None, None, None),
            xa_air_mk_inst(
                [[in_, "i64"]],
                "l.add",
                [[sym("var"), bs], [sym("imm-i"), al_div(xa_air_v_op_arg1(init_vb), 8)]],
                None,
                None,
                None
            ),
            xa_air_mk_inst([[ln, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), ls]], None, None, None)
        ]
        if al_eq(xa_air_v_op_tag(init_vb), sym("imm-i"))
        else [
            xa_air_mk_inst([[bs, "i64"]], "l.sar", [[sym("var"), base_vb], [sym("imm-i"), 3]], None, None, None),
            xa_air_mk_inst([[is_, "i64"]], "l.sar", [init_vb, [sym("imm-i"), 3]], None, None, None),
            xa_air_mk_inst([[ls, "i64"]], "l.sar", [[sym("var"), lim_vb], [sym("imm-i"), 3]], None, None, None),
            xa_air_mk_inst([[in_, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), is_]], None, None, None),
            xa_air_mk_inst([[ln, "i64"]], "l.add", [[sym("var"), bs], [sym("var"), ls]], None, None, None)
        ]
    )
    b1 = xa_air_r5ai_rw_blks(blks, 0, nb, pre_id, hnm, k, ivnm, in_, ln, pre_is, add_m, cmp_m, inc_m, sars, None)
    sub_m = xa_air_r5ai_build_sub(map_keys(sars), ivnm, {})
    b2 = xa_air_r5_sub_blks(b1, 0, nb, sub_m, None)
    return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2))

# local
def xa_air_r5ai_rw_blks(blks: list[Any], b: int, nb: int, pre_id: int, hnm, k: int, ivnm, in_, ln, pre_is, add_m, cmp_m, inc_m, sars, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        iv1 = xa_air_r5ai_rw_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), ivnm, ln, add_m, cmp_m, inc_m, sars, None)
        iv2 = (
            xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(iv1, 0, al_len(iv1), None)), pre_is))
            if al_num_eq(b, pre_id)
            else iv1
        )
        tm1 = (
            xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r5ai_rw_pre_ops(xa_air_term_args(tm), hnm, k, in_, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            if (al_num_eq(b, pre_id) and (not (tm is None)))
            else tm
        )
        return xa_air_r5ai_rw_blks(blks, al_wrap((b + 1)), nb, pre_id, hnm, k, ivnm, in_, ln, pre_is, add_m, cmp_m, inc_m, sars, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv2, tm1, xa_air_blk_attrs(blk)),
            acc
        ))

# Collect all entry & block params carrying `(fix)` + `(range lo hi)` within `[-2^45, 2^45]` (safe under `8*(base+lim)`!).
# local
def xa_air_r5ai_collect_rfix(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r5ai_collect_rfix(blks, al_wrap((b + 1)), nb, xa_air_r5ai_crf_ps(xa_air_blk_params(al_vec_ref(blks, b)), m))

# local
def xa_air_r5ai_crf_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        m1 = (map_put(m, xa_air_v_param_name(p), True) if al_truthy(xa_air_r5ua_ranged_fix_p(p)) else m)
        return xa_air_r5ai_crf_ps(tail(ps), m1)

# local
def xa_air_r5ai_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                uc_m = xa_air_r5_uc_blks(blks, 0, nb, {})
                db_m = xa_air_r5ca_def_blks(blks, 0, nb, {})
                rfix_m = xa_air_r5ai_collect_rfix(blks, 0, nb, {})
                rfv_m = xa_air_r5ai_rfix_vbs(blks, 0, nb, rfix_m, {})
                hit = xa_air_r5ai_find(fn, blks, 0, nb, bi, pc, idom, it, uc_m, db_m, rfv_m)
                if (hit is None):
                    return fn
                else:
                    return xa_air_r5ai_rounds(xa_air_r5ai_apply(fn, blks, nb, hit), al_wrap((rem - 1)))

def xa_air_opt_r5_unbox_affine_iv_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r5ai_rounds(fn, 2)

# local
def xa_air_r5scu_pure_op_p(op: str):
    return (
        al_equal(op, "l.shl") or
        (
            al_equal(op, "l.shr") or
            (
                al_equal(op, "l.sar") or
                (
                    al_equal(op, "l.add") or
                    (
                        al_equal(op, "l.sub") or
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
                                            (al_equal(op, "l.trunc") or (al_equal(op, "l.select") or al_equal(op, "h.const")))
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

# Collect `v -> blk-id` (or `'multi` if used in > 1 block) across all blocks & terminators.
# local
def xa_air_r5scu_use_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        vs = xa_air_r4jt_blk_vars(
            iv,
            0,
            al_len(iv),
            ({} if (tm is None) else xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {}))
        )
        return xa_air_r5scu_use_blks(blks, al_wrap((b + 1)), nb, xa_air_r5scu_mark_vs(map_keys(vs), b, m))

# Collect `v -> list of blk-ids` (up to 4) where `v` is used across all blocks & terminators (or `'many`).
# local
def xa_air_r5scu_mark_vs(ks, b: int, m):
    if (ks is None):
        return m
    else:
        v = head(ks)
        old = m.get(v)
        nw = (sym("many") if al_eq(old, sym("many")) else ([b] if (old is None) else (sym("many") if (xa_list_len(old) >= 4) else cons(b, old))))
        return xa_air_r5scu_mark_vs(tail(ks), b, map_put(m, v, nw))

# local
def xa_air_r5scu_all_cold_dom(tbs, b: int, blks: list[Any], nb: int, idom):
    if (tbs is None):
        return True
    else:
        tb = head(tbs)
        tblk = al_vec_ref(blks, tb)
        tiv = xa_air_blk_insts(tblk)
        if ((not al_num_eq(tb, b)) and
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "cold")) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler"))) and
            al_num_eq(xa_air_r5ua_prefix_end(tiv, 0, al_len(tiv)), 0) and
            al_truthy(xa_air_r1_dom_p(b, tb, idom, nb))):
            return xa_air_r5scu_all_cold_dom(tail(tbs), b, blks, nb, idom)
        else:
            return None

# Add `(cons orig-dst ins)` into `sink-m[tb]` for every cold block `tb` in `tbs`.
# local
def xa_air_r5scu_add_sinks(tbs, ins, d, sink_m):
    if (tbs is None):
        return sink_m
    else:
        tb = head(tbs)
        prev = sink_m.get(tb)
        return xa_air_r5scu_add_sinks(tail(tbs), ins, d, map_put(sink_m, tb, cons(cons(d, ins), (None if (prev is None) else prev))))

# local
def xa_air_r5scu_scan_iv(iv: list[Any], i: int, n: int, b: int, blks: list[Any], nb: int, idom, ub_m, fn, sink_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sink_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        tbs = (
            ub_m.get(d)
            if ((not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                (xa_air_inst_attrs(ins) is None) and
                al_truthy(xa_air_r5scu_pure_op_p(str(xa_air_inst_op(ins)))))
            else None
        )
        ok = (
            (
                (
                    xa_air_r2u_facts_clean_p(fn, blks, map_put({}, d, True))
                    if al_truthy(xa_air_r5scu_all_cold_dom(tbs, b, blks, nb, idom))
                    else None
                )
                if (not al_eq(tbs, sym("many")))
                else None
            )
            if pairp(tbs)
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_r5scu_scan_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ub_m, fn, sink_m, cons(ins, acc), chg)
        else:
            return xa_air_r5scu_scan_iv(iv, al_wrap((i + 1)), n, b, blks, nb, idom, ub_m, fn, xa_air_r5scu_add_sinks(tbs, ins, d, sink_m), acc, True)

# local
def xa_air_r5scu_rpo(rpo, blks: list[Any], nb: int, idom, ub_m, fn, edits, sink_m, chg):
    if (rpo is None):
        return [edits, sink_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blks, b)
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")):
            return xa_air_r5scu_rpo(tail(rpo), blks, nb, idom, ub_m, fn, edits, sink_m, chg)
        else:
            iv = xa_air_blk_insts(blk)
            r = xa_air_r5scu_scan_iv(iv, 0, al_len(iv), b, blks, nb, idom, ub_m, fn, sink_m, None, None)
            ed1 = (
                map_put(edits, b, xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ))
                if al_truthy(nth(2, r))
                else edits
            )
            return xa_air_r5scu_rpo(tail(rpo), blks, nb, idom, ub_m, fn, ed1, nth(1, r), (chg if al_truthy(chg) else nth(2, r)))

# Instantiate sunk instructions into cold block `b` with fresh SSA destination names (zero duplicate SSA defs across blocks!).
# local
def xa_air_r5scu_inst_sinks(sk, b: int, vt, taken, sm, acc):
    if (sk is None):
        return [reverse(acc), sm, taken]
    else:
        pr = head(sk)
        od = head(pr)
        ins = tail(pr)
        dty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))
        nd = xa_air_opt_loop_fresh_blk("_r5sc_", "", al_wrap((al_wrap((b * 64)) + al_len(taken))), vt, taken)
        as1 = xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None)
        ni = xa_air_mk_inst([[nd, dty]], xa_air_inst_op(ins), as1, None, xa_air_inst_src(ins), None)
        return xa_air_r5scu_inst_sinks(tail(sk), b, vt, map_put(taken, nd, True), map_put(sm, od, [sym("var"), nd]), cons(ni, acc))

# local
def xa_air_r5scu_apply_sinks(blks: list[Any], b: int, nb: int, sink_m, vt, taken, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        sk = sink_m.get(b)
        if (sk is None):
            return xa_air_r5scu_apply_sinks(blks, al_wrap((b + 1)), nb, sink_m, vt, taken, cons(blk, acc))
        else:
            ir = xa_air_r5scu_inst_sinks(reverse(sk), b, vt, taken, {}, None)
            sis = nth(0, ir)
            sm = nth(1, ir)
            tk1 = nth(2, ir)
            iv0 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm)
            n0 = al_len(iv0)
            tm0 = xa_air_blk_term(blk)
            tm1 = (
                None
                if (tm0 is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm0),
                    xa_air_opt_subst_ops(xa_air_term_args(tm0), sm, None),
                    xa_air_term_src(tm0),
                    xa_air_term_attrs(tm0)
                )
            )
            pe = xa_air_r5ua_prefix_end(iv0, 0, n0)
            pre = reverse(xa_air_opt_gvn_prefix(iv0, 0, pe, None))
            tail_2 = reverse(xa_air_opt_gvn_prefix(iv0, pe, n0, None))
            iv1 = xa_air_list_to_vec(xa_append_fast(pre, xa_append_fast(sis, tail_2)))
            nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk))
            return xa_air_r5scu_apply_sinks(blks, al_wrap((b + 1)), nb, sink_m, vt, tk1, cons(nbk, acc))

# local
def xa_air_r5scu_rounds(fn, rem: int):
    if (rem <= 0):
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
                ub_m = xa_air_r5scu_use_blks(blks, 0, nb, {})
                r = xa_air_r5scu_rpo(rpo, blks, nb, idom, ub_m, fn, {}, {}, None)
                if (not al_truthy(nth(2, r))):
                    return fn
                else:
                    b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, r), None)
                    b2 = xa_air_r5scu_apply_sinks(b1, 0, nb, nth(1, r), vt, {}, None)
                    return xa_air_r5scu_rounds(xa_air_opt_rebuild_fn(fn, b2), al_wrap((rem - 1)))

def xa_air_opt_r5_sink_cold_use_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r5scu_rounds(fn, 3)

def xa_air_opt_r5_post_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_opt_r5_untag_affine_fn(fn)
        f1b = (f1 if al_eq(f1, fn) else xa_air_opt_r4_i32_sar3_fn(xa_air_r2j_loop(f1, 16)))
        f2 = xa_air_opt_r5_stride_bce_fn(f1b)
        f3 = xa_air_opt_r5_unbox_bits_lh_fn(f2)
        f4 = xa_air_opt_r5_unbox_affine_iv_fn(f3)
        f5 = xa_air_opt_r5_i32_range_fuse_fn(f4)
        f6 = xa_air_opt_r5_cast_addr_fn(f5)
        f7 = xa_air_opt_r5_sink_cold_use_fn(f6)
        return f7

def xa_air_opt_r5_post_mod(fns):
    return fns

