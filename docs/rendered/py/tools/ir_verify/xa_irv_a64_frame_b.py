# [Alien pure view (python) | 151 fns, 0 structs | 0 effectful]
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Post-step hook of the AArch64 step (xav-a64-step-inst) on its post-state `nst`: a dead scratch spill
# (xav-a64-dead-spill-p) marks its stack word (eslots bit 4), a call-clobbered-dead own-stack spill marks
# its stack word (eslots bit 8), and handler/call MV delivery facts advance (xav-a64-hdlv-post). A call leaves x16/x17
# as dead scratch and, when `mv-en` holds and `[x28 + 224]` was clean before the call (`flags` bit 4), seeds `hdlv`
# `DLV` + `FRESH` for any dead `x1..x7` lanes so a verified multi-value receive cascade can revive them.
def xav_a64_step_post(ins: list[Any], st: list[Any], nst: list[Any], mv_en: bool) -> list[Any]:
    op = head(ins)
    if (al_num_eq(al_at(st, 31), 0) and
        (not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldur-x")) else None))(op)))):
        return nst
    else:
        n0 = (nst if al_num_eq(al_at(st, 33), 0) else (xav_a64_mark_cd_stp(ins, st, nst) if al_truthy(xav_a64_cd_stp_pre_p(ins)) else (xav_a64_mark_cd_own(ins, st, nst) if al_truthy(xav_a64_cd_own_spill_p(ins, st)) else nst)))
        n1 = (
            (
                lambda _s, boff:
                    (
                        lambda w:
                            map_put(n0, 23, map_put(al_at(n0, 23), w, (al_map_get_or(al_at(n0, 23), w, 0) | 4)))
                    )(al_wrap((boff + xav_i3(ins))))
            )(*(xav_a64_stk_base_off(xav_i2(ins), st)))
            if al_truthy(xav_a64_dead_spill_p(ins, st))
            else n0
        )
        n2 = xav_a64_hdlv_post(ins, st, n1)
        if (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
            cd7 = (
                (al_at(n2, 33) & 254)
                if (al_truthy(mv_en) and (not al_num_eq((al_at(st, 20) & 16), 0)))
                else 0
            )
            h0 = (al_at(n2, 31) | xav_a64_dead_bits(196608))
            h1 = (h0 if al_num_eq(cd7, 0) else ((cd7 | 256) | (h0 & (2251799813685247 ^ -1))))
            return map_put(map_put(n2, 16, (al_at(n2, 16) | 196608)), 31, h1)
        else:
            return n2

# Handler delivery facts (state slot 31, `hdlv`), set at a catch-handler entry (xav-a64-hdl-hdlv) or after a cleared
# multi-value call (xav-a64-step-post) and only weakened afterwards: bits 1..7 (DLV) the dead lanes x1..x7 still as
# left; 256 (FRESH) the multi-value count [x28 + 216] and marker [x28 + 224] unchanged; 512 (MKOK) the entry marker
# proven equal to x29 on this path; 1024 (EQM) the flags hold `entry marker == x29`; 2048 (GTV) the flags satisfy
# `gt` only when the entry marker equals x29 and the entry count exceeds J (bits 12..14); bits 15..32 x0..x17 holding
# the entry marker; bits 33..50 x0..x17 holding the entry count; bits 51..58 the dead scratch registers
# (xav-a64-dead-m, xav-a64-hdlv-dead).
def xav_a64_hdlv_post(ins: list[Any], st: list[Any], nst: list[Any]) -> list[Any]:
    h = al_at(st, 31)
    if (al_num_eq(h, 0) and
        (not al_eq(head(ins), sym("ldr-x"))) and
        (not al_eq(head(ins), sym("ldur-x")))):
        return nst
    else:
        hl = (
            (h & 2251799813685247)
            if (al_truthy(al_at(nst, 1)) and
                al_truthy(al_at(nst, 2)) and
                al_num_eq(al_at(st, 3), al_at(nst, 3)))
            else 0
        )
        n2 = map_put(nst, 31, ((0 if al_num_eq(hl, 0) else xav_a64_hdlv_next(ins, st, hl)) | xav_a64_hdlv_dead(ins, st, h)))
        if ((not al_num_eq(hl, 0)) and al_truthy(xav_a64_hdlv_revive_p(ins, st, hl))):
            d = xav_i1(ins)
            clr = (xav_bit(xav_i1(ins)) ^ 2147483647)
            return map_put(map_put(map_put(n2, 16, (al_at(n2, 16) & clr)), 33, (al_at(n2, 33) & clr)), 22, (
                (al_at(n2, 22) | xav_bit(d))
                if al_truthy(xav_a64_elig_reg_p(xav_i3(ins), al_at(st, 22)))
                else al_at(n2, 22)
            ))
        else:
            return n2

# Dead scratch bits (hdlv 51..58) after `ins` from facts `h`: a write retires its registers, while a copy of a dead
# register or a whole-word reload of a marked dead stack word (eslots bit 4) at or above sp into x8 or x11..x17 makes
# the destination dead (a stale word below sp keeps its mark but grants no spill permission).
# local
def xav_a64_hdlv_dead(ins: list[Any], st: list[Any], h: int) -> int:
    op = head(ins)
    dm = xav_a64_dead_m(h)
    d = (dm & (xav_a64_gpr_write_mask(ins) ^ -1))
    rd = (
        xav_i1(ins)
        if ((al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x")) or al_eq(op, sym("mov-rr"))) and
            al_truthy(fixnump(xav_i1(ins))))
        else -1
    )
    return xav_a64_dead_bits(
        (d if (not ((rd >= 0) and (rd < 18) and al_truthy(fixnump(xav_i2(ins))))) else ((
            (d | xav_bit(rd))
            if ((xav_i2(ins) < 18) and (not al_num_eq((dm & xav_bit(xav_i2(ins))), 0)))
            else d
        ) if al_eq(op, sym("mov-rr")) else (d if (not al_truthy(fixnump(xav_i3(ins)))) else (
            lambda is_stk, boff:
                (
                    lambda w:
                        (
                            (d | xav_bit(rd))
                            if (al_truthy(is_stk) and
                                (w >= al_at(st, 0)) and
                                al_num_eq((al_map_get_or(al_at(st, 23), w, 0) & 4), 4))
                            else d
                        )
                )(al_wrap((boff + xav_i3(ins))))
        )(*(xav_a64_stk_base_off(xav_i2(ins), st))))))
    )

# Handler delivery facts of a CFG join of states `a` and `b` (xav-a64-st-merge): the lane, count and flag facts hold
# only when they hold on both edges (AND), and a register stays dead scratch when it is an unknown-offset pointer on an
# edge and, on each edge, either dead scratch or no frame, stack, TC or catch pointer at all.
def xav_a64_hdlv_merge(a: list[Any], b: list[Any]) -> int:
    ha = al_at(a, 31)
    hb = al_at(b, 31)
    return (((ha & hb) & 2251799813685247) | xav_a64_dead_bits(((al_at(a, 16) | al_at(b, 16)) & ((xav_a64_dead_m(ha) | (xav_a64_all_ptr_mask(a) ^ -1)) & (xav_a64_dead_m(hb) | (xav_a64_all_ptr_mask(b) ^ -1))))))

# True when `ins` is the receive's `csel d k s "gt"` reviving dead lane k (1..7, still in DLV of `h`) into d: the flags
# satisfy `gt` only when the entry marker equals x29 and the entry count exceeds J >= k (GTV), so a selected x_k holds
# a delivered value, and s (the tagged nil selected otherwise) holds no pointer, static address or dead lane.
# local
def xav_a64_hdlv_revive_p(ins: list[Any], st: list[Any], h: int) -> bool:
    return (
        (
            (
                (
                    lambda d, k, s:
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            al_bool((s >= 0)) and
                                                            (
                                                                al_bool((s < 31)) and
                                                                al_bool(al_num_eq(((xav_a64_all_ptr_mask(st) | (al_at(st, 25) | al_at(st, 33))) & xav_bit(s)), 0))
                                                            )
                                                        )
                                                        if al_truthy(fixnump(s))
                                                        else None
                                                    )
                                                    if (not al_num_eq((h & xav_bit(k)), 0))
                                                    else None
                                                )
                                                if (k <= ((h >> 12) & 7))
                                                else None
                                            )
                                            if (k >= 1)
                                            else None
                                        )
                                        if al_truthy(fixnump(k))
                                        else None
                                    )
                                    if (d < 31)
                                    else None
                                )
                                if (d >= 0)
                                else None
                            )
                            if al_truthy(fixnump(d))
                            else None
                        )
                )(xav_i1(ins), xav_i2(ins), xav_i3(ins))
                if (not al_num_eq((h & 2048), 0))
                else None
            )
            if al_equal(xav_i4(ins), "gt")
            else None
        )
        if al_eq(head(ins), sym("csel"))
        else None
    )

# Handler delivery facts after `ins` from state `st` with facts `h` (xav-a64-hdlv-post): a call ends them; a write
# retires the lanes and the marker/count registers it overwrites; a store overlapping TC [216, 232) ends FRESH; a load of
# the marker or count while FRESH records its register (xav-a64-hdlv-loads); the flag facts follow xav-a64-hdlv-flags.
# local
def xav_a64_hdlv_next(ins: list[Any], st: list[Any], h: int) -> int:
    wm = xav_a64_gpr_write_mask(ins)
    dlv = (h & (254 & (wm ^ 2147483647)))
    keep = ((wm ^ 2147483647) & 262143)
    fresh = al_bool((not al_num_eq((h & 256), 0)))
    if (al_num_eq(dlv, 0) or al_eq(head(ins), sym("bl")) or al_eq(head(ins), sym("blr"))):
        return 0
    else:
        mr, cr = xav_a64_hdlv_loads(ins, st, fresh, ((h >> 15) & keep), ((h >> 33) & keep))
        return (dlv | ((256 if (al_truthy(fresh) and (not al_truthy(xav_a64_hdlv_mv_store_p(ins, st)))) else 0) | ((h & 512) | (xav_a64_hdlv_flags(ins, st, h) | (al_wrap((mr << 15)) | al_wrap((cr << 33)))))))

# True when store `ins` may write the multi-value count or marker (TC bytes [216, 232) through x28 or a TC pointer).
# local
def xav_a64_hdlv_mv_store_p(ins: list[Any], st: list[Any]) -> bool:
    is_st, base, lo, hi = xav_a64_store_span(ins)
    return (
        (
            lambda is_tc, toff:
                (
                    (al_bool((al_wrap((toff + lo)) < 232)) and al_bool((al_wrap((toff + hi)) > 216)))
                    if al_truthy(is_tc)
                    else None
                )
        )(*(xav_a64_tc_base_off(base, al_at(st, 14))))
        if al_truthy(is_st)
        else None
    )

# Entry marker / count registers `(mr cr)` (x0..x17 masks, written registers already retired) after `ins`: while FRESH
# a qword load of the marker [x28 + 224] or the count [x28 + 216] (ldr-x, ldur-x, or either half of an ldp-off with two
# distinct destinations, through x28 or an exact TC pointer) records its destination.
# local
def xav_a64_hdlv_loads(ins: list[Any], st: list[Any], fresh, mr: int, cr: int) -> tuple[int, int]:
    op = head(ins)
    if (not (al_truthy(fresh) and
        (al_eq(op, sym("ldr-x")) or
            al_eq(op, sym("ldur-x")) or
            (al_eq(op, sym("ldp-off")) and (not al_equal(xav_i1(ins), xav_i2(ins))))))):
        return (mr, cr)
    else:
        is_tc, toff = xav_a64_tc_base_off((xav_i3(ins) if al_eq(op, sym("ldp-off")) else xav_i2(ins)), al_at(st, 14))
        if (not al_truthy(is_tc)):
            return (mr, cr)
        else:
            t0 = al_wrap((toff + (al_wrap((8 * xav_i4(ins))) if al_eq(op, sym("ldp-off")) else xav_i3(ins))))
            b1 = (xav_bit(xav_i1(ins)) if (xav_i1(ins) < 18) else 0)
            b2 = (xav_bit(xav_i2(ins)) if (al_eq(op, sym("ldp-off")) and (xav_i2(ins) < 18)) else 0)
            return ((mr | ((b1 if al_num_eq(t0, 224) else 0) | (b2 if al_num_eq(t0, 216) else 0))), (cr | ((b1 if al_num_eq(t0, 216) else 0) | (b2 if al_num_eq(t0, 208) else 0))))

# Flag facts (EQM, GTV and J of xav-a64-hdlv-post, at their bit positions) after `ins`: `cmp-r m 29` (either order)
# with an entry-marker m in the active frame gives EQM; `ccmp-i c j 4 cc` with an entry-count c gives GTV with J =
# min(j, 7) when `cc` is "eq" under EQM or "gt" under GTV (a failed condition sets NZCV 4, so `gt` fails); `cmp-i c j`
# does under MKOK; movz, mov-rr and csel set no flags and keep them; every other instruction clears them.
# local
def xav_a64_hdlv_flags(ins: list[Any], st: list[Any], h: int) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("csel")):
        return (h & 31744)
    elif al_equal(__xar_case_k, sym("cmp-r")):
        a = xav_i1(ins)
        b = xav_i2(ins)
        mr = (h >> 15)
        if (al_truthy(al_at(st, 1)) and
            al_truthy(al_at(st, 2)) and
            ((al_num_eq(b, 29) and (a < 18) and (not al_num_eq((mr & xav_bit(a)), 0))) or
                (al_num_eq(a, 29) and (b < 18) and (not al_num_eq((mr & xav_bit(b)), 0))))):
            return 1024
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("cmp-i")):
        c = xav_i1(ins)
        j = xav_i2(ins)
        if (al_truthy(fixnump(c)) and
            (c < 18) and
            (not al_num_eq(((h >> 33) & xav_bit(c)), 0)) and
            al_truthy(fixnump(j)) and
            (j >= 0) and
            al_truthy((
                al_bool((not al_num_eq((h & 512), 0)))
                if al_eq(op, sym("cmp-i"))
                else (
                    al_equal(xav_i3(ins), 4) and
                    (
                        (al_equal(xav_i4(ins), "eq") and al_bool((not al_num_eq((h & 1024), 0)))) or
                        (al_equal(xav_i4(ins), "gt") and al_bool((not al_num_eq((h & 2048), 0))))
                    )
                )
            ))):
            return (2048 | al_wrap(((j if (j < 7) else 7) << 12)))
        else:
            return 0
    else:
        return 0

# Return the unique `eslots` key `w < 0` with `sa` bit 2 set in `ea` and clear in `eb`, or `0` if none / multiple.
# local
def xav_a64_disc_uniq_slot(ea: XaiIntIntMap, eb: XaiIntIntMap) -> int:
    return al_map_fold((lambda acc, k, v: (acc if (al_num_eq(acc, 1) or
        (k >= 0) or
        al_num_eq((v & 2), 0) or
        (not al_num_eq((al_map_get_or(eb, k, 0) & 2), 0))) else (k if al_num_eq(acc, 0) else 1))), 0, ea)

# xav-a64-refine-branch plus the receive's marker check (EQM/MKOK), sound multi-value `x0`-discriminant clearing, and
# tag-5 high-half (`clo-gen`) clearing when every address-taken closure's static `x0` return is proven `(x0 & 7) != 5`.
def xav_a64_refine_branch_mv(imap: list[Any], s: int, e: int, st: list[Any], sa_info: list[Any]) -> tuple[list[Any], list[Any]]:
    st_t0, st_f0 = xav_a64_refine_branch(imap, s, e, st)
    i0 = al_wrap((e - 1))
    ins0 = al_at(imap, i0)
    is_bc = al_eq(head(ins0), sym("bcond"))
    cc = (xav_i1(ins0) if al_truthy(is_bc) else "")
    dm, sw = (
    xav_a64_sa_disc_clear(imap, s, i0, st, al_at(sa_info, 0))
    if (al_truthy(is_bc) and (al_equal(cc, "eq") or al_equal(cc, "ne")))
    else (0, 0)
)
    st_t1 = (
        xav_a64_st_drop_sa_mask(st_t0, dm, sw)
        if (((not al_num_eq(dm, 0)) or (sw < 0)) and al_equal(cc, "eq"))
        else st_t0
    )
    st_f1 = (
        xav_a64_st_drop_sa_mask(st_f0, dm, sw)
        if (((not al_num_eq(dm, 0)) or (sw < 0)) and al_equal(cc, "ne"))
        else st_f0
    )
    tr, tk = (
    xav_a64_tag_test_info(imap, s, i0)
    if (al_truthy(is_bc) and
        (al_equal(cc, "eq") or al_equal(cc, "ne")) and
        ((not al_num_eq((al_at(st, 25) >> 30), 0)) or (al_len(al_at(st, 23)) > 0)))
    else (-1, -1)
)
    pr = (
        xav_a64_t5_pred_arg_reg(
            imap,
            al_wrap((i0 - 3)),
            (al_wrap((i0 - 10)) if (al_wrap((i0 - 10)) > s) else s),
            0
        )
        if (al_truthy(is_bc) and
            (al_equal(cc, "eq") or al_equal(cc, "ne")) and
            (tk < 0) and
            (i0 >= al_wrap((s + 2))) and
            (not al_num_eq((al_at(st, 25) >> 30), 0)) and
            al_truthy((
                lambda p1, p2:
                    (
                        al_eq(head(p1), sym("cmp-i")) and
                        (
                            al_equal(xav_i1(p1), 0) and
                            (
                                al_equal(xav_i2(p1), 7) and
                                (
                                    al_eq(head(p2), sym("bl")) and
                                    (stringp(xav_i1(p2)) and al_bool((xav_i1(p2) in al_at(sa_info, 6))))
                                )
                            )
                        )
                    )
            )(al_at(imap, al_wrap((i0 - 1))), al_at(imap, al_wrap((i0 - 2))))))
        else -1
    )
    st_t = (xav_a64_st_drop_slot_from_ld(xav_a64_st_drop_hi(st_t1, tr), imap, al_wrap((i0 - 3)), tr, None) if ((al_num_eq(tk, 5) or al_num_eq(tk, 1)) and al_equal(cc, "eq")) else (xav_a64_st_drop_hi(st_t1, pr) if ((pr >= 0) and al_equal(cc, "ne")) else st_t1))
    st_f = (xav_a64_st_drop_slot_from_ld(xav_a64_st_drop_hi(st_f1, tr), imap, al_wrap((i0 - 3)), tr, None) if ((al_num_eq(tk, 5) or al_num_eq(tk, 1)) and al_equal(cc, "ne")) else (xav_a64_st_drop_hi(st_f1, pr) if ((pr >= 0) and al_equal(cc, "eq")) else st_f1))
    if ((not al_truthy(is_bc)) or al_num_eq((al_at(st, 31) & 1024), 0)):
        return (st_t, st_f)
    elif al_equal(cc, "ne"):
        return ((st_t if al_num_eq((al_at(st, 31) & 256), 0) else xav_a64_st_set_bit(st_t, 20, 16)), xav_a64_st_set_bit(st_f, 31, 512))
    elif al_equal(cc, "eq"):
        return (xav_a64_st_set_bit(st_t, 31, 512), (st_f if al_num_eq((al_at(st, 31) & 256), 0) else xav_a64_st_set_bit(st_f, 20, 16)))
    else:
        return (st_t, st_f)

# Return the GPR return-lane mask (`x0..x7`) of function `nm` (`255` for MV publishers, `rmv-m[nm]` for raw-mv, else 1).
# local
def xav_a64_sa_fn_ret_m(nm: str, mv_sets: list[Any], rmv_m: XaiStrIntMap) -> int:
    if (nm in al_at(mv_sets, 0)):
        return 255
    else:
        return al_map_get_or(rmv_m, nm, 1)

# Return the input GPR bitmask (`x0..x7`) whose static-label taint passes to `x0` for runtime field/element readers.
# local
def xav_a64_rt_sa_pass_mask(lbl) -> int:
    if (not (stringp(lbl) and
        (al_len(lbl) >= 6) and
        al_num_eq(al_at(lbl, 0), 114) and
        al_num_eq(al_at(lbl, 1), 116) and
        al_num_eq(al_at(lbl, 2), 95))):
        return 0
    else:
        __xar_case_k = al_at(lbl, 3)
        if al_equal(__xar_case_k, 98):
            if (al_equal(lbl, "rt_b_car") or
                al_equal(lbl, "rt_b_cdr") or
                al_equal(lbl, "rt_b_caar") or
                al_equal(lbl, "rt_b_cadr") or
                al_equal(lbl, "rt_b_cdar") or
                al_equal(lbl, "rt_b_cddr") or
                al_equal(lbl, "rt_b_vec_ref") or
                al_equal(lbl, "rt_b_at") or
                al_equal(lbl, "rt_b_elt") or
                al_equal(lbl, "rt_b_reverse") or
                al_equal(lbl, "rt_b_vecx_tail") or
                al_equal(lbl, "rt_b_vecx_take") or
                al_equal(lbl, "rt_b_vecx_drop") or
                al_equal(lbl, "rt_b_vecx_sub") or
                al_equal(lbl, "rt_b_map_get") or
                al_equal(lbl, "rt_b_map_get_raw") or
                al_equal(lbl, "rt_b_map_get_sym_raw") or
                al_equal(lbl, "rt_b_map_get_id_sub") or
                al_equal(lbl, "rt_b_map_get_str_sub") or
                al_equal(lbl, "rt_b_get") or
                al_equal(lbl, "rt_b_str") or
                al_equal(lbl, "rt_b_force")):
                return 1
            elif (al_equal(lbl, "rt_b_nth") or al_equal(lbl, "rt_b_assoc") or al_equal(lbl, "rt_b_member")):
                return 2
            elif (al_equal(lbl, "rt_b_append") or
                al_equal(lbl, "rt_b_vecx_append") or
                al_equal(lbl, "rt_b_vecx_push")):
                return 3
            else:
                return 0
        elif al_equal(__xar_case_k, 102):
            if al_equal(lbl, "rt_fbip_reverse"):
                return 1
            else:
                return 0
        elif al_equal(__xar_case_k, 109):
            if al_equal(lbl, "rt_map_get_str_range"):
                return 1
            else:
                return 0
        else:
            return 0

# Record address-taken closure targets (`xfn_*` with exact `rt_alloc_clo` arity or `-1`, or `xclo_*` with `-1`) from
# `lbl` into `(ataken, ext-clo)`.
# local
def xav_a64_sa_add_ataken(lbl, ar: int, cfgm: dict[Any, Any], ataken: dict[Any, Any], ext_clo: bool) -> tuple[dict[Any, Any], bool]:
    if (not stringp(lbl)):
        return (ataken, ext_clo)
    elif (lbl in cfgm):
        return (xav_a64_sa_ataken_put(ataken, lbl, ar), ext_clo)
    elif al_truthy(xav_sclo_lbl_p(lbl)):
        ls = xav_sclo_code_lbls(lbl)
        res = xav_list_fold(
            (lambda acc, fn: (cons(xav_a64_sa_ataken_put(head(acc), fn, -1), True) if (fn in cfgm) else acc)),
            cons(ataken, None),
            ls
        )
        return (head(res), (
            ext_clo
            if al_truthy(ext_clo)
            else (al_bool((not al_truthy(tail(res)))) and al_bool((not al_truthy(xav_sclo_same_unit_p(lbl)))))
        ))
    else:
        return (ataken, ext_clo)

# Single linear scan of `imap[i..n)` returning `(values flags ataken ext-clo)`: bit 0 (`1`) = has `adr-lbl`/`adr-lbl-add`,
# bit 1 (`2`) = has indirect call, bit 2 (`4`) = touches FP/SIMD, bit 3 (`8`) = RO-literal load op, bit 4 (`16`) =
# direct self-recursion to `nm`, bit 5 (`32`) = calls `rt_w1d_vec_writable`.
# local
def xav_a64_sa_scan_fn(imap: list[Any], i: int, n: int, m: int, nm: str, cfgm: dict[Any, Any], ataken: dict[Any, Any], ext_clo: bool) -> tuple[int, dict[Any, Any], bool]:
    if (i >= n):
        return (m, ataken, ext_clo)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-lbl-add"))):
            lbl = xav_i2(ins)
            ar = (
                xav_a64_sa_alloc_clo_arity(
                    imap,
                    al_wrap((i + 1)),
                    (al_wrap((i + 7)) if (al_wrap((i + 7)) < n) else n),
                    -1
                )
                if (al_eq(op, sym("adr-lbl")) and al_equal(xav_i1(ins), 0))
                else -1
            )
            ro_adr = (
                64
                if (stringp(lbl) and
                    ((al_eq(op, sym("adr-lbl")) and al_truthy(xav_amir_user_ns_p(lbl, "xba_dfk_"))) or
                        (al_eq(op, sym("adr-lbl-add")) and
                            al_equal(xav_i3(ins), 2) and
                            al_truthy(xav_amir_user_ns_p(lbl, "xstr_")))))
                else 0
            )
            at1, ex1 = xav_a64_sa_add_ataken(lbl, ar, cfgm, ataken, ext_clo)
            return xav_a64_sa_scan_fn(imap, al_wrap((i + 1)), n, (m | (1 | ro_adr)), nm, cfgm, at1, ex1)
        else:
            m1 = (lambda __xar_k: (m if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) or al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("bic-r")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("sdiv")) or al_equal(__xar_k, sym("udiv")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("tst-bm")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("nop")) else ((m | 2) if al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("br")) else ((m | 8) if al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldr-rh")) else ((m | 12) if al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-d")) else ((
                lambda tgt:
                    (
                        lambda m0:
                            (
                                lambda m2:
                                    ((m2 | 32) if (al_eq(op, sym("bl")) and al_equal(tgt, "rt_w1d_vec_writable")) else m2)
                            )(((m0 | 16) if al_equal(tgt, nm) else m0))
                    )((
                            (m | 2)
                            if (al_equal(tgt, "rt_call_clo") or
                                al_equal(tgt, "rt_b_funcall") or
                                al_equal(tgt, "rt_b_apply") or
                                al_equal(tgt, "rt_tail_guard"))
                            else m
                        ))
            )(xav_i1(ins)) if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("b")) else (
                (m | 4)
                if (al_num_eq((m & 4), 0) and
                    (al_truthy(xav_a64_fp_to_gpr_op_p(op)) or
                        al_truthy(xav_a64_fp_store_op_p(op)) or
                        (not al_num_eq(xav_a64_fp_dest_mask(ins), 0))))
                else m
            )))))))(op)
            return xav_a64_sa_scan_fn(imap, al_wrap((i + 1)), n, m1, nm, cfgm, ataken, ext_clo)

# Reject a direct call or tail transfer to user callee `tgt` when a static-label-tainted argument (GPR `x0..x7` in
# either `sa-m` half, FP, or TC word read by `tgt`) enters a parameter lane that `tgt` (or a transitive callee) stores through.
# local
def xav_a64_sa_param_store_err(tgt: str, st: list[Any], ctx: list[Any], fn_name: str, idx: int) -> str:
    sa_raw = al_at(st, 25)
    sa8 = (((sa_raw & 1073741823) | (sa_raw >> 30)) & 255)
    fsa = (al_at(st, 28) & 4294902015)
    tcf = al_at(st, 24)
    if (al_num_eq(sa8, 0) and al_num_eq(fsa, 0) and al_num_eq(al_len(tcf), 0)):
        return ""
    else:
        sv = al_map_get_or(al_at(al_at(ctx, 9), 0), tgt, None)
        stin = (0 if (sv is None) else (al_at(sv, 5) & 1023))
        if al_num_eq(stin, 0):
            return ""
        else:
            tr = (al_at(sv, 7) if (al_len(sv) >= 8) else 8589934591)
            tsink = xav_a64_sa_tsink_mask(tr)
            tcin = (
                512
                if ((not al_num_eq((stin & 512), 0)) and al_truthy(xav_a64_tcf_hits_rd_p(tcf, tsink)))
                else 0
            )
            hit = ((sa8 | ((0 if al_num_eq(fsa, 0) else 256) | tcin)) & stin)
            if al_num_eq(hit, 0):
                return ""
            else:
                return xav_a64_sa_sink_msg(hit, tgt, fn_name, idx)

# Reject an indirect closure call (`blr`, closure tail `br`, or closure `rt_tail_guard`) when any active static-tainted
# argument (`arg-mask` of `x0..x7`, FP, or TC) hits the closure store-through-parameter mask (exact target mask when `x9`
# carries a local static closure `consts` marker `<= -281474976711000`, else arity-scoped `clo-astin` / `clo-stin`).
def xav_a64_sa_ind_store_err(st: list[Any], ctx: list[Any], arg_mask: int, fn_name: str, idx: int, who: str) -> str:
    sa_info = al_at(ctx, 9)
    cstin0 = al_at(sa_info, 4)
    if al_num_eq(cstin0, 0):
        return ""
    else:
        imap = al_at(ctx, 3)
        c9 = al_map_get_or(al_at(st, 13), 9, 0)
        sc_ok = xav_a64_sclo_mark_p(c9)
        ar = (
            xav_a64_sa_ind_call_arity(
                imap,
                al_wrap((idx - 1)),
                (al_wrap((idx - 16)) if (al_wrap((idx - 16)) > 0) else 0)
            )
            if ((not al_truthy(sc_ok)) and vecp(imap))
            else -1
        )
        cstin = (
            al_wrap((-281474976711000 - c9))
            if al_truthy(sc_ok)
            else xav_a64_sa_cstin_for(cstin0, al_at(sa_info, 5), ar)
        )
        if al_num_eq(cstin, 0):
            return ""
        else:
            sa_raw = al_at(st, 25)
            sa8 = ((((sa_raw & 1073741823) | (sa_raw >> 30)) & 255) & arg_mask)
            fsa = (0 if al_num_eq((al_at(st, 28) & 4294902015), 0) else 256)
            tcin = (512 if al_truthy(xav_a64_tcf_has_sa_p(al_at(st, 24))) else 0)
            hit = ((sa8 | (fsa | tcin)) & cstin)
            if al_num_eq(hit, 0):
                return ""
            else:
                return xav_a64_sa_sink_msg(hit, who, fn_name, idx)

# Check whether any staged argument `j` in `0..narg-1` at `[boff + (skip + j)*8]` carries static-label taint (`eslots`
# bit 2) into `cstin` (arg `j < 8` checked against bit `j`, extra arg `j >= 8` against TC bit 9).
# local
def xav_a64_sa_staged_hit_p(es: XaiIntIntMap, boff: int, skip: int, j: int, narg: int, cstin: int) -> bool:
    if (j >= narg):
        return None
    elif (al_truthy((
            al_bool((not al_num_eq((cstin & xav_bit(j)), 0)))
            if (j < 8)
            else al_bool((not al_num_eq((cstin & 512), 0)))
        )) and
        al_truthy(xav_a64_word_bit_overlap_p(
            es,
            al_wrap((boff + al_wrap((al_wrap((skip + j)) * 8)))),
            al_wrap((boff + al_wrap((al_wrap((al_wrap((skip + j)) + 1)) * 8)))),
            18
        ))):
        return True
    else:
        return xav_a64_sa_staged_hit_p(es, boff, skip, al_wrap((j + 1)), narg, cstin)

# Reject a closure dispatcher call (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`) when arity-scoped `clo-stin != 0` and
# any staged argument word matching `clo-stin` (or FP/TC) carries static-label taint.
# local
def xav_a64_sa_ind_disp_err(tgt: str, st: list[Any], ctx: list[Any], creg: int, areg: int, skip: int, fn_name: str, idx: int) -> str:
    sa_info = al_at(ctx, 9)
    cstin0 = al_at(sa_info, 4)
    if al_num_eq(cstin0, 0):
        return ""
    else:
        has_k = (al_bool((creg in al_at(st, 13))) and al_bool(((al_at(st, 13)).get(creg) >= 0)))
        k = ((al_at(st, 13)).get(creg) if al_truthy(has_k) else 8)
        narg = al_wrap((k - skip))
        c0 = (al_map_get_or(al_at(st, 13), 0, 0) if al_equal(tgt, "rt_call_clo") else ((
            lambda xo:
                (al_map_get_or(al_at(st, 13), al_wrap((4000 + xo)), 0) if ((xo < 0) and (xo >= -1000)) else 0)
        )(al_wrap(((al_at(st, 15)).get(areg) - al_at(st, 3)))) if ((areg in al_at(st, 15)) and al_truthy(al_at(st, 1))) else 0))
        sc_ok = xav_a64_sclo_mark_p(c0)
        ar = (
            narg
            if ((not al_truthy(sc_ok)) and
                (not al_equal(tgt, "rt_b_apply")) and
                al_truthy(has_k) and
                (narg >= 0))
            else -1
        )
        cstin = (
            al_wrap((-281474976711000 - c0))
            if al_truthy(sc_ok)
            else xav_a64_sa_cstin_for(cstin0, al_at(sa_info, 5), ar)
        )
        if al_num_eq(cstin, 0):
            return ""
        else:
            fsa = (0 if al_num_eq((al_at(st, 28) & 4294902015), 0) else 256)
            tcin = (512 if al_truthy(xav_a64_tcf_has_sa_p(al_at(st, 24))) else 0)
            hit0 = ((fsa | tcin) & cstin)
            if (not al_num_eq(hit0, 0)):
                return xav_a64_sa_sink_msg(hit0, tgt, fn_name, idx)
            elif (al_num_eq((cstin & 767), 0) or (not (areg in al_at(st, 15)))):
                return ""
            else:
                boff = (al_at(st, 15)).get(areg)
                hit = (
                    xav_a64_sa_staged_hit_p(al_at(st, 23), boff, skip, 0, narg, cstin)
                    if ((not al_equal(tgt, "rt_b_apply")) and al_truthy(has_k) and (narg >= 0) and (narg <= 32))
                    else (
                        (
                            xav_a64_word_bit_overlap_p(
                                al_at(st, 23),
                                al_wrap((boff + al_wrap((skip * 8)))),
                                al_wrap((boff + al_wrap(((k if (k < 8) else 8) * 8)))),
                                18
                            )
                            if (not al_num_eq((cstin & 255), 0))
                            else None
                        )
                        if (narg > 0)
                        else None
                    )
                )
                if (not al_truthy(hit)):
                    return ""
                else:
                    return (fn_name + "@" + str(idx) + ": forbidden static code/data label address in staged arguments to " + tgt + " (stores through parameter)")

# Scan `imap[s..i)` backward up to 8 instructions for a constant `(movz r imm 0)` setting register `r`, or -1.
def xav_a64_sa_find_movz(imap: list[Any], j: int, lim: int, r: int) -> int:
    if (j < lim):
        return -1
    else:
        ins = al_at(imap, j)
        if (al_eq(head(ins), sym("movz")) and al_equal(xav_i1(ins), r) and al_equal(xav_i3(ins), 0)):
            return xav_i2(ins)
        elif (not al_num_eq((xav_a64_gpr_write_mask(ins) & xav_bit(r)), 0)):
            return -1
        else:
            return xav_a64_sa_find_movz(imap, al_wrap((j - 1)), lim, r)

# Union provenances of staged arguments `[boff + (skip + j)*8]` for `j < narg` matching sink mask `m10`.
# local
def xav_a64_sa_staged_loop(sp_sa, sp_unk: int, boff: int, skip: int, j: int, narg: int, m10: int, acc: int) -> int:
    if (j >= narg):
        return acc
    else:
        hit = (
            al_bool((not al_num_eq((m10 & xav_bit(j)), 0)))
            if (j < 8)
            else al_bool((not al_num_eq((m10 & 512), 0)))
        )
        return xav_a64_sa_staged_loop(sp_sa, sp_unk, boff, skip, al_wrap((j + 1)), narg, m10, (
            (acc | xav_a64_sa_stk_read(sp_sa, sp_unk, al_wrap((boff + al_wrap((al_wrap((skip + j)) * 8)))), 8))
            if al_truthy(hit)
            else acc
        ))

