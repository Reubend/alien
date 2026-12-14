# [Alien pure view (python) | 33 fns, 0 structs | 1 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# The 32-bit word at offset `i` of `s`.
def xa_dwa_word(s, i):
    return (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24)))))

# Sign-extend the low `n` bits of `v`.
def xa_dwa_sext(v, n):
    m = al_wrap((1 << (al_wrap((n - 1)) & 63)))
    if al_num_eq((v & m), 0):
        return v
    else:
        return al_wrap((v - al_wrap((m << 1))))

# Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`.
def xa_dwa_branch(w, k, lo, n):
    return xa_dwc_pk(
        4,
        k,
        al_wrap((al_wrap((4 * xa_dwa_sext(((w >> (lo & 63)) & al_wrap((al_wrap((1 << (n & 63))) - 1))), n))) - 4))
    )

# Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set.
def xa_dwa_addsub_imm(w):
    imm = ((w >> 10) & 4095)
    if al_num_eq((w & 4194304), 0):
        return imm
    else:
        return al_wrap((imm << 12))

# Classify a branch, exception or system word, or nil when it is none of them.
def xa_dwa_cls_branch(w):
    if al_num_eq((w & 4227858432), 335544320):
        return xa_dwa_branch(w, 9, 0, 26)
    elif al_num_eq((w & 4227858432), 2483027968):
        return xa_dwa_branch(w, 18, 0, 26)
    elif al_num_eq((w & 4278190096), 1409286144):
        return xa_dwa_branch(w, 10, 5, 19)
    elif al_num_eq((w & 2113929216), 872415232):
        return xa_dwa_branch(w, 10, 5, 19)
    elif al_num_eq((w & 2113929216), 905969664):
        return xa_dwa_branch(w, 10, 5, 14)
    elif al_num_eq((w & 4294966303), 3592355840):
        return xa_dwc_pk(4, 11, 0)
    elif al_num_eq((w & 4294966303), 3594452992):
        return xa_dwc_pk(4, 18, xa_dwc_no_target())
    elif al_num_eq((w & 4294966303), 3596550144):
        return xa_dwc_pk(4, 8, 0)
    elif al_num_eq((w & 4292870175), 3558866944):
        return xa_dwc_pk(4, 12, 0)
    elif al_num_eq((w >> 16), 0):
        return xa_dwc_pk(4, 12, 0)
    else:
        return None

# Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
# other write to sp (kind 13) or to x29 (kind 14), or nil.
def xa_dwa_cls_imm(w):
    rd = (w & 31)
    if al_num_eq(w, 2432697341):
        return xa_dwc_pk(4, 5, 0)
    elif al_num_eq(w, 2432697279):
        return xa_dwc_pk(4, 6, 0)
    elif al_num_eq((w & 4286579711), 3506439167):
        return xa_dwc_pk(4, 3, xa_dwa_addsub_imm(w))
    elif al_num_eq((w & 4286579711), 2432697343):
        return xa_dwc_pk(4, 4, xa_dwa_addsub_imm(w))
    elif (al_num_eq((w & 520093696), 285212672) and al_num_eq((w & 536870912), 0) and al_num_eq(rd, 31)):
        return xa_dwc_pk(4, 13, 0)
    elif (al_num_eq((w & 528482304), 301989888) and
        (not al_num_eq((w & 1610612736), 1610612736)) and
        al_num_eq(rd, 31)):
        return xa_dwc_pk(4, 13, 0)
    elif (al_num_eq((w & 469762048), 268435456) and al_num_eq(rd, 29)):
        return xa_dwc_pk(4, 14, 0)
    else:
        return None

# True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`).
def xa_dwa_ldst_wb_p(w, pair):
    if al_truthy(pair):
        return (
            al_bool((not al_num_eq((w & 25165824), 16777216))) and
            al_bool((not al_num_eq((w & 25165824), 0)))
        )
    else:
        return (
            (
                al_bool(al_num_eq((w & 989855744), 939524096)) and
                (al_bool(al_num_eq((w & 2097152), 0)) and al_bool(al_num_eq((w & 1024), 1024)))
            ) or
            al_bool(al_num_eq((w & 991955968), 941624320))
        )

