# [Alien pure view (python) | 177 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# `(11 d k)` / `(12 d k)` add-ri/sub-ri arm.
def xa_be_x64_peep_arm_11_12(ins, op, r1, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, const_m, last_flags, back_m, edge_cm, acc):
    d = head(tail(ins))
    d_root = (
        d
        if ((copy_m is None) or al_num_eq(d, 4) or al_num_eq(d, 5))
        else xa_be_x64_peep_copy_root(d, copy_m, 4)
    )
    disp0 = (nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))
    if ((not al_num_eq(d, 4)) and
        (not al_num_eq(d, 5)) and
        pairp(r1) and
        (al_num_eq(head(head(r1)), 11) or al_num_eq(head(head(r1)), 12)) and
        al_num_eq(nth(1, head(r1)), d) and
        al_truthy((
            lambda op1:
                (
                    lambda d2:
                        (
                            lambda delta:
                                (
                                    (xa_be_x64_peep_flags_dead_next_p(tail(r1), tail(ref_m), 8) if (delta <= 2147483647) else None)
                                    if (delta >= -2147483647)
                                    else None
                                )
                        )(al_wrap((disp0 + d2)))
                )((nth(2, head(r1)) if al_num_eq(op1, 11) else al_wrap((0 - nth(2, head(r1))))))
        )(head(head(r1))))):
        op1 = head(head(r1))
        d2 = (nth(2, head(r1)) if al_num_eq(op1, 11) else al_wrap((0 - nth(2, head(r1)))))
        delta = al_wrap((disp0 + d2))
        if al_num_eq(delta, 0):
            return xa_be_x64_peep_run_ex(
                tail(r1),
                ref_m,
                safe_slot_min,
                has_jtbl_p,
                copy_m,
                and_m,
                slot_m,
                const_m,
                None,
                back_m,
                edge_cm,
                acc
            )
        else:
            folded = ([11, d, delta] if (delta > 0) else [12, d, al_wrap((0 - delta))])
            return xa_be_x64_peep_run_ex(
                cons(folded, tail(r1)),
                ref_m,
                safe_slot_min,
                has_jtbl_p,
                copy_m,
                and_m,
                slot_m,
                const_m,
                None,
                back_m,
                edge_cm,
                acc
            )
    elif ((not al_num_eq(d_root, d)) and
        (not al_num_eq(d_root, 4)) and
        (not al_num_eq(d_root, 5)) and
        (not al_num_eq(disp0, 0)) and
        al_truthy(xa_be_x64_i32_fits(disp0)) and
        al_truthy(xa_be_x64_peep_flags_dead_next_p(r1, tail(ref_m), 8))):
        cm_post = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        return xa_be_x64_peep_run_ex(
            cons([14, d, d_root, disp0], r1),
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm_post,
            and_m,
            slot_m,
            const_m,
            last_flags,
            back_m,
            edge_cm,
            acc
        )
    else:
        cm1 = (None if (copy_m is None) else xa_be_x64_peep_al_del_copy(d, copy_m, None))
        am1 = (None if (and_m is None) else xa_be_x64_peep_al_del_and(d, and_m, None))
        sm1 = xa_be_x64_peep_al_xfer_slot_reg(d, copy_m, slot_m)
        km1 = (None if (const_m is None) else xa_be_x64_peep_al_del_const(d, const_m, None))
        return xa_be_x64_peep_run_ex(
            r1,
            ref_m,
            safe_slot_min,
            has_jtbl_p,
            cm1,
            am1,
            sm1,
            km1,
            None,
            back_m,
            edge_cm,
            cons(ins, acc)
        )

# Backwards-compatible 9-argument entry point for direct selftests and callers without an initial `const-m`.
def xa_be_x64_peep_run(xs, ref_m, safe_slot_min, has_jtbl_p, copy_m, and_m, slot_m, last_flags, acc):
    return xa_be_x64_peep_run_ex(
        xs,
        ref_m,
        safe_slot_min,
        has_jtbl_p,
        copy_m,
        and_m,
        slot_m,
        None,
        last_flags,
        None,
        None,
        acc
    )

# Scan all blocks of an AIR function and return `(has-switch-p . has-fp-get-p)` for peephole safety bounds.
def xa_be_x64_fn_has_jtbl_or_fp_p(blks, i, n, has_sw, has_fp):
    if (i >= n):
        return cons(has_sw, has_fp)
    else:
        blk = xa_air_v_blk_at(blks, i)
        tm = xa_air_blk_term(blk)
        sw1 = (
            has_sw
            if al_truthy(has_sw)
            else (al_bool((not (tm is None))) and al_equal(str(xa_air_term_op(tm)), "switch"))
        )
        fp1 = (
            has_fp
            if al_truthy(has_fp)
            else xa_be_x64_blk_has_fp_get_p(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)))
        )
        return xa_be_x64_fn_has_jtbl_or_fp_p(blks, al_wrap((i + 1)), n, sw1, fp1)

# Return true if any instruction in a block is `l.fp.get`, which may alias stack slots via raw frame pointers.
def xa_be_x64_blk_has_fp_get_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (al_eq(op, sym("l.fp.get")) or al_equal(op, "l.fp.get"))
    )(xa_air_inst_op(xa_air_v_inst_at(insts, i)))):
        return True
    else:
        return xa_be_x64_blk_has_fp_get_p(insts, al_wrap((i + 1)), n)

# Collect `(47 lbl)` data-table relocation labels appended between `d-old` and `d-new` into `ref-m`.
def xa_be_x64_peep_collect_data_lbls(d_new, d_old, ref_m):
    if ((d_new is None) or al_eq(d_new, d_old)):
        return ref_m
    else:
        it = head(d_new)
        if (pairp(it) and al_num_eq(head(it), 47)):
            l = nth(1, it)
            return xa_be_x64_peep_collect_data_lbls(tail(d_new), d_old, (ref_m if (l in ref_m) else map_put(ref_m, l, True)))
        else:
            return xa_be_x64_peep_collect_data_lbls(tail(d_new), d_old, ref_m)

# Scan a block's instructions for direct user calls and record `flbl -> declared-arity` (0..5) in `m`.
def xa_be_x64_collect_blk_arities(insts, i, n, fn_lbl_map, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else (symbol_to_string(op0) if symbolp(op0) else str(op0)))
        if ((al_len(op) > 0) and
            al_num_eq(al_at(op, 0), 99) and
            (al_equal(op, "call") or al_equal(op, "call.u"))):
            cname = xa_air_v_callee_name(xa_air_inst_args(ins))
            h = (None if ((cname is None) or (fn_lbl_map is None)) else fn_lbl_map.get(cname))
            if ((not (h is None)) and numberp(nth(2, h)) and (nth(2, h) >= 0) and (nth(2, h) <= 5)):
                return xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, map_put(m, nth(0, h), nth(2, h)))
            else:
                return xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, m)
        else:
            return xa_be_x64_collect_blk_arities(insts, al_wrap((i + 1)), n, fn_lbl_map, m)

# Collect declared fixed arities (0..5) of direct user callees/tailcallees referenced by one function.
def xa_be_x64_collect_fn_arities(blks, i, n, fn_lbl_map, m):
    if ((i >= n) or (fn_lbl_map is None)):
        return m
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        m1 = xa_be_x64_collect_blk_arities(insts, 0, xa_air_v_ninsts(insts), fn_lbl_map, m)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)
        else:
            top0 = xa_air_term_op(tm)
            top = (top0 if stringp(top0) else (symbol_to_string(top0) if symbolp(top0) else str(top0)))
            if ((al_len(top) > 0) and
                al_num_eq(al_at(top, 0), 116) and
                (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))):
                cname = xa_air_v_callee_name(xa_air_term_args(tm))
                h = (None if (cname is None) else fn_lbl_map.get(cname))
                if ((not (h is None)) and numberp(nth(2, h)) and (nth(2, h) >= 0) and (nth(2, h) <= 5)):
                    return xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, map_put(m1, nth(0, h), nth(2, h)))
                else:
                    return xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)
            else:
                return xa_be_x64_collect_fn_arities(blks, al_wrap((i + 1)), n, fn_lbl_map, m1)

# Frame facts `fr` for xa-air-ra-resolve-parcopy-fp: nil when the function has SIMD values (their 16-byte XMM moves
# go through the frame scratch), else `(list "xmm15")` when the RA target reserves the free FP scratch `xmm15` (SysV
# and Android x86-64), or `(list nil)` (Win64, where `xmm15` is callee-saved and only `r11` may break FP cycles).
def xa_be_x64_parcopy_fpo(fr):
    if al_truthy(xa_be_x64_fr_has_simd(fr)):
        return None
    elif al_truthy(xa_be_x64_xmm_free_p(fr, 15)):
        return ["xmm15"]
    else:
        return [None]

# Resolve x86-64 parallel-copy `pairs` using `fr`'s register scratch facts so cycles avoid frame scratch slots.
def xa_be_x64_resolve_parcopy_fr(pairs, fr):
    return xa_air_ra_resolve_parcopy_fp(pairs, "r11", xa_be_x64_parcopy_fpo(fr))

# Count all references (branches, jumps, calls, RIP-relative loads/stores, jump-table `.quad`) to each label.
# local
def xa_be_x64_ext_lbl_refs(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 15) or
            al_num_eq(op, 16) or
            al_num_eq(op, 180)):
            l = nth(2, ins)
            return xa_be_x64_ext_lbl_refs(tail(xs), map_put(m, l, al_wrap(((m.get(l) if (l in m) else 0) + 1))))
        elif (al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 17) or
            al_num_eq(op, 47)):
            l = nth(1, ins)
            return xa_be_x64_ext_lbl_refs(tail(xs), map_put(m, l, al_wrap(((m.get(l) if (l in m) else 0) + 1))))
        else:
            return xa_be_x64_ext_lbl_refs(tail(xs), m)

# True when `xs` contains an indirect register jump (`op 60` `jmp-r`), so CFG/label passes fail closed.
# local
def xa_be_x64_ext_has_indirect_p(xs):
    if (xs is None):
        return None
    elif al_num_eq(head(head(xs)), 60):
        return True
    else:
        return xa_be_x64_ext_has_indirect_p(tail(xs))

# Convert unsigned 16-bit constant `k` (`0..65535`) to its sign-extended 64-bit value.
# local
def xa_be_x64_ext_sext16(k):
    if (k >= 32768):
        return (k - 65536)
    else:
        return k

# True when `ins` is a straight-line op that neither reads nor writes GPR `r` (safe inside a u16-skip prefix).
# local
def xa_be_x64_ext_indep_ins_p(ins, r):
    op = head(ins)
    if (al_num_eq(op, 51) or al_num_eq(op, 191)):
        return True
    elif (al_num_eq(op, 1) or
        al_num_eq(op, 2) or
        al_num_eq(op, 14) or
        al_num_eq(op, 22) or
        al_num_eq(op, 26) or
        al_num_eq(op, 28) or
        al_num_eq(op, 38) or
        al_num_eq(op, 135) or
        al_num_eq(op, 143) or
        al_num_eq(op, 245) or
        al_num_eq(op, 261) or
        al_num_eq(op, 263)):
        return (al_bool((not al_num_eq(head(tail(ins)), r))) and al_bool((not al_num_eq(nth(2, ins), r))))
    elif (al_num_eq(op, 4) or al_num_eq(op, 10) or al_num_eq(op, 31) or al_num_eq(op, 141)):
        return al_bool((not al_num_eq(head(tail(ins)), r)))
    elif al_num_eq(op, 140):
        return al_bool((not al_num_eq(nth(2, ins), r)))
    else:
        return None

# Skip an `r`-independent prefix before `(10 r K)` allowing forward join labels `(0 L)` whose every reference in
# `lrc-m` originates inside the skipped prefix (zero external predecessors). Returns `(cons rev-prefix tail)` or nil.
# local
def xa_be_x64_ext_skip_u16(r, xs, lt_m, lrc_m, in_m, pend_m, fuel: int, acc):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 10) and al_num_eq(head(tail(ins)), r)):
            if al_num_eq(al_len(pend_m), 0):
                return cons(acc, xs)
            else:
                return None
        elif al_num_eq(op, 0):
            l = nth(1, ins)
            if ((l in in_m) and al_num_eq(in_m.get(l), (lrc_m.get(l) if (l in lrc_m) else 0))):
                return xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in_m, (map_del(pend_m, l) if (l in pend_m) else pend_m), al_wrap((fuel - 1)), cons(ins, acc))
            else:
                return None
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            l = nth(2, ins)
            in1 = map_put(in_m, l, al_wrap(((in_m.get(l) if (l in in_m) else 0) + 1)))
            dead_p = xa_be_x64_pp_dead_at_tgt_p(r, l, lt_m, True)
            p1 = (pend_m if al_truthy(dead_p) else map_put(pend_m, l, True))
            return xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in1, p1, al_wrap((fuel - 1)), cons(ins, acc))
        elif al_truthy(xa_be_x64_ext_indep_ins_p(ins, r)):
            return xa_be_x64_ext_skip_u16(r, tail(xs), lt_m, lrc_m, in_m, pend_m, al_wrap((fuel - 1)), cons(ins, acc))
        else:
            return None

# Fold `(143 r b d) (31 r 65535)` across an internal-only join prefix into signed 16-bit equality `cmp`s.
# local
def xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m):
    r = head(tail(ins))
    if (al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        (r1 is None) or
        (not al_num_eq(head(head(r1)), 31)) or
        (not al_num_eq(head(tail(head(r1))), r)) or
        (not al_equal(nth(2, head(r1)), 65535)) or
        (tail(r1) is None) or
        (not al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))):
        return None
    else:
        sk = xa_be_x64_ext_skip_u16(r, tail(r1), lt_m, lrc_m, {}, {}, 28, None)
        if (sk is None):
            return None
        else:
            pre_rev = head(sk)
            c2 = tail(sk)
            ci = head(c2)
            if (not (al_num_eq(head(ci), 10) and
                al_num_eq(head(tail(ci)), r) and
                numberp(nth(2, ci)) and
                (nth(2, ci) >= 0) and
                (nth(2, ci) <= 65535) and
                pairp(tail(c2)) and
                (al_num_eq(head(head(tail(c2))), 5) or al_num_eq(head(head(tail(c2))), 6)) and
                (al_equal(head(tail(head(tail(c2)))), "e") or al_equal(head(tail(head(tail(c2)))), "ne")) and
                al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(c2))), lt_m, True)) and
                al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(c2)))), 16)))):
                return None
            else:
                sk1 = xa_be_x64_ext_sext16(nth(2, ci))
                j1 = head(tail(c2))
                r3 = tail(tail(c2))
                mid = xa_append_fast(pre_rev, [ins])
                if (al_truthy(xa_be_x64_pp_overwrites_soon_p(r, r3, lt_m, 12)) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(r3, 16))):
                    return cons(cons(j1, cons([10, r, sk1], mid)), r3)
                elif (pairp(r3) and
                    al_num_eq(head(head(r3)), 10) and
                    al_num_eq(head(tail(head(r3))), r) and
                    numberp(nth(2, head(r3))) and
                    (nth(2, head(r3)) >= 0) and
                    (nth(2, head(r3)) <= 65535) and
                    pairp(tail(r3)) and
                    (al_num_eq(head(head(tail(r3))), 5) or al_num_eq(head(head(tail(r3))), 6)) and
                    (al_equal(head(tail(head(tail(r3)))), "e") or al_equal(head(tail(head(tail(r3)))), "ne")) and
                    al_truthy(xa_be_x64_pp_dead_at_tgt_p(r, nth(2, head(tail(r3))), lt_m, True)) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, head(tail(r3)))), 16)) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(tail(tail(r3)), 16)) and
                    al_truthy(xa_be_x64_pp_overwrites_soon_p(r, tail(tail(r3)), lt_m, 16))):
                    return cons(
                        cons(
                            head(tail(r3)),
                            cons([10, r, xa_be_x64_ext_sext16(nth(2, head(r3)))], cons(j1, cons([10, r, sk1], mid)))
                        ),
                        tail(tail(r3))
                    )
                else:
                    return None

# Scan from `(143 r1 b1 d1) (31 r1 65535)` to a matching `(143 r2 b2 d2) (31 r2 65535) (22 r1/r2) (jcc e/ne)`
# rewriting any intermediate `(10 r1 K) (140 e/ne t)` to signed `sext16(K)` and dropping both `and 0xffff` masks.
# local
def xa_be_x64_ext_scan_u16_pair(r1, xs, lt_m, fuel: int, acc):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if (al_num_eq(op, 143) and
            (not al_num_eq(head(tail(ins)), r1)) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            (not al_num_eq(nth(2, ins), r1)) and
            pairp(rest) and
            al_num_eq(head(head(rest)), 31) and
            al_num_eq(head(tail(head(rest))), head(tail(ins))) and
            al_equal(nth(2, head(rest)), 65535) and
            pairp(tail(rest)) and
            al_num_eq(head(head(tail(rest))), 22) and
            pairp(tail(tail(rest))) and
            (al_num_eq(head(head(tail(tail(rest)))), 5) or al_num_eq(head(head(tail(tail(rest)))), 6)) and
            (al_equal(head(tail(head(tail(tail(rest))))), "e") or
                al_equal(head(tail(head(tail(tail(rest))))), "ne"))):
            r2 = head(tail(ins))
            cmpi = head(tail(rest))
            jcc = head(tail(tail(rest)))
            tail_2 = tail(tail(tail(rest)))
            ca = head(tail(cmpi))
            cb = nth(2, cmpi)
            if (((al_num_eq(ca, r1) and al_num_eq(cb, r2)) or (al_num_eq(ca, r2) and al_num_eq(cb, r1))) and
                al_truthy(xa_be_x64_pp_flags_dead_p(tail_2, 16)) and
                al_truthy(xa_be_x64_pp_flags_dead_p(lt_m.get(nth(2, jcc)), 16)) and
                al_truthy(xa_be_x64_pp_dead_at_tgt_p(r1, nth(2, jcc), lt_m, True)) and
                al_truthy(xa_be_x64_pp_dead_at_tgt_p(r2, nth(2, jcc), lt_m, True)) and
                al_truthy(xa_be_x64_pp_overwrites_soon_p(r1, tail_2, lt_m, 16)) and
                al_truthy(xa_be_x64_pp_overwrites_soon_p(r2, tail_2, lt_m, 16))):
                return cons(cons(jcc, cons(cmpi, cons(ins, acc))), tail_2)
            else:
                return None
        elif (al_num_eq(op, 10) and
            al_num_eq(head(tail(ins)), r1) and
            numberp(nth(2, ins)) and
            (nth(2, ins) >= 0) and
            (nth(2, ins) <= 65535) and
            pairp(rest) and
            al_num_eq(head(head(rest)), 140) and
            (al_equal(head(tail(head(rest))), "e") or al_equal(head(tail(head(rest))), "ne")) and
            (not al_num_eq(nth(2, head(rest)), r1)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(rest), 16))):
            return xa_be_x64_ext_scan_u16_pair(r1, tail(rest), lt_m, al_wrap((fuel - 2)), cons(head(rest), cons([10, r1, xa_be_x64_ext_sext16(nth(2, ins))], acc)))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            al_truthy(xa_be_x64_pp_dead_at_tgt_p(r1, nth(2, ins), lt_m, True))):
            return xa_be_x64_ext_scan_u16_pair(r1, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        elif al_truthy(xa_be_x64_ext_indep_ins_p(ins, r1)):
            return xa_be_x64_ext_scan_u16_pair(r1, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        else:
            return None

# Try folding paired `movswq + and 65535` equality comparisons (`r1 == r2`) without either 65535 mask.
# local
def xa_be_x64_ext_try_u16_pair(ins, r1, lt_m):
    r = head(tail(ins))
    if (al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        (r1 is None) or
        (not al_num_eq(head(head(r1)), 31)) or
        (not al_num_eq(head(tail(head(r1))), r)) or
        (not al_equal(nth(2, head(r1)), 65535)) or
        (tail(r1) is None) or
        (not al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16)))):
        return None
    else:
        return xa_be_x64_ext_scan_u16_pair(r, tail(r1), lt_m, 24, [ins])

# Fold `(148 tmp b i 0 d0)` (`lea [b+i+d0]`) into indexed 64-bit/8-bit load/store `(187/188/40/41)` when `tmp` dies.
# local
def xa_be_x64_ext_try_lea_mem(ins, r1, lt_m):
    if ((r1 is None) or (not al_num_eq(nth(4, ins), 0))):
        return None
    else:
        tmp = nth(1, ins)
        b = nth(2, ins)
        ix = nth(3, ins)
        d0 = nth(5, ins)
        i1 = head(r1)
        op1 = head(i1)
        r2 = tail(r1)
        if (al_num_eq(tmp, 4) or al_num_eq(tmp, 5) or al_num_eq(ix, 4)):
            return None
        elif (al_num_eq(op1, 38) and
            al_num_eq(nth(2, i1), tmp) and
            (not al_num_eq(tmp, b)) and
            (not al_num_eq(tmp, ix)) and
            (not al_num_eq(head(tail(i1)), tmp)) and
            (not al_num_eq(head(tail(i1)), b)) and
            (not al_num_eq(head(tail(i1)), ix)) and
            pairp(r2) and
            al_num_eq(head(head(r2)), 34) and
            al_num_eq(head(tail(head(r2))), head(tail(i1))) and
            pairp(tail(r2)) and
            al_num_eq(head(head(tail(r2))), 38) and
            al_num_eq(head(tail(head(tail(r2)))), tmp) and
            al_num_eq(nth(2, head(tail(r2))), tmp) and
            al_truthy(xa_be_x64_i32_fits((d0 + nth(3, i1)))) and
            al_truthy(xa_be_x64_i32_fits((d0 + nth(3, head(tail(r2)))))) and
            (not (al_num_eq(b, 5) and (((d0 + nth(3, i1)) < 0) or ((d0 + nth(3, head(tail(r2)))) < 0))))):
            return cons(
                [
                    [40, tmp, b, ix, (d0 + nth(3, head(tail(r2))))],
                    head(r2),
                    [40, head(tail(i1)), b, ix, (d0 + nth(3, i1))]
                ],
                tail(tail(r2))
            )
        elif ((al_num_eq(op1, 2) or al_num_eq(op1, 38)) and
            al_num_eq(nth(2, i1), tmp) and
            al_truthy(xa_be_x64_i32_fits((d0 + nth(3, i1)))) and
            (not (al_num_eq(b, 5) and ((d0 + nth(3, i1)) < 0))) and
            (al_num_eq(head(tail(i1)), tmp) or al_truthy(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, 12)))):
            return cons([[(187 if al_num_eq(op1, 2) else 40), head(tail(i1)), b, ix, (d0 + nth(3, i1))]], r2)
        elif ((al_num_eq(op1, 3) or al_num_eq(op1, 39)) and
            al_num_eq(nth(1, i1), tmp) and
            (not al_num_eq(nth(3, i1), tmp)) and
            al_truthy(xa_be_x64_i32_fits((d0 + nth(2, i1)))) and
            (not (al_num_eq(b, 5) and ((d0 + nth(2, i1)) < 0))) and
            al_truthy(xa_be_x64_pp_overwrites_soon_p(tmp, r2, lt_m, 12))):
            return cons([[(188 if al_num_eq(op1, 3) else 41), b, ix, nth(3, i1), (d0 + nth(2, i1))]], r2)
        else:
            return None

# Linear pass for extended u16-mask elision and `lea` + indexed load/store folding.
# local
def xa_be_x64_ext_u16_lea_loop(xs, lt_m, lrc_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 143) and (not (xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m) is None))):
            m = xa_be_x64_ext_try_u16_join(ins, r1, lt_m, lrc_m)
            return xa_be_x64_ext_u16_lea_loop(tail(m), lt_m, lrc_m, append(head(m), acc))
        elif (al_num_eq(op, 148) and (not (xa_be_x64_ext_try_lea_mem(ins, r1, lt_m) is None))):
            m = xa_be_x64_ext_try_lea_mem(ins, r1, lt_m)
            return xa_be_x64_ext_u16_lea_loop(tail(m), lt_m, lrc_m, append(head(m), acc))
        else:
            return xa_be_x64_ext_u16_lea_loop(r1, lt_m, lrc_m, cons(ins, acc))

# Second linear pass for paired `movswq + and 65535` equality comparisons (after internal-join u16 folding).
# local
def xa_be_x64_ext_u16_pair_loop(xs, lt_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 143) and (not (xa_be_x64_ext_try_u16_pair(ins, r1, lt_m) is None))):
            m = xa_be_x64_ext_try_u16_pair(ins, r1, lt_m)
            return xa_be_x64_ext_u16_pair_loop(tail(m), lt_m, append(head(m), acc))
        else:
            return xa_be_x64_ext_u16_pair_loop(r1, lt_m, cons(ins, acc))

# Bitmask of GPRs overwritten by `ins` (65535 for calls/unknown ops so range facts stay conservative).
# local
def xa_be_x64_ext_def_mask(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
        return 0
    elif al_equal(__xar_case_k, 17):
        return 2048
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 52):
        return 4
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238):
        return 5
    else:
        return 65535

# Clear bit `r` from a 16-bit GPR mask.
# local
def xa_be_x64_ext_clr(m, r):
    return (m & (65535 ^ al_wrap((1 << (r & 63)))))

# Update straight-line `(u8 . (u16 . lo))` value-range bitmasks across `ins` (reset at labels/calls).
# local
def xa_be_x64_ext_step_u16m(ins, u8, u16, lo):
    op = head(ins)
    if (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59) or al_num_eq(op, 60)):
        return [0, 0, 0]
    elif (al_num_eq(op, 38) or al_num_eq(op, 40)):
        b = al_wrap((1 << (head(tail(ins)) & 63)))
        return [(u8 | b), (u16 | b), (lo | b)]
    elif (al_num_eq(op, 31) and numberp(nth(2, ins)) and (nth(2, ins) >= 0) and (nth(2, ins) <= 65535)):
        d = head(tail(ins))
        b = al_wrap((1 << (d & 63)))
        k = nth(2, ins)
        return [
            ((u8 | b) if (k <= 255) else xa_be_x64_ext_clr(u8, d)),
            (u16 | b),
            ((lo | b) if (k <= 60000) else xa_be_x64_ext_clr(lo, d))
        ]
    elif (al_num_eq(op, 34) and
        al_equal(nth(2, ins), 8) and
        (not al_num_eq((u8 & al_wrap((1 << (head(tail(ins)) & 63)))), 0))):
        d = head(tail(ins))
        b = al_wrap((1 << (d & 63)))
        return [xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d)]
    elif (al_num_eq(op, 25) and
        (not al_num_eq((u16 & al_wrap((1 << (head(tail(ins)) & 63)))), 0)) and
        (not al_num_eq((u16 & al_wrap((1 << (nth(2, ins) & 63)))), 0))):
        d = head(tail(ins))
        return [xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    elif (al_num_eq(op, 33) and
        al_equal(nth(2, ins), 65535) and
        (not al_num_eq((u16 & al_wrap((1 << (head(tail(ins)) & 63)))), 0))):
        d = head(tail(ins))
        return [xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    elif (al_num_eq(op, 32) and
        numberp(nth(2, ins)) and
        (nth(2, ins) >= 0) and
        (nth(2, ins) <= 65535) and
        (not al_num_eq((u16 & al_wrap((1 << (head(tail(ins)) & 63)))), 0))):
        d = head(tail(ins))
        return [xa_be_x64_ext_clr(u8, d), (u16 | al_wrap((1 << (d & 63)))), xa_be_x64_ext_clr(lo, d)]
    elif al_num_eq(op, 1):
        d = head(tail(ins))
        s = nth(2, ins)
        bd = al_wrap((1 << (d & 63)))
        bs = al_wrap((1 << (s & 63)))
        return [
            (xa_be_x64_ext_clr(u8, d) if al_num_eq((u8 & bs), 0) else (u8 | bd)),
            (xa_be_x64_ext_clr(u16, d) if al_num_eq((u16 & bs), 0) else (u16 | bd)),
            (xa_be_x64_ext_clr(lo, d) if al_num_eq((lo & bs), 0) else (lo | bd))
        ]
    elif (al_num_eq(op, 14) and
        numberp(nth(3, ins)) and
        (nth(3, ins) >= 0) and
        (nth(3, ins) <= 4096) and
        (not al_num_eq((lo & al_wrap((1 << (nth(2, ins) & 63)))), 0))):
        d = head(tail(ins))
        b = al_wrap((1 << (d & 63)))
        return [xa_be_x64_ext_clr(u8, d), (u16 | b), xa_be_x64_ext_clr(lo, d)]
    else:
        km = (65535 ^ xa_be_x64_ext_def_mask(ins))
        return [(u8 & km), (u16 & km), (lo & km)]

# Fold 16-bit byte-swap `(shr v 8) | ((shl v 8) & 0xff00)` into `(1 a v) (138 a) (35 a 16)` when `v` is proven u16.
# local
def xa_be_x64_ext_bs16_loop(xs, lt_m, lrc, u8, u16, lo, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 28) and
            al_num_eq(head(tail(ins)), nth(2, ins)) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            al_equal(head(tail(head(r1))), "s") and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 10) and
            al_num_eq(head(tail(head(tail(r1)))), head(tail(ins))) and
            numberp(nth(2, head(tail(r1)))) and
            (nth(2, head(tail(r1))) >= 0) and
            (nth(2, head(tail(r1))) <= 60000) and
            pairp(tail(tail(r1))) and
            (al_num_eq(head(head(tail(tail(r1)))), 5) or al_num_eq(head(head(tail(tail(r1)))), 6)) and
            al_equal(head(tail(head(tail(tail(r1))))), "g")):
            b = al_wrap((1 << (head(tail(ins)) & 63)))
            return xa_be_x64_ext_bs16_loop(tail(tail(tail(r1))), lt_m, lrc, u8, (u16 | b), (lo | b), cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc)))))
        elif (al_num_eq(op, 10) and
            numberp(nth(2, ins)) and
            (nth(2, ins) >= 65535) and
            (not al_num_eq((u16 & al_wrap((1 << (head(tail(ins)) & 63)))), 0)) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            al_equal(head(tail(head(r1))), "a") and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16))):
            return xa_be_x64_ext_bs16_loop(tail(r1), lt_m, lrc, u8, u16, lo, acc)
        elif (al_num_eq(op, 56) and
            (not al_num_eq(head(tail(ins)), nth(2, ins))) and
            (not (xa_be_x64_ext_match_csum_fold(ins, r1, lrc) is None))):
            mf = xa_be_x64_ext_match_csum_fold(ins, r1, lrc)
            res = nth(0, mf)
            oth = nth(1, mf)
            has_cl = nth(4, mf)
            return xa_be_x64_ext_bs16_loop(nth(2, mf), lt_m, lrc, (0 if al_truthy(has_cl) else xa_be_x64_ext_clr(xa_be_x64_ext_clr(u8, res), oth)), (
                al_wrap((1 << (res & 63)))
                if al_truthy(has_cl)
                else (xa_be_x64_ext_clr(u16, oth) | al_wrap((1 << (res & 63))))
            ), (0 if al_truthy(has_cl) else xa_be_x64_ext_clr(xa_be_x64_ext_clr(lo, res), oth)), append(nth(3, mf), acc))
        elif (al_num_eq(op, 1) and
            (not al_num_eq(head(tail(ins)), nth(2, ins))) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            (not al_num_eq((u16 & al_wrap((1 << (nth(2, ins) & 63)))), 0)) and
            pairp(r1) and
            al_equal(head(r1), [35, head(tail(ins)), 8]) and
            pairp(tail(r1)) and
            al_equal(head(tail(r1)), [34, nth(2, ins), 8]) and
            pairp(tail(tail(r1))) and
            al_equal(head(tail(tail(r1))), [31, nth(2, ins), 65280]) and
            pairp(tail(tail(tail(r1)))) and
            al_equal(head(tail(tail(tail(r1)))), [25, head(tail(ins)), nth(2, ins)]) and
            al_truthy(xa_be_x64_pp_overwrites_soon_p(nth(2, ins), tail(tail(tail(tail(r1)))), lt_m, 20)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(tail(tail(tail(r1)))), 16))):
            a = head(tail(ins))
            v = nth(2, ins)
            return xa_be_x64_ext_bs16_loop(tail(tail(tail(tail(r1)))), lt_m, lrc, xa_be_x64_ext_clr(u8, a), (u16 | al_wrap((1 << (a & 63)))), xa_be_x64_ext_clr(lo, a), cons([35, a, 16], cons([138, a], cons([1, a, v], acc))))
        elif (al_num_eq(op, 1) and
            (not al_num_eq(head(tail(ins)), nth(2, ins))) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            (not al_num_eq((u16 & al_wrap((1 << (nth(2, ins) & 63)))), 0)) and
            pairp(r1) and
            al_equal(head(r1), [35, head(tail(ins)), 8]) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 1) and
            al_num_eq(nth(2, head(tail(r1))), nth(2, ins)) and
            al_truthy((
                lambda a, v, b, r3:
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
                                                                xa_be_x64_pp_flags_dead_p(tail(tail(tail(r3))), 16)
                                                                if al_truthy(xa_be_x64_pp_overwrites_soon_p(b, tail(tail(tail(r3))), lt_m, 20))
                                                                else None
                                                            )
                                                            if al_equal(head(tail(tail(r3))), [25, a, b])
                                                            else None
                                                        )
                                                        if pairp(tail(tail(r3)))
                                                        else None
                                                    )
                                                    if al_equal(head(tail(r3)), [31, b, 65280])
                                                    else None
                                                )
                                                if pairp(tail(r3))
                                                else None
                                            )
                                            if al_equal(head(r3), [34, b, 8])
                                            else None
                                        )
                                        if pairp(r3)
                                        else None
                                    )
                                    if (not al_num_eq(b, 5))
                                    else None
                                )
                                if (not al_num_eq(b, 4))
                                else None
                            )
                            if (not al_num_eq(b, v))
                            else None
                        )
                        if (not al_num_eq(b, a))
                        else None
                    )
            )(head(tail(ins)), nth(2, ins), head(tail(head(tail(r1)))), tail(tail(r1))))):
            a = head(tail(ins))
            v = nth(2, ins)
            tail_2 = tail(tail(tail(tail(tail(r1)))))
            return xa_be_x64_ext_bs16_loop(tail_2, lt_m, lrc, xa_be_x64_ext_clr(u8, a), (u16 | al_wrap((1 << (a & 63)))), xa_be_x64_ext_clr(lo, a), cons([35, a, 16], cons([138, a], cons([1, a, v], acc))))
        else:
            st = xa_be_x64_ext_step_u16m(ins, u8, u16, lo)
            return xa_be_x64_ext_bs16_loop(r1, lt_m, lrc, nth(0, st), nth(1, st), nth(2, st), cons(ins, acc))