# Compute exact staged-argument provenance hitting `m10` at a `rt_call_clo` / `rt_b_funcall` / `rt_b_apply` call,
# falling back to `sp-all` when the staged count or base offset is unknown (or for `rt_b_apply`).
# local
def xav_a64_sa_staged_prov(tgt: Any, imap: list[Any], s: int, i: int, m10: int, sp_sa, sp_unk: int, sp_off) -> int:
    if al_num_eq((m10 & 767), 0):
        return 0
    else:
        is_cc = al_equal(tgt, "rt_call_clo")
        is_fc = al_equal(tgt, "rt_b_funcall")
        creg = (1 if al_truthy(is_cc) else 0)
        areg = (2 if al_truthy(is_cc) else 1)
        skip = (0 if al_truthy(is_cc) else 1)
        lim = (al_wrap((i - 8)) if (al_wrap((i - 8)) > s) else s)
        k = (
            xav_a64_sa_find_movz(imap, al_wrap((i - 1)), lim, creg)
            if (al_truthy(is_cc) or al_truthy(is_fc))
            else -1
        )
        if ((al_truthy(is_cc) or al_truthy(is_fc)) and
            (k >= skip) and
            (k <= 32) and
            (not (sp_off is None)) and
            (areg in sp_off)):
            return xav_a64_sa_staged_loop(sp_sa, sp_unk, sp_off.get(areg), skip, 0, al_wrap((k - skip)), m10, 0)
        elif al_num_eq((m10 & 255), 0):
            return 0
        else:
            return xav_a64_sa_stk_all(sp_sa, sp_unk)

# Update `(sp-sa sp-unk tc stin)` across one store instruction `ins` with per-word pair precision (LOW-3) and downward
# parameter-store sink tracking (`stin`). `sp-rel` is unboxed `sp - x29` (`<= 0` when known, `1` when unknown).
# local
def xav_a64_sa_step_store(ins: list[Any], imap: Any, idx: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, fp0: int, fp1: int, fph: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_rel: int, sp_off) -> tuple[Any, int, Any, int]:
    op = head(ins)
    dbase = xav_a64_dyn_store_base(ins)
    if (dbase >= 0):
        didx = xav_a64_dyn_index(ins)
        st_b = (
            0
            if (al_num_eq(dbase, 31) or
                al_num_eq(dbase, 29) or
                al_num_eq(dbase, 28) or
                (not al_num_eq(((spm | tcm) & xav_a64_reg_bit(dbase, None)), 0)))
            else xav_a64_p_get(dbase, p0, p1, p2, p3, p4, p5)
        )
        st_i = (xav_a64_p_get(didx, p0, p1, p2, p3, p4, p5) if ((didx >= 0) and (didx < 30)) else 0)
        st_m = (st_b | st_i)
        dp = (
            xav_a64_fp_get(xav_i1(ins), fp0, fp1, fph)
            if al_truthy(xav_a64_fp_store_op_p(op))
            else xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5)
        )
        is_sp = (
            al_bool(al_num_eq(dbase, 31)) or
            (
                al_bool(al_num_eq(dbase, 29)) or
                al_bool((not al_num_eq((spm & xav_a64_reg_bit(dbase, None)), 0)))
            )
        )
        is_tc = (
            al_bool(al_num_eq(dbase, 28)) or
            al_bool((not al_num_eq((tcm & xav_a64_reg_bit(dbase, None)), 0)))
        )
        return (sp_sa, ((sp_unk | dp) if al_truthy(is_sp) else sp_unk), (xav_a64_sa_tc_or_unk(tc, dp) if al_truthy(is_tc) else tc), (st_m & 3071))
    else:
        is_st, base, lo, _hi = xav_a64_store_span(ins)
        if (not al_truthy(is_st)):
            return (sp_sa, sp_unk, tc, 0)
        else:
            is_fp = xav_a64_fp_store_op_p(op)
            v1 = (
                xav_a64_fp_get(xav_i1(ins), fp0, fp1, fph)
                if al_truthy(is_fp)
                else xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5)
            )
            is_pr = (
                al_eq(op, sym("stp-off")) or
                (al_eq(op, sym("stp-pre")) or (al_eq(op, sym("stp-d-off")) or al_eq(op, sym("stp-q-off"))))
            )
            v2 = (
                (
                    xav_a64_fp_get(xav_i2(ins), fp0, fp1, fph)
                    if al_truthy(is_fp)
                    else xav_a64_p_get(xav_i2(ins), p0, p1, p2, p3, p4, p5)
                )
                if al_truthy(is_pr)
                else 0
            )
            vall = (v1 | v2)
            is_sp_exact = (al_bool(al_num_eq(base, 31)) and al_bool((sp_rel <= 0)))
            is_x29 = (
                True
                if al_num_eq(base, 29)
                else (
                    is_sp_exact
                    if al_truthy(is_sp_exact)
                    else (al_bool((not (sp_off is None))) and al_bool((base in sp_off)))
                )
            )
            xlo = (lo if al_num_eq(base, 29) else (al_wrap((sp_rel + lo)) if al_truthy(is_sp_exact) else (al_wrap((sp_off.get(base) + lo)) if al_truthy(is_x29) else lo)))
            if (al_truthy(is_x29) and
                (al_eq(op, sym("str-x")) or
                    al_eq(op, sym("stur-x")) or
                    al_eq(op, sym("str-d")) or
                    al_eq(op, sym("stur-d")))):
                return (xav_a64_sa_stk_put(sp_sa, xlo, v1), sp_unk, tc, 0)
            elif (al_truthy(is_x29) and
                (al_eq(op, sym("stp-off")) or al_eq(op, sym("stp-pre")) or al_eq(op, sym("stp-d-off")))):
                return (xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_wrap((xlo + 8)), v2), sp_unk, tc, 0)
            elif (al_truthy(is_x29) and (al_eq(op, sym("str-q")) or al_eq(op, sym("stur-q")))):
                return (xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_wrap((xlo + 8)), v1), sp_unk, tc, 0)
            elif (al_truthy(is_x29) and al_eq(op, sym("stp-q-off"))):
                s1 = xav_a64_sa_stk_put(xav_a64_sa_stk_put(sp_sa, xlo, v1), al_wrap((xlo + 8)), v1)
                s2 = xav_a64_sa_stk_put(xav_a64_sa_stk_put(s1, al_wrap((xlo + 16)), v2), al_wrap((xlo + 24)), v2)
                return (s2, sp_unk, tc, 0)
            elif (al_num_eq(base, 31) or
                al_truthy(is_x29) or
                ((base >= 0) and (base < 31) and (not al_num_eq((spm & xav_bit(base)), 0)))):
                return (sp_sa, (sp_unk | vall), tc, 0)
            elif (al_num_eq(base, 28) and
                (lo >= 512) and
                (lo < 8704) and
                (al_eq(op, sym("str-x")) or
                    al_eq(op, sym("stur-x")) or
                    al_eq(op, sym("str-d")) or
                    al_eq(op, sym("stur-d")))):
                return (sp_sa, sp_unk, xav_a64_sa_tc_put(tc, lo, v1), 0)
            elif (al_num_eq(base, 28) and
                (lo >= 512) and
                (lo < 8696) and
                (al_eq(op, sym("stp-off")) or al_eq(op, sym("stp-d-off")))):
                return (sp_sa, sp_unk, xav_a64_sa_tc_put(xav_a64_sa_tc_put(tc, lo, v1), al_wrap((lo + 8)), v2), 0)
            elif (al_num_eq(base, 28) or
                ((base >= 0) and (base < 31) and (not al_num_eq((tcm & xav_bit(base)), 0)))):
                return (sp_sa, sp_unk, xav_a64_sa_tc_or_unk(tc, vall), 0)
            else:
                return (sp_sa, sp_unk, tc, (xav_a64_p_get(base, p0, p1, p2, p3, p4, p5) & 3071))

