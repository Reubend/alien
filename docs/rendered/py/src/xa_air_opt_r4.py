# [Alien pure view (python) | 222 fns, 0 structs | 0 effectful]
# effects: pmap=3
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# local
def xa_air_r4_no_reg_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (not al_truthy(xa_air_r2rl_no_reg_p(iv, 0, al_len(iv))))):
            return None
        else:
            return xa_air_r4_no_reg_p(blocks, al_wrap((b + 1)), nb)

# local
def xa_air_r4_collect_vars_wl(ops, wl, acc):
    if (ops is None):
        if (wl is None):
            return acc
        else:
            return xa_air_r4_collect_vars_wl(head(wl), tail(wl), acc)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            return xa_air_r4_collect_vars_wl(tail(ops), wl, map_put(acc, xa_air_v_op_arg1(a), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r4_collect_vars_wl(xa_air_v_op_arg2(a), cons(tail(ops), wl), acc)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r4_collect_vars_wl([nth(2, a)], cons(tail(ops), wl), acc)
        else:
            return xa_air_r4_collect_vars_wl(tail(ops), wl, acc)

# local
def xa_air_r4_collect_vars_ops(ops, acc):
    return xa_air_r4_collect_vars_wl(ops, None, acc)

# local
def xa_air_r4_inst_vars(ins, acc):
    return xa_air_r4_collect_vars_ops(xa_air_inst_args(ins), acc)

# local
def xa_air_r4_one_dst(ins):
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and (tail(ds) is None)):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# Return `(cons has-i32vec len-or--1)` from parameter `p`'s facts (fail-closed if no `(kind i32-vec)`).
# local
def xa_air_r4_param_i32vec_info(ps, vnm):
    if (ps is None):
        return cons(None, -1)
    elif al_equal(xa_air_v_param_name(head(ps)), vnm):
        if (xa_list_len(head(ps)) < 3):
            return cons(None, -1)
        else:
            return xa_air_r4_pvec_facts(nth(2, head(ps)), None, -1)
    else:
        return xa_air_r4_param_i32vec_info(tail(ps), vnm)

# local
def xa_air_r4_pvec_facts(fs, is_iv, lv: int):
    if (fs is None):
        return cons(is_iv, lv)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        al_num_eq(xa_list_len(head(fs)), 2) and
        al_equal(str(nth(1, head(fs))), "i32-vec")):
        return xa_air_r4_pvec_facts(tail(fs), True, lv)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "len-is") and
        al_num_eq(xa_list_len(head(fs)), 2) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        (nth(1, head(fs)) >= 0) and
        (nth(1, head(fs)) <= 1048576)):
        return xa_air_r4_pvec_facts(tail(fs), is_iv, nth(1, head(fs)))
    else:
        return xa_air_r4_pvec_facts(tail(fs), is_iv, lv)

# True when `base` is an entry parameter with `((len-is L) (kind i32-vec))` and `[off, off+4)` lies strictly in bounds.
# local
def xa_air_r4_i32vec_inbounds_p(fn, base, off: int):
    inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn), base)
    return (
        (
            al_bool((tail(inf) > 0)) and
            (
                al_bool((off >= 11)) and
                (
                    al_bool((off <= 1048576)) and
                    al_bool((al_wrap((off + 4)) <= al_wrap((11 + al_wrap((4 * tail(inf)))))))
                )
            )
        )
        if al_truthy(head(inf))
        else None
    )

# True when `ins` is a provably non-trapping, non-volatile `(l.load (type i32) base (i off))` on an in-bounds `i32-vec` param.
# local
def xa_air_r4sb0_safe_load_p(fn, ins):
    as_ = xa_air_inst_args(ins)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_air_r4_i32vec_inbounds_p(fn, xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))
                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                                else None
                            )
                            if al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32")
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type"))
                        else None
                    )
                    if al_num_eq(xa_list_len(as_), 3)
                    else None
                )
                if (xa_air_inst_facts(ins) is None)
                else None
            )
            if (xa_air_inst_attrs(ins) is None)
            else None
        )
        if al_equal(str(xa_air_inst_op(ins)), "l.load")
        else None
    )

# local
def xa_air_r4sb0_pure_op_p(op: str):
    return (
        al_equal(op, "l.sext") or
        (
            al_equal(op, "l.zext") or
            (
                al_equal(op, "l.trunc") or
                (
                    al_equal(op, "l.eq") or
                    (
                        al_equal(op, "l.ne") or
                        (
                            al_equal(op, "l.lt") or
                            (al_equal(op, "l.le") or (al_equal(op, "l.gt") or al_equal(op, "l.ge")))
                        )
                    )
                )
            )
        )
    )

# local
def xa_air_r4sb0_nontrap_alu_p(op: str):
    return (
        al_equal(op, "l.sar") or
        (
            al_equal(op, "l.shl") or
            (
                al_equal(op, "l.shr") or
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
                                    (al_equal(op, "l.sext") or (al_equal(op, "l.zext") or al_equal(op, "l.trunc")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# local
def xa_air_r4sb0_split_insts(fn, iv: list[Any], i: int, n: int, keep_vars, keep_acc, sink_acc):
    if (i >= n):
        return [True, reverse(keep_acc), reverse(sink_acc)]
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        op = str(xa_air_inst_op(ins))
        if al_truthy(xa_air_r4sd_store_p(ins)):
            return [None, None, None]
        elif ((not (d is None)) and (d in keep_vars)):
            return xa_air_r4sb0_split_insts(fn, iv, al_wrap((i + 1)), n, keep_vars, cons(ins, keep_acc), sink_acc)
        elif ((not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            (al_truthy(xa_air_r4sb0_pure_op_p(op)) or al_truthy(xa_air_r4sb0_safe_load_p(fn, ins)))):
            return xa_air_r4sb0_split_insts(fn, iv, al_wrap((i + 1)), n, keep_vars, keep_acc, cons(ins, sink_acc))
        else:
            return [None, None, None]

# Backward closure of `need` inside `iv[0 .. n - 1]`.
# local
def xa_air_r4sb0_keep_set(iv: list[Any], i: int, need):
    if (i < 0):
        return need
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        if ((not (d is None)) and (d in need)):
            return xa_air_r4sb0_keep_set(iv, al_wrap((i - 1)), xa_air_r4_inst_vars(ins, need))
        else:
            return xa_air_r4sb0_keep_set(iv, al_wrap((i - 1)), need)

# local
def xa_air_r4sb0_has_b1_p(is_):
    if (is_ is None):
        return None
    elif al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(head(is_))))), "b1"):
        return True
    else:
        return xa_air_r4sb0_has_b1_p(tail(is_))

# Append only across strictly non-trapping ALU/cast instructions that do not reference `dset` (preserves trap order!).
# local
def xa_air_r4sb0_can_append_p(iv: list[Any], i: int, n: int, dset):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        if ((not al_truthy(xa_air_r4sb0_nontrap_alu_p(str(xa_air_inst_op(ins))))) or
            al_truthy(xa_air_r4jt_overlap_p(map_keys(dset), xa_air_r4_inst_vars(ins, {})))):
            return None
        else:
            return xa_air_r4sb0_can_append_p(iv, al_wrap((i + 1)), n, dset)

# local
def xa_air_r4sb0_dsts_map(is_, m):
    if (is_ is None):
        return m
    else:
        d = xa_air_r4_one_dst(head(is_))
        return xa_air_r4sb0_dsts_map(tail(is_), (m if (d is None) else map_put(m, d, True)))

# local
def xa_air_r4sb0_clone_insts(is_, dren, vren, acc):
    if (is_ is None):
        return reverse(acc)
    else:
        ins = head(is_)
        d = xa_air_r4_one_dst(ins)
        dty = xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))
        nd = dren.get(d)
        nargs = xa_air_opt_subst_ops(xa_air_inst_args(ins), vren, None)
        return xa_air_r4sb0_clone_insts(tail(is_), dren, vren, cons(
            xa_air_mk_inst(
                [[nd, dty]],
                xa_air_inst_op(ins),
                nargs,
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            ),
            acc
        ))

# local
def xa_air_r4sb0_mk_vren(ks, sfx, m):
    if (ks is None):
        return m
    else:
        return xa_air_r4sb0_mk_vren(tail(ks), sfx, map_put(m, head(ks), [sym("var"), (head(ks) + sfx)]))

# local
def xa_air_r4sb0_mk_dren(ks, sfx, m):
    if (ks is None):
        return m
    else:
        return xa_air_r4sb0_mk_dren(tail(ks), sfx, map_put(m, head(ks), (head(ks) + sfx)))

# local
def xa_air_r4sb0_reach(wl, blocks: list[Any], bi, seen):
    if (wl is None):
        return seen
    else:
        b = head(wl)
        if (b in seen):
            return xa_air_r4sb0_reach(tail(wl), blocks, bi, seen)
        else:
            tm = xa_air_blk_term(al_vec_ref(blocks, b))
            tgs = (None if (tm is None) else xa_air_r2eq_targs(xa_air_term_args(tm), bi, None))
            return xa_air_r4sb0_reach(xa_rev_prepend(tgs, tail(wl)), blocks, bi, map_put(seen, b, True))

# local
def xa_air_r4sb0_disj_p(ks, m):
    if (ks is None):
        return True
    elif (head(ks) in m):
        return None
    else:
        return xa_air_r4sb0_disj_p(tail(ks), m)

# local
def xa_air_r4sb0_sub_subset(blocks: list[Any], b: int, nb: int, tset, sub_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif (not (b in tset)):
        return xa_air_r4sb0_sub_subset(blocks, al_wrap((b + 1)), nb, tset, sub_m, cons(al_vec_ref(blocks, b), acc))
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
        return xa_air_r4sb0_sub_subset(blocks, al_wrap((b + 1)), nb, tset, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))

def xa_air_opt_r4_sink_b0_cmp_fn(fn):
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
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                b0 = blks[0]
                iv0 = xa_air_blk_insts(b0)
                n0 = al_len(iv0)
                tm0 = xa_air_blk_term(b0)
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                if ((n0 < 4) or
                    (n0 > 8) or
                    (tm0 is None) or
                    (not al_equal(str(xa_air_term_op(tm0)), "br")) or
                    (not (xa_air_term_attrs(tm0) is None)) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))):
                    return fn
                else:
                    tas = xa_air_term_args(tm0)
                    if (not ((xa_list_len(tas) >= 3) and
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                        (xa_air_v_op_arg2(nth(1, tas)) is None) and
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                        (xa_air_v_op_arg2(nth(2, tas)) is None))):
                        return fn
                    else:
                        tid = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                        fid = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
                        keep_vs = xa_air_r4sb0_keep_set(iv0, al_wrap((n0 - 1)), map_put({}, xa_air_v_op_arg1(nth(0, tas)), True))
                        sp = xa_air_r4sb0_split_insts(fn, iv0, 0, n0, keep_vs, None, None)
                        sink_is = nth(2, sp)
                        if ((not al_truthy(nth(0, sp))) or
                            (sink_is is None) or
                            (not al_truthy(xa_air_r4sb0_has_b1_p(sink_is))) or
                            (tid is None) or
                            (fid is None) or
                            al_num_eq(tid, fid) or
                            (not al_num_eq(xa_list_len(preds_m.get(tid)), 1)) or
                            (not al_num_eq(xa_list_len(preds_m.get(fid)), 1)) or
                            pairp(xa_air_blk_params(al_vec_ref(blks, tid))) or
                            pairp(xa_air_blk_params(al_vec_ref(blks, fid))) or
                            (str(xa_air_blk_name(al_vec_ref(blks, tid))) in it) or
                            (str(xa_air_blk_name(al_vec_ref(blks, fid))) in it)):
                            return fn
                        else:
                            tset = xa_air_r4sb0_reach([tid], blks, bi, {})
                            fset = xa_air_r4sb0_reach([fid], blks, bi, {})
                            dset = xa_air_r4sb0_dsts_map(sink_is, {})
                            if ((0 in tset) or
                                (0 in fset) or
                                (not al_truthy(xa_air_r4sb0_disj_p(map_keys(tset), fset))) or
                                (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, dset)))):
                                return fn
                            else:
                                dks = map_keys(dset)
                                sfx = xa_air_r2_pick_sfx("_r4sk", dks, None, vt, bi, 0)
                                vren = xa_air_r4sb0_mk_vren(dks, sfx, {})
                                dren = xa_air_r4sb0_mk_dren(dks, sfx, {})
                                cl_sink = xa_air_r4sb0_clone_insts(sink_is, dren, vren, None)
                                nb0 = xa_air_mk_blk(
                                    0,
                                    xa_air_blk_name(b0),
                                    xa_air_blk_params(b0),
                                    xa_air_list_to_vec(nth(1, sp)),
                                    tm0,
                                    xa_air_blk_attrs(b0)
                                )
                                tblk = al_vec_ref(blks, tid)
                                tiv = xa_air_blk_insts(tblk)
                                ntblk = xa_air_mk_blk(
                                    tid,
                                    xa_air_blk_name(tblk),
                                    None,
                                    xa_air_list_to_vec(xa_append_fast(cl_sink, reverse(xa_air_opt_gvn_prefix(tiv, 0, al_len(tiv), None)))),
                                    xa_air_blk_term(tblk),
                                    xa_air_blk_attrs(tblk)
                                )
                                fblk = al_vec_ref(blks, fid)
                                fiv = xa_air_blk_insts(fblk)
                                fiv_l = reverse(xa_air_opt_gvn_prefix(fiv, 0, al_len(fiv), None))
                                app_f = xa_air_r4sb0_can_append_p(fiv, 0, al_len(fiv), dset)
                                nfblk = xa_air_mk_blk(
                                    fid,
                                    xa_air_blk_name(fblk),
                                    None,
                                    xa_air_list_to_vec((xa_append_fast(fiv_l, sink_is) if al_truthy(app_f) else xa_append_fast(sink_is, fiv_l))),
                                    xa_air_blk_term(fblk),
                                    xa_air_blk_attrs(fblk)
                                )
                                b1 = xa_air_r2_apply_edits(
                                    blks,
                                    0,
                                    nb,
                                    map_put(map_put(map_put({}, 0, nb0), tid, ntblk), fid, nfblk),
                                    None
                                )
                                b2 = xa_air_r4sb0_sub_subset(b1, 0, nb, tset, vren, None)
                                return xa_air_opt_rebuild_fn(fn, b2)

# local
def xa_air_r4d2_drop_nth(xs, k: int, i: int, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(i, k):
        return xa_air_r4d2_drop_nth(tail(xs), k, al_wrap((i + 1)), acc)
    else:
        return xa_air_r4d2_drop_nth(tail(xs), k, al_wrap((i + 1)), cons(head(xs), acc))

# local
def xa_air_r4d2_find_sub_k(iv: list[Any], i: int, n: int, l0_nm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        as_ = xa_air_inst_args(ins)
        if ((not (d is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.sub") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), l0_nm) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) > 0)):
            return cons(d, xa_air_v_op_arg1(nth(1, as_)))
        else:
            return xa_air_r4d2_find_sub_k(iv, al_wrap((i + 1)), n, l0_nm)

# Find single backedge block jumping to `hnm` passing `(l.fix.word (l.sub l0-nm step))` at `pidx`.
# local
def xa_air_r4d2_find_backedge(blocks: list[Any], b: int, nb: int, hnm, pidx: int, l0_nm, step: int, found):
    if (b >= nb):
        return found
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump")):
            bref = head(xa_air_term_args(tm))
            if (not al_equal(str(xa_air_v_op_arg1(bref)), hnm)):
                return xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, found)
            elif (not (found is None)):
                return sym("multi")
            else:
                bargs = xa_air_v_op_arg2(bref)
                iv = xa_air_blk_insts(blk)
                ak = (nth(pidx, bargs) if (pidx < xa_list_len(bargs)) else None)
                ok = (
                    (
                        xa_air_r4d2_is_fix_sub_p(iv, xa_air_v_op_arg1(ak), l0_nm, step)
                        if al_eq(xa_air_v_op_tag(ak), sym("var"))
                        else None
                    )
                    if (not (ak is None))
                    else None
                )
                if al_truthy(ok):
                    return xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, cons(b, bargs))
                else:
                    return sym("multi")
        else:
            return xa_air_r4d2_find_backedge(blocks, al_wrap((b + 1)), nb, hnm, pidx, l0_nm, step, found)

# local
def xa_air_r4d2_is_fix_sub_p(iv: list[Any], vnm, l0_nm, step: int):
    def_m = xa_air_r4d2_iv_defs(iv, 0, al_len(iv), {})
    fi = def_m.get(vnm)
    if ((not (fi is None)) and
        al_equal(str(xa_air_inst_op(fi)), "l.fix.word") and
        al_num_eq(xa_list_len(xa_air_inst_args(fi)), 1) and
        al_eq(xa_air_v_op_tag(head(xa_air_inst_args(fi))), sym("var"))):
        si = def_m.get(xa_air_v_op_arg1(head(xa_air_inst_args(fi))))
        return (
            al_bool((not (si is None))) and
            (
                al_equal(str(xa_air_inst_op(si)), "l.sub") and
                (
                    al_bool(al_num_eq(xa_list_len(xa_air_inst_args(si)), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(si))), l0_nm) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(si))), step)
                            )
                        )
                    )
                )
            )
        )
    else:
        return None

# local
def xa_air_r4d2_iv_defs(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        return xa_air_r4d2_iv_defs(iv, al_wrap((i + 1)), n, (m if (d is None) else map_put(m, d, ins)))

# Verify `jargs` matches `dsts` in exact 1-to-1 order (`(var d0) ... (var d_{k-1})`).
# local
def xa_air_r4d2_args_match_dsts(dsts, jargs):
    if ((dsts is None) and (jargs is None)):
        return True
    elif ((dsts is None) or (jargs is None)):
        return None
    elif (al_eq(xa_air_v_op_tag(head(jargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(jargs)), xa_air_v_dst_name(head(dsts)))):
        return xa_air_r4d2_args_match_dsts(tail(dsts), tail(jargs))
    else:
        return None

# Verify none of `dsts` escape `sid` (only used inside `sid`'s `(jump cont d0 ...)` so cloning `cins` keeps SSA dominance).
# local
def xa_air_r4d2_dsts_local_p(dsts, blocks: list[Any], nb: int, sid: int):
    if (dsts is None):
        return True
    elif al_truthy(xa_air_r4jp_uses_outside_p(blocks, 0, nb, sid, {}, xa_air_v_dst_name(head(dsts)))):
        return None
    else:
        return xa_air_r4d2_dsts_local_p(tail(dsts), blocks, nb, sid)

# Strictly validate `rec_blk` -> `(br (l.eq lsub K) peeled slow)` where `slow` has sole pred `rec_blk`, 0 params,
# 1 inst `cins = (call fname ... (l.fix.word lsub) ...)` and `(jump cont d0 ... d_{nrets-1})` with all `d_i` local to `slow`.
# local
def xa_air_r4d2_match_slow(rblk, rec_id: int, blocks: list[Any], nb: int, bi, preds_m, fname, np: int, nrets: int, pidx: int, lsub_nm, kval: int):
    riv = xa_air_blk_insts(rblk)
    rtm = xa_air_blk_term(rblk)
    rdefs = xa_air_r4d2_iv_defs(riv, 0, al_len(riv), {})
    if ((rtm is None) or
        (not al_equal(str(xa_air_term_op(rtm)), "br")) or
        (not (xa_air_term_attrs(rtm) is None))):
        return None
    else:
        tas = xa_air_term_args(rtm)
        ci = (
            rdefs.get(xa_air_v_op_arg1(nth(0, tas)))
            if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
            else None
        )
        cas = (
            xa_air_inst_args(ci)
            if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.eq"))
            else None
        )
        c_ok = (
            al_bool(al_num_eq(xa_list_len(cas), 2)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                (
                    al_equal(xa_air_v_op_arg1(nth(0, cas)), lsub_nm) and
                    (
                        al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(1, cas)), kval) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                                (
                                    al_bool((xa_air_v_op_arg2(nth(1, tas)) is None)) and
                                    (
                                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                                        al_bool((xa_air_v_op_arg2(nth(2, tas)) is None))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        sid = (bi.get(str(xa_air_v_op_arg1(nth(2, tas)))) if al_truthy(c_ok) else None)
        if ((sid is None) or (not al_equal(preds_m.get(sid), [rec_id]))):
            return None
        else:
            sblk = al_vec_ref(blocks, sid)
            siv = xa_air_blk_insts(sblk)
            stm = xa_air_blk_term(sblk)
            if (pairp(xa_air_blk_params(sblk)) or
                (not al_num_eq(al_len(siv), 1)) or
                (stm is None) or
                (not al_equal(str(xa_air_term_op(stm)), "jump")) or
                (not (xa_air_term_attrs(stm) is None))):
                return None
            else:
                cins = siv[0]
                as_ = xa_air_inst_args(cins)
                jref = head(xa_air_term_args(stm))
                cargs = (tail(as_) if pairp(as_) else None)
                ak = (nth(pidx, cargs) if (pidx < xa_list_len(cargs)) else None)
                fwi = (
                    rdefs.get(xa_air_v_op_arg1(ak))
                    if ((not (ak is None)) and al_eq(xa_air_v_op_tag(ak), sym("var")))
                    else None
                )
                ak_ok = (
                    al_bool((not (fwi is None))) and
                    (
                        al_equal(str(xa_air_inst_op(fwi)), "l.fix.word") and
                        (
                            al_bool(al_num_eq(xa_list_len(xa_air_inst_args(fwi)), 1)) and
                            (
                                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(fwi))), sym("var")) and
                                al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(fwi))), lsub_nm)
                            )
                        )
                    )
                )
                if (al_truthy(ak_ok) and
                    al_equal(str(xa_air_inst_op(cins)), "call") and
                    al_num_eq(xa_list_len(xa_air_inst_dsts(cins)), nrets) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
                    al_num_eq(xa_list_len(cargs), np) and
                    (xa_air_inst_facts(cins) is None) and
                    al_truthy(xa_air_r4d2_args_match_dsts(xa_air_inst_dsts(cins), xa_air_v_op_arg2(jref))) and
                    al_truthy(xa_air_r4d2_dsts_local_p(xa_air_inst_dsts(cins), blocks, nb, sid))):
                    return [sid, cins, jref]
                else:
                    return None

# Rebuild raw-mv `abi` attr with parameter `pidx` dropped (7 -> 6 params so 100% fits in SysV registers!).
# local
def xa_air_r4d2_drop_abi_param(attrs, pidx: int, acc):
    if (attrs is None):
        return reverse(acc)
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(str(head(a)), "abi") and pairp(tail(a)) and pairp(head(tail(a)))):
            spec = head(tail(a))
            tag = nth(0, spec)
            ps = nth(1, spec)
            rs = nth(2, spec)
            ps1 = (
                cons(head(ps), xa_air_r4d2_drop_nth(tail(ps), pidx, 0, None))
                if (pairp(ps) and al_equal(str(head(ps)), "params"))
                else ps
            )
            return xa_air_r4d2_drop_abi_param(tail(attrs), pidx, cons(["abi", [tag, ps1, rs]], acc))
        else:
            return xa_air_r4d2_drop_abi_param(tail(attrs), pidx, cons(a, acc))

# Check whether `fn` qualifies for 6-arg constant-step specialization (`F__r4d2` & `F__r4d3`).
# local
def xa_air_r4d2_match(fn, fn_names):
    at = xa_air_fn_attrs(fn)
    fname = str(xa_air_fn_name(fn))
    ps = xa_air_fn_params(fn)
    np = xa_list_len(ps)
    nrets = xa_list_len(xa_air_fn_rets(fn))
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_truthy(xa_air_v_has_attr_p(at, "raw-mv"))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        (not (al_truthy(xa_air_v_has_attr_p(at, "closed-world")) or
            al_truthy(xa_air_v_has_attr_p(at, "mod-local")))) or
        (not al_num_eq(np, 7)) or
        (nrets < 2) or
        ((fname + "__r4d2") in fn_names) or
        ((fname + "__r4d3") in fn_names)):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        bi = xa_air_fn_blkidx(fn)
        if ((nb < 6) or (not al_truthy(xa_air_r4_no_reg_p(blocks, 0, nb)))):
            return None
        else:
            pri = xa_air_opt_blks_pri(blocks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return None
            else:
                it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
                spec = xa_air_r4ml_match_entry(fn, blocks, bi, it)
                if (spec is None):
                    return None
                else:
                    pidx = nth(0, spec)
                    kval = nth(1, spec)
                    base_id = nth(2, spec)
                    rec_id = nth(3, spec)
                    bset = nth(4, spec)
                    l0_nm = nth(5, spec)
                    b0 = blocks[0]
                    iv0 = xa_air_blk_insts(b0)
                    pknm = xa_air_v_param_name(nth(pidx, ps))
                    rblk = al_vec_ref(blocks, rec_id)
                    riv = xa_air_blk_insts(rblk)
                    sub = xa_air_r4d2_find_sub_k(riv, 0, al_len(riv), l0_nm)
                    if ((sub is None) or
                        (not al_num_eq(al_len(iv0), 2)) or
                        al_truthy(xa_air_r4jp_iv_uses(iv0, 1, 2, pknm)) or
                        al_truthy(xa_air_r4jp_uses_outside_p(blocks, 0, nb, 0, {}, pknm))):
                        return None
                    else:
                        lsub_nm = head(sub)
                        step = tail(sub)
                        k2 = (kval + step)
                        s2 = (step * 2)
                        k3 = (kval + s2)
                        k_ok = (
                            (
                                (
                                    (
                                        (
                                            (al_bool(al_num_eq((kval & 7), 0)) and al_bool(al_num_eq((step & 7), 0)))
                                            if al_truthy(xa_air_s3_fixnum_p(k3))
                                            else None
                                        )
                                        if al_truthy(xa_air_s3_fixnum_p(s2))
                                        else None
                                    )
                                    if al_truthy(xa_air_s3_fixnum_p(k2))
                                    else None
                                )
                                if al_truthy(xa_air_s3_fixnum_p(step))
                                else None
                            )
                            if al_truthy(xa_air_s3_fixnum_p(kval))
                            else None
                        )
                        be = (
                            xa_air_r4d2_find_backedge(blocks, 1, nb, str(xa_air_blk_name(b0)), pidx, l0_nm, step, None)
                            if al_truthy(k_ok)
                            else None
                        )
                        be_ok = (
                            (
                                (
                                    (
                                        xa_air_r2u_facts_clean_p(
                                            fn,
                                            blocks,
                                            xa_air_r4jt_pnames(xa_air_blk_params(b0), map_put({}, l0_nm, True))
                                        )
                                        if (not (str(xa_air_blk_name(b0)) in it))
                                        else None
                                    )
                                    if al_equal(preds_m.get(0), [head(be)])
                                    else None
                                )
                                if (not al_eq(be, sym("multi")))
                                else None
                            )
                            if (not (be is None))
                            else None
                        )
                        sl = (
                            xa_air_r4d2_match_slow(rblk, rec_id, blocks, nb, bi, preds_m, fname, np, nrets, pidx, lsub_nm, kval)
                            if al_truthy(be_ok)
                            else None
                        )
                        if ((sl is None) or (str(xa_air_blk_name(al_vec_ref(blocks, nth(0, sl)))) in it)):
                            return None
                        else:
                            return [pidx, kval, step, base_id, rec_id, bset, l0_nm, lsub_nm, be, sl]

# Build `F__r4d2` (`p_k = K + step`, 6 params, 0 calls, 0 loops) or `F__r4d3` (`K + 2*step`, 6 params, calls `F__r4d2`).
# local
def xa_air_r4d2_build_spec(fn, spec, sname, kconst: int, next_call_nm):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    bi = xa_air_fn_blkidx(fn)
    pidx = nth(0, spec)
    kval = nth(1, spec)
    base_id = nth(3, spec)
    bset = nth(5, spec)
    l0_nm = nth(6, spec)
    be = nth(8, spec)
    be_id = head(be)
    be_args = tail(be)
    sl = nth(9, spec)
    sl_id = nth(0, sl)
    sl_ins = nth(1, sl)
    b0 = blocks[0]
    ps0 = xa_air_blk_params(b0)
    ps6 = xa_air_r4d2_drop_nth(ps0, pidx, 0, None)
    fn_at6 = xa_air_r4d2_drop_abi_param(xa_air_fn_attrs(fn), pidx, None)
    k_ins = xa_air_mk_inst(
        [[l0_nm, "i64"]],
        "l.add",
        [[sym("imm-i"), kconst], [sym("imm-i"), 0]],
        None,
        None,
        None
    )
    i1_b0 = xa_air_blk_insts(b0)[1]
    nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        ps6,
        xa_air_list_to_vec([k_ins, i1_b0]),
        xa_air_blk_term(b0),
        xa_air_r2u_strip_lh(xa_air_blk_attrs(b0), None)
    )
    be_blk = al_vec_ref(blocks, be_id)
    be6 = xa_air_r4d2_drop_nth(be_args, pidx, 0, None)
    if (not (next_call_nm is None)):
        sl_args6 = xa_air_r4d2_drop_nth(tail(xa_air_inst_args(sl_ins)), pidx, 0, None)
        sl_at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, None)
        sl_ins6 = xa_air_mk_inst(
            xa_air_inst_dsts(sl_ins),
            "call",
            cons([sym("imm-sym"), next_call_nm], sl_args6),
            None,
            xa_air_inst_src(sl_ins),
            sl_at6
        )
        nsl = xa_air_mk_blk(
            sl_id,
            xa_air_blk_name(al_vec_ref(blocks, sl_id)),
            None,
            xa_air_list_to_vec([sl_ins6]),
            xa_air_blk_term(al_vec_ref(blocks, sl_id)),
            None
        )
        be_tc = xa_air_mk_term("tailcall", cons([sym("imm-sym"), next_call_nm], be6), None, sl_at6)
        nbe = xa_air_mk_blk(
            be_id,
            xa_air_blk_name(be_blk),
            xa_air_blk_params(be_blk),
            xa_air_blk_insts(be_blk),
            be_tc,
            xa_air_blk_attrs(be_blk)
        )
        b1 = xa_air_r2_apply_edits(
            blocks,
            0,
            nb,
            map_put(map_put(map_put({}, 0, nb0), sl_id, nsl), be_id, nbe),
            None
        )
        sfn = xa_air_mk_fn(
            sname,
            ps6,
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            b1,
            {},
            None,
            {},
            fn_at6
        )
        return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b1)))
    else:
        bbids = map_keys(bset)
        ds = xa_air_r2eq_dset(bbids, blocks, {}, {})
        dset = head(ds)
        bset_n = tail(ds)
        sfx = xa_air_r2_pick_sfx("_r4d2", map_keys(dset), map_keys(bset_n), vt, bi, 0)
        vren = xa_air_r2u_build_vren(map_keys(dset), sfx, {})
        pmap0 = xa_air_r2j_bind_params(ps6, be6, {})
        pmap = map_put(pmap0, l0_nm, [sym("imm-i"), kval])
        clones = xa_air_r4d2_clone_base(bbids, blocks, vren, bset_n, sfx, pmap, None)
        nbe = xa_air_mk_blk(
            be_id,
            xa_air_blk_name(be_blk),
            xa_air_blk_params(be_blk),
            xa_air_blk_insts(be_blk),
            xa_air_mk_term(
                "jump",
                [[sym("blk-ref"), (str(xa_air_blk_name(al_vec_ref(blocks, base_id))) + sfx), None]],
                None,
                None
            ),
            xa_air_blk_attrs(be_blk)
        )
        b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put(map_put({}, 0, nb0), be_id, nbe), None)
        b2 = xa_air_opt_l_append_blks(b1, 0, nb, clones, None)
        sfn = xa_air_mk_fn(
            sname,
            ps6,
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            b2,
            {},
            None,
            {},
            fn_at6
        )
        return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(sfn, b2)))