# Match 4-instruction 16-bit fold step `(1 dst src) (31 dst 65535) (35 src 16) (23 dst src)`; returns `(rev-4 . tail)`.
# local
def xa_be_x64_ext_match_f16(xs, dst, src):
    if (pairp(xs) and
        al_equal(head(xs), [1, dst, src]) and
        pairp(tail(xs)) and
        al_equal(head(tail(xs)), [31, dst, 65535]) and
        pairp(tail(tail(xs))) and
        al_equal(head(tail(tail(xs))), [35, src, 16]) and
        pairp(tail(tail(tail(xs)))) and
        al_equal(head(tail(tail(tail(xs)))), [23, dst, src])):
        return cons(
            [head(tail(tail(tail(xs)))), head(tail(tail(xs))), head(tail(xs)), head(xs)],
            tail(tail(tail(tail(xs))))
        )
    else:
        return None

# Match full 64->16-bit 1's-complement fold `(56 d s) (35 s 32) (23 d s)` + 3x `f16` steps (+ optional `xor 0xffff`
# and single-reference `jne L; mov s, 65535; (0 L)` clamp). Returns `(list res other tail rev has-cl)` or nil.
# local
def xa_be_x64_ext_match_csum_fold(ins, r1, lrc):
    d = head(tail(ins))
    s = nth(2, ins)
    if (not (pairp(r1) and
        al_equal(head(r1), [35, s, 32]) and
        pairp(tail(r1)) and
        al_equal(head(tail(r1)), [23, d, s]))):
        return None
    else:
        p0 = [head(tail(r1)), head(r1), ins]
        m1 = xa_be_x64_ext_match_f16(tail(tail(r1)), s, d)
        if (m1 is None):
            return None
        else:
            m2 = xa_be_x64_ext_match_f16(tail(m1), d, s)
            if (m2 is None):
                return None
            else:
                m3 = xa_be_x64_ext_match_f16(tail(m2), s, d)
                if (m3 is None):
                    return None
                else:
                    acc0 = append(head(m3), append(head(m2), append(head(m1), p0)))
                    t0 = tail(m3)
                    has_x = (pairp(t0) and al_equal(head(t0), [33, s, 65535]))
                    acc1 = (cons(head(t0), acc0) if al_truthy(has_x) else acc0)
                    t1 = (tail(t0) if al_truthy(has_x) else t0)
                    has_cl = (
                        (
                            pairp(t1) and
                            (
                                (al_bool(al_num_eq(head(head(t1)), 5)) or al_bool(al_num_eq(head(head(t1)), 6))) and
                                (
                                    al_equal(head(tail(head(t1))), "ne") and
                                    (
                                        pairp(tail(t1)) and
                                        (
                                            al_equal(head(tail(t1)), [4, s, 65535]) and
                                            (
                                                pairp(tail(tail(t1))) and
                                                (
                                                    al_equal(head(tail(tail(t1))), [0, nth(2, head(t1))]) and
                                                    al_bool(al_num_eq((lrc.get(nth(2, head(t1))) if (nth(2, head(t1)) in lrc) else 0), 1))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                        if al_truthy(has_x)
                        else None
                    )
                    if al_truthy(has_cl):
                        return [
                            s,
                            d,
                            tail(tail(tail(t1))),
                            cons(head(tail(tail(t1))), cons(head(tail(t1)), cons(head(t1), acc1))),
                            True
                        ]
                    else:
                        return [s, d, t1, acc1, None]

# Fold `(4 m 4294967295)` (`0xffffffff`) followed by 1..2 32-bit zero-extension masks (`(1 d s) (26 d m)` and/or
# `(26 m s2)`) into zero-extending 32-bit `mov r32, r32` (`56`), dropping `(4 m 0xffffffff)` when `m` dies.
# local
def xa_be_x64_ext_try_zext32(ins, r1, lt_m):
    m = head(tail(ins))
    if (al_num_eq(m, 4) or al_num_eq(m, 5) or (not al_equal(nth(2, ins), 4294967295)) or (r1 is None)):
        return None
    else:
        i1 = head(r1)
        r2 = tail(r1)
        if (al_num_eq(head(i1), 1) and
            (not al_num_eq(head(tail(i1)), m)) and
            (not al_num_eq(nth(2, i1), m)) and
            (not al_num_eq(head(tail(i1)), 4)) and
            (not al_num_eq(head(tail(i1)), 5)) and
            pairp(r2) and
            al_num_eq(head(head(r2)), 26) and
            al_num_eq(head(tail(head(r2))), head(tail(i1))) and
            al_num_eq(nth(2, head(r2)), m) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(r2), 16))):
            d = head(tail(i1))
            s = nth(2, i1)
            tail_2 = tail(r2)
            p2 = xa_be_x64_ext_scan_zext32_second(m, tail_2, lt_m, 4, None)
            if (not (p2 is None)):
                return cons(xa_append_fast(head(p2), [[56, d, s]]), tail(p2))
            elif al_truthy(xa_be_x64_pp_overwrites_soon_p(m, tail_2, lt_m, 12)):
                return cons([[56, d, s]], tail_2)
            else:
                return None
        elif (al_num_eq(head(i1), 26) and
            al_num_eq(head(tail(i1)), m) and
            (not al_num_eq(nth(2, i1), m)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(r2, 16))):
            return cons([[56, m, nth(2, i1)]], r2)
        else:
            return None

# Scan up to `fuel` `m`-free instructions for `(26 m s2)` (flags dead afterward) to replace with `(56 m s2)`.
# local
def xa_be_x64_ext_scan_zext32_second(m, xs, lt_m, fuel: int, acc):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if (al_num_eq(op, 26) and
            al_num_eq(head(tail(ins)), m) and
            (not al_num_eq(nth(2, ins), m)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(rest, 16))):
            return cons(cons([56, m, nth(2, ins)], acc), rest)
        elif ((al_num_eq(op, 35) or
                al_num_eq(op, 34) or
                al_num_eq(op, 36) or
                al_num_eq(op, 11) or
                al_num_eq(op, 12)) and
            (not al_num_eq(head(tail(ins)), m))):
            return xa_be_x64_ext_scan_zext32_second(m, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        elif ((al_num_eq(op, 23) or
                al_num_eq(op, 24) or
                al_num_eq(op, 25) or
                al_num_eq(op, 27) or
                al_num_eq(op, 1)) and
            (not al_num_eq(head(tail(ins)), m)) and
            (not al_num_eq(nth(2, ins), m))):
            return xa_be_x64_ext_scan_zext32_second(m, rest, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        else:
            return None

# Fold `(4 m 0xffffffff)` + `and` into `(56 d s)` and drop local duplicate `(22 a b) (5/6 cc trap)` bounds checks.
# local
def xa_be_x64_ext_zext_dup_loop(xs, lt_m, p_a, p_b, p_cc, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 4) and (not (xa_be_x64_ext_try_zext32(ins, r1, lt_m) is None))):
            m = xa_be_x64_ext_try_zext32(ins, r1, lt_m)
            return xa_be_x64_ext_zext_dup_loop(tail(m), lt_m, -1, -1, "", append(head(m), acc))
        elif (al_num_eq(op, 22) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            al_truthy(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m))):
            a = head(tail(ins))
            b = nth(2, ins)
            cc = head(tail(head(r1)))
            if (al_num_eq(a, p_a) and
                al_num_eq(b, p_b) and
                al_equal(cc, p_cc) and
                al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16))):
                return xa_be_x64_ext_zext_dup_loop(tail(r1), lt_m, p_a, p_b, p_cc, acc)
            else:
                return xa_be_x64_ext_zext_dup_loop(tail(r1), lt_m, a, b, cc, cons(head(r1), cons(ins, acc)))
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return xa_be_x64_ext_zext_dup_loop(r1, lt_m, -1, -1, "", cons(ins, acc))
        else:
            dm = xa_be_x64_ext_def_mask(ins)
            keep = (
                al_bool((p_a >= 0)) and
                (
                    al_bool(al_num_eq((dm & al_wrap((1 << (p_a & 63)))), 0)) and
                    al_bool(al_num_eq((dm & al_wrap((1 << (p_b & 63)))), 0))
                )
            )
            return xa_be_x64_ext_zext_dup_loop(r1, lt_m, (p_a if al_truthy(keep) else -1), (p_b if al_truthy(keep) else -1), (p_cc if al_truthy(keep) else ""), cons(ins, acc))

# Extended post-liveness micro-peepholes for `single-ret-p` functions (u16-join/pair, lea+mem, bs16, zext32, dup-cmp).
# Fails closed if the function contains any indirect register jump (`op 60`).
def xa_be_x64_pp_ext_pass(ir):
    if ((ir is None) or al_truthy(xa_be_x64_ext_has_indirect_p(ir))):
        return ir
    else:
        lt1 = xa_be_x64_pp_lbl_tails(ir, {})
        lrc1 = xa_be_x64_ext_lbl_refs(ir, {})
        ir1 = xa_be_x64_ext_u16_lea_loop(ir, lt1, lrc1, None)
        lt2 = xa_be_x64_pp_lbl_tails(ir1, {})
        ir2 = xa_be_x64_ext_u16_pair_loop(ir1, lt2, None)
        lt3 = xa_be_x64_pp_lbl_tails(ir2, {})
        lrc3 = xa_be_x64_ext_lbl_refs(ir2, {})
        ir3 = xa_be_x64_ext_bs16_loop(ir2, lt3, lrc3, 0, 0, 0, None)
        lt4 = xa_be_x64_pp_lbl_tails(ir3, {})
        return xa_be_x64_ext_zext_dup_loop(ir3, lt4, -1, -1, "", None)

# Mark every `[rbp+off]` slot touched by non-64-bit, address-taking, or overlapping accesses as ineligible.
# Fails closed (`nil`) if any body op writes `rbp`/`rsp` or reads/escapes `rbp` (5) or `rsp` (4) outside epilogue.
# local
def xa_be_x64_sp_scan_rbp(xs, bad_m, offs_m):
    if (xs is None):
        return cons(bad_m, offs_m)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5)):
            if (al_num_eq(head(tail(ins)), 5) or al_num_eq(head(tail(ins)), 4)):
                return None
            else:
                off = nth(3, ins)
                return xa_be_x64_sp_scan_rbp(tail(xs), (map_put(bad_m, off, True) if ((off >= -8) or (not al_num_eq((off & 7), 0))) else bad_m), map_put(offs_m, off, al_wrap(((offs_m.get(off) if (off in offs_m) else 0) + 1))))
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_num_eq(nth(1, ins), 5)):
            if (al_num_eq(op, 3) and (al_num_eq(nth(3, ins), 5) or al_num_eq(nth(3, ins), 4))):
                return None
            else:
                off = nth(2, ins)
                return xa_be_x64_sp_scan_rbp(tail(xs), (map_put(bad_m, off, True) if ((off >= -8) or (not al_num_eq((off & 7), 0))) else bad_m), map_put(offs_m, off, al_wrap(((offs_m.get(off) if (off in offs_m) else 0) + 1))))
        elif (al_equal(ins, [18, 5]) or
            al_equal(ins, [19, 5]) or
            al_equal(ins, [1, 5, 4]) or
            al_equal(ins, [1, 4, 5])):
            return xa_be_x64_sp_scan_rbp(tail(xs), bad_m, offs_m)
        elif (al_truthy(xa_be_x64_sp_mentions_reg_p(ins, 5)) or
            al_truthy(xa_be_x64_sp_mentions_reg_p(ins, 4))):
            return None
        else:
            return xa_be_x64_sp_scan_rbp(tail(xs), bad_m, offs_m)

# True when `ins` uses GPR `r` in any explicit operand position (conservative `t` on unknown ops).
# local
def xa_be_x64_sp_mentions_reg_p(ins, r):
    op = head(ins)
    if (al_num_eq(op, 0) or
        al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9) or
        al_num_eq(op, 20) or
        al_num_eq(op, 21) or
        al_num_eq(op, 50) or
        al_num_eq(op, 51) or
        al_num_eq(op, 52) or
        al_num_eq(op, 75) or
        al_num_eq(op, 186) or
        al_num_eq(op, 191)):
        return None
    elif (al_num_eq(op, 1) or
        al_num_eq(op, 2) or
        al_num_eq(op, 14) or
        al_num_eq(op, 22) or
        al_num_eq(op, 23) or
        al_num_eq(op, 24) or
        al_num_eq(op, 25) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27) or
        al_num_eq(op, 28) or
        al_num_eq(op, 29) or
        al_num_eq(op, 30) or
        al_num_eq(op, 37) or
        al_num_eq(op, 38) or
        al_num_eq(op, 56) or
        al_num_eq(op, 69) or
        al_num_eq(op, 77) or
        al_num_eq(op, 78) or
        al_num_eq(op, 135) or
        al_num_eq(op, 139) or
        al_num_eq(op, 143) or
        al_num_eq(op, 245) or
        al_num_eq(op, 261) or
        al_num_eq(op, 163) or
        al_num_eq(op, 189)):
        return (al_bool(al_num_eq(nth(1, ins), r)) or al_bool(al_num_eq(nth(2, ins), r)))
    elif (al_num_eq(op, 3) or
        al_num_eq(op, 39) or
        al_num_eq(op, 72) or
        al_num_eq(op, 73) or
        al_num_eq(op, 74) or
        al_num_eq(op, 136) or
        al_num_eq(op, 144)):
        return (al_bool(al_num_eq(nth(1, ins), r)) or al_bool(al_num_eq(nth(3, ins), r)))
    elif (al_num_eq(op, 4) or
        al_num_eq(op, 10) or
        al_num_eq(op, 11) or
        al_num_eq(op, 12) or
        al_num_eq(op, 13) or
        al_num_eq(op, 15) or
        al_num_eq(op, 16) or
        al_num_eq(op, 18) or
        al_num_eq(op, 19) or
        al_num_eq(op, 31) or
        al_num_eq(op, 32) or
        al_num_eq(op, 33) or
        al_num_eq(op, 34) or
        al_num_eq(op, 35) or
        al_num_eq(op, 36) or
        al_num_eq(op, 57) or
        al_num_eq(op, 58) or
        al_num_eq(op, 61) or
        al_num_eq(op, 62) or
        al_num_eq(op, 63) or
        al_num_eq(op, 64) or
        al_num_eq(op, 65) or
        al_num_eq(op, 66) or
        al_num_eq(op, 238) or
        al_num_eq(op, 67) or
        al_num_eq(op, 70) or
        al_num_eq(op, 137) or
        al_num_eq(op, 138) or
        al_num_eq(op, 207) or
        al_num_eq(op, 141) or
        al_num_eq(op, 142) or
        al_num_eq(op, 183)):
        return al_bool(al_num_eq(nth(1, ins), r))
    elif (al_num_eq(op, 40) or
        al_num_eq(op, 41) or
        al_num_eq(op, 42) or
        al_num_eq(op, 43) or
        al_num_eq(op, 44) or
        al_num_eq(op, 45) or
        al_num_eq(op, 120) or
        al_num_eq(op, 148) or
        al_num_eq(op, 187) or
        al_num_eq(op, 188) or
        al_num_eq(op, 190) or
        al_num_eq(op, 246) or
        al_num_eq(op, 247) or
        al_num_eq(op, 248)):
        return (
            al_bool(al_num_eq(nth(1, ins), r)) or
            (al_bool(al_num_eq(nth(2, ins), r)) or al_bool(al_num_eq(nth(3, ins), r)))
        )
    elif (al_num_eq(op, 76) or al_num_eq(op, 145)):
        return (al_bool(al_num_eq(nth(2, ins), r)) or al_bool(al_num_eq(nth(3, ins), r)))
    elif (al_num_eq(op, 17) or al_num_eq(op, 140)):
        return al_bool(al_num_eq(nth(2, ins), r))
    else:
        return True

# Index instructions into a vector and map each local label `(0 L)` to its vector index.
# local
def xa_be_x64_sp_index_ir(xs, idx, lbl_m, acc):
    if (xs is None):
        return cons(vec(*reverse(acc)), lbl_m)
    else:
        ins = head(xs)
        lm1 = (map_put(lbl_m, nth(1, ins), idx) if al_num_eq(head(ins), 0) else lbl_m)
        return xa_be_x64_sp_index_ir(tail(xs), al_wrap((idx + 1)), lm1, cons(ins, acc))

# Count definitions of each callee-saved GPR (`3, 12, 13, 14, 15`) across `v` (outside prologue/epilogue saves and direct calls).
# local
def xa_be_x64_sp_cs_defs(v, i, n, save_off_m, cnt_m, idx_m):
    if (i >= n):
        return cons(cnt_m, idx_m)
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        if (al_num_eq(op, 9) or
            (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in save_off_m))):
            return xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, cnt_m, idx_m)
        else:
            dm = (xa_be_x64_ext_def_mask(ins) & 61448)
            if al_num_eq(dm, 0):
                return xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, cnt_m, idx_m)
            else:
                c1 = xa_be_x64_sp_add_cs_bits(dm, cnt_m, [3, 12, 13, 14, 15])
                ix1 = xa_be_x64_sp_set_cs_idx(dm, i, idx_m, [3, 12, 13, 14, 15])
                return xa_be_x64_sp_cs_defs(v, al_wrap((i + 1)), n, save_off_m, c1, ix1)

# Increment def counts for callee-saved regs set in bitmask `dm`.
# local
def xa_be_x64_sp_add_cs_bits(dm, m, rs):
    if (rs is None):
        return m
    else:
        r = head(rs)
        return xa_be_x64_sp_add_cs_bits(dm, (
            m
            if al_num_eq((dm & al_wrap((1 << (r & 63)))), 0)
            else map_put(m, r, al_wrap(((m.get(r) if (r in m) else 0) + 1)))
        ), tail(rs))

# Record instruction index `i` for callee-saved regs set in bitmask `dm`.
# local
def xa_be_x64_sp_set_cs_idx(dm, i, m, rs):
    if (rs is None):
        return m
    else:
        r = head(rs)
        return xa_be_x64_sp_set_cs_idx(dm, i, (m if al_num_eq((dm & al_wrap((1 << (r & 63)))), 0) else map_put(m, r, i)), tail(rs))

# Exact 2-state `(idx . dirty)` BFS from `store-idx + 1` proving zero writes to callee-saved reg `xreg` occur on
# any CFG path from `store-idx` to any load `(2 _ 5 off)` (stopping at re-definition `store-idx`, `ret`, or traps).
# local
def xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, work, vis):
    if (work is None):
        return True
    else:
        st = head(work)
        i = head(st)
        dirty = tail(st)
        key = (al_wrap((i << 1)) | dirty)
        rest = tail(work)
        if ((i < 0) or (i >= n) or al_num_eq(i, store_idx) or (key in vis)):
            return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis)
        else:
            vis1 = map_put(vis, key, True)
            ins = al_vec_ref(v, i)
            op = head(ins)
            if (al_num_eq(dirty, 1) and
                al_num_eq(op, 2) and
                al_num_eq(nth(2, ins), 5) and
                al_num_eq(nth(3, ins), off)):
                return None
            elif (al_num_eq(op, 60) or
                al_num_eq(op, 59) or
                al_num_eq(op, 46) or
                al_num_eq(op, 47) or
                al_num_eq(op, 48) or
                al_num_eq(op, 49)):
                return None
            elif al_num_eq(op, 21):
                return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
                return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            elif (al_num_eq(op, 9) and al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
                return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, rest, vis1)
            elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
                tgt = (lbl_m.get(nth(1, ins)) if (nth(1, ins) in lbl_m) else -1)
                if (tgt < 0):
                    return None
                else:
                    return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(tgt, dirty), rest), vis1)
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                    return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(al_wrap((i + 1)), dirty), rest), vis1)
                elif (tgt in lbl_m):
                    return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(lbl_m.get(tgt), dirty), cons(cons(al_wrap((i + 1)), dirty), rest)), vis1)
                else:
                    return None
            else:
                writes_x = (
                    al_bool((not al_num_eq(op, 9))) and
                    al_bool((not al_num_eq((xa_be_x64_ext_def_mask(ins) & al_wrap((1 << (xreg & 63)))), 0)))
                )
                d1 = (1 if al_truthy(writes_x) else dirty)
                return xa_be_x64_sp_x_clean_p(v, n, lbl_m, store_idx, off, xreg, cons(cons(al_wrap((i + 1)), d1), rest), vis1)

# Inspect spill slot `off` in body vector `v`: returns `(list kind store-idx base-r x-r disp)` where `kind` is
# `'remat` (delete store, emit `lea disp(base-r, x-r, 1)`) or `'fold` (fold `base-r` into store), or nil.
# local
def xa_be_x64_sp_check_add_slot(v, n, lbl_m, lt_m, off, cs_cnt, cs_idx):
    st = xa_be_x64_sp_scan_slot_uses(v, 0, n, lt_m, off, -1, 0, -1, 0)
    if ((st is None) or (not al_num_eq(nth(1, st), 1)) or (nth(3, st) <= 0) or (nth(2, st) < 0)):
        return None
    else:
        sidx = nth(0, st)
        base_r = nth(2, st)
        if ((sidx <= 0) or
            (not al_num_eq((cs_cnt.get(base_r) if (base_r in cs_cnt) else 0), 1)) or
            (cs_idx.get(base_r) >= sidx)):
            return None
        else:
            sins = al_vec_ref(v, sidx)
            pins = al_vec_ref(v, al_wrap((sidx - 1)))
            if (not (al_num_eq(head(sins), 3) and
                al_num_eq(nth(1, sins), 5) and
                al_num_eq(nth(2, sins), off) and
                al_num_eq(head(pins), 14) and
                al_num_eq(head(tail(pins)), nth(3, sins)) and
                (not al_num_eq(nth(2, pins), 4)) and
                (not al_num_eq(nth(2, pins), 5)) and
                (not al_num_eq(nth(2, pins), base_r)) and
                (not al_num_eq(head(tail(pins)), 4)) and
                (not al_num_eq(head(tail(pins)), 5)) and
                al_truthy(xa_be_x64_i32_fits(nth(3, pins))) and
                al_truthy(xa_be_x64_pp_overwrites_soon_p(
                    nth(3, sins),
                    xa_be_x64_sp_vec_tail(v, al_wrap((sidx + 1)), n, None),
                    lt_m,
                    32
                )))):
                return None
            else:
                xr = nth(2, pins)
                disp = nth(3, pins)
                if ((al_num_eq(xr, 3) or
                        al_num_eq(xr, 12) or
                        al_num_eq(xr, 13) or
                        al_num_eq(xr, 14) or
                        al_num_eq(xr, 15)) and
                    al_truthy(xa_be_x64_sp_x_clean_p(v, n, lbl_m, sidx, off, xr, [cons(al_wrap((sidx + 1)), 0)], {}))):
                    return [sym("remat"), sidx, base_r, xr, disp]
                elif ((nth(3, st) >= 2) and
                    al_truthy(xa_be_x64_sp_x_clean_p(v, n, lbl_m, sidx, off, base_r, [cons(al_wrap((sidx + 1)), 0)], {}))):
                    return [sym("fold"), sidx, base_r, xr, disp]
                else:
                    return None

# Build a short tail list of up to 40 instructions from `v` starting at `i` for dead-register/flag checks.
# local
def xa_be_x64_sp_vec_tail(v, i, n, acc):
    if ((i >= n) or (xa_list_len(acc) >= 40)):
        return reverse(acc)
    else:
        return xa_be_x64_sp_vec_tail(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Scan all stores and loads of `[rbp+off]` in `v`, verifying every load is `(2 d 5 off) (23 d B)` with same `B`.
# local
def xa_be_x64_sp_scan_slot_uses(v, i, n, lt_m, off, sidx, scnt, base_r, lcnt):
    if (i >= n):
        return [sidx, scnt, base_r, lcnt]
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        if (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), off)):
            return xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 1)), n, lt_m, off, i, al_wrap((scnt + 1)), base_r, lcnt)
        elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), off)):
            return None
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and al_num_eq(nth(3, ins), off)):
            if (al_wrap((i + 1)) >= n):
                return None
            else:
                nxt = al_vec_ref(v, al_wrap((i + 1)))
                d = head(tail(ins))
                b = nth(2, nxt)
                if (al_num_eq(head(nxt), 23) and
                    al_num_eq(head(tail(nxt)), d) and
                    (not al_num_eq(b, d)) and
                    (al_num_eq(b, 3) or
                        al_num_eq(b, 12) or
                        al_num_eq(b, 13) or
                        al_num_eq(b, 14) or
                        al_num_eq(b, 15)) and
                    ((base_r < 0) or al_num_eq(base_r, b)) and
                    al_truthy(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 2)), n, None), 40))):
                    return xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 2)), n, lt_m, off, sidx, scnt, b, al_wrap((lcnt + 1)))
                else:
                    return None
        else:
            return xa_be_x64_sp_scan_slot_uses(v, al_wrap((i + 1)), n, lt_m, off, sidx, scnt, base_r, lcnt)

# Collect eligible `'remat` / `'fold` plans across candidate spill offsets `ks` (`off -> plan`).
# local
def xa_be_x64_sp_collect_add_plans(ks, bad_m, cs_floor, v, n, lbl_m, lt_m, cs_cnt, cs_idx, acc):
    if (ks is None):
        return acc
    else:
        off = head(ks)
        if ((off >= cs_floor) or (off in bad_m)):
            return xa_be_x64_sp_collect_add_plans(tail(ks), bad_m, cs_floor, v, n, lbl_m, lt_m, cs_cnt, cs_idx, acc)
        else:
            pl = xa_be_x64_sp_check_add_slot(v, n, lbl_m, lt_m, off, cs_cnt, cs_idx)
            return xa_be_x64_sp_collect_add_plans(tail(ks), bad_m, cs_floor, v, n, lbl_m, lt_m, cs_cnt, cs_idx, (acc if (pl is None) else map_put(acc, off, pl)))