# True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
# accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
def xa_dwa_ldst_writes_x29_p(w, pair):
    rt = (w & 31)
    rt2 = ((w >> 10) & 31)
    rs = ((w >> 16) & 31)
    v = al_bool((not al_num_eq((w & 67108864), 0)))
    load = al_bool((not al_num_eq((w & 4194304), 0)))
    if al_truthy(v):
        return None
    elif al_truthy(pair):
        return ((al_bool(al_num_eq(rt, 29)) or al_bool(al_num_eq(rt2, 29))) if al_truthy(load) else None)
    elif al_num_eq((w & 1056964608), 134217728):
        if al_num_eq((w & 10485760), 10485760):
            return al_bool(al_num_eq(rs, 29))
        elif al_num_eq((w & 2157969408), 2097152):
            return al_bool(al_num_eq((rs & 30), 28))
        elif al_truthy(load):
            return (
                al_bool(al_num_eq(rt, 29)) or
                (al_bool((not al_num_eq((w & 2097152), 0))) and al_bool(al_num_eq(rt2, 29)))
            )
        else:
            return al_bool(al_num_eq(rs, 29))
    elif (not al_num_eq(rt, 29)):
        return None
    elif al_num_eq((w & 1006632960), 939524096):
        return (
            al_bool((not al_num_eq((w & 12582912), 0))) or
            (
                al_bool(al_num_eq((w & 991955968), 941621248)) or
                al_bool(al_num_eq((w & 991953920), 941622272))
            )
        )
    elif al_num_eq((w & 1056964608), 419430400):
        return al_bool((not al_num_eq((w & 12582912), 0)))
    elif al_num_eq((w & 1006632960), 402653184):
        return al_bool((not al_num_eq((w >> 30), 3)))
    else:
        return None

# True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
# conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
def xa_dwa_fp_writes_gpr_p(w):
    opc = ((w >> 16) & 7)
    if al_num_eq((w & 1595997184), 505413632):
        return (
            al_bool((opc < 2)) or
            (al_bool(al_num_eq(opc, 4)) or (al_bool(al_num_eq(opc, 5)) or al_bool(al_num_eq(opc, 6))))
        )
    elif al_num_eq((w & 1595932672), 503316480):
        return al_bool((opc < 2))
    else:
        return (
            al_bool(al_num_eq((w & 3219192832), 234892288)) or
            al_bool(al_num_eq((w & 3219192832), 234896384))
        )

# Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
# write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
def xa_dwa_cls_ldst(w):
    rt = (w & 31)
    rn = ((w >> 5) & 31)
    rt2 = ((w >> 10) & 31)
    rs = ((w >> 16) & 31)
    if ((not al_num_eq(rn, 31)) and
        (not al_num_eq(rn, 29)) and
        (not al_num_eq(rt, 29)) and
        (not al_num_eq(rt2, 29)) and
        (not al_num_eq((rs & 30), 28))):
        return None
    else:
        pair = al_bool(al_num_eq((w & 973078528), 671088640))
        wb = (xa_dwa_ldst_wb_p(w, pair) if (al_num_eq(rn, 29) or al_num_eq(rn, 31)) else None)
        w_fp = al_or(
            (wb if al_num_eq(rn, 29) else None),
            lambda: (
                xa_dwa_ldst_writes_x29_p(w, pair)
                if (al_num_eq(rt, 29) or al_num_eq(rt2, 29) or al_num_eq((rs & 30), 28))
                else None
            )
        )
        w_sp = (wb if al_num_eq(rn, 31) else None)
        if al_num_eq((w & 4290805759), 2843769853):
            return xa_dwc_pk(4, 19, al_wrap((-8 * xa_dwa_sext(((w >> 15) & 127), 7))))
        elif al_num_eq((w & 4290805759), 2831186941):
            return xa_dwc_pk(4, 20, al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7))))
        elif (al_truthy(w_fp) and al_truthy(w_sp)):
            return xa_dwc_pk(4, 15, 0)
        elif al_truthy(w_fp):
            return xa_dwc_pk(4, 14, 0)
        elif al_truthy(w_sp):
            return xa_dwc_pk(4, 13, 0)
        else:
            return None

# Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`).
def xa_dwa_decode(s, i, end):
    if (al_wrap((i + 4)) > end):
        return 0
    else:
        w = xa_dwa_word(s, i)
        op0 = ((w >> 25) & 15)
        if al_num_eq((op0 & 14), 10):
            b = xa_dwa_cls_branch(w)
            if (b is None):
                return xa_dwc_pk(4, 0, 0)
            else:
                return b
        elif al_num_eq((op0 & 14), 8):
            b = xa_dwa_cls_imm(w)
            if (b is None):
                return xa_dwc_pk(4, 0, 0)
            else:
                return b
        elif al_num_eq((op0 & 5), 4):
            b = xa_dwa_cls_ldst(w)
            if (b is None):
                return xa_dwc_pk(4, 0, 0)
            else:
                return b
        elif (al_num_eq((op0 & 7), 5) and al_num_eq((w & 31), 29)):
            return xa_dwc_pk(4, 14, 0)
        elif (al_num_eq((op0 & 7), 7) and al_num_eq((w & 31), 29) and al_truthy(xa_dwa_fp_writes_gpr_p(w))):
            return xa_dwc_pk(4, 14, 0)
        else:
            if al_num_eq((w >> 16), 0):
                return xa_dwc_pk(4, 12, 0)
            else:
                return xa_dwc_pk(4, 0, 0)

# Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
# `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
# branch landing on the `bl` or `ldp`.
def xa_dwa_mark_call_brackets(evs, fnlen, tgts, acc):
    if (evs is None):
        return reverse(acc)
    else:
        e0 = head(evs)
        r1 = tail(evs)
        e1 = (head(r1) if pairp(r1) else None)
        r2 = (tail(r1) if pairp(r1) else None)
        e2 = (head(r2) if pairp(r2) else None)
        p0 = head(e0)
        pk0 = tail(e0)
        if (pairp(e1) and
            pairp(e2) and
            al_num_eq(xa_dwc_pk_kind(pk0), 19) and
            al_num_eq(xa_dwc_pk_arg(pk0), 16) and
            al_num_eq(head(e1), al_wrap((p0 + 4))) and
            al_num_eq(xa_dwc_pk_kind(tail(e1)), 18) and
            (xa_dwc_ev_target(e1, fnlen, True) < 0) and
            (not al_truthy(xa_dwc_cs_target_in_p(tgts, al_wrap((p0 + 4))))) and
            al_num_eq(head(e2), al_wrap((p0 + 8))) and
            al_num_eq(xa_dwc_pk_kind(tail(e2)), 20) and
            al_num_eq(xa_dwc_pk_arg(tail(e2)), 16) and
            (not al_truthy(xa_dwc_cs_target_in_p(tgts, al_wrap((p0 + 8)))))):
            return xa_dwa_mark_call_brackets(tail(r2), fnlen, tgts, cons(cons(head(e2), xa_dwc_pk(4, 22, 16)), cons(e1, cons(e0, acc))))
        else:
            return xa_dwa_mark_call_brackets(r1, fnlen, tgts, cons(e0, acc))

# True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28).
def xa_dwa_cs_reg_p(r):
    return (al_bool((r >= 19)) and al_bool((r <= 28)))

# True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
# shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
def xa_dwa_pre_clean_p(s, off, i, end):
    if (i >= end):
        return True
    else:
        eff = xa_dwl_effect_a64(xa_dwa_word(s, al_wrap((off + i))))
        k = head(eff)
        if (al_num_eq(k, 3) or al_num_eq(k, 4)):
            return None
        elif (al_num_eq(k, 1) and (not al_num_eq((head(tail(eff)) & 536346624), 0))):
            return None
        elif (al_num_eq(k, 2) and al_truthy(xa_dwa_cs_reg_p(head(tail(eff))))):
            return None
        else:
            return xa_dwa_pre_clean_p(s, off, al_wrap((i + 4)), end)

# First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
# (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
def xa_dwa_find_stp(evs):
    if (evs is None):
        return None
    elif al_truthy((
        lambda pk:
            (
                al_bool(al_num_eq(xa_dwc_pk_kind(pk), 19)) and
                (al_bool((xa_dwc_pk_arg(pk) > 0)) and al_bool(al_num_eq((xa_dwc_pk_arg(pk) & 7), 0)))
            )
    )(tail(head(evs)))):
        r1 = tail(evs)
        r2 = (tail(r1) if pairp(r1) else None)
        if (pairp(r2) and
            al_num_eq(xa_dwc_pk_kind(tail(head(r2))), 22) and
            al_num_eq(head(head(r2)), al_wrap((head(head(evs)) + 8)))):
            return xa_dwa_find_stp(tail(r2))
        else:
            return head(evs)
    else:
        return xa_dwa_find_stp(tail(evs))