# local
def xa_air_r4d2_clone_base(bbids, blocks: list[Any], vren, bset_n, sfx, pmap, acc):
    if (bbids is None):
        return reverse(acc)
    else:
        b = head(bbids)
        blk = al_vec_ref(blocks, b)
        bnm = (str(xa_air_blk_name(blk)) + sfx)
        ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None)
        iv0 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            al_len(xa_air_blk_insts(blk)),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        )
        iv1 = xa_air_r2rl_sub_insts(iv0, pmap)
        tm = xa_air_blk_term(blk)
        targs1 = xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            pmap,
            None
        )
        tm1 = xa_air_mk_term(xa_air_term_op(tm), targs1, xa_air_term_src(tm), xa_air_term_attrs(tm))
        return xa_air_r4d2_clone_base(tail(bbids), blocks, vren, bset_n, sfx, pmap, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)), acc))

# Dispatch `sl_blk` in original `F`: `lsub == K+step -> F__r4d2`, `lsub == K+2*step -> F__r4d3`, else `F`!
# local
def xa_air_r4d2_patch_orig(fn, spec, d2nm, d3nm):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    bi = xa_air_fn_blkidx(fn)
    pidx = nth(0, spec)
    kval = nth(1, spec)
    step = nth(2, spec)
    lsub_nm = nth(7, spec)
    sl = nth(9, spec)
    sl_id = nth(0, sl)
    sl_ins = nth(1, sl)
    sl_jref = nth(2, sl)
    sl_blk = al_vec_ref(blocks, sl_id)
    args6 = xa_air_r4d2_drop_nth(tail(xa_air_inst_args(sl_ins)), pidx, 0, None)
    at6 = xa_air_r4d2_drop_abi_param(xa_air_inst_attrs(sl_ins), pidx, None)
    c2nm = xa_air_opt_loop_fresh_blk("_r4d2c_", "", 0, vt, {})
    c3nm = xa_air_opt_loop_fresh_blk("_r4d3c_", "", 0, vt, map_put({}, c2nm, True))
    fd2 = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(sl_ins), vt, map_put(map_put({}, c2nm, True), c3nm, True), 10, None, None)
    fd3 = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(sl_ins), vt, nth(2, fd2), 20, None, None)
    b2nm = xa_air_opt_loop_fresh_blk("r4d2_c_", "", 0, bi, {})
    b3chk = xa_air_opt_loop_fresh_blk("r4d3_k_", "", 0, bi, map_put({}, b2nm, True))
    b3nm = xa_air_opt_loop_fresh_blk("r4d3_c_", "", 0, bi, map_put(map_put({}, b2nm, True), b3chk, True))
    brnm = xa_air_opt_loop_fresh_blk(
        "r4d2_r_",
        "",
        0,
        bi,
        map_put(map_put(map_put({}, b2nm, True), b3chk, True), b3nm, True)
    )
    cnm = str(xa_air_v_op_arg1(sl_jref))
    nsl = xa_air_mk_blk(
        sl_id,
        xa_air_blk_name(sl_blk),
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[c2nm, "b1"]],
                    "l.eq",
                    [[sym("var"), lsub_nm], [sym("imm-i"), al_wrap((kval + step))]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), c2nm], [sym("blk-ref"), b2nm, None], [sym("blk-ref"), b3chk, None]],
            None,
            None
        ),
        None
    )
    bd2 = xa_air_mk_blk(
        -1,
        b2nm,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    nth(0, fd2),
                    "call",
                    cons([sym("imm-sym"), d2nm], args6),
                    None,
                    xa_air_inst_src(sl_ins),
                    at6
                )
            ]
        ),
        xa_air_mk_term("jump", [[sym("blk-ref"), cnm, nth(1, fd2)]], None, None),
        None
    )
    bk3 = xa_air_mk_blk(
        -1,
        b3chk,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[c3nm, "b1"]],
                    "l.eq",
                    [[sym("var"), lsub_nm], [sym("imm-i"), al_wrap((kval + al_wrap((step * 2))))]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), c3nm], [sym("blk-ref"), b3nm, None], [sym("blk-ref"), brnm, None]],
            None,
            None
        ),
        None
    )
    bd3 = xa_air_mk_blk(
        -1,
        b3nm,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    nth(0, fd3),
                    "call",
                    cons([sym("imm-sym"), d3nm], args6),
                    None,
                    xa_air_inst_src(sl_ins),
                    at6
                )
            ]
        ),
        xa_air_mk_term("jump", [[sym("blk-ref"), cnm, nth(1, fd3)]], None, None),
        None
    )
    brec = xa_air_mk_blk(-1, brnm, None, xa_air_blk_insts(sl_blk), xa_air_blk_term(sl_blk), None)
    b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, sl_id, nsl), None)
    b2 = xa_air_opt_l_append_blks(b1, 0, nb, [bd2, bk3, bd3, brec], None)
    return xa_air_opt_rebuild_fn(fn, b2)

# local
def xa_air_r4d2_fn_names(fns, m):
    if (fns is None):
        return m
    else:
        return xa_air_r4d2_fn_names(tail(fns), map_put(m, str(xa_air_fn_name(head(fns))), True))

# local
def xa_air_r4d2_mod_loop(fns, fn_names, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        spec = xa_air_r4d2_match(fn, fn_names)
        if (spec is None):
            return xa_air_r4d2_mod_loop(tail(fns), fn_names, cons(fn, acc))
        else:
            blks = xa_air_fn_blocks(fn)
            pknm = xa_air_v_param_name(nth(nth(0, spec), xa_air_fn_params(fn)))
            if al_truthy(xa_air_r4jp_uses_outside_p(blks, 0, al_len(blks), 0, {}, pknm)):
                return xa_air_r4d2_mod_loop(tail(fns), fn_names, cons(fn, acc))
            else:
                fname = str(xa_air_fn_name(fn))
                d2nm = (fname + "__r4d2")
                d3nm = (fname + "__r4d3")
                kval = nth(1, spec)
                step = nth(2, spec)
                f_d2 = xa_air_opt_r4_split_enum_fn(xa_air_r4d2_build_spec(fn, spec, d2nm, al_wrap((kval + step)), None))
                f_d3 = xa_air_r4d2_build_spec(fn, spec, d3nm, al_wrap((kval + al_wrap((step * 2)))), d2nm)
                fn1 = xa_air_r4d2_patch_orig(fn, spec, d2nm, d3nm)
                return xa_air_r4d2_mod_loop(tail(fns), map_put(map_put(fn_names, d2nm, True), d3nm, True), cons(f_d3, cons(f_d2, cons(fn1, acc))))

def xa_air_opt_r4_spec_rec_d2_fns(fns):
    return xa_air_r4d2_mod_loop(fns, xa_air_r4d2_fn_names(fns, {}), None)

# local
def xa_air_r4sd_store_p(ins):
    op = str(xa_air_inst_op(ins))
    return (
        al_equal(op, "l.store") or
        (
            al_equal(op, "l.storex") or
            (
                al_equal(op, "v.store") or
                (
                    al_equal(op, "call") or
                    (
                        al_equal(op, "call.u") or
                        (
                            al_equal(op, "call.ind") or
                            (
                                al_equal(op, "call.rt") or
                                (
                                    al_equal(op, "l.alloc") or
                                    (al_equal(op, "l.gc.wb") or (al_equal(op, "l.atomic.cas") or al_equal(op, "l.atomic.rmw")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# local
def xa_air_r4ss_neg_cmp_op(op: str):
    if al_equal(op, "l.ge"):
        return "l.lt"
    elif al_equal(op, "l.lt"):
        return "l.ge"
    elif al_equal(op, "l.gt"):
        return "l.le"
    elif al_equal(op, "l.le"):
        return "l.gt"
    elif al_equal(op, "l.eq"):
        return "l.ne"
    elif al_equal(op, "l.ne"):
        return "l.eq"
    elif al_equal(op, "l.uge"):
        return "l.ult"
    elif al_equal(op, "l.ult"):
        return "l.uge"
    elif al_equal(op, "l.ugt"):
        return "l.ule"
    elif al_equal(op, "l.ule"):
        return "l.ugt"
    else:
        return ""

# local
def xa_air_r4ss_op_key(op):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        s = str(xa_air_v_op_arg1(op))
        return ("v" + (str(al_len(s)) + (":" + s)))
    elif al_eq(tg, sym("imm-i")):
        return ("i:" + str(xa_air_v_op_arg1(op)))
    else:
        return ""

# local
def xa_air_r4ss_cmp_key(op: str, a, b):
    ka = xa_air_r4ss_op_key(a)
    kb = xa_air_r4ss_op_key(b)
    if (al_equal(ka, "") or al_equal(kb, "")):
        return ""
    else:
        return (op + ("|" + (ka + ("|" + kb))))

# local
def xa_air_r4ss_sel_key(dty: str, c, a, b):
    kc = xa_air_r4ss_op_key(c)
    ka = xa_air_r4ss_op_key(a)
    kb = xa_air_r4ss_op_key(b)
    if (al_equal(kc, "") or al_equal(ka, "") or al_equal(kb, "")):
        return ""
    else:
        return (dty + ("|" + (kc + ("|" + (ka + ("|" + kb))))))

# Collect block-level `def-blk`, `cmp-m` (integer compares only!), `sel-m`, `ldx-m` (unattributed `i32` loads on
# writable `i32-vec` params), and `tm` (ONLY exact width-preserving `l.sext i64 (i32)` and `l.trunc i32 (i64)`!).
# local
def xa_air_r4ss_int_op_p(op, vt):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        return True
    elif al_eq(tg, sym("var")):
        ty = str(xa_air_v_op_type(op, vt))
        return (al_equal(ty, "i64") or (al_equal(ty, "i32") or (al_equal(ty, "i16") or al_equal(ty, "i8"))))
    else:
        return None

# local
def xa_air_r4ss_scan_inst(fn, vt, iv: list[Any], i: int, n: int, b: int, db, cm, sm, lm, tm):
    if (i >= n):
        return [db, cm, sm, lm, tm]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (d is None):
            return xa_air_r4ss_scan_inst(fn, vt, iv, al_wrap((i + 1)), n, b, db, cm, sm, lm, tm)
        else:
            db1 = map_put(db, d, b)
            cm1 = (
                map_put(cm, d, [op, nth(0, as_), nth(1, as_)])
                if ((not al_equal(xa_air_r4ss_neg_cmp_op(op), "")) and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_truthy(xa_air_r4ss_int_op_p(nth(0, as_), vt)) and
                    al_truthy(xa_air_r4ss_int_op_p(nth(1, as_), vt)))
                else cm
            )
            sm1 = (
                map_put(sm, d, [nth(0, as_), nth(1, as_), nth(2, as_)])
                if (al_equal(op, "l.select") and
                    al_num_eq(xa_list_len(as_), 3) and
                    (xa_air_inst_facts(ins) is None))
                else sm
            )
            lm1 = (
                (
                    lambda kb, ki:
                        map_put(lm, d, [
                            b,
                            xa_air_v_op_arg1(nth(1, as_)),
                            (kb + ("|" + (ki + ("|" + (str(xa_air_v_op_arg1(nth(3, as_))) + ("|" + str(xa_air_v_op_arg1(nth(4, as_)))))))))
                        ])
                )(xa_air_r4ss_op_key(nth(1, as_)), xa_air_r4ss_op_key(nth(2, as_)))
                if (al_equal(op, "l.loadx") and
                    (xa_air_inst_attrs(ins) is None) and
                    al_num_eq(xa_list_len(as_), 5) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                    al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
                    al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
                    al_truthy(head(xa_air_r4_param_i32vec_info(xa_air_fn_params(fn), xa_air_v_op_arg1(nth(1, as_))))))
                else lm
            )
            tm1 = (map_put(tm, d, cons(sym("sx64"), xa_air_v_op_arg1(nth(1, as_)))) if (al_equal(op, "l.sext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i32")) else (map_put(tm, d, cons(sym("tr32"), xa_air_v_op_arg1(nth(1, as_)))) if (al_equal(op, "l.trunc") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_equal(str(xa_air_v_op_type(nth(1, as_), vt)), "i64")) else tm))
            return xa_air_r4ss_scan_inst(fn, vt, iv, al_wrap((i + 1)), n, b, db1, cm1, sm1, lm1, tm1)

# local
def xa_air_r4ss_scan_blks(fn, vt, blocks: list[Any], b: int, nb: int, db, cm, sm, lm, tm):
    if (b >= nb):
        return [db, cm, sm, lm, tm]
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r4ss_scan_inst(fn, vt, iv, 0, al_len(iv), b, db, cm, sm, lm, tm)
        return xa_air_r4ss_scan_blks(fn, vt, blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r), nth(4, r))

# local
def xa_air_r4ss_blk_writes_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return None
    elif al_truthy(xa_air_r4sd_store_p(al_vec_ref(iv, i))):
        return True
    else:
        return xa_air_r4ss_blk_writes_p(iv, al_wrap((i + 1)), n)

# True when no instruction in `iv[lo .. hi - 1]` writes memory or calls.
# local
def xa_air_r4ss_range_clean_p(iv: list[Any], lo: int, hi: int):
    if (lo >= hi):
        return True
    elif al_truthy(xa_air_r4sd_store_p(al_vec_ref(iv, lo))):
        return None
    else:
        return xa_air_r4ss_range_clean_p(iv, al_wrap((lo + 1)), hi)

# Reverse-BFS from `preds[cur]` back to `ld-b`, ensuring zero writes/calls occur on any path `(ld-b -> ... -> cur)`.
# local
def xa_air_r4ss_paths_clean_p(wl, ld_b: int, blocks: list[Any], preds_m, seen, fuel: int):
    if (wl is None):
        return True
    elif (fuel <= 0):
        return None
    else:
        b = head(wl)
        if (al_num_eq(b, ld_b) or (b in seen)):
            return xa_air_r4ss_paths_clean_p(tail(wl), ld_b, blocks, preds_m, seen, fuel)
        elif al_truthy(xa_air_r4ss_blk_writes_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))))):
            return None
        else:
            ps = preds_m.get(b)
            if (ps is None):
                return None
            else:
                return xa_air_r4ss_paths_clean_p(xa_rev_prepend(ps, tail(wl)), ld_b, blocks, preds_m, map_put(seen, b, True), al_wrap((fuel - 1)))

# Resolve ONLY direct `ld` or exact identity `(l.trunc i32 (l.sext i64 ld))` back to `lm` entry.
# local
def xa_air_r4ss_ld_of(v, lm, tm):
    if (v in lm):
        return lm.get(v)
    elif ((v in tm) and al_eq(head(tm.get(v)), sym("tr32"))):
        s = tm.get(tail(tm.get(v)))
        if ((not (s is None)) and al_eq(head(s), sym("sx64")) and (tail(s) in lm)):
            return lm.get(tail(s))
        else:
            return None
    else:
        return None

# Walk block `b` in RPO order: fold negated-cond nested selects, CSE dominating selects, drop redundant same-val `l.storex`.
# local
def xa_air_r4ss_rw_insts(iv: list[Any], i: int, n: int, b: int, blocks: list[Any], preds_m, idom, nb: int, cm, sm, lm, tm, sel_dom, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), sel_dom, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(op, "l.storex") and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 6) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var"))):
            kb = xa_air_r4ss_op_key(nth(1, as_))
            ki = xa_air_r4ss_op_key(nth(2, as_))
            skey = (kb + ("|" + (ki + ("|" + (str(xa_air_v_op_arg1(nth(3, as_))) + ("|" + str(xa_air_v_op_arg1(nth(4, as_)))))))))
            ld = xa_air_r4ss_ld_of(xa_air_v_op_arg1(nth(5, as_)), lm, tm)
            same_p = (
                (
                    (
                        (
                            xa_air_r4ss_range_clean_p(iv, 0, i)
                            if al_num_eq(nth(0, ld), b)
                            else (
                                (
                                    xa_air_r4ss_paths_clean_p(preds_m.get(b), nth(0, ld), blocks, preds_m, {}, 48)
                                    if al_truthy((
                                        lambda liv:
                                            al_bool((not al_truthy(xa_air_r4ss_blk_writes_p(liv, 0, al_len(liv)))))
                                    )(xa_air_blk_insts(al_vec_ref(blocks, nth(0, ld)))))
                                    else None
                                )
                                if al_truthy(xa_air_r4ss_range_clean_p(iv, 0, i))
                                else None
                            )
                        )
                        if al_truthy(xa_air_r1_dom_p(nth(0, ld), b, idom, nb))
                        else None
                    )
                    if al_equal(nth(2, ld), skey)
                    else None
                )
                if (not (ld is None))
                else None
            )
            if al_truthy(same_p):
                return xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, acc, True)
            else:
                return xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.select") and
            al_num_eq(xa_list_len(as_), 3) and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None)):
            c1 = nth(0, as_)
            a1 = nth(1, as_)
            b1 = nth(2, as_)
            b_sel = (sm.get(xa_air_v_op_arg1(b1)) if al_eq(xa_air_v_op_tag(b1), sym("var")) else None)
            c1_inf = (cm.get(xa_air_v_op_arg1(c1)) if al_eq(xa_air_v_op_tag(c1), sym("var")) else None)
            c2_inf = (
                cm.get(xa_air_v_op_arg1(nth(0, b_sel)))
                if ((not (b_sel is None)) and al_eq(xa_air_v_op_tag(nth(0, b_sel)), sym("var")))
                else None
            )
            k1 = (xa_air_r4ss_cmp_key("x", nth(1, c1_inf), nth(2, c1_inf)) if (not (c1_inf is None)) else "")
            k2 = (xa_air_r4ss_cmp_key("x", nth(1, c2_inf), nth(2, c2_inf)) if (not (c2_inf is None)) else "")
            neg_hit = (
                al_bool((not (c1_inf is None))) and
                (
                    al_bool((not (c2_inf is None))) and
                    (
                        al_bool((not al_equal(k1, ""))) and
                        (al_equal(k1, k2) and al_equal(xa_air_r4ss_neg_cmp_op(nth(0, c1_inf)), nth(0, c2_inf)))
                    )
                )
            )
            nb1 = (nth(1, b_sel) if al_truthy(neg_hit) else b1)
            ins1 = (
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.select",
                    [c1, a1, nb1],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                if al_truthy(neg_hit)
                else ins
            )
            skey = xa_air_r4ss_sel_key(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), c1, a1, nb1)
            prev = (None if al_equal(skey, "") else sel_dom.get(skey))
            cse_hit = (xa_air_r1_dom_p(tail(prev), b, idom, nb) if (not (prev is None)) else None)
            if al_truthy(cse_hit):
                return xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, map_put(sub_m, d, [sym("var"), head(prev)]), acc, True)
            else:
                sd1 = (sel_dom if (al_equal(skey, "") or (skey in sel_dom)) else map_put(sel_dom, skey, cons(d, b)))
                return xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sd1, sub_m, cons(ins1, acc), (chg if al_truthy(chg) else neg_hit))
        else:
            return xa_air_r4ss_rw_insts(iv, al_wrap((i + 1)), n, b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, cons(ins, acc), chg)

# local
def xa_air_r4ss_rpo_loop(rpo, blocks: list[Any], preds_m, idom, nb: int, cm, sm, lm, tm, sel_dom, sub_m, edits, chg):
    if (rpo is None):
        return [edits, sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r4ss_rw_insts(iv, 0, al_len(iv), b, blocks, preds_m, idom, nb, cm, sm, lm, tm, sel_dom, sub_m, None, None)
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(3, r))
            else edits
        )
        return xa_air_r4ss_rpo_loop(tail(rpo), blocks, preds_m, idom, nb, cm, sm, lm, tm, nth(1, r), nth(2, r), ed1, (chg if al_truthy(chg) else nth(3, r)))

# local
def xa_air_r4ss_sub_blks(blocks: list[Any], b: int, nb: int, sub_m, acc):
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
        return xa_air_r4ss_sub_blks(blocks, al_wrap((b + 1)), nb, sub_m, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
            acc
        ))

def xa_air_opt_r4_simp_select_store_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 1) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                sc = xa_air_r4ss_scan_blks(fn, xa_air_fn_valtbl(fn), blks, 0, nb, {}, {}, {}, {}, {})
                rw = xa_air_r4ss_rpo_loop(rpo, blks, preds_m, idom, nb, nth(1, sc), nth(2, sc), nth(3, sc), nth(4, sc), {}, {}, {}, None)
                if (not al_truthy(nth(2, rw))):
                    return fn
                else:
                    sub_m = nth(1, rw)
                    if ((al_len(sub_m) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m)))):
                        return fn
                    else:
                        b1 = xa_air_r2_apply_edits(blks, 0, nb, nth(0, rw), None)
                        b2 = (b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None))
                        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2))

# Collect all blocks in natural loop headed by `hbid` via reverse-walk from backedge preds.
# local
def xa_air_r4sp_loop_blks(wl, hbid: int, preds_m, lset):
    if (wl is None):
        return lset
    else:
        b = head(wl)
        if ((b in lset) or al_num_eq(b, hbid)):
            return xa_air_r4sp_loop_blks(tail(wl), hbid, preds_m, map_put(lset, b, True))
        else:
            return xa_air_r4sp_loop_blks(xa_rev_prepend(preds_m.get(b), tail(wl)), hbid, preds_m, map_put(lset, b, True))

# local
def xa_air_r4sp_backedges(ps, hbid: int, idom, nb: int, acc):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        return xa_air_r4sp_backedges(tail(ps), hbid, idom, nb, (cons(p, acc) if al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb)) else acc))

# local
def xa_air_r4sp_preheaders(ps, hbid: int, idom, nb: int, acc):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        return xa_air_r4sp_preheaders(tail(ps), hbid, idom, nb, (acc if al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb)) else cons(p, acc)))

# Verify `hbid` dominates every block in `bids`, and every pred of every `b != hbid` in `bids` stays inside `lset`.
# local
def xa_air_r4sp_reducible_p(bids, hbid: int, lset, preds_m, idom, nb: int):
    if (bids is None):
        return True
    else:
        b = head(bids)
        if (al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)) and
            (al_num_eq(b, hbid) or al_truthy(xa_air_r4sp_all_in_lset(preds_m.get(b), lset)))):
            return xa_air_r4sp_reducible_p(tail(bids), hbid, lset, preds_m, idom, nb)
        else:
            return None

# local
def xa_air_r4sp_all_in_lset(ps, lset):
    if (ps is None):
        return True
    elif (head(ps) in lset):
        return xa_air_r4sp_all_in_lset(tail(ps), lset)
    else:
        return None