# Apply `'remat` and `'fold` plans (`off -> (list kind sidx base-r xr disp)`) to `v`, returning rewritten IR list.
# local
def xa_be_x64_sp_apply_add_plans(v, i, n, plans, sidx_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        if (al_wrap((i + 1)) in sidx_m):
            pl = sidx_m.get(al_wrap((i + 1)))
            kind = nth(0, pl)
            sins = al_vec_ref(v, al_wrap((i + 1)))
            if al_eq(kind, sym("remat")):
                return xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, acc)
            else:
                return xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons(sins, cons([148, head(tail(ins)), nth(2, pl), nth(3, pl), 0, nth(4, pl)], acc)))
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) in plans)):
            pl = plans.get(nth(3, ins))
            kind = nth(0, pl)
            d = head(tail(ins))
            if al_eq(kind, sym("remat")):
                return xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons([148, d, nth(2, pl), nth(3, pl), 0, nth(4, pl)], acc))
            else:
                return xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 2)), n, plans, sidx_m, cons(ins, acc))
        else:
            return xa_be_x64_sp_apply_add_plans(v, al_wrap((i + 1)), n, plans, sidx_m, cons(ins, acc))

# Index `plans` by `sidx -> plan` for O(1) lookup at `(sidx - 1)`.
# local
def xa_be_x64_sp_plans_by_sidx(ks, plans, acc):
    if (ks is None):
        return acc
    else:
        pl = plans.get(head(ks))
        return xa_be_x64_sp_plans_by_sidx(tail(ks), plans, map_put(acc, nth(1, pl), pl))

# Rematerialize or base-fold single-def `[rbp+off]` spills whose every load immediately adds an entry-constant GPR.
# local
def xa_be_x64_remat_add_spills(ir):
    sp = xa_be_x64_fcs_split_pro(ir, None)
    if (sp is None):
        return ir
    else:
        saves = nth(1, sp)
        sm = xa_be_x64_fcs_save_maps(saves, {}, {})
        cs_floor = xa_be_x64_sp_min_off(saves, -8)
        scan = xa_be_x64_sp_scan_rbp(nth(2, sp), {}, {})
        if (scan is None):
            return ir
        else:
            ix = xa_be_x64_sp_index_ir(nth(2, sp), 0, {}, None)
            v = head(ix)
            lbl_m = tail(ix)
            n = al_len(v)
            lt_m = xa_be_x64_pp_lbl_tails(nth(2, sp), {})
            cd = xa_be_x64_sp_cs_defs(v, 0, n, tail(sm), {}, {})
            plans = xa_be_x64_sp_collect_add_plans(map_keys(tail(scan)), head(scan), cs_floor, v, n, lbl_m, lt_m, head(cd), tail(cd), {})
            if al_num_eq(al_len(plans), 0):
                return ir
            else:
                sidx_m = xa_be_x64_sp_plans_by_sidx(map_keys(plans), plans, {})
                nb = xa_be_x64_sp_apply_add_plans(v, 0, n, plans, sidx_m, None)
                return xa_rev_prepend(nth(0, sp), nb)

# Minimum negative rbp offset among prologue `saves`, or `cur` when empty.
# local
def xa_be_x64_sp_min_off(saves, cur):
    if (saves is None):
        return cur
    else:
        o = head(head(saves))
        return xa_be_x64_sp_min_off(tail(saves), (o if (o < cur) else cur))

# Extract `(hdr . sub-k)` from reversed prologue prefix `pro-rev`, or nil when not an NHR `sub rsp, K` prologue.
# local
def xa_be_x64_sp_pro_nhr_info(pro_rev, hdr, sub_k):
    if (pro_rev is None):
        if (numberp(hdr) and al_num_eq((hdr & -256), 1515870720) and numberp(sub_k) and (sub_k >= 48)):
            return cons(hdr, sub_k)
        else:
            return None
    else:
        ins = head(pro_rev)
        op = head(ins)
        if al_num_eq(op, 20):
            return xa_be_x64_sp_pro_nhr_info(tail(pro_rev), nth(1, ins), sub_k)
        elif (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4) and numberp(nth(2, ins))):
            return xa_be_x64_sp_pro_nhr_info(tail(pro_rev), hdr, nth(2, ins))
        else:
            return xa_be_x64_sp_pro_nhr_info(tail(pro_rev), hdr, sub_k)

# Verify every `(21)` (`ret`) in framed body `xs` is directly preceded by `(1 4 5) (19 5)`, with zero indirect jumps
# (`op 60`) and zero external non-noreturn `op 7`/`8` tail-jumps.
# local
def xa_be_x64_sp_all_framed_rets_p(xs, lbl_m, prev2, prev1):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 60):
            return None
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and
            (not (nth(1, ins) in lbl_m)) and
            (not al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins))))):
            return None
        elif (al_num_eq(op, 21) and (not (al_equal(prev2, [1, 4, 5]) and al_equal(prev1, [19, 5])))):
            return None
        else:
            return xa_be_x64_sp_all_framed_rets_p(tail(xs), lbl_m, prev1, ins)

# BFS from index 0 proving zero load `(2 _ 5 off)` is reachable before a store `(3/142 5 off _)`.
# Fails closed on indirect control flow (`op 59`/`60`) or inline data (`46..49`).
# local
def xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, work, vis):
    if (work is None):
        return True
    else:
        i = head(work)
        rest = tail(work)
        if ((i < 0) or (i >= n) or (i in vis)):
            return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis)
        else:
            vis1 = map_put(vis, i, True)
            ins = al_vec_ref(v, i)
            op = head(ins)
            if (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and al_num_eq(nth(3, ins), off)):
                return None
            elif (al_num_eq(op, 60) or
                al_num_eq(op, 59) or
                al_num_eq(op, 46) or
                al_num_eq(op, 47) or
                al_num_eq(op, 48) or
                al_num_eq(op, 49)):
                return None
            elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and
                al_num_eq(nth(1, ins), 5) and
                al_num_eq(nth(2, ins), off)):
                return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            elif al_num_eq(op, 21):
                return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            elif ((al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) and
                al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
                return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, rest, vis1)
            elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
                tgt = (lbl_m.get(nth(1, ins)) if (nth(1, ins) in lbl_m) else -1)
                if (tgt < 0):
                    return None
                else:
                    return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(tgt, rest), vis1)
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                    return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(al_wrap((i + 1)), rest), vis1)
                elif (tgt in lbl_m):
                    return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(lbl_m.get(tgt), cons(al_wrap((i + 1)), rest)), vis1)
                else:
                    return None
            else:
                return xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, cons(al_wrap((i + 1)), rest), vis1)

# First unused 8-byte save slot in `(-16 -24 -32 -40 -48)` absent from `used-offs` and within `sub-k`.
# local
def xa_be_x64_sp_free_save_slot(cands, used_offs, min_off):
    if (cands is None):
        return None
    elif ((head(cands) >= min_off) and (not (head(cands) in used_offs))):
        return head(cands)
    else:
        return xa_be_x64_sp_free_save_slot(tail(cands), used_offs, min_off)

# Pick the highest-access clean spill slot `off < -48` with `>= 4` accesses and def-before-use proven.
# local
def xa_be_x64_sp_pick_hot_slot(ks, bad_m, offs_m, v, n, lbl_m, best_off, best_cnt):
    if (ks is None):
        return best_off
    else:
        off = head(ks)
        cnt = offs_m.get(off)
        if ((off < -48) and
            (not (off in bad_m)) and
            (cnt >= 4) and
            (cnt > best_cnt) and
            al_truthy(xa_be_x64_sp_def_before_use_p(v, n, lbl_m, off, [0], {}))):
            return xa_be_x64_sp_pick_hot_slot(tail(ks), bad_m, offs_m, v, n, lbl_m, off, cnt)
        else:
            return xa_be_x64_sp_pick_hot_slot(tail(ks), bad_m, offs_m, v, n, lbl_m, best_off, best_cnt)

# Rewrite body replacing `[rbp+off]` accesses with free callee-saved GPR `reg` and inserting `(2 reg 5 save-off)`
# before every `(1 4 5) (19 5) (21)` epilogue.
# local
def xa_be_x64_sp_rewrite_body(xs, off, reg, save_off, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_equal(ins, [1, 4, 5]) and
            pairp(tail(xs)) and
            al_equal(head(tail(xs)), [19, 5]) and
            pairp(tail(tail(xs))) and
            al_equal(head(tail(tail(xs))), [21])):
            return xa_be_x64_sp_rewrite_body(tail(tail(tail(xs))), off, reg, save_off, cons([21], cons([19, 5], cons([1, 4, 5], cons([2, reg, 5, save_off], acc)))))
        elif (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and al_num_eq(nth(3, ins), off)):
            d = head(tail(ins))
            return xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, (acc if al_num_eq(d, reg) else cons([1, d, reg], acc)))
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), off)):
            s = nth(3, ins)
            return xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, (acc if al_num_eq(s, reg) else cons([1, reg, s], acc)))
        elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), off)):
            k = nth(3, ins)
            return xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, cons(
                (
                    [163, reg, reg]
                    if (al_equal(k, 0) and al_truthy(xa_be_x64_pp_flags_dead_p(tail(xs), 16)))
                    else [4, reg, k]
                ),
                acc
            ))
        else:
            return xa_be_x64_sp_rewrite_body(tail(xs), off, reg, save_off, cons(ins, acc))

# Patch reversed prologue prefix updating `(20 hdr)` to `new-hdr` and appending `(3 5 save-off reg)`.
# local
def xa_be_x64_sp_patch_pro(pro_rev, new_hdr, save_off, reg, acc):
    if (pro_rev is None):
        return cons([3, 5, save_off, reg], reverse(acc))
    else:
        ins = head(pro_rev)
        return xa_be_x64_sp_patch_pro(tail(pro_rev), new_hdr, save_off, reg, cons(([20, new_hdr] if al_num_eq(head(ins), 20) else ins), acc))

# Map GPR id in `{3, 12, 13, 14, 15}` to its NHR name string.
# local
def xa_be_x64_sp_cs_name(r):
    if al_num_eq(r, 3):
        return "rbx"
    elif al_num_eq(r, 12):
        return "r12"
    elif al_num_eq(r, 13):
        return "r13"
    elif al_num_eq(r, 14):
        return "r14"
    elif al_num_eq(r, 15):
        return "r15"
    else:
        return None

# Convert prologue `(off . r)` saves plus `(save-off . reg)` to `(reg-name . off)` pairs for `xa-be-x64-nhr-hdr-tag`.
# local
def xa_be_x64_sp_saves_to_named(saves, acc):
    if (saves is None):
        return acc
    else:
        sv = head(saves)
        return xa_be_x64_sp_saves_to_named(tail(saves), cons(cons(xa_be_x64_sp_cs_name(tail(sv)), head(sv)), acc))

# Cleanup immediate register copies introduced by spill promotion into `reg` (e.g. `mov reg, r11; mov [b+d], r11`).
# local
def xa_be_x64_sp_cleanup_reg(xs, reg, lt_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 2) and
            (not al_num_eq(head(tail(ins)), reg)) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            pairp(r1) and
            al_equal(head(r1), [1, reg, head(tail(ins))]) and
            al_truthy(xa_be_x64_pp_overwrites_soon_p(head(tail(ins)), tail(r1), lt_m, 12))):
            return xa_be_x64_sp_cleanup_reg(tail(r1), reg, lt_m, cons([2, reg, nth(2, ins), nth(3, ins)], acc))
        elif (al_equal(ins, [1, 11, reg]) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 3) and
            al_num_eq(nth(3, head(r1)), 11) and
            (not al_num_eq(nth(1, head(r1)), 11)) and
            al_truthy(xa_be_x64_pp_overwrites_soon_p(11, tail(r1), lt_m, 12))):
            return xa_be_x64_sp_cleanup_reg(tail(r1), reg, lt_m, cons([3, nth(1, head(r1)), nth(2, head(r1)), reg], acc))
        elif (al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), reg) and
            (not al_num_eq(head(tail(ins)), reg)) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 23) or al_num_eq(head(head(r1)), 11)) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            (al_num_eq(head(head(r1)), 11) or (not al_num_eq(nth(2, head(r1)), head(tail(ins))))) and
            pairp(tail(r1)) and
            al_equal(head(tail(r1)), [1, reg, head(tail(ins))]) and
            al_truthy(xa_be_x64_pp_overwrites_soon_p(head(tail(ins)), tail(tail(r1)), lt_m, 12))):
            return xa_be_x64_sp_cleanup_reg(tail(tail(r1)), reg, lt_m, cons([head(head(r1)), reg, nth(2, head(r1))], acc))
        else:
            return xa_be_x64_sp_cleanup_reg(r1, reg, lt_m, cons(ins, acc))

# Find the first completely unused callee-saved GPR in `cands` absent from `used-mask`.
# local
def xa_be_x64_sp_find_free_cs(cands, used_mask):
    if (cands is None):
        return None
    elif al_num_eq((used_mask & al_wrap((1 << (head(cands) & 63)))), 0):
        return head(cands)
    else:
        return xa_be_x64_sp_find_free_cs(tail(cands), used_mask)

# Collect bitmask of callee-saved GPRs referenced in framed body `xs` (ignoring frame-pointer push/pop/mov).
# local
def xa_be_x64_sp_used_cs_mask(xs, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        if (al_equal(ins, [18, 5]) or
            al_equal(ins, [19, 5]) or
            al_equal(ins, [1, 5, 4]) or
            al_equal(ins, [1, 4, 5]) or
            al_num_eq(head(ins), 20)):
            return xa_be_x64_sp_used_cs_mask(tail(xs), acc)
        else:
            return xa_be_x64_sp_used_cs_mask(tail(xs), (acc | xa_be_x64_crf_ins_cs_mask(ins)))

# Collect bitmask of callee-saved GPRs already saved in prologue `saves` (`(off . reg)` pairs).
# local
def xa_be_x64_sp_saves_mask(saves, acc):
    if (saves is None):
        return acc
    else:
        return xa_be_x64_sp_saves_mask(tail(saves), (acc | al_wrap((1 << (tail(head(saves)) & 63)))))

# Promote the hottest clean def-before-use `[rbp+off]` spill slot into a completely unused NHR callee-saved GPR.
# local
def xa_be_x64_promote_one_spill(ir):
    sp = xa_be_x64_fcs_split_pro(ir, None)
    if (sp is None):
        return ir
    else:
        pro_rev = nth(0, sp)
        saves = nth(1, sp)
        body = nth(2, sp)
        nhr_info = xa_be_x64_sp_pro_nhr_info(pro_rev, None, None)
        ix = xa_be_x64_sp_index_ir(body, 0, {}, None)
        if ((nhr_info is None) or
            (not al_truthy(xa_be_x64_sp_all_framed_rets_p(body, tail(ix), None, None)))):
            return ir
        else:
            used_cs = xa_be_x64_sp_used_cs_mask(body, xa_be_x64_sp_saves_mask(saves, 0))
            free_r = xa_be_x64_sp_find_free_cs([13, 12, 3, 14, 15], used_cs)
            if (free_r is None):
                return ir
            else:
                scan = xa_be_x64_sp_scan_rbp(body, {}, {})
                if (scan is None):
                    return ir
                else:
                    sm = xa_be_x64_fcs_save_maps(saves, {}, {})
                    used_offs = xa_be_x64_sp_merge_keys(map_keys(tail(scan)), tail(sm))
                    save_off = xa_be_x64_sp_free_save_slot([-16, -24, -32, -40, -48], used_offs, al_wrap((-8 - tail(nhr_info))))
                    if (save_off is None):
                        return ir
                    else:
                        hot_off = xa_be_x64_sp_pick_hot_slot(map_keys(tail(scan)), head(scan), tail(scan), head(ix), al_len(head(ix)), tail(ix), None, 0)
                        if (hot_off is None):
                            return ir
                        else:
                            nsaves = cons(cons(save_off, free_r), saves)
                            new_hdr = xa_be_x64_nhr_hdr_tag(xa_be_x64_sp_saves_to_named(nsaves, None))
                            npro_rev = xa_be_x64_sp_patch_pro(pro_rev, new_hdr, save_off, free_r, None)
                            nb0 = xa_be_x64_sp_rewrite_body(body, hot_off, free_r, save_off, None)
                            nb1 = xa_be_x64_sp_cleanup_reg(nb0, free_r, xa_be_x64_pp_lbl_tails(nb0, {}), None)
                            return xa_rev_prepend(npro_rev, nb1)

# Insert every key of list `ks` into map `m` with value `t`.
# local
def xa_be_x64_sp_merge_keys(ks, m):
    if (ks is None):
        return m
    else:
        return xa_be_x64_sp_merge_keys(tail(ks), map_put(m, head(ks), True))

# Maximum numeric local label in `xs` (used to mint guaranteed-fresh local labels without `cmod`).
# local
def xa_be_x64_sp_max_lbl(xs, cur):
    if (xs is None):
        return cur
    else:
        ins = head(xs)
        return xa_be_x64_sp_max_lbl(tail(xs), (
            nth(1, ins)
            if (al_num_eq(head(ins), 0) and numberp(nth(1, ins)) and (nth(1, ins) > cur))
            else cur
        ))

# True when `xs` starts with a straight-line noreturn trap jump/call `(5/6 "ne" L_trap)` where `L_trap` jumps
# directly to a noreturn runtime trap (`rt_prim_oob`, etc.).
# local
def xa_be_x64_sp_trap_lbl_p(lbl, lt_m):
    if al_truthy(xa_be_x64_noreturn_rt_p(lbl)):
        return True
    elif (not (lbl in lt_m)):
        return None
    else:
        tail_2 = lt_m.get(lbl)
        return (
            (
                xa_be_x64_noreturn_rt_p(nth(1, head(tail_2)))
                if (al_num_eq(head(head(tail_2)), 7) or al_num_eq(head(head(tail_2)), 9))
                else None
            )
            if pairp(tail_2)
            else None
        )

# Bitmask of callee-saved GPRs in `rs` whose total non-epilogue def count in `cs-cnt` is exactly 1.
# local
def xa_be_x64_sp_single_cs_mask(cs_cnt, rs, acc):
    if (rs is None):
        return acc
    else:
        r = head(rs)
        return xa_be_x64_sp_single_cs_mask(cs_cnt, tail(rs), ((acc | al_wrap((1 << (r & 63)))) if ((r in cs_cnt) and al_num_eq(cs_cnt.get(r), 1)) else acc))

# Collect `(cs . mask)` alignment checks `(13 r K) (5/6 "ne" L_trap)` proven in the straight-line entry block
# ONLY after `cs`'s unique def (`single-m`) has already executed (`seen-def`), or via an unmodified `src -> cs` copy.
# local
def xa_be_x64_sp_entry_tests(xs, lt_m, single_m, seen_def, src_of_cs, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 0):
            return acc
        elif (al_num_eq(op, 1) and
            (not al_num_eq(head(tail(ins)), nth(2, ins))) and
            (not al_num_eq((single_m & al_wrap((1 << (head(tail(ins)) & 63)))), 0))):
            cs = head(tail(ins))
            src = nth(2, ins)
            cb = al_wrap((1 << (cs & 63)))
            sm1 = map_put(xa_be_x64_sp_drop_src_map(map_keys(src_of_cs), cb, src_of_cs), src, cs)
            return xa_be_x64_sp_entry_tests(r1, lt_m, single_m, (seen_def | cb), sm1, acc)
        elif (al_num_eq(op, 13) and
            numberp(nth(2, ins)) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            al_equal(head(tail(head(r1))), "ne") and
            al_truthy(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m))):
            r = head(tail(ins))
            k = nth(2, ins)
            cs = (r if (not al_num_eq((seen_def & al_wrap((1 << (r & 63)))), 0)) else (src_of_cs.get(r) if (r in src_of_cs) else -1))
            return xa_be_x64_sp_entry_tests(tail(r1), lt_m, single_m, seen_def, src_of_cs, (map_put(acc, cs, ((acc.get(cs) if (cs in acc) else 0) | k)) if (cs >= 0) else acc))
        elif (al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return acc
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            (not al_truthy(xa_be_x64_sp_trap_lbl_p(nth(2, ins), lt_m)))):
            return acc
        else:
            dm = xa_be_x64_ext_def_mask(ins)
            return xa_be_x64_sp_entry_tests(r1, lt_m, single_m, (seen_def | (dm & single_m)), xa_be_x64_sp_drop_src_map(map_keys(src_of_cs), dm, src_of_cs), acc)

# Drop any `src -> cs` entry in `m` whose `src` register is overwritten by `dm`.
# local
def xa_be_x64_sp_drop_src_map(ks, dm, m):
    if (ks is None):
        return m
    else:
        k = head(ks)
        return xa_be_x64_sp_drop_src_map(tail(ks), dm, (m if al_num_eq((dm & al_wrap((1 << (k & 63)))), 0) else map_del(m, k)))

# Drop dominated redundant `(13 cs K) (5/6 "ne" L_trap)` alignment checks after entry when `(proven & K) == K`.
# local
def xa_be_x64_sp_drop_dom_tests(xs, lt_m, proven, seen_lbl, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 0):
            return xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, True, cons(ins, acc))
        elif (al_truthy(seen_lbl) and
            al_num_eq(op, 13) and
            (head(tail(ins)) in proven) and
            numberp(nth(2, ins)) and
            al_num_eq((proven.get(head(tail(ins))) & nth(2, ins)), nth(2, ins)) and
            pairp(r1) and
            (al_num_eq(head(head(r1)), 5) or al_num_eq(head(head(r1)), 6)) and
            al_equal(head(tail(head(r1))), "ne") and
            al_truthy(xa_be_x64_sp_trap_lbl_p(nth(2, head(r1)), lt_m)) and
            al_truthy(xa_be_x64_pp_flags_dead_p(tail(r1), 16))):
            return xa_be_x64_sp_drop_dom_tests(tail(r1), lt_m, proven, seen_lbl, acc)
        else:
            return xa_be_x64_sp_drop_dom_tests(r1, lt_m, proven, seen_lbl, cons(ins, acc))

# Eliminate redundant post-entry `(test cs, K; jne trap)` checks already proved in the straight-line entry block.
# local
def xa_be_x64_drop_entry_dom_tests(ir):
    sp = xa_be_x64_fcs_split_pro(ir, None)
    if (sp is None):
        return ir
    else:
        body = nth(2, sp)
        sm = xa_be_x64_fcs_save_maps(nth(1, sp), {}, {})
        ix = xa_be_x64_sp_index_ir(body, 0, {}, None)
        cd = xa_be_x64_sp_cs_defs(head(ix), 0, al_len(head(ix)), tail(sm), {}, {})
        single_m = xa_be_x64_sp_single_cs_mask(head(cd), [3, 12, 13, 14, 15], 0)
        lt_m = xa_be_x64_pp_lbl_tails(body, {})
        proven = xa_be_x64_sp_entry_tests(body, lt_m, single_m, 0, {}, {})
        if al_num_eq(al_len(proven), 0):
            return ir
        else:
            return xa_rev_prepend(nth(0, sp), xa_be_x64_sp_drop_dom_tests(body, lt_m, proven, None, None))

# True when `(0 lbl)` appears somewhere ahead in `xs` (ensures forward-only diamond threading).
# local
def xa_be_x64_sp_lbl_ahead_p(lbl, xs):
    if (xs is None):
        return None
    elif (al_num_eq(head(head(xs)), 0) and al_equal(nth(1, head(xs)), lbl)):
        return True
    else:
        return xa_be_x64_sp_lbl_ahead_p(lbl, tail(xs))

# Thread a fast-path diamond branch past `L_join`'s identical re-test to a fresh label when `d2`, `tmp`, and flags die.
# local
def xa_be_x64_sp_thread_diamond(xs, lt_m, next_lbl, ins_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) and (nth(1, ins) in ins_m)):
            nlbl = ins_m.get(nth(1, ins))
            i1 = head(r1)
            i2 = head(tail(r1))
            i3 = head(tail(tail(r1)))
            i4 = head(tail(tail(tail(r1))))
            i5 = head(tail(tail(tail(tail(r1)))))
            i6 = head(tail(tail(tail(tail(tail(r1))))))
            tail_2 = tail(tail(tail(tail(tail(tail(r1))))))
            return xa_be_x64_sp_thread_diamond(tail_2, lt_m, next_lbl, map_del(ins_m, nth(1, ins)), cons([0, nlbl], cons(i6, cons(i5, cons(i4, cons(i3, cons(i2, cons(i1, cons(ins, acc)))))))))
        elif (al_num_eq(op, 1) and
            pairp(r1) and
            al_num_eq(head(head(r1)), 24) and
            al_num_eq(head(tail(head(r1))), head(tail(ins))) and
            pairp(tail(r1)) and
            al_num_eq(head(head(tail(r1))), 31) and
            al_num_eq(head(tail(head(tail(r1)))), head(tail(ins))) and
            pairp(tail(tail(r1))) and
            al_num_eq(head(head(tail(tail(r1)))), 3) and
            al_num_eq(nth(1, head(tail(tail(r1)))), 5) and
            al_num_eq(nth(3, head(tail(tail(r1)))), nth(2, head(r1))) and
            pairp(tail(tail(tail(r1)))) and
            al_num_eq(head(head(tail(tail(tail(r1))))), 10) and
            al_num_eq(head(tail(head(tail(tail(tail(r1)))))), head(tail(ins))) and
            pairp(tail(tail(tail(tail(r1))))) and
            (al_num_eq(head(head(tail(tail(tail(tail(r1)))))), 5) or
                al_num_eq(head(head(tail(tail(tail(tail(r1)))))), 6)) and
            al_equal(head(tail(head(tail(tail(tail(tail(r1))))))), "l")):
            a = nth(2, ins)
            b = nth(2, head(r1))
            m = nth(2, head(tail(r1)))
            off = nth(2, head(tail(tail(r1))))
            k = nth(2, head(tail(tail(tail(r1)))))
            jcc = head(tail(tail(tail(tail(r1)))))
            ljoin = nth(2, jcc)
            jt = (
                lt_m.get(ljoin)
                if ((not al_num_eq(a, b)) and
                    (not al_num_eq(a, head(tail(ins)))) and
                    (not al_num_eq(b, head(tail(ins)))) and
                    (not al_num_eq(a, 5)) and
                    (not al_num_eq(b, 5)) and
                    (not (ljoin in ins_m)) and
                    (ljoin in lt_m) and
                    al_truthy(xa_be_x64_sp_lbl_ahead_p(ljoin, tail(tail(tail(tail(tail(r1))))))))
                else None
            )
            if (pairp(jt) and
                pairp(tail(jt)) and
                pairp(tail(tail(jt))) and
                pairp(tail(tail(tail(jt)))) and
                pairp(tail(tail(tail(tail(jt))))) and
                pairp(tail(tail(tail(tail(tail(jt)))))) and
                al_truthy((
                    lambda t1:
                        (
                            lambda t2:
                                (
                                    lambda t3:
                                        (
                                            lambda t4:
                                                (
                                                    lambda t5:
                                                        (
                                                            lambda t6:
                                                                (
                                                                    lambda after:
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
                                                                                                                                                    xa_be_x64_pp_flags_dead_p(after, 16)
                                                                                                                                                    if al_truthy(xa_be_x64_pp_overwrites_soon_p(head(tail(t2)), after, lt_m, 16))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_truthy(xa_be_x64_pp_overwrites_soon_p(head(tail(t1)), after, lt_m, 16))
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_equal(head(tail(t6)), "ge")
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if (al_num_eq(head(t6), 5) or al_num_eq(head(t6), 6))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_equal(nth(2, t5), k)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_num_eq(head(tail(t5)), head(tail(t1)))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_num_eq(head(t5), 10)
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_equal(nth(2, t4), m)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_num_eq(head(tail(t4)), head(tail(t1)))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_num_eq(head(t4), 31)
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_num_eq(nth(2, t3), head(tail(t2)))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_num_eq(head(tail(t3)), head(tail(t1)))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(head(t3), 24)
                                                                                                    else None
                                                                                                )
                                                                                                if (not al_num_eq(head(tail(t2)), head(tail(t1))))
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(nth(3, t2), off)
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq(nth(2, t2), 5)
                                                                                        else None
                                                                                    )
                                                                                    if al_num_eq(head(t2), 2)
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(nth(2, t1), a)
                                                                                else None
                                                                            )
                                                                            if al_num_eq(head(t1), 1)
                                                                            else None
                                                                        )
                                                                )(tail(tail(tail(tail(tail(tail(jt)))))))
                                                        )(head(tail(tail(tail(tail(tail(jt)))))))
                                                )(head(tail(tail(tail(tail(jt))))))
                                        )(head(tail(tail(tail(jt)))))
                                )(head(tail(tail(jt))))
                        )(head(tail(jt)))
                )(head(jt)))):
                nlbl = next_lbl
                return xa_be_x64_sp_thread_diamond(tail(tail(tail(tail(tail(r1))))), lt_m, al_wrap((next_lbl + 1)), map_put(ins_m, ljoin, nlbl), cons(
                    [5, "l", nlbl],
                    cons(
                        head(tail(tail(tail(r1)))),
                        cons(head(tail(tail(r1))), cons(head(tail(r1)), cons(head(r1), cons(ins, acc))))
                    )
                ))
            else:
                return xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, cons(ins, acc))
        else:
            return xa_be_x64_sp_thread_diamond(r1, lt_m, next_lbl, ins_m, cons(ins, acc))