# Advance state `(p0..p5, fp0, fp1, fph, spm, tcm, tc, sp-sa, sp-unk, sp-rel, sp-off)` across one generic non-control
# instruction `ins`, returning `(values next-st-vec stin tcrd)`.
# local
def xav_a64_sa_step_generic(ins: list[Any], p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, fp0: int, fp1: int, fph: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_rel: int, sp_off, tc_probe: int, xstr_b: bool) -> tuple[list[Any], int, int]:
    op = head(ins)
    w30 = (xav_a64_gpr_write_mask(ins) & 1073741823)
    dm = xav_a64_fp_dest_mask(ins)
    vrm = xav_a64_gpr_val_read_mask(ins)
    spm1 = (
        spm
        if al_num_eq(w30, 0)
        else (
            lambda s0:
                (
                    lambda s1:
                        (
                            lambda z0:
                                (
                                    lambda wr0:
                                        (
                                            lambda wr:
                                                (
                                                    lambda z11:
                                                        (
                                                            lambda okw0:
                                                                (
                                                                    lambda okw:
                                                                        (xav_a64_spm_pack(s1, z0, wr, z11, okw) | (((spm & 8796093022208) if al_num_eq((w30 & 1), 0) else 0) | ((spm & 17592186044416) if al_num_eq((w30 & 2), 0) else 0)))
                                                                )((31 if ((okw0 >= 31) or (not al_num_eq((w30 & xav_bit(okw0)), 0))) else okw0))
                                                        )(((spm >> 38) & 31))
                                                )((1 if (al_num_eq((w30 & 2048), 0) and (not al_num_eq((spm & 137438953472), 0))) else 0))
                                        )((31 if ((wr0 >= 31) or (not al_num_eq((w30 & (1 | xav_bit(wr0))), 0))) else wr0))
                                )(((spm >> 32) & 31))
                        )((1 if (al_num_eq((w30 & 1), 0) and (not al_num_eq((spm & 2147483648), 0))) else 0))
                )(((s0 | w30) if (not al_num_eq((vrm & (spm & 2147483647)), 0)) else s0))
        )(((spm & (w30 ^ 2147483647)) | 536870912))
    )
    tcm1 = (
        tcm
        if al_num_eq(w30, 0)
        else (
            lambda tlo0:
                (
                    lambda tlo:
                        (lambda nhi: (tlo | al_wrap((nhi << 30))))(((tcm >> 30) & ((w30 & 536870911) ^ 536870911)))
                )(((tlo0 | w30) if (not al_num_eq(((vrm & 1073741823) & (tcm & 1073741823)), 0)) else tlo0))
        )((((tcm & 1073741823) & (w30 ^ 1073741823)) | 268435456))
    )
    sr1 = (
        (al_wrap((sp_rel + al_wrap((8 * xav_i4(ins))))) if (sp_rel <= 0) else 1)
        if (al_eq(op, sym("stp-pre")) and al_equal(xav_i3(ins), 31))
        else sp_rel
    )
    so1 = (None if (sp_off is None) else xav_a64_spoff_del_mask(sp_off, w30))
    w = xav_a64_load_width(op)
    gv, tr1 = ((0, 0) if al_num_eq(w30, 0) else ((xav_a64_fp_read_mask(xav_a64_fp_src_mask(ins), fp0, fp1, fph, 0), 0) if al_truthy(xav_a64_fp_to_gpr_op_p(op)) else ((
    lambda di, b:
        ((
            lambda tc_p:
                (((
                    xav_a64_sa_stk_all(sp_sa, sp_unk)
                    if (al_num_eq(b, 31) or
                        (not al_num_eq((spm & xav_a64_reg_bit(b, None)), 0)) or
                        (not al_num_eq((spm & xav_a64_reg_bit(di, None)), 0)))
                    else 0
                ) | (((512 | xav_a64_sa_tc_out(tc)) if al_truthy(tc_p) else 0) | ((0 if al_truthy(xstr_b) else xav_a64_p_get(b, p0, p1, p2, p3, p4, p5)) | xav_a64_p_get(di, p0, p1, p2, p3, p4, p5)))), (4294967296 if al_truthy(tc_p) else 0))
        )((
                al_bool(al_num_eq(b, 28)) or
                (
                    al_bool((not al_num_eq((tcm & xav_a64_reg_bit(b, None)), 0))) or
                    al_bool((not al_num_eq((tcm & xav_a64_reg_bit(di, None)), 0)))
                )
            )) if (di >= 0) else xav_a64_sa_loadw(b, xav_a64_load_off(ins), w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, tc_probe))
)(xav_a64_dyn_index(ins), (xav_i3(ins) if (al_eq(op, sym("ldp-off")) or al_eq(op, sym("ldp-post"))) else xav_i2(ins))) if (w > 0) else (xav_a64_p_read_mask((vrm & 1073741823), p0, p1, p2, p3, p4, p5, 0), 0))))
    sp1, su1, tc1, st1 = (lambda __xar_k: ((sp_sa, sp_unk, tc, 0) if al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("orr-r")) or al_equal(__xar_k, sym("eor-r")) or al_equal(__xar_k, sym("and-r")) or al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("sdiv")) or al_equal(__xar_k, sym("udiv")) or al_equal(__xar_k, sym("madd")) or al_equal(__xar_k, sym("msub")) or al_equal(__xar_k, sym("add-r-lsl")) or al_equal(__xar_k, sym("add-r-lsr")) or al_equal(__xar_k, sym("add-r-asr")) or al_equal(__xar_k, sym("orr-r-lsl")) or al_equal(__xar_k, sym("add-ext")) or al_equal(__xar_k, sym("sub-ext")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fadd-d")) or al_equal(__xar_k, sym("fsub-d")) or al_equal(__xar_k, sym("fmul-d")) or al_equal(__xar_k, sym("fdiv-d")) or al_equal(__xar_k, sym("fmov-dd")) or al_equal(__xar_k, sym("fmov-di")) or al_equal(__xar_k, sym("v-movi0")) or al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("fmov-xd")) or al_equal(__xar_k, sym("scvtf-dx")) or al_equal(__xar_k, sym("fcvtzs-xd")) or al_equal(__xar_k, sym("v-dup-gpr")) else xav_a64_sa_step_store(ins, None, -1, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off)))(op)
    q0, q1, q2, q3, q4, q5 = xav_a64_p_set_mask(w30, gv, p0, p1, p2, p3, p4, p5)
    if al_num_eq(dm, 0):
        return ([q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, tr1)
    elif (al_eq(op, sym("ldp-d-off")) and
        (al_equal(xav_i3(ins), 29) or
            (al_equal(xav_i3(ins), 31) and (sp_rel <= 0)) or
            ((not (sp_off is None)) and (xav_i3(ins) in sp_off)))):
        b = xav_i3(ins)
        bo = (0 if al_equal(b, 29) else (sp_rel if al_equal(b, 31) else sp_off.get(b)))
        lo = al_wrap((bo + al_wrap((8 * xav_i4(ins)))))
        v1 = xav_a64_sa_stk_read(sp_sa, sp_unk, lo, 8)
        v2 = xav_a64_sa_stk_read(sp_sa, sp_unk, al_wrap((lo + 8)), 8)
        a0, a1, ah = xav_a64_fp_set(xav_i1(ins), v1, fp0, fp1, fph)
        n0, n1, nh = xav_a64_fp_set(xav_i2(ins), v2, a0, a1, ah)
        return ([q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, tr1)
    else:
        fv, tr2 = (lambda __xar_k: ((xav_a64_p_get(xav_i2(ins), p0, p1, p2, p3, p4, p5), 0) if al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("fmov-sx")) or al_equal(__xar_k, sym("scvtf-dx")) else ((xav_a64_p_get(xav_i3(ins), p0, p1, p2, p3, p4, p5), 0) if al_equal(__xar_k, sym("v-dup-gpr")) else ((
    lambda b:
        (
            lambda di:
                (
                    lambda ro_f64:
                        ((0, 0) if (al_truthy(ro_f64) and (di < 0)) else ((
                            lambda tc_p:
                                (((
                                    xav_a64_sa_stk_all(sp_sa, sp_unk)
                                    if (al_num_eq(b, 31) or
                                        (not al_num_eq((spm & xav_a64_reg_bit(b, None)), 0)) or
                                        (not al_num_eq((spm & xav_a64_reg_bit(di, None)), 0)))
                                    else 0
                                ) | (((512 | xav_a64_sa_tc_out(tc)) if al_truthy(tc_p) else 0) | ((0 if al_truthy(ro_f64) else xav_a64_p_get(b, p0, p1, p2, p3, p4, p5)) | xav_a64_p_get(di, p0, p1, p2, p3, p4, p5)))), (4294967296 if al_truthy(tc_p) else 0))
                        )((
                                al_bool(al_num_eq(b, 28)) or
                                (
                                    al_bool((not al_num_eq((tcm & xav_a64_reg_bit(b, None)), 0))) or
                                    al_bool((not al_num_eq((tcm & xav_a64_reg_bit(di, None)), 0)))
                                )
                            )) if (di >= 0) else xav_a64_sa_loadw(b, xav_a64_load_off(ins), w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, tc_probe)))
                )(xav_a64_ro_sa_load_ok_p(ins, sp_off))
        )(xav_a64_dyn_index(ins))
)(nth((3 if (al_eq(op, sym("ldp-d-off")) or al_eq(op, sym("ldp-q-off"))) else 2), ins)) if al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("ldp-q-off")) else (xav_a64_fp_read_mask(xav_a64_fp_src_mask(ins), fp0, fp1, fph, 0), 0)))))(op)
        n0, n1, nh = xav_a64_fp_set_mask(dm, fv, fp0, fp1, fph)
        return ([q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, (tr1 | tr2))

# Read `(values prov tcrd)` of a `w`-byte load from `[b + off]`: preserves full 12-bit provenance and records any
# unwritten TC slot read bit into `tcrd`.
# local
def xav_a64_sa_loadw(b: int, off: int, w: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_rel: int, sp_off, tc_probe: int) -> tuple[int, int]:
    if al_num_eq(b, 29):
        return (xav_a64_sa_stk_read(sp_sa, sp_unk, off, w), 0)
    elif (al_num_eq(b, 31) and (sp_rel <= 0)):
        return (xav_a64_sa_stk_read(sp_sa, sp_unk, al_wrap((sp_rel + off)), w), 0)
    elif ((not (sp_off is None)) and (b in sp_off)):
        return (xav_a64_sa_stk_read(sp_sa, sp_unk, al_wrap((sp_off.get(b) + off)), w), 0)
    elif (al_num_eq(b, 31) or ((b >= 0) and (b < 31) and (not al_num_eq((spm & xav_bit(b)), 0)))):
        return (xav_a64_sa_stk_all(sp_sa, sp_unk), 0)
    elif al_num_eq(b, 28):
        return xav_a64_sa_tc_read_info(tc, off, w, tc_probe)
    elif ((b >= 0) and (b < 31) and (not al_num_eq((tcm & xav_bit(b)), 0))):
        return ((512 | xav_a64_sa_tc_out(tc)), 4294967296)
    else:
        return (xav_a64_p_get(b, p0, p1, p2, p3, p4, p5), 0)

# Update unboxed `sp-rel` (`sp - x29`, `<= 0` known or `1` unknown) and `sp-off` across a 1-source GPR/SP arithmetic op.
# local
def xav_a64_sa_step_sp_alu(op: str, ins: list[Any], d: int, sr: int, sp_rel: int, sp_off, fn_fl: int) -> tuple[int, Any]:
    if (al_num_eq(d, 29) and al_eq(op, sym("mov-rr")) and al_equal(sr, 31)):
        return (0, sp_off)
    elif (al_num_eq(d, 31) and al_eq(op, sym("mov-rr")) and al_equal(sr, 29)):
        return (0, sp_off)
    elif (al_num_eq(d, 31) and
        (al_eq(op, sym("add-i")) or
            al_eq(op, sym("sub-i")) or
            al_eq(op, sym("add-i12")) or
            al_eq(op, sym("sub-i12"))) and
        al_equal(sr, 31) and
        (sp_rel <= 0)):
        return (al_wrap((sp_rel + (xav_i3(ins) if al_eq(op, sym("add-i")) else (al_wrap((0 - xav_i3(ins))) if al_eq(op, sym("sub-i")) else (al_wrap((4096 * xav_i3(ins))) if al_eq(op, sym("add-i12")) else al_wrap((-4096 * xav_i3(ins)))))))), sp_off)
    elif al_num_eq(d, 31):
        return (1, sp_off)
    elif ((al_eq(op, sym("mov-rr")) or
            al_eq(op, sym("add-i")) or
            al_eq(op, sym("sub-i")) or
            al_eq(op, sym("add-i12")) or
            al_eq(op, sym("sub-i12"))) and
        (al_equal(sr, 29) or
            (al_equal(sr, 31) and (sp_rel <= 0)) or
            ((not (sp_off is None)) and (sr in sp_off)))):
        bo = (0 if al_equal(sr, 29) else (sp_rel if al_equal(sr, 31) else sp_off.get(sr)))
        dl = (0 if al_eq(op, sym("mov-rr")) else (xav_i3(ins) if al_eq(op, sym("add-i")) else (al_wrap((0 - xav_i3(ins))) if al_eq(op, sym("sub-i")) else (al_wrap((4096 * xav_i3(ins))) if al_eq(op, sym("add-i12")) else al_wrap((-4096 * xav_i3(ins)))))))
        s0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
        return (sp_rel, map_put(({} if (s0 is None) else s0), d, al_wrap((bo + dl))))
    elif (al_eq(op, sym("sub-i")) and
        al_num_eq(d, 0) and
        al_equal(xav_i3(ins), 5) and
        al_truthy(fixnump(sr)) and
        (sr >= 0) and
        (sr < 19) and
        (not (sp_off is None)) and
        (al_wrap((100 + sr)) in sp_off)):
        v = sp_off.get(al_wrap((100 + sr)))
        s0 = xav_a64_spoff_del(sp_off, 0)
        return (sp_rel, map_put(({} if (s0 is None) else s0), 201, v))
    elif ((al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and
        al_truthy(fixnump(d)) and
        (d >= 0) and
        (d < 30) and
        al_truthy(fixnump(sr)) and
        (not (sp_off is None)) and
        (not al_num_eq(xav_a64_xstr_step_add(op, ins, al_map_get_or(sp_off, al_wrap((300 + sr)), 0)), 0))):
        nm = xav_a64_xstr_step_add(op, ins, al_map_get_or(sp_off, al_wrap((300 + sr)), 0))
        s0 = xav_a64_spoff_del(sp_off, d)
        return (sp_rel, map_put(({} if (s0 is None) else s0), al_wrap((300 + d)), nm))
    elif (al_eq(op, sym("mov-rr")) and
        al_truthy(fixnump(d)) and
        (d >= 0) and
        (d < 30) and
        al_truthy(fixnump(sr)) and
        (not (sp_off is None)) and
        (al_wrap((300 + sr)) in sp_off)):
        s0 = xav_a64_spoff_del(sp_off, d)
        return (sp_rel, map_put(({} if (s0 is None) else s0), al_wrap((300 + d)), sp_off.get(al_wrap((300 + sr)))))
    elif ((not al_num_eq((fn_fl & 2), 0)) and
        al_eq(op, sym("mov-rr")) and
        (d >= 19) and
        (d <= 25) and
        al_truthy(fixnump(sr)) and
        (sr >= 0) and
        (sr < 19)):
        s0 = xav_a64_spoff_del(sp_off, d)
        return (sp_rel, map_put(({} if (s0 is None) else s0), al_wrap((100 + sr)), d))
    elif (sp_off is None):
        return (sp_rel, None)
    else:
        return (sp_rel, xav_a64_spoff_del(sp_off, d))

# Pack `(z0, wr-reg, z11, ok-wr)` into high bits of `spm` (bit 31 = `x0 == 0`; bits 32..36 = callee-saved reg `19..25`
# proven writable when `x0 != 0`; bit 37 = `x11 == 0`; bits 38..42 = callee-saved reg already proven writable on all
# paths reaching here), keeping low 31 bits `spm[0..30]` unchanged.
# local
def xav_a64_spm_pack(spm31: int, z0: int, wr: int, z11: int, okw: int) -> int:
    return ((spm31 & 2147483647) | ((0 if al_num_eq(z0, 0) else 2147483648) | (al_wrap(((wr & 31) << 32)) | ((0 if al_num_eq(z11, 0) else 137438953472) | al_wrap(((okw & 31) << 38))))))

# Update `spm`'s high `(z0, wr, z11, okw)` metadata across a GPR write to register `d`: `(movz 0 0 0)` or `(mov-rr 0 11)`
# with `z11=1` sets `z0=1`; `(movz 0 1 0)` sets `wr=okw`; `(movz 11 0 0)` sets `z11=1`; `(cset 0 "ne")` after
# `(cmp-i 0 0)` and `(and-r 0 0 _)` preserve `wr`.
# local
def xav_a64_spm_meta_step(op: str, ins: list[Any], imap: list[Any], s: int, i: int, spm: int, d: int) -> int:
    z0 = (0 if al_num_eq((spm & 2147483648), 0) else 1)
    wr = ((spm >> 32) & 31)
    z11 = (0 if al_num_eq((spm & 137438953472), 0) else 1)
    okw = ((spm >> 38) & 31)
    okw1 = (31 if al_num_eq(d, okw) else okw)
    nt5 = (spm & 8796093022208)
    nt5_1 = (spm & 17592186044416)
    if al_num_eq(d, 0):
        nt5b = (
            8796093022208
            if (al_eq(op, sym("movz")) and
                al_equal(xav_i3(ins), 0) and
                al_truthy(fixnump(xav_i2(ins))) and
                (not al_num_eq((xav_i2(ins) & 7), 5)) and
                (not al_num_eq((xav_i2(ins) & 7), 1)))
            else 0
        )
        return ((nt5b | nt5_1) | (xav_a64_spm_pack(spm, 1, 31, z11, okw1) if (al_eq(op, sym("movz")) and al_equal(xav_i2(ins), 0) and al_equal(xav_i3(ins), 0)) else (xav_a64_spm_pack(spm, 0, okw1, z11, okw1) if (al_eq(op, sym("movz")) and al_equal(xav_i2(ins), 1) and al_equal(xav_i3(ins), 0)) else (xav_a64_spm_pack(spm, 1, 31, z11, okw1) if (al_eq(op, sym("mov-rr")) and al_equal(xav_i2(ins), 11) and al_num_eq(z11, 1)) else (xav_a64_spm_pack(spm, 1, 31, z11, okw1) if (al_eq(op, sym("mov-rr")) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) >= 0) and
            (xav_i2(ins) < 30) and
            al_num_eq(xav_a64_sa_find_k48(
                imap,
                al_wrap((i - 1)),
                (al_wrap((i - 20)) if (al_wrap((i - 20)) > 0) else 0),
                xav_i2(ins)
            ), 0)) else (xav_a64_spm_pack(spm, 0, wr, z11, okw1) if (al_eq(op, sym("cset")) and
            al_equal(xav_i2(ins), "ne") and
            (wr < 31) and
            (i > s) and
            al_truthy((
                lambda pv:
                    (al_eq(head(pv), sym("cmp-i")) and (al_equal(xav_i1(pv), 0) and al_equal(xav_i2(pv), 0)))
            )(al_at(imap, al_wrap((i - 1)))))) else (xav_a64_spm_pack(spm, 0, wr, z11, okw1) if (al_eq(op, sym("and-r")) and
            (wr < 31) and
            (al_equal(xav_i2(ins), 0) or al_equal(xav_i3(ins), 0))) else xav_a64_spm_pack(spm, 0, 31, z11, okw1))))))))
    elif al_num_eq(d, 1):
        return (spm & 17592186044415)
    elif al_num_eq(d, 11):
        return ((nt5 | nt5_1) | xav_a64_spm_pack(spm, z0, (31 if al_num_eq(d, wr) else wr), (1 if (al_eq(op, sym("movz")) and al_equal(xav_i2(ins), 0) and al_equal(xav_i3(ins), 0)) else 0), okw1))
    elif (al_num_eq(d, wr) or al_num_eq(d, okw)):
        return ((nt5 | nt5_1) | xav_a64_spm_pack(spm, z0, (31 if al_num_eq(d, wr) else wr), z11, okw1))
    else:
        return spm

# Resolve `(values wr-reg wr-slot)` for `(bl "rt_w1d_vec_writable")` at `imap[i]` following `(sub-i 0 r 5)`:
# returns `wr-reg` in `19..25` directly or via `sp-off[100+r]` alias, and `wr-slot < 0` when `sp-off[100+r]` names a
# spilled `x29` frame slot.
# local
def xav_a64_sa_bl_wr_info(tgt: Any, imap: list[Any], s: int, i: int, sp_off) -> tuple[int, int]:
    if (al_equal(tgt, "rt_w1d_vec_writable") and (i > s)):
        pv = al_at(imap, al_wrap((i - 1)))
        if (al_eq(head(pv), sym("sub-i")) and
            al_equal(xav_i1(pv), 0) and
            al_equal(xav_i3(pv), 5) and
            al_truthy(fixnump(xav_i2(pv)))):
            r = xav_i2(pv)
            if ((r >= 19) and (r <= 25)):
                return (r, 0)
            elif ((not (sp_off is None)) and (201 in sp_off)):
                v = sp_off.get(201)
                if (v < 0):
                    return (31, v)
                else:
                    return (v, 0)
            elif ((r >= 0) and (r < 19) and (not (sp_off is None)) and (al_wrap((100 + r)) in sp_off)):
                v = sp_off.get(al_wrap((100 + r)))
                if (v < 0):
                    return (31, v)
                else:
                    return (v, 0)
            else:
                return (31, 0)
        else:
            return (31, 0)
    else:
        return (31, 0)

# Return callee-saved register `v` (19..25) when `bl "rt_w1d_vec_writable"` at `imap[i]` directly follows `(sub-i 0 v 5)`;
# else `31` (none).
def xav_a64_sa_bl_wr_reg(tgt: Any, imap: list[Any], s: int, i: int) -> int:
    wr, _sl = xav_a64_sa_bl_wr_info(tgt, imap, s, i, None)
    return wr

# Step a non-tail `bl` or `blr` call in `xav-a64-sa-blk-step`, returning `(values call-vec acc1)`.
# local
def xav_a64_sa_step_call(fctx: list[Any], op: str, ins: list[Any], s: int, i: int, p0: int, p1: int, fp0: int, fp1: int, fph: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_off, acc: list[Any]) -> tuple[list[Any], list[Any]]:
    imap = al_at(fctx, 0)
    is_bl = al_eq(op, sym("bl"))
    tgt = (xav_i1(ins) if al_truthy(is_bl) else None)
    _u, sv, rt_pm = (
    xav_a64_sa_resolve_tgt(tgt, al_at(fctx, 2), al_at(fctx, 3), al_at(fctx, 5), al_at(fctx, 7), imap, i)
    if al_truthy(is_bl)
    else (
        lambda ar:
            (
                lambda cs:
                    (None, [al_at(fctx, 3), 0, 0, 0, 0, cs, -281474976710657, (0 if al_num_eq((cs & 512), 0) else 8589934591)], 0)
            )(xav_a64_sa_cstin_for(al_at(fctx, 5), al_at(fctx, 7), ar))
    )(xav_a64_sa_ind_call_arity(
            imap,
            al_wrap((i - 1)),
            (al_wrap((i - 16)) if (al_wrap((i - 16)) > s) else s)
        ))
)
    st_p = (
        (al_equal(tgt, "rt_call_clo") or (al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply")))
        if al_truthy(is_bl)
        else None
    )
    np0a, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr = xav_a64_sa_call_effect(
    sv,
    rt_pm,
    p0,
    p1,
    fp0,
    fp1,
    fph,
    tc,
    st_p,
    (
        xav_a64_sa_staged_prov(tgt, imap, s, i, (0 if (sv is None) else (al_at(sv, 5) & 1023)), sp_sa, sp_unk, sp_off)
        if al_truthy(st_p)
        else 0
    ),
    al_at(fctx, 6)
)
    np0 = (
        0
        if (al_truthy(is_bl) and
            (al_equal(tgt, "rt_b_at") or al_equal(tgt, "rt_b_vec_ref")) and
            al_num_eq((p0 & 1023), 0) and
            ((not al_num_eq((spm & 8796093022208), 0)) or al_truthy(xav_a64_tcm_nt5_p(tcm, 0))))
        else np0a
    )
    wr, wsl = (xav_a64_sa_bl_wr_info(tgt, imap, s, i, sp_off) if al_truthy(is_bl) else (31, 0))
    acc0 = (acc if al_num_eq(nstin, 0) else map_put(acc, 5, (al_at(acc, 5) | nstin)))
    acc1 = (acc0 if al_num_eq(ptcr, 0) else map_put(acc0, 7, xav_a64_sa_tr_or(al_at(acc0, 7), ptcr)))
    nt5 = (
        8796093022208
        if (vecp(sv) and
            al_num_eq((al_at(sv, 0) & 2199023255552), 0) and
            al_truthy(xav_a64_sa_in_nt5_p((al_at(sv, 1) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)))
        else 0
    )
    nt5_1 = (
        17592186044416
        if (vecp(sv) and
            al_num_eq((al_at(sv, 0) & 4398046511104), 0) and
            al_truthy(xav_a64_sa_in_nt5_p(((al_at(sv, 1) >> 10) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)))
        else 0
    )
    spm1 = (xav_a64_spm_pack(((spm & 1073217536) | 536870912), 0, wr, 0, ((spm >> 38) & 31)) | (nt5 | nt5_1))
    nhi = (((tcm >> 30) & 536346624) | ((1 if ((not al_num_eq(nt5, 0)) or al_num_eq((np0 & 2047), 0)) else 0) | (2 if ((not al_num_eq(nt5_1, 0)) or al_num_eq(((np0 >> 12) & 2047), 0)) else 0)))
    tcm1 = ((((tcm & 1073741823) & 1073217536) | 268435456) | al_wrap((nhi << 30)))
    so0 = (None if (sp_off is None) else xav_a64_spoff_del_mask(sp_off, 524287))
    so1 = (map_put(({} if (so0 is None) else so0), 200, wsl) if (wsl < 0) else so0)
    return ([np0, np1, nfp0, nfp1, nfph, spm1, tcm1, ntc, so1], acc1)

# Step a terminator branch (`b`, `bcond`, `cbz`, `cbnz`, `tbz`, `tbnz`, `br`) in `xav-a64-sa-blk-step`, folding
# direct or indirect tail transfers into `acc` and returning `(values st-out acc1 dead-p)`.
# local
def xav_a64_sa_step_branch(fctx: list[Any], op: str, ins: list[Any], s: int, i: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, fp0: int, fp1: int, fph: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_rel: int, sp_off, x0k: int, acc: list[Any]) -> tuple[list[Any], list[Any], bool]:
    imap = al_at(fctx, 0)
    st_out = [p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k]
    if al_eq(op, sym("br")):
        if (al_truthy(xav_a64_match_jtbl_br_p(imap, i, xav_i1(ins))) or
            (xav_a64_catch_unwind_len(imap, s, al_wrap((i + 1))) > 0)):
            return (st_out, acc, True)
        else:
            ar = xav_a64_sa_ind_call_arity(
                imap,
                al_wrap((i - 1)),
                (al_wrap((i - 16)) if (al_wrap((i - 16)) > s) else s)
            )
            cs = xav_a64_sa_cstin_for(al_at(fctx, 5), al_at(fctx, 7), ar)
            np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr = xav_a64_sa_call_effect(
    [al_at(fctx, 3), 0, 0, 0, 0, cs, -281474976710657, (0 if al_num_eq((cs & 512), 0) else 8589934591)],
    0,
    p0,
    p1,
    fp0,
    fp1,
    fph,
    tc,
    None,
    0,
    al_at(fctx, 6)
)
            acc0 = (acc if al_num_eq(nstin, 0) else map_put(acc, 5, (al_at(acc, 5) | nstin)))
            acc0b = (acc0 if al_num_eq(ptcr, 0) else map_put(acc0, 7, xav_a64_sa_tr_or(al_at(acc0, 7), ptcr)))
            nt5 = (
                al_bool(al_num_eq((al_at(fctx, 3) & 2199023255552), 0)) and
                al_bool(al_num_eq((np0 & 1023), 0))
            )
            nt5_1 = (
                al_bool(al_num_eq((al_at(fctx, 3) & 4398046511104), 0)) and
                al_bool(al_num_eq(((np0 >> 12) & 1023), 0))
            )
            acc1 = xav_a64_sa_acc_ret(
                np0,
                np1,
                nfp0,
                nfp1,
                nfph,
                ntc,
                -281474976710657,
                nt5,
                nt5_1,
                al_at(fctx, 4),
                acc0b
            )
            return (st_out, acc1, True)
    else:
        tgt = (lambda __xar_k: (xav_i1(ins) if al_equal(__xar_k, sym("b")) else (xav_i3(ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else xav_i2(ins))))(op)
        if (stringp(tgt) and
            (not (xav_lbl_key(tgt) in al_at(fctx, 1))) and
            (not al_truthy(xav_a64_trap_lbl_p(tgt)))):
            _u, sv, rt_pm = xav_a64_sa_resolve_tgt(tgt, al_at(fctx, 2), al_at(fctx, 3), al_at(fctx, 5), al_at(fctx, 7), imap, i)
            st_p = (al_equal(tgt, "rt_call_clo") or (al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply")))
            np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr = xav_a64_sa_call_effect(
    sv,
    rt_pm,
    p0,
    p1,
    fp0,
    fp1,
    fph,
    tc,
    st_p,
    (
        xav_a64_sa_staged_prov(tgt, imap, s, i, (0 if (sv is None) else (al_at(sv, 5) & 1023)), sp_sa, sp_unk, sp_off)
        if al_truthy(st_p)
        else 0
    ),
    al_at(fctx, 6)
)
            acc0 = (acc if al_num_eq(nstin, 0) else map_put(acc, 5, (al_at(acc, 5) | nstin)))
            acc0b = (acc0 if al_num_eq(ptcr, 0) else map_put(acc0, 7, xav_a64_sa_tr_or(al_at(acc0, 7), ptcr)))
            tk = (al_at(sv, 6) if (vecp(sv) and (al_len(sv) >= 7)) else -281474976710657)
            nt5 = (
                (
                    xav_a64_sa_in_nt5_p((al_at(sv, 1) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)
                    if al_num_eq((al_at(sv, 0) & 2199023255552), 0)
                    else None
                )
                if vecp(sv)
                else None
            )
            nt5_1 = (
                (
                    xav_a64_sa_in_nt5_p(((al_at(sv, 1) >> 10) & 1023), p0, p1, fp0, fp1, fph, tc, tcm)
                    if al_num_eq((al_at(sv, 0) & 4398046511104), 0)
                    else None
                )
                if vecp(sv)
                else None
            )
            acc1 = xav_a64_sa_acc_ret(np0, np1, nfp0, nfp1, nfph, ntc, tk, nt5, nt5_1, al_at(fctx, 4), acc0b)
            return (st_out, acc1, al_eq(op, sym("b")))
        else:
            return (st_out, acc, ((xav_a64_trap_lbl_p(tgt) if stringp(tgt) else None) if al_eq(op, sym("b")) else None))

# Step `(spm, sp-off, tcm)` across `(adr-lbl d lbl)` or `(adr-lbl-add d lbl add)` in `xav-a64-sa-blk-step`.
# local
def xav_a64_sa_step_adr(op: str, ins: list[Any], imap: list[Any], s: int, i: int, spm: int, sp_off, tcm: int, xlens: XaiStrIntMap, fn_fl: int) -> tuple[int, Any, int]:
    d = xav_i1(ins)
    spm0 = (
        xav_a64_spm_meta_step(op, ins, imap, s, i, spm, d)
        if ((not al_num_eq((fn_fl & 2), 0)) or al_equal(d, 0) or al_equal(d, 1) or al_equal(d, 11))
        else spm
    )
    nt_ok = (
        al_eq(op, sym("adr-lbl")) or
        (
            al_bool((not al_num_eq((xav_i3(ins) & 7), 5))) and
            al_bool((not al_num_eq((xav_i3(ins) & 7), 1)))
        )
    )
    spm1 = (((spm0 | 8796093022208) if al_truthy(nt_ok) else (spm0 & 26388279066623)) if al_equal(d, 0) else (((spm0 | 17592186044416) if al_truthy(nt_ok) else (spm0 & 17592186044415)) if al_equal(d, 1) else spm0))
    so0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
    so1 = ((
        lambda bl:
            (
                map_put(({} if (so0 is None) else so0), al_wrap((300 + d)), al_wrap((-281474976720000 - bl)))
                if ((bl > 0) and (bl <= 16777215))
                else so0
            )
    )(al_map_get_or(xlens, xav_i2(ins), -1)) if (al_eq(op, sym("adr-lbl-add")) and
        al_truthy(fixnump(d)) and
        (d >= 0) and
        (d < 30) and
        al_equal(xav_i3(ins), 2) and
        stringp(xav_i2(ins)) and
        al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))) else (map_put(({} if (so0 is None) else so0), al_wrap((300 + d)), -281474976710667) if (al_eq(op, sym("adr-lbl")) and
        al_truthy(fixnump(d)) and
        (d >= 0) and
        (d < 30) and
        stringp(xav_i2(ins)) and
        al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xba_dfk_"))) else so0))
    tcm1 = (xav_a64_tcm_set_nt5(tcm, d, nt_ok) if al_truthy(fixnump(d)) else tcm)
    return (spm1, so1, tcm1)

# Build merged `(100..104)` discriminant correlation preserving `ca`'s correlation against `cb`/`eb`/`sa-b`, or nil.
def xav_a64_merge_disc_keep(c1: XaiIntIntMap, ca: XaiIntIntMap, cb: XaiIntIntMap, eb: XaiIntIntMap, sa_b: int) -> Any:
    if (not ((100 in ca) and (101 in ca))):
        return None
    else:
        k = ca.get(100)
        w = ca.get(101)
        dr0 = al_map_get_or(ca, 102, 0)
        dm = al_map_get_or(ca, 104, xav_bit(dr0))
        clean_b = (
            al_bool(al_num_eq((al_map_get_or(eb, w, 0) & 18), 0))
            if (w < 0)
            else al_bool(al_num_eq((sa_b & w), 0))
        )
        same_b = (
            al_bool((100 in cb)) and
            (
                al_bool((101 in cb)) and
                (al_bool(al_num_eq(cb.get(100), k)) and al_bool(al_num_eq(cb.get(101), w)))
            )
        )
        dmb = ((dm & al_map_get_or(cb, 104, xav_bit(al_map_get_or(cb, 102, 0)))) if al_truthy(same_b) else 0)
        mr = xav_a64_disc_match_dr(dm, cb, k)
        ndm = (dm if al_truthy(clean_b) else (dmb if (dmb > 0) else (xav_bit(mr) if (mr >= 0) else 0)))
        if al_num_eq(ndm, 0):
            return None
        else:
            dr = (dr0 if (not al_num_eq((ndm & xav_bit(dr0)), 0)) else xav_a64_first_bit(ndm, 0))
            m0 = map_put(map_put(map_put(c1, 100, k), 101, w), 102, dr)
            m = (map_put(m0, 104, ndm) if (not al_num_eq(ndm, xav_bit(dr))) else m0)
            if ((103 in ca) and
                al_truthy((
                    lambda sw:
                        (
                            True
                            if al_num_eq((al_map_get_or(eb, sw, 0) & 18), 0)
                            else al_or(
                                (
                                    (
                                        al_bool((dmb > 0)) and
                                        (
                                            al_bool(al_num_eq((ndm & (dmb ^ 1073741823)), 0)) and
                                            (al_bool((103 in cb)) and al_bool(al_num_eq(cb.get(103), sw)))
                                        )
                                    )
                                    if al_truthy(same_b)
                                    else None
                                ),
                                lambda: (
                                    (
                                        (al_bool(al_num_eq(cb.get(dr), k)) if al_truthy(xav_a64_k48_p(cb.get(dr))) else None)
                                        if (dr in cb)
                                        else None
                                    )
                                    if al_num_eq(ndm, xav_bit(dr))
                                    else None
                                )
                            )
                        )
                )(ca.get(103)))):
                return map_put(m, 103, ca.get(103))
            else:
                return m

# Find a register `r` in 30-bit mask `dm` whose exact 48-bit constant in `cb` equals `k`, or `-1`.
def xav_a64_disc_match_dr(dm: int, cb: XaiIntIntMap, k: int) -> int:
    if al_num_eq(dm, 0):
        return -1
    else:
        r = xav_a64_first_bit(dm, 0)
        if ((r in cb) and al_truthy(xav_a64_k48_p(cb.get(r))) and al_num_eq(cb.get(r), k)):
            return r
        else:
            return xav_a64_disc_match_dr((dm & al_wrap((dm - 1))), cb, k)

# Record `(100 -> k-err, 101 -> 1<<d, 102 -> d1)` in `nc` when `imap[idx-1..idx]` is a paired same-condition `csel`
# (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
# static-tainted vs one clean arm in `d`.
def xav_a64_csel_disc_consts(ins: list[Any], st: list[Any], ctx: list[Any], nc: XaiIntIntMap, idx: int) -> XaiIntIntMap:
    imap = al_at(ctx, 3)
    d = xav_i1(ins)
    s1 = xav_i2(ins)
    s2 = xav_i3(ins)
    cc = xav_i4(ins)
    if (not ((idx > 0) and vecp(imap) and stringp(cc) and al_truthy(fixnump(d)) and (d >= 0) and (d < 30))):
        return nc
    else:
        pv = al_at(imap, al_wrap((idx - 1)))
        if (not (al_eq(head(pv), sym("csel")) and al_equal(xav_i4(pv), cc))):
            return nc
        else:
            d1 = xav_i1(pv)
            t1 = xav_i2(pv)
            f1 = xav_i3(pv)
            if (not (al_truthy(fixnump(d1)) and
                (d1 >= 0) and
                (d1 < 30) and
                (not al_num_eq(d1, d)) and
                (not al_equal(d1, s1)) and
                (not al_equal(d1, s2)) and
                al_truthy(fixnump(t1)) and
                (t1 >= 0) and
                (t1 < 30) and
                al_truthy(fixnump(f1)) and
                (f1 >= 0) and
                (f1 < 30))):
                return nc
            else:
                lim = (al_wrap((idx - 16)) if (al_wrap((idx - 16)) > 0) else 0)
                kt = xav_a64_sa_find_k48(imap, al_wrap((idx - 2)), lim, t1)
                kf = xav_a64_sa_find_k48(imap, al_wrap((idx - 2)), lim, f1)
                sa = ((al_at(st, 25) & 1073741823) | (al_at(st, 25) >> 30))
                t_sa = (
                    (
                        al_bool((s1 >= 0)) and
                        (al_bool((s1 < 30)) and al_bool((not al_num_eq((sa & xav_bit(s1)), 0))))
                    )
                    if al_truthy(fixnump(s1))
                    else None
                )
                f_sa = (
                    (
                        al_bool((s2 >= 0)) and
                        (al_bool((s2 < 30)) and al_bool((not al_num_eq((sa & xav_bit(s2)), 0))))
                    )
                    if al_truthy(fixnump(s2))
                    else None
                )
                if (not (al_truthy(xav_a64_k48_p(kt)) and al_truthy(xav_a64_k48_p(kf)) and (not al_num_eq(kt, kf)))):
                    return nc
                elif ((not al_truthy(t_sa)) and al_truthy(f_sa)):
                    return map_put(map_put(map_put(xav_a64_del_disc_consts(nc), 100, kf), 101, xav_bit(d)), 102, d1)
                elif (al_truthy(t_sa) and (not al_truthy(f_sa))):
                    return map_put(map_put(map_put(xav_a64_del_disc_consts(nc), 100, kt), 101, xav_bit(d)), 102, d1)
                else:
                    return nc

# Record `(391 -> k-err, 392 -> 1<<d, 393 -> d1)` in `so0` when `imap[i-1..i]` is a paired same-condition `csel`
# (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
# static-generated (`gen` bit 10) vs one non-`gen` arm in `d`.
# local
def xav_a64_sa_csel_pair_so(imap: list[Any], s: int, i: int, d: int, s1, s2, cc: Any, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, so0):
    if ((i <= s) or (not stringp(cc))):
        return so0
    else:
        pv = al_at(imap, al_wrap((i - 1)))
        if (not (al_eq(head(pv), sym("csel")) and al_equal(xav_i4(pv), cc))):
            return so0
        else:
            d1 = xav_i1(pv)
            t1 = xav_i2(pv)
            f1 = xav_i3(pv)
            if (not (al_truthy(fixnump(d1)) and
                (d1 >= 0) and
                (d1 < 30) and
                (not al_num_eq(d1, d)) and
                (not al_equal(d1, s1)) and
                (not al_equal(d1, s2)) and
                al_truthy(fixnump(t1)) and
                (t1 >= 0) and
                (t1 < 30) and
                al_truthy(fixnump(f1)) and
                (f1 >= 0) and
                (f1 < 30))):
                return so0
            else:
                lim = (al_wrap((i - 16)) if (al_wrap((i - 16)) > s) else s)
                kt = xav_a64_sa_find_k48(imap, al_wrap((i - 2)), lim, t1)
                kf = xav_a64_sa_find_k48(imap, al_wrap((i - 2)), lim, f1)
                g1 = (xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5) & 1024)
                g2 = (xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5) & 1024)
                if (not (al_truthy(xav_a64_k48_p(kt)) and al_truthy(xav_a64_k48_p(kf)) and (not al_num_eq(kt, kf)))):
                    return so0
                elif (al_num_eq(g1, 0) and (not al_num_eq(g2, 0))):
                    return map_put(map_put(map_put(({} if (so0 is None) else so0), 391, kf), 392, xav_bit(d)), 393, d1)
                elif ((not al_num_eq(g1, 0)) and al_num_eq(g2, 0)):
                    return map_put(map_put(map_put(({} if (so0 is None) else so0), 391, kt), 392, xav_bit(d)), 393, d1)
                else:
                    return so0

# Step one 2-source GPR ALU / `csel` instruction in `xav-a64-sa-blk-step`, returning `(values v spm1 tcm1 so1 xk1)`.
# local
def xav_a64_sa_step_alu2(op, ins: list[Any], imap: list[Any], s: int, i: int, d: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, spm: int, tcm: int, sp_off, x0k: int, has_wr: bool) -> tuple[int, int, int, Any, int]:
    s1 = xav_i2(ins)
    s2 = xav_i3(ins)
    db = xav_bit(d)
    k = (db ^ 2147483647)
    bm = ((xav_bit(s1) if (al_truthy(fixnump(s1)) and (s1 >= 0) and (s1 < 31)) else 0) | (xav_bit(s2) if (al_truthy(fixnump(s2)) and (s2 >= 0) and (s2 < 31)) else 0))
    v = (xav_a64_p_get(s1, p0, p1, p2, p3, p4, p5) | xav_a64_p_get(s2, p0, p1, p2, p3, p4, p5))
    ns0 = ((spm & (k | 35182224605184)) | 536870912)
    ns1 = (
        (ns0 | db)
        if ((not al_num_eq((spm & bm), 0)) or al_equal(s1, 31) or al_equal(s2, 31))
        else ns0
    )
    ns = (
        xav_a64_spm_meta_step(op, ins, imap, s, i, ns1, d)
        if (al_truthy(has_wr) or al_num_eq(d, 0) or al_num_eq(d, 1) or al_num_eq(d, 11))
        else ns1
    )
    nt0 = (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
    tcm1 = xav_a64_sa_csel_tcm(
        op,
        d,
        s1,
        s2,
        p0,
        p1,
        p2,
        p3,
        p4,
        p5,
        ((nt0 | db) if (not al_num_eq(((tcm & 1073741823) & bm), 0)) else nt0)
    )
    so0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
    so1 = (
        xav_a64_sa_csel_pair_so(imap, s, i, d, s1, s2, xav_i4(ins), p0, p1, p2, p3, p4, p5, so0)
        if al_eq(op, sym("csel"))
        else so0
    )
    return (v, ns, tcm1, so1, (-281474976710657 if al_num_eq(d, 0) else x0k))

# Compute `x0k` after a 1-source ALU op writing `d` from `sr` (propagating `sp-off[390]` on `mov-rr 0 1` across blocks).
# local
def xav_a64_sa_alu1_x0k(op: str, d: int, sr, imap: list[Any], i: int, sp_off, x0k: int) -> int:
    if (not al_num_eq(d, 0)):
        return x0k
    elif (al_eq(op, sym("mov-rr")) and al_equal(sr, 1) and (not (sp_off is None)) and (390 in sp_off)):
        return sp_off.get(390)
    elif (al_eq(op, sym("mov-rr")) and al_truthy(fixnump(sr)) and (sr >= 0) and (sr < 30)):
        return xav_a64_sa_find_k48(
            imap,
            al_wrap((i - 1)),
            (al_wrap((i - 12)) if (al_wrap((i - 12)) > 0) else 0),
            sr
        )
    else:
        return -281474976710657

# Resolve `x1` error-discriminant `x0` constant at `ret`: direct `x0k`, else `sp-off[391]` when `(391, 392, 393=0)` covers `x1`.
# local
def xav_a64_sa_ret_errk(x0k: int, sp_off) -> int:
    if al_truthy(xav_a64_k48_p(x0k)):
        return x0k
    elif ((not (sp_off is None)) and
        (391 in sp_off) and
        (392 in sp_off) and
        al_num_eq(al_map_get_or(sp_off, 393, 1), 0) and
        (not al_num_eq((sp_off.get(392) & 2), 0))):
        return sp_off.get(391)
    else:
        return x0k

# Step provenance state across block `imap[i..e)` (where `fctx` is `(vec imap l2b sums clo-gen ret-m clo-stin tc-probe clo-astin)`),
# accumulating return, downward-store, TC-read, and `x0`-discriminant summary into 8-vec `acc`.
# local
def xav_a64_sa_blk_step(fctx: list[Any], s: int, i: int, e: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int, fp0: int, fp1: int, fph: int, spm: int, tcm: int, tc, sp_sa, sp_unk: int, sp_rel: int, sp_off, x0k: int, acc: list[Any]) -> tuple[list[Any], list[Any], bool]:
    if (i >= e):
        return ([p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k], acc, None)
    else:
        imap = al_at(fctx, 0)
        ins = al_at(imap, i)
        op = head(ins)
        fn_fl = al_at(fctx, 9)
        is_ro = al_bool((not al_num_eq((fn_fl & 1), 0)))
        has_wr = al_bool((not al_num_eq((fn_fl & 2), 0)))
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-r")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")):
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k, acc)
        elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")):
            d = xav_i1(ins)
            sr = xav_i2(ins)
            sr1, so1a = xav_a64_sa_step_sp_alu(op, ins, d, sr, sp_rel, sp_off, fn_fl)
            so1r = (
                map_put(so1a, 393, d)
                if (al_eq(op, sym("mov-rr")) and
                    (not (so1a is None)) and
                    (391 in so1a) and
                    (392 in so1a) and
                    (393 in so1a) and
                    al_truthy(fixnump(d)) and
                    (d >= 0) and
                    (d < 30) and
                    al_equal(sr, so1a.get(393)) and
                    (not al_num_eq(d, sr)))
                else so1a
            )
            so1b = (
                xav_a64_sa_alu1_spoff(op, imap, i, d, sr, so1r)
                if (al_eq(op, sym("mov-rr")) and al_equal(d, 1))
                else so1r
            )
            so1 = (xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1b) if al_truthy(is_ro) else so1b)
            if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)):
                db = xav_bit(d)
                k = (db ^ 2147483647)
                sb = (xav_bit(sr) if (al_truthy(fixnump(sr)) and (sr >= 0) and (sr < 31)) else 0)
                v = (
                    0
                    if (al_eq(op, sym("and-bm")) and
                        (xav_i4(ins) <= 15) and
                        ((al_wrap((xav_i4(ins) + (al_wrap((64 - xav_i3(ins))) & 63))) < 16) or
                            al_num_eq(xav_i3(ins), 61)))
                    else xav_a64_p_get(sr, p0, p1, p2, p3, p4, p5)
                )
                is_bm = (al_eq(op, sym("and-bm")) or (al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))))
                ns0 = ((spm & (k | 35182224605184)) | 536870912)
                ns1 = (
                    (ns0 | db)
                    if ((not al_num_eq((spm & sb), 0)) or (al_equal(sr, 31) and (not al_truthy(is_bm))))
                    else ns0
                )
                ns = (
                    xav_a64_spm_meta_step(op, ins, imap, s, i, ns1, d)
                    if (al_truthy(has_wr) or al_num_eq(d, 0) or al_num_eq(d, 1) or al_num_eq(d, 11))
                    else ns1
                )
                nt = (
                    tcm
                    if (al_num_eq(v, 0) and
                        al_num_eq(((tcm & 1073741823) & (db | sb)), 0) and
                        ((d >= 29) or (not al_num_eq(((tcm >> 30) & db), 0))))
                    else xav_a64_sa_alu1_tcm(op, ins, d, sr, v, is_bm, tcm)
                )
                xk1 = xav_a64_sa_alu1_x0k(op, d, sr, imap, i, sp_off, x0k)
                if al_num_eq(v, xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)):
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, ns, nt, tc, sp_sa, sp_unk, sr1, so1, xk1, acc)
                else:
                    q0, q1, q2, q3, q4, q5 = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5)
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, ns, nt, tc, sp_sa, sp_unk, sr1, so1, xk1, acc)
            else:
                return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sr1, so1, x0k, acc)
        elif al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")):
            d = xav_i1(ins)
            if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)):
                k = (xav_bit(d) ^ 2147483647)
                w = (8 if (al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) else xav_a64_load_width(op))
                off = (
                    xav_i3(ins)
                    if (al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x")))
                    else xav_a64_load_off(ins)
                )
                ns0 = ((spm & (k | 35182224605184)) | 536870912)
                spm1a = (
                    xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, d)
                    if (al_truthy(has_wr) or al_num_eq(d, 0) or al_num_eq(d, 1) or al_num_eq(d, 11))
                    else ns0
                )
                tcm1a = (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
                xk1 = (-281474976710657 if al_num_eq(d, 0) else x0k)
                so1a, spm1, tcm1 = xav_a64_sa_ld_spoff(op, ins, d, off, sp_off, spm1a, tcm1a, has_wr)
                so1 = (xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1a) if al_truthy(is_ro) else so1a)
                v0, tr = xav_a64_sa_loadw(xav_i2(ins), off, w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, al_at(fctx, 6))
                v = (
                    0
                    if al_truthy(xav_a64_sa_str_len_ld_p(op, off, xav_i2(ins), al_at(fctx, 8), spm, tcm, sp_off, imap, i))
                    else v0
                )
                acc1 = (acc if al_num_eq(tr, 0) else map_put(acc, 7, xav_a64_sa_tr_or(al_at(acc, 7), tr)))
                if al_num_eq(v, xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)):
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc1)
                else:
                    q0, q1, q2, q3, q4, q5 = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5)
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc1)
            else:
                return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k, acc)
        elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rh")):
            sp1, su1, tc1, st1 = xav_a64_sa_step_store(ins, imap, i, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off)
            st_m = ((st1 & 1023) | (0 if al_num_eq((st1 & 2048), 0) else 512))
            acc0 = (acc if al_num_eq(st_m, 0) else map_put(acc, 5, (al_at(acc, 5) | st_m)))
            acc1 = (acc0 if al_num_eq((st1 & 2048), 0) else map_put(acc0, 7, (al_at(acc0, 7) | 4294967296)))
            so1 = xav_a64_sa_spoff_store(op, ins, sp_rel, sp_off, spm, tcm, p0, p1, p2, p3, p4, p5)
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc1, sp1, su1, sp_rel, so1, x0k, acc1)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("br")):
            return xav_a64_sa_step_branch(fctx, op, ins, s, i, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k, acc)
        elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("cset")):
            d = xav_i1(ins)
            if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)):
                k = (xav_bit(d) ^ 2147483647)
                so0 = (None if (sp_off is None) else xav_a64_spoff_del(sp_off, d))
                so1a = (
                    map_put(({} if (so0 is None) else so0), 390, al_wrap((xav_i2(ins) << (al_wrap((xav_i3(ins) * 16)) & 63))))
                    if (al_num_eq(d, 1) and al_eq(op, sym("movz")) and (xav_i3(ins) <= 2) and (xav_i2(ins) >= 256))
                    else so0
                )
                so1 = (xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, so1a) if al_truthy(is_ro) else so1a)
                ns0 = ((spm & (k | 35182224605184)) | 536870912)
                spm1 = (
                    xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, d)
                    if (al_truthy(has_wr) or al_num_eq(d, 0) or al_num_eq(d, 1) or al_num_eq(d, 11))
                    else ns0
                )
                tcm1 = (
                    tcm
                    if (al_num_eq(((tcm & 1073741823) & xav_bit(d)), 0) and
                        ((d >= 29) or (not al_num_eq(((tcm >> 30) & xav_bit(d)), 0))))
                    else xav_a64_tcm_set_nt5((((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664))), d, True)
                )
                xk1 = (xav_a64_sa_step_x0k(op, ins, x0k) if al_num_eq(d, 0) else x0k)
                if al_num_eq(xav_a64_p_get(d, p0, p1, p2, p3, p4, p5), 0):
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc)
                else:
                    q0, q1, q2, q3, q4, q5 = xav_a64_p_set(d, 0, p0, p1, p2, p3, p4, p5)
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc)
            else:
                return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k, acc)
        elif al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")):
            if (al_eq(op, sym("bl")) and stringp(xav_i1(ins)) and al_truthy(xav_a64_trap_lbl_p(xav_i1(ins)))):
                return ([p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k], acc, True)
            else:
                cv, acc1 = xav_a64_sa_step_call(fctx, op, ins, s, i, p0, p1, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_off, acc)
                return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, al_at(cv, 0), al_at(cv, 1), 0, (p3 & 1152640029630136320), p4, p5, al_at(cv, 2), al_at(cv, 3), al_at(cv, 4), al_at(cv, 5), al_at(cv, 6), al_at(cv, 7), sp_sa, sp_unk, sp_rel, al_at(cv, 8), -281474976710657, acc1)
        elif al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")):
            r1 = xav_i1(ins)
            r2 = xav_i2(ins)
            b = xav_i3(ins)
            off = (al_wrap((8 * xav_i4(ins))) if al_eq(op, sym("ldp-off")) else 0)
            k = ((xav_a64_reg_bit(r1, None) | xav_a64_reg_bit(r2, None)) ^ 2147483647)
            sr1 = (
                al_wrap((sp_rel + al_wrap((8 * xav_i4(ins)))))
                if (al_eq(op, sym("ldp-post")) and al_equal(b, 31) and (sp_rel <= 0))
                else sp_rel
            )
            so1 = xav_a64_sa_ldp_spoff(
                op,
                ins,
                (None if (sp_off is None) else xav_a64_spoff_del(xav_a64_spoff_del(sp_off, r1), r2)),
                sp_off
            )
            tcm1 = xav_a64_sa_ldp_tcm(
                op,
                r1,
                r2,
                b,
                off,
                sp_off,
                (((tcm & 1073741823) & k) | (268435456 | (tcm & 576460751229681664)))
            )
            ns0 = ((spm & (k | 35182224605184)) | 536870912)
            spm1 = (
                xav_a64_spm_meta_step(op, ins, imap, s, i, xav_a64_spm_meta_step(op, ins, imap, s, i, ns0, r1), r2)
                if (al_truthy(has_wr) or
                    al_equal(r1, 0) or
                    al_equal(r2, 0) or
                    al_equal(r1, 1) or
                    al_equal(r2, 1) or
                    al_equal(r1, 11) or
                    al_equal(r2, 11))
                else ns0
            )
            xk1 = (-281474976710657 if (al_equal(r1, 0) or al_equal(r2, 0)) else x0k)
            v1, tr1 = xav_a64_sa_loadw(b, off, 8, p0, p1, p2, p3, p4, p5, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, al_at(fctx, 6))
            v2, tr2 = xav_a64_sa_loadw(b, al_wrap((off + 8)), 8, p0, p1, p2, p3, p4, p5, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, al_at(fctx, 6))
            acc1 = (
                acc
                if al_num_eq((tr1 | tr2), 0)
                else map_put(acc, 7, xav_a64_sa_tr_or(al_at(acc, 7), xav_a64_sa_tr_or(tr1, tr2)))
            )
            a0, a1, a2, a3, a4, a5 = xav_a64_p_set(r1, v1, p0, p1, p2, p3, p4, p5)
            q0, q1, q2, q3, q4, q5 = xav_a64_p_set(r2, v2, a0, a1, a2, a3, a4, a5)
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sr1, so1, xk1, acc1)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("lsl-r")) or al_equal(__xar_case_k, sym("lsr-r")) or al_equal(__xar_case_k, sym("asr-r")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("csel")):
            d = xav_i1(ins)
            if (al_truthy(fixnump(d)) and (d >= 0) and (d < 30)):
                v, ns, tcm1, so1, xk1 = xav_a64_sa_step_alu2(op, ins, imap, s, i, d, p0, p1, p2, p3, p4, p5, spm, tcm, sp_off, x0k, has_wr)
                if al_num_eq(v, xav_a64_p_get(d, p0, p1, p2, p3, p4, p5)):
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, ns, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc)
                else:
                    q0, q1, q2, q3, q4, q5 = xav_a64_p_set(d, v, p0, p1, p2, p3, p4, p5)
                    return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, ns, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, xk1, acc)
            else:
                return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k, acc)
        elif al_equal(__xar_case_k, sym("ret")):
            return ([p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k], xav_a64_sa_acc_ret(
                p0,
                p1,
                fp0,
                fp1,
                fph,
                tc,
                xav_a64_sa_ret_errk(x0k, sp_off),
                (True if (not al_num_eq((spm & 8796093022208), 0)) else xav_a64_tcm_nt5_p(tcm, 0)),
                (True if (not al_num_eq((spm & 17592186044416), 0)) else xav_a64_tcm_nt5_p(tcm, 1)),
                al_at(fctx, 4),
                acc
            ), True)
        elif al_equal(__xar_case_k, sym("brk")):
            return ([p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, x0k], acc, True)
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
            d = xav_i1(ins)
            spm1, so1, tcm1 = xav_a64_sa_step_adr(op, ins, imap, s, i, spm, sp_off, tcm, al_at(fctx, 8), fn_fl)
            q0, q1, q2, q3, q4, q5 = xav_a64_p_set(d, 1024, p0, p1, p2, p3, p4, p5)
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, sp_sa, sp_unk, sp_rel, so1, (-281474976710657 if al_equal(d, 0) else x0k), acc)
        elif al_equal(__xar_case_k, sym("movk")):
            d = xav_i1(ins)
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, (
                xav_a64_spm_meta_step(op, ins, imap, s, i, spm, d)
                if (al_truthy(fixnump(d)) and
                    (al_truthy(has_wr) or al_num_eq(d, 0) or al_num_eq(d, 1) or al_num_eq(d, 11)))
                else spm
            ), (
                xav_a64_tcm_set_nt5(tcm, d, None)
                if (al_truthy(fixnump(d)) and al_equal(xav_i3(ins), 0))
                else tcm
            ), tc, sp_sa, sp_unk, sp_rel, xav_a64_sa_movk_spoff(ins, d, sp_off), xav_a64_sa_step_x0k(op, ins, x0k), acc)
        else:
            nv, st1, tr1 = xav_a64_sa_step_generic(ins, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, sp_sa, sp_unk, sp_rel, sp_off, al_at(fctx, 6), xav_a64_sa_str_pay_ld_p(op, ins, imap, i, sp_off, al_at(fctx, 8)))
            st_m = ((st1 & 1023) | (0 if al_num_eq((st1 & 2048), 0) else 512))
            tr_m = (tr1 if al_num_eq((st1 & 2048), 0) else (tr1 | 4294967296))
            acc0 = (acc if al_num_eq(st_m, 0) else map_put(acc, 5, (al_at(acc, 5) | st_m)))
            acc1 = (acc0 if al_num_eq(tr_m, 0) else map_put(acc0, 7, xav_a64_sa_tr_or(al_at(acc0, 7), tr_m)))
            so1 = (
                xav_a64_sa_step_ro_ubnd(op, ins, imap, i, sp_off, al_at(nv, 15))
                if al_truthy(is_ro)
                else al_at(nv, 15)
            )
            xk1 = (x0k if al_num_eq((xav_a64_gpr_write_mask(ins) & 1), 0) else -281474976710657)
            return xav_a64_sa_blk_step(fctx, s, al_wrap((i + 1)), e, al_at(nv, 0), al_at(nv, 1), al_at(nv, 2), al_at(nv, 3), al_at(nv, 4), al_at(nv, 5), al_at(nv, 6), al_at(nv, 7), al_at(nv, 8), al_at(nv, 9), al_at(nv, 10), al_at(nv, 11), al_at(nv, 12), al_at(nv, 13), al_at(nv, 14), so1, xk1, acc1)

