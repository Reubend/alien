# [Alien pure view (python) | 305 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# local
def xa_air_r3u_const_fix(op, def_m, vt):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    else:
        vn = xa_air_v_op_arg1(op)
        ins = def_m.get(vn)
        if ((not (ins is None)) and
            al_equal(str(xa_air_inst_op(ins)), "h.const") and
            pairp(xa_air_inst_args(ins)) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i"))):
            k = xa_air_v_op_arg1(head(xa_air_inst_args(ins)))
            if (al_truthy(xa_air_s3_fixnum_p(k)) and (k >= -1000000000) and (k <= 1000000000)):
                return k
            else:
                return None
        else:
            fs = xa_air_v_val_facts(vn, vt)
            rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_opt_tags_has_p(fs, "fix")) else None)
            if ((not (rg is None)) and
                al_truthy(xa_air_s3_fixnum_p(head(rg))) and
                al_equal(head(rg), tail(rg)) and
                (head(rg) >= -1000000000) and
                (head(rg) <= 1000000000)):
                return head(rg)
            else:
                return None

# local
def xa_air_r3u_part_edges(eds, hbid: int, idom, nb: int, def_m, vt, exts, backs):
    if (eds is None):
        if ((exts is None) or (backs is None)):
            return None
        else:
            return cons(exts, backs)
    else:
        e = head(eds)
        pb = head(e)
        op = tail(e)
        if al_truthy(xa_air_r1_dom_p(hbid, pb, idom, nb)):
            return xa_air_r3u_part_edges(tail(eds), hbid, idom, nb, def_m, vt, exts, cons(e, backs))
        else:
            k = xa_air_r3u_const_fix(op, def_m, vt)
            if (k is None):
                return None
            else:
                return xa_air_r3u_part_edges(tail(eds), hbid, idom, nb, def_m, vt, cons(cons(pb, k), exts), backs)

# local
def xa_air_r3u_match_backs(backs, iv_bits, def_m, ucnt_m, fw_m, add_m):
    if (backs is None):
        return cons(fw_m, add_m)
    else:
        op = tail(head(backs))
        if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
            return None
        else:
            bv = xa_air_v_op_arg1(op)
            fi = def_m.get(bv)
            fas = (
                xa_air_inst_args(fi)
                if ((not (fi is None)) and
                    al_equal(str(xa_air_inst_op(fi)), "l.fix.word") and
                    (xa_air_inst_facts(fi) is None))
                else None
            )
            av = (
                xa_air_v_op_arg1(head(fas))
                if (pairp(fas) and (tail(fas) is None) and al_eq(xa_air_v_op_tag(head(fas)), sym("var")))
                else None
            )
            ai = (def_m.get(av) if ((not (av is None)) and al_equal(ucnt_m.get(av), 1)) else None)
            aas = (
                xa_air_inst_args(ai)
                if ((not (ai is None)) and
                    al_equal(str(xa_air_inst_op(ai)), "l.add") and
                    (xa_air_inst_facts(ai) is None) and
                    al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ai))))
                else None
            )
            st8 = (
                xa_air_v_op_arg1(nth(1, aas))
                if (al_num_eq(xa_list_len(aas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, aas)), iv_bits) and
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))))
                else -1
            )
            stp = ((st8 >> 3) if ((st8 > 0) and (st8 <= 8192) and al_num_eq((st8 & 7), 0)) else -1)
            if (stp <= 0):
                return None
            else:
                return xa_air_r3u_match_backs(tail(backs), iv_bits, def_m, ucnt_m, map_put(fw_m, bv, av), map_put(add_m, av, stp))

# local
def xa_air_r3u_hdr_bound_ok(hblk, iv_bits, hbid: int, blocks, blkidx, idom, nb: int):
    tm = xa_air_blk_term(hblk)
    is_ = xa_air_blk_insts(hblk)
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br")) or (al_len(is_) < 2)):
        return None
    else:
        tas = xa_air_term_args(tm)
        ci = al_vec_ref(is_, al_wrap((al_len(is_) - 1)))
        cop = str(xa_air_inst_op(ci))
        cas = xa_air_inst_args(ci)
        cds = xa_air_inst_dsts(ci)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            al_bool((xa_air_v_op_arg1(nth(1, cas)) >= 0)) and
                                            (
                                                al_bool((xa_air_v_op_arg1(nth(1, cas)) <= 8000000000)) and
                                                (
                                                    al_bool(al_num_eq((xa_air_v_op_arg1(nth(1, cas)) & 7), 0)) and
                                                    (
                                                        al_bool((xa_list_len(tas) >= 3)) and
                                                        (
                                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                                                            (
                                                                al_equal(xa_air_v_op_arg1(nth(0, tas)), xa_air_v_dst_name(head(cds))) and
                                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                                    else None
                                )
                                if al_equal(xa_air_v_op_arg1(nth(0, cas)), iv_bits)
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                            else None
                        )
                        if al_num_eq(xa_list_len(cas), 2)
                        else None
                    )
                    if (tail(cds) is None)
                    else None
                )
                if pairp(cds)
                else None
            )
            if (al_equal(cop, "l.gt") or al_equal(cop, "l.ge"))
            else None
        )
        ebid = (blkidx.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(ok) else None)
        etm = (None if (ebid is None) else xa_air_blk_term(al_vec_ref(blocks, ebid)))
        return (al_bool((not (etm is None))) and al_equal(str(xa_air_term_op(etm)), "ret"))

# local
def xa_air_r3u_chk_insts(insts: list[Any], i: int, n: int, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m):
    if (i >= n):
        return [sar_m, off_m, cmp_m]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        use_iv = al_bool((not al_truthy(xa_air_r2u_no_esc_ops(as_, map_put({}, iv, True)))))
        use_vb = al_bool((not al_truthy(xa_air_r2u_no_esc_ops(as_, map_put({}, iv_bits, True)))))
        use_fw = al_bool((not al_truthy(xa_air_r2u_no_esc_ops(as_, fw_m))))
        if al_truthy(use_fw):
            return None
        elif al_truthy(use_iv):
            if (al_truthy(one) and al_equal(op, "l.val.bits") and al_equal(dn, iv_bits)):
                return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
            else:
                return None
        elif (not al_truthy(use_vb)):
            return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
        elif (dn in add_m):
            return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
        elif (al_truthy(one) and
            al_equal(op, "l.sar") and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), iv_bits) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, map_put(sar_m, dn, True), off_m, cmp_m)
        elif (al_truthy(one) and
            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_equal(ucnt_m.get(dn), 1) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), iv_bits) and
            ((al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                    (xa_air_v_op_arg1(nth(1, as_)) >= -8000000000) and
                    (xa_air_v_op_arg1(nth(1, as_)) <= 8000000000) and
                    al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0)) or
                (al_equal(op, "l.add") and
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, as_)), iv_bits)))):
            kind = (
                sym("dbl")
                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                else cons(op, al_div(xa_air_v_op_arg1(nth(1, as_)), 8))
            )
            return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, map_put(off_m, dn, kind), cmp_m)
        elif (al_truthy(one) and
            (al_equal(op, "l.gt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.eq") or
                al_equal(op, "l.ne")) and
            (xa_air_inst_facts(ins) is None) and
            al_truthy(xa_air_r2jt_attrs_ok_p(xa_air_inst_attrs(ins))) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), iv_bits) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= -8000000000) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 8000000000) and
            al_num_eq((xa_air_v_op_arg1(nth(1, as_)) & 7), 0)):
            return xa_air_r3u_chk_insts(insts, al_wrap((i + 1)), n, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, map_put(cmp_m, dn, cons(op, al_div(xa_air_v_op_arg1(nth(1, as_)), 8))))
        else:
            return None

# local
def xa_air_r3u_chk_blks(blocks: list[Any], b: int, nb: int, hname, pos: int, iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m):
    if (b >= nb):
        return [sar_m, off_m, cmp_m]
    else:
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r = xa_air_r3u_chk_insts(iv0, 0, al_len(iv0), iv, iv_bits, fw_m, add_m, ucnt_m, sar_m, off_m, cmp_m)
        tm_ok = (
            (
                True
                if (tm is None)
                else xa_air_r3u_term_ok(xa_air_term_args(tm), hname, pos, iv, iv_bits, fw_m)
            )
            if (not (r is None))
            else None
        )
        if (not al_truthy(tm_ok)):
            return None
        else:
            return xa_air_r3u_chk_blks(blocks, al_wrap((b + 1)), nb, hname, pos, iv, iv_bits, fw_m, add_m, ucnt_m, nth(0, r), nth(1, r), nth(2, r))

# Verify every argument at index != `skip-pos` on a `blk-ref` to `hname` never references `iv`, `iv-bits`, or `fw-m`.
# local
def xa_air_r3u_bref_other_ok(as_, i: int, skip_pos: int, iv, iv_bits, fw_m):
    if (as_ is None):
        return True
    elif al_num_eq(i, skip_pos):
        return xa_air_r3u_bref_other_ok(tail(as_), al_wrap((i + 1)), skip_pos, iv, iv_bits, fw_m)
    else:
        a = head(as_)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_truthy((
                lambda v:
                    (al_equal(v, iv) or (al_equal(v, iv_bits) or al_bool((v in fw_m))))
            )(xa_air_v_op_arg1(a)))):
            return None
        else:
            return xa_air_r3u_bref_other_ok(tail(as_), al_wrap((i + 1)), skip_pos, iv, iv_bits, fw_m)

# local
def xa_air_r3u_term_ok(ops, hname, pos: int, iv, iv_bits, fw_m):
    if (ops is None):
        return True
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            v = xa_air_v_op_arg1(o)
            if (al_equal(v, iv) or al_equal(v, iv_bits) or (v in fw_m)):
                return None
            else:
                return xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
        elif al_eq(tg, sym("blk-ref")):
            if al_equal(str(xa_air_v_op_arg1(o)), hname):
                if al_truthy(xa_air_r3u_bref_other_ok(nth(2, o), 0, pos, iv, iv_bits, fw_m)):
                    return xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
                else:
                    return None
            elif (al_truthy(xa_air_r2u_no_esc_ops(nth(2, o), map_put(map_put({}, iv, True), iv_bits, True))) and
                al_truthy(xa_air_r2u_no_esc_ops(nth(2, o), fw_m))):
                return xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)
            else:
                return None
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r3u_term_ok(cons(nth(2, o), tail(ops)), hname, pos, iv, iv_bits, fw_m)
        else:
            return xa_air_r3u_term_ok(tail(ops), hname, pos, iv, iv_bits, fw_m)

# local
def xa_air_r3u_chk_offs(blocks: list[Any], b: int, nb: int, off_m, off_sar_m):
    if (b >= nb):
        return off_sar_m
    else:
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        tm_ok = (True if (tm is None) else xa_air_r2u_no_esc_ops(xa_air_term_args(tm), off_m))
        if (not al_truthy(tm_ok)):
            return None
        else:
            r = xa_air_r3u_co_insts(iv0, 0, al_len(iv0), off_m, off_sar_m)
            if (r is None):
                return None
            else:
                return xa_air_r3u_chk_offs(blocks, al_wrap((b + 1)), nb, off_m, r)

# local
def xa_air_r3u_co_insts(insts: list[Any], i: int, n: int, off_m, off_sar_m):
    if (i >= n):
        return off_sar_m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        uses_o = al_bool((not al_truthy(xa_air_r2u_no_esc_ops(as_, off_m))))
        if (not al_truthy(uses_o)):
            return xa_air_r3u_co_insts(insts, al_wrap((i + 1)), n, off_m, off_sar_m)
        elif (al_equal(op, "l.sar") and
            pairp(ds) and
            (tail(ds) is None) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            (xa_air_v_op_arg1(nth(0, as_)) in off_m) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3)):
            return xa_air_r3u_co_insts(insts, al_wrap((i + 1)), n, off_m, map_put(off_sar_m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_))))
        else:
            return None

# local
def xa_air_r3u_rw_insts(insts: list[Any], i: int, n: int, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        if (al_equal(dn, iv_bits) or (dn in fw_m) or (dn in sar_m) or (dn in off_sar_m)):
            return xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, acc)
        elif (dn in add_m):
            ni = xa_air_mk_inst(
                ds,
                "l.add",
                [[sym("var"), iv_u], [sym("imm-i"), add_m.get(dn)]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        elif (dn in off_m):
            k = off_m.get(dn)
            ni = (
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), iv_u], [sym("var"), iv_u]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
                if al_eq(k, sym("dbl"))
                else xa_air_mk_inst(
                    ds,
                    head(k),
                    [[sym("var"), iv_u], [sym("imm-i"), tail(k)]],
                    None,
                    xa_air_inst_src(ins),
                    None
                )
            )
            return xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        elif (dn in cmp_m):
            c = cmp_m.get(dn)
            ni = xa_air_mk_inst(
                ds,
                head(c),
                [[sym("var"), iv_u], [sym("imm-i"), tail(c)]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ni, acc))
        else:
            return xa_air_r3u_rw_insts(insts, al_wrap((i + 1)), n, iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(ins, acc))

# local
def xa_air_r3u_rw_term(tm, hname, pos: int, b: int, ext_m, fw_m):
    if (tm is None):
        return tm
    else:
        return xa_air_mk_term(
            xa_air_term_op(tm),
            xa_air_r3u_rw_tops(xa_air_term_args(tm), hname, pos, b, ext_m, fw_m, None),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )

# local
def xa_air_r3u_rw_bref(o, hname, pos: int, b: int, ext_m, fw_m):
    if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), hname)):
        as_ = nth(2, o)
        a = nth(pos, as_)
        na = ([sym("imm-i"), ext_m.get(b)] if (b in ext_m) else ([sym("var"), fw_m.get(xa_air_v_op_arg1(a))] if (al_eq(xa_air_v_op_tag(a), sym("var")) and (xa_air_v_op_arg1(a) in fw_m)) else a))
        return [sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_uiv_set_nth(as_, pos, na, None)]
    else:
        return o

# local
def xa_air_r3u_rw_tops(ops, hname, pos: int, b: int, ext_m, fw_m, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        no = (xa_air_r3u_rw_bref(o, hname, pos, b, ext_m, fw_m) if al_eq(tg, sym("blk-ref")) else ([sym("sw-arm"), nth(1, o), xa_air_r3u_rw_bref(nth(2, o), hname, pos, b, ext_m, fw_m)] if al_eq(tg, sym("sw-arm")) else o))
        return xa_air_r3u_rw_tops(tail(ops), hname, pos, b, ext_m, fw_m, cons(no, acc))

# local
def xa_air_r3u_build_sm(ks, iv_u, off_sar_m, sm):
    if (ks is None):
        return sm
    else:
        return xa_air_r3u_build_sm(tail(ks), iv_u, off_sar_m, map_put(sm, head(ks), [sym("var"), (iv_u if (off_sar_m is None) else off_sar_m.get(head(ks)))]))

# Returns nil if the same predecessor block `pb` carries two conflicting external init constants.
# local
def xa_air_r3u_put_pairs(ps, m):
    if (ps is None):
        return m
    else:
        pb = head(head(ps))
        kv = tail(head(ps))
        if ((pb in m) and (not al_equal(m.get(pb), kv))):
            return None
        else:
            return xa_air_r3u_put_pairs(tail(ps), map_put(m, pb, kv))

# local
def xa_air_r3u_rw_blks(blocks: list[Any], b: int, nb: int, hbid: int, hname, pos: int, iv_bits, iv_u, ext_m, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        nps = (
            xa_air_uiv_set_nth(xa_air_blk_params(blk), pos, [iv_u, "i64", None], None)
            if al_num_eq(b, hbid)
            else xa_air_blk_params(blk)
        )
        nis = xa_air_r3u_rw_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), iv_bits, iv_u, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, None)
        ntm = xa_air_r3u_rw_term(xa_air_blk_term(blk), hname, pos, b, ext_m, fw_m)
        return xa_air_r3u_rw_blks(blocks, al_wrap((b + 1)), nb, hbid, hname, pos, iv_bits, iv_u, ext_m, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, nis, ntm, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r3u_try_param(fn, blocks: list[Any], hbid: int, pos: int, idom, blkidx, vt, def_m, ucnt_m):
    nb = al_len(blocks)
    hblk = al_vec_ref(blocks, hbid)
    hname = str(xa_air_blk_name(hblk))
    p = nth(pos, xa_air_blk_params(hblk))
    iv = xa_air_v_param_name(p)
    iv_fs = xa_air_v_param_facts(p)
    if (not (al_equal(str(xa_air_v_param_type(p)), "val") and al_truthy(xa_air_v_has_fact_p(iv_fs, "fix")))):
        return None
    else:
        iv_bits = xa_air_uiv_find_vbits(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk)), iv)
        if ((iv_bits is None) or
            (not al_truthy(xa_air_r3u_hdr_bound_ok(hblk, iv_bits, hbid, blocks, blkidx, idom, nb)))):
            return None
        else:
            eds = xa_air_uiv_in_edges(blocks, 0, nb, hname, pos, None)
            pe = (
                xa_air_r3u_part_edges(eds, hbid, idom, nb, def_m, vt, None, None)
                if (xa_list_len(eds) >= 2)
                else None
            )
            if (pe is None):
                return None
            else:
                ext_m0 = xa_air_r3u_put_pairs(head(pe), {})
                bm = (None if (ext_m0 is None) else xa_air_r3u_match_backs(tail(pe), iv_bits, def_m, ucnt_m, {}, {}))
                if (bm is None):
                    return None
                else:
                    fw_m = head(bm)
                    add_m = tail(bm)
                    cr = xa_air_r3u_chk_blks(blocks, 0, nb, hname, pos, iv, iv_bits, fw_m, add_m, ucnt_m, {}, {}, {})
                    if (cr is None):
                        return None
                    else:
                        sar_m = nth(0, cr)
                        off_m = nth(1, cr)
                        cmp_m = nth(2, cr)
                        off_sar_m = ({} if al_num_eq(al_len(off_m), 0) else xa_air_r3u_chk_offs(blocks, 0, nb, off_m, {}))
                        if ((off_sar_m is None) or
                            (not al_num_eq(al_len(off_sar_m), al_len(off_m))) or
                            (al_num_eq(al_len(sar_m), 0) and al_num_eq(al_len(off_m), 0))):
                            return None
                        else:
                            kill_m = xa_air_r2m_merge_map(
                                map_keys(off_m),
                                off_m,
                                xa_air_r2m_merge_map(
                                    map_keys(add_m),
                                    add_m,
                                    xa_air_r2m_merge_map(
                                        map_keys(off_sar_m),
                                        off_sar_m,
                                        xa_air_r2m_merge_map(
                                            map_keys(sar_m),
                                            sar_m,
                                            xa_air_r2m_merge_map(map_keys(fw_m), fw_m, map_put(map_put({}, iv, True), iv_bits, True))
                                        )
                                    )
                                )
                            )
                            if (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, kill_m))):
                                return None
                            else:
                                iv_u = xa_air_opt_loop_fresh_blk(("_r3u_" + iv), "", hbid, vt, {})
                                ext_m = ext_m0
                                b1 = xa_air_r3u_rw_blks(blocks, 0, nb, hbid, hname, pos, iv_bits, iv_u, ext_m, fw_m, add_m, sar_m, off_m, off_sar_m, cmp_m, None)
                                sm0 = xa_air_r3u_build_sm(map_keys(sar_m), iv_u, None, {})
                                sm = xa_air_r3u_build_sm(map_keys(off_sar_m), iv_u, off_sar_m, sm0)
                                b2 = (b1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(b1, 0, nb, sm, None))
                                return xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, b2))

# local
def xa_air_r3u_scan_ps(fn, blocks: list[Any], hbid: int, p: int, np: int, idom, blkidx, vt, def_m, ucnt_m):
    if (p >= np):
        return None
    else:
        r = xa_air_r3u_try_param(fn, blocks, hbid, p, idom, blkidx, vt, def_m, ucnt_m)
        if (not (r is None)):
            return r
        else:
            return xa_air_r3u_scan_ps(fn, blocks, hbid, al_wrap((p + 1)), np, idom, blkidx, vt, def_m, ucnt_m)

# local
def xa_air_r3u_scan_blks(fn, blocks: list[Any], b: int, nb: int, idom, blkidx, vt, inst_tgts, def_m, ucnt_m):
    if (b >= nb):
        return fn
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) and
            (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
            (not (str(xa_air_blk_name(blk)) in inst_tgts))):
            r = xa_air_r3u_scan_ps(fn, blocks, b, 0, xa_list_len(xa_air_blk_params(blk)), idom, blkidx, vt, def_m, ucnt_m)
            if (not (r is None)):
                return r
            else:
                return xa_air_r3u_scan_blks(fn, blocks, al_wrap((b + 1)), nb, idom, blkidx, vt, inst_tgts, def_m, ucnt_m)
        else:
            return xa_air_r3u_scan_blks(fn, blocks, al_wrap((b + 1)), nb, idom, blkidx, vt, inst_tgts, def_m, ucnt_m)

# local
def xa_air_r3u_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, bi))
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
            ur = xa_air_r1_ucnt_blks(blocks, 0, nb, {}, {})
            fn1 = xa_air_r3u_scan_blks(fn, blocks, 1, nb, idom, bi, vt, it, nth(0, sc), head(ur))
            if al_eq(fn1, fn):
                return fn
            else:
                return xa_air_r3u_rounds(fn1, al_wrap((rem - 1)))

# Public R3-W1A entry: post-splice multi-backedge constant-bounded tagged-IV unboxer.
def xa_air_opt_r3_unbox_cbound_iv_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r3u_rounds(fn, 4)

# Nearest Common Dominator (NCA) of blocks `a` and `b` in dominator tree `idom`.
# local
def xa_air_r3sd_dom_anc(x: int, idom, m, fuel: int):
    if ((x < 0) or (fuel <= 0)):
        return m
    else:
        p = idom.get(x)
        if ((p is None) or al_num_eq(p, x)):
            return map_put(m, x, True)
        else:
            return xa_air_r3sd_dom_anc(p, idom, map_put(m, x, True), al_wrap((fuel - 1)))

# local
def xa_air_r3sd_climb(y: int, idom, am, fuel: int):
    if ((y < 0) or (fuel <= 0)):
        return -1
    elif (y in am):
        return y
    else:
        p = idom.get(y)
        if ((p is None) or al_num_eq(p, y)):
            return -1
        else:
            return xa_air_r3sd_climb(p, idom, am, al_wrap((fuel - 1)))

# local
def xa_air_r3sd_nca(a: int, b: int, idom) -> int:
    if al_num_eq(a, b):
        return a
    elif ((a < 0) or (b < 0)):
        return -1
    else:
        return xa_air_r3sd_climb(b, idom, xa_air_r3sd_dom_anc(a, idom, {}, 64), 64)

# local
def xa_air_r3sd_mark_ops(ops, b: int, idom, um):
    if (ops is None):
        return um
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            v = xa_air_v_op_arg1(o)
            cur = um.get(v)
            nv = (b if (cur is None) else (b if al_num_eq(cur, b) else xa_air_r3sd_nca(cur, b, idom)))
            return xa_air_r3sd_mark_ops(tail(ops), b, idom, map_put(um, v, nv))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r3sd_mark_ops(xa_append_fast(nth(2, o), tail(ops)), b, idom, um)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r3sd_mark_ops(cons(nth(2, o), tail(ops)), b, idom, um)
        else:
            return xa_air_r3sd_mark_ops(tail(ops), b, idom, um)

# local
def xa_air_r3sd_ublks(blocks: list[Any], b: int, nb: int, idom, um):
    if (b >= nb):
        return um
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        u1 = xa_air_r3sd_uinsts(iv, 0, al_len(iv), b, idom, um)
        u2 = (u1 if (tm is None) else xa_air_r3sd_mark_ops(xa_air_term_args(tm), b, idom, u1))
        return xa_air_r3sd_ublks(blocks, al_wrap((b + 1)), nb, idom, u2)

# Mark every SSA var referenced in a pinned op's operands or `imm-fact` payload as un-sinkable (`-1`).
# local
def xa_air_r3sd_pin_fact(stk, um):
    if (stk is None):
        return um
    else:
        x = head(stk)
        tl = tail(stk)
        if pairp(x):
            return xa_air_r3sd_pin_fact(cons(head(x), cons(tail(x), tl)), um)
        elif stringp(x):
            return xa_air_r3sd_pin_fact(tl, map_put(um, x, -1))
        elif symbolp(x):
            return xa_air_r3sd_pin_fact(tl, map_put(um, str(x), -1))
        else:
            return xa_air_r3sd_pin_fact(tl, um)

# Mark all operands of a pinned instruction (`h.refine`) as un-sinkable (`-1`) so defs never sink past it.
# local
def xa_air_r3sd_pin_ops(ops, um):
    if (ops is None):
        return um
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            return xa_air_r3sd_pin_ops(tail(ops), map_put(um, xa_air_v_op_arg1(o), -1))
        elif al_eq(tg, sym("imm-fact")):
            return xa_air_r3sd_pin_ops(tail(ops), xa_air_r3sd_pin_fact([xa_air_v_op_arg1(o)], um))
        else:
            return xa_air_r3sd_pin_ops(tail(ops), um)

# local
def xa_air_r3sd_uinsts(iv: list[Any], i: int, n: int, b: int, idom, um):
    if (i >= n):
        return um
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        info = xa_air_op_info(op)
        pinned = (
            al_equal(op, "h.refine") or
            (al_bool((not (info is None))) and al_bool((not al_num_eq((nth(5, info) & 4), 0))))
        )
        u1 = (
            xa_air_r3sd_pin_ops(xa_air_inst_args(ins), um)
            if al_truthy(pinned)
            else xa_air_r3sd_mark_ops(xa_air_inst_args(ins), b, idom, um)
        )
        return xa_air_r3sd_uinsts(iv, al_wrap((i + 1)), n, b, idom, u1)

# local
def xa_air_r3sd_path_ok(cur: int, src: int, blocks, idom, inst_tgts, fuel: int):
    if al_num_eq(cur, src):
        return True
    elif ((cur <= 0) or (fuel <= 0)):
        return None
    else:
        blk = al_vec_ref(blocks, cur)
        at = xa_air_blk_attrs(blk)
        if (al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (str(xa_air_blk_name(blk)) in inst_tgts)):
            return None
        else:
            p = idom.get(cur)
            if ((p is None) or al_num_eq(p, cur)):
                return None
            else:
                return xa_air_r3sd_path_ok(p, src, blocks, idom, inst_tgts, al_wrap((fuel - 1)))

# True when operand list `ops` references any variable present in map `m`.
def xa_air_r3sd_ops_in_p(ops, m):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and (xa_air_v_op_arg1(head(ops)) in m)):
        return True
    else:
        return xa_air_r3sd_ops_in_p(tail(ops), m)

# Mark any block parameter of type `ptr` into `m`.
# local
def xa_air_r3sd_raw_ps(ps, m):
    if (ps is None):
        return m
    else:
        p = head(ps)
        return xa_air_r3sd_raw_ps(tail(ps), (
            map_put(m, xa_air_v_param_name(p), True)
            if al_equal(str(xa_air_v_param_type(p)), "ptr")
            else m
        ))

# Mark dsts of `iv[i..n)` that are `ptr`, `l.val.bits` of a non-fixnum `val`, or `i64` derived from `m`.
# local
def xa_air_r3sd_raw_is(iv: list[Any], i: int, n: int, vt, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else None)
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one) else "")
        bad = (
            (
                True
                if al_equal(dty, "ptr")
                else (
                    True
                    if (al_equal(op, "l.val.bits") and
                        (not (pairp(as_) and
                            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                            al_truthy(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt), "fix")))))
                    else (xa_air_r3sd_ops_in_p(as_, m) if al_equal(dty, "i64") else None)
                )
            )
            if al_truthy(one)
            else None
        )
        return xa_air_r3sd_raw_is(iv, al_wrap((i + 1)), n, vt, (map_put(m, dn, True) if al_truthy(bad) else m))

# Collect variables holding raw heap pointers or non-fixnum `l.val.bits` (never sink their consumers across safepoints).
def xa_air_r3sd_raw_blks(rpo, blocks: list[Any], vt, m):
    if (rpo is None):
        return m
    else:
        blk = al_vec_ref(blocks, head(rpo))
        m1 = xa_air_r3sd_raw_ps(xa_air_blk_params(blk), m)
        iv = xa_air_blk_insts(blk)
        return xa_air_r3sd_raw_blks(tail(rpo), blocks, vt, xa_air_r3sd_raw_is(iv, 0, al_len(iv), vt, m1))

# local
def xa_air_r3sd_scan_blk(iv: list[Any], i: int, n: int, src: int, blocks, idom, inst_tgts, um, frefs, raw_m, kept, moved_m):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(kept)), moved_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        dty = (str(xa_air_v_dst_type(head(ds))) if al_truthy(one) else "")
        tgt = (um.get(dn) if al_truthy(one) else None)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_air_r3sd_path_ok(tgt, src, blocks, idom, inst_tgts, 16)
                                                if (not al_truthy(xa_air_r3sd_ops_in_p(xa_air_inst_args(ins), raw_m)))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_r1_blk_pinned_uses_p(blocks, tgt, dn)))
                                            else None
                                        )
                                        if (not (dn in frefs))
                                        else None
                                    )
                                    if (xa_air_inst_attrs(ins) is None)
                                    else None
                                )
                                if (xa_air_inst_facts(ins) is None)
                                else None
                            )
                            if al_truthy(xa_air_r2ss_pure_sink_p(op, dty))
                            else None
                        )
                        if (not al_num_eq(tgt, src))
                        else None
                    )
                    if (tgt >= 0)
                    else None
                )
                if (not (tgt is None))
                else None
            )
            if al_truthy(one)
            else None
        )
        if al_truthy(ok):
            return xa_air_r3sd_scan_blk(iv, al_wrap((i + 1)), n, src, blocks, idom, inst_tgts, um, frefs, raw_m, kept, map_put(moved_m, tgt, cons(ins, moved_m.get(tgt))))
        else:
            return xa_air_r3sd_scan_blk(iv, al_wrap((i + 1)), n, src, blocks, idom, inst_tgts, um, frefs, raw_m, cons(ins, kept), moved_m)

# local
def xa_air_r3sd_pass(rpo, blocks: list[Any], idom, inst_tgts, um, frefs, raw_m, strip_m, moved_m, chg):
    if (rpo is None):
        return [strip_m, moved_m, chg]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or (str(xa_air_blk_name(blk)) in inst_tgts)):
            return xa_air_r3sd_pass(tail(rpo), blocks, idom, inst_tgts, um, frefs, raw_m, strip_m, moved_m, chg)
        else:
            iv = xa_air_blk_insts(blk)
            r = xa_air_r3sd_scan_blk(iv, 0, al_len(iv), b, blocks, idom, inst_tgts, um, frefs, raw_m, None, moved_m)
            bchg = al_bool((not al_num_eq(al_len(head(r)), al_len(iv))))
            return xa_air_r3sd_pass(tail(rpo), blocks, idom, inst_tgts, um, frefs, raw_m, (map_put(strip_m, b, head(r)) if al_truthy(bchg) else strip_m), tail(r), (chg if al_truthy(chg) else bchg))

# True when no block in `blocks[b..nb)` contains an arena/catch region op (prevents sinking across `h.arena.exit`).
# local
def xa_air_r3sd_no_reg_blks(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_r2rl_no_reg_p(iv, 0, al_len(iv))):
            return xa_air_r3sd_no_reg_blks(blocks, al_wrap((b + 1)), nb)
        else:
            return None

# local
def xa_air_r3sd_rebuild(blocks: list[Any], b: int, nb: int, strip_m, moved_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        iv0 = (strip_m.get(b) if (b in strip_m) else xa_air_blk_insts(blk))
        mv = moved_m.get(b)
        iv1 = (iv0 if (mv is None) else xa_air_r1_prepend_vec(reverse(mv), iv0, 0, al_len(iv0), None))
        nbk = (
            blk
            if ((not (b in strip_m)) and (mv is None))
            else xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                iv1,
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        )
        return xa_air_r3sd_rebuild(blocks, al_wrap((b + 1)), nb, strip_m, moved_m, cons(nbk, acc))

# Public R3-W1B entry (3 rounds in RPO order so chains `a -> b -> c` sink in exact topological dominance order!).
# local
def xa_air_r3sd_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pri = xa_air_opt_blks_pri(blocks, bi)
            rpo = nth(1, pri)
            idom = nth(2, pri)
            if (not al_num_eq(xa_list_len(rpo), nb)):
                return fn
            else:
                it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
                um = xa_air_r3sd_ublks(blocks, 0, nb, idom, {})
                frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
                raw_m = xa_air_r3sd_raw_blks(rpo, blocks, xa_air_fn_valtbl(fn), {})
                pr = xa_air_r3sd_pass(rpo, blocks, idom, it, um, frefs, raw_m, {}, {}, None)
                if (not al_truthy(nth(2, pr))):
                    return fn
                else:
                    return xa_air_r3sd_rounds(xa_air_opt_rebuild_fn(fn, xa_air_r3sd_rebuild(blocks, 0, nb, nth(0, pr), nth(1, pr), None)), al_wrap((rem - 1)))

# local
def xa_air_r3ol_tiny_latch_p(blk, blocks, blkidx):
    tm = xa_air_blk_term(blk)
    at = xa_air_blk_attrs(blk)
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda as_:
                                    (
                                        lambda tid:
                                            (
                                                xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "loop-header")
                                                if (not (tid is None))
                                                else None
                                            )
                                    )((
                                            blkidx.get(str(xa_air_v_op_arg1(head(as_))))
                                            if (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")))
                                            else None
                                        ))
                            )(xa_air_term_args(tm))
                            if al_equal(str(xa_air_term_op(tm)), "jump")
                            else None
                        )
                        if (not (tm is None))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "loop-header")))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "handler")))
                else None
            )
            if (al_len(xa_air_blk_insts(blk)) <= 2)
            else None
        )
        if (xa_air_blk_params(blk) is None)
        else None
    )

# local
def xa_air_r3ol_find(blocks: list[Any], b: int, nb: int, blkidx, pred_cnt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
            return xa_air_r3ol_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt)
        else:
            tas = xa_air_term_args(tm)
            tid = (
                blkidx.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else None
            )
            fid = (
                blkidx.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
                else None
            )
            if ((not (tid is None)) and
                (not (fid is None)) and
                (not al_num_eq(fid, al_wrap((b + 1)))) and
                (fid > 0) and
                al_equal(pred_cnt.get(fid), 1) and
                al_truthy(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, fid), blocks, blkidx)) and
                (not al_truthy(xa_air_r3ol_tiny_latch_p(al_vec_ref(blocks, tid), blocks, blkidx)))):
                return cons(b, fid)
            else:
                return xa_air_r3ol_find(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt)

# local
def xa_air_r3ol_reorder(blocks: list[Any], i: int, nb: int, after: int, mv: int, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, mv):
        return xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, acc)
    elif al_num_eq(i, after):
        return xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, cons(al_vec_ref(blocks, mv), cons(al_vec_ref(blocks, i), acc)))
    else:
        return xa_air_r3ol_reorder(blocks, al_wrap((i + 1)), nb, after, mv, cons(al_vec_ref(blocks, i), acc))

def xa_air_opt_r3_order_latch_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 4):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
            hit = xa_air_r3ol_find(blocks, 1, nb, bi, pc)
            if (hit is None):
                return fn
            else:
                return xa_air_opt_rebuild_fn(fn, xa_air_r3ol_reorder(blocks, 0, nb, head(hit), tail(hit), None))

# Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is verified as a compiler-generated
# PTW twin ONLY when either (a) it carries `(ipa-owner base)` or (b) the same module `fns` defines the matching wrapper
# `base` whose entry block 0 is the compiler-reserved `ptw_sb` stub tailcalling `nm`. User functions named `*__pwf`
# never have a matching `ptw_sb` wrapper, so name collisions are impossible.
# local
def xa_air_r3_ptw_sb_targets(blks: list[Any], twin_nm):
    if (al_len(blks) < 1):
        return None
    else:
        b0 = blks[0]
        tm = xa_air_blk_term(b0)
        return (
            (
                (
                    lambda top, tas:
                        (
                            True
                            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                                pairp(tas) and
                                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) and
                                al_equal(str(xa_air_v_op_arg1(head(tas))), twin_nm))
                            else xa_air_r3_ptw_blk_tc_p(blks, 1, al_len(blks), twin_nm)
                        )
                )(str(xa_air_term_op(tm)), xa_air_term_args(tm))
                if (not (tm is None))
                else None
            )
            if al_equal(str(xa_air_blk_name(b0)), "ptw_sb")
            else None
        )

# local
def xa_air_r3_ptw_blk_tc_p(blks: list[Any], b: int, nb: int, twin_nm):
    if (b >= nb):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        ok = (
            al_bool((not (tm is None))) and
            (
                (
                    al_equal(str(xa_air_term_op(tm)), "tailcall") or
                    al_equal(str(xa_air_term_op(tm)), "tailcall.u")
                ) and
                (
                    pairp(xa_air_term_args(tm)) and
                    (
                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("imm-sym")) and
                        al_equal(str(xa_air_v_op_arg1(head(xa_air_term_args(tm)))), twin_nm)
                    )
                )
            )
        )
        if al_truthy(ok):
            return True
        else:
            return xa_air_r3_ptw_blk_tc_p(blks, al_wrap((b + 1)), nb, twin_nm)

# local
def xa_air_r3_ptw_wrap_map(fns, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        return xa_air_r3_ptw_wrap_map(tail(fns), (
            map_put(acc, xa_air_fn_name(fn), blks)
            if ((al_len(blks) >= 1) and al_equal(str(xa_air_blk_name(blks[0])), "ptw_sb"))
            else acc
        ))

# Collect compiler-generated PTW fast twins `<base>__pwf` in `fns`: a function `nm` is admitted ONLY when:
# 1) it carries verifier-backed module-private visibility (`mod-local` or `closed-world`, non-`entry`, non-`ffi-export`), AND
# 2) the same module `fns` defines the matching `ptw_sb` wrapper `<base>` tailcalling `nm`.
# Because `xa-air-ptw-twin-attrs` stamps `mod-local` on every compiler-generated twin (never externally exported),
# no externally linkable XAO/`--lib` function can spoof visibility even with a crafted `ptw_sb` block.
# local
def xa_air_r3_ptw_twins_loop(fns, wm, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        n = al_len(nm)
        vis_ok = (
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "entry")))) and
                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export"))))
            )
            if al_truthy(al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world")))
            else None
        )
        ok = (
            (
                (
                    (
                        lambda wblks:
                            (xa_air_r3_ptw_sb_targets(wblks, nm) if (not (wblks is None)) else None)
                    )(wm.get(al_sub(nm, 0, al_wrap((n - 5)))))
                    if al_truthy(string_eq_at(nm, al_wrap((n - 5)), "__pwf"))
                    else None
                )
                if (n > 5)
                else None
            )
            if al_truthy(vis_ok)
            else None
        )
        return xa_air_r3_ptw_twins_loop(tail(fns), wm, (map_put(acc, nm, True) if al_truthy(ok) else acc))

def xa_air_r3_ptw_twins_map(fns):
    return xa_air_r3_ptw_twins_loop(fns, xa_air_r3_ptw_wrap_map(fns, {}), {})

def xa_air_r3ip_pwf_name_p(nm):
    n = al_len(nm)
    return (string_eq_at(nm, al_wrap((n - 5)), "__pwf") if (n >= 5) else None)

# local
def xa_air_r3ip_insts_ok(iv: list[Any], i: int, n: int, top: str):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        info = xa_air_op_info(op)
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "call.rt") and
                al_num_eq(i, al_wrap((n - 1))) and
                al_equal(top, "unreachable") and
                (xa_air_inst_dsts(ins) is None) and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                al_truthy((
                    lambda sn:
                        (
                            al_equal(sn, "rt_err_i32_rng") or
                            (al_equal(sn, "rt_err_u8_rng") or (al_equal(sn, "rt_prim_oob") or al_equal(sn, "rt_div_zero")))
                        )
                )(str(xa_air_v_op_arg1(head(as_)))))) or
            ((not (info is None)) and
                (not al_truthy(xa_air_v_any_call_op_p(op))) and
                (not al_equal(op, "l.alloc")) and
                (not al_equal(op, "h.alloc")) and
                al_num_eq((nth(4, info) & 156), 0))):
            return xa_air_r3ip_insts_ok(iv, al_wrap((i + 1)), n, top)
        else:
            return None

def xa_air_r3ip_blks_ok(blocks: list[Any], b: int, nb: int, vt, blkidx, ni: int) -> int:
    if (b >= nb):
        return ni
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        k = al_len(iv)
        ni1 = al_wrap((ni + k))
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        tm_ok = (
            (
                (
                    (
                        True
                        if al_equal(top, "jump")
                        else (
                            True
                            if al_equal(top, "br")
                            else (
                                True
                                if al_equal(top, "unreachable")
                                else al_or(
                                    xa_air_opt_nonuser_trap_p(top, tas),
                                    lambda: (
                                        (xa_air_opt_licm_var_p(head(tas)) if al_num_eq(xa_list_len(tas), 1) else None)
                                        if al_equal(top, "ret")
                                        else None
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))
                    else None
                )
                if (xa_air_term_attrs(tm) is None)
                else None
            )
            if (not (tm is None))
            else None
        )
        if ((ni1 <= 480) and
            al_truthy(tm_ok) and
            (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) and
            al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) and
            al_truthy(xa_air_r3ip_insts_ok(iv, 0, k, top))):
            return xa_air_r3ip_blks_ok(blocks, al_wrap((b + 1)), nb, vt, blkidx, ni1)
        else:
            return -1

# local
def xa_air_r3ip_cands(fns, ptw_m, bad_m, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        ok0 = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "opt-size")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) and
                                            (
                                                al_bool((nb >= 1)) and
                                                (
                                                    al_bool((nb <= 24)) and
                                                    al_bool(al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_air_fn_params_len(fn)))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xa_air_opt_licm_tag_p(at, "loop-opt"))
                    else None
                )
                if (not (nm in bad_m))
                else None
            )
            if (nm in ptw_m)
            else None
        )
        ni = (
            xa_air_r3ip_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), 0)
            if al_truthy(ok0)
            else -1
        )
        return xa_air_r3ip_cands(tail(fns), ptw_m, bad_m, (map_put(acc, nm, cons(fn, ni)) if (ni >= 0) else acc))

# local
def xa_air_fn_params_len(fn) -> int:
    return xa_list_len(xa_air_fn_params(fn))

# local
def xa_air_r3ip_map(fns, ptw_m, cands, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nfn = (
            xa_air_opt_ll_fn_loop(fn, cands, 8, 600)
            if ((nm in ptw_m) and
                al_truthy(xa_air_opt_licm_tag_p(at, "loop-opt")) and
                (not al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))) and
                (not al_truthy(xa_air_v_has_attr_p(at, "acr-preempt"))) and
                (not al_truthy(xa_air_opt_has_handler_p(blocks, 0, al_len(blocks)))))
            else fn
        )
        return xa_air_r3ip_map(tail(fns), ptw_m, cands, cons(nfn, acc))

# local
def xa_air_r3_unroll_mod(fns, ptw_m, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        is_p = (al_bool((xa_air_fn_name(f) in ptw_m)) if al_truthy(xa_air_opt_loop_enabled_p(f)) else None)
        fj = (xa_air_r2j_loop(f, 64) if al_truthy(is_p) else f)
        f0 = (f if al_eq(fj, f) else xa_air_opt_l_fn_core(fj))
        f1 = (xa_air_r2u_rounds(f0, 10) if al_truthy(is_p) else f0)
        f2 = (f0 if al_eq(f1, f0) else xa_air_opt_l_fn_core(xa_air_r2j_loop(f1, 64)))
        return xa_air_r3_unroll_mod(tail(fns), ptw_m, cons(f2, acc))

def xa_air_opt_r3_inl_pwf_fns(fns):
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    f0 = (fns if al_num_eq(al_len(ptw_m), 0) else xa_air_r3_unroll_mod(fns, ptw_m, None))
    bad0 = ({} if al_num_eq(al_len(ptw_m), 0) else tail(xa_air_r3lp_scan_c_fns(f0, {}, {})))
    c1 = ({} if al_num_eq(al_len(ptw_m), 0) else xa_air_r3ip_cands(f0, ptw_m, bad0, {}))
    f1 = (f0 if al_num_eq(al_len(c1), 0) else xa_air_r3ip_map(f0, ptw_m, c1, None))
    f1u = (f1 if al_eq(f1, f0) else xa_air_r3_unroll_mod(f1, ptw_m, None))
    bad1 = (bad0 if al_eq(f1u, f0) else tail(xa_air_r3lp_scan_c_fns(f1u, {}, {})))
    c2 = ({} if al_eq(f1u, f0) else xa_air_r3ip_cands(f1u, ptw_m, bad1, {}))
    f2 = (f1u if al_num_eq(al_len(c2), 0) else xa_air_r3ip_map(f1u, ptw_m, c2, None))
    if al_eq(f2, f1u):
        return f2
    else:
        return xa_air_r3_unroll_mod(f2, ptw_m, None)

# Public R2/R3 post-splice module pass driver (relocated from `xa_air_fmt` to keep it < 3000 LOC).
def xa_air_opt_r2_post_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f0a = xa_air_opt_r2_rec_tc_peel_fn(fn)
        f0b = xa_air_opt_r2_rec_leaf_fn(f0a)
        f0c = xa_air_opt_r2_split_dom_eq_fn(f0b)
        f0 = xa_air_opt_r3_split_dom_ule_fn(f0c)
        f1 = xa_air_r2u_rounds(f0, 10)
        f1b0 = (f1 if al_eq(f1, f0) else xa_air_r2j_loop(f1, 64))
        f1b = xa_air_opt_r3_fix_i32_param_fn(f1b0)
        f1s = xa_air_opt_r1_sar3_fn_ex(f1b, True)
        f1c0 = (f1s if (al_eq(f1b, f0) and al_eq(f1s, f1b)) else xa_air_opt_l_fn_core(f1s))
        f1d = xa_air_opt_r3_dom_sar3_fn(f1c0)
        f1c = xa_air_opt_r3_win_guard_fn((f1d if al_eq(f1b, f0) else xa_air_opt_bw_fn(f1d)))
        f2a = xa_air_opt_r3_drop_dup_bce_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r2_post_dom_fn(f1c))))
        f2m = xa_air_opt_r3_pred_st_fwd_fn(f2a)
        f2 = xa_air_opt_r16_f64_divsqrt_slp_fn(xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r2_slp2_fn(f2m))))
        f2u = xa_air_opt_r2_unswitch_leaf_fn(f2)
        f2u2 = (f2u if al_eq(f2u, f2) else xa_air_r2u_rounds(f2u, 4))
        f2j = xa_air_opt_r2_jthread_fn(f2u2)
        f2s = xa_air_opt_r3_sink_dom_fn(f2j)
        f2b = xa_air_opt_r2_sched_sel_fn(f2s)
        f3 = xa_air_opt_r2_const_hoist_fn(f2b)
        f3u0 = xa_air_opt_unbox_tag_iv_fn(f3)
        f3u = xa_air_opt_r3_unbox_cbound_iv_fn(f3u0)
        f4 = xa_air_opt_r2_unroll2_strided_fn(f3u)
        f4s = (f4 if al_eq(f4, f3u) else xa_air_opt_r1_sar3_fn_ex(f4, True))
        f5 = xa_air_opt_r3_ml_loop_fn(f4s)
        f5b = xa_air_opt_r4_post_fn(f5)
        f6 = xa_air_opt_r3_order_latch_fn(f5b)
        if al_eq(f6, fn):
            return fn
        else:
            return xa_air_opt_l_cse_imm64_fn(xa_air_opt_l_hoist_imm64_fn(f6))

# Run R2/R3/R4/R5/R9/R10 post-splice module passes with `mod-data` escape tracking.
def xa_air_opt_r2_post_mod_data(fns, mod_data):
    f1 = xa_air_opt_r3_inl_pwf_fns(fns)
    f2 = xa_air_opt_r3_prop_len_ret_fns_data(xa_air_opt_r3_ipa_i32_pwf_fns_data(f1, mod_data), mod_data)
    return xa_air_opt_r4_post_mod_data(xa_air_opt_r2_post_mod_loop(f2, None), mod_data)

# Legacy 1-arg wrapper forwarding `nil` `mod-data`.
def xa_air_opt_r2_post_mod(fns):
    return xa_air_opt_r2_post_mod_data(fns, None)

# local
def xa_air_opt_r2_post_mod_loop(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_r2_post_mod_loop(tail(fns), cons(xa_air_opt_r2_post_fn(head(fns)), acc))

def xa_air_opt_r3_sink_dom_fn(fn):
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "ffi-export")) or
        al_truthy((
            lambda blks:
                al_bool((not al_truthy(xa_air_r3sd_no_reg_blks(blks, 0, al_len(blks)))))
        )(xa_air_fn_blocks(fn)))):
        return fn
    else:
        return xa_air_r3sd_rounds(fn, 3)

# R3-W5A: Dominating `l.ule x K` Short-Circuit Join Splitting (`and_5 -> els_3` where `0 <= x <= K` is proven!).
# When `P` ends in `br (l.ule x (i K)) A J` and `A` (1-pred) branches to `J` (`pred-cnt[J] == 2`, `<= 14` non-loop
# reachable blocks in `J`'s region containing `(l.gt x K)` or `(l.lt x 0)`), clone `J`'s region for `A -> J`
# folding `(l.gt x K) -> 0` and `(l.lt x 0) -> 0` (100% sound: `x <=u K` implies `0 <= x <= K`!).
# local
def xa_air_r3ul_has_cmp(iv: list[Any], i: int, n: int, x, k: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), x) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            ((al_equal(op, "l.gt") and al_equal(xa_air_v_op_arg1(nth(1, as_)), k)) or
                (al_equal(op, "l.lt") and al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)))):
            return True
        else:
            return xa_air_r3ul_has_cmp(iv, al_wrap((i + 1)), n, x, k)

# local
def xa_air_r3ul_fold_is(iv: list[Any], i: int, n: int, x, k: int, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        hit = (
            pairp(ds) and
            (
                al_bool((tail(ds) is None)) and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, as_)), x) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                (
                                    (al_equal(op, "l.gt") and al_equal(xa_air_v_op_arg1(nth(1, as_)), k)) or
                                    (al_equal(op, "l.lt") and al_equal(xa_air_v_op_arg1(nth(1, as_)), 0))
                                )
                            )
                        )
                    )
                )
            )
        )
        nins = (
            xa_air_mk_inst(
                ds,
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), 1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(hit)
            else ins
        )
        return xa_air_r3ul_fold_is(iv, al_wrap((i + 1)), n, x, k, cons(nins, acc))

# local
def xa_air_r3ul_reach(wl, blocks, bi, jbid: int, seen, lim: int):
    if (wl is None):
        return seen
    elif (lim <= 0):
        return None
    else:
        b = head(wl)
        if (b in seen):
            return xa_air_r3ul_reach(tail(wl), blocks, bi, jbid, seen, lim)
        else:
            blk = al_vec_ref(blocks, b)
            at = xa_air_blk_attrs(blk)
            if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or
                al_truthy(xa_air_v_has_attr_p(at, "loop-header"))):
                if al_num_eq(b, jbid):
                    return None
                else:
                    return xa_air_r3ul_reach(tail(wl), blocks, bi, jbid, seen, lim)
            else:
                tm = xa_air_blk_term(blk)
                nx = (None if (tm is None) else xa_air_r2eq_targs(xa_air_term_args(tm), bi, None))
                return xa_air_r3ul_reach(xa_rev_prepend(nx, tail(wl)), blocks, bi, jbid, map_put(seen, b, True), al_wrap((lim - 1)))

# local
def xa_air_r3ul_clone(bids, blocks, vren, bset_n, sfx, x, k: int, acc):
    if (bids is None):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, head(bids))
        bn = (str(xa_air_blk_name(blk)) + sfx)
        nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None)
        iv0 = xa_air_r3ul_fold_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), x, k, None)
        nis = xa_air_r2u_ren_insts(iv0, 0, al_len(iv0), vren, bset_n, "", "", sfx, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r3ul_clone(tail(bids), blocks, vren, bset_n, sfx, x, k, cons(xa_air_mk_blk(-1, bn, nps, nis, ntm, xa_air_blk_attrs(blk)), acc))

# local
def xa_air_r3ul_scan(blocks: list[Any], b: int, nb: int, bi, pred_cnt, def_m):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            (not (xa_air_term_attrs(tm) is None))):
            return xa_air_r3ul_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)
        else:
            tas = xa_air_term_args(tm)
            ci = (
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
                else None
            )
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ule"))
                else None
            )
            abid = (
                bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if (al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))) and
                    (xa_air_v_op_arg1(nth(1, cas)) >= 0) and
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                    (nth(2, nth(1, tas)) is None) and
                    al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                    (nth(2, nth(2, tas)) is None))
                else None
            )
            jbid = (None if (abid is None) else bi.get(str(xa_air_v_op_arg1(nth(2, tas)))))
            ablk = (
                al_vec_ref(blocks, abid)
                if ((not (abid is None)) and
                    (not (jbid is None)) and
                    (not al_num_eq(abid, jbid)) and
                    al_equal(pred_cnt.get(abid), 1) and
                    al_equal(pred_cnt.get(jbid), 2))
                else None
            )
            atm = (None if (ablk is None) else xa_air_blk_term(ablk))
            atas = (
                xa_air_term_args(atm)
                if ((not (atm is None)) and
                    al_equal(str(xa_air_term_op(atm)), "br") and
                    (xa_air_term_attrs(atm) is None))
                else None
            )
            jnm = ("" if (jbid is None) else str(xa_air_blk_name(al_vec_ref(blocks, jbid))))
            a_to_j = (
                al_bool((xa_list_len(atas) >= 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(2, atas)), sym("blk-ref")) and
                    (al_equal(str(xa_air_v_op_arg1(nth(2, atas))), jnm) and al_bool((nth(2, nth(2, atas)) is None)))
                )
            )
            x = (xa_air_v_op_arg1(nth(0, cas)) if al_truthy(a_to_j) else None)
            k = (xa_air_v_op_arg1(nth(1, cas)) if al_truthy(a_to_j) else 0)
            rset = (
                xa_air_r3ul_reach([jbid], blocks, bi, jbid, {}, 18)
                if (al_truthy(a_to_j) and
                    al_truthy(xa_air_r3ul_has_cmp(xa_air_blk_insts(al_vec_ref(blocks, jbid)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, jbid))), x, k)))
                else None
            )
            if (not (rset is None)):
                return [abid, jbid, x, k, rset, map_keys(rset)]
            else:
                return xa_air_r3ul_scan(blocks, al_wrap((b + 1)), nb, bi, pred_cnt, def_m)

# local
def xa_air_r3ul_find_clamp(iv: list[Any], i: int, n: int, gt_m, lt_m, nsel: int, b0_dset, skip_x):
    if (i >= n):
        if (nsel < 4):
            return None
        else:
            return xa_air_r3ul_match_clamp(map_keys(gt_m), gt_m, lt_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ns1 = (al_wrap((nsel + 1)) if al_equal(op, "l.select") else nsel)
        two = (
            al_bool(al_num_eq(xa_list_len(as_), 2)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))
            )
        )
        x = (xa_air_v_op_arg1(nth(0, as_)) if al_truthy(two) else None)
        k = (xa_air_v_op_arg1(nth(1, as_)) if al_truthy(two) else 0)
        okx = (
            (
                (xa_air_s3_fixnum_p(k) if (not (x in b0_dset)) else None)
                if (not al_equal(x, skip_x))
                else None
            )
            if al_truthy(two)
            else None
        )
        gm1 = (map_put(gt_m, x, k) if (al_truthy(okx) and al_equal(op, "l.gt") and (k > 0)) else gt_m)
        lm1 = (
            map_put(lt_m, x, True)
            if (al_truthy(okx) and al_equal(op, "l.lt") and al_num_eq(k, 0))
            else lt_m
        )
        return xa_air_r3ul_find_clamp(iv, al_wrap((i + 1)), n, gm1, lm1, ns1, b0_dset, skip_x)

# local
def xa_air_r3ul_match_clamp(ks, gt_m, lt_m):
    if (ks is None):
        return None
    elif (head(ks) in lt_m):
        return cons(head(ks), gt_m.get(head(ks)))
    else:
        return xa_air_r3ul_match_clamp(tail(ks), gt_m, lt_m)

# local
def xa_air_r3ul_add_dsts(ds, acc):
    if (ds is None):
        return acc
    else:
        return xa_air_r3ul_add_dsts(tail(ds), map_put(acc, xa_air_v_param_name(head(ds)), True))

# local
def xa_air_r3ul_blk_dset(iv: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_r3ul_blk_dset(iv, al_wrap((i + 1)), n, xa_air_r3ul_add_dsts(xa_air_inst_dsts(al_vec_ref(iv, i)), acc))

# local
def xa_air_r3ul_guard_scan(blocks: list[Any], b: int, nb: int, bi, pc, skip_x, orig_jnm):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        ok0 = (
            al_bool((b > 0)) and
            (
                al_equal(str(xa_air_blk_name(blk)), orig_jnm) and
                (
                    al_bool((xa_air_blk_params(blk) is None)) and
                    (
                        al_equal(pc.get(b), 1) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "handler")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) and
                                (al_bool((not al_truthy(xa_air_v_has_attr_p(at, "cold")))) and al_bool((al_len(iv) >= 8)))
                            )
                        )
                    )
                )
            )
        )
        bd = (xa_air_r3ul_blk_dset(iv, 0, al_len(iv), {}) if al_truthy(ok0) else None)
        cl = (xa_air_r3ul_find_clamp(iv, 0, al_len(iv), {}, {}, 0, bd, skip_x) if al_truthy(ok0) else None)
        rset = (xa_air_r3ul_reach([b], blocks, bi, b, {}, 18) if (not (cl is None)) else None)
        if (not (rset is None)):
            return [b, head(cl), tail(cl), rset, map_keys(rset)]
        else:
            return xa_air_r3ul_guard_scan(blocks, al_wrap((b + 1)), nb, bi, pc, skip_x, orig_jnm)

# local
def xa_air_r3ul_pick_vnm(pfx, vt, k: int):
    c = (pfx + str(k))
    if (c in vt):
        return xa_air_r3ul_pick_vnm(pfx, vt, al_wrap((k + 1)))
    else:
        return c

# local
def xa_air_r3ul_pick_bnm(pfx, bi, k: int):
    c = (pfx + str(k))
    if (c in bi):
        return xa_air_r3ul_pick_bnm(pfx, bi, al_wrap((k + 1)))
    else:
        return c

# On the FALSE branch of `l.ule x K` (`K >= 0`), `x` is NOT in `[0, K]`, so `(l.gt x K)` is equivalent to `(l.ge x 0)`
# and `(l.select (l.lt x 0) a (l.select (l.gt x K) b c))` becomes `(l.select (l.lt x 0) a b)` (`c` dead!).
# local
def xa_air_r3ul_fold_oob_is(iv: list[Any], i: int, n: int, x, k: int, lt_v, gt_v, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_param_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        is_gt = (
            al_bool((not (dnm is None))) and
            (
                al_equal(op, "l.gt") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, as_)), x) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, as_)), k)
                            )
                        )
                    )
                )
            )
        )
        is_lt = (
            al_bool((not (dnm is None))) and
            (
                al_equal(op, "l.lt") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, as_)), x) and
                            (
                                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                                al_equal(xa_air_v_op_arg1(nth(1, as_)), 0)
                            )
                        )
                    )
                )
            )
        )
        gt1 = (dnm if al_truthy(is_gt) else gt_v)
        lt1 = (dnm if al_truthy(is_lt) else lt_v)
        nins = (
            xa_air_mk_inst(
                ds,
                "l.ge",
                [[sym("var"), x], [sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(is_gt)
            else ins
        )
        return xa_air_r3ul_fold_oob_is(iv, al_wrap((i + 1)), n, x, k, lt1, gt1, cons(nins, acc))

# local
def xa_air_r3ul_simp_oob_sel(iv: list[Any], i: int, n: int, lt_v, gt_v, lt_sel, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_param_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        is_ls = (
            al_bool((not (lt_v is None))) and
            (
                al_bool((not (dnm is None))) and
                (
                    al_equal(op, "l.select") and
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 3)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                            al_equal(xa_air_v_op_arg1(nth(0, as_)), lt_v)
                        )
                    )
                )
            )
        )
        ls1 = (map_put(lt_sel, dnm, nth(1, as_)) if al_truthy(is_ls) else lt_sel)
        is_gs = (
            al_bool((not (gt_v is None))) and
            (
                al_equal(op, "l.select") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                        (
                            al_equal(xa_air_v_op_arg1(nth(0, as_)), gt_v) and
                            (
                                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                                al_bool((xa_air_v_op_arg1(nth(2, as_)) in ls1))
                            )
                        )
                    )
                )
            )
        )
        nins = (
            xa_air_mk_inst(
                ds,
                "l.select",
                [nth(0, as_), nth(1, as_), ls1.get(xa_air_v_op_arg1(nth(2, as_)))],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(is_gs)
            else ins
        )
        return xa_air_r3ul_simp_oob_sel(iv, al_wrap((i + 1)), n, lt_v, gt_v, ls1, cons(nins, acc))

# local
def xa_air_r3ul_find_v(iv: list[Any], i: int, n: int, op_s, x, k: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            al_equal(op, op_s) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, as_)), x) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), k)):
            return xa_air_v_param_name(head(ds))
        else:
            return xa_air_r3ul_find_v(iv, al_wrap((i + 1)), n, op_s, x, k)

# local
def xa_air_r3ul_oob_blk(blk, x, k: int):
    iv = xa_air_blk_insts(blk)
    n = al_len(iv)
    lt_v = xa_air_r3ul_find_v(iv, 0, n, "l.lt", x, 0)
    gt_v = xa_air_r3ul_find_v(iv, 0, n, "l.gt", x, k)
    if ((lt_v is None) or (gt_v is None)):
        return blk
    else:
        iv1 = xa_air_r3ul_fold_oob_is(iv, 0, n, x, k, None, None, None)
        iv2 = xa_air_r3ul_simp_oob_sel(iv1, 0, al_len(iv1), lt_v, gt_v, {}, None)
        return xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            iv2,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )

# local
def xa_air_r3ul_guard_fn(fn, skip_x, skip_k: int, orig_jnm):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 4) or
        (nb > 64) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
        it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        hit = xa_air_r3ul_guard_scan(blocks, 0, nb, bi, pc, skip_x, orig_jnm)
        if (hit is None):
            return fn
        else:
            jbid = nth(0, hit)
            x = nth(1, hit)
            k = nth(2, hit)
            rset = nth(3, hit)
            rbids = nth(4, hit)
            db = xa_air_r2eq_dset(rbids, blocks, {}, {})
            if ((not al_truthy(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), it))) or
                (not al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, rset, head(db)))) or
                (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, map_put(head(db), x, True))))):
                return fn
            else:
                sfx = xa_air_r2_pick_sfx("_ug", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1)
                cnm = xa_air_r3ul_pick_vnm("_ugc", vt, 1)
                onm = xa_air_r3ul_pick_bnm((str(xa_air_blk_name(al_vec_ref(blocks, jbid))) + "_uo"), bi, 1)
                vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
                jblk0 = xa_air_r3ul_oob_blk(al_vec_ref(blocks, jbid), skip_x, skip_k)
                blks0 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, jbid, jblk0), None)
                clones = xa_air_r3ul_clone(rbids, blks0, vren, tail(db), sfx, x, k, None)
                jnm = str(xa_air_blk_name(jblk0))
                in_nm = (jnm + sfx)
                gblk = xa_air_mk_blk(
                    jbid,
                    jnm,
                    None,
                    xa_air_list_to_vec([xa_air_mk_inst([[cnm, "b1"]], "l.ule", [[sym("var"), x], [sym("imm-i"), k]], None, None, None)]),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), cnm], [sym("blk-ref"), in_nm, None], [sym("blk-ref"), onm, None]],
                        None,
                        None
                    ),
                    xa_air_blk_attrs(jblk0)
                )
                oblk = xa_air_mk_blk(
                    -1,
                    onm,
                    None,
                    xa_air_blk_insts(jblk0),
                    xa_air_blk_term(jblk0),
                    cons("cold", xa_air_blk_attrs(jblk0))
                )
                blks1 = xa_air_r2_apply_edits(blks0, 0, nb, map_put({}, jbid, gblk), None)
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_opt_l_append_blks(blks1, 0, nb, cons(oblk, clones), None)))

# local
def xa_air_r3ul_map_oob(blks, jcnm, x, k: int, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        return xa_air_r3ul_map_oob(tail(blks), jcnm, x, k, cons((xa_air_r3ul_oob_blk(b, x, k) if al_equal(str(xa_air_blk_name(b)), jcnm) else b), acc))

def xa_air_opt_r3_split_dom_ule_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 5) or
        (nb > 48) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
        def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
        it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        hit = xa_air_r3ul_scan(blocks, 0, nb, bi, pc, def_m)
        if (hit is None):
            return fn
        else:
            abid = nth(0, hit)
            jbid = nth(1, hit)
            x = nth(2, hit)
            k = nth(3, hit)
            rset = nth(4, hit)
            rbids = nth(5, hit)
            db = xa_air_r2eq_dset(rbids, blocks, {}, {})
            if ((not al_truthy(xa_air_r2eq_no_tgts_p(map_keys(tail(db)), it))) or
                (not al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, rset, head(db)))) or
                (not al_truthy(xa_air_r2u_facts_clean_p(fn, blocks, map_put(head(db), x, True))))):
                return fn
            else:
                sfx = xa_air_r2_pick_sfx("_ul", map_keys(head(db)), map_keys(tail(db)), vt, bi, 1)
                vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
                ablk = al_vec_ref(blocks, abid)
                atm = xa_air_blk_term(ablk)
                atas = xa_air_term_args(atm)
                aci = (
                    def_m.get(xa_air_v_op_arg1(nth(0, atas)))
                    if al_eq(xa_air_v_op_tag(nth(0, atas)), sym("var"))
                    else None
                )
                acas = (
                    xa_air_inst_args(aci)
                    if ((not (aci is None)) and al_equal(str(xa_air_inst_op(aci)), "l.ule"))
                    else None
                )
                has_y = (
                    (
                        (
                            (
                                al_bool((xa_air_v_op_arg1(nth(1, acas)) >= 0))
                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, acas))))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(1, acas)), sym("imm-i"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, acas)), sym("var"))
                        else None
                    )
                    if al_num_eq(xa_list_len(acas), 2)
                    else None
                )
                clones0 = xa_air_r3ul_clone(rbids, blocks, vren, tail(db), sfx, x, k, None)
                jcnm = (str(xa_air_blk_name(al_vec_ref(blocks, jbid))) + sfx)
                clones = (
                    xa_air_r3ul_map_oob(clones0, jcnm, xa_air_v_op_arg1(nth(0, acas)), xa_air_v_op_arg1(nth(1, acas)), None)
                    if al_truthy(has_y)
                    else clones0
                )
                jref = nth(2, atas)
                nablk = xa_air_mk_blk(
                    abid,
                    xa_air_blk_name(ablk),
                    xa_air_blk_params(ablk),
                    xa_air_blk_insts(ablk),
                    xa_air_mk_term(
                        "br",
                        [nth(0, atas), nth(1, atas), [sym("blk-ref"), (str(xa_air_v_op_arg1(jref)) + sfx), nth(2, jref)]],
                        xa_air_term_src(atm),
                        None
                    ),
                    xa_air_blk_attrs(ablk)
                )
                blks1 = xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, abid, nablk), None)
                return xa_air_r3ul_guard_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_opt_l_append_blks(blks1, 0, nb, clones, None))), x, k, str(xa_air_blk_name(al_vec_ref(blocks, jbid))))

# Collect block params that only ever receive `p0nm` (directly or across loop-header phis).
# local
def xa_air_r3lp_rec_args(ps, as_, pm):
    if ((ps is None) or (as_ is None)):
        return pm
    else:
        pn = xa_air_v_param_name(head(ps))
        a = head(as_)
        v = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        cur = pm.get(pn)
        return xa_air_r3lp_rec_args(tail(ps), tail(as_), map_put(pm, pn, (sym("bad") if (v is None) else (sym("bad") if al_eq(cur, sym("bad")) else cons(v, cur)))))

# Scan terminator block-ref arguments for non-entry, non-handler, non-inst-target blocks into `pm`.
# local
def xa_air_r3lp_scan_targs(tas, bi, blks, it, pm):
    if (tas is None):
        return pm
    else:
        op = head(tas)
        tg = xa_air_v_op_tag(op)
        if al_eq(tg, sym("blk-ref")):
            bnm = str(xa_air_v_op_arg1(op))
            bid = bi.get(bnm)
            blk = (al_vec_ref(blks, bid) if ((not (bid is None)) and (bid > 0) and (not (bnm in it))) else None)
            ok = (
                al_bool((not (blk is None))) and
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
            )
            return xa_air_r3lp_scan_targs(tail(tas), bi, blks, it, (xa_air_r3lp_rec_args(xa_air_blk_params(blk), nth(2, op), pm) if al_truthy(ok) else pm))
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r3lp_scan_targs(cons(nth(2, op), tail(tas)), bi, blks, it, pm)
        else:
            return xa_air_r3lp_scan_targs(tail(tas), bi, blks, it, pm)

# Accumulate incoming terminator arguments per non-entry block param using precomputed `it` inst-target set.
# local
def xa_air_r3lp_scan_blks_it(blks: list[Any], b: int, nb: int, bi, it, pm):
    if (b >= nb):
        return pm
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        return xa_air_r3lp_scan_blks_it(blks, al_wrap((b + 1)), nb, bi, it, (pm if (tm is None) else xa_air_r3lp_scan_targs(xa_air_term_args(tm), bi, blks, it, pm)))

# Collect incoming terminator args for non-entry, non-handler, non-inst-target block params across `blks`.
# local
def xa_air_r3lp_scan_blks(blks: list[Any], b: int, nb: int, bi, pm):
    return xa_air_r3lp_scan_blks_it(blks, b, nb, bi, xa_air_dbp_inst_tgts_blks(blks, 0, nb, {}), pm)

# local
def xa_air_r3lp_in_eq_p(vs, eqm, pn):
    if (vs is None):
        return True
    elif (al_equal(head(vs), pn) or (head(vs) in eqm)):
        return xa_air_r3lp_in_eq_p(tail(vs), eqm, pn)
    else:
        return None

# local
def xa_air_r3lp_eq_step(ks, pm, eqm, chg):
    if (ks is None):
        return cons(eqm, chg)
    else:
        k = head(ks)
        vs = pm.get(k)
        if ((k in eqm) or
            al_eq(vs, sym("bad")) or
            (vs is None) or
            (not al_truthy(xa_air_r3lp_in_eq_p(vs, eqm, k)))):
            return xa_air_r3lp_eq_step(tail(ks), pm, eqm, chg)
        else:
            return xa_air_r3lp_eq_step(tail(ks), pm, map_put(eqm, k, True), True)

# Injective length-prefixed pair key `(base, idx)`: collision-free for all SSA identifier strings.
# local
def xa_air_r3lp_pair_key(a, b):
    return (str(al_len(a)) + ":" + a + ":" + b)

# Resolve the canonical vector base whose length is represented by `len-op`:
# `(l.load (type i64) base (i 3))` where `base` has `(kind *-vec)` -> `base`; or nil.
# local
def xa_air_r3lp_len_base(len_op, def_m, vt):
    if (not al_eq(xa_air_v_op_tag(len_op), sym("var"))):
        return None
    else:
        ins = def_m.get(xa_air_v_op_arg1(len_op))
        if (ins is None):
            return None
        else:
            iop = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(iop, "l.load") and
                al_num_eq(xa_list_len(as_), 3) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                al_truthy(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt))) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)):
                return xa_air_v_op_arg1(nth(1, as_))
            else:
                return None

# True when `base` has `(len-is L)` (`L > 0`) and constant `k` satisfies `0 <= k < L`.
# local
def xa_air_r3lp_const_in_base_p(base, k: int, vt):
    lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt))
    return (
        (
            (
                (al_bool((k >= 0)) and al_bool((k < head(tail(lf)))))
                if al_truthy(xa_air_s3_fixnum_p(head(tail(lf))))
                else None
            )
            if pairp(tail(lf))
            else None
        )
        if pairp(lf)
        else None
    )

# True when `(base, idx-op)` is proven strictly in-bounds of `base`'s own element payload `[0, len(base))`!
# local
def xa_air_r3lp_idx_safe_p(base, idx_op, vt, nn_m):
    tg = xa_air_v_op_tag(idx_op)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(idx_op)
        return (xa_air_r3lp_const_in_base_p(base, k, vt) if al_truthy(xa_air_s3_fixnum_p(k)) else None)
    elif al_eq(tg, sym("var")):
        v = xa_air_v_op_arg1(idx_op)
        rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(v, vt))
        lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(base, vt))
        return (
            True
            if (xa_air_r3lp_pair_key(base, ("v:" + v)) in nn_m)
            else (
                (
                    (
                        (
                            (
                                (
                                    (al_bool((head(rg) >= 0)) and al_bool((tail(rg) < head(tail(lf)))))
                                    if al_truthy(xa_air_s3_fixnum_p(head(tail(lf))))
                                    else None
                                )
                                if al_truthy(xa_air_s3_fixnum_p(tail(rg)))
                                else None
                            )
                            if al_truthy(xa_air_s3_fixnum_p(head(rg)))
                            else None
                        )
                        if pairp(tail(lf))
                        else None
                    )
                    if pairp(lf)
                    else None
                )
                if (not (rg is None))
                else None
            )
        )
    else:
        return None

# local
def xa_air_r3lp_kind_is_p(fs, k):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and
        al_equal(str(head(head(fs))), "kind") and
        pairp(tail(head(fs))) and
        al_equal(str(head(tail(head(fs)))), k)):
        return True
    else:
        return xa_air_r3lp_kind_is_p(tail(fs), k)

# local
def xa_air_r3lp_elem_sz(fs, ty_s) -> int:
    if (al_equal(ty_s, "i32") and al_truthy(xa_air_r3lp_kind_is_p(fs, "i32-vec"))):
        return 4
    elif (al_equal(ty_s, "i64") and al_truthy(xa_air_r3lp_kind_is_p(fs, "i64-vec"))):
        return 8
    elif (al_equal(ty_s, "f64") and al_truthy(xa_air_r3lp_kind_is_p(fs, "f64-vec"))):
        return 8
    elif (al_equal(ty_s, "i8") and al_truthy(xa_air_r3lp_kind_is_p(fs, "u8-vec"))):
        return 1
    elif (al_equal(ty_s, "val") and al_truthy(xa_air_r3lp_kind_is_p(fs, "vec"))):
        return 8
    else:
        return -1

# Optional inductive `l1` map (`var -> (len-is L)`) proven solely via entry facts + header-safe `lp-m` ret0 calls + phis.
# By strong induction on execution step `t`, verifying every store in `fn` lies strictly in `[11, 11+L*esz)` under `l1`
# proves zero headers are ever mutated, establishing `len(v) == L` for all `v in l1` at every step `t`!
# local
def xa_air_r3lp_hdr_safe_op_p(op, as_, vt, nn_m, l1, m8):
    if (al_truthy(xa_air_r3ds_pure_op_p(op)) or
        al_equal(op, "l.fadd") or
        al_equal(op, "l.fsub") or
        al_equal(op, "l.fmul") or
        al_equal(op, "l.fdiv") or
        al_equal(op, "l.fsqrt") or
        al_equal(op, "l.ffloor") or
        al_equal(op, "l.fceil") or
        al_equal(op, "l.ftrunc") or
        al_equal(op, "l.bitcast") or
        al_equal(op, "l.tag") or
        al_equal(op, "l.sdiv") or
        al_equal(op, "l.srem") or
        al_equal(op, "l.udiv") or
        al_equal(op, "l.urem") or
        al_equal(op, "l.umulh") or
        al_equal(op, "l.shr") or
        al_equal(op, "l.lshr") or
        al_equal(op, "l.fneg") or
        al_equal(op, "l.fabs") or
        al_equal(op, "l.i2f") or
        al_equal(op, "l.f2i") or
        al_equal(op, "l.feq") or
        al_equal(op, "l.flt") or
        al_equal(op, "l.fle") or
        al_equal(op, "l.fgt") or
        al_equal(op, "l.fge") or
        al_equal(op, "v.load") or
        al_equal(op, "v.add") or
        al_equal(op, "v.sub") or
        al_equal(op, "v.mul") or
        al_equal(op, "v.div") or
        al_equal(op, "v.sqrt") or
        al_equal(op, "v.broadcast") or
        al_equal(op, "v.pack") or
        al_equal(op, "v.packh") or
        al_equal(op, "v.extract")):
        return True
    elif (al_equal(op, "l.store") and
        (xa_list_len(as_) >= 3) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))):
        base = xa_air_v_op_arg1(nth(1, as_))
        fs = xa_air_v_val_facts(base, vt)
        esz = xa_air_r3lp_elem_sz(fs, str(xa_air_v_op_arg1(nth(0, as_))))
        d = xa_air_v_op_arg1(nth(2, as_))
        return (
            (
                (
                    (
                        lambda k:
                            al_or(
                                xa_air_r3lp_const_in_base_p(base, k, vt),
                                lambda: al_or(
                                    xa_air_r6_r3lp_l1_in_base_p(base, k, l1),
                                    lambda: (
                                        True
                                        if (xa_air_r3lp_pair_key(base, ("i:" + str(k))) in nn_m)
                                        else (lambda ml: (al_bool((not (ml is None))) and al_bool((k < ml))))(nn_m.get(("ml:" + base)))
                                    )
                                )
                            )
                    )(al_div(al_wrap((d - 11)), esz))
                    if al_num_eq(al_wrap((d - 11)), al_wrap((al_div(al_wrap((d - 11)), esz) * esz)))
                    else None
                )
                if (d >= 11)
                else None
            )
            if (esz > 0)
            else None
        )
    elif (al_equal(op, "l.storex") and
        (xa_list_len(as_) >= 5) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
        base = xa_air_v_op_arg1(nth(1, as_))
        fs = xa_air_v_val_facts(base, vt)
        esz = xa_air_r3lp_elem_sz(fs, str(xa_air_v_op_arg1(nth(0, as_))))
        disp = xa_air_v_op_arg1(nth(4, as_))
        return (
            (
                (
                    (
                        (
                            lambda c:
                                (
                                    xa_air_r3lp_idx_safe_p(base, nth(2, as_), vt, nn_m)
                                    if al_num_eq(c, 0)
                                    else xa_air_r6_r3lp_storex_off_ok(base, nth(2, as_), c, fs, nn_m, l1, m8)
                                )
                        )(al_div(al_wrap((disp - 11)), esz))
                        if al_num_eq(al_wrap((disp - 11)), al_wrap((al_div(al_wrap((disp - 11)), esz) * esz)))
                        else None
                    )
                    if (disp >= 11)
                    else None
                )
                if al_equal(xa_air_v_op_arg1(nth(3, as_)), esz)
                else None
            )
            if (esz > 0)
            else None
        )
    else:
        return None

# local
def xa_air_r3lp_insts_len_safe_p(iv: list[Any], i: int, n: int, lp_m, vt, nn_m, l1, m8):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "call") or al_equal(op, "call.u")):
            if ((xa_list_len(as_) >= 2) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(as_))) in lp_m)):
                return xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
            else:
                return None
        elif (al_equal(op, "call.rt") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_truthy(xa_be_x64_noreturn_rt_p(str(xa_air_v_op_arg1(head(as_)))))):
            return xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
        elif al_truthy(xa_air_r3lp_hdr_safe_op_p(op, as_, vt, nn_m, l1, m8)):
            return xa_air_r3lp_insts_len_safe_p(iv, al_wrap((i + 1)), n, lp_m, vt, nn_m, l1, m8)
        else:
            return None

# Extract list of `(base . idx-key)` facts from `(l.ult idx len_base)`:
# local
def xa_air_r3lp_br_ult_pair(c_op, def_m, vt):
    if (not al_eq(xa_air_v_op_tag(c_op), sym("var"))):
        return None
    else:
        ci = def_m.get(xa_air_v_op_arg1(c_op))
        cas = (
            xa_air_inst_args(ci)
            if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
            else None
        )
        base = (xa_air_r3lp_len_base(nth(1, cas), def_m, vt) if al_num_eq(xa_list_len(cas), 2) else None)
        if (base is None):
            return None
        else:
            a0 = nth(0, cas)
            if al_eq(xa_air_v_op_tag(a0), sym("var")):
                return cons(base, ("v:" + xa_air_v_op_arg1(a0)))
            elif (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0))) and
                (xa_air_v_op_arg1(a0) >= 0)):
                return cons(base, ("i:" + str(xa_air_v_op_arg1(a0))))
            else:
                return None

# `xa-air-r3lp-nn-edge` and `xa-air-r3lp-nn-add-ps` live in `src/xa_air_opt_r5.aln` (keeps `r3.aln` <= 3,000 LOC).
# local
def xa_air_r3lp_hdr_dfs(wl, blks: list[Any], nb: int, kids, idom, pc, def_m, lp_m, vt, l1, m8):
    if (wl is None):
        return True
    else:
        e = head(wl)
        b = head(e)
        nn0 = tail(e)
        blk = al_vec_ref(blks, b)
        nn1 = (
            xa_air_r3lp_nn_add_ps(
                xa_air_blk_params(blk),
                0,
                blks,
                nb,
                str(xa_air_blk_name(blk)),
                idom,
                pc,
                def_m,
                vt,
                nn0,
                l1
            )
            if (b > 0)
            else nn0
        )
        iv = xa_air_blk_insts(blk)
        if (not al_truthy(xa_air_r3lp_insts_len_safe_p(iv, 0, al_len(iv), lp_m, vt, nn1, l1, m8))):
            return None
        else:
            return xa_air_r3lp_hdr_dfs(xa_air_r3lp_hdr_push(kids.get(b), b, blks, pc, def_m, vt, nn1, l1, tail(wl)), blks, nb, kids, idom, pc, def_m, lp_m, vt, l1, m8)

# local
def xa_air_r3lp_hdr_push(ks, p: int, blks: list[Any], pc, def_m, vt, nn_m, l1, wl):
    if (ks is None):
        return wl
    else:
        k = head(ks)
        nn1 = xa_air_r3lp_nn_edge(p, k, blks, pc, def_m, vt, nn_m, l1)
        return xa_air_r3lp_hdr_push(tail(ks), p, blks, pc, def_m, vt, nn_m, l1, cons(cons(k, nn1), wl))

def xa_air_r3lp_fn_hdr_safe_p_ex(fn, blks: list[Any], nb: int, lp_m, l1):
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    pri = xa_air_opt_blks_pri(blks, bi)
    rpo = nth(1, pri)
    idom = nth(2, pri)
    if (not al_num_eq(xa_list_len(rpo), nb)):
        return None
    else:
        pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
        kids = xa_air_r3ic_build_kids(1, nb, idom, {})
        def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
        m8_m = xa_air_r6_r3lp_collect_m8(blks, nb, def_m, vt)
        return xa_air_r3lp_hdr_dfs([cons(0, {})], blks, nb, kids, idom, pc, def_m, lp_m, vt, l1, m8_m)

# local
def xa_air_r3lp_fn_hdr_safe_p(fn, blks: list[Any], nb: int, lp_m):
    return xa_air_r3lp_fn_hdr_safe_p_ex(fn, blks, nb, lp_m, None)

# Seed `eqm` with `p0nm` + dsts of direct calls to `lp-m` functions whose arg 0 is in `eqm`, plus phis of `eqm`.
# local
def xa_air_r3lp_eq_calls(blks: list[Any], b: int, nb: int, lp_m, eqm, chg):
    if (b >= nb):
        return cons(eqm, chg)
    else:
        r = xa_air_r3lp_eq_cis(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), lp_m, eqm, chg)
        return xa_air_r3lp_eq_calls(blks, al_wrap((b + 1)), nb, lp_m, head(r), tail(r))

# local
def xa_air_r3lp_eq_cis(iv: list[Any], i: int, n: int, lp_m, eqm, chg):
    if (i >= n):
        return cons(eqm, chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (
            xa_air_v_param_name(head(ds))
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(ds) and
                (tail(ds) is None) and
                (xa_list_len(as_) >= 2) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(as_))) in lp_m) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, as_)) in eqm))
            else None
        )
        if ((dnm is None) or (dnm in eqm)):
            return xa_air_r3lp_eq_cis(iv, al_wrap((i + 1)), n, lp_m, eqm, chg)
        else:
            return xa_air_r3lp_eq_cis(iv, al_wrap((i + 1)), n, lp_m, map_put(eqm, dnm, True), True)

# local
def xa_air_r3lp_eq_fix(blks, nb: int, lp_m, ks, pm, eqm, rem: int):
    if (rem <= 0):
        return eqm
    else:
        r1 = xa_air_r3lp_eq_calls(blks, 0, nb, lp_m, eqm, None)
        r2 = xa_air_r3lp_eq_step(ks, pm, head(r1), tail(r1))
        if al_truthy(tail(r2)):
            return xa_air_r3lp_eq_fix(blks, nb, lp_m, ks, pm, head(r2), al_wrap((rem - 1)))
        else:
            return head(r2)

# True when every `ret` returns a value in `eqm` and every `tailcall` targets `self-nm` or a callee in `lp-m` with arg 0 in `eqm`.
# local
def xa_air_r3lp_blks_ret0_p(blocks: list[Any], b: int, nb: int, self_nm, lp_m, eqm):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if al_equal(top, "ret"):
            as_ = xa_air_term_args(tm)
            if (pairp(as_) and
                (tail(as_) is None) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                (xa_air_v_op_arg1(head(as_)) in eqm)):
                return xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)
            else:
                return None
        elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
            as_ = xa_air_term_args(tm)
            if ((xa_list_len(as_) >= 2) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                al_truthy((
                    lambda cnm:
                        (al_equal(cnm, self_nm) or al_bool((cnm in lp_m)))
                )(str(xa_air_v_op_arg1(head(as_))))) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (xa_air_v_op_arg1(nth(1, as_)) in eqm)):
                return xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)
            else:
                return None
        elif (al_equal(top, "tailcall.ind") or al_equal(top, "tailcall.rt")):
            return None
        else:
            return xa_air_r3lp_blks_ret0_p(blocks, al_wrap((b + 1)), nb, self_nm, lp_m, eqm)

# local
def xa_air_r3lp_collect_step(fns, ptw_m, bad_m, lp_m, chg):
    if (fns is None):
        return cons(lp_m, chg)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        ps0 = (xa_air_blk_params(blks[0]) if (nb >= 1) else None)
        p0nm = (xa_air_v_param_name(head(ps0)) if pairp(ps0) else None)
        vis_ok = (
            (
                (
                    True
                    if (nm in ptw_m)
                    else al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world"))
                )
                if (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))
                else None
            )
            if (not (nm in bad_m))
            else None
        )
        ok0 = (
            (
                (
                    (xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m) if (not (p0nm is None)) else None)
                    if al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)
                    else None
                )
                if (not (nm in lp_m))
                else None
            )
            if al_truthy(vis_ok)
            else None
        )
        pm = (xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {}) if al_truthy(ok0) else None)
        eqm = (
            xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put({}, p0nm, True), 8)
            if al_truthy(ok0)
            else None
        )
        p0_eds = (
            xa_air_uiv_in_edges(blks, 0, nb, str(xa_air_blk_name(blks[0])), 0, None)
            if al_truthy(ok0)
            else None
        )
        b0_ok = (True if (p0_eds is None) else xa_air_r3lp_eds_in_eqm_p(p0_eds, eqm))
        ok = (
            (xa_air_r3lp_blks_ret0_p(blks, 0, nb, nm, lp_m, eqm) if al_truthy(b0_ok) else None)
            if al_truthy(ok0)
            else None
        )
        return xa_air_r3lp_collect_step(tail(fns), ptw_m, bad_m, (map_put(lp_m, nm, True) if al_truthy(ok) else lp_m), (chg if al_truthy(chg) else ok))

# local
def xa_air_r3lp_collect(fns, ptw_m, bad_m, lp_m, rem: int):
    if (rem <= 0):
        return lp_m
    else:
        r = xa_air_r3lp_collect_step(fns, ptw_m, bad_m, lp_m, None)
        if al_truthy(tail(r)):
            return xa_air_r3lp_collect(fns, ptw_m, bad_m, head(r), al_wrap((rem - 1)))
        else:
            return head(r)

# local
def xa_air_r3lp_len_fact(fs):
    if (fs is None):
        return None
    elif (pairp(head(fs)) and al_equal(str(head(head(fs))), "len-is")):
        return head(fs)
    else:
        return xa_air_r3lp_len_fact(tail(fs))

# local
def xa_air_r3lp_add_facts(vs, fs):
    if (vs is None):
        return fs
    else:
        v = head(vs)
        vfs = xa_air_v_param_facts(v)
        lf = (xa_air_r3lp_len_fact(vfs) if al_truthy(xa_air_dp_vec_kind_p(vfs)) else None)
        return xa_air_r3lp_add_facts(tail(vs), (fs if (lf is None) else map_put(fs, xa_air_v_param_name(v), lf)))

# local
def xa_air_r3lp_init_blks(blks: list[Any], b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blks, b)
        a1 = xa_air_r3lp_add_facts(xa_air_blk_params(blk), acc)
        return xa_air_r3lp_init_blks(blks, al_wrap((b + 1)), nb, xa_air_r3lp_init_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), a1))

# local
def xa_air_r3lp_init_is(iv: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        ifs = xa_air_inst_facts(ins)
        lf = (xa_air_r3lp_len_fact(ifs) if al_truthy(xa_air_dp_vec_kind_p(ifs)) else None)
        return xa_air_r3lp_init_is(iv, al_wrap((i + 1)), n, (
            map_put(acc, xa_air_v_param_name(head(ds)), lf)
            if (pairp(ds) and (tail(ds) is None) and (not (lf is None)))
            else acc
        ))

# local
def xa_air_r3lp_edge_len(vs, lmap, pn, cur):
    if (vs is None):
        return cur
    elif al_equal(head(vs), pn):
        return xa_air_r3lp_edge_len(tail(vs), lmap, pn, cur)
    else:
        lf = lmap.get(head(vs))
        if (lf is None):
            return None
        elif (cur is None):
            return xa_air_r3lp_edge_len(tail(vs), lmap, pn, lf)
        elif al_equal(cur, lf):
            return xa_air_r3lp_edge_len(tail(vs), lmap, pn, cur)
        else:
            return None

# local
def xa_air_r3lp_prop_calls(blks: list[Any], b: int, nb: int, lp_m, lmap, chg):
    if (b >= nb):
        return cons(lmap, chg)
    else:
        r = xa_air_r3lp_prop_cis(xa_air_blk_insts(al_vec_ref(blks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blks, b))), lp_m, lmap, chg)
        return xa_air_r3lp_prop_calls(blks, al_wrap((b + 1)), nb, lp_m, head(r), tail(r))

# local
def xa_air_r3lp_prop_cis(iv: list[Any], i: int, n: int, lp_m, lmap, chg):
    if (i >= n):
        return cons(lmap, chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (
            xa_air_v_param_name(head(ds))
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(ds) and
                (tail(ds) is None) and
                (xa_list_len(as_) >= 2) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
                (str(xa_air_v_op_arg1(head(as_))) in lp_m) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            else None
        )
        lf = (
            lmap.get(xa_air_v_op_arg1(nth(1, as_)))
            if ((not (dnm is None)) and (not (dnm in lmap)))
            else None
        )
        if (lf is None):
            return xa_air_r3lp_prop_cis(iv, al_wrap((i + 1)), n, lp_m, lmap, chg)
        else:
            return xa_air_r3lp_prop_cis(iv, al_wrap((i + 1)), n, lp_m, map_put(lmap, dnm, lf), True)

# local
def xa_air_r3lp_prop_ps(ks, pm, lmap, chg):
    if (ks is None):
        return cons(lmap, chg)
    else:
        k = head(ks)
        vs = pm.get(k)
        if ((k in lmap) or al_eq(vs, sym("bad")) or (vs is None)):
            return xa_air_r3lp_prop_ps(tail(ks), pm, lmap, chg)
        else:
            lf = xa_air_r3lp_edge_len(vs, lmap, k, None)
            if (lf is None):
                return xa_air_r3lp_prop_ps(tail(ks), pm, lmap, chg)
            else:
                return xa_air_r3lp_prop_ps(tail(ks), pm, map_put(lmap, k, lf), True)

# Mark every parameter in `ps` as `'bad` in `pm` so intraprocedural CFG-edge propagation never stamps them.
# local
def xa_air_r3lp_mark_ps_bad(ps, pm):
    if (ps is None):
        return pm
    else:
        return xa_air_r3lp_mark_ps_bad(tail(ps), map_put(pm, xa_air_v_param_name(head(ps)), sym("bad")))

# Exclude block-0 entry parameters (which receive caller arguments) and `handler` parameters from phi fact inference.
# local
def xa_air_r3lp_mask_unsafe_pm(blks: list[Any], b: int, nb: int, pm):
    if (b >= nb):
        return pm
    else:
        blk = al_vec_ref(blks, b)
        pm1 = (
            xa_air_r3lp_mark_ps_bad(xa_air_blk_params(blk), pm)
            if (al_num_eq(b, 0) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))
            else pm
        )
        return xa_air_r3lp_mask_unsafe_pm(blks, al_wrap((b + 1)), nb, pm1)

# Bounded fixpoint loop propagating `(len-is K)` / `(kind K)` across `lp-m` call sites and non-entry CFG phis.
# local
def xa_air_r3lp_fix_loop(blks, nb: int, lp_m, pm, ks, lmap, rem: int):
    if (rem <= 0):
        return lmap
    else:
        r1 = xa_air_r3lp_prop_calls(blks, 0, nb, lp_m, lmap, None)
        r2 = xa_air_r3lp_prop_ps(ks, pm, head(r1), tail(r1))
        if al_truthy(tail(r2)):
            return xa_air_r3lp_fix_loop(blks, nb, lp_m, pm, ks, head(r2), al_wrap((rem - 1)))
        else:
            return head(r2)

# Run bounded intraprocedural fact fixpoint after masking entry and handler parameters in `pm`.
# local
def xa_air_r3lp_fix(blks, nb: int, lp_m, pm, ks, lmap, rem: int):
    return xa_air_r3lp_fix_loop(blks, nb, lp_m, xa_air_r3lp_mask_unsafe_pm(blks, 0, nb, pm), ks, lmap, rem)

# local
def xa_air_r3lp_rw_ps(ps, lmap, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        lf = lmap.get(pn)
        if ((lf is None) or (not (xa_air_r3lp_len_fact(xa_air_v_param_facts(p)) is None))):
            return xa_air_r3lp_rw_ps(tail(ps), lmap, cons(p, acc), chg)
        else:
            return xa_air_r3lp_rw_ps(tail(ps), lmap, cons([pn, xa_air_v_param_type(p), cons(lf, xa_air_v_param_facts(p))], acc), True)

# local
def xa_air_r3lp_rw_is(iv: list[Any], i: int, n: int, lmap, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        is_ll = (
            al_equal(op, "l.load") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 3)) and
                        (
                            al_bool((xa_air_inst_attrs(ins) is None)) and
                            (
                                al_bool((xa_air_inst_facts(ins) is None)) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                                    (
                                        al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64") and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                                            (
                                                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                                                al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)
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
        llf = (lmap.get(xa_air_v_op_arg1(nth(1, as_))) if al_truthy(is_ll) else None)
        llk = (
            head(tail(llf))
            if (pairp(llf) and pairp(tail(llf)) and al_truthy(xa_air_s3_fixnum_p(head(tail(llf)))))
            else None
        )
        if (not (llk is None)):
            return xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("imm-i"), llk], [sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ), True)
        else:
            dnm = (
                xa_air_v_param_name(head(ds))
                if (pairp(ds) and (tail(ds) is None) and (xa_air_r3lp_len_fact(xa_air_inst_facts(ins)) is None))
                else None
            )
            lf = (None if (dnm is None) else lmap.get(dnm))
            if (lf is None):
                return xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(ins, acc), chg)
            else:
                return xa_air_r3lp_rw_is(iv, al_wrap((i + 1)), n, lmap, cons(
                    xa_air_mk_inst(
                        ds,
                        xa_air_inst_op(ins),
                        as_,
                        cons(lf, xa_air_inst_facts(ins)),
                        xa_air_inst_src(ins),
                        xa_air_inst_attrs(ins)
                    ),
                    acc
                ), True)

# local
def xa_air_r3lp_rw_fn(fn, lp_m):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        l0 = xa_air_r3lp_init_blks(blks, 0, nb, {})
        if (al_num_eq(al_len(l0), 0) or (not al_truthy(xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m)))):
            return fn
        else:
            pm = xa_air_r3lp_scan_blks(blks, 0, nb, xa_air_fn_blkidx(fn), {})
            l1 = xa_air_r3lp_fix(blks, nb, lp_m, pm, map_keys(pm), l0, 8)
            r = xa_air_r3lp_rw_blks(blks, 0, nb, l1, None, None)
            if al_truthy(tail(r)):
                return xa_air_opt_l_fn_post_ro(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r))), None)
            else:
                return fn

# local
def xa_air_r3lp_rw_blks(blks: list[Any], b: int, nb: int, lmap, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blks, b)
        rp = (
            cons(xa_air_blk_params(blk), None)
            if al_num_eq(b, 0)
            else xa_air_r3lp_rw_ps(xa_air_blk_params(blk), lmap, None, None)
        )
        ri = xa_air_r3lp_rw_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), lmap, None, None)
        c1 = al_or(tail(rp), lambda: tail(ri))
        nbk = (
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                (head(rp) if al_truthy(tail(rp)) else xa_air_blk_params(blk)),
                head(ri),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(c1)
            else blk
        )
        return xa_air_r3lp_rw_blks(blks, al_wrap((b + 1)), nb, lmap, cons(nbk, acc), (chg if al_truthy(chg) else c1))

# local
def xa_air_r3lp_mark_syms(ops, bad_m):
    if (ops is None):
        return bad_m
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("imm-sym")):
            return xa_air_r3lp_mark_syms(tail(ops), map_put(bad_m, str(xa_air_v_op_arg1(o)), True))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r3lp_mark_syms(xa_append_fast(nth(2, o), tail(ops)), bad_m)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r3lp_mark_syms(cons(nth(2, o), tail(ops)), bad_m)
        else:
            return xa_air_r3lp_mark_syms(tail(ops), bad_m)

# local
def xa_air_r3lp_call_len_add(cnm, as_, self_nm, p0nm, vt, cs_m):
    if ((as_ is None) or (not al_eq(xa_air_v_op_tag(head(as_)), sym("var")))):
        return map_put(cs_m, cnm, sym("bad"))
    else:
        anm = xa_air_v_op_arg1(head(as_))
        if (al_equal(cnm, self_nm) and al_equal(anm, p0nm)):
            return cs_m
        else:
            lf = xa_air_r3lp_len_fact(xa_air_v_val_facts(anm, vt))
            cur = cs_m.get(cnm)
            if (lf is None):
                return map_put(cs_m, cnm, sym("bad"))
            elif al_eq(cur, sym("bad")):
                return cs_m
            elif (cur is None):
                return map_put(cs_m, cnm, lf)
            elif al_equal(cur, lf):
                return cs_m
            else:
                return map_put(cs_m, cnm, sym("bad"))

# local
def xa_air_r3lp_scan_c_is(iv: list[Any], i: int, n: int, self_nm, p0nm, vt, cs_m, bad_m):
    if (i >= n):
        return cons(cs_m, bad_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        is_c = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
        )
        cs1 = (
            xa_air_r3lp_call_len_add(str(xa_air_v_op_arg1(head(as_))), tail(as_), self_nm, p0nm, vt, cs_m)
            if al_truthy(is_c)
            else cs_m
        )
        bm1 = xa_air_r3lp_mark_syms((tail(as_) if al_truthy(is_c) else as_), bad_m)
        return xa_air_r3lp_scan_c_is(iv, al_wrap((i + 1)), n, self_nm, p0nm, vt, cs1, bm1)

# local
def xa_air_r3lp_scan_c_blks(blks: list[Any], b: int, nb: int, self_nm, p0nm, vt, cs_m, bad_m):
    if (b >= nb):
        return cons(cs_m, bad_m)
    else:
        blk = al_vec_ref(blks, b)
        r = xa_air_r3lp_scan_c_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), self_nm, p0nm, vt, cs_m, bad_m)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        is_tc = (
            (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            (pairp(tas) and al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")))
        )
        cs1 = (
            xa_air_r3lp_call_len_add(str(xa_air_v_op_arg1(head(tas))), tail(tas), self_nm, p0nm, vt, head(r))
            if al_truthy(is_tc)
            else head(r)
        )
        bm1 = xa_air_r3lp_mark_syms((tail(tas) if al_truthy(is_tc) else tas), tail(r))
        return xa_air_r3lp_scan_c_blks(blks, al_wrap((b + 1)), nb, self_nm, p0nm, vt, cs1, bm1)

# local
def xa_air_r3lp_scan_c_fns(fns, cs_m, bad_m):
    if (fns is None):
        return cons(cs_m, bad_m)
    else:
        fn = head(fns)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        ps0 = (xa_air_blk_params(blks[0]) if (nb >= 1) else None)
        p0nm = (xa_air_v_param_name(head(ps0)) if pairp(ps0) else "")
        r = xa_air_r3lp_scan_c_blks(blks, 0, nb, xa_air_fn_name(fn), p0nm, xa_air_fn_valtbl(fn), cs_m, bad_m)
        return xa_air_r3lp_scan_c_fns(tail(fns), head(r), tail(r))

# Verify every internal back-edge targeting `b0` passes a value proven equivalent in length to `p0nm` (in `eqm`).
# local
def xa_air_r3lp_b0_in_ok_p(fn, blks: list[Any], nb: int, bi, b0nm, p0nm, lp_m):
    eds = xa_air_uiv_in_edges(blks, 0, nb, b0nm, 0, None)
    if (eds is None):
        return True
    elif (not al_truthy(xa_air_r3lp_fn_hdr_safe_p(fn, blks, nb, lp_m))):
        return None
    else:
        pm = xa_air_r3lp_scan_blks(blks, 0, nb, bi, {})
        eqm = xa_air_r3lp_eq_fix(blks, nb, lp_m, map_keys(pm), pm, map_put({}, p0nm, True), 8)
        return xa_air_r3lp_eds_in_eqm_p(eds, eqm)

# local
def xa_air_r3lp_eds_in_eqm_p(eds, eqm):
    if (eds is None):
        return True
    else:
        o = tail(head(eds))
        if (al_eq(xa_air_v_op_tag(o), sym("var")) and (xa_air_v_op_arg1(o) in eqm)):
            return xa_air_r3lp_eds_in_eqm_p(tail(eds), eqm)
        else:
            return None

# local
def xa_air_r3lp_add_p0_fns(fns, ptw_m, cs_m, bad_m, lp_m, acc, chg):
    if (fns is None):
        return cons((reverse(acc) if al_truthy(chg) else None), chg)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        lf = cs_m.get(nm)
        ps0 = (xa_air_blk_params(blks[0]) if (nb >= 1) else None)
        ok = (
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
                                                    xa_air_r3lp_b0_in_ok_p(fn, blks, nb, xa_air_fn_blkidx(fn), str(xa_air_blk_name(blks[0])), xa_air_v_param_name(head(ps0)), lp_m)
                                                    if (xa_air_r3lp_len_fact(xa_air_v_param_facts(head(ps0))) is None)
                                                    else None
                                                )
                                                if al_truthy(xa_air_dp_vec_kind_p(xa_air_v_param_facts(head(ps0))))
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
                                if pairp(ps0)
                                else None
                            )
                            if al_truthy(xa_air_opt_loop_enabled_p(fn))
                            else None
                        )
                        if al_truthy((
                            True
                            if (nm in ptw_m)
                            else al_or(xa_air_v_has_attr_p(at, "mod-local"), lambda: xa_air_v_has_attr_p(at, "closed-world"))
                        ))
                        else None
                    )
                    if (not (nm in bad_m))
                    else None
                )
                if (not al_eq(lf, sym("bad")))
                else None
            )
            if (not (lf is None))
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_r3lp_add_p0_fns(tail(fns), ptw_m, cs_m, bad_m, lp_m, cons(fn, acc), chg)
        else:
            b0 = blks[0]
            p0 = head(ps0)
            np0 = [xa_air_v_param_name(p0), xa_air_v_param_type(p0), cons(lf, xa_air_v_param_facts(p0))]
            nps0 = cons(np0, tail(ps0))
            nb0 = xa_air_mk_blk(
                0,
                xa_air_blk_name(b0),
                nps0,
                xa_air_blk_insts(b0),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
            nblks = xa_air_r2_apply_edits(blks, 0, nb, map_put({}, 0, nb0), None)
            fn1 = xa_air_mk_fn(
                nm,
                nps0,
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                nblks,
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                at
            )
            nfn = xa_air_opt_l_fn_post_ro(xa_air_opt_rebuild_fn(fn1, nblks), None)
            return xa_air_r3lp_add_p0_fns(tail(fns), ptw_m, cs_m, bad_m, lp_m, cons(nfn, acc), True)

# local
def xa_air_r3lp_rounds(fns, ptw_m, lp_m, dref, rem: int):
    if (rem <= 0):
        return fns
    else:
        sc = xa_air_r3lp_scan_c_fns(fns, {}, dref)
        r1 = xa_air_r3lp_add_p0_fns(fns, ptw_m, head(sc), tail(sc), lp_m, None, None)
        f1 = (head(r1) if al_truthy(tail(r1)) else fns)
        r2 = (cons(f1, None) if al_num_eq(al_len(lp_m), 0) else xa_air_r3lp_map_fns(f1, lp_m, None, None))
        if ((not al_truthy(tail(r1))) and (not al_truthy(tail(r2)))):
            return f1
        else:
            return xa_air_r3lp_rounds((head(r2) if al_truthy(tail(r2)) else f1), ptw_m, lp_m, dref, al_wrap((rem - 1)))

def xa_air_opt_r3_prop_len_ret_fns_data(fns, mod_data):
    dref = ({} if (mod_data is None) else xa_air_ipa2_scan_data(mod_data, {}))
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    bad0 = tail(xa_air_r3lp_scan_c_fns(fns, {}, dref))
    return xa_air_r3lp_rounds(fns, ptw_m, xa_air_r3lp_collect(fns, ptw_m, bad0, {}, 6), dref, 6)

def xa_air_opt_r3_prop_len_ret_fns(fns):
    return xa_air_opt_r3_prop_len_ret_fns_data(fns, None)

# local
def xa_air_r3lp_map_fns(fns, lp_m, acc, chg):
    if (fns is None):
        return cons((reverse(acc) if al_truthy(chg) else None), chg)
    else:
        f0 = head(fns)
        f1 = xa_air_r3lp_rw_fn(f0, lp_m)
        return xa_air_r3lp_map_fns(tail(fns), lp_m, cons(f1, acc), (chg if al_truthy(chg) else al_bool((not al_eq(f1, f0)))))

# R3-W5C: Intra-block & dominating redundant `l.storex` elimination: when `(l.storex (type i32) base idx 4 off v)`
# stores back the exact `i32` value already loaded from `(base, idx, 4, off)` with zero intervening aliasing writes,
# drop the no-op store (e.g. `Bounce` `x`-only bounce storing unchanged `yv` back to `b[idx+3]`).
# Uses injective length-prefixed keys `(len(base):base:len(idx):idx:off)` and stores `(list base idx off dnm)`.
# local
def xa_air_r3ds_key(base, idx, off: int):
    return (str(al_len(base)) + ":" + base + ":" + str(al_len(idx)) + ":" + idx + ":" + str(off))

# Retain ONLY entries with the EXACT same SSA `base` AND EXACT same SSA `idx` AND disjoint offset (`|e.off - off| >= 4`);
# ALL entries with any different SSA base, any different SSA index, or overlapping offset are conservatively dropped!
# local
def xa_air_r3ds_kill_base(lm, base, idx, off: int, same_idx_p):
    if (not al_truthy(same_idx_p)):
        return {}
    else:
        return xa_air_r3ds_kill_k(map_keys(lm), lm, base, idx, off, {})

# local
def xa_air_r3ds_kill_k(ks, lm, base, idx, off: int, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        e = lm.get(k)
        keep = (
            al_equal(nth(0, e), base) and
            (
                al_equal(nth(1, e), idx) and
                (al_bool((al_wrap((nth(2, e) - off)) >= 4)) or al_bool((al_wrap((off - nth(2, e))) >= 4)))
            )
        )
        return xa_air_r3ds_kill_k(tail(ks), lm, base, idx, off, (map_put(acc, k, e) if al_truthy(keep) else acc))

# local
def xa_air_r3ds_pure_op_p(op):
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.loadx") or
            (
                al_equal(op, "l.val.bits") or
                (
                    al_equal(op, "l.fix.word") or
                    (
                        al_equal(op, "l.add") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "l.mul") or
                                (
                                    al_equal(op, "l.sar") or
                                    (
                                        al_equal(op, "l.shl") or
                                        (
                                            al_equal(op, "l.sext") or
                                            (
                                                al_equal(op, "l.zext") or
                                                (
                                                    al_equal(op, "l.trunc") or
                                                    (
                                                        al_equal(op, "l.and") or
                                                        (
                                                            al_equal(op, "l.or") or
                                                            (
                                                                al_equal(op, "l.xor") or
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
                                                                                                    (al_equal(op, "l.uge") or (al_equal(op, "l.select") or al_equal(op, "h.const")))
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
def xa_air_r3ds_scan_is(iv: list[Any], i: int, n: int, lm, sx_m, tr_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_param_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if (al_equal(op, "l.loadx") and
            (not (dnm is None)) and
            al_num_eq(xa_list_len(as_), 5) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
            b = xa_air_v_op_arg1(nth(1, as_))
            idx = xa_air_v_op_arg1(nth(2, as_))
            off = xa_air_v_op_arg1(nth(4, as_))
            k = xa_air_r3ds_key(b, idx, off)
            return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, map_put(lm, k, [b, idx, off, dnm]), sx_m, tr_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.sext") and
            (not (dnm is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, map_put(sx_m, dnm, xa_air_v_op_arg1(nth(1, as_))), tr_m, cons(ins, acc), chg)
        elif (al_equal(op, "l.trunc") and
            (not (dnm is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            src = xa_air_v_op_arg1(nth(1, as_))
            orig = sx_m.get(src)
            return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, (tr_m if (orig is None) else map_put(tr_m, dnm, orig)), cons(ins, acc), chg)
        elif (al_equal(op, "l.storex") and
            al_num_eq(xa_list_len(as_), 6) and
            (xa_air_inst_attrs(ins) is None) and
            (xa_air_inst_facts(ins) is None) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_)))) and
            al_eq(xa_air_v_op_tag(nth(5, as_)), sym("var"))):
            b = xa_air_v_op_arg1(nth(1, as_))
            idx = xa_air_v_op_arg1(nth(2, as_))
            off = xa_air_v_op_arg1(nth(4, as_))
            v = xa_air_v_op_arg1(nth(5, as_))
            orig = (lambda t0: (v if (t0 is None) else t0))(tr_m.get(v))
            e = lm.get(xa_air_r3ds_key(b, idx, off))
            if ((not (e is None)) and al_equal(nth(3, e), orig)):
                return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m, acc, True)
            else:
                return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, xa_air_r3ds_kill_base(lm, b, idx, off, True), sx_m, tr_m, cons(ins, acc), chg)
        elif al_truthy(xa_air_r3ds_pure_op_p(op)):
            return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m, cons(ins, acc), chg)
        else:
            return xa_air_r3ds_scan_is(iv, al_wrap((i + 1)), n, {}, sx_m, tr_m, cons(ins, acc), chg)

# local
def xa_air_r3ds_dom_chain(b: int, idom, pred_cnt, rem: int, acc):
    p = idom.get(b)
    if ((rem <= 0) or (p is None) or (p < 0) or al_num_eq(p, b)):
        return acc
    else:
        a1 = cons(p, acc)
        if al_equal(pred_cnt.get(p), 1):
            return xa_air_r3ds_dom_chain(p, idom, pred_cnt, al_wrap((rem - 1)), a1)
        else:
            return a1

# local
def xa_air_r3ds_dom_fold(ps, blks: list[Any], lm, sx_m, tr_m):
    if (ps is None):
        return [lm, sx_m, tr_m]
    else:
        piv = xa_air_blk_insts(al_vec_ref(blks, head(ps)))
        st = xa_air_r3ds_collect_blk(piv, 0, al_len(piv), lm, sx_m, tr_m)
        return xa_air_r3ds_dom_fold(tail(ps), blks, nth(0, st), nth(1, st), nth(2, st))

# local
def xa_air_r3ds_dom_in(blks: list[Any], b: int, idom, pred_cnt):
    return xa_air_r3ds_dom_fold(xa_air_r3ds_dom_chain(b, idom, pred_cnt, 4, None), blks, {}, {}, {})

# local
def xa_air_r3ds_collect_blk(iv: list[Any], i: int, n: int, lm, sx_m, tr_m):
    if (i >= n):
        return [lm, sx_m, tr_m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_param_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if (al_equal(op, "l.loadx") and
            (not (dnm is None)) and
            al_num_eq(xa_list_len(as_), 5) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(3, as_)), 4) and
            al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(4, as_))))):
            b = xa_air_v_op_arg1(nth(1, as_))
            idx = xa_air_v_op_arg1(nth(2, as_))
            off = xa_air_v_op_arg1(nth(4, as_))
            k = xa_air_r3ds_key(b, idx, off)
            return xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, map_put(lm, k, [b, idx, off, dnm]), sx_m, tr_m)
        elif (al_equal(op, "l.sext") and
            (not (dnm is None)) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            return xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, lm, map_put(sx_m, dnm, xa_air_v_op_arg1(nth(1, as_))), tr_m)
        elif al_truthy(xa_air_r3ds_pure_op_p(op)):
            return xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, lm, sx_m, tr_m)
        else:
            return xa_air_r3ds_collect_blk(iv, al_wrap((i + 1)), n, {}, sx_m, tr_m)

# local
def xa_air_r3ds_blks(blks: list[Any], b: int, nb: int, idom, pred_cnt, acc, chg):
    if (b >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blks), chg)
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        st = (
            xa_air_r3ds_dom_in(blks, b, idom, pred_cnt)
            if ((b > 0) and al_equal(pred_cnt.get(b), 1))
            else [{}, {}, {}]
        )
        r = xa_air_r3ds_scan_is(iv, 0, al_len(iv), nth(0, st), nth(1, st), nth(2, st), None, None)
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
        return xa_air_r3ds_blks(blks, al_wrap((b + 1)), nb, idom, pred_cnt, cons(nbk, acc), (chg if al_truthy(chg) else tail(r)))

def xa_air_opt_r3_dead_storex_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 2) or
        (nb > 128) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
        idom = nth(2, xa_air_opt_blks_pri(blks, bi))
        r = xa_air_r3ds_blks(blks, 0, nb, idom, pc, None, None)
        if al_truthy(tail(r)):
            return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))
        else:
            return fn

# R3-W5D: Dominator-tree exact `i32`-range closure (`[-2^31, 2^31-1]`): folds `l.ge x -2^31`, `l.le x 2^31-1`,
# `l.lt x -2^31`, `l.gt x 2^31-1` for sign-extended `i32`/`i16`/`i8`, zero-extended `i16`/`i8`/`b1`, `l.sar`,
# bitwise `l.and`/`l.or`/`l.xor` of `i32` operands, and `l.select` of `i32` operands (eliminates ~180 overflow checks in Richards!).
# local
def xa_air_r3ic_op_ok_p(op, i32m):
    t0 = xa_air_v_op_tag(op)
    if al_eq(t0, sym("var")):
        return al_bool((xa_air_v_op_arg1(op) in i32m))
    elif al_eq(t0, sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        return (
            (al_bool((k >= -2147483648)) and al_bool((k <= 2147483647)))
            if al_truthy(xa_air_s3_fixnum_p(k))
            else None
        )
    else:
        return None

# local
def xa_air_r3ic_dst_ok_p(op, as_, vt, i32m):
    if (al_equal(op, "l.sext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        st = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        return (al_equal(st, "i32") or (al_equal(st, "i16") or al_equal(st, "i8")))
    elif (al_equal(op, "l.zext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        st = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        return (al_equal(st, "i16") or (al_equal(st, "i8") or al_equal(st, "b1")))
    elif (al_equal(op, "l.sar") and
        al_num_eq(xa_list_len(as_), 2) and
        al_truthy(xa_air_r3ic_op_ok_p(nth(0, as_), i32m)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
        (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
        (xa_air_v_op_arg1(nth(1, as_)) <= 63)):
        return True
    elif ((al_equal(op, "l.or") or al_equal(op, "l.and") or al_equal(op, "l.xor")) and
        al_num_eq(xa_list_len(as_), 2)):
        return (
            xa_air_r3ic_op_ok_p(nth(1, as_), i32m)
            if al_truthy(xa_air_r3ic_op_ok_p(nth(0, as_), i32m))
            else None
        )
    elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(as_), 3)):
        return (
            xa_air_r3ic_op_ok_p(nth(2, as_), i32m)
            if al_truthy(xa_air_r3ic_op_ok_p(nth(1, as_), i32m))
            else None
        )
    else:
        return None

# local
def xa_air_r3ic_fold_cmp(op, as_, i32m):
    if (al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
        (xa_air_v_op_arg1(nth(0, as_)) in i32m) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
        k = xa_air_v_op_arg1(nth(1, as_))
        if (al_equal(op, "l.ge") and (k <= -2147483648)):
            return 1
        elif (al_equal(op, "l.le") and (k >= 2147483647)):
            return 1
        elif (al_equal(op, "l.lt") and (k <= -2147483648)):
            return 0
        elif (al_equal(op, "l.gt") and (k >= 2147483647)):
            return 0
        else:
            return -1
    else:
        return -1

# local
def xa_air_r3ic_insts(iv: list[Any], i: int, n: int, i32m, vt, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg, i32m]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dnm = (xa_air_v_param_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        i32m1 = (
            map_put(i32m, dnm, True)
            if ((not (dnm is None)) and al_truthy(xa_air_r3ic_dst_ok_p(op, as_, vt, i32m)))
            else i32m
        )
        fv = (
            xa_air_r3ic_fold_cmp(op, as_, i32m1)
            if (pairp(ds) and (tail(ds) is None) and (xa_air_inst_facts(ins) is None))
            else -1
        )
        if (fv >= 0):
            ni = xa_air_mk_inst(
                ds,
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), (0 if al_num_eq(fv, 1) else 1)]],
                None,
                xa_air_inst_src(ins),
                None
            )
            return xa_air_r3ic_insts(iv, al_wrap((i + 1)), n, i32m1, vt, cons(ni, acc), True)
        else:
            return xa_air_r3ic_insts(iv, al_wrap((i + 1)), n, i32m1, vt, cons(ins, acc), chg)

# local
def xa_air_r3ic_build_kids(b: int, nb: int, idom, acc):
    if (b >= nb):
        return acc
    else:
        p = idom.get(b)
        return xa_air_r3ic_build_kids(al_wrap((b + 1)), nb, idom, (map_put(acc, p, cons(b, acc.get(p))) if ((not (p is None)) and (not al_num_eq(p, b))) else acc))

# local
def xa_air_r3ic_push(ks, i32m, wl):
    if (ks is None):
        return wl
    else:
        return xa_air_r3ic_push(tail(ks), i32m, cons(cons(head(ks), i32m), wl))

# local
def xa_air_r3ic_dfs(wl, blks: list[Any], kids, vt, edits, chg):
    if (wl is None):
        return cons(edits, chg)
    else:
        e = head(wl)
        b = head(e)
        i32m0 = tail(e)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r3ic_insts(iv, 0, al_len(iv), i32m0, vt, None, None)
        chg1 = (chg if al_truthy(chg) else nth(1, r))
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(nth(1, r))
            else edits
        )
        return xa_air_r3ic_dfs(xa_air_r3ic_push(kids.get(b), nth(2, r), tail(wl)), blks, kids, vt, ed1, chg1)

def xa_air_opt_r3_fold_i32_cmp_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 2)):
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
            kids = xa_air_r3ic_build_kids(1, nb, idom, {})
            r = xa_air_r3ic_dfs([cons(0, {})], blks, kids, vt, {}, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_r2_apply_edits(blks, 0, nb, head(r), None)))

# R3-W5E: Predecessor-Store -> Merge-Block-Load Phi Forwarding (partial `jump` fallback, up to 4 rounds).
# When merge block `M` (`pred-cnt >= 2`, non-loop-header, non-handler, non-inst-tgt) starts with
# `(= (d i32) (l.load (type i32) base (i off)))`, every predecessor `P` ending in `(l.store (type i32) base_P (i off) v_P)`
# (zero intervening memory writes) passes `v_P` directly as a new `i32` block param on `M`; any remaining unconditional
# `jump` predecessor `Q` materializes the exact same `l.load` right before `(jump M ...)` (0 speculative loads!).
# local
def xa_air_r3pf_param_idx(ps, nm, idx: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return idx
    else:
        return xa_air_r3pf_param_idx(tail(ps), nm, al_wrap((idx + 1)))

# local
def xa_air_r3pf_find_st(iv: list[Any], i: int, bnm, off: int):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
            al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i32") and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), bnm) and
            al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(2, as_)), off)):
            return nth(3, as_)
        elif al_truthy(xa_air_r3ds_pure_op_p(op)):
            return xa_air_r3pf_find_st(iv, al_wrap((i - 1)), bnm, off)
        else:
            return None

# local
def xa_air_r3pf_edge_base(as_, pidx: int, bnm):
    if (pidx >= 0):
        if ((pidx < xa_list_len(as_)) and al_eq(xa_air_v_op_tag(nth(pidx, as_)), sym("var"))):
            return xa_air_v_op_arg1(nth(pidx, as_))
        else:
            return None
    else:
        return bnm

# local
def xa_air_r3pf_edge_val(blk: list[Any], as_, pidx: int, bnm, off: int, vt):
    eb = xa_air_r3pf_edge_base(as_, pidx, bnm)
    v = (None if (eb is None) else xa_air_r3pf_find_st(blk, al_wrap((al_len(blk) - 1)), eb, off))
    if ((not (v is None)) and
        ((al_eq(xa_air_v_op_tag(v), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(v))) and
                (xa_air_v_op_arg1(v) >= -2147483648) and
                (xa_air_v_op_arg1(v) <= 2147483647)) or
            al_equal(str(xa_air_v_op_type(v, vt)), "i32"))):
        return v
    else:
        return None

# Returns `(cons hits misses)` or `nil` if any predecessor targeting `mnm` cannot safely supply the value.
# local
def xa_air_r3pf_check_preds(blks: list[Any], b: int, nb: int, mbid: int, mnm, pidx: int, bnm, off: int, vt, hits: int, miss: int):
    if (b >= nb):
        if ((hits >= 2) and (hits >= miss)):
            return cons(hits, miss)
        else:
            return None
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_air_r3pf_check_preds(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, vt, hits, miss)
        else:
            r = xa_air_r3pf_check_targs(xa_air_term_args(tm), str(xa_air_term_op(tm)), al_bool(al_num_eq(b, mbid)), mnm, xa_air_blk_insts(blk), pidx, bnm, off, vt, hits, miss)
            if (r is None):
                return None
            else:
                return xa_air_r3pf_check_preds(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, vt, head(r), tail(r))

# local
def xa_air_r3pf_check_targs(tas, top, self_p, mnm, iv: list[Any], pidx: int, bnm, off: int, vt, hits: int, miss: int):
    if (tas is None):
        return cons(hits, miss)
    else:
        o = head(tas)
        tg = xa_air_v_op_tag(o)
        if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), mnm)):
            if al_truthy(self_p):
                return None
            else:
                v = xa_air_r3pf_edge_val(iv, nth(2, o), pidx, bnm, off, vt)
                if (not (v is None)):
                    return xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, al_wrap((hits + 1)), miss)
                elif (al_equal(top, "jump") and (not (xa_air_r3pf_edge_base(nth(2, o), pidx, bnm) is None))):
                    return xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, hits, al_wrap((miss + 1)))
                else:
                    return None
        elif (al_eq(tg, sym("sw-arm")) and
            al_truthy((
                lambda br:
                    (al_eq(xa_air_v_op_tag(br), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(br)), mnm))
            )(nth(2, o)))):
            return None
        else:
            return xa_air_r3pf_check_targs(tail(tas), top, self_p, mnm, iv, pidx, bnm, off, vt, hits, miss)

# local
def xa_air_r3pf_scan(blks: list[Any], b: int, nb: int, pc, it, vt):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        mnm = str(xa_air_blk_name(blk))
        ok0 = (
            al_bool((b > 0)) and
            (
                al_bool(((lambda c: (0 if (c is None) else c))(pc.get(b)) >= 2)) and
                (
                    al_bool((not (mnm in it))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "loop-header")))) and
                        (al_bool((not al_truthy(xa_air_v_has_attr_p(at, "handler")))) and al_bool((al_len(iv) >= 1)))
                    )
                )
            )
        )
        if (not al_truthy(ok0)):
            return xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)
        else:
            ins0 = iv[0]
            op = str(xa_air_inst_op(ins0))
            as_ = xa_air_inst_args(ins0)
            ds = xa_air_inst_dsts(ins0)
            ok1 = (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_)))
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
                                    if (xa_air_inst_facts(ins0) is None)
                                    else None
                                )
                                if (xa_air_inst_attrs(ins0) is None)
                                else None
                            )
                            if al_num_eq(xa_list_len(as_), 3)
                            else None
                        )
                        if (tail(ds) is None)
                        else None
                    )
                    if pairp(ds)
                    else None
                )
                if al_equal(op, "l.load")
                else None
            )
            if (not al_truthy(ok1)):
                return xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)
            else:
                bnm = xa_air_v_op_arg1(nth(1, as_))
                off = xa_air_v_op_arg1(nth(2, as_))
                pidx = xa_air_r3pf_param_idx(xa_air_blk_params(blk), bnm, 0)
                if (not (xa_air_r3pf_check_preds(blks, 0, nb, b, mnm, pidx, bnm, off, vt, 0, 0) is None)):
                    return [b, mnm, pidx, bnm, off, head(ds), xa_air_inst_src(ins0)]
                else:
                    return xa_air_r3pf_scan(blks, al_wrap((b + 1)), nb, pc, it, vt)

# local
def xa_air_r3pf_rw_targs(tas, mnm, iv: list[Any], pidx: int, bnm, off: int, vt, lsrc, b: int, acc, chg, extra):
    if (tas is None):
        return [reverse(acc), chg, extra]
    else:
        o = head(tas)
        if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), mnm)):
            v = xa_air_r3pf_edge_val(iv, nth(2, o), pidx, bnm, off, vt)
            if (not (v is None)):
                return xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons([sym("blk-ref"), xa_air_v_op_arg1(o), xa_append_fast(nth(2, o), [v])], acc), True, extra)
            else:
                eb = xa_air_r3pf_edge_base(nth(2, o), pidx, bnm)
                ldn = xa_air_r3ul_pick_vnm(("_pf" + str(b) + "_"), vt, 1)
                ldi = xa_air_mk_inst(
                    [[ldn, "i32"]],
                    "l.load",
                    [[sym("imm-type"), "i32"], [sym("var"), eb], [sym("imm-i"), off]],
                    None,
                    lsrc,
                    None
                )
                return xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons([sym("blk-ref"), xa_air_v_op_arg1(o), xa_append_fast(nth(2, o), [[sym("var"), ldn]])], acc), True, cons(ldi, extra))
        else:
            return xa_air_r3pf_rw_targs(tail(tas), mnm, iv, pidx, bnm, off, vt, lsrc, b, cons(o, acc), chg, extra)

# local
def xa_air_r3pf_apply_blks(blks: list[Any], b: int, nb: int, mbid: int, mnm, pidx: int, bnm, off: int, ndst, lsrc, vt, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        rt = (
            [None, None, None]
            if (tm is None)
            else xa_air_r3pf_rw_targs(xa_air_term_args(tm), mnm, iv, pidx, bnm, off, vt, lsrc, b, None, None, None)
        )
        ntm = (
            xa_air_mk_term(xa_air_term_op(tm), nth(0, rt), xa_air_term_src(tm), xa_air_term_attrs(tm))
            if al_truthy(nth(1, rt))
            else tm
        )
        niv = (
            iv
            if (nth(2, rt) is None)
            else xa_air_opt_licm_vec_append(iv, 0, al_len(iv), reverse(nth(2, rt)), None)
        )
        nbk = (xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_append_fast(xa_air_blk_params(blk), [ndst]),
            xa_air_r1_vec_slice(iv, 1, al_len(iv), None),
            ntm,
            xa_air_blk_attrs(blk)
        ) if al_num_eq(b, mbid) else (xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), niv, ntm, xa_air_blk_attrs(blk)) if al_truthy(nth(1, rt)) else blk))
        return xa_air_r3pf_apply_blks(blks, al_wrap((b + 1)), nb, mbid, mnm, pidx, bnm, off, ndst, lsrc, vt, cons(nbk, acc))

# local
def xa_air_r3pf_rounds(fn, rem: int):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    at = xa_air_fn_attrs(fn)
    if ((rem <= 0) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 3) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        rpo = nth(1, xa_air_opt_blks_pri(blks, bi))
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
            h = xa_air_r3pf_scan(blks, 0, nb, pc, it, vt)
            if (h is None):
                return fn
            else:
                nblks = xa_air_r3pf_apply_blks(blks, 0, nb, nth(0, h), nth(1, h), nth(2, h), nth(3, h), nth(4, h), nth(5, h), nth(6, h), vt, None)
                fn1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, nblks))
                return xa_air_r3pf_rounds(fn1, al_wrap((rem - 1)))

def xa_air_opt_r3_pred_st_fwd_fn(fn):
    return xa_air_r3pf_rounds(fn, 12)

# R3-W6A: Dominated-`l.ult` Exact `sar 3` Distribution (`DeltaBlue` 98% of runtime!).
# When `s = (l.sar x (i 3))` is guarded by a dominating `(br (l.ult s len) T F)` (where `len` is a vector header length
# `< 2^56` or non-negative `imm-i < 2^56`) and `x` is provably divisible by 8 (`x & 7 == 0`), then on every block
# dominated by `T`, `0 <= x < 2^59`, so `(l.sar (l.add x (i 8*K)) (i 3))` (`|K| <= 128`) cannot overflow 64-bit signed
# and equals `(l.add s (i K))` bit-for-bit, immediately unlocking `bw-fn` and `r3-win-guard` across all struct fields!
# local
def xa_air_r3ds3_mul8_p(v, def_m, vt, fuel: int):
    if (fuel <= 0):
        return None
    else:
        ins = def_m.get(v)
        if (ins is None):
            return None
        else:
            op = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            if (al_equal(op, "l.val.bits") and
                al_num_eq(xa_list_len(as_), 1) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
                return xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt), "fix")
            elif (al_equal(op, "l.shl") and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= 3)):
                return True
            elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)):
                return (
                    xa_air_r3ds3_op_mul8_p(nth(1, as_), def_m, vt, al_wrap((fuel - 1)))
                    if al_truthy(xa_air_r3ds3_op_mul8_p(nth(0, as_), def_m, vt, al_wrap((fuel - 1))))
                    else None
                )
            else:
                return None

# local
def xa_air_r3ds3_op_mul8_p(op, def_m, vt, fuel: int):
    t0 = xa_air_v_op_tag(op)
    if al_eq(t0, sym("var")):
        return xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(op), def_m, vt, fuel)
    elif al_eq(t0, sym("imm-i")):
        return (
            al_bool(al_num_eq((xa_air_v_op_arg1(op) & 7), 0))
            if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))
            else None
        )
    else:
        return None

# local
def xa_air_r3ds3_len_ok_p(op, def_m, vt):
    t0 = xa_air_v_op_tag(op)
    if al_eq(t0, sym("imm-i")):
        return (
            (al_bool((xa_air_v_op_arg1(op) >= 0)) and al_bool((xa_air_v_op_arg1(op) < 72057594037927936)))
            if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(op)))
            else None
        )
    elif al_eq(t0, sym("var")):
        ins = def_m.get(xa_air_v_op_arg1(op))
        if (ins is None):
            return None
        else:
            iop = str(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            return (
                (
                    (
                        (
                            (
                                (
                                    (
                                        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i")) and
                                        al_equal(xa_air_v_op_arg1(nth(2, as_)), 3)
                                    )
                                    if al_truthy(xa_air_dp_vec_kind_p(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, as_)), vt)))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                                else None
                            )
                            if al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "i64")
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type"))
                        else None
                    )
                    if al_num_eq(xa_list_len(as_), 3)
                    else None
                )
                if al_equal(iop, "l.load")
                else None
            )
    else:
        return None

# True when `wbid` is a single-pred wrap-check block `(br (l.ult (l.add s len) len) k _)` proving `-len <= s < 0` on `wbid -> k`.
# local
def xa_air_r3ds3_wrap_ok_p(wbid: int, knm, s, len_op, blks: list[Any], def_m, pc):
    if (not al_equal(pc.get(wbid), 1)):
        return None
    else:
        wblk = al_vec_ref(blks, wbid)
        tm = xa_air_blk_term(wblk)
        if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
            return None
        else:
            tas = xa_air_term_args(tm)
            is_t = (
                al_bool((xa_list_len(tas) >= 3)) and
                (
                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                    (
                        al_equal(str(xa_air_v_op_arg1(nth(1, tas))), knm) and
                        (
                            al_bool((not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))) or
                            al_bool((not al_equal(str(xa_air_v_op_arg1(nth(2, tas))), knm)))
                        )
                    )
                )
            )
            ci = (
                def_m.get(xa_air_v_op_arg1(nth(0, tas)))
                if (al_truthy(is_t) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
                else None
            )
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
                else None
            )
            ai = (
                def_m.get(xa_air_v_op_arg1(nth(0, cas)))
                if (al_num_eq(xa_list_len(cas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                    al_equal(nth(1, cas), len_op))
                else None
            )
            aas = (
                xa_air_inst_args(ai)
                if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.add"))
                else None
            )
            return (
                al_bool(al_num_eq(xa_list_len(aas), 2)) and
                (
                    (
                        al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                        (al_equal(xa_air_v_op_arg1(nth(0, aas)), s) and al_equal(nth(1, aas), len_op))
                    ) or
                    (
                        al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var")) and
                        (al_equal(xa_air_v_op_arg1(nth(1, aas)), s) and al_equal(nth(0, aas), len_op))
                    )
                )
            )

# local
def xa_air_r3ds3_edge_add(p: int, k: int, blks: list[Any], bi, pc, def_m, vt, x2s):
    pblk = al_vec_ref(blks, p)
    tm = xa_air_blk_term(pblk)
    knm = str(xa_air_blk_name(al_vec_ref(blks, k)))
    kpc = pc.get(k)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (al_equal(kpc, 1) or al_equal(kpc, 2)))):
        return x2s
    else:
        tas = xa_air_term_args(tm)
        is_t = (
            al_bool((xa_list_len(tas) >= 3)) and
            (
                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                (
                    al_equal(str(xa_air_v_op_arg1(nth(1, tas))), knm) and
                    (
                        al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and
                        al_bool((not al_equal(str(xa_air_v_op_arg1(nth(2, tas))), knm)))
                    )
                )
            )
        )
        ci = (
            def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            if (al_truthy(is_t) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
            else None
        )
        cas = (
            xa_air_inst_args(ci)
            if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
            else None
        )
        s = (
            xa_air_v_op_arg1(nth(0, cas))
            if (al_num_eq(xa_list_len(cas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                al_truthy(xa_air_r3ds3_len_ok_p(nth(1, cas), def_m, vt)))
            else None
        )
        fbid = (
            bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((not (s is None)) and al_equal(kpc, 2))
            else None
        )
        edge_ok = (
            (
                True
                if al_equal(kpc, 1)
                else (
                    xa_air_r3ds3_wrap_ok_p(fbid, knm, s, nth(1, cas), blks, def_m, pc)
                    if (not (fbid is None))
                    else None
                )
            )
            if (not (s is None))
            else None
        )
        si = (def_m.get(s) if al_truthy(edge_ok) else None)
        sas = (
            xa_air_inst_args(si)
            if ((not (si is None)) and al_equal(str(xa_air_inst_op(si)), "l.sar"))
            else None
        )
        x = (
            xa_air_v_op_arg1(nth(0, sas))
            if (al_num_eq(xa_list_len(sas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, sas)), 3) and
                al_truthy(xa_air_r3ds3_mul8_p(xa_air_v_op_arg1(nth(0, sas)), def_m, vt, 5)))
            else None
        )
        if (x is None):
            return x2s
        else:
            return map_put(x2s, x, s)

# local
def xa_air_r3ds3_rw_is(iv: list[Any], i: int, n: int, x2s, def_m, acc, chg):
    if (i >= n):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else iv), chg)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        ai = (
            def_m.get(xa_air_v_op_arg1(nth(0, as_)))
            if (al_equal(op, "l.sar") and
                pairp(ds) and
                (tail(ds) is None) and
                (xa_air_inst_facts(ins) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(1, as_)), 3))
            else None
        )
        aas = (
            xa_air_inst_args(ai)
            if ((not (ai is None)) and
                al_equal(str(xa_air_inst_op(ai)), "l.add") and
                al_num_eq(xa_list_len(xa_air_inst_args(ai)), 2))
            else None
        )
        hit = (None if (aas is None) else (cons(x2s.get(xa_air_v_op_arg1(nth(0, aas))), al_div(xa_air_v_op_arg1(nth(1, aas)), 8)) if (al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
            (xa_air_v_op_arg1(nth(0, aas)) in x2s) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))) and
            al_num_eq((xa_air_v_op_arg1(nth(1, aas)) & 7), 0) and
            (xa_air_v_op_arg1(nth(1, aas)) >= -1024) and
            (xa_air_v_op_arg1(nth(1, aas)) <= 1024)) else (cons(x2s.get(xa_air_v_op_arg1(nth(1, aas))), al_div(xa_air_v_op_arg1(nth(0, aas)), 8)) if (al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("imm-i")) and
            (xa_air_v_op_arg1(nth(1, aas)) in x2s) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, aas)))) and
            al_num_eq((xa_air_v_op_arg1(nth(0, aas)) & 7), 0) and
            (xa_air_v_op_arg1(nth(0, aas)) >= -1024) and
            (xa_air_v_op_arg1(nth(0, aas)) <= 1024)) else None)))
        if (hit is None):
            return xa_air_r3ds3_rw_is(iv, al_wrap((i + 1)), n, x2s, def_m, cons(ins, acc), chg)
        else:
            return xa_air_r3ds3_rw_is(iv, al_wrap((i + 1)), n, x2s, def_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    [[sym("var"), head(hit)], [sym("imm-i"), tail(hit)]],
                    None,
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ), True)

# local
def xa_air_r3ds3_push(ks, p: int, blks: list[Any], bi, pc, def_m, vt, x2s, wl):
    if (ks is None):
        return wl
    else:
        k = head(ks)
        m1 = xa_air_r3ds3_edge_add(p, k, blks, bi, pc, def_m, vt, x2s)
        return xa_air_r3ds3_push(tail(ks), p, blks, bi, pc, def_m, vt, x2s, cons(cons(k, m1), wl))

# local
def xa_air_r3ds3_dfs(wl, blks: list[Any], kids, bi, pc, def_m, vt, edits, chg):
    if (wl is None):
        return cons(edits, chg)
    else:
        e = head(wl)
        b = head(e)
        x2s = tail(e)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        r = (
            cons(iv, None)
            if al_num_eq(al_len(x2s), 0)
            else xa_air_r3ds3_rw_is(iv, 0, al_len(iv), x2s, def_m, None, None)
        )
        ed1 = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(tail(r))
            else edits
        )
        return xa_air_r3ds3_dfs(xa_air_r3ds3_push(kids.get(b), b, blks, bi, pc, def_m, vt, x2s, tail(wl)), blks, kids, bi, pc, def_m, vt, ed1, (chg if al_truthy(chg) else tail(r)))

# local
def xa_air_r3ds3_no_calls_is(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.ind")):
            return None
        else:
            return xa_air_r3ds3_no_calls_is(iv, al_wrap((i + 1)), n)

# local
def xa_air_r3ds3_no_calls_blks(blks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        iv = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_r3ds3_no_calls_is(iv, 0, al_len(iv))):
            return xa_air_r3ds3_no_calls_blks(blks, al_wrap((b + 1)), nb)
        else:
            return None

def xa_air_opt_r3_dom_sar3_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 3) or
        (not al_truthy(xa_air_r3ds3_no_calls_blks(blks, 0, nb)))):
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
            pc = xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {})
            kids = xa_air_r3ic_build_kids(1, nb, idom, {})
            def_m = nth(0, xa_air_r1_scan_blks(blks, 0, nb, {}, {}, {}, {}))
            r = xa_air_r3ds3_dfs([cons(0, {})], blks, kids, bi, pc, def_m, vt, {}, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_r2_apply_edits(blks, 0, nb, head(r), None)))

# local
def xa_air_r3wc_lim_key(lim, len_m):
    if (al_eq(xa_air_v_op_tag(lim), sym("var")) and (xa_air_v_op_arg1(lim) in len_m)):
        return ("v:" + xa_air_v_op_arg1(lim))
    elif (al_eq(xa_air_v_op_tag(lim), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lim))) and
        (xa_air_v_op_arg1(lim) > 0) and
        (xa_air_v_op_arg1(lim) < 72057594037927936)):
        return ("i:" + number_to_string(xa_air_v_op_arg1(lim)))
    else:
        return None

# Match wrap-diamond starting at block `b`: returns `(list key jid jnm p0 wid)` or nil.
# local
def xa_air_r3wc_match(b: int, blocks, blkidx, pred_cnt, def_m, len_m, inst_tgts):
    blk = al_vec_ref(blocks, b)
    tm = xa_air_blk_term(blk)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (not (xa_air_term_attrs(tm) is None))):
        return None
    else:
        tas = xa_air_term_args(tm)
        if ((xa_list_len(tas) < 3) or
            (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
            (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))) or
            (not (nth(2, nth(2, tas)) is None))):
            return None
        else:
            ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
            cas = (
                xa_air_inst_args(ci)
                if ((not (ci is None)) and al_equal(str(xa_air_inst_op(ci)), "l.ult"))
                else None
            )
            jnm = str(xa_air_v_op_arg1(nth(1, tas)))
            wnm = str(xa_air_v_op_arg1(nth(2, tas)))
            jid = blkidx.get(jnm)
            wid = blkidx.get(wnm)
            jas = nth(2, nth(1, tas))
            if ((jid is None) or
                (wid is None) or
                al_num_eq(jid, b) or
                al_num_eq(wid, b) or
                al_num_eq(jid, wid) or
                (not al_num_eq(xa_list_len(cas), 2)) or
                (not al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))) or
                (not pairp(jas)) or
                pairp(tail(jas)) or
                (not al_equal(head(jas), nth(0, cas))) or
                (not al_equal(pred_cnt.get(wid), 1)) or
                (wnm in inst_tgts) or
                (jnm in inst_tgts)):
                return None
            else:
                idx = xa_air_v_op_arg1(nth(0, cas))
                lim = nth(1, cas)
                lk = xa_air_r3wc_lim_key(lim, len_m)
                wblk = al_vec_ref(blocks, wid)
                wis = xa_air_blk_insts(wblk)
                wtm = xa_air_blk_term(wblk)
                jblk = al_vec_ref(blocks, jid)
                jps = xa_air_blk_params(jblk)
                jat = xa_air_blk_attrs(jblk)
                wat = xa_air_blk_attrs(wblk)
                if ((lk is None) or
                    al_num_eq(jid, 0) or
                    al_truthy(xa_air_v_has_attr_p(wat, "handler")) or
                    al_truthy(xa_air_v_has_attr_p(wat, "loop-header")) or
                    al_truthy(xa_air_v_has_attr_p(jat, "handler")) or
                    al_truthy(xa_air_v_has_attr_p(jat, "loop-header")) or
                    (not (xa_air_blk_params(wblk) is None)) or
                    (not al_num_eq(al_len(wis), 2)) or
                    (wtm is None) or
                    (not al_equal(str(xa_air_term_op(wtm)), "br")) or
                    (not (xa_air_term_attrs(wtm) is None)) or
                    (not pairp(jps)) or
                    pairp(tail(jps)) or
                    (not al_equal(str(xa_air_v_param_type(head(jps))), "i64"))):
                    return None
                else:
                    wi0 = wis[0]
                    wi1 = wis[1]
                    wa0 = xa_air_inst_args(wi0)
                    wa1 = xa_air_inst_args(wi1)
                    wd0 = xa_air_inst_dsts(wi0)
                    wd1 = xa_air_inst_dsts(wi1)
                    wtas = xa_air_term_args(wtm)
                    w_ok = (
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
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                lambda tbid:
                                                                                                                    (xa_air_r2rl_cold_trap_p(al_vec_ref(blocks, tbid)) if (not (tbid is None)) else None)
                                                                                                            )(blkidx.get(str(xa_air_v_op_arg1(nth(2, wtas)))))
                                                                                                            if al_eq(xa_air_v_op_tag(nth(2, wtas)), sym("blk-ref"))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_equal(xa_air_v_op_arg1(head(nth(2, nth(1, wtas)))), xa_air_v_dst_name(head(wd0)))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_eq(xa_air_v_op_tag(head(nth(2, nth(1, wtas)))), sym("var"))
                                                                                                    else None
                                                                                                )
                                                                                                if (tail(nth(2, nth(1, wtas))) is None)
                                                                                                else None
                                                                                            )
                                                                                            if pairp(nth(2, nth(1, wtas)))
                                                                                            else None
                                                                                        )
                                                                                        if al_equal(str(xa_air_v_op_arg1(nth(1, wtas))), jnm)
                                                                                        else None
                                                                                    )
                                                                                    if al_eq(xa_air_v_op_tag(nth(1, wtas)), sym("blk-ref"))
                                                                                    else None
                                                                                )
                                                                                if al_equal(xa_air_v_op_arg1(nth(0, wtas)), xa_air_v_dst_name(head(wd1)))
                                                                                else None
                                                                            )
                                                                            if al_eq(xa_air_v_op_tag(nth(0, wtas)), sym("var"))
                                                                            else None
                                                                        )
                                                                        if (xa_list_len(wtas) >= 3)
                                                                        else None
                                                                    )
                                                                    if al_equal(nth(1, wa1), lim)
                                                                    else None
                                                                )
                                                                if al_equal(xa_air_v_op_arg1(nth(0, wa1)), xa_air_v_dst_name(head(wd0)))
                                                                else None
                                                            )
                                                            if al_eq(xa_air_v_op_tag(nth(0, wa1)), sym("var"))
                                                            else None
                                                        )
                                                        if al_num_eq(xa_list_len(wa1), 2)
                                                        else None
                                                    )
                                                    if (tail(wd1) is None)
                                                    else None
                                                )
                                                if pairp(wd1)
                                                else None
                                            )
                                            if al_equal(str(xa_air_inst_op(wi1)), "l.ult")
                                            else None
                                        )
                                        if ((al_equal(nth(0, wa0), nth(0, cas)) and al_equal(nth(1, wa0), lim)) or
                                            (al_equal(nth(1, wa0), nth(0, cas)) and al_equal(nth(0, wa0), lim)))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(wa0), 2)
                                    else None
                                )
                                if (tail(wd0) is None)
                                else None
                            )
                            if pairp(wd0)
                            else None
                        )
                        if al_equal(str(xa_air_inst_op(wi0)), "l.add")
                        else None
                    )
                    if al_truthy(w_ok):
                        return [xa_air_r3lp_pair_key(idx, lk), jid, jnm, xa_air_v_param_name(head(jps)), wid]
                    else:
                        return None

# RPO dominator walk recording `key -> p0` at `J` and rewriting any dominated duplicate wrap diamond `B2` to `(jump (J2 p0))`!
# local
def xa_air_r3wc_walk(rpo, blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j_in_m, ex_m, edits, chg):
    if (rpo is None):
        return cons(edits, chg)
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        is_h = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            lambda: al_bool((str(xa_air_blk_name(blk)) in inst_tgts))
        )
        pid = (None if (al_num_eq(b, 0) or al_truthy(is_h)) else idom.get(b))
        wm0 = ({} if (pid is None) else (lambda s: ({} if (s is None) else s))(ex_m.get(pid)))
        jadd = j_in_m.get(b)
        wm = (wm0 if (jadd is None) else map_put(wm0, head(jadd), tail(jadd)))
        m = (
            None
            if al_truthy(is_h)
            else xa_air_r3wc_match(b, blocks, blkidx, pred_cnt, def_m, len_m, inst_tgts)
        )
        if (m is None):
            return xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j_in_m, map_put(ex_m, b, wm), edits, chg)
        elif (nth(0, m) in wm):
            p0 = wm.get(nth(0, m))
            jnm = nth(2, m)
            tm = xa_air_blk_term(blk)
            nbk = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term("jump", [[sym("blk-ref"), jnm, [[sym("var"), p0]]]], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            )
            return xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j_in_m, map_put(ex_m, b, wm), map_put(edits, b, nbk), True)
        else:
            j1 = (
                map_put(j_in_m, nth(1, m), cons(nth(0, m), nth(3, m)))
                if al_equal(pred_cnt.get(nth(1, m)), 2)
                else j_in_m
            )
            return xa_air_r3wc_walk(tail(rpo), blocks, blkidx, idom, pred_cnt, def_m, len_m, inst_tgts, j1, map_put(ex_m, b, wm), edits, chg)

def xa_air_opt_r3_wrap_cse_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 5):
            return fn
        else:
            bi = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            pri = xa_air_opt_blks_pri(blocks, bi)
            if (not al_num_eq(xa_list_len(nth(1, pri)), nb)):
                return fn
            else:
                len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
                def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
                pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
                it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
                wr = xa_air_r3wc_walk(nth(1, pri), blocks, bi, nth(2, pri), pc, def_m, len_m, it, {}, {}, {}, None)
                if (not al_truthy(tail(wr))):
                    return fn
                else:
                    return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_r2_apply_edits(blocks, 0, nb, head(wr), None)))

# SLP load-pairing helpers (relocated from `xa_air_lower_h2l` to keep it < 3000 LOC).
def xa_air_r2v_f64_lim_scan(fs, ln: int, has_k) -> int:
    if (fs is None):
        if (al_truthy(has_k) and (ln > 0)):
            return al_wrap((11 + al_wrap((8 * ln))))
        else:
            return -1
    else:
        f = head(fs)
        if (pairp(f) and
            al_equal(str(head(f)), "len-is") and
            pairp(tail(f)) and
            numberp(head(tail(f))) and
            al_truthy(xa_air_s3_fixnum_p(head(tail(f))))):
            return xa_air_r2v_f64_lim_scan(tail(fs), head(tail(f)), has_k)
        elif (pairp(f) and
            al_equal(str(head(f)), "kind") and
            pairp(tail(f)) and
            al_equal(str(head(tail(f))), "f64-vec")):
            return xa_air_r2v_f64_lim_scan(tail(fs), ln, True)
        else:
            return xa_air_r2v_f64_lim_scan(tail(fs), ln, has_k)

# local
def xa_air_r2v_no_store_p(insts: list[Any], i: int, end: int, base, blim: int):
    if (i >= end):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ok = al_or(
            xa_air_r2v_ro_pure_p(op),
            lambda: (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    al_bool((xa_air_v_op_arg1(nth(2, as_)) >= 11)) and
                                                    al_bool((al_wrap((xa_air_v_op_arg1(nth(2, as_)) + 8)) <= blim))
                                                )
                                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(2, as_))))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("imm-i"))
                                            else None
                                        )
                                        if al_equal(xa_air_v_op_arg1(nth(1, as_)), base)
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))
                                    else None
                                )
                                if al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64")
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type"))
                            else None
                        )
                        if al_num_eq(xa_list_len(as_), 3)
                        else None
                    )
                    if al_equal(op, "l.load")
                    else None
                )
                if (blim > 0)
                else None
            )
        )
        if al_truthy(ok):
            return xa_air_r2v_no_store_p(insts, al_wrap((i + 1)), end, base, blim)
        else:
            return None

def xa_air_r2v_build_ld_maps(ks, want_ld, pos_m, insts, vt, p0_m, p1_m):
    if (ks is None):
        return cons(p0_m, p1_m)
    else:
        pr = want_ld.get(head(ks))
        p0 = head(pr)
        p1 = tail(pr)
        i0 = pos_m.get(p0)
        i1 = pos_m.get(p1)
        a0 = (None if (i0 is None) else xa_air_inst_args(al_vec_ref(insts, i0)))
        base = ("" if (a0 is None) else xa_air_v_op_arg1(nth(1, a0)))
        d0 = (-1 if (a0 is None) else xa_air_v_op_arg1(nth(2, a0)))
        blim0 = (-1 if (a0 is None) else xa_air_r2v_f64_lim_scan(xa_air_v_val_facts(base, vt), -1, None))
        blim = (blim0 if ((blim0 > 0) and (d0 >= 11) and (al_wrap((d0 + 16)) <= blim0)) else -1)
        ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_air_r2v_no_store_p(insts, al_wrap((i0 + 1)), i1, base, blim)
                                    if (not (p1 in p1_m))
                                    else None
                                )
                                if (not (p1 in p0_m))
                                else None
                            )
                            if (not (p0 in p1_m))
                            else None
                        )
                        if (not (p0 in p0_m))
                        else None
                    )
                    if (i0 < i1)
                    else None
                )
                if (not (i1 is None))
                else None
            )
            if (not (i0 is None))
            else None
        )
        return xa_air_r2v_build_ld_maps(tail(ks), want_ld, pos_m, insts, vt, (map_put(p0_m, p0, p1) if al_truthy(ok) else p0_m), (map_put(p1_m, p1, True) if al_truthy(ok) else p1_m))

# local
def xa_air_r3i32_op_ok_p(op, pnm, def_m, vt):
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return None
    elif al_equal(xa_air_v_op_arg1(op), pnm):
        return True
    else:
        vn = xa_air_v_op_arg1(op)
        fs = xa_air_v_val_facts(vn, vt)
        rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_opt_tags_has_p(fs, "fix")) else None)
        if ((not (rg is None)) and
            al_truthy(xa_air_s3_fixnum_p(head(rg))) and
            al_truthy(xa_air_s3_fixnum_p(tail(rg))) and
            (head(rg) >= -2147483648) and
            (tail(rg) <= 2147483647)):
            return True
        else:
            ins = def_m.get(vn)
            if (ins is None):
                return None
            else:
                iop = str(xa_air_inst_op(ins))
                ias = xa_air_inst_args(ins)
                if (al_equal(iop, "h.const") and
                    pairp(ias) and
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ias)))) and
                    (xa_air_v_op_arg1(head(ias)) >= -2147483648) and
                    (xa_air_v_op_arg1(head(ias)) <= 2147483647)):
                    return True
                elif (al_equal(iop, "l.fix.word") and
                    pairp(ias) and
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) and
                    al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(ias)))) and
                    al_num_eq((xa_air_v_op_arg1(head(ias)) & 7), 0) and
                    (al_div(xa_air_v_op_arg1(head(ias)), 8) >= -2147483648) and
                    (al_div(xa_air_v_op_arg1(head(ias)), 8) <= 2147483647)):
                    return True
                elif (al_equal(iop, "l.fix.word") and pairp(ias) and al_eq(xa_air_v_op_tag(head(ias)), sym("var"))):
                    sins = def_m.get(xa_air_v_op_arg1(head(ias)))
                    sas = (
                        xa_air_inst_args(sins)
                        if ((not (sins is None)) and al_equal(str(xa_air_inst_op(sins)), "l.shl"))
                        else None
                    )
                    xins = (
                        def_m.get(xa_air_v_op_arg1(nth(0, sas)))
                        if (al_num_eq(xa_list_len(sas), 2) and
                            al_eq(xa_air_v_op_tag(nth(0, sas)), sym("var")) and
                            al_eq(xa_air_v_op_tag(nth(1, sas)), sym("imm-i")) and
                            al_equal(xa_air_v_op_arg1(nth(1, sas)), 3))
                        else None
                    )
                    return (
                        (
                            (
                                (
                                    (
                                        lambda st:
                                            (al_equal(st, "i32") or (al_equal(st, "i16") or al_equal(st, "i8")))
                                    )(str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, xa_air_inst_args(xins))), vt)))
                                    if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(xins))), sym("var"))
                                    else None
                                )
                                if al_num_eq(xa_list_len(xa_air_inst_args(xins)), 2)
                                else None
                            )
                            if al_equal(str(xa_air_inst_op(xins)), "l.sext")
                            else None
                        )
                        if (not (xins is None))
                        else None
                    )
                else:
                    return None

# local
def xa_air_r3i32_all_eds_ok(eds, pnm, def_m, vt):
    if (eds is None):
        return True
    elif al_truthy(xa_air_r3i32_op_ok_p(tail(head(eds)), pnm, def_m, vt)):
        return xa_air_r3i32_all_eds_ok(tail(eds), pnm, def_m, vt)
    else:
        return None

# local
def xa_air_r3i32_rw_params(ps, pos: int, hname, blocks: list[Any], def_m, vt, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pt = str(xa_air_v_param_type(p))
        fs = xa_air_v_param_facts(p)
        need = (
            (
                al_bool((xa_air_opt_bw_range_fact(fs) is None))
                if al_truthy(xa_air_v_has_fact_p(fs, "fix"))
                else None
            )
            if al_equal(pt, "val")
            else None
        )
        eds = (xa_air_uiv_in_edges(blocks, 0, al_len(blocks), hname, pos, None) if al_truthy(need) else None)
        ok = (
            (xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt) if pairp(eds) else None)
            if al_truthy(need)
            else None
        )
        np = (
            [pn, xa_air_v_param_type(p), cons(["range", -2147483648, 2147483647], fs)]
            if al_truthy(ok)
            else p
        )
        return xa_air_r3i32_rw_params(tail(ps), al_wrap((pos + 1)), hname, blocks, def_m, vt, cons(np, acc), (chg if al_truthy(chg) else ok))

# local
def xa_air_r3i32_blks(blocks: list[Any], b: int, nb: int, inst_tgts, def_m, vt, acc, chg):
    if (b >= nb):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        bn = str(xa_air_blk_name(blk))
        if ((b > 0) and
            al_truthy(xa_air_v_has_attr_p(at, "loop-header")) and
            (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
            (not (bn in inst_tgts)) and
            pairp(xa_air_blk_params(blk))):
            pr = xa_air_r3i32_rw_params(xa_air_blk_params(blk), 0, bn, blocks, def_m, vt, None, None)
            nbk = (
                xa_air_mk_blk(b, xa_air_blk_name(blk), head(pr), xa_air_blk_insts(blk), xa_air_blk_term(blk), at)
                if al_truthy(tail(pr))
                else blk
            )
            return xa_air_r3i32_blks(blocks, al_wrap((b + 1)), nb, inst_tgts, def_m, vt, cons(nbk, acc), (chg if al_truthy(chg) else tail(pr)))
        else:
            return xa_air_r3i32_blks(blocks, al_wrap((b + 1)), nb, inst_tgts, def_m, vt, cons(blk, acc), chg)

def xa_air_opt_r3_fix_i32_param_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 2):
            return fn
        else:
            vt = xa_air_fn_valtbl(fn)
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            r = xa_air_r3i32_blks(blocks, 0, nb, it, def_m, vt, None, None)
            if al_truthy(tail(r)):
                return xa_air_opt_rebuild_fn(fn, head(r))
            else:
                return fn

# Relocated from `xa_comp_rec_ty` to keep it < 3000 LOC.
def xa_air_r1_shl_imm_add_p(op, as_, ctx):
    return (
        (
            (
                lambda a0:
                    (
                        lambda a1:
                            (
                                lambda swp:
                                    (
                                        lambda vo:
                                            (
                                                lambda io:
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        lambda di:
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        lambda s, wx:
                                                                                                            (al_bool((s >= 3)) and (al_bool((s <= 12)) and al_bool((al_wrap((wx + s)) <= 62))))
                                                                                                    )(xa_air_v_op_arg1(nth(1, xa_air_inst_args(di))), xa_air_r1_op_sw(nth(0, xa_air_inst_args(di)), ctx[1]))
                                                                                                    if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, xa_air_inst_args(di)))))
                                                                                                    else None
                                                                                                )
                                                                                                if al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("imm-i"))
                                                                                                else None
                                                                                            )
                                                                                            if al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var"))
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq(xa_list_len(xa_air_inst_args(di)), 2)
                                                                                        else None
                                                                                    )
                                                                                    if al_equal(str(xa_air_inst_op(di)), "l.shl")
                                                                                    else None
                                                                                )
                                                                                if (not (di is None))
                                                                                else None
                                                                            )
                                                                    )(ctx[0].get(xa_air_v_op_arg1(vo)))
                                                                    if al_num_eq((xa_air_v_op_arg1(io) & 7), 0)
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(io)))
                                                                else None
                                                            )
                                                            if al_eq(xa_air_v_op_tag(io), sym("imm-i"))
                                                            else None
                                                        )
                                                        if al_eq(xa_air_v_op_tag(vo), sym("var"))
                                                        else None
                                                    )
                                            )((a0 if al_truthy(swp) else a1))
                                    )((a1 if al_truthy(swp) else a0))
                            )((
                                    al_equal(op, "l.add") and
                                    (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and al_eq(xa_air_v_op_tag(a1), sym("var")))
                                ))
                    )(nth(1, as_))
            )(nth(0, as_))
            if al_num_eq(xa_list_len(as_), 2)
            else None
        )
        if (al_equal(op, "l.add") or al_equal(op, "l.sub"))
        else None
    )

# Recursively mark any `imm-sym` (including inside `blk-ref` args and `sw-arm` targets) as address-taken.
# local
def xa_air_r3ip32_collect_ops(ops, fnm, bad_m):
    return xa_air_r3lp_mark_syms(ops, bad_m)

# local
def xa_air_r3ip32_scan_insts(iv: list[Any], i: int, n: int, def_m, vt, calls_m, bad_m):
    if (i >= n):
        return cons(calls_m, bad_m)
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))):
            cnm = str(xa_air_v_op_arg1(head(as_)))
            b1 = xa_air_r3ip32_collect_ops(tail(as_), cnm, bad_m)
            c1 = map_put(calls_m, cnm, cons([tail(as_), def_m, vt], calls_m.get(cnm)))
            return xa_air_r3ip32_scan_insts(iv, al_wrap((i + 1)), n, def_m, vt, c1, b1)
        else:
            return xa_air_r3ip32_scan_insts(iv, al_wrap((i + 1)), n, def_m, vt, calls_m, xa_air_r3ip32_collect_ops(as_, "", bad_m))

# local
def xa_air_r3ip32_scan_blks(blocks: list[Any], b: int, nb: int, def_m, vt, calls_m, bad_m):
    if (b >= nb):
        return cons(calls_m, bad_m)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r1 = xa_air_r3ip32_scan_insts(iv, 0, al_len(iv), def_m, vt, calls_m, bad_m)
        cm1 = head(r1)
        bm1 = tail(r1)
        if (tm is None):
            return xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm1, bm1)
        else:
            top = str(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(tas) and
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))):
                cnm = str(xa_air_v_op_arg1(head(tas)))
                bm2 = xa_air_r3ip32_collect_ops(tail(tas), cnm, bm1)
                cm2 = map_put(cm1, cnm, cons([tail(tas), def_m, vt], cm1.get(cnm)))
                return xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm2, bm2)
            else:
                return xa_air_r3ip32_scan_blks(blocks, al_wrap((b + 1)), nb, def_m, vt, cm1, xa_air_r3ip32_collect_ops(tas, "", bm1))

# local
def xa_air_r3ip32_scan_fns(fns, dead_m, calls_m, bad_m):
    if (fns is None):
        return cons(calls_m, bad_m)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        if (nm in dead_m):
            return xa_air_r3ip32_scan_fns(tail(fns), dead_m, calls_m, bad_m)
        else:
            blocks = xa_air_fn_blocks(fn)
            nb = al_len(blocks)
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            r = xa_air_r3ip32_scan_blks(blocks, 0, nb, def_m, xa_air_fn_valtbl(fn), calls_m, bad_m)
            return xa_air_r3ip32_scan_fns(tail(fns), dead_m, head(r), tail(r))

# local
def xa_air_r3ip32_sites_ok(sites, pos: int, np: int):
    if (sites is None):
        return True
    else:
        s = head(sites)
        cargs = nth(0, s)
        if (al_num_eq(xa_list_len(cargs), np) and
            al_truthy(xa_air_r3i32_op_ok_p(nth(pos, cargs), "", nth(1, s), nth(2, s)))):
            return xa_air_r3ip32_sites_ok(tail(sites), pos, np)
        else:
            return None

# local
def xa_air_r3ip32_rw_ps(ps, pos: int, np: int, b0name, blocks: list[Any], sites, def_m, vt, acc, chg):
    if (ps is None):
        return cons(reverse(acc), chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pt = str(xa_air_v_param_type(p))
        fs = xa_air_v_param_facts(p)
        need = (
            (
                al_bool((xa_air_opt_bw_range_fact(fs) is None))
                if al_truthy(xa_air_v_has_fact_p(fs, "fix"))
                else None
            )
            if al_equal(pt, "val")
            else None
        )
        eds = (xa_air_uiv_in_edges(blocks, 0, al_len(blocks), b0name, pos, None) if al_truthy(need) else None)
        ok = (
            (
                (True if (eds is None) else xa_air_r3i32_all_eds_ok(eds, pn, def_m, vt))
                if al_truthy(xa_air_r3ip32_sites_ok(sites, pos, np))
                else None
            )
            if al_truthy(need)
            else None
        )
        np1 = (
            [pn, xa_air_v_param_type(p), cons(["range", -2147483648, 2147483647], fs)]
            if al_truthy(ok)
            else p
        )
        return xa_air_r3ip32_rw_ps(tail(ps), al_wrap((pos + 1)), np, b0name, blocks, sites, def_m, vt, cons(np1, acc), (chg if al_truthy(chg) else ok))

# local
def xa_air_r3ip32_apply_fns(fns, ptw_m, calls_m, bad_m, acc, chg):
    if (fns is None):
        return cons(reverse(acc), chg)
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        sites = calls_m.get(nm)
        ok0 = (
            (
                (
                    pairp(sites) and
                    (
                        al_bool((not (nm in bad_m))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "entry")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) and
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "wproof-body"))))
                            )
                        )
                    )
                )
                if al_truthy(xa_air_opt_loop_enabled_p(fn))
                else None
            )
            if (nm in ptw_m)
            else None
        )
        nfn = (
            fn
            if (not al_truthy(ok0))
            else (
                lambda blocks:
                    (
                        lambda nb:
                            (
                                fn
                                if (nb < 1)
                                else (
                                    lambda b0:
                                        (
                                            lambda fps:
                                                (
                                                    lambda bps:
                                                        (
                                                            fn
                                                            if (not al_num_eq(xa_list_len(fps), xa_list_len(bps)))
                                                            else (
                                                                lambda def_m:
                                                                    (
                                                                        lambda pr:
                                                                            (
                                                                                fn
                                                                                if (not al_truthy(tail(pr)))
                                                                                else (
                                                                                    lambda nb0:
                                                                                        (
                                                                                            lambda nblks:
                                                                                                (
                                                                                                    lambda fn1:
                                                                                                        xa_air_opt_rebuild_fn(fn1, nblks)
                                                                                                )(xa_air_mk_fn(
                                                                                                        nm,
                                                                                                        head(pr),
                                                                                                        xa_air_fn_rets(fn),
                                                                                                        xa_air_fn_effects(fn),
                                                                                                        xa_air_fn_caps(fn),
                                                                                                        nblks,
                                                                                                        xa_air_fn_valtbl(fn),
                                                                                                        xa_air_fn_valord(fn),
                                                                                                        xa_air_fn_blkidx(fn),
                                                                                                        xa_air_fn_attrs(fn)
                                                                                                    ))
                                                                                        )(xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, 0, nb0), None))
                                                                                )(xa_air_mk_blk(
                                                                                        0,
                                                                                        xa_air_blk_name(b0),
                                                                                        head(pr),
                                                                                        xa_air_blk_insts(b0),
                                                                                        xa_air_blk_term(b0),
                                                                                        xa_air_blk_attrs(b0)
                                                                                    ))
                                                                            )
                                                                    )(xa_air_r3ip32_rw_ps(bps, 0, xa_list_len(bps), str(xa_air_blk_name(b0)), blocks, sites, def_m, xa_air_fn_valtbl(fn), None, None))
                                                            )(nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})))
                                                        )
                                                )(xa_air_blk_params(b0))
                                        )(xa_air_fn_params(fn))
                                )(blocks[0])
                            )
                    )(al_len(blocks))
            )(xa_air_fn_blocks(fn))
        )
        return xa_air_r3ip32_apply_fns(tail(fns), ptw_m, calls_m, bad_m, cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# local
def xa_air_r3ip32_rounds(fns, ptw_m, dead_m, rem: int):
    if ((rem <= 0) or al_num_eq(al_len(ptw_m), 0)):
        return fns
    else:
        sr = xa_air_r3ip32_scan_fns(fns, dead_m, {}, {})
        if al_num_eq(al_len(head(sr)), 0):
            return fns
        else:
            r = xa_air_r3ip32_apply_fns(fns, ptw_m, head(sr), tail(sr), None, None)
            if (not al_truthy(tail(r))):
                return fns
            else:
                return xa_air_r3ip32_rounds(head(r), ptw_m, dead_m, al_wrap((rem - 1)))

def xa_air_opt_r3_ipa_i32_pwf_fns_data(fns, mod_data):
    ptw_m = xa_air_r3_ptw_twins_map(fns)
    dead_m = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, mod_data)
    return xa_air_r3ip32_rounds(fns, ptw_m, dead_m, 4)

def xa_air_opt_r3_ipa_i32_pwf_fns(fns):
    return xa_air_opt_r3_ipa_i32_pwf_fns_data(fns, None)

# R3-W4D: Struct-in-Array Bounds-Check Window Fast-Path Guarding (`(base+k_min) <u (L-span)` ==> `(base+k) <u L` in Z/2^64Z).
# local
def xa_air_r3wg_base_off(v, def_m):
    ins = def_m.get(v)
    if ((not (ins is None)) and al_equal(str(xa_air_inst_op(ins)), "l.add")):
        as_ = xa_air_inst_args(ins)
        if (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 64)):
            return cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))
        elif (al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, as_)))) and
            (xa_air_v_op_arg1(nth(0, as_)) >= 0) and
            (xa_air_v_op_arg1(nth(0, as_)) <= 64)):
            return cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_)))
        else:
            return cons(v, 0)
    else:
        return cons(v, 0)

# Scan all `l.ult` sites in `blocks[b..nb)` belonging to `dset` matching `(base, lk)`; returns `(list cnt kmin kmax)`.
# local
def xa_air_r3wg_scan_dom(blocks: list[Any], b: int, nb: int, dset, base, lk, def_m, len_m, cnt: int, kmin: int, kmax: int):
    if (b >= nb):
        return [cnt, kmin, kmax]
    elif ((not (b in dset)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))):
        return xa_air_r3wg_scan_dom(blocks, al_wrap((b + 1)), nb, dset, base, lk, def_m, len_m, cnt, kmin, kmax)
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r3wg_scan_is(iv, 0, al_len(iv), base, lk, def_m, len_m, cnt, kmin, kmax)
        return xa_air_r3wg_scan_dom(blocks, al_wrap((b + 1)), nb, dset, base, lk, def_m, len_m, nth(0, r), nth(1, r), nth(2, r))

# local
def xa_air_r3wg_scan_is(iv: list[Any], i: int, n: int, base, lk, def_m, len_m, cnt: int, kmin: int, kmax: int):
    if (i >= n):
        return [cnt, kmin, kmax]
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        hit = (
            al_equal(str(xa_air_inst_op(ins)), "l.ult") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 2)) and
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                    al_equal(xa_air_r3wc_lim_key(nth(1, as_), len_m), lk)
                )
            )
        )
        bo = (xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m) if al_truthy(hit) else None)
        if (al_truthy(hit) and al_equal(head(bo), base)):
            k = tail(bo)
            return xa_air_r3wg_scan_is(iv, al_wrap((i + 1)), n, base, lk, def_m, len_m, al_wrap((cnt + 1)), (k if (al_num_eq(cnt, 0) or (k < kmin)) else kmin), (k if (al_num_eq(cnt, 0) or (k > kmax)) else kmax))
        else:
            return xa_air_r3wg_scan_is(iv, al_wrap((i + 1)), n, base, lk, def_m, len_m, cnt, kmin, kmax)

# Collect `dset` (all blocks dominated by `b0`) and verify no handler/inst-tgts inside `dset` and <= 900 blocks.
# Inner `loop-header`s strictly dominated by `b0` have all their back-edges inside `dset` and rename cleanly in `bset-n`.
# local
def xa_air_r3wg_dom_set(blocks: list[Any], b: int, nb: int, b0: int, idom, inst_tgts, acc, n: int):
    if (n > 1500):
        return None
    elif (b >= nb):
        return cons(acc, n)
    elif (not al_truthy(xa_air_r1_dom_p(b0, b, idom, nb))):
        return xa_air_r3wg_dom_set(blocks, al_wrap((b + 1)), nb, b0, idom, inst_tgts, acc, n)
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        if (al_truthy(xa_air_v_has_attr_p(at, "handler")) or (str(xa_air_blk_name(blk)) in inst_tgts)):
            return None
        else:
            return xa_air_r3wg_dom_set(blocks, al_wrap((b + 1)), nb, b0, idom, inst_tgts, map_put(acc, b, True), al_wrap((n + 1)))

# Collect all SSA defs & block names in `bids`, excluding `b0`'s prefix `0..split-idx-1` and `b0`'s params.
# local
def xa_air_r3wg_dset(bids, b0: int, sp: int, blocks, dset, bset_n):
    if (bids is None):
        return cons(dset, bset_n)
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        d1 = (
            xa_air_opt_loop_dset_insts(iv, sp, al_len(iv), dset)
            if al_num_eq(b, b0)
            else xa_air_opt_loop_dset(xa_air_blk_params(blk), xa_air_opt_loop_dset_insts(iv, 0, al_len(iv), dset))
        )
        return xa_air_r3wg_dset(tail(bids), b0, sp, blocks, d1, map_put(bset_n, str(xa_air_blk_name(blk)), True))

# Find first `l.ult` in `b0` on `(base, lim)` where `base` & `lim` are defined strictly before `idx` (or in strict dominator of `b0`).
# local
def xa_air_r3wg_b0_ult(iv: list[Any], i: int, n: int, b0: int, dpos_m, idom, nb: int, def_m, len_m):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(str(xa_air_inst_op(ins)), "l.ult") and
            (al_bool(al_num_eq(xa_list_len(as_), 2)) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
        )
        lk = (xa_air_r3wc_lim_key(nth(1, as_), len_m) if al_truthy(ok) else None)
        if (lk is None):
            return xa_air_r3wg_b0_ult(iv, al_wrap((i + 1)), n, b0, dpos_m, idom, nb, def_m, len_m)
        else:
            bo = xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m)
            base = head(bo)
            lim = nth(1, as_)
            bp = dpos_m.get(base)
            b_avail = (
                True
                if (bp is None)
                else (
                    True
                    if (al_num_eq(head(bp), b0) and (tail(bp) < i))
                    else (xa_air_r1_dom_p(head(bp), b0, idom, nb) if (not al_num_eq(head(bp), b0)) else None)
                )
            )
            lp = (dpos_m.get(xa_air_v_op_arg1(lim)) if al_eq(xa_air_v_op_tag(lim), sym("var")) else None)
            l_avail = (
                True
                if (not al_eq(xa_air_v_op_tag(lim), sym("var")))
                else (
                    True
                    if (lp is None)
                    else (
                        True
                        if (al_num_eq(head(lp), b0) and (tail(lp) < i))
                        else (xa_air_r1_dom_p(head(lp), b0, idom, nb) if (not al_num_eq(head(lp), b0)) else None)
                    )
                )
            )
            if (al_truthy(b_avail) and al_truthy(l_avail)):
                b_dom = (
                    True
                    if (bp is None)
                    else (xa_air_r1_dom_p(head(bp), b0, idom, nb) if (not al_num_eq(head(bp), b0)) else None)
                )
                l_dom = (
                    True
                    if (not al_eq(xa_air_v_op_tag(lim), sym("var")))
                    else (
                        True
                        if (lp is None)
                        else (xa_air_r1_dom_p(head(lp), b0, idom, nb) if (not al_num_eq(head(lp), b0)) else None)
                    )
                )
                pfx = xa_air_opt_licm_sink_pfx(iv, 0, n)
                return [(pfx if (al_truthy(b_dom) and al_truthy(l_dom)) else i), base, lim, lk]
            else:
                return xa_air_r3wg_b0_ult(iv, al_wrap((i + 1)), n, b0, dpos_m, idom, nb, def_m, len_m)

# Find best candidate `(list b0 sp base lim lk kmin kmax dset cnt)` in RPO order (`cnt >= 3`, or `cnt >= 2` for const `L` / `span <= 8`).
# local
def xa_air_r3wg_pick(rpo, fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best):
    if (rpo is None):
        return best
    else:
        b0 = head(rpo)
        blk = al_vec_ref(blocks, b0)
        at = xa_air_blk_attrs(blk)
        nb = al_len(blocks)
        if (al_num_eq(b0, 0) or
            al_truthy(xa_air_v_has_attr_p(at, "loop-header")) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            al_truthy(xa_air_v_has_attr_p(at, "cold")) or
            al_truthy(xa_air_v_has_attr_p(at, "r3wg-done")) or
            (str(xa_air_blk_name(blk)) in inst_tgts)):
            return xa_air_r3wg_pick(tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best)
        else:
            iv = xa_air_blk_insts(blk)
            u = xa_air_r3wg_b0_ult(iv, 0, al_len(iv), b0, dpos_m, idom, nb, def_m, len_m)
            if (u is None):
                return xa_air_r3wg_pick(tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, best)
            else:
                sp = nth(0, u)
                base = nth(1, u)
                lim = nth(2, u)
                lk = nth(3, u)
                dsr = xa_air_r3wg_dom_set(blocks, 0, nb, b0, idom, inst_tgts, {}, 0)
                sc = (
                    None
                    if (dsr is None)
                    else xa_air_r3wg_scan_dom(blocks, 0, nb, head(dsr), base, lk, def_m, len_m, 0, 0, 0)
                )
                cnt = (0 if (sc is None) else nth(0, sc))
                kmin = (0 if (sc is None) else nth(1, sc))
                kmax = (0 if (sc is None) else nth(2, sc))
                span = al_wrap((kmax - kmin))
                lim_ok = (
                    al_bool((not al_eq(xa_air_v_op_tag(lim), sym("imm-i")))) or
                    al_bool((xa_air_v_op_arg1(lim) > span))
                )
                min_cnt = (8 if ((not (dsr is None)) and (tail(dsr) > 400)) else (4 if ((not (dsr is None)) and (tail(dsr) > 120)) else 3))
                db = (
                    xa_air_r3wg_dset(map_keys(head(dsr)), b0, sp, blocks, {}, {})
                    if (al_truthy(lim_ok) and (cnt >= min_cnt) and (span <= 32))
                    else None
                )
                ok = (
                    (
                        xa_air_r2u_facts_clean_p(fn, blocks, head(db))
                        if al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, head(dsr), head(db)))
                        else None
                    )
                    if (not (db is None))
                    else None
                )
                nbest = (
                    [b0, sp, base, lim, lk, kmin, kmax, head(dsr), cnt, head(db), tail(db)]
                    if (al_truthy(ok) and ((best is None) or (cnt > nth(8, best))))
                    else best
                )
                return xa_air_r3wg_pick(tail(rpo), fn, blocks, idom, inst_tgts, dpos_m, def_m, len_m, nbest)

# Rewrite instructions in a cloned fast block: fold any `(l.ult (base + k) L)` with `kmin <= k <= kmax` to `(l.eq 0 0)`!
# local
def xa_air_r3wg_fold_is(iv: list[Any], i: int, n: int, base, lk, kmin: int, kmax: int, def_m, len_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        hit = (
            al_equal(str(xa_air_inst_op(ins)), "l.ult") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                            al_equal(xa_air_r3wc_lim_key(nth(1, as_), len_m), lk)
                        )
                    )
                )
            )
        )
        bo = (xa_air_r3wg_base_off(xa_air_v_op_arg1(nth(0, as_)), def_m) if al_truthy(hit) else None)
        fold = (
            (al_equal(head(bo), base) and (al_bool((tail(bo) >= kmin)) and al_bool((tail(bo) <= kmax))))
            if al_truthy(hit)
            else None
        )
        nins = (
            xa_air_mk_inst(
                ds,
                "l.eq",
                [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
            if al_truthy(fold)
            else ins
        )
        return xa_air_r3wg_fold_is(iv, al_wrap((i + 1)), n, base, lk, kmin, kmax, def_m, len_m, cons(nins, acc))

# local
def xa_air_r3wg_clone_blks(bids, b0: int, sp: int, blocks, vren, bset_n, sfx, base, lk, kmin: int, kmax: int, def_m, len_m, acc):
    if (bids is None):
        return reverse(acc)
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_blk_insts(blk)
        iv1 = (xa_air_r1_vec_slice(iv0, sp, al_len(iv0), None) if al_num_eq(b, b0) else iv0)
        iv2 = xa_air_r3wg_fold_is(iv1, 0, al_len(iv1), base, lk, kmin, kmax, def_m, len_m, None)
        nis = xa_air_r2u_ren_insts(iv2, 0, al_len(iv2), vren, bset_n, "", "", sfx, None)
        nps = (None if al_num_eq(b, b0) else xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None))
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        nat = (cons("r3wg-done", xa_air_blk_attrs(blk)) if al_num_eq(b, b0) else xa_air_blk_attrs(blk))
        return xa_air_r3wg_clone_blks(tail(bids), b0, sp, blocks, vren, bset_n, sfx, base, lk, kmin, kmax, def_m, len_m, cons(xa_air_mk_blk(-1, (str(xa_air_blk_name(blk)) + sfx), nps, nis, ntm, nat), acc))

# local
def xa_air_r3wg_mark_cold(blocks: list[Any], b: int, nb: int, b0: int, hb: int, h_is, dset, nb0, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        nblk = (nb0 if al_num_eq(b, b0) else ((
            lambda iv:
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_opt_licm_vec_append(iv, 0, al_len(iv), h_is, None),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
        )(xa_air_blk_insts(blk)) if al_num_eq(b, hb) else ((
            lambda at:
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_blk_term(blk),
                    (at if al_truthy(xa_air_v_has_attr_p(at, "cold")) else cons("cold", at))
                )
        )(xa_air_blk_attrs(blk)) if (b in dset) else blk)))
        return xa_air_r3wg_mark_cold(blocks, al_wrap((b + 1)), nb, b0, hb, h_is, dset, nb0, cons(nblk, acc))

# local
def xa_air_r3wg_once(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        (nb < 6) or
        (nb > 2400) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, bi)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if (not al_num_eq(xa_list_len(rpo), nb)):
            return fn
        else:
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            sc = xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {})
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            hit = xa_air_r3wg_pick(rpo, fn, blocks, idom, it, nth(1, sc), nth(0, sc), len_m, None)
            if (hit is None):
                return fn
            else:
                b0 = nth(0, hit)
                sp = nth(1, hit)
                base = nth(2, hit)
                lim = nth(3, hit)
                lk = nth(4, hit)
                kmin = nth(5, hit)
                kmax = nth(6, hit)
                dset = nth(7, hit)
                defset = nth(9, hit)
                bset_n = nth(10, hit)
                span = al_wrap((kmax - kmin))
                blk0 = al_vec_ref(blocks, b0)
                b0nm = str(xa_air_blk_name(blk0))
                iv0 = xa_air_blk_insts(blk0)
                snm = xa_air_opt_loop_fresh_blk((b0nm + "_wgs"), "", b0, bi, {})
                anm = xa_air_opt_loop_fresh_blk("_wg_a", "", b0, vt, {})
                gnm = xa_air_opt_loop_fresh_blk("_wg_g", "", b0, vt, map_put({}, anm, True))
                dnm = xa_air_opt_loop_fresh_blk("_wg_d", "", b0, vt, map_put(map_put({}, anm, True), gnm, True))
                lnm = xa_air_opt_loop_fresh_blk(
                    "_wg_l",
                    "",
                    b0,
                    vt,
                    map_put(map_put(map_put({}, anm, True), gnm, True), dnm, True)
                )
                cnm = xa_air_opt_loop_fresh_blk(
                    "_wg_c",
                    "",
                    b0,
                    vt,
                    map_put(map_put(map_put(map_put({}, anm, True), gnm, True), dnm, True), lnm, True)
                )
                vt1 = map_put(map_put(map_put(map_put(map_put(vt, anm, True), gnm, True), dnm, True), lnm, True), cnm, True)
                bi1 = map_put(bi, snm, True)
                sfx = xa_air_r2_pick_sfx("_wgf", map_keys(defset), map_keys(bset_n), vt1, bi1, 0)
                vren = xa_air_r2u_build_vren(map_keys(defset), sfx, {})
                fnm = (b0nm + sfx)
                a_op = ([sym("var"), base] if al_num_eq(kmin, 0) else [sym("var"), anm])
                a_is = (
                    None
                    if al_num_eq(kmin, 0)
                    else [
                        xa_air_mk_inst(
                            [[anm, "i64"]],
                            "l.add",
                            [[sym("var"), base], [sym("imm-i"), kmin]],
                            None,
                            None,
                            None
                        )
                    ]
                )
                is_imm = al_eq(xa_air_v_op_tag(lim), sym("imm-i"))
                l_op = ([sym("imm-i"), (al_wrap((xa_air_v_op_arg1(lim) - span)) if (xa_air_v_op_arg1(lim) >= span) else 0)] if al_truthy(is_imm) else (lim if al_num_eq(span, 0) else [sym("var"), lnm]))
                l_is = (
                    None
                    if (al_truthy(is_imm) or al_num_eq(span, 0))
                    else [
                        xa_air_mk_inst([[gnm, "b1"]], "l.uge", [lim, [sym("imm-i"), span]], None, None, None),
                        xa_air_mk_inst([[dnm, "i64"]], "l.sub", [lim, [sym("imm-i"), span]], None, None, None),
                        xa_air_mk_inst(
                            [[lnm, "i64"]],
                            "l.select",
                            [[sym("var"), gnm], [sym("var"), dnm], [sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                )
                lp = (
                    (nth(1, sc)).get(xa_air_v_op_arg1(lim))
                    if ((not (l_is is None)) and al_eq(xa_air_v_op_tag(lim), sym("var")))
                    else None
                )
                hb = (
                    head(lp)
                    if ((not (lp is None)) and
                        (not al_num_eq(head(lp), b0)) and
                        (not (head(lp) in dset)) and
                        al_truthy(xa_air_r1_dom_p(head(lp), b0, idom, nb)))
                    else -1
                )
                b0_lis = (None if (hb >= 0) else l_is)
                c_is = [xa_air_mk_inst([[cnm, "b1"]], "l.ult", [a_op, l_op], None, None, None)]
                pre_is = reverse(xa_air_opt_gvn_prefix(iv0, 0, sp, None))
                nb0 = xa_air_mk_blk(
                    b0,
                    xa_air_blk_name(blk0),
                    xa_air_blk_params(blk0),
                    xa_air_list_to_vec(xa_append_fast(pre_is, xa_append_fast(a_is, xa_append_fast(b0_lis, c_is)))),
                    xa_air_mk_term(
                        "br",
                        [[sym("var"), cnm], [sym("blk-ref"), fnm, None], [sym("blk-ref"), snm, None]],
                        None,
                        None
                    ),
                    cons("r3wg-done", xa_air_blk_attrs(blk0))
                )
                sblk = xa_air_mk_blk(
                    -1,
                    snm,
                    None,
                    xa_air_r1_vec_slice(iv0, sp, al_len(iv0), None),
                    xa_air_blk_term(blk0),
                    cons("cold", cons("r3wg-done", xa_air_blk_attrs(blk0)))
                )
                fblks = xa_air_r3wg_clone_blks(map_keys(dset), b0, sp, blocks, vren, bset_n, sfx, base, lk, kmin, kmax, nth(0, sc), len_m, None)
                blks1 = xa_air_r3wg_mark_cold(blocks, 0, nb, b0, hb, l_is, dset, nb0, None)
                blks2 = xa_air_opt_l_append_blks(blks1, 0, nb, cons(sblk, fblks), None)
                return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, blks2))

# local
def xa_air_r3wg_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        f1 = xa_air_r3wg_once(fn)
        if al_eq(f1, fn):
            return fn
        else:
            return xa_air_r3wg_rounds(f1, al_wrap((rem - 1)))

def xa_air_opt_r3_win_guard_fn(fn):
    return xa_air_r3wg_rounds(fn, 8)

# Multi-latch fixnum unbox, state-split, monotone-IV/arena BCE, and len-sub hoist.
# Collect `var -> (dom-bid ...)` where dominating `l.ult`/`l.ule` on `len-m` proves `|var| < 2^56`.
# local
def xa_air_r3us_domw(blocks: list[Any], b: int, nb: int, bi, pc, def_m, len_m, dm):
    if (b >= nb):
        return dm
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        okb = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool((xa_list_len(tas) >= 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                        )
                    )
                )
            )
        )
        ci = (def_m.get(xa_air_v_op_arg1(nth(0, tas))) if al_truthy(okb) else None)
        cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
        cas = (xa_air_inst_args(ci) if (al_equal(cop, "l.ult") or al_equal(cop, "l.ule")) else None)
        ok = (
            al_bool(al_num_eq(xa_list_len(cas), 2)) and
            (
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
                (
                    al_eq(xa_air_v_op_tag(nth(1, cas)), sym("var")) and
                    al_bool((xa_air_v_op_arg1(nth(1, cas)) in len_m))
                )
            )
        )
        tid = (bi.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(ok) else None)
        xv = (xa_air_v_op_arg1(nth(0, cas)) if al_truthy(ok) else "")
        tpc = (0 if (tid is None) else pc.get(tid))
        hit = (
            (
                al_bool((not (tid is None))) and
                (
                    al_equal(tpc, 1) or
                    (
                        al_equal(cop, "l.ult") and
                        (
                            al_equal(tpc, 2) and
                            al_bool((not (xa_air_r3wc_match(b, blocks, bi, pc, def_m, len_m, {}) is None)))
                        )
                    )
                )
            )
            if al_truthy(ok)
            else None
        )
        return xa_air_r3us_domw(blocks, al_wrap((b + 1)), nb, bi, pc, def_m, len_m, (map_put(dm, xv, cons(tid, dm.get(xv))) if al_truthy(hit) else dm))

# Propagate `dom-w` backward from `l.add/l.sub x (imm-i c)` (`|c| <= 1024`) and `(l.sar (l.add/l.sub b0_fix (l.shl x 3)) 3)` (only when `sw0[x] <= 61`).
# local
def xa_air_r3us_domw_add(ks, dm0, def_m, shl_m, sw0, vt, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        ins = def_m.get(k)
        op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        x0 = (xa_air_v_op_arg1(nth(0, as_)) if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= -1024) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 1024)) else ((
            lambda ai:
                (
                    lambda aop:
                        (
                            lambda aas:
                                (
                                    None
                                    if (not ((al_equal(aop, "l.add") or al_equal(aop, "l.sub")) and
                                        al_num_eq(xa_list_len(aas), 2) and
                                        al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                                        al_eq(xa_air_v_op_tag(nth(1, aas)), sym("var"))))
                                    else (
                                        lambda v0:
                                            (
                                                lambda v1:
                                                    (
                                                        lambda s0:
                                                            (
                                                                lambda s1:
                                                                    (
                                                                        lambda cand:
                                                                            (
                                                                                lambda cw:
                                                                                    (cand if ((not (cw is None)) and (cw <= 61)) else None)
                                                                            )((None if (cand is None) else sw0.get(cand)))
                                                                    )((s1 if ((not (s1 is None)) and al_truthy(xa_air_r3us_b54_p(v0, def_m, vt))) else (s0 if ((not (s0 is None)) and al_truthy(xa_air_r3us_b54_p(v1, def_m, vt))) else None)))
                                                            )(shl_m.get(v1))
                                                    )(shl_m.get(v0))
                                            )(xa_air_v_op_arg1(nth(1, aas)))
                                    )(xa_air_v_op_arg1(nth(0, aas)))
                                )
                        )((None if (ai is None) else xa_air_inst_args(ai)))
                )(("" if (ai is None) else str(xa_air_inst_op(ai))))
        )(def_m.get(xa_air_v_op_arg1(nth(0, as_)))) if (al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) else None))
        return xa_air_r3us_domw_add(tail(ks), dm0, def_m, shl_m, sw0, vt, (map_put(acc, x0, xa_append_fast(dm0.get(k), acc.get(x0))) if (not (x0 is None)) else acc))

# True when `v` is `(l.val.bits p)` for a fixnum `p` with range in `[-2^54, 2^54 - 1]`.
# local
def xa_air_r3us_b54_p(v, def_m, vt):
    ins = def_m.get(v)
    as_ = (
        xa_air_inst_args(ins)
        if ((not (ins is None)) and al_equal(str(xa_air_inst_op(ins)), "l.val.bits"))
        else None
    )
    return (
        (
            (
                lambda fs:
                    (
                        lambda rg:
                            (
                                pairp(rg) and
                                (al_bool((head(rg) >= -18014398509481984)) and al_bool((tail(rg) <= 18014398509481983)))
                            )
                    )((xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_v_has_fact_p(fs, "fix")) else None))
            )(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), vt))
            if al_eq(xa_air_v_op_tag(head(as_)), sym("var"))
            else None
        )
        if al_num_eq(xa_list_len(as_), 1)
        else None
    )

# True if any block id in `bs` dominates `b`.
# local
def xa_air_r3us_any_dom_p(bs, b: int, idom, nb: int):
    if (bs is None):
        return None
    elif al_truthy(xa_air_r1_dom_p(head(bs), b, idom, nb)):
        return True
    else:
        return xa_air_r3us_any_dom_p(tail(bs), b, idom, nb)

# Signed bit-width of operand `op` at block `b` (`<= 58` means `|op| < 2^57`).
# local
def xa_air_r3us_sw_at(op, b: int, sw_m, dom_w, idom, nb: int) -> int:
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(op)
        if (not (numberp(k) and (not f64p(k)))):
            return 64
        elif ((k >= -2147483648) and (k <= 2147483647)):
            return 32
        elif ((k >= -72057594037927936) and (k <= 72057594037927935)):
            return 57
        elif ((k >= -576460752303423488) and (k <= 576460752303423487)):
            return 61
        else:
            return 64
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(op)
        w0 = sw_m.get(vn)
        w1 = (64 if (w0 is None) else w0)
        if ((w1 > 57) and al_truthy(xa_air_r3us_any_dom_p(dom_w.get(vn), b, idom, nb))):
            return 57
        else:
            return w1
    else:
        return 64

# Signed bit-width of instruction `ins` at block `b`.
# local
def xa_air_r3us_inst_sw(ins, b: int, sw_m, dom_w, idom, nb: int, def_m, len_m, vt) -> int:
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    if (pairp(ds) and (xa_air_v_dst_name(head(ds)) in len_m)):
        return 57
    elif (al_equal(op, "l.sext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        st = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        if (al_equal(st, "i32") or al_equal(st, "i16") or al_equal(st, "i8")):
            return 32
        else:
            return 64
    elif (al_equal(op, "l.zext") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
        st = str(xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt))
        if (al_equal(st, "i16") or al_equal(st, "i8")):
            return 17
        else:
            return 64
    elif (al_equal(op, "l.sar") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        s = xa_air_v_op_arg1(nth(1, as_))
        if (al_equal(s, 3) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            vi = def_m.get(xa_air_v_op_arg1(nth(0, as_)))
            vop = ("" if (vi is None) else str(xa_air_inst_op(vi)))
            vas = (None if (vi is None) else xa_air_inst_args(vi))
            if (al_equal(vop, "l.val.bits") and pairp(vas) and al_eq(xa_air_v_op_tag(head(vas)), sym("var"))):
                rg = xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(head(vas)), vt))
                if (pairp(rg) and (head(rg) >= -18014398509481984) and (tail(rg) <= 18014398509481983)):
                    return 55
                else:
                    return 61
            elif ((al_equal(vop, "l.add") or al_equal(vop, "l.sub")) and
                al_num_eq(xa_list_len(vas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, vas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, vas)), sym("imm-i"))):
                si = def_m.get(xa_air_v_op_arg1(nth(0, vas)))
                sas = (
                    xa_air_inst_args(si)
                    if ((not (si is None)) and al_equal(str(xa_air_inst_op(si)), "l.shl"))
                    else None
                )
                c8 = xa_air_v_op_arg1(nth(1, vas))
                if (al_num_eq(xa_list_len(sas), 2) and
                    al_equal(nth(1, sas), [sym("imm-i"), 3]) and
                    al_truthy(xa_air_s3_fixnum_p(c8)) and
                    (c8 >= -8192) and
                    (c8 <= 8192) and
                    (xa_air_r3us_sw_at(nth(0, sas), b, sw_m, dom_w, idom, nb) <= 57)):
                    return 58
                else:
                    return 61
            else:
                return 61
        elif (al_truthy(xa_air_s3_fixnum_p(s)) and (s >= 3) and (s <= 60)):
            return al_wrap((64 - s))
        elif (al_truthy(xa_air_s3_fixnum_p(s)) and (s >= 1) and (s <= 2)):
            w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb)
            if (w0 <= s):
                return 1
            else:
                return al_wrap((w0 - s))
        else:
            return 64
    elif (al_equal(op, "l.and") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        m = xa_air_v_op_arg1(nth(1, as_))
        if (numberp(m) and (not f64p(m)) and (m >= 0) and (m <= 2147483647)):
            return 32
        elif (numberp(m) and (not f64p(m)) and (m >= 0) and (m <= 1152921504606846975)):
            return 61
        elif al_equal(m, -8):
            return xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb)
        else:
            return 64
    elif ((al_equal(op, "l.xor") or al_equal(op, "l.or")) and al_num_eq(xa_list_len(as_), 2)):
        w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb)
        w1 = xa_air_r3us_sw_at(nth(1, as_), b, sw_m, dom_w, idom, nb)
        if (w0 > w1):
            return w0
        else:
            return w1
    elif ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and al_num_eq(xa_list_len(as_), 2)):
        w0 = xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb)
        w1 = xa_air_r3us_sw_at(nth(1, as_), b, sw_m, dom_w, idom, nb)
        wm = (w0 if (w0 > w1) else w1)
        if (wm >= 63):
            return 64
        else:
            return al_wrap((wm + 1))
    elif (al_equal(op, "l.shl") and
        al_num_eq(xa_list_len(as_), 2) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
        (xa_air_v_op_arg1(nth(1, as_)) >= 0) and
        (xa_air_v_op_arg1(nth(1, as_)) <= 60)):
        w = al_wrap((xa_air_r3us_sw_at(nth(0, as_), b, sw_m, dom_w, idom, nb) + xa_air_v_op_arg1(nth(1, as_))))
        if (w > 64):
            return 64
        else:
            return w
    else:
        return 64

# Propagate signed bit-widths across all block params and instructions.
# local
def xa_air_r3us_sw_pass(blocks: list[Any], b: int, nb: int, sw_m, dom_w, idom, def_m, len_m, vt):
    if (b >= nb):
        return sw_m
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        s1 = (
            sw_m
            if al_num_eq(b, 0)
            else xa_air_r3us_sw_ps(xa_air_blk_params(blk), 0, str(xa_air_blk_name(blk)), blocks, nb, sw_m, dom_w, idom)
        )
        return xa_air_r3us_sw_pass(blocks, al_wrap((b + 1)), nb, xa_air_r3us_sw_is(iv, 0, al_len(iv), b, s1, dom_w, idom, nb, def_m, len_m, vt), dom_w, idom, def_m, len_m, vt)

# Update `sw-m` for `i64` block params of `bname`.
# local
def xa_air_r3us_sw_ps(ps, j: int, bname, blocks: list[Any], nb: int, sw_m, dom_w, idom):
    if (ps is None):
        return sw_m
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        w = (
            xa_air_r3us_eds_maxw(xa_air_uiv2_edges(blocks, 0, nb, bname, j, None), pn, sw_m, dom_w, idom, nb, 1, None)
            if al_equal(str(xa_air_v_param_type(p)), "i64")
            else 64
        )
        return xa_air_r3us_sw_ps(tail(ps), al_wrap((j + 1)), bname, blocks, nb, (map_put(sw_m, pn, w) if (w < 64) else sw_m), dom_w, idom)

# Max signed width across non-self incoming edges to `pn`.
# local
def xa_air_r3us_eds_maxw(eds, pn, sw_m, dom_w, idom, nb: int, mw: int, got):
    if (eds is None):
        if al_truthy(got):
            return mw
        else:
            return 64
    elif (al_eq(xa_air_v_op_tag(tail(head(eds))), sym("var")) and
        al_equal(xa_air_v_op_arg1(tail(head(eds))), pn)):
        return xa_air_r3us_eds_maxw(tail(eds), pn, sw_m, dom_w, idom, nb, mw, got)
    else:
        w = xa_air_r3us_sw_at(tail(head(eds)), head(head(eds)), sw_m, dom_w, idom, nb)
        return xa_air_r3us_eds_maxw(tail(eds), pn, sw_m, dom_w, idom, nb, (w if (w > mw) else mw), True)

# Update `sw-m` for `i64` instructions in block `b`.
# local
def xa_air_r3us_sw_is(iv: list[Any], i: int, n: int, b: int, sw_m, dom_w, idom, nb: int, def_m, len_m, vt):
    if (i >= n):
        return sw_m
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        w = (
            xa_air_r3us_inst_sw(ins, b, sw_m, dom_w, idom, nb, def_m, len_m, vt)
            if (pairp(ds) and (tail(ds) is None) and al_equal(str(xa_air_v_dst_type(head(ds))), "i64"))
            else 64
        )
        return xa_air_r3us_sw_is(iv, al_wrap((i + 1)), n, b, (map_put(sw_m, xa_air_v_dst_name(head(ds)), w) if (w < 64) else sw_m), dom_w, idom, nb, def_m, len_m, vt)

# Collect `d -> x` for every `(= d (l.shl (var x) (i 3)))` across `blocks`.
# local
def xa_air_r3us_shl3(blocks: list[Any], b: int, nb: int, m):
    if (b >= nb):
        return m
    else:
        return xa_air_r3us_shl3(blocks, al_wrap((b + 1)), nb, xa_air_r3us_shl3_is(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))), "l.shl", None, m))

# Scan `iv[i..n)` for `(want (var x) (i 3))` (`rev` maps `x -> d`, else `d -> x`).
# local
def xa_air_r3us_shl3_is(iv: list[Any], i: int, n: int, want, rev, m):
    if (i >= n):
        return m
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(str(xa_air_inst_op(ins)), want) and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_bool(al_num_eq(xa_list_len(as_), 2)) and
                        (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and al_equal(nth(1, as_), [sym("imm-i"), 3]))
                    )
                )
            )
        )
        return xa_air_r3us_shl3_is(iv, al_wrap((i + 1)), n, want, rev, (
            (
                map_put(m, xa_air_v_op_arg1(nth(0, as_)), xa_air_v_dst_name(head(ds)))
                if al_truthy(rev)
                else map_put(m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_)))
            )
            if al_truthy(ok)
            else m
        ))

# Seed entry-invariant `(l.sar v (i 3))` right after `v` in non-loop block 0 (reusing only an immediately adjacent `l.sar`).
# local
def xa_air_r3us_b0_seed(iv: list[Any], i: int, n: int, def_m, vt, tid: int, shl_m, sw_m, acc):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), shl_m, sw_m, tid]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        w = (64 if (not al_truthy(one)) else ((
            lambda m:
                (29 if (numberp(m) and (not f64p(m)) and (m >= 0) and (m <= 2147483640) and al_num_eq((m % 8), 0)) else ((
                    lambda ai:
                        (
                            lambda aas:
                                (
                                    lambda s:
                                        (al_wrap((61 - s)) if (al_truthy(xa_air_s3_fixnum_p(s)) and (s >= 10) and (s <= 56)) else 64)
                                )((
                                        xa_air_v_op_arg1(nth(1, aas))
                                        if (al_num_eq(xa_list_len(aas), 2) and al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")))
                                        else 0
                                    ))
                        )((
                                xa_air_inst_args(ai)
                                if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.sar"))
                                else None
                            ))
                )(def_m.get(xa_air_v_op_arg1(nth(0, as_)))) if (al_equal(m, -8) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) else 64))
        )(xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.and") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else (55 if (al_equal(op, "l.val.bits") and
            al_num_eq(xa_list_len(as_), 1) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
            al_truthy(xa_air_r3us_b54_p(dn, def_m, vt))) else 64)))
        nx = (al_vec_ref(iv, al_wrap((i + 1))) if ((w <= 55) and (al_wrap((i + 1)) < n)) else None)
        nx_ds = (None if (nx is None) else xa_air_inst_dsts(nx))
        adj = (
            xa_air_v_dst_name(head(nx_ds))
            if ((not (nx is None)) and
                al_equal(str(xa_air_inst_op(nx)), "l.sar") and
                pairp(nx_ds) and
                (tail(nx_ds) is None) and
                al_equal(xa_air_inst_args(nx), [[sym("var"), dn], [sym("imm-i"), 3]]))
            else None
        )
        if (w > 55):
            return xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, vt, tid, shl_m, sw_m, cons(ins, acc))
        elif (not (adj is None)):
            return xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, vt, tid, map_put(shl_m, dn, adj), map_put(sw_m, adj, w), cons(ins, acc))
        else:
            fv = xa_air_opt_fresh_var("_us0_", tid, vt)
            un = head(fv)
            return xa_air_r3us_b0_seed(iv, al_wrap((i + 1)), n, def_m, map_put(vt, un, True), tail(fv), map_put(shl_m, dn, un), map_put(sw_m, un, w), cons(
                xa_air_mk_inst(
                    [[un, "i64"]],
                    "l.sar",
                    [[sym("var"), dn], [sym("imm-i"), 3]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                cons(ins, acc)
            ))

# Unwrap `shl3`-tagged operand `op` to `(untagged-op . is-shl3-var)` when signed width at `b` is `<= maxw`.
# local
def xa_air_r3us_unwrap(op, b: int, maxw: int, shl3_m, sw_m, dom_w, idom, nb: int):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("var")):
        x = shl3_m.get(xa_air_v_op_arg1(op))
        if ((not (x is None)) and (xa_air_r3us_sw_at([sym("var"), x], b, sw_m, dom_w, idom, nb) <= maxw)):
            return cons([sym("var"), x], True)
        else:
            return None
    elif al_eq(tg, sym("imm-i")):
        k8 = xa_air_v_op_arg1(op)
        if (numberp(k8) and
            (not f64p(k8)) and
            al_num_eq((k8 % 8), 0) and
            (k8 >= -4611686018427387904) and
            (k8 <= 4611686018427387903)):
            k = al_div(k8, 8)
            if ((maxw >= 61) or ((k >= -72057594037927936) and (k <= 72057594037927935))):
                return cons([sym("imm-i"), k], None)
            else:
                return None
        else:
            return None
    else:
        return None

# Rewrite `shl3`-wrapped `l.sar 3`, singleton `(range k k)` unbox, `l.and`, and compares (never emitting new `l.shl 3`).
# local
def xa_air_r3us_rw_is(iv: list[Any], i: int, n: int, b: int, shl3_m, def_m, sw_m, dom_w, idom, nb: int, vt, tid: int, sm, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), sm, tid, chg]
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and (al_bool((tail(ds) is None)) and al_bool((xa_air_inst_facts(ins) is None))))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        src = xa_air_inst_src(ins)
        if (al_truthy(one) and
            al_equal(op, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            v = xa_air_v_op_arg1(nth(0, as_))
            ux = xa_air_r3us_unwrap(nth(0, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb)
            if ((not (ux is None)) and al_truthy(tail(ux)) and (not al_equal(xa_air_v_op_arg1(head(ux)), dn))):
                return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, map_put(sm, dn, head(ux)), acc, True)
            else:
                di = def_m.get(v)
                dop = ("" if (di is None) else str(xa_air_inst_op(di)))
                das = (None if (di is None) else xa_air_inst_args(di))
                if (al_equal(dop, "l.val.bits") and
                    pairp(das) and
                    al_eq(xa_air_v_op_tag(head(das)), sym("var")) and
                    al_truthy((
                        lambda fs:
                            (
                                lambda rg:
                                    (
                                        (xa_air_s3_fixnum_p(head(rg)) if al_equal(head(rg), tail(rg)) else None)
                                        if pairp(rg)
                                        else None
                                    )
                            )((xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_v_has_fact_p(fs, "fix")) else None))
                    )(xa_air_v_val_facts(xa_air_v_op_arg1(head(das)), vt)))):
                    return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, map_put(sm, dn, [sym("imm-i"), head(xa_air_opt_bw_range_fact(xa_air_v_val_facts(xa_air_v_op_arg1(head(das)), vt)))]), acc, True)
                elif (al_equal(dop, "l.and") and
                    al_num_eq(xa_list_len(das), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
                    (xa_air_v_op_arg1(nth(0, das)) in shl3_m) and
                    al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) and
                    al_truthy((
                        lambda m:
                            (
                                numberp(m) and
                                (
                                    al_bool((not f64p(m))) and
                                    (al_bool((m >= 0)) and (al_bool((m <= 1152921504606846975)) and al_bool(al_num_eq((m % 8), 0))))
                                )
                            )
                    )(xa_air_v_op_arg1(nth(1, das))))):
                    return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(
                        xa_air_mk_inst(
                            ds,
                            "l.and",
                            [
                                [sym("var"), shl3_m.get(xa_air_v_op_arg1(nth(0, das)))],
                                [sym("imm-i"), al_div(xa_air_v_op_arg1(nth(1, das)), 8)]
                            ],
                            None,
                            src,
                            None
                        ),
                        acc
                    ), True)
                elif ((al_equal(dop, "l.add") or al_equal(dop, "l.sub")) and al_num_eq(xa_list_len(das), 2)):
                    u0 = xa_air_r3us_unwrap(nth(0, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                    u1 = xa_air_r3us_unwrap(nth(1, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                    if ((not (u0 is None)) and (not (u1 is None)) and (al_truthy(tail(u0)) or al_truthy(tail(u1)))):
                        return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(xa_air_mk_inst(ds, dop, [head(u0), head(u1)], None, src, None), acc), True)
                    else:
                        return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
                else:
                    return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
        elif (al_truthy(one) and
            (al_equal(op, "l.eq") or
                al_equal(op, "l.ne") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge")) and
            al_num_eq(xa_list_len(as_), 2)):
            u0 = xa_air_r3us_unwrap(nth(0, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb)
            u1 = xa_air_r3us_unwrap(nth(1, as_), b, 61, shl3_m, sw_m, dom_w, idom, nb)
            if ((not (u0 is None)) and (not (u1 is None)) and (al_truthy(tail(u0)) or al_truthy(tail(u1)))):
                return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(xa_air_mk_inst(ds, op, [head(u0), head(u1)], None, src, None), acc), True)
            else:
                di = (
                    def_m.get(xa_air_v_op_arg1(nth(0, as_)))
                    if ((not (u1 is None)) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
                    else None
                )
                dop = ("" if (di is None) else str(xa_air_inst_op(di)))
                das = (None if (di is None) else xa_air_inst_args(di))
                a0u = (
                    xa_air_r3us_unwrap(nth(0, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                    if ((al_equal(dop, "l.add") or al_equal(dop, "l.sub")) and al_num_eq(xa_list_len(das), 2))
                    else None
                )
                a1u = (
                    xa_air_r3us_unwrap(nth(1, das), b, 58, shl3_m, sw_m, dom_w, idom, nb)
                    if (not (a0u is None))
                    else None
                )
                if ((not (a0u is None)) and (not (a1u is None)) and (al_truthy(tail(a0u)) or al_truthy(tail(a1u)))):
                    f1 = xa_air_opt_fresh_var("_us_", tid, vt)
                    tn = head(f1)
                    return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, map_put(vt, tn, True), tail(f1), sm, cons(
                        xa_air_mk_inst(ds, op, [[sym("var"), tn], head(u1)], None, src, None),
                        cons(xa_air_mk_inst([[tn, "i64"]], dop, [head(a0u), head(a1u)], None, src, None), acc)
                    ), True)
                else:
                    return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)
        else:
            return xa_air_r3us_rw_is(iv, al_wrap((i + 1)), n, b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, cons(ins, acc), chg)

# Apply `xa-air-r3us-rw-is` across all blocks of `fn`.
# local
def xa_air_r3us_rw_blks(blocks: list[Any], b: int, nb: int, shl3_m, def_m, sw_m, dom_w, idom, vt, tid: int, sm, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), sm, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r3us_rw_is(iv, 0, al_len(iv), b, shl3_m, def_m, sw_m, dom_w, idom, nb, vt, tid, sm, None, None)
        return xa_air_r3us_rw_blks(blocks, al_wrap((b + 1)), nb, shl3_m, def_m, sw_m, dom_w, idom, vt, nth(2, r), nth(1, r), cons(
            (
                xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    nth(0, r),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                if al_truthy(nth(3, r))
                else blk
            ),
            acc
        ), (chg if al_truthy(chg) else nth(3, r)))

# Run `rem` rounds of 61-bit signed-width-aware `shl3` unwrapping.
# local
def xa_air_r3us_rounds(fn, rem: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    if ((rem <= 0) or (nb < 2)):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        idom = nth(2, xa_air_opt_blks_pri(blocks, bi))
        pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
        def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
        len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
        shl_0 = xa_air_r3us_shl3(blocks, 0, nb, {})
        dm0 = xa_air_r3us_domw(blocks, 0, nb, bi, pc, def_m, len_m, {})
        sw0 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, {}, dm0, idom, def_m, len_m, vt), dm0, idom, def_m, len_m, vt)
        dm1 = xa_air_r3us_domw_add(map_keys(dm0), dm0, def_m, shl_0, sw0, vt, dm0)
        sw1 = xa_air_r3us_sw_pass(blocks, 0, nb, {}, dm1, idom, def_m, len_m, vt)
        sw3 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, sw1, dm1, idom, def_m, len_m, vt), dm1, idom, def_m, len_m, vt)
        b0 = blocks[0]
        b0iv = xa_air_blk_insts(b0)
        b0sr = (
            [b0iv, shl_0, sw3, 0]
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "loop-header"))
            else xa_air_r3us_b0_seed(b0iv, 0, al_len(b0iv), def_m, vt, 0, shl_0, sw3, None)
        )
        blocks0 = (
            blocks
            if al_num_eq(al_len(nth(0, b0sr)), al_len(b0iv))
            else xa_air_r2_apply_edits(
                blocks,
                0,
                nb,
                map_put({}, 0, xa_air_mk_blk(
                    0,
                    xa_air_blk_name(b0),
                    xa_air_blk_params(b0),
                    nth(0, b0sr),
                    xa_air_blk_term(b0),
                    xa_air_blk_attrs(b0)
                )),
                None
            )
        )
        r = xa_air_r3us_rw_blks(blocks0, 0, nb, nth(1, b0sr), def_m, nth(2, b0sr), dm1, idom, vt, nth(3, b0sr), {}, None, None)
        if (not al_truthy(nth(2, r))):
            return fn
        else:
            b1 = nth(0, r)
            sm = nth(1, r)
            f1 = xa_air_opt_l_cfg_dce(
                xa_air_opt_rebuild_fn(
                    fn,
                    (b1 if al_num_eq(al_len(sm), 0) else xa_air_opt_apply_subst_blks(b1, 0, nb, sm, None))
                )
            )
            if al_truthy(xa_air_opt_loop_fn_ok_p(f1)):
                return xa_air_r3us_rounds(f1, al_wrap((rem - 1)))
            else:
                return fn

# Hoist/CSE `(l.val.bits p)` strictly inside pure loop bodies `body` (never across exit calls or safepoints).
# local
def xa_air_r3us_hoist_vb_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    bi = xa_air_fn_blkidx(fn)
    if ((nb < 3) or al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if ((not al_num_eq(xa_list_len(rpo), nb)) or al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))):
            return fn
        else:
            hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, {})
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            r = xa_air_r3us_hvb_blks(blocks, 0, nb, preds_m, hm, idom, rn, it, {}, {}, {}, None)
            if (not al_truthy(nth(3, r))):
                return fn
            else:
                nfn = xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_opt_apply_subst_blks(
                        xa_air_r3us_hvb_apply(blocks, 0, nb, nth(0, r), nth(1, r), nth(2, r), None),
                        0,
                        nb,
                        nth(1, r),
                        None
                    )
                )
                if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                    return nfn
                else:
                    return fn

# Scan pure `loop-header` blocks and collect safepoint-free hoisted/CSE'd `(l.val.bits p)` defs.
# local
def xa_air_r3us_hvb_blks(blocks: list[Any], h: int, nb: int, preds_m, hm, idom, rn, it, prep_m, sub_m, drop_m, chg):
    if (h >= nb):
        return [prep_m, sub_m, drop_m, chg]
    else:
        blk = al_vec_ref(blocks, h)
        at = xa_air_blk_attrs(blk)
        backs = hm.get(h)
        body = (
            xa_air_opt_licm_body_wl(backs, map_put({}, h, True), preds_m, rn)
            if ((h > 0) and
                pairp(backs) and
                al_truthy(xa_air_v_has_attr_p(at, "loop-header")) and
                (not al_truthy(xa_air_v_has_attr_p(at, "handler"))) and
                (not (str(xa_air_blk_name(blk)) in it)) and
                pairp(xa_air_blk_params(blk)))
            else None
        )
        if ((body is None) or (not al_truthy(xa_air_r3mb_pure_body_p(map_keys(body), blocks)))):
            return xa_air_r3us_hvb_blks(blocks, al_wrap((h + 1)), nb, preds_m, hm, idom, rn, it, prep_m, sub_m, drop_m, chg)
        else:
            r = xa_air_r3us_hvb_ps(xa_air_blk_params(blk), h, body, blocks, nb, idom, prep_m, sub_m, drop_m, chg)
            return xa_air_r3us_hvb_blks(blocks, al_wrap((h + 1)), nb, preds_m, hm, idom, rn, it, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Collect hoist/CSE entries for each `val (fix)` param of pure header `h` (requires `>= 1` occurrence in `body`).
# local
def xa_air_r3us_hvb_ps(ps, h: int, body, blocks: list[Any], nb: int, idom, prep_m, sub_m, drop_m, chg):
    if (ps is None):
        return [prep_m, sub_m, drop_m, chg]
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        ok = (
            xa_air_v_has_fact_p(xa_air_v_param_facts(p), "fix")
            if al_equal(str(xa_air_v_param_type(p)), "val")
            else None
        )
        dr = (xa_air_r3us_hvb_find(blocks, 0, nb, h, body, pn, idom, None, None) if al_truthy(ok) else None)
        ds = (None if (dr is None) else head(dr))
        if ((ds is None) or
            (not al_truthy(tail(dr))) or
            ((tail(ds) is None) and al_num_eq(head(head(ds)), h))):
            return xa_air_r3us_hvb_ps(tail(ps), h, body, blocks, nb, idom, prep_m, sub_m, drop_m, chg)
        else:
            hn = xa_air_r3us_hvb_pick(ds, h, head(ds))
            kn = head(tail(hn))
            hoist = al_bool((not al_num_eq(head(hn), h)))
            return xa_air_r3us_hvb_ps(tail(ps), h, body, blocks, nb, idom, (map_put(prep_m, h, cons(tail(tail(hn)), prep_m.get(h))) if al_truthy(hoist) else prep_m), xa_air_r3us_hvb_subs(ds, kn, sub_m), (map_put(drop_m, kn, True) if al_truthy(hoist) else drop_m), True)

# Find `(l.val.bits pn)` defs strictly inside pure loop `body` blocks dominated by `h`, returning `(defs . any-in-body)`.
# local
def xa_air_r3us_hvb_find(blocks: list[Any], b: int, nb: int, h: int, body, pn, idom, acc, in_b):
    if (b >= nb):
        return cons(acc, in_b)
    else:
        ok = (xa_air_r1_dom_p(h, b, idom, nb) if (b in body) else None)
        a1 = (
            xa_air_r3us_hvb_is(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, b))), b, pn, acc)
            if al_truthy(ok)
            else acc
        )
        return xa_air_r3us_hvb_find(blocks, al_wrap((b + 1)), nb, h, body, pn, idom, a1, (in_b if al_truthy(in_b) else al_bool((not al_eq(a1, acc)))))

# Scan instructions for metadata-free `(l.val.bits pn)`.
# local
def xa_air_r3us_hvb_is(iv: list[Any], i: int, n: int, b: int, pn, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        hit = (
            al_equal(str(xa_air_inst_op(ins)), "l.val.bits") and
            (
                pairp(ds) and
                (
                    al_bool((tail(ds) is None)) and
                    (
                        al_bool((xa_air_inst_facts(ins) is None)) and
                        (
                            al_bool((xa_air_inst_attrs(ins) is None)) and
                            al_equal(xa_air_inst_args(ins), [[sym("var"), pn]])
                        )
                    )
                )
            )
        )
        return xa_air_r3us_hvb_is(iv, al_wrap((i + 1)), n, b, pn, (cons(cons(b, cons(xa_air_v_dst_name(head(ds)), ins)), acc) if al_truthy(hit) else acc))

# Pick `h`'s earliest `(l.val.bits p)` def if present (last match in `ds` since `hvb-is` prepends), else `best`.
# local
def xa_air_r3us_hvb_pick(ds, h: int, best):
    if (ds is None):
        return best
    elif al_num_eq(head(head(ds)), h):
        return xa_air_r3us_hvb_pick(tail(ds), h, head(ds))
    else:
        return xa_air_r3us_hvb_pick(tail(ds), h, best)

# Map redundant `(l.val.bits p)` dsts in `ds` to `kn`.
# local
def xa_air_r3us_hvb_subs(ds, kn, sub_m):
    if (ds is None):
        return sub_m
    else:
        dn = head(tail(head(ds)))
        return xa_air_r3us_hvb_subs(tail(ds), kn, (sub_m if al_equal(dn, kn) else map_put(sub_m, dn, [sym("var"), kn])))

# Apply hoisted/CSE'd `(l.val.bits p)` edits across `blocks`.
# local
def xa_air_r3us_hvb_apply(blocks: list[Any], b: int, nb: int, prep_m, sub_m, drop_m, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        pr = prep_m.get(b)
        kept = xa_air_r3us_hvb_flt(iv, 0, al_len(iv), sub_m, drop_m, None)
        return xa_air_r3us_hvb_apply(blocks, al_wrap((b + 1)), nb, prep_m, sub_m, drop_m, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_list_to_vec((kept if (pr is None) else xa_append_fast(reverse(pr), kept))),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Filter out hoisted or CSE'd `(l.val.bits p)` instructions.
# local
def xa_air_r3us_hvb_flt(iv: list[Any], i: int, n: int, sub_m, drop_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(iv, i)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else "")
        return xa_air_r3us_hvb_flt(iv, al_wrap((i + 1)), n, sub_m, drop_m, (acc if ((dn in sub_m) or (dn in drop_m)) else cons(ins, acc)))

# Public Pass 1 entry: safepoint-free `l.val.bits` hoist, multi-latch `uiv2` (skipping `call.rt` rebox `uiv2xv_`), and `shl3` unwrap.
def xa_air_opt_r3_ml_unbox_iv_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        f1 = xa_air_r3us_hoist_vb_fn(fn)
        f2a = head(xa_air_opt_uiv2_fn_ex(f1))
        f2 = (
            f1
            if (al_eq(f2a, f1) or
                (xa_air_r3ml_scan_blks(xa_air_fn_blocks(f2a), 0, al_len(xa_air_fn_blocks(f2a)), sym("uivx"), 0) > 0))
            else f2a
        )
        return xa_air_r3us_rounds((f1 if al_eq(f2, f1) else xa_air_opt_l_fn_core(f2)), 3)

# Shared cold-marker + preheader replacement for `r3ss-peel-entry` and `r3mb-ver`.
# local
def xa_air_r3ml_mark_cold(blocks: list[Any], b: int, nb: int, h: int, flag, pre: int, npre, dset, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        cat1 = (at if al_truthy(xa_air_v_has_attr_p(at, "cold")) else cons("cold", at))
        nbk = (npre if al_num_eq(b, pre) else (xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cons(flag, cat1)
        ) if al_num_eq(b, h) else (xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            xa_air_blk_term(blk),
            cat1
        ) if (b in dset) else blk)))
        return xa_air_r3ml_mark_cold(blocks, al_wrap((b + 1)), nb, h, flag, pre, npre, dset, cons(nbk, acc))

# Shared `dset` cloner for `r3ss-peel-entry` (`sp = nil`) and `r3mb-ver` (folds strictly inside `body`).
# local
def xa_air_r3ml_clone(bids, h: int, flag, blocks: list[Any], vren, bset_n, sfx, sp, body, idom, nb: int, def_m, acc):
    if (bids is None):
        return reverse(acc)
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_blk_insts(blk)
        iv1 = (
            xa_air_r3mb_fold_is(iv0, 0, al_len(iv0), b, sp, idom, nb, def_m, None)
            if ((not (sp is None)) and (b in body))
            else iv0
        )
        nis = xa_air_r2u_ren_insts(iv1, 0, al_len(iv1), vren, bset_n, "", "", sfx, None)
        nps = xa_air_r2u_ren_dsts(xa_air_blk_params(blk), vren, None)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r2u_ren_ops(xa_air_term_args(tm), vren, bset_n, "", "", sfx, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        nat = (cons(flag, xa_air_blk_attrs(blk)) if al_num_eq(b, h) else xa_air_blk_attrs(blk))
        return xa_air_r3ml_clone(tail(bids), h, flag, blocks, vren, bset_n, sfx, sp, body, idom, nb, def_m, cons(xa_air_mk_blk(-1, (str(xa_air_blk_name(blk)) + sfx), nps, nis, ntm, nat), acc))

# Drop block params whose non-self incoming edges all carry the same dominating operand.
# local
def xa_air_r3ss_elim_inv(fn, rem: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    if ((rem <= 0) or (nb < 3)):
        return fn
    else:
        idom = nth(2, xa_air_opt_blks_pri(blocks, bi))
        it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
        f1 = xa_air_r3ss_ei_scan(fn, blocks, 1, nb, idom, it, frefs, vt)
        if al_eq(f1, fn):
            return fn
        else:
            return xa_air_r3ss_elim_inv(f1, al_wrap((rem - 1)))

# Scan blocks `b..nb-1` for invariant block params and substitute them out.
# local
def xa_air_r3ss_ei_scan(fn, blocks: list[Any], b: int, nb: int, idom, it, frefs, vt):
    if (b >= nb):
        return fn
    else:
        blk = al_vec_ref(blocks, b)
        bn = str(xa_air_blk_name(blk))
        ps = xa_air_blk_params(blk)
        at = xa_air_blk_attrs(blk)
        if ((ps is None) or al_truthy(xa_air_v_has_attr_p(at, "handler")) or (bn in it)):
            return xa_air_r3ss_ei_scan(fn, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)
        else:
            r = xa_air_r3ss_ei_part(ps, 0, b, bn, blocks, nb, idom, frefs, vt, {}, {}, None)
            if al_num_eq(al_len(nth(0, r)), 0):
                return xa_air_r3ss_ei_scan(fn, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)
            else:
                nbk = xa_air_mk_blk(b, xa_air_blk_name(blk), nth(2, r), xa_air_blk_insts(blk), xa_air_blk_term(blk), at)
                b1 = xa_air_r3ss_drop_edges(xa_air_r2_apply_edits(blocks, 0, nb, map_put({}, b, nbk), None), 0, nb, bn, nth(0, r), None)
                nfn = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_opt_apply_subst_blks(b1, 0, nb, nth(1, r), None)))
                if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                    return nfn
                else:
                    return xa_air_r3ss_ei_scan(fn, blocks, al_wrap((b + 1)), nb, idom, it, frefs, vt)

# Partition `ps` into `(list drop-idx-m sub-m kept-ps)`.
# local
def xa_air_r3ss_ei_part(ps, j: int, b: int, bn, blocks: list[Any], nb: int, idom, frefs, vt, dm, sm, kept):
    if (ps is None):
        return [dm, sm, reverse(kept)]
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        v = (
            None
            if (pn in frefs)
            else xa_air_r3ss_ei_same(xa_air_uiv2_edges(blocks, 0, nb, bn, j, None), pn, None)
        )
        ok = (
            (
                True
                if al_eq(xa_air_v_op_tag(v), sym("imm-i"))
                else (
                    (
                        lambda db:
                            (
                                (True if (db < 0) else (xa_air_r1_dom_p(db, b, idom, nb) if (not al_num_eq(db, b)) else None))
                                if (not (db is None))
                                else None
                            )
                    )(nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(v), vt)))
                    if al_eq(xa_air_v_op_tag(v), sym("var"))
                    else None
                )
            )
            if (not (v is None))
            else None
        )
        return xa_air_r3ss_ei_part(tail(ps), al_wrap((j + 1)), b, bn, blocks, nb, idom, frefs, vt, (map_put(dm, j, True) if al_truthy(ok) else dm), (map_put(sm, pn, v) if al_truthy(ok) else sm), (kept if al_truthy(ok) else cons(p, kept)))

# Return the single non-self operand shared by all edges in `eds`, or nil.
# local
def xa_air_r3ss_ei_same(eds, pn, cur):
    if (eds is None):
        return cur
    else:
        a = tail(head(eds))
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pn)):
            return xa_air_r3ss_ei_same(tail(eds), pn, cur)
        elif ((cur is None) or al_equal(a, cur)):
            return xa_air_r3ss_ei_same(tail(eds), pn, a)
        else:
            return None

# Drop arg indices in `dm` from every `blk-ref` to `bn`.
# local
def xa_air_r3ss_drop_edges(blocks: list[Any], b: int, nb: int, bn, dm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        ntm = (
            None
            if (tm is None)
            else xa_air_mk_term(
                xa_air_term_op(tm),
                xa_air_r3ss_drop_ops(xa_air_term_args(tm), bn, dm, None),
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
        )
        return xa_air_r3ss_drop_edges(blocks, al_wrap((b + 1)), nb, bn, dm, cons(
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                ntm,
                xa_air_blk_attrs(blk)
            ),
            acc
        ))

# Rewrite `blk-ref`/`sw-arm` args targeting `bn` by dropping indices in `dm`.
# local
def xa_air_r3ss_drop_ops(ops, bn, dm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        no = ([sym("blk-ref"), xa_air_v_op_arg1(o), xa_air_r3ss_flt(nth(2, o), 0, dm, True, None)] if (al_eq(tg, sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), bn)) else ([
            sym("sw-arm"),
            nth(1, o),
            [sym("blk-ref"), xa_air_v_op_arg1(nth(2, o)), xa_air_r3ss_flt(nth(2, nth(2, o)), 0, dm, True, None)]
        ] if (al_eq(tg, sym("sw-arm")) and al_equal(str(xa_air_v_op_arg1(nth(2, o))), bn)) else o))
        return xa_air_r3ss_drop_ops(tail(ops), bn, dm, cons(no, acc))

# Keep elements of `xs` where `(has m j)` matches `(not neg)`.
# local
def xa_air_r3ss_flt(xs, j: int, m, neg, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_r3ss_flt(tail(xs), al_wrap((j + 1)), m, neg, (
            cons(head(xs), acc)
            if al_truthy((al_bool((not (j in m))) if al_truthy(neg) else al_bool((j in m))))
            else acc
        ))

# Map `H`'s param names to indices (nil if any param is referenced in a fact).
# local
def xa_air_r3ss_pidx(ps, j: int, frefs, m):
    if (ps is None):
        return m
    else:
        pn = xa_air_v_param_name(head(ps))
        if (pn in frefs):
            return None
        else:
            return xa_air_r3ss_pidx(tail(ps), al_wrap((j + 1)), frefs, map_put(m, pn, j))

# Verify every use of `p-idx` keys outside `h` lies in `dom_t` or `dom_f`, returning `(lt-m . lf-m)` or nil.
# local
def xa_air_r3ss_chk_uses(blocks: list[Any], b: int, nb: int, h: int, p_idx, dt, df, lt, lf):
    if (b >= nb):
        return cons(lt, lf)
    elif al_num_eq(b, h):
        return xa_air_r3ss_chk_uses(blocks, al_wrap((b + 1)), nb, h, p_idx, dt, df, lt, lf)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        r1 = xa_air_r3ss_cu_is(iv, 0, al_len(iv), p_idx, al_bool((b in dt)), al_bool((b in df)), lt, lf)
        r2 = (
            r1
            if ((r1 is None) or (tm is None))
            else xa_air_r3ss_cu_ops(xa_air_term_args(tm), p_idx, al_bool((b in dt)), al_bool((b in df)), head(r1), tail(r1))
        )
        if (r2 is None):
            return None
        else:
            return xa_air_r3ss_chk_uses(blocks, al_wrap((b + 1)), nb, h, p_idx, dt, df, head(r2), tail(r2))

# Check instruction args in one block for `xa-air-r3ss-chk-uses`.
# local
def xa_air_r3ss_cu_is(iv: list[Any], i: int, n: int, p_idx, in_t, in_f, lt, lf):
    if (i >= n):
        return cons(lt, lf)
    else:
        r = xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, in_t, in_f, lt, lf)
        if (r is None):
            return None
        else:
            return xa_air_r3ss_cu_is(iv, al_wrap((i + 1)), n, p_idx, in_t, in_f, head(r), tail(r))

# Record `lt`/`lf` liveness of `p-idx` keys across operand list `ops`.
# local
def xa_air_r3ss_cu_ops(ops, p_idx, in_t, in_f, lt, lf):
    if (ops is None):
        return cons(lt, lf)
    else:
        o = head(ops)
        tg = xa_air_v_op_tag(o)
        if al_eq(tg, sym("var")):
            idx = p_idx.get(xa_air_v_op_arg1(o))
            if ((idx is None) or (idx < 0)):
                if ((not (idx is None)) and (not al_truthy(in_t)) and (not al_truthy(in_f))):
                    return None
                else:
                    return xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, lt, lf)
            elif ((not al_truthy(in_t)) and (not al_truthy(in_f))):
                return None
            else:
                return xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, (map_put(lt, idx, True) if al_truthy(in_t) else lt), (map_put(lf, idx, True) if al_truthy(in_f) else lf))
        elif al_eq(tg, sym("blk-ref")):
            return xa_air_r3ss_cu_ops(xa_append_fast(nth(2, o), tail(ops)), p_idx, in_t, in_f, lt, lf)
        elif al_eq(tg, sym("sw-arm")):
            return xa_air_r3ss_cu_ops(cons(nth(2, o), tail(ops)), p_idx, in_t, in_f, lt, lf)
        else:
            return xa_air_r3ss_cu_ops(tail(ops), p_idx, in_t, in_f, lt, lf)

# Build renamed params + subst-map for one split arm (`lm`).
# local
def xa_air_r3ss_mk_arm_ps(hps, j: int, lm, sfx, vt, ps, sm):
    if (hps is None):
        return cons(reverse(ps), sm)
    elif (not (j in lm)):
        return xa_air_r3ss_mk_arm_ps(tail(hps), al_wrap((j + 1)), lm, sfx, vt, ps, sm)
    else:
        p = head(hps)
        pn = xa_air_v_param_name(p)
        nn = xa_air_opt_loop_fresh_blk((pn + sfx), "", j, vt, {})
        return xa_air_r3ss_mk_arm_ps(tail(hps), al_wrap((j + 1)), lm, sfx, map_put(vt, nn, True), cons([nn, xa_air_v_param_type(p), xa_air_v_param_facts(p)], ps), map_put(sm, pn, [sym("var"), nn]))

# Static arm `'t`, `'f`, or `'u` for edge from `pb` passing `arg` to dispatch `(cmp pd k)`.
# local
def xa_air_r3ss_edge_dir(arg, pb: int, cmp, pd, k, dt, df, def_m, sw_m, dm, idom, nb: int):
    if (al_eq(xa_air_v_op_tag(arg), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(arg)))):
        v = xa_air_v_op_arg1(arg)
        if al_truthy((al_bool(al_num_eq(v, k)) if al_equal(cmp, "l.eq") else (al_bool((not al_num_eq(v, k))) if al_equal(cmp, "l.ne") else (al_bool((v < k)) if al_equal(cmp, "l.lt") else (al_bool((v <= k)) if al_equal(cmp, "l.le") else (al_bool((v > k)) if al_equal(cmp, "l.gt") else (al_bool((v >= k)) if al_equal(cmp, "l.ge") else None))))))):
            return True
        else:
            return sym("f")
    elif (al_eq(xa_air_v_op_tag(arg), sym("var")) and al_equal(xa_air_v_op_arg1(arg), pd)):
        if (pb in dt):
            return True
        elif (pb in df):
            return sym("f")
        else:
            return sym("u")
    elif (al_eq(xa_air_v_op_tag(arg), sym("var")) and
        (xa_air_r3us_sw_at([sym("var"), pd], pb, sw_m, dm, idom, nb) <= 61)):
        ins = def_m.get(xa_air_v_op_arg1(arg))
        iop = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        d = (
            (
                al_wrap((0 - xa_air_v_op_arg1(nth(1, as_))))
                if al_equal(iop, "l.sub")
                else xa_air_v_op_arg1(nth(1, as_))
            )
            if ((al_equal(iop, "l.add") or al_equal(iop, "l.sub")) and
                al_num_eq(xa_list_len(as_), 2) and
                al_equal(nth(0, as_), [sym("var"), pd]) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
                (xa_air_v_op_arg1(nth(1, as_)) >= -16) and
                (xa_air_v_op_arg1(nth(1, as_)) <= 16))
            else 0
        )
        if ((d > 0) and (pb in dt) and (al_equal(cmp, "l.gt") or al_equal(cmp, "l.ge"))):
            return True
        elif ((d > 0) and (pb in df) and (al_equal(cmp, "l.lt") or al_equal(cmp, "l.le"))):
            return sym("f")
        elif ((d < 0) and (pb in dt) and (al_equal(cmp, "l.lt") or al_equal(cmp, "l.le"))):
            return True
        elif ((d < 0) and (pb in df) and (al_equal(cmp, "l.gt") or al_equal(cmp, "l.ge"))):
            return sym("f")
        else:
            return sym("u")
    else:
        return sym("u")

# Redirect one `blk-ref` targeting `H` in block `pb`, returning `(list new-op ht-ed hf-ed)`.
# local
def xa_air_r3ss_rw_one(o, pb: int, st, ht_ed, hf_ed):
    if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(str(xa_air_v_op_arg1(o)), st[1])):
        as_ = nth(2, o)
        dir = xa_air_r3ss_edge_dir(nth(st[6], as_), pb, st[7], st[8], st[9], st[10], st[11], st[18], st[19], st[20], st[21], st[22])
        if al_eq(dir, True):
            return [[sym("blk-ref"), st[3], xa_air_r3ss_flt(as_, 0, st[12], None, None)], True, hf_ed]
        elif al_eq(dir, sym("f")):
            return [[sym("blk-ref"), st[5], xa_air_r3ss_flt(as_, 0, st[13], None, None)], ht_ed, True]
        else:
            return [o, ht_ed, hf_ed]
    else:
        return [o, ht_ed, hf_ed]

# Redirect `blk-ref` edges to `H` in block `pb`, returning `(list ops ht-ed hf-ed)`.
# local
def xa_air_r3ss_rw_ops(ops, pb: int, st, ht_ed, hf_ed, acc):
    if (ops is None):
        return [reverse(acc), ht_ed, hf_ed]
    else:
        o = head(ops)
        r = (
            (
                lambda r1:
                    [[sym("sw-arm"), nth(1, o), nth(0, r1)], nth(1, r1), nth(2, r1)]
            )(xa_air_r3ss_rw_one(nth(2, o), pb, st, ht_ed, hf_ed))
            if al_eq(xa_air_v_op_tag(o), sym("sw-arm"))
            else xa_air_r3ss_rw_one(o, pb, st, ht_ed, hf_ed)
        )
        return xa_air_r3ss_rw_ops(tail(ops), pb, st, nth(1, r), nth(2, r), cons(nth(0, r), acc))

# True when prefix insts `iv[i..end)` are pure metadata-free scalar ops not in `frefs`/`skip`.
# local
def xa_air_r3ss_pfx_ok(iv: list[Any], i: int, end: int, frefs, skip):
    if (i >= end):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and
            (tail(ds) is None) and
            (xa_air_inst_facts(ins) is None) and
            (xa_air_inst_attrs(ins) is None) and
            (not (xa_air_v_dst_name(head(ds)) in frefs)) and
            (not al_equal(xa_air_v_dst_name(head(ds)), skip)) and
            (al_equal(op, "l.shl") or
                al_equal(op, "l.sar") or
                al_equal(op, "l.and") or
                al_equal(op, "l.or") or
                al_equal(op, "l.xor") or
                al_equal(op, "l.add") or
                al_equal(op, "l.sub") or
                al_equal(op, "l.val.bits"))):
            return xa_air_r3ss_pfx_ok(iv, al_wrap((i + 1)), end, frefs, skip)
        else:
            return None

# Clone prefix insts `iv[i..end)` with fresh dsts for one split arm, updating `sm`.
# local
def xa_air_r3ss_clone_pfx(iv: list[Any], i: int, end: int, sfx, vt, sm, acc):
    if (i >= end):
        return cons(reverse(acc), sm)
    else:
        ins = al_vec_ref(iv, i)
        d0 = head(xa_air_inst_dsts(ins))
        dn = xa_air_v_dst_name(d0)
        ndn = xa_air_opt_loop_fresh_blk((dn + sfx), "", i, vt, {})
        return xa_air_r3ss_clone_pfx(iv, al_wrap((i + 1)), end, sfx, map_put(vt, ndn, True), map_put(sm, dn, [sym("var"), ndn]), cons(
            xa_air_mk_inst(
                [[ndn, xa_air_v_dst_type(d0)]],
                xa_air_inst_op(ins),
                xa_air_opt_subst_ops(xa_air_inst_args(ins), sm, None),
                None,
                xa_air_inst_src(ins),
                None
            ),
            acc
        ))

# Add prefix dsts (`-1`) into `p-idx` or mark prefix-referenced header params live in `m`.
# local
def xa_air_r3ss_pfx_scan(iv: list[Any], i: int, end: int, p_idx, mode, m):
    if (i >= end):
        return m
    else:
        return xa_air_r3ss_pfx_scan(iv, al_wrap((i + 1)), end, p_idx, mode, (
            map_put(m, xa_air_v_dst_name(head(xa_air_inst_dsts(al_vec_ref(iv, i)))), -1)
            if al_eq(mode, sym("idx"))
            else head(xa_air_r3ss_cu_ops(xa_air_inst_args(al_vec_ref(iv, i)), p_idx, True, None, m, m))
        ))

# Rewrite all blocks for one dispatch state-split of header `h`.
# local
def xa_air_r3ss_rw_blks(blocks: list[Any], b: int, nb: int, st, ht_ed, hf_ed, acc):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), ht_ed, hf_ed]
    else:
        blk = al_vec_ref(blocks, b)
        iv0 = xa_air_blk_insts(blk)
        tm0 = xa_air_blk_term(blk)
        h = st[0]
        bt = st[2]
        bf = st[4]
        lsm = (st[16] if (b in st[10]) else (st[17] if (b in st[11]) else None))
        iv0b = (xa_air_list_to_vec([al_vec_ref(iv0, al_wrap((al_len(iv0) - 1)))]) if al_num_eq(b, h) else (xa_air_list_to_vec(xa_append_fast(st[23], reverse(xa_air_opt_gvn_prefix(iv0, 0, al_len(iv0), None)))) if (al_num_eq(b, bt) and pairp(st[23])) else (xa_air_list_to_vec(xa_append_fast(st[24], reverse(xa_air_opt_gvn_prefix(iv0, 0, al_len(iv0), None)))) if (al_num_eq(b, bf) and pairp(st[24])) else iv0)))
        iv1 = (iv0b if (lsm is None) else xa_air_opt_subst_insts_if_changed(iv0b, 0, al_len(iv0b), lsm))
        tm1 = (tm0 if ((tm0 is None) or (lsm is None)) else xa_air_opt_subst_term(tm0, lsm))
        tr = ((
            lambda hvs:
                [
                    xa_air_mk_term(
                        "br",
                        [
                            head(xa_air_term_args(tm0)),
                            [sym("blk-ref"), st[3], xa_air_r3ss_flt(hvs, 0, st[12], None, None)],
                            [sym("blk-ref"), st[5], xa_air_r3ss_flt(hvs, 0, st[13], None, None)]
                        ],
                        xa_air_term_src(tm0),
                        xa_air_term_attrs(tm0)
                    ),
                    ht_ed,
                    hf_ed
                ]
        )(xa_air_opt_loop_param_vars(xa_air_blk_params(blk), None)) if al_num_eq(b, h) else ([None, ht_ed, hf_ed] if (tm1 is None) else (
            lambda rr:
                [
                    xa_air_mk_term(xa_air_term_op(tm1), nth(0, rr), xa_air_term_src(tm1), xa_air_term_attrs(tm1)),
                    nth(1, rr),
                    nth(2, rr)
                ]
        )(xa_air_r3ss_rw_ops(xa_air_term_args(tm1), b, st, ht_ed, hf_ed, None))))
        nps = (st[14] if al_num_eq(b, bt) else (st[15] if al_num_eq(b, bf) else xa_air_blk_params(blk)))
        at0 = xa_air_blk_attrs(blk)
        nat = (
            cons("loop-header", at0)
            if ((al_num_eq(b, bt) or al_num_eq(b, bf)) and
                (not al_truthy(xa_air_v_has_attr_p(at0, "loop-header"))))
            else at0
        )
        return xa_air_r3ss_rw_blks(blocks, al_wrap((b + 1)), nb, st, nth(1, tr), nth(2, tr), cons(xa_air_mk_blk(b, xa_air_blk_name(blk), nps, iv1, nth(0, tr), nat), acc))

# Strip `"loop-header"` from split arms that received zero redirected edges.
# local
def xa_air_r3ss_fix_lh(blocks: list[Any], bt: int, ht_ed, bf: int, hf_ed):
    e0 = (
        {}
        if al_truthy(ht_ed)
        else (
            lambda bk:
                map_put({}, bt, xa_air_mk_blk(
                    bt,
                    xa_air_blk_name(bk),
                    xa_air_blk_params(bk),
                    xa_air_blk_insts(bk),
                    xa_air_blk_term(bk),
                    xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), None)
                ))
        )(al_vec_ref(blocks, bt))
    )
    e1 = (
        e0
        if al_truthy(hf_ed)
        else (
            lambda bk:
                map_put(e0, bf, xa_air_mk_blk(
                    bf,
                    xa_air_blk_name(bk),
                    xa_air_blk_params(bk),
                    xa_air_blk_insts(bk),
                    xa_air_blk_term(bk),
                    xa_air_r3ss_rm_lh(xa_air_blk_attrs(bk), None)
                ))
        )(al_vec_ref(blocks, bf))
    )
    if al_num_eq(al_len(e1), 0):
        return blocks
    else:
        return xa_air_r2_apply_edits(blocks, 0, al_len(blocks), e1, None)

# Remove `"loop-header"` from an attribute list.
# local
def xa_air_r3ss_rm_lh(at, acc):
    if (at is None):
        return reverse(acc)
    elif al_equal(head(at), "loop-header"):
        return xa_air_r3ss_rm_lh(tail(at), acc)
    else:
        return xa_air_r3ss_rm_lh(tail(at), cons(head(at), acc))

# Count back-edges in `eds` passing constant `(i k)`.
# local
def xa_air_r3ss_cnt_eq_t(eds, body, k, nt: int) -> int:
    if (eds is None):
        return nt
    else:
        e = head(eds)
        return xa_air_r3ss_cnt_eq_t(tail(eds), body, k, (
            al_wrap((nt + 1))
            if ((head(e) in body) and
                al_eq(xa_air_v_op_tag(tail(e)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(tail(e)), k))
            else nt
        ))

# Preheader dispatch specialization for unknown-entry `pre -> H` when `>= 2` back-edges pass `(i k)`.
# local
def xa_air_r3ss_peel_entry(fn, blocks: list[Any], nb: int, h: int, hnm, dp: int, k, preds_m, hm, bi, idom, rn, it, vt):
    hb = al_vec_ref(blocks, h)
    hat = xa_air_blk_attrs(hb)
    fat = xa_air_fn_attrs(fn)
    body = xa_air_opt_licm_body_wl(hm.get(h), map_put({}, h, True), preds_m, rn)
    outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
    pre = (
        head(outs)
        if (pairp(outs) and
            (tail(outs) is None) and
            (not al_num_eq(head(outs), h)) and
            (not al_truthy(xa_air_v_has_attr_p(hat, "r3ss-peeled"))) and
            (not al_truthy(xa_air_v_has_attr_p(hat, "cold"))) and
            (not al_truthy(xa_air_v_has_attr_p(fat, "opt-size"))) and
            (not al_truthy(xa_air_v_has_attr_p(fat, "wproof-body"))) and
            (nb <= 800))
        else -1
    )
    pre_ea = (xa_air_opt_loop_edge_args(al_vec_ref(blocks, pre), hnm) if (pre >= 0) else sym("no"))
    need = (
        al_bool((pre >= 0)) and
        (
            pairp(pre_ea) and
            (
                al_bool((not (nth(dp, pre_ea) is None))) and
                (
                    al_bool((not al_eq(xa_air_v_op_tag(nth(dp, pre_ea)), sym("imm-i")))) and
                    al_bool((xa_air_r3ss_cnt_eq_t(xa_air_uiv2_edges(blocks, 0, nb, hnm, dp, None), body, k, 0) >= 2))
                )
            )
        )
    )
    dsr = (xa_air_r3wg_dom_set(blocks, 0, nb, h, idom, it, {}, 0) if al_truthy(need) else None)
    dset = (head(dsr) if ((not (dsr is None)) and (tail(dsr) <= 500)) else None)
    dks = (None if (dset is None) else map_keys(dset))
    db = (None if (dset is None) else xa_air_r3wg_dset(dks, -1, 0, blocks, {}, {}))
    ok = (
        (
            xa_air_r2u_facts_clean_p(fn, blocks, head(db))
            if al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, dset, head(db)))
            else None
        )
        if (not (db is None))
        else None
    )
    if (not al_truthy(ok)):
        return None
    else:
        sfx = xa_air_r2_pick_sfx("_sp", map_keys(head(db)), map_keys(tail(db)), vt, bi, 0)
        vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
        dp_nm = xa_air_opt_loop_fresh_blk((hnm + "_spd"), "", h, bi, {})
        dps = head(xa_air_r3ss_mk_arm_ps(xa_air_blk_params(hb), 0, xa_air_r3mb_all_slots(xa_air_blk_params(hb), 0, {}), "_sdp", vt, None, {}))
        dpvs = xa_air_opt_loop_param_vars(dps, None)
        cnm = head(xa_air_opt_fresh_var("_spc_", 0, vt))
        dblk = xa_air_mk_blk(
            -1,
            dp_nm,
            dps,
            xa_air_list_to_vec([xa_air_mk_inst([[cnm, "b1"]], "l.eq", [nth(dp, dpvs), [sym("imm-i"), k]], None, None, None)]),
            xa_air_mk_term(
                "br",
                [
                    [sym("var"), cnm],
                    [sym("blk-ref"), (hnm + sfx), xa_air_uiv_set_nth(dpvs, dp, [sym("imm-i"), k], None)],
                    [sym("blk-ref"), hnm, dpvs]
                ],
                None,
                None
            ),
            None
        )
        fblks = xa_air_r3ml_clone(dks, h, "r3ss-peeled", blocks, vren, tail(db), sfx, None, None, None, nb, None, None)
        npre = xa_air_opt_loop_retarget(al_vec_ref(blocks, pre), map_put({}, hnm, dp_nm), None, None)
        f1 = xa_air_opt_l_fn_core(
            xa_air_opt_rebuild_fn(
                fn,
                xa_air_opt_l_append_blks(
                    xa_air_r3ml_mark_cold(blocks, 0, nb, h, "r3ss-peeled", pre, npre, dset, None),
                    0,
                    nb,
                    cons(dblk, fblks),
                    None
                )
            )
        )
        if al_truthy(xa_air_opt_loop_fn_ok_p(f1)):
            return f1
        else:
            return None

# Try state-splitting the first eligible dispatch loop-header in `hdrs`.
# local
def xa_air_r3ss_scan(hdrs, fn, blocks: list[Any], nb: int, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt):
    if (hdrs is None):
        return None
    else:
        h = head(hdrs)
        hb = al_vec_ref(blocks, h)
        hat = xa_air_blk_attrs(hb)
        hnm = str(xa_air_blk_name(hb))
        his = xa_air_blk_insts(hb)
        ni = al_len(his)
        htm = xa_air_blk_term(hb)
        hps = xa_air_blk_params(hb)
        ok0 = (
            (
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(hat, "lv-bce-fh")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(hat, "handler")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(hat, "cold")))) and
                            (
                                al_bool((not (hnm in it))) and
                                (
                                    al_bool((ni >= 1)) and
                                    (
                                        al_bool((ni <= 5)) and
                                        (
                                            pairp(hps) and
                                            (
                                                al_bool((not (htm is None))) and
                                                (al_equal(str(xa_air_term_op(htm)), "br") and al_bool((xa_air_term_attrs(htm) is None)))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
                if al_truthy(xa_air_v_has_attr_p(hat, "loop-header"))
                else None
            )
            if (h > 0)
            else None
        )
        if (not al_truthy(ok0)):
            return xa_air_r3ss_scan(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
        else:
            ci = al_vec_ref(his, al_wrap((ni - 1)))
            cmp = str(xa_air_inst_op(ci))
            cas = xa_air_inst_args(ci)
            cds = xa_air_inst_dsts(ci)
            tas = xa_air_term_args(htm)
            p_idx0 = xa_air_r3ss_pidx(hps, 0, frefs, {})
            ok1 = (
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
                                                            al_bool(al_num_eq(xa_list_len(tas), 3)) and
                                                            (
                                                                al_equal(nth(0, tas), [sym("var"), xa_air_v_dst_name(head(cds))]) and
                                                                (
                                                                    al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                                                                    (
                                                                        al_bool((nth(2, nth(1, tas)) is None)) and
                                                                        (al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) and al_bool((nth(2, nth(2, tas)) is None)))
                                                                    )
                                                                )
                                                            )
                                                        )
                                                        if al_truthy(xa_air_r3ss_pfx_ok(his, 0, al_wrap((ni - 1)), frefs, xa_air_v_op_arg1(nth(0, cas))))
                                                        else None
                                                    )
                                                    if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas))))
                                                    else None
                                                )
                                                if al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))
                                                else None
                                            )
                                            if (xa_air_v_op_arg1(nth(0, cas)) in p_idx0)
                                            else None
                                        )
                                        if al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(cas), 2)
                                    else None
                                )
                                if (al_equal(cmp, "l.eq") or
                                    al_equal(cmp, "l.ne") or
                                    al_equal(cmp, "l.lt") or
                                    al_equal(cmp, "l.le") or
                                    al_equal(cmp, "l.gt") or
                                    al_equal(cmp, "l.ge"))
                                else None
                            )
                            if al_equal(ucnt_m.get(xa_air_v_dst_name(head(cds))), 1)
                            else None
                        )
                        if (tail(cds) is None)
                        else None
                    )
                    if pairp(cds)
                    else None
                )
                if (not (p_idx0 is None))
                else None
            )
            btnm = (str(xa_air_v_op_arg1(nth(1, tas))) if al_truthy(ok1) else "")
            bfnm = (str(xa_air_v_op_arg1(nth(2, tas))) if al_truthy(ok1) else "")
            bt = (bi.get(btnm) if al_truthy(ok1) else None)
            bf = (bi.get(bfnm) if al_truthy(ok1) else None)
            ok2 = (
                (
                    al_bool((not (bt is None))) and
                    (
                        al_bool((not (bf is None))) and
                        (
                            al_bool((not al_num_eq(bt, h))) and
                            (
                                al_bool((not al_num_eq(bf, h))) and
                                (
                                    al_bool((not al_num_eq(bt, bf))) and
                                    (
                                        al_equal(pc.get(bt), 1) and
                                        (
                                            al_equal(pc.get(bf), 1) and
                                            (
                                                al_bool((xa_air_blk_params(al_vec_ref(blocks, bt)) is None)) and
                                                (
                                                    al_bool((xa_air_blk_params(al_vec_ref(blocks, bf)) is None)) and
                                                    (
                                                        al_bool((not (btnm in it))) and
                                                        (
                                                            al_bool((not (bfnm in it))) and
                                                            (
                                                                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "handler")))) and
                                                                (
                                                                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "handler")))) and
                                                                    (
                                                                        al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bt)), "loop-header")))) and
                                                                        al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, bf)), "loop-header"))))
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
                if al_truthy(ok1)
                else None
            )
            dt = (head(xa_air_r3wg_dom_set(blocks, 0, nb, bt, idom, it, {}, 0)) if al_truthy(ok2) else None)
            df = (head(xa_air_r3wg_dom_set(blocks, 0, nb, bf, idom, it, {}, 0)) if al_truthy(ok2) else None)
            cu = (
                xa_air_r3ss_chk_uses(blocks, 0, nb, h, xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("idx"), p_idx0), dt, df, {}, {})
                if ((not (dt is None)) and (not (df is None)))
                else None
            )
            if (cu is None):
                return xa_air_r3ss_scan(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
            else:
                pd = xa_air_v_op_arg1(nth(0, cas))
                dp = p_idx0.get(pd)
                kv = xa_air_v_op_arg1(nth(1, cas))
                peeled = (
                    xa_air_r3ss_peel_entry(fn, blocks, nb, h, hnm, dp, kv, preds_m, hm, bi, idom, rn, it, vt)
                    if al_equal(cmp, "l.eq")
                    else None
                )
                if (not (peeled is None)):
                    return peeled
                else:
                    lt = xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("live"), head(cu))
                    lf = xa_air_r3ss_pfx_scan(his, 0, al_wrap((ni - 1)), p_idx0, sym("live"), tail(cu))
                    tp = xa_air_r3ss_mk_arm_ps(hps, 0, lt, "_st", vt, None, {})
                    fp = xa_air_r3ss_mk_arm_ps(hps, 0, lf, "_sf", vt, None, {})
                    pt = xa_air_r3ss_clone_pfx(his, 0, al_wrap((ni - 1)), "_pst", vt, tail(tp), None)
                    pf = xa_air_r3ss_clone_pfx(his, 0, al_wrap((ni - 1)), "_psf", vt, tail(fp), None)
                    rw = xa_air_r3ss_rw_blks(blocks, 0, nb, [
                        h,
                        hnm,
                        bt,
                        btnm,
                        bf,
                        bfnm,
                        dp,
                        cmp,
                        pd,
                        kv,
                        dt,
                        df,
                        lt,
                        lf,
                        head(tp),
                        head(fp),
                        tail(pt),
                        tail(pf),
                        def_m,
                        sw_m,
                        dm,
                        idom,
                        nb,
                        head(pt),
                        head(pf)
                    ], None, None, None)
                    if ((not al_truthy(nth(1, rw))) and (not al_truthy(nth(2, rw)))):
                        return xa_air_r3ss_scan(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)
                    else:
                        f1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn, xa_air_r3ss_fix_lh(nth(0, rw), bt, nth(1, rw), bf, nth(2, rw))))
                        if al_truthy(xa_air_opt_loop_fn_ok_p(f1)):
                            return f1
                        else:
                            return xa_air_r3ss_scan(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw_m, dm, vt)

# Run `rem` rounds of state-machine loop-header splitting + invariant param elimination.
# local
def xa_air_r3ss_rounds(fn, rem: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((rem <= 0) or (nb < 4) or al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if ((not al_num_eq(xa_list_len(rpo), nb)) or al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))):
            return fn
        else:
            hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            frefs = xa_air_uiv_fact_refs(fn, blocks, 0, nb, xa_air_dbp_mark_pfacts(xa_air_fn_params(fn), {}))
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            ucnt_m = head(xa_air_r1_ucnt_blks(blocks, 0, nb, {}, {}))
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            dm = xa_air_r3us_domw(blocks, 0, nb, bi, pc, def_m, len_m, {})
            sw2 = xa_air_r3us_sw_pass(blocks, 0, nb, xa_air_r3us_sw_pass(blocks, 0, nb, {}, dm, idom, def_m, len_m, vt), dm, idom, def_m, len_m, vt)
            hit = xa_air_r3ss_scan(hdrs, fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, frefs, def_m, ucnt_m, sw2, dm, vt)
            if (hit is None):
                return fn
            else:
                return xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(hit, 4), al_wrap((rem - 1)))

# Public Pass 2 entry: state-machine loop-header dispatch splitting.
def xa_air_opt_r3_state_split_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r3ss_rounds(xa_air_r3ss_elim_inv(fn, 4), 4)

# True when every block in `bids` has zero calls, allocs, resizes, or `< 11`-offset stores.
# local
def xa_air_r3mb_pure_body_p(bids, blocks: list[Any]):
    if (bids is None):
        return True
    elif al_truthy(xa_air_r3mb_pure_iv_p(xa_air_blk_insts(al_vec_ref(blocks, head(bids))), 0, al_len(xa_air_blk_insts(al_vec_ref(blocks, head(bids)))))):
        return xa_air_r3mb_pure_body_p(tail(bids), blocks)
    else:
        return None

# True when `iv[i..n)` contains no call, alloc, safepoint, barrier, volatile/atomic op, or `< 11`-offset store.
# local
def xa_air_r3mb_pure_iv_p(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        info = xa_air_op_info(op)
        rem = (tail(as_) if (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-type"))) else as_)
        bad = (
            True
            if (info is None)
            else al_or(
                xa_air_v_any_call_op_p(op),
                lambda: (
                    al_bool((not al_num_eq((nth(5, info) & 481), 0))) or
                    (
                        al_bool((not al_num_eq((nth(4, info) & 156), 0))) or
                        (
                            al_equal(op, "l.memcpy") or
                            (
                                al_equal(op, "l.memset") or
                                (
                                    al_equal(op, "l.tc.store") or
                                    (
                                        al_equal(op, "l.store.wb") or
                                        (
                                            (
                                                (al_equal(op, "l.store") or al_equal(op, "v.store")) and
                                                (
                                                    al_bool((xa_list_len(rem) < 2)) or
                                                    (
                                                        al_bool((not al_eq(xa_air_v_op_tag(nth(1, rem)), sym("imm-i")))) or
                                                        (
                                                            al_bool((not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, rem)))))) or
                                                            al_bool((xa_air_v_op_arg1(nth(1, rem)) < 11))
                                                        )
                                                    )
                                                )
                                            ) or
                                            (
                                                al_equal(op, "l.storex") and
                                                (
                                                    al_bool((xa_list_len(rem) < 5)) or
                                                    (
                                                        al_bool((not al_eq(xa_air_v_op_tag(nth(3, rem)), sym("imm-i")))) or
                                                        (
                                                            al_bool((not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(3, rem)))))) or
                                                            al_bool((xa_air_v_op_arg1(nth(3, rem)) < 11))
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
        if al_truthy(bad):
            return None
        else:
            return xa_air_r3mb_pure_iv_p(iv, al_wrap((i + 1)), n)

# Mode 3A: collect dominating `L >= kmin` facts for `len-m` vars.
# local
def xa_air_r3mb_da_scan(blocks: list[Any], b: int, nb: int, h: int, bi, idom, pc, def_m, len_m, km):
    if (b >= nb):
        return km
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        okb = (
            al_bool((not (tm is None))) and
            (
                al_equal(str(xa_air_term_op(tm)), "br") and
                (
                    al_bool((xa_list_len(tas) >= 3)) and
                    (
                        al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) and
                        (
                            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) and
                            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                        )
                    )
                )
            )
        )
        ci = (def_m.get(xa_air_v_op_arg1(nth(0, tas))) if al_truthy(okb) else None)
        cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
        cas = (None if (ci is None) else xa_air_inst_args(ci))
        tid = (bi.get(str(xa_air_v_op_arg1(nth(1, tas)))) if al_truthy(okb) else None)
        fid = (bi.get(str(xa_air_v_op_arg1(nth(2, tas)))) if al_truthy(okb) else None)
        k1 = (
            xa_air_r3mb_da_add(cop, cas, True, len_m, km)
            if ((not (tid is None)) and
                al_equal(pc.get(tid), 1) and
                al_truthy(xa_air_r1_dom_p(tid, h, idom, nb)))
            else km
        )
        k2 = (
            xa_air_r3mb_da_add(cop, cas, None, len_m, k1)
            if ((not (fid is None)) and
                al_equal(pc.get(fid), 1) and
                al_truthy(xa_air_r1_dom_p(fid, h, idom, nb)))
            else k1
        )
        return xa_air_r3mb_da_scan(blocks, al_wrap((b + 1)), nb, h, bi, idom, pc, def_m, len_m, k2)

# Record a dominating `L >= lo` bound from one comparison edge.
# local
def xa_air_r3mb_da_add(cop, cas, on_t, len_m, km):
    if (not (al_num_eq(xa_list_len(cas), 2) and
        al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
        (xa_air_v_op_arg1(nth(0, cas)) in len_m) and
        al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))):
        return km
    else:
        lv = xa_air_v_op_arg1(nth(0, cas))
        k = xa_air_v_op_arg1(nth(1, cas))
        old = km.get(lv)
        lo = (al_wrap((k + 1)) if (al_truthy(on_t) and (al_equal(cop, "l.gt") or al_equal(cop, "l.ugt")) and (k >= 0)) else (k if (al_truthy(on_t) and (al_equal(cop, "l.ge") or al_equal(cop, "l.uge")) and (k >= 1)) else (k if ((not al_truthy(on_t)) and (al_equal(cop, "l.lt") or al_equal(cop, "l.ult")) and (k >= 1)) else (al_wrap((k + 1)) if ((not al_truthy(on_t)) and (al_equal(cop, "l.le") or al_equal(cop, "l.ule")) and (k >= 0)) else 0))))
        if ((lo > 0) and ((old is None) or (lo > old))):
            return map_put(km, lv, lo)
        else:
            return km

# Fold proven constant/masked `l.ult` checks across pure loop blocks (Mode 3A).
# local
def xa_air_r3mb_da_blks(bids, blocks: list[Any], km, def_m, edits, chg):
    if (bids is None):
        return cons(edits, chg)
    else:
        b = head(bids)
        blk = (edits.get(b) if (b in edits) else al_vec_ref(blocks, b))
        r = xa_air_r3mb_da_fold_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), km, def_m, None, None)
        return xa_air_r3mb_da_blks(tail(bids), blocks, km, def_m, (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(tail(r))
            else edits
        ), (chg if al_truthy(chg) else tail(r)))

# Fold `(l.ult C L)`, `(l.ult (l.and _ M) L)`, `(l.ult (l.sar (l.and _ M8) 3) L)`, and `(l.ult (l.add (l.and _ M) O) L)`.
# local
def xa_air_r3mb_da_fold_is(iv: list[Any], i: int, n: int, km, def_m, acc, chg):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), chg)
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        lo = (
            km.get(xa_air_v_op_arg1(nth(1, as_)))
            if (al_equal(str(xa_air_inst_op(ins)), "l.ult") and
                pairp(ds) and
                (tail(ds) is None) and
                al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")))
            else None
        )
        hit = (
            None
            if (lo is None)
            else (
                lambda a0:
                    ((al_bool((xa_air_v_op_arg1(a0) >= 0)) and al_bool((xa_air_v_op_arg1(a0) < lo))) if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) else ((
                        lambda di:
                            (
                                lambda dop:
                                    (
                                        lambda das:
                                            ((
                                                al_bool((xa_air_v_op_arg1(nth(1, das)) >= 0)) and
                                                al_bool((xa_air_v_op_arg1(nth(1, das)) < lo))
                                            ) if (al_equal(dop, "l.and") and
                                                al_num_eq(xa_list_len(das), 2) and
                                                al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) and
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das))))) else ((
                                                lambda ai:
                                                    (
                                                        lambda aas:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            al_bool((xa_air_v_op_arg1(nth(1, aas)) >= 0)) and
                                                                            al_bool(((xa_air_v_op_arg1(nth(1, aas)) >> 3) < lo))
                                                                        )
                                                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))
                                                                        else None
                                                                    )
                                                                    if al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i"))
                                                                    else None
                                                                )
                                                                if al_num_eq(xa_list_len(aas), 2)
                                                                else None
                                                            )
                                                    )((
                                                            xa_air_inst_args(ai)
                                                            if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.and"))
                                                            else None
                                                        ))
                                            )(def_m.get(xa_air_v_op_arg1(nth(0, das)))) if (al_equal(dop, "l.sar") and
                                                al_num_eq(xa_list_len(das), 2) and
                                                al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
                                                al_equal(nth(1, das), [sym("imm-i"), 3])) else ((
                                                lambda ai:
                                                    (
                                                        lambda aas:
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            lambda m, o:
                                                                                (al_bool((m >= 0)) and (al_bool((m < lo)) and al_bool((o < al_wrap((lo - m))))))
                                                                        )(xa_air_v_op_arg1(nth(1, aas)), xa_air_v_op_arg1(nth(1, das)))
                                                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))
                                                                        else None
                                                                    )
                                                                    if al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i"))
                                                                    else None
                                                                )
                                                                if al_num_eq(xa_list_len(aas), 2)
                                                                else None
                                                            )
                                                    )((
                                                            xa_air_inst_args(ai)
                                                            if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.and"))
                                                            else None
                                                        ))
                                            )(def_m.get(xa_air_v_op_arg1(nth(0, das)))) if (al_equal(dop, "l.add") and
                                                al_num_eq(xa_list_len(das), 2) and
                                                al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) and
                                                al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) and
                                                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das)))) and
                                                (xa_air_v_op_arg1(nth(1, das)) >= 0) and
                                                (xa_air_v_op_arg1(nth(1, das)) <= 1024)) else None)))
                                    )((None if (di is None) else xa_air_inst_args(di)))
                            )(("" if (di is None) else str(xa_air_inst_op(di))))
                    )(def_m.get(xa_air_v_op_arg1(a0))) if al_eq(xa_air_v_op_tag(a0), sym("var")) else None))
            )(nth(0, as_))
        )
        return xa_air_r3mb_da_fold_is(iv, al_wrap((i + 1)), n, km, def_m, cons(
            (
                xa_air_mk_inst(
                    ds,
                    "l.eq",
                    [[sym("imm-i"), 0], [sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                if al_truthy(hit)
                else ins
            ),
            acc
        ), (chg if al_truthy(chg) else hit))

# Mode 3A driver: zero-cloning dominating-fact arena BCE across pure loops.
# local
def xa_air_r3mb_dom_arena(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    bi = xa_air_fn_blkidx(fn)
    vt = xa_air_fn_valtbl(fn)
    if ((nb < 3) or al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if ((not al_num_eq(xa_list_len(rpo), nb)) or al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))):
            return fn
        else:
            hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            r = xa_air_r3mb_da_hdrs(hdrs, blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, {}, None)
            if (not al_truthy(tail(r))):
                return fn
            else:
                f1 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_r2_apply_edits(blocks, 0, nb, head(r), None)))
                if al_truthy(xa_air_opt_loop_fn_ok_p(f1)):
                    return f1
                else:
                    return fn

# Walk loop headers for Mode 3A dominating-arena BCE.
# local
def xa_air_r3mb_da_hdrs(hdrs, blocks: list[Any], nb: int, preds_m, hm, bi, idom, pc, rn, def_m, len_m, edits, chg):
    if (hdrs is None):
        return cons(edits, chg)
    else:
        h = head(hdrs)
        km = xa_air_r3mb_da_scan(blocks, 0, nb, h, bi, idom, pc, def_m, len_m, {})
        bks = (
            None
            if al_num_eq(al_len(km), 0)
            else map_keys(xa_air_opt_licm_body_wl(hm.get(h), map_put({}, h, True), preds_m, rn))
        )
        if ((bks is None) or (not al_truthy(xa_air_r3mb_pure_body_p(bks, blocks)))):
            return xa_air_r3mb_da_hdrs(tail(hdrs), blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, edits, chg)
        else:
            r = xa_air_r3mb_da_blks(bks, blocks, km, def_m, edits, chg)
            return xa_air_r3mb_da_hdrs(tail(hdrs), blocks, nb, preds_m, hm, bi, idom, pc, rn, def_m, len_m, head(r), tail(r))

# Constant step `k` (`-2..2`) if `op` is `p`, `p +/- k`, or `(l.sar (l.add/sub (l.shl p 3) 8*k) 3)`, else `99`.
# local
def xa_air_r3mb_step(op, p, def_m) -> int:
    if (not al_eq(xa_air_v_op_tag(op), sym("var"))):
        return 99
    elif al_equal(xa_air_v_op_arg1(op), p):
        return 0
    else:
        ins = def_m.get(xa_air_v_op_arg1(op))
        iop = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        as_ = (None if (ins is None) else xa_air_inst_args(ins))
        if ((al_equal(iop, "l.add") or al_equal(iop, "l.sub")) and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(0, as_), [sym("var"), p]) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= -2) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 2)):
            if al_equal(iop, "l.sub"):
                return al_wrap((0 - xa_air_v_op_arg1(nth(1, as_))))
            else:
                return xa_air_v_op_arg1(nth(1, as_))
        elif (al_equal(iop, "l.sar") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("imm-i"), 3]) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
            ai = def_m.get(xa_air_v_op_arg1(nth(0, as_)))
            aop = ("" if (ai is None) else str(xa_air_inst_op(ai)))
            aas = (None if (ai is None) else xa_air_inst_args(ai))
            if ((al_equal(aop, "l.add") or al_equal(aop, "l.sub")) and
                al_num_eq(xa_list_len(aas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))) and
                al_num_eq((xa_air_v_op_arg1(nth(1, aas)) & 7), 0) and
                (xa_air_v_op_arg1(nth(1, aas)) >= -16) and
                (xa_air_v_op_arg1(nth(1, aas)) <= 16) and
                al_truthy((
                    lambda si:
                        (
                            al_bool((not (si is None))) and
                            (
                                al_equal(str(xa_air_inst_op(si)), "l.shl") and
                                al_equal(xa_air_inst_args(si), [[sym("var"), p], [sym("imm-i"), 3]])
                            )
                        )
                )(def_m.get(xa_air_v_op_arg1(nth(0, aas)))))):
                k = (xa_air_v_op_arg1(nth(1, aas)) >> 3)
                if al_equal(aop, "l.sub"):
                    return al_wrap((0 - k))
                else:
                    return k
            else:
                return 99
        else:
            return 99

# Match header `h` guard on `i64` param `idx` (`'up` or `'down`), accepting `nz-d` (`idx == 0`) strictly on `'up` for `idx`.
# local
def xa_air_r3mb_hdr_guard(h: int, blocks: list[Any], bi, body, def_m):
    hb = al_vec_ref(blocks, h)
    his = xa_air_blk_insts(hb)
    tm = xa_air_blk_term(hb)
    hps = xa_air_blk_params(hb)
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (hps is None) or
        al_num_eq(al_len(his), 0)):
        return None
    else:
        tas = xa_air_term_args(tm)
        c0 = (
            xa_air_v_op_arg1(nth(0, tas))
            if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")))
            else ""
        )
        ci = def_m.get(c0)
        cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
        cas = (None if (ci is None) else xa_air_inst_args(ci))
        f0 = (
            bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
            if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
            else None
        )
        if (al_equal(cop, "l.eq") and
            al_num_eq(xa_list_len(cas), 2) and
            al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) and
            al_equal(nth(1, cas), [sym("imm-i"), 0]) and
            (not (f0 is None)) and
            (not al_num_eq(f0, h)) and
            (xa_air_blk_params(al_vec_ref(blocks, f0)) is None)):
            g = xa_air_r3mb_cmp_blk(f0, hps, blocks, bi, body, def_m)
            if ((g is None) or
                (not al_eq(head(g), sym("up"))) or
                (not al_equal(nth(0, cas), [sym("var"), nth(1, g)]))):
                return None
            else:
                return xa_append_fast(g, [c0])
        else:
            g = xa_air_r3mb_cmp_blk(h, hps, blocks, bi, body, def_m)
            if (g is None):
                return None
            else:
                return xa_append_fast(g, [None])

# Index of `i64` param `pn` in `ps`, or `-1`.
# local
def xa_air_r3mb_ppos(ps, pn, j: int) -> int:
    if (ps is None):
        return -1
    elif (al_equal(xa_air_v_param_name(head(ps)), pn) and
        al_equal(str(xa_air_v_param_type(head(ps))), "i64")):
        return j
    else:
        return xa_air_r3mb_ppos(tail(ps), pn, al_wrap((j + 1)))

# Match `'up` (`idx [+1] < lim`) or `'down` (`idx >= lo`) loop exit compare in block `b` using `body` membership.
# local
def xa_air_r3mb_cmp_blk(b: int, hps, blocks: list[Any], bi, body, def_m):
    tm = xa_air_blk_term(al_vec_ref(blocks, b))
    tas = (None if (tm is None) else xa_air_term_args(tm))
    if ((tm is None) or
        (not al_equal(str(xa_air_term_op(tm)), "br")) or
        (xa_list_len(tas) < 3) or
        (not al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))):
        return None
    else:
        ci = def_m.get(xa_air_v_op_arg1(nth(0, tas)))
        cop = ("" if (ci is None) else str(xa_air_inst_op(ci)))
        cas = (None if (ci is None) else xa_air_inst_args(ci))
        tid = bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
        fid = bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
        if ((tid is None) or (fid is None) or (not al_num_eq(xa_list_len(cas), 2))):
            return None
        else:
            a0 = nth(0, cas)
            a1 = nth(1, cas)
            t_in = al_bool((tid in body))
            f_in = al_bool((fid in body))
            iv0 = (None if (not al_eq(xa_air_v_op_tag(a0), sym("var"))) else (cons(xa_air_v_op_arg1(a0), 0) if (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a0), 0) >= 0) else (
                lambda ai:
                    (
                        lambda aas:
                            (
                                cons(xa_air_v_op_arg1(nth(0, aas)), 1)
                                if (al_num_eq(xa_list_len(aas), 2) and
                                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                                    al_equal(nth(1, aas), [sym("imm-i"), 1]) and
                                    (xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(nth(0, aas)), 0) >= 0))
                                else None
                            )
                    )((
                            xa_air_inst_args(ai)
                            if ((not (ai is None)) and al_equal(str(xa_air_inst_op(ai)), "l.add"))
                            else None
                        ))
            )(def_m.get(xa_air_v_op_arg1(a0)))))
            if (iv0 is None):
                return None
            else:
                idx = head(iv0)
                off = tail(iv0)
                ip = xa_air_r3mb_ppos(hps, idx, 0)
                lp = (
                    xa_air_r3mb_ppos(hps, xa_air_v_op_arg1(a1), 0)
                    if al_eq(xa_air_v_op_tag(a1), sym("var"))
                    else -1
                )
                lo_ok = (
                    True
                    if al_eq(xa_air_v_op_tag(a1), sym("var"))
                    else (
                        (
                            al_bool((xa_air_v_op_arg1(a1) >= 0))
                            if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(a1), sym("imm-i"))
                        else None
                    )
                )
                if (al_equal(cop, "l.ge") and
                    al_num_eq(off, 0) and
                    al_truthy(f_in) and
                    ((lp >= 0) or al_eq(xa_air_v_op_tag(a1), sym("var")))):
                    return [sym("up"), idx, ip, a1, lp, 0, fid]
                elif (al_equal(cop, "l.lt") and
                    al_truthy(t_in) and
                    ((lp >= 0) or al_eq(xa_air_v_op_tag(a1), sym("var")))):
                    return [sym("up"), idx, ip, a1, lp, off, tid]
                elif (al_equal(cop, "l.lt") and al_num_eq(off, 0) and al_truthy(f_in) and al_truthy(lo_ok)):
                    return [sym("down"), idx, ip, a1, lp, 0, fid]
                elif (al_equal(cop, "l.ge") and al_num_eq(off, 0) and al_truthy(t_in) and al_truthy(lo_ok)):
                    return [sym("down"), idx, ip, a1, lp, 0, tid]
                else:
                    return None

# Verify every back-edge advances `idx` (and optional `lim`) monotonically inside `tbid` (never both `ks > 0` and `ls < 0`).
# local
def xa_air_r3mb_all_backs(backs, h: int, hnm, dir, idx, ip: int, lim, lp: int, tbid: int, blocks: list[Any], idom, nb: int, def_m, s: int, ld: int):
    if (backs is None):
        if al_num_eq(s, 0):
            return None
        else:
            return cons(s, ld)
    else:
        pb = head(backs)
        ea = xa_air_opt_loop_edge_args(al_vec_ref(blocks, pb), hnm)
        if (not pairp(ea)):
            return None
        else:
            ks = xa_air_r3mb_step(nth(ip, ea), idx, def_m)
            ls = (xa_air_r3mb_step(nth(lp, ea), xa_air_v_op_arg1(lim), def_m) if (lp >= 0) else 0)
            in_t = xa_air_r1_dom_p(tbid, pb, idom, nb)
            ok = ((
                (
                    (
                        al_bool((not ((ks > 0) and (ls < 0)))) and
                        (al_bool(al_num_eq(ks, 0)) or (al_bool(al_num_eq(s, 0)) or al_bool(al_num_eq(ks, s))))
                    )
                    if al_truthy((True if al_num_eq(ls, 0) else (al_bool(al_num_eq(ls, -2)) if al_truthy(in_t) else None)))
                    else None
                )
                if al_truthy((
                    True
                    if al_num_eq(ks, 0)
                    else ((al_bool(al_num_eq(ks, 1)) or al_bool(al_num_eq(ks, 2))) if al_truthy(in_t) else None)
                ))
                else None
            ) if al_eq(dir, sym("up")) else ((
                al_bool(al_num_eq(ls, 0))
                if al_truthy((True if al_num_eq(ks, 0) else (al_bool(al_num_eq(ks, -1)) if al_truthy(in_t) else None)))
                else None
            ) if al_eq(dir, sym("down")) else None))
            if (not al_truthy(ok)):
                return None
            else:
                return xa_air_r3mb_all_backs(tail(backs), h, hnm, dir, idx, ip, lim, lp, tbid, blocks, idom, nb, def_m, (s if al_num_eq(ks, 0) else ks), (ld if al_num_eq(ls, 0) else ls))

# True when `a0` of `(l.ult a0 L)` inside `tbid` is guaranteed `<u L` by Mode-3B spec `sp` (`lim - 2` requires `s == 2` or `off == 1`).
# local
def xa_air_r3mb_ult_hit_p(a0, b: int, sp, idom, nb: int, def_m):
    if (not al_truthy(xa_air_r1_dom_p(sp[6], b, idom, nb))):
        return None
    else:
        dir = sp[0]
        idx = sp[1]
        lim = sp[2]
        s = sp[3]
        ld = sp[4]
        base = sp[7]
        if al_eq(dir, sym("up")):
            ki = xa_air_r3mb_step(a0, idx, def_m)
            kl = (
                xa_air_r3mb_step(a0, xa_air_v_op_arg1(lim), def_m)
                if al_eq(xa_air_v_op_tag(lim), sym("var"))
                else 99
            )
            return (
                al_bool(al_num_eq(ki, 0)) or
                (
                    (al_bool(al_num_eq(s, 2)) and al_bool(al_num_eq(ki, 1))) or
                    (
                        al_bool(al_num_eq(ld, -2)) and
                        (
                            al_bool(al_num_eq(kl, -1)) or
                            (al_bool(al_num_eq(kl, -2)) and (al_bool(al_num_eq(s, 2)) or al_bool(al_num_eq(sp[5], 1))))
                        )
                    )
                )
            )
        elif al_eq(dir, sym("down")):
            if (base is None):
                return al_bool(al_num_eq(xa_air_r3mb_step(a0, idx, def_m), 0))
            else:
                return (
                    (
                        lambda di:
                            (
                                lambda as_:
                                    (
                                        al_bool(al_num_eq(xa_list_len(as_), 2)) and
                                        (
                                            (al_equal(nth(0, as_), [sym("var"), base]) and al_equal(nth(1, as_), [sym("var"), idx])) or
                                            (al_equal(nth(1, as_), [sym("var"), base]) and al_equal(nth(0, as_), [sym("var"), idx]))
                                        )
                                    )
                            )((
                                    xa_air_inst_args(di)
                                    if ((not (di is None)) and al_equal(str(xa_air_inst_op(di)), "l.add"))
                                    else None
                                ))
                    )(def_m.get(xa_air_v_op_arg1(a0)))
                    if al_eq(xa_air_v_op_tag(a0), sym("var"))
                    else None
                )
        else:
            return None

# Count foldable `l.ult` sites in `bids` (or locate optional `'down` invariant `base` when `sp` is nil).
# local
def xa_air_r3mb_scan_hits(bids, blocks: list[Any], sp, idx, lv, idom, nb: int, def_m, acc):
    if (bids is None):
        return acc
    else:
        b = head(bids)
        iv = xa_air_blk_insts(al_vec_ref(blocks, b))
        r = xa_air_r3mb_scan_is(iv, 0, al_len(iv), b, sp, idx, lv, idom, nb, def_m, acc)
        if ((sp is None) and (not (r is None))):
            return r
        else:
            return xa_air_r3mb_scan_hits(tail(bids), blocks, sp, idx, lv, idom, nb, def_m, r)

# Instruction scan helper for `xa-air-r3mb-scan-hits`.
# local
def xa_air_r3mb_scan_is(iv: list[Any], i: int, n: int, b: int, sp, idx, lv, idom, nb: int, def_m, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        ok = (
            al_equal(str(xa_air_inst_op(ins)), "l.ult") and
            (
                al_bool(al_num_eq(xa_list_len(as_), 2)) and
                al_equal(nth(1, as_), [sym("var"), (lv if (sp is None) else sp[8])])
            )
        )
        if (not (sp is None)):
            return xa_air_r3mb_scan_is(iv, al_wrap((i + 1)), n, b, sp, idx, lv, idom, nb, def_m, (
                al_wrap((acc + 1))
                if (al_truthy(ok) and al_truthy(xa_air_r3mb_ult_hit_p(nth(0, as_), b, sp, idom, nb, def_m)))
                else acc
            ))
        else:
            di = (
                def_m.get(xa_air_v_op_arg1(nth(0, as_)))
                if (al_truthy(ok) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
                else None
            )
            das = (
                xa_air_inst_args(di)
                if ((not (di is None)) and al_equal(str(xa_air_inst_op(di)), "l.add"))
                else None
            )
            b0 = (xa_air_v_op_arg1(nth(0, das)) if (al_num_eq(xa_list_len(das), 2) and
                al_equal(nth(1, das), [sym("var"), idx]) and
                al_eq(xa_air_v_op_tag(nth(0, das)), sym("var"))) else (xa_air_v_op_arg1(nth(1, das)) if (al_num_eq(xa_list_len(das), 2) and
                al_equal(nth(0, das), [sym("var"), idx]) and
                al_eq(xa_air_v_op_tag(nth(1, das)), sym("var"))) else None))
            if (not (b0 is None)):
                return b0
            else:
                return xa_air_r3mb_scan_is(iv, al_wrap((i + 1)), n, b, sp, idx, lv, idom, nb, def_m, acc)

# Pick first dominating `len-m` var `L` with `>= 1` foldable `l.ult` site in `bks`.
# local
def xa_air_r3mb_pick_len(lks, bks, h: int, blocks: list[Any], dir, idx, lim, s: int, ld: int, off: int, tbid: int, nz_d, idom, nb: int, def_m, len_m, vt):
    if (lks is None):
        return None
    else:
        lv = head(lks)
        lb = len_m.get(lv)
        if ((lb is None) or al_num_eq(lb, h) or (not al_truthy(xa_air_r1_dom_p(lb, h, idom, nb)))):
            return xa_air_r3mb_pick_len(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nz_d, idom, nb, def_m, len_m, vt)
        else:
            sp0 = [dir, idx, lim, s, ld, off, tbid, None, lv, nz_d]
            if (xa_air_r3mb_scan_hits(bks, blocks, sp0, idx, lv, idom, nb, def_m, 0) > 0):
                return sp0
            else:
                bs = (
                    xa_air_r3mb_scan_hits(bks, blocks, None, idx, lv, idom, nb, def_m, None)
                    if al_eq(dir, sym("down"))
                    else None
                )
                bdb = (None if (bs is None) else nth(3, xa_air_v_val_entry(bs, vt)))
                sp1 = (
                    [dir, idx, lim, s, ld, off, tbid, bs, lv, nz_d]
                    if ((not (bs is None)) and
                        (not (bdb is None)) and
                        ((bdb < 0) or ((not al_num_eq(bdb, h)) and al_truthy(xa_air_r1_dom_p(bdb, h, idom, nb)))))
                    else None
                )
                if ((not (sp1 is None)) and
                    (xa_air_r3mb_scan_hits(bks, blocks, sp1, idx, lv, idom, nb, def_m, 0) > 0)):
                    return sp1
                else:
                    return xa_air_r3mb_pick_len(tail(lks), bks, h, blocks, dir, idx, lim, s, ld, off, tbid, nz_d, idom, nb, def_m, len_m, vt)

# Fold proven `l.ult`, `nz-d`, and nowrap `shl3`-step `l.sar 3` on `idx` (and `'up` `lim`) inside cloned fast `body` blocks.
# local
def xa_air_r3mb_fold_is(iv: list[Any], i: int, n: int, b: int, sp, idom, nb: int, def_m, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        one = (pairp(ds) and al_bool((tail(ds) is None)))
        dn = (xa_air_v_dst_name(head(ds)) if al_truthy(one) else "")
        nz_d = sp[9]
        idx = sp[1]
        is_s3 = (
            (
                al_equal(op, "l.sar") and
                (
                    al_bool(al_num_eq(xa_list_len(as_), 2)) and
                    (al_equal(nth(1, as_), [sym("imm-i"), 3]) and al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")))
                )
            )
            if al_truthy(one)
            else None
        )
        ki = (xa_air_r3mb_step([sym("var"), dn], idx, def_m) if al_truthy(is_s3) else 99)
        kl = (
            xa_air_r3mb_step([sym("var"), dn], xa_air_v_op_arg1(sp[2]), def_m)
            if (al_eq(sp[0], sym("up")) and
                al_truthy(is_s3) and
                al_num_eq(ki, 99) and
                al_eq(xa_air_v_op_tag(sp[2]), sym("var")))
            else 99
        )
        ni = (xa_air_mk_inst(
            ds,
            "l.eq",
            [[sym("imm-i"), 0], [sym("imm-i"), 1]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        ) if ((not (nz_d is None)) and al_equal(dn, nz_d)) else (xa_air_mk_inst(
            ds,
            "l.eq",
            [[sym("imm-i"), 0], [sym("imm-i"), 0]],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        ) if (al_truthy(one) and
            al_equal(op, "l.ult") and
            al_num_eq(xa_list_len(as_), 2) and
            al_equal(nth(1, as_), [sym("var"), sp[8]]) and
            al_truthy(xa_air_r3mb_ult_hit_p(nth(0, as_), b, sp, idom, nb, def_m))) else (xa_air_mk_inst(
            ds,
            "l.add",
            [[sym("var"), idx], [sym("imm-i"), ki]],
            None,
            xa_air_inst_src(ins),
            None
        ) if ((ki >= -2) and (ki <= 2) and (not al_num_eq(ki, 0))) else (xa_air_mk_inst(ds, "l.add", [sp[2], [sym("imm-i"), kl]], None, xa_air_inst_src(ins), None) if ((kl >= -2) and (kl <= 2) and (not al_num_eq(kl, 0))) else ins))))
        return xa_air_r3mb_fold_is(iv, al_wrap((i + 1)), n, b, sp, idom, nb, def_m, cons(ni, acc))

# Chain dispatch guard clauses (`(insts . b1-var)`) into `br` blocks targeting `fast-ref` or `slow-ref`.
# local
def xa_air_r3mb_chain(cls, k: int, dp_nm, dps, slow_ref, fast_ref, acc):
    cl = head(cls)
    nm = (dp_nm if al_num_eq(k, 0) else (dp_nm + "_d" + str(k)))
    tref = (
        fast_ref
        if (tail(cls) is None)
        else [sym("blk-ref"), (dp_nm + "_d" + str(al_wrap((k + 1)))), None]
    )
    blk = xa_air_mk_blk(
        -1,
        nm,
        (dps if al_num_eq(k, 0) else None),
        xa_air_list_to_vec(head(cl)),
        xa_air_mk_term("br", [[sym("var"), tail(cl)], tref, slow_ref], None, None),
        None
    )
    if (tail(cls) is None):
        return reverse(cons(blk, acc))
    else:
        return xa_air_r3mb_chain(tail(cls), al_wrap((k + 1)), dp_nm, dps, slow_ref, fast_ref, cons(blk, acc))

# Build Mode-3B preheader dispatch blocks checking all overflow-free entry bounds.
# local
def xa_air_r3mb_disp(dp_nm, hnm, fnm, hps, ip: int, lp: int, sp, vt):
    dps = head(xa_air_r3ss_mk_arm_ps(hps, 0, xa_air_r3mb_all_slots(hps, 0, {}), "_mbd", vt, None, {}))
    dpvs = xa_air_opt_loop_param_vars(dps, None)
    io = nth(ip, dpvs)
    lo = (nth(lp, dpvs) if (lp >= 0) else sp[2])
    lv = [sym("var"), sp[8]]
    f0 = xa_air_opt_fresh_var("_mbc_", 0, vt)
    f1 = xa_air_opt_fresh_var("_mbc_", tail(f0), vt)
    f2 = xa_air_opt_fresh_var("_mbc_", tail(f1), vt)
    f3 = xa_air_opt_fresh_var("_mbc_", tail(f2), vt)
    f4 = xa_air_opt_fresh_var("_mbc_", tail(f3), vt)
    f5 = xa_air_opt_fresh_var("_mbc_", tail(f4), vt)
    c0 = head(f0)
    c1 = head(f1)
    c2 = head(f2)
    c3 = head(f3)
    c4 = head(f4)
    c5 = head(f5)
    cls = (
        (
            lambda cl0:
                (
                    xa_append_fast(
                        cl0,
                        [
                            cons(
                                [
                                    xa_air_mk_inst([[c3, "i64"]], "l.xor", [io, lo], None, None, None),
                                    xa_air_mk_inst([[c4, "i64"]], "l.and", [[sym("var"), c3], [sym("imm-i"), 1]], None, None, None),
                                    xa_air_mk_inst([[c5, "b1"]], "l.eq", [[sym("var"), c4], [sym("imm-i"), 0]], None, None, None)
                                ],
                                c5
                            )
                        ]
                    )
                    if (al_num_eq(sp[3], 2) and al_num_eq(sp[5], 0))
                    else cl0
                )
        )([
                cons(
                    [
                        xa_air_mk_inst(
                            [[c0, "b1"]],
                            "l.ge",
                            [io, [sym("imm-i"), (0 if (sp[9] is None) else 1)]],
                            None,
                            None,
                            None
                        )
                    ],
                    c0
                ),
                cons([xa_air_mk_inst([[c1, "b1"]], "l.ule", [io, lo], None, None, None)], c1),
                cons([xa_air_mk_inst([[c2, "b1"]], "l.ule", [lo, lv], None, None, None)], c2)
            ])
        if al_eq(sp[0], sym("up"))
        else (
            lambda bs, cl0:
                (
                    xa_append_fast(cl0, [cons([xa_air_mk_inst([[c1, "b1"]], "l.ult", [io, lv], None, None, None)], c1)])
                    if (bs is None)
                    else xa_append_fast(
                        cl0,
                        [
                            cons([xa_air_mk_inst([[c1, "b1"]], "l.ge", [io, [sym("imm-i"), 0]], None, None, None)], c1),
                            cons([xa_air_mk_inst([[c2, "b1"]], "l.ult", [[sym("var"), bs], lv], None, None, None)], c2),
                            cons(
                                [
                                    xa_air_mk_inst([[c3, "i64"]], "l.add", [[sym("var"), bs], io], None, None, None),
                                    xa_air_mk_inst([[c4, "b1"]], "l.ult", [[sym("var"), c3], lv], None, None, None)
                                ],
                                c4
                            )
                        ]
                    )
                )
        )(sp[7], (
                None
                if al_eq(xa_air_v_op_tag(lo), sym("imm-i"))
                else [cons([xa_air_mk_inst([[c0, "b1"]], "l.ge", [lo, [sym("imm-i"), 0]], None, None, None)], c0)]
            ))
    )
    return xa_air_r3mb_chain(cls, 0, dp_nm, dps, [sym("blk-ref"), hnm, dpvs], [sym("blk-ref"), fnm, dpvs], None)

# Build a full index map `0..len(ps)-1 -> t`.
# local
def xa_air_r3mb_all_slots(ps, j: int, m):
    if (ps is None):
        return m
    else:
        return xa_air_r3mb_all_slots(tail(ps), al_wrap((j + 1)), map_put(m, j, True))

# Try Mode-3B preheader-versioned multi-latch BCE on the first eligible loop header in `hdrs` (`ml-only` prioritizes outer/multi-latch).
# local
def xa_air_r3mb_ver_hdrs(hdrs, fn, blocks: list[Any], nb: int, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, ml_only):
    if (hdrs is None):
        return None
    else:
        h = head(hdrs)
        hb = al_vec_ref(blocks, h)
        hnm = str(xa_air_blk_name(hb))
        hat = xa_air_blk_attrs(hb)
        backs = hm.get(h)
        body = xa_air_opt_licm_body_wl(backs, map_put({}, h, True), preds_m, rn)
        bks = map_keys(body)
        outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
        pre = (
            head(outs)
            if ((h > 0) and
                ((not al_truthy(ml_only)) or pairp(tail(backs))) and
                pairp(outs) and
                (tail(outs) is None) and
                (not al_num_eq(head(outs), h)) and
                al_truthy(xa_air_v_has_attr_p(hat, "loop-header")) and
                (not al_truthy(xa_air_v_has_attr_p(hat, "r3mlb-done"))) and
                (not al_truthy(xa_air_v_has_attr_p(hat, "cold"))) and
                (not al_truthy(xa_air_v_has_attr_p(hat, "handler"))) and
                (not (hnm in it)) and
                al_truthy(xa_air_r3mb_pure_body_p(bks, blocks)))
            else -1
        )
        gd = (xa_air_r3mb_hdr_guard(h, blocks, bi, body, def_m) if (pre >= 0) else None)
        br = (
            None
            if (gd is None)
            else xa_air_r3mb_all_backs(backs, h, hnm, nth(0, gd), nth(1, gd), nth(2, gd), nth(3, gd), nth(4, gd), nth(6, gd), blocks, idom, nb, def_m, 0, 0)
        )
        lim_ok = (
            (
                True
                if (nth(4, gd) >= 0)
                else (
                    True
                    if al_eq(xa_air_v_op_tag(nth(3, gd)), sym("imm-i"))
                    else (
                        lambda ldb:
                            (
                                (
                                    True
                                    if (ldb < 0)
                                    else (xa_air_r1_dom_p(ldb, h, idom, nb) if (not al_num_eq(ldb, h)) else None)
                                )
                                if (not (ldb is None))
                                else None
                            )
                    )(nth(3, xa_air_v_val_entry(xa_air_v_op_arg1(nth(3, gd)), vt)))
                )
            )
            if (not (br is None))
            else None
        )
        sp = (
            xa_air_r3mb_pick_len(lks, bks, h, blocks, nth(0, gd), nth(1, gd), nth(3, gd), head(br), tail(br), nth(5, gd), nth(6, gd), nth(7, gd), idom, nb, def_m, len_m, vt)
            if al_truthy(lim_ok)
            else None
        )
        dsr = (None if (sp is None) else xa_air_r3wg_dom_set(blocks, 0, nb, h, idom, it, {}, 0))
        dset = (head(dsr) if ((not (dsr is None)) and (tail(dsr) <= 900)) else None)
        dks = (None if (dset is None) else map_keys(dset))
        db = (None if (dset is None) else xa_air_r3wg_dset(dks, -1, 0, blocks, {}, {}))
        ok = (
            (
                xa_air_r2u_facts_clean_p(fn, blocks, head(db))
                if al_truthy(xa_air_r2u_no_esc(blocks, 0, nb, dset, head(db)))
                else None
            )
            if (not (db is None))
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_r3mb_ver_hdrs(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, ml_only)
        else:
            sfx = xa_air_r2_pick_sfx("_mlf", map_keys(head(db)), map_keys(tail(db)), vt, bi, 0)
            vren = xa_air_r2u_build_vren(map_keys(head(db)), sfx, {})
            dp_nm = xa_air_opt_loop_fresh_blk((hnm + "_mld"), "", h, bi, {})
            dblks = xa_air_r3mb_disp(dp_nm, hnm, (hnm + sfx), xa_air_blk_params(hb), nth(2, gd), nth(4, gd), sp, vt)
            fblks = xa_air_r3ml_clone(dks, h, "r3mlb-done", blocks, vren, tail(db), sfx, sp, body, idom, nb, def_m, None)
            npre = xa_air_opt_loop_retarget(al_vec_ref(blocks, pre), map_put({}, hnm, dp_nm), None, None)
            f1 = xa_air_opt_l_fn_core(
                xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_opt_l_append_blks(
                        xa_air_r3ml_mark_cold(blocks, 0, nb, h, "r3mlb-done", pre, npre, dset, None),
                        0,
                        nb,
                        xa_append_fast(dblks, fblks),
                        None
                    )
                )
            )
            if al_truthy(xa_air_opt_loop_fn_ok_p(f1)):
                return f1
            else:
                return xa_air_r3mb_ver_hdrs(tail(hdrs), fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, ml_only)

# Run `rem` rounds of Mode-3B preheader-versioned multi-latch BCE (multi-latch headers before inner single-latch).
# local
def xa_air_r3mb_ver_rounds(fn, rem: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    at = xa_air_fn_attrs(fn)
    if ((rem <= 0) or
        (nb < 4) or
        (nb > 1600) or
        al_truthy(xa_air_v_has_attr_p(at, "opt-size")) or
        al_truthy(xa_air_v_has_attr_p(at, "wproof-body")) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, bi)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        if ((not al_num_eq(xa_list_len(rpo), nb)) or al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks))):
            return fn
        else:
            hm = xa_air_opt_licm_backedges(rpo, blocks, bi, idom, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            pc = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, bi, {})
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
            lks = map_keys(len_m)
            hit = (
                lambda h0:
                    (
                        h0
                        if (not (h0 is None))
                        else xa_air_r3mb_ver_hdrs(hdrs, fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, None)
                    )
            )(xa_air_r3mb_ver_hdrs(hdrs, fn, blocks, nb, preds_m, hm, bi, idom, pc, rn, it, def_m, len_m, lks, vt, True))
            if (hit is None):
                return fn
            else:
                return xa_air_r3mb_ver_rounds(hit, al_wrap((rem - 1)))

# Public Pass 3 entry: dominating-arena BCE (Mode 3A) + multi-latch monotone-IV BCE (Mode 3B).
def xa_air_opt_r3_ml_bce_fn(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_r3mb_ver_rounds(xa_air_r3mb_dom_arena(fn), 6)

# Pass 4: scan instructions for invariant `(l.uge L k); (l.sub L k); (l.select g d 0)` triples to hoist/CSE.
# local
def xa_air_r3hl_scan(iv: list[Any], i: int, n: int, b: int, len_m, idom, nb: int, ucnt_m, seen, hm, sm, acc, chg):
    if (i >= n):
        return [xa_air_list_to_vec(reverse(acc)), seen, hm, sm, chg]
    else:
        i0 = al_vec_ref(iv, i)
        as0 = xa_air_inst_args(i0)
        ds0 = xa_air_inst_dsts(i0)
        ok0 = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            lambda lb:
                                                (
                                                    (xa_air_r1_dom_p(lb, b, idom, nb) if (not al_num_eq(lb, b)) else None)
                                                    if (not (lb is None))
                                                    else None
                                                )
                                        )(len_m.get(xa_air_v_op_arg1(nth(0, as0))))
                                        if al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as0))))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(nth(1, as0)), sym("imm-i"))
                                    else None
                                )
                                if al_eq(xa_air_v_op_tag(nth(0, as0)), sym("var"))
                                else None
                            )
                            if al_num_eq(xa_list_len(as0), 2)
                            else None
                        )
                        if (tail(ds0) is None)
                        else None
                    )
                    if pairp(ds0)
                    else None
                )
                if al_equal(str(xa_air_inst_op(i0)), "l.uge")
                else None
            )
            if (al_wrap((i + 3)) <= n)
            else None
        )
        i1 = (al_vec_ref(iv, al_wrap((i + 1))) if al_truthy(ok0) else None)
        i2 = (al_vec_ref(iv, al_wrap((i + 2))) if al_truthy(ok0) else None)
        gn = (xa_air_v_dst_name(head(ds0)) if al_truthy(ok0) else "")
        dn = (
            xa_air_v_dst_name(head(xa_air_inst_dsts(i1)))
            if (al_truthy(ok0) and pairp(xa_air_inst_dsts(i1)))
            else ""
        )
        ok = (
            (
                al_equal(str(xa_air_inst_op(i1)), "l.sub") and
                (
                    al_equal(xa_air_inst_args(i1), as0) and
                    (
                        al_equal(str(xa_air_inst_op(i2)), "l.select") and
                        (
                            pairp(xa_air_inst_dsts(i2)) and
                            (
                                al_equal(xa_air_inst_args(i2), [[sym("var"), gn], [sym("var"), dn], [sym("imm-i"), 0]]) and
                                (al_equal(ucnt_m.get(gn), 1) and al_equal(ucnt_m.get(dn), 1))
                            )
                        )
                    )
                )
            )
            if al_truthy(ok0)
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_r3hl_scan(iv, al_wrap((i + 1)), n, b, len_m, idom, nb, ucnt_m, seen, hm, sm, cons(i0, acc), chg)
        else:
            lv = xa_air_v_op_arg1(nth(0, as0))
            lb = len_m.get(lv)
            key = (lv + ":" + str(xa_air_v_op_arg1(nth(1, as0))))
            ln = xa_air_v_dst_name(head(xa_air_inst_dsts(i2)))
            ex = seen.get(key)
            if (not (ex is None)):
                return xa_air_r3hl_scan(iv, al_wrap((i + 3)), n, b, len_m, idom, nb, ucnt_m, seen, hm, map_put(sm, ln, [sym("var"), ex]), acc, True)
            else:
                return xa_air_r3hl_scan(iv, al_wrap((i + 3)), n, b, len_m, idom, nb, ucnt_m, map_put(seen, key, ln), map_put(hm, lb, cons(i2, cons(i1, cons(i0, hm.get(lb))))), sm, acc, True)

# Scan all blocks for `xa-air-opt-r3-hoist-len-sub-fn`.
# local
def xa_air_r3hl_blks(blocks: list[Any], b: int, nb: int, len_m, idom, ucnt_m, seen, hm, sm, acc, chg):
    if (b >= nb):
        return [xa_air_list_to_vec(reverse(acc)), hm, sm, chg]
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        r = xa_air_r3hl_scan(iv, 0, al_len(iv), b, len_m, idom, nb, ucnt_m, seen, hm, sm, None, None)
        return xa_air_r3hl_blks(blocks, al_wrap((b + 1)), nb, len_m, idom, ucnt_m, nth(1, r), nth(2, r), nth(3, r), cons(
            (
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
            ),
            acc
        ), (chg if al_truthy(chg) else nth(4, r)))

# Append hoisted `(l.uge; l.sub; l.select)` triples into their dominating defining blocks.
# local
def xa_air_r3hl_ins(blocks: list[Any], b: int, nb: int, hm, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        hi = hm.get(b)
        iv = xa_air_blk_insts(blk)
        return xa_air_r3hl_ins(blocks, al_wrap((b + 1)), nb, hm, cons(
            (
                blk
                if (hi is None)
                else xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_opt_licm_vec_append(iv, 0, al_len(iv), reverse(hi), None),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ))

# Public Pass 4 entry: hoist & CSE loop-invariant clamped `L - k` window-guard triples.
def xa_air_opt_r3_hoist_len_sub_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    vt = xa_air_fn_valtbl(fn)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 3) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        idom = nth(2, xa_air_opt_blks_pri(blocks, xa_air_fn_blkidx(fn)))
        len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, {})
        r = (
            [blocks, {}, {}, None]
            if al_num_eq(al_len(len_m), 0)
            else xa_air_r3hl_blks(blocks, 0, nb, len_m, idom, head(xa_air_r1_ucnt_blks(blocks, 0, nb, {}, {})), {}, {}, {}, None, None)
        )
        if (not al_truthy(nth(3, r))):
            return fn
        else:
            nfn = xa_air_opt_rebuild_fn(
                fn,
                xa_air_opt_apply_subst_blks(
                    xa_air_r3hl_ins(nth(0, r), 0, nb, nth(1, r), None),
                    0,
                    nb,
                    nth(2, r),
                    None
                )
            )
            if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
                return nfn
            else:
                return fn

# True when operand list `as` references any `uiv2xv_` reboxed exit var.
# local
def xa_air_r3ml_ops_uivx_p(as_):
    if (as_ is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
        al_truthy((
            lambda s:
                (al_bool((al_len(s) >= 7)) and al_equal(al_sub(s, 0, 7), "uiv2xv_"))
        )(xa_air_v_op_arg1(head(as_))))):
        return True
    else:
        return xa_air_r3ml_ops_uivx_p(tail(as_))

# Scan `blocks` for pre-PTW `rt_fbip_*` (`'fbip`), `call.rt` `uiv2xv_` (`'uivx`), hot `(l.shl _ (i 3))` (`'shl3`), or hot `l.ult` (`'ult`).
# local
def xa_air_r3ml_scan_blks(blocks: list[Any], b: int, nb: int, mode, acc: int) -> int:
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        iv = xa_air_blk_insts(blk)
        hot = (al_eq(mode, sym("shl3")) or al_eq(mode, sym("ult")))
        n1 = (
            acc
            if (al_truthy(hot) and
                (al_truthy(xa_air_v_has_attr_p(at, "cold")) or al_truthy(xa_air_v_has_attr_p(at, "pwf-cold"))))
            else xa_air_r3ml_scan_iv(iv, 0, al_len(iv), mode, acc)
        )
        if ((not al_truthy(hot)) and (n1 > 0)):
            return 1
        else:
            return xa_air_r3ml_scan_blks(blocks, al_wrap((b + 1)), nb, mode, n1)

# Instruction scan helper for `xa-air-r3ml-scan-blks`.
# local
def xa_air_r3ml_scan_iv(iv: list[Any], i: int, n: int, mode, acc: int) -> int:
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        hit = ((
            (
                (
                    (
                        lambda s:
                            (al_bool((al_len(s) >= 8)) and al_equal(al_sub(s, 0, 8), "rt_fbip_"))
                    )(str(xa_air_v_op_arg1(head(as_))))
                    if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))
                    else None
                )
                if pairp(as_)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        ) if al_eq(mode, sym("fbip")) else ((
            (xa_air_r3ml_ops_uivx_p(tail(as_)) if pairp(as_) else None)
            if al_equal(op, "call.rt")
            else None
        ) if al_eq(mode, sym("uivx")) else (al_equal(op, "l.ult") if al_eq(mode, sym("ult")) else (
            al_equal(op, "l.shl") and
            (al_bool(al_num_eq(xa_list_len(as_), 2)) and al_equal(nth(1, as_), [sym("imm-i"), 3]))
        ))))
        return xa_air_r3ml_scan_iv(iv, al_wrap((i + 1)), n, mode, (al_wrap((acc + 1)) if al_truthy(hit) else acc))

# True when `hs` contains a pure (call/alloc/safepoint-free) multi-latch loop header (`>= 2` back-edges).
# local
def xa_air_r3ml_any_ml_p(hs, hm, preds_m, rn, blocks: list[Any]):
    if (hs is None):
        return None
    else:
        h = head(hs)
        backs = hm.get(h)
        ok = (
            xa_air_r3mb_pure_body_p(map_keys(xa_air_opt_licm_body_wl(backs, map_put({}, h, True), preds_m, rn)), blocks)
            if pairp(tail(backs))
            else None
        )
        if al_truthy(ok):
            return True
        else:
            return xa_air_r3ml_any_ml_p(tail(hs), hm, preds_m, rn, blocks)

# True when `fn` contains a pure multi-latch loop header (avoids perturbing single-latch AVX2 and call-containing loops).
# local
def xa_air_r3ml_has_ml_p(fn, blocks: list[Any], nb: int):
    bi = xa_air_fn_blkidx(fn)
    pri = xa_air_opt_blks_pri(blocks, bi)
    rpo = nth(1, pri)
    if (not al_num_eq(xa_list_len(rpo), nb)):
        return None
    else:
        hm = xa_air_opt_licm_backedges(rpo, blocks, bi, nth(2, pri), {})
        return xa_air_r3ml_any_ml_p(map_keys(hm), hm, nth(0, pri), xa_air_opt_build_rpo_num(rpo, 0, {}), blocks)

# Public combined multi-latch loop driver called from `xa-air-opt-loop-fn` (`m4b` + all targets) and `xa-air-opt-r2-post-fn`.
def xa_air_opt_r3_ml_loop_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 3) or
        (xa_air_r3ml_scan_blks(blocks, 0, nb, sym("fbip"), 0) > 0)):
        return fn
    elif (not al_truthy(xa_air_r3ml_has_ml_p(fn, blocks, nb))):
        f1 = xa_air_opt_r3_hoist_len_sub_fn(xa_air_r3mb_dom_arena(fn))
        if al_eq(f1, fn):
            return fn
        else:
            return xa_air_opt_l_fn_core(f1)
    else:
        f0 = xa_air_opt_r3_ml_unbox_iv_fn(fn)
        f1 = (fn if al_eq(f0, fn) else xa_air_opt_r3_sink_dom_fn(f0))
        f2 = xa_air_opt_r3_state_split_fn(f1)
        f2b = (
            f2
            if al_eq(f2, f1)
            else xa_air_opt_r3_sink_dom_fn(xa_air_r3us_rounds(xa_air_opt_l_fn_core(f2), 3))
        )
        f3 = xa_air_opt_r3_ml_bce_fn(f2b)
        f3b = (f3 if al_eq(f3, f2b) else xa_air_r3us_rounds(f3, 3))
        f4 = xa_air_opt_r3_hoist_len_sub_fn(f3b)
        if al_eq(f4, fn):
            return fn
        else:
            did_bce = al_bool((not al_eq(f3, f2b)))
            did_big = (
                did_bce
                if al_truthy(did_bce)
                else (al_bool((not al_eq(f2, f1))) or al_bool((not al_eq(f4, f3b))))
            )
            f5 = (
                f4
                if (not al_truthy(did_big))
                else xa_air_opt_r3_dead_storex_fn(xa_air_opt_r2_memfwd_fn(xa_air_opt_r3_wrap_cse_fn(xa_air_opt_r3_fold_i32_cmp_fn(xa_air_opt_r3_dom_sar3_fn(f4)))))
            )
            out = xa_air_opt_r3_sink_dom_fn(xa_air_opt_r1_sar3_fn_ex(xa_air_r2j_loop(xa_air_opt_l_fn_core(f5), 64), True))
            ob = xa_air_fn_blocks(out)
            onb = al_len(ob)
            if (al_truthy(did_bce) or
                (xa_air_r3ml_scan_blks(ob, 0, onb, sym("ult"), 0) < xa_air_r3ml_scan_blks(blocks, 0, nb, sym("ult"), 0)) or
                (xa_air_r3ml_scan_blks(ob, 0, onb, sym("shl3"), 0) <= xa_air_r3ml_scan_blks(blocks, 0, nb, sym("shl3"), 0))):
                return out
            else:
                return fn

# Checks `iv[i..n)` for redundant-BCE collapse: `'slow` requires read-only pure non-trapping non-`l.ult` non-SIMD ops; `'fast` forbids `v.*` ops.
# local
def xa_air_r3db_iv_ok_p(iv: list[Any], i: int, n: int, mode) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(iv, i)
        op = str(xa_air_inst_op(ins))
        if ((al_len(op) >= 2) and al_equal(al_sub(op, 0, 2), "v.")):
            return None
        elif al_eq(mode, sym("fast")):
            return xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)
        else:
            info = xa_air_op_info(op)
            if ((info is None) or
                al_truthy(xa_air_v_any_call_op_p(op)) or
                al_equal(op, "l.ult") or
                (not al_num_eq((nth(4, info) & 510), 0)) or
                (not al_num_eq((nth(5, info) & 2031), 0))):
                return None
            else:
                return xa_air_r3db_iv_ok_p(iv, al_wrap((i + 1)), n, mode)

# Pushes target block indices from terminator operand list `as` onto `wl`.
# local
def xa_air_r3db_targs(as_, bi, wl):
    if (as_ is None):
        return wl
    elif (pairp(head(as_)) and al_eq(head(head(as_)), sym("blk-ref"))):
        ti = bi.get(nth(1, head(as_)))
        return xa_air_r3db_targs(tail(as_), bi, (wl if (ti is None) else cons(ti, wl)))
    elif (pairp(head(as_)) and al_eq(head(head(as_)), sym("sw-arm"))):
        return xa_air_r3db_targs(cons(nth(2, head(as_)), tail(as_)), bi, wl)
    else:
        return xa_air_r3db_targs(tail(as_), bi, wl)

# Verifies every block reachable from `wl` satisfies `mode` (`'slow` forbids traps/calls/side-effects/`l.ult`/SIMD; `'fast` forbids SIMD).
# local
def xa_air_r3db_reach_ok_p(wl, seen, blocks: list[Any], bi, mode) -> bool:
    if (wl is None):
        return True
    elif (head(wl) in seen):
        return xa_air_r3db_reach_ok_p(tail(wl), seen, blocks, bi, mode)
    else:
        b = head(wl)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (not al_truthy(xa_air_r3db_iv_ok_p(iv, 0, al_len(iv), mode))):
            return None
        elif (al_equal(top, "jump") or al_equal(top, "br") or al_equal(top, "switch")):
            return xa_air_r3db_reach_ok_p(xa_air_r3db_targs(xa_air_term_args(tm), bi, tail(wl)), map_put(seen, b, True), blocks, bi, mode)
        elif (al_equal(top, "ret") or
            al_equal(top, "tailcall") or
            al_equal(top, "tailcall.u") or
            (al_eq(mode, sym("fast")) and (al_equal(top, "trap") or al_equal(top, "unreachable")))):
            return xa_air_r3db_reach_ok_p(tail(wl), map_put(seen, b, True), blocks, bi, mode)
        else:
            return None

# Collapses redundant BCE-versioning dispatches whose slow fallback loop is already trap-free and `l.ult`-free.
# local
def xa_air_r3db_scan(blocks: list[Any], d: int, nb: int, bi, acc, chg):
    if (d >= nb):
        return cons((xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else blocks), chg)
    else:
        blk = al_vec_ref(blocks, d)
        tm = xa_air_blk_term(blk)
        tas = (None if (tm is None) else xa_air_term_args(tm))
        r1 = (
            nth(1, tas)
            if ((not (tm is None)) and
                al_equal(str(xa_air_term_op(tm)), "br") and
                al_num_eq(xa_list_len(tas), 3) and
                (xa_air_term_attrs(tm) is None))
            else None
        )
        r2 = (None if (r1 is None) else nth(2, tas))
        si = (bi.get(nth(1, r1)) if (pairp(r1) and al_eq(head(r1), sym("blk-ref"))) else None)
        ti = (
            bi.get(nth(1, r2))
            if (pairp(r2) and al_eq(head(r2), sym("blk-ref")) and (nth(2, r2) is None))
            else None
        )
        tb = (
            al_vec_ref(blocks, ti)
            if ((not (si is None)) and
                (not (ti is None)) and
                (not al_num_eq(ti, d)) and
                (not al_num_eq(si, d)) and
                (not al_num_eq(ti, si)))
            else None
        )
        ttm = (
            xa_air_blk_term(tb)
            if ((not (tb is None)) and
                (xa_air_blk_params(tb) is None) and
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "lv-wdisp"))) and
                al_truthy(xa_air_r3db_iv_ok_p(xa_air_blk_insts(tb), 0, al_len(xa_air_blk_insts(tb)), sym("slow"))))
            else None
        )
        ttas = (
            xa_air_term_args(ttm)
            if ((not (ttm is None)) and
                al_equal(str(xa_air_term_op(ttm)), "br") and
                al_num_eq(xa_list_len(xa_air_term_args(ttm)), 3) and
                (xa_air_term_attrs(ttm) is None))
            else None
        )
        fr = (None if (ttas is None) else nth(1, ttas))
        sr2 = (None if (ttas is None) else nth(2, ttas))
        fi = (
            bi.get(nth(1, fr))
            if (pairp(fr) and
                al_eq(head(fr), sym("blk-ref")) and
                pairp(sr2) and
                al_eq(head(sr2), sym("blk-ref")) and
                al_equal(nth(1, sr2), nth(1, r1)) and
                al_equal(nth(2, sr2), nth(2, r1)) and
                al_equal(nth(2, fr), nth(2, r1)))
            else None
        )
        fb = (
            al_vec_ref(blocks, fi)
            if ((not (fi is None)) and
                (not al_num_eq(fi, si)) and
                (not al_num_eq(fi, ti)) and
                (not al_num_eq(fi, d)))
            else None
        )
        hit = (
            (
                (
                    (
                        xa_air_r3db_reach_ok_p([fi], {}, blocks, bi, sym("fast"))
                        if al_truthy(xa_air_r3db_reach_ok_p([si], {}, blocks, bi, sym("slow")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-wfh")))
                    else None
                )
                if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(fb), "lv-bce-fh"))
                else None
            )
            if (not (fb is None))
            else None
        )
        nbk = (
            xa_air_mk_blk(
                d,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                xa_air_mk_term("jump", [r1], xa_air_term_src(tm), None),
                xa_air_blk_attrs(blk)
            )
            if al_truthy(hit)
            else blk
        )
        return xa_air_r3db_scan(blocks, al_wrap((d + 1)), nb, bi, cons(nbk, acc), (chg if al_truthy(chg) else hit))

# Public entry: drop duplicate BCE-free loop clones left behind when post-IPA dominator propagation clears the fallback loop.
def xa_air_opt_r3_drop_dup_bce_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if ((not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (nb < 4) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        r = xa_air_r3db_scan(blocks, 0, nb, xa_air_fn_blkidx(fn), None, None)
        if (not al_truthy(tail(r))):
            return fn
        else:
            out = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, head(r)))
            if al_truthy(xa_air_opt_loop_fn_ok_p(out)):
                return out
            else:
                return fn