# Exact CFG BFS proving GPR `r` is never read before being overwritten or returned from index `start` in `v`.
# Fails closed on indirect control flow (`op 59`/`60`), inline data (`46..49`), and non-scratch regs at `ret`.
# local
def xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, work, vis):
    if (work is None):
        return True
    else:
        i = head(work)
        rest = tail(work)
        if ((i < 0) or (i >= n) or (i in vis)):
            return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis)
        else:
            vis1 = map_put(vis, i, True)
            ins = al_vec_ref(v, i)
            op = head(ins)
            if (al_num_eq(op, 60) or
                al_num_eq(op, 59) or
                al_num_eq(op, 46) or
                al_num_eq(op, 47) or
                al_num_eq(op, 48) or
                al_num_eq(op, 49)):
                return None
            elif al_num_eq(op, 21):
                if (al_num_eq(r, 10) or al_num_eq(r, 11)):
                    return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
                else:
                    return None
            elif ((al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) and
                al_truthy(xa_be_x64_noreturn_rt_p(nth(1, ins)))):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
                tgt = (lbl_m.get(nth(1, ins)) if (nth(1, ins) in lbl_m) else -1)
                if (tgt < 0):
                    return None
                else:
                    return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(tgt, rest), vis1)
            elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
                tgt = nth(2, ins)
                if al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
                    return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
                elif (tgt in lbl_m):
                    return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(lbl_m.get(tgt), cons(al_wrap((i + 1)), rest)), vis1)
                else:
                    return None
            elif al_num_eq(op, 9):
                if (al_num_eq(r, 3) or
                    al_num_eq(r, 12) or
                    al_num_eq(r, 13) or
                    al_num_eq(r, 14) or
                    al_num_eq(r, 15)):
                    return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
                else:
                    return None
            elif ((al_num_eq(op, 1) or
                    al_num_eq(op, 2) or
                    al_num_eq(op, 14) or
                    al_num_eq(op, 38) or
                    al_num_eq(op, 135) or
                    al_num_eq(op, 143) or
                    al_num_eq(op, 245) or
                    al_num_eq(op, 261)) and
                al_num_eq(head(tail(ins)), r) and
                (not al_num_eq(nth(2, ins), r))):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            elif ((al_num_eq(op, 40) or
                    al_num_eq(op, 42) or
                    al_num_eq(op, 44) or
                    al_num_eq(op, 120) or
                    al_num_eq(op, 148) or
                    al_num_eq(op, 187) or
                    al_num_eq(op, 246) or
                    al_num_eq(op, 247)) and
                al_num_eq(head(tail(ins)), r) and
                (not al_num_eq(nth(2, ins), r)) and
                (not al_num_eq(nth(3, ins), r))):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            elif (al_num_eq(op, 4) and al_num_eq(head(tail(ins)), r)):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            elif ((al_num_eq(op, 27) or al_num_eq(op, 163)) and
                al_num_eq(head(tail(ins)), r) and
                al_num_eq(nth(2, ins), r)):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, rest, vis1)
            elif (al_equal(ins, [1, 4, 5]) or al_equal(ins, [19, 5])):
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)
            elif (not al_num_eq((xa_be_x64_crf_ins_cs_mask(ins) & al_wrap((1 << (r & 63)))), 0)):
                return None
            else:
                return xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, r, save_off_m, cons(al_wrap((i + 1)), rest), vis1)

# Fold dead-`X` LEA+store+add+LEA+store chains into `(136 r (D2-D1) c)`, plus local duplicate `[rbp+off]` reload and `add+lea` folding.
# Clause (b) requires non-nil `bad-m` (proving zero `rbp`/`rsp` escapes) and `off` absent from `bad-m`.
# local
def xa_be_x64_sp_post_polish(v, i, n, lbl_m, lt_m, bad_m, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(v, i)
        op = head(ins)
        if (al_num_eq(op, 148) and
            al_num_eq(nth(4, ins), 0) and
            (al_wrap((i + 5)) < n) and
            al_truthy((
                lambda r:
                    (
                        lambda b:
                            (
                                lambda x:
                                    (
                                        lambda d1:
                                            (
                                                lambda st1:
                                                    (
                                                        lambda addi:
                                                            (
                                                                lambda zro:
                                                                    (
                                                                        lambda lea2:
                                                                            (
                                                                                lambda st2:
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
                                                                                                                                                                            (
                                                                                                                                                                                lambda tl:
                                                                                                                                                                                    (
                                                                                                                                                                                        xa_be_x64_pp_flags_dead_p(tl, 16)
                                                                                                                                                                                        if al_truthy((True if al_equal(nth(2, addi), d1) else xa_be_x64_pp_overwrites_soon_p(r, tl, lt_m, 32)))
                                                                                                                                                                                        else None
                                                                                                                                                                                    )
                                                                                                                                                                            )(xa_be_x64_sp_vec_tail(v, al_wrap((i + 6)), n, None))
                                                                                                                                                                            if al_truthy(xa_be_x64_sp_reg_dead_bfs(v, n, lbl_m, x, None, [al_wrap((i + 6))], {}))
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if al_truthy(xa_be_x64_i32_fits((nth(2, addi) - d1)))
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                    if (al_num_eq(x, 3) or
                                                                                                                                                                        al_num_eq(x, 12) or
                                                                                                                                                                        al_num_eq(x, 13) or
                                                                                                                                                                        al_num_eq(x, 14) or
                                                                                                                                                                        al_num_eq(x, 15))
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if (not al_num_eq(r, x))
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if (not al_num_eq(r, b))
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if al_num_eq(nth(3, st2), head(tail(zro)))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_equal(nth(2, st2), 0)
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_num_eq(nth(1, st2), r)
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_num_eq(head(st2), 136)
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if ((al_num_eq(nth(2, lea2), x) and al_num_eq(nth(3, lea2), b)) or
                                                                                                                                            (al_num_eq(nth(2, lea2), b) and al_num_eq(nth(3, lea2), x)))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_equal(nth(5, lea2), 0)
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_num_eq(nth(4, lea2), 0)
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_num_eq(head(tail(lea2)), r)
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_num_eq(head(lea2), 148)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if (not al_num_eq(head(tail(zro)), r))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_num_eq(head(tail(zro)), nth(2, zro))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_num_eq(head(zro), 163)
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_num_eq(head(tail(addi)), x)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(head(addi), 11)
                                                                                                    else None
                                                                                                )
                                                                                                if al_equal(nth(2, st1), 0)
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(nth(1, st1), r)
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq(head(st1), 142)
                                                                                        else None
                                                                                    )
                                                                            )(al_vec_ref(v, al_wrap((i + 5))))
                                                                    )(al_vec_ref(v, al_wrap((i + 4))))
                                                            )(al_vec_ref(v, al_wrap((i + 3))))
                                                    )(al_vec_ref(v, al_wrap((i + 2))))
                                            )(al_vec_ref(v, al_wrap((i + 1))))
                                    )(nth(5, ins))
                            )(nth(3, ins))
                    )(nth(2, ins))
            )(head(tail(ins))))):
            r = head(tail(ins))
            d1 = nth(5, ins)
            st1 = al_vec_ref(v, al_wrap((i + 1)))
            d2 = nth(2, al_vec_ref(v, al_wrap((i + 2))))
            zro = al_vec_ref(v, al_wrap((i + 3)))
            return xa_be_x64_sp_post_polish(v, al_wrap((i + 6)), n, lbl_m, lt_m, bad_m, cons([136, r, (d2 - d1), head(tail(zro))], cons(zro, cons(st1, cons(ins, acc)))))
        elif ((not (bad_m is None)) and
            al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            (al_wrap((i + 5)) < n) and
            al_truthy((
                lambda d:
                    (
                        lambda off:
                            (
                                lambda i1:
                                    (
                                        lambda i2:
                                            (
                                                lambda i3:
                                                    (
                                                        lambda i4:
                                                            (
                                                                lambda i5:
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
                                                                                                                                                        xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 6)), n, None), 16)
                                                                                                                                                        if al_equal(i5, ins)
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if al_num_eq(nth(3, i4), head(tail(i2)))
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if al_num_eq(nth(1, i4), 11)
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if al_num_eq(head(i4), 144)
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if (not al_num_eq(nth(2, i3), 11))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if (not al_num_eq(nth(2, i3), 5))
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if (not al_num_eq(nth(2, i3), 4))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if (not al_num_eq(nth(2, i3), d))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if al_num_eq(nth(3, i3), d)
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_num_eq(head(tail(i3)), 11)
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_num_eq(head(i3), 148)
                                                                                                                else None
                                                                                                            )
                                                                                                            if (not al_num_eq(head(tail(i2)), 11))
                                                                                                            else None
                                                                                                        )
                                                                                                        if (not al_num_eq(head(tail(i2)), d))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_num_eq(nth(2, i2), 5)
                                                                                                    else None
                                                                                                )
                                                                                                if al_num_eq(head(i2), 2)
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(head(tail(i1)), d)
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq(head(i1), 31)
                                                                                        else None
                                                                                    )
                                                                                    if (not al_num_eq(d, 5))
                                                                                    else None
                                                                                )
                                                                                if (not al_num_eq(d, 4))
                                                                                else None
                                                                            )
                                                                            if (not al_num_eq(d, 11))
                                                                            else None
                                                                        )
                                                                        if (not (off in bad_m))
                                                                        else None
                                                                    )
                                                            )(al_vec_ref(v, al_wrap((i + 5))))
                                                    )(al_vec_ref(v, al_wrap((i + 4))))
                                            )(al_vec_ref(v, al_wrap((i + 3))))
                                    )(al_vec_ref(v, al_wrap((i + 2))))
                            )(al_vec_ref(v, al_wrap((i + 1))))
                    )(nth(3, ins))
            )(head(tail(ins))))):
            d = head(tail(ins))
            i1 = al_vec_ref(v, al_wrap((i + 1)))
            i2 = al_vec_ref(v, al_wrap((i + 2)))
            i3 = al_vec_ref(v, al_wrap((i + 3)))
            i4 = al_vec_ref(v, al_wrap((i + 4)))
            return xa_be_x64_sp_post_polish(v, al_wrap((i + 6)), n, lbl_m, lt_m, bad_m, cons(
                i4,
                cons(
                    [148, 11, nth(2, i3), 11, nth(4, i3), nth(5, i3)],
                    cons(i2, cons([31, 11, nth(2, i1)], cons([1, 11, d], cons(ins, acc))))
                )
            ))
        elif (al_num_eq(op, 11) and
            (not al_num_eq(head(tail(ins)), 4)) and
            (not al_num_eq(head(tail(ins)), 5)) and
            (not (xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m) is None))):
            m = xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m)
            return xa_be_x64_sp_post_polish(v, tail(m), n, lbl_m, lt_m, bad_m, append(head(m), acc))
        else:
            return xa_be_x64_sp_post_polish(v, al_wrap((i + 1)), n, lbl_m, lt_m, bad_m, cons(ins, acc))

# Scan up to 5 `r`-free ops after `(11 r imm1)` for `(148 r b r 0 imm2)` (folding `imm1` into the `lea` disp).
# local
def xa_be_x64_sp_try_add_lea_fold(v, i, n, lt_m):
    ins = al_vec_ref(v, i)
    r = head(tail(ins))
    imm1 = nth(2, ins)
    if (not al_truthy(xa_be_x64_pp_flags_dead_p(xa_be_x64_sp_vec_tail(v, al_wrap((i + 1)), n, None), 16))):
        return None
    else:
        return xa_be_x64_sp_scan_add_lea(v, al_wrap((i + 1)), n, r, imm1, lt_m, 5, None)

# Helper walk for `xa-be-x64-sp-try-add-lea-fold`.
# local
def xa_be_x64_sp_scan_add_lea(v, j, n, r, imm1, lt_m, fuel: int, acc):
    if ((j >= n) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(v, j)
        op = head(ins)
        if (al_num_eq(op, 148) and
            al_num_eq(head(tail(ins)), r) and
            al_num_eq(nth(4, ins), 0) and
            ((al_num_eq(nth(3, ins), r) and (not al_num_eq(nth(2, ins), r))) or
                (al_num_eq(nth(2, ins), r) and (not al_num_eq(nth(3, ins), r)))) and
            al_truthy((
                lambda b, d2:
                    (al_bool((not (al_num_eq(b, 5) and (d2 < 0)))) if al_truthy(xa_be_x64_i32_fits(d2)) else None)
            )((nth(2, ins) if al_num_eq(nth(3, ins), r) else nth(3, ins)), (imm1 + nth(5, ins))))):
            b = (nth(2, ins) if al_num_eq(nth(3, ins), r) else nth(3, ins))
            return cons(cons([148, r, b, r, 0, (imm1 + nth(5, ins))], acc), al_wrap((j + 1)))
        elif ((al_num_eq(op, 4) or al_num_eq(op, 10) or al_num_eq(op, 11) or al_num_eq(op, 12)) and
            (not al_num_eq(head(tail(ins)), r))):
            return xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        elif (al_num_eq(op, 22) and (not al_num_eq(head(tail(ins)), r)) and (not al_num_eq(nth(2, ins), r))):
            return xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
            al_truthy(xa_be_x64_sp_trap_lbl_p(nth(2, ins), lt_m))):
            return xa_be_x64_sp_scan_add_lea(v, al_wrap((j + 1)), n, r, imm1, lt_m, al_wrap((fuel - 1)), cons(ins, acc))
        else:
            return None

# Framed `no-tc`+`noguard` spill optimization: base-add remat/fold, free NHR cs promotion, redundant diamond threading,
# entry-dominated alignment-check elision, and post-polish (dead-cs lea-delta, dup-reload, add+lea).
# Fails closed if `ir` contains any indirect register jump (`op 60`).
def xa_be_x64_framed_raw_opt(ir, allow_p):
    if ((ir is None) or (not al_truthy(allow_p)) or al_truthy(xa_be_x64_ext_has_indirect_p(ir))):
        return ir
    else:
        ir1 = xa_be_x64_remat_add_spills(ir)
        ir2 = xa_be_x64_promote_one_spill(ir1)
        ir3 = xa_be_x64_drop_entry_dom_tests(ir2)
        lt = xa_be_x64_pp_lbl_tails(ir3, {})
        mx = al_wrap((xa_be_x64_sp_max_lbl(ir3, 100000) + 1))
        ir4 = xa_be_x64_sp_thread_diamond(ir3, lt, mx, {}, None)
        sp4 = xa_be_x64_fcs_split_pro(ir4, None)
        sc4 = (None if (sp4 is None) else xa_be_x64_sp_scan_rbp(nth(2, sp4), {}, {}))
        bad4 = (None if (sc4 is None) else head(sc4))
        ix = xa_be_x64_sp_index_ir(ir4, 0, {}, None)
        lt4 = xa_be_x64_pp_lbl_tails(ir4, {})
        return xa_be_x64_sp_post_polish(head(ix), 0, al_len(head(ix)), tail(ix), lt4, bad4, None)

# Fold `(23 d s)` (`add d, s`) into a directly following `[d+disp]` load or store as a scale-1 SIB op when `d` and flags die.
def xa_be_x64_lv_fold_add_sib(d, s, o0, l0):
    if (al_num_eq(d, 4) or
        al_num_eq(d, 5) or
        al_num_eq(s, 4) or
        al_num_eq(s, 5) or
        (not al_num_eq((l0 & 65536), 0))):
        return None
    else:
        op0 = head(o0)
        d_dead = al_bool(al_num_eq((l0 & al_wrap((1 << (d & 63)))), 0))
        if ((al_num_eq(op0, 11) or al_num_eq(op0, 12)) and
            al_num_eq(nth(1, o0), d) and
            al_truthy((
                lambda dp:
                    xa_be_x64_i32_fits(dp)
            )((nth(2, o0) if al_num_eq(op0, 11) else al_wrap((0 - nth(2, o0))))))):
            return [148, d, d, s, 0, (nth(2, o0) if al_num_eq(op0, 11) else al_wrap((0 - nth(2, o0))))]
        elif (al_num_eq(op0, 14) and
            al_num_eq(nth(2, o0), d) and
            (al_num_eq(nth(1, o0), d) or al_truthy(d_dead)) and
            (not al_num_eq(nth(1, o0), 4)) and
            (not al_num_eq(nth(1, o0), 5)) and
            al_truthy(xa_be_x64_i32_fits(nth(3, o0)))):
            return [148, nth(1, o0), d, s, 0, nth(3, o0)]
        elif ((al_num_eq(op0, 2) or al_num_eq(op0, 38)) and
            al_num_eq(nth(2, o0), d) and
            (al_num_eq(nth(1, o0), d) or al_truthy(d_dead)) and
            al_truthy(xa_be_x64_i32_fits(nth(3, o0)))):
            nop = (187 if al_num_eq(op0, 2) else 40)
            dp = nth(3, o0)
            if al_num_eq(dp, 0):
                return [nop, nth(1, o0), d, s]
            else:
                return [nop, nth(1, o0), d, s, dp]
        elif ((al_num_eq(op0, 3) or al_num_eq(op0, 39)) and
            al_num_eq(nth(1, o0), d) and
            al_truthy(d_dead) and
            (not al_num_eq(nth(3, o0), d)) and
            al_truthy(xa_be_x64_i32_fits(nth(2, o0)))):
            nop = (188 if al_num_eq(op0, 3) else 41)
            dp = nth(2, o0)
            if al_num_eq(dp, 0):
                return [nop, d, s, nth(3, o0)]
            else:
                return [nop, d, s, nth(3, o0), dp]
        else:
            return None

# Fold `(34 a k)` (k in 1..3) into following `(23 d b)`, `(148 d b i 0 disp)`, or (k=3) `(187/188)` scaled SIB op.
def xa_be_x64_lv_fold_shl_add(a, k, o0, l0):
    if ((not numberp(k)) or
        (k < 1) or
        (k > 3) or
        al_num_eq(a, 4) or
        al_num_eq(a, 5) or
        (not al_num_eq((l0 & 65536), 0))):
        return None
    else:
        op0 = head(o0)
        ad = al_bool(al_num_eq((l0 & al_wrap((1 << (a & 63)))), 0))
        if al_num_eq(op0, 23):
            d = nth(1, o0)
            b = nth(2, o0)
            if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(b, 4) or al_num_eq(b, 5) or al_num_eq(d, b)):
                return None
            elif al_num_eq(d, a):
                return [148, a, b, a, k, 0]
            elif (al_num_eq(b, a) and al_truthy(ad)):
                return [148, d, d, a, k, 0]
            else:
                return None
        elif (al_num_eq(op0, 148) and
            al_num_eq(nth(4, o0), 0) and
            (al_num_eq(nth(1, o0), a) or al_truthy(ad))):
            b = nth(2, o0)
            ix = nth(3, o0)
            other = (b if (al_num_eq(ix, a) and (not al_num_eq(b, a))) else (ix if (al_num_eq(b, a) and (not al_num_eq(ix, a))) else -1))
            if ((other < 0) or al_num_eq(other, 5)):
                return None
            else:
                return [148, nth(1, o0), other, a, k, nth(5, o0)]
        elif (al_num_eq(k, 3) and al_num_eq(op0, 187) and (al_num_eq(nth(1, o0), a) or al_truthy(ad))):
            b = nth(2, o0)
            ix = nth(3, o0)
            dp = xa_idx_disp(o0)
            other = (b if (al_num_eq(ix, a) and (not al_num_eq(b, a))) else (ix if (al_num_eq(b, a) and (not al_num_eq(ix, a))) else -1))
            if ((other < 0) or al_num_eq(other, 5)):
                return None
            elif al_num_eq(dp, 0):
                return [44, nth(1, o0), other, a]
            else:
                return [44, nth(1, o0), other, a, dp]
        elif (al_num_eq(k, 3) and al_num_eq(op0, 188) and al_truthy(ad) and (not al_num_eq(nth(3, o0), a))):
            b = nth(1, o0)
            ix = nth(2, o0)
            dp = xa_idx_disp(o0)
            other = (b if (al_num_eq(ix, a) and (not al_num_eq(b, a))) else (ix if (al_num_eq(b, a) and (not al_num_eq(ix, a))) else -1))
            if ((other < 0) or al_num_eq(other, 5)):
                return None
            elif al_num_eq(dp, 0):
                return [45, other, a, nth(3, o0)]
            else:
                return [45, other, a, nth(3, o0), dp]
        else:
            return None

# Fold `(148 d b idx sc disp1)` into a directly following displacement add/lea or matching-scale SIB load/store.
def xa_be_x64_lv_fold_leasib(ins, o0, l0):
    d = nth(1, ins)
    b = nth(2, ins)
    ix = nth(3, ins)
    sc = nth(4, ins)
    dp1 = nth(5, ins)
    op0 = head(o0)
    d_dead = al_bool(al_num_eq((l0 & al_wrap((1 << (d & 63)))), 0))
    if (al_num_eq(b, 5) or al_num_eq(ix, 4) or al_num_eq(ix, 5)):
        return None
    elif ((al_num_eq(op0, 11) or al_num_eq(op0, 12)) and
        al_num_eq(nth(1, o0), d) and
        al_num_eq((l0 & 65536), 0)):
        sum_2 = (dp1 + (nth(2, o0) if al_num_eq(op0, 11) else al_wrap((0 - nth(2, o0)))))
        if al_truthy(xa_be_x64_i32_fits(sum_2)):
            return [148, d, b, ix, sc, sum_2]
        else:
            return None
    elif (al_num_eq(op0, 14) and
        al_num_eq(nth(2, o0), d) and
        (al_num_eq(nth(1, o0), d) or al_truthy(d_dead)) and
        (not al_num_eq(nth(1, o0), 4)) and
        (not al_num_eq(nth(1, o0), 5)) and
        al_truthy(xa_be_x64_i32_fits((dp1 + nth(3, o0))))):
        return [148, nth(1, o0), b, ix, sc, (dp1 + nth(3, o0))]
    elif ((al_num_eq(op0, 2) or
            al_num_eq(op0, 38) or
            al_num_eq(op0, 135) or
            al_num_eq(op0, 245) or
            al_num_eq(op0, 261)) and
        al_num_eq(nth(2, o0), d) and
        (al_num_eq(nth(1, o0), d) or al_truthy(d_dead)) and
        al_truthy(xa_be_x64_i32_fits((dp1 + nth(3, o0))))):
        sum_2 = (dp1 + nth(3, o0))
        nop = (44 if (al_num_eq(op0, 2) and al_num_eq(sc, 3)) else (187 if (al_num_eq(op0, 2) and al_num_eq(sc, 0)) else (40 if (al_num_eq(op0, 38) and al_num_eq(sc, 0)) else (246 if (al_num_eq(op0, 245) and al_num_eq(sc, 0)) else (42 if (al_num_eq(op0, 135) and al_num_eq(sc, 2)) else (247 if (al_num_eq(op0, 135) and al_num_eq(sc, 0)) else (120 if (al_num_eq(op0, 261) and al_num_eq(sc, 2)) else 0)))))))
        if al_num_eq(nop, 0):
            return None
        elif al_num_eq(sum_2, 0):
            return [nop, nth(1, o0), b, ix]
        else:
            return [nop, nth(1, o0), b, ix, sum_2]
    elif ((al_num_eq(op0, 3) or al_num_eq(op0, 39) or al_num_eq(op0, 136)) and
        al_num_eq(nth(1, o0), d) and
        al_truthy(d_dead) and
        (not al_num_eq(nth(3, o0), d)) and
        al_truthy(xa_be_x64_i32_fits((dp1 + nth(2, o0))))):
        sum_2 = (dp1 + nth(2, o0))
        nop = (45 if (al_num_eq(op0, 3) and al_num_eq(sc, 3)) else (188 if (al_num_eq(op0, 3) and al_num_eq(sc, 0)) else (41 if (al_num_eq(op0, 39) and al_num_eq(sc, 0)) else (43 if (al_num_eq(op0, 136) and al_num_eq(sc, 2)) else (248 if (al_num_eq(op0, 136) and al_num_eq(sc, 0)) else 0)))))
        if al_num_eq(nop, 0):
            return None
        elif al_num_eq(sum_2, 0):
            return [nop, b, ix, nth(3, o0)]
        else:
            return [nop, b, ix, nth(3, o0), sum_2]
    else:
        return None

# Match 1..2 consecutive integer `jcc` ops whose targets keep `r` dead for `shl`+`cmp` chain elision.
# local
def xa_be_x64_lv_shl_cmp_jccs(r, xs, ls, lbl_to_bid, live_in_m, jn, acc):
    if ((jn > 0) and
        pairp(xs) and
        al_truthy((
            lambda x:
                (
                    (
                        (
                            lambda tin:
                                (al_bool((tin >= 0)) and al_bool(al_num_eq((tin & al_wrap((1 << (r & 63)))), 0)))
                        )(xa_be_x64_lv_tgt_in(nth(2, x), lbl_to_bid, live_in_m))
                        if al_truthy(xa_be_x64_invertible_cc_p(nth(1, x)))
                        else None
                    )
                    if (al_num_eq(head(x), 5) or al_num_eq(head(x), 6))
                    else None
                )
        )(head(xs)))):
        return xa_be_x64_lv_shl_cmp_jccs(r, tail(xs), tail(ls), lbl_to_bid, live_in_m, al_wrap((jn - 1)), cons(head(xs), acc))
    else:
        return [acc, xs, ls]

# Match 1..8 `(10 r K_i)` + `jcc` comparisons right after zero-extended load + `shl r, k` (k in 1..3) with `r` dead at
# every exit, returning `(list rev-rewritten live-after tail-out tail-lives)` or nil.
def xa_be_x64_lv_shl_cmp_chain(r, k, mask, xs, ls, lbl_to_bid, live_in_m, n, acc):
    if ((n <= 0) or (xs is None)):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        if (al_num_eq(head(x), 10) and
            al_num_eq(nth(1, x), r) and
            al_truthy((
                lambda imm:
                    (numberp(imm) and (al_bool((imm >= 0)) and al_bool(al_num_eq((imm & mask), 0))))
            )(nth(2, x)))):
            ncmp = [10, r, (nth(2, x) >> (k & 63))]
            if al_num_eq((lx & al_wrap((1 << (r & 63)))), 0):
                if ((tail(xs) is None) or
                    (not (al_num_eq(head(head(tail(xs))), 5) or al_num_eq(head(head(tail(xs))), 6))) or
                    al_truthy(xa_be_x64_invertible_cc_p(nth(1, head(tail(xs)))))):
                    return [cons(ncmp, acc), lx, tail(xs), tail(ls)]
                else:
                    return None
            else:
                jr = xa_be_x64_lv_shl_cmp_jccs(r, tail(xs), tail(ls), lbl_to_bid, live_in_m, 2, cons(ncmp, acc))
                if al_eq(nth(1, jr), tail(xs)):
                    return None
                else:
                    return xa_be_x64_lv_shl_cmp_chain(r, k, mask, nth(1, jr), nth(2, jr), lbl_to_bid, live_in_m, al_wrap((n - 1)), nth(0, jr))
        else:
            return None

# Return written-GPR bitmask for pure store-free/call-free GPR op inside a cold negative-index stub, or -1 if disallowed.
# local
def xa_be_x64_cc_stub_w(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        return 0
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 140):
        return al_wrap((1 << (nth(2, ins) & 63)))
    else:
        return -1

# Walk at most `lim` pure ops after `(5/6 cc L_cold)` to find an immediate local label `(0 L_ret)` and return `(L_ret . wmask)`.
# local
def xa_be_x64_cc_bridge(xs, lim, wmask):
    if ((xs is None) or (lim < 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            if al_truthy(xa_be_x64_peep_local_lbl_p(head(tail(ins)))):
                return cons(head(tail(ins)), wmask)
            else:
                return None
        elif al_num_eq(lim, 0):
            return None
        else:
            w = xa_be_x64_cc_stub_w(ins)
            if (w < 0):
                return None
            else:
                return xa_be_x64_cc_bridge(tail(xs), al_wrap((lim - 1)), (wmask | w))

# Walk at most `lim` pure store-free/call-free ops from `(0 L_cold)` to its return jump `(5/6/7 ... L_ret)`.
# local
def xa_be_x64_cc_stub_end(xs, lim, wmask):
    if ((xs is None) or (lim <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))):
            return cons(nth(2, ins), wmask)
        elif (al_num_eq(op, 7) and al_truthy(xa_be_x64_peep_local_lbl_p(head(tail(ins))))):
            return cons(head(tail(ins)), wmask)
        else:
            w = xa_be_x64_cc_stub_w(ins)
            if (w < 0):
                return None
            else:
                return xa_be_x64_cc_stub_end(tail(xs), al_wrap((lim - 1)), (wmask | w))

# Single linear scan collecting label positions, no-fallthrough flags, jump counts, bridges, and pure cold stubs.
# local
def xa_be_x64_cc_scan(xs, idx, prev_nf, pos_m, nf_m, jcnt_m, bad_m, br_m, st_m):
    if (xs is None):
        return [pos_m, nf_m, jcnt_m, bad_m, br_m, st_m]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 60) or al_num_eq(op, 46)):
            return None
        elif al_num_eq(op, 0):
            lbl = head(tail(ins))
            pm1 = map_put(pos_m, lbl, idx)
            nf1 = (map_put(nf_m, lbl, True) if al_truthy(prev_nf) else nf_m)
            st1 = (
                (lambda se: (st_m if (se is None) else map_put(st_m, lbl, se)))(xa_be_x64_cc_stub_end(r1, 8, 0))
                if (al_truthy(prev_nf) and al_truthy(xa_be_x64_peep_local_lbl_p(lbl)))
                else st_m
            )
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pm1, nf1, jcnt_m, bad_m, br_m, st1)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            jc1 = map_put(jcnt_m, tgt, al_wrap(((jcnt_m.get(tgt) if (tgt in jcnt_m) else 0) + 1)))
            br1 = (
                (lambda b: (br_m if (b is None) else map_put(br_m, tgt, b)))(xa_be_x64_cc_bridge(r1, 4, 0))
                if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) and (not (tgt in br_m)))
                else br_m
            )
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jc1, bad_m, br1, st_m)
        elif al_num_eq(op, 7):
            tgt = head(tail(ins))
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), True, pos_m, nf_m, map_put(jcnt_m, tgt, al_wrap(((jcnt_m.get(tgt) if (tgt in jcnt_m) else 0) + 1))), bad_m, br_m, st_m)
        elif (al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 17) or al_num_eq(op, 47)):
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), al_bool(al_num_eq(op, 8)), pos_m, nf_m, jcnt_m, map_put(bad_m, head(tail(ins)), True), br_m, st_m)
        elif (al_num_eq(op, 15) or al_num_eq(op, 16)):
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), None, pos_m, nf_m, jcnt_m, map_put(bad_m, nth(2, ins), True), br_m, st_m)
        else:
            return xa_be_x64_cc_scan(r1, al_wrap((idx + 1)), al_bool(al_num_eq(op, 21)), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m)