# Join successor states `sv` into `in-m`, inserting changed blocks into ascending ready list `inq`.
# local
def xav_a64_sa_push_q(succs: list[Any], sv: list[Any], in_m: dict[Any, Any], inq: list[Any]) -> tuple[dict[Any, Any], list[Any]]:
    if (succs is None):
        return (in_m, inq)
    else:
        sb = head(succs)
        if (not (sb in in_m)):
            return xav_a64_sa_push_q(tail(succs), sv, map_put(in_m, sb, sv), xav_a64_sa_ins_blk(sb, inq))
        else:
            ov = in_m.get(sb)
            if al_eq(ov, sv):
                return xav_a64_sa_push_q(tail(succs), sv, in_m, inq)
            else:
                n0 = (al_at(ov, 0) | al_at(sv, 0))
                n1 = (al_at(ov, 1) | al_at(sv, 1))
                n2 = (al_at(ov, 2) | al_at(sv, 2))
                n3 = (al_at(ov, 3) | al_at(sv, 3))
                n4 = (al_at(ov, 4) | al_at(sv, 4))
                n5 = (al_at(ov, 5) | al_at(sv, 5))
                nf0 = (al_at(ov, 6) | al_at(sv, 6))
                nf1 = (al_at(ov, 7) | al_at(sv, 7))
                nfh = (al_at(ov, 8) | al_at(sv, 8))
                nsp0 = ((al_at(ov, 9) & 2147483647) | (al_at(sv, 9) & 2147483647))
                z0_a = al_bool((not al_num_eq((al_at(ov, 9) & 2147483648), 0)))
                z0_b = al_bool((not al_num_eq((al_at(sv, 9) & 2147483648), 0)))
                nz0 = (1 if (al_truthy(z0_a) and al_truthy(z0_b)) else 0)
                wr1 = ((al_at(ov, 9) >> 32) & 31)
                wr2 = ((al_at(sv, 9) >> 32) & 31)
                nwr = (wr1 if al_num_eq(wr1, wr2) else (wr2 if al_truthy(z0_a) else (wr1 if al_truthy(z0_b) else 31)))
                nz11 = (
                    1
                    if ((not al_num_eq((al_at(ov, 9) & 137438953472), 0)) and
                        (not al_num_eq((al_at(sv, 9) & 137438953472), 0)))
                    else 0
                )
                okw1 = ((al_at(ov, 9) >> 38) & 31)
                okw2 = ((al_at(sv, 9) >> 38) & 31)
                nsp = (xav_a64_spm_pack(nsp0, nz0, nwr, nz11, (okw1 if al_num_eq(okw1, okw2) else 31)) | ((al_at(ov, 9) & al_at(sv, 9)) & 26388279066624))
                ntc0 = xav_a64_tcm_join(ov, sv)
                ntc = xav_a64_sa_tc_join(al_at(ov, 11), al_at(sv, 11))
                nsps = xav_a64_sa_stk_join(al_at(ov, 12), al_at(sv, 12))
                nsu = (al_at(ov, 13) | al_at(sv, 13))
                nsr = (al_at(ov, 14) if al_num_eq(al_at(ov, 14), al_at(sv, 14)) else 1)
                nso = (
                    None
                    if ((al_at(ov, 15) is None) and
                        (al_at(sv, 15) is None) and
                        al_num_eq(al_at(ov, 16), -281474976710657) and
                        al_num_eq(al_at(sv, 16), -281474976710657))
                    else xav_a64_sa_merge_x1d(
                        xav_a64_spoff_join(al_at(ov, 15), al_at(sv, 15)),
                        al_at(ov, 15),
                        al_at(sv, 15),
                        ov,
                        sv
                    )
                )
                nxk = (al_at(ov, 16) if al_num_eq(al_at(ov, 16), al_at(sv, 16)) else -281474976710657)
                if (al_num_eq(n0, al_at(ov, 0)) and
                    al_num_eq(n1, al_at(ov, 1)) and
                    al_num_eq(n2, al_at(ov, 2)) and
                    al_num_eq(n3, al_at(ov, 3)) and
                    al_num_eq(n4, al_at(ov, 4)) and
                    al_num_eq(n5, al_at(ov, 5)) and
                    al_num_eq(nf0, al_at(ov, 6)) and
                    al_num_eq(nf1, al_at(ov, 7)) and
                    al_num_eq(nfh, al_at(ov, 8)) and
                    al_num_eq(nsp, al_at(ov, 9)) and
                    al_num_eq(ntc0, al_at(ov, 10)) and
                    al_num_eq(nsu, al_at(ov, 13)) and
                    al_num_eq(nsr, al_at(ov, 14)) and
                    al_num_eq(nxk, al_at(ov, 16)) and
                    al_truthy(xav_a64_sa_tc_eq_p(ntc, al_at(ov, 11))) and
                    al_truthy(xav_a64_sa_stk_eq_p(nsps, al_at(ov, 12))) and
                    al_truthy(xav_a64_sa_stk_eq_p(nso, al_at(ov, 15)))):
                    return xav_a64_sa_push_q(tail(succs), sv, in_m, inq)
                else:
                    return xav_a64_sa_push_q(tail(succs), sv, map_put(in_m, sb, [n0, n1, n2, n3, n4, n5, nf0, nf1, nfh, nsp, ntc0, ntc, nsps, nsu, nsr, nso, nxk]), xav_a64_sa_ins_blk(sb, inq))

# Clear provenance of register `r` (and optional frame slot `off` when `< 0`; record `okw = r` in `sv[9]` when `rec-ok`).
# local
def xav_a64_sa_st_clear_reg(sv: list[Any], r: int, off: int, rec_ok: bool) -> list[Any]:
    q0, q1, q2, q3, q4, q5 = xav_a64_p_set(
    r,
    0,
    al_at(sv, 0),
    al_at(sv, 1),
    al_at(sv, 2),
    al_at(sv, 3),
    al_at(sv, 4),
    al_at(sv, 5)
)
    s9 = al_at(sv, 9)
    s9b = (
        (xav_a64_spm_pack(s9, (0 if al_num_eq((s9 & 2147483648), 0) else 1), ((s9 >> 32) & 31), (0 if al_num_eq((s9 & 137438953472), 0) else 1), r) | (s9 & 8796093022208))
        if al_truthy(rec_ok)
        else s9
    )
    return [
        q0,
        q1,
        q2,
        q3,
        q4,
        q5,
        al_at(sv, 6),
        al_at(sv, 7),
        al_at(sv, 8),
        s9b,
        al_at(sv, 10),
        al_at(sv, 11),
        (xav_a64_sa_stk_put(al_at(sv, 12), off, 0) if (off < 0) else al_at(sv, 12)),
        al_at(sv, 13),
        al_at(sv, 14),
        al_at(sv, 15),
        al_at(sv, 16)
    ]

# On the fallthrough edge of a block `[s, e)` ending in `cbz 0 _` when `wr-reg` in `sv[9]` or `sp-off[200]` proves
# a register or spilled `x29` slot passed `rt_w1d_vec_writable`, clear its provenance.
# local
def xav_a64_sa_ft_refine(imap: list[Any], s: int, e: int, st_out: list[Any]) -> list[Any]:
    ins = al_at(imap, al_wrap((e - 1)))
    wr = ((al_at(st_out, 9) >> 32) & 31)
    so = al_at(st_out, 15)
    wsl = (so.get(200) if ((not (so is None)) and (200 in so)) else 0)
    if (al_eq(head(ins), sym("cbz")) and al_equal(xav_i1(ins), 0) and (wr < 29)):
        return xav_a64_sa_st_clear_reg(st_out, wr, 0, True)
    elif (al_eq(head(ins), sym("cbz")) and al_equal(xav_i1(ins), 0) and (wsl < 0)):
        return xav_a64_sa_st_clear_reg(st_out, 31, wsl, None)
    else:
        return st_out

# Clear generated static-label bit 10 (`1024`) on every register in `rm` (preserving parameter/FP/TC dependency bits
# 0..9) on summary state vector `sv`.
# local
def xav_a64_p_clr_gen_mask(rm: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int) -> tuple[int, int, int, int, int, int]:
    if al_num_eq(rm, 0):
        return (p0, p1, p2, p3, p4, p5)
    else:
        r = xav_a64_first_bit(rm, 0)
        v = (xav_a64_p_get(r, p0, p1, p2, p3, p4, p5) & 1023)
        q0, q1, q2, q3, q4, q5 = xav_a64_p_set(r, v, p0, p1, p2, p3, p4, p5)
        return xav_a64_p_clr_gen_mask((rm & al_wrap((rm - 1))), q0, q1, q2, q3, q4, q5)

# Clear bit 10 (`gen`) for every register in 30-bit mask `rm` and optional spilled `x29` slot `soff < 0` on `sv`.
# local
def xav_a64_sa_st_clear_mask(sv: list[Any], rm: int, soff: int) -> list[Any]:
    m = (rm & 1073741823)
    sp0 = al_at(sv, 12)
    sp1 = (
        map_put(sp0, soff, (sp0.get(soff) & 1023))
        if ((soff < 0) and (not (sp0 is None)) and (soff in sp0))
        else sp0
    )
    if (al_num_eq(m, 0) and al_eq(sp1, sp0)):
        return sv
    else:
        q0, q1, q2, q3, q4, q5 = xav_a64_p_clr_gen_mask(m, al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4), al_at(sv, 5))
        return [
            q0,
            q1,
            q2,
            q3,
            q4,
            q5,
            al_at(sv, 6),
            al_at(sv, 7),
            al_at(sv, 8),
            al_at(sv, 9),
            al_at(sv, 10),
            al_at(sv, 11),
            sp1,
            al_at(sv, 13),
            al_at(sv, 14),
            al_at(sv, 15),
            al_at(sv, 16)
        ]

# Summary-pass analog of `xav-a64-sa-disc-clear`: returns the register mask to clear on the `x0 == k-test` edge of
# `(cmp-r 0 rc) (bcond "eq"/"ne" _)` when the preceding `(bl tgt)` returns tainted `x1` only at `x0 == k-err != k-test`.
# local
def xav_a64_sa_disc_clear_sum(imap: list[Any], s: int, i0: int, sums: dict[Any, Any]) -> int:
    if (i0 < al_wrap((s + 2))):
        return 0
    else:
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        if (not al_eq(head(ins1), sym("cmp-r"))):
            return 0
        else:
            a = xav_i1(ins1)
            b = xav_i2(ins1)
            rc = (b if al_equal(a, 0) else (a if al_equal(b, 0) else -1))
            k_test = (xav_a64_sa_imm_before(imap, s, al_wrap((i0 - 1)), rc) if (rc >= 0) else -281474976710657)
            if (not al_truthy(xav_a64_k48_p(k_test))):
                return 0
            else:
                lim = (al_wrap((i0 - 18)) if (al_wrap((i0 - 18)) > s) else s)
                bi = xav_a64_sa_disc_find_bl(imap, al_wrap((i0 - 2)), lim)
                if (bi < 0):
                    return 0
                else:
                    tgt = xav_i1(al_at(imap, bi))
                    sv = (al_map_get_or(sums, tgt, None) if stringp(tgt) else None)
                    if (vecp(sv) and
                        (al_len(sv) >= 7) and
                        al_truthy(xav_a64_k48_p(al_at(sv, 6))) and
                        (not al_num_eq(al_at(sv, 6), k_test))):
                        rm, _so = xav_a64_sa_disc_fwd(imap, al_wrap((bi + 1)), al_wrap((i0 - 1)), 2, 0, 0)
                        return rm
                    else:
                        return 0

# Record `(tr & 7) != 1 && != 5` in `tcm[30..58]` on `sv` when `(and-bm t tr 0 2) (cmp-i t tk) (bcond "eq"/"ne" _)` proves
# `(tr & 7) == tk != 1 && != 5` on this edge.
# local
def xav_a64_sa_mark_nt5(sv: list[Any], imap: list[Any], s: int, i0: int, eq_edge: bool) -> list[Any]:
    if (not al_truthy(eq_edge)):
        return sv
    else:
        tr, tk = xav_a64_tag_test_info(imap, s, i0)
        if ((tr >= 0) and
            (tr < 29) and
            (tk >= 0) and
            (not al_num_eq((tk & 7), 5)) and
            (not al_num_eq((tk & 7), 1))):
            nt = xav_a64_tcm_set_nt5(al_at(sv, 10), tr, True)
            if al_num_eq(nt, al_at(sv, 10)):
                return sv
            else:
                return map_put(sv, 10, nt)
        else:
            return sv

# Return 1 if the edge `eq-edge` of `(bcond "eq"/"ne" _)` at `imap[i0]` proves `(x0 & 7) != 1` and `!= 5` via `(cmp-i 0 k)`
# or `(and-bm t 0 0 2) (cmp-i t k)`, else 0.
# local
def xav_a64_sa_edge_nt5_p(imap: list[Any], s: int, i0: int, eq_edge: bool) -> bool:
    return (
        (
            (
                lambda p1:
                    al_or(
                        (
                            (
                                (
                                    (
                                        al_bool((not al_num_eq((xav_i2(p1) & 7), 5))) and
                                        al_bool((not al_num_eq((xav_i2(p1) & 7), 1)))
                                    )
                                    if al_truthy(fixnump(xav_i2(p1)))
                                    else None
                                )
                                if al_equal(xav_i1(p1), 0)
                                else None
                            )
                            if al_eq(head(p1), sym("cmp-i"))
                            else None
                        ),
                        lambda: (
                            lambda tr, tk:
                                (
                                    al_bool(al_num_eq(tr, 0)) and
                                    (
                                        al_bool((tk >= 0)) and
                                        (al_bool((not al_num_eq((tk & 7), 5))) and al_bool((not al_num_eq((tk & 7), 1))))
                                    )
                                )
                        )(*(xav_a64_tag_test_info(imap, s, i0)))
                    )
            )(al_at(imap, al_wrap((i0 - 1))))
            if (i0 >= al_wrap((s + 1)))
            else None
        )
        if al_truthy(eq_edge)
        else None
    )

# Full fail-closed 8-element top summary for GPR return mask `rm` (taints every return lane, FP, TC, may-t5, sinks & TC reads).
# local
def xav_a64_sa_top_sum(rm: int) -> list[Any]:
    return [
        (rm | (al_wrap((4294902015 << 8)) | (1099511627776 | 6597069766656))),
        1099511627775,
        1099511627775,
        1099511627775,
        1099511627775,
        (1048575 | (al_wrap((1023 << 20)) | al_wrap((65535 << 30)))),
        -281474976710657,
        8589934591
    ]

# Min-block-id worklist solver for `xav-a64-sa-eval-fn`: visits sequential diamond CFGs in 1 pass (never O(D^2) waves)
# and cold-path loops without sweep exhaustion, failing closed to full return + store-sink summary on fuel exhaustion.
# local
def xav_a64_sa_solve(inq: list[Any], in_m: dict[Any, Any], cfg: list[Any], fctx: list[Any], acc: list[Any], fuel: int) -> list[Any]:
    if (inq is None):
        return acc
    elif (fuel <= 0):
        return xav_a64_sa_top_sum(al_at(fctx, 4))
    else:
        b = head(inq)
        inq1 = tail(inq)
        imap = nth(0, cfg)
        bmap = nth(1, cfg)
        br = al_at(bmap, b)
        sv = in_m.get(b)
        st_out, acc1, dead = xav_a64_sa_blk_step(fctx, head(br), head(br), tail(br), al_at(sv, 0), al_at(sv, 1), al_at(sv, 2), al_at(sv, 3), al_at(sv, 4), al_at(sv, 5), al_at(sv, 6), al_at(sv, 7), al_at(sv, 8), al_at(sv, 9), al_at(sv, 10), al_at(sv, 11), al_at(sv, 12), al_at(sv, 13), al_at(sv, 14), al_at(sv, 15), al_at(sv, 16), acc)
        if al_truthy(dead):
            return xav_a64_sa_solve(inq1, in_m, cfg, fctx, acc1, al_wrap((fuel - 1)))
        else:
            last_ins = al_at(imap, al_wrap((tail(br) - 1)))
            lop = head(last_ins)
            is_bc = al_eq(lop, sym("bcond"))
            ft = al_wrap((b + 1))
            if (not (al_truthy(is_bc) or al_eq(lop, sym("cbz")) or al_eq(lop, sym("cbnz")))):
                m1, inq2 = xav_a64_sa_push_q(xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg)), st_out, in_m, inq1)
                return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1)))
            else:
                z0_dead = (
                    al_eq(lop, sym("cbnz")) and
                    (al_equal(xav_i1(last_ins), 0) and al_bool((not al_num_eq((al_at(st_out, 9) & 2147483648), 0))))
                )
                succs = (
                    [ft]
                    if (al_truthy(z0_dead) and (ft < nth(2, cfg)))
                    else xav_a64_x9_succs(imap, bmap, b, nth(2, cfg), nth(3, cfg), nth(4, cfg), nth(5, cfg))
                )
                bcc = (xav_i1(last_ins) if al_truthy(is_bc) else "")
                is_eq_ne = ((al_equal(bcc, "eq") or al_equal(bcc, "ne")) if al_truthy(is_bc) else None)
                has_gen = al_bool((not al_num_eq(((al_at(st_out, 0) | (al_at(st_out, 1) | (al_at(st_out, 2) | (al_at(st_out, 3) | (al_at(st_out, 4) | al_at(st_out, 5)))))) & 1126174883218432), 0)))
                dm0a = (
                    xav_a64_sa_disc_clear_sum(imap, head(br), al_wrap((tail(br) - 1)), al_at(fctx, 2))
                    if (al_truthy(is_eq_ne) and (not al_num_eq((al_at(st_out, 0) & 4194304), 0)))
                    else 0
                )
                so_out = al_at(st_out, 15)
                dm0 = (
                    (
                        lambda p1, dr:
                            (
                                (
                                    lambda rc:
                                        (
                                            lambda kt:
                                                (
                                                    (dm0a | so_out.get(392))
                                                    if (al_truthy(xav_a64_k48_p(kt)) and (not al_num_eq(kt, so_out.get(391))))
                                                    else dm0a
                                                )
                                        )((
                                                xav_a64_sa_imm_before(imap, head(br), al_wrap((tail(br) - 2)), rc)
                                                if al_truthy(fixnump(rc))
                                                else -281474976710657
                                            ))
                                )((xav_i2(p1) if al_equal(xav_i1(p1), dr) else xav_i1(p1)))
                                if (al_eq(head(p1), sym("cmp-r")) and (al_equal(xav_i1(p1), dr) or al_equal(xav_i2(p1), dr)))
                                else dm0a
                            )
                    )(al_at(imap, al_wrap((tail(br) - 2))), al_map_get_or(so_out, 393, 1))
                    if (al_truthy(is_eq_ne) and
                        al_truthy(has_gen) and
                        (not (so_out is None)) and
                        (391 in so_out) and
                        (392 in so_out) and
                        (al_wrap((tail(br) - 1)) >= al_wrap((head(br) + 2))))
                    else dm0a
                )
                d_off = (xav_a64_sa_find_x1_spill(imap, head(br), al_wrap((tail(br) - 2))) if (al_truthy(is_eq_ne) and (not al_num_eq((dm0a & 2), 0))) else ((
                    lambda tr, tk:
                        (
                            so_out.get(380)
                            if ((al_num_eq(tk, 5) or al_num_eq(tk, 1)) and
                                (al_wrap((tail(br) - 4)) >= head(br)) and
                                al_truthy((
                                    lambda p3:
                                        (
                                            (al_eq(head(p3), sym("stur-x")) or al_eq(head(p3), sym("str-x"))) and
                                            (
                                                al_equal(xav_i1(p3), tr) and
                                                (al_equal(xav_i2(p3), 29) and al_equal(xav_i3(p3), so_out.get(380)))
                                            )
                                        )
                                )(al_at(imap, al_wrap((tail(br) - 4))))))
                            else 0
                        )
                )(*(xav_a64_tag_test_info(imap, head(br), al_wrap((tail(br) - 1))))) if (al_truthy(is_eq_ne) and al_truthy(has_gen) and (not (so_out is None)) and (380 in so_out)) else 0))
                tcm_out = al_at(st_out, 10)
                dm = (
                    (
                        lambda tr, tk:
                            (
                                (
                                    lambda m1:
                                        (
                                            lambda m2:
                                                m2
                                        )((
                                                (
                                                    lambda p3:
                                                        (
                                                            (m1 | xav_bit(xav_i1(p3)))
                                                            if (al_eq(head(p3), sym("mov-rr")) and
                                                                al_equal(xav_i2(p3), tr) and
                                                                al_truthy(fixnump(xav_i1(p3))) and
                                                                al_truthy(xav_a64_tcm_nt5_p(tcm_out, xav_i1(p3))))
                                                            else m1
                                                        )
                                                )(al_at(imap, al_wrap((tail(br) - 4))))
                                                if (al_wrap((tail(br) - 4)) >= head(br))
                                                else m1
                                            ))
                                )(((dm0 | xav_bit(tr)) if al_truthy(xav_a64_tcm_nt5_p(tcm_out, tr)) else dm0))
                                if ((al_num_eq(tk, 5) or al_num_eq(tk, 1)) and (tr >= 0) and (tr < 29))
                                else dm0
                            )
                    )(*(xav_a64_tag_test_info(imap, head(br), al_wrap((tail(br) - 1)))))
                    if (al_truthy(is_eq_ne) and al_truthy(has_gen) and (not al_num_eq((tcm_out >> 30), 0)))
                    else dm0
                )
                is_ro = al_bool((not al_num_eq((al_at(fctx, 9) & 1), 0)))
                st_ft0 = (
                    lambda f0:
                        (
                            lambda f1:
                                (
                                    lambda f2a:
                                        (
                                            lambda f2b:
                                                (
                                                    lambda f2:
                                                        (
                                                            map_put(f2, 9, (al_at(f2, 9) | 2147483648))
                                                            if (al_eq(lop, sym("cbnz")) and
                                                                al_equal(xav_i1(last_ins), 0) and
                                                                al_num_eq((al_at(f2, 9) & 2147483648), 0))
                                                            else f2
                                                        )
                                                )((
                                                        xav_a64_sa_mark_nt5(f2b, imap, head(br), al_wrap((tail(br) - 1)), True)
                                                        if (al_truthy(is_bc) and al_truthy(has_gen) and al_equal(bcc, "ne"))
                                                        else f2b
                                                    ))
                                        )((
                                                xav_a64_sa_eq_small_clear(f2a, imap, head(br), al_wrap((tail(br) - 1)), True)
                                                if (al_truthy(is_bc) and al_truthy(has_gen) and al_equal(bcc, "ne"))
                                                else f2a
                                            ))
                                )((
                                        map_put(f1, 9, (al_at(f1, 9) | 8796093022208))
                                        if (al_truthy(is_bc) and
                                            al_equal(bcc, "ne") and
                                            (not al_num_eq((al_at(f1, 0) & 1024), 0)) and
                                            al_truthy(xav_a64_sa_edge_nt5_p(imap, head(br), al_wrap((tail(br) - 1)), True)))
                                        else f1
                                    ))
                        )((
                                xav_a64_sa_st_clear_mask(f0, dm, d_off)
                                if (((not al_num_eq(dm, 0)) or (d_off < 0)) and al_equal(bcc, "ne"))
                                else f0
                            ))
                )((xav_a64_sa_ft_refine(imap, head(br), tail(br), st_out) if al_eq(lop, sym("cbz")) else st_out))
                st_ft = (
                    xav_a64_sa_refine_ro_ubnd(st_ft0, imap, head(br), al_wrap((tail(br) - 1)), None)
                    if al_truthy(is_ro)
                    else st_ft0
                )
                st_tk0 = (xav_a64_sa_st_clear_mask(st_out, dm, d_off) if (((not al_num_eq(dm, 0)) or (d_off < 0)) and al_equal(bcc, "eq")) else (map_put(st_out, 9, (al_at(st_out, 9) | 2147483648)) if (al_eq(lop, sym("cbz")) and
                    al_equal(xav_i1(last_ins), 0) and
                    al_num_eq((al_at(st_out, 9) & 2147483648), 0)) else (xav_a64_sa_st_clear_reg(st_out, ((al_at(st_out, 9) >> 32) & 31), 0, True) if (al_eq(lop, sym("cbnz")) and
                    al_equal(xav_i1(last_ins), 0) and
                    (((al_at(st_out, 9) >> 32) & 31) < 29)) else (xav_a64_sa_st_clear_reg(st_out, 31, so_out.get(200), None) if (al_eq(lop, sym("cbnz")) and
                    al_equal(xav_i1(last_ins), 0) and
                    (not (so_out is None)) and
                    (200 in so_out) and
                    (so_out.get(200) < 0)) else st_out))))
                st_tk1 = (
                    map_put(st_tk0, 9, (al_at(st_tk0, 9) | 8796093022208))
                    if (al_truthy(is_bc) and
                        al_equal(bcc, "eq") and
                        (not al_num_eq((al_at(st_tk0, 0) & 1024), 0)) and
                        al_truthy(xav_a64_sa_edge_nt5_p(imap, head(br), al_wrap((tail(br) - 1)), True)))
                    else st_tk0
                )
                st_tk2 = (
                    xav_a64_sa_eq_small_clear(st_tk1, imap, head(br), al_wrap((tail(br) - 1)), True)
                    if (al_truthy(is_bc) and al_truthy(has_gen) and al_equal(bcc, "eq"))
                    else st_tk1
                )
                st_tk3 = (
                    xav_a64_sa_mark_nt5(st_tk2, imap, head(br), al_wrap((tail(br) - 1)), True)
                    if (al_truthy(is_bc) and al_truthy(has_gen) and al_equal(bcc, "eq"))
                    else st_tk2
                )
                st_tk = (
                    xav_a64_sa_refine_ro_ubnd(st_tk3, imap, head(br), al_wrap((tail(br) - 1)), True)
                    if al_truthy(is_ro)
                    else st_tk3
                )
                if (((not al_eq(st_ft, st_out)) or (not al_eq(st_tk, st_out))) and (ft < nth(2, cfg))):
                    m0, inq0 = xav_a64_sa_push_q([ft], st_ft, in_m, inq1)
                    other = (tail(succs) if (pairp(succs) and al_num_eq(head(succs), ft)) else ([head(succs)] if (pairp(succs) and pairp(tail(succs)) and al_num_eq(head(tail(succs)), ft)) else succs))
                    m1, inq2 = xav_a64_sa_push_q(other, st_tk, m0, inq0)
                    return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1)))
                else:
                    m1, inq2 = xav_a64_sa_push_q(succs, st_tk, in_m, inq1)
                    return xav_a64_sa_solve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1)))

# Evaluate 8-element summary `(vec gen gout0 gout1 fout0 fout1 meta err-k tc-rd)` of `cfg` in linear time; when multiple
# exact TC slots `512..568` are read without wildcard bit 32, prune slots proven never to reach any return/store/TC-out.
# local
def xav_a64_sa_eval_fn(cfg: list[Any], sums: dict[Any, Any], clo_gen: int, clo_stin: int, clo_astin: XaiIntIntMap, ret_m: int, has_fp: bool, xlens: XaiStrIntMap, fn_fl: int) -> list[Any]:
    if ((not pairp(cfg)) or (nth(2, cfg) <= 0)):
        return [0, 0, 0, 0, 0, 0, -281474976710658, 0]
    else:
        p0 = 4504149450301441
        p1 = 2147745824
        fp0 = (72075190519988480 if al_truthy(has_fp) else 0)
        fp1 = (17596482060544 if al_truthy(has_fp) else 0)
        fph = (4294901760 if al_truthy(has_fp) else 0)
        spm0 = xav_a64_spm_pack(536870912, 0, 31, 0, 31)
        fctx = [nth(0, cfg), nth(3, cfg), sums, clo_gen, ret_m, clo_stin, 0, clo_astin, xlens, fn_fl]
        acc0 = [0, 0, 0, 0, 0, 0, -281474976710658, 0]
        tcm0 = 576460751498117120
        res = (
            (
                lambda br:
                    (
                        lambda _st, acc1, _d:
                            acc1
                    )(*(xav_a64_sa_blk_step(fctx, head(br), head(br), tail(br), p0, p1, 0, 0, 0, 0, fp0, fp1, fph, spm0, tcm0, None, None, 0, 1, None, -281474976710657, acc0)))
            )(al_at(nth(1, cfg), 0))
            if al_num_eq(nth(2, cfg), 1)
            else (
                lambda st0:
                    xav_a64_sa_solve([0], map_put({}, 0, st0), cfg, fctx, acc0, al_wrap((256 + al_wrap((nth(2, cfg) * 48)))))
            )([p0, p1, 0, 0, 0, 0, fp0, fp1, fph, spm0, tcm0, None, None, 0, 1, None, -281474976710657])
        )
        tr0 = al_at(res, 7)
        tr8 = (tr0 & 255)
        thi = al_wrap((((tr0 >> 51) & 255) << 51))
        tr1 = (
            (
                (thi | ((tr0 & 8589934336) | 2199023255552))
                if (al_num_eq((al_at(res, 5) & 537395712), 0) and
                    al_num_eq(((al_at(res, 1) | (al_at(res, 2) | (al_at(res, 3) | al_at(res, 4)))) & 550293209600), 0))
                else (
                    lambda fctx2:
                        (
                            lambda acc2:
                                (
                                    lambda pr:
                                        (
                                            lambda u8:
                                                (
                                                    lambda s8:
                                                        (thi | (((tr0 & 8589934336) | (tr8 & u8)) | (2199023255552 | al_wrap(((tr8 & s8) << 33)))))
                                                )((al_at(pr, 5) & 255))
                                        )(xav_a64_sa_sum_used8(pr))
                                )((
                                        (
                                            lambda br:
                                                (
                                                    lambda _st, a1, _d:
                                                        a1
                                                )(*(xav_a64_sa_blk_step(fctx2, head(br), head(br), tail(br), 0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, None, None, 0, 1, None, -281474976710657, acc2)))
                                        )(al_at(nth(1, cfg), 0))
                                        if al_num_eq(nth(2, cfg), 1)
                                        else (
                                            lambda st2:
                                                xav_a64_sa_solve([0], map_put({}, 0, st2), cfg, fctx2, acc2, al_wrap((256 + al_wrap((nth(2, cfg) * 48)))))
                                        )([0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, None, None, 0, 1, None, -281474976710657])
                                    ))
                        )([0, 0, 0, 0, 0, 0, -281474976710658, 0])
                )([nth(0, cfg), nth(3, cfg), sums, clo_gen, ret_m, clo_stin, 1, clo_astin, xlens, fn_fl])
            )
            if (al_num_eq((tr0 & 4294967296), 0) and
                (not al_num_eq(tr8, 0)) and
                (not al_num_eq((tr8 & al_wrap((tr8 - 1))), 0)))
            else tr0
        )
        trh = ((tr0 >> 8) & 255)
        tr2 = (
            (
                (tr1 | 1125899906842624)
                if al_num_eq((al_at(res, 5) & 512), 0)
                else (
                    lambda fctx3:
                        (
                            lambda acc3:
                                (
                                    lambda prh:
                                        (lambda sh: (tr1 | (1125899906842624 | al_wrap(((trh & sh) << 42)))))((al_at(prh, 5) & 255))
                                )((
                                        (
                                            lambda br:
                                                (
                                                    lambda _st, a1, _d:
                                                        a1
                                                )(*(xav_a64_sa_blk_step(fctx3, head(br), head(br), tail(br), 0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, None, None, 0, 1, None, -281474976710657, acc3)))
                                        )(al_at(nth(1, cfg), 0))
                                        if al_num_eq(nth(2, cfg), 1)
                                        else (
                                            lambda st3:
                                                xav_a64_sa_solve([0], map_put({}, 0, st3), cfg, fctx3, acc3, al_wrap((256 + al_wrap((nth(2, cfg) * 48)))))
                                        )([0, 0, 0, 0, 0, 0, 0, 0, 0, spm0, 268435456, None, None, 0, 1, None, -281474976710657])
                                    ))
                        )([0, 0, 0, 0, 0, 0, -281474976710658, 0])
                )([nth(0, cfg), nth(3, cfg), sums, clo_gen, ret_m, clo_stin, 2, clo_astin, xlens, fn_fl])
            )
            if (al_num_eq((tr0 & 4294967296), 0) and (not al_num_eq(trh, 0)))
            else tr1
        )
        if al_num_eq(tr2, tr0):
            return res
        else:
            return map_put(res, 7, tr2)

# Pointwise union of two 8-element function summaries (preserves exact TC-sink bits 33..50 only when both sides agree).
# local
def xav_a64_sa_sum_or(a: list[Any], b: list[Any]) -> list[Any]:
    ta = al_at(a, 7)
    tb = al_at(b, 7)
    ha = ((ta >> 51) & 255)
    hb = ((tb >> 51) & 255)
    tlo = (((ta & 8589934591) | (tb & 8589934591)) | al_wrap(((ha if (ha > hb) else hb) << 51)))
    pa = al_bool((not al_num_eq((ta & 2199023255552), 0)))
    pb = al_bool((not al_num_eq((tb & 2199023255552), 0)))
    qa = al_bool((not al_num_eq((ta & 1125899906842624), 0)))
    qb = al_bool((not al_num_eq((tb & 1125899906842624), 0)))
    t7a = (
        (tlo | (2199023255552 | al_wrap(((((ta >> 33) & 255) | ((tb >> 33) & 255)) << 33))))
        if (al_truthy(pa) and al_truthy(pb) and al_num_eq((tlo & 4294967296), 0))
        else tlo
    )
    t7 = (
        (t7a | (1125899906842624 | al_wrap(((((ta >> 42) & 255) | ((tb >> 42) & 255)) << 42))))
        if (al_truthy(qa) and al_truthy(qb) and al_num_eq((tlo & 4294967296), 0))
        else t7a
    )
    return [
        (al_at(a, 0) | al_at(b, 0)),
        (al_at(a, 1) | al_at(b, 1)),
        (al_at(a, 2) | al_at(b, 2)),
        (al_at(a, 3) | al_at(b, 3)),
        (al_at(a, 4) | al_at(b, 4)),
        (al_at(a, 5) | al_at(b, 5)),
        xav_a64_sa_errk_join(al_at(a, 6), al_at(b, 6)),
        t7
    ]

# Fail-closed top-summary fill for every function in `order` when the module fixpoint exhausts its step fuel.
# local
def xav_a64_sa_fail_closed(order: list[Any], sums: dict[Any, Any]) -> tuple[dict[Any, Any], int, int, XaiIntIntMap]:
    top = xav_a64_sa_top_sum(255)
    return (xav_list_fold((lambda acc, nm: map_put(acc, nm, top)), sums, order), al_at(top, 0), 1023, map_put({}, -1, 1023))

# Amortized-O(1) callee-first FIFO worklist for module static-label summaries: runs in linear time on arbitrary DAG call
# chains (e.g. 2,000+ deep), converges cyclic and self-recursive call graphs, and fails closed on fuel exhaustion.
# local
def xav_a64_sa_wl(qf: list[Any], qb: list[Any], inq: XaiStrSet, cfgm: dict[Any, Any], callers: dict[Any, Any], sums: dict[Any, Any], clo_gen: int, clo_stin: int, clo_astin: XaiIntIntMap, mv_sets: list[Any], rmv_m: XaiStrIntMap, icall_ls: list[Any], fpfns: XaiStrSet, ataken: dict[Any, Any], order: list[Any], wmeta: list[Any], fuel: int) -> tuple[dict[Any, Any], int, int, XaiIntIntMap]:
    if ((qf is None) and (qb is None)):
        return (sums, clo_gen, clo_stin, clo_astin)
    elif (fuel <= 0):
        return xav_a64_sa_fail_closed(order, sums)
    elif (qf is None):
        return xav_a64_sa_wl(reverse(qb), None, inq, cfgm, callers, sums, clo_gen, clo_stin, clo_astin, mv_sets, rmv_m, icall_ls, fpfns, ataken, order, wmeta, fuel)
    else:
        nm = head(qf)
        qf1 = tail(qf)
        inq1 = map_del(inq, nm)
        cfg = al_map_get_or(cfgm, nm, None)
        if ((not pairp(cfg)) or (nth(2, cfg) <= 0)):
            return xav_a64_sa_wl(qf1, qb, inq1, cfgm, callers, sums, clo_gen, clo_stin, clo_astin, mv_sets, rmv_m, icall_ls, fpfns, ataken, order, wmeta, al_wrap((fuel - 1)))
        else:
            old = al_map_get_or(sums, nm, None)
            fn_fl = ((1 if (nm in al_at(wmeta, 1)) else 0) | (2 if (nm in al_at(wmeta, 2)) else 0))
            raw = xav_a64_sa_eval_fn(cfg, sums, clo_gen, clo_stin, clo_astin, xav_a64_sa_fn_ret_m(nm, mv_sets, rmv_m), al_bool((nm in fpfns)), al_at(wmeta, 0), fn_fl)
            nv = (raw if (old is None) else xav_a64_sa_sum_or(old, raw))
            if (((old is None) and al_truthy(xav_a64_sa_sum_zero_p(nv))) or
                ((not (old is None)) and al_truthy(xav_a64_sa_sum_eq_p(nv, old)))):
                return xav_a64_sa_wl(qf1, qb, inq1, cfgm, callers, sums, clo_gen, clo_stin, clo_astin, mv_sets, rmv_m, icall_ls, fpfns, ataken, order, wmeta, al_wrap((fuel - 1)))
            else:
                has_at = al_bool((al_len(ataken) > 0))
                cg1 = ((clo_gen | al_at(nv, 0)) if ((not al_truthy(has_at)) or (nm in ataken)) else clo_gen)
                st_m = (al_at(nv, 5) & 1023)
                cs1 = ((clo_stin | st_m) if (nm in ataken) else clo_stin)
                ca1 = (
                    (
                        lambda ar:
                            (
                                lambda ov:
                                    (lambda nv2: (clo_astin if al_num_eq(nv2, ov) else map_put(clo_astin, ar, nv2)))((ov | st_m))
                            )(al_map_get_or(clo_astin, ar, 0))
                    )(ataken.get(nm))
                    if ((nm in ataken) and (not al_num_eq(st_m, 0)))
                    else clo_astin
                )
                cs_wl = (
                    cons(nm, al_map_get_or(callers, nm, None))
                    if (nm in al_at(wmeta, 3))
                    else al_map_get_or(callers, nm, None)
                )
                qb1, inq2 = xav_a64_sa_wl_enq(cs_wl, al_at(wmeta, 4), qb, inq1)
                qb2, inq3 = (
    xav_a64_sa_wl_enq(icall_ls, al_at(wmeta, 4), qb1, inq2)
    if (((not al_num_eq(cg1, clo_gen)) or (not al_num_eq(cs1, clo_stin)) or (not al_eq(ca1, clo_astin))) and
        pairp(icall_ls))
    else (qb1, inq2)
)
                return xav_a64_sa_wl(qf1, qb2, inq3, cfgm, callers, map_put(sums, nm, nv), cg1, cs1, ca1, mv_sets, rmv_m, icall_ls, fpfns, ataken, order, wmeta, al_wrap((fuel - 1)))