# Strict allowlist of pure non-memory ops allowed inside a scalar-promoted natural loop.
# local
def xa_air_r4sp_pure_op_p(op: str):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.mul") or
                (
                    al_equal(op, "l.and") or
                    (
                        al_equal(op, "l.or") or
                        (
                            al_equal(op, "l.xor") or
                            (
                                al_equal(op, "l.shl") or
                                (
                                    al_equal(op, "l.shr") or
                                    (
                                        al_equal(op, "l.sar") or
                                        (
                                            al_equal(op, "l.sext") or
                                            (
                                                al_equal(op, "l.zext") or
                                                (
                                                    al_equal(op, "l.trunc") or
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
                                                                                    (
                                                                                        al_equal(op, "l.ugt") or
                                                                                        (
                                                                                            al_equal(op, "l.uge") or
                                                                                            (
                                                                                                al_equal(op, "l.select") or
                                                                                                (al_equal(op, "l.val.bits") or (al_equal(op, "l.fix.word") or al_equal(op, "h.const")))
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

# Extract `(list iv-name start step lim)` from a simple single-IV natural loop header `hblk` + preheader `pblk`, else nil.
# Matches preheader `(jump H ... (i start) ...)` and header `(l.ge iv (i lim))` + `br exit body` (or `l.lt` inverted),
# where every backedge passes `(l.add iv (i step))` for `iv` with `start >= 0, step > 0, lim > start`.
# local
def xa_air_r4sp_find_iv_pos(hps, iv, k: int):
    if (hps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(hps)), iv):
        return k
    else:
        return xa_air_r4sp_find_iv_pos(tail(hps), iv, al_wrap((k + 1)))

# local
def xa_air_r4sp_backedge_step(bes, hbid: int, hnm, pos: int, iv, blocks: list[Any], def_m, step):
    if (bes is None):
        return step
    else:
        blk = al_vec_ref(blocks, head(bes))
        tm = xa_air_blk_term(blk)
        if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "jump"))):
            return -1
        else:
            bref = head(xa_air_term_args(tm))
            bargs = xa_air_v_op_arg2(bref)
            if ((not al_equal(str(xa_air_v_op_arg1(bref)), hnm)) or (pos >= xa_list_len(bargs))):
                return -1
            else:
                aop = nth(pos, bargs)
                ins = (def_m.get(xa_air_v_op_arg1(aop)) if al_eq(xa_air_v_op_tag(aop), sym("var")) else None)
                if ((not (ins is None)) and
                    al_equal(str(xa_air_inst_op(ins)), "l.add") and
                    al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins))), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))), iv) and
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins))), sym("imm-i"))):
                    st = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins)))
                    if (al_truthy(xa_air_s3_fixnum_p(st)) and (st > 0) and (al_num_eq(step, 0) or al_num_eq(step, st))):
                        return xa_air_r4sp_backedge_step(tail(bes), hbid, hnm, pos, iv, blocks, def_m, st)
                    else:
                        return -1
                else:
                    return -1

# local
def xa_air_r4sp_match_iv(hblk, pblk, hbid: int, bes, lset, bi, blocks: list[Any], def_m):
    hiv = xa_air_blk_insts(hblk)
    htm = xa_air_blk_term(hblk)
    ptm = xa_air_blk_term(pblk)
    hps = xa_air_blk_params(hblk)
    if ((not al_num_eq(al_len(hiv), 1)) or
        (htm is None) or
        (not al_equal(str(xa_air_term_op(htm)), "br")) or
        (ptm is None) or
        (not al_equal(str(xa_air_term_op(ptm)), "jump"))):
        return None
    else:
        ci = hiv[0]
        cd = xa_air_r4_one_dst(ci)
        cop = str(xa_air_inst_op(ci))
        cas = xa_air_inst_args(ci)
        tas = xa_air_term_args(htm)
        tid = (
            bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
            else None
        )
        fid = (
            bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
            else None
        )
        pol_ok = (
            al_bool((not (cd is None))) and
            (
                al_bool((not (tid is None))) and
                (
                    al_bool((not (fid is None))) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, tas)), cd) and
                            (
                                (al_equal(cop, "l.ge") and (al_bool((not (tid in lset))) and al_bool((fid in lset)))) or
                                (al_equal(cop, "l.lt") and (al_bool((tid in lset)) and al_bool((not (fid in lset)))))
                            )
                        )
                    )
                )
            )
        )
        if (al_truthy(pol_ok) and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))):
            iv = xa_air_v_op_arg1(nth(0, cas))
            lim = xa_air_v_op_arg1(nth(1, cas))
            pos = xa_air_r4sp_find_iv_pos(hps, iv, 0)
            pargs = xa_air_v_op_arg2(head(xa_air_term_args(ptm)))
            if ((pos < 0) or
                (not al_equal(str(xa_air_v_param_type(nth(pos, hps))), "i64")) or
                (pos >= xa_list_len(pargs)) or
                (not al_eq(xa_air_v_op_tag(nth(pos, pargs)), sym("imm-i"))) or
                (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(pos, pargs)))))):
                return None
            else:
                start = xa_air_v_op_arg1(nth(pos, pargs))
                stp = xa_air_r4sp_backedge_step(bes, hbid, str(xa_air_blk_name(hblk)), pos, iv, blocks, def_m, 0)
                if ((start >= 0) and (stp > 0) and (stp <= 1048576) and (lim > start) and (lim <= 1048576)):
                    max_iv = al_wrap((start + al_wrap((al_div(al_wrap((al_wrap((lim - 1)) - start)), stp) * stp))))
                    return [iv, start, stp, lim, max_iv]
                else:
                    return None
        else:
            return None

# Scan all instructions in `lset` using a fail-closed pure allowlist + exact `i32` load/store collection.
# Marks any `(base, off)` slot in `bad-m` if any load has facts/attrs or any store stores a non-`i32` var/has attrs!
# local
def xa_air_r4sp_scan_lset_insts(iv: list[Any], i: int, n: int, vt, lds, sts, bad_m):
    if (i >= n):
        return [True, lds, sts, bad_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if al_truthy(xa_air_r4sp_pure_op_p(op)):
            return xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        elif (al_equal(op, "l.loadx") or al_equal(op, "l.storex")):
            return xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        elif (al_equal(op, "l.load") and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            k = (xa_air_v_op_arg1(nth(1, as_)) + (":" + str(xa_air_v_op_arg1(nth(2, as_)))))
            ok_ld = (
                al_bool((xa_air_inst_facts(ins) is None)) and
                (al_bool((xa_air_inst_attrs(ins) is None)) and al_bool((not (xa_air_r4_one_dst(ins) is None))))
            )
            return xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, map_put(lds, k, cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))), sts, (bad_m if al_truthy(ok_ld) else map_put(bad_m, k, True)))
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
            k = (xa_air_v_op_arg1(nth(1, as_)) + (":" + str(xa_air_v_op_arg1(nth(2, as_)))))
            vop = nth(3, as_)
            ok_st = (
                al_bool((xa_air_inst_attrs(ins) is None)) and
                (al_eq(xa_air_v_op_tag(vop), sym("var")) and al_equal(str(xa_air_v_op_type(vop, vt)), "i32"))
            )
            return xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, map_put(sts, k, cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(2, as_)))), (bad_m if al_truthy(ok_st) else map_put(bad_m, k, True)))
        elif (al_equal(op, "l.load") or al_equal(op, "l.store")):
            return xa_air_r4sp_scan_lset_insts(iv, al_wrap((i + 1)), n, vt, lds, sts, bad_m)
        else:
            return [None, lds, sts, bad_m]

# local
def xa_air_r4sp_has_swarm_p(ops):
    if (ops is None):
        return None
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return True
    else:
        return xa_air_r4sp_has_swarm_p(tail(ops))

# local
def xa_air_r4sp_scan_lset(bids, blocks: list[Any], vt, lds, sts, bad_m):
    if (bids is None):
        return [True, lds, sts, bad_m]
    else:
        blk = al_vec_ref(blocks, head(bids))
        tm = xa_air_blk_term(blk)
        iv = xa_air_blk_insts(blk)
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
            ((not (tm is None)) and al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm))))):
            return [None, lds, sts, bad_m]
        else:
            r = xa_air_r4sp_scan_lset_insts(iv, 0, al_len(iv), vt, lds, sts, bad_m)
            if (not al_truthy(nth(0, r))):
                return r
            else:
                return xa_air_r4sp_scan_lset(tail(bids), blocks, vt, nth(1, r), nth(2, r), nth(3, r))

# Resolve operand `op` transitively through `sub-m` so `sub-m` never holds multi-hop chains to deleted SSA defs.
# local
def xa_air_r4_resolve_sub(op, sub_m, fuel: int):
    if ((fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return op
    else:
        v = xa_air_v_op_arg1(op)
        if (v in sub_m):
            return xa_air_r4_resolve_sub(sub_m.get(v), sub_m, al_wrap((fuel - 1)))
        else:
            return op

# Filter `rpo` to members of `lset` so loop blocks are always visited in strict RPO (dominator) order.
# local
def xa_air_r4sp_rpo_in_lset(rpo, lset, acc):
    if (rpo is None):
        return reverse(acc)
    elif (head(rpo) in lset):
        return xa_air_r4sp_rpo_in_lset(tail(rpo), lset, cons(head(rpo), acc))
    else:
        return xa_air_r4sp_rpo_in_lset(tail(rpo), lset, acc)

# True when `[lo, hi)` lies strictly inside `i32-vec` param `base`'s proven `(len-is L)` payload `[11, 11 + 4*L)`.
# local
def xa_air_r4_i32vec_range_inbounds_p(fn, base, lo: int, hi: int):
    inf = xa_air_r4_param_i32vec_info(xa_air_fn_params(fn), base)
    return (
        (
            al_bool((tail(inf) > 0)) and
            (
                al_bool((lo >= 11)) and
                (al_bool((lo <= hi)) and al_bool((hi <= al_wrap((11 + al_wrap((4 * tail(inf))))))))
            )
        )
        if al_truthy(head(inf))
        else None
    )

# Verify `(base, K)` is provably disjoint from EVERY other memory instruction in `lset`, AND every memory instruction
# in `lset` has zero attributes (non-volatile) and lies strictly within proven `(len-is L)` bounds (non-trapping!).
# local
def xa_air_r4sp_slot_disj_insts(fn, iv: list[Any], i: int, n: int, base, k: int, iv_info):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.load") or al_equal(op, "l.store")):
            if ((xa_air_inst_attrs(ins) is None) and
                (xa_list_len(as_) >= 3) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), base)):
                ty = str(xa_air_v_op_arg1(nth(0, as_)))
                o2 = xa_air_v_op_arg1(nth(2, as_))
                sz2 = (4 if al_equal(ty, "i32") else (8 if al_equal(ty, "i64") else (8 if al_equal(ty, "f64") else (8 if al_equal(ty, "val") else 0))))
                ib = (
                    True
                    if (al_equal(op, "l.load") and al_num_eq(o2, 3) and al_num_eq(sz2, 8))
                    else xa_air_r4_i32vec_range_inbounds_p(fn, base, o2, al_wrap((o2 + sz2)))
                )
                if ((sz2 > 0) and
                    (o2 >= 0) and
                    (o2 <= 1048576) and
                    al_truthy(ib) and
                    ((al_equal(ty, "i32") and al_num_eq(o2, k)) or
                        (al_wrap((o2 + sz2)) <= k) or
                        (al_wrap((k + 4)) <= o2))):
                    return xa_air_r4sp_slot_disj_insts(fn, iv, al_wrap((i + 1)), n, base, k, iv_info)
                else:
                    return None
            else:
                return None
        elif (al_equal(op, "l.loadx") or al_equal(op, "l.storex")):
            if ((xa_air_inst_attrs(ins) is None) and
                (not (iv_info is None)) and
                (xa_list_len(as_) >= 5) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(2, as_)), nth(0, iv_info)) and
                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
                al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
                off = xa_air_v_op_arg1(nth(4, as_))
                if ((off < 0) or (off > 1048576)):
                    return None
                else:
                    lo_b = al_wrap((off + al_wrap((4 * nth(1, iv_info)))))
                    hi_b = al_wrap((off + al_wrap((al_wrap((4 * nth(4, iv_info))) + 4))))
                    if (al_truthy(xa_air_r4_i32vec_range_inbounds_p(fn, base, lo_b, hi_b)) and
                        ((al_wrap((k + 4)) <= lo_b) or (hi_b <= k))):
                        return xa_air_r4sp_slot_disj_insts(fn, iv, al_wrap((i + 1)), n, base, k, iv_info)
                    else:
                        return None
            else:
                return None
        else:
            return xa_air_r4sp_slot_disj_insts(fn, iv, al_wrap((i + 1)), n, base, k, iv_info)

# local
def xa_air_r4sp_slot_disj_blks(fn, bids, blocks: list[Any], base, k: int, iv_info):
    if (bids is None):
        return True
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(bids)))
        if al_truthy(xa_air_r4sp_slot_disj_insts(fn, iv, 0, al_len(iv), base, k, iv_info)):
            return xa_air_r4sp_slot_disj_blks(fn, tail(bids), blocks, base, k, iv_info)
        else:
            return None

# local
def xa_air_r4sp_pick_slot(fn, ks, sts, bad_m, bids, blocks: list[Any], iv_info, hbid: int, hps_m, idom, nb: int, def_blk_m):
    if (ks is None):
        return None
    else:
        k = head(ks)
        if ((not (k in sts)) or (k in bad_m)):
            return xa_air_r4sp_pick_slot(fn, tail(ks), sts, bad_m, bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m)
        else:
            pr = sts.get(k)
            base = head(pr)
            off = tail(pr)
            db = def_blk_m.get(base)
            if (al_truthy(xa_air_r4_i32vec_inbounds_p(fn, base, off)) and
                (not (base in hps_m)) and
                ((db is None) or ((not al_num_eq(db, hbid)) and al_truthy(xa_air_r1_dom_p(db, hbid, idom, nb)))) and
                al_truthy(xa_air_r4sp_slot_disj_blks(fn, bids, blocks, base, off, iv_info))):
                return pr
            else:
                return xa_air_r4sp_pick_slot(fn, tail(ks), sts, bad_m, bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m)

# Rewrite instructions of one loop block `b` promoting `(base, off)` from SSA var `cur` (transitively resolving `sub-m`!).
# local
def xa_air_r4sp_rw_loop_insts(iv: list[Any], i: int, n: int, base, off: int, cur, sub_m, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), cur, sub_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(op, "l.load") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), off)):
            return xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, cur, map_put(sub_m, d, xa_air_r4_resolve_sub(cur, sub_m, 16)), acc)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), base) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), off)):
            v1 = xa_air_r4_resolve_sub(nth(3, as_), sub_m, 16)
            return xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, v1, sub_m, acc)
        else:
            return xa_air_r4sp_rw_loop_insts(iv, al_wrap((i + 1)), n, base, off, cur, sub_m, cons(ins, acc))

# Rewrite outgoing `blk-ref` args of a block in `lset`: append `cur` for targets inside `lset`; for EVERY exit target
# outside `lset`, route through a guarded trampoline `(br (l.ne cur v-init) wb-do orig-exit)` so non-storing runs
# perform ZERO memory writes while storing runs ALWAYS flush `cur` before exit (including trap/unreachable exits!).
# local
def xa_air_r4sp_rw_targs(ops, lset, blocks: list[Any], bi, vt, base, off: int, cur, v_init, taken, vtaken, extra, acc):
    if (ops is None):
        return [reverse(acc), taken, vtaken, extra]
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (not al_eq(tg, sym("blk-ref"))):
            return xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, taken, vtaken, extra, cons(a, acc))
        else:
            tnm = str(xa_air_v_op_arg1(a))
            tid = bi.get(tnm)
            if ((not (tid is None)) and (tid in lset)):
                return xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, taken, vtaken, extra, cons([sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), [cur])], acc))
            else:
                k = xa_list_len(extra)
                gnm = xa_air_opt_loop_fresh_blk("_r4wg_", "", k, bi, taken)
                tk1 = map_put(taken, gnm, True)
                wnm = xa_air_opt_loop_fresh_blk("_r4wb_", "", k, bi, tk1)
                tk2 = map_put(tk1, wnm, True)
                cnm = xa_air_opt_loop_fresh_blk("_r4wc_", "", k, vt, vtaken)
                vt1 = map_put(vtaken, cnm, True)
                cmp_ins = xa_air_mk_inst([[cnm, "b1"]], "l.ne", [cur, [sym("var"), v_init]], None, None, None)
                g_blk = xa_air_mk_blk(
                    -1,
                    gnm,
                    None,
                    xa_air_list_to_vec([cmp_ins]),
                    xa_air_mk_term("br", [[sym("var"), cnm], [sym("blk-ref"), wnm, None], a], None, None),
                    None
                )
                wb_ins = xa_air_mk_inst(
                    None,
                    "l.store",
                    [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off], cur],
                    None,
                    None,
                    None
                )
                wb_blk = xa_air_mk_blk(
                    -1,
                    wnm,
                    None,
                    xa_air_list_to_vec([wb_ins]),
                    xa_air_mk_term("jump", [a], None, None),
                    None
                )
                return xa_air_r4sp_rw_targs(tail(ops), lset, blocks, bi, vt, base, off, cur, v_init, tk2, vt1, cons(wb_blk, cons(g_blk, extra)), cons([sym("blk-ref"), gnm, None], acc))

# local
def xa_air_r4sp_build_pnames(bids, vt, taken, acc):
    if (bids is None):
        return cons(acc, taken)
    else:
        b = head(bids)
        vnm = xa_air_opt_loop_fresh_blk("_r4sp_", "", b, vt, taken)
        return xa_air_r4sp_build_pnames(tail(bids), vt, map_put(taken, vnm, True), map_put(acc, b, vnm))

# local
def xa_air_r4sp_rw_all_loop(bids, blocks: list[Any], bi, vt, lset, base, off: int, pnm_m, v_init, edits, sub_m, taken, vtaken, extra):
    if (bids is None):
        return [edits, sub_m, extra]
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        vnm = pnm_m.get(b)
        r1 = xa_air_r4sp_rw_loop_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), base, off, [sym("var"), vnm], sub_m, None)
        tm = xa_air_blk_term(blk)
        r2 = (
            [None, taken, vtaken, extra]
            if (tm is None)
            else xa_air_r4sp_rw_targs(xa_air_term_args(tm), lset, blocks, bi, vt, base, off, nth(1, r1), v_init, taken, vtaken, extra, None)
        )
        tm1 = (
            None
            if (tm is None)
            else xa_air_mk_term(xa_air_term_op(tm), nth(0, r2), xa_air_term_src(tm), xa_air_term_attrs(tm))
        )
        nbk = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_append_fast(xa_air_blk_params(blk), [[vnm, "i32"]]),
            nth(0, r1),
            tm1,
            xa_air_blk_attrs(blk)
        )
        return xa_air_r4sp_rw_all_loop(tail(bids), blocks, bi, vt, lset, base, off, pnm_m, v_init, map_put(edits, b, nbk), nth(2, r1), nth(1, r2), nth(2, r2), nth(3, r2))

# local
def xa_air_r4sp_try_hdr(fn, blocks: list[Any], hbid: int, nb: int, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts):
    hblk = al_vec_ref(blocks, hbid)
    hat = xa_air_blk_attrs(hblk)
    ps = preds_m.get(hbid)
    if ((not al_truthy(xa_air_v_has_attr_p(hat, "loop-header"))) or
        al_truthy(xa_air_v_has_attr_p(hat, "handler")) or
        (str(xa_air_blk_name(hblk)) in inst_tgts) or
        (xa_list_len(ps) < 2)):
        return None
    else:
        pres = xa_air_r4sp_preheaders(ps, hbid, idom, nb, None)
        bes = xa_air_r4sp_backedges(ps, hbid, idom, nb, None)
        if ((not al_num_eq(xa_list_len(pres), 1)) or (bes is None)):
            return None
        else:
            pre = head(pres)
            pblk = al_vec_ref(blocks, pre)
            ptm = xa_air_blk_term(pblk)
            lset = xa_air_r4sp_loop_blks(bes, hbid, preds_m, map_put({}, hbid, True))
            bids = xa_air_r4sp_rpo_in_lset(rpo, lset, None)
            if ((ptm is None) or
                (not al_equal(str(xa_air_term_op(ptm)), "jump")) or
                (pre in lset) or
                (0 in lset) or
                (xa_list_len(bids) > 48) or
                (not al_truthy(xa_air_r4sp_reducible_p(bids, hbid, lset, preds_m, idom, nb)))):
                return None
            else:
                iv_info = xa_air_r4sp_match_iv(hblk, pblk, hbid, bes, lset, bi, blocks, def_m)
                sc = (
                    None
                    if (iv_info is None)
                    else xa_air_r4sp_scan_lset(bids, blocks, xa_air_fn_valtbl(fn), {}, {}, {})
                )
                if ((sc is None) or (not al_truthy(nth(0, sc)))):
                    return None
                else:
                    hps_m = xa_air_opt_loop_dset(xa_air_blk_params(hblk), {})
                    slot = xa_air_r4sp_pick_slot(fn, map_keys(nth(1, sc)), nth(2, sc), nth(3, sc), bids, blocks, iv_info, hbid, hps_m, idom, nb, def_blk_m)
                    if (slot is None):
                        return None
                    else:
                        return [hbid, pre, lset, bids, head(slot), tail(slot)]

# local
def xa_air_r4sp_find(fn, blocks: list[Any], b: int, nb: int, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts):
    if (b >= nb):
        return None
    else:
        hit = xa_air_r4sp_try_hdr(fn, blocks, b, nb, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts)
        if (not (hit is None)):
            return hit
        else:
            return xa_air_r4sp_find(fn, blocks, al_wrap((b + 1)), nb, bi, rpo, preds_m, idom, def_m, def_blk_m, inst_tgts)

# local
def xa_air_r4sp_def_blks(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        m1 = xa_air_r4sp_db_params(xa_air_blk_params(blk), b, m)
        return xa_air_r4sp_def_blks(blocks, al_wrap((b + 1)), nb, xa_air_r4sp_db_insts(iv, 0, al_len(iv), b, m1))

# local
def xa_air_r4sp_db_params(ps, b: int, m):
    if (ps is None):
        return m
    else:
        return xa_air_r4sp_db_params(tail(ps), b, map_put(m, xa_air_v_param_name(head(ps)), b))

# local
def xa_air_r4sp_db_insts(iv: list[Any], i: int, n: int, b: int, m):
    if (i >= n):
        return m
    else:
        d = xa_air_r4_one_dst(al_vec_ref(iv, i))
        return xa_air_r4sp_db_insts(iv, al_wrap((i + 1)), n, b, (m if (d is None) else map_put(m, d, b)))

def xa_air_opt_r4_promote_loop_slot_fn(fn):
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
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
                db_m = xa_air_r4sp_def_blks(blks, 0, nb, {})
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                hit = xa_air_r4sp_find(fn, blks, 0, nb, bi, rpo, preds_m, idom, def_m, db_m, it)
                if (hit is None):
                    return fn
                else:
                    hbid = nth(0, hit)
                    pre = nth(1, hit)
                    lset = nth(2, hit)
                    bids = nth(3, hit)
                    base = nth(4, hit)
                    off = nth(5, hit)
                    pnr = xa_air_r4sp_build_pnames(bids, vt, {}, {})
                    pnm_m = head(pnr)
                    v_init = xa_air_opt_loop_fresh_blk("_r4si_", "", hbid, vt, tail(pnr))
                    vt0 = map_put(tail(pnr), v_init, True)
                    r = xa_air_r4sp_rw_all_loop(bids, blks, bi, vt, lset, base, off, pnm_m, v_init, {}, {}, {}, vt0, None)
                    sub_m = nth(1, r)
                    if ((al_len(sub_m) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m)))):
                        return fn
                    else:
                        pblk = al_vec_ref(blks, pre)
                        piv = xa_air_blk_insts(pblk)
                        ptm = xa_air_blk_term(pblk)
                        pbref = head(xa_air_term_args(ptm))
                        ld_init = xa_air_mk_inst(
                            [[v_init, "i32"]],
                            "l.load",
                            [[sym("imm-type"), "i32"], [sym("var"), base], [sym("imm-i"), off]],
                            None,
                            None,
                            None
                        )
                        piv1 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(piv, 0, al_len(piv), None)), [ld_init]))
                        ptm1 = xa_air_mk_term(
                            "jump",
                            [
                                [
                                    sym("blk-ref"),
                                    str(xa_air_v_op_arg1(pbref)),
                                    xa_append_fast(xa_air_v_op_arg2(pbref), [[sym("var"), v_init]])
                                ]
                            ],
                            xa_air_term_src(ptm),
                            xa_air_term_attrs(ptm)
                        )
                        npblk = xa_air_mk_blk(
                            pre,
                            xa_air_blk_name(pblk),
                            xa_air_blk_params(pblk),
                            piv1,
                            ptm1,
                            xa_air_blk_attrs(pblk)
                        )
                        ed1 = map_put(nth(0, r), pre, npblk)
                        b1 = xa_air_r2_apply_edits(blks, 0, nb, ed1, None)
                        b2 = xa_air_opt_l_append_blks(b1, 0, nb, reverse(nth(2, r)), None)
                        b3 = (b2 if al_num_eq(al_len(sub_m), 0) else xa_air_r4ss_sub_blks(b2, 0, al_len(b2), sub_m, None))
                        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b3))

# Walk single-entry subgraph rooted at `tid`, stopping at `mid` and shared trap/unreachable blocks (rejecting any
# `handler` or `inst-tgts` block inside `tset` so `tid` strictly dominates every exit into `mid`!).
# local
def xa_air_r4jp_sub(wl, mid: int, jid: int, blocks: list[Any], bi, inst_tgts, tset, exits, traps, fuel: int):
    if (wl is None):
        return [True, tset, exits, traps]
    elif (fuel <= 0):
        return [None, tset, exits, traps]
    else:
        b = head(wl)
        if al_num_eq(b, mid):
            return xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel)
        elif al_num_eq(b, jid):
            return [None, tset, exits, traps]
        elif ((b in tset) or (b in traps)):
            return xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, traps, fuel)
        else:
            blk = al_vec_ref(blocks, b)
            tm = xa_air_blk_term(blk)
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (str(xa_air_blk_name(blk)) in inst_tgts)):
                return [None, tset, exits, traps]
            elif (al_equal(top, "trap") or al_equal(top, "unreachable")):
                return xa_air_r4jp_sub(tail(wl), mid, jid, blocks, bi, inst_tgts, tset, exits, map_put(traps, b, True), al_wrap((fuel - 1)))
            elif (al_equal(top, "ret") or
                al_equal(top, "tailcall") or
                al_equal(top, "tailcall.ind") or
                (tm is None) or
                al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm)))):
                return [None, tset, exits, traps]
            else:
                tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, None)
                hits_m = xa_air_r4jp_mem_i(tgs, mid)
                return xa_air_r4jp_sub(xa_rev_prepend(tgs, tail(wl)), mid, jid, blocks, bi, inst_tgts, map_put(tset, b, True), (map_put(exits, b, True) if al_truthy(hits_m) else exits), traps, al_wrap((fuel - 1)))

# local
def xa_air_r4jp_mem_i(xs, v: int):
    if (xs is None):
        return None
    elif al_num_eq(head(xs), v):
        return True
    else:
        return xa_air_r4jp_mem_i(tail(xs), v)

# local
def xa_air_r4jp_preds_ok(bids, jid: int, tset, preds_m):
    if (bids is None):
        return True
    elif al_truthy(xa_air_r4jp_ps_in(preds_m.get(head(bids)), jid, tset)):
        return xa_air_r4jp_preds_ok(tail(bids), jid, tset, preds_m)
    else:
        return None

# local
def xa_air_r4jp_ps_in(ps, jid: int, tset):
    if (ps is None):
        return True
    elif (al_num_eq(head(ps), jid) or (head(ps) in tset)):
        return xa_air_r4jp_ps_in(tail(ps), jid, tset)
    else:
        return None

# local
def xa_air_r4jp_uses_in_p(bids, blocks: list[Any], v):
    if (bids is None):
        return None
    else:
        blk = al_vec_ref(blocks, head(bids))
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        u0 = xa_air_r4jp_iv_uses(iv, 0, al_len(iv), v)
        u1 = (
            True
            if al_truthy(u0)
            else (None if (tm is None) else al_bool((v in xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {}))))
        )
        if al_truthy(u1):
            return True
        else:
            return xa_air_r4jp_uses_in_p(tail(bids), blocks, v)

# local
def xa_air_r4jp_iv_uses(iv: list[Any], i: int, n: int, v):
    if (i >= n):
        return None
    elif (v in xa_air_r4_inst_vars(al_vec_ref(iv, i), {})):
        return True
    else:
        return xa_air_r4jp_iv_uses(iv, al_wrap((i + 1)), n, v)