# True when CFA slot `slot` already holds a recorded callee-saved register in `acc`.
def xa_dwa_cs_slot_used_p(acc, slot):
    if (acc is None):
        return None
    elif al_num_eq(tail(head(acc)), slot):
        return True
    else:
        return xa_dwa_cs_slot_used_p(tail(acc), slot)

# Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
# 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
def xa_dwa_cs_rec(r, slot, p, dirty, st):
    if al_eq(st, sym("clobber")):
        return sym("clobber")
    else:
        seen = al_at(st, 0)
        acc = al_at(st, 1)
        if al_truthy(xa_dwa_cs_slot_used_p(acc, slot)):
            return sym("clobber")
        elif (al_truthy(xa_dwa_cs_reg_p(r)) and
            (slot > 0) and
            al_num_eq((slot & 7), 0) and
            al_num_eq((seen & al_wrap((1 << (r & 63)))), 0) and
            al_num_eq((dirty & al_wrap((1 << (r & 63)))), 0)):
            return [(seen | al_wrap((1 << (r & 63)))), cons(cons(r, slot), acc), p]
        else:
            return st

# Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
# (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
def xa_dwa_cs_store(w, p, fp_d, sp_d, dirty, st):
    rt = (w & 31)
    rt2 = ((w >> 10) & 31)
    if ((fp_d > 0) and al_num_eq((w & 4290773984), 2835350432)):
        doff = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)))
        return xa_dwa_cs_rec(rt2, al_wrap((fp_d - al_wrap((doff + 8)))), p, dirty, xa_dwa_cs_rec(rt, al_wrap((fp_d - doff)), p, dirty, st))
    elif ((fp_d > 0) and al_num_eq((w & 4292874208), 4160750496)):
        return xa_dwa_cs_rec(rt, al_wrap((fp_d - xa_dwa_sext(((w >> 12) & 511), 9))), p, dirty, st)
    elif ((fp_d > 0) and al_num_eq((w & 4290773984), 4177527712)):
        return xa_dwa_cs_rec(rt, al_wrap((fp_d - al_wrap((8 * ((w >> 10) & 4095))))), p, dirty, st)
    elif ((sp_d > 0) and al_num_eq((w & 4290773984), 2835350496)):
        doff = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)))
        return xa_dwa_cs_rec(rt2, al_wrap((sp_d - al_wrap((doff + 8)))), p, dirty, xa_dwa_cs_rec(rt, al_wrap((sp_d - doff)), p, dirty, st))
    elif ((sp_d > 0) and al_num_eq((w & 4290773984), 4177527776)):
        return xa_dwa_cs_rec(rt, al_wrap((sp_d - al_wrap((8 * ((w >> 10) & 4095))))), p, dirty, st)
    elif ((sp_d > 0) and al_num_eq((w & 4292874208), 4160750560)):
        return xa_dwa_cs_rec(rt, al_wrap((sp_d - xa_dwa_sext(((w >> 12) & 511), 9))), p, dirty, st)
    else:
        return None

# Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
# tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
def xa_dwa_cs_walk(s, off, fnlen, p, fp_d, sp_d, tgts, left, dirty, st):
    if ((p >= fnlen) or (left <= 0) or al_truthy(xa_dwc_cs_target_in_p(tgts, p))):
        if (al_at(st, 1) is None):
            return None
        else:
            return cons(reverse(al_at(st, 1)), al_at(st, 2))
    else:
        w = xa_dwa_word(s, al_wrap((off + p)))
        st1 = xa_dwa_cs_store(w, p, fp_d, sp_d, dirty, st)
        if al_eq(st1, sym("clobber")):
            return None
        elif (not (st1 is None)):
            return xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, sp_d, tgts, al_wrap((left - 1)), dirty, st1)
        elif al_num_eq((w & 4286579711), 3506439167):
            return xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, (-1 if (sp_d < 0) else al_wrap((sp_d + xa_dwa_addsub_imm(w)))), tgts, al_wrap((left - 1)), dirty, st)
        elif al_num_eq((w & 4286579711), 2432697343):
            imm = xa_dwa_addsub_imm(w)
            return xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, (-1 if (sp_d < imm) else al_wrap((sp_d - imm))), tgts, al_wrap((left - 1)), dirty, st)
        elif al_num_eq((w & 4292871167), 3407873023):
            return xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, -1, tgts, al_wrap((left - 1)), dirty, st)
        else:
            pk = xa_dwa_decode(s, al_wrap((off + p)), al_wrap((off + fnlen)))
            eff = (xa_dwl_effect_a64(w) if al_num_eq(xa_dwc_pk_kind(pk), 0) else [4])
            ek = head(eff)
            if (al_num_eq(ek, 0) or al_num_eq(ek, 3) or al_num_eq(ek, 4)):
                if (al_at(st, 1) is None):
                    return None
                else:
                    return cons(reverse(al_at(st, 1)), al_at(st, 2))
            else:
                wmask = (head(tail(eff)) if al_num_eq(ek, 1) else xa_dwl_a64_bit(head(tail(eff))))
                if (not al_num_eq((wmask & 536870912), 0)):
                    if (al_at(st, 1) is None):
                        return None
                    else:
                        return cons(reverse(al_at(st, 1)), al_at(st, 2))
                else:
                    return xa_dwa_cs_walk(s, off, fnlen, al_wrap((p + 4)), fp_d, sp_d, tgts, al_wrap((left - 1)), (dirty | (wmask & 536346624)), st)

# Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
# or nil when none exist or the prologue is unsafe.
def xa_dwa_cs_scan(s, off, fnlen, evs, tgts):
    stp = xa_dwa_find_stp(evs)
    if (stp is None):
        return None
    else:
        p0 = head(stp)
        n = xa_dwc_pk_arg(tail(stp))
        if (not al_truthy(xa_dwa_pre_clean_p(s, off, 0, p0))):
            return None
        else:
            p1 = al_wrap((p0 + 4))
            has_fp = (
                al_bool((p1 < fnlen)) and
                (
                    al_bool((not al_truthy(xa_dwc_cs_target_in_p(tgts, p1)))) and
                    al_bool(al_num_eq(xa_dwa_word(s, al_wrap((off + p1))), 2432697341))
                )
            )
            return xa_dwa_cs_walk(s, off, fnlen, (al_wrap((p0 + 8)) if al_truthy(has_fp) else p1), (n if al_truthy(has_fp) else -1), n, tgts, 48, 0, [0, None, -1])

# Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order.
def xa_dwa_cs_mark(evs, p, acc):
    if (evs is None):
        return reverse(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc))
    elif al_num_eq(head(head(evs)), p):
        return xa_obj_wasm_bs(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc), tail(evs))
    elif (head(head(evs)) > p):
        return xa_obj_wasm_bs(cons(cons(p, xa_dwc_pk(4, 21, 0)), acc), evs)
    else:
        return xa_dwa_cs_mark(tail(evs), p, cons(head(evs), acc))

# Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
# followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
def xa_dwa_ffi_find_pro(s, off, fnlen, p):
    if (al_wrap((p + 44)) > fnlen):
        return None
    else:
        w = xa_dwa_word(s, al_wrap((off + p)))
        if al_num_eq((w & 4286579711), 3506439167):
            fsz = xa_dwa_addsub_imm(w)
            if ((fsz >= 416) and al_num_eq((fsz & 15), 0)):
                sv = xa_dwa_ffi_scan_saves(s, off, fnlen, al_wrap((p + 4)), fsz, 0, 0, None)
                if (not (sv is None)):
                    return [p, fsz, sv]
                else:
                    return xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))
            else:
                return xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))
        else:
            return xa_dwa_ffi_find_pro(s, off, fnlen, al_wrap((p + 4)))

# True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`).
def xa_dwa_ffi_gpr_p(r):
    return (al_bool((r >= 19)) and al_bool((r <= 30)))

# True when `r` is a C callee-saved AArch64 FPR (`d8..d15`).
def xa_dwa_ffi_fpr_p(r):
    return (al_bool((r >= 8)) and al_bool((r <= 15)))

# Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
# Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
def xa_dwa_ffi_scan_saves(s, off, fnlen, p, fsz, gmask, fmask, acc):
    if (al_num_eq(gmask, 4095) and al_num_eq(fmask, 255)):
        return reverse(acc)
    elif (al_wrap((p + 4)) >= fnlen):
        return None
    else:
        w = xa_dwa_word(s, al_wrap((off + p)))
        hi = (w & 4290773984)
        rt = (w & 31)
        rt2 = ((w >> 10) & 31)
        p1 = al_wrap((p + 4))
        if (al_num_eq(hi, 2835350496) and
            al_truthy(xa_dwa_ffi_gpr_p(rt)) and
            al_truthy(xa_dwa_ffi_gpr_p(rt2))):
            so = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)))
            s1 = al_wrap((fsz - so))
            s2 = al_wrap((fsz - al_wrap((so + 8))))
            if ((so >= 0) and (s2 > 0) and al_num_eq((s1 & 7), 0)):
                return xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, (gmask | (al_wrap((1 << (al_wrap((rt - 19)) & 63))) | al_wrap((1 << (al_wrap((rt2 - 19)) & 63))))), fmask, cons(cons(p1, cons(rt2, s2)), cons(cons(p1, cons(rt, s1)), acc)))
            else:
                return None
        elif (al_num_eq(hi, 1828717536) and
            al_truthy(xa_dwa_ffi_fpr_p(rt)) and
            al_truthy(xa_dwa_ffi_fpr_p(rt2))):
            so = al_wrap((8 * xa_dwa_sext(((w >> 15) & 127), 7)))
            s1 = al_wrap((fsz - so))
            s2 = al_wrap((fsz - al_wrap((so + 8))))
            if ((so >= 0) and (s2 > 0) and al_num_eq((s1 & 7), 0)):
                return xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, gmask, (fmask | (al_wrap((1 << (al_wrap((rt - 8)) & 63))) | al_wrap((1 << (al_wrap((rt2 - 8)) & 63))))), cons(cons(p1, cons(al_wrap((64 + rt2)), s2)), cons(cons(p1, cons(al_wrap((64 + rt)), s1)), acc)))
            else:
                return None
        elif (al_num_eq(hi, 4177527776) and al_truthy(xa_dwa_ffi_gpr_p(rt))):
            slot = al_wrap((fsz - al_wrap((8 * ((w >> 10) & 4095)))))
            if ((slot > 0) and al_num_eq((slot & 7), 0)):
                return xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, (gmask | al_wrap((1 << (al_wrap((rt - 19)) & 63)))), fmask, cons(cons(p1, cons(rt, slot)), acc))
            else:
                return None
        elif (al_num_eq(hi, 4244636640) and al_truthy(xa_dwa_ffi_fpr_p(rt))):
            slot = al_wrap((fsz - al_wrap((8 * ((w >> 10) & 4095)))))
            if ((slot > 0) and al_num_eq((slot & 7), 0)):
                return xa_dwa_ffi_scan_saves(s, off, fnlen, p1, fsz, gmask, (fmask | al_wrap((1 << (al_wrap((rt - 8)) & 63)))), cons(cons(p1, cons(al_wrap((64 + rt)), slot)), acc))
            else:
                return None
        else:
            return None

# Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
# Returns ascending `(after-off . dwreg)` list or nil.
def xa_dwa_ffi_scan_loads(s, off, p, acc):
    if (p < 0):
        return acc
    else:
        w = xa_dwa_word(s, al_wrap((off + p)))
        hi = (w & 4290773984)
        rt = (w & 31)
        rt2 = ((w >> 10) & 31)
        p1 = al_wrap((p + 4))
        if (al_num_eq(hi, 2839544800) and
            al_truthy(xa_dwa_ffi_gpr_p(rt)) and
            al_truthy(xa_dwa_ffi_gpr_p(rt2))):
            return xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, rt), cons(cons(p1, rt2), acc)))
        elif (al_num_eq(hi, 1832911840) and
            al_truthy(xa_dwa_ffi_fpr_p(rt)) and
            al_truthy(xa_dwa_ffi_fpr_p(rt2))):
            return xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, al_wrap((64 + rt))), cons(cons(p1, al_wrap((64 + rt2))), acc)))
        elif (al_num_eq(hi, 4181722080) and al_truthy(xa_dwa_ffi_gpr_p(rt))):
            return xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, rt), acc))
        elif (al_num_eq(hi, 4248830944) and al_truthy(xa_dwa_ffi_fpr_p(rt))):
            return xa_dwa_ffi_scan_loads(s, off, al_wrap((p - 4)), cons(cons(p1, al_wrap((64 + rt))), acc))
        else:
            return acc

# Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`.
def xa_dwa_ffi_emit_off(r, slot, ops):
    f = al_wrap((slot // 8))
    if (r < 64):
        return xa_dwc_uleb(f, cons((128 | r), ops))
    else:
        return xa_dwc_uleb(f, xa_dwc_uleb(r, cons(5, ops)))

# Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`.
def xa_dwa_ffi_emit_res(r, ops):
    if (r < 64):
        return cons((192 | r), ops)
    else:
        return xa_dwc_uleb(r, cons(6, ops))

# Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`.
def xa_dwa_ffi_emit_saves(saves, loc, ops):
    if (saves is None):
        return cons(loc, ops)
    else:
        sv = head(saves)
        p = head(sv)
        ops1 = xa_dwa_ffi_emit_off(head(tail(sv)), tail(tail(sv)), xa_dwc_emit_advance((al_wrap((p - loc)) >> 2), ops))
        return xa_dwa_ffi_emit_saves(tail(saves), p, ops1)

# Emit restore rows `(off . dwreg)` onto `(loc . ops)`.
def xa_dwa_ffi_emit_loads(loads, loc, ops):
    if (loads is None):
        return cons(loc, ops)
    else:
        ld = head(loads)
        p = head(ld)
        ops1 = xa_dwa_ffi_emit_res(tail(ld), xa_dwc_emit_advance((al_wrap((p - loc)) >> 2), ops))
        return xa_dwa_ffi_emit_loads(tail(loads), p, ops1)

# Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
def xa_dwa_ffi_fn_ops(s, off, fnlen):
    if ((fnlen < 96) or (not al_num_eq((fnlen & 3), 0))):
        return None
    else:
        pro = xa_dwa_ffi_find_pro(s, off, fnlen, 0)
        if (pro is None):
            return None
        else:
            p0 = al_at(pro, 0)
            fsz = al_at(pro, 1)
            saves = al_at(pro, 2)
            add_p = al_wrap((fnlen - 8))
            w_add = xa_dwa_word(s, al_wrap((off + add_p)))
            w_ret = xa_dwa_word(s, al_wrap((off + al_wrap((fnlen - 4)))))
            epi_ok = (
                al_bool(al_num_eq(w_ret, 3596551104)) and
                (
                    al_bool(al_num_eq((w_add & 4286579711), 2432697343)) and
                    al_bool(al_num_eq(xa_dwa_addsub_imm(w_add), fsz))
                )
            )
            loads = (xa_dwa_ffi_scan_loads(s, off, al_wrap((add_p - 4)), None) if al_truthy(epi_ok) else None)
            if (loads is None):
                return None
            else:
                p1 = al_wrap((p0 + 4))
                o0 = xa_dwc_uleb(fsz, cons(14, xa_dwc_emit_advance((p1 >> 2), None)))
                r1 = xa_dwa_ffi_emit_saves(saves, p1, o0)
                p_end = al_wrap((add_p + 4))
                if (head(head(loads)) < head(r1)):
                    return None
                else:
                    r2 = xa_dwa_ffi_emit_loads(loads, head(r1), tail(r1))
                    if (p_end < head(r2)):
                        return None
                    else:
                        return xa_dwc_uleb(0, cons(14, xa_dwc_emit_advance((al_wrap((p_end - head(r2))) >> 2), tail(r2))))

# Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
# flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
def xa_dwarf_a64_link(cmod, code_chunks, rt_data, udata, jit_note_p):
    if (xa_cmod_xcmdbg(cmod) is None):
        return xa_be_a64_link_runtime_packed(code_chunks, rt_data, udata, jit_note_p)
    else:
        return [
            sym("xa-dwarf-capture"),
            xa_be_a64_link_runtime_parts(code_chunks, rt_data, udata, jit_note_p),
            xa_cmod_xcmfuns(cmod),
            (lambda tt: (head(tt) if pairp(tt) else None))(xa_cmod_typtbl(cmod)),
            xa_cmod_xcmdbg(cmod)
        ]

# `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
# appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
# symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
# !caps: (!jit !io !fs-ro !try)
def xa_compile_air_a64_elf_dbg(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, dbg):
    cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, True),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    )
    cap = xa_be_a64_build_elf_from_cmod(xa_cmod_upd(cmod0, _dbg, xa_dws_ctx(nth(1, dbg))), prof)
    if (vecp(cap) and al_eq(al_at(cap, 0), sym("xa-dwarf-capture"))):
        return xa_dwarf_elf_from_capture(cap, dbg, True)
    else:
        raise RuntimeError("-g: internal error: the AArch64 pipeline dropped the debug-info request")

