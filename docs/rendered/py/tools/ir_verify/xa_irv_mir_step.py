# [Alien pure view (python) | 111 fns, 0 structs | 3 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
# redundant `fpm` probes and 10-arg calls on ~85% of instructions.
# macro
def xav_amir_step_fpm_inline(ins, prev_ins, op, rsp, framed, fpm, bare, l2b, rmask, wmask, code_lbls, nhr_cs3):
    return [sym("if"), [sym("and"), bare, [sym("fx="), nhr_cs3, 0], [sym("not"), [sym("or"), [sym("fx="), op, 15], [sym("fx="), op, 16], [sym("fx="), op, 53], [sym("fx="), op, 70], [sym("fx="), op, 76], [sym("fx="), op, 148], [sym("and"), [sym("fx="), op, 1], [sym("let"), [[sym("_s"), [sym("xav-i2"), ins]]], [sym("or"), [sym("fx="), sym("_s"), 4], [sym("fx="), sym("_s"), 5]]]], [sym("and"), [sym("fx="), op, 14], [sym("let"), [[sym("_b"), [sym("xav-i2"), ins]]], [sym("or"), [sym("fx="), sym("_b"), 4], [sym("fx="), sym("_b"), 5]]]], [sym("and"), [sym("not"), [sym("fx="), wmask, 0]], [sym("not"), [sym("fx="), [sym("fxand"), rmask, 48], 0]]]]]], fpm, [sym("xav-amir-step-fpm-fast"), ins, prev_ins, rsp, framed, fpm, l2b, rmask, wmask, code_lbls, nhr_cs3]]

# Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
# every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
# header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
# asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
# demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
# 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
def xav_amir_mk_stf(ins: list[Any], prev_ins, st: XaiAmirSt, sw: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet, rsp: int, nslots: int, flags: int, amask: int, r12b: int, vk: int, rslots: XaiRslotsMap, soffs, aux: int, nfx: int, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: int, cd: int) -> XaiAmirSt:
    op_f = head(ins)
    cd_2 = ((cd | 144115188075855872) if al_num_eq(op_f, 263) else ((cd & (144115188075855872 ^ -1)) if (((op_f >= 10) and (op_f <= 13)) or
        ((op_f >= 22) and (op_f <= 33)) or
        al_num_eq(op_f, 9) or
        al_num_eq(op_f, 59) or
        al_num_eq(op_f, 61) or
        al_num_eq(op_f, 69) or
        al_num_eq(op_f, 91) or
        al_num_eq(op_f, 163) or
        al_num_eq(op_f, 266)) else cd))
    m = (
        0
        if al_truthy(xav_fpm_bare_p(fpm))
        else (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0))
    )
    if (al_num_eq(m, 0) and al_num_eq((sw & 12884901888), 0)):
        if (al_num_eq((sw & 17179869184), 0) and
            al_num_eq(aux, al_at(st, 8)) and
            al_num_eq(vk, al_at(st, 5)) and
            al_num_eq(rsp, al_at(st, 0)) and
            al_num_eq(flags, al_at(st, 2)) and
            al_eq(fpm, al_at(st, 10)) and
            al_eq(rslots, al_at(st, 6)) and
            al_num_eq(cd_2, al_at(st, 13)) and
            al_num_eq(amask, al_at(st, 3)) and
            al_num_eq(r12b, al_at(st, 4)) and
            al_num_eq(nfx, al_at(st, 9)) and
            al_num_eq(nslots, al_at(st, 1)) and
            al_eq(soffs, al_at(st, 7)) and
            al_eq(ubnds, al_at(st, 11)) and
            al_num_eq(um, al_at(st, 12))):
            return st
        else:
            return [
                rsp,
                nslots,
                flags,
                amask,
                r12b,
                vk,
                rslots,
                soffs,
                aux,
                nfx,
                fpm,
                ubnds,
                um,
                cd_2,
                al_at(st, 14),
                al_at(st, 15),
                al_at(st, 16),
                al_at(st, 17)
            ]
    else:
        keep = ((m ^ 65535) & 65535)
        vk1 = (vk if al_num_eq(m, 0) else xav_vk_clobber_mask_loop(vk, m, 0))
        aux1 = (
            aux
            if al_num_eq(m, 0)
            else xav_amir_pack_aux((aux & keep), ((aux >> 16) & keep), ((aux >> 32) & keep))
        )
        nfx1 = (nfx if al_num_eq(m, 0) else xav_nfx_clr_mask(nfx, m))
        cd1 = (cd_2 if al_num_eq(m, 0) else xav_cd_clr_ptr60(cd_2, m))
        ub1, um1 = ((ubnds, um) if al_num_eq((sw & 4294967296), 0) else xav_ubnd_step_inst(ins, ubnds, um))
        a, b, cm, ce = (
    (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17))
    if al_num_eq((sw & 8589934592), 0)
    else xav_amir_cfi_words(ins, prev_ins, st, sw, ((aux1 >> 16) & 65535), vk1, l2b, code_lbls)
)
        if (al_num_eq((sw & 17179869184), 0) and
            al_num_eq(aux1, al_at(st, 8)) and
            al_num_eq(vk1, al_at(st, 5)) and
            al_num_eq(a, al_at(st, 14)) and
            al_num_eq(b, al_at(st, 15)) and
            al_num_eq(rsp, al_at(st, 0)) and
            al_num_eq(flags, al_at(st, 2)) and
            al_eq(fpm, al_at(st, 10)) and
            al_eq(rslots, al_at(st, 6)) and
            al_eq(cm, al_at(st, 16)) and
            al_num_eq(cd1, al_at(st, 13)) and
            al_num_eq(amask, al_at(st, 3)) and
            al_num_eq(r12b, al_at(st, 4)) and
            al_num_eq(nfx1, al_at(st, 9)) and
            al_num_eq(nslots, al_at(st, 1)) and
            al_eq(soffs, al_at(st, 7)) and
            al_eq(ub1, al_at(st, 11)) and
            al_num_eq(um1, al_at(st, 12)) and
            al_num_eq(ce, al_at(st, 17))):
            return st
        else:
            return [rsp, nslots, flags, amask, r12b, vk1, rslots, soffs, aux1, nfx1, fpm, ub1, um1, cd1, a, b, cm, ce]

# xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
# reusing `st` when nothing changed.
def xav_amir_st_fin(ins: list[Any], prev_ins, st: XaiAmirSt, sw: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet, nst: XaiAmirSt) -> XaiAmirSt:
    return xav_amir_mk_stf(ins, prev_ins, st, (sw & -17179869185), l2b, code_lbls, al_at(nst, 0), al_at(nst, 1), al_at(nst, 2), al_at(nst, 3), al_at(nst, 4), al_at(nst, 5), al_at(nst, 6), al_at(nst, 7), al_at(nst, 8), al_at(nst, 9), al_at(nst, 10), al_at(nst, 11), al_at(nst, 12), al_at(nst, 13))

# Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
# but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
# local
def xav_amir_step_fpm_fast(ins: list[Any], prev_ins, rsp: int, framed: bool, fpm: XaiFpMap, l2b: XaiStrIntMap, rmask: int, wmask: int, code_lbls: XaiStrSet, nhr_cs3: int) -> XaiFpMap:
    op = head(ins)
    if (al_truthy(xav_fpm_bare_p(fpm)) and
        al_num_eq(nhr_cs3, 0) and
        (not (al_num_eq(op, 15) or
            al_num_eq(op, 16) or
            al_num_eq(op, 53) or
            al_num_eq(op, 70) or
            al_num_eq(op, 76) or
            al_num_eq(op, 148) or
            (al_num_eq(op, 1) and
                al_truthy((lambda s: (al_bool(al_num_eq(s, 4)) or al_bool(al_num_eq(s, 5))))(xav_i2(ins)))) or
            (al_num_eq(op, 14) and
                al_truthy((lambda b: (al_bool(al_num_eq(b, 4)) or al_bool(al_num_eq(b, 5))))(xav_i2(ins)))) or
            ((not al_num_eq(wmask, 0)) and (not al_num_eq((rmask & 48), 0)))))):
        return fpm
    else:
        fpm0 = xav_amir_llbl_step(
            ins,
            prev_ins,
            fpm,
            xav_amir_cstack_step(
                ins,
                fpm,
                xav_amir_cslot_fill_step(
                    ins,
                    prev_ins,
                    rsp,
                    fpm,
                    xav_step_fpm(ins, rsp, framed, xav_amir_pair_fpm(ins, prev_ins, fpm), rmask, wmask)
                )
            ),
            l2b,
            rmask,
            wmask,
            code_lbls
        )
        if (not al_num_eq(nhr_cs3, 0)):
            return map_put(fpm0, 39, nhr_cs3)
        elif ((al_len(fpm0) > 0) and (39 in fpm0)):
            return map_del(fpm0, 39)
        else:
            return fpm0

# True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
# code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
# no mark follows (op 95's XMM escape checks, for an unknown offset).
def xav_amir_xidx_taint_p(fpm: XaiFpMap, rsp: int, framed: bool, b: int, i: int) -> bool:
    return (
        True
        if (not (xav_fp_base_ea(b, rsp, framed, fpm) is None))
        else (
            True
            if (not (xav_fp_base_ea(i, rsp, framed, fpm) is None))
            else (
                True
                if (not (xav_fpm_tc_prov(fpm, b) is None))
                else (
                    True
                    if (not (xav_fpm_tc_prov(fpm, i) is None))
                    else al_or(xav_amir_llbl_reg_p(fpm, b), lambda: xav_amir_llbl_reg_p(fpm, i))
                )
            )
        )
    )

# Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent).
# local
def xav_amir_fn_t2_in_b(rt_tbls: Any, fn_name: str) -> int:
    if (vecp(rt_tbls) and (al_len(rt_tbls) >= 22)):
        return al_at(rt_tbls, 20)
    else:
        m = xav_rt_tbl(rt_tbls, 15, None)
        if ((not (m is None)) and (fn_name in m)):
            return m.get(fn_name)
        else:
            return 0

# True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
# frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
# word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
# stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
# either through a frame address of unknown offset or a SIB frame base or index.
# local
def xav_amir_link_load_p(ins: list[Any], mkind: int, base: int, disp: int, width: int, rsp: int, framed: bool, rbp_saved: bool, fpm: XaiFpMap, t2_in_b: int) -> bool:
    if al_num_eq(mkind, 6):
        return (
            al_bool((not (xav_fp_base_ea(base, rsp, framed, fpm) is None))) or
            al_bool((not (xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm) is None)))
        )
    elif (not (al_num_eq(mkind, 1) or al_num_eq(mkind, 2))):
        return None
    else:
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (be is None):
            return None
        elif (not numberp(be)):
            return True
        else:
            lo = al_wrap((be + disp))
            hi = al_wrap((lo + width))
            return (
                True
                if ((hi > 8) and ((lo < 8) or (hi > al_wrap((8 + t2_in_b)))))
                else ((al_bool((lo < 0)) and al_bool((hi > -8))) if al_truthy(rbp_saved) else None)
            )

# Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
# may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
# loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
# local
def xav_amir_link_taint_fpm(f: XaiFpMap, ins: list[Any], op: int, mkind: int, base: int, disp: int, width: int, rsp: int, framed: bool, rbp_saved: bool, fpm: XaiFpMap, t2_in_b: int) -> XaiFpMap:
    if ((al_num_eq(mkind, 1) or
            (al_num_eq(mkind, 6) and (not (al_num_eq(op, 196) or al_num_eq(op, 197) or al_num_eq(op, 210))))) and
        (not al_num_eq(xav_i1(ins), 4)) and
        (not al_num_eq(xav_i1(ins), 5)) and
        al_truthy(xav_amir_link_load_p(ins, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, t2_in_b))):
        return map_put(f, xav_i1(ins), sym("raw"))
    else:
        return f

# Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
# post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
# and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
def xav_amir_step_inst(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Any, code_lbls: XaiStrSet, need: int):
    if ((not al_num_eq((al_at(st, 13) & 144115188075855872), 0)) and
        al_truthy((
            lambda op0:
                (
                    al_bool(al_num_eq(op0, 5)) or
                    (al_bool(al_num_eq(op0, 6)) or (al_bool(al_num_eq(op0, 76)) or al_bool(al_num_eq(op0, 140))))
                )
        )(head(ins))) and
        al_truthy((lambda cc0: al_bool((not (al_equal(cc0, "b") or al_equal(cc0, "ae")))))(xav_i1(ins)))):
        return (None, st, (fn_name + "@" + str(idx) + ": condition code '" + str(xav_i1(ins)) + "' reads non-CF flag after bt-rr (op 263)"))
    else:
        op = head(ins)
        rsp = al_at(st, 0)
        nslots = al_at(st, 1)
        flags = al_at(st, 2)
        rslots = al_at(st, 6)
        soffs = al_at(st, 7)
        fpm = al_at(st, 10)
        framed = xav_flag_pm(flags, 1)
        has_pushi = xav_flag_pm(flags, 2)
        rbp_saved = xav_flag_pm(flags, 4)
        rmask, wmask, _xrm, _xwm = xav_amir_rw_masks(ins)
        mkind, base, disp, width = xav_amir_mem_info(ins)
        sw = (((rmask & 65535) | al_wrap(((wmask & 65535) << 16))) | (al_wrap(((need & 3) << 32)) | 17179869184))
        is_wr = (al_bool(al_num_eq(mkind, 3)) or (al_bool(al_num_eq(mkind, 4)) or al_bool(al_num_eq(mkind, 5))))
        is_flt = al_bool(al_num_eq(mkind, 5))
        is_sib_wr = al_bool(al_num_eq(mkind, 7))
        is_bd = (al_bool((mkind >= 1)) and al_bool((mkind <= 5)))
        be = (xav_fp_base_ea(base, rsp, framed, fpm) if (al_truthy(is_bd) or al_truthy(is_sib_wr)) else None)
        fb = numberp(be)
        fea = (al_wrap((be + disp)) if al_truthy(fb) else 0)
        rbp_off = al_wrap((fea + 8))
        rbp_end = al_wrap((rbp_off + width))
        gc_lo = al_wrap((-8 * al_wrap((nslots + 1))))
        nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
        gc_hi = al_wrap((-8 * al_wrap((nhi + 1))))
        is_uncounted_cs_save = (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda sreg:
                                        (
                                            (
                                                al_bool((not al_num_eq(xav_amir_cs_saved_bit(sreg), 0))) and
                                                (
                                                    al_bool((not al_truthy(xav_flag_pm(flags, xav_amir_cs_saved_bit(sreg))))) and
                                                    al_bool((not al_truthy(xav_flag_pm(flags, xav_amir_cs_dirty_bit(sreg)))))
                                                )
                                            ) or
                                            (
                                                (al_bool(al_num_eq(sreg, 12)) or al_bool(al_num_eq(sreg, 13))) and
                                                (
                                                    al_bool(al_num_eq(disp, xav_amir_nhr_exp_off(fpm, sreg))) and
                                                    (
                                                        al_bool((not al_num_eq(disp, 0))) and
                                                        (
                                                            al_bool((not al_truthy(xav_amir_nhr_saved_p(fpm, sreg)))) and
                                                            al_bool((not al_truthy(xav_amir_nhr_reg_dirty_p(fpm, sreg))))
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                )(xav_i3(ins))
                                if (disp < 0)
                                else None
                            )
                            if al_num_eq(base, 5)
                            else None
                        )
                        if al_num_eq(op, 3)
                        else None
                    )
                    if al_num_eq(nslots, 0)
                    else None
                )
                if al_truthy(has_pushi)
                else None
            )
            if al_truthy(framed)
            else None
        )
        if (al_num_eq(op, 46) or
            al_num_eq(op, 47) or
            al_num_eq(op, 48) or
            al_num_eq(op, 49) or
            al_num_eq(op, 50)):
            return (None, st, (fn_name + "@" + str(idx) + ": data pseudo-op " + str(op) + " reached by control flow"))
        elif (al_num_eq(op, 142) and al_eq(xav_i1(ins), 5) and al_eq(xav_i2(ins), -8)):
            cok, cst, cerr = xav_amir_count_store(ins, st, fn_name, idx)
            if al_truthy(cok):
                return (True, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, cst), None)
            else:
                return (None, cst, cerr)
        elif (al_truthy(xav_flag_pm(flags, 1024)) and
            al_truthy(framed) and
            (al_num_eq(mkind, 1) or
                al_num_eq(mkind, 2) or
                al_num_eq(op, 72) or
                al_num_eq(op, 73) or
                al_num_eq(op, 74)) and
            al_truthy(fb) and
            (meta_ngc > 0) and
            al_truthy(xav_amir_uninit_gc_read_p(rslots, rbp_off, width, meta_ngc))):
            return (None, st, (fn_name + "@" + str(idx) + ": read of a GC slot never written or left unscanned across a GC call"))
        elif (al_truthy(xav_flag_pm(flags, 1024)) and
            al_truthy(framed) and
            al_num_eq(op, 19) and
            (meta_ngc > 0) and
            al_truthy(xav_amir_uninit_gc_read_p(rslots, al_wrap((rsp + 8)), 8, meta_ngc))):
            return (None, st, (fn_name + "@" + str(idx) + ": read of a GC slot never written or left unscanned across a GC call"))
        elif (al_truthy(xav_flag_pm(flags, 1024)) and
            al_truthy(framed) and
            (meta_ngc > 0) and
            (not (xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo) is None))):
            loff = xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo)
            return (None, st, (fn_name + "@" + str(idx) + ": address of GC slot [rbp" + str(loff) + "] escapes outside the counted window (nslots=" + str(nslots) + ")"))
        elif (al_num_eq(mkind, 2) and
            (al_len(fpm) > 0) and
            al_truthy(xav_fpm_tc_stack_load_p(fpm, base, disp, width))):
            return (None, st, (fn_name + "@" + str(idx) + ": frame-derived address escapes into an XMM register"))
        elif (al_num_eq(mkind, 2) and
            (al_len(fpm) > 0) and
            al_truthy(xav_fpm_tc_ptr_load_p(fpm, base, disp, width))):
            return (None, st, (fn_name + "@" + str(idx) + ": thread-context address escapes into an XMM register"))
        elif (al_num_eq(mkind, 2) and
            (al_len(fpm) > 0) and
            (al_truthy(xav_amir_llbl_reg_p(fpm, base)) or
                al_truthy(xav_tc_handler_load_p(xav_fpm_tc_prov(fpm, base), disp, width)))):
            return (None, st, (fn_name + "@" + str(idx) + ": local code label escapes into an XMM register"))
        elif ((al_num_eq(op, 196) or al_num_eq(op, 197) or al_num_eq(op, 210)) and
            al_truthy(xav_amir_xidx_taint_p(fpm, rsp, framed, xav_i2(ins), xav_i3(ins)))):
            return (None, st, (fn_name + "@" + str(idx) + ": frame, thread-context or code-label word escapes into an XMM register"))
        elif (al_truthy(is_sib_wr) and (not (be is None))):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden SIB store via " + xav_reg_name(base)))
        elif (al_truthy(is_sib_wr) and (not (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) is None))):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden SIB store with frame-derived index"))
        elif (al_truthy(is_bd) and (not al_truthy(framed)) and al_truthy(fb) and (fea < rsp)):
            return (None, st, (fn_name + "@" + str(idx) + ": unframed access [" + xav_reg_name(base) + "+" + str(disp) + "] below rsp"))
        elif (al_truthy(is_bd) and
            (not al_truthy(framed)) and
            al_truthy(is_wr) and
            al_truthy(fb) and
            al_truthy((
                al_bool((al_wrap((fea + width)) > -8))
                if al_truthy(rbp_saved)
                else al_bool((al_wrap((fea + width)) > 0))
            ))):
            return (None, st, (fn_name + "@" + str(idx) + ": unframed write overlaps saved rbp/caller frame"))
        elif (al_truthy(is_bd) and (not al_truthy(framed)) and al_truthy(is_wr) and al_num_eq(base, 5)):
            return (None, st, (fn_name + "@" + str(idx) + ": unframed write through caller [rbp+" + str(disp) + "]"))
        elif (al_truthy(is_bd) and
            (not al_truthy(framed)) and
            al_truthy(is_wr) and
            al_truthy(fb) and
            (not (soffs is None)) and
            al_truthy(xav_amir_soffs_overlap_p(soffs, fea, al_wrap((fea + width))))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 write overwrites saved callee-saved register slot"))
        elif (al_truthy(is_bd) and
            (not al_truthy(framed)) and
            (al_num_eq(mkind, 1) or al_num_eq(mkind, 2)) and
            al_truthy(fb) and
            (not (soffs is None)) and
            al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, fea, al_wrap((fea + width))))):
            return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: unframed read of saved heap-register slot"))
        elif ((al_num_eq(mkind, 1) or al_num_eq(mkind, 2) or al_num_eq(mkind, 6)) and
            (not al_equal(xav_amir_nhr_stack_read_err(ins, mkind, base, disp, width, be, rsp, framed, rbp_saved, soffs, fpm, rt_tbls, fn_name), ""))):
            return (None, st, (fn_name + "@" + str(idx) + ": " + xav_amir_nhr_stack_read_err(ins, mkind, base, disp, width, be, rsp, framed, rbp_saved, soffs, fpm, rt_tbls, fn_name)))
        elif (al_truthy(is_wr) and al_eq(be, sym("raw"))):
            return (None, st, (fn_name + "@" + str(idx) + ": store through frame-derived address of unknown offset"))
        elif (al_truthy(is_bd) and al_truthy(framed) and al_truthy(fb) and (fea < rsp)):
            return (None, st, (fn_name + "@" + str(idx) + ": frame access below current rsp"))
        elif (al_truthy(is_bd) and
            al_truthy(framed) and
            al_truthy(is_wr) and
            al_truthy(fb) and
            (rbp_end > -8)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)"))
        elif (al_truthy(is_bd) and
            al_truthy(framed) and
            al_truthy(is_wr) and
            al_truthy(fb) and
            (not al_truthy(is_uncounted_cs_save)) and
            al_truthy(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 write overwrites saved callee-saved register slot"))
        elif (al_truthy(is_bd) and
            al_truthy(framed) and
            al_truthy(has_pushi) and
            al_truthy(is_flt) and
            al_truthy(fb) and
            (nhi > 0) and
            (rbp_off < -8) and
            (rbp_end > gc_hi)):
            return (None, st, (fn_name + "@" + str(idx) + ": R2 violation: unboxed float/SIMD write overlaps GC-root slots"))
        elif (al_num_eq(mkind, 2) and
            al_truthy(xav_amir_link_load_p(ins, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, xav_amir_fn_t2_in_b(rt_tbls, fn_name)))):
            return (None, st, (fn_name + "@" + str(idx) + ": saved frame link escapes into an XMM register"))
        else:
            return xav_amir_step_regs(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, is_jtbl_last, l2b, rt_tbls, code_lbls, rmask, wmask, (mkind | (al_wrap((base << 4)) | (al_wrap((width << 10)) | (65536 if al_truthy(is_uncounted_cs_save) else 0)))), disp, be, sw)

# Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix.
# local
def xav_amir_step_regs_err(ins: list[Any], prev_ins, st: XaiAmirSt, l2b: XaiStrIntMap, mkind: int, base: int, disp: int, width: int, be, raw_mv_p: bool) -> str:
    op = head(ins)
    rsp = al_at(st, 0)
    framed = xav_flag_pm(al_at(st, 2), 1)
    vk = al_at(st, 5)
    fpm = al_at(st, 10)
    fpm_ne = al_bool((not al_truthy(xav_fpm_bare_p(fpm))))
    is_bd = (al_bool((mkind >= 1)) and al_bool((mkind <= 5)))
    is_wr = (al_bool(al_num_eq(mkind, 3)) or (al_bool(al_num_eq(mkind, 4)) or al_bool(al_num_eq(mkind, 5))))
    is_sib_wr = al_bool(al_num_eq(mkind, 7))
    esc_err = xav_amir_escape_err(ins, rsp, framed, fpm)
    if (not al_equal(esc_err, "")):
        return esc_err
    elif (al_truthy(fpm_ne) and (not al_equal(xav_amir_tc_escape_err(ins, fpm), ""))):
        return xav_amir_tc_escape_err(ins, fpm)
    elif (al_truthy(fpm_ne) and
        al_truthy(is_bd) and
        al_truthy(is_wr) and
        (not al_equal(xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b)), ""))):
        return xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b))
    elif (al_truthy(raw_mv_p) and
        al_truthy(fpm_ne) and
        al_truthy(is_bd) and
        al_truthy(is_wr) and
        al_truthy((
            lambda tcbp:
                (
                    pairp(tcbp) and
                    (
                        al_eq(head(tcbp), sym("tcb")) and
                        (
                            numberp(tail(tcbp)) and
                            (
                                numberp(disp) and
                                (
                                    al_bool((disp >= -1000000000)) and
                                    (
                                        al_bool((disp <= 1000000000)) and
                                        (
                                            al_bool((al_wrap((tail(tcbp) + disp)) < 264)) and
                                            al_bool((al_wrap((al_wrap((tail(tcbp) + disp)) + width)) > 216))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
        )(xav_fpm_tc_prov(fpm, base)))):
        return "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    elif (al_truthy(fpm_ne) and
        al_truthy(is_sib_wr) and
        ((not (xav_fpm_tc_prov(fpm, base) is None)) or
            (not (xav_fpm_tc_prov(fpm, xav_i2(ins)) is None)))):
        return "forbidden SIB store into the thread context"
    elif (not al_equal(xav_amir_implicit_mem_err(ins, fpm), "")):
        return xav_amir_implicit_mem_err(ins, fpm)
    elif ((al_truthy(fpm_ne) and al_truthy(is_wr) and al_truthy(xav_amir_llbl_reg_p(fpm, base))) or
        (al_truthy(fpm_ne) and
            al_truthy(is_sib_wr) and
            (al_truthy(xav_amir_llbl_reg_p(fpm, base)) or al_truthy(xav_amir_llbl_reg_p(fpm, xav_i2(ins))))) or
        (al_num_eq(op, 17) and al_truthy(xav_amir_code_ref_p(xav_i1(ins), l2b)))):
        return "store through a local code label or jump-table address"
    elif (al_truthy(fpm_ne) and
        ((al_truthy(is_wr) and al_truthy(xav_amir_elbl_reg_p(fpm, base))) or
            (al_truthy(is_sib_wr) and
                (al_truthy(xav_amir_elbl_reg_p(fpm, base)) or al_truthy(xav_amir_elbl_reg_p(fpm, xav_i2(ins))))))):
        return "store through a rip-relative label address"
    elif (al_truthy(fpm_ne) and
        (((al_num_eq(mkind, 1) or al_num_eq(mkind, 2)) and al_truthy(xav_amir_elbl_reg_p(fpm, base))) or
            (al_num_eq(mkind, 6) and
                (al_truthy(xav_amir_elbl_reg_p(fpm, base)) or al_truthy(xav_amir_elbl_reg_p(fpm, xav_i3(ins))))))):
        return "load through a rip-relative label address"
    elif (al_truthy(fpm_ne) and (not al_equal(xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b), ""))):
        return xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b)
    elif (al_truthy(fpm_ne) and
        al_truthy((
            lambda tcbp:
                al_bool((not al_equal(xav_amir_elbl_escape_err(ins, be, tcbp, fpm), "")))
        )((xav_fpm_tc_prov(fpm, base) if (al_truthy(is_bd) and al_truthy(is_wr)) else None)))):
        return xav_amir_elbl_escape_err(
            ins,
            be,
            (xav_fpm_tc_prov(fpm, base) if (al_truthy(is_bd) and al_truthy(is_wr)) else None),
            fpm
        )
    elif (al_num_eq(op, 71) or al_num_eq(op, 150)):
        return xav_amir_root_word_store_err(ins, xav_i1(ins), 8, vk)
    elif (al_truthy(fpm_ne) and
        al_truthy(is_bd) and
        al_truthy(is_wr) and
        al_truthy((
            lambda tcbp:
                (
                    pairp(tcbp) and
                    (
                        al_eq(head(tcbp), sym("tcb")) and
                        (
                            numberp(tail(tcbp)) and
                            (numberp(disp) and (al_bool((disp >= -1000000000)) and al_bool((disp <= 1000000000))))
                        )
                    )
                )
        )(xav_fpm_tc_prov(fpm, base)))):
        return xav_amir_root_word_store_err(ins, al_wrap((tail(xav_fpm_tc_prov(fpm, base)) + disp)), width, vk)
    else:
        return ""

# Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
# in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
# written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
# local
def xav_amir_nhr_read_ok_p(ins: list[Any], prev_ins, op: int, r: int, framed: bool, rbp_saved: bool, meta_ngc: int, flags: int, fpm: XaiFpMap, soffs, is_uncounted_cs_save: bool) -> bool:
    return al_or(
        (al_bool(al_num_eq(xav_i3(ins), r)) if al_truthy(is_uncounted_cs_save) else None),
        lambda: al_or(
            (
                (
                    xav_amir_compact_push_cs_p(r, framed, rbp_saved, meta_ngc, flags, fpm, soffs, True)
                    if al_num_eq(xav_i1(ins), r)
                    else None
                )
                if al_num_eq(op, 18)
                else None
            ),
            lambda: al_or(
                (
                    (xav_amir_nhr_saved_p(fpm, r) if al_num_eq(xav_i2(ins), r) else None)
                    if al_num_eq(op, 140)
                    else None
                ),
                lambda: al_or(
                    (
                        (xav_amir_nhr_saved_p(fpm, r) if al_num_eq(xav_i1(ins), r) else None)
                        if al_truthy(xav_amir_setcc_zext_p(ins, prev_ins))
                        else None
                    ),
                    lambda: al_or(
                        (
                            (
                                (xav_amir_nhr_saved_p(fpm, r) if (not al_num_eq(xav_i2(ins), r)) else None)
                                if al_num_eq(xav_i1(ins), r)
                                else None
                            )
                            if (al_num_eq(op, 78) or al_num_eq(op, 139))
                            else None
                        ),
                        lambda: al_or(
                            (
                                (xav_amir_nhr_saved_p(fpm, r) if al_num_eq(xav_i2(ins), r) else None)
                                if al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins))
                                else None
                            ),
                            lambda: (
                                (
                                    al_bool((not al_truthy(xav_amir_nhr_reg_partial_p(fpm, r))))
                                    if al_truthy(xav_amir_nhr_reg_dirty_p(fpm, r))
                                    else None
                                )
                                if al_truthy(xav_amir_nhr_saved_p(fpm, r))
                                else None
                            )
                        )
                    )
                )
            )
        )
    )

# Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
# in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
# same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
# save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
# local
def xav_amir_nhr_read_err(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, rt_tbls: Any, rmask: int, is_uncounted_cs_save: bool) -> str:
    if (al_num_eq((rmask & 12288), 0) or (not al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name)))):
        return ""
    else:
        op = head(ins)
        flags = al_at(st, 2)
        framed = xav_flag_pm(flags, 1)
        rbp_saved = xav_flag_pm(flags, 4)
        fpm = al_at(st, 10)
        soffs = al_at(st, 7)
        bad12 = (
            al_bool((not al_num_eq((rmask & 4096), 0))) and
            al_bool((not al_truthy(xav_amir_nhr_read_ok_p(ins, prev_ins, op, 12, framed, rbp_saved, meta_ngc, flags, fpm, soffs, is_uncounted_cs_save))))
        )
        bad13 = (
            al_bool((not al_num_eq((rmask & 8192), 0))) and
            al_bool((not al_truthy(xav_amir_nhr_read_ok_p(ins, prev_ins, op, 13, framed, rbp_saved, meta_ngc, flags, fpm, soffs, is_uncounted_cs_save))))
        )
        if al_truthy(bad12):
            return (fn_name + "@" + str(idx) + ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function")
        elif al_truthy(bad13):
            return (fn_name + "@" + str(idx) + ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function")
        else:
            return ""

# R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
# registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
# or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
# the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
# the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
# a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
# exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
# why.
# local
def xav_amir_nhr_stack_read_err(ins: list[Any], mkind: int, base: int, disp: int, width: int, be, rsp: int, framed: bool, rbp_saved: bool, soffs, fpm: XaiFpMap, rt_tbls: Any, fn_name: str) -> str:
    sib = al_bool(al_num_eq(mkind, 6))
    if (al_truthy((
            (
                al_bool((xav_fp_base_ea(base, rsp, framed, fpm) is None)) and
                al_bool((xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm) is None))
            )
            if al_truthy(sib)
            else al_bool((be is None))
        )) or
        (not al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name)))):
        return ""
    elif al_truthy(sib):
        return "R4 violation: SIB load through a frame register in no-heap-regs function"
    elif (not numberp(be)):
        return "R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    else:
        fea = al_wrap((be + disp))
        lo = (al_wrap((fea + 8)) if al_truthy(framed) else fea)
        if ((al_wrap((fea + width)) > 8) and
            ((fea < 8) or (al_wrap((fea + width)) > al_wrap((8 + xav_amir_fn_t2_in_b(rt_tbls, fn_name)))))):
            return "R4 violation: no-heap-regs function reads its caller's frame"
        elif (al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_wrap((lo + width)))) and
            (not (al_num_eq(head(ins), 2) and
                al_num_eq(base, 5) and
                al_truthy((
                    lambda d:
                        (
                            (al_bool(al_num_eq(d, 12)) and al_bool(al_num_eq(disp, al_at(soffs, 1)))) or
                            (al_bool(al_num_eq(d, 13)) and al_bool(al_num_eq(disp, al_at(soffs, 2))))
                        )
                )(xav_i1(ins))))) and
            (not al_truthy(xav_amir_nhr_lane_load_p(ins, soffs, lo)))):
            return "R4 violation: read of saved heap-register slot in no-heap-regs function"
        elif (al_truthy(rbp_saved) and (fea < 0) and (al_wrap((fea + width)) > -8)):
            return "R4 violation: no-heap-regs function reads its saved rbp"
        else:
            return ""