# Populate `pred-m` with `('cold-clob . mask)` for every cold-return diamond label `L_ret` proved store-free.
# local
def xa_be_x64_cc_fill(ks, pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, pred_m):
    if (ks is None):
        return pred_m
    else:
        lc = head(ks)
        se = st_m.get(lc)
        lr = head(se)
        br = br_m.get(lc)
        if ((lc in nf_m) and
            al_equal(jcnt_m.get(lc), 1) and
            (not (lc in bad_m)) and
            (not (lc in ref0)) and
            (not (br is None)) and
            al_equal(head(br), lr) and
            al_equal(jcnt_m.get(lr), 1) and
            (not (lr in bad_m)) and
            (not (lr in ref0)) and
            (lr in pos_m) and
            (lc in pos_m) and
            (pos_m.get(lr) < pos_m.get(lc))):
            return xa_be_x64_cc_fill(tail(ks), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, map_put(pred_m, lr, cons(sym("cold-clob"), (tail(se) | tail(br)))))
        else:
            return xa_be_x64_cc_fill(tail(ks), pos_m, nf_m, jcnt_m, bad_m, br_m, st_m, ref0, pred_m)

# Record `('cold-clob . gpr-mask)` in `pred-m` for every bounds-check cold-return diamond so peep preserves
# `slot-m` and `copy-m` across unmodified registers.
def xa_be_x64_peep_cold_clobs(xs, ref0, pred_m):
    r0 = ({} if (ref0 is None) else ref0)
    pm = ({} if (pred_m is None) else pred_m)
    sc = xa_be_x64_cc_scan(xs, 0, None, {}, {}, {}, {}, {}, {})
    if ((sc is None) or al_num_eq(al_len(sc[5]), 0)):
        return pm
    else:
        return xa_be_x64_cc_fill(map_keys(sc[5]), sc[0], sc[1], sc[2], sc[3], sc[4], sc[5], r0, pm)

# Filter `copy-m` dropping any entry touching a GPR in `mask` (without relinking).
# local
def xa_be_x64_peep_cm_mask(mask, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_cm_mask(mask, tail(al), (
            cons(p, acc)
            if (al_num_eq((mask & al_wrap((1 << (head(p) & 63)))), 0) and
                al_num_eq((mask & al_wrap((1 << (tail(p) & 63)))), 0))
            else acc
        ))

# Filter `slot-m` dropping any entry cached in a GPR in `mask`.
# local
def xa_be_x64_peep_sm_mask(mask, al, acc):
    if (al is None):
        return acc
    else:
        p = head(al)
        return xa_be_x64_peep_sm_mask(mask, tail(al), (cons(p, acc) if al_num_eq((mask & al_wrap((1 << (tail(p) & 63)))), 0) else acc))

# Drop every `copy-m` and `slot-m` entry mentioning any GPR bit set in `mask`, returning `(cm . sm)`.
def xa_be_x64_peep_kill_mask(mask, cm, sm):
    if al_num_eq(mask, 0):
        return cons(cm, sm)
    else:
        return cons(
            (None if (cm is None) else xa_be_x64_peep_cm_mask(mask, cm, None)),
            (None if (sm is None) else xa_be_x64_peep_sm_mask(mask, sm, None))
        )

# True when `xs` has zero direct `jcc`/`jmp` edges targeting `"rt_prim_oob"` and every `(9 "rt_prim_oob")` call is
# immediately followed by `(75)` (`pause` unreachable trap tail).
def xa_be_x64_trap_call_only_p(xs):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_equal(nth(2, ins), "rt_prim_oob")):
            return None
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(nth(1, ins), "rt_prim_oob")):
            return None
        elif (al_num_eq(op, 9) and al_equal(nth(1, ins), "rt_prim_oob")):
            if (pairp(r1) and al_equal(head(r1), [75])):
                return xa_be_x64_trap_call_only_p(tail(r1))
            else:
                return None
        else:
            return xa_be_x64_trap_call_only_p(r1)

# Find maximum numeric local label in `xs` and detect whether `xs` establishes an `rbp` frame (`(18 5) (1 5 4)`).
# local
def xa_be_x64_trap_scan(xs, mx, framed, prev):
    if (xs is None):
        return cons(mx, framed)
    else:
        ins = head(xs)
        op = head(ins)
        mx1 = (nth(1, ins) if (al_num_eq(op, 0) and numberp(nth(1, ins)) and (nth(1, ins) > mx)) else mx)
        fr1 = (framed if al_truthy(framed) else (al_equal(ins, [1, 5, 4]) and al_equal(prev, [18, 5])))
        return xa_be_x64_trap_scan(tail(xs), mx1, fr1, ins)

# Rewrite any collapsed `jcc`/`jmp "rt_prim_oob"` to target local stub label `stub-lbl`, tracking whether any matched.
# local
def xa_be_x64_trap_redir(xs, stub_lbl, hit, acc):
    if (xs is None):
        return cons(reverse(acc), hit)
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_equal(nth(2, ins), "rt_prim_oob")):
            return xa_be_x64_trap_redir(tail(xs), stub_lbl, True, cons([op, nth(1, ins), stub_lbl], acc))
        elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and al_equal(nth(1, ins), "rt_prim_oob")):
            return xa_be_x64_trap_redir(tail(xs), stub_lbl, True, cons([op, stub_lbl], acc))
        else:
            return xa_be_x64_trap_redir(tail(xs), stub_lbl, hit, cons(ins, acc))

# Opt-in freestanding trap-call preservation (`keep-call-trap-p`, default `nil`): no-op on hosted builds so preassembled
# templates stay byte-identical; when true, redirects any collapsed `jcc`/`jmp "rt_prim_oob"` through a local call stub.
def xa_be_x64_peep_keep_call_trap(ir, keep_call_trap_p):
    if ((keep_call_trap_p is None) or al_truthy(xa_be_x64_trap_call_only_p(ir))):
        return ir
    else:
        sc = xa_be_x64_trap_scan(ir, 10000, None, None)
        stub_lbl = al_wrap((head(sc) + 1))
        framed = tail(sc)
        rd = xa_be_x64_trap_redir(ir, stub_lbl, None, None)
        stub = (
            [[0, stub_lbl], [9, "rt_prim_oob"], [75]]
            if al_truthy(framed)
            else [[0, stub_lbl], [18, 5], [1, 5, 4], [9, "rt_prim_oob"], [75]]
        )
        out = (xa_append_fast(head(rd), stub) if al_truthy(tail(rd)) else head(rd))
        if al_truthy(xa_be_x64_trap_call_only_p(out)):
            return out
        else:
            raise RuntimeError("xa-be-x64-peep-keep-call-trap: call rt_prim_oob missing trailing (75) trap tail")

# Emit a first-class 256-bit AVX2 packed 64-bit integer binop (`xor`/`add`/`sub`/`or`/`and`) on `(d, s1, s2)`.
def xa_be_x64_avx_v256_bin(op, d, s1, s2):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("xor")):
        return [113, d, s1, s2]
    elif al_equal(__xar_case_k, sym("add")):
        return [172, d, s1, s2]
    elif al_equal(__xar_case_k, sym("sub")):
        return [249, d, s1, s2]
    elif al_equal(__xar_case_k, sym("or")):
        return [174, d, s1, s2]
    else:
        return [250, d, s1, s2]

# Emit a first-class 64-bit scalar GPR binop (`xor`/`add`/`sub`/`or`/`and`/`mul`) on `(d, s)`.
def xa_be_x64_avx_sc_bin(op, d, s):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("xor")):
        return [27, d, s]
    elif al_equal(__xar_case_k, sym("add")):
        return [23, d, s]
    elif al_equal(__xar_case_k, sym("sub")):
        return [24, d, s]
    elif al_equal(__xar_case_k, sym("or")):
        return [25, d, s]
    elif al_equal(__xar_case_k, sym("and")):
        return [26, d, s]
    else:
        return [37, d, s]

# Broadcast 64-bit GPR `r` into all four 64-bit lanes of `ymm_y` (`vmovq xmm_y, r; vpbroadcastq ymm_y, xmm_y`).
def xa_be_x64_avx_v256_bcast(y, r, acc):
    return cons([256, y, y], cons([259, y, r], acc))

# Broadcast 64-bit immediate `k` into all four 64-bit lanes of `ymm_y` via scratch GPR `tmp`.
def xa_be_x64_avx_v256_bcast_imm(y, k, tmp, acc):
    return xa_be_x64_avx_v256_bcast(y, tmp, cons([4, tmp, k], acc))

# Insert integer `x` into ascending list `xs` (length <= 12).
# local
def xa_be_x64_avx_ins_int(x: int, xs, rev_pfx):
    if ((xs is None) or (x <= head(xs))):
        return xa_rev_prepend(rev_pfx, cons(x, xs))
    else:
        return xa_be_x64_avx_ins_int(x, tail(xs), cons(head(xs), rev_pfx))

# Sort a short integer list `xs` into ascending order.
# local
def xa_be_x64_avx_sort_ints(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_x64_avx_sort_ints(tail(xs), xa_be_x64_avx_ins_int(head(xs), acc, None))

# True when two affine tuples `a` and `b` represent the same multiset sum `(base, pos, neg, imm)`.
# local
def xa_be_x64_avx_aff_eq_p(a, b):
    return (
        al_equal(nth(0, a), nth(0, b)) and
        (
            al_equal(nth(3, a), nth(3, b)) and
            (
                al_equal(xa_be_x64_avx_sort_ints(nth(1, a), None), xa_be_x64_avx_sort_ints(nth(1, b), None)) and
                al_equal(xa_be_x64_avx_sort_ints(nth(2, a), None), xa_be_x64_avx_sort_ints(nth(2, b), None))
            )
        )
    )

# Halve a sorted register multiset `rs` when every element occurs in adjacent pairs, else `(cons nil nil)`.
# local
def xa_be_x64_avx_half_rs(rs, acc):
    if (rs is None):
        return cons(True, reverse(acc))
    elif ((tail(rs) is None) or (not al_num_eq(head(rs), head(tail(rs))))):
        return cons(None, None)
    else:
        return xa_be_x64_avx_half_rs(tail(tail(rs)), cons(head(rs), acc))

# Compute `D / 2` for an invariant affine tuple `d = (nil pos neg imm)`, or nil if not structurally even.
def xa_be_x64_avx_aff_half(d):
    if ((d is None) or (not (nth(0, d) is None)) or (not al_num_eq((nth(3, d) & 1), 0))):
        return None
    else:
        hp = xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(nth(1, d), None), None)
        hn = (
            xa_be_x64_avx_half_rs(xa_be_x64_avx_sort_ints(nth(2, d), None), None)
            if al_truthy(head(hp))
            else cons(None, None)
        )
        if al_truthy(head(hn)):
            im = nth(3, d)
            him = (al_wrap((0 - (al_wrap((0 - im)) >> 1))) if (im < 0) else (im >> 1))
            return [None, tail(hp), tail(hn), him]
        else:
            return None

# Return `step2 = D / 2` when `(o0, o1, o2, o3, D)` satisfies `o2 = o0+step2`, `o3 = o1+step2`, `D = 2*step2`, else nil.
def xa_be_x64_avx_step2(o0, o1, o2, o3, d):
    h = xa_be_x64_avx_aff_half(d)
    if (h is None):
        return None
    else:
        c2 = xa_be_x64_avx_aff_comb(o0, h, 1)
        c3 = xa_be_x64_avx_aff_comb(o1, h, 1)
        if ((not (c2 is None)) and
            (not (c3 is None)) and
            al_truthy(xa_be_x64_avx_aff_eq_p(c2, o2)) and
            al_truthy(xa_be_x64_avx_aff_eq_p(c3, o3))):
            return h
        else:
            return None

# Scale 4-lane `ymm_y` (`y >= 2`) by small positive factor `k` (`1`, `2`, `3`, or `4`) using `vpaddq` and scratch `ymm0`.
def xa_be_x64_avx_scale_y(y, k: int, acc):
    __xar_case_k = k
    if al_equal(__xar_case_k, 2):
        return cons([172, y, y, y], acc)
    elif al_equal(__xar_case_k, 3):
        return cons([172, y, y, 0], cons([172, 0, y, y], acc))
    elif al_equal(__xar_case_k, 4):
        return cons([172, y, y, y], cons([172, y, y, y], acc))
    else:
        return acc

# Prescan `xs`: fail closed on any XMM/YMM op, indirect jump (60), or data label (47); require a backward local jcc.
# local
def xa_be_x64_avx_fn_prescan(xs, seen, has_back):
    if (xs is None):
        return has_back
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 60) or al_num_eq(op, 47)):
            return None
        elif al_num_eq(op, 0):
            l = nth(1, ins)
            return xa_be_x64_avx_fn_prescan(tail(xs), (map_put(seen, l, True) if al_truthy(xa_be_x64_peep_local_lbl_p(l)) else seen), has_back)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            return xa_be_x64_avx_fn_prescan(tail(xs), seen, (
                has_back
                if al_truthy(has_back)
                else (al_bool((tgt in seen)) if al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) else None)
            ))
        elif ((not al_num_eq(op, 7)) and
            (not al_num_eq(op, 8)) and
            (not al_num_eq(op, 9)) and
            (not al_num_eq(op, 21)) and
            (not al_num_eq(xa_be_x64_xs_class(op), 0))):
            return None
        else:
            return xa_be_x64_avx_fn_prescan(tail(xs), seen, has_back)

# True when normalized rep string `rep` lives in an XMM/YMM register (`'fp` or `'simd`).
# local
def xa_be_x64_avx_xmm_rep_p(rep):
    if (rep is None):
        return None
    else:
        rk = xa_air_ra_rep_kind(rep)
        return (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))

# True when any entry in rep vector `v[i..n)` lives in an XMM/YMM register.
# local
def xa_be_x64_avx_vrep_vec_xmm_p(v, i, n):
    if (i >= n):
        return None
    elif al_truthy(xa_be_x64_avx_xmm_rep_p(al_vec_ref(v, i))):
        return True
    else:
        return xa_be_x64_avx_vrep_vec_xmm_p(v, al_wrap((i + 1)), n)

# True when any key in `ks` maps to an XMM/YMM rep in `m`.
# local
def xa_be_x64_avx_vrep_map_xmm_p(m, ks):
    if (ks is None):
        return None
    elif al_truthy(xa_be_x64_avx_xmm_rep_p(m.get(head(ks)))):
        return True
    else:
        return xa_be_x64_avx_vrep_map_xmm_p(m, tail(ks))

# True when any return type in `rets` lives in an XMM/YMM register.
# local
def xa_be_x64_avx_rets_xmm_p(rets):
    if (rets is None):
        return None
    elif al_truthy(xa_be_x64_avx_xmm_rep_p(xa_air_ra_norm_rep(head(rets)))):
        return True
    else:
        return xa_be_x64_avx_rets_xmm_p(tail(rets))

# True when `air-fn` or `fr` carries any FP/SIMD parameter, return, or vreg that could stay live in XMM with zero XMM ops.
# local
def xa_be_x64_avx_fn_has_xmm_p(air_fn, fr):
    vm = (None if (fr is None) else xa_be_x64_fr_vrep_m(fr))
    return (
        True
        if (tail(xa_be_x64_count_params_kinds(xa_air_fn_params(air_fn), 0, 0)) > 0)
        else al_or(
            xa_be_x64_avx_rets_xmm_p(xa_air_fn_rets(air_fn)),
            lambda: (None if (vm is None) else (xa_be_x64_avx_vrep_vec_xmm_p(vm, 0, al_len(vm)) if vecp(vm) else xa_be_x64_avx_vrep_map_xmm_p(vm, map_keys(vm))))
        )
    )

# True when `ir` is an eligible SysV non-runtime user function safe for Hybrid Scalar + SSE2/SSSE3 loop vectorization.
def xa_be_x64_avx_fn_ok_p(ir, air_fn, fr, cmod):
    if ((ir is None) or
        (air_fn is None) or
        (cmod is None) or
        al_truthy(xa_cmod_sandbox_p(cmod)) or
        al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))) or
        al_truthy(xa_be_x64_fr_has_simd(fr)) or
        al_truthy(xa_be_x64_avx_fn_has_xmm_p(air_fn, fr)) or
        al_truthy(xa_dws_ir_marked_p(ir))):
        return None
    else:
        fname = xa_air_fn_name(air_fn)
        attrs = xa_air_fn_attrs(air_fn)
        if ((stringp(fname) and (al_len(fname) >= 3) and al_truthy(string_eq_at(fname, 0, "rt_"))) or
            al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "isr")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "no-loop-vec"))):
            return None
        else:
            return xa_be_x64_avx_fn_prescan(ir, {}, None)

# True when `ins` mentions GPR `r` (only pure ALU ops appear in candidate loop bodies).
# local
def xa_be_x64_avx_body_uses_r_p(ins, r):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 163):
        return (al_bool(al_num_eq(nth(1, ins), r)) or al_bool(al_num_eq(nth(2, ins), r)))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 183):
        return al_bool(al_num_eq(nth(1, ins), r))
    elif al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 77):
        return (al_bool(al_num_eq(nth(1, ins), r)) or al_bool(al_num_eq(nth(2, ins), r)))
    elif al_equal(__xar_case_k, 148):
        return (
            al_bool(al_num_eq(nth(1, ins), r)) or
            (al_bool(al_num_eq(nth(2, ins), r)) or al_bool(al_num_eq(nth(3, ins), r)))
        )
    else:
        return True

# True when any instruction in list `xs` mentions GPR `r` (conservative on unknown ops).
# local
def xa_be_x64_avx_list_uses_r_p(xs, r):
    if (xs is None):
        return None
    elif al_truthy(xa_be_x64_avx_body_uses_r_p(head(xs), r)):
        return True
    else:
        return xa_be_x64_avx_list_uses_r_p(tail(xs), r)