# Collect `(values adr-fns icall-set fp-set ataken ext-clo t5-preds (vec ro-set selfrec wr-set))` across `cfgs`.
# local
def xav_a64_sa_collect(cfgs: list[Any], cfgm: dict[Any, Any], adr_fns: list[Any], icalls: XaiStrSet, fpfns: XaiStrSet, ataken: dict[Any, Any], ext_clo: bool, t5p: XaiStrIntMap, ro_set: XaiStrSet, selfrec: XaiStrSet, wr_set: XaiStrSet) -> tuple[list[Any], XaiStrSet, XaiStrSet, dict[Any, Any], bool, XaiStrIntMap, list[Any]]:
    if (cfgs is None):
        return (adr_fns, icalls, fpfns, ataken, ext_clo, t5p, [ro_set, selfrec, wr_set])
    else:
        c = head(cfgs)
        cfg = tail(c)
        if (not pairp(cfg)):
            return xav_a64_sa_collect(tail(cfgs), cfgm, adr_fns, icalls, fpfns, ataken, ext_clo, t5p, ro_set, selfrec, wr_set)
        else:
            nm = head(c)
            tk = xav_a64_sa_t5_pred_kind(cfg)
            fl, at1, ex1 = xav_a64_sa_scan_fn(nth(0, cfg), 0, al_len(nth(0, cfg)), 0, nm, cfgm, ataken, ext_clo)
            return xav_a64_sa_collect(tail(cfgs), cfgm, (adr_fns if al_num_eq((fl & 1), 0) else cons(nm, adr_fns)), (icalls if al_num_eq((fl & 2), 0) else map_put(icalls, nm, True)), (fpfns if al_num_eq((fl & 4), 0) else map_put(fpfns, nm, True)), at1, ex1, (t5p if al_num_eq(tk, 0) else map_put(t5p, nm, tk)), (map_put(ro_set, nm, True) if al_num_eq((fl & 72), 72) else ro_set), (selfrec if al_num_eq((fl & 16), 0) else map_put(selfrec, nm, True)), (wr_set if al_num_eq((fl & 32), 0) else map_put(wr_set, nm, True)))

# Precompute once per module `(vec sums clo-gen icalls fpfns clo-stin clo-astin t5-preds ro-set has-tcout xstr-lens)`:
# per-function static-label generation, pass-through transfer, arity-scoped closure sinks, bounded literal lengths, and flags.
def xav_a64_build_sa_ret(cfgs: list[Any], cfgm: dict[Any, Any], mv_sets: list[Any], rmv_m: XaiStrIntMap, mir_fns: list[Any], lmod) -> list[Any]:
    adr_fns, icalls, fpfns0, ataken, ext_clo, t5p, sets3 = xav_a64_sa_collect(cfgs, cfgm, None, {}, {}, {}, None, {}, {}, {}, {})
    ro_set = al_at(sets3, 0)
    selfrec = al_at(sets3, 1)
    wr_set = al_at(sets3, 2)
    if ((adr_fns is None) and (not al_truthy(ext_clo))):
        return [{}, 0, icalls, fpfns0, 0, {}, t5p, ro_set, None, {}]
    else:
        order0, callers = xav_a64_cg_order_callers(cfgs, cfgm)
        xlens = xav_a64_build_xstr_lens(mir_fns, lmod, ro_set)
        icall_ls = map_keys(icalls)
        order, need = xav_a64_sa_prune_order(order0, adr_fns, callers, cfgm, icalls, icall_ls, ataken, ext_clo)
        wmeta = [xlens, ro_set, wr_set, selfrec, need]
        fp_seeds = (None if al_num_eq(al_len(fpfns0), 0) else append(map_keys(fpfns0), icall_ls))
        fpfns1 = xav_list_fold((lambda acc, nm: map_put(acc, nm, True)), fpfns0, fp_seeds)
        fpfns = (fpfns1 if (fp_seeds is None) else xav_a64_sa_fp_bfs(fp_seeds, None, callers, fpfns1))
        inq0 = xav_list_fold((lambda acc, nm: map_put(acc, nm, True)), {}, order)
        cg0 = (al_at(xav_a64_sa_top_sum(255), 0) if al_truthy(ext_clo) else 0)
        cs0 = (1023 if al_truthy(ext_clo) else 0)
        ca0 = (map_put({}, -1, 1023) if al_truthy(ext_clo) else {})
        sums, clo_gen, clo_stin, clo_astin = xav_a64_sa_wl(order, None, inq0, cfgm, callers, {}, cg0, cs0, ca0, mv_sets, rmv_m, icall_ls, fpfns, ataken, order, wmeta, al_wrap((256 + al_wrap((32 * xav_list_len(order))))))
        has_tco = (
            True
            if (not al_num_eq((clo_gen & 1099511627776), 0))
            else al_map_fold((lambda b, _k, v: (b if al_truthy(b) else al_bool((not al_num_eq((al_at(v, 0) & 1099511627776), 0))))), None, sums)
        )
        return [sums, clo_gen, icalls, fpfns, clo_stin, clo_astin, t5p, ro_set, has_tco, xlens]

# Packed 41-bit static-label taint returned by call `ins` (`bl` or `blr`) from state `st` and `ctx` in O(1): applies
# the precomputed module summary (`sums`/`clo-gen`) and runtime field-reader pass-through (`xav-a64-rt-sa-pass-mask`)
# to caller's tainted GPR, FP, and TC extra-argument inputs with zero per-call callee re-walks.
def xav_a64_call_sa_pack(ins: list[Any], st: list[Any], ctx: list[Any]) -> int:
    op = head(ins)
    sa_info = al_at(ctx, 9)
    sums = al_at(sa_info, 0)
    clo_gen = al_at(sa_info, 1)
    if al_eq(op, sym("blr")):
        return clo_gen
    else:
        tgt = xav_i1(ins)
        if (not stringp(tgt)):
            return clo_gen
        elif (al_equal(tgt, "rt_call_clo") or al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply")):
            return clo_gen
        elif al_truthy(xav_str_starts_with_p(tgt, "rt_")):
            pm = xav_a64_rt_sa_pass_mask(tgt)
            sa_all = ((al_at(st, 25) & 1073741823) | (al_at(st, 25) >> 30))
            if ((not al_num_eq(pm, 0)) and (not al_num_eq((sa_all & pm), 0))):
                return 1
            else:
                return 0
        else:
            sv = al_map_get_or(sums, tgt, None)
            fsa_cs = (al_at(st, 28) & 4294902015)
            fp_keep = (
                al_wrap((fsa_cs << 8))
                if ((not al_num_eq(fsa_cs, 0)) and (not (tgt in al_at(sa_info, 3))))
                else 0
            )
            if (sv is None):
                return fp_keep
            else:
                sa_raw = al_at(st, 25)
                t5_trap = al_bool(al_num_eq(al_map_get_or(al_at(sa_info, 6), tgt, 0), 2))
                sa_hi = (((sa_raw >> 30) & 1073741822) if al_truthy(t5_trap) else (sa_raw >> 30))
                sa8 = (((sa_raw & 1073741823) | sa_hi) & 255)
                fin = (0 if al_num_eq(fsa_cs, 0) else 256)
                tr_sv = (
                    (lambda tr7: ((tr7 & 8589934591) | al_wrap((((tr7 >> 51) & 255) << 51))))(al_at(sv, 7))
                    if (al_len(sv) >= 8)
                    else 8589934591
                )
                tcin = (512 if al_truthy(xav_a64_tcf_hits_rd_p(al_at(st, 24), tr_sv)) else 0)
                in10 = (sa8 | (fin | tcin))
                x1_gen_only = (
                    2199023255552
                    if ((not al_num_eq((al_at(sv, 0) & 2), 0)) and
                        al_num_eq((((al_at(sv, 1) >> 10) & 1023) & in10), 0))
                    else 0
                )
                x0_hi = (
                    8796093022208
                    if ((not al_num_eq((al_at(sv, 0) & 1), 0)) and
                        al_num_eq(((al_at(sv, 1) & 1023) & in10), 0) and
                        al_num_eq((al_at(sv, 0) & 2199023255552), 0))
                    else 0
                )
                x1_hi = (
                    4398046511104
                    if ((not al_num_eq(x1_gen_only, 0)) and al_num_eq((al_at(sv, 0) & 4398046511104), 0))
                    else 0
                )
                return (x0_hi | (x1_hi | (x1_gen_only | (fp_keep | (xav_a64_sa_eval_sum(sv, in10) & 1152914907537080319)))))

# Build an AArch64 R1-R4 GC-root abstract state vector (16 slots):
#   5: nfx (non-fixnum tagged mask), 12: cmp-fx-m (bitmask of GPRs proven fixnum on eq/cbz),
#   14: pfix (proven-fixnum mask: (w & 7) == 0), 15: orr-m (map rd -> bitmask of orr-r inputs for combined tag checks).
# local
def xav_a64_gc_mk(sp: int, fr: bool, fp: int, hn: int, rr: int, nfx: int, am: int, vn: int, sl: XaiIntIntMap, cs: XaiIntIntMap, cd: int, csl: XaiIntIntMap, cfxm: int, cinv: int, pfix: int, orrm: XaiIntIntMap) -> list[Any]:
    return [sp, fr, fp, hn, rr, nfx, am, vn, sl, cs, cd, csl, cfxm, cinv, pfix, orrm]

# True when AIR parameter fact list `fs` carries the verified `fix` fact.
# local
def xav_a64_gc_facts_fix_p(fs) -> bool:
    if (not pairp(fs)):
        return None
    elif al_equal(xav_air_id(head(fs)), "fix"):
        return True
    else:
        return xav_a64_gc_facts_fix_p(tail(fs))

# Compute `(values gpr-pfix extra-pfix)` bitmasks from verified AIR-L parameter list `ps` (`(name ty [facts])`):
# `gpr-pfix` bits `0..7` cover `x0..x7`, `extra-pfix` bit `k` covers TC extra-arg `k` at `[x28 + 512 + 8*k]`.
# local
def xav_a64_gc_air_pfix_loop(ps, g: int, gm: int, em: int) -> tuple[int, int]:
    if (not pairp(ps)):
        return (gm, em)
    else:
        p = head(ps)
        ty = (nth(1, p) if (pairp(p) and pairp(tail(p))) else None)
        is_fp = al_or(xav_t2_rep_fp_p(ty), lambda: xav_t2_rep_simd_p(ty))
        fs = (nth(2, p) if (pairp(p) and (xav_list_len(p) >= 3)) else None)
        is_val = al_equal(xav_air_id(ty), "val")
        is_fx = (xav_a64_gc_facts_fix_p(fs) if al_truthy(is_val) else None)
        if al_truthy(is_fp):
            return xav_a64_gc_air_pfix_loop(tail(ps), g, gm, em)
        else:
            ngm = ((gm | xav_bit(g)) if (al_truthy(is_fx) and (g < 8)) else gm)
            nem = ((em | xav_bit(al_wrap((g - 8)))) if (al_truthy(is_fx) and (g >= 8) and (g < 60)) else em)
            return xav_a64_gc_air_pfix_loop(tail(ps), al_wrap((g + 1)), ngm, nem)

# Collect MIR labels of sibling functions whose verified AIR-L calls carry `(facts fix)` (already checked by AIR verifier).
# local
def xav_a64_gc_scan_fixcalls_insts(insts, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(insts)):
        return acc
    else:
        it = head(insts)
        acc1 = (
            (
                lambda rhs:
                    (
                        lambda rop:
                            (
                                lambda callee:
                                    (
                                        map_put(acc, callee, True)
                                        if (stringp(callee) and al_truthy(xav_a64_gc_inst_has_fix_fact_p(tail(tail(tail(it))))))
                                        else acc
                                    )
                            )((
                                    xav_air_id(nth(1, nth(1, rhs)))
                                    if ((al_equal(rop, "call") or al_equal(rop, "call.u")) and
                                        pairp(tail(rhs)) and
                                        pairp(nth(1, rhs)) and
                                        al_equal(xav_air_id(head(nth(1, rhs))), "sym"))
                                    else None
                                ))
                    )((xav_air_id(head(rhs)) if pairp(rhs) else ""))
            )(nth(2, it))
            if (pairp(it) and al_equal(xav_air_id(head(it)), "=") and (xav_list_len(it) >= 4))
            else acc
        )
        return xav_a64_gc_scan_fixcalls_insts(tail(insts), acc1)

# True when trailing clauses of an AIR `(= ...)` form include `(facts ... fix ...)`.
# local
def xav_a64_gc_inst_has_fix_fact_p(clauses) -> bool:
    if (not pairp(clauses)):
        return None
    elif (pairp(head(clauses)) and
        al_equal(xav_air_id(head(head(clauses))), "facts") and
        al_truthy(xav_a64_gc_facts_fix_p(tail(head(clauses))))):
        return True
    else:
        return xav_a64_gc_inst_has_fix_fact_p(tail(clauses))

# Scan all blocks of AIR-L functions `afns` for verified `(facts fix)` direct call targets.
# local
def xav_a64_gc_scan_fixcalls_blks(blks, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(blks)):
        return acc
    else:
        b = head(blks)
        return xav_a64_gc_scan_fixcalls_blks(tail(blks), (
            xav_a64_gc_scan_fixcalls_insts(tail(tail(tail(b))), acc)
            if (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4))
            else acc
        ))

# Collect local SSA names in `afn` proven to be tagged fixnums (`(fix)` params, `h.const (i ...)`, `l.fix.word`, `(facts ... fix)`).
# local
def xav_a64_gc_fn_fix_vars_params(ps, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(ps)):
        return acc
    else:
        p = head(ps)
        nm = (xav_air_id(head(p)) if pairp(p) else None)
        fs = (nth(2, p) if (pairp(p) and (xav_list_len(p) >= 3)) else None)
        return xav_a64_gc_fn_fix_vars_params(tail(ps), (map_put(acc, nm, True) if (stringp(nm) and al_truthy(xav_a64_gc_facts_fix_p(fs))) else acc))

# Scan instructions of one block to add proven-fixnum SSA destinations into `acc` (consulting GFP `cand` for calls).
# local
def xav_a64_gc_fn_fix_vars_insts(insts, cand: XaiStrIntMap, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(insts)):
        return acc
    else:
        it = head(insts)
        acc1 = (
            (
                lambda dst:
                    (
                        lambda rhs:
                            (
                                lambda rop:
                                    (
                                        lambda cm:
                                            (
                                                (xav_a64_gc_mv_call_fix(dst, 0, cm, acc) if (cm > 0) else acc)
                                                if (pairp(dst) and pairp(head(dst)))
                                                else (
                                                    lambda dnm:
                                                        (
                                                            lambda is_fx:
                                                                (map_put(acc, dnm, True) if (stringp(dnm) and al_truthy(is_fx)) else acc)
                                                        )((
                                                                True
                                                                if (not al_num_eq((cm & 1), 0))
                                                                else (
                                                                    True
                                                                    if al_equal(rop, "l.fix.word")
                                                                    else (
                                                                        True
                                                                        if (al_equal(rop, "h.const") and
                                                                            pairp(tail(rhs)) and
                                                                            pairp(nth(1, rhs)) and
                                                                            al_equal(xav_air_id(head(nth(1, rhs))), "i"))
                                                                        else al_or(
                                                                            (
                                                                                (
                                                                                    (lambda sn: (stringp(sn) and al_bool((sn in acc))))(xav_air_id(nth(1, rhs)))
                                                                                    if pairp(tail(rhs))
                                                                                    else None
                                                                                )
                                                                                if (al_equal(rop, "h.refine") or al_equal(rop, "l.copy") or al_equal(rop, "h.copy"))
                                                                                else None
                                                                            ),
                                                                            lambda: xav_a64_gc_inst_has_fix_fact_p(tail(tail(tail(it))))
                                                                        )
                                                                    )
                                                                )
                                                            ))
                                                )((xav_air_id(head(dst)) if pairp(dst) else None))
                                            )
                                    )((
                                            al_map_get_or(cand, xav_air_id(nth(1, nth(1, rhs))), 0)
                                            if ((al_equal(rop, "call") or al_equal(rop, "call.u")) and
                                                pairp(tail(rhs)) and
                                                pairp(nth(1, rhs)) and
                                                al_equal(xav_air_id(head(nth(1, rhs))), "sym"))
                                            else 0
                                        ))
                            )((xav_air_id(head(rhs)) if pairp(rhs) else ""))
                    )(nth(2, it))
            )(nth(1, it))
            if (pairp(it) and al_equal(xav_air_id(head(it)), "=") and (xav_list_len(it) >= 3))
            else acc
        )
        return xav_a64_gc_fn_fix_vars_insts(tail(insts), cand, acc1)

# Scan all blocks of `afn` for proven-fixnum SSA names (entry/block params and instructions, one pass).
# local
def xav_a64_gc_fn_fix_vars_blks_raw(blks, cand: XaiStrIntMap, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(blks)):
        return acc
    else:
        b = head(blks)
        if (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4)):
            a1 = xav_a64_gc_fn_fix_vars_params(nth(2, b), acc)
            return xav_a64_gc_fn_fix_vars_blks_raw(tail(blks), cand, xav_a64_gc_fn_fix_vars_insts(tail(tail(tail(b))), cand, a1))
        else:
            return xav_a64_gc_fn_fix_vars_blks_raw(tail(blks), cand, acc)

# Iterate instruction + non-entry non-handler block-parameter fixnum closure to fixpoint (bounded by `rem` rounds).
# local
def xav_a64_gc_fn_fix_vars_fp(blks, cand: XaiStrIntMap, jmap: dict[Any, Any], bad: XaiStrSet, acc: XaiStrSet, rem: int) -> XaiStrSet:
    if (rem <= 0):
        return acc
    else:
        a1 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, acc)
        a2, _chg = xav_a64_gc_bparam_fix_sweep(blks, jmap, bad, a1, None)
        if al_num_eq(al_len(a2), al_len(acc)):
            return a2
        else:
            return xav_a64_gc_fn_fix_vars_fp(blks, cand, jmap, bad, a2, al_wrap((rem - 1)))

# Scan all blocks of `afn` for proven-fixnum SSA names, closing over copies, direct calls, and non-entry non-handler phis.
# local
def xav_a64_gc_fn_fix_vars_blks(blks, cand: XaiStrIntMap, acc: XaiStrSet) -> XaiStrSet:
    a1 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, acc)
    if (not al_truthy(xav_a64_gc_any_nonentry_bparams_p(blks, None))):
        a2 = xav_a64_gc_fn_fix_vars_blks_raw(blks, cand, a1)
        if al_num_eq(al_len(a2), al_len(a1)):
            return a2
        else:
            return xav_a64_gc_fn_fix_vars_fp(blks, cand, {}, {}, a2, 6)
    else:
        jmap, bad = xav_a64_gc_collect_bparam_cfg(blks, None, {}, {})
        return xav_a64_gc_fn_fix_vars_fp(blks, cand, jmap, bad, a1, 8)

# Return the last element of non-empty list `xs`, or nil.
# local
def xav_a64_gc_last_elem(xs) -> Any:
    if (not pairp(xs)):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xav_a64_gc_last_elem(tail(xs))

# Return `t` when every parameter/return type in AIR-L return-type list `rtys` is `"val"` (so return index == GPR `x0..x7`).
# local
def xav_a64_gc_all_val_rtys_p(rtys) -> bool:
    if (not pairp(rtys)):
        return True
    elif al_equal(xav_air_id(head(rtys)), "val"):
        return xav_a64_gc_all_val_rtys_p(tail(rtys))
    else:
        return None

# Compute 8-bit proven-fixnum bitmask (`x0..x7`) of `ret`/`ret.u` operands `args` given proven-fixnum SSA set `fvars`.
# local
def xav_a64_gc_ret_args_fix_mask(args, i: int, fvars: XaiStrSet, acc: int) -> int:
    if ((not pairp(args)) or (i >= 8)):
        return acc
    else:
        arg = head(args)
        is_fx = (
            True
            if (pairp(arg) and al_equal(xav_air_id(head(arg)), "i"))
            else (lambda vn: (stringp(vn) and al_bool((vn in fvars))))(xav_air_id(arg))
        )
        return xav_a64_gc_ret_args_fix_mask(tail(args), al_wrap((i + 1)), fvars, ((acc | xav_bit(i)) if al_truthy(is_fx) else acc))

# Intersect 8-bit proven-fixnum return bitmask (`x0..x7`) across every `ret`/`tailcall` terminator in `blks`.
# local
def xav_a64_gc_fn_rets_fix_mask(blks, fvars: XaiStrSet, cand: XaiStrIntMap, acc: int) -> int:
    if ((not pairp(blks)) or al_num_eq(acc, 0)):
        return acc
    else:
        b = head(blks)
        if (not (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4))):
            return xav_a64_gc_fn_rets_fix_mask(tail(blks), fvars, cand, acc)
        else:
            tm = xav_a64_gc_last_elem(tail(tail(tail(b))))
            top = (xav_air_id(head(tm)) if pairp(tm) else "")
            if (al_equal(top, "ret") or al_equal(top, "ret.u")):
                return xav_a64_gc_fn_rets_fix_mask(tail(blks), fvars, cand, (acc & xav_a64_gc_ret_args_fix_mask(tail(tm), 0, fvars, 0)))
            elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
                tc = (
                    xav_air_id(nth(1, nth(1, tm)))
                    if (pairp(tail(tm)) and pairp(nth(1, tm)) and al_equal(xav_air_id(head(nth(1, tm))), "sym"))
                    else ""
                )
                return xav_a64_gc_fn_rets_fix_mask(tail(blks), fvars, cand, (acc & al_map_get_or(cand, tc, 0)))
            elif (al_equal(top, "tailcall.rt") or al_equal(top, "tailcall.clo")):
                return 0
            else:
                return xav_a64_gc_fn_rets_fix_mask(tail(blks), fvars, cand, acc)

# True when block list `blks` contains at least one `(block ...)` form (excluding body-less `extern` declarations).
# local
def xav_a64_gc_has_blk_p(blks) -> bool:
    if (not pairp(blks)):
        return None
    elif (pairp(head(blks)) and
        al_equal(xav_air_id(head(head(blks))), "block") and
        (xav_list_len(head(blks)) >= 4)):
        return True
    else:
        return xav_a64_gc_has_blk_p(tail(blks))

# Collect all defined AIR-L functions (with >= 1 block) having `val` or all-`val` MV return signature mapped to `255` for GFP.
# local
def xav_a64_gc_air_fn_masks(afns, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (not pairp(afns)):
        return acc
    else:
        f = head(afns)
        fnm = (xav_air_id(nth(1, f)) if (pairp(f) and (xav_list_len(f) >= 6)) else None)
        rtys = (nth(4, f) if (pairp(f) and (xav_list_len(f) >= 6)) else None)
        ok = (
            xav_a64_gc_has_blk_p(tail(tail(tail(tail(f)))))
            if al_truthy((
                True
                if al_equal(xav_air_id(rtys), "val")
                else (xav_a64_gc_all_val_rtys_p(rtys) if pairp(rtys) else None)
            ))
            else None
        )
        return xav_a64_gc_air_fn_masks(tail(afns), (map_put(acc, fnm, 255) if (stringp(fnm) and al_truthy(ok)) else acc))

# Insert target block names from `(bname . args)` pairs `refs` into `hset`.
# local
def xav_a64_gc_add_ref_names(refs: list[Any], hset: XaiStrSet) -> XaiStrSet:
    if (refs is None):
        return hset
    else:
        return xav_a64_gc_add_ref_names(tail(refs), map_put(hset, head(head(refs)), True))

# Record `(blk bname ...)` instruction operands in `insts` into `hset` so unwind/handler targets stay excluded.
# local
def xav_a64_gc_blk_opnds_set(insts, hset: XaiStrSet) -> XaiStrSet:
    if (not pairp(insts)):
        return hset
    else:
        it = head(insts)
        rhs = (
            nth(2, it)
            if (pairp(it) and al_equal(xav_air_id(head(it)), "=") and (xav_list_len(it) >= 3))
            else it
        )
        refs = (xav_air_collect_blk_opnds_loop(tail(rhs), None) if pairp(rhs) else None)
        return xav_a64_gc_blk_opnds_set(tail(insts), xav_a64_gc_add_ref_names(refs, hset))

# Append `(bname . args)` terminator edges `refs` into `jmap` (`bname -> list of arg-lists`).
# local
def xav_a64_gc_add_edges(refs: list[Any], jmap: dict[Any, Any]) -> dict[Any, Any]:
    if (refs is None):
        return jmap
    else:
        r = head(refs)
        bn = head(r)
        return xav_a64_gc_add_edges(tail(refs), map_put(jmap, bn, cons(tail(r), al_map_get_or(jmap, bn, None))))

# Extract outgoing `(bname . args)` edges from raw AIR-L terminator `tm` (`jump`, `br`, `switch`).
# local
def xav_a64_gc_bparam_term_edges(tm) -> list[Any]:
    if (not pairp(tm)):
        return None
    else:
        op = xav_air_id(head(tm))
        args = tail(tm)
        if (al_equal(op, "jump") and pairp(args)):
            if pairp(head(args)):
                ok, r, _e = xav_air_parse_blk_ref(head(args))
                if al_truthy(ok):
                    return [r]
                else:
                    return None
            else:
                bn = xav_air_id(head(args))
                if stringp(bn):
                    return [cons(bn, tail(args))]
                else:
                    return None
        elif (al_equal(op, "br") and al_num_eq(xav_list_len(args), 3)):
            ok1, r1, _e1 = xav_air_parse_blk_ref(nth(1, args))
            ok2, r2, _e2 = xav_air_parse_blk_ref(nth(2, args))
            return append(([r1] if al_truthy(ok1) else None), ([r2] if al_truthy(ok2) else None))
        elif (al_equal(op, "switch") and
            (xav_list_len(args) >= 3) and
            pairp(nth(2, args)) and
            al_equal(xav_air_id(head(nth(2, args))), "default") and
            pairp(tail(nth(2, args)))):
            ok_a, arefs, _ea = ((True, None, None) if (nth(1, args) is None) else xav_air_parse_sw_arms(nth(1, args), None))
            ok_d, dref, _ed = xav_air_parse_blk_ref(nth(1, nth(2, args)))
            return append(([dref] if al_truthy(ok_d) else None), (arefs if al_truthy(ok_a) else None))
        else:
            return None

# Collect `(values jmap bad-blks)` across `blks`: incoming `jump`/`br`/`switch` edge-arg lists plus entry/handler set.
# local
def xav_a64_gc_collect_bparam_cfg(blks, seen_entry: bool, jmap: dict[Any, Any], bad: XaiStrSet) -> tuple[dict[Any, Any], XaiStrSet]:
    if (not pairp(blks)):
        return (jmap, bad)
    else:
        b = head(blks)
        if (not (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4))):
            return xav_a64_gc_collect_bparam_cfg(tail(blks), seen_entry, jmap, bad)
        else:
            bn = xav_air_id(nth(1, b))
            body = tail(tail(tail(b)))
            tm = xav_a64_gc_last_elem(body)
            j1 = xav_a64_gc_add_edges(xav_a64_gc_bparam_term_edges(tm), jmap)
            __th_1 = (
                map_put(bad, bn, True)
                if (stringp(bn) and ((not al_truthy(seen_entry)) or al_truthy(xav_a64_gc_blk_handler_p(b))))
                else bad
            )
            __th_2 = xav_a64_gc_blk_opnds_set(body, __th_1)
            return xav_a64_gc_collect_bparam_cfg(tail(blks), True, j1, __th_2)

# True when every incoming edge in `edges` supplies a proven-fixnum operand (`(i ...)` or in `fvars`) at slot `idx`.
# local
def xav_a64_gc_edges_all_fix_p(edges, idx: int, fvars: XaiStrSet) -> bool:
    if (not pairp(edges)):
        return True
    else:
        args = head(edges)
        if (pairp(args) and (xav_list_len(args) > idx)):
            arg = nth(idx, args)
            ok = (
                True
                if (pairp(arg) and al_equal(xav_air_id(head(arg)), "i"))
                else (lambda vn: (stringp(vn) and al_bool((vn in fvars))))(xav_air_id(arg))
            )
            if al_truthy(ok):
                return xav_a64_gc_edges_all_fix_p(tail(edges), idx, fvars)
            else:
                return None
        else:
            return None

# Add `val` block parameters of `ps` whose incoming edges in `edges` all pass proven-fixnum values into `fvars`.
# local
def xav_a64_gc_bparam_fix_ps(ps, idx: int, edges, fvars: XaiStrSet, chg: bool) -> tuple[XaiStrSet, bool]:
    if (not pairp(ps)):
        return (fvars, chg)
    else:
        p = head(ps)
        nm = (xav_air_id(head(p)) if pairp(p) else None)
        ty = (xav_air_id(nth(1, p)) if (pairp(p) and pairp(tail(p))) else None)
        add = (
            (
                (xav_a64_gc_edges_all_fix_p(edges, idx, fvars) if (not (nm in fvars)) else None)
                if al_equal(ty, "val")
                else None
            )
            if stringp(nm)
            else None
        )
        return xav_a64_gc_bparam_fix_ps(tail(ps), al_wrap((idx + 1)), edges, (map_put(fvars, nm, True) if al_truthy(add) else fvars), (chg if al_truthy(chg) else add))

# True when AIR-L block `b` carries a `(attrs ... handler ...)` or `(attrs ... (handler ...) ...)` clause.
# local
def xav_a64_gc_blk_handler_p(b) -> bool:
    body = (tail(tail(tail(b))) if (pairp(b) and (xav_list_len(b) >= 4)) else None)
    return (
        (
            (
                xav_a64_gc_attrs_has_p(tail(head(body)), "handler")
                if al_equal(xav_air_id(head(head(body))), "attrs")
                else None
            )
            if pairp(head(body))
            else None
        )
        if pairp(body)
        else None
    )

# True when attribute list `xs` contains `want` as an atom or headed clause `(want ...)`.
# local
def xav_a64_gc_attrs_has_p(xs, want: str) -> bool:
    if (not pairp(xs)):
        return None
    elif (al_equal(xav_air_id(head(xs)), want) or
        (pairp(head(xs)) and al_equal(xav_air_id(head(head(xs))), want))):
        return True
    else:
        return xav_a64_gc_attrs_has_p(tail(xs), want)

# One monotone sweep promoting parameterized non-entry non-handler block params in `blks` whose edges are all fixnum.
# local
def xav_a64_gc_bparam_fix_sweep(blks, jmap: dict[Any, Any], bad: XaiStrSet, fvars: XaiStrSet, chg: bool) -> tuple[XaiStrSet, bool]:
    if (not pairp(blks)):
        return (fvars, chg)
    else:
        b = head(blks)
        if (pairp(b) and
            al_equal(xav_air_id(head(b)), "block") and
            (xav_list_len(b) >= 4) and
            pairp(nth(2, b))):
            bn = xav_air_id(nth(1, b))
            edges = (al_map_get_or(jmap, bn, None) if (stringp(bn) and (not (bn in bad))) else None)
            if pairp(edges):
                fv1, c1 = xav_a64_gc_bparam_fix_ps(nth(2, b), 0, edges, fvars, chg)
                return xav_a64_gc_bparam_fix_sweep(tail(blks), jmap, bad, fv1, c1)
            else:
                return xav_a64_gc_bparam_fix_sweep(tail(blks), jmap, bad, fvars, chg)
        else:
            return xav_a64_gc_bparam_fix_sweep(tail(blks), jmap, bad, fvars, chg)

# True when any non-entry block in `blks` declares at least one block parameter.
# local
def xav_a64_gc_any_nonentry_bparams_p(blks, seen_entry: bool) -> bool:
    if (not pairp(blks)):
        return None
    elif (pairp(head(blks)) and
        al_equal(xav_air_id(head(head(blks))), "block") and
        (xav_list_len(head(blks)) >= 4)):
        if (al_truthy(seen_entry) and pairp(nth(2, head(blks)))):
            return True
        else:
            return xav_a64_gc_any_nonentry_bparams_p(tail(blks), True)
    else:
        return xav_a64_gc_any_nonentry_bparams_p(tail(blks), seen_entry)

# One greatest-fixpoint pruning pass over `afns`, narrowing each function's 8-bit `x0..x7` fixnum return mask.
# local
def xav_a64_gc_gfp_fixret_pass(afns, cand: XaiStrIntMap, acc: XaiStrIntMap, chg: bool) -> tuple[XaiStrIntMap, bool]:
    if (not pairp(afns)):
        return (acc, chg)
    else:
        f = head(afns)
        if (pairp(f) and (xav_list_len(f) >= 5)):
            fnm = xav_air_id(nth(1, f))
            old = (al_map_get_or(cand, fnm, 0) if stringp(fnm) else 0)
            if (old > 0):
                blks = tail(tail(tail(tail(f))))
                fvars = xav_a64_gc_fn_fix_vars_blks(blks, cand, xav_a64_gc_fn_fix_vars_params(nth(2, f), {}))
                nm = (old & xav_a64_gc_fn_rets_fix_mask(blks, fvars, cand, old))
                return xav_a64_gc_gfp_fixret_pass(tail(afns), cand, (map_put(acc, fnm, nm) if (nm > 0) else acc), (chg if al_truthy(chg) else al_bool((not al_num_eq(nm, old)))))
            else:
                return xav_a64_gc_gfp_fixret_pass(tail(afns), cand, acc, chg)
        else:
            return xav_a64_gc_gfp_fixret_pass(tail(afns), cand, acc, chg)