# True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
# byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
# `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
# local
def xav_amir_nhr_lane_load_p(ins: list[Any], soffs, lo: int) -> bool:
    return (
        al_bool(al_num_eq(head(ins), 2)) and
        al_bool((not al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_wrap((lo + 1))))))
    )

# "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
# keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
# out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
# local
def xav_amir_nhr_slot_lane_err(ins: list[Any], st: XaiAmirSt, a: int, imap: XaiInstVec, idx: int, rt_tbls: Any, fn_name: str) -> str:
    soffs = al_at(st, 7)
    k = (8 if al_truthy(xav_flag_pm(al_at(st, 2), 1)) else 0)
    in_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name)
    if ((soffs is None) or
        (not al_truthy(in_nhr)) or
        (not al_truthy(xav_amir_nhr_lane_load_p(ins, soffs, al_wrap((a + k))))) or
        (not al_truthy(xav_amir_soffs_r1213_overlap_p(soffs, al_wrap((a + k)), al_wrap((a + al_wrap((k + 8)))))))):
        return ""
    else:
        o12 = al_at(soffs, 1)
        o13 = al_at(soffs, 2)
        r12 = (None if al_num_eq(o12, 0) else cons(al_wrap((o12 - k)), al_wrap((al_wrap((o12 - k)) + 8))))
        r13 = (None if al_num_eq(o13, 0) else cons(al_wrap((o13 - k)), al_wrap((al_wrap((o13 - k)) + 8))))
        u = ([r13] if (r12 is None) else ([r12] if (r13 is None) else ([r12, r13] if (head(r12) < head(r13)) else [r13, r12])))
        if al_truthy(xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx)):
            return ""
        else:
            return "R4 violation: read of saved heap-register slot in no-heap-regs function"

# R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
# (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
# caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
# load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
# load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
# stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
# and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
# written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
# never reach anything but bits shifted out at once.
# local
def xav_amir_stack_read_err(ins: list[Any], op: int, st: XaiAmirSt, imap: XaiInstVec, idx: int, rt_tbls: Any, fn_name: str) -> str:
    mkind, base, disp, width = xav_amir_mem_info(ins)
    rsp = al_at(st, 0)
    framed = xav_flag_pm(al_at(st, 2), 1)
    fpm = al_at(st, 10)
    be = (
        xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_num_eq(mkind, 1) or
            al_num_eq(mkind, 2) or
            al_num_eq(op, 72) or
            al_num_eq(op, 73) or
            al_num_eq(op, 74))
        else None
    )
    a = (rsp if al_num_eq(op, 19) else (al_wrap((be + disp)) if numberp(be) else None))
    w = (8 if al_num_eq(op, 19) else width)
    u = (None if (a is None) else xav_fpm_us(fpm))
    if (al_num_eq(mkind, 6) and
        ((not (xav_fp_base_ea(base, rsp, framed, fpm) is None)) or
            (not (xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm) is None)))):
        return "R4 violation: SIB load through a frame register"
    elif al_eq(be, sym("raw")):
        return "R4 violation: load through a frame address of unknown offset"
    elif (a is None):
        return ""
    elif (not al_equal(xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name), "")):
        return xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name)
    elif ((al_wrap((a + w)) > 8) and
        ((a < 8) or (al_wrap((a + w)) > al_wrap((8 + xav_amir_fn_t2_in_b(rt_tbls, fn_name)))))):
        return "R4 violation: load from the caller's frame above the return address"
    elif (al_wrap((a + w)) > 8):
        return ""
    elif ((u is None) or (not al_truthy(xav_us_hit_p(u, a, al_wrap((a + w)))))):
        return ""
    elif (al_num_eq(op, 2) and al_truthy(xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx))):
        return ""
    else:
        return "R4 violation: read of stack bytes this frame has not written since allocating them"

# True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
# next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
# integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
# local
def xav_amir_us_shift_out_p(u, a: int, d: int, imap: XaiInstVec, idx: int) -> bool:
    return (
        (
            lambda i1:
                (
                    (
                        (
                            (
                                (
                                    xav_amir_flags_dead_p(imap, al_wrap((idx + 2)), 16)
                                    if (xav_i2(i1) >= al_wrap((64 - al_wrap((8 * xav_us_first_hit(u, a, al_wrap((a + 8))))))))
                                    else None
                                )
                                if (xav_i2(i1) <= 63)
                                else None
                            )
                            if al_truthy(fixnump(xav_i2(i1)))
                            else None
                        )
                        if al_equal(xav_i1(i1), d)
                        else None
                    )
                    if al_num_eq(head(i1), 34)
                    else None
                )
        )(al_at(imap, al_wrap((idx + 1))))
        if (al_wrap((idx + 1)) < al_len(imap))
        else None
    )

# True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
# xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
# call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
# leaves undefined reaches any observer.
# local
def xav_amir_flags_dead_p(imap: XaiInstVec, i: int, n: int) -> bool:
    if ((i >= al_len(imap)) or (n <= 0)):
        return None
    else:
        op = head(al_at(imap, i))
        if (((op >= 10) and (op <= 13)) or ((op >= 22) and (op <= 28)) or ((op >= 31) and (op <= 33))):
            return True
        elif (al_num_eq(op, 0) or
            ((op >= 5) and (op <= 9)) or
            al_num_eq(op, 21) or
            al_num_eq(op, 29) or
            al_num_eq(op, 30) or
            al_num_eq(op, 53) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60) or
            al_num_eq(op, 76) or
            al_num_eq(op, 140)):
            return None
        else:
            return xav_amir_flags_dead_p(imap, al_wrap((i + 1)), al_wrap((n - 1)))

# fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
# adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
# included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
# readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
# local
def xav_amir_us_step(ins: list[Any], op: int, mkind: int, base: int, disp: int, width: int, rsp: int, framed: bool, fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap:
    u0 = xav_fpm_us(fpm)
    if ((u0 is None) and (not al_num_eq(op, 12))):
        return fpm1
    else:
        k = (
            xav_i2(ins)
            if ((al_num_eq(op, 11) or al_num_eq(op, 12)) and
                al_num_eq(xav_i1(ins), 4) and
                al_truthy(fixnump(xav_i2(ins))) and
                (xav_i2(ins) > 0))
            else 0
        )
        u1 = (xav_us_add(u0, al_wrap((rsp - k)), rsp, None) if (al_num_eq(op, 12) and (k > 0)) else (None if (u0 is None) else (xav_us_cut(u0, al_wrap((rsp - 8)), rsp) if (al_num_eq(op, 18) or al_num_eq(op, 20)) else (xav_us_drop_below(u0, al_wrap((rsp + 8))) if al_num_eq(op, 19) else (xav_us_drop_below(u0, al_wrap((rsp + k))) if (al_num_eq(op, 11) and (k > 0)) else (xav_us_drop_below(u0, -8) if (al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 4) and al_num_eq(xav_i2(ins), 5)) else ((
            lambda be:
                (
                    xav_us_cut(u0, al_wrap((be + disp)), al_wrap((al_wrap((be + disp)) + width)))
                    if numberp(be)
                    else u0
                )
        )(xav_fp_base_ea(base, rsp, framed, fpm)) if (al_num_eq(mkind, 3) or al_num_eq(mkind, 4) or al_num_eq(mkind, 5)) else u0)))))))
        if (al_eq(u1, u0) and al_eq(fpm1, fpm)):
            return fpm1
        else:
            uf = xav_fpm_us(fpm1)
            if (al_eq(u1, uf) or al_equal(u1, uf)):
                return fpm1
            else:
                return xav_fpm_us_put(fpm1, u1)

# Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
# r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
# local
def xav_amir_step_regs(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Any, code_lbls: XaiStrSet, rmask: int, wmask: int, mi_bits: int, disp: int, be, sw: int):
    op = head(ins)
    rsp = al_at(st, 0)
    flags = al_at(st, 2)
    amask = al_at(st, 3)
    r12b = al_at(st, 4)
    fpm = al_at(st, 10)
    framed = xav_flag_pm(flags, 1)
    rbp_saved = xav_flag_pm(flags, 4)
    mkind = (mi_bits & 15)
    base = ((mi_bits >> 4) & 15)
    width = ((mi_bits >> 10) & 63)
    is_uncounted_cs_save = al_bool((not al_num_eq((mi_bits & 65536), 0)))
    rerr = (
        ""
        if (al_truthy(xav_fpm_bare_p(fpm)) and
            (not (al_num_eq(mkind, 3) or
                al_num_eq(mkind, 4) or
                al_num_eq(mkind, 5) or
                al_num_eq(mkind, 7) or
                al_num_eq(op, 17) or
                al_num_eq(op, 18) or
                al_num_eq(op, 53) or
                al_num_eq(op, 54) or
                al_num_eq(op, 55) or
                al_num_eq(op, 243) or
                al_num_eq(op, 244) or
                al_num_eq(op, 71) or
                al_num_eq(op, 79) or
                al_num_eq(op, 92) or
                al_num_eq(op, 150) or
                al_num_eq(op, 259))))
        else xav_amir_step_regs_err(ins, prev_ins, st, l2b, mkind, base, disp, width, be, xav_rt_in_raw_mv_p(rt_tbls, fn_name))
    )
    nhr_rerr = (
        xav_amir_nhr_read_err(ins, prev_ins, st, fn_name, idx, meta_ngc, rt_tbls, rmask, is_uncounted_cs_save)
        if al_equal(rerr, "")
        else ""
    )
    if (not al_equal(rerr, "")):
        return (None, st, (fn_name + "@" + str(idx) + ": " + rerr))
    elif ((not al_num_eq(xav_cd_dead(al_at(st, 13)), 0)) and
        (not al_equal(xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at(st, 13))), ""))):
        return (None, st, (fn_name + "@" + str(idx) + ": " + xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at(st, 13)))))
    elif ((not al_num_eq((al_at(st, 13) & 1048576), 0)) and
        (not al_equal(xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6)), ""))):
        return (None, st, (fn_name + "@" + str(idx) + ": " + xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6))))
    elif ((not al_num_eq((wmask & 8192), 0)) and (not al_truthy(xav_amir_nhr_saved_p(fpm, 13)))):
        return (None, st, (fn_name + "@" + str(idx) + ": forbidden write to nursery limit reg r13"))
    elif ((not al_num_eq((wmask & 4096), 0)) and
        (not al_truthy(xav_amir_nhr_saved_p(fpm, 12))) and
        (al_truthy(xav_rt_in_nhr_p(rt_tbls, fn_name)) or
            (not al_truthy(xav_amir_hp_r12_ok_p(ins, fpm, r12b))))):
        return (None, st, (fn_name + "@" + str(idx) + ": unauthorized write to nursery pointer r12"))
    elif (not al_equal(nhr_rerr, "")):
        return (None, st, nhr_rerr)
    elif ((not al_num_eq((wmask & 32), 0)) and
        (not ((al_num_eq(op, 1) and
                al_num_eq(xav_i1(ins), 5) and
                al_num_eq(xav_i2(ins), 4) and
                (not al_truthy(framed)) and
                al_num_eq(rsp, -8) and
                al_truthy(rbp_saved)) or
            (al_num_eq(op, 19) and
                al_num_eq(xav_i1(ins), 5) and
                al_truthy(rbp_saved) and
                al_num_eq(rsp, -8))))):
        return (None, st, (fn_name + "@" + str(idx) + ": unauthorized write to frame pointer rbp"))
    else:
        return xav_amir_step_cs(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, is_jtbl_last, l2b, rt_tbls, code_lbls, rmask, wmask, mi_bits, disp, sw)

# True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
# (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
# are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
# local
def xav_amir_compact_push_cs_p(r: int, framed: bool, rbp_saved: bool, meta_ngc: int, flags: int, fpm: XaiFpMap, soffs, in_mir_nhr: bool) -> bool:
    return (
        (
            (
                (
                    (
                        lambda csb:
                            ((
                                al_bool((not al_truthy(xav_flag_pm(flags, csb)))) and
                                al_bool((not al_truthy(xav_flag_pm(flags, xav_amir_cs_dirty_bit(r)))))
                            ) if (not al_num_eq(csb, 0)) else ((
                                (
                                    al_bool((not al_truthy(xav_amir_nhr_saved_p(fpm, r)))) and
                                    al_bool((not al_truthy(xav_amir_nhr_reg_dirty_p(fpm, r))))
                                )
                                if al_truthy(in_mir_nhr)
                                else None
                            ) if (al_num_eq(r, 12) or al_num_eq(r, 13)) else None))
                    )(xav_amir_cs_saved_bit(r))
                    if al_num_eq(xav_amir_soffs_get(soffs, r), 0)
                    else None
                )
                if al_num_eq(meta_ngc, 0)
                else None
            )
            if (not al_truthy(rbp_saved))
            else None
        )
        if (not al_truthy(framed))
        else None
    )

# True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
# save slot at `entry_rsp + rsp` in an unframed function.
# local
def xav_amir_compact_pop_cs_p(op: int, r: int, framed: bool, rbp_saved: bool, rsp: int, soffs) -> bool:
    return (
        (
            (
                (
                    (
                        lambda o:
                            (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(o, rsp)))
                    )(xav_amir_soffs_get(soffs, r))
                    if (not (soffs is None))
                    else None
                )
                if (not al_truthy(rbp_saved))
                else None
            )
            if (not al_truthy(framed))
            else None
        )
        if al_num_eq(op, 19)
        else None
    )

# Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
# unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
# `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
# write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
# local
def xav_amir_nhr_step_cs(nhr_cs0: int, op: int, ins: list[Any], prev_ins, nz_bsx_p: bool, is_uncounted_cs_save: bool, is_cp_push: bool, is_cp_pop: bool, rm_dst: int, rm_off: int, soffs, w12: bool, w13: bool) -> int:
    sreg = (xav_i3(ins) if al_truthy(is_uncounted_cs_save) else (xav_i1(ins) if al_truthy(is_cp_push) else -1))
    c1 = ((nhr_cs0 | 17) if al_num_eq(sreg, 12) else ((nhr_cs0 | 34) if al_num_eq(sreg, 13) else nhr_cs0))
    r12_pop = (al_bool(al_num_eq(xav_i1(ins), 12)) if al_truthy(is_cp_pop) else None)
    r13_pop = (al_bool(al_num_eq(xav_i1(ins), 13)) if al_truthy(is_cp_pop) else None)
    r12_rm = (
        (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs, 1))
        if al_num_eq(rm_dst, 12)
        else None
    )
    r13_rm = (
        (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs, 2))
        if al_num_eq(rm_dst, 13)
        else None
    )
    partial_w = (
        al_bool(al_num_eq(op, 140)) or
        (
            (
                (al_bool(al_num_eq(op, 78)) or al_bool(al_num_eq(op, 139))) and
                al_bool((not al_truthy(nz_bsx_p)))
            ) or
            (al_bool(al_num_eq(op, 76)) and al_bool((not al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)))))
        )
    )
    c2 = ((c1 & (21 ^ -1)) if al_truthy(r12_pop) else (((c1 & (20 ^ -1)) | 16) if al_truthy(r12_rm) else ((
        (c1 | 20)
        if (al_truthy(partial_w) and (al_num_eq((c1 & 4), 0) or (not al_num_eq((c1 & 16), 0))))
        else ((c1 | 4) & (16 ^ -1))
    ) if (al_truthy(w12) and (not al_num_eq((c1 & 1), 0))) else c1)))
    if al_truthy(r13_pop):
        return (c2 & (42 ^ -1))
    elif al_truthy(r13_rm):
        return ((c2 & (40 ^ -1)) | 32)
    elif (al_truthy(w13) and (not al_num_eq((c2 & 2), 0))):
        if (al_truthy(partial_w) and (al_num_eq((c2 & 8), 0) or (not al_num_eq((c2 & 32), 0)))):
            return (c2 | 40)
        else:
            return ((c2 | 8) & (32 ^ -1))
    else:
        return c2

# Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
# saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
# local
def xav_amir_step_cs(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Any, code_lbls: XaiStrSet, rmask: int, wmask: int, mi_bits: int, disp: int, sw: int):
    op = head(ins)
    rsp = al_at(st, 0)
    flags = al_at(st, 2)
    amask = al_at(st, 3)
    r12b = al_at(st, 4)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    soffs = al_at(st, 7)
    aux = al_at(st, 8)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    framed = xav_flag_pm(flags, 1)
    rbp_saved = xav_flag_pm(flags, 4)
    mkind = (mi_bits & 15)
    base = ((mi_bits >> 4) & 15)
    width = ((mi_bits >> 10) & 63)
    is_bd = (al_bool((mkind >= 1)) and al_bool((mkind <= 5)))
    is_wr = (al_bool(al_num_eq(mkind, 3)) or (al_bool(al_num_eq(mkind, 4)) or al_bool(al_num_eq(mkind, 5))))
    is_uncounted_cs_save = al_bool((not al_num_eq((mi_bits & 65536), 0)))
    w_cs = (wmask & 49160)
    saved_cs_regs = ((8 if al_truthy(xav_flag_pm(flags, 8)) else 0) | ((16384 if al_truthy(xav_flag_pm(flags, 16)) else 0) | (32768 if al_truthy(xav_flag_pm(flags, 32)) else 0)))
    unsaved_w = (w_cs & (saved_cs_regs ^ 65535))
    if (not al_num_eq(unsaved_w, 0)):
        return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: write to unsaved callee-saved reg " + xav_reg_name(xav_first_bit_loop(unsaved_w, 0))))
    else:
        is_rm5 = (
            al_bool(al_num_eq(op, 2)) and
            (al_bool((not (soffs is None))) and al_bool(al_num_eq(xav_i2(ins), 5)))
        )
        rm_dst = (xav_i1(ins) if al_truthy(is_rm5) else -1)
        rm_off = (xav_i3(ins) if al_truthy(is_rm5) else 0)
        soffs0 = (xav_amir_soffs_put(soffs, xav_i3(ins), disp) if al_truthy(is_uncounted_cs_save) else soffs)
        is_rm_rest_3 = (
            (
                (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs0, 0))
                if al_num_eq(rm_dst, 3)
                else None
            )
            if al_num_eq(al_at(st, 1), 0)
            else None
        )
        soffs1 = (xav_amir_soffs_del(soffs0, 3) if al_truthy(is_rm_rest_3) else soffs0)
        in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name)
        fpm_bare = xav_fpm_bare_p(fpm)
        is_cp_push = (
            xav_amir_compact_push_cs_p(xav_i1(ins), framed, rbp_saved, meta_ngc, flags, fpm, soffs1, in_mir_nhr)
            if al_num_eq(op, 18)
            else None
        )
        is_cp_pop = (
            xav_amir_compact_pop_cs_p(op, xav_i1(ins), framed, rbp_saved, rsp, soffs1)
            if al_num_eq(op, 19)
            else None
        )
        is_rest_3 = al_or(
            (al_bool(al_num_eq(xav_i1(ins), 3)) if al_truthy(is_cp_pop) else None),
            lambda: (
                (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs0, 0))
                if al_num_eq(rm_dst, 3)
                else None
            )
        )
        is_rest_14 = al_or(
            (al_bool(al_num_eq(xav_i1(ins), 14)) if al_truthy(is_cp_pop) else None),
            lambda: (
                (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs1, 3))
                if al_num_eq(rm_dst, 14)
                else None
            )
        )
        is_rest_15 = al_or(
            (al_bool(al_num_eq(xav_i1(ins), 15)) if al_truthy(is_cp_pop) else None),
            lambda: (
                (lambda o: (al_bool((not al_num_eq(o, 0))) and al_bool(al_num_eq(rm_off, o))))(al_at(soffs1, 4))
                if al_num_eq(rm_dst, 15)
                else None
            )
        )
        f1 = (xav_flag_clr(flags, 64) if al_truthy(is_rest_3) else (xav_flag_set(flags, 64) if (not al_num_eq((wmask & 8), 0)) else flags))
        f2 = (xav_flag_clr(f1, 128) if al_truthy(is_rest_14) else (xav_flag_set(f1, 128) if (not al_num_eq((wmask & 16384), 0)) else f1))
        f3 = (xav_flag_clr(f2, 256) if al_truthy(is_rest_15) else (xav_flag_set(f2, 256) if (not al_num_eq((wmask & 32768), 0)) else f2))
        tcb_mv = (
            (
                (xav_amir_tcb_mv_write_p(fpm, base, disp, width) if (not al_truthy(fpm_bare)) else None)
                if al_truthy(is_wr)
                else None
            )
            if al_truthy(is_bd)
            else None
        )
        f3b = (
            xav_flag_clr(f3, 2048)
            if ((not al_num_eq((wmask & 512), 0)) or
                al_num_eq(op, 53) or
                ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
                    al_truthy((
                        lambda off:
                            (al_bool((not numberp(off))) or (al_bool((off > 200)) and al_bool((off < 216))))
                    )(xav_i1(ins)))) or
                al_truthy(tcb_mv))
            else f3
        )
        mv_cmov_p = (
            xav_amir_mv_cmov_ok_p(prev_ins, ins, (
                (xav_flag_pm(f3b, 16384) if al_truthy(xav_flag_pm(f3b, 8192)) else None)
                if al_truthy(xav_flag_pm(f3b, 4096))
                else None
            ), vk)
            if al_num_eq(op, 76)
            else None
        )
        f3c = (xav_flag_clr(f3b, 28672) if (al_num_eq(op, 18) or
            al_num_eq(op, 19) or
            al_num_eq(op, 20) or
            (not al_num_eq((wmask & 16), 0)) or
            ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
                al_truthy((lambda off: (numberp(off) and (al_bool((off > 208)) and al_bool((off < 232)))))(xav_i1(ins)))) or
            al_truthy(tcb_mv)) else (xav_flag_set(f3b, 8192) if (al_num_eq(op, 70) and
            al_num_eq(xav_i1(ins), 11) and
            al_num_eq(xav_i2(ins), 216) and
            al_truthy(xav_flag_pm(f3b, 4096))) else (
            lambda fc0:
                (
                    xav_flag_clr(fc0, 16384)
                    if ((not al_truthy(mv_cmov_p)) and (not al_num_eq((wmask & 262), 0)))
                    else fc0
                )
        )((xav_flag_clr(f3b, 8192) if (not al_num_eq((wmask & 2048), 0)) else f3b))))
        f4 = (xav_flag_set(f3c, xav_amir_cs_saved_bit(xav_i3(ins))) if (al_truthy(is_uncounted_cs_save) and (not al_num_eq(xav_amir_cs_saved_bit(xav_i3(ins)), 0))) else (xav_flag_clr(f3c, 8) if al_truthy(is_rm_rest_3) else f3c))
        w12 = al_bool((not al_num_eq((wmask & 4096), 0)))
        w13 = al_bool((not al_num_eq((wmask & 8192), 0)))
        nhr_cs0 = (0 if al_truthy(fpm_bare) else al_map_get_or(fpm, 39, 0))
        nhr_cs3 = xav_amir_nhr_step_cs(nhr_cs0, op, ins, prev_ins, xav_amir_bsx_nz_p(ins, fpm), is_uncounted_cs_save, is_cp_push, is_cp_pop, rm_dst, rm_off, soffs1, w12, w13)
        r12_borrowed_p = (in_mir_nhr if al_truthy(in_mir_nhr) else al_bool((not al_num_eq((nhr_cs3 & 5), 0))))
        notw = ((wmask ^ 65535) & 65535)
        am1 = (
            lambda a0:
                ((a0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 1) and (not al_num_eq((amask & xav_bitm(xav_i2(ins))), 0))) else ((a0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 14) and
                    (not al_num_eq((amask & xav_bitm(xav_i2(ins))), 0)) and
                    (xav_i3(ins) >= 0) and
                    al_num_eq((xav_i3(ins) & 7), 0)) else a0))
        )(((amask & (notw & (4096 ^ 65535))) if al_truthy(r12_borrowed_p) else ((amask & notw) | 4096)))
        b1 = (
            0
            if (al_truthy(w12) or al_truthy(r12_borrowed_p))
            else (
                lambda b0:
                    ((b0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 14) and
                        (not al_num_eq((amask & xav_bitm(xav_i2(ins))), 0)) and
                        (xav_i3(ins) > 0) and
                        al_num_eq((xav_i3(ins) & 7), 0)) else ((b0 | xav_bitm(xav_i1(ins))) if (al_num_eq(op, 11) and
                        (xav_i2(ins) > 0) and
                        al_num_eq((xav_i2(ins) & 7), 0) and
                        ((not al_num_eq((amask & xav_bitm(xav_i1(ins))), 0)) or
                            (not al_num_eq((r12b & xav_bitm(xav_i1(ins))), 0)))) else b0))
            )((r12b & notw))
        )
        aux0 = (aux if al_num_eq(wmask, 0) else xav_amir_step_aux(ins, prev_ins, prev_aux, st, wmask))
        aux1 = (
            xav_amir_fx_slot_load(aux0, ins, rsp, framed, rslots, fpm)
            if (al_num_eq(op, 2) and al_truthy(framed) and (not al_eq(rslots, 0)))
            else aux0
        )
        fpm1 = xav_amir_link_taint_fpm(xav_amir_step_fpm_inline(ins, prev_ins, op, rsp, framed, fpm, fpm_bare, l2b, rmask, wmask, code_lbls, nhr_cs3), ins, op, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, xav_amir_fn_t2_in_b(rt_tbls, fn_name))
        fpm1u = xav_amir_us_step(ins, op, mkind, base, disp, width, rsp, framed, fpm, fpm1)
        fpm1h = xav_amir_nz_step(
            ins,
            prev_ins,
            op,
            wmask,
            fpm,
            xav_amir_hp_step(ins, op, wmask, r12_borrowed_p, fpm, fpm1u)
        )
        nhr_seed = (
            0
            if al_num_eq(nhr_cs0, nhr_cs3)
            else ((4096 if (al_num_eq((nhr_cs0 & 1), 0) and (not al_num_eq((nhr_cs3 & 1), 0))) else 0) | (8192 if (al_num_eq((nhr_cs0 & 2), 0) and (not al_num_eq((nhr_cs3 & 2), 0))) else 0))
        )
        cd_in = al_at(st, 13)
        cd0 = (
            cd_in
            if (al_num_eq((cd_in & 2097151), 0) and (not (al_num_eq(op, 71) or al_num_eq(op, 150))))
            else xav_amir_clob_dead_step(
                ins,
                prev_ins,
                rsp,
                framed,
                rslots,
                fpm,
                cd_in,
                al_at(st, 11),
                al_at(st, 12),
                rmask,
                wmask
            )
        )
        cd0b = (cd0 if al_num_eq(nhr_seed, 0) else (cd0 | al_wrap((nhr_seed << 21))))
        cd1 = xav_amir_adr_cd_fast(
            ins,
            prev_ins,
            op,
            mkind,
            base,
            st,
            cd0b,
            fpm,
            amask,
            aux,
            rmask,
            wmask,
            code_lbls
        )
        if (al_num_eq(op, 18) or al_num_eq(op, 20) or al_num_eq(op, 19)):
            return xav_amir_step_push_pop(ins, prev_ins, st, fn_name, idx, meta_ngc, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1, in_mir_nhr)
        elif ((al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 5) and al_num_eq(xav_i2(ins), 4)) or
            (al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 4) and al_num_eq(xav_i2(ins), 5)) or
            (al_num_eq(op, 12) and al_num_eq(xav_i1(ins), 4)) or
            (al_num_eq(op, 11) and al_num_eq(xav_i1(ins), 4))):
            return xav_amir_step_rsp(ins, prev_ins, st, fn_name, idx, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1)
        elif (al_num_eq(op, 9) or al_num_eq(op, 59)):
            return xav_amir_step_call(ins, prev_ins, st, fn_name, idx, meta_ngc, rt_tbls, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1)
        else:
            return xav_amir_step_ctl(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, l2b, code_lbls, rt_tbls, (wmask | ((65536 if al_truthy(is_jtbl_last) else 0) | (131072 if al_truthy(mv_cmov_p) else 0))), f4, soffs1, am1, b1, aux1, fpm1h, cd1, sw)

# Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
# no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
# sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
# skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
# local
def xav_amir_step_pushi_pro(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: int, f4: int, soffs1, am1: int, b1: int, aux1: int, fpm1: XaiFpMap, cd1: int, in_mir_nhr: bool):
    imm = xav_i1(ins)
    nrsp = al_wrap((al_at(st, 0) - 8))
    hm = xav_amir_nhr_hdr_meta(imm)
    pfl = xav_hi_set(xav_flag_set(xav_flag_set(f4, 2), 512), (0 if (hm > 0) else imm))
    if ((hm > 0) and al_truthy(in_mir_nhr) and al_num_eq(meta_ngc, 0)):
        return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, 0, pfl, am1, b1, al_at(st, 5), al_at(st, 6), soffs1, aux1, al_at(st, 9), map_put(fpm1, 38, hm), al_at(st, 11), al_at(st, 12), cd1), None)
    elif al_num_eq((imm >> 8), 5921370):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: " + ("" if (hm > 0) else "malformed ") + "no-heap-regs frame header push-i " + str(imm) + (" outside no-heap-regs function" if (hm > 0) else "")))
    elif (imm < 0):
        return (None, st, (fn_name + "@" + str(idx) + ": negative prologue nslots " + str(imm)))
    elif (imm >= 65536):
        return (None, st, (fn_name + "@" + str(idx) + ": prologue push-i " + str(imm) + " is no GC slot count (the GC scans only counts below 65536)"))
    else:
        return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, imm, (xav_flag_set(pfl, 1024) if ((meta_ngc > 0) and (imm < meta_ngc)) else pfl), am1, b1, al_at(st, 5), al_at(st, 6), soffs1, aux1, al_at(st, 9), fpm1, al_at(st, 11), al_at(st, 12), cd1), None)

# Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
# pushed or popped slot's value kind.
# local
def xav_amir_step_push_pop(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: int, f4: int, soffs1, am1: int, b1: int, aux1: int, fpm1: XaiFpMap, cd1: int, in_mir_nhr: bool):
    op = head(ins)
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    flags = al_at(st, 2)
    amask = al_at(st, 3)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    aux = al_at(st, 8)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    rbp_saved = xav_flag_pm(flags, 4)
    in_gc_pro = xav_flag_pm(flags, 512)
    nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
    if al_num_eq(op, 18):
        r = xav_i1(ins)
        nrsp = al_wrap((rsp - 8))
        poff = al_wrap((nrsp + 8))
        if (al_num_eq(r, 5) and (al_truthy(framed) or (not al_num_eq(rsp, 0)) or al_truthy(rbp_saved))):
            return (None, st, (fn_name + "@" + str(idx) + ": non-canonical push rbp"))
        elif ((not al_truthy(framed)) and
            (al_num_eq(r, 12) or al_num_eq(r, 13)) and
            (not al_truthy(in_mir_nhr))):
            return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: unframed push of heap register " + xav_reg_name(r) + " outside no-heap-regs function"))
        elif (al_truthy(framed) and (not al_truthy(has_pushi)) and al_num_eq(rsp, -8)):
            return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: framed prologue must start with push-i nslots"))
        elif (al_truthy(framed) and
            al_truthy(has_pushi) and
            ((poff > -16) or al_truthy(xav_amir_soffs_overlap_p(soffs1, poff, al_wrap((poff + 8)))))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: push overwrites protected frame slot"))
        elif ((not al_truthy(framed)) and
            (not (soffs1 is None)) and
            al_truthy(xav_amir_soffs_overlap_p(soffs1, nrsp, al_wrap((nrsp + 8))))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: push overwrites protected frame slot"))
        else:
            csb = xav_amir_cs_saved_bit(r)
            is_pro_save = (
                (
                    (
                        (
                            (
                                (
                                    xav_amir_is_gc_slot_p(framed, has_pushi, nslots, poff)
                                    if (not al_truthy(xav_flag_pm(f4, csb)))
                                    else None
                                )
                                if (not al_num_eq(csb, 0))
                                else None
                            )
                            if (nslots > 0)
                            else None
                        )
                        if al_truthy(in_gc_pro)
                        else None
                    )
                    if al_truthy(has_pushi)
                    else None
                )
                if al_truthy(framed)
                else None
            )
            is_cp_save = xav_amir_compact_push_cs_p(r, framed, rbp_saved, meta_ngc, flags, fpm, soffs1, in_mir_nhr)
            nfl = (xav_flag_set(f4, 4) if (al_num_eq(r, 5) and
                (not al_truthy(framed)) and
                al_num_eq(rsp, 0) and
                (not al_truthy(rbp_saved))) else (xav_flag_set(f4, csb) if (al_truthy(is_pro_save) or (al_truthy(is_cp_save) and (not al_num_eq(csb, 0)))) else xav_flag_clr(f4, 512)))
            soffs2 = (xav_amir_soffs_put(soffs1, r, poff) if al_truthy(is_pro_save) else (xav_amir_soffs_put(soffs1, r, nrsp) if al_truthy(is_cp_save) else soffs1))
            nrslots = (
                (
                    lambda rk:
                        (xav_rs_put(rslots, poff, sym("adr")) if al_truthy(xav_amir_adr_reg_p(r, amask, aux, fpm, al_at(st, 13))) else (xav_rs_put(rslots, poff, True) if (al_num_eq(rk, 2) or al_num_eq(rk, 0)) else (xav_rs_put(
                            rslots,
                            poff,
                            (
                                sym("nfx")
                                if ((not al_truthy(xav_cd_np60_p(al_at(st, 13)))) or
                                    al_truthy(xav_amir_nfx_ptr_p(nfx, al_at(st, 13), r)))
                                else sym("nfx-nil")
                            )
                        ) if al_truthy(xav_nfx_p(nfx, r)) else xav_rs_del(rslots, poff))))
                )(xav_vk_get(vk, r))
                if (al_truthy(framed) and (not al_truthy(is_pro_save)) and (poff <= -16))
                else rslots
            )
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs2, aux1, (
                xav_nilsm_put(nfx, poff, (xav_nilm_p(nfx, r) if (not al_truthy(is_pro_save)) else None))
                if (al_truthy(framed) and (poff <= -16))
                else nfx
            ), fpm1, ubnds, um, cd1), None)
    elif al_num_eq(op, 20):
        imm = xav_i1(ins)
        nrsp = al_wrap((rsp - 8))
        poff = al_wrap((nrsp + 8))
        if (al_truthy(framed) and (not al_truthy(has_pushi)) and al_num_eq(rsp, -8)):
            return xav_amir_step_pushi_pro(ins, prev_ins, st, fn_name, idx, meta_ngc, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1, in_mir_nhr)
        elif ((al_truthy(framed) and
                al_truthy(has_pushi) and
                ((poff > -16) or al_truthy(xav_amir_soffs_overlap_p(soffs1, poff, al_wrap((poff + 8)))))) or
            ((not al_truthy(framed)) and
                (not (soffs1 is None)) and
                al_truthy(xav_amir_soffs_overlap_p(soffs1, nrsp, al_wrap((nrsp + 8)))))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: push-i overwrites protected frame slot"))
        else:
            nfl = xav_flag_clr(f4, 512)
            nrslots = (
                (xav_rs_put(
                    rslots,
                    poff,
                    (sym("nfx-nil") if al_truthy(xav_cd_np60_p(al_at(st, 13))) else sym("nfx"))
                ) if al_equal(imm, 7) else (xav_rs_del(rslots, poff) if al_equal((imm % 8), 0) else xav_rs_put(rslots, poff, True)))
                if (al_truthy(framed) and (poff <= -16))
                else rslots
            )
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs1, aux1, (xav_nilsm_put(nfx, poff, None) if (al_truthy(framed) and (poff <= -16)) else nfx), fpm1, ubnds, um, cd1), None)
    elif al_num_eq(op, 19):
        r = xav_i1(ins)
        nrsp = al_wrap((rsp + 8))
        is_cp_pop = xav_amir_compact_pop_cs_p(19, r, framed, rbp_saved, rsp, soffs1)
        if al_num_eq(r, 4):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden pop rsp"))
        elif (nrsp > 0):
            return (None, st, (fn_name + "@" + str(idx) + ": pop underflow (rsp > 0)"))
        elif (al_num_eq(r, 5) and ((not al_truthy(rbp_saved)) or (not al_num_eq(rsp, -8)))):
            return (None, st, (fn_name + "@" + str(idx) + ": non-canonical pop rbp"))
        elif (al_truthy(framed) and
            al_truthy((
                (
                    True
                    if (nrsp > -16)
                    else (
                        True
                        if ((nhi > 0) and (nrsp > al_wrap((-8 * al_wrap((nhi + 2))))))
                        else xav_amir_soffs_popped_p(soffs1, al_wrap((nrsp + 8)))
                    )
                )
                if al_truthy(has_pushi)
                else al_bool((nrsp > -8))
            ))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: pop rises into protected frame slot"))
        elif ((not al_truthy(framed)) and
            (not al_truthy(is_cp_pop)) and
            (not (soffs1 is None)) and
            al_truthy(xav_amir_soffs_popped_p(soffs1, nrsp))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"))
        elif (al_truthy(rbp_saved) and (not al_num_eq(r, 5)) and (nrsp > -8)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: pop rises above saved rbp slot"))
        else:
            poff = al_wrap((rsp + 8))
            rtag = (xav_rs_get(rslots, poff) if (al_truthy(framed) and (poff <= -16)) else None)
            nfl = (xav_flag_clr(f4, 35391) if al_num_eq(r, 5) else (xav_flag_clr(xav_flag_clr(f4, xav_amir_cs_saved_bit(r)), 512) if (al_truthy(is_cp_pop) and (not al_num_eq(xav_amir_cs_saved_bit(r), 0))) else xav_flag_clr(f4, 512)))
            nsoffs = (None if al_num_eq(r, 5) else (xav_amir_soffs_del(soffs1, r) if al_truthy(is_cp_pop) else soffs1))
            nrslots = (xav_rs_del(rslots, poff) if (al_truthy(framed) and (not al_eq(rtag, sym("adr")))) else rslots)
            pop_vk = (2 if (al_num_eq(r, 5) or (not al_truthy(framed))) else (2 if (poff > -16) else (1 if (al_eq(rtag, sym("nfx")) or al_eq(rtag, sym("nfx-nil")) or al_eq(rtag, sym("fx"))) else ((
                2
                if ((not al_truthy(xav_flag_pm(f4, 1024))) or
                    al_truthy(xav_cd_k57_p(al_at(st, 13))) or
                    al_truthy(xav_amir_is_gc_slot_p(framed, has_pushi, nhi, poff)))
                else 3
            ) if al_eq(rtag, sym("uninit")) else (2 if (not (rtag is None)) else 3)))))
            nnfx = xav_nilm_step_pop(nfx, r, framed, poff, rtag)
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, xav_vk_set(vk, r, pop_vk), nrslots, nsoffs, aux1, nnfx, (xav_amir_nhr_teardown_fpm(fpm1) if al_num_eq(r, 5) else fpm1), ubnds, um, cd1), None)
    else:
        return None

# Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k).
# local
def xav_amir_step_rsp(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, idx: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: int, f4: int, soffs1, am1: int, b1: int, aux1: int, fpm1: XaiFpMap, cd1: int):
    op = head(ins)
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    flags = al_at(st, 2)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    nfx = al_at(st, 9)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    rbp_saved = xav_flag_pm(flags, 4)
    gc_lo = al_wrap((-8 * al_wrap((nslots + 1))))
    nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
    if (al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 5) and al_num_eq(xav_i2(ins), 4)):
        return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(xav_flag_set(f4, 1), 32768), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
    elif (al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 4) and al_num_eq(xav_i2(ins), 5)):
        if (not (al_truthy(framed) and al_truthy(rbp_saved))):
            return (None, st, (fn_name + "@" + str(idx) + ": illegal mov rsp, rbp"))
        else:
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, -8, nslots, xav_flag_set(xav_flag_clr(f4, 2619), 32768), am1, b1, vk, 0, None, aux1, (nfx & 4294967295), xav_amir_nhr_teardown_fpm(fpm1), ubnds, um, cd1), None)
    elif (al_num_eq(op, 12) and al_num_eq(xav_i1(ins), 4)):
        k = xav_i2(ins)
        if (al_truthy(framed) and (not al_truthy(has_pushi)) and al_num_eq(rsp, -8)):
            return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: framed prologue missing push-i nslots"))
        elif ((k < 0) or (not al_num_eq((k & 7), 0))):
            return (None, st, (fn_name + "@" + str(idx) + ": invalid sub rsp, " + str(k)))
        else:
            nrsp = al_wrap((rsp - k))
            nrslots0 = (
                xav_amir_taint_gc_range(al_wrap((nrsp + 8)), al_wrap((rsp + 8)), gc_lo, rslots)
                if (al_truthy(framed) and al_truthy(has_pushi) and (nslots > 0))
                else rslots
            )
            nrslots = (
                xav_amir_uninit_below_window(al_wrap((nrsp + 8)), al_wrap((rsp + 8)), nslots, nrslots0, None)
                if al_truthy(framed)
                else nrslots0
            )
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, nrslots, soffs1, aux1, (
                xav_nilsm_clr_range(nfx, al_wrap((nrsp + 8)), al_wrap((rsp + 8)))
                if al_truthy(framed)
                else nfx
            ), fpm1, ubnds, um, cd1), None)
    elif (al_num_eq(op, 11) and al_num_eq(xav_i1(ins), 4)):
        k = xav_i2(ins)
        nrsp = al_wrap((rsp + k))
        if ((k < 0) or
            (not al_num_eq((k & 7), 0)) or
            (nrsp > 0) or
            (al_truthy(rbp_saved) and (nrsp > -8)) or
            ((not al_truthy(framed)) and
                (not (soffs1 is None)) and
                al_truthy(xav_amir_soffs_popped_p(soffs1, nrsp))) or
            (al_truthy(framed) and
                al_truthy((
                    (
                        True
                        if (nrsp > -16)
                        else (
                            True
                            if ((nhi > 0) and (nrsp > al_wrap((-8 * al_wrap((nhi + 2))))))
                            else xav_amir_soffs_popped_p(soffs1, al_wrap((nrsp + 8)))
                        )
                    )
                    if al_truthy(has_pushi)
                    else al_bool((nrsp > -8))
                )))):
            return (None, st, (fn_name + "@" + str(idx) + ": invalid add rsp, " + str(k)))
        else:
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, (
                xav_nilsm_clr_range(nfx, al_wrap((rsp + 8)), al_wrap((nrsp + 8)))
                if al_truthy(framed)
                else nfx
            ), fpm1, ubnds, um, cd1), None)
    else:
        return None

# Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary).
# local
def xav_amir_call_post_st(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, tgt, is_gc_call: bool, rt_tbls: Any, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: int, f4: int, soffs1, am1: int, b1: int, aux1: int) -> XaiAmirSt:
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    framed = xav_flag_pm(al_at(st, 2), 1)
    mir_ipra = xav_rt_tbl(rt_tbls, 13, None)
    is_wrs = al_equal(tgt, "rt_x64_wr_slow")
    ipra_call_p = (
        (
            (
                (
                    (al_bool((not (mir_ipra is None))) and al_bool((tgt in mir_ipra)))
                    if al_truthy(xav_rt_in_ipra_p(rt_tbls, fn_name))
                    else None
                )
                if stringp(tgt)
                else None
            )
            if al_num_eq(head(ins), 9)
            else None
        )
        if (not al_truthy(is_wrs))
        else None
    )
    w_ipra = (mir_ipra.get(tgt) if al_truthy(ipra_call_p) else 0)
    writes_rax = (
        al_bool((not al_truthy(is_wrs))) and
        (al_bool((not al_truthy(ipra_call_p))) or al_bool((not al_num_eq((w_ipra & 1), 0))))
    )
    gset, gclr, _xset, _xclr = (
    ((w_ipra & 4038), (1 if al_truthy(writes_rax) else 0), 0, 0)
    if al_truthy(ipra_call_p)
    else xav_call_clobber_masks(tgt, rt_tbls, xav_rt_tbl(rt_tbls, 8, {}))
)
    is_alloc_call = (al_equal(tgt, "rt_alloc") or al_equal(tgt, "rt_alloc_slow"))
    is_f64abi_tgt = (xav_str_ends_with_p(tgt, "$f64") if stringp(tgt) else None)
    is_user_call = (xav_mv_user_call_p(tgt) if (not al_truthy(is_f64abi_tgt)) else None)
    ret_vk = (
        2
        if (al_truthy(is_f64abi_tgt) or al_truthy(is_alloc_call) or al_truthy(xav_rt_i64_unbox_p(tgt)))
        else 1
    )
    vk0 = xav_vk_clobber_mask_loop(vk, gset, 0)
    vk1a = (xav_vk_set(vk0, 10, 2) if al_truthy(is_wrs) else (xav_vk_set(vk0, 0, ret_vk) if al_truthy(writes_rax) else vk0))
    vk1 = (
        xav_vk_set(xav_vk_set(xav_vk_set(vk1a, 2, 1), 1, 1), 8, 1)
        if (al_truthy(is_user_call) and
            (not al_truthy(ipra_call_p)) and
            (not al_equal(tgt, "rt_b_funcall")))
        else vk1a
    )
    in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name)
    r12_nhr_p = (
        in_mir_nhr
        if al_truthy(in_mir_nhr)
        else (al_bool((al_len(fpm) > 0)) and al_bool((not al_num_eq((al_map_get_or(fpm, 39, 0) & 5), 0))))
    )
    wcall = (gset | gclr)
    keep = ((wcall ^ 65535) & 65535)
    nam = ((4097 if al_truthy(is_alloc_call) else 4096) if al_truthy(is_gc_call) else ((am1 & keep) if al_truthy(is_wrs) else ((am1 & 49160) if al_truthy(r12_nhr_p) else ((am1 & 53256) | 4096))))
    nb1 = (0 if al_truthy(is_gc_call) else ((b1 & keep) if al_truthy(is_wrs) else (b1 & 53256)))
    naux_fx = (
        lambda fx_keep:
            (
                lambda cs_fx:
                    (
                        (cs_fx | 1)
                        if (al_truthy(xav_rt_fx_ret_p(tgt)) or
                            (al_truthy(writes_rax) and
                                (not al_truthy(is_f64abi_tgt)) and
                                stringp(tgt) and
                                al_truthy((
                                    lambda fxm:
                                        (al_bool((not (fxm is None))) and al_bool((xav_norm_callee_fn(tgt) in fxm)))
                                )(xav_rt_tbl(rt_tbls, 22, None)))))
                        else cs_fx
                    )
            )(((aux1 >> 16) & fx_keep))
    )((keep if al_truthy(is_wrs) else ((keep & 53199) if ((not al_truthy(ipra_call_p)) and
            stringp(tgt) and
            ((tgt in xav_rt_tbl(rt_tbls, 1, {})) or (tgt in xav_rt_tbl(rt_tbls, 2, {})))) else 49160)))
    naux = xav_amir_pack_aux(0, naux_fx, 0)
    nnfx0 = xav_nfx_clr_mask(nfx, (wcall | (1 if al_truthy(writes_rax) else 0)))
    nnfx = (xav_nfx_put(nnfx0, 0, xav_rt_nonfx_ret_p(tgt)) if al_truthy(writes_rax) else nnfx0)
    nfpm0 = (
        fpm
        if al_truthy(xav_fpm_bare_p(fpm))
        else xav_amir_llbl_clr(
            (
                xav_fpm_del_mask(fpm, wcall)
                if al_truthy(is_wrs)
                else xav_fpm_catch_changed(xav_fpm_del_mask(fpm, wcall))
            ),
            (wcall if al_truthy(is_wrs) else (0 if al_equal(tgt, "rt_tail_guard_chk") else gclr))
        )
    )
    nfpm = xav_amir_nz_step_call(
        (keep if al_truthy(is_wrs) else 49160),
        fpm,
        xav_amir_hp_step_call(tgt, fpm, nfpm0)
    )
    ncd = xav_amir_call_dead_cd(al_at(st, 13), tgt, gset, gclr)
    nfl_call = (
        lambda fc:
            (xav_flag_set(fc, 16384) if (al_truthy(is_user_call) and (not al_truthy(ipra_call_p))) else fc)
    )(xav_flag_clr(f4, 31232))
    nub, num = (({}, 0) if al_truthy(ipra_call_p) else ((ubnds, 0) if al_num_eq(um, 0) else xav_ubnd_del_mask(ubnds, um, wcall)))
    nst = xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, nfl_call, nam, nb1, vk1, (
        xav_amir_uninit_below_window(al_wrap((rsp + 8)), -8, nslots, rslots, True)
        if (al_truthy(is_gc_call) and al_truthy(framed) and al_truthy(xav_flag_pm(f4, 1024)))
        else rslots
    ), soffs1, naux, nnfx, nfpm, nub, num, ncd)
    if (al_truthy(ipra_call_p) and (not al_num_eq(((sw >> 32) & 2), 0))):
        fkeep = ((al_at(st, 14) | gset) & (4038 if al_truthy(writes_rax) else 4039))
        return xav_amir_st_cfi(nst, (al_at(nst, 14) | fkeep), al_at(nst, 15), al_at(nst, 16))
    else:
        return nst

# "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
# and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
# its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
# `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
# `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
# nothing may until `pop rbp` (flag 32768).
# local
def xav_amir_fp_hdr_err(st: XaiAmirSt, op: int, tgt, fn_name: str, idx: int) -> str:
    fl = al_at(st, 2)
    if (al_truthy(xav_flag_pm(fl, 1)) and
        (not al_truthy(xav_flag_pm(fl, 2))) and
        (not (al_num_eq(op, 9) and al_num_eq(al_at(st, 0), -8) and al_truthy(xav_trap_label_p(tgt))))):
        return (fn_name + "@" + str(idx) + ": R4 violation: call/trap " + ("<indirect>" if (tgt is None) else str(tgt)) + " before the prologue push-i writes the frame header [rbp-8]")
    elif al_truthy(xav_flag_pm(fl, 32768)):
        return (fn_name + "@" + str(idx) + ": R4 violation: call/trap " + ("<indirect>" if (tgt is None) else str(tgt)) + " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names")
    else:
        return ""

# Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
# `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
# callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
# `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
# local
def xav_amir_nhr_call_err(op: int, tgt, framed: bool, fpm: XaiFpMap, is_trap: bool, is_local_nogc: bool, rt_tbls: Any, fn_name: str, idx: int) -> str:
    if (al_num_eq(al_len(fpm), 0) or ((not (38 in fpm)) and al_num_eq(al_map_get_or(fpm, 39, 0), 0))):
        return ""
    else:
        strict_noalloc = xav_rt_tbl(rt_tbls, 0, {})
        mir_nhr = xav_rt_tbl(rt_tbls, 5, None)
        strict_p = xav_rt_strict_unpriv_p(rt_tbls)
        dump_no_tc = xav_rt_tbl(rt_tbls, 14, None)
        framed_nhr = (al_bool((38 in fpm)) if al_truthy(framed) else None)
        closed_fatal_ok = ((dump_no_tc if al_truthy(strict_p) else None) if (not al_truthy(framed)) else None)
        tnm = ("<indirect>" if (tgt is None) else str(tgt))
        if al_truthy(is_trap):
            if al_truthy(framed_nhr):
                return ""
            elif (al_truthy(closed_fatal_ok) and stringp(tgt) and al_truthy(xav_amir_ipra_noreturn_p(tgt))):
                return ""
            else:
                return (fn_name + "@" + str(idx) + ": R4 violation: unwinding/non-restorable trap " + tnm + " while r12/r13 borrowed")
        elif al_num_eq(op, 59):
            return (fn_name + "@" + str(idx) + ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed")
        elif (al_truthy(framed_nhr) and
            stringp(tgt) and
            al_truthy(xav_amir_rt_nhr_safe_p(tgt, strict_noalloc))):
            return ""
        elif (al_truthy(is_local_nogc) and stringp(tgt)):
            ctk = al_map_get_or(mir_nhr, tgt, 2)
            if al_truthy(framed_nhr):
                return ""
            elif al_num_eq(ctk, 0):
                return ""
            elif (al_truthy(closed_fatal_ok) and (ctk <= 1)):
                return ""
            else:
                return (fn_name + "@" + str(idx) + ": R4 violation: trap-reaching call " + tnm + " while r12/r13 compact-saved")
        else:
            return (fn_name + "@" + str(idx) + ": R4 violation: heap-register-clobbering call " + tnm + " while r12/r13 borrowed")

# Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state.
# local
def xav_amir_step_call(ins: list[Any], prev_ins, st: XaiAmirSt, fn_name: str, idx: int, meta_ngc, rt_tbls: Any, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: int, f4: int, soffs1, am1: int, b1: int, aux1: int):
    op = head(ins)
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    flags = al_at(st, 2)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    fpm = al_at(st, 10)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    strict_noalloc = xav_rt_tbl(rt_tbls, 0, {})
    mir_nhr = xav_rt_tbl(rt_tbls, 5, None)
    gc_lo = al_wrap((-8 * al_wrap((nslots + 1))))
    nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
    tgt = (xav_i1(ins) if al_num_eq(op, 9) else None)
    is_trap = (xav_trap_label_p(tgt) if (not (tgt is None)) else None)
    is_local_nogc = (
        al_bool(al_num_eq(op, 9)) and
        (stringp(tgt) and (al_bool((not (mir_nhr is None))) and al_bool((tgt in mir_nhr))))
    )
    is_gc_call = (
        al_bool((not al_truthy(is_trap))) and
        (
            al_bool((tgt is None)) or
            (al_bool((not (tgt in strict_noalloc))) and al_bool((not al_truthy(is_local_nogc))))
        )
    )
    perr = xav_amir_call_prov_err(op, (xav_i1(ins) if al_num_eq(op, 59) else tgt), st, rt_tbls, fn_name, idx)
    nhr_cerr = xav_amir_nhr_call_err(op, tgt, framed, fpm, is_trap, is_local_nogc, rt_tbls, fn_name, idx)
    if ((rsp > 0) or (not al_num_eq((rsp & 7), 0))):
        return (None, st, (fn_name + "@" + str(idx) + ": unaligned/positive rsp=" + str(rsp) + " at call"))
    elif ((not al_truthy(framed)) and
        (not al_truthy(is_trap)) and
        al_truthy(is_local_nogc) and
        (not al_num_eq((rsp & 15), 8))):
        return (None, st, (fn_name + "@" + str(idx) + ": unaligned rsp=" + str(rsp) + " at unframed call (need rsp == -8 mod 16)"))
    elif (al_num_eq(op, 59) and
        (al_len(fpm) > 0) and
        (not al_num_eq((al_map_get_or(fpm, 36, 0) & xav_bitm(xav_i1(ins))), 0))):
        return (None, st, (fn_name + "@" + str(idx) + ": forbidden indirect call-r to local code label"))
    elif (al_num_eq(op, 9) and
        (al_len(fpm) > 0) and
        al_truthy(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt)))):
        return (None, st, (fn_name + "@" + str(idx) + ": forbidden indirect transfer through " + tgt + " to local code label in " + xav_reg_name(xav_amir_tramp_target_reg(tgt))))
    elif (al_truthy(is_trap) and
        al_equal(tgt, "rt_unwind_return") and
        (not al_equal(xav_amir_deliver_err(st, 1), ""))):
        return (None, st, (fn_name + "@" + str(idx) + ": " + xav_amir_deliver_err(st, 1)))
    elif al_truthy(xav_amir_nhr_unsaved_decl_p(fpm)):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: call/trap " + ("<indirect>" if (tgt is None) else tgt) + " before declared r12/r13 save"))
    elif (not al_equal(nhr_cerr, "")):
        return (None, st, nhr_cerr)
    elif ((not al_truthy(is_gc_call)) and
        (not al_equal(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx), ""))):
        return (None, st, xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx))
    elif (al_truthy(is_trap) and (not al_equal(perr, ""))):
        return (None, st, perr)
    elif al_truthy(is_trap):
        return (True, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, st), None)
    elif (al_truthy(is_gc_call) and (not (al_truthy(framed) and al_truthy(has_pushi)))):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: GC-capable call " + ("<indirect>" if (tgt is None) else tgt) + " without counted frame header"))
    elif (al_truthy(is_gc_call) and
        (meta_ngc > 0) and
        (nslots < meta_ngc) and
        (not al_truthy(xav_flag_pm(f4, 1024)))):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: push-i nslots=" + str(nslots) + " smaller than required GC slots " + str(meta_ngc)))
    elif (al_truthy(is_gc_call) and (nhi > 0) and (rsp > al_wrap((-8 * al_wrap((nhi + 2)))))):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: nslots=" + str(nhi) + " exceeds allocated stack rsp=" + str(rsp)))
    elif (al_truthy(is_gc_call) and
        (nhi > 0) and
        al_truthy(xav_amir_rslots_bad_p(rslots, framed, has_pushi, nslots, nhi))):
        return (None, st, (fn_name + "@" + str(idx) + ": R1 violation: raw/uninit value live in GC-root slot at call " + ("<indirect>" if (tgt is None) else tgt)))
    elif (al_truthy(is_gc_call) and
        (nhi > 0) and
        ((al_truthy(xav_flag_pm(f4, 8)) and al_num_eq(xav_vk_get(vk, 3), 2)) or
            (al_truthy(xav_flag_pm(f4, 16)) and al_num_eq(xav_vk_get(vk, 14), 2)) or
            (al_truthy(xav_flag_pm(f4, 32)) and al_num_eq(xav_vk_get(vk, 15), 2)))):
        return (None, st, (fn_name + "@" + str(idx) + ": R1 violation: raw unboxed value in callee-saved GC root reg at call " + ("<indirect>" if (tgt is None) else tgt)))
    elif (al_truthy(is_gc_call) and
        al_truthy(xav_flag_pm(f4, 1024)) and
        al_truthy(framed) and
        (meta_ngc > 0) and
        (not al_equal(xav_amir_fpm_uncounted_gc_err(fpm, 0, nslots, meta_ngc, gc_lo), ""))):
        return (None, st, (fn_name + "@" + str(idx) + ": " + xav_amir_fpm_uncounted_gc_err(fpm, 0, nslots, meta_ngc, gc_lo)))
    elif (not al_equal(perr, "")):
        return (None, st, perr)
    else:
        return (True, xav_amir_call_post_st(ins, prev_ins, st, fn_name, tgt, is_gc_call, rt_tbls, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1), None)

# Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
# call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
# the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
# and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
# local
def xav_amir_call_dead_cd(cd: int, tgt, gset: int, gclr: int) -> int:
    wrs = al_equal(tgt, "rt_x64_wr_slow")
    wcall = (gset | gclr)
    c0 = xav_cd_dead(cd)
    cprev = (c0 & ((gclr ^ 65535) & 65535))
    c1 = ((cprev | gset) if (al_truthy(xav_mv_user_call_p(tgt)) or al_truthy(wrs)) else cprev)
    mv0 = xav_cd_mv(cd)
    mv1 = (mv0 if al_truthy(wrs) else ((mv0 | 8) if ((mv0 & 7) >= 2) else 0))
    a0 = xav_cd_adr(cd)
    a1 = (a0 & ((wcall ^ 65535) & 65535))
    p0 = xav_cd_ptr60(cd)
    p_cl = (p0 & (((wcall | (1 if al_truthy(xav_rt_nonfx_ret_p(tgt)) else 0)) ^ 65535) & 65535))
    p1 = ((p_cl | 1) if (al_truthy(xav_cd_np60_p(cd)) and al_truthy(xav_rt_nonfx_ret_p(tgt))) else p_cl)
    if (al_num_eq(c1, c0) and al_num_eq(mv1, mv0) and al_num_eq(a1, a0) and al_num_eq(p1, p0)):
        return cd
    else:
        return (c1 | (al_wrap((mv1 << 16)) | ((cd & 135107988822163456) | (al_wrap((a1 << 21)) | al_wrap((p1 << 37))))))

# True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit.
# local
def xav_amir_cs_unrestored_p(f4: int, fpm1: XaiFpMap, soffs1) -> bool:
    return (
        True
        if (not al_num_eq((f4 & 448), 0))
        else al_or(
            xav_amir_nhr_dirty_p(fpm1),
            lambda: (
                al_bool((not (soffs1 is None))) or
                (al_bool((al_len(fpm1) > 0)) and al_bool((not al_num_eq(al_map_get_or(fpm1, 39, 0), 0))))
            )
        )
    )

# Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
# declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
# evaluation. Returns `""` on pass or why.
# local
def xav_amir_trap_jmp_err(op: int, tgt, st: XaiAmirSt, framed: bool, fpm: XaiFpMap, rt_tbls: Any, fn_name: str, idx: int) -> str:
    if (al_equal(tgt, "rt_unwind_return") and (not al_equal(xav_amir_deliver_err(st, 1), ""))):
        return (fn_name + "@" + str(idx) + ": " + xav_amir_deliver_err(st, 1))
    elif (al_truthy(xav_trap_label_p(tgt)) and al_truthy(xav_amir_nhr_unsaved_decl_p(fpm))):
        return (fn_name + "@" + str(idx) + ": R4 violation: trap jump " + str(tgt) + " before declared r12/r13 save")
    elif (al_truthy(xav_trap_label_p(tgt)) and
        (not al_equal(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx), ""))):
        return xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx)
    elif al_truthy(xav_trap_label_p(tgt)):
        return xav_amir_nhr_call_err(op, tgt, framed, fpm, True, None, rt_tbls, fn_name, idx)
    else:
        return ""

# Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
# the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
# local
def xav_amir_step_ctl(ins: list[Any], prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, st: XaiAmirSt, fn_name: str, idx: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet, rt_tbls: Any, wm_fl: int, f4: int, soffs1, am1: int, b1: int, aux1: int, fpm1: XaiFpMap, cd1: int, sw: int):
    op = head(ins)
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    flags = al_at(st, 2)
    amask = al_at(st, 3)
    vk = al_at(st, 5)
    rslots = al_at(st, 6)
    aux = al_at(st, 8)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    rbp_saved = xav_flag_pm(flags, 4)
    nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
    wmask = (wm_fl & 65535)
    is_jtbl_last = al_bool((not al_num_eq((wm_fl & 65536), 0)))
    mv_cmov_p = al_bool((not al_num_eq((wm_fl & 131072), 0)))
    jcc_terr = (
        xav_amir_trap_jmp_err(op, xav_i2(ins), st, framed, fpm, rt_tbls, fn_name, idx)
        if (al_num_eq(op, 5) or al_num_eq(op, 6))
        else ""
    )
    if (not al_equal(jcc_terr, "")):
        return (None, st, jcc_terr)
    elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
        (not (xav_lbl_key(xav_i2(ins)) in l2b)) and
        (not al_truthy(xav_trap_label_p(xav_i2(ins)))) and
        ((not al_num_eq(rsp, 0)) or
            al_truthy(framed) or
            al_truthy(rbp_saved) or
            al_truthy(xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) or
            ((al_len(fpm) > 0) and pairp(al_map_get_or(fpm, 35, None))))):
        return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: conditional tail jcc to " + str(xav_i2(ins)) + ((" with rsp=" + str(rsp)) if (not al_num_eq(rsp, 0)) else (" with unpopped frame" if (al_truthy(framed) or al_truthy(rbp_saved)) else (" with dirty callee-saved reg" if al_truthy(xav_amir_cs_unrestored_p(f4, fpm1, soffs1)) else " with a catch record still installed")))))
    elif ((al_num_eq(op, 5) or al_num_eq(op, 6)) and
        (not (xav_lbl_key(xav_i2(ins)) in l2b)) and
        (not al_equal(xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx), ""))):
        return (None, st, xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx))
    elif al_num_eq(op, 21):
        if (not al_num_eq(rsp, 0)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: ret with non-zero rsp=" + str(rsp)))
        elif (al_truthy(framed) or al_truthy(rbp_saved)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: ret with unpopped frame"))
        elif al_truthy(xav_amir_cs_unrestored_p(f4, fpm1, soffs1)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: ret with unrestored callee-saved reg"))
        elif ((al_len(fpm) > 0) and pairp(al_map_get_or(fpm, 35, None))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: ret with a catch record still installed"))
        elif (not al_equal(xav_amir_ret_prov_err(st, fn_name, idx), "")):
            return (None, st, xav_amir_ret_prov_err(st, fn_name, idx))
        else:
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        tgt = xav_i1(ins)
        jmp_terr = xav_amir_trap_jmp_err(op, tgt, st, framed, fpm, rt_tbls, fn_name, idx)
        if (not al_equal(jmp_terr, "")):
            return (None, st, jmp_terr)
        elif al_equal(tgt, "rt_x64_wr_slow"):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"))
        elif ((al_len(fpm) > 0) and al_truthy(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt)))):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden indirect transfer through " + tgt + " to local code label in " + xav_reg_name(xav_amir_tramp_target_reg(tgt))))
        elif (xav_lbl_key(tgt) in l2b):
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        elif al_truthy(xav_trap_label_p(tgt)):
            if (not al_equal(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx), "")):
                return (None, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx))
            else:
                return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        elif (not al_num_eq(rsp, 0)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: tail jmp to " + str(tgt) + " with rsp=" + str(rsp)))
        elif (al_truthy(framed) or al_truthy(rbp_saved)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: tail jmp to " + str(tgt) + " with unpopped frame"))
        elif al_truthy(xav_amir_cs_unrestored_p(f4, fpm1, soffs1)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: tail jmp to " + str(tgt) + " with dirty callee-saved reg"))
        elif ((al_len(fpm) > 0) and pairp(al_map_get_or(fpm, 35, None))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: tail jmp to " + str(tgt) + " with a catch record still installed"))
        elif (not al_equal(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx), "")):
            return (None, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx))
        else:
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
    elif al_num_eq(op, 60):
        if al_truthy(is_jtbl_last):
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        elif ((al_len(fpm) > 0) and (not al_num_eq((al_map_get_or(fpm, 36, 0) & xav_bitm(xav_i1(ins))), 0))):
            return (None, st, (fn_name + "@" + str(idx) + ": forbidden indirect jmp-r to local code label"))
        elif (not al_num_eq(rsp, 0)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: indirect tail jmp-r with rsp=" + str(rsp)))
        elif (al_truthy(framed) or al_truthy(rbp_saved)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: indirect tail jmp-r with unpopped frame"))
        elif al_truthy(xav_amir_cs_unrestored_p(f4, fpm1, soffs1)):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: indirect tail jmp-r with dirty callee-saved reg"))
        elif ((al_len(fpm) > 0) and pairp(al_map_get_or(fpm, 35, None))):
            return (None, st, (fn_name + "@" + str(idx) + ": R3 violation: indirect tail jmp-r with a catch record still installed"))
        elif (not al_equal(xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx), "")):
            return (None, st, xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx))
        else:
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
    else:
        if (not al_num_eq((wmask & 16), 0)):
            return (None, st, (fn_name + "@" + str(idx) + ": unauthorized write to rsp"))
        elif al_truthy(mv_cmov_p):
            d = xav_i2(ins)
            s = xav_i3(ins)
            nvk = xav_vk_set(vk, d, 1)
            nnfx = xav_nilm_put(
                xav_nfx_put(nfx, d, al_or(xav_nfx_p(nfx, d), lambda: xav_nfx_p(nfx, s))),
                d,
                (xav_nilm_p(nfx, s) if al_truthy(xav_nilm_p(nfx, d)) else None)
            )
            cf0 = xav_fpm_del_reg(fpm1, d)
            cf1 = (map_put(cf0, d, sym("raw")) if ((al_len(fpm) > 0) and (s in fpm)) else cf0)
            cf2 = (
                map_put(cf1, al_wrap((d + 16)), sym("raw"))
                if ((al_len(fpm) > 0) and (al_wrap((s + 16)) in fpm))
                else cf1
            )
            cm0 = xav_cd_dead(cd1)
            cm1 = (cm0 & ((xav_bitm(d) ^ 65535) & 65535))
            cm2 = (cm1 if al_num_eq((xav_cd_dead(al_at(st, 13)) & xav_bitm(s)), 0) else (cm1 | xav_bitm(d)))
            ncd0 = (cd1 if al_num_eq(cm2, cm0) else xav_cd_pack(cm2, xav_cd_mv(cd1), cd1))
            ncd = (
                ncd0
                if al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, al_at(st, 13)))
                else xav_cd_clr_adr(ncd0, xav_bitm(d))
            )
            return (True, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, nvk, rslots, soffs1, aux1, nnfx, cf2, ubnds, um, ncd), None)
        else:
            nvk0, nrslots, nnfx0 = xav_amir_update_vkind(
    ins,
    prev_ins,
    prev_vk,
    prev_aux,
    prev_nfx,
    rsp,
    framed,
    has_pushi,
    nhi,
    amask,
    aux,
    vk,
    rslots,
    nfx,
    code_lbls,
    fpm,
    al_at(st, 13)
)
            nfl = xav_flag_clr(f4, 512)
            raw_ld = (
                xav_amir_raw_load_p(ins, st, xav_flag_pm(f4, 1024), aux1)
                if (al_num_eq(op, 2) or
                    al_num_eq(op, 70) or
                    al_num_eq(op, 44) or
                    al_num_eq(op, 187) or
                    al_num_eq(op, 72) or
                    al_num_eq(op, 73) or
                    al_num_eq(op, 74))
                else None
            )
            ldst = (xav_amir_load_dst(ins) if al_truthy(raw_ld) else -1)
            nvk = (xav_vk_set(nvk0, ldst, 2) if al_truthy(raw_ld) else nvk0)
            nnfx1 = xav_amir_step_nilm(ins, st, wmask, nnfx0)
            nnfx = (xav_nilm_put(xav_nfx_clr(nnfx1, ldst), ldst, None) if al_truthy(raw_ld) else nnfx1)
            ncd = (xav_cd_clr_ptr60(cd1, xav_bitm(ldst)) if al_truthy(raw_ld) else cd1)
            return (True, xav_amir_mk_stf(ins, prev_ins, st, (sw & -17179869185), l2b, code_lbls, rsp, nslots, nfl, am1, b1, nvk, nrslots, soffs1, aux1, nnfx, fpm1, ubnds, um, ncd), None)

# Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
# value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
# operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
def xav_vk_fx_mask_loop(vk: int, mask: int, r: int) -> int:
    if (r >= 16):
        return vk
    else:
        return xav_vk_fx_mask_loop((vk if al_num_eq((mask & xav_bit(r)), 0) else xav_vk_set(vk, r, 1)), mask, al_wrap((r + 1)))

# Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
# r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
# (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
# (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
def xav_fx_vk_mask(mask: int, st: XaiAmirSt) -> int:
    fpm = al_at(st, 10)
    deny = (xav_amir_fixed_adr_mask(fpm) | ((al_at(st, 3) & 65535) | (((al_at(st, 8) >> 32) & 65535) | (xav_cd_adr(al_at(st, 13)) | (
        0
        if al_truthy(xav_fpm_bare_p(fpm))
        else (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0))
    )))))
    return xav_fx_vk_mask_loop((mask & (deny ^ 65535)), fpm, 0)

# Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`.
def xav_fx_vk_mask_loop(mask: int, fpm: XaiFpMap, r: int) -> int:
    if ((r >= 16) or al_truthy(xav_fpm_bare_p(fpm))):
        return mask
    elif ((not al_num_eq((mask & xav_bitm(r)), 0)) and ((r in fpm) or (al_wrap((r + 16)) in fpm))):
        return xav_fx_vk_mask_loop((mask ^ xav_bitm(r)), fpm, al_wrap((r + 1)))
    else:
        return xav_fx_vk_mask_loop(mask, fpm, al_wrap((r + 1)))

# Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber.
def xav_vk_clobber_mask_loop(vk: int, mask: int, r: int) -> int:
    if (al_num_eq(mask, 0) or (r >= 16)):
        return vk
    elif al_num_eq((mask & 1), 0):
        return xav_vk_clobber_mask_loop(vk, (mask >> 1), al_wrap((r + 1)))
    else:
        return xav_vk_clobber_mask_loop(xav_vk_set(vk, r, 2), (mask >> 1), al_wrap((r + 1)))

# Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
# with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
def xav_amir_mv_cmov_ok_p(prev_ins, ins: list[Any], mv_cnt_ok: bool, vk: int) -> bool:
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    lambda k, d:
                                        (
                                            (al_bool(al_num_eq(k, 1)) and al_bool(al_num_eq(d, 2))) or
                                            (
                                                (al_bool(al_num_eq(k, 2)) and al_bool(al_num_eq(d, 1))) or
                                                (al_bool(al_num_eq(k, 3)) and al_bool(al_num_eq(d, 8)))
                                            )
                                        )
                                )(nth(2, prev_ins), nth(2, ins))
                                if al_num_eq(xav_vk_get(vk, nth(3, ins)), 1)
                                else None
                            )
                            if al_equal(nth(1, ins), "le")
                            else None
                        )
                        if al_num_eq(head(ins), 76)
                        else None
                    )
                    if al_num_eq(nth(1, prev_ins), 11)
                    else None
                )
                if al_num_eq(head(prev_ins), 10)
                else None
            )
            if (not (prev_ins is None))
            else None
        )
        if al_truthy(mv_cnt_ok)
        else None
    )

# Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
# proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
def xav_amir_fallthrough_mv_marker_p(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int) -> bool:
    return (
        (
            lambda i2, i1, i0:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                lambda tgt:
                                                    al_or(
                                                        xav_trap_label_p(tgt),
                                                        lambda: (
                                                            lambda tk:
                                                                (al_bool((tk in l2b)) and al_bool((not al_num_eq(l2b.get(tk), fall_blk))))
                                                        )(xav_lbl_key(tgt))
                                                    )
                                            )(nth(2, i0))
                                            if al_equal(nth(1, i0), "ne")
                                            else None
                                        )
                                        if (al_num_eq(head(i0), 5) or al_num_eq(head(i0), 6))
                                        else None
                                    )
                                    if al_num_eq(nth(2, i1), 4)
                                    else None
                                )
                                if al_num_eq(nth(1, i1), nth(1, i2))
                                else None
                            )
                            if al_num_eq(head(i1), 22)
                            else None
                        )
                        if al_num_eq(nth(2, i2), 224)
                        else None
                    )
                    if al_num_eq(head(i2), 70)
                    else None
                )
        )(al_at(imap, al_wrap((e - 3))), al_at(imap, al_wrap((e - 2))), al_at(imap, al_wrap((e - 1))))
        if (al_wrap((e - s)) >= 3)
        else None
    )

# Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
# proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
def xav_amir_fallthrough_catch_ptr_p(imap: XaiInstVec, s: int, e: int) -> bool:
    return (
        al_bool((al_wrap((e - s)) >= 3)) and
        (
            al_equal(al_at(imap, al_wrap((e - 3))), [70, 9, 208]) and
            (
                al_equal(al_at(imap, al_wrap((e - 2))), [10, 9, 0]) and
                al_equal(al_at(imap, al_wrap((e - 1))), [5, "e", "rt_unwind_return"])
            )
        )
    )

# Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
# that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
def xav_amir_catch_arena_unwind_p(imap: XaiInstVec, idx: int, end: int) -> bool:
    return (
        al_bool(al_num_eq(al_wrap((idx + 20)), end)) and
        (
            al_equal(al_at(imap, idx), [18, 7]) and
            (
                al_equal(al_at(imap, al_wrap((idx + 1))), [18, 2]) and
                (
                    al_equal(al_at(imap, al_wrap((idx + 2))), [18, 1]) and
                    (
                        al_equal(al_at(imap, al_wrap((idx + 3))), [18, 8]) and
                        (
                            al_equal(al_at(imap, al_wrap((idx + 4))), [18, 9]) and
                            (
                                al_equal(al_at(imap, al_wrap((idx + 5))), [1, 10, 4]) and
                                (
                                    al_equal(al_at(imap, al_wrap((idx + 6))), [31, 4, -16]) and
                                    (
                                        al_equal(al_at(imap, al_wrap((idx + 7))), [18, 10]) and
                                        (
                                            al_equal(al_at(imap, al_wrap((idx + 8))), [12, 4, 8]) and
                                            (
                                                al_equal(al_at(imap, al_wrap((idx + 9))), [2, 7, 9, 8]) and
                                                (
                                                    al_equal(al_at(imap, al_wrap((idx + 10))), [1, 6, 9]) and
                                                    (
                                                        al_equal(al_at(imap, al_wrap((idx + 11))), [9, "rt_arena_unwind_to"]) and
                                                        (
                                                            al_equal(al_at(imap, al_wrap((idx + 12))), [11, 4, 8]) and
                                                            (
                                                                al_equal(al_at(imap, al_wrap((idx + 13))), [19, 10]) and
                                                                (
                                                                    al_equal(al_at(imap, al_wrap((idx + 14))), [1, 4, 10]) and
                                                                    (
                                                                        al_equal(al_at(imap, al_wrap((idx + 15))), [19, 9]) and
                                                                        (
                                                                            al_equal(al_at(imap, al_wrap((idx + 16))), [19, 8]) and
                                                                            (
                                                                                al_equal(al_at(imap, al_wrap((idx + 17))), [19, 1]) and
                                                                                (
                                                                                    al_equal(al_at(imap, al_wrap((idx + 18))), [19, 2]) and
                                                                                    al_equal(al_at(imap, al_wrap((idx + 19))), [19, 7])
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

# Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
# publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
def xav_amir_catch_ret_tail_p(imap: XaiInstVec, idx: int, end: int) -> bool:
    return (
        (
            (
                al_equal(al_at(imap, al_wrap((idx + 1))), [71, 216, 11]) and
                (
                    al_equal(al_at(imap, al_wrap((idx + 2))), [2, 10, 9, 16]) and
                    (
                        al_equal(al_at(imap, al_wrap((idx + 3))), [71, 224, 10]) and
                        (
                            al_equal(al_at(imap, al_wrap((idx + 4))), [2, 10, 9, 0]) and
                            (
                                al_equal(al_at(imap, al_wrap((idx + 5))), [71, 208, 10]) and
                                (
                                    al_equal(al_at(imap, al_wrap((idx + 6))), [2, 5, 9, 8]) and
                                    (
                                        al_equal(al_at(imap, al_wrap((idx + 7))), [2, 4, 9, 16]) and
                                        (
                                            al_equal(al_at(imap, al_wrap((idx + 8))), [2, 11, 9, 24]) and
                                            (
                                                al_equal(al_at(imap, al_wrap((idx + 9))), [1, 0, 7]) and
                                                al_equal(al_at(imap, al_wrap((idx + 10))), [60, 11])
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy((
                lambda i0:
                    (
                        pairp(i0) and
                        (
                            al_bool(al_num_eq(xav_list_len(i0), 3)) and
                            (
                                al_eq(head(i0), 4) and
                                (
                                    al_equal(nth(1, i0), 11) and
                                    (
                                        numberp(nth(2, i0)) and
                                        (
                                            al_bool((not f64p(nth(2, i0)))) and
                                            (al_bool((nth(2, i0) >= 2)) and al_bool((nth(2, i0) <= 8)))
                                        )
                                    )
                                )
                            )
                        )
                    )
            )(al_at(imap, idx)))
            else None
        )
        if al_num_eq(al_wrap((idx + 11)), end)
        else None
    )

# Delete the `'fx` entries among keys `ks` of overflow map `ov`.
def xav_rslots_drop_fx_loop(ks: XaiIntList, ov: XaiRslotsOv) -> XaiRslotsOv:
    if (ks is None):
        return ov
    elif al_eq(ov.get(head(ks)), sym("fx")):
        return xav_rslots_drop_fx_loop(tail(ks), map_del(ov, head(ks)))
    else:
        return xav_rslots_drop_fx_loop(tail(ks), ov)

# Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler.
def xav_rslots_drop_fx(rslots: XaiRslotsMap) -> XaiRslotsMap:
    if al_eq(rslots, 0):
        return 0
    elif numberp(rslots):
        return xav_rs_word_drop_fx(rslots, rslots, 0)
    else:
        w0 = head(rslots)
        w1 = head(tail(rslots))
        ov = tail(tail(rslots))
        nw0 = xav_rs_word_drop_fx(w0, w0, 0)
        nw1 = xav_rs_word_drop_fx(w1, w1, 0)
        nov = (ov if al_num_eq(al_len(ov), 0) else xav_rslots_drop_fx_loop(map_keys(ov), ov))
        if (al_num_eq(nw1, 0) and al_num_eq(al_len(nov), 0)):
            return nw0
        else:
            return cons(nw0, cons(nw1, nov))

# Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
# `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
def xav_amir_lrip_ent(lrip: list[Any], r: int):
    if (lrip is None):
        return None
    elif al_num_eq(head(head(lrip)), r):
        return head(lrip)
    else:
        return xav_amir_lrip_ent(tail(lrip), r)

# Keep the lea-rip provenance entries whose register is outside the write mask `wm`.
def xav_amir_lrip_kill(lrip: list[Any], wm: int, acc: list[Any]) -> list[Any]:
    if (lrip is None):
        return reverse(acc)
    elif al_num_eq((wm & xav_bit(head(head(lrip)))), 0):
        return xav_amir_lrip_kill(tail(lrip), wm, cons(head(lrip), acc))
    else:
        return xav_amir_lrip_kill(tail(lrip), wm, acc)

# Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
# may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
# holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
def xav_amir_lrip_step(ins: list[Any], lrip: list[Any], rsp: int) -> list[Any]:
    wm = xav_gpr_write_superset(ins)
    kept = (lrip if ((lrip is None) or al_num_eq(wm, 0)) else xav_amir_lrip_kill(lrip, wm, None))
    if (al_num_eq(head(ins), 15) and
        numberp(nth(1, ins)) and
        (stringp(nth(2, ins)) or numberp(nth(2, ins)))):
        return cons([nth(1, ins), nth(2, ins), rsp], kept)
    else:
        return kept

# Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
# (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
# block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
# `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
# real previous instruction.
def xav_amir_lrip_prev(ins: list[Any], prev_ins, lrip: list[Any]):
    if (lrip is None):
        return prev_ins
    else:
        op = head(ins)
        r = (nth(2, ins) if al_num_eq(op, 14) else (nth(1, ins) if al_num_eq(op, 11) else (nth(3, ins) if al_num_eq(op, 3) else -1)))
        ent = (None if (r < 0) else xav_amir_lrip_ent(lrip, r))
        if (ent is None):
            return prev_ins
        else:
            return [15, r, nth(1, ent), nth(2, ent)]

# Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`.
# local
def xav_amir_skip_lbls(imap: XaiInstVec, idx: int, end: int) -> int:
    if ((idx < end) and al_num_eq(head(al_at(imap, idx)), 0)):
        return xav_amir_skip_lbls(imap, al_wrap((idx + 1)), end)
    else:
        return idx

# True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
# step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
# heap register in an untainted register.
# local
def xav_amir_nhr_flag_read_p(ins: list[Any], op: int, rt_tbls: Any, fn_name: str) -> bool:
    return (
        xav_rt_in_nhr_p(rt_tbls, fn_name)
        if al_truthy((
            lambda a:
                (
                    True
                    if al_equal(a, 12)
                    else (
                        True
                        if al_equal(a, 13)
                        else (
                            (lambda b: (al_equal(b, 12) or al_equal(b, 13)))(xav_i2(ins))
                            if (al_num_eq(op, 22) or al_num_eq(op, 28))
                            else None
                        )
                    )
                )
        )(xav_i1(ins)))
        else None
    )

# Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
# into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
# `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
# when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
# `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
# `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
# `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
# multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
# (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
# `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
def xav_amir_exec_blk(idx: int, end: int, imap: XaiInstVec, st: XaiAmirSt, fn_name: str, meta_ngc, is_jtbl: bool, jinfo, next_tail_k: int, l2b: XaiStrIntMap, rt_tbls: Any, code_lbls: XaiStrSet, catch_edges: XaiEdgeList, prev_ins, prev_vk: int, prev_aux: int, prev_nfx: int, lrip: list[Any], need: int, jspan_map: XaiStrIntMap):
    if (idx >= end):
        return (True, st, catch_edges, None)
    elif (al_truthy(xav_flag_pm(al_at(st, 2), 2048)) and
        al_num_eq(al_wrap((idx + 20)), end) and
        al_truthy(xav_amir_catch_arena_unwind_p(imap, idx, end)) and
        al_truthy((
            lambda rsp, fl, soffs:
                (
                    (
                        (
                            al_bool((not al_truthy(xav_flag_pm(fl, 512)))) and
                            (
                                al_bool((rsp <= -16)) and
                                (
                                    al_bool(al_num_eq((rsp & 7), 0)) and
                                    al_bool((not al_truthy(xav_amir_soffs_overlap_p(soffs, al_wrap((rsp - 32)), al_wrap((rsp + 8))))))
                                )
                            )
                        )
                        if al_truthy(xav_flag_pm(fl, 2))
                        else None
                    )
                    if al_truthy(xav_flag_pm(fl, 1))
                    else None
                )
        )(al_at(st, 0), al_at(st, 2), al_at(st, 7)))):
        if ((al_len(al_at(st, 10)) > 0) and
            ((38 in al_at(st, 10)) or (not al_num_eq(al_map_get_or(al_at(st, 10), 39, 0), 0)))):
            return (None, st, catch_edges, (fn_name + "@" + str(idx) + ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed"))
        elif (next_tail_k <= 0):
            return (None, st, catch_edges, (fn_name + "@" + str(idx) + ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"))
        else:
            derr = xav_amir_deliver_err(st, next_tail_k)
            fpm = al_at(st, 10)
            f0 = xav_fpm_call_clobber(fpm, 2049, 0)
            f1 = xav_fpm_del_mask(f0, 1088)
            f2 = (map_put(f1, 6, fpm.get(9)) if (9 in fpm) else f1)
            f3 = (map_put(f2, 22, fpm.get(25)) if (25 in fpm) else f2)
            f4 = map_put(f3, 10, xav_fpm_add_off(al_at(st, 0), -40))
            nub, num = (
    (al_at(st, 11), 0)
    if al_num_eq(al_at(st, 12), 0)
    else xav_ubnd_del_mask(al_at(st, 11), al_at(st, 12), 4039)
)
            nst = xav_amir_mk_st(
                al_at(st, 0),
                al_at(st, 1),
                xav_flag_clr(al_at(st, 2), 29184),
                ((al_at(st, 3) & 53256) | 4096),
                (al_at(st, 4) & 53256),
                xav_vk_clobber_mask_loop(al_at(st, 5), 3137, 0),
                al_at(st, 6),
                al_at(st, 7),
                xav_amir_pack_aux(0, ((al_at(st, 8) >> 16) & 49160), 0),
                (al_at(st, 9) & 62398),
                xav_fpm_catch_changed(f4),
                nub,
                num,
                xav_cd_clr_ptr60(al_at(st, 13), 3137)
            )
            nstc = xav_amir_st_cfi(
                nst,
                ((al_at(st, 14) & (17347372908544 ^ -1)) | 205589569),
                ((al_at(st, 15) & 4294967295) & (264703943 ^ -1)),
                al_at(st, 16)
            )
            if al_equal(derr, ""):
                return (True, nstc, catch_edges, None)
            else:
                return (None, st, catch_edges, (fn_name + "@" + str(idx) + ": " + derr))
    elif (al_truthy(xav_flag_pm(al_at(st, 2), 2048)) and
        al_num_eq(al_wrap((idx + 11)), end) and
        al_truthy(xav_amir_catch_ret_tail_p(imap, idx, end)) and
        al_truthy((
            lambda rsp, fl:
                (
                    (
                        (
                            al_bool((not al_truthy(xav_flag_pm(fl, 512)))) and
                            (al_bool((rsp <= 0)) and al_bool(al_num_eq((rsp & 7), 0)))
                        )
                        if al_truthy(xav_flag_pm(fl, 2))
                        else None
                    )
                    if al_truthy(xav_flag_pm(fl, 1))
                    else None
                )
        )(al_at(st, 0), al_at(st, 2)))):
        derr = xav_amir_deliver_err(st, xav_i2(al_at(imap, idx)))
        if ((al_len(al_at(st, 10)) > 0) and
            ((38 in al_at(st, 10)) or (not al_num_eq(al_map_get_or(al_at(st, 10), 39, 0), 0)))):
            return (None, st, catch_edges, (fn_name + "@" + str(idx) + ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed"))
        elif (not al_equal(derr, "")):
            return (None, st, catch_edges, (fn_name + "@" + str(idx) + ": " + derr))
        else:
            tok, tedges, terr = xav_amir_throw_edge(al_at(imap, idx), st, st, True, l2b, fn_name, idx, catch_edges)
            if (tok is None):
                return (None, st, catch_edges, terr)
            else:
                return (True, st, tedges, None)
    else:
        ins = al_at(imap, idx)
        op = head(ins)
        cur_vk = al_at(st, 5)
        cur_aux = al_at(st, 8)
        cur_nfx = al_at(st, 9)
        if ((not al_truthy(xav_flag_pm(al_at(st, 2), 512))) and
            al_num_eq((al_at(st, 13) & 144115188075855872), 0) and
            (al_num_eq(op, 0) or
                al_num_eq(op, 75) or
                al_num_eq(op, 191) or
                al_num_eq(op, 267) or
                ((al_num_eq(op, 10) or al_num_eq(op, 13) or al_num_eq(op, 22) or al_num_eq(op, 28)) and
                    (not al_truthy(xav_amir_nhr_flag_read_p(ins, op, rt_tbls, fn_name)))) or
                ((al_num_eq(op, 5) or al_num_eq(op, 6)) and (xav_lbl_key(xav_i2(ins)) in l2b)) or
                ((al_num_eq(op, 7) or al_num_eq(op, 8)) and (xav_lbl_key(xav_i1(ins)) in l2b)))):
            return xav_amir_exec_blk(al_wrap((idx + 1)), end, imap, st, fn_name, meta_ngc, is_jtbl, jinfo, next_tail_k, l2b, rt_tbls, code_lbls, catch_edges, ins, cur_vk, cur_aux, cur_nfx, lrip, need, jspan_map)
        else:
            is_last = al_bool(al_num_eq(idx, al_wrap((end - 1))))
            pins = (prev_ins if (lrip is None) else xav_amir_lrip_prev(ins, prev_ins, lrip))
            cfi_p = al_bool((not al_num_eq((need & 2), 0)))
            jberr = (
                xav_amir_jtbl_bounds_err(ins, st, xav_i1(jinfo), xav_i2(jinfo), fn_name, idx)
                if (pairp(jinfo) and al_num_eq(idx, head(jinfo)))
                else xav_amir_pre_step_err(ins, op, st, imap, lrip, jspan_map, rt_tbls, fn_name, idx, cfi_p)
            )
            if (not al_equal(jberr, "")):
                return (None, st, catch_edges, jberr)
            else:
                ok, nst, err = xav_amir_step_inst(ins, pins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, (is_jtbl if al_truthy(is_last) else None), l2b, rt_tbls, code_lbls, need)
                if ((ok is None) or
                    (not al_equal(xav_amir_post_step_err(ins, op, st, imap, fn_name, idx, cfi_p, (is_jtbl if al_truthy(is_last) else None), need, rt_tbls), ""))):
                    return (None, st, catch_edges, (
                        err
                        if (ok is None)
                        else xav_amir_post_step_err(ins, op, st, imap, fn_name, idx, cfi_p, (is_jtbl if al_truthy(is_last) else None), need, rt_tbls)
                    ))
                else:
                    tok, ce1, terr = (
    (True, catch_edges, "")
    if al_truthy(xav_fpm_bare_p(al_at(st, 10)))
    else xav_amir_throw_edge(ins, st, nst, None, l2b, fn_name, idx, catch_edges)
)
                    if (tok is None):
                        return (None, st, catch_edges, terr)
                    else:
                        ce2 = (
                            cons(
                                cons(
                                    l2b.get(xav_lbl_key(xav_i2(ins))),
                                    xav_amir_handler_st(
                                        xav_amir_st_cfi_of(
                                            xav_amir_mk_st(
                                                al_at(nst, 0),
                                                al_at(nst, 1),
                                                al_at(nst, 2),
                                                al_at(nst, 3),
                                                al_at(nst, 4),
                                                al_at(nst, 5),
                                                xav_rslots_drop_fx(al_at(nst, 6)),
                                                al_at(nst, 7),
                                                al_at(nst, 8),
                                                al_at(nst, 9),
                                                al_at(nst, 10),
                                                al_at(nst, 11),
                                                al_at(nst, 12),
                                                al_at(nst, 13)
                                            ),
                                            nst
                                        ),
                                        al_at(st, 0),
                                        (None if al_num_eq(al_len(al_at(st, 10)), 0) else al_map_get_or(al_at(st, 10), 35, None))
                                    )
                                ),
                                ce1
                            )
                            if (al_num_eq(op, 15) and
                                (xav_lbl_key(xav_i2(ins)) in l2b) and
                                (l2b.get(xav_lbl_key(xav_i2(ins))) > 0))
                            else ce1
                        )
                        nlrip = (
                            None
                            if ((lrip is None) and (not al_num_eq(op, 15)))
                            else xav_amir_lrip_step(ins, lrip, al_at(st, 0))
                        )
                        return xav_amir_exec_blk(al_wrap((idx + 1)), end, imap, nst, fn_name, meta_ngc, is_jtbl, jinfo, next_tail_k, l2b, rt_tbls, code_lbls, ce2, ins, cur_vk, cur_aux, cur_nfx, nlrip, need, jspan_map)

# Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
# `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
# (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
# local
def xav_amir_post_step_err(ins: list[Any], op: int, st: XaiAmirSt, imap: XaiInstVec, fn_name: str, idx: int, cfi_p: bool, jtl: bool, need: int, rt_tbls: Any) -> str:
    ce = (xav_amir_cfi_sink_err(ins, st, jtl) if al_truthy(cfi_p) else "")
    if (not al_equal(ce, "")):
        return (fn_name + "@" + str(idx) + ": " + ce)
    elif (not al_num_eq((need & 8), 0)):
        return ""
    else:
        se = xav_amir_stack_read_err(ins, op, st, imap, idx, rt_tbls, fn_name)
        if (not al_equal(se, "")):
            return (fn_name + "@" + str(idx) + ": " + se)
        else:
            return xav_amir_transfer_adr_err(ins, op, st, imap, jtl, rt_tbls, fn_name, idx)

# True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label).
# local
def xav_amir_jtbl_lrip_p(lrip: list[Any], r: int) -> bool:
    ent = xav_amir_lrip_ent(lrip, r)
    return (
        (xav_amir_user_ns_p(nth(1, ent), "xjtbl_") if stringp(nth(1, ent)) else None)
        if pairp(ent)
        else None
    )

# Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
# still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
# transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
# is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
# allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
# has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
# Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
# rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
# local
def xav_amir_pre_step_err(ins: list[Any], op: int, st: XaiAmirSt, imap: XaiInstVec, lrip: list[Any], jspan_map: XaiStrIntMap, rt_tbls: Any, fn_name: str, idx: int, cfi_p: bool) -> str:
    if (al_num_eq(op, 44) and (not (lrip is None))):
        ent = xav_amir_lrip_ent(lrip, xav_i2(ins))
        if (pairp(ent) and stringp(nth(1, ent)) and al_truthy(xav_amir_user_ns_p(nth(1, ent), "xjtbl_"))):
            tlbl = nth(1, ent)
            if (tlbl in jspan_map):
                return xav_amir_jtbl_bounds_err(ins, st, tlbl, jspan_map.get(tlbl), fn_name, idx)
            else:
                return (fn_name + "@" + str(idx) + ": jump-table load " + tlbl + " missing jump-table metadata")
        else:
            return ""
    elif ((al_num_eq(op, 187) or al_num_eq(op, 196) or al_num_eq(op, 197) or al_num_eq(op, 210)) and
        (not (lrip is None)) and
        (al_truthy(xav_amir_jtbl_lrip_p(lrip, xav_i2(ins))) or
            al_truthy(xav_amir_jtbl_lrip_p(lrip, xav_i3(ins))))):
        return (fn_name + "@" + str(idx) + ": unscaled SIB load from a jump table")
    elif ((al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) and
        al_equal(xav_i1(ins), "rt_tail_guard") and
        (not al_num_eq(xav_cd_dead(al_at(st, 13)), 0)) and
        (not al_equal(xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx), ""))):
        return xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx)
    elif (al_truthy(cfi_p) and (((op >= 5) and (op <= 9)) or al_num_eq(op, 59) or al_num_eq(op, 60))):
        ce = xav_amir_cfi_env_err(ins, st, imap, rt_tbls, idx, fn_name)
        if (not al_equal(ce, "")):
            return (fn_name + "@" + str(idx) + ": " + ce)
        elif (not al_equal((xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins)), "rt_alloc_clo")):
            return ""
        else:
            ae = xav_amir_alloc_clo_err(st, imap, idx, rt_tbls)
            if al_equal(ae, ""):
                return ""
            else:
                return (fn_name + "@" + str(idx) + ": " + ae)
    elif (al_num_eq(op, 71) and
        al_equal(xav_i1(ins), 328) and
        al_truthy(xav_cfi_has_p(al_at(st, 15), 48, xav_i2(ins))) and
        (not al_equal(xav_amir_fuel_tick_err(ins, imap, idx), ""))):
        return (fn_name + "@" + str(idx) + ": " + xav_amir_fuel_tick_err(ins, imap, idx))
    else:
        return ""

# Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
# Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
# `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
# !unique: in_states: (!vec any), -> (!vec any)
def xav_amir_prop_edges(edges: XaiEdgeList, in_states: list[Any], nb: int, wl: XaiIntList, fn_name: str) -> list[Any]:
    if (edges is None):
        return map_put(map_put(in_states, nb, wl), al_wrap((nb + 1)), None)
    else:
        e = head(edges)
        tgt = head(e)
        st = tail(e)
        old = al_at(in_states, tgt)
        if (old is None):
            return xav_amir_prop_edges(tail(edges), map_put(in_states, tgt, st), nb, cons(tgt, wl), fn_name)
        elif al_eq(old, st):
            return xav_amir_prop_edges(tail(edges), in_states, nb, wl, fn_name)
        else:
            ok, mrg = xav_amir_st_merge(old, st, fn_name, tgt)
            if (ok is None):
                return map_put(map_put(in_states, nb, wl), al_wrap((nb + 1)), mrg)
            elif al_truthy(xav_amir_st_eq_p(old, mrg)):
                return xav_amir_prop_edges(tail(edges), in_states, nb, wl, fn_name)
            else:
                return xav_amir_prop_edges(tail(edges), map_put(in_states, tgt, mrg), nb, cons(tgt, wl), fn_name)

# Recognize AIR switch jump-table dispatch:
#   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
# The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
# then rejects as another unit's table.
# Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
# be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
# `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
# is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
# word the load produced.
def xav_amir_jtbl_find_mov(imap: XaiInstVec, start_idx: int, cur_idx: int, dst_reg: int, rem: int):
    if ((cur_idx < start_idx) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, cur_idx)
        op = head(ins)
        if (al_num_eq(op, 44) and al_num_eq(nth(1, ins), dst_reg)):
            if ((cur_idx > start_idx) and al_num_eq(xav_list_len(ins), 4)):
                i2 = al_at(imap, al_wrap((cur_idx - 1)))
                if (al_num_eq(head(i2), 15) and
                    al_num_eq(nth(1, i2), nth(2, ins)) and
                    stringp(nth(2, i2)) and
                    al_truthy(xav_amir_user_ns_p(nth(2, i2), "xjtbl_"))):
                    return nth(2, i2)
                else:
                    return None
            else:
                return None
        elif (al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244)):
            return None
        elif (not al_num_eq((xav_gpr_write_superset(ins) & xav_bit(dst_reg)), 0)):
            return None
        else:
            return xav_amir_jtbl_find_mov(imap, start_idx, al_wrap((cur_idx - 1)), dst_reg, al_wrap((rem - 1)))

# Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
# if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
def xav_amir_resolve_jtbl_tgts(tgts, tlbl: str, l2b: XaiStrIntMap, fn_name: str, bseen: XaiIntSet, bids: XaiIntList, claimed: XaiStrSet):
    if (tgts is None):
        return (True, None, reverse(bids), claimed)
    else:
        tgt = head(tgts)
        k = xav_lbl_key(tgt)
        if (not (k in l2b)):
            return (None, (fn_name + ": jump table " + tlbl + " references unknown local label " + tgt), None, claimed)
        else:
            bid = l2b.get(k)
            claimed1 = map_put(claimed, k, True)
            if (bid in bseen):
                return xav_amir_resolve_jtbl_tgts(tail(tgts), tlbl, l2b, fn_name, bseen, bids, claimed1)
            else:
                return xav_amir_resolve_jtbl_tgts(tail(tgts), tlbl, l2b, fn_name, map_put(bseen, bid, True), cons(bid, bids), claimed1)

# Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
# 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
def xav_amir_build_jtbl_map(jtbls, l2b: XaiStrIntMap, fn_name: str, jmap: XaiJtblMap, claimed: XaiStrSet):
    if (jtbls is None):
        return (True, None, jmap, claimed)
    else:
        jt = head(jtbls)
        tlbl = head(jt)
        if (tlbl in jmap):
            return (None, (fn_name + ": duplicate jump-table metadata for " + tlbl), jmap, claimed)
        else:
            ok, err, bids, claimed1 = xav_amir_resolve_jtbl_tgts(tail(jt), tlbl, l2b, fn_name, {}, None, claimed)
            if (ok is None):
                return (None, err, jmap, claimed1)
            else:
                return xav_amir_build_jtbl_map(tail(jtbls), l2b, fn_name, map_put(jmap, tlbl, bids), claimed1)

# Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata.
def xav_amir_check_unclaimed_jtbl_lbls(llist: list[Any], claimed: XaiStrSet, fn_name: str):
    if (llist is None):
        return None
    else:
        lbl = head(llist)
        if (stringp(lbl) and
            (al_truthy(xav_str_starts_with_p(lbl, "xjta_")) or
                al_truthy(xav_str_starts_with_p(lbl, "xjtd_"))) and
            (not (xav_lbl_key(lbl) in claimed))):
            return (fn_name + ": jump-table target label " + lbl + " is unaccounted for in jump-table metadata")
        else:
            return xav_amir_check_unclaimed_jtbl_lbls(tail(llist), claimed, fn_name)

# Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG.
def xav_amir_check_unreached_jtbls(keys: XaiStrList, seen_jtbls: XaiStrSet, fn_name: str):
    if (keys is None):
        return None
    elif (not (head(keys) in seen_jtbls)):
        return (fn_name + ": jump table " + head(keys) + " in metadata is never reached by any verified dispatch")
    else:
        return xav_amir_check_unreached_jtbls(tail(keys), seen_jtbls, fn_name)

# Compute CFG successors and verified jump-table load site in a single backward scan.
# Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
# local
def xav_amir_block_succs_site(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jtbl_meta: bool, jtbl_map: XaiJtblMap):
    br = al_at(bmap, b)
    s = head(br)
    e = tail(br)
    last_idx = al_wrap((e - 1))
    ins = al_at(imap, last_idx)
    op = head(ins)
    if al_num_eq(op, 60):
        jlidx, tlbl = xav_amir_jtbl_load_site(imap, s, al_wrap((last_idx - 1)), xav_i1(ins), 3)
        if ((not (tlbl is None)) and (not al_truthy(string_eq_at(tlbl, 0, "xjtbl_")))):
            return (None, None, (fn_name + "@" + str(last_idx) + ": jump-table dispatch through another unit's table " + tlbl), None, -1)
        elif (not (tlbl is None)):
            if al_truthy(has_jtbl_meta):
                if (not (tlbl in jtbl_map)):
                    return (None, None, (fn_name + "@" + str(last_idx) + ": jump-table dispatch " + tlbl + " missing from jump-table metadata"), None, -1)
                else:
                    js = jtbl_map.get(tlbl)
                    if (js is None):
                        return (None, None, (fn_name + "@" + str(last_idx) + ": empty jump-table target list for " + tlbl), None, -1)
                    else:
                        return (js, True, None, tlbl, jlidx)
            else:
                return (None, None, (fn_name + "@" + str(last_idx) + ": jump-table dispatch " + tlbl + " missing jump-table metadata"), None, -1)
        else:
            return (None, None, None, None, -1)
    else:
        succs, is_jtbl, fall_err = xav_block_succs(b, nb, bmap, imap, llist, l2b, fn_name)
        return (succs, is_jtbl, fall_err, None, -1)

# Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
# Returns (values succs is-jtbl err disp-tlbl).
def xav_amir_block_succs(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jtbl_meta: bool, jtbl_map: XaiJtblMap):
    succs, is_jtbl, err, disp, _jlidx = xav_amir_block_succs_site(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map)
    return (succs, is_jtbl, err, disp)

# Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`).
# local
def xav_amir_refine_fx_slots(slots: XaiIntList, rs: XaiRslotsMap) -> XaiRslotsMap:
    if (slots is None):
        return rs
    else:
        off = head(slots)
        rtag = xav_rs_get(rs, off)
        rs1 = (
            xav_rs_put(rs, off, sym("fx"))
            if ((rtag is None) or
                al_eq(rtag, sym("nfx")) or
                al_eq(rtag, sym("nfx-nil")) or
                al_eq(rtag, sym("fx")))
            else rs
        )
        return xav_amir_refine_fx_slots(tail(slots), rs1)

# Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
# slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
# / `mv-marker-ok` (4096) along `fall-blk`.
def xav_amir_make_edges_fx(succs: XaiIntList, st: XaiAmirSt, fall_blk: int, fx_blk: int, fx_mask: int, fx_slot, z_blk: int, z_mask: int, catch_fall_p: bool, mv_fall_p: bool, acc: XaiEdgeList) -> XaiEdgeList:
    if (succs is None):
        return acc
    else:
        sb = head(succs)
        do_fx1 = (al_bool((not al_num_eq(fx_mask, 0))) and al_bool(al_num_eq(sb, fx_blk)))
        do_z = (al_bool((not al_num_eq(z_mask, 0))) and al_bool(al_num_eq(sb, z_blk)))
        do_fx = (do_fx1 if al_truthy(do_fx1) else do_z)
        do_sl0 = (
            al_bool(al_num_eq(fx_mask, 0)) and
            (al_bool(al_num_eq(sb, fx_blk)) and al_bool((not (fx_slot is None))))
        )
        em = ((fx_mask if al_truthy(do_fx1) else 0) | (z_mask if al_truthy(do_z) else 0))
        do_cp = (al_bool(al_num_eq(sb, fall_blk)) if al_truthy(catch_fall_p) else None)
        do_mv = (al_bool(al_num_eq(sb, fall_blk)) if al_truthy(mv_fall_p) else None)
        est = (
            (
                lambda fl0:
                    (
                        lambda fl1:
                            (
                                lambda nfl:
                                    (
                                        lambda aux:
                                            (
                                                lambda fvm:
                                                    (
                                                        lambda nfxm:
                                                            (
                                                                lambda naux:
                                                                    (
                                                                        lambda do_rsl:
                                                                            (
                                                                                lambda nnfx0:
                                                                                    (
                                                                                        lambda nnfx:
                                                                                            (
                                                                                                lambda nvk:
                                                                                                    (
                                                                                                        lambda nrs:
                                                                                                            (
                                                                                                                lambda ncd0:
                                                                                                                    (
                                                                                                                        lambda ncd:
                                                                                                                            xav_amir_st_cfi_of(
                                                                                                                                xav_amir_mk_st(
                                                                                                                                    al_at(st, 0),
                                                                                                                                    al_at(st, 1),
                                                                                                                                    nfl,
                                                                                                                                    al_at(st, 3),
                                                                                                                                    al_at(st, 4),
                                                                                                                                    nvk,
                                                                                                                                    nrs,
                                                                                                                                    al_at(st, 7),
                                                                                                                                    naux,
                                                                                                                                    nnfx,
                                                                                                                                    al_at(st, 10),
                                                                                                                                    al_at(st, 11),
                                                                                                                                    al_at(st, 12),
                                                                                                                                    ncd
                                                                                                                                ),
                                                                                                                                st
                                                                                                                            )
                                                                                                                    )((xav_cd_clr_ptr60(ncd0, fvm) if al_truthy(do_fx) else ncd0))
                                                                                                            )((
                                                                                                                    lambda cd:
                                                                                                                        ((cd & (262 ^ -1)) if (al_truthy(do_mv) and (not al_num_eq((cd & 262), 0))) else cd)
                                                                                                                )(al_at(st, 13)))
                                                                                                    )((
                                                                                                            xav_amir_refine_fx_slots((fx_slot if pairp(fx_slot) else [fx_slot]), al_at(st, 6))
                                                                                                            if al_truthy(do_rsl)
                                                                                                            else al_at(st, 6)
                                                                                                        ))
                                                                                            )((xav_vk_fx_mask_loop(al_at(st, 5), fvm, 0) if al_truthy(do_fx) else al_at(st, 5)))
                                                                                    )((
                                                                                            xav_nilsm_clr_slots((fx_slot if pairp(fx_slot) else [fx_slot]), nnfx0)
                                                                                            if al_truthy(do_rsl)
                                                                                            else nnfx0
                                                                                        ))
                                                                            )((xav_nfx_clr_mask(al_at(st, 9), fvm) if al_truthy(do_fx) else al_at(st, 9)))
                                                                    )((
                                                                            (xav_flag_pm(fl0, 1) if (not (fx_slot is None)) else None)
                                                                            if al_truthy(al_or((al_bool((not al_num_eq(fvm, 0))) if al_truthy(do_fx1) else None), lambda: do_sl0))
                                                                            else None
                                                                        ))
                                                            )((
                                                                    xav_amir_pack_aux((aux & 65535), (((aux >> 16) & 65535) | fvm), (((aux >> 32) & 65535) & nfxm))
                                                                    if al_truthy(do_fx)
                                                                    else aux
                                                                ))
                                                    )(((fvm ^ 65535) & 65535))
                                            )((xav_fx_vk_mask(em, st) if al_truthy(do_fx) else 0))
                                    )(al_at(st, 8))
                            )((xav_flag_set(fl1, 4096) if al_truthy(do_mv) else fl1))
                    )((xav_flag_set(fl0, 2048) if al_truthy(do_cp) else fl0))
            )(al_at(st, 2))
            if (al_truthy(do_fx) or al_truthy(do_sl0) or al_truthy(do_cp) or al_truthy(do_mv))
            else st
        )
        return xav_amir_make_edges_fx(tail(succs), st, fall_blk, fx_blk, fx_mask, fx_slot, z_blk, z_mask, catch_fall_p, mv_fall_p, cons(cons(sb, est), acc))

# Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
# Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
# provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
# copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
# refinement off them so the argument holds locally rather than through that invariant.
# local
def xav_amir_clear_nonnil_edges(edges: XaiEdgeList, nn_blk: int, r: int, acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        e = head(edges)
        sb = head(e)
        st = tail(e)
        cd = al_at(st, 13)
        nfx = al_at(st, 9)
        if (al_num_eq(sb, nn_blk) and
            al_truthy(xav_cd_np60_p(cd)) and
            al_truthy(xav_nfx_p(nfx, r)) and
            al_num_eq((xav_cd_ptr60(cd) & xav_bitm(r)), 0) and
            (not al_num_eq(xav_fx_vk_mask(xav_bitm(r), st), 0))):
            st1 = xav_amir_st_cfi_of(
                xav_amir_mk_st(
                    al_at(st, 0),
                    al_at(st, 1),
                    al_at(st, 2),
                    al_at(st, 3),
                    al_at(st, 4),
                    al_at(st, 5),
                    al_at(st, 6),
                    al_at(st, 7),
                    al_at(st, 8),
                    xav_nilm_put(xav_nfx_clr(nfx, r), r, None),
                    al_at(st, 10),
                    al_at(st, 11),
                    al_at(st, 12),
                    cd
                ),
                st
            )
            return xav_amir_clear_nonnil_edges(tail(edges), nn_blk, r, cons(cons(sb, st1), acc))
        else:
            return xav_amir_clear_nonnil_edges(tail(edges), nn_blk, r, cons(e, acc))

# Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
# then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
def xav_amir_cempty_blk(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, st: XaiAmirSt) -> int:
    i0 = al_wrap((e - 1))
    fpm = al_at(st, 10)
    if (al_num_eq(al_len(fpm), 0) or (i0 < al_wrap((s + 1)))):
        return -1
    else:
        ins0 = al_at(imap, i0)
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        op0 = head(ins0)
        op1 = head(ins1)
        r = (xav_i1(ins1) if (al_num_eq(op1, 28) and numberp(xav_i1(ins1)) and al_equal(xav_i1(ins1), xav_i2(ins1))) else (xav_i1(ins1) if (al_num_eq(op1, 10) and numberp(xav_i1(ins1)) and al_equal(xav_i2(ins1), 0)) else -1))
        if ((r < 0) or
            (r >= 16) or
            (not (al_num_eq(op0, 5) or al_num_eq(op0, 6))) or
            (not al_eq(xav_fpm_tc_kind(fpm, r), sym("ctop")))):
            return -1
        else:
            cc = xav_i1(ins0)
            tgt = xav_i2(ins0)
            tk = xav_lbl_key(tgt)
            if al_equal(cc, "ne"):
                if (al_truthy(xav_trap_label_p(tgt)) or ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk)))):
                    return fall_blk
                else:
                    return -1
            elif (al_equal(cc, "e") and (tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))):
                return l2b.get(tk)
            else:
                return -1

# Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1.
# local
def xav_amir_cnonempty_blk_from(imap: XaiInstVec, e: int, l2b: XaiStrIntMap, fall_blk: int, ce_blk: int) -> int:
    if (ce_blk < 0):
        return -1
    else:
        i0 = al_at(imap, al_wrap((e - 1)))
        tk = xav_lbl_key(xav_i2(i0))
        if al_equal(xav_i1(i0), "e"):
            return fall_blk
        elif (tk in l2b):
            return l2b.get(tk)
        else:
            return -1

# Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
# `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
def xav_amir_cbound_blk(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, st: XaiAmirSt) -> int:
    fpm = al_at(st, 10)
    if (al_num_eq(al_len(fpm), 0) or (al_wrap((e - s)) < 2)):
        return -1
    else:
        i1 = al_at(imap, al_wrap((e - 2)))
        i0 = al_at(imap, al_wrap((e - 1)))
        if (not (al_eq(head(i1), 22) and
            (al_eq(head(i0), 5) or al_eq(head(i0), 6)) and
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(i1)), sym("cslot")) and
            al_equal(xav_fpm_tc_prov(fpm, xav_i2(i1)), cons(sym("tcb"), 63392)))):
            return -1
        else:
            cc = xav_i1(i0)
            tk = xav_lbl_key(xav_i2(i0))
            tb = (l2b.get(tk) if (tk in l2b) else -1)
            if al_num_eq(tb, fall_blk):
                return -1
            elif al_equal(cc, "ae"):
                return fall_blk
            elif (al_equal(cc, "b") and (tb >= 0)):
                return tb
            else:
                return -1

# `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts).
def xav_fpm_put_facts(fpm: XaiFpMap, facts: list[Any]) -> XaiFpMap:
    if (facts is None):
        return fpm
    else:
        return xav_fpm_put_facts(map_put(fpm, head(head(facts)), tail(head(facts))), tail(facts))

# Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`.
def xav_amir_mark_facts(edges: XaiEdgeList, cb: int, facts: list[Any], acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        ed = head(edges)
        st = tail(ed)
        ned = (
            cons(
                head(ed),
                xav_amir_st_cfi_of(
                    xav_amir_mk_st(
                        al_at(st, 0),
                        al_at(st, 1),
                        al_at(st, 2),
                        al_at(st, 3),
                        al_at(st, 4),
                        al_at(st, 5),
                        al_at(st, 6),
                        al_at(st, 7),
                        al_at(st, 8),
                        al_at(st, 9),
                        xav_fpm_put_facts(al_at(st, 10), facts),
                        al_at(st, 11),
                        al_at(st, 12),
                        al_at(st, 13)
                    ),
                    st
                )
            )
            if al_num_eq(head(ed), cb)
            else ed
        )
        return xav_amir_mark_facts(tail(edges), cb, facts, cons(ned, acc))

# Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
# Returns `(values ok desc-or-err)`.
# local
def xav_amir_blk_desc(b: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, eq_m: dict[Any, Any], need_ubnd: bool):
    br = al_at(bmap, b)
    s = head(br)
    e = tail(br)
    nb1 = al_wrap((b + 1))
    succs, is_jtbl, fall_err, disp_tlbl, jlidx = xav_amir_block_succs_site(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map)
    if (not (fall_err is None)):
        return (None, fall_err)
    else:
        jinfo = (
            (
                sym("jtbl-err")
                if ((disp_tlbl is None) or (not (disp_tlbl in jspan_map)) or (jlidx < 0))
                else [jlidx, disp_tlbl, jspan_map.get(disp_tlbl)]
            )
            if al_truthy(is_jtbl)
            else None
        )
        next_tail_k = (
            (
                lambda nbr:
                    (
                        lambda ns:
                            (xav_i2(al_at(imap, ns)) if al_truthy(xav_amir_catch_ret_tail_p(imap, ns, tail(nbr))) else 0)
                    )(xav_amir_skip_lbls(imap, head(nbr), tail(nbr)))
            )(al_at(bmap, nb1))
            if ((nb1 < nb) and al_equal(succs, [nb1]))
            else 0
        )
        if al_eq(jinfo, sym("jtbl-err")):
            return (None, (fn_name + ": jump-table dispatch " + str(disp_tlbl) + " failed bounds-site match"))
        else:
            fx_blk, fx_mask, z_blk, z_mask, fx_slots = (
    lambda pre:
        (
            lambda gb, gm:
                (
                    lambda zb, zm:
                        (
                            (gb, gm, zb, zm, xav_fx_guard_slot(imap, s, e))
                            if (gb >= 0)
                            else (
                                lambda ib, im:
                                    (
                                        (ib, im, zb, zm, xav_fx_guard_slot(imap, s, e))
                                        if (ib >= 0)
                                        else (
                                            lambda fb, fsl:
                                                (
                                                    (fb, 0, zb, zm, fsl)
                                                    if (fb >= 0)
                                                    else (zb, zm, -1, 0, (None if (zb < 0) else xav_fx_guard_slot(imap, s, e)))
                                                )
                                        )(*(xav_fx_flag_slot_edge(imap, s, e, l2b, nb1)))
                                    )
                            )(*(xav_impl_guard_edge(imap, s, e, l2b, nb1, (nth(1, pre) if pairp(pre) else None))))
                        )
                )(*(xav_zero_guard_edge(imap, s, e, l2b, nb1, (nth(0, pre) if pairp(pre) else None))))
        )(*(xav_fx_guard_edge(imap, s, e, l2b, nb1, (nth(0, pre) if pairp(pre) else None))))
)((None if al_num_eq(al_len(eq_m), 0) else eq_m.get(b)))
            ub_blk, ub_reg, ub_lim, ub_copy = (xav_ubnd_branch_edge(imap, s, e, l2b, nb1) if al_truthy(need_ubnd) else (-1, -1, 0, -1))
            nn_blk, nn_reg = xav_nonnil_guard_edge(imap, s, e, l2b, nb1)
            return (True, [
                s,
                e,
                succs,
                is_jtbl,
                disp_tlbl,
                jinfo,
                next_tail_k,
                fx_blk,
                fx_mask,
                z_blk,
                z_mask,
                fx_slots,
                ub_blk,
                ub_reg,
                ub_lim,
                xav_amir_fallthrough_catch_ptr_p(imap, s, e),
                xav_amir_fallthrough_mv_marker_p(imap, s, e, l2b, nb1),
                (
                    lambda pre:
                        xav_amir_clo_guard_info(
                            imap,
                            s,
                            e,
                            l2b,
                            nb1,
                            (nth(0, pre) if pairp(pre) else None),
                            (nth(2, pre) if pairp(pre) else {})
                        )
                )((None if al_num_eq(al_len(eq_m), 0) else eq_m.get(b))),
                ub_copy,
                nn_blk,
                nn_reg
            ])

# Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
# fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
# !unique: in_states: (!vec any), bcache: (!vec any)
def xav_amir_wl_loop(wl: XaiIntList, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, in_states: list[Any], fn_name: str, meta_ngc, rt_tbls: Any, code_lbls: XaiStrSet, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, seen_jtbls: XaiStrSet, steps: int, eq_m: dict[Any, Any], need: int, bcache: list[Any]):
    if (wl is None):
        if al_truthy(has_jtbl_meta):
            uerr = xav_amir_check_unreached_jtbls(map_keys(jtbl_map), seen_jtbls, fn_name)
            if (uerr is None):
                return (True, "OK")
            else:
                return (None, uerr)
        else:
            return (True, "OK")
    elif (steps <= 0):
        return (None, (fn_name + ": AIR MIR CFG verifier exceeded iteration bound"))
    else:
        b = head(wl)
        rem = tail(wl)
        cached = al_at(bcache, b)
        ok_d, desc = (
    (True, cached)
    if (not (cached is None))
    else xav_amir_blk_desc(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, jspan_map, eq_m, al_bool((not al_num_eq((need & 1), 0))))
)
        if (ok_d is None):
            return (None, desc)
        else:
            bcache2: list[Any] = (bcache if (not (cached is None)) else map_put(bcache, b, desc))  # !unique
            s = al_at(desc, 0)
            e = al_at(desc, 1)
            succs = al_at(desc, 2)
            is_jtbl = al_at(desc, 3)
            disp_tlbl = al_at(desc, 4)
            seen2 = (seen_jtbls if (disp_tlbl is None) else map_put(seen_jtbls, disp_tlbl, True))
            ok_b, out_st, cedges, err_b = xav_amir_exec_blk(s, e, imap, al_at(in_states, b), fn_name, meta_ngc, is_jtbl, al_at(desc, 5), al_at(desc, 6), l2b, rt_tbls, code_lbls, None, None, 0, 0, 0, None, need, jspan_map)
            if (ok_b is None):
                return (None, err_b)
            else:
                nb1 = al_wrap((b + 1))
                fx_edges0 = xav_amir_make_edges_fx(succs, out_st, nb1, al_at(desc, 7), al_at(desc, 8), al_at(desc, 11), al_at(desc, 9), al_at(desc, 10), al_at(desc, 15), al_at(desc, 16), None)
                fx_edges = (
                    fx_edges0
                    if (al_at(desc, 19) < 0)
                    else xav_amir_clear_nonnil_edges(fx_edges0, al_at(desc, 19), al_at(desc, 20), None)
                )
                ub_blk = al_at(desc, 12)
                ub_edges1 = (
                    fx_edges
                    if (ub_blk < 0)
                    else xav_ubnd_mark_edges(fx_edges, ub_blk, al_at(desc, 13), al_at(desc, 14), None)
                )
                ub_edges0 = (
                    ub_edges1
                    if ((ub_blk < 0) or (al_at(desc, 18) < 0))
                    else xav_ubnd_mark_edges(ub_edges1, ub_blk, al_at(desc, 18), al_at(desc, 14), None)
                )
                ub_edges2 = (
                    ub_edges0
                    if (al_at(desc, 17) is None)
                    else xav_amir_mark_clo_edges(ub_edges0, al_at(desc, 17), None)
                )
                ub_edges = (
                    lambda hp_blk, hp_reg, hp_d:
                        (ub_edges2 if (hp_blk < 0) else xav_amir_mark_hp_edges(ub_edges2, hp_blk, hp_reg, hp_d, None))
                )(*(xav_amir_hp_prove_edge(imap, s, e, l2b, nb1, al_at(out_st, 10))))
                nz_edges = (
                    lambda nz_blk, nz_m:
                        (ub_edges if (nz_blk < 0) else xav_amir_mark_nz_edges(ub_edges, nz_blk, nz_m, None))
                )(*(xav_nz_guard_edge(
                        imap,
                        s,
                        e,
                        l2b,
                        nb1,
                        (
                            lambda pre:
                                (nth(0, pre) if pairp(pre) else None)
                        )((None if al_num_eq(al_len(eq_m), 0) else eq_m.get(b)))
                    )))
                all_edges = (
                    (nz_edges if (cedges is None) else xav_append_fast(nz_edges, cedges))
                    if al_truthy(xav_fpm_bare_p(al_at(out_st, 10)))
                    else (
                        lambda ce_blk:
                            (
                                lambda cn_blk:
                                    (
                                        lambda cb_blk:
                                            (
                                                lambda ce0:
                                                    (
                                                        lambda ce1:
                                                            (
                                                                lambda ce2:
                                                                    (ce2 if (cedges is None) else xav_append_fast(ce2, cedges))
                                                            )((ce1 if (cb_blk < 0) else xav_amir_mark_facts(ce1, cb_blk, [cons(34, sym("cbound"))], None)))
                                                    )((ce0 if (cn_blk < 0) else xav_amir_mark_facts(ce0, cn_blk, [cons(32, sym("cnonempty"))], None)))
                                            )((
                                                    nz_edges
                                                    if (ce_blk < 0)
                                                    else xav_amir_mark_facts(nz_edges, ce_blk, [cons(32, sym("cempty")), cons(34, sym("cbound"))], None)
                                                ))
                                    )(xav_amir_cbound_blk(imap, s, e, l2b, nb1, out_st))
                            )(xav_amir_cnonempty_blk_from(imap, e, l2b, nb1, ce_blk))
                    )(xav_amir_cempty_blk(imap, s, e, l2b, nb1, out_st))
                )
                ee = ("" if al_num_eq((need & 4), 0) else xav_amir_entry_edges_err(all_edges))
                if (not al_equal(ee, "")):
                    return (None, (fn_name + "@" + str(al_wrap((e - 1))) + ": " + ee))
                else:
                    is2: list[Any] = xav_amir_prop_edges(all_edges, in_states, nb, rem, fn_name)  # !unique
                    err_p = al_at(is2, al_wrap((nb + 1)))
                    if (not (err_p is None)):
                        return (None, err_p)
                    else:
                        wl2 = al_at(is2, nb)
                        return xav_amir_wl_loop(wl2, nb, bmap, imap, llist, l2b, is2, fn_name, meta_ngc, rt_tbls, code_lbls, has_jtbl_meta, jtbl_map, jspan_map, seen2, al_wrap((steps - 1)), eq_m, need, bcache2)

# Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
# or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
def xav_amir_has_guard_p(insts: list[Any], min_frame) -> bool:
    if (insts is None):
        return None
    elif (pairp(tail(insts)) and
        pairp(tail(tail(insts))) and
        al_equal(head(insts), [70, 11, 504]) and
        (((min_frame <= 4096) and
                al_equal(nth(1, insts), [22, 4, 11]) and
                al_equal(nth(2, insts), [5, "be", "rt_sb_stack_err"])) or
            (al_equal(nth(1, insts), [28, 11, 11]) and
                pairp(nth(2, insts)) and
                al_equal(head(nth(2, insts)), 5) and
                al_equal(nth(1, nth(2, insts)), "e") and
                pairp(tail(tail(tail(insts)))) and
                al_truthy((
                    lambda lok, r3:
                        (
                            True
                            if (al_equal(head(r3), [7, "rt_sb_stack_err"]) and
                                pairp(tail(r3)) and
                                al_equal(nth(1, r3), [0, lok]))
                            else (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                al_equal(nth(1, r3), [5, "b", "rt_sb_stack_err"]) and
                                                                (
                                                                    al_equal(nth(2, r3), [22, 4, 11]) and
                                                                    (al_equal(nth(3, r3), [5, "be", "rt_sb_stack_err"]) and al_equal(nth(4, r3), [0, lok]))
                                                                )
                                                            )
                                                            if al_truthy((
                                                                lambda imm:
                                                                    (
                                                                        numberp(imm) and
                                                                        (al_bool((not f64p(imm))) and (al_bool((imm > 4096)) and al_bool((imm >= min_frame))))
                                                                    )
                                                            )(nth(2, head(r3))))
                                                            else None
                                                        )
                                                        if al_equal(nth(1, head(r3)), 11)
                                                        else None
                                                    )
                                                    if al_equal(head(head(r3)), 11)
                                                    else None
                                                )
                                                if pairp(head(r3))
                                                else None
                                            )
                                            if pairp(tail(tail(tail(tail(r3)))))
                                            else None
                                        )
                                        if pairp(tail(tail(tail(r3))))
                                        else None
                                    )
                                    if pairp(tail(tail(r3)))
                                    else None
                                )
                                if pairp(tail(r3))
                                else None
                            )
                        )
                )(nth(2, nth(2, insts)), tail(tail(tail(insts)))))))):
        return True
    else:
        return xav_amir_has_guard_p(tail(insts), min_frame)

# Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
# label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
# local
def xav_amir_fn_bounds_err(fent, ll, fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts):
    flen = (xav_list_len(fent) if pairp(fent) else -1)
    if (not (al_num_eq(flen, 5) or al_num_eq(flen, 6))):
        return "malformed AIR MIR function entry"
    else:
        fn_name = str(nth(0, fent))
        tot_bytes = nth(2, fent)
        insts = nth(4, fent)
        req_frame = ((tot_bytes + 16) if (numberp(tot_bytes) and (not f64p(tot_bytes)) and (tot_bytes > 0)) else 0)
        if ((not pairp(insts)) or
            (not pairp(head(insts))) or
            (not al_eq(head(head(insts)), 0)) or
            (not pairp(tail(head(insts)))) or
            (not al_equal(xav_lbl_key(xav_i1(head(insts))), xav_lbl_key(fn_name)))):
            return (fn_name + ": AIR MIR function must start with (0 fn-lbl)")
        elif ((nth(3, fent) is None) and (not al_truthy(xav_amir_has_guard_p(insts, req_frame)))):
            return (fn_name + ": missing entry stack guard (gs:[504])")
        else:
            berr = xav_amir_check_bounds_loop(
                insts,
                0,
                fn_name,
                ({} if (ll is None) else ll),
                fn_entries,
                code_lbls,
                strict_p,
                bopts
            )
            if (not (berr is None)):
                return berr
            elif al_truthy(xav_bopts_fpx_p(bopts)):
                return None
            else:
                return xav_amir_fpx_guard_err(insts, fn_name, (nth(5, fent) if al_num_eq(flen, 6) else None))

# Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
# maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
# (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
# bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
# second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
# the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
# frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
# Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
# local
# !unique: -> (!vec any)
def xav_amir_init_in_vec(nb: int, st0: XaiAmirSt) -> list[Any]:
    v: list[Any] = ([None] * (al_wrap((nb + 2))))  # !unique
    return map_put(v, 0, st0)

# Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority.
# local
def xav_amir_wl_run(nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, st0: XaiAmirSt, fn_name: str, meta_ngc, rt_tbls: Any, code_lbls: XaiStrSet, has_jt: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, eq_m: dict[Any, Any], need: int):
    fuel = al_wrap((40000 + al_wrap((64 * nb))))
    ok, msg = xav_amir_wl_loop([0], nb, bmap, imap, llist, l2b, xav_amir_init_in_vec(nb, st0), fn_name, meta_ngc, rt_tbls, code_lbls, has_jt, jtbl_map, jspan_map, {}, fuel, eq_m, ((need | 8) if al_truthy(xav_rt_tbl(rt_tbls, 17, None)) else need), ([None] * nb))
    if al_truthy(ok):
        return (True, msg)
    else:
        ok2, msg2 = xav_amir_wl_loop([0], nb, bmap, imap, llist, l2b, xav_amir_init_in_vec(nb, st0), fn_name, meta_ngc, rt_tbls, code_lbls, has_jt, jtbl_map, jspan_map, {}, fuel, eq_m, (need | 8), ([None] * nb))
        return (None, (msg if al_truthy(ok2) else msg2))

# Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
# passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
# that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
# or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
# once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
# (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
# runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
# with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
# (xav-cfe-en-p; only a reader's self transfers consult it).
# Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
# local
def xav_amir_fn_rt_tbls(rt_tbls: Any, fn_name: str) -> list[Any]:
    mnhr = xav_rt_tbl(rt_tbls, 5, None)
    in_nhr = (al_bool((not (mnhr is None))) and al_bool((fn_name in mnhr)))
    rm = xav_rt_tbl(rt_tbls, 16, None)
    in_rm = (al_bool((not (rm is None))) and al_bool((fn_name in rm)))
    t2m = xav_rt_tbl(rt_tbls, 15, None)
    t2b = (t2m.get(fn_name) if ((not (t2m is None)) and (fn_name in t2m)) else 0)
    mip = xav_rt_tbl(rt_tbls, 13, None)
    in_ip = (al_bool((not (mip is None))) and al_bool((fn_name in mip)))
    fxr = xav_rt_tbl(rt_tbls, 22, None)
    if (vecp(rt_tbls) and (al_len(rt_tbls) >= 22)):
        return [
            al_at(rt_tbls, 0),
            al_at(rt_tbls, 1),
            al_at(rt_tbls, 2),
            al_at(rt_tbls, 3),
            al_at(rt_tbls, 4),
            mnhr,
            al_at(rt_tbls, 6),
            al_at(rt_tbls, 7),
            al_at(rt_tbls, 8),
            al_at(rt_tbls, 9),
            al_at(rt_tbls, 10),
            al_at(rt_tbls, 11),
            al_at(rt_tbls, 12),
            mip,
            al_at(rt_tbls, 14),
            t2m,
            rm,
            al_at(rt_tbls, 17),
            in_nhr,
            in_rm,
            t2b,
            in_ip,
            fxr
        ]
    else:
        return [
            xav_rt_tbl(rt_tbls, 0, {}),
            xav_rt_tbl(rt_tbls, 1, {}),
            xav_rt_tbl(rt_tbls, 2, {}),
            xav_rt_tbl(rt_tbls, 3, {}),
            xav_rt_tbl(rt_tbls, 4, {}),
            mnhr,
            xav_rt_tbl(rt_tbls, 6, None),
            xav_rt_tbl(rt_tbls, 7, None),
            xav_rt_tbl(rt_tbls, 8, None),
            xav_rt_tbl(rt_tbls, 9, None),
            xav_rt_tbl(rt_tbls, 10, None),
            xav_rt_tbl(rt_tbls, 11, None),
            xav_rt_tbl(rt_tbls, 12, None),
            mip,
            xav_rt_tbl(rt_tbls, 14, None),
            t2m,
            rm,
            xav_rt_tbl(rt_tbls, 17, None),
            in_nhr,
            in_rm,
            t2b,
            in_ip,
            fxr
        ]

# Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots).
def xav_amir_verify_fn(fent, fn_entries: XaiStrSet, rt_tbls: Any, code_lbls: XaiStrSet):
    flen = (xav_list_len(fent) if pairp(fent) else -1)
    if (not (al_num_eq(flen, 5) or al_num_eq(flen, 6))):
        return (None, "malformed AIR MIR function entry", 0)
    else:
        fn_name = str(nth(0, fent))
        meta_ngc = nth(1, fent)
        ftbls = xav_amir_fn_rt_tbls(rt_tbls, fn_name)
        icache = al_at(ftbls, 9)
        idx_res = (
            icache.get(fn_name)
            if ((not (icache is None)) and (fn_name in icache))
            else xav_index_fn(nth(4, fent))
        )
        n = nth(0, idx_res)
        imap = nth(1, idx_res)
        bmap = nth(2, idx_res)
        nb = nth(3, idx_res)
        l2b = nth(4, idx_res)
        llist = nth(5, idx_res)
        need_ptr60 = nth(7, idx_res)
        cd0 = (72057594037927936 if al_truthy(need_ptr60) else 0)
        cfi_p = (
            True
            if (not (nth(8, idx_res) is None))
            else (lambda ec: (al_bool((not (ec is None))) and al_bool((fn_name in ec))))(al_at(ftbls, 10))
        )
        root_v = (lambda er: (None if (er is None) else al_map_get_or(er, fn_name, None)))(al_at(ftbls, 11))
        reader_p = xav_amir_env_reader_p(fn_name, ftbls)
        need = (((1 if al_truthy(nth(6, idx_res)) else 0) | (2 if al_truthy(cfi_p) else 0)) | (4 if al_truthy(reader_p) else 0))
        am0 = (0 if al_truthy(al_at(ftbls, 18)) else 4096)
        in0 = (
            xav_amir_st_cfie(
                xav_amir_mk_st(0, 0, 0, am0, 0, 1515543125, 0, None, 0, 0, {}, {}, 0, cd0),
                2049,
                1024,
                None,
                (4294967296 if al_truthy(reader_p) else 0)
            )
            if al_truthy(cfi_p)
            else xav_amir_mk_st(0, 0, 0, am0, 0, 1515543125, 0, None, 0, 0, {}, {}, 0, cd0)
        )
        vok, vmsg, vn = (
    (
        lambda jok, jerr, jtbl_map, claimed:
            (
                (None, jerr, n)
                if (jok is None)
                else (
                    lambda cerr, jspan_map:
                        (
                            (None, cerr, n)
                            if (not (cerr is None))
                            else (
                                lambda ok, msg:
                                    ((True, "OK", n) if al_truthy(ok) else (None, msg, n))
                            )(*(xav_amir_wl_run(nb, bmap, imap, llist, l2b, in0, fn_name, meta_ngc, ftbls, code_lbls, True, jtbl_map, jspan_map, xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, True, jtbl_map), need)))
                        )
                )(xav_amir_check_unclaimed_jtbl_lbls(llist, claimed, fn_name), xav_amir_build_jspan_map(nth(5, fent), {}))
            )
    )(*(xav_amir_build_jtbl_map(nth(5, fent), l2b, fn_name, {}, {})))
    if al_num_eq(flen, 6)
    else (
        lambda ok, msg:
            ((True, "OK", n) if al_truthy(ok) else (None, msg, n))
    )(*(xav_amir_wl_run(nb, bmap, imap, llist, l2b, in0, fn_name, meta_ngc, ftbls, code_lbls, None, {}, {}, xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, None, {}), need)))
)
        if ((not al_truthy(vok)) or (root_v is None)):
            return (vok, vmsg, vn)
        elif stringp(root_v):
            return (None, (fn_name + root_v), vn)
        elif al_truthy(xav_env_ext_entry_p(fn_name)):
            return (None, (fn_name + ": externally callable entry reads r10 as its closure environment on entry;" + " another unit can enter it without a verified environment"), vn)
        elif al_eq(root_v, sym("wp-top")):
            return (None, (fn_name + ": top-level function reads r10 as its closure environment on entry;" + " the host enters it through its static closure record"), vn)
        else:
            return (None, (fn_name + ": root entrypoint reads r10 as its closure environment on entry, but no verified" + " caller in this dump passes it one (no function that does not read r10 itself reaches it" + " through direct transfers or entry addresses)"), vn)

# Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
# table name already defined by any function.
def xav_amir_dup_jtbl_names(jtbls, fname: str, owners: XaiStrStrMap):
    if (not pairp(jtbls)):
        return (owners, None)
    elif (not (pairp(head(jtbls)) and stringp(head(head(jtbls))))):
        return xav_amir_dup_jtbl_names(tail(jtbls), fname, owners)
    else:
        k = head(head(jtbls))
        if (k in owners):
            return (owners, (fname + ": jump table " + k + " already defined by " + owners.get(k)))
        else:
            return xav_amir_dup_jtbl_names(tail(jtbls), fname, map_put(owners, k, ("table of " + fname)))

# Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`.
def xav_amir_dup_jtbl_fns(fents: list[Any], owners: XaiStrStrMap):
    if (not pairp(fents)):
        return (owners, None)
    else:
        fe = head(fents)
        if (pairp(fe) and al_num_eq(xav_list_len(fe), 6)):
            o1, err = xav_amir_dup_jtbl_names(nth(5, fe), str(nth(0, fe)), owners)
            if (err is None):
                return xav_amir_dup_jtbl_fns(tail(fents), o1)
            else:
                return (o1, err)
        else:
            return xav_amir_dup_jtbl_fns(tail(fents), owners)

# Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated.
def xav_amir_collect_entries(fents: list[Any], m: XaiStrSet) -> XaiStrSet:
    if (fents is None):
        return m
    else:
        fe = head(fents)
        nm = (str(nth(0, fe)) if pairp(fe) else None)
        return xav_amir_collect_entries(tail(fents), (m if (nm is None) else map_put(m, xav_lbl_key(nm), True)))

# Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts.
def xav_amir_verify_fns_loop(fents: list[Any], fn_entries: XaiStrSet, rt_tbls: Any, code_lbls: XaiStrSet, nf: int, ni: int):
    if (fents is None):
        return (True, "OK", nf, ni)
    else:
        ok, msg, cnt = xav_amir_verify_fn(head(fents), fn_entries, rt_tbls, code_lbls)
        if (ok is None):
            return (None, msg, nf, ni)
        else:
            return xav_amir_verify_fns_loop(tail(fents), fn_entries, rt_tbls, code_lbls, al_wrap((nf + 1)), al_wrap((ni + cnt)))

# Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
# `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
# proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
# (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
# crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
# numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
# one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
# (values shape-err code-lbls owners dup-err ll).
# local
def xav_amir_pre_insts(insts, idx: int, fname: str, code_lbls: XaiStrSet, owners: XaiStrStrMap, dup_err, ll: XaiStrSet):
    if (insts is None):
        return (None, code_lbls, owners, dup_err, ll)
    elif (not pairp(insts)):
        return ((fname + ": instruction stream is not a proper list"), code_lbls, owners, dup_err, ll)
    else:
        ins = head(insts)
        alen = (xav_list_len(ins) if pairp(ins) else -1)
        if (not ((alen > 0) and numberp(head(ins)) and (head(ins) >= 0) and (head(ins) <= 272))):
            return ((fname + "@" + str(idx) + ": malformed IR instruction (expected a proper list headed by an opcode 0..272): " + str(ins)), code_lbls, owners, dup_err, ll)
        elif ((not al_eq(head(ins), 0)) or (alen < 2)):
            return xav_amir_pre_insts(tail(insts), al_wrap((idx + 1)), fname, code_lbls, owners, dup_err, ll)
        else:
            l = xav_i1(ins)
            k = xav_lbl_key(l)
            named = (stringp(l) or numberp(l))
            dup1 = (dup_err if (not (dup_err is None)) else ((fname + ": duplicate label definition " + str(l) + " (already defined by " + owners.get(k) + ")") if (al_truthy(named) and (k in owners)) else None))
            return xav_amir_pre_insts(tail(insts), al_wrap((idx + 1)), fname, map_put(code_lbls, k, True), (map_put(owners, k, fname) if (al_truthy(named) and (dup1 is None)) else owners), dup1, (map_put(ll, k, True) if (al_num_eq(alen, 2) and al_truthy(xav_lbl_operand_ok_p(l))) else ll))

# True when `xs` is a proper list of label strings.
def xav_amir_jtbl_strs_ok_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (not stringp(head(xs))):
        return None
    else:
        return xav_amir_jtbl_strs_ok_p(tail(xs))

# Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
# `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
def xav_amir_jtbls_shape_err(jtbls, fn_name: str):
    if (jtbls is None):
        return None
    elif (not pairp(jtbls)):
        return (fn_name + ": malformed AIR MIR jump-table metadata (expected proper list)")
    else:
        jt = head(jtbls)
        if (pairp(jt) and
            (xav_list_len(jt) >= 2) and
            stringp(head(jt)) and
            al_truthy(xav_str_starts_with_p(head(jt), "xjtbl_")) and
            al_truthy(xav_amir_jtbl_strs_ok_p(tail(jt)))):
            return xav_amir_jtbls_shape_err(tail(jtbls), fn_name)
        else:
            return (fn_name + ": malformed AIR MIR jump-table entry: " + str(jt))

# Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
# (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
# BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
# `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
# for a malformed entry); after a shape error the other results are not used.
# local
def xav_amir_pre_fns(fents, code_lbls: XaiStrSet, owners: XaiStrStrMap, dup_err, lls: list[Any]):
    if (not pairp(fents)):
        return (None, code_lbls, dup_err, reverse(lls))
    else:
        fe = head(fents)
        flen = (xav_list_len(fe) if pairp(fe) else -1)
        cl0 = (
            map_put(code_lbls, xav_lbl_key(str(nth(0, fe))), True)
            if (pairp(fe) and (not (nth(0, fe) is None)))
            else code_lbls
        )
        if (not (al_num_eq(flen, 5) or al_num_eq(flen, 6))):
            return xav_amir_pre_fns(tail(fents), cl0, owners, dup_err, cons(None, lls))
        else:
            ngc = nth(1, fe)
            fname = str(nth(0, fe))
            if (not (numberp(ngc) and (ngc >= 0) and (ngc <= 2147483647))):
                return ((fname + ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): " + str(ngc)), cl0, dup_err, None)
            else:
                ie, cl1, own1, dup1, ll = xav_amir_pre_insts(nth(4, fe), 0, fname, cl0, owners, dup_err, {})
                je = (xav_amir_jtbls_shape_err(nth(5, fe), fname) if ((ie is None) and al_num_eq(flen, 6)) else None)
                if ((not (ie is None)) or (not (je is None))):
                    return ((je if (ie is None) else ie), cl1, dup1, None)
                else:
                    return xav_amir_pre_fns(tail(fents), cl1, own1, dup1, cons(ll, lls))

# Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
# fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
# the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
# malformed MIR function entry / instruction stream, dup-err nil or the first label
# defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
# xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
# exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
# silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
# words to code this verifier only checked elsewhere or never.
def xav_amir_dump_pre(form):
    if (not al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "x64"), form))):
        return ("malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", {}, None, None)
    elif ((nth(2, form) is None) and (nth(3, form) is None) and (nth(4, form) is None)):
        return ("empty xa-air-mir-dump (no AIR or MIR input)", {}, None, None)
    elif (not (xav_mir_dump_form_ev_err(form, "x64") is None)):
        return (("[" + str(nth(1, form)) + " MIR] " + str(xav_mir_dump_form_ev_err(form, "x64"))), {}, None, None)
    else:
        owners0, jerr = (
    ({}, None)
    if (xav_list_len(nth(4, form)) < 0)
    else xav_amir_dup_jtbl_fns(xav_mir_dump_strip_ev_fns(nth(4, form)), {})
)
        e, code_lbls, dup_err, llmaps = xav_amir_pre_fns(xav_mir_dump_strip_ev_fns(nth(4, form)), {}, owners0, jerr, None)
        return ((None if (e is None) else ("[" + str(nth(1, form)) + " MIR] " + e)), code_lbls, dup_err, llmaps)

# Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables.
def xav_verify_air_form_rt(form, rt_tbls: Any):
    if (not pairp(form)):
        return (None, "AIR dump root must be a list", 0, 0, 0)
    elif al_equal(xav_air_id(head(form)), "air-module"):
        ok, msg, nf = xav_air_verify_mod(form)
        return (ok, msg, nf, 0, 0)
    elif (pairp(xav_mir_dump_root_of(form, "x64")) and al_num_eq(xav_list_len(form), 6)):
        return (None, "rt-air-v1 requires linked-image verification with --image", 0, 0, 0)
    elif pairp(xav_mir_dump_root_of(form, "x64")):
        serr, code_lbls, dup_err, llmaps = xav_amir_dump_pre(form)
        if (not (serr is None)):
            return (None, serr, 0, 0, 0)
        else:
            mode = nth(1, form)
            hmod = nth(2, form)
            lmod = nth(3, form)
            mir_fns = xav_mir_dump_strip_ev_fns(nth(4, form))
            ok_h, msg_h, nf_h = (
    (True, "OK", 0)
    if (hmod is None)
    else xav_air_verify_mod_opts(hmod, al_bool((mir_fns is None)))
)
            if (ok_h is None):
                return (None, ("[" + str(mode) + " AIR-H] " + msg_h), 0, 0, 0)
            else:
                ok_l, msg_l, nf_l = (
    (True, "OK", 0)
    if (lmod is None)
    else xav_air_verify_mod_opts(lmod, al_bool((mir_fns is None)))
)
                if (ok_l is None):
                    return (None, ("[" + str(mode) + " AIR-L] " + msg_l), nf_h, 0, 0)
                elif ((not (mir_fns is None)) and (xav_list_len(mir_fns) < 0)):
                    return (None, ("[" + str(mode) + " MIR] malformed mir-fns list (dotted tail)"), al_wrap((nf_h + nf_l)), 0, 0)
                else:
                    fn_entries = xav_amir_collect_entries(mir_fns, {})
                    strict_p = xav_rt_strict_unpriv_p(rt_tbls)
                    bopts = ((1 if al_truthy(xav_rt_image_fpx_p(rt_tbls)) else 0) | (2 if al_truthy(xav_rt_allow_priv_isa_p(rt_tbls)) else 0))
                    d4a_err = (
                        xav_amir_check_unpriv_d4a_fns(mir_fns)
                        if ((not al_truthy(strict_p)) and ((not (hmod is None)) or (not (lmod is None))))
                        else None
                    )
                    if (not (d4a_err is None)):
                        return (None, ("[" + str(mode) + " MIR] " + d4a_err), al_wrap((nf_h + nf_l)), 0, 0)
                    else:
                        b_err, fn_amasks, fn_mvmin, icache, env_callers, env_roots, env_ext = (
    (None, {}, {}, {}, {}, {}, {})
    if ((mir_fns is None) or (not (dup_err is None)))
    else xav_amir_compute_interproc(mir_fns, llmaps, [fn_entries, code_lbls, strict_p, bopts])
)
                        fn_mvmin1 = (
                            xav_t2_seed_raw_mv_mvmin(nth(4, form), lmod, fn_mvmin, icache)
                            if ((not (mir_fns is None)) and (dup_err is None) and (b_err is None))
                            else fn_mvmin
                        )
                        mir_nhr = (
                            xav_amir_compute_nhr_set(mir_fns, xav_rt_tbl(rt_tbls, 0, {}), icache)
                            if ((not (mir_fns is None)) and (dup_err is None) and (b_err is None))
                            else {}
                        )
                        mir_ipra = (
                            xav_amir_compute_ipra(mir_fns, mir_nhr, icache)
                            if ((not (mir_fns is None)) and (dup_err is None) and (b_err is None))
                            else {}
                        )
                        fn_fxret = (
                            xav_amir_compute_fxret(mir_fns, icache)
                            if ((not (mir_fns is None)) and (dup_err is None) and (b_err is None))
                            else {}
                        )
                        dump_no_tc = (
                            xav_amir_dump_no_tc_p(mir_fns)
                            if ((not (mir_fns is None)) and (dup_err is None) and (b_err is None))
                            else None
                        )
                        tbls = [
                            xav_rt_tbl(rt_tbls, 0, {}),
                            xav_rt_tbl(rt_tbls, 1, {}),
                            xav_rt_tbl(rt_tbls, 2, {}),
                            xav_rt_tbl(rt_tbls, 3, {}),
                            xav_rt_tbl(rt_tbls, 4, {}),
                            mir_nhr,
                            strict_p,
                            fn_amasks,
                            fn_mvmin1,
                            icache,
                            env_callers,
                            env_roots,
                            env_ext,
                            mir_ipra,
                            dump_no_tc,
                            xav_t2_in_bytes_map(nth(4, form), lmod, {}),
                            xav_t2_raw_mv_set(nth(4, form), lmod),
                            None,
                            None,
                            None,
                            0,
                            None,
                            fn_fxret
                        ]
                        ok_m, msg_m, m_fns, m_insts = ((True, "OK", 0, 0) if (mir_fns is None) else ((None, dup_err, 0, 0) if (not (dup_err is None)) else ((None, b_err, 0, 0) if (not (b_err is None)) else xav_amir_verify_fns_loop(mir_fns, fn_entries, tbls, code_lbls, 0, 0))))
                        if (ok_m is None):
                            return (None, (
                                ("[" + str(mode) + " MIR] " + msg_m)
                                if ((not (dup_err is None)) or (not (b_err is None)))
                                else xav_amir_mir_fail_msg(mir_fns, fn_entries, tbls, code_lbls, form, lmod, str(mode), msg_m)
                            ), al_wrap((nf_h + nf_l)), m_fns, m_insts)
                        else:
                            v2_p = al_equal(nth(1, xav_mir_dump_root_of(form, "x64")), 2)
                            ok_t2, msg_t2 = xav_x64_tier2_verify_mod(nth(4, form), lmod, v2_p)
                            if (ok_t2 is None):
                                return (None, ("[" + str(mode) + " MIR-T2] " + msg_t2), al_wrap((nf_h + nf_l)), m_fns, m_insts)
                            else:
                                return (True, "OK", al_wrap((nf_h + nf_l)), m_fns, m_insts)
    else:
        return (None, ("unknown AIR dump head: " + str(head(form))), 0, 0, 0)

# The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
# (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
# stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
# accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
# local
def xav_amir_mir_fail_msg(mir_fns, fn_entries, tbls: Any, code_lbls, form, lmod, mode: str, msg: str) -> str:
    ok_g, _mg, _gf, _gi = xav_amir_verify_fns_loop(mir_fns, fn_entries, (map_put(tbls, 17, True) if vecp(tbls) else append(tbls, [True])), code_lbls, 0, 0)
    if (not al_truthy(ok_g)):
        return ("[" + mode + " MIR] " + msg)
    else:
        ok_t2, msg_t2 = xav_x64_tier2_verify_mod(nth(4, form), lmod, al_equal(nth(1, xav_mir_dump_root_of(form, "x64")), 2))
        if al_truthy(ok_t2):
            return ("[" + mode + " MIR] " + msg)
        else:
            return ("[" + mode + " MIR-T2] " + msg_t2)

# Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified.
def xav_verify_air_forms_rt(forms: list[Any], rt_tbls: Any, what: str) -> tuple[bool, str, int, int, int]:
    if (forms is None):
        return (None, ("empty AIR file: " + what), 0, 0, 0)
    elif (not (tail(forms) is None)):
        return (None, ("unexpected top-level forms after the AIR dump in " + what), 0, 0, 0)
    else:
        return xav_verify_air_form_rt(head(forms), rt_tbls)

# Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables.
# !caps: (!fs-ro !try)
def xav_verify_air_file_rt(air_path: str, rt_tbls: Any) -> tuple[bool, str, int, int, int]:
    if (not al_truthy(xav_file_exists_p(air_path))):
        return (None, ("AIR file not found: " + air_path), 0, 0, 0)
    else:
        rf = xa_try((lambda : read_file(air_path)))
        if (not (vecp(rf) and al_eq(al_at(rf, 0), sym("ok")))):
            return (None, ("AIR parse error in " + air_path + ": " + str(al_at(rf, 1))), 0, 0, 0)
        else:
            pr = try_parse_lisp(al_at(rf, 1))
            if (not (vecp(pr) and al_eq(al_at(pr, 0), sym("ok")))):
                return (None, ("AIR parse error in " + air_path + ": " + str(al_at(pr, 1))), 0, 0, 0)
            else:
                return xav_verify_air_forms_rt(al_at(pr, 1), rt_tbls, air_path)

# Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
# runtime tables, like xav-verify-lisp-air-rt.
# !caps: (!fs-ro !exec !try)
def xav_verify_lisp_air_o2_rt(comp: str, lisp_path: str, td: str, tag: str, rt_tbls: Any):
    ap = xav_path_join(td, (tag + ".airdump"))
    ok_d, msg_d = xav_run_cmd(
    [comp, "--call", "xa-dump-air-mir-o2-to", "--aln-file-arg", lisp_path, "--arg", ap],
    ("dump-air-o2 " + tag)
)
    if (ok_d is None):
        return (None, msg_d, 0, 0, 0)
    else:
        return xav_verify_air_file_rt(ap, rt_tbls)

# Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables.
# !caps: (!fs-ro !exec !try)
def xav_verify_lisp_air_rt(comp: str, lisp_path: str, td: str, tag: str, m4b_p: bool, rt_tbls: Any):
    ap = xav_path_join(td, (tag + ".airdump"))
    fn_name = ("xa-dump-air-m4b-mir-to" if al_truthy(m4b_p) else "xa-dump-air-mir-to")
    ok_d, msg_d = xav_run_cmd(
    [comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap],
    ("dump-air " + tag)
)
    if (ok_d is None):
        return (None, msg_d, 0, 0, 0)
    else:
        return xav_verify_air_file_rt(ap, rt_tbls)

# True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset).
# local
def xav_fxret_imm8_p(v) -> bool:
    return (numberp(v) and (al_bool((not f64p(v))) and al_equal((v % 8), 0)))

# True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`.
# local
def xav_fxret_has_p(fxm: int, r) -> bool:
    return (
        (al_bool((r >= 0)) and (al_bool((r < 16)) and al_bool((not al_num_eq((fxm & xav_bitm(r)), 0)))))
        if al_truthy(fixnump(r))
        else None
    )

# Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums.
# local
def xav_fxret_set(fxm: int, r) -> int:
    if (al_truthy(fixnump(r)) and
        (r >= 0) and
        (r < 16) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5))):
        return (fxm | xav_bitm(r))
    else:
        return fxm

# Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode).
# local
def xav_fxret_step_noncall(ins: list[Any], fxm: int) -> int:
    op = head(ins)
    base = (fxm & ((xav_gpr_write_superset(ins) ^ 65535) & 65535))
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        if al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 4):
        if al_truthy(xav_fxret_imm8_p(xav_i2(ins))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 163):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if (al_equal(d, s) or (al_truthy(xav_fxret_has_p(fxm, d)) and al_truthy(xav_fxret_has_p(fxm, s)))):
            return xav_fxret_set(base, d)
        else:
            return base
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 25):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))) and al_truthy(xav_fxret_has_p(fxm, xav_i2(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if (al_equal(d, s) or (al_truthy(xav_fxret_has_p(fxm, d)) and al_truthy(xav_fxret_has_p(fxm, s)))):
            return xav_fxret_set(base, d)
        else:
            return base
    elif al_equal(__xar_case_k, 26):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))) or al_truthy(xav_fxret_has_p(fxm, xav_i2(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))) and al_truthy(xav_fxret_imm8_p(xav_i2(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 31):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))) or al_truthy(xav_fxret_imm8_p(xav_i2(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 34):
        sh = xav_i2(ins)
        if (al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))) or (al_truthy(fixnump(sh)) and ((sh & 63) >= 3))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 56):
        if al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 61):
        if al_truthy(xav_fxret_has_p(fxm, xav_i1(ins))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 76):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))) and al_truthy(xav_fxret_has_p(fxm, xav_i3(ins)))):
            return xav_fxret_set(base, xav_i2(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 77):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))) or al_truthy(xav_fxret_imm8_p(xav_i3(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 14):
        if (al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))) and al_truthy(xav_fxret_imm8_p(xav_i3(ins)))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    elif al_equal(__xar_case_k, 148):
        sc = xav_i4(ins)
        if (al_truthy(xav_fxret_has_p(fxm, xav_i2(ins))) and
            al_truthy(xav_fxret_imm8_p(xav_i5(ins))) and
            al_truthy(fixnump(sc)) and
            ((sc >= 3) or al_truthy(xav_fxret_has_p(fxm, xav_i3(ins))))):
            return xav_fxret_set(base, xav_i1(ins))
        else:
            return base
    else:
        return base

# Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`.
# local
def xav_fxret_exec_blk(i: int, e: int, imap: XaiInstVec, fxm: int, fxset: XaiStrSet, deps: list[Any]) -> tuple[bool, int, list[Any]]:
    if (i >= e):
        return (None, fxm, deps)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if al_num_eq(op, 9):
            tgt = xav_i1(ins)
            if al_truthy(xav_trap_label_p(tgt)):
                return (True, 0, deps)
            elif al_equal(tgt, "rt_x64_wr_slow"):
                return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 62463), fxset, deps)
            elif al_truthy(xav_rt_fx_ret_p(tgt)):
                return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, deps)
            elif (stringp(tgt) and
                (not al_truthy(xav_str_ends_with_p(tgt, "$f64"))) and
                (not al_truthy(xav_str_starts_with_p(tgt, "rt_"))) and
                (xav_norm_callee_fn(tgt) in fxset)):
                nt = xav_norm_callee_fn(tgt)
                return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, cons(nt, deps))
            else:
                return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
        elif al_num_eq(op, 59):
            return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
        else:
            return xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, xav_fxret_step_noncall(ins, fxm), fxset, deps)

# Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`.
# local
def xav_fxret_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall: int, nb: int) -> tuple[int, int]:
    i0 = al_wrap((e - 1))
    if (i0 <= s):
        return (-1, 0)
    else:
        last = al_at(imap, i0)
        lop = head(last)
        if (not (al_num_eq(lop, 5) or al_num_eq(lop, 6))):
            return (-1, 0)
        else:
            cc = xav_i1(last)
            tgt = xav_i2(last)
            tb = al_map_get_or(l2b, xav_lbl_key(tgt), -1)
            zf_blk = (-1 if al_num_eq(tb, fall) else (tb if al_equal(cc, "e") else ((fall if (fall < nb) else -1) if al_equal(cc, "ne") else -1)))
            if (zf_blk < 0):
                return (-1, 0)
            else:
                k, kill_m = xav_fx_guard_pre_jcc(imap, s, i0)
                if (k < s):
                    return (-1, 0)
                else:
                    ins1 = al_at(imap, k)
                    op1 = head(ins1)
                    r = (
                        xav_i1(ins1)
                        if ((al_num_eq(op1, 13) or al_num_eq(op1, 31)) and al_equal(xav_i2(ins1), 7))
                        else -1
                    )
                    if (r < 0):
                        return (-1, 0)
                    else:
                        m0 = xav_fxret_set(0, r)
                        m1 = (
                            xav_fxret_set(m0, xav_i2(al_at(imap, al_wrap((k - 1)))))
                            if ((k > s) and
                                al_truthy((
                                    lambda p:
                                        (al_bool(al_num_eq(head(p), 25)) and al_equal(xav_i1(p), r))
                                )(al_at(imap, al_wrap((k - 1))))))
                            else m0
                        )
                        return (zf_blk, (m1 & ((kill_m ^ 65535) & 65535)))

# Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes.
# local
def xav_fxret_push(sb: int, fm: int, inm: list[Any], wl: XaiIntList) -> tuple[list[Any], XaiIntList]:
    old = al_at(inm, sb)
    if (old is None):
        return (map_put(inm, sb, fm), cons(sb, wl))
    else:
        j = (old & fm)
        if al_num_eq(j, old):
            return (inm, wl)
        else:
            return (map_put(inm, sb, j), cons(sb, wl))

# Enqueue all local jump-table successors `succs` with mask `fm`.
# local
def xav_fxret_push_all(succs: XaiIntList, fm: int, inm: list[Any], wl: XaiIntList) -> tuple[list[Any], XaiIntList]:
    if (succs is None):
        return (inm, wl)
    else:
        inm1, wl1 = xav_fxret_push(head(succs), fm, inm, wl)
        return xav_fxret_push_all(tail(succs), fm, inm1, wl1)

# Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`.
# local
def xav_fxret_tail_ok(tgt, fxset: XaiStrSet, deps: list[Any]) -> tuple[bool, list[Any]]:
    if (al_truthy(xav_trap_label_p(tgt)) or al_truthy(xav_rt_fx_ret_p(tgt))):
        return (True, deps)
    elif (stringp(tgt) and
        (not al_truthy(xav_str_ends_with_p(tgt, "$f64"))) and
        (not al_truthy(xav_str_starts_with_p(tgt, "rt_"))) and
        (xav_norm_callee_fn(tgt) in fxset)):
        return (True, cons(xav_norm_callee_fn(tgt), deps))
    else:
        return (None, deps)

# Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum.
# local
def xav_fxret_wl(wl: XaiIntList, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jt: bool, jmap: XaiJtblMap, fxset: XaiStrSet, inm: list[Any], deps: list[Any], steps: int) -> tuple[bool, list[Any]]:
    if (wl is None):
        return (True, deps)
    elif (steps <= 0):
        return (None, None)
    else:
        b = head(wl)
        rem = tail(wl)
        rng = al_at(bmap, b)
        s = head(rng)
        e = tail(rng)
        fm0 = al_at(inm, b)
        if (s >= e):
            if (al_wrap((b + 1)) >= nb):
                return (None, None)
            else:
                inm1, wl1 = xav_fxret_push(al_wrap((b + 1)), fm0, inm, rem)
                return xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps, al_wrap((steps - 1)))
        else:
            trap_p, fm, deps1 = xav_fxret_exec_blk(s, e, imap, fm0, fxset, deps)
            if al_truthy(trap_p):
                return xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps1, al_wrap((steps - 1)))
            else:
                last = al_at(imap, al_wrap((e - 1)))
                lop = head(last)
                if al_num_eq(lop, 21):
                    if al_truthy(xav_fxret_has_p(fm, 0)):
                        return xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps1, al_wrap((steps - 1)))
                    else:
                        return (None, None)
                elif (al_num_eq(lop, 7) or al_num_eq(lop, 8)):
                    tgt = xav_i1(last)
                    tk = xav_lbl_key(tgt)
                    if (tk in l2b):
                        inm1, wl1 = xav_fxret_push(l2b.get(tk), fm, inm, rem)
                        return xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))
                    else:
                        tok, deps2 = xav_fxret_tail_ok(tgt, fxset, deps1)
                        if al_truthy(tok):
                            return xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps2, al_wrap((steps - 1)))
                        else:
                            return (None, None)
                elif (al_num_eq(lop, 5) or al_num_eq(lop, 6)):
                    tgt = xav_i2(last)
                    tk = xav_lbl_key(tgt)
                    fall = al_wrap((b + 1))
                    if (fall >= nb):
                        return (None, None)
                    else:
                        zf_blk, add_m = xav_fxret_guard_edge(imap, s, e, l2b, fall, nb)
                        fm_fall = ((fm | add_m) if al_num_eq(fall, zf_blk) else fm)
                        inm1, wl1 = xav_fxret_push(fall, fm_fall, inm, rem)
                        if (tk in l2b):
                            tb = l2b.get(tk)
                            fm_t = ((fm | add_m) if al_num_eq(tb, zf_blk) else fm)
                            inm2, wl2 = xav_fxret_push(tb, fm_t, inm1, wl1)
                            return xav_fxret_wl(wl2, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm2, deps1, al_wrap((steps - 1)))
                        else:
                            tok, deps2 = xav_fxret_tail_ok(tgt, fxset, deps1)
                            if al_truthy(tok):
                                return xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps2, al_wrap((steps - 1)))
                            else:
                                return (None, None)
                elif al_num_eq(lop, 60):
                    succs, is_jt, jerr, _d = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap)
                    if (al_truthy(is_jt) and (jerr is None)):
                        inm1, wl1 = xav_fxret_push_all(succs, fm, inm, rem)
                        return xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))
                    else:
                        return (None, None)
                else:
                    if (al_wrap((b + 1)) >= nb):
                        return (None, None)
                    else:
                        inm1, wl1 = xav_fxret_push(al_wrap((b + 1)), fm, inm, rem)
                        return xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))

# Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0.
# local
def xav_fxret_seed_roots(ks: XaiIntList, inm: list[Any]) -> list[Any]:
    if (ks is None):
        return inm
    else:
        return xav_fxret_seed_roots(tail(ks), map_put(inm, head(ks), 0))

# Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`.
# local
def xav_fxret_check_fn(fe, icache: dict[Any, Any], fxset: XaiStrSet) -> tuple[bool, list[Any]]:
    fn_name = str(nth(0, fe))
    idx_res = (icache.get(fn_name) if (fn_name in icache) else xav_index_fn(nth(4, fe)))
    n = nth(0, idx_res)
    imap = nth(1, idx_res)
    bmap = nth(2, idx_res)
    nb = nth(3, idx_res)
    l2b = nth(4, idx_res)
    llist = nth(5, idx_res)
    if ((nb <= 0) or al_truthy(xav_str_ends_with_p(fn_name, "$f64"))):
        return (None, None)
    else:
        has_jt = al_bool(al_num_eq(xav_list_len(fe), 6))
        jmap = (
            (
                lambda jok, _je, jm, _cl:
                    (jm if al_truthy(jok) else {})
            )(*(xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, {}, {})))
            if al_truthy(has_jt)
            else {}
        )
        roots = cons(0, map_keys(xav_eq_addr_blks(imap, 0, n, l2b, {})))
        inm = xav_fxret_seed_roots(roots, ([None] * nb))
        return xav_fxret_wl(roots, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, None, al_wrap((1000 + al_wrap((64 * nb)))))

# Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`.
# local
def xav_fxret_init_set(fents: list[Any], acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(fents)):
        return acc
    elif (not pairp(head(fents))):
        return xav_fxret_init_set(tail(fents), acc)
    else:
        nm = str(nth(0, head(fents)))
        return xav_fxret_init_set(tail(fents), (
            acc
            if (al_truthy(xav_str_ends_with_p(nm, "$f64")) or al_truthy(xav_str_starts_with_p(nm, "rt_")))
            else map_put(acc, nm, True)
        ))

# True when every callee recorded in `deps` remains in `fxset`.
# local
def xav_fxret_deps_ok_p(deps: list[Any], fxset: XaiStrSet) -> bool:
    if (deps is None):
        return True
    elif (not (head(deps) in fxset)):
        return None
    else:
        return xav_fxret_deps_ok_p(tail(deps), fxset)

# One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank.
# local
def xav_fxret_pass(fents: list[Any], icache: dict[Any, Any], fxset: XaiStrSet, depm: dict[Any, Any], first_p: bool, chg: bool) -> tuple[XaiStrSet, dict[Any, Any], bool]:
    if (not pairp(fents)):
        return (fxset, depm, chg)
    else:
        fe = head(fents)
        nm = (str(nth(0, fe)) if pairp(fe) else "")
        if ((not pairp(fe)) or
            (not (nm in fxset)) or
            ((not al_truthy(first_p)) and
                al_truthy(xav_fxret_deps_ok_p(al_map_get_or(depm, nm, None), fxset)))):
            return xav_fxret_pass(tail(fents), icache, fxset, depm, first_p, chg)
        else:
            ok, deps = xav_fxret_check_fn(fe, icache, fxset)
            if al_truthy(ok):
                return xav_fxret_pass(tail(fents), icache, fxset, map_put(depm, nm, deps), first_p, chg)
            else:
                return xav_fxret_pass(tail(fents), icache, map_del(fxset, nm), map_del(depm, nm), first_p, True)

# Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged).
# local
def xav_fxret_fix(fents: list[Any], icache: dict[Any, Any], fxset: XaiStrSet, depm: dict[Any, Any], first_p: bool, steps: int) -> XaiStrSet:
    if (steps <= 0):
        return {}
    else:
        fx1, dm1, chg = xav_fxret_pass(fents, icache, fxset, depm, first_p, None)
        if al_truthy(chg):
            return xav_fxret_fix(fents, icache, fx1, dm1, None, al_wrap((steps - 1)))
        else:
            return fx1

# Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum.
def xav_amir_compute_fxret(fents: list[Any], icache: dict[Any, Any]) -> XaiStrSet:
    s0 = xav_fxret_init_set(fents, {})
    if al_num_eq(al_len(s0), 0):
        return s0
    else:
        return xav_fxret_fix(fents, icache, s0, {}, True, 32)