# Find a single `(11/14 cnt step)` (when `inc-p`) or `(12 cnt step)` (when not `inc-p`) within `fuel` ops of latch,
# optionally allowing one trailing exit copy `(1 copy-r cnt)` after the increment.
# Returns `(list step cleaned-rev-body copy-r)` or nil (`copy-r` is `-1` when absent).
# local
def xa_be_x64_avx_find_cnt_step(rev, cnt, inc_p, fuel: int, copy_r, skipped):
    if ((rev is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rev)
        op = head(ins)
        if (al_truthy(inc_p) and
            al_num_eq(op, 11) and
            al_num_eq(nth(1, ins), cnt) and
            numberp(nth(2, ins)) and
            (nth(2, ins) > 0) and
            (nth(2, ins) <= 131072)):
            return [nth(2, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        elif (al_truthy(inc_p) and
            al_num_eq(op, 14) and
            al_num_eq(nth(1, ins), cnt) and
            al_num_eq(nth(2, ins), cnt) and
            numberp(nth(3, ins)) and
            (nth(3, ins) > 0) and
            (nth(3, ins) <= 131072)):
            return [nth(3, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        elif ((not al_truthy(inc_p)) and
            al_num_eq(op, 12) and
            al_num_eq(nth(1, ins), cnt) and
            numberp(nth(2, ins)) and
            (nth(2, ins) > 0) and
            (nth(2, ins) <= 131072)):
            return [nth(2, ins), xa_rev_prepend(skipped, tail(rev)), copy_r]
        elif ((not al_truthy(inc_p)) and
            al_num_eq(op, 14) and
            al_num_eq(nth(1, ins), cnt) and
            al_num_eq(nth(2, ins), cnt) and
            numberp(nth(3, ins)) and
            (nth(3, ins) < 0) and
            (nth(3, ins) >= -131072)):
            return [al_wrap((0 - nth(3, ins))), xa_rev_prepend(skipped, tail(rev)), copy_r]
        elif ((copy_r < 0) and
            al_num_eq(op, 1) and
            al_num_eq(nth(2, ins), cnt) and
            (not al_num_eq(nth(1, ins), cnt)) and
            (not al_num_eq(nth(1, ins), 4)) and
            (not al_num_eq(nth(1, ins), 5)) and
            (not al_truthy(xa_be_x64_avx_list_uses_r_p(skipped, nth(1, ins))))):
            return xa_be_x64_avx_find_cnt_step(tail(rev), cnt, inc_p, al_wrap((fuel - 1)), nth(1, ins), skipped)
        elif al_truthy(xa_be_x64_avx_body_uses_r_p(ins, cnt)):
            return None
        else:
            return xa_be_x64_avx_find_cnt_step(tail(rev), cnt, inc_p, al_wrap((fuel - 1)), copy_r, cons(ins, skipped))

# Match a counted-loop latch ending in `jcc = (5/6 cc lbl)` on reversed loop instructions `rev-before-jcc`.
# Returns `(list kind cnt step lim body-fwd copy-r)` where `kind` is `'js`, `'jl-r`, `'jl-m`, `'jl-i`, `'jg`, or `'jne1`,
# and `copy-r` is `-1` or a GPR assigned `cnt` right after the counter step for the exit edge; else nil.
def xa_be_x64_avx_match_latch(rev_before_jcc, jcc):
    if (rev_before_jcc is None):
        return None
    else:
        cc = nth(1, jcc)
        i0 = head(rev_before_jcc)
        op0 = head(i0)
        r0 = tail(rev_before_jcc)
        if al_equal(cc, "s"):
            if (al_num_eq(op0, 11) and
                (not al_num_eq(nth(1, i0), 4)) and
                (not al_num_eq(nth(1, i0), 5)) and
                numberp(nth(2, i0)) and
                (nth(2, i0) > 0) and
                (nth(2, i0) <= 131072)):
                return [sym("js"), nth(1, i0), nth(2, i0), None, reverse(r0), -1]
            elif (al_num_eq(op0, 28) and
                al_num_eq(nth(1, i0), nth(2, i0)) and
                (not al_num_eq(nth(1, i0), 4)) and
                (not al_num_eq(nth(1, i0), 5))):
                f = xa_be_x64_avx_find_cnt_step(r0, nth(1, i0), True, 5, -1, None)
                if (f is None):
                    return None
                else:
                    return [sym("js"), nth(1, i0), nth(0, f), None, reverse(nth(1, f)), nth(2, f)]
            else:
                return None
        elif al_equal(cc, "l"):
            if (al_num_eq(op0, 22) and
                (not al_num_eq(nth(1, i0), nth(2, i0))) and
                (not al_num_eq(nth(1, i0), 4)) and
                (not al_num_eq(nth(1, i0), 5)) and
                (not al_num_eq(nth(2, i0), 4)) and
                (not al_num_eq(nth(2, i0), 5))):
                cnt = nth(1, i0)
                lr = nth(2, i0)
                sp_ld = (
                    pairp(r0) and
                    (
                        al_bool(al_num_eq(head(head(r0)), 2)) and
                        (
                            al_bool(al_num_eq(nth(1, head(r0)), lr)) and
                            (
                                al_bool(al_num_eq(nth(2, head(r0)), 5)) and
                                (numberp(nth(3, head(r0))) and al_bool((nth(3, head(r0)) < 0)))
                            )
                        )
                    )
                )
                if al_truthy(sp_ld):
                    f = xa_be_x64_avx_find_cnt_step(tail(r0), cnt, True, 5, -1, None)
                    if ((f is None) or al_num_eq(nth(2, f), lr)):
                        return None
                    else:
                        return [sym("jl-m"), cnt, nth(0, f), cons(nth(3, head(r0)), lr), reverse(nth(1, f)), nth(2, f)]
                else:
                    f = xa_be_x64_avx_find_cnt_step(r0, cnt, True, 5, -1, None)
                    if ((f is None) or al_num_eq(nth(2, f), lr)):
                        return None
                    else:
                        return [sym("jl-r"), cnt, nth(0, f), lr, reverse(nth(1, f)), nth(2, f)]
            elif (al_num_eq(op0, 10) and
                (not al_num_eq(nth(1, i0), 4)) and
                (not al_num_eq(nth(1, i0), 5)) and
                numberp(nth(2, i0)) and
                al_truthy(xa_be_x64_i32_fits(nth(2, i0)))):
                f = xa_be_x64_avx_find_cnt_step(r0, nth(1, i0), True, 5, -1, None)
                if (f is None):
                    return None
                else:
                    return [sym("jl-i"), nth(1, i0), nth(0, f), nth(2, i0), reverse(nth(1, f)), nth(2, f)]
            else:
                return None
        elif (al_equal(cc, "g") and
            al_num_eq(op0, 12) and
            (not al_num_eq(nth(1, i0), 4)) and
            (not al_num_eq(nth(1, i0), 5)) and
            numberp(nth(2, i0)) and
            (nth(2, i0) > 0) and
            (nth(2, i0) <= 131072)):
            return [sym("jg"), nth(1, i0), nth(2, i0), None, reverse(r0), -1]
        elif (al_equal(cc, "ne") and
            al_num_eq(op0, 12) and
            (not al_num_eq(nth(1, i0), 4)) and
            (not al_num_eq(nth(1, i0), 5)) and
            al_equal(nth(2, i0), 1)):
            return [sym("jne1"), nth(1, i0), 1, None, reverse(r0), -1]
        else:
            return None

# Hash-cons a symbolic DAG node `spec` into `(nodes-rev . (next-id . node-m))`, returning `(id . new-st)`.
# local
def xa_be_x64_avx_intern(spec, st):
    nodes = head(st)
    nid = head(tail(st))
    nm = tail(tail(st))
    hit = nm.get(spec)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        return cons(nid, cons(cons(spec, nodes), cons(al_wrap((nid + 1)), map_put(nm, spec, nid))))

# Initialize symbolic environment for GPRs `0..15` with nodes `(init 0)..(init 15)`.
# local
def xa_be_x64_avx_init_sym(r, env, nodes, nm):
    if (r >= 16):
        return [xa_air_list_to_vec(reverse(env)), cons(nodes, cons(16, nm))]
    else:
        sp = [sym("init"), r]
        return xa_be_x64_avx_init_sym(al_wrap((r + 1)), cons(r, env), cons(sp, nodes), map_put(nm, sp, r))

# Record upward-exposed read of GPR `r` (only if not yet in `def-m`).
# local
def xa_be_x64_avx_read_bit(r, def_m, use_m):
    b = al_wrap((1 << (r & 63)))
    if al_num_eq((def_m & b), 0):
        return (use_m | b)
    else:
        return use_m

# Symbolically execute one pure 64-bit integer instruction, returning `(list env st def-m use-m)` or nil.
# local
def xa_be_x64_avx_sym_step(ins, env, st, def_m, use_m, cnt, lim_r):
    op = head(ins)
    if (al_num_eq(op, 51) or al_num_eq(op, 191)):
        return [env, st, def_m, use_m]
    else:
        d = nth(1, ins)
        bad_d = (
            al_bool((not numberp(d))) or
            (
                al_bool((d < 0)) or
                (
                    al_bool((d >= 16)) or
                    (
                        al_bool(al_num_eq(d, 4)) or
                        (
                            al_bool(al_num_eq(d, 5)) or
                            (al_bool(al_num_eq(d, cnt)) or (numberp(lim_r) and al_bool(al_num_eq(d, lim_r))))
                        )
                    )
                )
            )
        )
        if al_truthy(bad_d):
            return None
        else:
            __xar_case_k = op
            if al_equal(__xar_case_k, 1):
                s = nth(2, ins)
                if (al_num_eq(s, 4) or al_num_eq(s, 5) or al_num_eq(s, cnt)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(s, def_m, use_m)
                    return [vec_set(env, d, al_vec_ref(env, s)), st, (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 4):
                k = nth(2, ins)
                if ((not numberp(k)) or f64p(k)):
                    return None
                else:
                    n = xa_be_x64_avx_intern([sym("const"), k], st)
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
            elif al_equal(__xar_case_k, 163):
                if (not al_num_eq(d, nth(2, ins))):
                    return None
                else:
                    n = xa_be_x64_avx_intern([sym("const"), 0], st)
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
            elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
                k = nth(2, ins)
                if ((not numberp(k)) or f64p(k)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(d, def_m, use_m)
                    ck = xa_be_x64_avx_intern([sym("const"), k], st)
                    kop = (lambda __xar_k: (sym("add") if al_equal(__xar_k, 11) else (sym("sub") if al_equal(__xar_k, 12) else (sym("and") if al_equal(__xar_k, 31) else (sym("or") if al_equal(__xar_k, 32) else sym("xor"))))))(op)
                    n = xa_be_x64_avx_intern([kop, al_vec_ref(env, d), head(ck)], tail(ck))
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 183):
                k = nth(2, ins)
                if ((not numberp(k)) or (k < 0) or (k > 63)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(d, def_m, use_m)
                    sop = (lambda __xar_k: (sym("shl") if al_equal(__xar_k, 34) else (sym("shr") if al_equal(__xar_k, 35) else sym("ror"))))(op)
                    if al_num_eq(k, 0):
                        return [env, st, (def_m | al_wrap((1 << (d & 63)))), u1]
                    else:
                        n = xa_be_x64_avx_intern([sop, al_vec_ref(env, d), k], st)
                        return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62):
                u1 = xa_be_x64_avx_read_bit(d, def_m, use_m)
                n = xa_be_x64_avx_intern([(sym("neg") if al_num_eq(op, 61) else sym("not")), al_vec_ref(env, d)], st)
                return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37):
                s = nth(2, ins)
                if (al_num_eq(s, 4) or al_num_eq(s, 5) or al_num_eq(s, cnt)):
                    return None
                elif (al_num_eq(op, 27) and al_num_eq(d, s)):
                    n = xa_be_x64_avx_intern([sym("const"), 0], st)
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), use_m]
                else:
                    u1 = xa_be_x64_avx_read_bit(s, def_m, xa_be_x64_avx_read_bit(d, def_m, use_m))
                    bop = (lambda __xar_k: (sym("add") if al_equal(__xar_k, 23) else (sym("sub") if al_equal(__xar_k, 24) else (sym("or") if al_equal(__xar_k, 25) else (sym("and") if al_equal(__xar_k, 26) else (sym("xor") if al_equal(__xar_k, 27) else sym("mul")))))))(op)
                    n = xa_be_x64_avx_intern([bop, al_vec_ref(env, d), al_vec_ref(env, s)], st)
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 14):
                b = nth(2, ins)
                dp = nth(3, ins)
                if (al_num_eq(b, 4) or al_num_eq(b, 5) or al_num_eq(b, cnt) or (not numberp(dp)) or f64p(dp)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(b, def_m, use_m)
                    if al_num_eq(dp, 0):
                        return [vec_set(env, d, al_vec_ref(env, b)), st, (def_m | al_wrap((1 << (d & 63)))), u1]
                    else:
                        ck = xa_be_x64_avx_intern([sym("const"), dp], st)
                        n = xa_be_x64_avx_intern([sym("add"), al_vec_ref(env, b), head(ck)], tail(ck))
                        return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 77):
                s = nth(2, ins)
                k = nth(3, ins)
                if (al_num_eq(s, 4) or al_num_eq(s, 5) or al_num_eq(s, cnt) or (not numberp(k)) or f64p(k)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(s, def_m, use_m)
                    ck = xa_be_x64_avx_intern([sym("const"), k], st)
                    n = xa_be_x64_avx_intern([sym("mul"), al_vec_ref(env, s), head(ck)], tail(ck))
                    return [vec_set(env, d, head(n)), tail(n), (def_m | al_wrap((1 << (d & 63)))), u1]
            elif al_equal(__xar_case_k, 148):
                b = nth(2, ins)
                ix = nth(3, ins)
                sc = nth(4, ins)
                dp = nth(5, ins)
                if (al_num_eq(b, 4) or
                    al_num_eq(b, 5) or
                    al_num_eq(b, cnt) or
                    al_num_eq(ix, 4) or
                    al_num_eq(ix, 5) or
                    al_num_eq(ix, cnt) or
                    (not numberp(sc)) or
                    (sc < 0) or
                    (sc > 3) or
                    (not numberp(dp)) or
                    f64p(dp)):
                    return None
                else:
                    u1 = xa_be_x64_avx_read_bit(ix, def_m, xa_be_x64_avx_read_bit(b, def_m, use_m))
                    i1 = (
                        cons(al_vec_ref(env, ix), st)
                        if al_num_eq(sc, 0)
                        else xa_be_x64_avx_intern([sym("shl"), al_vec_ref(env, ix), sc], st)
                    )
                    s1 = xa_be_x64_avx_intern([sym("add"), al_vec_ref(env, b), head(i1)], tail(i1))
                    s2 = (
                        s1
                        if al_num_eq(dp, 0)
                        else (
                            lambda ck:
                                xa_be_x64_avx_intern([sym("add"), head(s1), head(ck)], tail(ck))
                        )(xa_be_x64_avx_intern([sym("const"), dp], tail(s1)))
                    )
                    return [vec_set(env, d, head(s2)), tail(s2), (def_m | al_wrap((1 << (d & 63)))), u1]
            else:
                return None

# Execute all body instructions symbolically; cap node count at 240; return `(list env nodes-vec def-m use-m)` or nil.
# local
def xa_be_x64_avx_sym_loop(xs, env, st, def_m, use_m, cnt, lim_r):
    if (xs is None):
        return [env, xa_air_list_to_vec(reverse(head(st))), def_m, use_m]
    elif (head(tail(st)) > 240):
        return None
    else:
        r = xa_be_x64_avx_sym_step(head(xs), env, st, def_m, use_m, cnt, lim_r)
        if (r is None):
            return None
        else:
            return xa_be_x64_avx_sym_loop(tail(xs), nth(0, r), nth(1, r), nth(2, r), nth(3, r), cnt, lim_r)

# Compute 16-bit initial-register dependency bitmask bottom-up for every DAG node `0..n-1`.
# local
def xa_be_x64_avx_reg_masks(nodes, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        sp = al_vec_ref(nodes, i)
        op = head(sp)
        m = (lambda __xar_k: (al_wrap((1 << (nth(1, sp) & 63))) if al_equal(__xar_k, sym("init")) else (0 if al_equal(__xar_k, sym("const")) else (nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc) if al_equal(__xar_k, sym("neg")) or al_equal(__xar_k, sym("not")) or al_equal(__xar_k, sym("shl")) or al_equal(__xar_k, sym("shr")) or al_equal(__xar_k, sym("ror")) else (nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc) | nth(al_wrap((al_wrap((i - 1)) - nth(2, sp))), acc))))))(op)
        return xa_be_x64_avx_reg_masks(nodes, al_wrap((i + 1)), n, cons(m, acc))

# Combine two affine expressions `a` and `b` (`sign = 1` for add, `-1` for sub) if i32-safe and <= 12 terms.
def xa_be_x64_avx_aff_comb(a, b, sign: int):
    if ((a is None) or (b is None)):
        return None
    else:
        ba = nth(0, a)
        bb = nth(0, b)
        if (((sign < 0) and (not (bb is None))) or ((not (ba is None)) and (not (bb is None)))):
            return None
        else:
            pa = nth(1, a)
            na = nth(2, a)
            ia = nth(3, a)
            pb = (nth(1, b) if (sign > 0) else nth(2, b))
            nb = (nth(2, b) if (sign > 0) else nth(1, b))
            ib = (nth(3, b) if (sign > 0) else (0 - nth(3, b)))
            isum = (ia + ib)
            p = xa_append_fast(pa, pb)
            ng = xa_append_fast(na, nb)
            if (al_truthy(xa_be_x64_i32_fits(isum)) and (al_wrap((xa_list_len(p) + xa_list_len(ng))) <= 12)):
                return [(bb if (ba is None) else ba), p, ng, isum]
            else:
                return None

# Compute bottom-up affine expression table `(list base pos neg imm)` (or nil) for every DAG node `0..n-1`.
# local
def xa_be_x64_avx_aff_tbl(nodes, i, n, inv_m, tbl):
    if (i >= n):
        return tbl
    else:
        sp = al_vec_ref(nodes, i)
        op = head(sp)
        v = (lambda __xar_k: ((
            lambda r:
                (
                    [None, [r], None, 0]
                    if (not al_num_eq((inv_m & al_wrap((1 << (r & 63)))), 0))
                    else [r, None, None, 0]
                )
        )(nth(1, sp)) if al_equal(__xar_k, sym("init")) else (([None, None, None, nth(1, sp)] if al_truthy(xa_be_x64_i32_fits(nth(1, sp))) else None) if al_equal(__xar_k, sym("const")) else (xa_be_x64_avx_aff_comb(al_vec_ref(tbl, nth(1, sp)), al_vec_ref(tbl, nth(2, sp)), 1) if al_equal(__xar_k, sym("add")) else (xa_be_x64_avx_aff_comb(al_vec_ref(tbl, nth(1, sp)), al_vec_ref(tbl, nth(2, sp)), -1) if al_equal(__xar_k, sym("sub")) else None)))))(op)
        return xa_be_x64_avx_aff_tbl(nodes, al_wrap((i + 1)), n, inv_m, vec_set(tbl, i, v))

# Peel an associative-commutative reduction spine of `rop` rooted at `nid` down to `(init r)`; returns terms or nil.
# local
def xa_be_x64_avx_peel_red(nid, r, rop, nodes, rmasks, terms):
    sp = al_vec_ref(nodes, nid)
    rbit = al_wrap((1 << (r & 63)))
    if (al_eq(head(sp), sym("init")) and al_num_eq(nth(1, sp), r)):
        return terms
    elif (not al_eq(head(sp), rop)):
        return None
    else:
        a = nth(1, sp)
        b = nth(2, sp)
        ha = al_bool((not al_num_eq((al_vec_ref(rmasks, a) & rbit), 0)))
        hb = al_bool((not al_num_eq((al_vec_ref(rmasks, b) & rbit), 0)))
        if (al_truthy(ha) and (not al_truthy(hb))):
            return xa_be_x64_avx_peel_red(a, r, rop, nodes, rmasks, cons(b, terms))
        elif (al_truthy(hb) and (not al_truthy(ha))):
            return xa_be_x64_avx_peel_red(b, r, rop, nodes, rmasks, cons(a, terms))
        else:
            return None

# Verify no bit in `bad-m` appears in any DAG node id of `nids`.
# local
def xa_be_x64_avx_no_bits_p(nids, rmasks, bad_m):
    if (nids is None):
        return True
    elif (not al_num_eq((al_vec_ref(rmasks, head(nids)) & bad_m), 0)):
        return None
    else:
        return xa_be_x64_avx_no_bits_p(tail(nids), rmasks, bad_m)

# Partition `state-m` into affine IVs `((r . delta-aff) ...)` and associative reductions `((r rop terms) ...)`.
# local
def xa_be_x64_avx_classify_loop(r, state_m, env, nodes, rmasks, affs, ivs, accs, acc_m, u_want):
    if (r >= 16):
        if ((ivs is None) or (accs is None) or (u_want < 1)):
            return None
        else:
            return [reverse(ivs), reverse(accs), acc_m, u_want]
    elif al_num_eq((state_m & al_wrap((1 << (r & 63)))), 0):
        return xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, ivs, accs, acc_m, u_want)
    else:
        nid = al_vec_ref(env, r)
        af = al_vec_ref(affs, nid)
        if ((not (af is None)) and
            al_equal(nth(0, af), r) and
            (pairp(nth(1, af)) or pairp(nth(2, af)) or (not al_num_eq(nth(3, af), 0)))):
            return xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, cons(cons(r, [None, nth(1, af), nth(2, af), nth(3, af)]), ivs), accs, acc_m, u_want)
        else:
            rop = head(al_vec_ref(nodes, nid))
            if (not (al_eq(rop, sym("xor")) or
                al_eq(rop, sym("add")) or
                al_eq(rop, sym("or")) or
                al_eq(rop, sym("and")))):
                return None
            else:
                ts = xa_be_x64_avx_peel_red(nid, r, rop, nodes, rmasks, None)
                nt = (0 if (ts is None) else xa_list_len(ts))
                if ((not (al_num_eq(nt, 1) or al_num_eq(nt, 2) or al_num_eq(nt, 4))) or
                    ((u_want > 0) and (not al_num_eq(nt, u_want)))):
                    return None
                else:
                    return xa_be_x64_avx_classify_loop(al_wrap((r + 1)), state_m, env, nodes, rmasks, affs, ivs, cons([r, rop, ts], accs), (acc_m | al_wrap((1 << (r & 63)))), nt)

# Verify no reduction register in `acc-m` appears inside any reduction term across `accs`.
# local
def xa_be_x64_avx_accs_clean_p(accs, rmasks, acc_m):
    if (accs is None):
        return True
    elif (not al_truthy(xa_be_x64_avx_no_bits_p(nth(2, head(accs)), rmasks, acc_m))):
        return None
    else:
        return xa_be_x64_avx_accs_clean_p(tail(accs), rmasks, acc_m)

# Look up affine delta of IV register `r` in alist `ivs`, or nil.
# local
def xa_be_x64_avx_iv_delta(r, ivs):
    if (ivs is None):
        return None
    elif al_num_eq(head(head(ivs)), r):
        return tail(head(ivs))
    else:
        return xa_be_x64_avx_iv_delta(r, tail(ivs))

# Build a 4-lane `(iv-vec r o0 o1 o2 o3)` tuple from `u` (`1`, `2`, or `4`) affine nodes of IV `r`, or nil.
# local
def xa_be_x64_avx_make_iv_key(ts, u, affs, ivs):
    a0 = al_vec_ref(affs, nth(0, ts))
    r = (None if (a0 is None) else nth(0, a0))
    d = (None if (r is None) else xa_be_x64_avx_iv_delta(r, ivs))
    if (d is None):
        return None
    else:
        o0 = [None, nth(1, a0), nth(2, a0), nth(3, a0)]
        if al_num_eq(u, 1):
            o1 = xa_be_x64_avx_aff_comb(o0, d, 1)
            o2 = xa_be_x64_avx_aff_comb(o1, d, 1)
            o3 = xa_be_x64_avx_aff_comb(o2, d, 1)
            if ((o1 is None) or (o2 is None) or (o3 is None)):
                return None
            else:
                return [r, o0, o1, o2, o3]
        elif al_num_eq(u, 2):
            a1 = al_vec_ref(affs, nth(1, ts))
            if ((a1 is None) or (not al_equal(nth(0, a1), r))):
                return None
            else:
                o1 = [None, nth(1, a1), nth(2, a1), nth(3, a1)]
                o2 = xa_be_x64_avx_aff_comb(o0, d, 1)
                o3 = xa_be_x64_avx_aff_comb(o1, d, 1)
                if ((o2 is None) or (o3 is None)):
                    return None
                else:
                    return [r, o0, o1, o2, o3]
        else:
            a1 = al_vec_ref(affs, nth(1, ts))
            a2 = al_vec_ref(affs, nth(2, ts))
            a3 = al_vec_ref(affs, nth(3, ts))
            if ((a1 is None) or
                (a2 is None) or
                (a3 is None) or
                (not al_equal(nth(0, a1), r)) or
                (not al_equal(nth(0, a2), r)) or
                (not al_equal(nth(0, a3), r))):
                return None
            else:
                return [
                    r,
                    o0,
                    [None, nth(1, a1), nth(2, a1), nth(3, a1)],
                    [None, nth(1, a2), nth(2, a2), nth(3, a2)],
                    [None, nth(1, a3), nth(2, a3), nth(3, a3)]
                ]

# True when all `u` nodes in `ts` share the same DAG op (and same shift/rot immediate for shifts).
# local
def xa_be_x64_avx_same_op_p(ts, op, imm, nodes):
    if (ts is None):
        return True
    else:
        sp = al_vec_ref(nodes, head(ts))
        if (al_eq(head(sp), op) and ((imm is None) or al_equal(nth(2, sp), imm))):
            return xa_be_x64_avx_same_op_p(tail(ts), op, imm, nodes)
        else:
            return None

# Extract aligned `(lhs-tuple . rhs-tuple)` child operand tuples from binary nodes `ts`, swapping commutative pairs
# to match lane 0's operand op tags.
# local
def xa_be_x64_avx_bin_children(ts, comm_p, nodes):
    sp0 = al_vec_ref(nodes, head(ts))
    a0 = nth(1, sp0)
    b0 = nth(2, sp0)
    op_a0 = head(al_vec_ref(nodes, a0))
    op_b0 = head(al_vec_ref(nodes, b0))
    return xa_be_x64_avx_bin_ch_loop(tail(ts), comm_p, op_a0, op_b0, nodes, [a0], [b0])

# Align child operands across `ts`, swapping commutative pairs whose operand op tags match `(op-b0, op-a0)`.
# local
def xa_be_x64_avx_bin_ch_loop(ts, comm_p, op_a0, op_b0, nodes, as_, bs):
    if (ts is None):
        return cons(reverse(as_), reverse(bs))
    else:
        sp = al_vec_ref(nodes, head(ts))
        a = nth(1, sp)
        b = nth(2, sp)
        swap = (
            (
                al_bool((not al_eq(head(al_vec_ref(nodes, a)), op_a0))) and
                (al_eq(head(al_vec_ref(nodes, b)), op_a0) and al_eq(head(al_vec_ref(nodes, a)), op_b0))
            )
            if al_truthy(comm_p)
            else None
        )
        return xa_be_x64_avx_bin_ch_loop(tail(ts), comm_p, op_a0, op_b0, nodes, cons((b if al_truthy(swap) else a), as_), cons((a if al_truthy(swap) else b), bs))

# True when every node id in `ts` equals `id0`.
# local
def xa_be_x64_avx_all_eq_p(ts, id0):
    if (ts is None):
        return True
    elif al_num_eq(head(ts), id0):
        return xa_be_x64_avx_all_eq_p(tail(ts), id0)
    else:
        return None

# Deduplicate `key` in `key-m` / `items-rev`: returns `(idx . (new-m . new-rev))`.
# local
def xa_be_x64_avx_dedup_item(key, key_m, items_rev):
    hit = key_m.get(key)
    if (not (hit is None)):
        return cons(hit, cons(key_m, items_rev))
    else:
        idx = al_len(key_m)
        return cons(idx, cons(map_put(key_m, key, idx), cons(key, items_rev)))

# Iterative tail-recursive worklist unifier turning `u`-lane tuples into a shared 4-lane template DAG.
# Stack items are either `(cons 'visit ts)` or `(cons 'build (list ts kind op imm c1 c2))`.
# local
def xa_be_x64_avx_unify_wl(stk, memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m):
    if (xa_list_len(tdag_rev) > 96):
        return None
    elif (stk is None):
        return [xa_air_list_to_vec(reverse(tdag_rev)), reverse(iv_rev), reverse(ic_rev), memo]
    else:
        top = head(stk)
        rest = tail(stk)
        if al_eq(head(top), sym("build")):
            b = tail(top)
            ts = nth(0, b)
            kind = nth(1, b)
            op = nth(2, b)
            imm = nth(3, b)
            tid = xa_list_len(tdag_rev)
            tnode = ([sym("un"), op, memo.get(nth(4, b))] if al_eq(kind, sym("un")) else ([sym("sh"), op, memo.get(nth(4, b)), imm] if al_eq(kind, sym("sh")) else (lambda la, lb: [sym("bin"), op, la, lb])(memo.get(nth(4, b)), memo.get(nth(5, b)))))
            if (ts in memo):
                return xa_be_x64_avx_unify_wl(rest, memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
            else:
                return xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
        else:
            ts = tail(top)
            if (ts in memo):
                return xa_be_x64_avx_unify_wl(rest, memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
            else:
                id0 = head(ts)
                sp0 = al_vec_ref(nodes, id0)
                op0 = head(sp0)
                tid = xa_list_len(tdag_rev)
                inv_leaf = (
                    (
                        al_bool(al_num_eq((al_vec_ref(rmasks, id0) & state_m), 0)) and
                        (al_eq(op0, sym("init")) or al_eq(op0, sym("const")))
                    )
                    if al_truthy(xa_be_x64_avx_all_eq_p(tail(ts), id0))
                    else None
                )
                ik = (None if al_truthy(inv_leaf) else xa_be_x64_avx_make_iv_key(ts, u, affs, ivs))
                if al_truthy(inv_leaf):
                    ckey = (cons(sym("reg"), nth(1, sp0)) if al_eq(op0, sym("init")) else cons(sym("imm"), nth(1, sp0)))
                    dd = xa_be_x64_avx_dedup_item(ckey, ic_m, ic_rev)
                    tnode = [sym("inv"), head(dd)]
                    return xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), iv_m, iv_rev, head(tail(dd)), tail(tail(dd)), u, nodes, rmasks, affs, ivs, state_m)
                elif (not (ik is None)):
                    dd = xa_be_x64_avx_dedup_item(ik, iv_m, iv_rev)
                    tnode = [sym("iv"), head(dd)]
                    return xa_be_x64_avx_unify_wl(rest, map_put(memo, ts, tid), cons(tnode, tdag_rev), head(tail(dd)), tail(tail(dd)), ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                elif ((al_eq(op0, sym("neg")) or al_eq(op0, sym("not"))) and
                    al_truthy(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes))):
                    c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None)
                    return xa_be_x64_avx_unify_wl(cons(cons(sym("visit"), c1), cons(cons(sym("build"), [ts, sym("un"), op0, None, c1, None]), rest)), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                elif ((al_eq(op0, sym("shl")) or al_eq(op0, sym("shr")) or al_eq(op0, sym("ror"))) and
                    al_truthy(xa_be_x64_avx_same_op_p(tail(ts), op0, nth(2, sp0), nodes))):
                    c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None)
                    return xa_be_x64_avx_unify_wl(cons(
                        cons(sym("visit"), c1),
                        cons(cons(sym("build"), [ts, sym("sh"), op0, nth(2, sp0), c1, None]), rest)
                    ), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                elif ((al_eq(op0, sym("add")) or
                        al_eq(op0, sym("sub")) or
                        al_eq(op0, sym("xor")) or
                        al_eq(op0, sym("or")) or
                        al_eq(op0, sym("and")) or
                        al_eq(op0, sym("mul"))) and
                    al_truthy(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes))):
                    comm = al_bool((not al_eq(op0, sym("sub"))))
                    ch = xa_be_x64_avx_bin_children(ts, comm, nodes)
                    return xa_be_x64_avx_unify_wl(cons(
                        cons(sym("visit"), head(ch)),
                        cons(
                            cons(sym("visit"), tail(ch)),
                            cons(cons(sym("build"), [ts, sym("bin"), op0, None, head(ch), tail(ch)]), rest)
                        )
                    ), memo, tdag_rev, iv_m, iv_rev, ic_m, ic_rev, u, nodes, rmasks, affs, ivs, state_m)
                else:
                    return None

# Extract operand `idx` from every DAG node in `ts`.
# local
def xa_be_x64_avx_nth_child(ts, idx, nodes, acc):
    if (ts is None):
        return reverse(acc)
    else:
        return xa_be_x64_avx_nth_child(tail(ts), idx, nodes, cons(nth(idx, al_vec_ref(nodes, head(ts))), acc))

# True when every IV register in `ivs` appears as the base of at least one `iv-vec` in `iv-vecs`.
# local
def xa_be_x64_avx_all_ivs_used_p(ivs, iv_vecs):
    if (ivs is None):
        return True
    elif al_truthy(xa_be_x64_avx_iv_in_vecs_p(head(head(ivs)), iv_vecs)):
        return xa_be_x64_avx_all_ivs_used_p(tail(ivs), iv_vecs)
    else:
        return None

# True when GPR `r` appears as the base of any entry in `iv-vecs`.
# local
def xa_be_x64_avx_iv_in_vecs_p(r, iv_vecs):
    if (iv_vecs is None):
        return None
    elif al_num_eq(nth(0, head(iv_vecs)), r):
        return True
    else:
        return xa_be_x64_avx_iv_in_vecs_p(r, tail(iv_vecs))

# Collect initial worklist `(visit ts)` for all reduction accumulators.
# local
def xa_be_x64_avx_init_wl(accs, acc):
    if (accs is None):
        return reverse(acc)
    else:
        return xa_be_x64_avx_init_wl(tail(accs), cons(cons(sym("visit"), nth(2, head(accs))), acc))

# Map each accumulator `(r rop ts)` to `(list r rop (get memo ts))`.
# local
def xa_be_x64_avx_acc_roots(accs, memo, acc):
    if (accs is None):
        return reverse(acc)
    else:
        a = head(accs)
        return xa_be_x64_avx_acc_roots(tail(accs), memo, cons([nth(0, a), nth(1, a), memo.get(nth(2, a))], acc))

# Allocate a `vec` of length `n` filled with `v` (Stage-0 safe).
# local
def xa_be_x64_avx_mkvec(n: int, v, acc):
    if (n <= 0):
        return xa_air_list_to_vec(acc)
    else:
        return xa_be_x64_avx_mkvec(al_wrap((n - 1)), v, cons(v, acc))

# Analyze candidate counted loop `(latch, exit-live)` into a SIMD vectorization plan, or nil if ineligible.
# Returns `(list tdag iv-vecs inv-consts acc-roots ivs u def-m use-m)`.
def xa_be_x64_avx_analyze(latch, exit_live):
    kind = nth(0, latch)
    cnt = nth(1, latch)
    lim_r = (nth(3, latch) if al_eq(kind, sym("jl-r")) else None)
    copy_r = nth(5, latch)
    body = nth(4, latch)
    init = xa_be_x64_avx_init_sym(0, None, None, {})
    sym_2 = xa_be_x64_avx_sym_loop(body, nth(0, init), nth(1, init), 0, 0, cnt, lim_r)
    if (sym_2 is None):
        return None
    else:
        env = nth(0, sym_2)
        nodes = nth(1, sym_2)
        def_m = nth(2, sym_2)
        use_m = nth(3, sym_2)
        c_bit = (al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0)
        c_bad = (al_bool((copy_r >= 0)) and al_bool((not al_num_eq((use_m & c_bit), 0))))
        lm_r = (tail(nth(3, latch)) if al_eq(kind, sym("jl-m")) else -1)
        lm_bad = (
            al_bool((lm_r >= 0)) and
            al_bool((not al_num_eq((((def_m | use_m) | (exit_live & 65535)) & al_wrap((1 << (lm_r & 63)))), 0)))
        )
        eff_exit = ((exit_live & 65535) & (65535 ^ c_bit))
        state_m = (def_m & (use_m | eff_exit))
        inv_m = (use_m & (65535 ^ def_m))
        nn = al_len(nodes)
        if (al_truthy(c_bad) or al_truthy(lm_bad) or al_num_eq(state_m, 0) or (nn < 17)):
            return None
        else:
            rmasks = xa_be_x64_avx_reg_masks(nodes, 0, nn, None)
            affs = xa_be_x64_avx_aff_tbl(nodes, 0, nn, inv_m, xa_be_x64_avx_mkvec(nn, None, None))
            cls = xa_be_x64_avx_classify_loop(0, state_m, env, nodes, rmasks, affs, None, None, 0, 0)
            if ((cls is None) or (not al_truthy(xa_be_x64_avx_accs_clean_p(nth(1, cls), rmasks, nth(2, cls))))):
                return None
            else:
                ivs = nth(0, cls)
                accs = nth(1, cls)
                u = nth(3, cls)
                uni = xa_be_x64_avx_unify_wl(xa_be_x64_avx_init_wl(accs, None), {}, None, {}, None, {}, None, u, nodes, rmasks, affs, ivs, state_m)
                if ((uni is None) or (not al_truthy(xa_be_x64_avx_all_ivs_used_p(ivs, nth(1, uni))))):
                    return None
                else:
                    tdag = nth(0, uni)
                    iv_vecs = nth(1, uni)
                    inv_consts = nth(2, uni)
                    acc_roots = xa_be_x64_avx_acc_roots(accs, nth(3, uni), None)
                    if (al_len(tdag) < 2):
                        return None
                    else:
                        return [tdag, iv_vecs, inv_consts, acc_roots, ivs, u, def_m, use_m]

# Count how many branches or label references (`5/6/7/8/9/15/16/47`) in `ir` target label `lh`.
def xa_be_x64_lf_count_refs(ir, lh, n: int) -> int:
    if (ir is None):
        return n
    else:
        ins = head(ir)
        op = head(ins)
        hit = (al_equal(nth(2, ins), lh) if (al_num_eq(op, 5) or al_num_eq(op, 6) or al_num_eq(op, 15) or al_num_eq(op, 16)) else (al_equal(nth(1, ins), lh) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9) or al_num_eq(op, 47)) else None))
        return xa_be_x64_lf_count_refs(tail(ir), lh, (al_wrap((n + 1)) if al_truthy(hit) else n))

# True when reversed prefix `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` via `(1 idx-r cnt) (36 idx-r 3)`.
# local
def xa_be_x64_lf_pre_idx_ok_p(acc, cnt, idx_r):
    if (acc is None):
        return None
    else:
        ins = head(acc)
        op = head(ins)
        if (al_num_eq(op, 51) or
            al_num_eq(op, 191) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 10) or
            al_num_eq(op, 22) or
            al_num_eq(op, 28) or
            al_num_eq(op, 263) or
            ((al_num_eq(op, 1) or al_num_eq(op, 4)) and
                (not al_num_eq(nth(1, ins), idx_r)) and
                (not al_num_eq(nth(1, ins), cnt)))):
            return xa_be_x64_lf_pre_idx_ok_p(tail(acc), cnt, idx_r)
        elif (al_num_eq(op, 36) and
            al_num_eq(nth(1, ins), idx_r) and
            al_num_eq(nth(2, ins), 3) and
            pairp(tail(acc))):
            p = head(tail(acc))
            return (
                al_bool(al_num_eq(head(p), 1)) and
                (al_bool(al_num_eq(nth(1, p), idx_r)) and al_bool(al_num_eq(nth(2, p), cnt)))
            )
        else:
            return None

# Return `(cons read-mask write-mask)` for pure 64-bit register ALU instructions (forbidding rsp/rbp writes), else nil.
# local
def xa_be_x64_lf_alu_rw(ins):
    op = head(ins)
    if al_num_eq(op, 1):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(s, 4) or al_num_eq(s, 5)):
            return None
        else:
            return cons(al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))))
    elif al_num_eq(op, 4):
        d = nth(1, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return None
        else:
            return cons(0, al_wrap((1 << (d & 63))))
    elif (al_num_eq(op, 11) or
        al_num_eq(op, 12) or
        al_num_eq(op, 34) or
        al_num_eq(op, 35) or
        al_num_eq(op, 36) or
        al_num_eq(op, 183)):
        d = nth(1, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return None
        else:
            return cons(al_wrap((1 << (d & 63))), al_wrap((1 << (d & 63))))
    elif al_num_eq(op, 14):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(s, 4) or al_num_eq(s, 5)):
            return None
        else:
            return cons(al_wrap((1 << (s & 63))), al_wrap((1 << (d & 63))))
    elif (al_num_eq(op, 23) or
        al_num_eq(op, 24) or
        al_num_eq(op, 25) or
        al_num_eq(op, 26) or
        al_num_eq(op, 27) or
        al_num_eq(op, 37)):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(s, 4) or al_num_eq(s, 5)):
            return None
        else:
            return cons((al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))), al_wrap((1 << (d & 63))))
    elif al_num_eq(op, 148):
        d = nth(1, ins)
        b = nth(2, ins)
        x = nth(3, ins)
        if (al_num_eq(d, 4) or
            al_num_eq(d, 5) or
            al_num_eq(b, 4) or
            al_num_eq(b, 5) or
            al_num_eq(x, 4) or
            al_num_eq(x, 5)):
            return None
        else:
            return cons((al_wrap((1 << (b & 63))) | al_wrap((1 << (x & 63)))), al_wrap((1 << (d & 63))))
    elif al_num_eq(op, 163):
        d = nth(1, ins)
        s = nth(2, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(s, 4) or al_num_eq(s, 5)):
            return None
        else:
            return cons(
                (0 if al_num_eq(d, s) else (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))),
                al_wrap((1 << (d & 63)))
            )
    else:
        return None

# Compute `(list live-in-mask read-mask write-mask)` for a pure-ALU sequence `xs`, or nil if any op is non-ALU.
# local
def xa_be_x64_lf_seq_rw(xs, lin, rm, wm):
    if (xs is None):
        return [lin, rm, wm]
    else:
        rw = xa_be_x64_lf_alu_rw(head(xs))
        if (rw is None):
            return None
        else:
            r = head(rw)
            w = tail(rw)
            return xa_be_x64_lf_seq_rw(tail(xs), (lin | (r & (wm ^ -1))), (rm | r), (wm | w))