# Iterate greatest-fixpoint pruning to convergence (closing mutual tailcall cycles across single & multi-value returns).
# local
def xav_a64_gc_gfp_fixret_loop(afns, cand: XaiStrIntMap, rem: int) -> XaiStrIntMap:
    if ((rem <= 0) or al_num_eq(al_len(cand), 0)):
        if (rem <= 0):
            return {}
        else:
            return cand
    else:
        nxt, chg = xav_a64_gc_gfp_fixret_pass(afns, cand, {}, None)
        if (not al_truthy(chg)):
            return nxt
        else:
            return xav_a64_gc_gfp_fixret_loop(afns, nxt, al_wrap((rem - 1)))

# Merge verified `(facts fix)` direct call targets (bit 0 = `x0`) into 8-bit fixnum return mask map `acc`.
# local
def xav_a64_gc_merge_fixcalls(ks: list[Any], acc: XaiStrIntMap) -> XaiStrIntMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xav_a64_gc_merge_fixcalls(tail(ks), map_put(acc, k, (al_map_get_or(acc, k, 0) | 1)))

# Collect verified `(facts fix)` direct call targets across `afns`.
# local
def xav_a64_gc_scan_fixcalls_fns(afns, acc: XaiStrSet) -> XaiStrSet:
    if (not pairp(afns)):
        return acc
    else:
        f = head(afns)
        return xav_a64_gc_scan_fixcalls_fns(tail(afns), (
            xav_a64_gc_scan_fixcalls_blks(tail(tail(tail(tail(f)))), acc)
            if (pairp(f) and (xav_list_len(f) >= 5))
            else acc
        ))

# Map verified AIR-L 8-bit fixnum-return masks in `air-fix` onto MIR labels of `fents`.
# local
def xav_a64_gc_map_fixret_mir(fents: list[Any], air_fix: XaiStrIntMap, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (fents is None):
        return acc
    else:
        fe = head(fents)
        mnm = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else None)
        ev = (nth(6, fe) if (pairp(fe) and (xav_list_len(fe) >= 7)) else None)
        anm = (xav_t2_find_air_fn_tag(ev) if (pairp(ev) and al_eq(head(ev), sym("ev"))) else None)
        m = (air_fix.get(anm) if (stringp(anm) and (anm in air_fix)) else (air_fix.get(mnm) if (stringp(mnm) and (mnm in air_fix)) else 0))
        return xav_a64_gc_map_fixret_mir(tail(fents), air_fix, (map_put(acc, mnm, m) if ((m > 0) and stringp(mnm)) else acc))

# Compute pure GFP `air-fn-name -> 8-bit x0..x7 fixnum return mask` over all return paths of verified AIR-L `lmod`.
def xav_a64_gc_air_gfp_fixret(lmod) -> XaiStrIntMap:
    if (not pairp(lmod)):
        return {}
    else:
        afns = xav_t2_lmod_funcs(lmod)
        c0 = xav_a64_gc_air_fn_masks(afns, {})
        return xav_a64_gc_gfp_fixret_loop(afns, c0, al_wrap((al_wrap((al_len(c0) * 8)) + 4)))

# Build map `mir-name -> 8-bit x0..x7 fixnum return mask` over `mir-fns` from verified AIR-L module `lmod`.
# local
def xav_a64_gc_local_fixret(mir_fns: list[Any], lmod) -> XaiStrIntMap:
    if (not pairp(lmod)):
        return {}
    else:
        afns = xav_t2_lmod_funcs(lmod)
        gfp = xav_a64_gc_air_gfp_fixret(lmod)
        af = xav_a64_gc_merge_fixcalls(map_keys(xav_a64_gc_scan_fixcalls_fns(afns, {})), gfp)
        if al_num_eq(al_len(af), 0):
            return {}
        else:
            return xav_a64_gc_map_fixret_mir(mir_fns, af, {})

# Compute `(values gpr-pfix extra-pfix)` for `fent` from verified AIR-L module `lmod` (`0, 0` without AIR-L).
# local
def xav_a64_gc_entry_pfix(fent: list[Any], lmod) -> tuple[int, int]:
    if (not pairp(lmod)):
        return (0, 0)
    else:
        ev = (nth(6, fent) if (xav_list_len(fent) >= 7) else None)
        anm = (xav_t2_find_air_fn_tag(ev) if (pairp(ev) and al_eq(head(ev), sym("ev"))) else None)
        afn = (xav_t2_find_air_fn(lmod, anm) if stringp(anm) else (xav_t2_find_air_fn(lmod, nth(0, fent)) if stringp(nth(0, fent)) else None))
        if (pairp(afn) and (xav_list_len(afn) >= 3)):
            return xav_a64_gc_air_pfix_loop(nth(2, afn), 0, 0, 0)
        else:
            return (0, 0)

# Initial entry state: x0..x7 (params), x9 (env, nfx), x19..x22 (caller GC roots) are tagged; all other GPRs raw.
# `cinv` encodes tag-test provenance: `-2` none, `-1` NZCV flags (`tst-bm`/`cmp-i 0`), `0..30` GPR holding `(rn & 7)`.
# `epfix` carries verified AIR-L `(fix)` parameter facts for `x0..x7`; `expfix` is stored in `orrm` key `128`.
# local
def xav_a64_gc_entry_st(epfix: int, expfix: int) -> list[Any]:
    return xav_a64_gc_mk(0, None, 0, -1, 2139618560, xav_bit(9), xav_bit(27), 0, {}, {}, 0, {}, 0, -2, epfix, ({} if al_num_eq(expfix, 0) else map_put({}, 128, expfix)))

# True when GPR `r` (0..31) is proven fixnum (`(w & 7) == 0`) in `pfix` (`xzr` 31 is 0 = fixnum).
# local
def xav_a64_gc_reg_pfix_p(r: int, pfix: int) -> bool:
    return (
        al_bool(al_num_eq(r, 31)) or
        (al_bool((r >= 0)) and (al_bool((r < 31)) and al_bool((not al_num_eq((pfix & xav_bit(r)), 0)))))
    )

# True when GPR `r` (0..31) is tagged (GC-safe) in `r-raw` (`xzr` 31 is 0 = fixnum).
# local
def xav_a64_gc_reg_tag_p(r: int, rr: int) -> bool:
    return (
        al_bool(al_num_eq(r, 31)) or
        (al_bool((r >= 0)) and (al_bool((r < 31)) and al_bool(al_num_eq((rr & xav_bit(r)), 0))))
    )

# True when GPR `r` (0..31) is marked non-fixnum (`nil`/pointer) in `nfx`.
# local
def xav_a64_gc_reg_nfx_p(r: int, nfx: int) -> bool:
    return (al_bool((r >= 0)) and (al_bool((r < 31)) and al_bool((not al_num_eq((nfx & xav_bit(r)), 0)))))

# Set or clear bit `r` (0..30) in bitmask `m`.
# local
def xav_a64_gc_bset(m: int, r: int, on: bool) -> int:
    if ((r < 0) or (r >= 31)):
        return m
    elif al_truthy(on):
        return (m | xav_bit(r))
    else:
        return (m & (xav_bit(r) ^ -1))

# True when 64-bit constant `v` is GC-safe (fixnum `(v & 7) == 0`, `t` 3, or `nil` 7).
# local
def xav_a64_gc_const_tag_p(v: int) -> bool:
    tg = (v & 7)
    return (al_bool(al_num_eq(tg, 0)) or (al_bool(al_num_eq(v, 3)) or al_bool(al_num_eq(v, 7))))

# True when `(and-bm rd rn immr imms)` clears low 3 bits (`1 <= immr <= 61` and `imms < immr`, e.g. `-8` = 61/60).
# local
def xav_a64_gc_andbm_fix_p(immr: int, imms: int) -> bool:
    return (
        al_bool((immr >= 1)) and
        (al_bool((immr <= 61)) and (al_bool((imms >= 0)) and al_bool((imms < immr))))
    )

# True when `(ubfm rd rn immr imms)` is a `ubfiz`/`lsl` left-inserting by `64 - immr >= 3` bits (`1 <= immr <= 61`, `0 <= imms < immr`).
# local
def xav_a64_gc_ubfm_fix_p(immr: int, imms: int) -> bool:
    return (
        al_bool((immr >= 1)) and
        (al_bool((immr <= 61)) and (al_bool((imms >= 0)) and al_bool((imms < immr))))
    )

# True when `ins` is any AArch64 store instruction recognized by `xav-a64-store-span`.
# local
def xav_a64_gc_store_p(ins: list[Any]) -> bool:
    is_st, _b, _lo, _hi = xav_a64_store_span(ins)
    return is_st

# True when `tgt` is a local user function proven non-allocating or a strict-noalloc/trap runtime label.
# local
def xav_a64_gc_nogc_call_p(tgt, strict_noalloc: XaiStrSet, local_nogc: XaiStrSet) -> bool:
    return (
        al_or(
            xav_a64_trap_lbl_p(tgt),
            lambda: (al_bool((tgt in strict_noalloc)) or al_bool((tgt in local_nogc)))
        )
        if stringp(tgt)
        else None
    )

# Scan instructions `i..n-1` of one AArch64 function for GC-capable call targets: returns `(values gc-p callees)`.
# local
def xav_a64_gc_scan_nogc(imap: list[Any], i: int, n: int, known: XaiStrSet, sn: XaiStrSet, gc: bool, cs: list[Any]) -> tuple[bool, list[Any]]:
    if (al_truthy(gc) or (i >= n)):
        return (gc, cs)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if al_eq(op, sym("blr")):
            return (True, cs)
        elif al_eq(op, sym("bl")):
            tgt = xav_i1(ins)
            if (not stringp(tgt)):
                return (True, cs)
            elif (al_truthy(xav_a64_trap_lbl_p(tgt)) or (tgt in sn)):
                return xav_a64_gc_scan_nogc(imap, al_wrap((i + 1)), n, known, sn, gc, cs)
            elif (tgt in known):
                return xav_a64_gc_scan_nogc(imap, al_wrap((i + 1)), n, known, sn, gc, cons(tgt, cs))
            else:
                return (True, cs)
        elif (al_eq(op, sym("b")) and stringp(xav_i1(ins)) and (xav_i1(ins) in known)):
            return xav_a64_gc_scan_nogc(imap, al_wrap((i + 1)), n, known, sn, gc, cons(xav_i1(ins), cs))
        else:
            return xav_a64_gc_scan_nogc(imap, al_wrap((i + 1)), n, known, sn, gc, cs)

# Collect known function name set from AArch64 `mir-fns`.
# local
def xav_a64_gc_known_set(fents: list[Any], acc: XaiStrSet) -> XaiStrSet:
    if (fents is None):
        return acc
    else:
        fe = head(fents)
        return xav_a64_gc_known_set(tail(fents), (map_put(acc, nth(0, fe), True) if (pairp(fe) and stringp(nth(0, fe))) else acc))

# Record reverse call edge `callee -> caller` for each callee in `cs`.
# local
def xav_a64_gc_rev_add(cs: list[Any], caller: str, rev: dict[Any, Any]) -> dict[Any, Any]:
    if (cs is None):
        return rev
    else:
        return xav_a64_gc_rev_add(tail(cs), caller, map_put(rev, head(cs), cons(caller, al_map_get_or(rev, head(cs), None))))

# Seed GC-capable function worklist and reverse call graph over `mir-fns`.
# local
def xav_a64_gc_seed_nogc(fents: list[Any], cfgm: dict[Any, Any], known: XaiStrSet, sn: XaiStrSet, wl: list[Any], rev: dict[Any, Any]) -> tuple[list[Any], dict[Any, Any]]:
    if (fents is None):
        return (wl, rev)
    else:
        fe = head(fents)
        nm = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else "")
        if al_equal(nm, ""):
            return xav_a64_gc_seed_nogc(tail(fents), cfgm, known, sn, wl, rev)
        else:
            c = al_map_get_or(cfgm, nm, None)
            imap = (nth(0, c) if pairp(c) else vec(*(nth(4, fe))))
            gc, cs = xav_a64_gc_scan_nogc(imap, 0, al_len(imap), known, sn, None, None)
            return xav_a64_gc_seed_nogc(tail(fents), cfgm, known, sn, (cons(nm, wl) if al_truthy(gc) else wl), xav_a64_gc_rev_add(cs, nm, rev))

# Backward BFS closing GC-capable functions over `rev`.
# local
def xav_a64_gc_close(wl: list[Any], rev: dict[Any, Any], gcs: XaiStrSet) -> XaiStrSet:
    if (wl is None):
        return gcs
    elif (head(wl) in gcs):
        return xav_a64_gc_close(tail(wl), rev, gcs)
    else:
        return xav_a64_gc_close(append(al_map_get_or(rev, head(wl), None), tail(wl)), rev, map_put(gcs, head(wl), True))

# Compute complement of `gcs` over `known` (all proven local `nogc` sibling functions).
# local
def xav_a64_gc_comp(ks: list[Any], gcs: XaiStrSet, acc: XaiStrSet) -> XaiStrSet:
    if (ks is None):
        return acc
    else:
        return xav_a64_gc_comp(tail(ks), gcs, (acc if (head(ks) in gcs) else map_put(acc, head(ks), True)))

# Inter-procedural local `nogc` function set over `mir-fns`.
# local
def xav_a64_gc_local_nogc(fents: list[Any], cfgm: dict[Any, Any], sn: XaiStrSet) -> XaiStrSet:
    known = xav_a64_gc_known_set(fents, {})
    wl, rev = xav_a64_gc_seed_nogc(fents, cfgm, known, sn, None, {})
    return xav_a64_gc_comp(map_keys(known), xav_a64_gc_close(wl, rev, {}), {})

# Initialize uninitialized counted GC slots `[-8*(hn+1), -16]` to `0` (`uninit`) where not yet present in `sl`.
# local
def xav_a64_gc_init_slots(w: int, lo: int, sl: XaiIntIntMap) -> XaiIntIntMap:
    if (w < lo):
        return sl
    else:
        return xav_a64_gc_init_slots(al_wrap((w - 8)), lo, (sl if (w in sl) else map_put(sl, w, 0)))

# Set 8-byte slots covering `[lo, hi)` to kind `k` in `sl`.
# local
def xav_a64_gc_set_span(w: int, hi: int, k: int, sl: XaiIntIntMap) -> XaiIntIntMap:
    if (w >= hi):
        return sl
    else:
        return xav_a64_gc_set_span(al_wrap((w + 8)), hi, k, map_put(sl, w, k))

# Check whether every counted GC slot in `[-8*(hn+1), -16]` holds `1` (`tagged`), `3` (`pfix`), or `4` (`fixvec`), returning bad offset or `0`.
# local
def xav_a64_gc_bad_slot(w: int, lo: int, sl: XaiIntIntMap) -> int:
    if (w < lo):
        return 0
    elif al_truthy((
        lambda k:
            (
                al_bool((not al_num_eq(k, 1))) and
                (al_bool((not al_num_eq(k, 3))) and al_bool((not al_num_eq(k, 4))))
            )
    )(al_map_get_or(sl, w, 0))):
        return w
    else:
        return xav_a64_gc_bad_slot(al_wrap((w - 8)), lo, sl)

# Check R4 callee-saved root save rule for `x19..x22`: returns bad reg `19..22` or `-1`.
# local
def xav_a64_gc_bad_csroot(r: int, cd: int, csl: XaiIntIntMap, lo: int) -> int:
    if (r > 22):
        return -1
    elif al_num_eq((cd & xav_bit(al_wrap((r - 19)))), 0):
        return xav_a64_gc_bad_csroot(al_wrap((r + 1)), cd, csl, lo)
    else:
        w = al_map_get_or(csl, r, 0)
        if ((w <= -16) and (w >= lo) and al_num_eq((w & 7), 0)):
            return xav_a64_gc_bad_csroot(al_wrap((r + 1)), cd, csl, lo)
        else:
            return r

# Check R1 callee-saved GC root regs `x19..x22` are tagged (not raw): returns bad reg `19..22` or `-1`.
# local
def xav_a64_gc_bad_rootreg(r: int, rr: int) -> int:
    if (r > 22):
        return -1
    elif (not al_num_eq((rr & xav_bit(r)), 0)):
        return r
    else:
        return xav_a64_gc_bad_rootreg(al_wrap((r + 1)), rr)

# Merge two `slot-st` entries (`0`=uninit, `1`=tagged, `2`=raw, `3`=pfix, `4`=fixvec): raw > uninit > tagged > pfix/fixvec.
# local
def xav_a64_gc_slot_join(a: int, b: int) -> int:
    if (al_num_eq(a, 2) or al_num_eq(b, 2)):
        return 2
    elif (al_num_eq(a, 0) or al_num_eq(b, 0)):
        return 0
    elif (al_num_eq(a, 3) and al_num_eq(b, 3)):
        return 3
    elif (al_num_eq(a, 4) and al_num_eq(b, 4)):
        return 4
    else:
        return 1

# Merge two `slot-st` maps across all keys in `ks`.
# local
def xav_a64_gc_smap_join(ks: list[Any], a: XaiIntIntMap, b: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xav_a64_gc_smap_join(tail(ks), a, b, map_put(acc, k, xav_a64_gc_slot_join(al_map_get_or(a, k, 0), al_map_get_or(b, k, 0))))

# Intersect two exact-constant or `cs-slot` maps (keep only keys equal on both paths).
# local
def xav_a64_gc_imap_inter(ks: list[Any], a: XaiIntIntMap, b: XaiIntIntMap, acc: XaiIntIntMap) -> XaiIntIntMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xav_a64_gc_imap_inter(tail(ks), a, b, (map_put(acc, k, a.get(k)) if ((k in b) and al_num_eq(a.get(k), b.get(k))) else acc))

# Merge two AArch64 GC-root states at a CFG join.
# local
def xav_a64_gc_merge(a: list[Any], b: list[Any]) -> list[Any]:
    ha = al_at(a, 3)
    hb = al_at(b, 3)
    hn = (ha if al_num_eq(ha, hb) else ((ha if (ha < hb) else hb) if ((ha >= 0) and (hb >= 0)) else -1))
    sa = al_at(a, 8)
    sb = al_at(b, 8)
    s0 = xav_a64_gc_smap_join(map_keys(sa), sa, sb, {})
    sl = xav_a64_gc_smap_join(map_keys(sb), sa, sb, s0)
    return xav_a64_gc_mk(al_at(a, 0), (al_at(b, 1) if al_truthy(al_at(a, 1)) else None), al_at(a, 2), hn, (al_at(a, 4) | al_at(b, 4)), (al_at(a, 5) | al_at(b, 5)), (al_at(a, 6) & al_at(b, 6)), (al_at(a, 7) & al_at(b, 7)), sl, xav_a64_gc_imap_inter(map_keys(al_at(a, 9)), al_at(a, 9), al_at(b, 9), {}), (al_at(a, 10) | al_at(b, 10)), xav_a64_gc_imap_inter(map_keys(al_at(a, 11)), al_at(a, 11), al_at(b, 11), {}), (
        al_at(a, 12)
        if (al_num_eq(al_at(a, 12), al_at(b, 12)) and al_num_eq(al_at(a, 13), al_at(b, 13)))
        else 0
    ), (
        al_at(a, 13)
        if (al_num_eq(al_at(a, 12), al_at(b, 12)) and al_num_eq(al_at(a, 13), al_at(b, 13)))
        else -2
    ), (al_at(a, 14) & al_at(b, 14)), xav_a64_gc_om_inter(map_keys(al_at(a, 15)), al_at(a, 15), al_at(b, 15), {}))

# Equality test for two `xai-int-int-map` maps on `ks`.
# local
def xav_a64_gc_imap_eq_p(ks: list[Any], a: XaiIntIntMap, b: XaiIntIntMap) -> bool:
    if (ks is None):
        return True
    elif ((head(ks) in b) and al_num_eq(a.get(head(ks)), b.get(head(ks)))):
        return xav_a64_gc_imap_eq_p(tail(ks), a, b)
    else:
        return None

# Exact equality of two AArch64 GC-root abstract states.
# local
def xav_a64_gc_st_eq_p(a: list[Any], b: list[Any]) -> bool:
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
                                                                    (
                                                                        (
                                                                            (
                                                                                xav_a64_gc_imap_eq_p(map_keys(al_at(a, 15)), al_at(a, 15), al_at(b, 15))
                                                                                if al_num_eq(al_len(al_at(a, 15)), al_len(al_at(b, 15)))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xav_a64_gc_imap_eq_p(map_keys(al_at(a, 11)), al_at(a, 11), al_at(b, 11)))
                                                                            else None
                                                                        )
                                                                        if al_num_eq(al_len(al_at(a, 11)), al_len(al_at(b, 11)))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xav_a64_gc_imap_eq_p(map_keys(al_at(a, 9)), al_at(a, 9), al_at(b, 9)))
                                                                    else None
                                                                )
                                                                if al_num_eq(al_len(al_at(a, 9)), al_len(al_at(b, 9)))
                                                                else None
                                                            )
                                                            if al_truthy(xav_a64_gc_imap_eq_p(map_keys(al_at(a, 8)), al_at(a, 8), al_at(b, 8)))
                                                            else None
                                                        )
                                                        if al_num_eq(al_len(al_at(a, 8)), al_len(al_at(b, 8)))
                                                        else None
                                                    )
                                                    if al_num_eq(al_at(a, 14), al_at(b, 14))
                                                    else None
                                                )
                                                if al_num_eq(al_at(a, 13), al_at(b, 13))
                                                else None
                                            )
                                            if al_num_eq(al_at(a, 12), al_at(b, 12))
                                            else None
                                        )
                                        if al_num_eq(al_at(a, 10), al_at(b, 10))
                                        else None
                                    )
                                    if al_num_eq(al_at(a, 7), al_at(b, 7))
                                    else None
                                )
                                if al_num_eq(al_at(a, 6), al_at(b, 6))
                                else None
                            )
                            if al_num_eq(al_at(a, 5), al_at(b, 5))
                            else None
                        )
                        if al_num_eq(al_at(a, 4), al_at(b, 4))
                        else None
                    )
                    if al_num_eq(al_at(a, 3), al_at(b, 3))
                    else None
                )
                if al_num_eq(al_at(a, 2), al_at(b, 2))
                else None
            )
            if al_eq(al_at(a, 1), al_at(b, 1))
            else None
        )
        if al_num_eq(al_at(a, 0), al_at(b, 0))
        else None
    )

# Resolve stack base GPR `base` to `(values is-fp-rel x29-rel-off)` when `framed`, tracking `x29`, `sp`, and
# far-offset scratch `x17`/`x16` materialized by `sub-i`/`add-i` from `x29` (recorded in `orrm` key `base + 64`).
# local
def xav_a64_gc_fp_base(base: int, st: list[Any]) -> tuple[bool, int]:
    if (not al_truthy(al_at(st, 1))):
        return (None, 0)
    elif al_num_eq(base, 29):
        return (True, 0)
    elif al_num_eq(base, 31):
        return (True, al_wrap((al_at(st, 0) - al_at(st, 2))))
    elif ((base >= 0) and (base < 31) and (al_wrap((base + 64)) in al_at(st, 15))):
        return (True, (al_at(st, 15)).get(al_wrap((base + 64))))
    else:
        return (None, 0)

# Update `cs-slot` if an unmodified callee-saved root `rs` (`19..22`) is stored at `x29`-relative offset `w`.
# local
def xav_a64_gc_rec_csroot(rs: int, w: int, cd: int, csl: XaiIntIntMap) -> XaiIntIntMap:
    if ((rs >= 19) and
        (rs <= 22) and
        al_num_eq((cd & xav_bit(al_wrap((rs - 19)))), 0) and
        (not (rs in csl))):
        return map_put(csl, rs, w)
    else:
        return csl

# Invalidate any `cs-slot` entry whose saved offset overlaps `[lo, hi)`.
# local
def xav_a64_gc_inval_cs(ks: list[Any], csl: XaiIntIntMap, lo: int, hi: int) -> XaiIntIntMap:
    if (ks is None):
        return csl
    else:
        r = head(ks)
        w = csl.get(r)
        return xav_a64_gc_inval_cs(tail(ks), (map_del(csl, r) if ((w < hi) and (al_wrap((w + 8)) > lo)) else csl), lo, hi)

# Compute post-call `xav-a64-gc-mk` state after checking R1/R4 at a `bl`/`blr` instruction `ins`.
# local
def xav_a64_gc_step_call(ins: list[Any], st: list[Any], meta_ngc: int, sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap, fn_name: str, idx: int) -> tuple[bool, list[Any], str]:
    op = head(ins)
    tgt = (xav_i1(ins) if al_eq(op, sym("bl")) else None)
    is_gc = al_bool((not (al_eq(op, sym("bl")) and al_truthy(xav_a64_gc_nogc_call_p(tgt, sn, ln)))))
    fr = al_at(st, 1)
    hn = al_at(st, 3)
    rr = al_at(st, 4)
    sl = al_at(st, 8)
    cd = al_at(st, 10)
    csl = al_at(st, 11)
    need_hdr = (al_bool((meta_ngc > 0)) or al_bool((hn >= 0)))
    gc_lo = (al_wrap((-8 * al_wrap((hn + 1)))) if (hn > 0) else 0)
    sp_rel = al_wrap((al_at(st, 0) - al_at(st, 2)))
    bad_sl = (xav_a64_gc_bad_slot(-16, gc_lo, sl) if (al_truthy(is_gc) and (hn > 0)) else 0)
    bad_rr = (xav_a64_gc_bad_rootreg(19, rr) if al_truthy(is_gc) else -1)
    bad_cs = (xav_a64_gc_bad_csroot(19, cd, csl, gc_lo) if al_truthy(is_gc) else -1)
    tname = (tgt if stringp(tgt) else "<indirect>")
    if (al_truthy(is_gc) and al_truthy(need_hdr) and ((not al_truthy(fr)) or (hn < 0))):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: GC-capable call " + tname + " without counted frame header [x29-8]"))
    elif (al_truthy(is_gc) and (meta_ngc > 0) and (hn < meta_ngc)):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: GC frame header count N=" + str(hn) + " < required " + str(meta_ngc)))
    elif (al_truthy(is_gc) and (hn > 0) and (sp_rel > gc_lo)):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: GC slot count N=" + str(hn) + " exceeds allocated stack sp-fp=" + str(sp_rel)))
    elif (not al_num_eq(bad_sl, 0)):
        return (None, st, (fn_name + "@" + str(idx) + ": R1 violation: raw/uninit value live in GC-root slot [x29" + str(bad_sl) + "] at call " + tname))
    elif (bad_rr >= 0):
        return (None, st, (fn_name + "@" + str(idx) + ": R1 violation: raw unboxed value in callee-saved GC root reg x" + str(bad_rr) + " at call " + tname))
    elif (bad_cs >= 0):
        return (None, st, (fn_name + "@" + str(idx) + ": R4 violation: modified callee-saved GC root reg x" + str(bad_cs) + " not saved in counted GC slot at call " + tname))
    else:
        is_alloc = (stringp(tgt) and (al_equal(tgt, "rt_alloc") or al_equal(tgt, "rt_alloc_slow")))
        is_f64 = (xav_str_ends_with_p(tgt, "$f64") if stringp(tgt) else None)
        is_unbox = (xav_rt_i64_unbox_p(tgt) if stringp(tgt) else None)
        is_mv = (
            al_bool((not al_truthy(is_f64))) and
            (
                al_eq(op, sym("blr")) or
                (
                    al_bool((not stringp(tgt))) or
                    (
                        al_bool((not al_truthy(xav_str_starts_with_p(tgt, "rt_")))) or
                        (
                            al_equal(tgt, "rt_call_clo") or
                            (
                                al_equal(tgt, "rt_call_clo_vec") or
                                (al_equal(tgt, "rt_b_funcall") or al_equal(tgt, "rt_b_apply"))
                            )
                        )
                    )
                )
            )
        )
        rr0 = (((rr & (254 ^ -1)) | 261888) if al_truthy(is_mv) else (rr | 262142))
        rr1 = xav_a64_gc_bset(rr0, 0, (is_alloc if al_truthy(is_alloc) else (is_f64 if al_truthy(is_f64) else is_unbox)))
        nfx1 = (al_at(st, 5) & (262143 ^ -1))
        pfix0 = (al_at(st, 14) & (262143 ^ -1))
        fxv_ret = (al_equal(tgt, "rt_b_vec_ref") and al_bool(al_num_eq(al_map_get_or(al_at(st, 15), 600, 0), 1)))
        fmask = (
            ((1 if (al_truthy(fxv_ret) or al_truthy(xav_a64_gc_rt_fix_ret_p(tgt))) else 0) | (al_map_get_or(lf, tgt, 0) & 255))
            if stringp(tgt)
            else 0
        )
        pfix1 = (pfix0 | fmask)
        am1 = (
            ((xav_bit(27) | 1) if al_truthy(is_alloc) else xav_bit(27))
            if al_truthy(is_gc)
            else (al_at(st, 6) & (262143 ^ -1))
        )
        mvp = (fmask & 254)
        om0 = xav_a64_gc_om_call_keep(map_keys(al_at(st, 15)), al_at(st, 15), {})
        om1 = (map_put(om0, 129, mvp) if (mvp > 0) else om0)
        return (True, xav_a64_gc_mk(al_at(st, 0), fr, al_at(st, 2), hn, rr1, nfx1, am1, 0, sl, {}, cd, csl, 0, -2, pfix1, om1), "")

# Step a stack store instruction `ins` (via register `base`) on `x29`-relative span `[lo, hi)`, checking R2/R3/R4 and updating `hdr-n`/`slot-st`/`cs-slot`.
# local
def xav_a64_gc_step_stk_store(ins: list[Any], st: list[Any], base: int, lo: int, hi: int, fn_name: str, idx: int) -> tuple[bool, list[Any], str]:
    op = head(ins)
    hn = al_at(st, 3)
    rr = al_at(st, 4)
    sl = al_at(st, 8)
    cs = al_at(st, 9)
    cd = al_at(st, 10)
    csl = al_at(st, 11)
    gc_lo = (al_wrap((-8 * al_wrap((hn + 1)))) if (hn > 0) else 0)
    hits_gc = (al_bool((hn > 0)) and (al_bool((lo < -8)) and al_bool((hi > gc_lo))))
    hits_hdr = (al_bool((hn >= 0)) and (al_bool((lo < 0)) and al_bool((hi > -8))))
    unaligned = al_bool((not al_num_eq((lo & 7), 0)))
    is_fp = (lambda __xar_k: (True if al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("stp-d-off")) else None))(op)
    is_q = (lambda __xar_k: (True if al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("stp-q-off")) else None))(op)
    is_narrow = (lambda __xar_k: (True if al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("stur-w")) else None))(op)
    vn_ok = (
        (
            (
                al_bool((not al_num_eq((al_at(st, 7) & xav_a64_vbit(xav_i1(ins))), 0))) and
                al_bool((not al_num_eq((al_at(st, 7) & xav_a64_vbit(xav_i2(ins))), 0)))
            )
            if al_eq(op, sym("stp-q-off"))
            else al_bool((not al_num_eq((al_at(st, 7) & xav_a64_vbit(xav_i1(ins))), 0)))
        )
        if al_truthy(is_q)
        else None
    )
    if (al_truthy(unaligned) and (al_truthy(hits_gc) or al_truthy(hits_hdr))):
        return (None, st, (fn_name + "@" + str(idx) + ": R2/R3 violation: unaligned store (" + str(op) + ") overlaps GC-root or header slots"))
    elif (al_truthy(hits_gc) and (al_truthy(is_fp) or al_truthy(is_narrow))):
        return (None, st, (fn_name + "@" + str(idx) + ": R2 violation: unboxed float/narrow write (" + str(op) + ") overlaps GC-root slots"))
    elif (al_truthy(hits_gc) and al_truthy(is_q) and (not al_truthy(vn_ok))):
        return (None, st, (fn_name + "@" + str(idx) + ": R2 violation: unboxed SIMD write (" + str(op) + ") overlaps GC-root slots"))
    elif (al_truthy(hits_hdr) and (al_truthy(is_fp) or al_truthy(is_q) or al_truthy(is_narrow))):
        return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: non-64-bit/FP write corrupts GC frame header [x29-8]"))
    elif (al_truthy(is_q) or al_truthy(is_fp) or al_truthy(is_narrow) or al_truthy(unaligned)):
        sl1 = xav_a64_gc_set_span(xav_align_down_8(lo), hi, (1 if ((not al_truthy(unaligned)) and al_truthy(vn_ok)) else 2), sl)
        csl1 = xav_a64_gc_inval_cs(map_keys(csl), csl, lo, hi)
        om1 = xav_a64_gc_orrm_kill_stk(map_keys(al_at(st, 15)), al_at(st, 15), lo, hi)
        return (True, xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), hn, rr, al_at(st, 5), al_at(st, 6), al_at(st, 7), sl1, cs, cd, csl1, al_at(st, 12), al_at(st, 13), al_at(st, 14), om1), "")
    elif al_eq(op, sym("stp-off")):
        r0 = xav_i1(ins)
        r1 = xav_i2(ins)
        pf = al_at(st, 14)
        om_in = al_at(st, 15)
        k0 = (3 if al_truthy(xav_a64_gc_reg_pfix_p(r0, pf)) else (4 if ((r0 >= 0) and (r0 < 31) and al_num_eq(al_map_get_or(om_in, al_wrap((600 + r0)), 0), 1)) else (1 if al_truthy(xav_a64_gc_reg_tag_p(r0, rr)) else 2)))
        k1 = (3 if al_truthy(xav_a64_gc_reg_pfix_p(r1, pf)) else (4 if ((r1 >= 0) and (r1 < 31) and al_num_eq(al_map_get_or(om_in, al_wrap((600 + r1)), 0), 1)) else (1 if al_truthy(xav_a64_gc_reg_tag_p(r1, rr)) else 2)))
        hdr_at1 = (
            al_bool(al_num_eq(al_wrap((lo + 8)), -8)) and
            (al_bool(al_num_eq(base, 29)) or al_bool((hn >= 0)))
        )
        hconst = ((0 if al_num_eq(r1, 31) else (cs.get(r1) if (r1 in cs) else -2)) if al_truthy(hdr_at1) else -1)
        bad_hdr = (
            (
                (al_bool((hn >= 0)) or (al_bool((hconst >= 0)) and al_bool((hconst > 65535)))) and
                (al_bool((hconst < 0)) or al_bool((hconst > 65535)))
            )
            if al_truthy(hdr_at1)
            else None
        )
        nhn = (hconst if (al_truthy(hdr_at1) and (hconst >= 0) and (hconst <= 65535)) else hn)
        if al_truthy(bad_hdr):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]"))
        else:
            csl0 = xav_a64_gc_inval_cs(map_keys(csl), csl, lo, hi)
            csl1 = xav_a64_gc_rec_csroot(r0, lo, cd, csl0)
            csl2 = (
                csl1
                if (al_truthy(hdr_at1) and (nhn >= 0))
                else xav_a64_gc_rec_csroot(r1, al_wrap((lo + 8)), cd, csl1)
            )
            sl0 = (
                xav_a64_gc_init_slots(-16, al_wrap((-8 * al_wrap((nhn + 1)))), sl)
                if (al_truthy(hdr_at1) and (nhn > 0))
                else sl
            )
            sl1 = map_put(sl0, lo, k0)
            sl2 = (sl1 if (al_truthy(hdr_at1) and (nhn >= 0)) else map_put(sl1, al_wrap((lo + 8)), k1))
            om0 = xav_a64_gc_orrm_kill_stk(map_keys(al_at(st, 15)), al_at(st, 15), lo, hi)
            om1 = (
                map_put(om0, al_wrap((r0 + 512)), lo)
                if ((r0 >= 0) and (r0 < 31) and (lo <= -16) and (not al_num_eq(r0, r1)))
                else om0
            )
            om2 = (
                map_put(om1, al_wrap((r1 + 512)), al_wrap((lo + 8)))
                if ((not (al_truthy(hdr_at1) and (nhn >= 0))) and
                    (r1 >= 0) and
                    (r1 < 31) and
                    (al_wrap((lo + 8)) <= -16))
                else om1
            )
            return (True, xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), nhn, rr, al_at(st, 5), al_at(st, 6), al_at(st, 7), sl2, cs, cd, csl2, al_at(st, 12), al_at(st, 13), al_at(st, 14), om2), "")
    else:
        rs = xav_i1(ins)
        pf = al_at(st, 14)
        om_in = al_at(st, 15)
        ks = (3 if al_truthy(xav_a64_gc_reg_pfix_p(rs, pf)) else (4 if ((rs >= 0) and (rs < 31) and al_num_eq(al_map_get_or(om_in, al_wrap((600 + rs)), 0), 1)) else (1 if al_truthy(xav_a64_gc_reg_tag_p(rs, rr)) else 2)))
        is_hdr = (al_bool(al_num_eq(lo, -8)) and (al_bool(al_num_eq(base, 29)) or al_bool((hn >= 0))))
        hconst = ((0 if al_num_eq(rs, 31) else (cs.get(rs) if (rs in cs) else -2)) if al_truthy(is_hdr) else -1)
        bad_hdr = (
            (
                (al_bool((hn >= 0)) or (al_bool((hconst >= 0)) and al_bool((hconst > 65535)))) and
                (al_bool((hconst < 0)) or al_bool((hconst > 65535)))
            )
            if al_truthy(is_hdr)
            else None
        )
        nhn = (hconst if (al_truthy(is_hdr) and (hconst >= 0) and (hconst <= 65535)) else hn)
        if al_truthy(bad_hdr):
            return (None, st, (fn_name + "@" + str(idx) + ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]"))
        else:
            csl0 = xav_a64_gc_inval_cs(map_keys(csl), csl, lo, hi)
            csl1 = (csl0 if (al_truthy(is_hdr) and (nhn >= 0)) else xav_a64_gc_rec_csroot(rs, lo, cd, csl0))
            sl0 = (
                xav_a64_gc_init_slots(-16, al_wrap((-8 * al_wrap((nhn + 1)))), sl)
                if (al_truthy(is_hdr) and (nhn > 0))
                else sl
            )
            sl1 = (sl0 if (al_truthy(is_hdr) and (nhn >= 0)) else map_put(sl0, lo, ks))
            om0 = xav_a64_gc_orrm_kill_stk(map_keys(al_at(st, 15)), al_at(st, 15), lo, hi)
            om1 = (
                map_put(om0, al_wrap((rs + 512)), lo)
                if ((not (al_truthy(is_hdr) and (nhn >= 0))) and (rs >= 0) and (rs < 31) and (lo <= -16))
                else om0
            )
            return (True, xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), nhn, rr, al_at(st, 5), al_at(st, 6), al_at(st, 7), sl1, cs, cd, csl1, al_at(st, 12), al_at(st, 13), al_at(st, 14), om1), "")