# local
def xa_air_r4jp_uses_dom_by_m(blocks: list[Any], b: int, nb: int, jid: int, mid: int, tset, idom, v):
    if (b >= nb):
        return True
    elif (al_num_eq(b, jid) or (b in tset) or (not al_truthy(xa_air_r4jp_uses_in_p([b], blocks, v)))):
        return xa_air_r4jp_uses_dom_by_m(blocks, al_wrap((b + 1)), nb, jid, mid, tset, idom, v)
    elif al_truthy(xa_air_r1_dom_p(mid, b, idom, nb)):
        return xa_air_r4jp_uses_dom_by_m(blocks, al_wrap((b + 1)), nb, jid, mid, tset, idom, v)
    else:
        return None

# local
def xa_air_r4jp_pick_param(fn, jps, blocks: list[Any], nb: int, jid: int, mid: int, tset, tbids, trap_bids, idom, iv):
    if (jps is None):
        return None
    else:
        p0 = head(jps)
        p0nm = xa_air_v_param_name(p0)
        if (al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, map_put({}, p0nm, True))) and
            (not al_truthy(xa_air_r4jp_iv_uses(iv, 0, 1, p0nm))) and
            (not al_truthy(xa_air_r4jp_uses_in_p(tbids, blocks, p0nm))) and
            (not al_truthy(xa_air_r4jp_uses_in_p(trap_bids, blocks, p0nm))) and
            al_truthy(xa_air_r4jp_uses_outside_p(blocks, 0, nb, jid, tset, p0nm)) and
            al_truthy(xa_air_r4jp_uses_dom_by_m(blocks, 0, nb, jid, mid, tset, idom, p0nm))):
            return p0
        else:
            return xa_air_r4jp_pick_param(fn, tail(jps), blocks, nb, jid, mid, tset, tbids, trap_bids, idom, iv)

# local
def xa_air_r4jp_no_param_in_tset(jps, tbids, blocks: list[Any]):
    if (jps is None):
        return True
    elif al_truthy(xa_air_r4jp_uses_in_p(tbids, blocks, xa_air_v_param_name(head(jps)))):
        return None
    else:
        return xa_air_r4jp_no_param_in_tset(tail(jps), tbids, blocks)

# local
def xa_air_r4jp_find(fn, blocks: list[Any], jid: int, nb: int, bi, preds_m, idom, inst_tgts):
    if (jid >= nb):
        return None
    else:
        jblk = al_vec_ref(blocks, jid)
        iv = xa_air_blk_insts(jblk)
        tm = xa_air_blk_term(jblk)
        jps = xa_air_blk_params(jblk)
        jat = xa_air_blk_attrs(jblk)
        if ((not al_num_eq(al_len(iv), 1)) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not (xa_air_term_attrs(tm) is None)) or
            (jps is None) or
            (xa_list_len(jps) > 6) or
            al_truthy(xa_air_v_has_attr_p(jat, "handler")) or
            al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) or
            (str(xa_air_blk_name(jblk)) in inst_tgts)):
            return xa_air_r4jp_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
        else:
            ci = iv[0]
            tas = xa_air_term_args(tm)
            if (not (al_equal(str(xa_air_inst_op(ci)), "l.eq") and
                (xa_list_len(tas) >= 3) and
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
                return xa_air_r4jp_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
            else:
                tid = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                mid = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((tid is None) or
                    (mid is None) or
                    al_num_eq(tid, 0) or
                    al_num_eq(mid, 0) or
                    al_num_eq(tid, jid) or
                    al_num_eq(mid, jid) or
                    al_num_eq(tid, mid) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) or
                    (str(xa_air_blk_name(al_vec_ref(blocks, tid))) in inst_tgts) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "loop-header")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, mid)), "handler")) or
                    (str(xa_air_blk_name(al_vec_ref(blocks, mid))) in inst_tgts)):
                    return xa_air_r4jp_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)
                else:
                    sr = xa_air_r4jp_sub([tid], mid, jid, blocks, bi, inst_tgts, {}, {}, {}, 14)
                    tset = nth(1, sr)
                    tbids = map_keys(tset)
                    trap_bids = map_keys(nth(3, sr))
                    p0 = (
                        xa_air_r4jp_pick_param(fn, jps, blocks, nb, jid, mid, tset, tbids, trap_bids, idom, iv)
                        if (al_truthy(nth(0, sr)) and
                            (xa_list_len(tbids) > 0) and
                            (xa_list_len(tbids) <= 8) and
                            al_equal(preds_m.get(tid), [jid]) and
                            al_truthy(xa_air_r4jp_preds_ok(tbids, jid, tset, preds_m)) and
                            al_truthy(xa_air_r4jp_preds_ok([mid], jid, tset, preds_m)) and
                            al_truthy(xa_air_r4jp_no_param_in_tset(jps, tbids, blocks)))
                        else None
                    )
                    if (not (p0 is None)):
                        return [jid, tid, mid, p0, tset, nth(2, sr)]
                    else:
                        return xa_air_r4jp_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, idom, inst_tgts)

# local
def xa_air_r4jp_uses_outside_p(blocks: list[Any], b: int, nb: int, jid: int, tset, v):
    if (b >= nb):
        return None
    elif (al_num_eq(b, jid) or (b in tset)):
        return xa_air_r4jp_uses_outside_p(blocks, al_wrap((b + 1)), nb, jid, tset, v)
    elif al_truthy(xa_air_r4jp_uses_in_p([b], blocks, v)):
        return True
    else:
        return xa_air_r4jp_uses_outside_p(blocks, al_wrap((b + 1)), nb, jid, tset, v)

# local
def xa_air_r4jp_append_edge_arg(ops, tnm, arg, acc):
    if (ops is None):
        return reverse(acc)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(a)), tnm)):
            return xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons([sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(a), [arg])], acc))
        elif (al_eq(tg, sym("sw-arm")) and
            al_eq(xa_air_v_op_tag(nth(2, a)), sym("blk-ref")) and
            al_equal(str(xa_air_v_op_arg1(nth(2, a))), tnm)):
            return xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons(
                [
                    sym("sw-arm"),
                    nth(1, a),
                    [sym("blk-ref"), tnm, xa_append_fast(xa_air_v_op_arg2(nth(2, a)), [arg])]
                ],
                acc
            ))
        else:
            return xa_air_r4jp_append_edge_arg(tail(ops), tnm, arg, cons(a, acc))

# Push `p0` from `J` into BOTH `T` (`pt`) and `M` (`pm`), so `p0` has ZERO uses outside `J`!
# local
def xa_air_r4jp_apply(fn, blocks: list[Any], nb: int, hit, seq: int):
    jid = nth(0, hit)
    tid = nth(1, hit)
    mid = nth(2, hit)
    p0 = nth(3, hit)
    tset = nth(4, hit)
    exits = nth(5, hit)
    p0nm = xa_air_v_param_name(p0)
    p0ty = xa_air_v_param_type(p0)
    tnm = str(xa_air_blk_name(al_vec_ref(blocks, tid)))
    mnm = str(xa_air_blk_name(al_vec_ref(blocks, mid)))
    vt = xa_air_fn_valtbl(fn)
    pm = xa_air_opt_loop_fresh_blk("_r4jpm_", "", seq, vt, {})
    pt = xa_air_opt_loop_fresh_blk("_r4jpt_", "", seq, vt, map_put({}, pm, True))
    sub_m = map_put({}, p0nm, [sym("var"), pm])
    return xa_air_opt_rebuild_fn(
        fn,
        xa_air_r4jp_rw_blks(blocks, 0, nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, None)
    )

# local
def xa_air_r4jp_rw_blks(blocks: list[Any], b: int, nb: int, jid: int, tid: int, mid: int, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if al_num_eq(b, jid):
            as1 = xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), tnm, [sym("var"), p0nm], None)
            as2 = xa_air_r4jp_append_edge_arg(as1, mnm, [sym("var"), p0nm], None)
            tm1 = xa_air_mk_term(xa_air_term_op(tm), as2, xa_air_term_src(tm), xa_air_term_attrs(tm))
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        elif (al_num_eq(b, tid) and (b in exits)):
            ps1 = xa_append_fast(xa_air_blk_params(blk), [[pt, p0ty]])
            tm1 = xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), mnm, [sym("var"), pt], None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, xa_air_blk_insts(blk), tm1, xa_air_blk_attrs(blk)),
                acc
            ))
        elif al_num_eq(b, tid):
            ps1 = xa_append_fast(xa_air_blk_params(blk), [[pt, p0ty]])
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, xa_air_blk_insts(blk), tm, xa_air_blk_attrs(blk)),
                acc
            ))
        elif (b in exits):
            tm1 = xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r4jp_append_edge_arg(xa_air_term_args(tm), mnm, [sym("var"), pt], None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        elif (b in tset):
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(blk, acc))
        elif al_num_eq(b, mid):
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
            ps1 = xa_append_fast(xa_air_blk_params(blk), [[pm, p0ty]])
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
        else:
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
            return xa_air_r4jp_rw_blks(blocks, al_wrap((b + 1)), nb, jid, tid, mid, tnm, mnm, tset, exits, p0nm, pt, pm, p0ty, sub_m, cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
                acc
            ))

# Multi-param correlated `l.eq` jump-threading: supports 0..6 params on `J` (generalizing `xa-air-opt-r2-jthread-fn`).
# local
def xa_air_r4jt_facts(b: int, blocks: list[Any], idom, pred_cnt, def_m, inst_tgts, eq_m, ne_m, fuel: int):
    if ((b <= 0) or (fuel <= 0)):
        return cons(eq_m, ne_m)
    else:
        p = (al_vec_ref(idom, b) if vecp(idom) else idom.get(b))
        if ((p is None) or (p < 0) or al_num_eq(p, b)):
            return cons(eq_m, ne_m)
        else:
            pblk = al_vec_ref(blocks, p)
            ptm = xa_air_blk_term(pblk)
            bnm = str(xa_air_blk_name(al_vec_ref(blocks, b)))
            pc = pred_cnt.get(b)
            single_p = (
                al_bool((not (pc is None))) and
                (
                    al_bool(al_num_eq(pc, 1)) and
                    (
                        al_bool((not (bnm in inst_tgts))) and
                        (al_bool((not (ptm is None))) and al_equal(str(xa_air_term_op(ptm)), "br"))
                    )
                )
            )
            tas = (xa_air_term_args(ptm) if al_truthy(single_p) else None)
            t_nm = (
                str(xa_air_v_op_arg1(nth(1, tas)))
                if (al_truthy(single_p) and
                    (xa_list_len(tas) >= 3) and
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else ""
            )
            f_nm = (
                str(xa_air_v_op_arg1(nth(2, tas)))
                if (al_truthy(single_p) and
                    (xa_list_len(tas) >= 3) and
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
                else ""
            )
            is_t = ((al_equal(t_nm, bnm) and al_bool((not al_equal(f_nm, bnm)))) if al_truthy(single_p) else None)
            is_f = ((al_equal(f_nm, bnm) and al_bool((not al_equal(t_nm, bnm)))) if al_truthy(single_p) else None)
            ci = (
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                if ((al_truthy(is_t) or al_truthy(is_f)) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
                else None
            )
            cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
            cas = (None if (ci is None) else xa_air_inst_args(ci))
            ceq = (
                (
                    (
                        (
                            xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))
                            if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(cas), 2)
                    else None
                )
                if (al_equal(cop, "l.eq") or al_equal(cop, "l.ne"))
                else None
            )
            vn = (xa_air_v_op_arg1(nth(0, cas)) if al_truthy(ceq) else None)
            kv = (xa_air_v_op_arg1(nth(1, cas)) if al_truthy(ceq) else 0)
            holds_eq = (
                al_or(
                    (al_equal(cop, "l.eq") if al_truthy(is_t) else None),
                    lambda: (al_equal(cop, "l.ne") if al_truthy(is_f) else None)
                )
                if al_truthy(ceq)
                else None
            )
            holds_ne = (
                al_or(
                    (al_equal(cop, "l.eq") if al_truthy(is_f) else None),
                    lambda: (al_equal(cop, "l.ne") if al_truthy(is_t) else None)
                )
                if al_truthy(ceq)
                else None
            )
            em1 = (map_put(eq_m, vn, kv) if (al_truthy(holds_eq) and (not (vn in eq_m))) else eq_m)
            nm1 = (map_put(ne_m, (vn + (":" + number_to_string(kv))), True) if al_truthy(holds_ne) else ne_m)
            return xa_air_r4jt_facts(p, blocks, idom, pred_cnt, def_m, inst_tgts, em1, nm1, al_wrap((fuel - 1)))

# local
def xa_air_r4jt_pnames(ps, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_r4jt_pnames(tail(ps), map_put(acc, xa_air_v_param_name(head(ps)), True))

# local
def xa_air_r4jt_no_esc(blocks: list[Any], b: int, nb: int, jid: int, dset):
    if (b >= nb):
        return True
    elif al_num_eq(b, jid):
        return xa_air_r4jt_no_esc(blocks, al_wrap((b + 1)), nb, jid, dset)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        us = xa_air_r4jt_blk_vars(iv, 0, al_len(iv), ({} if (tm is None) else xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))
        if al_truthy(xa_air_r4jt_overlap_p(map_keys(dset), us)):
            return None
        else:
            return xa_air_r4jt_no_esc(blocks, al_wrap((b + 1)), nb, jid, dset)

# local
def xa_air_r4jt_blk_vars(iv: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_r4jt_blk_vars(iv, al_wrap((i + 1)), n, xa_air_r4_inst_vars(al_vec_ref(iv, i), acc))

# local
def xa_air_r4jt_overlap_p(ks, m):
    if (ks is None):
        return None
    elif (head(ks) in m):
        return True
    else:
        return xa_air_r4jt_overlap_p(tail(ks), m)

# local
def xa_air_r4jt_match_join(fn, jblk, jid: int, blocks: list[Any], nb: int, inst_tgts):
    iv = xa_air_blk_insts(jblk)
    tm = xa_air_blk_term(jblk)
    jat = xa_air_blk_attrs(jblk)
    jps = xa_air_blk_params(jblk)
    if ((not al_num_eq(al_len(iv), 1)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None)) or
        (str(xa_air_blk_name(jblk)) in inst_tgts) or
        al_truthy(xa_air_v_has_attr_p(jat, "handler")) or
        al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) or
        (xa_list_len(jps) > 6)):
        return None
    else:
        ci = iv[0]
        cd = xa_air_r4_one_dst(ci)
        cas = xa_air_inst_args(ci)
        tas = xa_air_term_args(tm)
        esc_d = ({} if (cd is None) else map_put(xa_air_r4jt_pnames(jps, {}), cd, True))
        if ((not (cd is None)) and
            (xa_air_inst_facts(ci) is None) and
            al_equal(str(xa_air_inst_op(ci)), "l.eq") and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
            (not (xa_air_v_op_arg1(nth(0, cas)) in esc_d)) and
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
            (xa_list_len(tas) >= 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), cd) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (not (cd in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(1, tas)), {}))) and
            (not (cd in xa_air_r4_collect_vars_ops(xa_air_v_op_arg2(nth(2, tas)), {}))) and
            al_truthy(xa_air_r4jt_no_esc(blocks, 0, nb, jid, esc_d)) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, esc_d))):
            return [xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), nth(1, tas), nth(2, tas), jps]
        else:
            return None

# local
def xa_air_r4jt_scan(fn, blocks: list[Any], b: int, nb: int, bi, idom, pred_cnt, def_m, inst_tgts, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "jump")) or
            (not (xa_air_term_attrs(tm) is None))):
            return xa_air_r4jt_scan(fn, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
        else:
            bref = head(xa_air_term_args(tm))
            jid = bi.get(str(xa_air_v_op_arg1(bref)))
            mj = (
                xa_air_r4jt_match_join(fn, al_vec_ref(blocks, jid), jid, blocks, nb, inst_tgts)
                if ((not (jid is None)) and (not al_num_eq(jid, b)))
                else None
            )
            if (mj is None):
                return xa_air_r4jt_scan(fn, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
            else:
                fs = xa_air_r4jt_facts(b, blocks, idom, pred_cnt, def_m, inst_tgts, {}, {}, 28)
                eq_v = head(fs).get(nth(0, mj))
                is_t = (al_bool((not (eq_v is None))) and al_equal(eq_v, nth(1, mj)))
                is_f = (
                    (al_bool((not (eq_v is None))) and al_bool((not al_equal(eq_v, nth(1, mj))))) or
                    al_bool(((nth(0, mj) + (":" + number_to_string(nth(1, mj)))) in tail(fs)))
                )
                raw_ref = (nth(2, mj) if al_truthy(is_t) else nth(3, mj))
                tid = bi.get(str(xa_air_v_op_arg1(raw_ref)))
                t_ok = (
                    al_bool((not (tid is None))) and
                    (
                        al_bool((not (str(xa_air_v_op_arg1(raw_ref)) in inst_tgts))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")))) and
                            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header"))))
                        )
                    )
                )
                if ((not (al_truthy(is_t) or al_truthy(is_f))) or (not al_truthy(t_ok))):
                    return xa_air_r4jt_scan(fn, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(blk, acc), chg)
                else:
                    pmap = xa_air_r2j_bind_params(nth(4, mj), xa_air_v_op_arg2(bref), {})
                    new_ref = head(xa_air_opt_subst_ops([raw_ref], pmap, None))
                    nbk = xa_air_mk_blk(
                        b,
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term("jump", [new_ref], xa_air_term_src(tm), None),
                        xa_air_blk_attrs(blk)
                    )
                    return xa_air_r4jt_scan(fn, blocks, al_wrap((b + 1)), nb, bi, idom, pred_cnt, def_m, inst_tgts, cons(nbk, acc), True)

# local
def xa_air_r4jt_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if (nb < 4):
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
                def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                r = xa_air_r4jt_scan(fn, blks, 0, nb, bi, idom, pc, def_m, it, None, None)
                if (not al_truthy(tail(r))):
                    return fn
                else:
                    return xa_air_r4jt_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, head(r))), al_wrap((rem - 1)))

# local
def xa_air_r4jp_rounds(fn, seq: int, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if (nb < 4):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                hit = xa_air_r4jp_find(fn, blks, 0, nb, bi, preds_m, idom, it)
                if (hit is None):
                    return fn
                else:
                    f1 = xa_air_r4jp_apply(fn, blks, nb, hit, seq)
                    return xa_air_r4jp_rounds(xa_air_r4jt_rounds(f1, 8), al_wrap((seq + 1)), al_wrap((rem - 1)))

# Split a 1-inst `(l.eq x K)` + `br c T F` block `J(p0)` when EVERY predecessor `P` of `J` is `(jump (J arg))`
# with dominating `r4jt-facts` resolving `x == K` or `x != K`, `T` & `F` each have sole pred `J` with 0 params, and
# every use of `p0` lies in a block strictly dominated by `T` or `F` (eliminates duplicate `cons`/nil tag checks!).
# local
def xa_air_r4sb_preds_resolved(ps, v, k: int, jnm, blocks: list[Any], idom, pc, def_m, it, acc):
    if (ps is None):
        return cons(True, acc)
    else:
        p = head(ps)
        pblk = al_vec_ref(blocks, p)
        ptm = xa_air_blk_term(pblk)
        if ((ptm is None) or
            (not al_equal(str(xa_air_term_op(ptm)), "jump")) or
            (not (xa_air_term_attrs(ptm) is None))):
            return cons(None, acc)
        else:
            bref = head(xa_air_term_args(ptm))
            fs = (
                xa_air_r4jt_facts(p, blocks, idom, pc, def_m, it, {}, {}, 24)
                if al_equal(str(xa_air_v_op_arg1(bref)), jnm)
                else None
            )
            eq_v = (None if (fs is None) else head(fs).get(v))
            is_t = (al_bool((not (eq_v is None))) and al_equal(eq_v, k))
            is_f = (
                al_bool((not (fs is None))) and
                (
                    (al_bool((not (eq_v is None))) and al_bool((not al_equal(eq_v, k)))) or
                    al_bool(((v + (":" + number_to_string(k))) in tail(fs)))
                )
            )
            if (al_truthy(is_t) or al_truthy(is_f)):
                return xa_air_r4sb_preds_resolved(tail(ps), v, k, jnm, blocks, idom, pc, def_m, it, map_put(acc, p, cons(is_t, xa_air_v_op_arg2(bref))))
            else:
                return cons(None, acc)

# local
def xa_air_r4sb_uses_split_ok(blocks: list[Any], b: int, nb: int, jid: int, tid: int, fid: int, idom, p0nm):
    if (b >= nb):
        return True
    elif (al_num_eq(b, jid) or (not al_truthy(xa_air_r4jp_uses_in_p([b], blocks, p0nm)))):
        return xa_air_r4sb_uses_split_ok(blocks, al_wrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
    elif (al_truthy(xa_air_r1_dom_p(tid, b, idom, nb)) or al_truthy(xa_air_r1_dom_p(fid, b, idom, nb))):
        return xa_air_r4sb_uses_split_ok(blocks, al_wrap((b + 1)), nb, jid, tid, fid, idom, p0nm)
    else:
        return None

# local
def xa_air_r4sb_preds_ok(ps, jid: int, tid: int, fid: int, idom, nb: int):
    if (ps is None):
        return True
    elif (al_num_eq(head(ps), jid) or
        al_truthy(xa_air_r1_dom_p(tid, head(ps), idom, nb)) or
        al_truthy(xa_air_r1_dom_p(fid, head(ps), idom, nb))):
        return None
    else:
        return xa_air_r4sb_preds_ok(tail(ps), jid, tid, fid, idom, nb)

# local
def xa_air_r4sb_find(fn, blocks: list[Any], jid: int, nb: int, bi, preds_m, pc, idom, def_m, it):
    if (jid >= nb):
        return None
    else:
        jblk = al_vec_ref(blocks, jid)
        iv = xa_air_blk_insts(jblk)
        tm = xa_air_blk_term(jblk)
        jps = xa_air_blk_params(jblk)
        jat = xa_air_blk_attrs(jblk)
        jnm = str(xa_air_blk_name(jblk))
        ps = preds_m.get(jid)
        if ((not al_num_eq(al_len(iv), 1)) or
            (tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not (xa_air_term_attrs(tm) is None)) or
            (not al_num_eq(xa_list_len(jps), 1)) or
            (ps is None) or
            al_truthy(xa_air_v_has_attr_p(jat, "handler")) or
            al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) or
            (jnm in it)):
            return xa_air_r4sb_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
        else:
            ci = iv[0]
            cd = xa_air_r4_one_dst(ci)
            cas = xa_air_inst_args(ci)
            tas = xa_air_term_args(tm)
            p0 = head(jps)
            p0nm = xa_air_v_param_name(p0)
            if (not ((not (cd is None)) and
                (xa_air_inst_facts(ci) is None) and
                al_equal(str(xa_air_inst_op(ci)), "l.eq") and
                al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                (not al_equal(xa_air_v_op_arg1(nth(0, cas)), p0nm)) and
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                (xa_list_len(tas) >= 3) and
                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, tas)), cd) and
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(1, tas)) is None) and
                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                (xa_air_v_op_arg2(nth(2, tas)) is None))):
                return xa_air_r4sb_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
            else:
                tid = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                fid = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((tid is None) or
                    (fid is None) or
                    al_num_eq(tid, fid) or
                    al_num_eq(tid, jid) or
                    al_num_eq(fid, jid) or
                    (not al_equal(pc.get(tid), 1)) or
                    (not al_equal(pc.get(fid), 1)) or
                    (str(xa_air_blk_name(al_vec_ref(blocks, tid))) in it) or
                    (str(xa_air_blk_name(al_vec_ref(blocks, fid))) in it) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "handler")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")) or
                    al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, fid)), "loop-header")) or
                    pairp(xa_air_blk_params(al_vec_ref(blocks, tid))) or
                    pairp(xa_air_blk_params(al_vec_ref(blocks, fid))) or
                    (not al_truthy(xa_air_r4sb_preds_ok(ps, jid, tid, fid, idom, nb))) or
                    (not al_truthy(xa_air_r4jt_no_esc(blocks, 0, nb, jid, map_put({}, cd, True)))) or
                    (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, map_put(map_put({}, p0nm, True), cd, True)))) or
                    (not al_truthy(xa_air_r4sb_uses_split_ok(blocks, 0, nb, jid, tid, fid, idom, p0nm)))):
                    return xa_air_r4sb_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)
                else:
                    pr = xa_air_r4sb_preds_resolved(ps, xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas)), jnm, blocks, idom, pc, def_m, it, {})
                    if al_truthy(head(pr)):
                        return [jid, tid, fid, p0, tail(pr)]
                    else:
                        return xa_air_r4sb_find(fn, blocks, al_wrap((jid + 1)), nb, bi, preds_m, pc, idom, def_m, it)

# local
def xa_air_r4sb_rw_blks(blocks: list[Any], b: int, nb: int, tid: int, fid: int, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if (b in pmap):
            ent = pmap.get(b)
            tn = (tnm if al_truthy(head(ent)) else fnm)
            tm1 = xa_air_mk_term("jump", [[sym("blk-ref"), tn, tail(ent)]], xa_air_term_src(tm), None)
            return xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    tm1,
                    xa_air_blk_attrs(blk)
                ),
                acc
            ))
        elif (al_truthy(xa_air_r1_dom_p(tid, b, idom, nb)) or al_truthy(xa_air_r1_dom_p(fid, b, idom, nb))):
            is_t = xa_air_r1_dom_p(tid, b, idom, nb)
            sm = map_put({}, p0nm, [sym("var"), (pt if al_truthy(is_t) else pf)])
            ps1 = ([[pt, p0ty]] if al_num_eq(b, tid) else ([[pf, p0ty]] if al_num_eq(b, fid) else xa_air_blk_params(blk)))
            iv1 = xa_air_r2rl_sub_insts(xa_air_blk_insts(blk), sm)
            tm1 = (
                None
                if (tm is None)
                else xa_air_mk_term(
                    xa_air_term_op(tm),
                    xa_air_opt_subst_ops(xa_air_term_args(tm), sm, None),
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            )
            return xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))
        else:
            return xa_air_r4sb_rw_blks(blocks, al_wrap((b + 1)), nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, pmap, cons(blk, acc))

# local
def xa_air_r4sb_rounds(fn, seq: int, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if (nb < 4):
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
                pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
                def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                hit = xa_air_r4sb_find(fn, blks, 0, nb, bi, preds_m, pc, idom, def_m, it)
                if (hit is None):
                    return fn
                else:
                    tid = nth(1, hit)
                    fid = nth(2, hit)
                    p0 = nth(3, hit)
                    p0nm = xa_air_v_param_name(p0)
                    p0ty = xa_air_v_param_type(p0)
                    tnm = str(xa_air_blk_name(al_vec_ref(blks, tid)))
                    fnm = str(xa_air_blk_name(al_vec_ref(blks, fid)))
                    pt = xa_air_opt_loop_fresh_blk("_r4sbt_", "", seq, vt, {})
                    pf = xa_air_opt_loop_fresh_blk("_r4sbf_", "", seq, vt, map_put({}, pt, True))
                    b1 = xa_air_r4sb_rw_blks(blks, 0, nb, tid, fid, tnm, fnm, idom, p0nm, pt, pf, p0ty, nth(4, hit), None)
                    return xa_air_r4sb_rounds(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1)), al_wrap((seq + 1)), al_wrap((rem - 1)))

def xa_air_opt_r4_push_jparam_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_r4jp_rounds(fn, 0, 32)
        f1b = (fn if al_eq(f1, fn) else xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_r4jt_rounds(f1, 8))))
        f2 = (fn if al_eq(f1b, fn) else xa_air_r4sb_rounds(f1b, 0, 12))
        if al_eq(f2, fn):
            return fn
        else:
            return xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(f2))