# Sink flag-free `lea d, [cnt + k]` past non-`lea` pure-ALU ops that neither read/write `d` nor write `cnt`.
# local
def xa_be_x64_lf_sink1(ins, xs, cnt, moved, acc):
    d = nth(1, ins)
    dm = al_wrap((1 << (d & 63)))
    dwm = (dm | al_wrap((1 << (cnt & 63))))
    if (xs is None):
        return cons(moved, reverse(cons(ins, acc)))
    else:
        nxt = head(xs)
        rw = (None if al_num_eq(head(nxt), 14) else xa_be_x64_lf_alu_rw(nxt))
        if ((not (rw is None)) and al_num_eq((head(rw) & dm), 0) and al_num_eq((tail(rw) & dwm), 0)):
            return xa_be_x64_lf_sink1(ins, tail(xs), cnt, True, cons(nxt, acc))
        else:
            return cons(moved, xa_rev_prepend(cons(ins, acc), xs))

# Re-pair scheduler-hoisted `lea d, [cnt + 64/128/192/256]` or `add cnt, 32/256` with adjacent `sar`/`187`/latch ops.
# local
def xa_be_x64_lf_norm_leas(xs, cnt, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        hoist_p = al_or(
            (
                (
                    (
                        lambda d, k:
                            (
                                (al_bool(al_num_eq(d, cnt)) and (al_bool(al_num_eq(k, 256)) or al_bool(al_num_eq(k, 32)))) or
                                (
                                    al_bool((not al_num_eq(d, cnt))) and
                                    (al_bool(al_num_eq(k, 64)) or (al_bool(al_num_eq(k, 128)) or al_bool(al_num_eq(k, 192))))
                                )
                            )
                    )(nth(1, ins), nth(3, ins))
                    if al_num_eq(nth(2, ins), cnt)
                    else None
                )
                if al_num_eq(op, 14)
                else None
            ),
            lambda: (
                al_bool(al_num_eq(op, 11)) and
                (
                    al_bool(al_num_eq(nth(1, ins), cnt)) and
                    (
                        numberp(nth(2, ins)) and
                        (al_bool(al_num_eq(nth(2, ins), 256)) or al_bool(al_num_eq(nth(2, ins), 32)))
                    )
                )
            )
        )
        if al_truthy(hoist_p):
            sr = xa_be_x64_lf_sink1(ins, r1, cnt, None, None)
            if al_truthy(head(sr)):
                return xa_be_x64_lf_norm_leas(tail(sr), cnt, acc)
            else:
                return xa_be_x64_lf_norm_leas(r1, cnt, cons(ins, acc))
        else:
            return xa_be_x64_lf_norm_leas(r1, cnt, cons(ins, acc))

# Match a 4-lane load-fold latch at the tail of `orig-rev`: `(step) [untag] (cmp cnt lim) (5/6 "l" lh)`.
# local
def xa_be_x64_lf_match_latch(orig_rev, acc):
    jcc = head(orig_rev)
    r0 = tail(orig_rev)
    if ((r0 is None) or
        (not ((al_num_eq(head(jcc), 5) or al_num_eq(head(jcc), 6)) and al_equal(nth(1, jcc), "l")))):
        return None
    else:
        cmp = head(r0)
        cop = head(cmp)
        r1_raw = tail(r0)
        cm = ([sym("jl-r"), nth(1, cmp), nth(2, cmp)] if (al_num_eq(cop, 22) and
            (not al_num_eq(nth(1, cmp), nth(2, cmp))) and
            (not al_num_eq(nth(1, cmp), 4)) and
            (not al_num_eq(nth(1, cmp), 5)) and
            (not al_num_eq(nth(2, cmp), 4)) and
            (not al_num_eq(nth(2, cmp), 5))) else ([sym("jl-i"), nth(1, cmp), nth(2, cmp)] if (al_num_eq(cop, 10) and (not al_num_eq(nth(1, cmp), 4)) and (not al_num_eq(nth(1, cmp), 5))) else None))
        if ((cm is None) or (r1_raw is None)):
            return None
        else:
            kind = nth(0, cm)
            cnt = nth(1, cm)
            lim = nth(2, cm)
            r1 = reverse(xa_be_x64_lf_norm_leas(reverse(r1_raw), cnt, None))
            i0 = head(r1)
            has_u = (
                (
                    (
                        (
                            lambda p:
                                (
                                    al_bool(al_num_eq(head(p), 1)) and
                                    (
                                        al_bool(al_num_eq(nth(1, p), nth(1, i0))) and
                                        (
                                            al_bool(al_num_eq(nth(2, p), cnt)) and
                                            (
                                                al_bool((not al_num_eq(nth(1, i0), cnt))) and
                                                (al_bool((not al_num_eq(nth(1, i0), 4))) and al_bool((not al_num_eq(nth(1, i0), 5))))
                                            )
                                        )
                                    )
                                )
                        )(head(tail(r1)))
                        if pairp(tail(r1))
                        else None
                    )
                    if al_num_eq(nth(2, i0), 3)
                    else None
                )
                if al_num_eq(head(i0), 36)
                else None
            )
            idx_r = (nth(1, i0) if al_truthy(has_u) else -1)
            r2 = (tail(tail(r1)) if al_truthy(has_u) else r1)
            if ((r2 is None) or
                (al_truthy(has_u) and (not al_truthy(xa_be_x64_lf_pre_idx_ok_p(acc, cnt, idx_r))))):
                return None
            else:
                st = head(r2)
                sop = head(st)
                step = (nth(3, st) if (al_num_eq(sop, 14) and al_num_eq(nth(1, st), cnt) and al_num_eq(nth(2, st), cnt)) else (nth(2, st) if (al_num_eq(sop, 11) and al_num_eq(nth(1, st), cnt)) else 0))
                if (al_num_eq(step, 256) or ((not al_truthy(has_u)) and al_num_eq(step, 32))):
                    return [kind, cnt, lim, idx_r, step, reverse(tail(r2))]
                else:
                    return None

# Match the header load of lane `j` (`0..3`) at the front of `xs`, returning `(list dst base disp ix rest)` or nil.
# local
def xa_be_x64_lf_lane_hdr(xs, j: int, step: int, cnt, idx_r):
    if (pairp(xs) and (al_num_eq(head(head(xs)), 51) or al_num_eq(head(head(xs)), 191))):
        return xa_be_x64_lf_lane_hdr(tail(xs), j, step, cnt, idx_r)
    elif al_num_eq(step, 32):
        if (xs is None):
            return None
        else:
            i0 = head(xs)
            if (al_num_eq(head(i0), 187) and al_num_eq(nth(3, i0), cnt)):
                return [nth(1, i0), nth(2, i0), al_wrap((xa_be_x64_avx_imm4(i0) - al_wrap((8 * j)))), -1, tail(xs)]
            else:
                return None
    elif (al_num_eq(j, 0) and (idx_r >= 0)):
        if (xs is None):
            return None
        else:
            i0 = head(xs)
            if (al_num_eq(head(i0), 187) and al_num_eq(nth(3, i0), idx_r)):
                return [nth(1, i0), nth(2, i0), xa_be_x64_avx_imm4(i0), idx_r, tail(xs)]
            else:
                return None
    elif ((xs is None) or (tail(xs) is None) or (tail(tail(xs)) is None)):
        return None
    else:
        i0 = head(xs)
        i1 = head(tail(xs))
        i2 = nth(2, xs)
        o0 = head(i0)
        ix = ((nth(1, i0) if (al_num_eq(o0, 1) and al_num_eq(nth(2, i0), cnt)) else -1) if al_num_eq(j, 0) else (nth(1, i0) if (al_num_eq(o0, 14) and al_num_eq(nth(2, i0), cnt) and al_num_eq(nth(3, i0), al_wrap((64 * j)))) else -1))
        if ((ix >= 0) and
            (not al_num_eq(ix, 4)) and
            (not al_num_eq(ix, 5)) and
            (not al_num_eq(ix, cnt)) and
            al_num_eq(head(i1), 36) and
            al_num_eq(nth(1, i1), ix) and
            al_num_eq(nth(2, i1), 3) and
            al_num_eq(head(i2), 187) and
            al_num_eq(nth(3, i2), ix)):
            return [nth(1, i2), nth(2, i2), xa_be_x64_avx_imm4(i2), ix, tail(tail(tail(xs)))]
        else:
            return None

# Return explicit 5th-operand displacement of `(187 dst base idx [disp])` (0 when omitted).
# local
def xa_be_x64_avx_imm4(ins):
    if pairp(tail(tail(tail(tail(ins))))):
        return nth(4, ins)
    else:
        return 0

# Scan forward in `xs` collecting one lane's instructions until the next lane header `j+1` (or end when `j=3`).
# local
def xa_be_x64_lf_take_lane(xs, j: int, step: int, cnt, idx_r, acc):
    if (xs is None):
        if al_num_eq(j, 3):
            return cons(reverse(acc), None)
        else:
            return None
    elif ((j < 3) and (not (xa_be_x64_lf_lane_hdr(xs, al_wrap((j + 1)), step, cnt, idx_r) is None))):
        return cons(reverse(acc), xs)
    elif (xa_be_x64_lf_alu_rw(head(xs)) is None):
        return None
    else:
        return xa_be_x64_lf_take_lane(tail(xs), j, step, cnt, idx_r, cons(head(xs), acc))

# Split a 4-lane contiguous u64 load loop body into `(list dst base disp idx-mask lane0)` when all 4 lanes match.
# local
def xa_be_x64_lf_split_lanes(body, step: int, cnt, idx_r):
    h0 = xa_be_x64_lf_lane_hdr(body, 0, step, cnt, idx_r)
    if (h0 is None):
        return None
    else:
        dst = nth(0, h0)
        base = nth(1, h0)
        disp = nth(2, h0)
        ix0 = nth(3, h0)
        t0 = xa_be_x64_lf_take_lane(nth(4, h0), 0, step, cnt, idx_r, None)
        if ((t0 is None) or
            al_num_eq(base, 4) or
            al_num_eq(base, 5) or
            al_num_eq(base, cnt) or
            al_num_eq(dst, 4) or
            al_num_eq(dst, 5) or
            al_num_eq(dst, base) or
            al_num_eq(dst, cnt) or
            (not al_truthy(xa_be_x64_i32_fits(disp)))):
            return None
        else:
            l0 = head(t0)
            h1 = xa_be_x64_lf_lane_hdr(tail(t0), 1, step, cnt, idx_r)
            t1 = (None if (h1 is None) else xa_be_x64_lf_take_lane(nth(4, h1), 1, step, cnt, idx_r, None))
            h2 = (None if (t1 is None) else xa_be_x64_lf_lane_hdr(tail(t1), 2, step, cnt, idx_r))
            t2 = (None if (h2 is None) else xa_be_x64_lf_take_lane(nth(4, h2), 2, step, cnt, idx_r, None))
            h3 = (None if (t2 is None) else xa_be_x64_lf_lane_hdr(tail(t2), 3, step, cnt, idx_r))
            t3 = (None if (h3 is None) else xa_be_x64_lf_take_lane(nth(4, h3), 3, step, cnt, idx_r, None))
            if ((t3 is None) or
                (not (tail(t3) is None)) or
                (not (al_num_eq(nth(0, h1), dst) and al_num_eq(nth(1, h1), base) and al_num_eq(nth(2, h1), disp))) or
                (not (al_num_eq(nth(0, h2), dst) and al_num_eq(nth(1, h2), base) and al_num_eq(nth(2, h2), disp))) or
                (not (al_num_eq(nth(0, h3), dst) and al_num_eq(nth(1, h3), base) and al_num_eq(nth(2, h3), disp))) or
                (not (al_equal(l0, head(t1)) and al_equal(l0, head(t2)) and al_equal(l0, head(t3))))):
                return None
            else:
                ixm = ((al_wrap((1 << (ix0 & 63))) if (ix0 >= 0) else 0) | ((al_wrap((1 << (nth(3, h1) & 63))) if (nth(3, h1) >= 0) else 0) | ((al_wrap((1 << (nth(3, h2) & 63))) if (nth(3, h2) >= 0) else 0) | (al_wrap((1 << (nth(3, h3) & 63))) if (nth(3, h3) >= 0) else 0))))
                return [dst, base, disp, ixm, l0]

# Intern invariant `(tag . val)` into `inv-m`/`inv-rev` and append `('inv idx)` to reversed `nodes`.
# local
def xa_be_x64_lf_inv(ck, nodes, nn, inv_m, inv_rev):
    hit = inv_m.get(ck)
    if (not (hit is None)):
        return [tail(hit), nodes, nn, inv_m, inv_rev]
    else:
        idx = al_len(inv_m)
        return [
            nn,
            cons([sym("inv"), idx], nodes),
            al_wrap((nn + 1)),
            map_put(inv_m, ck, cons(idx, nn)),
            cons(ck, inv_rev)
        ]

# Resolve source register `r` in `prep` DAG: either already computed in `env` or strictly loop-invariant (`not in lane-wmask`).
# local
def xa_be_x64_lf_src(r, env, lane_wmask, nodes, nn, inv_m, inv_rev):
    if (r in env):
        return [env.get(r), nodes, nn, inv_m, inv_rev]
    elif ((not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        al_num_eq((lane_wmask & al_wrap((1 << (r & 63)))), 0)):
        return xa_be_x64_lf_inv(cons(sym("reg"), r), nodes, nn, inv_m, inv_rev)
    else:
        return None

# Build the longest pure-ALU `prep` DAG prefix of `lane`, stopping at the first loop-carried `fold` instruction.
# local
def xa_be_x64_lf_build_prep(xs, lane_wmask, env, nodes, nn, inv_m, inv_rev, pwm, has_mul):
    if (xs is None):
        return [None, env, nodes, inv_rev, pwm, has_mul]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_num_eq(op, 1):
            sr = xa_be_x64_lf_src(nth(2, ins), env, lane_wmask, nodes, nn, inv_m, inv_rev)
            if (sr is None):
                return [xs, env, nodes, inv_rev, pwm, has_mul]
            else:
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, sr)), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
        elif al_num_eq(op, 4):
            k = nth(2, ins)
            if (not (numberp(k) and (not f64p(k)))):
                return [xs, env, nodes, inv_rev, pwm, has_mul]
            else:
                ir = xa_be_x64_lf_inv(cons(sym("imm"), k), nodes, nn, inv_m, inv_rev)
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, ir)), nth(1, ir), nth(2, ir), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
        elif (al_num_eq(op, 163) and al_num_eq(nth(1, ins), nth(2, ins))):
            ir = xa_be_x64_lf_inv(cons(sym("imm"), 0), nodes, nn, inv_m, inv_rev)
            return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, nth(1, ins), nth(0, ir)), nth(1, ir), nth(2, ir), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (nth(1, ins) & 63)))), has_mul)
        elif (al_num_eq(op, 11) or al_num_eq(op, 12) or al_num_eq(op, 14)):
            d = nth(1, ins)
            s = (nth(2, ins) if al_num_eq(op, 14) else d)
            k = (nth(3, ins) if al_num_eq(op, 14) else nth(2, ins))
            sr = (
                xa_be_x64_lf_src(s, env, lane_wmask, nodes, nn, inv_m, inv_rev)
                if (numberp(k) and (not f64p(k)))
                else None
            )
            if (sr is None):
                return [xs, env, nodes, inv_rev, pwm, has_mul]
            elif al_num_eq(k, 0):
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(0, sr)), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (d & 63)))), has_mul)
            else:
                ir = xa_be_x64_lf_inv(cons(sym("imm"), k), nth(1, sr), nth(2, sr), nth(3, sr), nth(4, sr))
                bop = (sym("sub") if al_num_eq(op, 12) else sym("add"))
                nd = [sym("bin"), bop, nth(0, sr), nth(0, ir)]
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, ir)), cons(nd, nth(1, ir)), al_wrap((nth(2, ir) + 1)), nth(3, ir), nth(4, ir), (pwm | al_wrap((1 << (d & 63)))), has_mul)
        elif (al_num_eq(op, 34) or al_num_eq(op, 35) or al_num_eq(op, 183)):
            d = nth(1, ins)
            k = nth(2, ins)
            sr = (
                xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev)
                if ((k >= 1) and (k <= 63))
                else None
            )
            if (sr is None):
                return [xs, env, nodes, inv_rev, pwm, has_mul]
            else:
                nd = [
                    sym("sh"),
                    (lambda __xar_k: (sym("shl") if al_equal(__xar_k, 34) else (sym("shr") if al_equal(__xar_k, 35) else sym("ror"))))(op),
                    nth(0, sr),
                    k
                ]
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, sr)), cons(nd, nth(1, sr)), al_wrap((nth(2, sr) + 1)), nth(3, sr), nth(4, sr), (pwm | al_wrap((1 << (d & 63)))), has_mul)
        elif (al_num_eq(op, 23) or
            al_num_eq(op, 24) or
            al_num_eq(op, 25) or
            al_num_eq(op, 26) or
            al_num_eq(op, 27) or
            al_num_eq(op, 37)):
            d = nth(1, ins)
            s = nth(2, ins)
            sa = xa_be_x64_lf_src(d, env, lane_wmask, nodes, nn, inv_m, inv_rev)
            sb = (
                None
                if (sa is None)
                else xa_be_x64_lf_src(s, env, lane_wmask, nth(1, sa), nth(2, sa), nth(3, sa), nth(4, sa))
            )
            if (sb is None):
                return [xs, env, nodes, inv_rev, pwm, has_mul]
            else:
                nd = [
                    sym("bin"),
                    (lambda __xar_k: (sym("add") if al_equal(__xar_k, 23) else (sym("sub") if al_equal(__xar_k, 24) else (sym("or") if al_equal(__xar_k, 25) else (sym("and") if al_equal(__xar_k, 26) else (sym("xor") if al_equal(__xar_k, 27) else sym("mul")))))))(op),
                    nth(0, sa),
                    nth(0, sb)
                ]
                return xa_be_x64_lf_build_prep(r1, lane_wmask, map_put(env, d, nth(2, sb)), cons(nd, nth(1, sb)), al_wrap((nth(2, sb) + 1)), nth(3, sb), nth(4, sb), (pwm | al_wrap((1 << (d & 63)))), (has_mul if al_truthy(has_mul) else al_bool(al_num_eq(op, 37))))
        else:
            return [xs, env, nodes, inv_rev, pwm, has_mul]

# Return the sole bit index (`0..15`) when 16-bit mask `m` is a power of two, else `-1`.
# local
def xa_be_x64_lf_single_bit(m: int, i: int) -> int:
    if ((m <= 0) or (not al_num_eq((m & al_wrap((m - 1))), 0))):
        return -1
    elif (not al_num_eq((m & al_wrap((1 << (i & 63)))), 0)):
        return i
    else:
        return xa_be_x64_lf_single_bit(m, al_wrap((i + 1)))

# Analyze a single-block counted loop for 4-lane AVX2 u64 load-prep + serial scalar fold; returns plan list or nil.
def xa_be_x64_lf_analyze(orig_rev, acc, entry_live, exit_live, ref_cnt: int):
    if ((not al_num_eq(ref_cnt, 1)) or
        (not al_num_eq((entry_live & 65536), 0)) or
        (not al_num_eq((exit_live & 65536), 0))):
        return None
    else:
        lm = xa_be_x64_lf_match_latch(orig_rev, acc)
        if (lm is None):
            return None
        else:
            kind = nth(0, lm)
            cnt = nth(1, lm)
            lim = nth(2, lm)
            idx_r = nth(3, lm)
            step = nth(4, lm)
            sp = xa_be_x64_lf_split_lanes(nth(5, lm), step, cnt, idx_r)
            if (sp is None):
                return None
            else:
                dst = nth(0, sp)
                base = nth(1, sp)
                disp = nth(2, sp)
                ixm = nth(3, sp)
                lane0 = nth(4, sp)
                lrw = xa_be_x64_lf_seq_rw(lane0, 0, 0, 0)
                if (lrw is None):
                    return None
                else:
                    lane_wm = (nth(2, lrw) | (ixm | al_wrap((1 << (dst & 63)))))
                    lim_m = (al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0)
                    fix_m = (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | lim_m))
                    if (not al_num_eq((lane_wm & fix_m), 0)):
                        return None
                    else:
                        non_inv_wm = (lane_wm | (al_wrap((1 << (cnt & 63))) | (al_wrap((1 << (idx_r & 63))) if (idx_r >= 0) else 0)))
                        pr = xa_be_x64_lf_build_prep(lane0, non_inv_wm, map_put({}, dst, 0), [[sym("ld")]], 1, {}, None, (ixm | al_wrap((1 << (dst & 63)))), None)
                        fold = nth(0, pr)
                        env = nth(1, pr)
                        nodes_rev = nth(2, pr)
                        inv_rev = nth(3, pr)
                        pwm = nth(4, pr)
                        has_mul = nth(5, pr)
                        frw = (None if ((not al_truthy(has_mul)) or (fold is None)) else xa_be_x64_lf_seq_rw(fold, 0, 0, 0))
                        if (frw is None):
                            return None
                        else:
                            flin = nth(0, frw)
                            fwm = nth(2, frw)
                            k_out = xa_be_x64_lf_single_bit((pwm & flin), 0)
                            dead_pm = (pwm & (((al_wrap((1 << (k_out & 63))) if (k_out >= 0) else 0) | (al_wrap((1 << (idx_r & 63))) if (idx_r >= 0) else 0)) ^ -1))
                            inv_consts = reverse(inv_rev)
                            inv_rm = xa_be_x64_avx_inv_reg_mask(inv_consts, 0)
                            if ((k_out < 0) or
                                (not (k_out in env)) or
                                (not al_num_eq((dead_pm & exit_live), 0)) or
                                (not al_num_eq((fwm & inv_rm), 0))):
                                return None
                            else:
                                return [
                                    kind,
                                    cnt,
                                    lim,
                                    idx_r,
                                    step,
                                    base,
                                    disp,
                                    xa_air_list_to_vec(reverse(nodes_rev)),
                                    inv_consts,
                                    k_out,
                                    env.get(k_out),
                                    fold,
                                    lane_wm,
                                    nth(1, lrw),
                                    inv_rm,
                                    dst,
                                    lane0
                                ]

# Validate arity, register bounds, and imm8/lane bounds for 256-bit AVX2 integer & VEX.128 vmovq MIR opcodes 249..260.
def xa_be_x64_chk_avx2_int_ok(op, ins):
    return (
        (
            (
                (
                    (lambda __xar_k: (xa_be_x64_chk_reg_p(nth(3, ins)) if al_equal(__xar_k, 249) or al_equal(__xar_k, 250) or al_equal(__xar_k, 251) or al_equal(__xar_k, 252) or al_equal(__xar_k, 264) else ((
                        numberp(nth(3, ins)) and
                        (
                            al_bool((not f64p(nth(3, ins)))) and
                            (al_bool((nth(3, ins) >= 0)) and al_bool((nth(3, ins) <= 255)))
                        )
                    ) if al_equal(__xar_k, 253) or al_equal(__xar_k, 254) or al_equal(__xar_k, 255) or al_equal(__xar_k, 265) else ((
                        (
                            numberp(nth(4, ins)) and
                            (
                                al_bool((not f64p(nth(4, ins)))) and
                                (al_bool(al_num_eq(nth(4, ins), 0)) or al_bool(al_num_eq(nth(4, ins), 1)))
                            )
                        )
                        if al_truthy(xa_be_x64_chk_reg_p(nth(3, ins)))
                        else None
                    ) if al_equal(__xar_k, 257) else ((
                        numberp(nth(3, ins)) and
                        (
                            al_bool((not f64p(nth(3, ins)))) and
                            (al_bool(al_num_eq(nth(3, ins), 0)) or al_bool(al_num_eq(nth(3, ins), 1)))
                        )
                    ) if al_equal(__xar_k, 258) else True)))))(op)
                    if al_truthy(xa_be_x64_chk_reg_p(nth(2, ins)))
                    else None
                )
                if al_truthy(xa_be_x64_chk_reg_p(nth(1, ins)))
                else None
            )
            if al_num_eq(xa_list_len(ins), (lambda __xar_k: (3 if al_equal(__xar_k, 256) or al_equal(__xar_k, 259) or al_equal(__xar_k, 260) else (5 if al_equal(__xar_k, 257) else 4)))(op))
            else None
        )
        if al_truthy(xa_proper_list_p(ins))
        else None
    )

# Peel up to 2 trailing `cnt`-copy / `cnt>>3` setup ops from reversed latch tail `r`; returns `(list idx-r copy-r rem)`.
# local
def xa_be_x64_st_peel_tail(r, cnt, idx_r, copy_r, n: int):
    if ((r is None) or (n <= 0)):
        return [idx_r, copy_r, r]
    else:
        i0 = head(r)
        op0 = head(i0)
        if ((idx_r < 0) and
            al_num_eq(op0, 36) and
            al_num_eq(nth(2, i0), 3) and
            pairp(tail(r)) and
            al_truthy((
                lambda p, ir:
                    (
                        al_bool(al_num_eq(head(p), 1)) and
                        (
                            al_bool(al_num_eq(nth(1, p), ir)) and
                            (
                                al_bool((not al_num_eq(ir, cnt))) and
                                (
                                    al_bool((not al_num_eq(ir, 4))) and
                                    (
                                        al_bool((not al_num_eq(ir, 5))) and
                                        (
                                            al_bool((not al_num_eq(ir, copy_r))) and
                                            (
                                                al_bool(al_num_eq(nth(2, p), cnt)) or
                                                (al_bool((copy_r >= 0)) and al_bool(al_num_eq(nth(2, p), copy_r)))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(head(tail(r)), nth(1, i0)))):
            return xa_be_x64_st_peel_tail(tail(tail(r)), cnt, nth(1, i0), copy_r, al_wrap((n - 1)))
        elif ((copy_r < 0) and
            al_num_eq(op0, 1) and
            al_num_eq(nth(2, i0), cnt) and
            al_truthy((
                lambda cr:
                    (
                        al_bool((not al_num_eq(cr, cnt))) and
                        (
                            al_bool((not al_num_eq(cr, 4))) and
                            (al_bool((not al_num_eq(cr, 5))) and al_bool((not al_num_eq(cr, idx_r))))
                        )
                    )
            )(nth(1, i0)))):
            return xa_be_x64_st_peel_tail(tail(r), cnt, idx_r, nth(1, i0), al_wrap((n - 1)))
        else:
            return [idx_r, copy_r, r]

# Verify reversed preheader `acc` immediately before `(0 lh)` defines `idx-r = cnt >> 3` and/or `copy-r = cnt`.
# local
def xa_be_x64_st_pre_ok_p(acc, cnt, idx_r, copy_r, lim_r):
    if ((idx_r < 0) and (copy_r < 0)):
        return True
    elif (acc is None):
        return None
    else:
        i0 = head(acc)
        op0 = head(i0)
        if (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 10) or al_equal(__xar_k, 22) or al_equal(__xar_k, 28) or al_equal(__xar_k, 263) or al_equal(__xar_k, 51) or al_equal(__xar_k, 191) else None))(op0)) or
            ((lim_r >= 0) and
                al_num_eq(op0, 2) and
                al_num_eq(nth(1, i0), lim_r) and
                al_num_eq(nth(2, i0), 5))):
            return xa_be_x64_st_pre_ok_p(tail(acc), cnt, idx_r, copy_r, lim_r)
        elif ((idx_r >= 0) and
            al_num_eq(op0, 36) and
            al_num_eq(nth(1, i0), idx_r) and
            al_num_eq(nth(2, i0), 3) and
            pairp(tail(acc)) and
            al_truthy((
                lambda p:
                    (
                        al_bool(al_num_eq(head(p), 1)) and
                        (
                            al_bool(al_num_eq(nth(1, p), idx_r)) and
                            (
                                al_bool(al_num_eq(nth(2, p), cnt)) or
                                (al_bool((copy_r >= 0)) and al_bool(al_num_eq(nth(2, p), copy_r)))
                            )
                        )
                    )
            )(head(tail(acc))))):
            return xa_be_x64_st_pre_ok_p(tail(tail(acc)), cnt, -1, copy_r, lim_r)
        elif ((copy_r >= 0) and
            al_num_eq(op0, 1) and
            al_num_eq(nth(1, i0), copy_r) and
            al_num_eq(nth(2, i0), cnt)):
            return xa_be_x64_st_pre_ok_p(tail(acc), cnt, idx_r, -1, lim_r)
        else:
            return None

# Match a bottom-tested `jl-r`/`jl-m`/`jl-i` latch for Mode 5; returns `(list kind cnt lim idx-r copy-r body-fwd)` or nil.
# local
def xa_be_x64_st_match_latch(orig_rev, acc):
    jcc = head(orig_rev)
    r0 = tail(orig_rev)
    if ((r0 is None) or
        (not ((al_num_eq(head(jcc), 5) or al_num_eq(head(jcc), 6)) and al_equal(nth(1, jcc), "l")))):
        return None
    else:
        cmp = head(r0)
        cop = head(cmp)
        r1 = tail(r0)
        cm = ((
            lambda cnt, lr:
                (
                    [sym("jl-m"), cnt, cons(nth(3, head(r1)), lr), tail(r1)]
                    if (pairp(r1) and
                        al_num_eq(head(head(r1)), 2) and
                        al_num_eq(nth(1, head(r1)), lr) and
                        al_num_eq(nth(2, head(r1)), 5) and
                        numberp(nth(3, head(r1))) and
                        (nth(3, head(r1)) < 0) and
                        (not al_num_eq(nth(3, head(r1)), -8)))
                    else [sym("jl-r"), cnt, lr, r1]
                )
        )(nth(1, cmp), nth(2, cmp)) if (al_num_eq(cop, 22) and
            (not al_num_eq(nth(1, cmp), nth(2, cmp))) and
            (not al_num_eq(nth(1, cmp), 4)) and
            (not al_num_eq(nth(1, cmp), 5)) and
            (not al_num_eq(nth(2, cmp), 4)) and
            (not al_num_eq(nth(2, cmp), 5))) else ([sym("jl-i"), nth(1, cmp), nth(2, cmp), r1] if (al_num_eq(cop, 10) and
            (not al_num_eq(nth(1, cmp), 4)) and
            (not al_num_eq(nth(1, cmp), 5)) and
            numberp(nth(2, cmp)) and
            al_truthy(xa_be_x64_i32_fits(nth(2, cmp)))) else None))
        if (cm is None):
            return None
        else:
            kind = nth(0, cm)
            cnt = nth(1, cm)
            lim = nth(2, cm)
            lim_r = (tail(lim) if al_eq(kind, sym("jl-m")) else -1)
            pt = xa_be_x64_st_peel_tail(nth(3, cm), cnt, -1, -1, 2)
            idx_r = nth(0, pt)
            copy_r = nth(1, pt)
            if (((lim_r < 0) or ((not al_num_eq(lim_r, idx_r)) and (not al_num_eq(lim_r, copy_r)))) and
                al_truthy(xa_be_x64_st_pre_ok_p(acc, cnt, idx_r, copy_r, lim_r))):
                return [kind, cnt, lim, idx_r, copy_r, reverse(nth(2, pt))]
            else:
                return None

# Fail-closed check proving raw scratch slot `off` is unconditionally overwritten in `xs` before any read/branch/call.
# local
def xa_be_x64_st_slot_dead_p(xs, off, fuel: int):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 51) or al_num_eq(op, 191)):
            return xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and
            al_num_eq(nth(1, ins), 5) and
            al_num_eq(nth(2, ins), off)):
            return True
        elif (al_num_eq(op, 2) and
            al_num_eq(nth(2, ins), 5) and
            ((nth(3, ins) >= al_wrap((off + 8))) or (al_wrap((nth(3, ins) + 8)) <= off))):
            return xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        elif (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 1) or al_equal(__xar_k, 3) or al_equal(__xar_k, 4) or al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 14) or al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) or al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) or al_equal(__xar_k, 37) or al_equal(__xar_k, 61) or al_equal(__xar_k, 62) or al_equal(__xar_k, 77) or al_equal(__xar_k, 142) or al_equal(__xar_k, 148) or al_equal(__xar_k, 163) or al_equal(__xar_k, 183) else None))(op)) and
            (not ((al_num_eq(op, 1) or al_num_eq(op, 14)) and al_num_eq(nth(2, ins), 5))) and
            (not (al_num_eq(op, 148) and (al_num_eq(nth(2, ins), 5) or al_num_eq(nth(3, ins), 5))))):
            return xa_be_x64_st_slot_dead_p(tail(xs), off, al_wrap((fuel - 1)))
        else:
            return None