# Invalidate ALL stack-slot copy aliases (`om[512..542]`) on any non-FP-tracked memory store (defense-in-depth).
# Invalidate all stack-slot copy aliases (`om[512+r]`) and slot tag-tests (`om[800+r]`, `om[850]`).
# local
def xav_a64_gc_orrm_kill_all_stk(ks: list[Any], om: XaiIntIntMap) -> XaiIntIntMap:
    if (ks is None):
        return om
    else:
        k = head(ks)
        return xav_a64_gc_orrm_kill_all_stk(tail(ks), (
            map_del(om, k)
            if (((k >= 512) and (k < 543)) or ((k >= 800) and (k < 831)) or al_num_eq(k, 850))
            else om
        ))

# Invalidate any stack-slot copy alias (`om[512+r]`) or slot tag-test (`om[800+r]`, `om[850]`) overlapping `[lo, hi)`.
# local
def xav_a64_gc_orrm_kill_stk(ks: list[Any], om: XaiIntIntMap, lo: int, hi: int) -> XaiIntIntMap:
    if (ks is None):
        return om
    else:
        k = head(ks)
        w = om.get(k)
        hit = (
            (
                (al_bool((k >= 512)) and al_bool((k < 543))) or
                ((al_bool((k >= 800)) and al_bool((k < 831))) or al_bool(al_num_eq(k, 850)))
            ) and
            (al_bool((w < hi)) and al_bool((al_wrap((w + 8)) > lo)))
        )
        return xav_a64_gc_orrm_kill_stk(tail(ks), (map_del(om, k) if al_truthy(hit) else om), lo, hi)

# Apply a GPR write of destination `rd` with `(is-tag is-nfx is-pfix is-alloc cval cfxm cinv)` to `st`.
# When `cfxm == 0` and `cinv == -2` (no new tag-test produced), preserve an existing GPR-held tag-test (`st[13] >= 0`)
# if `rd` overwrites neither the tested tag register `st[13]` nor any source register in `st[12]`; clears stale NZCV
# flags (`st[13] < 0`) even when `rd == 31` (`xzr`, e.g. flag-setting `adds`/`subs` targeting `xzr`).
# local
def xav_a64_gc_upd_gpr(st: list[Any], rd: int, is_tag: bool, is_nfx: bool, is_pfix: bool, is_alloc: bool, cval: Any, cfxm: int, cinv: int) -> list[Any]:
    if ((rd < 0) or (rd >= 31)):
        if (al_num_eq(cinv, -2) and (al_at(st, 13) < 0) and (not al_num_eq(al_at(st, 12), 0))):
            return xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), al_at(st, 4), al_at(st, 5), al_at(st, 6), al_at(st, 7), al_at(st, 8), al_at(st, 9), al_at(st, 10), al_at(st, 11), 0, -2, al_at(st, 14), al_at(st, 15))
        else:
            return st
    else:
        rr = xav_a64_gc_bset(al_at(st, 4), rd, al_bool((not al_truthy(is_tag))))
        nfx = xav_a64_gc_bset(al_at(st, 5), rd, (is_nfx if al_truthy(is_tag) else None))
        pfix = xav_a64_gc_bset(al_at(st, 14), rd, (is_pfix if al_truthy(is_tag) else None))
        am = xav_a64_gc_bset(al_at(st, 6), rd, is_alloc)
        cs = (map_put(al_at(st, 9), rd, cval) if al_truthy(fixnump(cval)) else map_del(al_at(st, 9), rd))
        cd = (
            (al_at(st, 10) | xav_bit(al_wrap((rd - 19))))
            if ((rd >= 19) and (rd <= 22))
            else al_at(st, 10)
        )
        om = xav_a64_gc_orrm_kill(map_keys(al_at(st, 15)), al_at(st, 15), xav_bit(rd))
        keep_gpr_ci = (
            al_bool(al_num_eq(cfxm, 0)) and
            (
                al_bool(al_num_eq(cinv, -2)) and
                (
                    al_bool((al_at(st, 13) >= 0)) and
                    (
                        al_bool((not al_num_eq(rd, al_at(st, 13)))) and
                        al_bool(al_num_eq((al_at(st, 12) & xav_bit(rd)), 0))
                    )
                )
            )
        )
        ncfxm = (al_at(st, 12) if al_truthy(keep_gpr_ci) else cfxm)
        ncinv = (al_at(st, 13) if al_truthy(keep_gpr_ci) else cinv)
        return xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), rr, nfx, am, al_at(st, 7), al_at(st, 8), cs, cd, al_at(st, 11), ncfxm, ncinv, pfix, om)

# Step `ldr-x`/`ldur-x` GPR load updates for AArch64 R1-R4 verification (FP slot, TCB extra-arg, and quote-fixvec tracking).
# local
def xav_a64_gc_step_ldx(ins: list[Any], st0: list[Any]) -> list[Any]:
    rd = xav_i1(ins)
    base = xav_i2(ins)
    off = xav_a64_load_off(ins)
    om = al_at(st0, 15)
    if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(base)))):
        return st0
    else:
        is_fp, boff = xav_a64_gc_fp_base(base, st0)
        w = al_wrap((boff + off))
        sk = (al_map_get_or(al_at(st0, 8), w, 2) if (al_truthy(is_fp) and (w < 16)) else 1)
        tag_p = ((
            True
            if (w >= 16)
            else (al_bool(al_num_eq(sk, 1)) or (al_bool(al_num_eq(sk, 3)) or al_bool(al_num_eq(sk, 4))))
        ) if al_truthy(is_fp) else ((
            (al_bool((off >= 232)) and al_bool((off < 264))) or
            (al_bool((off >= 512)) and al_bool((off < 8704)))
        ) if al_num_eq(base, 28) else True))
        pf_p = al_or(
            ((al_bool((w < 16)) and al_bool(al_num_eq(sk, 3))) if al_truthy(is_fp) else None),
            lambda: (
                True
                if ((not al_truthy(is_fp)) and
                    (not al_num_eq(base, 28)) and
                    al_num_eq(off, 11) and
                    (base >= 0) and
                    (base < 31) and
                    al_num_eq(al_map_get_or(om, al_wrap((600 + base)), 0), 3))
                else (
                    (
                        (
                            (
                                (
                                    lambda ek, em:
                                        (al_bool((ek < 52)) and al_bool((not al_num_eq((em & xav_bit(ek)), 0))))
                                )((al_wrap((off - 512)) >> 3), al_map_get_or(om, 128, 0))
                                if al_num_eq((off & 7), 0)
                                else None
                            )
                            if (off < 928)
                            else None
                        )
                        if (off >= 512)
                        else None
                    )
                    if al_num_eq(base, 28)
                    else None
                )
            )
        )
        s1 = xav_a64_gc_upd_gpr(st0, rd, tag_p, None, pf_p, None, None, 0, -2)
        s2 = (map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), 1)) if (al_truthy(is_fp) and (w < 16) and al_num_eq(sk, 4) and (rd >= 0) and (rd < 31)) else (map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), al_wrap((10 + base)))) if ((not al_truthy(is_fp)) and
            (not al_num_eq(base, 28)) and
            al_num_eq(off, 3) and
            (base >= 0) and
            (base < 31) and
            al_num_eq(al_map_get_or(om, al_wrap((600 + base)), 0), 1) and
            (rd >= 0) and
            (rd < 31) and
            (not al_num_eq(rd, base))) else s1))
        if (al_truthy(is_fp) and (w <= -16) and al_num_eq((w & 7), 0) and (rd >= 0) and (rd < 31)):
            return map_put(s2, 15, map_put(al_at(s2, 15), al_wrap((rd + 512)), w))
        else:
            return s2

# Step arithmetic/bitwise/load GPR updates for AArch64 R1-R4 verification (companion of `xav-a64-gc-step-gpr`).
# local
def xav_a64_gc_step_gpr_alu(ins: list[Any], st0: list[Any]) -> list[Any]:
    op = head(ins)
    rr = al_at(st0, 4)
    nfx = al_at(st0, 5)
    am = al_at(st0, 6)
    cs = al_at(st0, 9)
    pfix = al_at(st0, 14)
    om = al_at(st0, 15)
    if (al_eq(op, sym("and-r-lsl")) or al_eq(op, sym("and-r-lsr")) or al_eq(op, sym("and-r-asr"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        rm = xav_i3(ins)
        sh = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(rm)) and
            al_truthy(fixnump(sh)))):
            return st0
        else:
            is_pf = al_or(
                xav_a64_gc_reg_pfix_p(rn, pfix),
                lambda: (
                    (True if (sh >= 3) else xav_a64_gc_reg_pfix_p(rm, pfix))
                    if al_eq(op, sym("and-r-lsl"))
                    else None
                )
            )
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif (al_eq(op, sym("orr-r-lsl")) or
        al_eq(op, sym("eor-r-lsl")) or
        al_eq(op, sym("add-r-lsl")) or
        al_eq(op, sym("sub-r-lsl"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        rm = xav_i3(ins)
        sh = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(rm)) and
            al_truthy(fixnump(sh)))):
            return st0
        else:
            is_pf = (
                (True if (sh >= 3) else xav_a64_gc_reg_pfix_p(rm, pfix))
                if al_truthy(xav_a64_gc_reg_pfix_p(rn, pfix))
                else None
            )
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif (al_eq(op, sym("bic-r")) or
        al_eq(op, sym("bic-r-lsl")) or
        al_eq(op, sym("bic-r-lsr")) or
        al_eq(op, sym("bic-r-asr"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(rn)))):
            return st0
        else:
            is_pf = xav_a64_gc_reg_pfix_p(rn, pfix)
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif (al_eq(op, sym("madd")) or al_eq(op, sym("msub"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        rm = xav_i3(ins)
        ra = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(rm)) and
            al_truthy(fixnump(ra)))):
            return st0
        else:
            is_pf = (
                al_or(xav_a64_gc_reg_pfix_p(rn, pfix), lambda: xav_a64_gc_reg_pfix_p(rm, pfix))
                if al_truthy(xav_a64_gc_reg_pfix_p(ra, pfix))
                else None
            )
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif al_eq(op, sym("lslv")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(rn)))):
            return st0
        else:
            is_pf = xav_a64_gc_reg_pfix_p(rn, pfix)
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif al_eq(op, sym("neg-r")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(rn)))):
            return st0
        else:
            is_pf = xav_a64_gc_reg_pfix_p(rn, pfix)
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif al_eq(op, sym("orr-r")):
        rd = xav_i1(ins)
        r1 = xav_i2(ins)
        r2 = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(r1)) and al_truthy(fixnump(r2)))):
            return st0
        else:
            is_pf = (xav_a64_gc_reg_pfix_p(r2, pfix) if al_truthy(xav_a64_gc_reg_pfix_p(r1, pfix)) else None)
            inm0 = (((xav_bit(r1) | al_map_get_or(om, r1, 0)) if ((r1 >= 0) and (r1 < 31)) else 0) | ((xav_bit(r2) | al_map_get_or(om, r2, 0)) if ((r2 >= 0) and (r2 < 31)) else 0))
            inm1 = (0 if al_num_eq(inm0, 0) else xav_a64_gc_expand_copies(map_keys(om), om, inm0, inm0))
            inm = ((inm1 & (xav_bit(rd) ^ -1)) if ((rd >= 0) and (rd < 31)) else inm1)
            s1 = xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
            if ((rd >= 0) and (rd < 31) and (not al_num_eq(inm, 0))):
                return map_put(s1, 15, map_put(al_at(s1, 15), rd, inm))
            else:
                return s1
    elif (al_eq(op, sym("orr-bm")) or
        al_eq(op, sym("eor-bm")) or
        al_eq(op, sym("orr-bm0")) or
        al_eq(op, sym("eor-bm0"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        ir = xav_i3(ins)
        is_ = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(ir)) and
            al_truthy(fixnump(is_)))):
            return st0
        else:
            m8 = (
                xav_a64_gc_bm0_fix_p(ir, is_)
                if (al_eq(op, sym("orr-bm0")) or al_eq(op, sym("eor-bm0")))
                else xav_a64_gc_andbm_fix_p(ir, is_)
            )
            is_pf = (xav_a64_gc_reg_pfix_p(rn, pfix) if al_truthy(m8) else None)
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif (al_eq(op, sym("add-r")) or
        al_eq(op, sym("sub-r")) or
        al_eq(op, sym("adds-r")) or
        al_eq(op, sym("subs-r")) or
        al_eq(op, sym("eor-r")) or
        al_eq(op, sym("and-r")) or
        al_eq(op, sym("mul"))):
        rd = xav_i1(ins)
        r1 = xav_i2(ins)
        r2 = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(r1)) and al_truthy(fixnump(r2)))):
            return st0
        else:
            zero_id = ((al_eq(op, sym("sub-r")) or al_eq(op, sym("eor-r"))) and al_bool(al_num_eq(r1, r2)))
            one_pf = al_or(xav_a64_gc_reg_pfix_p(r1, pfix), lambda: xav_a64_gc_reg_pfix_p(r2, pfix))
            both_pf = (xav_a64_gc_reg_pfix_p(r2, pfix) if al_truthy(xav_a64_gc_reg_pfix_p(r1, pfix)) else None)
            is_pf = (
                zero_id
                if al_truthy(zero_id)
                else (
                    both_pf
                    if al_truthy(both_pf)
                    else (one_pf if (al_eq(op, sym("and-r")) or al_eq(op, sym("mul"))) else None)
                )
            )
            fxv_addr = (xav_a64_gc_fxv_addr_p(om, r1, r2) if al_eq(op, sym("add-r")) else None)
            s1 = xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, (0 if al_truthy(zero_id) else None), 0, -2)
            s2 = (
                map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), 3))
                if (al_truthy(fxv_addr) and (rd >= 0) and (rd < 31))
                else s1
            )
            if (al_eq(op, sym("adds-r")) or al_eq(op, sym("subs-r"))):
                return map_put(s2, 15, map_del(map_del(map_del(al_at(s2, 15), 131), 640), 850))
            else:
                return s2
    elif al_eq(op, sym("ldr-rx")):
        rd = xav_i1(ins)
        rb = xav_i2(ins)
        if al_truthy(fixnump(rd)):
            fxv_p = (
                (
                    al_bool((rb >= 0)) and
                    (al_bool((rb < 31)) and al_bool(al_num_eq(al_map_get_or(om, al_wrap((600 + rb)), 0), 2)))
                )
                if al_truthy(fixnump(rb))
                else None
            )
            return xav_a64_gc_upd_gpr(st0, rd, True, None, fxv_p, None, None, 0, -2)
        else:
            return st0
    elif (al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))):
        return xav_a64_gc_step_ldx(ins, st0)
    elif al_eq(op, sym("ldp-off")):
        r0 = xav_i1(ins)
        r1 = xav_i2(ins)
        base = xav_i3(ins)
        imm = xav_i4(ins)
        if (not (al_truthy(fixnump(r0)) and
            al_truthy(fixnump(r1)) and
            al_truthy(fixnump(base)) and
            al_truthy(fixnump(imm)))):
            return st0
        else:
            is_fp, boff = xav_a64_gc_fp_base(base, st0)
            w0 = al_wrap((boff + al_wrap((8 * imm))))
            w1 = al_wrap((w0 + 8))
            sk0 = (al_map_get_or(al_at(st0, 8), w0, 2) if (al_truthy(is_fp) and (w0 < 16)) else 1)
            sk1 = (al_map_get_or(al_at(st0, 8), w1, 2) if (al_truthy(is_fp) and (w1 < 16)) else 1)
            t0 = (
                (
                    True
                    if (w0 >= 16)
                    else (al_bool(al_num_eq(sk0, 1)) or (al_bool(al_num_eq(sk0, 3)) or al_bool(al_num_eq(sk0, 4))))
                )
                if al_truthy(is_fp)
                else True
            )
            t1 = (
                (
                    True
                    if (w1 >= 16)
                    else (al_bool(al_num_eq(sk1, 1)) or (al_bool(al_num_eq(sk1, 3)) or al_bool(al_num_eq(sk1, 4))))
                )
                if al_truthy(is_fp)
                else True
            )
            p0 = ((al_bool((w0 < 16)) and al_bool(al_num_eq(sk0, 3))) if al_truthy(is_fp) else None)
            p1 = ((al_bool((w1 < 16)) and al_bool(al_num_eq(sk1, 3))) if al_truthy(is_fp) else None)
            s1 = xav_a64_gc_upd_gpr(xav_a64_gc_upd_gpr(st0, r0, t0, None, p0, None, None, 0, -2), r1, t1, None, p1, None, None, 0, -2)
            om0 = al_at(s1, 15)
            om0a = (
                map_put(om0, al_wrap((600 + r0)), 1)
                if (al_truthy(is_fp) and
                    (w0 < 16) and
                    al_num_eq(sk0, 4) and
                    (r0 >= 0) and
                    (r0 < 31) and
                    (not al_num_eq(r0, r1)))
                else om0
            )
            om0b = (
                map_put(om0a, al_wrap((600 + r1)), 1)
                if (al_truthy(is_fp) and (w1 < 16) and al_num_eq(sk1, 4) and (r1 >= 0) and (r1 < 31))
                else om0a
            )
            om1 = (
                map_put(om0b, al_wrap((r0 + 512)), w0)
                if (al_truthy(is_fp) and
                    (w0 <= -16) and
                    al_num_eq((w0 & 7), 0) and
                    (r0 >= 0) and
                    (r0 < 31) and
                    (not al_num_eq(r0, r1)))
                else om0b
            )
            om2 = (
                map_put(om1, al_wrap((r1 + 512)), w1)
                if (al_truthy(is_fp) and (w1 <= -16) and al_num_eq((w1 & 7), 0) and (r1 >= 0) and (r1 < 31))
                else om1
            )
            om3 = (
                map_put(map_put(om2, 130, r0), 132, r1)
                if (al_num_eq(base, 28) and
                    al_num_eq(imm, 27) and
                    (al_map_get_or(om2, 129, 0) > 0) and
                    (r0 >= 0) and
                    (r0 < 31) and
                    (r1 >= 0) and
                    (r1 < 31) and
                    (not al_num_eq(r0, r1)))
                else om2
            )
            return map_put(s1, 15, om3)
    else:
        wm = (xav_a64_gpr_write_mask(ins) & 1073741823)
        if al_num_eq(wm, 0):
            if ((al_at(st0, 13) < 0) and (not al_num_eq(al_at(st0, 12), 0))):
                return xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, al_at(st0, 7), al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), 0, -2, pfix, om)
            else:
                return st0
        else:
            cinv0 = al_at(st0, 13)
            cfxm0 = al_at(st0, 12)
            keep_gpr_ci = (al_bool((cinv0 >= 0)) and al_bool(al_num_eq((wm & (xav_bit(cinv0) | cfxm0)), 0)))
            ncfxm = (cfxm0 if al_truthy(keep_gpr_ci) else 0)
            ncinv = (cinv0 if al_truthy(keep_gpr_ci) else -2)
            return xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), (rr | wm), (nfx & (wm ^ -1)), (am & (wm ^ -1)), al_at(st0, 7), al_at(st0, 8), xav_a64_gc_del_mask(map_keys(cs), cs, wm), (al_at(st0, 10) | ((wm >> 19) & 15)), al_at(st0, 11), ncfxm, ncinv, (pfix & (wm ^ -1)), map_del(xav_a64_gc_orrm_kill(map_keys(om), om, wm), 850))

# Step `csinc`/`csinv` for AArch64 R1-R4 GC-root verification: proves a GC-safe tagged result only when `r2` holds an
# exact tracked 48-bit constant whose transformed value (`v2 + 1` or `~v2`) passes `xav-a64-gc-const-tag-p` alongside tagged `r1`.
# local
def xav_a64_gc_step_csop(op: str, ins: list[Any], st0: list[Any]) -> list[Any]:
    rd = xav_i1(ins)
    r1 = xav_i2(ins)
    r2 = xav_i3(ins)
    if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(r1)) and al_truthy(fixnump(r2)))):
        return st0
    else:
        cs = al_at(st0, 9)
        v2 = (0 if al_num_eq(r2, 31) else (cs.get(r2) if (r2 in cs) else None))
        v2p = (
            (al_wrap((v2 + 1)) if al_eq(op, sym("csinc")) else (v2 ^ -1))
            if (al_truthy(fixnump(v2)) and (v2 >= -140737488355328) and (v2 < 140737488355327))
            else None
        )
        r2_tag = (xav_a64_gc_const_tag_p(v2p) if al_truthy(fixnump(v2p)) else None)
        r2_fx = (al_bool(al_num_eq((v2p & 7), 0)) if al_truthy(fixnump(v2p)) else None)
        is_tag = (r2_tag if al_truthy(xav_a64_gc_reg_tag_p(r1, al_at(st0, 4))) else None)
        is_pf = (r2_fx if al_truthy(xav_a64_gc_reg_pfix_p(r1, al_at(st0, 14))) else None)
        is_nfx = (
            al_or(xav_a64_gc_reg_nfx_p(r1, al_at(st0, 5)), lambda: al_bool((not al_truthy(r2_fx))))
            if al_truthy(is_tag)
            else None
        )
        return xav_a64_gc_upd_gpr(st0, rd, is_tag, is_nfx, is_pf, None, None, 0, -2)

# Step constant/move/select/immediate GPR updates for AArch64 R1-R4 value-kind verification.
# local
def xav_a64_gc_step_gpr(ins: list[Any], st0: list[Any]) -> list[Any]:
    op = head(ins)
    rr = al_at(st0, 4)
    nfx = al_at(st0, 5)
    am = al_at(st0, 6)
    cs = al_at(st0, 9)
    pfix = al_at(st0, 14)
    om = al_at(st0, 15)
    if al_eq(op, sym("movz")):
        rd = xav_i1(ins)
        imm = xav_i2(ins)
        sh = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(imm)) and al_truthy(fixnump(sh)))):
            return st0
        else:
            v = al_wrap((imm << (al_wrap((sh * 16)) & 63)))
            fx0 = al_bool(al_num_eq((v & 7), 0))
            keep_ci = (
                al_bool((not al_num_eq(rd, al_at(st0, 13)))) and
                al_bool(al_num_eq((al_at(st0, 12) & xav_bit(rd)), 0))
            )
            return xav_a64_gc_upd_gpr(st0, rd, xav_a64_gc_const_tag_p(v), al_bool((not al_truthy(fx0))), fx0, None, v, (al_at(st0, 12) if al_truthy(keep_ci) else 0), (al_at(st0, 13) if al_truthy(keep_ci) else -2))
    elif al_eq(op, sym("movn")):
        rd = xav_i1(ins)
        imm = xav_i2(ins)
        sh = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(imm)) and al_truthy(fixnump(sh)))):
            return st0
        else:
            v = (al_wrap((imm << (al_wrap((sh * 16)) & 63))) ^ -1)
            fx0 = al_bool(al_num_eq((v & 7), 0))
            keep_ci = (
                al_bool((not al_num_eq(rd, al_at(st0, 13)))) and
                al_bool(al_num_eq((al_at(st0, 12) & xav_bit(rd)), 0))
            )
            return xav_a64_gc_upd_gpr(st0, rd, xav_a64_gc_const_tag_p(v), al_bool((not al_truthy(fx0))), fx0, None, v, (al_at(st0, 12) if al_truthy(keep_ci) else 0), (al_at(st0, 13) if al_truthy(keep_ci) else -2))
    elif al_eq(op, sym("movk")):
        rd = xav_i1(ins)
        imm = xav_i2(ins)
        sh0 = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(imm)) and al_truthy(fixnump(sh0)))):
            return st0
        else:
            sh = al_wrap((sh0 * 16))
            v = (
                ((cs.get(rd) & (al_wrap((65535 << (sh & 63))) ^ -1)) | al_wrap((imm << (sh & 63))))
                if (rd in cs)
                else None
            )
            fx0 = (al_bool(al_num_eq((v & 7), 0)) if al_truthy(fixnump(v)) else None)
            keep_ci = (
                al_bool((not al_num_eq(rd, al_at(st0, 13)))) and
                al_bool(al_num_eq((al_at(st0, 12) & xav_bit(rd)), 0))
            )
            return xav_a64_gc_upd_gpr(st0, rd, (xav_a64_gc_const_tag_p(v) if al_truthy(fixnump(v)) else None), (al_bool((not al_truthy(fx0))) if al_truthy(fixnump(v)) else None), fx0, None, v, (al_at(st0, 12) if al_truthy(keep_ci) else 0), (al_at(st0, 13) if al_truthy(keep_ci) else -2))
    elif al_eq(op, sym("mov-rr")):
        rd = xav_i1(ins)
        rs = xav_i2(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(rs)))):
            return st0
        else:
            keep_ci = (
                al_bool((not al_num_eq(rd, al_at(st0, 13)))) and
                al_bool(al_num_eq((al_at(st0, 12) & xav_bit(rd)), 0))
            )
            ncfxm = (al_at(st0, 12) if al_truthy(keep_ci) else 0)
            ncinv = (al_at(st0, 13) if al_truthy(keep_ci) else -2)
            orig0 = (
                om.get(al_wrap((rs + 256)))
                if ((rs >= 0) and (rs < 31) and (al_wrap((rs + 256)) in om))
                else rs
            )
            orig = (rs if al_num_eq(orig0, rd) else orig0)
            s1 = xav_a64_gc_upd_gpr(st0, rd, xav_a64_gc_reg_tag_p(rs, rr), xav_a64_gc_reg_nfx_p(rs, nfx), xav_a64_gc_reg_pfix_p(rs, pfix), (
                al_bool((rs >= 0)) and
                (al_bool((rs < 31)) and al_bool((not al_num_eq((am & xav_bit(rs)), 0))))
            ), (0 if al_num_eq(rs, 31) else (cs.get(rs) if (rs in cs) else None)), ncfxm, ncinv)
            s2 = (
                map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), (al_at(s1, 15)).get(al_wrap((600 + rs)))))
                if ((rd >= 0) and (rd < 31) and (rs >= 0) and (rs < 31) and (al_wrap((600 + rs)) in al_at(s1, 15)))
                else s1
            )
            is_fp, boff = (
    xav_a64_gc_fp_base(rs, st0)
    if (al_truthy(al_at(st0, 1)) and (rd >= 0) and (rd < 31))
    else (None, 0)
)
            if al_truthy(is_fp):
                return map_put(s2, 15, map_put(al_at(s2, 15), al_wrap((rd + 64)), boff))
            elif ((rd >= 0) and (rd < 31) and (orig >= 0) and (orig < 31) and (not al_num_eq(rd, orig))):
                return map_put(s2, 15, map_put(al_at(s2, 15), al_wrap((rd + 256)), orig))
            else:
                return s2
    elif al_eq(op, sym("csel")):
        rd = xav_i1(ins)
        r1 = xav_i2(ins)
        r2 = xav_i3(ins)
        cc = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(r1)) and al_truthy(fixnump(r2)))):
            return st0
        else:
            mv_keep = (
                (
                    (
                        (
                            (
                                (xav_a64_gc_reg_tag_p(r2, rr) if al_truthy(xav_a64_gc_reg_pfix_p(r1, pfix)) else None)
                                if (not al_num_eq((al_map_get_or(om, 129, 0) & xav_bit(r1)), 0))
                                else None
                            )
                            if al_num_eq(al_map_get_or(om, 131, -1), r1)
                            else None
                        )
                        if (r1 <= 7)
                        else None
                    )
                    if (r1 >= 1)
                    else None
                )
                if al_equal(cc, "gt")
                else None
            )
            fxm = (
                (xav_a64_gc_expand_copies(map_keys(om), om, al_at(st0, 12), al_at(st0, 12)) & ((am | 2080374784) ^ -1))
                if (al_num_eq(al_at(st0, 13), -1) and (not al_num_eq(al_at(st0, 12), 0)))
                else 0
            )
            r1_fx = (
                (al_equal(cc, "eq") or al_equal(cc, "e")) and
                (
                    al_bool((r1 >= 0)) and
                    (al_bool((r1 < 26)) and al_bool((not al_num_eq((fxm & xav_bit(r1)), 0))))
                )
            )
            r2_fx = (
                al_equal(cc, "ne") and
                (
                    al_bool((r2 >= 0)) and
                    (al_bool((r2 < 26)) and al_bool((not al_num_eq((fxm & xav_bit(r2)), 0))))
                )
            )
            is_pf = (
                mv_keep
                if al_truthy(mv_keep)
                else (
                    (r2_fx if al_truthy(r2_fx) else xav_a64_gc_reg_pfix_p(r2, pfix))
                    if al_truthy((r1_fx if al_truthy(r1_fx) else xav_a64_gc_reg_pfix_p(r1, pfix)))
                    else None
                )
            )
            is_tag = (
                mv_keep
                if al_truthy(mv_keep)
                else (
                    (r2_fx if al_truthy(r2_fx) else xav_a64_gc_reg_tag_p(r2, rr))
                    if al_truthy((r1_fx if al_truthy(r1_fx) else xav_a64_gc_reg_tag_p(r1, rr)))
                    else None
                )
            )
            is_nfx = (
                (
                    al_or(xav_a64_gc_reg_nfx_p(r1, nfx), lambda: xav_a64_gc_reg_nfx_p(r2, nfx))
                    if (not al_truthy(is_pf))
                    else None
                )
                if (not al_truthy(mv_keep))
                else None
            )
            return xav_a64_gc_upd_gpr(st0, rd, is_tag, is_nfx, is_pf, None, None, 0, -2)
    elif al_eq(op, sym("csneg")):
        rd = xav_i1(ins)
        r1 = xav_i2(ins)
        r2 = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(r1)) and al_truthy(fixnump(r2)))):
            return st0
        else:
            is_pf = (xav_a64_gc_reg_pfix_p(r2, pfix) if al_truthy(xav_a64_gc_reg_pfix_p(r1, pfix)) else None)
            return xav_a64_gc_upd_gpr(st0, rd, is_pf, None, is_pf, None, None, 0, -2)
    elif al_eq(op, sym("cset")):
        rd = xav_i1(ins)
        if (not al_truthy(fixnump(rd))):
            return st0
        else:
            return xav_a64_gc_cset_om(
                st0,
                xav_a64_gc_upd_gpr(st0, rd, None, None, None, None, None, 0, -2),
                rd,
                xav_i2(ins)
            )
    elif (al_eq(op, sym("csinc")) or al_eq(op, sym("csinv"))):
        return xav_a64_gc_step_csop(op, ins, st0)
    elif al_eq(op, sym("adr-ldr-x")):
        if al_truthy(fixnump(xav_i1(ins))):
            return xav_a64_gc_upd_gpr(st0, xav_i1(ins), True, None, None, None, None, 0, -2)
        else:
            return st0
    elif al_eq(op, sym("adr-lbl-add")):
        rd = xav_i1(ins)
        off = xav_i3(ins)
        if (not al_truthy(fixnump(rd))):
            return st0
        else:
            ok = ((al_bool((off >= 1)) and al_bool((off <= 6))) if al_truthy(fixnump(off)) else None)
            return xav_a64_gc_upd_gpr(st0, rd, ok, ok, None, None, None, 0, -2)
    elif (al_eq(op, sym("and-bm")) or al_eq(op, sym("and-bm0"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        ir = xav_i3(ins)
        is_ = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(ir)) and
            al_truthy(fixnump(is_)))):
            return st0
        else:
            is_t7 = (al_eq(op, sym("and-bm")) and (al_bool(al_num_eq(ir, 0)) and al_bool(al_num_eq(is_, 2))))
            is_fx = al_or(
                (
                    xav_a64_gc_bm0_fix_p(ir, is_)
                    if al_eq(op, sym("and-bm0"))
                    else xav_a64_gc_andbm_fix_p(ir, is_)
                ),
                lambda: (xav_a64_gc_reg_pfix_p(rn, pfix) if al_eq(op, sym("and-bm0")) else None)
            )
            fm = (
                xav_a64_gc_andbm_t7_mask(
                    rd,
                    rn,
                    om,
                    (
                        xav_a64_gc_expand_copies(map_keys(om), om, xav_bit(rn), xav_bit(rn))
                        if al_num_eq(rd, rn)
                        else 0
                    )
                )
                if (al_truthy(is_t7) and (rn >= 0) and (rn < 31))
                else 0
            )
            s1 = xav_a64_gc_upd_gpr(st0, rd, is_fx, None, is_fx, None, None, fm, (rd if (not al_num_eq(fm, 0)) else -2))
            return xav_a64_gc_andbm_slot_om(s1, om, is_t7, rd, rn, fm)
    elif al_eq(op, sym("ubfm")):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        ir = xav_i3(ins)
        is_ = xav_i4(ins)
        if (not (al_truthy(fixnump(rd)) and
            al_truthy(fixnump(rn)) and
            al_truthy(fixnump(ir)) and
            al_truthy(fixnump(is_)))):
            return st0
        else:
            fxp = al_or(
                xav_a64_gc_ubfm_fix_p(ir, is_),
                lambda: (
                    (
                        ((xav_a64_gc_reg_pfix_p(rn, pfix) if (is_ < ir) else None) if (is_ >= 0) else None)
                        if (ir <= 63)
                        else None
                    )
                    if (ir >= 1)
                    else None
                )
            )
            return xav_a64_gc_upd_gpr(st0, rd, fxp, None, fxp, None, None, 0, -2)
    elif (al_eq(op, sym("add-i")) or
        al_eq(op, sym("sub-i")) or
        al_eq(op, sym("adds-i")) or
        al_eq(op, sym("subs-i")) or
        al_eq(op, sym("add-i12")) or
        al_eq(op, sym("sub-i12")) or
        al_eq(op, sym("adds-i12")) or
        al_eq(op, sym("subs-i12"))):
        rd = xav_i1(ins)
        rn = xav_i2(ins)
        imm0 = xav_i3(ins)
        if (not (al_truthy(fixnump(rd)) and al_truthy(fixnump(rn)) and al_truthy(fixnump(imm0)))):
            return st0
        else:
            sh12 = (
                al_eq(op, sym("add-i12")) or
                (al_eq(op, sym("sub-i12")) or (al_eq(op, sym("adds-i12")) or al_eq(op, sym("subs-i12"))))
            )
            imm = (al_wrap((imm0 << 12)) if al_truthy(sh12) else imm0)
            rn_am = (
                al_bool((rn >= 0)) and
                (al_bool((rn < 31)) and al_bool((not al_num_eq((am & xav_bit(rn)), 0))))
            )
            is_tag_alloc = (
                ((al_bool((imm >= 1)) and al_bool((imm <= 6))) if al_truthy(rn_am) else None)
                if al_eq(op, sym("add-i"))
                else None
            )
            is_alloc_bump = (al_bool(al_num_eq((imm & 7), 0)) if al_truthy(rn_am) else None)
            imm8 = al_bool(al_num_eq((imm & 7), 0))
            is_pf = (xav_a64_gc_reg_pfix_p(rn, pfix) if al_truthy(imm8) else None)
            is_fx = (is_pf if al_truthy(is_pf) else (xav_a64_gc_reg_tag_p(rn, rr) if al_num_eq(imm, 0) else None))
            s1 = (
                lambda s0:
                    (
                        map_put(s0, 15, map_del(map_del(map_del(al_at(s0, 15), 131), 640), 850))
                        if (al_eq(op, sym("adds-i")) or
                            al_eq(op, sym("subs-i")) or
                            al_eq(op, sym("adds-i12")) or
                            al_eq(op, sym("subs-i12")))
                        else s0
                    )
            )(xav_a64_gc_upd_gpr(st0, rd, (is_tag_alloc if al_truthy(is_tag_alloc) else is_fx), (
                    is_tag_alloc
                    if al_truthy(is_tag_alloc)
                    else (xav_a64_gc_reg_nfx_p(rn, nfx) if al_num_eq(imm, 0) else None)
                ), is_pf, is_alloc_bump, None, 0, -2))
            is_fp_op = (
                (
                    al_bool((rd >= 0)) and
                    (
                        al_bool((rd < 31)) and
                        (
                            al_eq(op, sym("add-i")) or
                            (al_eq(op, sym("sub-i")) or (al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12"))))
                        )
                    )
                )
                if al_truthy(al_at(st0, 1))
                else None
            )
            is_fp, boff = (xav_a64_gc_fp_base(rn, st0) if al_truthy(is_fp_op) else (None, 0))
            if al_truthy(is_fp):
                return map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((rd + 64)), (
                    al_wrap((boff - imm))
                    if (al_eq(op, sym("sub-i")) or al_eq(op, sym("sub-i12")))
                    else al_wrap((boff + imm))
                )))
            elif (al_eq(op, sym("add-i")) and
                (imm >= 11) and
                al_num_eq((al_wrap((imm - 11)) & 7), 0) and
                (rd >= 0) and
                (rd < 31) and
                (rn >= 0) and
                (rn < 31) and
                al_num_eq(al_map_get_or(om, al_wrap((600 + rn)), 0), 1)):
                return map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), 2))
            elif (al_truthy(imm8) and
                (not al_truthy(rn_am)) and
                (rd >= 0) and
                (rd < 26) and
                (rn >= 0) and
                (rn < 26) and
                (not (al_wrap((rn + 64)) in om))):
                orig = (om.get(al_wrap((rn + 256))) if (al_wrap((rn + 256)) in om) else rn)
                if ((orig >= 0) and (orig < 26) and (not al_num_eq(rd, orig))):
                    return map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((rd + 256)), orig))
                else:
                    return s1
            else:
                return s1
    else:
        return xav_a64_gc_step_gpr_alu(ins, st0)