# Collect reachable subgraph from `base-id`, verifying <= 36 blocks, <= 110 insts, zero user calls,
# no reach back to `0` or `rec-id`, no handlers, no `inst-tgts`, and matching `nrets` on every `ret`.
# local
def xa_air_r4ml_scan_base(wl, rec_id: int, nrets: int, blocks: list[Any], bi, inst_tgts, bset, icnt: int):
    if (wl is None):
        return [True, bset]
    else:
        b = head(wl)
        if (al_num_eq(b, 0) or al_num_eq(b, rec_id)):
            return [None, bset]
        elif (b in bset):
            return xa_air_r4ml_scan_base(tail(wl), rec_id, nrets, blocks, bi, inst_tgts, bset, icnt)
        elif (al_len(bset) >= 36):
            return [None, bset]
        else:
            blk = al_vec_ref(blocks, b)
            iv = xa_air_blk_insts(blk)
            tm = xa_air_blk_term(blk)
            ic1 = al_wrap((icnt + al_len(iv)))
            top = ("" if (tm is None) else str(xa_air_term_op(tm)))
            if ((ic1 > 110) or
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) or
                (str(xa_air_blk_name(blk)) in inst_tgts) or
                (not al_truthy(xa_air_r4ml_insts_ok(iv, 0, al_len(iv)))) or
                (tm is None) or
                al_equal(top, "tailcall") or
                al_equal(top, "tailcall.ind") or
                al_truthy(xa_air_r4sp_has_swarm_p(xa_air_term_args(tm))) or
                (al_equal(top, "ret") and (not al_num_eq(xa_list_len(xa_air_term_args(tm)), nrets)))):
                return [None, bset]
            else:
                tgs = xa_air_r2eq_targs(xa_air_term_args(tm), bi, None)
                return xa_air_r4ml_scan_base(xa_rev_prepend(tgs, tail(wl)), rec_id, nrets, blocks, bi, inst_tgts, map_put(bset, b, True), ic1)

# local
def xa_air_r4ml_insts_ok(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.ind")):
            return None
        else:
            return xa_air_r4ml_insts_ok(iv, al_wrap((i + 1)), n)

# Match entry block `b0`: `(= (vb i64) (l.val.bits p_k))` + `(= (c b1) (l.eq vb (i K)))` + `(br c base rec)` (or vice versa).
# local
def xa_air_r4ml_match_entry(fn, blocks: list[Any], bi, inst_tgts):
    b0 = blocks[0]
    iv = xa_air_blk_insts(b0)
    tm = xa_air_blk_term(b0)
    ps = xa_air_blk_params(b0)
    nrets = xa_list_len(xa_air_fn_rets(fn))
    if ((not al_num_eq(al_len(iv), 2)) or
        (tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None)) or
        (nrets < 2)):
        return None
    else:
        i0 = iv[0]
        i1 = iv[1]
        tas = xa_air_term_args(tm)
        d0 = xa_air_r4_one_dst(i0)
        d1 = xa_air_r4_one_dst(i1)
        if ((not (d0 is None)) and
            (not (d1 is None)) and
            (xa_air_inst_facts(i0) is None) and
            (xa_air_inst_facts(i1) is None) and
            al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
            al_equal(str(xa_air_inst_op(i1)), "l.eq") and
            al_num_eq(xa_list_len(xa_air_inst_args(i0)), 1) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var")) and
            al_num_eq(xa_list_len(xa_air_inst_args(i1)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i1))), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(i1))), d0) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i1))), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i1))))) and
            (xa_list_len(tas) >= 3) and
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, tas)), d1) and
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(1, tas)) is None) and
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
            (xa_air_v_op_arg2(nth(2, tas)) is None)):
            pnm = xa_air_v_op_arg1(head(xa_air_inst_args(i0)))
            pidx = xa_air_r4sp_find_iv_pos(ps, pnm, 0)
            kval = xa_air_v_op_arg1(nth(1, xa_air_inst_args(i1)))
            tid = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
            fid = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((pidx < 0) or
                (tid is None) or
                (fid is None) or
                al_num_eq(tid, fid) or
                al_num_eq(tid, 0) or
                al_num_eq(fid, 0)):
                return None
            else:
                sb = xa_air_r4ml_scan_base([tid], fid, nrets, blocks, bi, inst_tgts, {}, 0)
                if (al_truthy(nth(0, sb)) and
                    (al_len(nth(1, sb)) > 0) and
                    (not al_truthy(xa_air_r4jp_uses_in_p(map_keys(nth(1, sb)), blocks, d1)))):
                    return [pidx, kval, tid, fid, nth(1, sb), d0]
                else:
                    return None
        else:
            return None

# Accept ONLY `nil`, `("abi" ...)`, or `("mv-exact" ...)` calling-convention attrs on self-recursive `call`
# (fail-closed on any unwind/EH/handler/unknown call-site attribute!).
# local
def xa_air_r4ml_call_attrs_ok(attrs):
    if (attrs is None):
        return True
    elif (pairp(head(attrs)) and
        (al_equal(str(head(head(attrs))), "abi") or al_equal(str(head(head(attrs))), "mv-exact"))):
        return xa_air_r4ml_call_attrs_ok(tail(attrs))
    else:
        return None

# Find a self-recursive `call` instruction in `rec-id` matching `fname` with exact arity `np`, `nrets` dsts, and no EH attrs.
# local
def xa_air_r4ml_find_call(iv: list[Any], i: int, n: int, fname, np: int, nrets: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") and
            al_num_eq(xa_list_len(xa_air_inst_dsts(ins)), nrets) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
            al_num_eq(xa_list_len(tail(as_)), np) and
            (xa_air_inst_facts(ins) is None) and
            al_truthy(xa_air_r4ml_call_attrs_ok(xa_air_inst_attrs(ins)))):
            return cons(i, ins)
        else:
            return xa_air_r4ml_find_call(iv, al_wrap((i + 1)), n, fname, np, nrets)

# Clone all blocks in `bbids` with renamed defs/blocks, substituting entry params -> `cargs` and `d0 -> vb-nm`,
# and rewriting every `(ret vs...)` to `(jump cont-nm vs...)`.
# local
def xa_air_r4ml_clone_blks(bbids, blocks: list[Any], vren, bset_n, sfx, pmap, cont_nm, acc):
    if (bbids is None):
        return reverse(acc)
    else:
        b = head(bbids)
        blk = al_vec_ref(blocks, b)
        bnm = (str(xa_air_blk_name(blk)) + sfx)
        ps1 = xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None)
        iv0 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            al_len(xa_air_blk_insts(blk)),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        )
        iv1 = xa_air_r2rl_sub_insts(iv0, pmap)
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        targs1 = xa_air_opt_subst_ops(
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            pmap,
            None
        )
        tm1 = (
            xa_air_mk_term("jump", [[sym("blk-ref"), cont_nm, targs1]], None, None)
            if al_equal(top, "ret")
            else xa_air_mk_term(top, targs1, xa_air_term_src(tm), xa_air_term_attrs(tm))
        )
        return xa_air_r4ml_clone_blks(tail(bbids), blocks, vren, bset_n, sfx, pmap, cont_nm, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_r2u_strip_lh(xa_air_blk_attrs(blk), None)), acc))

# local
def xa_air_r4ml_ren_params(ps, vren, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        nnm = (vren.get(nm) if (nm in vren) else nm)
        return xa_air_r4ml_ren_params(tail(ps), vren, cons(([nnm, nth(1, p), nth(2, p)] if (xa_list_len(p) >= 3) else [nnm, nth(1, p)]), acc))

# local
def xa_air_r4ml_mk_fresh_dsts(dsts, vt, taken, k: int, ds_acc, vs_acc):
    if (dsts is None):
        return [reverse(ds_acc), reverse(vs_acc), taken]
    else:
        d = head(dsts)
        ty = xa_air_v_dst_type(d)
        nm = xa_air_opt_loop_fresh_blk("_r4mr_", "", k, vt, taken)
        return xa_air_r4ml_mk_fresh_dsts(tail(dsts), vt, map_put(taken, nm, True), al_wrap((k + 1)), cons([nm, ty], ds_acc), cons([sym("var"), nm], vs_acc))

def xa_air_opt_r4_rec_mv_leaf_fn(fn):
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        (not (al_truthy(xa_air_v_has_attr_p(at, "closed-world")) or
            al_truthy(xa_air_v_has_attr_p(at, "mod-local"))))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        if ((nb < 3) or (not al_truthy(xa_air_r4_no_reg_p(blocks, 0, nb)))):
            return fn
        else:
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            spec = xa_air_r4ml_match_entry(fn, blocks, bi, it)
            if (spec is None):
                return fn
            else:
                pidx = nth(0, spec)
                kval = nth(1, spec)
                base_id = nth(2, spec)
                rec_id = nth(3, spec)
                bset = nth(4, spec)
                d0_nm = nth(5, spec)
                bbids = map_keys(bset)
                rblk = al_vec_ref(blocks, rec_id)
                riv = xa_air_blk_insts(rblk)
                hit = xa_air_r4ml_find_call(riv, 0, al_len(riv), str(xa_air_fn_name(fn)), xa_list_len(xa_air_fn_params(fn)), xa_list_len(xa_air_fn_rets(fn)))
                if (hit is None):
                    return fn
                else:
                    idx = head(hit)
                    cins = tail(hit)
                    cargs = tail(xa_air_inst_args(cins))
                    ds = xa_air_r2eq_dset(bbids, blocks, {}, {})
                    dset = head(ds)
                    bset_n = tail(ds)
                    pmap0 = xa_air_r2j_bind_params(xa_air_blk_params(blocks[0]), cargs, {})
                    if ((not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, dset))) or
                        (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, pmap0)))):
                        return fn
                    else:
                        sfx = xa_air_r2_pick_sfx("_r4ml", map_keys(dset), map_keys(bset_n), vt, bi, 0)
                        vren = xa_air_r2u_build_vren(map_keys(dset), sfx, {})
                        vb_nm = xa_air_opt_loop_fresh_blk("_r4mb_", "", 0, vt, {})
                        cmp_nm = xa_air_opt_loop_fresh_blk("_r4mc_", "", 0, vt, map_put({}, vb_nm, True))
                        slow_nm = xa_air_opt_loop_fresh_blk("r4ml_sl_", "", 0, bi, {})
                        cont_nm = xa_air_opt_loop_fresh_blk("r4ml_ct_", "", 0, bi, map_put({}, slow_nm, True))
                        pmap = map_put(pmap0, d0_nm, [sym("var"), vb_nm])
                        pre_is = reverse(xa_air_opt_gvn_prefix(riv, 0, idx, None))
                        chk_is = [
                            xa_air_mk_inst([[vb_nm, "i64"]], "l.val.bits", [nth(pidx, cargs)], None, None, None),
                            xa_air_mk_inst(
                                [[cmp_nm, "b1"]],
                                "l.eq",
                                [[sym("var"), vb_nm], [sym("imm-i"), kval]],
                                None,
                                None,
                                None
                            )
                        ]
                        nb_head = xa_air_mk_blk(
                            rec_id,
                            xa_air_blk_name(rblk),
                            xa_air_blk_params(rblk),
                            xa_air_list_to_vec(xa_append_fast(pre_is, chk_is)),
                            xa_air_mk_term(
                                "br",
                                [
                                    [sym("var"), cmp_nm],
                                    [sym("blk-ref"), (str(xa_air_blk_name(al_vec_ref(blocks, base_id))) + sfx), None],
                                    [sym("blk-ref"), slow_nm, None]
                                ],
                                None,
                                None
                            ),
                            xa_air_blk_attrs(rblk)
                        )
                        post_is = xa_air_r1_vec_slice(riv, al_wrap((idx + 1)), al_len(riv), None)
                        nb_cont = xa_air_mk_blk(
                            -1,
                            cont_nm,
                            xa_air_inst_dsts(cins),
                            post_is,
                            xa_air_blk_term(rblk),
                            xa_air_r2u_strip_lh(xa_air_blk_attrs(rblk), None)
                        )
                        fd = xa_air_r4ml_mk_fresh_dsts(xa_air_inst_dsts(cins), vt, map_put(map_put({}, vb_nm, True), cmp_nm, True), 0, None, None)
                        cins2 = xa_air_mk_inst(
                            nth(0, fd),
                            xa_air_inst_op(cins),
                            xa_air_inst_args(cins),
                            None,
                            xa_air_inst_src(cins),
                            xa_air_inst_attrs(cins)
                        )
                        nb_slow = xa_air_mk_blk(
                            -1,
                            slow_nm,
                            None,
                            xa_air_list_to_vec([cins2]),
                            xa_air_mk_term("jump", [[sym("blk-ref"), cont_nm, nth(1, fd)]], None, None),
                            None
                        )
                        clones = xa_air_r4ml_clone_blks(bbids, blocks, vren, bset_n, sfx, pmap, cont_nm, None)
                        b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, rec_id, nb_head), None)
                        b2 = xa_air_opt_l_append_blks(b1, 0, nb, xa_append_fast(clones, [nb_slow, nb_cont]), None)
                        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b2))

# Classify signed range width (in bits of magnitude) ONLY for `i64` values:
#   `sext` of `i32`/`i16`/`i8` -> 32; `add`/`sub` -> max+1; `sdiv` -> w0+1 (sound even for `INT_MIN / -1`!).
# Any `i64` value with width `<= 58` guarantees `(x << 3) >> 3 == x` with ZERO overflow!
# local
def xa_air_r4s3_scan_inst(vt, iv: list[Any], i: int, n: int, bw, sh_m, as_m):
    if (i >= n):
        return [bw, sh_m, as_m]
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
            return xa_air_r4s3_scan_inst(vt, iv, al_wrap((i + 1)), n, bw, sh_m, as_m)
        else:
            w = (32 if (al_equal(op, "l.sext") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_truthy((
                    lambda sty:
                        (al_equal(sty, "i32") or (al_equal(sty, "i16") or (al_equal(sty, "i8") or al_equal(sty, "b1"))))
                )(str(xa_air_v_op_type(nth(1, as_), vt))))) else ((
                lambda k, w0:
                    (0 if ((k < 0) or (k >= 64)) else (32 if (k >= 32) else ((al_wrap((w0 - k)) if (w0 > k) else 1) if ((w0 > 0) and (k > 0)) else (al_wrap((64 - k)) if (k >= 6) else 0))))
            )(xa_air_v_op_arg1(nth(1, as_)), xa_air_r4s3_op_w(nth(0, as_), bw)) if (al_equal(op, "l.sar") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) else ((
                lambda k, w0:
                    (al_wrap((w0 + k)) if ((w0 > 0) and (k >= 0) and (k < 64) and (al_wrap((w0 + k)) <= 58)) else 0)
            )(xa_air_v_op_arg1(nth(1, as_)), xa_air_r4s3_op_w(nth(0, as_), bw)) if (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) else ((
                lambda w0:
                    (
                        lambda w1:
                            (
                                lambda mx:
                                    (al_wrap((mx + 1)) if ((w0 > 0) and (w1 > 0) and (mx < 56)) else 0)
                            )((w0 if (w0 > w1) else w1))
                    )(xa_air_r4s3_op_w(nth(1, as_), bw))
            )(xa_air_r4s3_op_w(nth(0, as_), bw)) if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)) else ((
                lambda w0:
                    (al_wrap((w0 + 1)) if ((w0 > 0) and (w0 <= 55)) else 0)
            )(xa_air_r4s3_op_w(nth(0, as_), bw)) if (al_equal(op, "l.sdiv") and al_num_eq(xa_list_len(as_), 2)) else 0)))))
            bw1 = (map_put(bw, d, w) if (w > 0) else bw)
            sh1 = (
                map_put(sh_m, d, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))))
                if (al_equal(op, "l.shl") and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))
                else sh_m
            )
            as1 = (
                map_put(as_m, d, [op, nth(0, as_), nth(1, as_)])
                if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2))
                else as_m
            )
            return xa_air_r4s3_scan_inst(vt, iv, al_wrap((i + 1)), n, bw1, sh1, as1)

# local
def xa_air_r4s3_op_w(op, bw):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        w = bw.get(xa_air_v_op_arg1(op))
        if (w is None):
            return 0
        else:
            return w
    elif al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(op)
        if (al_truthy(xa_air_s3_fixnum_p(v)) and (v >= -2147483648) and (v <= 2147483647)):
            return 32
        else:
            return 0
    else:
        return 0

# local
def xa_air_r4s3_prop_edge(ps, args, bw, pm):
    if ((ps is None) or (args is None)):
        return pm
    else:
        nm = xa_air_v_param_name(head(ps))
        w = xa_air_r4s3_op_w(head(args), bw)
        old = pm.get(nm)
        nw = (-1 if (w <= 0) else (w if (old is None) else (-1 if (old < 0) else (w if (w > old) else old))))
        return xa_air_r4s3_prop_edge(tail(ps), tail(args), bw, map_put(pm, nm, nw))

# local
def xa_air_r4s3_prop_ops(ops, blocks: list[Any], bi, bw, pm):
    if (ops is None):
        return pm
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("blk-ref")):
            tid = bi.get(str(xa_air_v_op_arg1(a)))
            return xa_air_r4s3_prop_ops(tail(ops), blocks, bi, bw, (
                pm
                if (tid is None)
                else xa_air_r4s3_prop_edge(xa_air_blk_params(al_vec_ref(blocks, tid)), xa_air_v_op_arg2(a), bw, pm)
            ))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r4s3_prop_ops(cons(nth(2, a), tail(ops)), blocks, bi, bw, pm)
        else:
            return xa_air_r4s3_prop_ops(tail(ops), blocks, bi, bw, pm)

# local
def xa_air_r4s3_all_preds_seen(ps, seen):
    if (ps is None):
        return True
    elif (head(ps) in seen):
        return xa_air_r4s3_all_preds_seen(tail(ps), seen)
    else:
        return None

# local
def xa_air_r4s3_merge_blk_ps(ps, pm, bw):
    if (ps is None):
        return bw
    else:
        k = xa_air_v_param_name(head(ps))
        ty = str(xa_air_v_param_type(head(ps)))
        w = pm.get(k)
        return xa_air_r4s3_merge_blk_ps(tail(ps), pm, (map_put(bw, k, w) if (al_equal(ty, "i64") and (not (w is None)) and (w > 0)) else bw))

# local
def xa_air_r4s3_scan_rpo(rpo, blocks: list[Any], vt, bi, preds_m, it, seen, bw, sh_m, as_m, pm):
    if (rpo is None):
        return [bw, sh_m, as_m]
    else:
        bid = head(rpo)
        blk = al_vec_ref(blocks, bid)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        ps = xa_air_blk_params(blk)
        bw0 = (
            xa_air_r4s3_merge_blk_ps(ps, pm, bw)
            if (pairp(ps) and
                (bid > 0) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
                (not (str(xa_air_blk_name(blk)) in it)) and
                al_truthy(xa_air_r4s3_all_preds_seen(preds_m.get(bid), seen)))
            else bw
        )
        r = xa_air_r4s3_scan_inst(vt, iv, 0, al_len(iv), bw0, sh_m, as_m)
        pm1 = (pm if (tm is None) else xa_air_r4s3_prop_ops(xa_air_term_args(tm), blocks, bi, nth(0, r), pm))
        return xa_air_r4s3_scan_rpo(tail(rpo), blocks, vt, bi, preds_m, it, map_put(seen, bid, True), nth(0, r), nth(1, r), nth(2, r), pm1)

# Rewrite exact `i64` `(l.sar x (i 3))` in one block using proven range widths `bw`, `sh-m`, `as-m`.
# local
def xa_air_r4s3_rw_insts(iv: list[Any], i: int, n: int, bw, sh_m, as_m, vt, taken, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), taken, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (not (al_equal(op, "l.sar") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_equal(str(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))), "i64") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3))):
            return xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ins, acc), chg)
        else:
            x = xa_air_v_op_arg1(nth(0, as_))
            sh = sh_m.get(x)
            a3 = as_m.get(x)
            if ((not (sh is None)) and
                al_num_eq(tail(sh), 3) and
                al_truthy((lambda wy: (al_bool((not (wy is None))) and al_bool((wy <= 58))))(bw.get(head(sh))))):
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.add",
                    [[sym("var"), head(sh)], [sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ni, acc), True)
            elif ((not (a3 is None)) and
                al_eq(xa_air_v_op_tag(nth(1, a3)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(2, a3)), sym("var")) and
                al_truthy((
                    lambda s0, s1:
                        (
                            (
                                (
                                    (
                                        (
                                            lambda w0, w1:
                                                (
                                                    al_bool((not (w0 is None))) and
                                                    (al_bool((not (w1 is None))) and (al_bool((w0 <= 57)) and al_bool((w1 <= 57))))
                                                )
                                        )(bw.get(head(s0)), bw.get(head(s1)))
                                        if al_num_eq(tail(s1), 3)
                                        else None
                                    )
                                    if al_num_eq(tail(s0), 3)
                                    else None
                                )
                                if (not (s1 is None))
                                else None
                            )
                            if (not (s0 is None))
                            else None
                        )
                )(sh_m.get(xa_air_v_op_arg1(nth(1, a3))), sh_m.get(xa_air_v_op_arg1(nth(2, a3)))))):
                s0 = sh_m.get(xa_air_v_op_arg1(nth(1, a3)))
                s1 = sh_m.get(xa_air_v_op_arg1(nth(2, a3)))
                ni = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    nth(0, a3),
                    [[sym("var"), head(s0)], [sym("var"), head(s1)]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ni, acc), True)
            elif ((not (a3 is None)) and
                al_equal(nth(0, a3), "l.add") and
                al_truthy((
                    lambda p0:
                        (
                            lambda p1:
                                (
                                    lambda vop:
                                        (
                                            lambda iop:
                                                (
                                                    lambda sv:
                                                        (
                                                            lambda cv:
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        al_bool((cv >= -1073741824)) and
                                                                                        (al_bool((cv <= 1073741824)) and al_bool(al_num_eq((cv & 7), 0)))
                                                                                    )
                                                                                    if al_truthy(xa_air_s3_fixnum_p(cv))
                                                                                    else None
                                                                                )
                                                                                if al_truthy((lambda wy: (al_bool((not (wy is None))) and al_bool((wy <= 32))))(bw.get(head(sv))))
                                                                                else None
                                                                            )
                                                                            if (tail(sv) <= 28)
                                                                            else None
                                                                        )
                                                                        if (tail(sv) >= 4)
                                                                        else None
                                                                    )
                                                                    if (not (sv is None))
                                                                    else None
                                                                )
                                                        )((1 if (iop is None) else xa_air_v_op_arg1(iop)))
                                                )((None if (vop is None) else sh_m.get(xa_air_v_op_arg1(vop))))
                                        )((None if (vop is None) else (p1 if al_eq(vop, p0) else p0)))
                                )((p0 if (al_eq(xa_air_v_op_tag(p0), sym("var")) and al_eq(xa_air_v_op_tag(p1), sym("imm-i"))) else (p1 if (al_eq(xa_air_v_op_tag(p1), sym("var")) and al_eq(xa_air_v_op_tag(p0), sym("imm-i"))) else None)))
                        )(nth(2, a3))
                )(nth(1, a3)))):
                p0 = nth(1, a3)
                p1 = nth(2, a3)
                vop = (p0 if al_eq(xa_air_v_op_tag(p0), sym("var")) else p1)
                iop = (p1 if al_eq(vop, p0) else p0)
                sv = sh_m.get(xa_air_v_op_arg1(vop))
                cv = al_div(xa_air_v_op_arg1(iop), 8)
                tnm = xa_air_opt_loop_fresh_blk("_r4s3_", "", i, vt, taken)
                ish = xa_air_mk_inst(
                    [[tnm, "i64"]],
                    "l.shl",
                    [[sym("var"), head(sv)], [sym("imm-i"), al_wrap((tail(sv) - 3))]],
                    None,
                    None,
                    None
                )
                iad = xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    "l.add",
                    [[sym("var"), tnm], [sym("imm-i"), cv]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, map_put(taken, tnm, True), cons(iad, cons(ish, acc)), True)
            else:
                return xa_air_r4s3_rw_insts(iv, al_wrap((i + 1)), n, bw, sh_m, as_m, vt, taken, cons(ins, acc), chg)

# local
def xa_air_r4s3_rw_blks(blocks: list[Any], b: int, nb: int, bw, sh_m, as_m, vt, taken, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r4s3_rw_insts(iv, 0, al_len(iv), bw, sh_m, as_m, vt, taken, None, None)
        if al_truthy(nth(2, r)):
            return xa_air_r4s3_rw_blks(blocks, al_wrap((b + 1)), nb, bw, sh_m, as_m, vt, nth(1, r), cons(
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
            return xa_air_r4s3_rw_blks(blocks, al_wrap((b + 1)), nb, bw, sh_m, as_m, vt, nth(1, r), cons(blk, acc), chg)

def xa_air_opt_r4_i32_sar3_fn(fn):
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
            preds_m = nth(0, pri)
            rpo = nth(1, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
                sc = xa_air_r4s3_scan_rpo(rpo, blks, vt, bi, preds_m, it, {}, {}, {}, {}, {})
                r = xa_air_r4s3_rw_blks(blks, 0, nb, nth(0, sc), nth(1, sc), nth(2, sc), vt, {}, None, None)
                if al_truthy(tail(r)):
                    return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))
                else:
                    return fn

# Scan all blocks for `p=(l.alloc 24 6152)`, `(l.store val p 8 a)`, `(l.store val p 16 b)`, `v=(l.tag p 1)`
# plus collect use counts (`uc-m`) and store-bases (`sb-m`) to verify `p` never escapes and `v` is never mutated.
# local
def xa_air_r4sc_count_ops(ops, m):
    return xa_air_r4sc_count_wl(ops, None, m)

# local
def xa_air_r4sc_count_wl(ops, wl, m):
    if (ops is None):
        if (wl is None):
            return m
        else:
            return xa_air_r4sc_count_wl(head(wl), tail(wl), m)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            v = xa_air_v_op_arg1(a)
            c = m.get(v)
            return xa_air_r4sc_count_wl(tail(ops), wl, map_put(m, v, (1 if (c is None) else al_wrap((c + 1)))))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r4sc_count_wl(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r4sc_count_wl([nth(2, a)], cons(tail(ops), wl), m)
        else:
            return xa_air_r4sc_count_wl(tail(ops), wl, m)

# Collect `uc-m`, `cm`, `st-bases` (all store base vars), `has-impure` (any call/storex/atomic/wb/v.store),
# `esc-v` (any var used outside `l.load val v 7/15`, `l.val.bits v`, or `ret`), and `vb-of` (`l.val.bits` dst -> src).
# local
def xa_air_r4sc_mark_all_ops(ops, wl, m):
    if (ops is None):
        if (wl is None):
            return m
        else:
            return xa_air_r4sc_mark_all_ops(head(wl), tail(wl), m)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            return xa_air_r4sc_mark_all_ops(tail(ops), wl, map_put(m, xa_air_v_op_arg1(a), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r4sc_mark_all_ops(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r4sc_mark_all_ops([nth(2, a)], cons(tail(ops), wl), m)
        else:
            return xa_air_r4sc_mark_all_ops(tail(ops), wl, m)

# local
def xa_air_r4sc_safe_v_use_p(ins):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    return (
        (
            al_equal(op, "l.load") and
            (
                al_bool((xa_air_inst_attrs(ins) is None)) and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                        (
                            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "val") and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                                    (al_equal(xa_air_v_op_arg1(nth(2, as_)), 7) or al_equal(xa_air_v_op_arg1(nth(2, as_)), 15))
                                )
                            )
                        )
                    )
                )
            )
        ) or
        (
            al_equal(op, "l.val.bits") and
            (
                al_bool((xa_air_inst_attrs(ins) is None)) and
                (al_bool(al_num_eq(xa_list_len(as_), 1)) and al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            )
        )
    )

# local
def xa_air_r4sc_safe_vb_use_p(ins):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    return (
        (al_equal(op, "l.and") or al_equal(op, "l.eq")) and
        (
            al_bool(al_num_eq(xa_list_len(as_), 2)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                (
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), 7)
                )
            )
        )
    )