# Verify all scratch slots in `ws` are overwritten in `after` or strictly dead raw spills outside loop `lh`.
# local
def xa_be_x64_st_slots_dead_p(ws, after, ir_all, lh, raw_hi: int):
    if (ws is None):
        return True
    elif (al_truthy(xa_be_x64_st_slot_dead_p(after, head(ws), 12)) or
        ((raw_hi < 0) and
            (head(ws) < raw_hi) and
            al_truthy(xa_be_x64_st_slot_out_ok(ir_all, lh, head(ws), 0)))):
        return xa_be_x64_st_slots_dead_p(tail(ws), after, ir_all, lh, raw_hi)
    else:
        return None

# Copy length-`n` vector `v` into a fresh `vec`.
# local
def xa_be_x64_avx_copy_vec(v, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_x64_avx_copy_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Symbolically execute one body instruction for Mode 5; state `s` = `(vec env st def-m use-m base tagged loads mid-env senv wslots)`.
# local
def xa_be_x64_st_sym_step(ins, s, cnt):
    op = head(ins)
    env = s[0]
    st = s[1]
    dm = s[2]
    um = s[3]
    base = s[4]
    tgd = s[5]
    lds = s[6]
    menv = s[7]
    senv = s[8]
    wsl = s[9]
    nodes = head(st)
    nn = head(tail(st))
    if (al_num_eq(op, 51) or al_num_eq(op, 191)):
        return s
    elif al_num_eq(op, 1):
        d = nth(1, ins)
        sr = nth(2, ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or al_num_eq(sr, 4) or al_num_eq(sr, 5)):
            return None
        else:
            return [
                vec_set(env, d, al_vec_ref(env, sr)),
                st,
                (dm | al_wrap((1 << (d & 63)))),
                xa_be_x64_avx_read_bit(sr, dm, um),
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
    elif al_num_eq(op, 3):
        off = nth(2, ins)
        src = nth(3, ins)
        if ((not al_num_eq(nth(1, ins), 5)) or
            (off >= 0) or
            al_num_eq(off, -8) or
            (not al_num_eq((off & 7), 0)) or
            al_num_eq(src, 4) or
            al_num_eq(src, 5)):
            return None
        else:
            return [
                env,
                st,
                dm,
                xa_be_x64_avx_read_bit(src, dm, um),
                base,
                tgd,
                lds,
                menv,
                map_put(senv, off, al_vec_ref(env, src)),
                (wsl if (off in senv) else cons(off, wsl))
            ]
    elif al_num_eq(op, 2):
        d = nth(1, ins)
        off = nth(3, ins)
        if ((not al_num_eq(nth(2, ins), 5)) or al_num_eq(d, 4) or al_num_eq(d, 5) or (not (off in senv))):
            return None
        else:
            return [
                vec_set(env, d, senv.get(off)),
                st,
                (dm | al_wrap((1 << (d & 63)))),
                um,
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
    elif al_num_eq(op, 187):
        d = nth(1, ins)
        b = nth(2, ins)
        ix = nth(3, ins)
        nl = xa_list_len(lds)
        bsp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, b))), nodes)
        isp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, ix))), nodes)
        if ((nl >= 8) or
            al_num_eq(d, 4) or
            al_num_eq(d, 5) or
            al_num_eq(b, 4) or
            al_num_eq(b, 5) or
            al_num_eq(b, cnt) or
            al_num_eq(ix, 4) or
            al_num_eq(ix, 5) or
            (not al_eq(head(bsp), sym("init"))) or
            ((base >= 0) and (not al_num_eq(base, nth(1, bsp)))) or
            (not (al_eq(head(isp), sym("bidx")) or al_eq(head(isp), sym("cnt"))))):
            return None
        else:
            is_t = al_eq(head(isp), sym("bidx"))
            if ((nl > 0) and (not al_eq(is_t, tgd))):
                return None
            else:
                n = xa_be_x64_avx_intern([sym("ld"), nl], st)
                u1 = xa_be_x64_avx_read_bit(b, dm, xa_be_x64_avx_read_bit(ix, dm, um))
                return [
                    vec_set(env, d, head(n)),
                    tail(n),
                    (dm | al_wrap((1 << (d & 63)))),
                    u1,
                    nth(1, bsp),
                    is_t,
                    cons(cons((nth(1, isp) + xa_be_x64_avx_imm4(ins)), head(n)), lds),
                    (xa_be_x64_avx_copy_vec(env, 0, 16, None) if al_num_eq(nl, 4) else menv),
                    senv,
                    wsl
                ]
    elif (al_num_eq(op, 11) or al_num_eq(op, 12) or al_num_eq(op, 14)):
        d = nth(1, ins)
        sr = (nth(2, ins) if al_num_eq(op, 14) else d)
        k = (nth(3, ins) if al_num_eq(op, 14) else nth(2, ins))
        ssp = (
            None
            if (al_num_eq(d, 4) or
                al_num_eq(d, 5) or
                al_num_eq(sr, 4) or
                al_num_eq(sr, 5) or
                (not numberp(k)) or
                f64p(k))
            else nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, sr))), nodes)
        )
        if (ssp is None):
            return None
        elif (al_eq(head(ssp), sym("cnt")) or al_eq(head(ssp), sym("bidx"))):
            nc = (nth(1, ssp) + ((0 - k) if al_num_eq(op, 12) else k))
            if (not al_truthy(xa_be_x64_i32_fits(nc))):
                return None
            else:
                n = xa_be_x64_avx_intern([head(ssp), nc], st)
                return [
                    vec_set(env, d, head(n)),
                    tail(n),
                    (dm | al_wrap((1 << (d & 63)))),
                    xa_be_x64_avx_read_bit(sr, dm, um),
                    base,
                    tgd,
                    lds,
                    menv,
                    senv,
                    wsl
                ]
        elif al_num_eq(d, cnt):
            return None
        else:
            r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, -1, None)
            if (r is None):
                return None
            else:
                return [nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl]
    elif (al_num_eq(op, 36) and
        al_equal(nth(2, ins), 3) and
        (not al_num_eq(nth(1, ins), 4)) and
        (not al_num_eq(nth(1, ins), 5)) and
        (not al_num_eq(nth(1, ins), cnt))):
        d = nth(1, ins)
        dsp = nth(al_wrap((al_wrap((nn - 1)) - al_vec_ref(env, d))), nodes)
        if (al_eq(head(dsp), sym("cnt")) and al_num_eq((nth(1, dsp) & 7), 0)):
            n = xa_be_x64_avx_intern([sym("bidx"), (nth(1, dsp) >> 3)], st)
            return [
                vec_set(env, d, head(n)),
                tail(n),
                (dm | al_wrap((1 << (d & 63)))),
                xa_be_x64_avx_read_bit(d, dm, um),
                base,
                tgd,
                lds,
                menv,
                senv,
                wsl
            ]
        else:
            return None
    else:
        r = xa_be_x64_avx_sym_step(ins, env, st, dm, um, cnt, None)
        if (r is None):
            return None
        else:
            return [nth(0, r), nth(1, r), nth(2, r), nth(3, r), base, tgd, lds, menv, senv, wsl]

# Run symbolic execution over all Mode 5 body instructions `xs`.
# local
def xa_be_x64_st_sym_loop(xs, s, cnt):
    if (xs is None):
        return s
    elif (head(tail(s[1])) > 240):
        return None
    else:
        s1 = xa_be_x64_st_sym_step(head(xs), s, cnt)
        if (s1 is None):
            return None
        else:
            return xa_be_x64_st_sym_loop(tail(xs), s1, cnt)

# Verify load offsets equal `d0 + 8*k` for `k = 0..n-1` and split load node IDs into `(cons ld0 ld1)`.
# local
def xa_be_x64_st_check_lds(lds, d0, k, ld0, ld1):
    if (lds is None):
        return cons(reverse(ld0), reverse(ld1))
    else:
        p = head(lds)
        if (not al_equal(head(p), (d0 + al_wrap((8 * k))))):
            return None
        else:
            return xa_be_x64_st_check_lds(tail(lds), d0, al_wrap((k + 1)), (cons(tail(p), ld0) if (k < 4) else ld0), (cons(tail(p), ld1) if (k >= 4) else ld1))

# Compute bottom-up `(reg-mask . ld-mask)` per node `0..n-1` (bit 16 of `reg-mask` marks `cnt`/`bidx` dependency).
# local
def xa_be_x64_st_masks(nodes, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        sp = al_vec_ref(nodes, i)
        op = head(sp)
        m = (lambda __xar_k: (cons(al_wrap((1 << (nth(1, sp) & 63))), 0) if al_equal(__xar_k, sym("init")) else (cons(65536, 0) if al_equal(__xar_k, sym("cnt")) or al_equal(__xar_k, sym("bidx")) else (cons(0, 0) if al_equal(__xar_k, sym("const")) else (cons(0, al_wrap((1 << (nth(1, sp) & 63)))) if al_equal(__xar_k, sym("ld")) else (nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc) if al_equal(__xar_k, sym("neg")) or al_equal(__xar_k, sym("not")) or al_equal(__xar_k, sym("shl")) or al_equal(__xar_k, sym("shr")) or al_equal(__xar_k, sym("ror")) else (
            lambda a, b:
                cons((head(a) | head(b)), (tail(a) | tail(b)))
        )(nth(al_wrap((al_wrap((i - 1)) - nth(1, sp))), acc), nth(al_wrap((al_wrap((i - 1)) - nth(2, sp))), acc))))))))(op)
        return xa_be_x64_st_masks(nodes, al_wrap((i + 1)), n, cons(m, acc))

# Order 4 independent accumulators in `state-m` by lane load index `0..3`, or nil.
# local
def xa_be_x64_st_order_accs(r, state_m, env0, masks, vvec):
    if (r >= 16):
        if ((vvec[0] >= 0) and (vvec[1] >= 0) and (vvec[2] >= 0) and (vvec[3] >= 0)):
            return [vvec[0], vvec[1], vvec[2], vvec[3]]
        else:
            return None
    elif al_num_eq((state_m & al_wrap((1 << (r & 63)))), 0):
        return xa_be_x64_st_order_accs(al_wrap((r + 1)), state_m, env0, masks, vvec)
    else:
        m = al_vec_ref(masks, al_vec_ref(env0, r))
        k = xa_be_x64_lf_single_bit(tail(m), 0)
        if ((k >= 0) and
            (k < 4) and
            (al_vec_ref(vvec, k) < 0) and
            al_num_eq((head(m) & 65536), 0) and
            al_num_eq((head(m) & state_m), al_wrap((1 << (r & 63))))):
            return xa_be_x64_st_order_accs(al_wrap((r + 1)), state_m, env0, masks, vec_set(vvec, k, r))
        else:
            return None

# Iterative worklist unifier for 4 parallel stripe lanes into `(list tdag inv-consts root-tid)` (node 0 = `'ld`, 1 = `'acc`).
# local
def xa_be_x64_st_unify_wl(stk, memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts):
    if (xa_list_len(tdag_rev) > 64):
        return None
    elif (stk is None):
        return [xa_air_list_to_vec(reverse(tdag_rev)), reverse(ic_rev), memo.get(rts)]
    else:
        top = head(stk)
        rest = tail(stk)
        if al_eq(head(top), sym("build")):
            b = tail(top)
            ts = nth(0, b)
            kind = nth(1, b)
            op = nth(2, b)
            tid = xa_list_len(tdag_rev)
            tn = ([sym("un"), op, memo.get(nth(4, b))] if al_eq(kind, sym("un")) else ([sym("sh"), op, memo.get(nth(4, b)), nth(3, b)] if al_eq(kind, sym("sh")) else [sym("bin"), op, memo.get(nth(4, b)), memo.get(nth(5, b))]))
            return xa_be_x64_st_unify_wl(rest, (memo if (ts in memo) else map_put(memo, ts, tid)), (tdag_rev if (ts in memo) else cons(tn, tdag_rev)), ic_m, ic_rev, nodes, bad_rm, rts)
        else:
            ts = tail(top)
            if (ts in memo):
                return xa_be_x64_st_unify_wl(rest, memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
            else:
                id0 = head(ts)
                sp0 = al_vec_ref(nodes, id0)
                op0 = head(sp0)
                tid = xa_list_len(tdag_rev)
                if (al_truthy(xa_be_x64_avx_all_eq_p(tail(ts), id0)) and
                    (al_eq(op0, sym("const")) or
                        (al_eq(op0, sym("init")) and al_num_eq((bad_rm & al_wrap((1 << (nth(1, sp0) & 63)))), 0)))):
                    dd = xa_be_x64_avx_dedup_item(cons((sym("reg") if al_eq(op0, sym("init")) else sym("imm")), nth(1, sp0)), ic_m, ic_rev)
                    return xa_be_x64_st_unify_wl(rest, map_put(memo, ts, tid), cons([sym("inv"), head(dd)], tdag_rev), head(tail(dd)), tail(tail(dd)), nodes, bad_rm, rts)
                elif al_truthy((
                    lambda is_sh:
                        (
                            xa_be_x64_avx_same_op_p(tail(ts), op0, (nth(2, sp0) if al_truthy(is_sh) else None), nodes)
                            if al_truthy((is_sh if al_truthy(is_sh) else (al_eq(op0, sym("neg")) or al_eq(op0, sym("not")))))
                            else None
                        )
                )((al_eq(op0, sym("shl")) or (al_eq(op0, sym("shr")) or al_eq(op0, sym("ror")))))):
                    is_sh = (al_eq(op0, sym("shl")) or (al_eq(op0, sym("shr")) or al_eq(op0, sym("ror"))))
                    c1 = xa_be_x64_avx_nth_child(ts, 1, nodes, None)
                    return xa_be_x64_st_unify_wl(cons(
                        cons(sym("visit"), c1),
                        cons(
                            cons(
                                sym("build"),
                                [
                                    ts,
                                    (sym("sh") if al_truthy(is_sh) else sym("un")),
                                    op0,
                                    (nth(2, sp0) if al_truthy(is_sh) else None),
                                    c1,
                                    None
                                ]
                            ),
                            rest
                        )
                    ), memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
                elif ((al_eq(op0, sym("add")) or
                        al_eq(op0, sym("sub")) or
                        al_eq(op0, sym("xor")) or
                        al_eq(op0, sym("or")) or
                        al_eq(op0, sym("and")) or
                        al_eq(op0, sym("mul"))) and
                    al_truthy(xa_be_x64_avx_same_op_p(tail(ts), op0, None, nodes))):
                    ch = xa_be_x64_avx_bin_children(ts, al_bool((not al_eq(op0, sym("sub")))), nodes)
                    return xa_be_x64_st_unify_wl(cons(
                        cons(sym("visit"), head(ch)),
                        cons(
                            cons(sym("visit"), tail(ch)),
                            cons(cons(sym("build"), [ts, sym("bin"), op0, None, head(ch), tail(ch)]), rest)
                        )
                    ), memo, tdag_rev, ic_m, ic_rev, nodes, bad_rm, rts)
                else:
                    return None

# Compute per-node `(has-acc . has-ld)` and `(acc-mul . ld-mul)` over unified `tdag`.
# local
def xa_be_x64_st_dag_flags(tdag, i, n, ha, hl, am, lm):
    if (i >= n):
        return [ha, hl, am, lm]
    else:
        nd = al_vec_ref(tdag, i)
        tag = head(nd)
        if (al_eq(tag, sym("ld")) or al_eq(tag, sym("acc")) or al_eq(tag, sym("inv"))):
            return xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, ha, hl, am, lm)
        elif (al_eq(tag, sym("un")) or al_eq(tag, sym("sh"))):
            a = nth(2, nd)
            return xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, vec_set(ha, i, al_vec_ref(ha, a)), vec_set(hl, i, al_vec_ref(hl, a)), am, lm)
        else:
            a = nth(2, nd)
            b = nth(3, nd)
            a1 = al_or(al_vec_ref(ha, a), lambda: al_vec_ref(ha, b))
            l1 = al_or(al_vec_ref(hl, a), lambda: al_vec_ref(hl, b))
            mp = al_eq(nth(1, nd), sym("mul"))
            return xa_be_x64_st_dag_flags(tdag, al_wrap((i + 1)), n, vec_set(ha, i, a1), vec_set(hl, i, l1), (am if al_truthy(am) else (a1 if al_truthy(mp) else None)), (lm if al_truthy(lm) else ((l1 if (not al_truthy(a1)) else None) if al_truthy(mp) else None)))

# Extract linear scalar fold ops from `acc` (node 1) to `root`, returning `(list k-tid fold-ops)` or nil.
# local
def xa_be_x64_st_extract_fold(tdag, invs, ha, hl, i, n, cur, k_tid, fops):
    if (i >= n):
        if ((k_tid >= 0) and pairp(fops) and al_num_eq(cur, al_wrap((n - 1)))):
            return [k_tid, reverse(fops)]
        else:
            return None
    elif (not al_truthy(al_vec_ref(ha, i))):
        return xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, cur, k_tid, fops)
    else:
        nd = al_vec_ref(tdag, i)
        tag = head(nd)
        if ((al_eq(tag, sym("un")) or al_eq(tag, sym("sh"))) and al_num_eq(nth(2, nd), cur)):
            return xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, k_tid, cons([nth(1, nd), (nth(3, nd) if al_eq(tag, sym("sh")) else None)], fops))
        elif al_eq(tag, sym("bin")):
            op = nth(1, nd)
            a = nth(2, nd)
            b = nth(3, nd)
            other = (b if al_num_eq(a, cur) else (a if (al_num_eq(b, cur) and (not al_eq(op, sym("sub")))) else -1))
            if (other < 0):
                return None
            else:
                ond = al_vec_ref(tdag, other)
                if (al_eq(head(ond), sym("inv")) and
                    al_truthy((
                        lambda ck:
                            (
                                True
                                if al_eq(head(ck), sym("reg"))
                                else al_or(xa_be_x64_i32_fits(tail(ck)), lambda: al_bool((k_tid >= 0)))
                            )
                    )(nth(nth(1, ond), invs)))):
                    return xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, k_tid, cons([op, nth(nth(1, ond), invs)], fops))
                elif (al_truthy(al_vec_ref(hl, other)) and (k_tid < 0)):
                    return xa_be_x64_st_extract_fold(tdag, invs, ha, hl, al_wrap((i + 1)), n, i, other, cons([op, sym("k")], fops))
                else:
                    return None
        else:
            return None

# Rebuild a compact `prep` sub-DAG from nodes `0..k-tid` containing only `(ld)`, prep ops, and prep-only invariants.
# local
def xa_be_x64_st_prune_prep(tdag, invs, i, k_tid, id_m, p_rev, ic_m, ic_rev):
    if (i > k_tid):
        return [xa_air_list_to_vec(reverse(p_rev)), reverse(ic_rev), id_m.get(k_tid)]
    else:
        nd = al_vec_ref(tdag, i)
        tag = head(nd)
        nid = xa_list_len(p_rev)
        if al_eq(tag, sym("ld")):
            return xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, 0), cons(nd, p_rev), ic_m, ic_rev)
        elif al_eq(tag, sym("inv")):
            dd = xa_be_x64_avx_dedup_item(nth(nth(1, nd), invs), ic_m, ic_rev)
            return xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons([sym("inv"), head(dd)], p_rev), head(tail(dd)), tail(tail(dd)))
        elif ((al_eq(tag, sym("un")) or al_eq(tag, sym("sh"))) and (nth(2, nd) in id_m)):
            return xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons(
                (
                    [sym("un"), nth(1, nd), id_m.get(nth(2, nd))]
                    if al_eq(tag, sym("un"))
                    else [sym("sh"), nth(1, nd), id_m.get(nth(2, nd)), nth(3, nd)]
                ),
                p_rev
            ), ic_m, ic_rev)
        elif (al_eq(tag, sym("bin")) and (nth(2, nd) in id_m) and (nth(3, nd) in id_m)):
            return xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, map_put(id_m, i, nid), cons([sym("bin"), nth(1, nd), id_m.get(nth(2, nd)), id_m.get(nth(3, nd))], p_rev), ic_m, ic_rev)
        else:
            return xa_be_x64_st_prune_prep(tdag, invs, al_wrap((i + 1)), k_tid, id_m, p_rev, ic_m, ic_rev)

# Run Mode 5 symbolic execution over `body`, returning state vector `s` or nil.
# local
def xa_be_x64_st_run_sym(body, cnt, idx_r, copy_r):
    init = xa_be_x64_avx_init_sym(0, None, None, {})
    n16 = xa_be_x64_avx_intern([sym("cnt"), 0], nth(1, init))
    n17 = xa_be_x64_avx_intern([sym("bidx"), 0], tail(n16))
    e0 = vec_set(nth(0, init), cnt, head(n16))
    e1 = (vec_set(e0, copy_r, head(n16)) if (copy_r >= 0) else e0)
    return xa_be_x64_st_sym_loop(body, [
        (vec_set(e1, idx_r, head(n17)) if (idx_r >= 0) else e1),
        tail(n17),
        0,
        0,
        -1,
        None,
        None,
        None,
        {},
        None
    ], cnt)

# Build final Mode 5 plan (`pure` 5P or `hyb` 5H) from unified `(tdag invs rtid)`, or nil.
# local
def xa_be_x64_st_pick_mode(u0):
    tdag = nth(0, u0)
    invs = nth(1, u0)
    rtid = nth(2, u0)
    nt = al_len(tdag)
    fl = xa_be_x64_st_dag_flags(tdag, 2, nt, vec_set(xa_be_x64_avx_mkvec(nt, None, None), 1, True), vec_set(xa_be_x64_avx_mkvec(nt, None, None), 0, True), None, None)
    if ((not al_truthy(nth(2, fl))) and (nt >= 4)):
        return [sym("pure"), tdag, invs, rtid]
    elif al_truthy(nth(3, fl)):
        ex = xa_be_x64_st_extract_fold(tdag, invs, nth(0, fl), nth(1, fl), 2, nt, 1, -1, None)
        if (ex is None):
            return None
        else:
            pr = xa_be_x64_st_prune_prep(tdag, invs, 0, nth(0, ex), {}, None, {}, None)
            return [sym("hyb"), nth(0, pr), nth(1, pr), nth(2, pr), nth(1, ex)]
    else:
        return None

# Analyze a single-block counted loop for Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or Hybrid 5H),
# optionally proving raw intra-loop scratch slots (`< raw-hi`) dead across `ir-all`; returns plan or nil.
def xa_be_x64_st_analyze_x(orig_rev, after_jcc, acc, entry_live, exit_live, ref_cnt: int, ir_all, lh, raw_hi: int):
    lm = (
        xa_be_x64_st_match_latch(orig_rev, acc)
        if (al_num_eq(ref_cnt, 1) and
            al_num_eq((entry_live & 65536), 0) and
            al_num_eq((exit_live & 65536), 0))
        else None
    )
    if (lm is None):
        return None
    else:
        kind = nth(0, lm)
        cnt = nth(1, lm)
        lim = nth(2, lm)
        idx_r = nth(3, lm)
        copy_r = nth(4, lm)
        s = xa_be_x64_st_run_sym(nth(5, lm), cnt, idx_r, copy_r)
        if (s is None):
            return None
        else:
            env = s[0]
            nodes = xa_air_list_to_vec(reverse(head(s[1])))
            nn = al_len(nodes)
            dm = s[2]
            um = s[3]
            base = s[4]
            tgd = s[5]
            lds = reverse(s[6])
            nl = xa_list_len(lds)
            menv = s[7]
            csp = al_vec_ref(nodes, al_vec_ref(env, cnt))
            want_st = al_wrap(((64 if al_truthy(tgd) else 8) * nl))
            lim_r = (lim if al_eq(kind, sym("jl-r")) else (tail(lim) if al_eq(kind, sym("jl-m")) else -1))
            skip_m = (48 | (al_wrap((1 << (cnt & 63))) | ((al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0) | ((al_wrap((1 << (idx_r & 63))) if (idx_r >= 0) else 0) | (al_wrap((1 << (lim_r & 63))) if (lim_r >= 0) else 0)))))
            st_m = ((dm & (65535 ^ skip_m)) & (um | (exit_live & 65535)))
            ldp = (
                xa_be_x64_st_check_lds(lds, head(head(lds)), 0, None, None)
                if (al_num_eq(nl, 4) or al_num_eq(nl, 8))
                else None
            )
            if ((ldp is None) or
                (not al_eq(head(csp), sym("cnt"))) or
                (not al_num_eq(nth(1, csp), want_st)) or
                (base < 0) or
                (not al_num_eq((dm & al_wrap((1 << (base & 63)))), 0)) or
                (al_eq(kind, sym("jl-r")) and (not al_num_eq((dm & al_wrap((1 << (lim & 63)))), 0))) or
                (al_eq(kind, sym("jl-m")) and (not al_num_eq((um & al_wrap((1 << (lim_r & 63)))), 0))) or
                (not al_truthy(xa_be_x64_i32_fits(head(head(lds))))) or
                (al_num_eq(nl, 8) and (not al_truthy(xa_be_x64_i32_fits((head(head(lds)) + 32))))) or
                (not al_truthy(xa_be_x64_st_slots_dead_p(s[9], after_jcc, ir_all, lh, raw_hi))) or
                (al_eq(kind, sym("jl-m")) and (head(lim) in s[8]))):
                return None
            else:
                vs = xa_be_x64_st_order_accs(0, st_m, (menv if al_num_eq(nl, 8) else env), xa_be_x64_st_masks(nodes, 0, nn, None), [-1, -1, -1, -1])
                if (vs is None):
                    return None
                else:
                    ef = (menv if al_num_eq(nl, 8) else env)
                    bad_rm = (dm | skip_m)
                    r0 = [
                        al_vec_ref(ef, nth(0, vs)),
                        al_vec_ref(ef, nth(1, vs)),
                        al_vec_ref(ef, nth(2, vs)),
                        al_vec_ref(ef, nth(3, vs))
                    ]
                    u0 = xa_be_x64_st_unify_wl([cons(sym("visit"), r0)], map_put(map_put({}, head(ldp), 0), vs, 1), [[sym("acc")], [sym("ld")]], {}, None, nodes, bad_rm, r0)
                    r1 = [
                        al_vec_ref(env, nth(0, vs)),
                        al_vec_ref(env, nth(1, vs)),
                        al_vec_ref(env, nth(2, vs)),
                        al_vec_ref(env, nth(3, vs))
                    ]
                    u1 = (
                        u0
                        if ((u0 is None) or al_num_eq(nl, 4))
                        else xa_be_x64_st_unify_wl([cons(sym("visit"), r1)], map_put(map_put({}, tail(ldp), 0), r0, 1), [[sym("acc")], [sym("ld")]], {}, None, nodes, bad_rm, r1)
                    )
                    mode = (xa_be_x64_st_pick_mode(u0) if ((not (u1 is None)) and al_equal(u0, u1)) else None)
                    if (mode is None):
                        return None
                    else:
                        return [
                            kind,
                            cnt,
                            lim,
                            idx_r,
                            copy_r,
                            want_st,
                            tgd,
                            (2 if al_num_eq(nl, 8) else 1),
                            base,
                            head(head(lds)),
                            vs,
                            mode,
                            xa_be_x64_avx_inv_reg_mask(nth(1, u0), 0)
                        ]

# 6-argument Mode 5 analyzer entrypoint (straight-line dead-slot check only).
def xa_be_x64_st_analyze(orig_rev, after_jcc, acc, entry_live, exit_live, ref_cnt: int):
    return xa_be_x64_st_analyze_x(orig_rev, after_jcc, acc, entry_live, exit_live, ref_cnt, None, None, 0)