# Update MV-receive cascade NZCV proof (`om[131]`: `0` after `cmp-r rmk 29`, `k` after `ccmp-i rcnt k 4 eq/gt`) on a flag-setting op.
# local
def xav_a64_gc_mv_flag_om(ins: list[Any], om: XaiIntIntMap) -> XaiIntIntMap:
    op = head(ins)
    mvp = al_map_get_or(om, 129, 0)
    if al_num_eq(mvp, 0):
        if (131 in om):
            return map_del(om, 131)
        else:
            return om
    elif (al_eq(op, sym("cmp-r")) and
        (132 in om) and
        al_truthy((
            lambda rmk, a, b:
                ((al_equal(a, rmk) and al_equal(b, 29)) or (al_equal(a, 29) and al_equal(b, rmk)))
        )(om.get(132), xav_i1(ins), xav_i2(ins)))):
        return map_put(om, 131, 0)
    elif (al_eq(op, sym("ccmp-i")) and
        (130 in om) and
        (131 in om) and
        al_equal(xav_i1(ins), om.get(130)) and
        al_equal(xav_i3(ins), 4) and
        al_truthy(fixnump(xav_i2(ins))) and
        (xav_i2(ins) >= 1) and
        (xav_i2(ins) <= 7) and
        ((mvp >> (xav_i2(ins) & 63)) > 0) and
        al_truthy((
            lambda prev, cc:
                (
                    (al_bool(al_num_eq(prev, 0)) and al_equal(cc, "eq")) or
                    (al_bool((prev >= 1)) and (al_bool((xav_i2(ins) > prev)) and al_equal(cc, "gt")))
                )
        )(om.get(131), xav_i4(ins)))):
        return map_put(om, 131, xav_i2(ins))
    elif (131 in om):
        return map_del(om, 131)
    else:
        return om

# Step one non-branch AArch64 instruction for R1-R4 GC-root value-kind tracking.
# local
def xav_a64_gc_step_inst(ins: list[Any], st: list[Any], meta_ngc: int, sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap, fn_name: str, idx: int) -> tuple[bool, list[Any], str]:
    op = head(ins)
    rr = al_at(st, 4)
    nfx = al_at(st, 5)
    am = al_at(st, 6)
    cs = al_at(st, 9)
    pf = al_at(st, 14)
    om = al_at(st, 15)
    vn = (al_at(st, 7) & (xav_a64_fp_dest_mask(ins) ^ -1))
    st0 = (
        st
        if al_num_eq(vn, al_at(st, 7))
        else xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), rr, nfx, am, vn, al_at(st, 8), cs, al_at(st, 10), al_at(st, 11), al_at(st, 12), al_at(st, 13), pf, om)
    )
    if (al_eq(op, sym("lbl")) or
        al_eq(op, sym("nop")) or
        al_eq(op, sym("align32")) or
        al_eq(op, sym("dmb-ish")) or
        al_eq(op, sym("dmb-ishst")) or
        al_eq(op, sym("yield"))):
        return (True, st0, "")
    elif (al_eq(op, sym("bl")) or al_eq(op, sym("blr"))):
        return xav_a64_gc_step_call(ins, st0, meta_ngc, sn, ln, lf, fn_name, idx)
    elif (al_eq(op, sym("stp-pre")) and
        al_equal(xav_i1(ins), 29) and
        al_equal(xav_i2(ins), 30) and
        al_equal(xav_i3(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) + al_wrap((8 * xav_i4(ins))))), None, al_at(st0, 2), -1, rr, nfx, am, vn, {}, cs, 0, {}, 0, -2, pf, om), "")
    elif (al_eq(op, sym("ldp-post")) and
        al_equal(xav_i1(ins), 29) and
        al_equal(xav_i2(ins), 30) and
        al_equal(xav_i3(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) + al_wrap((8 * xav_i4(ins))))), None, 0, -1, rr, nfx, am, vn, {}, cs, 0, {}, 0, -2, pf, om), "")
    elif (al_eq(op, sym("mov-rr")) and al_equal(xav_i1(ins), 29) and al_equal(xav_i2(ins), 31)):
        return (True, xav_a64_gc_mk(al_at(st0, 0), True, al_at(st0, 0), -1, rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), 0, -2, pf, om), "")
    elif (al_eq(op, sym("mov-rr")) and al_equal(xav_i1(ins), 31) and al_equal(xav_i2(ins), 29)):
        return (True, xav_a64_gc_mk(al_at(st0, 2), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), 0, -2, pf, om), "")
    elif (al_eq(op, sym("sub-i")) and al_equal(xav_i1(ins), 31) and al_equal(xav_i2(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) - xav_i3(ins))), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_at(st0, 13), pf, om), "")
    elif (al_eq(op, sym("add-i")) and al_equal(xav_i1(ins), 31) and al_equal(xav_i2(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) + xav_i3(ins))), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_at(st0, 13), pf, om), "")
    elif (al_eq(op, sym("sub-i12")) and al_equal(xav_i1(ins), 31) and al_equal(xav_i2(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) - al_wrap((xav_i3(ins) << 12)))), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_at(st0, 13), pf, om), "")
    elif (al_eq(op, sym("add-i12")) and al_equal(xav_i1(ins), 31) and al_equal(xav_i2(ins), 31)):
        return (True, xav_a64_gc_mk(al_wrap((al_at(st0, 0) + al_wrap((xav_i3(ins) << 12)))), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_at(st0, 13), pf, om), "")
    elif (al_eq(op, sym("v-dup-gpr")) and
        al_eq(xav_i1(ins), sym("d2")) and
        al_truthy(fixnump(xav_i2(ins))) and
        al_truthy(fixnump(xav_i3(ins))) and
        al_num_eq(al_map_get_or(cs, xav_i3(ins), -1), 7)):
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, (vn | xav_a64_vbit(xav_i2(ins))), al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_at(st0, 13), pf, om), "")
    elif (al_eq(op, sym("tst-bm")) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_equal(xav_i2(ins), 0) and
        al_equal(xav_i3(ins), 2)):
        rn = xav_i1(ins)
        fm = ((xav_bit(rn) | al_map_get_or(om, rn, 0)) if ((rn >= 0) and (rn < 31)) else 0)
        om1 = map_del(map_del(map_del(om, 131), 640), 850)
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), fm, -1, pf, om1), "")
    elif (al_eq(op, sym("cmp-i")) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_equal(xav_i2(ins), 0) and
        al_truthy((
            lambda r:
                (
                    (al_bool((not al_num_eq(al_at(st0, 12), 0))) and al_bool(al_num_eq(r, al_at(st0, 13)))) or
                    (al_bool((r >= 0)) and (al_bool((r < 31)) and al_bool((al_wrap((700 + r)) in om))))
                )
        )(xav_i1(ins)))):
        r = xav_i1(ins)
        fm = (
            al_at(st0, 12)
            if ((not al_num_eq(al_at(st0, 12), 0)) and al_num_eq(r, al_at(st0, 13)))
            else om.get(al_wrap((700 + r)))
        )
        om1 = xav_a64_gc_cmp_slot_om(map_del(map_del(om, 131), 640), op, r, 0)
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), fm, -1, pf, om1), "")
    elif ((al_eq(op, sym("cmp-i")) or al_eq(op, sym("cmn-i"))) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_truthy(fixnump(xav_i2(ins))) and
        (xav_i1(ins) >= 0) and
        (xav_i1(ins) < 26) and
        al_num_eq((xav_i2(ins) & 7), 0)):
        om1 = xav_a64_gc_cmp_slot_om(
            xav_a64_gc_fxv_flag_om(ins, xav_a64_gc_mv_flag_om(ins, om), pf),
            op,
            xav_i1(ins),
            xav_i2(ins)
        )
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), xav_bit(xav_i1(ins)), -1, pf, om1), "")
    elif (al_eq(op, sym("ccmp-i")) and
        (not al_num_eq(al_at(st0, 12), 0)) and
        al_truthy(fixnump(xav_i3(ins))) and
        (xav_i3(ins) >= 0) and
        (xav_i3(ins) <= 15) and
        stringp(xav_i4(ins)) and
        al_truthy((
            lambda ci, cc:
                (
                    (al_bool(al_num_eq(ci, -1)) and (al_equal(cc, "eq") or al_equal(cc, "e"))) or
                    (
                        al_bool((ci <= -4)) and
                        (al_bool((ci >= -19)) and al_bool(al_num_eq(xav_a64_nzcv_cc_eval(cc, al_wrap((-4 - ci))), 0)))
                    )
                )
        )(al_at(st0, 13), xav_i4(ins)))):
        om1 = map_del(map_del(xav_a64_gc_mv_flag_om(ins, om), 640), 850)
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), al_at(st0, 12), al_wrap((-4 - xav_i3(ins))), pf, om1), "")
    elif (al_eq(op, sym("ccmp-i")) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_equal(xav_i2(ins), 0) and
        al_truthy(fixnump(xav_i3(ins))) and
        al_num_eq((xav_i3(ins) & 4), 0) and
        (xav_i1(ins) >= 0) and
        (xav_i1(ins) < 31) and
        (al_wrap((700 + xav_i1(ins))) in om)):
        om1 = map_del(map_del(xav_a64_gc_mv_flag_om(ins, om), 640), 850)
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), om.get(al_wrap((700 + xav_i1(ins)))), -1, pf, om1), "")
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmp-i12")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("cmp-sp")) or al_equal(__xar_k, sym("cmp-r-asr63")) or al_equal(__xar_k, sym("cmp-r-lsl")) or al_equal(__xar_k, sym("cmp-r-lsr")) or al_equal(__xar_k, sym("cmp-r-asr")) or al_equal(__xar_k, sym("cmn-i")) or al_equal(__xar_k, sym("cmn-i12")) or al_equal(__xar_k, sym("ccmp-i")) or al_equal(__xar_k, sym("tst-bm")) or al_equal(__xar_k, sym("tst-bm0")) or al_equal(__xar_k, sym("tst-r")) or al_equal(__xar_k, sym("tst-r-lsl")) or al_equal(__xar_k, sym("tst-r-lsr")) or al_equal(__xar_k, sym("tst-r-asr")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fcmp-s")) or al_equal(__xar_k, sym("fcmp-dd")) else None))(op)):
        om1 = xav_a64_gc_cmp_slot_om(
            xav_a64_gc_fxv_flag_om(ins, xav_a64_gc_mv_flag_om(ins, om), pf),
            op,
            xav_i1(ins),
            xav_i2(ins)
        )
        return (True, xav_a64_gc_mk(al_at(st0, 0), al_at(st0, 1), al_at(st0, 2), al_at(st0, 3), rr, nfx, am, vn, al_at(st0, 8), cs, al_at(st0, 10), al_at(st0, 11), (al_at(st0, 12) if (al_at(st0, 13) >= 0) else 0), (al_at(st0, 13) if (al_at(st0, 13) >= 0) else -2), pf, om1), "")
    elif al_truthy(xav_a64_gc_store_p(ins)):
        _is_st, base, lo, hi = xav_a64_store_span(ins)
        is_fp, boff = xav_a64_gc_fp_base(base, st0)
        if al_truthy(is_fp):
            return xav_a64_gc_step_stk_store(ins, st0, base, al_wrap((boff + lo)), al_wrap((boff + hi)), fn_name, idx)
        else:
            om1 = (om if al_num_eq(base, 28) else xav_a64_gc_orrm_kill_all_stk(map_keys(om), om))
            om2 = (
                map_del(om1, 128)
                if (al_num_eq(base, 28) and (lo < 928) and (hi > 512) and (128 in om1))
                else om1
            )
            om3 = (
                map_del(om2, 129)
                if (al_num_eq(base, 28) and (lo < 232) and (hi > 216) and (129 in om2))
                else om2
            )
            return (True, map_put(st0, 15, om3), "")
    elif (al_eq(op, sym("adr-ldr-x")) and
        al_truthy(fixnump(xav_i1(ins))) and
        stringp(xav_i2(ins)) and
        (not al_num_eq((al_map_get_or(lf, xav_i2(ins), 0) & 256), 0))):
        rd = xav_i1(ins)
        s1 = xav_a64_gc_upd_gpr(st0, rd, True, None, None, None, None, 0, -2)
        return (True, (
            map_put(s1, 15, map_put(al_at(s1, 15), al_wrap((600 + rd)), 1))
            if ((rd >= 0) and (rd < 31))
            else s1
        ), "")
    else:
        return (True, xav_a64_gc_step_gpr(ins, st0), "")

# Delete all keys in `ks` whose bit is set in `wm` from constant map `cs`.
# local
def xav_a64_gc_del_mask(ks: list[Any], cs: XaiIntIntMap, wm: int) -> XaiIntIntMap:
    if (ks is None):
        return cs
    else:
        k = head(ks)
        return xav_a64_gc_del_mask(tail(ks), (map_del(cs, k) if ((k >= 0) and (k < 31) and (not al_num_eq((wm & xav_bit(k)), 0))) else cs), wm)

# Step instructions `[i, lim)` of one basic block for R1-R4 GC-root verification.
# local
def xav_a64_gc_step_blk(imap: list[Any], i: int, lim: int, st: list[Any], meta_ngc: int, sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap, fn_name: str) -> tuple[bool, list[Any], str, bool]:
    if (i >= lim):
        return (True, st, "", None)
    else:
        ins = al_at(imap, i)
        op = head(ins)
        next_brk = (al_bool((al_wrap((i + 1)) < lim)) and al_eq(head(al_at(imap, al_wrap((i + 1)))), sym("brk")))
        if al_eq(op, sym("brk")):
            return (True, st, "", True)
        elif (al_eq(op, sym("bl")) and
            stringp(xav_i1(ins)) and
            al_truthy(xav_a64_trap_lbl_p(xav_i1(ins))) and
            al_truthy(next_brk)):
            return (True, st, "", True)
        else:
            ok, nst, msg = xav_a64_gc_step_inst(ins, st, meta_ngc, sn, ln, lf, fn_name, i)
            if (not al_truthy(ok)):
                return (None, nst, msg, None)
            else:
                return xav_a64_gc_step_blk(imap, al_wrap((i + 1)), lim, nst, meta_ngc, sn, ln, lf, fn_name)

# Refine `st` on a `cbz`-taken / `cbnz`-fallthrough edge: GPR `r` is proven equal to `0` (fixnum 0 = tagged + pfix).
# local
def xav_a64_gc_refine_zero(st: list[Any], r: int) -> list[Any]:
    if ((r < 0) or (r >= 31)):
        return st
    else:
        return xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), xav_a64_gc_bset(al_at(st, 4), r, None), xav_a64_gc_bset(al_at(st, 5), r, None), xav_a64_gc_bset(al_at(st, 6), r, None), al_at(st, 7), al_at(st, 8), map_put(al_at(st, 9), r, 0), al_at(st, 10), al_at(st, 11), al_at(st, 12), al_at(st, 13), xav_a64_gc_bset(al_at(st, 14), r, True), al_at(st, 15))

# Expand fixnum-proven bitmask `rm` across live exact register copies (`om[256+rd] == rs` implies `reg[rd] == reg[rs]`).
# local
def xav_a64_gc_expand_copies(ks: list[Any], om: XaiIntIntMap, rm: int, acc: int) -> int:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if ((k >= 256) and (k < 287)):
            rd = al_wrap((k - 256))
            rs = om.get(k)
            bd = xav_bit(rd)
            bs = xav_bit(rs)
            hit = (al_bool((not al_num_eq((rm & bd), 0))) or al_bool((not al_num_eq((rm & bs), 0))))
            return xav_a64_gc_expand_copies(tail(ks), om, rm, ((acc | (bd | bs)) if al_truthy(hit) else acc))
        else:
            return xav_a64_gc_expand_copies(tail(ks), om, rm, acc)

# Upgrade tagged stack slots aliased to a newly proven-fixnum register (`om[512+r] == off`) to slot kind `3` (`pfix`).
# local
def xav_a64_gc_refine_fx_slots(ks: list[Any], om: XaiIntIntMap, okm: int, sl: XaiIntIntMap) -> XaiIntIntMap:
    if (ks is None):
        return sl
    else:
        k = head(ks)
        if ((k >= 512) and (k < 543) and (not al_num_eq((okm & xav_bit(al_wrap((k - 512)))), 0))):
            w = om.get(k)
            sk = al_map_get_or(sl, w, 2)
            return xav_a64_gc_refine_fx_slots(tail(ks), om, okm, (map_put(sl, w, 3) if al_num_eq(sk, 1) else sl))
        else:
            return xav_a64_gc_refine_fx_slots(tail(ks), om, okm, sl)

# Refine `st` on a fixnum-guard edge (every GPR in bitmask `rm`, its live reg copies, and aliased tagged stack slots).
# local
def xav_a64_gc_refine_fx(st: list[Any], rm: int) -> list[Any]:
    om = al_at(st, 15)
    ks = map_keys(om)
    rm1 = xav_a64_gc_expand_copies(ks, om, rm, rm)
    rm2 = xav_a64_gc_expand_copies(ks, om, rm1, rm1)
    okm = (rm2 & ((al_at(st, 6) | 2080374784) ^ -1))
    if al_num_eq(okm, 0):
        return st
    else:
        return xav_a64_gc_mk(al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), (al_at(st, 4) & (okm ^ -1)), (al_at(st, 5) & (okm ^ -1)), al_at(st, 6), al_at(st, 7), xav_a64_gc_refine_fx_slots(ks, om, okm, al_at(st, 8)), al_at(st, 9), al_at(st, 10), al_at(st, 11), (al_at(st, 12) if (al_at(st, 13) >= 0) else 0), (al_at(st, 13) if (al_at(st, 13) >= 0) else -2), (al_at(st, 14) | okm), om)

# Enqueue successor edge `(tgt-blk . edge-st)` into worklist `(wl . in-map)`.
# local
def xav_a64_gc_push(bi: int, st: list[Any], wl: list[Any], in_m: dict[Any, Any]) -> tuple[list[Any], dict[Any, Any]]:
    if (not (bi in in_m)):
        return (cons(bi, wl), map_put(in_m, bi, st))
    else:
        old = in_m.get(bi)
        mrg = xav_a64_gc_merge(old, st)
        if al_truthy(xav_a64_gc_st_eq_p(old, mrg)):
            return (wl, in_m)
        else:
            return (cons(bi, wl), map_put(in_m, bi, mrg))

# Look up jump table `tlbl` in `jtbls` (`((jtbl-lbl . targets) ...)`), returning its target list or nil.
# local
def xav_a64_gc_find_jtbl(jtbls: list[Any], tlbl: str) -> list[Any]:
    if (jtbls is None):
        return None
    elif (pairp(head(jtbls)) and al_equal(head(head(jtbls)), tlbl)):
        return tail(head(jtbls))
    else:
        return xav_a64_gc_find_jtbl(tail(jtbls), tlbl)

# Enqueue all local jump-table target blocks of `jtbls` (`((jtbl-lbl . targets) ...)`) from `st`.
# local
def xav_a64_gc_push_jtbls(jtbls: list[Any], st: list[Any], l2b: XaiStrIntMap, wl: list[Any], in_m: dict[Any, Any]) -> tuple[list[Any], dict[Any, Any]]:
    if (jtbls is None):
        return (wl, in_m)
    else:
        ent = head(jtbls)
        if (pairp(ent) and pairp(tail(ent))):
            w1, m1 = xav_a64_gc_push_lbls(tail(ent), st, l2b, wl, in_m)
            return xav_a64_gc_push_jtbls(tail(jtbls), st, l2b, w1, m1)
        else:
            return xav_a64_gc_push_jtbls(tail(jtbls), st, l2b, wl, in_m)

# Enqueue each label in `lbls` present in `l2b`.
# local
def xav_a64_gc_push_lbls(lbls: list[Any], st: list[Any], l2b: XaiStrIntMap, wl: list[Any], in_m: dict[Any, Any]) -> tuple[list[Any], dict[Any, Any]]:
    if (lbls is None):
        return (wl, in_m)
    else:
        bi = al_map_get_or(l2b, xav_lbl_key(head(lbls)), -1)
        if (bi >= 0):
            w1, m1 = xav_a64_gc_push(bi, st, wl, in_m)
            return xav_a64_gc_push_lbls(tail(lbls), st, l2b, w1, m1)
        else:
            return xav_a64_gc_push_lbls(tail(lbls), st, l2b, wl, in_m)

# Refine `st1` on a `cbz`-taken / `cbnz`-fallthrough edge for register `br` (zero + GPR/stack-slot tag-test).
# local
def xav_a64_gc_refine_cbz(st1: list[Any], br, cfxm: int, cinv: int) -> list[Any]:
    if (not al_truthy(fixnump(br))):
        return st1
    else:
        s0 = xav_a64_gc_refine_zero(st1, br)
        tfm = (cfxm if ((cinv >= 0) and al_num_eq(br, cinv) and (not al_num_eq(cfxm, 0))) else (al_map_get_or(al_at(st1, 15), al_wrap((700 + br)), 0) if ((br >= 0) and (br < 31)) else 0))
        s1 = (xav_a64_gc_refine_fx(s0, tfm) if (not al_num_eq(tfm, 0)) else s0)
        if ((br >= 0) and (br < 31) and (al_wrap((800 + br)) in al_at(s1, 15))):
            return xav_a64_gc_refine_slot_pfix(s1, (al_at(s1, 15)).get(al_wrap((800 + br))))
        else:
            return s1

# Worklist CFG fixpoint for AArch64 GC-root value-kind R1-R4 verification on one function.
# local
def xav_a64_gc_wl(wl: list[Any], in_m: dict[Any, Any], bmap: list[Any], imap: list[Any], l2b: XaiStrIntMap, jtbls: list[Any], meta_ngc: int, sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap, fn_name: str, steps: int, lim: int) -> tuple[bool, str]:
    if (wl is None):
        return (True, "OK")
    elif (steps >= lim):
        return (None, (fn_name + ": AArch64 R1-R4 GC-root verifier worklist limit exceeded"))
    else:
        bi = head(wl)
        rest = tail(wl)
        st = in_m.get(bi)
        br = al_at(bmap, bi)
        s = head(br)
        e = tail(br)
        last_i = al_wrap((e - 1))
        last_ins = (al_at(imap, last_i) if (last_i >= s) else None)
        top = (head(last_ins) if pairp(last_ins) else None)
        is_term = (lambda __xar_k: (True if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("brk")) else None))(top)
        body_end = (last_i if al_truthy(is_term) else e)
        ok, st1, msg, dead = xav_a64_gc_step_blk(imap, s, body_end, st, meta_ngc, sn, ln, lf, fn_name)
        if (not al_truthy(ok)):
            return (None, msg)
        elif al_truthy(dead):
            return xav_a64_gc_wl(rest, in_m, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
        elif (not al_truthy(is_term)):
            if (al_wrap((bi + 1)) < al_len(bmap)):
                w1, m1 = xav_a64_gc_push(al_wrap((bi + 1)), st1, rest, in_m)
                return xav_a64_gc_wl(w1, m1, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
            else:
                return xav_a64_gc_wl(rest, in_m, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
        elif (al_eq(top, sym("ret")) or al_eq(top, sym("brk"))):
            return xav_a64_gc_wl(rest, in_m, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
        elif al_eq(top, sym("br")):
            is_jt, tlbl, _jr = xav_a64_match_jtbl_br(imap, s, last_i, xav_i1(last_ins))
            tgts = (xav_a64_gc_find_jtbl(jtbls, tlbl) if (al_truthy(is_jt) and stringp(tlbl)) else None)
            w1, m1 = (
    xav_a64_gc_push_lbls(tgts, st1, l2b, rest, in_m)
    if pairp(tgts)
    else xav_a64_gc_push_jtbls(jtbls, st1, l2b, rest, in_m)
)
            return xav_a64_gc_wl(w1, m1, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
        elif al_eq(top, sym("b")):
            ti = al_map_get_or(l2b, xav_lbl_key(xav_i1(last_ins)), -1)
            if (ti >= 0):
                w1, m1 = xav_a64_gc_push(ti, st1, rest, in_m)
                return xav_a64_gc_wl(w1, m1, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
            else:
                return xav_a64_gc_wl(rest, in_m, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)
        else:
            tgt = (xav_i3(last_ins) if (al_eq(top, sym("tbz")) or al_eq(top, sym("tbnz"))) else xav_i2(last_ins))
            ti = al_map_get_or(l2b, xav_lbl_key(tgt), -1)
            cfxm = al_at(st1, 12)
            cinv = al_at(st1, 13)
            cc = (xav_i1(last_ins) if al_eq(top, sym("bcond")) else "")
            eq_p = (al_equal(cc, "eq") or al_equal(cc, "e"))
            ne_p = al_equal(cc, "ne")
            cc_ev = (
                xav_a64_nzcv_cc_eval(cc, al_wrap((-4 - cinv)))
                if (al_eq(top, sym("bcond")) and (cinv <= -4) and (cinv >= -19) and (not al_num_eq(cfxm, 0)))
                else -1
            )
            st_t = xav_a64_gc_bcond_slot_pfix(
                xav_a64_gc_fxv_bcond(
                    (xav_a64_gc_refine_fx(st1, cfxm) if (al_eq(top, sym("bcond")) and
                        al_truthy(eq_p) and
                        al_num_eq(cinv, -1) and
                        (not al_num_eq(cfxm, 0))) else (xav_a64_gc_refine_fx(st1, cfxm) if al_num_eq(cc_ev, 0) else (xav_a64_gc_refine_cbz(st1, xav_i1(last_ins), cfxm, cinv) if al_eq(top, sym("cbz")) else (xav_a64_gc_refine_fx(st1, (al_at(st1, 15)).get(al_wrap((750 + xav_i1(last_ins))))) if (al_eq(top, sym("cbnz")) and
                        al_truthy(fixnump(xav_i1(last_ins))) and
                        (xav_i1(last_ins) >= 0) and
                        (xav_i1(last_ins) < 31) and
                        (al_wrap((750 + xav_i1(last_ins))) in al_at(st1, 15))) else st1)))),
                    cc,
                    True
                ),
                top,
                eq_p
            )
            st_f = xav_a64_gc_bcond_slot_pfix(
                xav_a64_gc_fxv_bcond(
                    (xav_a64_gc_refine_fx(st1, cfxm) if (al_eq(top, sym("bcond")) and
                        al_truthy(ne_p) and
                        al_num_eq(cinv, -1) and
                        (not al_num_eq(cfxm, 0))) else (xav_a64_gc_refine_fx(st1, cfxm) if al_num_eq(cc_ev, 1) else (xav_a64_gc_refine_cbz(st1, xav_i1(last_ins), cfxm, cinv) if al_eq(top, sym("cbnz")) else (xav_a64_gc_refine_fx(st1, (al_at(st1, 15)).get(al_wrap((750 + xav_i1(last_ins))))) if (al_eq(top, sym("cbz")) and
                        al_truthy(fixnump(xav_i1(last_ins))) and
                        (xav_i1(last_ins) >= 0) and
                        (xav_i1(last_ins) < 31) and
                        (al_wrap((750 + xav_i1(last_ins))) in al_at(st1, 15))) else st1)))),
                    cc,
                    None
                ),
                top,
                ne_p
            )
            w1, m1 = (xav_a64_gc_push(ti, st_t, rest, in_m) if (ti >= 0) else (rest, in_m))
            w2, m2 = (
    xav_a64_gc_push(al_wrap((bi + 1)), st_f, w1, m1)
    if (al_wrap((bi + 1)) < al_len(bmap))
    else (w1, m1)
)
            return xav_a64_gc_wl(w2, m2, bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, al_wrap((steps + 1)), lim)

# Verify R1-R4 GC-root value-kind invariants on one AArch64 MIR function entry `fent`.
# local
def xav_a64_gc_verify_fn(fent: list[Any], lmod, cfg, sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap) -> tuple[bool, str]:
    fn_name = nth(0, fent)
    meta_ngc = nth(1, fent)
    insts = nth(4, fent)
    jtbls = (nth(5, fent) if (xav_list_len(fent) >= 6) else None)
    imap = (nth(0, cfg) if pairp(cfg) else vec(*insts))
    ix = (None if pairp(cfg) else xav_a64_index_loop(insts, 0, 0, 0, None, None, {}, {}))
    bmap = (nth(1, cfg) if pairp(cfg) else vec(*(nth(0, ix))))
    l2b = (nth(3, cfg) if pairp(cfg) else nth(1, ix))
    nb = al_len(bmap)
    epfix, expfix = xav_a64_gc_entry_pfix(fent, lmod)
    return xav_a64_gc_wl([0], map_put({}, 0, xav_a64_gc_entry_st(epfix, expfix)), bmap, imap, l2b, jtbls, meta_ngc, sn, ln, lf, fn_name, 0, al_wrap((256 + al_wrap((nb * 32)))))

# Verify R1-R4 GC-root value-kind invariants across all AArch64 MIR functions in `mir-fns`.
def xav_a64_gc_r14_verify_mod(mir_fns: list[Any], lmod, cfgm: dict[Any, Any], strict_noalloc: XaiStrSet) -> tuple[bool, str]:
    ln = xav_a64_gc_local_nogc(mir_fns, cfgm, strict_noalloc)
    lf = xav_a64_gc_add_fixvecs(mir_fns, lmod, xav_a64_gc_local_fixret(mir_fns, lmod))
    return xav_a64_gc_verify_mod_loop(mir_fns, lmod, cfgm, strict_noalloc, ln, lf)

# Loop verifying every function in `fents` under `xav-a64-gc-verify-fn`.
# local
def xav_a64_gc_verify_mod_loop(fents: list[Any], lmod, cfgm: dict[Any, Any], sn: XaiStrSet, ln: XaiStrSet, lf: XaiStrIntMap) -> tuple[bool, str]:
    if (fents is None):
        return (True, "OK")
    else:
        fe = head(fents)
        nm = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else "")
        ok, msg = xav_a64_gc_verify_fn(fe, lmod, al_map_get_or(cfgm, nm, None), sn, ln, lf)
        if (not al_truthy(ok)):
            return (None, msg)
        else:
            return xav_a64_gc_verify_mod_loop(tail(fents), lmod, cfgm, sn, ln, lf)