# Strict fail-closed allowlist of pure non-writing AIR-L ops for R4-8 Rule 2 (`l.store` is separately constrained
# by `all-init-stores-p` to fresh `uc[p]==3` cons initialization stores only!).
# local
def xa_air_r4sc_pure_op_p(op: str):
    return (
        al_equal(op, "l.alloc") or
        (
            al_equal(op, "l.load") or
            (
                al_equal(op, "l.loadx") or
                (
                    al_equal(op, "l.tag") or
                    (
                        al_equal(op, "l.untag") or
                        (
                            al_equal(op, "l.val.bits") or
                            (
                                al_equal(op, "l.fix.word") or
                                (
                                    al_equal(op, "h.const") or
                                    (
                                        al_equal(op, "l.select") or
                                        (
                                            al_equal(op, "l.add") or
                                            (
                                                al_equal(op, "l.sub") or
                                                (
                                                    al_equal(op, "l.mul") or
                                                    (
                                                        al_equal(op, "l.and") or
                                                        (
                                                            al_equal(op, "l.or") or
                                                            (
                                                                al_equal(op, "l.xor") or
                                                                (
                                                                    al_equal(op, "l.shl") or
                                                                    (
                                                                        al_equal(op, "l.shr") or
                                                                        (
                                                                            al_equal(op, "l.sar") or
                                                                            (
                                                                                al_equal(op, "l.sext") or
                                                                                (
                                                                                    al_equal(op, "l.zext") or
                                                                                    (
                                                                                        al_equal(op, "l.trunc") or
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
                                                                                                                    (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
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

# local
def xa_air_r4sc_scan_iv(iv: list[Any], i: int, n: int, b: int, uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb):
    if (i >= n):
        return [uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        uc1 = xa_air_r4sc_count_ops(as_, uc_m)
        ok_init_st = (
            al_equal(op, "l.store") and
            (
                al_bool((xa_air_inst_attrs(ins) is None)) and
                (al_bool(al_num_eq(xa_list_len(as_), 4)) and al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            )
        )
        imp1 = (
            impure
            if al_truthy(impure)
            else al_bool((not (al_truthy(ok_init_st) or al_truthy(xa_air_r4sc_pure_op_p(op)))))
        )
        st1 = (map_put(st_m, xa_air_v_op_arg1(nth(1, as_)), True) if al_truthy(ok_init_st) else st_m)
        esc1 = (
            esc_v
            if al_truthy(xa_air_r4sc_safe_v_use_p(ins))
            else xa_air_r4sc_mark_all_ops(as_, None, esc_v)
        )
        vb1 = (
            map_put(vb_of, d, xa_air_v_op_arg1(head(as_)))
            if (al_equal(op, "l.val.bits") and
                (not (d is None)) and
                (xa_air_inst_attrs(ins) is None) and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")))
            else vb_of
        )
        evb1 = (
            esc_vb
            if al_truthy(xa_air_r4sc_safe_vb_use_p(ins))
            else xa_air_r4sc_mark_all_ops(as_, None, esc_vb)
        )
        cm1 = (
            (
                lambda p:
                    (
                        lambda s1:
                            (
                                lambda s2:
                                    (
                                        lambda tg:
                                            (
                                                lambda a1:
                                                    (
                                                        lambda a2:
                                                            (
                                                                lambda at:
                                                                    (
                                                                        lambda v:
                                                                            (
                                                                                map_put(cm, v, [b, p, nth(3, a1), nth(3, a2)])
                                                                                if ((not (p is None)) and
                                                                                    (not (v is None)) and
                                                                                    (xa_air_inst_facts(tg) is None) and
                                                                                    (xa_air_inst_attrs(s1) is None) and
                                                                                    (xa_air_inst_attrs(s2) is None) and
                                                                                    (xa_air_inst_attrs(tg) is None) and
                                                                                    al_equal(str(xa_air_inst_op(s1)), "l.store") and
                                                                                    al_num_eq(xa_list_len(a1), 4) and
                                                                                    al_eq(xa_air_v_op_tag(nth(0, a1)), sym("imm-type")) and
                                                                                    al_equal(str(xa_air_v_op_arg1(nth(0, a1))), "val") and
                                                                                    al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(1, a1)), p) and
                                                                                    al_eq(xa_air_v_op_tag(nth(2, a1)), sym("imm-i")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(2, a1)), 8) and
                                                                                    al_equal(str(xa_air_inst_op(s2)), "l.store") and
                                                                                    al_num_eq(xa_list_len(a2), 4) and
                                                                                    al_eq(xa_air_v_op_tag(nth(0, a2)), sym("imm-type")) and
                                                                                    al_equal(str(xa_air_v_op_arg1(nth(0, a2))), "val") and
                                                                                    al_eq(xa_air_v_op_tag(nth(1, a2)), sym("var")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(1, a2)), p) and
                                                                                    al_eq(xa_air_v_op_tag(nth(2, a2)), sym("imm-i")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(2, a2)), 16) and
                                                                                    al_equal(str(xa_air_inst_op(tg)), "l.tag") and
                                                                                    al_num_eq(xa_list_len(at), 2) and
                                                                                    al_eq(xa_air_v_op_tag(nth(0, at)), sym("var")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(0, at)), p) and
                                                                                    al_eq(xa_air_v_op_tag(nth(1, at)), sym("imm-i")) and
                                                                                    al_equal(xa_air_v_op_arg1(nth(1, at)), 1))
                                                                                else cm
                                                                            )
                                                                    )(xa_air_r4_one_dst(tg))
                                                            )(xa_air_inst_args(tg))
                                                    )(xa_air_inst_args(s2))
                                            )(xa_air_inst_args(s1))
                                    )(al_vec_ref(iv, al_wrap((i + 3))))
                            )(al_vec_ref(iv, al_wrap((i + 2))))
                    )(al_vec_ref(iv, al_wrap((i + 1))))
            )(d)
            if ((al_wrap((i + 4)) <= n) and
                al_equal(op, "l.alloc") and
                (xa_air_inst_attrs(ins) is None) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), 24) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 6152))
            else cm
        )
        return xa_air_r4sc_scan_iv(iv, al_wrap((i + 1)), n, b, uc1, st1, imp1, cm1, esc1, vb1, evb1)

# local
def xa_air_r4sc_scan_blks(blocks: list[Any], b: int, nb: int, uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb):
    if (b >= nb):
        return [uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r = xa_air_r4sc_scan_iv(iv, 0, al_len(iv), b, uc_m, st_m, impure, cm, esc_v, vb_of, esc_vb)
        uc2 = (nth(0, r) if (tm is None) else xa_air_r4sc_count_ops(xa_air_term_args(tm), nth(0, r)))
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        imp2 = al_or(nth(2, r), lambda: (al_equal(top, "tailcall") or al_equal(top, "tailcall.ind")))
        esc2 = (
            nth(4, r)
            if ((tm is None) or al_equal(top, "ret"))
            else xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), None, nth(4, r))
        )
        evb2 = (nth(6, r) if (tm is None) else xa_air_r4sc_mark_all_ops(xa_air_term_args(tm), None, nth(6, r)))
        return xa_air_r4sc_scan_blks(blocks, al_wrap((b + 1)), nb, uc2, nth(1, r), imp2, nth(3, r), esc2, nth(5, r), evb2)

# Propagate any escaping `l.val.bits` dst back to its source var in `esc-v`.
# local
def xa_air_r4sc_prop_vb(ks, vb_of, esc_vb, esc_v):
    if (ks is None):
        return esc_v
    else:
        d = head(ks)
        return xa_air_r4sc_prop_vb(tail(ks), vb_of, esc_vb, (map_put(esc_v, vb_of.get(d), True) if (d in esc_vb) else esc_v))

# local
def xa_air_r4sc_cm_p_set(ks, cm, uc_m, acc):
    if (ks is None):
        return acc
    else:
        e = cm.get(head(ks))
        p = nth(1, e)
        return xa_air_r4sc_cm_p_set(tail(ks), cm, uc_m, (map_put(acc, p, True) if al_equal(uc_m.get(p), 3) else acc))

# local
def xa_air_r4sc_all_init_stores_p(ks, cm_p_set):
    if (ks is None):
        return True
    elif (head(ks) in cm_p_set):
        return xa_air_r4sc_all_init_stores_p(tail(ks), cm_p_set)
    else:
        return None

# Keep only provably immutable `cons` entries: `uc[p] == 3` AND either:
#   (Rule 1) `v` never escapes (`not (has esc-v v)`), OR
#   (Rule 2) the entire function is call-free and EVERY store initializes a fresh `uc[p]==3` cons cell!
# local
def xa_air_r4sc_filter(ks, cm, uc_m, esc_v, pure_cons_fn, acc):
    if (ks is None):
        return acc
    else:
        v = head(ks)
        e = cm.get(v)
        p = nth(1, e)
        if (al_equal(uc_m.get(p), 3) and (al_truthy(pure_cons_fn) or (not (v in esc_v)))):
            return xa_air_r4sc_filter(tail(ks), cm, uc_m, esc_v, pure_cons_fn, map_put(acc, v, e))
        else:
            return xa_air_r4sc_filter(tail(ks), cm, uc_m, esc_v, pure_cons_fn, acc)

# Forward `l.load val v 7 -> a`, `l.load val v 15 -> b`, `l.and (l.val.bits v) 7 -> 1`, `l.eq (l.val.bits v) 7 -> false`.
# local
def xa_air_r4sc_fwd_iv(iv: list[Any], i: int, n: int, b: int, cm, idom, nb: int, bm, sub_m, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), bm, sub_m, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(op, "l.val.bits") and
            (not (d is None)) and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            (xa_air_v_op_arg1(head(as_)) in cm) and
            al_truthy(xa_air_r1_dom_p(nth(0, cm.get(xa_air_v_op_arg1(head(as_)))), b, idom, nb))):
            return xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, map_put(bm, d, xa_air_v_op_arg1(head(as_))), sub_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.load") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 3) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "val") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(1, as_)) in cm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            (al_equal(xa_air_v_op_arg1(nth(2, as_)), 7) or al_equal(xa_air_v_op_arg1(nth(2, as_)), 15)) and
            al_truthy(xa_air_r1_dom_p(nth(0, cm.get(xa_air_v_op_arg1(nth(1, as_)))), b, idom, nb))):
            e = cm.get(xa_air_v_op_arg1(nth(1, as_)))
            rep0 = (nth(2, e) if al_equal(xa_air_v_op_arg1(nth(2, as_)), 7) else nth(3, e))
            rep = xa_air_r4_resolve_sub(rep0, sub_m, 16)
            return xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, map_put(sub_m, d, rep), acc, True)
        elif (al_equal(op, "l.and") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in bm) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 7)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                [[sym("imm-i"), 1], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ni, acc), True)
        elif (al_equal(op, "l.eq") and
            (not (d is None)) and
            (xa_air_inst_facts(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in bm) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 7)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.eq",
                [[sym("imm-i"), 1], [sym("imm-i"), 0]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ni, acc), True)
        else:
            return xa_air_r4sc_fwd_iv(iv, al_wrap((i + 1)), n, b, cm, idom, nb, bm, sub_m, cons(ins, acc), chg)

# local
def xa_air_r4sc_fwd_rpo(rpo, blocks: list[Any], cm, idom, nb: int, bm, sub_m, edits, chg):
    if (rpo is None):
        return [edits, sub_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r4sc_fwd_iv(iv, 0, al_len(iv), b, cm, idom, nb, bm, sub_m, None, None)
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(3, r))
            else edits
        )
        return xa_air_r4sc_fwd_rpo(tail(rpo), blocks, cm, idom, nb, nth(1, r), nth(2, r), ed1, (chg if al_truthy(chg) else nth(3, r)))

# Delete dead non-escaping `cons` allocation 4-tuples (`uc[v] == 0` and `uc[p] == 3`).
# In Alien AIR-L (matching `xa_air_opt_licm.aln` & `xa_air_opt_ipa.aln`), `l.alloc` is a pure GC heap allocation whose
# OOM aborts the process rather than raising a catchable exception, so dead non-escaping `l.alloc` tuples are pure DCE.
# local
def xa_air_r4sc_dce_iv(iv: list[Any], i: int, n: int, dead_p, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_r4_one_dst(ins)
        if ((al_wrap((i + 4)) <= n) and al_equal(op, "l.alloc") and (not (d is None)) and (d in dead_p)):
            return xa_air_r4sc_dce_iv(iv, al_wrap((i + 4)), n, dead_p, acc, True)
        else:
            return xa_air_r4sc_dce_iv(iv, al_wrap((i + 1)), n, dead_p, cons(ins, acc), chg)

# local
def xa_air_r4sc_dce_blks(blocks: list[Any], b: int, nb: int, dead_p, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r4sc_dce_iv(iv, 0, al_len(iv), dead_p, None, None)
        if al_truthy(tail(r)):
            return xa_air_r4sc_dce_blks(blocks, al_wrap((b + 1)), nb, dead_p, cons(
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
            return xa_air_r4sc_dce_blks(blocks, al_wrap((b + 1)), nb, dead_p, cons(blk, acc), chg)

# local
def xa_air_r4sc_dead_ps(ks, cm, uc_m, acc):
    if (ks is None):
        return acc
    else:
        v = head(ks)
        e = cm.get(v)
        vc = uc_m.get(v)
        return xa_air_r4sc_dead_ps(tail(ks), cm, uc_m, (map_put(acc, nth(1, e), True) if ((vc is None) or al_num_eq(vc, 0)) else acc))

# local
def xa_air_r4sc_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((nb < 1) or (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                sc = xa_air_r4sc_scan_blks(blks, 0, nb, {}, {}, None, {}, {}, {}, {})
                uc_m = nth(0, sc)
                st_m = nth(1, sc)
                impure = nth(2, sc)
                raw_cm = nth(3, sc)
                esc_v = xa_air_r4sc_prop_vb(map_keys(nth(5, sc)), nth(5, sc), nth(6, sc), nth(4, sc))
                cm_ps = xa_air_r4sc_cm_p_set(map_keys(raw_cm), raw_cm, uc_m, {})
                pure_fn = (xa_air_r4sc_all_init_stores_p(map_keys(st_m), cm_ps) if (not al_truthy(impure)) else None)
                cm = xa_air_r4sc_filter(map_keys(raw_cm), raw_cm, uc_m, esc_v, pure_fn, {})
                if al_num_eq(al_len(cm), 0):
                    return fn
                else:
                    fw = xa_air_r4sc_fwd_rpo(rpo, blks, cm, idom, nb, {}, {}, {}, None)
                    sub_m = nth(1, fw)
                    f1 = (fn if (not al_truthy(nth(2, fw))) else (fn if ((al_len(sub_m) > 0) and (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, sub_m)))) else (
                        lambda b1:
                            (
                                lambda b2:
                                    xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2)))
                            )((b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None)))
                    )(xa_air_r2_apply_edits(blks, 0, nb, nth(0, fw), None))))
                    blks1 = xa_air_fn_blocks(f1)
                    nb1 = al_len(blks1)
                    sc1 = xa_air_r4sc_scan_blks(blks1, 0, nb1, {}, {}, None, {}, {}, {}, {})
                    uc1 = nth(0, sc1)
                    raw1 = nth(3, sc1)
                    esc1 = xa_air_r4sc_prop_vb(map_keys(nth(5, sc1)), nth(5, sc1), nth(6, sc1), nth(4, sc1))
                    cm1_ps = xa_air_r4sc_cm_p_set(map_keys(raw1), raw1, uc1, {})
                    pure1 = (
                        xa_air_r4sc_all_init_stores_p(map_keys(nth(1, sc1)), cm1_ps)
                        if (not al_truthy(nth(2, sc1)))
                        else None
                    )
                    cm1 = xa_air_r4sc_filter(map_keys(raw1), raw1, uc1, esc1, pure1, {})
                    dead_p = xa_air_r4sc_dead_ps(map_keys(cm1), cm1, uc1, {})
                    dr = (
                        cons(blks1, None)
                        if al_num_eq(al_len(dead_p), 0)
                        else xa_air_r4sc_dce_blks(blks1, 0, nb1, dead_p, None, None)
                    )
                    f2 = (xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, head(dr))) if al_truthy(tail(dr)) else f1)
                    if al_eq(f2, fn):
                        return fn
                    else:
                        return xa_air_r4sc_rounds(f2, al_wrap((rem - 1)))

def xa_air_opt_r4_sroa_cons_fn(fn):
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))):
        return fn
    else:
        return xa_air_r4sc_rounds(fn, 4)

# Clone `fn` specialized to constant `(l1 = ka, l2 = kb)` and simplify with `fn-core + cfg-dce + sroa-cons`!
# Returns the simplified specialized `air-fn` (with all blocks renamed by `sfx`), or nil if too large.
# local
def xa_air_r4en_del_params(ps, m):
    if (ps is None):
        return m
    else:
        return xa_air_r4en_del_params(tail(ps), map_del(m, xa_air_v_param_name(head(ps))))

# local
def xa_air_r4en_spec_case(fn, l1_nm, l2_nm, ka: int, kb: int, base_sfx, vt, bi):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    b0 = blocks[0]
    iv0 = xa_air_blk_insts(b0)
    iv0b = xa_air_r4en_sub_b0(iv0, 0, al_len(iv0), l1_nm, l2_nm, ka, kb, None)
    nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        xa_air_blk_params(b0),
        iv0b,
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
    )
    b1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, 0, nb0), None)
    f0 = xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b1)))
    f1 = xa_air_opt_l_fn_core(xa_air_opt_r4_sroa_cons_fn(xa_air_r2j_loop(f0, 48)))
    blks2 = xa_air_fn_blocks(f1)
    nb2 = al_len(blks2)
    if (nb2 > 28):
        return None
    else:
        bids = xa_air_r4en_range(0, nb2, None)
        ds = xa_air_r2eq_dset(bids, blks2, {}, {})
        dset = xa_air_r4en_del_params(xa_air_blk_params(blks2[0]), head(ds))
        bset_n = tail(ds)
        sfx = xa_air_r2_pick_sfx(base_sfx, map_keys(dset), map_keys(bset_n), vt, bi, 0)
        vren = xa_air_r2u_build_vren(map_keys(dset), sfx, {})
        return xa_air_r4en_ren_blks(blks2, 0, nb2, vren, bset_n, sfx, None)

# local
def xa_air_r4en_range(i: int, n: int, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_r4en_range(al_wrap((i + 1)), n, cons(i, acc))

# local
def xa_air_r4en_sub_b0(iv: list[Any], i: int, n: int, l1, l2, ka: int, kb: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        d = xa_air_r4_one_dst(ins)
        if al_equal(d, l1):
            return xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(
                xa_air_mk_inst([[l1, "i64"]], "l.add", [[sym("imm-i"), ka], [sym("imm-i"), 0]], None, None, None),
                acc
            ))
        elif al_equal(d, l2):
            return xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(
                xa_air_mk_inst([[l2, "i64"]], "l.add", [[sym("imm-i"), kb], [sym("imm-i"), 0]], None, None, None),
                acc
            ))
        else:
            return xa_air_r4en_sub_b0(iv, al_wrap((i + 1)), n, l1, l2, ka, kb, cons(ins, acc))

# local
def xa_air_r4en_ren_blks(blks: list[Any], b: int, nb: int, vren, bset_n, sfx, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blks, b)
        bnm = (str(xa_air_blk_name(blk)) + sfx)
        ps1 = (None if al_num_eq(b, 0) else xa_air_r4ml_ren_params(xa_air_blk_params(blk), vren, None))
        iv1 = xa_air_r2u_ren_insts(
            xa_air_blk_insts(blk),
            0,
            al_len(xa_air_blk_insts(blk)),
            vren,
            bset_n,
            "",
            "",
            sfx,
            None
        )
        tm = xa_air_blk_term(blk)
        tm1 = xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )
        return xa_air_r4en_ren_blks(blks, al_wrap((b + 1)), nb, vren, bset_n, sfx, cons(xa_air_mk_blk(-1, bnm, ps1, iv1, tm1, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r4en_call_free_p(blks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            al_equal(top, "tailcall") or
            al_equal(top, "tailcall.ind") or
            (not al_truthy(xa_air_r4ml_insts_ok(iv, 0, al_len(iv))))):
            return None
        else:
            return xa_air_r4en_call_free_p(blks, al_wrap((b + 1)), nb)

# Specialize a call-free, loop-free function whose `b0` (with 0 preds) begins with `l1=(l.val.bits p0),
# l2=(l.val.bits p1), l3=(l.add l1 l2), l5=(l.sub (i 24) l3)` onto the 6 permutation pairs with exact fallback.
def xa_air_opt_r4_split_enum_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    b0 = blks[0]
    iv0 = xa_air_blk_insts(b0)
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    pri = xa_air_opt_blks_pri(blks, bi)
    preds_m = nth(0, pri)
    it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 12) or
        (nb > 96) or
        (al_len(iv0) < 4) or
        pairp(preds_m.get(0)) or
        (str(xa_air_blk_name(b0)) in it) or
        (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb))) or
        (not al_truthy(xa_air_r4en_call_free_p(blks, 0, nb)))):
        return fn
    else:
        i0 = iv0[0]
        i1 = iv0[1]
        i2 = iv0[2]
        i3 = iv0[3]
        l1 = xa_air_r4_one_dst(i0)
        l2 = xa_air_r4_one_dst(i1)
        l3 = xa_air_r4_one_dst(i2)
        l5 = xa_air_r4_one_dst(i3)
        if (not ((not (l1 is None)) and
            (not (l2 is None)) and
            (not (l3 is None)) and
            (not (l5 is None)) and
            (xa_air_inst_facts(i0) is None) and
            (xa_air_inst_facts(i1) is None) and
            al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
            al_equal(str(xa_air_inst_op(i1)), "l.val.bits") and
            al_equal(str(xa_air_inst_op(i2)), "l.add") and
            al_equal(str(xa_air_inst_op(i3)), "l.sub") and
            al_num_eq(xa_list_len(xa_air_inst_args(i2)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i2))), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(i2))), l1) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i2))), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i2))), l2) and
            al_num_eq(xa_list_len(xa_air_inst_args(i3)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(i3))), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(0, xa_air_inst_args(i3))), 24) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(i3))), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(i3))), l3))):
            return fn
        else:
            c01 = xa_air_r4en_spec_case(fn, l1, l2, 0, 8, "_e01_", vt, bi)
            c02 = (None if (c01 is None) else xa_air_r4en_spec_case(fn, l1, l2, 0, 16, "_e02_", vt, bi))
            c10 = (None if (c02 is None) else xa_air_r4en_spec_case(fn, l1, l2, 8, 0, "_e10_", vt, bi))
            c12 = (None if (c10 is None) else xa_air_r4en_spec_case(fn, l1, l2, 8, 16, "_e12_", vt, bi))
            c20 = (None if (c12 is None) else xa_air_r4en_spec_case(fn, l1, l2, 16, 0, "_e20_", vt, bi))
            c21 = (None if (c20 is None) else xa_air_r4en_spec_case(fn, l1, l2, 16, 8, "_e21_", vt, bi))
            if (c21 is None):
                return fn
            else:
                fb_nm = xa_air_opt_loop_fresh_blk("_r4efb_", "", 0, bi, {})
                tk0 = map_put({}, fb_nm, True)
                d0_nm = xa_air_opt_loop_fresh_blk("_r4ed0_", "", 0, bi, tk0)
                tk1 = map_put(tk0, d0_nm, True)
                d1_nm = xa_air_opt_loop_fresh_blk("_r4ed1_", "", 0, bi, tk1)
                tk2 = map_put(tk1, d1_nm, True)
                d2_nm = xa_air_opt_loop_fresh_blk("_r4ed2_", "", 0, bi, tk2)
                tk3 = map_put(tk2, d2_nm, True)
                d1b_nm = xa_air_opt_loop_fresh_blk("_r4ed1b_", "", 0, bi, tk3)
                tk4 = map_put(tk3, d1b_nm, True)
                d2b_nm = xa_air_opt_loop_fresh_blk("_r4ed2b_", "", 0, bi, tk4)
                tk5 = map_put(tk4, d2b_nm, True)
                d2c_nm = xa_air_opt_loop_fresh_blk("_r4ed2c_", "", 0, bi, tk5)
                tk6 = map_put(tk5, d2c_nm, True)
                d3c_nm = xa_air_opt_loop_fresh_blk("_r4ed3c_", "", 0, bi, tk6)
                tk7 = map_put(tk6, d3c_nm, True)
                d4c_nm = xa_air_opt_loop_fresh_blk("_r4ed4c_", "", 0, bi, tk7)
                k0 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 0, vt, {})
                vk0 = map_put({}, k0, True)
                k1 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 1, vt, vk0)
                vk1 = map_put(vk0, k1, True)
                k2 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 2, vt, vk1)
                vk2 = map_put(vk1, k2, True)
                k3 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 3, vt, vk2)
                vk3 = map_put(vk2, k3, True)
                k4 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 4, vt, vk3)
                vk4 = map_put(vk3, k4, True)
                k5 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 5, vt, vk4)
                vk5 = map_put(vk4, k5, True)
                k6 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 6, vt, vk5)
                vk6 = map_put(vk5, k6, True)
                k7 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 7, vt, vk6)
                vk7 = map_put(vk6, k7, True)
                k8 = xa_air_opt_loop_fresh_blk("_r4ek_", "", 8, vt, vk7)
                fb_iv = xa_air_r1_vec_slice(iv0, 2, al_len(iv0), None)
                fb_blk = xa_air_mk_blk(-1, fb_nm, None, fb_iv, xa_air_blk_term(b0), ["cold"])
                b0_new = xa_air_mk_blk(
                    0,
                    xa_air_blk_name(b0),
                    xa_air_blk_params(b0),
                    xa_air_list_to_vec(
                        [
                            i0,
                            i1,
                            xa_air_mk_inst([[k0, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 0]], None, None, None)
                        ]
                    ),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k0], [sym("blk-ref"), d0_nm, None], [sym("blk-ref"), d1_nm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(b0)
                )
                e01 = str(xa_air_blk_name(head(c01)))
                e02 = str(xa_air_blk_name(head(c02)))
                e10 = str(xa_air_blk_name(head(c10)))
                e12 = str(xa_air_blk_name(head(c12)))
                e20 = str(xa_air_blk_name(head(c20)))
                e21 = str(xa_air_blk_name(head(c21)))
                bd0 = xa_air_mk_blk(
                    -1,
                    d0_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k1, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 8]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k1], [sym("blk-ref"), e01, None], [sym("blk-ref"), d1b_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd1b = xa_air_mk_blk(
                    -1,
                    d1b_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k2, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 16]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k2], [sym("blk-ref"), e02, None], [sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd1 = xa_air_mk_blk(
                    -1,
                    d1_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k3, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 8]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k3], [sym("blk-ref"), d2_nm, None], [sym("blk-ref"), d2b_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd2 = xa_air_mk_blk(
                    -1,
                    d2_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k4, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 0]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k4], [sym("blk-ref"), e10, None], [sym("blk-ref"), d2c_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd2c = xa_air_mk_blk(
                    -1,
                    d2c_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k5, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 16]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k5], [sym("blk-ref"), e12, None], [sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd2b = xa_air_mk_blk(
                    -1,
                    d2b_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k6, "b1"]], "l.eq", [[sym("var"), l1], [sym("imm-i"), 16]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k6], [sym("blk-ref"), d3c_nm, None], [sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd3c = xa_air_mk_blk(
                    -1,
                    d3c_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k7, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 0]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k7], [sym("blk-ref"), e20, None], [sym("blk-ref"), d4c_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                bd4c = xa_air_mk_blk(
                    -1,
                    d4c_nm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[k8, "b1"]], "l.eq", [[sym("var"), l2], [sym("imm-i"), 8]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), k8], [sym("blk-ref"), e21, None], [sym("blk-ref"), fb_nm, None]],
                        None,
                        None
                    ),
                    None
                )
                orig_tail = xa_air_r1_vec_slice(blks, 1, nb, None)
                all_extra = xa_append_fast(
                    [bd0, bd1b, bd1, bd2, bd2c, bd2b, bd3c, bd4c],
                    xa_append_fast(
                        c01,
                        xa_append_fast(
                            c02,
                            xa_append_fast(c10, xa_append_fast(c12, xa_append_fast(c20, xa_append_fast(c21, [fb_blk]))))
                        )
                    )
                )
                b_all = xa_air_list_to_vec(
                    cons(
                        b0_new,
                        xa_append_fast(all_extra, reverse(xa_air_opt_gvn_prefix(orig_tail, 0, al_len(orig_tail), None)))
                    )
                )
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, b_all))

# local
def xa_air_r4dp_has_abi_p(attrs):
    if (attrs is None):
        return None
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), "abi")):
        return True
    else:
        return xa_air_r4dp_has_abi_p(tail(attrs))

# local
def xa_air_r4dp_find_dead_param(fn, ps, blks: list[Any], nb: int, idx: int):
    if (ps is None):
        return -1
    else:
        p = head(ps)
        pnm = xa_air_v_param_name(p)
        if ((idx > 0) and
            (not al_truthy(xa_air_r4jp_uses_in_p(xa_air_r4en_range(0, nb, None), blks, pnm))) and
            al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put({}, pnm, True)))):
            return idx
        else:
            return xa_air_r4dp_find_dead_param(fn, tail(ps), blks, nb, al_wrap((idx + 1)))

# Verify EVERY `call` and `tailcall` across `fns` to `nm` has exact arity `np` (and optionally var arg at `req-var-idx`).
# local
def xa_air_r4dp_callers_arity_ok(fns, nm, np: int, req_var_idx: int, skip_nm):
    if (fns is None):
        return True
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        if ((not (skip_nm is None)) and al_equal(str(xa_air_fn_name(fn)), skip_nm)):
            return xa_air_r4dp_callers_arity_ok(tail(fns), nm, np, req_var_idx, skip_nm)
        elif al_truthy(xa_air_r4dp_blks_arity_ok(blks, 0, al_len(blks), nm, np, req_var_idx)):
            return xa_air_r4dp_callers_arity_ok(tail(fns), nm, np, req_var_idx, skip_nm)
        else:
            return None

# local
def xa_air_r4dp_blks_arity_ok(blks: list[Any], b: int, nb: int, nm, np: int, req_var_idx: int):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        tm_ok = (
            (
                lambda as_:
                    (
                        al_bool(al_num_eq(xa_list_len(as_), np)) and
                        (al_bool((req_var_idx < 0)) or al_eq(xa_air_v_op_tag(nth(req_var_idx, as_)), sym("var")))
                    )
            )(tail(xa_air_term_args(tm)))
            if ((not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "tailcall") and
                pairp(xa_air_term_args(tm)) and
                al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) and
                al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), nm))
            else True
        )
        if (al_truthy(tm_ok) and
            al_truthy(xa_air_r4dp_iv_arity_ok(iv, 0, al_len(iv), nm, np, req_var_idx))):
            return xa_air_r4dp_blks_arity_ok(blks, al_wrap((b + 1)), nb, nm, np, req_var_idx)
        else:
            return None

# local
def xa_air_r4dp_iv_arity_ok(iv: list[Any], i: int, n: int, nm, np: int, req_var_idx: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), nm)):
            cargs = tail(as_)
            if (al_num_eq(xa_list_len(cargs), np) and
                ((req_var_idx < 0) or al_eq(xa_air_v_op_tag(nth(req_var_idx, cargs)), sym("var")))):
                return xa_air_r4dp_iv_arity_ok(iv, al_wrap((i + 1)), n, nm, np, req_var_idx)
            else:
                return None
        else:
            return xa_air_r4dp_iv_arity_ok(iv, al_wrap((i + 1)), n, nm, np, req_var_idx)

# local
def xa_air_r4dp_collect(all_fns, fns, ptw_m, bad_m, dp_m):
    if (fns is None):
        return dp_m
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        at = xa_air_fn_attrs(fn)
        ps = xa_air_fn_params(fn)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        if ((not (nm in ptw_m)) or
            (nm in bad_m) or
            (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
            al_truthy(xa_air_v_has_attr_p(at, "raw-mv")) or
            al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
            al_truthy(xa_air_r4dp_has_abi_p(at)) or
            (not al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) or
            (xa_list_len(ps) < 2)):
            return xa_air_r4dp_collect(all_fns, tail(fns), ptw_m, bad_m, dp_m)
        else:
            bi = xa_air_fn_blkidx(fn)
            preds_m = nth(0, xa_air_opt_blks_pri(blks, bi))
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            b0_ok = (al_bool((preds_m.get(0) is None)) and al_bool((not (str(xa_air_blk_name(blks[0])) in it))))
            di = (xa_air_r4dp_find_dead_param(fn, ps, blks, nb, 0) if al_truthy(b0_ok) else -1)
            dp1 = (
                map_put(dp_m, nm, cons(di, xa_list_len(ps)))
                if ((di > 0) and al_truthy(xa_air_r4dp_callers_arity_ok(all_fns, nm, xa_list_len(ps), -1, None)))
                else dp_m
            )
            return xa_air_r4dp_collect(all_fns, tail(fns), ptw_m, bad_m, dp1)

# local
def xa_air_r4dp_rw_iv(iv: list[Any], i: int, n: int, dp_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))):
            cnm = str(xa_air_v_op_arg1(head(as_)))
            dp = dp_m.get(cnm)
            cargs = tail(as_)
            hit_dp = (al_bool((not (dp is None))) and al_bool(al_num_eq(xa_list_len(cargs), tail(dp))))
            ins1 = (
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons(head(as_), xa_air_r4d2_drop_nth(cargs, head(dp), 0, None)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                if al_truthy(hit_dp)
                else ins
            )
            return xa_air_r4dp_rw_iv(iv, al_wrap((i + 1)), n, dp_m, cons(ins1, acc), (chg if al_truthy(chg) else hit_dp))
        else:
            return xa_air_r4dp_rw_iv(iv, al_wrap((i + 1)), n, dp_m, cons(ins, acc), chg)

# local
def xa_air_r4dp_rw_blks(blks: list[Any], b: int, nb: int, dp_m, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        r = xa_air_r4dp_rw_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), dp_m, None, None)
        t_hit = (
            (
                (
                    (
                        (
                            lambda cnm:
                                (
                                    lambda dp:
                                        (
                                            al_bool((not (dp is None))) and
                                            al_bool(al_num_eq(xa_list_len(tail(xa_air_term_args(tm))), tail(dp)))
                                        )
                                )(dp_m.get(cnm))
                        )(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))))
                        if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym"))
                        else None
                    )
                    if pairp(xa_air_term_args(tm))
                    else None
                )
                if al_equal(str(xa_air_term_op(tm)), "tailcall")
                else None
            )
            if (not (tm is None))
            else None
        )
        tm1 = (
            (
                lambda tas:
                    (
                        lambda dp:
                            xa_air_mk_term(
                                "tailcall",
                                cons(head(tas), xa_air_r4d2_drop_nth(tail(tas), head(dp), 0, None)),
                                xa_air_term_src(tm),
                                xa_air_term_attrs(tm)
                            )
                    )(dp_m.get(str(xa_air_v_op_arg1(head(tas)))))
            )(xa_air_term_args(tm))
            if al_truthy(t_hit)
            else tm
        )
        bchg = al_or(tail(r), lambda: t_hit)
        nbk = (
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), head(r), tm1, xa_air_blk_attrs(blk))
            if al_truthy(bchg)
            else blk
        )
        return xa_air_r4dp_rw_blks(blks, al_wrap((b + 1)), nb, dp_m, cons(nbk, acc), (chg if al_truthy(chg) else bchg))

# local
def xa_air_r4dp_rw_fn(fn, dp_m):
    nm = str(xa_air_fn_name(fn))
    dp = dp_m.get(nm)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    r = xa_air_r4dp_rw_blks(blks, 0, nb, dp_m, None, None)
    b1 = head(r)
    ps1 = (
        xa_air_r4d2_drop_nth(xa_air_fn_params(fn), head(dp), 0, None)
        if (not (dp is None))
        else xa_air_fn_params(fn)
    )
    b2 = (
        (
            lambda e0:
                (
                    lambda ne0:
                        xa_air_r2_apply_edits(b1, 0, nb, map_put({}, 0, ne0), None)
                )(xa_air_mk_blk(
                        0,
                        xa_air_blk_name(e0),
                        ps1,
                        xa_air_blk_insts(e0),
                        xa_air_blk_term(e0),
                        xa_air_blk_attrs(e0)
                    ))
        )(b1[0])
        if (not (dp is None))
        else b1
    )
    if ((dp is None) and (not al_truthy(tail(r)))):
        return fn
    else:
        f1 = xa_air_mk_fn(
            xa_air_fn_name(fn),
            ps1,
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            b2,
            {},
            None,
            {},
            xa_air_fn_attrs(fn)
        )
        return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, b2))

# local
def xa_air_r4dp_map_fns(fns, dp_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_r4dp_map_fns(tail(fns), dp_m, cons(xa_air_r4dp_rw_fn(head(fns), dp_m), acc))

# Collect every function symbol appearing anywhere other than as the direct callee of a `call`/`tailcall` (fail-closed!).
# local
def xa_air_r4dp_bad_ops(ops, wl, m):
    if (ops is None):
        if (wl is None):
            return m
        else:
            return xa_air_r4dp_bad_ops(head(wl), tail(wl), m)
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("imm-sym")):
            return xa_air_r4dp_bad_ops(tail(ops), wl, map_put(m, str(xa_air_v_op_arg1(a)), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r4dp_bad_ops(xa_air_v_op_arg2(a), cons(tail(ops), wl), m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r4dp_bad_ops([nth(2, a)], cons(tail(ops), wl), m)
        else:
            return xa_air_r4dp_bad_ops(tail(ops), wl, m)

# local
def xa_air_r4dp_bad_iv(iv: list[Any], i: int, n: int, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ops = (
            tail(as_)
            if (al_equal(op, "call") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
            else as_
        )
        return xa_air_r4dp_bad_iv(iv, al_wrap((i + 1)), n, xa_air_r4dp_bad_ops(ops, None, m))

# local
def xa_air_r4dp_bad_blks(blks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        m1 = xa_air_r4dp_bad_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), m)
        tops = (
            None
            if (tm is None)
            else (
                lambda as_:
                    (
                        tail(as_)
                        if (al_equal(str(xa_air_term_op(tm)), "tailcall") and
                            pairp(as_) and
                            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
                        else as_
                    )
            )(xa_air_term_args(tm))
        )
        return xa_air_r4dp_bad_blks(blks, al_wrap((b + 1)), nb, xa_air_r4dp_bad_ops(tops, None, m1))

# local
def xa_air_r4dp_collect_bad(fns, m):
    if (fns is None):
        return m
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_air_r4dp_collect_bad(tail(fns), xa_air_r4dp_bad_blks(blks, 0, al_len(blks), m))

def xa_air_opt_r4_ptw_dead_ret_fns(fns):
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    bad_m = xa_air_r4dp_collect_bad(fns, {})
    dp_m = xa_air_r4dp_collect(fns, fns, ptw_m, bad_m, {})
    if al_num_eq(al_len(dp_m), 0):
        return fns
    else:
        return xa_air_r4dp_map_fns(fns, dp_m, None)

def xa_air_opt_r4_post_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f0 = xa_air_opt_r4_sink_b0_cmp_fn(fn)
        f1 = xa_air_opt_r4_push_jparam_fn(f0)
        f2 = xa_air_opt_r4_rec_mv_leaf_fn(f1)
        f3 = xa_air_opt_r4_simp_select_store_fn(f2)
        f4 = xa_air_opt_r4_promote_loop_slot_fn(f3)
        f5 = xa_air_opt_r4_i32_sar3_fn(f4)
        f6 = xa_air_opt_r4_sroa_cons_fn(f5)
        return xa_air_opt_r5_post_fn(f6)

# local
def xa_air_r4uf_param_safe_fix_p(p):
    if ((not al_equal(str(xa_air_v_param_type(p)), "val")) or (xa_list_len(p) < 3)):
        return None
    else:
        return xa_air_r4uf_facts_ok(nth(2, p), None, None)

# local
def xa_air_r4uf_facts_ok(fs, has_fix, has_rng):
    if (fs is None):
        return (has_rng if al_truthy(has_fix) else None)
    elif al_equal(str(head(fs)), "fix"):
        return xa_air_r4uf_facts_ok(tail(fs), True, has_rng)
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "range") and
        al_num_eq(xa_list_len(head(fs)), 3) and
        al_truthy(xa_air_s3_fixnum_p(nth(1, head(fs)))) and
        al_truthy(xa_air_s3_fixnum_p(nth(2, head(fs)))) and
        (nth(1, head(fs)) >= -1000000000000000) and
        (nth(2, head(fs)) <= 1000000000000000)):
        return xa_air_r4uf_facts_ok(tail(fs), has_fix, True)
    else:
        return xa_air_r4uf_facts_ok(tail(fs), has_fix, has_rng)

# local
def xa_air_r4uf_cmp_op_p(op: str):
    return (
        al_equal(op, "l.ge") or
        (
            al_equal(op, "l.lt") or
            (
                al_equal(op, "l.le") or
                (al_equal(op, "l.gt") or (al_equal(op, "l.eq") or al_equal(op, "l.ne")))
            )
        )
    )

# Check every instruction & terminator in `fn`: verify `vb` is used ONLY in `l.sar vb 3`, `cmp vb 8*m`, or `l.add vb 8*m`,
# `add` result ONLY in `l.fix.word`, `fix.word` ONLY as arg `pidx` of self-call to `fname`, AND EVERY self-call in `fn`
# has exact arity `np` with arg `pidx` in `fw-m` and ZERO self-`tailcall`s!
# local
def xa_air_r4uf_all_self_calls_ok(blks: list[Any], b: int, nb: int, fname, pidx: int, np: int, fw_m):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        self_tc = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "tailcall") and
                (
                    pairp(xa_air_term_args(tm)) and
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) and
                        al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), fname)
                    )
                )
            )
        )
        if (al_truthy(self_tc) or
            (not al_truthy(xa_air_r4uf_iv_self_calls_ok(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), fname, pidx, np, fw_m)))):
            return None
        else:
            return xa_air_r4uf_all_self_calls_ok(blks, al_wrap((b + 1)), nb, fname, pidx, np, fw_m)

# local
def xa_air_r4uf_iv_self_calls_ok(iv: list[Any], i: int, n: int, fname, pidx: int, np: int, fw_m):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname)):
            cargs = tail(as_)
            if (al_num_eq(xa_list_len(cargs), np) and
                al_eq(xa_air_v_op_tag(nth(pidx, cargs)), sym("var")) and
                (xa_air_v_op_arg1(nth(pidx, cargs)) in fw_m)):
                return xa_air_r4uf_iv_self_calls_ok(iv, al_wrap((i + 1)), n, fname, pidx, np, fw_m)
            else:
                return None
        else:
            return xa_air_r4uf_iv_self_calls_ok(iv, al_wrap((i + 1)), n, fname, pidx, np, fw_m)

# local
def xa_air_r4uf_check_vb(fn, blks: list[Any], nb: int, fname, pidx: int, np: int, vb):
    a_res = xa_air_r4uf_scan_vb(blks, 0, nb, vb, {}, {}, True)
    if ((not al_truthy(nth(0, a_res))) or
        (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, nth(2, a_res))))):
        return None
    else:
        add_m = nth(1, a_res)
        f_res = xa_air_r4uf_scan_adds(blks, 0, nb, add_m, {}, True)
        if (not al_truthy(head(f_res))):
            return None
        else:
            fw_m = tail(f_res)
            if (al_truthy(xa_air_r4uf_scan_fws(blks, 0, nb, fname, pidx, fw_m)) and
                al_truthy(xa_air_r4uf_all_self_calls_ok(blks, 0, nb, fname, pidx, np, fw_m)) and
                al_truthy(xa_air_r2u_facts_clean_p(fn, blks, fw_m))):
                return [add_m, fw_m]
            else:
                return None

# local
def xa_air_r4uf_scan_vb(blks: list[Any], b: int, nb: int, vb, add_m, sar_m, ok):
    if ((not al_truthy(ok)) or (b >= nb)):
        return [ok, add_m, sar_m]
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and (vb in xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {}))):
            return [None, add_m, sar_m]
        else:
            r = xa_air_r4uf_scan_vb_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), vb, add_m, sar_m)
            return xa_air_r4uf_scan_vb(blks, al_wrap((b + 1)), nb, vb, nth(1, r), nth(2, r), nth(0, r))

# local
def xa_air_r4uf_scan_vb_iv(iv: list[Any], i: int, n: int, vb, add_m, sar_m):
    if (i >= n):
        return [True, add_m, sar_m]
    else:
        ins = al_vec_ref(iv, i)
        vs = xa_air_r4_inst_vars(ins, {})
        if (not (vb in vs)):
            return xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, sar_m)
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            d = xa_air_r4_one_dst(ins)
            if (al_equal(op, "l.sar") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), vb) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
                return xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, map_put(sar_m, d, True))
            elif (al_truthy(xa_air_r4uf_cmp_op_p(op)) and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), vb) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                al_truthy((
                    lambda m:
                        (
                            al_bool((m >= -1000000000000000)) and
                            (al_bool((m <= 1000000000000000)) and al_bool(al_num_eq((m & 7), 0)))
                        )
                )(xa_air_v_op_arg1(nth(1, as_))))):
                return xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, add_m, sar_m)
            elif (al_equal(op, "l.add") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), vb) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                al_truthy((
                    lambda m:
                        (al_bool((m >= -8192)) and (al_bool((m <= 8192)) and al_bool(al_num_eq((m & 7), 0))))
                )(xa_air_v_op_arg1(nth(1, as_))))):
                return xa_air_r4uf_scan_vb_iv(iv, al_wrap((i + 1)), n, vb, map_put(add_m, d, al_div(xa_air_v_op_arg1(nth(1, as_)), 8)), sar_m)
            else:
                return [None, add_m, sar_m]

# local
def xa_air_r4uf_scan_adds(blks: list[Any], b: int, nb: int, add_m, fw_m, ok):
    if ((not al_truthy(ok)) or (b >= nb)):
        return cons(ok, fw_m)
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and
            al_truthy(xa_air_r4jt_overlap_p(map_keys(add_m), xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))):
            return cons(None, fw_m)
        else:
            r = xa_air_r4uf_scan_adds_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), add_m, fw_m)
            return xa_air_r4uf_scan_adds(blks, al_wrap((b + 1)), nb, add_m, tail(r), head(r))

# local
def xa_air_r4uf_scan_adds_iv(iv: list[Any], i: int, n: int, add_m, fw_m):
    if (i >= n):
        return cons(True, fw_m)
    else:
        ins = al_vec_ref(iv, i)
        vs = xa_air_r4_inst_vars(ins, {})
        if (not al_truthy(xa_air_r4jt_overlap_p(map_keys(add_m), vs))):
            return xa_air_r4uf_scan_adds_iv(iv, al_wrap((i + 1)), n, add_m, fw_m)
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            d = xa_air_r4_one_dst(ins)
            if (al_equal(op, "l.fix.word") and
                (not (d is None)) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                (xa_air_v_op_arg1(head(as_)) in add_m)):
                return xa_air_r4uf_scan_adds_iv(iv, al_wrap((i + 1)), n, add_m, map_put(fw_m, d, xa_air_v_op_arg1(head(as_))))
            else:
                return cons(None, fw_m)

# local
def xa_air_r4uf_scan_fws(blks: list[Any], b: int, nb: int, fname, pidx: int, fw_m):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and
            al_truthy(xa_air_r4jt_overlap_p(map_keys(fw_m), xa_air_r4_collect_vars_ops(xa_air_term_args(tm), {})))):
            return None
        elif al_truthy(xa_air_r4uf_scan_fws_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), fname, pidx, fw_m)):
            return xa_air_r4uf_scan_fws(blks, al_wrap((b + 1)), nb, fname, pidx, fw_m)
        else:
            return None

# local
def xa_air_r4uf_scan_fws_iv(iv: list[Any], i: int, n: int, fname, pidx: int, fw_m):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        vs = xa_air_r4_inst_vars(ins, {})
        if (not al_truthy(xa_air_r4jt_overlap_p(map_keys(fw_m), vs))):
            return xa_air_r4uf_scan_fws_iv(iv, al_wrap((i + 1)), n, fname, pidx, fw_m)
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(op, "call") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
                (xa_list_len(tail(as_)) > pidx) and
                al_eq(xa_air_v_op_tag(nth(pidx, tail(as_))), sym("var")) and
                (xa_air_v_op_arg1(nth(pidx, tail(as_))) in fw_m) and
                (not al_truthy(xa_air_r4jt_overlap_p(map_keys(fw_m), xa_air_r4_collect_vars_ops(xa_air_r4d2_drop_nth(tail(as_), pidx, 0, None), {}))))):
                return xa_air_r4uf_scan_fws_iv(iv, al_wrap((i + 1)), n, fname, pidx, fw_m)
            else:
                return None

# local
def xa_air_r4uf_match_fn(all_fns, fn, ptw_m, bad_m):
    nm = str(xa_air_fn_name(fn))
    at = xa_air_fn_attrs(fn)
    ps = xa_air_fn_params(fn)
    np = xa_list_len(ps)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((not (nm in ptw_m)) or
        (nm in bad_m) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "raw-mv")) or
        al_truthy(xa_air_v_has_attr_p(at, "ffi-export")) or
        al_truthy(xa_air_r4dp_has_abi_p(at)) or
        (np < 2) or
        (not al_truthy(xa_air_r4_no_reg_p(blks, 0, nb)))):
        return None
    else:
        b0 = blks[0]
        iv0 = xa_air_blk_insts(b0)
        tm0 = xa_air_blk_term(b0)
        bi = xa_air_fn_blkidx(fn)
        preds_m = nth(0, xa_air_opt_blks_pri(blks, bi))
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        i0 = (iv0[0] if (al_len(iv0) > 0) else None)
        if ((i0 is None) or
            pairp(preds_m.get(0)) or
            (str(xa_air_blk_name(b0)) in it) or
            (not al_equal(str(xa_air_inst_op(i0)), "l.val.bits")) or
            (not (xa_air_inst_facts(i0) is None)) or
            (not al_num_eq(xa_list_len(xa_air_inst_args(i0)), 1)) or
            (not al_eq(xa_air_v_op_tag(head(xa_air_inst_args(i0))), sym("var")))):
            return None
        else:
            pnm = xa_air_v_op_arg1(head(xa_air_inst_args(i0)))
            vb = xa_air_r4_one_dst(i0)
            pidx = xa_air_r4sp_find_iv_pos(ps, pnm, 0)
            if ((pidx <= 0) or
                (vb is None) or
                (not al_truthy(xa_air_r4uf_param_safe_fix_p(nth(pidx, ps)))) or
                al_truthy(xa_air_r4jp_uses_outside_p(blks, 0, nb, 0, {}, pnm)) or
                al_truthy(xa_air_r4jp_iv_uses(iv0, 1, al_len(iv0), pnm)) or
                ((not (tm0 is None)) and (pnm in xa_air_r4_collect_vars_ops(xa_air_term_args(tm0), {}))) or
                (not al_truthy(xa_air_r2u_facts_clean_p(fn, blks, map_put(map_put({}, pnm, True), vb, True)))) or
                (not al_truthy(xa_air_r4dp_callers_arity_ok(all_fns, nm, np, pidx, nm)))):
                return None
            else:
                chk = xa_air_r4uf_check_vb(fn, blks, nb, nm, pidx, np, vb)
                if ((chk is None) or al_num_eq(al_len(nth(1, chk)), 0)):
                    return None
                else:
                    return [pidx, pnm, vb, nth(0, chk), nth(1, chk), np]

# Rewrite `F` itself: change param `pidx` to `(pnm i64)`, drop `l.val.bits pnm`, replace `l.sar vb 3 -> pnm`,
# `cmp vb 8*m -> cmp pnm m`, `l.add vb 8*m -> l.add pnm m`, drop `l.fix.word`, pass `add` dst directly in self-call!
# local
def xa_air_r4uf_rw_self_iv(iv: list[Any], i: int, n: int, fname, pidx: int, pnm, vb, add_m, fw_m, sub_m, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d = xa_air_r4_one_dst(ins)
        if (al_equal(op, "l.val.bits") and al_equal(d, vb)):
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, acc)
        elif (al_equal(op, "l.sar") and
            (not (d is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), vb)):
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, map_put(sub_m, d, [sym("var"), pnm]), acc)
        elif (al_truthy(xa_air_r4uf_cmp_op_p(op)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), vb)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                [[sym("var"), pnm], [sym("imm-i"), al_div(xa_air_v_op_arg1(nth(1, as_)), 8)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        elif (al_equal(op, "l.add") and (not (d is None)) and (d in add_m)):
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "l.add",
                [[sym("var"), pnm], [sym("imm-i"), add_m.get(d)]],
                None,
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        elif (al_equal(op, "l.fix.word") and (not (d is None)) and (d in fw_m)):
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, acc)
        elif (al_equal(op, "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname) and
            (xa_list_len(tail(as_)) > pidx) and
            al_eq(xa_air_v_op_tag(nth(pidx, tail(as_))), sym("var")) and
            (xa_air_v_op_arg1(nth(pidx, tail(as_))) in fw_m)):
            a_nm = fw_m.get(xa_air_v_op_arg1(nth(pidx, tail(as_))))
            cargs1 = xa_air_r4uf_set_nth(tail(as_), pidx, [sym("var"), a_nm], 0, None)
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                cons(head(as_), cargs1),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ni, acc))
        else:
            return xa_air_r4uf_rw_self_iv(iv, al_wrap((i + 1)), n, fname, pidx, pnm, vb, add_m, fw_m, sub_m, cons(ins, acc))

# local
def xa_air_r4uf_set_nth(xs, k: int, nv, i: int, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(i, k):
        return xa_air_r4uf_set_nth(tail(xs), k, nv, al_wrap((i + 1)), cons(nv, acc))
    else:
        return xa_air_r4uf_set_nth(tail(xs), k, nv, al_wrap((i + 1)), cons(head(xs), acc))

# local
def xa_air_r4uf_rw_self_blks(blks: list[Any], b: int, nb: int, fname, pidx: int, pnm, vb, add_m, fw_m, ps1, sub_m, acc):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), sub_m)
    else:
        blk = al_vec_ref(blks, b)
        r = xa_air_r4uf_rw_self_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), fname, pidx, pnm, vb, add_m, fw_m, sub_m, None)
        ps = (ps1 if al_num_eq(b, 0) else xa_air_blk_params(blk))
        return xa_air_r4uf_rw_self_blks(blks, al_wrap((b + 1)), nb, fname, pidx, pnm, vb, add_m, fw_m, ps1, tail(r), cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), ps, head(r), xa_air_blk_term(blk), xa_air_blk_attrs(blk)),
            acc
        ))

# Rewrite external callers of `uf-m`: unbox arg `pidx` via `l.val.bits + l.sar 3` right before `call`/`tailcall`!
# local
def xa_air_r4uf_rw_caller_iv(iv: list[Any], i: int, n: int, uf_m, self_nm, vt, taken, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), taken, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_truthy((
                lambda cnm:
                    (
                        lambda sp:
                            (
                                al_bool((not (sp is None))) and
                                (
                                    al_bool((not al_equal(cnm, self_nm))) and
                                    al_bool(al_num_eq(xa_list_len(tail(as_)), nth(5, sp)))
                                )
                            )
                    )(uf_m.get(cnm))
            )(str(xa_air_v_op_arg1(head(as_)))))):
            sp = uf_m.get(str(xa_air_v_op_arg1(head(as_))))
            pidx = nth(0, sp)
            ak = nth(pidx, tail(as_))
            vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", i, vt, taken)
            us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", i, vt, map_put(taken, vb, True))
            i_vb = xa_air_mk_inst([[vb, "i64"]], "l.val.bits", [ak], None, None, None)
            i_us = xa_air_mk_inst([[us, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3]], None, None, None)
            ni = xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                op,
                cons(head(as_), xa_air_r4uf_set_nth(tail(as_), pidx, [sym("var"), us], 0, None)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            return xa_air_r4uf_rw_caller_iv(iv, al_wrap((i + 1)), n, uf_m, self_nm, vt, map_put(map_put(taken, vb, True), us, True), cons(ni, cons(i_us, cons(i_vb, acc))), True)
        else:
            return xa_air_r4uf_rw_caller_iv(iv, al_wrap((i + 1)), n, uf_m, self_nm, vt, taken, cons(ins, acc), chg)

# local
def xa_air_r4uf_rw_caller_blks(blks: list[Any], b: int, nb: int, uf_m, self_nm, vt, taken, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        r = xa_air_r4uf_rw_caller_iv(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), uf_m, self_nm, vt, taken, None, None)
        t_hit = (
            (
                (
                    (
                        (
                            lambda cnm:
                                (
                                    lambda sp:
                                        (
                                            al_bool((not (sp is None))) and
                                            (
                                                al_bool((not al_equal(cnm, self_nm))) and
                                                al_bool(al_num_eq(xa_list_len(tail(xa_air_term_args(tm))), nth(5, sp)))
                                            )
                                        )
                                )(uf_m.get(cnm))
                        )(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))))
                        if al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym"))
                        else None
                    )
                    if pairp(xa_air_term_args(tm))
                    else None
                )
                if al_equal(str(xa_air_term_op(tm)), "tailcall")
                else None
            )
            if (not (tm is None))
            else None
        )
        if (not al_truthy(t_hit)):
            return xa_air_r4uf_rw_caller_blks(blks, al_wrap((b + 1)), nb, uf_m, self_nm, vt, nth(1, r), cons(
                (
                    xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), nth(0, r), tm, xa_air_blk_attrs(blk))
                    if al_truthy(nth(2, r))
                    else blk
                ),
                acc
            ), (chg if al_truthy(chg) else nth(2, r)))
        else:
            tas = xa_air_term_args(tm)
            sp = uf_m.get(str(xa_air_v_op_arg1(head(tas))))
            pidx = nth(0, sp)
            ak = nth(pidx, tail(tas))
            tk1 = nth(1, r)
            vb = xa_air_opt_loop_fresh_blk("_r4ufb_", "", al_wrap((b + 1000)), vt, tk1)
            us = xa_air_opt_loop_fresh_blk("_r4ufs_", "", al_wrap((b + 1000)), vt, map_put(tk1, vb, True))
            i_vb = xa_air_mk_inst([[vb, "i64"]], "l.val.bits", [ak], None, None, None)
            i_us = xa_air_mk_inst([[us, "i64"]], "l.sar", [[sym("var"), vb], [sym("imm-i"), 3]], None, None, None)
            iv1 = xa_air_list_to_vec(xa_append_fast(reverse(xa_air_opt_gvn_prefix(nth(0, r), 0, al_len(nth(0, r)), None)), [i_vb, i_us]))
            tm1 = xa_air_mk_term(
                "tailcall",
                cons(head(tas), xa_air_r4uf_set_nth(tail(tas), pidx, [sym("var"), us], 0, None)),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
            return xa_air_r4uf_rw_caller_blks(blks, al_wrap((b + 1)), nb, uf_m, self_nm, vt, map_put(map_put(tk1, vb, True), us, True), cons(
                xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), iv1, tm1, xa_air_blk_attrs(blk)),
                acc
            ), True)

# local
def xa_air_r4uf_collect(all_fns, fns, ptw_m, bad_m, m):
    if (fns is None):
        return m
    else:
        fn = head(fns)
        sp = xa_air_r4uf_match_fn(all_fns, fn, ptw_m, bad_m)
        return xa_air_r4uf_collect(all_fns, tail(fns), ptw_m, bad_m, (m if (sp is None) else map_put(m, str(xa_air_fn_name(fn)), sp)))

# local
def xa_air_r4uf_map_fns(fns, uf_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        sp = uf_m.get(nm)
        f1 = (
            fn
            if (sp is None)
            else (
                lambda pidx:
                    (
                        lambda pnm:
                            (
                                lambda vb:
                                    (
                                        lambda add_m:
                                            (
                                                lambda fw_m:
                                                    (
                                                        lambda ps1:
                                                            (
                                                                lambda blks:
                                                                    (
                                                                        lambda nb:
                                                                            (
                                                                                lambda r:
                                                                                    (
                                                                                        lambda b1:
                                                                                            (
                                                                                                lambda sub_m:
                                                                                                    (
                                                                                                        lambda b2:
                                                                                                            (
                                                                                                                lambda nf:
                                                                                                                    xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(nf, b2))
                                                                                                            )(xa_air_mk_fn(
                                                                                                                    xa_air_fn_name(fn),
                                                                                                                    ps1,
                                                                                                                    xa_air_fn_rets(fn),
                                                                                                                    xa_air_fn_effects(fn),
                                                                                                                    xa_air_fn_caps(fn),
                                                                                                                    b2,
                                                                                                                    {},
                                                                                                                    None,
                                                                                                                    {},
                                                                                                                    xa_air_fn_attrs(fn)
                                                                                                                ))
                                                                                                    )((b1 if al_num_eq(al_len(sub_m), 0) else xa_air_r4ss_sub_blks(b1, 0, nb, sub_m, None)))
                                                                                            )(tail(r))
                                                                                    )(head(r))
                                                                            )(xa_air_r4uf_rw_self_blks(blks, 0, nb, nm, pidx, pnm, vb, add_m, fw_m, ps1, {}, None))
                                                                    )(al_len(blks))
                                                            )(xa_air_fn_blocks(fn))
                                                    )(xa_air_r4uf_set_nth(xa_air_fn_params(fn), pidx, [pnm, "i64"], 0, None))
                                            )(nth(4, sp))
                                    )(nth(3, sp))
                            )(nth(2, sp))
                    )(nth(1, sp))
            )(nth(0, sp))
        )
        blks2 = xa_air_fn_blocks(f1)
        cr = xa_air_r4uf_rw_caller_blks(blks2, 0, al_len(blks2), uf_m, nm, xa_air_fn_valtbl(f1), {}, None, None)
        f2 = (xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(f1, head(cr))) if al_truthy(tail(cr)) else f1)
        return xa_air_r4uf_map_fns(tail(fns), uf_m, cons(f2, acc))

def xa_air_opt_r4_unbox_fix_param_fns(fns):
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    bad_m = xa_air_r4dp_collect_bad(fns, {})
    uf_m = xa_air_r4uf_collect(fns, fns, ptw_m, bad_m, {})
    if al_num_eq(al_len(uf_m), 0):
        return fns
    else:
        return xa_air_r4uf_map_fns(fns, uf_m, None)

def xa_air_opt_r4_post_mod(fns):
    return xa_air_opt_r5_post_mod(xa_air_opt_r4_unbox_fix_param_fns(xa_air_opt_r4_ptw_dead_ret_fns(xa_air_opt_r4_spec_rec_d2_fns(fns))))

# True when block `b` is tagged `cold` or `pwf-cold`, or is dominated inside the loop (below `h`) by such a block.
def xa_air_opt_loop_lsr_cold_dom_p(b: int, h: int, blocks, idom, fuel: int):
    at = xa_air_blk_attrs(al_vec_ref(blocks, b))
    p = idom.get(b)
    if (al_truthy(xa_air_opt_licm_tag_p(at, "cold")) or
        al_truthy(xa_air_opt_licm_tag_p(at, "pwf-cold"))):
        return True
    elif (al_num_eq(b, h) or (fuel <= 0) or (p is None) or al_num_eq(p, b)):
        return None
    else:
        return xa_air_opt_loop_lsr_cold_dom_p(p, h, blocks, idom, al_wrap((fuel - 1)))

# Block/inst scan rejecting `handler` blocks and `h.catch.enter`/`h.arena.{enter,exit}` ops (disables cold safepoints).
def xa_air_opt_loop_lsr_csp_scan(blocks, b: int, nb: int, i: int, insts, ni: int):
    if (i < ni):
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i)))
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, b, nb, al_wrap((i + 1)), insts, ni)
            if (not (al_equal(op, "h.catch.enter") or al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")))
            else None
        )
    elif (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        return (
            xa_air_opt_loop_lsr_csp_scan(blocks, al_wrap((b + 1)), nb, 0, is_, al_len(is_))
            if (not al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "handler")))
            else None
        )

# Bit position (bits 0..7) of one x86-64 caller-saved GPR in `rax/rcx/rdx/rsi/rdi/r8/r9/r10`, or 0 for non-GPR/reserved.
# local
def xa_air_opt_loop_lsr_reg_bit(r) -> int:
    if al_equal(r, "rax"):
        return 1
    elif al_equal(r, "rcx"):
        return 2
    elif al_equal(r, "rdx"):
        return 4
    elif al_equal(r, "rsi"):
        return 8
    elif al_equal(r, "rdi"):
        return 16
    elif al_equal(r, "r8"):
        return 32
    elif al_equal(r, "r9"):
        return 64
    elif al_equal(r, "r10"):
        return 128
    else:
        return 0

# Union bitmask (0..255) of caller-saved GPRs in register list `rs` (`'all` means all 8 caller-saved GPRs).
# local
def xa_air_opt_loop_lsr_regs_mask(rs, m: int) -> int:
    if al_eq(rs, sym("all")):
        return 255
    elif ((rs is None) or al_num_eq(m, 255)):
        return m
    else:
        return xa_air_opt_loop_lsr_regs_mask(tail(rs), (m | xa_air_opt_loop_lsr_reg_bit(head(rs))))

# Popcount of an 8-bit caller-saved GPR clobber bitmask (0..8).
# local
def xa_air_opt_loop_lsr_pop8(m: int, acc: int) -> int:
    if al_num_eq(m, 0):
        return acc
    else:
        return xa_air_opt_loop_lsr_pop8((m & al_wrap((m - 1))), al_wrap((acc + 1)))

# Caller-saved GPR clobber bitmask (0..255) for `ins` derived from x86-64 backend constraints; `csp-here` applies
# only in `cold` blocks of CSP-eligible functions.
def xa_air_opt_loop_lsr_inst_clob_mask(ins, csp_here) -> int:
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    ln = al_len(op)
    c0 = (al_at(op, 0) if (ln > 0) else 0)
    if al_num_eq(c0, 108):
        c2 = (al_at(op, 2) if (ln > 2) else 0)
        if (al_num_eq(c2, 105) and
            al_equal(op, "l.isa") and
            al_truthy((
                lambda ka:
                    (pairp(ka) and (al_equal(tail(ka), "a64-hvc0") or al_equal(tail(ka), "a64-smc0")))
            )(xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa")))):
            return 255
        else:
            return xa_air_opt_loop_lsr_regs_mask(xa_be_x64_mir_l_clobbers(op, c2, xa_air_inst_args(ins), sym("all")), 0)
    elif al_num_eq(c0, 118):
        return 0
    elif al_num_eq(c0, 104):
        info = xa_air_op_info(op)
        if ((info is None) or (not al_num_eq((nth(5, info) & 497), 0))):
            return 255
        else:
            return 0
    elif al_num_eq(c0, 99):
        if (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw") or al_equal(op, "call.clo")):
            return 255
        elif al_equal(op, "call.rt"):
            as_ = xa_air_inst_args(ins)
            nm = xa_air_v_callee_name(as_)
            na = xa_list_len(as_)
            nd = xa_list_len(xa_air_inst_dsts(ins))
            if (al_equal(nm, "rt_w1d_hash_seed") and al_num_eq(na, 1) and al_num_eq(nd, 1)):
                return 0
            elif ((al_equal(nm, "rt_w1d_in_nursery") or al_equal(nm, "rt_w1d_vec_writable")) and
                al_num_eq(na, 2) and
                al_num_eq(nd, 1)):
                return 128
            elif (al_truthy(csp_here) and
                (not (stringp(nm) and al_truthy(xa_be_x64_rt_nogc_p(nm)))) and
                (not al_truthy(xa_air_opt_l_dp_nogc_call_p(op, xa_air_inst_attrs(ins))))):
                return 0
            else:
                return 255
        elif (al_truthy(csp_here) and (al_equal(op, "call") or al_equal(op, "call.u"))):
            return 0
        else:
            return 255
    else:
        return 255

# Distinct caller-saved GPR clobber count (0..8) from the union of clobbered registers across `bids`.
def xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, mask: int, i: int, insts, ni: int, csp_here) -> int:
    if al_num_eq(mask, 255):
        return 8
    elif (i < ni):
        return xa_air_opt_loop_lsr_clob(bids, fn, blocks, csp, (mask | xa_air_opt_loop_lsr_inst_clob_mask(al_vec_ref(insts, i), csp_here)), al_wrap((i + 1)), insts, ni, csp_here)
    elif (bids is None):
        return xa_air_opt_loop_lsr_pop8(mask, 0)
    else:
        blk = al_vec_ref(blocks, head(bids))
        dc = xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")
        fa = xa_air_fn_attrs(fn)
        is_ = xa_air_blk_insts(blk)
        csp1 = (
            (
                (
                    xa_air_opt_loop_lsr_csp_scan(blocks, 0, al_len(blocks), 0, None, 0)
                    if (not al_truthy(xa_air_opt_licm_tag_p(fa, "acr-preempt")))
                    else None
                )
                if (not al_truthy(xa_air_opt_licm_tag_p(fa, "isr")))
                else None
            )
            if (al_truthy(dc) and al_eq(csp, sym("unk")))
            else csp
        )
        return xa_air_opt_loop_lsr_clob(tail(bids), fn, blocks, csp1, mask, 0, is_, al_len(is_), (csp1 if al_truthy(dc) else None))

# Number of `'gp`-class header parameters in `ps` (excludes FP, SIMD, and `b1`).
def xa_air_opt_loop_lsr_hdr_gp(ps, n: int) -> int:
    if (ps is None):
        return n
    else:
        return xa_air_opt_loop_lsr_hdr_gp(tail(ps), (al_wrap((n + 1)) if al_eq(xa_air_opt_licm_rclass(nth(1, head(ps))), sym("gp")) else n))

# Unwraps free copy/re-tag/refine aliases (`l.val.bits`, `l.fix.word`, `l.copy`, `h.refine`) up to 8 hops.
def xa_air_opt_loop_lsr_canon_var(vn, fx, d: int):
    ins = (None if (d >= 8) else xa_air_opt_loop_def(vn, fx))
    if (ins is None):
        return vn
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (pairp(as_) and
            al_truthy(xa_air_opt_licm_var_p(head(as_))) and
            (al_equal(op, "l.val.bits") or
                al_equal(op, "l.fix.word") or
                al_equal(op, "l.copy") or
                al_equal(op, "h.refine"))):
            return xa_air_opt_loop_lsr_canon_var(nth(1, head(as_)), fx, al_wrap((d + 1)))
        else:
            return vn

# True when `ins` defines a cheap rematerializable constant that does not permanently pin an invariant GPR.
def xa_air_opt_loop_lsr_remat_p(ins):
    return (
        (
            lambda op, as_:
                al_or(
                    (
                        (
                            (
                                (
                                    lambda tg:
                                        (
                                            al_eq(tg, sym("imm-nil")) or
                                            (
                                                al_eq(tg, sym("imm-t")) or
                                                (
                                                    al_eq(tg, sym("imm-i")) and
                                                    (
                                                        numberp(nth(1, head(as_))) and
                                                        (al_bool((nth(1, head(as_)) >= -268435456)) and al_bool((nth(1, head(as_)) < 268435456)))
                                                    )
                                                )
                                            )
                                        )
                                )(head(head(as_)))
                                if pairp(head(as_))
                                else None
                            )
                            if pairp(as_)
                            else None
                        )
                        if al_equal(op, "h.const")
                        else None
                    ),
                    lambda: (xa_air_opt_licm_no_vars_p(as_) if al_equal(op, "l.add") else None)
                )
        )(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), xa_air_inst_args(ins))
        if (not (ins is None))
        else None
    )

# Collects successor block IDs referenced by `ops` (`blk-ref` and `sw-arm` targets) into `(seen . acc)`.
# local
def xa_air_opt_loop_lsr_succs_ops(ops, blkidx, seen, acc):
    if (ops is None):
        return cons(seen, acc)
    else:
        a = head(ops)
        bn = (nth(1, a) if (pairp(a) and al_eq(head(a), sym("blk-ref"))) else (nth(1, nth(2, a)) if (pairp(a) and
            al_eq(head(a), sym("sw-arm")) and
            pairp(nth(2, a)) and
            al_eq(head(nth(2, a)), sym("blk-ref"))) else None))
        tid = (None if (bn is None) else blkidx.get(bn))
        if (numberp(tid) and (not (tid in seen))):
            return xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, map_put(seen, tid, True), cons(tid, acc))
        else:
            return xa_air_opt_loop_lsr_succs_ops(tail(ops), blkidx, seen, acc)

# Collects all CFG successor IDs of block `blk` (both terminator targets and abnormal instruction `blk-ref` targets).
# local
def xa_air_opt_loop_lsr_blk_succs(blk, blkidx, i: int, insts: list[Any], ni: int, seen, acc):
    if (i < ni):
        r = xa_air_opt_loop_lsr_succs_ops(xa_air_inst_args(al_vec_ref(insts, i)), blkidx, seen, acc)
        return xa_air_opt_loop_lsr_blk_succs(blk, blkidx, al_wrap((i + 1)), insts, ni, head(r), tail(r))
    else:
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return acc
        else:
            return tail(xa_air_opt_loop_lsr_succs_ops(xa_air_term_args(tm), blkidx, seen, acc))

# Prepends unvisited successors `ss` to `wl` and marks them in `reach`, returning `(wl . reach)`.
# local
def xa_air_opt_loop_lsr_add_unseen(ss, wl, reach):
    if (ss is None):
        return cons(wl, reach)
    elif (head(ss) in reach):
        return xa_air_opt_loop_lsr_add_unseen(tail(ss), wl, reach)
    else:
        return xa_air_opt_loop_lsr_add_unseen(tail(ss), cons(head(ss), wl), map_put(reach, head(ss), True))

# Collects blocks reachable from header `h` up to `cap`, returning `(reach . succ-m)` or nil on cap overflow.
# local
def xa_air_opt_loop_lsr_reach(wl, blocks, blkidx, reach, succ_m, cap: int):
    if (al_len(reach) > cap):
        return None
    elif (wl is None):
        return cons(reach, succ_m)
    else:
        b = head(wl)
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        ss = xa_air_opt_loop_lsr_blk_succs(blk, blkidx, 0, is_, al_len(is_), {}, None)
        pr = xa_air_opt_loop_lsr_add_unseen(ss, tail(wl), reach)
        return xa_air_opt_loop_lsr_reach(head(pr), blocks, blkidx, tail(pr), map_put(succ_m, b, ss), cap)

# Filters `rpo` to blocks in `reach`, reversing into reverse-RPO order.
# local
def xa_air_opt_loop_lsr_rev_reach(rpo, reach, acc):
    if (rpo is None):
        return acc
    elif (head(rpo) in reach):
        return xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, cons(head(rpo), acc))
    else:
        return xa_air_opt_loop_lsr_rev_reach(tail(rpo), reach, acc)

# Records upward-exposed `'var` reads from `ops` (including `blk-ref`/`sw-arm` edge args) not in `defs`.
# local
def xa_air_opt_loop_lsr_ops_uses(ops, defs, uses):
    if (ops is None):
        return uses
    else:
        a = head(ops)
        if al_truthy(xa_air_opt_licm_var_p(a)):
            vn = nth(1, a)
            return xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, (uses if ((vn in defs) or (vn in uses)) else map_put(uses, vn, True)))
        elif (pairp(a) and al_eq(head(a), sym("blk-ref"))):
            return xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, a), tail(ops)), defs, uses)
        elif (pairp(a) and
            al_eq(head(a), sym("sw-arm")) and
            pairp(nth(2, a)) and
            al_eq(head(nth(2, a)), sym("blk-ref"))):
            return xa_air_opt_loop_lsr_ops_uses(xa_append_fast(nth(2, nth(2, a)), tail(ops)), defs, uses)
        else:
            return xa_air_opt_loop_lsr_ops_uses(tail(ops), defs, uses)

# Scans `insts[i..ni)` forward, recording upward-exposed reads in `uses` and definitions in `defs`.
# local
def xa_air_opt_loop_lsr_blk_ud(insts: list[Any], i: int, ni: int, uses, defs):
    if (i >= ni):
        return cons(uses, defs)
    else:
        ins = al_vec_ref(insts, i)
        u1 = xa_air_opt_loop_lsr_ops_uses(xa_air_inst_args(ins), defs, uses)
        d1 = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_inst_dsts(ins), None), defs)
        return xa_air_opt_loop_lsr_blk_ud(insts, al_wrap((i + 1)), ni, u1, d1)

# Builds `(uses . defs)` map for every block in `rbids` (params in `defs`, terminator/exit edge args in `uses`).
# local
def xa_air_opt_loop_lsr_ud_map(rbids, blocks, acc):
    if (rbids is None):
        return acc
    else:
        b = head(rbids)
        blk = al_vec_ref(blocks, b)
        is_ = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        pd = xa_air_opt_licm_name_set(xa_air_opt_licm_dst_list(xa_air_blk_params(blk), None), {})
        ud = xa_air_opt_loop_lsr_blk_ud(is_, 0, al_len(is_), {}, pd)
        u2 = (
            head(ud)
            if (tm is None)
            else xa_air_opt_loop_lsr_ops_uses(xa_air_term_args(tm), tail(ud), head(ud))
        )
        return xa_air_opt_loop_lsr_ud_map(tail(rbids), blocks, map_put(acc, b, cons(u2, tail(ud))))

# Unions `lin[s] \ defs` for every successor `s` in `ss` into `acc`.
# local
def xa_air_opt_loop_lsr_succs_in(ss, lin, defs, acc):
    if (ss is None):
        return acc
    else:
        li = lin.get(head(ss))
        return xa_air_opt_loop_lsr_succs_in(tail(ss), lin, defs, (acc if (li is None) else xa_air_opt_licm_lv_union(map_keys(li), li, defs, acc)))

# One backward CFG liveness pass over `rbids`: `lin[b] = uses[b] U ((U_{s in succs[b]} lin[s]) \ defs[b])`.
# local
def xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, chg):
    if (rbids is None):
        return cons(lin, chg)
    else:
        b = head(rbids)
        ud = ud_m.get(b)
        old = lin.get(b)
        in1 = xa_air_opt_loop_lsr_succs_in(succ_m.get(b), lin, tail(ud), head(ud))
        grew = (al_bool((old is None)) or al_bool((not al_num_eq(al_len(in1), al_len(old)))))
        return xa_air_opt_loop_lsr_live_pass(tail(rbids), ud_m, succ_m, map_put(lin, b, in1), (chg if al_truthy(chg) else grew))

# Iterates backward CFG liveness to a fixpoint over `rbids` (returns nil if cap `lim` is exceeded).
# local
def xa_air_opt_loop_lsr_live_fix(rbids, ud_m, succ_m, lin, k: int, lim: int):
    r = xa_air_opt_loop_lsr_live_pass(rbids, ud_m, succ_m, lin, None)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (k >= lim):
        return None
    else:
        return xa_air_opt_loop_lsr_live_fix(rbids, ud_m, succ_m, head(r), al_wrap((k + 1)), lim)

# Counts distinct canonicalized non-rematerializable `'gp` values in `ks` defined outside loop `lp`.
# local
def xa_air_opt_loop_lsr_count_gp(ks, lp, fx, inv) -> int:
    if (ks is None):
        return al_len(inv)
    else:
        u = xa_air_opt_loop_lsr_canon_var(head(ks), fx, 0)
        vt = fx[2]
        st = (
            xa_air_opt_licm_site(u, vt, fx[0])
            if ((not (u in inv)) and al_eq(xa_air_opt_licm_rclass(xa_air_opt_licm_type_of(u, vt)), sym("gp")))
            else None
        )
        add = (
            pairp(st) and
            (
                al_bool((not (nth(0, st) in lp[1]))) and
                al_bool((not al_truthy(xa_air_opt_loop_lsr_remat_p(nth(1, st)))))
            )
        )
        return xa_air_opt_loop_lsr_count_gp(tail(ks), lp, fx, (map_put(inv, u, True) if al_truthy(add) else inv))

# Counts distinct meaningful `'gp` values live-through loop `lp` (live-in at header `h` via CFG liveness).
# Fails closed to 8 if the reachable CFG exceeds the liveness budget.
def xa_air_opt_loop_lsr_inv_gp(lp, fx) -> int:
    h = lp[0]
    blocks = fx[0]
    blkidx = fx[1]
    rr = xa_air_opt_loop_lsr_reach([h], blocks, blkidx, map_put({}, h, True), {}, 512)
    if (rr is None):
        return 8
    else:
        rb0 = xa_air_opt_loop_lsr_rev_reach(fx[4], head(rr), None)
        rbids = (rb0 if al_num_eq(xa_list_len(rb0), al_len(head(rr))) else map_keys(head(rr)))
        ud_m = xa_air_opt_loop_lsr_ud_map(rbids, blocks, {})
        lin = xa_air_opt_loop_lsr_live_fix(rbids, ud_m, tail(rr), {}, 0, 32)
        if (lin is None):
            return 8
        else:
            lh = lin.get(h)
            if (lh is None):
                return 0
            else:
                return xa_air_opt_loop_lsr_count_gp(map_keys(lh), lp, fx, {})

# Applies `xa-air-m4b-opt-l-fn-pre` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
# local
def xa_air_opt_r4_m4b_pre_loop(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r4_m4b_pre_loop(tail(fns), cons(xa_air_m4b_opt_l_fn_pre(head(fns)), acc))

# Applies `xa-air-m4b-opt-l-fn-post-ro` to each function in `fns` (used by `xa-air-opt-ptw-order-dump`).
# local
def xa_air_opt_r4_m4b_post_loop(fns, ro_fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r4_m4b_post_loop(tail(fns), ro_fns, cons(xa_air_m4b_opt_l_fn_post_ro(head(fns), ro_fns), acc))

# Debugging entry (`alien-compiler --call xa-air-opt-ptw-order-dump --file-arg f.air`): dumps `(std-pre m4b-pre std-post m4b-post)`
# printed AIR-L strings to verify shift-factoring pass order and parity across both the standard and M4b pipelines.
def xa_air_opt_ptw_order_dump(src):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        return tail(pr)
    else:
        m = tail(pr)
        nm = xa_air_mod_name(m)
        md = xa_air_mod_data(m)
        at = xa_air_mod_attrs(m)
        fns0 = xa_air_opt_kd_mod_pass(xa_air_mod_funcs(m), md)
        sp = xa_air_opt_l_fns_pre_loop(fns0, None)
        mp = xa_air_opt_r4_m4b_pre_loop(fns0, None)
        so = xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(sp, md), md)
        m0 = xa_air_ipa_svnm_promote_x64(xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(xa_air_ptw_mod_pass_safe(mp, md), md)))
        mo = xa_air_opt_r2_post_mod(xa_air_opt_l_inline_straight_mod(xa_air_opt_r4_m4b_post_loop(m0, xa_air_pwf_ro_fns(m0, {}), None)))
        return [
            xa_air_print_mod(xa_air_mk_mod(nm, md, sp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mp, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, so, at)),
            xa_air_print_mod(xa_air_mk_mod(nm, md, mo, at))
        ]

