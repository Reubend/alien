# [Alien pure view (python) | 49 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts)))
# macro
def xav_amir_neg(name, fn_lbl, meta_ngc, noguard, *insts):
    return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, [sym("list"), [sym("list"), fn_lbl, meta_ngc, 80, noguard, [sym("list"), *insts]]]]]

# Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
# Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
# macro
def xav_cd_adr(cd):
    return [sym("fxand"), [sym("fxshr"), cd, 21], 65535]

# Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`.
# macro
def xav_cd_ptr60(cd):
    return [sym("fxand"), [sym("fxshr"), cd, 37], 65535]

# Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`.
# macro
def xav_cd_k57_p(cd):
    return [sym("not"), [sym("fx="), [sym("fxand"), cd, 9007199254740992], 0]]

# Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`.
# macro
def xav_cd_k58_p(cd):
    return [sym("not"), [sym("fx="), [sym("fxand"), cd, 18014398509481984], 0]]

# Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`.
# macro
def xav_cd_k59_p(cd):
    return [sym("not"), [sym("fx="), [sym("fxand"), cd, 36028797018963968], 0]]

# Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it.
# macro
def xav_cd_np60_p(cd):
    return [sym("not"), [sym("fx="), [sym("fxand"), cd, 72057594037927936], 0]]

# Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`.
# macro
def xav_cd_clr_adr(cd, mask):
    return [sym("fxand"), cd, [sym("fxxor"), [sym("fxshl"), mask, 21], -1]]

# Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`.
# macro
def xav_cd_clr_ptr60(cd, mask):
    return [sym("fxand"), cd, [sym("fxxor"), [sym("fxshl"), mask, 37], -1]]

# True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
# pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
# macro
def xav_nilm_p(nfx, r):
    return [sym("not"), [sym("fx="), [sym("fxand"), [sym("fxshr"), nfx, 16], [sym("xav-bitm"), r]], 0]]

# Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0.
# local
def xav_nilsm_bit(roff: int) -> int:
    if (al_num_eq((roff & 7), 0) and (roff <= -16) and (roff >= -232)):
        return al_wrap((1 << (al_wrap((32 + (al_wrap((-16 - roff)) >> 3))) & 63)))
    else:
        return 0

# True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59).
def xav_nilsm_p(nfx: int, roff: int) -> bool:
    b = xav_nilsm_bit(roff)
    return (al_bool((not al_num_eq(b, 0))) and al_bool((not al_num_eq((nfx & b), 0))))

# Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5).
def xav_nilm_put(nfx: int, r: int, flag: bool) -> int:
    b = al_wrap((xav_bitm(r) << 16))
    if (al_truthy(flag) and (not al_num_eq(r, 4)) and (not al_num_eq(r, 5))):
        return (nfx | b)
    else:
        return (nfx & (b ^ -1))

# Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`.
def xav_nilsm_put(nfx: int, roff: int, flag: bool) -> int:
    b = xav_nilsm_bit(roff)
    if al_num_eq(b, 0):
        return nfx
    elif al_truthy(flag):
        return (nfx | b)
    else:
        return (nfx & (b ^ -1))

# Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`.
# local
def xav_nilsm_clr_range_loop(nfx: int, o: int, hi: int) -> int:
    if ((o >= hi) or (o > -16)):
        return nfx
    else:
        return xav_nilsm_clr_range_loop((nfx & (xav_nilsm_bit(o) ^ -1)), al_wrap((o + 8)), hi)

# Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`.
def xav_nilsm_clr_range(nfx: int, lo: int, hi: int) -> int:
    if (al_num_eq((nfx >> 32), 0) or (lo >= hi) or (lo >= -8) or (hi <= -232)):
        return nfx
    else:
        o0 = xav_align_down_8(lo)
        return xav_nilsm_clr_range_loop(nfx, (-232 if (o0 < -232) else o0), hi)

# Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`).
def xav_nilsm_clr_slots(slots: XaiIntList, nfx: int) -> int:
    if ((slots is None) or al_num_eq((nfx >> 32), 0)):
        return nfx
    else:
        return xav_nilsm_clr_slots(tail(slots), xav_nilsm_put(nfx, head(slots), None))

# Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59).
def xav_nfx_clr_mask(nfx: int, m: int) -> int:
    m16 = (m & 65535)
    return (nfx & ((m16 | al_wrap((m16 << 16))) ^ -1))

# Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`).
def xav_nfx_merge(a: int, b: int) -> int:
    return (((a & 65535) | (b & 65535)) | ((a & b) & -65536))

# Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`).
def xav_nilm_step_pop(nfx: int, r: int, framed: bool, poff: int, rtag) -> int:
    n0 = xav_nfx_put(
        nfx,
        r,
        (
            (
                al_bool((not al_num_eq(r, 5))) and
                (al_bool((poff <= -16)) and (al_eq(rtag, sym("nfx")) or al_eq(rtag, sym("nfx-nil"))))
            )
            if al_truthy(framed)
            else None
        )
    )
    if al_num_eq(r, 5):
        return (n0 & 4294967295)
    else:
        return xav_nilsm_put(xav_nilm_put(n0, r, ((xav_nilsm_p(nfx, poff) if (poff <= -16) else None) if al_truthy(framed) else None)), poff, None)

# Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
# Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
# only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
def xav_amir_step_nilm(ins: list[Any], st: XaiAmirSt, wmask: int, nfx0: int) -> int:
    op = head(ins)
    old = al_at(st, 9)
    if (al_num_eq((old >> 16), 0) and
        (not (al_num_eq(op, 4) and al_equal(xav_i2(ins), 7))) and
        (not (al_num_eq(op, 142) and al_equal(xav_i3(ins), 7)))):
        return (nfx0 & 65535)
    else:
        rsp = al_at(st, 0)
        framed = xav_flag_pm(al_at(st, 2), 1)
        fpm = al_at(st, 10)
        base = ((nfx0 & 65535) | (old & ((65535 | al_wrap(((wmask & 65535) << 16))) ^ -1)))
        __xar_case_k = op
        if al_equal(__xar_case_k, 4):
            if al_equal(xav_i2(ins), 7):
                return xav_nilm_put(base, xav_i1(ins), True)
            else:
                return base
        elif al_equal(__xar_case_k, 1):
            return xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i2(ins)))
        elif al_equal(__xar_case_k, 2):
            be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)
            if (al_truthy(framed) and numberp(be)):
                return xav_nilm_put(base, xav_i1(ins), xav_nilsm_p(old, al_wrap((al_wrap((be + xav_i3(ins))) + 8))))
            else:
                return base
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142):
            be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm)
            if (al_eq(be, sym("raw")) or ((not al_truthy(framed)) and (not (be is None)))):
                return (base & 4294967295)
            elif (al_truthy(framed) and numberp(be)):
                roff = al_wrap((al_wrap((be + xav_i2(ins))) + 8))
                if (not al_num_eq(xav_nilsm_bit(roff), 0)):
                    return xav_nilsm_put(base, roff, (al_equal(xav_i3(ins), 7) if al_num_eq(op, 142) else xav_nilm_p(old, xav_i3(ins))))
                else:
                    return xav_nilsm_clr_range(base, roff, al_wrap((roff + 8)))
            else:
                return base
        elif al_equal(__xar_case_k, 76):
            return xav_nilm_put(base, xav_i2(ins), (xav_nilm_p(old, xav_i3(ins)) if al_truthy(xav_nilm_p(old, xav_i2(ins))) else None))
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
            if al_equal(xav_i2(ins), 0):
                return xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i1(ins)))
            else:
                return base
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            if al_num_eq(((xav_i2(ins) & 63) if al_num_eq(op, 34) else xav_i2(ins)), 0):
                return xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i1(ins)))
            else:
                return base
        elif al_equal(__xar_case_k, 14):
            if al_equal(xav_i3(ins), 0):
                return xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i2(ins)))
            else:
                return base
        elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
            return (base & 4294967295)
        else:
            mkind, mb, md, mw = xav_amir_mem_info(ins)
            if al_num_eq(mkind, 7):
                return (base & 4294967295)
            elif (al_num_eq(mkind, 4) or al_num_eq(mkind, 5)):
                be = xav_fp_base_ea(mb, rsp, framed, fpm)
                if (al_eq(be, sym("raw")) or ((not al_truthy(framed)) and (not (be is None)))):
                    return (base & 4294967295)
                elif (al_truthy(framed) and numberp(be)):
                    roff = al_wrap((al_wrap((be + md)) + 8))
                    return xav_nilsm_clr_range(base, roff, al_wrap((roff + mw)))
                else:
                    return base
            else:
                return base

# Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
# (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
# so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
def xav_amir_fixed_adr_mask(fpm: XaiFpMap) -> int:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return 12336
    else:
        nhr = al_map_get_or(fpm, 39, 0)
        return (48 | ((4096 if al_num_eq((nhr & 1), 0) else 0) | (8192 if al_num_eq((nhr & 2), 0) else 0)))

# True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
# `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
# local
def xav_amir_adr_reg_p(r: int, amask: int, aux: int, fpm: XaiFpMap, cd: int) -> bool:
    b = xav_bitm(r)
    if al_truthy(xav_fpm_bare_p(fpm)):
        return al_bool((not al_num_eq(((12336 | (amask | (((aux >> 32) & 65535) | xav_cd_adr(cd)))) & b), 0)))
    else:
        return (
            al_bool((not al_num_eq(((xav_amir_fixed_adr_mask(fpm) | (amask | (((aux >> 32) & 65535) | xav_cd_adr(cd)))) & b), 0))) or
            (
                al_bool((r in fpm)) or
                (
                    al_bool((al_wrap((r + 16)) in fpm)) or
                    al_bool((not al_num_eq(((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & b), 0)))
                )
            )
        )

# Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`.
# local
def xav_amir_adr_fpm_any_p(mask: int, fpm: XaiFpMap, r: int) -> bool:
    if ((r >= 16) or al_num_eq(mask, 0)):
        return None
    elif ((not al_num_eq((mask & xav_bitm(r)), 0)) and ((r in fpm) or (al_wrap((r + 16)) in fpm))):
        return True
    else:
        return xav_amir_adr_fpm_any_p(mask, fpm, al_wrap((r + 1)))

# True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first.
# local
def xav_amir_adr_any_p(mask: int, amask: int, aux: int, fpm: XaiFpMap, cd: int, r: int) -> bool:
    if al_num_eq(mask, 0):
        return None
    else:
        empty_p = xav_fpm_bare_p(fpm)
        fast_mask = ((12336 if al_truthy(empty_p) else xav_amir_fixed_adr_mask(fpm)) | (amask | (((aux >> 32) & 65535) | (xav_cd_adr(cd) | (0 if al_truthy(empty_p) else (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)))))))
        if (not al_num_eq((mask & fast_mask), 0)):
            return True
        elif al_truthy(empty_p):
            return None
        else:
            return xav_amir_adr_fpm_any_p(mask, fpm, r)

# True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
# as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
def xav_amir_nfx_ptr_p(nfx: int, cd: int, r: int) -> bool:
    return al_bool((not al_num_eq(((nfx & xav_cd_ptr60(cd)) & xav_bitm(r)), 0)))

# True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot.
# local
def xav_amir_adr_xmm_words_p(o: int, end: int, rslots: XaiRslotsMap) -> bool:
    if (o >= end):
        return None
    elif (((o >= -8) and (o < 16)) or
        al_truthy((
            lambda rt:
                (al_eq(rt, sym("adr")) or (al_eq(rt, sym("clob")) or al_eq(rt, sym("nfx"))))
        )(xav_rs_get(rslots, o)))):
        return True
    else:
        return xav_amir_adr_xmm_words_p(al_wrap((o + 8)), end, rslots)

# True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM.
# local
def xav_amir_adr_xmm_ld_be_p(be, off: int, w: int, framed: bool, rslots: XaiRslotsMap) -> bool:
    return (
        (
            True
            if al_eq(be, sym("raw"))
            else (
                True
                if (not al_truthy(framed))
                else (
                    lambda roff:
                        (
                            True
                            if (not al_num_eq((roff & 7), 0))
                            else xav_amir_adr_xmm_words_p(roff, al_wrap((roff + w)), rslots)
                        )
                )(al_wrap((al_wrap((be + off)) + 8)))
            )
        )
        if (not (be is None))
        else None
    )

# Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
# keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
# is marked raw and `cd.adr` while `cd.k57` is set).
def xav_amir_adr_store_range(o: int, hi: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    if ((o >= hi) or (o >= -8)):
        return rslots
    elif al_truthy((lambda rt: (al_eq(rt, sym("uninit")) or al_eq(rt, sym("clob"))))(xav_rs_get(rslots, o))):
        return xav_amir_adr_store_range(al_wrap((o + 8)), hi, rslots)
    else:
        return xav_amir_adr_store_range(al_wrap((o + 8)), hi, xav_rs_put(rslots, o, sym("adr")))

# Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
# keeping `'clob` dead spills at the top of the lattice.
def xav_amir_adr_store_range_all(o: int, hi: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    if ((o >= hi) or (o >= -8)):
        return rslots
    elif al_eq(xav_rs_get(rslots, o), sym("clob")):
        return xav_amir_adr_store_range_all(al_wrap((o + 8)), hi, rslots)
    else:
        return xav_amir_adr_store_range_all(al_wrap((o + 8)), hi, xav_rs_put(rslots, o, sym("adr")))

# True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
# multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
# local
def xav_amir_tc_any_word_p(off: int, w: int) -> bool:
    end = al_wrap((off + w))
    return (
        (al_bool((off < 232)) and al_bool((end > 216))) or
        (al_bool((off < 336)) and al_bool((end > 328)))
    )

# True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word.
# local
def xav_amir_tcb_any_word_p(base: int, off: int, w: int, fpm: XaiFpMap) -> bool:
    p = xav_fpm_tc_prov(fpm, base)
    return (
        (
            (
                (
                    (
                        (xav_amir_tc_any_word_p(al_wrap((tail(p) + off)), w) if (off <= 1000000000) else None)
                        if (off >= -1000000000)
                        else None
                    )
                    if numberp(off)
                    else None
                )
                if numberp(tail(p))
                else None
            )
            if al_eq(head(p), sym("tcb"))
            else None
        )
        if pairp(p)
        else None
    )

# True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
# pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
# local
def xav_amir_adr_taint_src_p(r: int, rsp: int, framed: bool, amask: int, aux: int, nfx: int, fpm: XaiFpMap, cd: int) -> bool:
    return (
        (
            al_bool((xav_fp_base_ea(r, rsp, framed, fpm) is None)) and
            al_bool((xav_fpm_tc_prov(fpm, r) is None))
        )
        if al_truthy(al_or(xav_amir_adr_reg_p(r, amask, aux, fpm, cd), lambda: xav_amir_nfx_ptr_p(nfx, cd, r)))
        else None
    )

# True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
# (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
# local
def xav_amir_adr_span_bad_p(o: int, end: int, rslots: XaiRslotsMap) -> bool:
    if (o >= end):
        return None
    elif (o > -16):
        return True
    else:
        rt = xav_rs_get(rslots, o)
        if (al_eq(rt, True) or al_eq(rt, sym("fx")) or al_eq(rt, sym("nfx-nil"))):
            return xav_amir_adr_span_bad_p(al_wrap((o + 8)), end, rslots)
        else:
            return True

# Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup.
# local
def xav_amir_adr_cd_load(ins: list[Any], op: int, st: XaiAmirSt, cd: int, wmask: int) -> int:
    rsp = al_at(st, 0)
    flags = al_at(st, 2)
    framed = xav_flag_pm(flags, 1)
    rc_frame = xav_flag_pm(flags, 1024)
    rslots = al_at(st, 6)
    fpm = al_at(st, 10)
    be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)
    clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)))
    if ((be is None) and (not al_truthy(xav_cd_k59_p(cd)))):
        if al_num_eq((cd & clr), 0):
            return cd
        else:
            return (cd & (clr ^ -1))
    elif (be is None):
        w = (lambda __xar_k: (1 if al_equal(__xar_k, 38) else (2 if al_equal(__xar_k, 143) or al_equal(__xar_k, 245) else (4 if al_equal(__xar_k, 135) or al_equal(__xar_k, 261) else 8))))(op)
        if ((not al_truthy(xav_fpm_bare_p(fpm))) and
            al_truthy(xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm))):
            return ((cd & (clr ^ -1)) | al_wrap(((wmask & 65487) << 21)))
        elif al_num_eq((cd & clr), 0):
            return cd
        else:
            return (cd & (clr ^ -1))
    elif (al_eq(be, sym("raw")) or (not al_truthy(framed))):
        return ((cd & (clr ^ -1)) | al_wrap(((wmask & 65487) << 21)))
    else:
        roff = al_wrap((al_wrap((be + xav_i3(ins))) + 8))
        db = (wmask & 65487)
        if ((roff >= -8) and (roff < 16)):
            return ((cd & (clr ^ -1)) | al_wrap((db << 21)))
        elif (not al_num_eq((roff & 7), 0)):
            w = (lambda __xar_k: (1 if al_equal(__xar_k, 38) else (2 if al_equal(__xar_k, 143) or al_equal(__xar_k, 245) else (4 if al_equal(__xar_k, 135) or al_equal(__xar_k, 261) else 8))))(op)
            if al_truthy(xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_wrap((roff + w)), rslots)):
                return ((cd & (clr ^ -1)) | al_wrap((db << 21)))
            elif al_num_eq((cd & clr), 0):
                return cd
            else:
                return (cd & (clr ^ -1))
        else:
            rt = xav_rs_get(rslots, roff)
            bad_ld = (
                True
                if al_eq(rt, sym("adr"))
                else (
                    True
                    if al_eq(rt, sym("clob"))
                    else (
                        (True if (not al_truthy(rc_frame)) else xav_cd_k57_p(cd))
                        if al_eq(rt, sym("uninit"))
                        else None
                    )
                )
            )
            is_nfx = (
                ((al_bool((roff <= -16)) and al_eq(rt, sym("nfx"))) if al_truthy(xav_cd_np60_p(cd)) else None)
                if al_num_eq(op, 2)
                else None
            )
            if al_truthy(bad_ld):
                return ((cd & (clr ^ -1)) | al_wrap((db << 21)))
            elif al_truthy(is_nfx):
                return ((cd & (clr ^ -1)) | al_wrap((db << 37)))
            else:
                if al_num_eq((cd & clr), 0):
                    return cd
                else:
                    return (cd & (clr ^ -1))

# Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments.
# local
def xav_amir_adr_cd_rmw(ins: list[Any], op: int, st: XaiAmirSt, cd: int, wmask: int) -> int:
    rsp = al_at(st, 0)
    flags = al_at(st, 2)
    framed = xav_flag_pm(flags, 1)
    rc_frame = xav_flag_pm(flags, 1024)
    amask = al_at(st, 3)
    rslots = al_at(st, 6)
    aux = al_at(st, 8)
    nfx = al_at(st, 9)
    fpm = al_at(st, 10)
    base = xav_i1(ins)
    off = xav_i2(ins)
    src = xav_i3(ins)
    be = xav_fp_base_ea(base, rsp, framed, fpm)
    dst = (0 if al_num_eq(op, 74) else src)
    db = (xav_bitm(dst) & 65487)
    clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)))
    bad_ld = ((
        True
        if al_eq(be, sym("raw"))
        else (
            True
            if (not al_truthy(framed))
            else (
                lambda roff:
                    (
                        True
                        if (not al_num_eq((roff & 7), 0))
                        else (
                            True
                            if ((roff >= -8) and (roff < 16))
                            else (
                                lambda rt:
                                    (
                                        True
                                        if al_eq(rt, sym("adr"))
                                        else (
                                            True
                                            if al_eq(rt, sym("clob"))
                                            else (
                                                (True if (not al_truthy(rc_frame)) else xav_cd_k57_p(cd))
                                                if al_eq(rt, sym("uninit"))
                                                else None
                                            )
                                        )
                                    )
                            )(xav_rs_get(rslots, roff))
                        )
                    )
            )(al_wrap((al_wrap((be + off)) + 8)))
        )
    ) if (not (be is None)) else (xav_amir_tcb_any_word_p(base, off, 8, fpm) if (al_truthy(xav_cd_k59_p(cd)) and (not al_truthy(xav_fpm_bare_p(fpm)))) else None))
    keep_rax = (xav_amir_adr_reg_p(0, amask, aux, fpm, cd) if al_num_eq(op, 74) else None)
    set_adr = (al_wrap((db << 21)) if (al_truthy(bad_ld) or al_truthy(keep_rax)) else 0)
    set_p60 = (
        al_wrap((1 << 37))
        if (al_num_eq(op, 74) and (not al_num_eq((xav_cd_ptr60(cd) & 1), 0)))
        else 0
    )
    set_k59 = (
        36028797018963968
        if ((not al_truthy(xav_cd_k59_p(cd))) and
            (not al_truthy(xav_fpm_bare_p(fpm))) and
            al_truthy(xav_amir_tcb_any_word_p(base, off, 8, fpm)) and
            al_truthy(xav_amir_adr_taint_src_p(src, rsp, framed, amask, aux, nfx, fpm, cd)))
        else 0
    )
    return ((cd & (clr ^ -1)) | (set_adr | (set_p60 | set_k59)))

# Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`.
# local
def xav_amir_adr_cd_pop(ins: list[Any], st: XaiAmirSt, cd: int) -> int:
    dst = xav_i1(ins)
    if (al_num_eq(dst, 4) or al_num_eq(dst, 5)):
        return cd
    else:
        rsp = al_at(st, 0)
        flags = al_at(st, 2)
        framed = xav_flag_pm(flags, 1)
        rc_frame = xav_flag_pm(flags, 1024)
        rslots = al_at(st, 6)
        db = xav_bitm(dst)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        poff = al_wrap((rsp + 8))
        rtag = (xav_rs_get(rslots, poff) if (al_truthy(framed) and (poff <= -16)) else None)
        bad_pop = (
            True
            if (not al_truthy(framed))
            else (
                True
                if (poff > -16)
                else (
                    True
                    if al_eq(rtag, sym("adr"))
                    else (
                        True
                        if al_eq(rtag, sym("clob"))
                        else (
                            (True if (not al_truthy(rc_frame)) else xav_cd_k57_p(cd))
                            if al_eq(rtag, sym("uninit"))
                            else None
                        )
                    )
                )
            )
        )
        if al_truthy(bad_pop):
            return ((cd & (clr ^ -1)) | al_wrap((db << 21)))
        elif (al_truthy(framed) and
            al_truthy(xav_cd_np60_p(cd)) and
            (poff <= -16) and
            al_eq(rtag, sym("nfx"))):
            return ((cd & (clr ^ -1)) | al_wrap((db << 37)))
        else:
            if al_num_eq((cd & clr), 0):
                return cd
            else:
                return (cd & (clr ^ -1))

# True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
# stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
# local
def xav_amir_adr_lane_clear_p(d: int, cnt: int, prev_ins, st: XaiAmirSt) -> bool:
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
                                            lambda be:
                                                (
                                                    (
                                                        lambda roff:
                                                            (
                                                                lambda keep:
                                                                    (
                                                                        al_bool((roff <= -16)) and
                                                                        al_bool((not al_truthy(xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_wrap((roff + keep)), al_at(st, 6)))))
                                                                    )
                                                            )(al_wrap((8 - (cnt >> 3))))
                                                    )(al_wrap((al_wrap((be + xav_i3(prev_ins))) + 8)))
                                                    if numberp(be)
                                                    else None
                                                )
                                        )(xav_fp_base_ea(xav_i2(prev_ins), al_at(st, 0), True, al_at(st, 10)))
                                        if al_truthy(xav_flag_pm(al_at(st, 2), 1))
                                        else None
                                    )
                                    if al_num_eq((cnt & 7), 0)
                                    else None
                                )
                                if (cnt < 64)
                                else None
                            )
                            if (cnt > 0)
                            else None
                        )
                        if al_truthy(fixnump(cnt))
                        else None
                    )
                    if (not al_equal(xav_i2(prev_ins), d))
                    else None
                )
                if al_equal(xav_i1(prev_ins), d)
                else None
            )
            if al_num_eq(head(prev_ins), 2)
            else None
        )
        if (not (prev_ins is None))
        else None
    )

# Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`).
# local
def xav_amir_adr_cd_add_lea(ins: list[Any], prev_ins, op: int, st: XaiAmirSt, cd: int, code_lbls: XaiStrSet) -> int:
    d = xav_i1(ins)
    if (al_num_eq(d, 4) or al_num_eq(d, 5)):
        return cd
    else:
        amask = al_at(st, 3)
        vk = al_at(st, 5)
        aux = al_at(st, 8)
        fpm = al_at(st, 10)
        db = xav_bitm(d)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        base_cd = (cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1)))
        __xar_case_k = op
        if al_equal(__xar_case_k, 11):
            imm = xav_i2(ins)
            tag_a = (al_bool((not al_num_eq((amask & db), 0))) and (al_bool((imm >= 1)) and al_bool((imm <= 6))))
            tag_s = xav_amir_static_tag_p(prev_ins, d, imm, code_lbls)
            if (al_truthy(tag_a) or al_truthy(tag_s)):
                if al_truthy(xav_cd_np60_p(cd)):
                    return (base_cd | al_wrap((db << 37)))
                else:
                    return base_cd
            elif al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)):
                return (base_cd | al_wrap((db << 21)))
            elif (al_equal(imm, 0) and
                (not al_num_eq(xav_vk_get(vk, d), 2)) and
                (not al_num_eq((xav_cd_ptr60(cd) & db), 0))):
                return (base_cd | al_wrap((db << 37)))
            else:
                return base_cd
        elif al_equal(__xar_case_k, 14):
            b = xav_i2(ins)
            disp = xav_i3(ins)
            bb = xav_bitm(b)
            tag_a = (al_bool((not al_num_eq((amask & bb), 0))) and al_bool((not al_num_eq((disp & 7), 0))))
            tag_s = xav_amir_static_tag_p(prev_ins, b, disp, code_lbls)
            if (al_truthy(tag_a) or al_truthy(tag_s)):
                if al_truthy(xav_cd_np60_p(cd)):
                    return (base_cd | al_wrap((db << 37)))
                else:
                    return base_cd
            elif al_truthy(xav_amir_adr_reg_p(b, amask, aux, fpm, cd)):
                return (base_cd | al_wrap((db << 21)))
            elif (al_equal(disp, 0) and
                al_num_eq((amask & bb), 0) and
                (not al_num_eq(xav_vk_get(vk, b), 2)) and
                (not al_num_eq((xav_cd_ptr60(cd) & bb), 0))):
                return (base_cd | al_wrap((db << 37)))
            else:
                return base_cd
        elif al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
            if al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)):
                return (base_cd | al_wrap((db << 21)))
            elif (al_equal(xav_i2(ins), 0) and
                (not al_num_eq(xav_vk_get(vk, d), 2)) and
                (not al_num_eq((xav_cd_ptr60(cd) & db), 0))):
                return (base_cd | al_wrap((db << 37)))
            else:
                return base_cd
        else:
            cnt = xav_i2(ins)
            keep_p60 = (al_bool(al_num_eq((cnt & 63), 0)) if al_num_eq(op, 34) else al_bool(al_num_eq(cnt, 0)))
            lane_clr = (xav_amir_adr_lane_clear_p(d, cnt, prev_ins, st) if al_num_eq(op, 34) else None)
            set_adr = (
                al_wrap((db << 21))
                if ((not al_truthy(lane_clr)) and al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)))
                else 0
            )
            set_p60 = (
                al_wrap((db << 37))
                if (al_truthy(keep_p60) and (not al_num_eq((xav_cd_ptr60(cd) & db), 0)))
                else 0
            )
            return (base_cd | (set_adr | set_p60))

# Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0).
# local
def xav_amir_adr_cd_xmm_ld(ins: list[Any], op: int, st: XaiAmirSt, cd: int) -> int:
    rsp = al_at(st, 0)
    framed = xav_flag_pm(al_at(st, 2), 1)
    rslots = al_at(st, 6)
    fpm = al_at(st, 10)
    be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)
    w = (lambda __xar_k: (4 if al_equal(__xar_k, 114) or al_equal(__xar_k, 126) else (8 if al_equal(__xar_k, 95) or al_equal(__xar_k, 111) else (16 if al_equal(__xar_k, 81) or al_equal(__xar_k, 97) or al_equal(__xar_k, 134) or al_equal(__xar_k, 171) else 32))))(op)
    if (al_truthy(xav_amir_adr_xmm_ld_be_p(be, xav_i3(ins), w, framed, rslots)) or
        (al_truthy(xav_cd_k59_p(cd)) and
            (not al_truthy(xav_fpm_bare_p(fpm))) and
            al_truthy(xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm)))):
        return (cd | 9007199254740992)
    else:
        return cd

# General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear).
# local
def xav_amir_adr_cd_alu(ins: list[Any], prev_ins, op: int, st: XaiAmirSt, cd: int, rw: int) -> int:
    wmask = (rw >> 16)
    if al_num_eq(wmask, 0):
        return cd
    else:
        rmask = (rw & 65535)
        clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)))
        base_cd = (cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1)))
        if (((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
                al_equal(xav_i1(ins), xav_i2(ins))) or
            (al_num_eq(op, 141) and al_truthy(xav_amir_setcc_zext_p(ins, prev_ins))) or
            (not al_truthy(xav_amir_adr_any_p(rmask, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd, 0)))):
            return base_cd
        else:
            return (base_cd | al_wrap(((wmask & 65487) << 21)))

# Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
# (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
# 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
# macro
def xav_amir_adr_cd_fast(ins, prev_ins, op, mkind, base, st, cd0, fpm, amask, aux, rmask, wmask, code_lbls):
    return [sym("cond"), [[sym("and"), [sym("fx="), wmask, 0], [sym("fx="), [sym("map-len"), fpm], 0], [sym("not"), [sym("fx="), mkind, 2]], [sym("not"), [sym("or"), [sym("fx="), op, 17], [sym("fx="), op, 71], [sym("fx="), op, 79], [sym("fx="), op, 92], [sym("fx="), op, 259]]]], cd0], [[sym("or"), [sym("fx="), op, 9], [sym("fx="), op, 18], [sym("fx="), op, 20], [sym("fx="), op, 59]], cd0], [[sym("or"), [sym("fx="), op, 4], [sym("fx="), op, 15], [sym("fx="), op, 53], [sym("and"), [sym("fx="), op, 2], [sym("fx="), [sym("map-len"), fpm], 0], [sym("not"), [sym("fx="), base, 4]], [sym("not"), [sym("fx="), base, 5]], [sym("not"), [sym("xav-cd-k59-p"), cd0]]]], [sym("let"), [[sym("_clr"), [sym("fxor"), [sym("fxshl"), wmask, 21], [sym("fxshl"), wmask, 37]]]], [sym("if"), [sym("fx="), [sym("fxand"), cd0, sym("_clr")], 0], cd0, [sym("fxand"), cd0, [sym("fxxor"), sym("_clr"), -1]]]]], [[sym("and"), [sym("fx="), op, 1], [sym("fx="), [sym("map-len"), fpm], 0]], [sym("let"), [[sym("_d"), [sym("xav-i1"), ins]], [sym("_s"), [sym("xav-i2"), ins]]], [sym("if"), [sym("or"), [sym("fx="), sym("_d"), 4], [sym("fx="), sym("_d"), 5]], cd0, [sym("let*"), [[sym("_db"), [sym("xav-bitm"), sym("_d")]], [sym("_sb"), [sym("xav-bitm"), sym("_s")]], [sym("_clr"), [sym("fxor"), [sym("fxshl"), sym("_db"), 21], [sym("fxshl"), sym("_db"), 37]]], [sym("_sa"), [sym("not"), [sym("fx="), [sym("fxand"), [sym("fxor"), 12336, [sym("fxor"), amask, [sym("fxor"), [sym("fxand"), [sym("fxshr"), aux, 32], 65535], [sym("xav-cd-adr"), cd0]]]], sym("_sb")], 0]]], [sym("_sp"), [sym("not"), [sym("fx="), [sym("fxand"), [sym("xav-cd-ptr60"), cd0], sym("_sb")], 0]]]], [sym("fxor"), [sym("if"), [sym("fx="), [sym("fxand"), cd0, sym("_clr")], 0], cd0, [sym("fxand"), cd0, [sym("fxxor"), sym("_clr"), -1]]], [sym("fxor"), [sym("if"), sym("_sa"), [sym("fxshl"), sym("_db"), 21], 0], [sym("if"), sym("_sp"), [sym("fxshl"), sym("_db"), 37], 0]]]]]]], [True, [sym("xav-amir-adr-cd-step"), ins, prev_ins, st, cd0, [sym("fxor"), rmask, [sym("fxshl"), wmask, 16]], code_lbls]]]

# Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
# non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
# local
def xav_amir_adr_cd_step(ins: list[Any], prev_ins, st: XaiAmirSt, cd: int, rw: int, code_lbls: XaiStrSet) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return cd
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        fpm = al_at(st, 10)
        if (al_truthy(xav_fpm_bare_p(fpm)) or al_truthy(xav_cd_k59_p(cd))):
            return cd
        elif (al_truthy(xav_amir_tcb_any_word_p(xav_i1(ins), xav_i2(ins), (lambda __xar_k: (1 if al_equal(__xar_k, 39) else (2 if al_equal(__xar_k, 144) else (4 if al_equal(__xar_k, 136) else 8))))(op), fpm)) and
            al_truthy(xav_amir_adr_taint_src_p(xav_i3(ins), al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 3), al_at(st, 8), al_at(st, 9), fpm, cd))):
            return (cd | 36028797018963968)
        else:
            return cd
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 53):
        wmask = (rw >> 16)
        clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)))
        if al_num_eq((cd & clr), 0):
            return cd
        else:
            return (cd & (clr ^ -1))
    elif al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return cd
        else:
            db = xav_bitm(d)
            sb = xav_bitm(s)
            clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
            set_a = (
                al_wrap((db << 21))
                if al_truthy(xav_amir_adr_reg_p(s, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))
                else 0
            )
            set_p = (0 if al_num_eq((xav_cd_ptr60(cd) & sb), 0) else al_wrap((db << 37)))
            return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | (set_a | set_p))
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return xav_amir_adr_cd_load(ins, op, st, cd, (rw >> 16))
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return xav_amir_adr_cd_rmw(ins, op, st, cd, (rw >> 16))
    elif al_equal(__xar_case_k, 19):
        return xav_amir_adr_cd_pop(ins, st, cd)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        return xav_amir_adr_cd_add_lea(ins, prev_ins, op, st, cd, code_lbls)
    elif al_equal(__xar_case_k, 16):
        d = xav_i1(ins)
        lbl = xav_i2(ins)
        db = xav_bitm(d)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if (al_truthy(xav_cd_k58_p(cd)) and stringp(lbl) and al_truthy(xav_str_starts_with_p(lbl, "xpc_")))
            else 0
        )
        set_p = (
            al_wrap((db << 37))
            if (al_truthy(xav_cd_np60_p(cd)) and
                al_truthy(xav_amir_rrip_val_lbl_p(lbl, code_lbls)) and
                al_truthy(xav_rrip_nonfx_lbl_p(lbl)))
            else 0
        )
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | (set_a | set_p))
    elif al_equal(__xar_case_k, 70):
        d = xav_i1(ins)
        off = xav_i2(ins)
        db = xav_bitm(d)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if (al_truthy(xav_cd_k59_p(cd)) and numberp(off) and al_truthy(xav_amir_tc_any_word_p(off, 8)))
            else 0
        )
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | set_a)
    elif al_equal(__xar_case_k, 26):
        d = xav_i1(ins)
        s = xav_i2(ins)
        db = xav_bitm(d)
        amask = al_at(st, 3)
        aux = al_at(st, 8)
        nfx = al_at(st, 9)
        fpm = al_at(st, 10)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if (al_truthy(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)) or
                al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, cd)) or
                ((al_truthy(xav_amir_nfx_ptr_p(nfx, cd, d)) or al_truthy(xav_amir_nfx_ptr_p(nfx, cd, s))) and
                    (al_truthy(xav_amir_fx_has_p(aux, d)) or al_truthy(xav_amir_fx_has_p(aux, s)))))
            else 0
        )
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | set_a)
    elif al_equal(__xar_case_k, 31):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        db = xav_bitm(d)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if ((not al_equal(imm, 0)) and
                (not ((imm >= 0) and (imm <= 7))) and
                (al_truthy(xav_amir_nfx_ptr_p(al_at(st, 9), cd, d)) or
                    al_truthy(xav_amir_adr_reg_p(d, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))))
            else 0
        )
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | set_a)
    elif al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139):
        if al_truthy(xav_amir_bsx_nz_p(ins, al_at(st, 10))):
            d = xav_i1(ins)
            s = xav_i2(ins)
            db = xav_bitm(d)
            clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
            set_a = (
                al_wrap((db << 21))
                if al_truthy(xav_amir_adr_reg_p(s, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))
                else 0
            )
            return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | set_a)
        else:
            return xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw)
    elif al_equal(__xar_case_k, 76):
        d = xav_i2(ins)
        s = xav_i3(ins)
        db = xav_bitm(d)
        sb = xav_bitm(s)
        bsx_p = xav_amir_bsx_cmove_p(ins, prev_ins)
        a0 = (xav_i2(prev_ins) if al_truthy(bsx_p) else d)
        a0b = xav_bitm(a0)
        amask = al_at(st, 3)
        aux = al_at(st, 8)
        fpm = al_at(st, 10)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if (al_truthy(xav_amir_adr_reg_p(a0, amask, aux, fpm, cd)) or
                al_truthy(xav_amir_adr_reg_p(s, amask, aux, fpm, cd)))
            else 0
        )
        set_p = (0 if al_num_eq((xav_cd_ptr60(cd) & (a0b | sb)), 0) else al_wrap((db << 37)))
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | (set_a | set_p))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        rsp = al_at(st, 0)
        framed = xav_flag_pm(al_at(st, 2), 1)
        fpm = al_at(st, 10)
        db = (xav_bitm(xav_i1(ins)) & 65487)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        set_a = (
            al_wrap((db << 21))
            if ((not (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) is None)) or
                (not (xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm) is None)))
            else 0
        )
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | set_a)
    elif al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        db = (xav_bitm(xav_i1(ins)) & 65487)
        clr = (al_wrap((db << 21)) | al_wrap((db << 37)))
        return ((cd if al_num_eq((cd & clr), 0) else (cd & (clr ^ -1))) | (al_wrap((db << 21)) if al_truthy(xav_cd_k57_p(cd)) else 0))
    elif al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 259):
        if ((not al_truthy(xav_cd_k57_p(cd))) and
            (al_truthy(xav_amir_adr_reg_p(xav_i2(ins), al_at(st, 3), al_at(st, 8), al_at(st, 10), cd)) or
                al_truthy(xav_amir_nfx_ptr_p(al_at(st, 9), cd, xav_i2(ins))))):
            return (cd | 9007199254740992)
        else:
            return cd
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        if al_truthy(xav_cd_k57_p(cd)):
            return cd
        else:
            return xav_amir_adr_cd_xmm_ld(ins, op, st, cd)
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        fpm = al_at(st, 10)
        if (al_truthy(xav_cd_k57_p(cd)) and
            (not al_truthy(xav_cd_k59_p(cd))) and
            (not al_truthy(xav_fpm_bare_p(fpm))) and
            al_truthy(xav_amir_tcb_any_word_p(xav_i1(ins), xav_i2(ins), 1, fpm))):
            return (cd | 36028797018963968)
        else:
            return cd
    elif al_equal(__xar_case_k, 17):
        if ((not al_truthy(xav_cd_k58_p(cd))) and
            stringp(xav_i1(ins)) and
            al_truthy(xav_str_starts_with_p(xav_i1(ins), "xpc_")) and
            (al_truthy(xav_amir_adr_reg_p(xav_i2(ins), al_at(st, 3), al_at(st, 8), al_at(st, 10), cd)) or
                al_truthy(xav_amir_nfx_ptr_p(al_at(st, 9), cd, xav_i2(ins))))):
            return (cd | 18014398509481984)
        else:
            return cd
    elif al_equal(__xar_case_k, 71):
        if ((not al_truthy(xav_cd_k59_p(cd))) and
            numberp(xav_i1(ins)) and
            al_truthy(xav_amir_tc_any_word_p(xav_i1(ins), 8)) and
            al_truthy(xav_amir_adr_taint_src_p(xav_i2(ins), al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 3), al_at(st, 8), al_at(st, 9), al_at(st, 10), cd))):
            return (cd | 36028797018963968)
        else:
            return cd
    else:
        return xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw)

# Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3).
# local
def xav_amir_vk_mov_mr(ins: list[Any], rsp: int, framed: bool, amask: int, aux: int, vk: int, rslots: XaiRslotsMap, nfx: int, fpm: XaiFpMap, cd: int):
    base = xav_i1(ins)
    off = xav_i2(ins)
    src = xav_i3(ins)
    be = xav_fp_base_ea(base, rsp, framed, fpm)
    if (al_truthy(framed) and numberp(be)):
        roff = al_wrap((al_wrap((be + off)) + 8))
        if (al_num_eq((roff & 7), 0) and (roff <= -16)):
            sk = xav_vk_get(vk, src)
            if (not al_num_eq((xav_cd_dead(cd) & xav_bitm(src)), 0)):
                return (vk, xav_rs_put(rslots, roff, sym("clob")), nfx)
            elif al_truthy(xav_amir_adr_reg_p(src, amask, aux, fpm, cd)):
                return (vk, xav_rs_put(rslots, roff, sym("adr")), nfx)
            elif (al_num_eq(sk, 1) and al_truthy(xav_amir_fx_has_p(aux, src))):
                return (vk, xav_rs_put(rslots, roff, sym("fx")), nfx)
            elif (al_num_eq(sk, 2) or al_num_eq(sk, 0)):
                return (vk, xav_rs_put(rslots, roff, True), nfx)
            elif al_truthy(xav_nfx_p(nfx, src)):
                return (vk, xav_rs_put(
                    rslots,
                    roff,
                    (
                        sym("nfx")
                        if ((not al_truthy(xav_cd_np60_p(cd))) or al_truthy(xav_amir_nfx_ptr_p(nfx, cd, src)))
                        else sym("nfx-nil")
                    )
                ), nfx)
            else:
                return (vk, xav_rs_del(rslots, roff), nfx)
        else:
            r1 = xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots)
            return (vk, (
                xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + 8)), r1)
                if al_truthy(xav_amir_adr_reg_p(src, amask, aux, fpm, cd))
                else r1
            ), nfx)
    else:
        return (vk, rslots, nfx)

# Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
# partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
def xav_amir_vk_partial_mr(ins: list[Any], width: int, rsp: int, framed: bool, amask: int, aux: int, vk: int, rslots: XaiRslotsMap, nfx: int, fpm: XaiFpMap, cd: int):
    base = xav_i1(ins)
    off = xav_i2(ins)
    src = xav_i3(ins)
    be = xav_fp_base_ea(base, rsp, framed, fpm)
    if (al_truthy(framed) and numberp(be)):
        roff = al_wrap((al_wrap((be + off)) + 8))
        r1 = xav_amir_taint_store_range(roff, al_wrap((roff + width)), rslots)
        return (vk, (
            xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + width)), r1)
            if al_truthy(xav_amir_adr_reg_p(src, amask, aux, fpm, cd))
            else r1
        ), nfx)
    else:
        return (vk, rslots, nfx)

# Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
# and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
def xav_amir_rmw_rslots(op: int, roff: int, src: int, amask: int, aux: int, nfx: int, rslots: XaiRslotsMap, fpm: XaiFpMap, cd: int) -> XaiRslotsMap:
    r1 = xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots)
    src_adr = al_or(xav_amir_adr_reg_p(src, amask, aux, fpm, cd), lambda: xav_amir_nfx_ptr_p(nfx, cd, src))
    keep_old_adr = (
        (al_bool(al_num_eq(op, 72)) or al_bool(al_num_eq(op, 74))) and
        (
            al_bool(al_num_eq((roff & 7), 0)) and
            (al_bool((roff <= -16)) and al_eq(xav_rs_get(rslots, roff), sym("adr")))
        )
    )
    if al_truthy(src_adr):
        return xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + 8)), r1)
    elif al_truthy(keep_old_adr):
        return xav_rs_put(r1, roff, sym("adr"))
    else:
        return r1

# Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
# treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
def xav_amir_vk_lea_borrowed_r12(dst: int, disp: int, prev_ins, vk: int, rslots: XaiRslotsMap, nfx: int, code_lbls: XaiStrSet):
    lo = (disp & 7)
    bk = xav_vk_get(vk, 12)
    bnfx = xav_nfx_p(nfx, 12)
    is_static_tag = xav_amir_static_tag_p(prev_ins, 12, disp, code_lbls)
    k = (1 if al_truthy(is_static_tag) else (2 if al_num_eq(bk, 2) else (2 if (not al_num_eq(lo, 0)) else (2 if (al_truthy(bnfx) and (not al_num_eq(disp, 0))) else (1 if al_num_eq(bk, 1) else 3)))))
    dnfx = (
        is_static_tag
        if al_truthy(is_static_tag)
        else ((al_bool(al_num_eq(disp, 0)) and al_bool((not al_num_eq(k, 2)))) if al_truthy(bnfx) else None)
    )
    return (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx))

# Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw.
# local
def xav_air_negative_tests_r2_03():
    return [
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-imul1-rbp", "xfn_n3r49_673", 2, True, [0, "xfn_n3r49_673"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [4, 11, 1], [37, 0, 11], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-rbp", "xfn_n3r49_674", 2, True, [0, "xfn_n3r49_674"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-guard-rbp", "xfn_n3r49_675", 2, True, [0, "xfn_n3r49_675"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [13, 0, 7], [5, "ne", 9], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [4, 0, 8], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imul8-tcbase", "xfn_n3r49_676", 2, True, [0, "xfn_n3r49_676"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 0, 0], [35, 0, 3], [4, 11, 8], [37, 0, 11], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imulrri8-rbp", "xfn_n3r49_677", 2, True, [0, "xfn_n3r49_677"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [77, 3, 0, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-andri-rbp", "xfn_n3r49_678", 2, True, [0, "xfn_n3r49_678"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-andri-retaddr", "xfn_n3r49_679", 2, True, [0, "xfn_n3r49_679"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-andri-fresh-ptr", "xfn_n3r49_680", 2, True, [0, "xfn_n3r49_680"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sub-neg-shr-shl-rbp", "xfn_n3r49_681", 2, True, [0, "xfn_n3r49_681"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [4, 1, 0], [24, 1, 0], [61, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-push-pop-r12", "xfn_n3r49_682", 2, True, [0, "xfn_n3r49_682"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 12], [18, 0], [19, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp-shr", "xfn_n3r61_683", 2, True, [0, "xfn_n3r61_683"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp", "xfn_n3r61_684", 2, True, [0, "xfn_n3r61_684"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp-d8", "xfn_n3r61_685", 2, True, [0, "xfn_n3r61_685"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [24, 1, 1], [148, 3, 1, 0, 3, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-r12", "xfn_n3r61_686", 2, True, [0, "xfn_n3r61_686"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [148, 3, 1, 12, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-retaddr", "xfn_n3r61_687", 2, True, [0, "xfn_n3r61_687"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr4-shl4-rbp", "xfn_n3r61_688", 2, True, [0, "xfn_n3r61_688"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 4], [34, 0, 4], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imulrri16-rbp", "xfn_n3r61_689", 2, True, [0, "xfn_n3r61_689"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [77, 3, 0, 16], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-andrr-rbp", "xfn_n3r61_690", 2, True, [0, "xfn_n3r61_690"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [4, 1, -8], [26, 0, 1], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-andrr-fresh-ptr", "xfn_n3r61_691", 2, True, [0, "xfn_n3r61_691"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [4, 1, -8], [26, 0, 1], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery.
# local
def xav_air_negative_tests_r2_03_sib_xmm():
    return [
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-shr-shl", "xfn_n3r63_692", 2, True, [0, "xfn_n3r63_692"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-savedrbp-andri", "xfn_n3r63_693", 2, True, [0, "xfn_n3r63_693"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 0], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-savedrbp-andrr", "xfn_n3r63_694", 2, True, [0, "xfn_n3r63_694"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-leasib3", "xfn_n3r63_695", 2, True, [0, "xfn_n3r63_695"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [24, 2, 2], [148, 3, 2, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-imul8", "xfn_n3r63_696", 2, True, [0, "xfn_n3r63_696"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [77, 3, 0, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-xmm95-retaddr-shr-shl", "xfn_n3r63_697", 2, True, [0, "xfn_n3r63_697"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [95, 0, 5, 8], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-xmm95-savedrbp-andrr", "xfn_n3r63_698", 2, True, [0, "xfn_n3r63_698"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [95, 0, 5, 0], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-rspbase-retaddr", "xfn_n3r63_699", 2, True, [0, "xfn_n3r63_699"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 4, 1, 88], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-r12spill-sib44-shr-shl", "xfn_n3r63_700", 2, True, [0, "xfn_n3r63_700"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -48, 12], [24, 1, 1], [44, 0, 5, 1, -48], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib120-retaddr-shl3", "xfn_n3r63_701", 2, True, [0, "xfn_n3r63_701"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [120, 0, 5, 1, 8], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-rbpcopy-retaddr", "xfn_n3r63_702", 2, True, [0, "xfn_n3r63_702"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 2, 5], [24, 1, 1], [44, 0, 2, 1, 8], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-xmm79-r12-shr-shl", "xfn_n3r63_703", 2, True, [0, "xfn_n3r63_703"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [79, 0, 12], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-retaddr-xmm79-shr-shl", "xfn_n3r63_704", 2, True, [0, "xfn_n3r63_704"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-freshptr-xmm79-andri", "xfn_n3r63_705", 2, True, [0, "xfn_n3r63_705"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [79, 0, 0], [80, 0, 0], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib40-retaddr-2byte-or", "xfn_n3r63_706", 2, True, [0, "xfn_n3r63_706"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [40, 0, 5, 1, 8], [40, 2, 5, 1, 9], [34, 2, 8], [25, 0, 2], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib42-retaddr-2dword-or", "xfn_n3r63_707", 2, True, [0, "xfn_n3r63_707"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [42, 0, 5, 1, 8], [42, 2, 5, 1, 12], [34, 2, 32], [25, 0, 2], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-gcslot-andrr", "xfn_n3r63_708", 2, True, [0, "xfn_n3r63_708"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, -24], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-xmm97-retaddr-andrr", "xfn_n3r63_709", 2, True, [0, "xfn_n3r63_709"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [97, 0, 5, 8], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-xmm114-savedrbp-shl3", "xfn_n3r63_710", 2, True, [0, "xfn_n3r63_710"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [114, 0, 5, 0], [80, 0, 0], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-cmov-andrr", "xfn_n3r63_711", 2, True, [0, "xfn_n3r63_711"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [4, 2, 0], [13, 1, 7], [76, "e", 2, 0], [4, 6, -8], [26, 2, 6], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r63-deliver-adr-k38", "xfn_n3r63_712", 0, True, [0, "xfn_n3r63_712"], [18, 5], [1, 5, 4], [20, 0], [2, 7, 5, 8], [7, "rt_unwind_return"])
    ]

# Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join.
# local
def xav_air_negative_tests_r65_xmm():
    return [
        xav_amir_neg("air-mir-neg-r65-cvt92-93-retaddr", "xfn_n3r65_713", 2, True, [0, "xfn_n3r65_713"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [92, 0, 0], [93, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-r12", "xfn_n3r65_714", 2, True, [0, "xfn_n3r65_714"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [92, 0, 12], [93, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-savedrbp-andri", "xfn_n3r65_715", 2, True, [0, "xfn_n3r65_715"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 0], [92, 1, 0], [93, 0, 1], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-movq-magic-cvtt-retaddr", "xfn_n3r65_716", 2, True, [0, "xfn_n3r65_716"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [4, 1, 4841369599423283200], [79, 1, 1], [83, 0, 1], [87, 0, 1], [93, 2, 0], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-pmovmskb84-retaddr", "xfn_n3r65_717", 2, True, [0, "xfn_n3r65_717"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [84, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-vpmovmskb132-retaddr", "xfn_n3r65_718", 2, True, [0, "xfn_n3r65_718"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [132, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmmst96-scratch-reload", "xfn_n3r65_719", 2, True, [0, "xfn_n3r65_719"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [96, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmmst151-scratch-reload", "xfn_n3r65_720", 2, True, [0, "xfn_n3r65_720"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [151, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-ymm127-hdr-span-hi", "xfn_n3r65_721", 2, True, [0, "xfn_n3r65_721"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [127, 0, 5, -16], [112, 1, 0, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-ymm106-hdr-span-lane3", "xfn_n3r65_722", 2, True, [0, "xfn_n3r65_722"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [106, 0, 5, -24], [112, 1, 0, 1], [153, 1, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmm81-adr-upper-lane", "xfn_n3r65_723", 2, True, [0, "xfn_n3r65_723"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [3, 5, -48, 0], [81, 1, 5, -56], [153, 1, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-freshptr-andri", "xfn_n3r65_724", 2, True, [0, "xfn_n3r65_724"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [92, 0, 0], [93, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmmst115-ss-reload", "xfn_n3r65_725", 2, True, [0, "xfn_n3r65_725"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [115, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-ymmst128-scratch-reload", "xfn_n3r65_726", 2, True, [0, "xfn_n3r65_726"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [128, 5, -80, 0], [2, 1, 5, -80], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmm95-nfxslot-andri", "xfn_n3r65_727", 2, True, [0, "xfn_n3r65_727"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [95, 0, 5, -24], [80, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmm95-nfxslot-shrshl", "xfn_n3r65_728", 2, True, [0, "xfn_n3r65_728"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [95, 0, 5, -24], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xmm81-nfxslot-lane-andri", "xfn_n3r65_729", 2, True, [0, "xfn_n3r65_729"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [81, 0, 5, -32], [153, 0, 0], [80, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-join-xmm-taint-one-arm", "xfn_n3r65_730", 2, True, [0, "xfn_n3r65_730"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [28, 2, 2], [5, "e", 77], [79, 0, 0], [0, 77], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls.
# local
def xav_air_negative_tests_r65_xpc_tc():
    return [
        xav_amir_neg("air-mir-neg-r65-xpc-retaddr-retag", "xfn_n3r65_731", 2, True, [0, "xfn_n3r65_731"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [17, "xpc_0", 0], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xpc-r12-retag", "xfn_n3r65_732", 2, True, [0, "xfn_n3r65_732"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [17, "xpc_0", 12], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xpc-join-one-arm", "xfn_n3r65_733", 2, True, [0, "xfn_n3r65_733"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [28, 2, 2], [5, "e", 77], [17, "xpc_0", 0], [0, 77], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-xpc-freshptr-andri", "xfn_n3r65_734", 2, True, [0, "xfn_n3r65_734"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [17, "xpc_0", 0], [16, 1, "xpc_0"], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-gs328-fuel-retaddr", "xfn_n3r65_735", 2, True, [0, "xfn_n3r65_735"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [71, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-gs216-mvcnt-retaddr", "xfn_n3r65_736", 2, True, [0, "xfn_n3r65_736"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [71, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-gs328-fuel-r12-andri", "xfn_n3r65_737", 2, True, [0, "xfn_n3r65_737"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [71, 328, 12], [70, 1, 328], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-tcb-fuel-store-reload", "xfn_n3r65_738", 2, True, [0, "xfn_n3r65_738"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 328, 0], [2, 1, 2, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-gs-store-tcb-reload", "xfn_n3r65_739", 2, True, [0, "xfn_n3r65_739"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [2, 1, 2, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-tcb-store-gs-reload-mvcnt", "xfn_n3r65_740", 2, True, [0, "xfn_n3r65_740"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-ptr-path-fxand", "xfn_n3r65_741", 2, True, [0, "xfn_n3r65_741"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [1, 1, 0], [28, 2, 2], [5, "e", 77], [4, 1, 8], [0, 77], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r65-ptr-spill-fxand", "xfn_n3r65_742", 2, True, [0, "xfn_n3r65_742"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [28, 2, 2], [5, "e", 77], [142, 5, -24, 7], [0, 77], [2, 1, 5, -24], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb.
# local
def xav_air_negative_tests_r67_tc():
    return [
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xadd72", "xfn_n3r67_743", 2, True, [0, "xfn_n3r67_743"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [4, 1, 0], [72, 2, 328, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xchg73", "xfn_n3r67_744", 2, True, [0, "xfn_n3r67_744"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [4, 1, 0], [73, 2, 328, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-cmpxchg74", "xfn_n3r67_745", 2, True, [0, "xfn_n3r67_745"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [71, 328, 1], [4, 0, 0], [4, 1, 0], [74, 2, 328, 1], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xchg73", "xfn_n3r67_746", 2, True, [0, "xfn_n3r67_746"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [4, 1, 0], [73, 2, 216, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-xadd72-store-gs-reload", "xfn_n3r67_747", 2, True, [0, "xfn_n3r67_747"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [72, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-xchg73-store-gs-reload", "xfn_n3r67_748", 2, True, [0, "xfn_n3r67_748"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [73, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload", "xfn_n3r67_749", 2, True, [0, "xfn_n3r67_749"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [4, 0, 0], [74, 2, 328, 1], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-movq", "xfn_n3r67_750", 2, True, [0, "xfn_n3r67_750"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xmm111-movq", "xfn_n3r67_751", 2, True, [0, "xfn_n3r67_751"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [111, 0, 2, 216], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm114-shl3", "xfn_n3r67_752", 2, True, [0, "xfn_n3r67_752"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [114, 0, 2, 328], [80, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xmm126-shl3", "xfn_n3r67_753", 2, True, [0, "xfn_n3r67_753"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [126, 0, 2, 216], [80, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm81-span16", "xfn_n3r67_754", 2, True, [0, "xfn_n3r67_754"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [81, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm97-span16", "xfn_n3r67_755", 2, True, [0, "xfn_n3r67_755"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [97, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm134-span16", "xfn_n3r67_756", 2, True, [0, "xfn_n3r67_756"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [134, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm171-span16", "xfn_n3r67_757", 2, True, [0, "xfn_n3r67_757"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [171, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-cvtt93", "xfn_n3r67_758", 2, True, [0, "xfn_n3r67_758"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [93, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84", "xfn_n3r67_759", 2, True, [0, "xfn_n3r67_759"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [84, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st96-tcb-fuel-reload", "xfn_n3r67_760", 2, True, [0, "xfn_n3r67_760"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [96, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st115-tcb-fuel-reload", "xfn_n3r67_761", 2, True, [0, "xfn_n3r67_761"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [115, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload", "xfn_n3r67_762", 2, True, [0, "xfn_n3r67_762"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [98, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload", "xfn_n3r67_763", 2, True, [0, "xfn_n3r67_763"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [151, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
# 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
# (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
# mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
# local
def xav_air_negative_tests_r67_tc216():
    return [
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-store-reload", "xfn_w87t_975", 2, True, [0, "xfn_w87t_975"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [2, 1, 2, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-gs-mvcnt-store-tcb-reload", "xfn_w87t_976", 2, True, [0, "xfn_w87t_976"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [2, 1, 2, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload", "xfn_w87t_977", 2, True, [0, "xfn_w87t_977"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [72, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload", "xfn_w87t_978", 2, True, [0, "xfn_w87t_978"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [73, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload", "xfn_w87t_979", 2, True, [0, "xfn_w87t_979"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [4, 0, 0], [74, 2, 216, 1], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload", "xfn_w87t_980", 2, True, [0, "xfn_w87t_980"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [96, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload", "xfn_w87t_981", 2, True, [0, "xfn_w87t_981"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [115, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xmm95-movq", "xfn_w87t_982", 2, True, [0, "xfn_w87t_982"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [95, 0, 2, 216], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering.
# local
def xav_air_negative_tests_r69_w10_ror():
    return [
        xav_amir_neg("air-mir-neg-r69-adr-ror183-shl3-rbp", "xfn_n3r69_764", 2, True, [0, "xfn_n3r69_764"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [183, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-before-overwrite", "xfn_n3r69_765", 0, True, [0, "xfn_n3r69_765"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r13-before-overwrite", "xfn_n3r69_766", 0, True, [0, "xfn_n3r69_766"], [18, 5], [1, 5, 4], [20, 1515870722], [12, 4, 24], [3, 5, -16, 13], [1, 7, 13], [31, 7, -8], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-one-arm-launder", "xfn_n3r69_767", 0, True, [0, "xfn_n3r69_767"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [28, 7, 7], [5, "e", 76], [7, 77], [0, 76], [4, 12, 40], [0, 77], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-saved-slot-reload", "xfn_n3r69_768", 0, True, [0, "xfn_n3r69_768"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [2, 7, 5, -16], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-after-restore", "xfn_n3r69_769", 0, True, [0, "xfn_n3r69_769"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [2, 12, 5, -16], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-adr-retaddr-fxguard", "xfn_n3r69_770", 2, True, [0, "xfn_n3r69_770"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [13, 0, 7], [5, "ne", 9], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [4, 0, 8], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
# running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
# local
def xav_air_negative_tests_r71_rmw_partial():
    return [
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-retaddr", "xfn_n3r71_771", 2, True, [0, "xfn_n3r71_771"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xadd-retaddr", "xfn_n3r71_772", 2, True, [0, "xfn_n3r71_772"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 0], [3, 5, -40, 0], [72, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-cmpxchg-retaddr", "xfn_n3r71_773", 2, True, [0, "xfn_n3r71_773"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 0], [3, 5, -40, 0], [74, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-r12copy", "xfn_n3r71_774", 2, True, [0, "xfn_n3r71_774"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 1, 12], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-savedrbp", "xfn_n3r71_775", 2, True, [0, "xfn_n3r71_775"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 0], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xadd-old-adr", "xfn_n3r71_776", 2, True, [0, "xfn_n3r71_776"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [72, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-rmw-cmpxchg-old-adr", "xfn_n3r71_777", 2, True, [0, "xfn_n3r71_777"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [74, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-partial8-over-adr", "xfn_n3r71_778", 2, True, [0, "xfn_n3r71_778"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [39, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-partial16-over-adr", "xfn_n3r71_779", 2, True, [0, "xfn_n3r71_779"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [144, 5, -34, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-partial32hi-over-adr", "xfn_n3r71_780", 2, True, [0, "xfn_n3r71_780"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [136, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-partial32hi-over-adr-r12", "xfn_n3r71_781", 2, True, [0, "xfn_n3r71_781"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 1, 12], [3, 5, -40, 1], [4, 0, 0], [136, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-xmm-movss-over-adr", "xfn_n3r71_782", 2, True, [0, "xfn_n3r71_782"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [79, 0, 0], [115, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-nhr-xchg-hp", "xfn_n3r71_783", 0, True, [0, "xfn_n3r71_783"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [4, 0, 40], [3, 5, -24, 0], [73, 5, -24, 12], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-xadd-hp", "xfn_n3r71_784", 0, True, [0, "xfn_n3r71_784"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [4, 0, 0], [3, 5, -24, 0], [72, 5, -24, 12], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-cmpxchg-hpcopy", "xfn_n3r71_785", 0, True, [0, "xfn_n3r71_785"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [1, 6, 12], [4, 0, 0], [3, 5, -24, 0], [74, 5, -24, 6], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-partial32hi-hp", "xfn_n3r71_786", 0, True, [0, "xfn_n3r71_786"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [3, 5, -24, 12], [4, 0, 0], [136, 5, -20, 0], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-xchg-unsaved-r13", "xfn_n3r71_787", 0, True, [0, "xfn_n3r71_787"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [1, 6, 13], [4, 0, 40], [3, 5, -24, 0], [73, 5, -24, 6], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-unaligned-movmr-r12", "xfn_n3r71_788", 2, True, [0, "xfn_n3r71_788"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -44, 12], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-partial32-store-r12", "xfn_n3r71_789", 2, True, [0, "xfn_n3r71_789"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [136, 5, -40, 12], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-nhr-r12-lea0-ptr60-andri", "xfn_n3r71_790", 0, True, [0, "xfn_n3r71_790"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [16, 12, "xsym_0"], [14, 7, 12, 0], [31, 7, -8], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-r12-lea1-forge", "xfn_n3r71_791", 0, True, [0, "xfn_n3r71_791"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [14, 7, 12, 1], [7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-rc-k57-uninit-root", "xfn_n3r71_792", 4, True, [0, "xfn_n3r71_792"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 5, -64, 0], [2, 3, 5, -64], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r71-frameless-key56-right-merge", "xfn_n3r71_793", 0, True, [0, "xfn_n3r71_793"], [28, 7, 7], [5, "e", 76], [2, 0, 4, 0], [7, 77], [0, 76], [4, 0, 40], [0, 77], [35, 0, 3], [34, 0, 3], [1, 7, 0], [7, "rt_unwind_return"])
    ]

# Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
# teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
# local
def xav_air_negative_tests_r73_low1_low2():
    callee = ["xfn_n3r73_callee", 0, 80, True, [[0, "xfn_n3r73_callee"], [4, 0, 8], [21]]]
    return [
        xav_amir_neg("air-mir-neg-r73-a1-push-add-sub-reload", "xfn_n3r73_794", 2, True, [0, "xfn_n3r73_794"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -96], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-a2-push-pop-sub-reload", "xfn_n3r73_795", 2, True, [0, "xfn_n3r73_795"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [19, 2], [12, 4, 8], [2, 1, 5, -96], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-a3-spill-add-sub-reload", "xfn_n3r73_796", 2, True, [0, "xfn_n3r73_796"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -88, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -88], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-a4-push-add-sub-pop", "xfn_n3r73_797", 2, True, [0, "xfn_n3r73_797"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [11, 4, 8], [12, 4, 8], [19, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-a6-teardown-reframe-reload", "xfn_n3r73_798", 2, True, [0, "xfn_n3r73_798"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [2, 3, 5, -16], [1, 4, 5], [19, 5], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-n3-rmw-known-ptr-andm8", "xfn_n3r73_799", 2, True, [0, "xfn_n3r73_799"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [1, 1, 0], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-r1-rc-adr-across-gc-root", "xfn_n3r73_800", 4, True, [0, "xfn_n3r73_800"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [3, 5, -64, 0], [9, "rt_b_cons"], [2, 3, 5, -64], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-r1b-rc-adr-across-gc-launder", "xfn_n3r73_801", 4, True, [0, "xfn_n3r73_801"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [3, 5, -64, 0], [9, "rt_b_cons"], [2, 3, 5, -64], [35, 3, 3], [34, 3, 3], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-k1-rc-k57-uninit-pop-root", "xfn_n3r73_802", 4, True, [0, "xfn_n3r73_802"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 4, 0, 0], [19, 3], [12, 4, 8], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-neg-r73-e1-join-adr-clob-launder",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_n3r73_803",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_n3r73_803"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [28, 7, 7],
                            [5, "e", 76],
                            [2, 1, 5, 8],
                            [3, 5, -40, 1],
                            [7, 77],
                            [0, 76],
                            [9, "xfn_n3r73_callee"],
                            [3, 5, -40, 1],
                            [0, 77],
                            [2, 1, 5, -40],
                            [35, 1, 3],
                            [34, 1, 3],
                            [4, 7, 8],
                            [4, 6, 16],
                            [1, 3, 1],
                            [9, "rt_b_cons"],
                            [0, 9],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        cons(
            "air-mir-neg-r73-e1b-clob-reload-launder",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_n3r73_804",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_n3r73_804"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_n3r73_callee"],
                            [3, 5, -40, 1],
                            [2, 1, 5, -40],
                            [35, 1, 3],
                            [34, 1, 3],
                            [4, 7, 8],
                            [4, 6, 16],
                            [1, 3, 1],
                            [9, "rt_b_cons"],
                            [0, 9],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        cons(
            "air-mir-neg-r73-e1c-join-adr-clob-andm8",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_n3r73_805",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_n3r73_805"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [28, 7, 7],
                            [5, "e", 76],
                            [2, 1, 5, 8],
                            [3, 5, -40, 1],
                            [7, 77],
                            [0, 76],
                            [9, "xfn_n3r73_callee"],
                            [3, 5, -40, 1],
                            [0, 77],
                            [2, 1, 5, -40],
                            [31, 1, -8],
                            [4, 7, 8],
                            [4, 6, 16],
                            [1, 3, 1],
                            [9, "rt_b_cons"],
                            [0, 9],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        xav_amir_neg("air-mir-neg-r73-j4-join-vdeep-adr-fallthrough", "xfn_n3r73_806", 2, True, [0, "xfn_n3r73_806"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 512], [28, 7, 7], [5, "e", 76], [2, 1, 5, 8], [3, 5, -480, 1], [0, 76], [2, 1, 5, -480], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-n6-partial32-over-fx-r12", "xfn_n3r73_807", 2, True, [0, "xfn_n3r73_807"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [3, 5, -40, 0], [136, 5, -40, 12], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-n7-unaligned-over-fx-r12", "xfn_n3r73_808", 2, True, [0, "xfn_n3r73_808"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [3, 5, -48, 0], [3, 5, -40, 0], [3, 5, -44, 12], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-l1-rc-push-pop-sub-reload", "xfn_n3r73_809", 4, True, [0, "xfn_n3r73_809"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 1, 5, 8], [18, 1], [19, 2], [12, 4, 8], [2, 1, 5, -88], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-l2-rc-spill-add-sub-reload", "xfn_n3r73_810", 4, True, [0, "xfn_n3r73_810"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 1, 5, 8], [3, 5, -80, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -80], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r73-n10-rc-k57-uninit-launder", "xfn_n3r73_811", 4, True, [0, "xfn_n3r73_811"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 5, -64, 0], [2, 3, 5, -64], [35, 3, 3], [34, 3, 3], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
# 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
# CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
# local
def xav_air_negative_tests_r75_low2():
    callee = ["xfn_n3r75_callee", 0, 80, True, [[0, "xfn_n3r75_callee"], [4, 0, 8], [21]]]
    return [
        xav_amir_neg("air-mir-neg-r75-k17-xpc-ptr-roundtrip", "xfn_n3r75_812", 2, True, [0, "xfn_n3r75_812"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [17, "xpc_r75", 0], [16, 1, "xpc_r75"], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k70-tcb-store-ptr-reload", "xfn_n3r75_813", 2, True, [0, "xfn_n3r75_813"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [70, 11, 0], [3, 11, 328, 0], [70, 1, 328], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k71-gs328-ptr-roundtrip", "xfn_n3r75_814", 2, True, [0, "xfn_n3r75_814"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [71, 328, 0], [70, 1, 328], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k72-xadd-ptr-into-slot", "xfn_n3r75_815", 2, True, [0, "xfn_n3r75_815"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [4, 2, 8], [3, 5, -40, 2], [72, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k73-xchg-ptr-into-slot", "xfn_n3r75_816", 2, True, [0, "xfn_n3r75_816"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [4, 2, 8], [3, 5, -40, 2], [73, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k79-movq-ptr-roundtrip", "xfn_n3r75_817", 2, True, [0, "xfn_n3r75_817"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [79, 0, 0], [80, 1, 0], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si", "xfn_n3r75_818", 2, True, [0, "xfn_n3r75_818"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [92, 0, 0], [93, 1, 0], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-b56j-join-cons-andm8", "xfn_n3r75_819", 2, True, [0, "xfn_n3r75_819"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [28, 7, 7], [5, "e", 76], [2, 2, 5, 8], [0, 76], [9, "rt_b_cons"], [1, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        cons(
            "air-mir-neg-r75-b56d-usercall-revive-cons-andm8",
            [
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                [
                    [
                        "xfn_n3r75_820",
                        2,
                        80,
                        True,
                        [
                            [0, "xfn_n3r75_820"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 2],
                            [18, 3],
                            [20, 7],
                            [12, 4, 64],
                            [9, "xfn_n3r75_callee"],
                            [4, 1, 8],
                            [4, 7, 8],
                            [4, 6, 16],
                            [4, 2, 24],
                            [9, "rt_b_cons"],
                            [1, 1, 0],
                            [31, 1, -8],
                            [1, 3, 1],
                            [9, "rt_b_cons"],
                            [0, 9],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        xav_amir_neg("air-mir-neg-r75-p2-rmw-nonrc-uninit", "xfn_n3r75_821", 2, True, [0, "xfn_n3r75_821"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [135, 2, 5, -48], [3, 5, -48, 2], [11, 4, 8], [12, 4, 8], [4, 0, 8], [73, 5, -88, 0], [1, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-p2b-xadd-nonrc-uninit", "xfn_n3r75_822", 2, True, [0, "xfn_n3r75_822"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [135, 2, 5, -48], [3, 5, -48, 2], [11, 4, 8], [12, 4, 8], [4, 0, 8], [72, 5, -88, 0], [1, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-t3-a6-pop-after-reframe", "xfn_n3r75_823", 2, True, [0, "xfn_n3r75_823"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -88, 1], [2, 3, 5, -16], [1, 4, 5], [19, 5], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [19, 1], [12, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-f1-movrr-adr-empty-fpm", "xfn_n3r75_824", 2, True, [0, "xfn_n3r75_824"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [1, 2, 1], [1, 1, 2], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-p3-bsr-retaddr-root", "xfn_n3r75_825", 2, True, [0, "xfn_n3r75_825"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [189, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-p3b-bsf-retaddr-root", "xfn_n3r75_826", 2, True, [0, "xfn_n3r75_826"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [78, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-r75-p3c-popcnt-retaddr-root", "xfn_n3r75_827", 2, True, [0, "xfn_n3r75_827"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [139, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
# by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
def xav_air_mir_pos_nilm() -> list[Any]:
    return [
        cons(
            "air-mir-pos-nilm-loop7-spill-sar-string-ref",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_nilm_pos_1",
                        1,
                        96,
                        True,
                        [
                            [0, "xfn_nilm_pos_1"],
                            [18, 5],
                            [1, 5, 4],
                            [20, 1],
                            [18, 3],
                            [12, 4, 16],
                            [1, 3, 2],
                            [36, 7, 3],
                            [3, 5, -24, 7],
                            [142, 5, -32, 7],
                            [4, 11, 7],
                            [28, 11, 11],
                            [5, "s", 75],
                            [0, 76],
                            [15, 7, "xstr_1"],
                            [11, 7, 2],
                            [1, 1, 11],
                            [34, 1, 2],
                            [2, 0, 5, -24],
                            [67, 0],
                            [34, 0, 3],
                            [31, 0, 120],
                            [1, 6, 0],
                            [9, "rt_b_string_ref"],
                            [1, 7, 3],
                            [1, 6, 0],
                            [9, "rt_str_append2"],
                            [2, 1, 5, -32],
                            [12, 1, 1],
                            [3, 5, -32, 1],
                            [1, 3, 0],
                            [1, 11, 1],
                            [28, 1, 1],
                            [5, "ns", 76],
                            [0, 75],
                            [1, 0, 3],
                            [150, 224, 0],
                            [2, 3, 5, -16],
                            [1, 4, 5],
                            [19, 5],
                            [21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-nilm-loop7-reg-lea-sar-string-ref",
            [
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                [
                    [
                        "xfn_nilm_pos_2",
                        0,
                        0,
                        True,
                        [
                            [0, "xfn_nilm_pos_2"],
                            [1, 0, 2],
                            [36, 7, 3],
                            [4, 6, 7],
                            [7, 75],
                            [0, 76],
                            [14, 2, 6, -1],
                            [1, 1, 6],
                            [34, 1, 2],
                            [1, 11, 7],
                            [67, 11],
                            [1, 1, 11],
                            [34, 1, 3],
                            [31, 1, 120],
                            [1, 0, 1],
                            [1, 6, 2],
                            [0, 75],
                            [28, 6, 6],
                            [5, "ns", 76],
                            [15, 7, "xstr_1"],
                            [11, 7, 2],
                            [1, 6, 0],
                            [9, "rt_b_string_ref"],
                            [21]
                        ]
                    ]
                ]
            ]
        )
    ]

# Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads.
def xav_air_neg_nilm_cases() -> list[Any]:
    return [
        xav_amir_neg("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1", 2, True, [0, "xfn_nilm_neg_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [28, 6, 6], [5, "e", 77], [4, 7, 7], [0, 77], [14, 1, 7, -1], [34, 1, 3], [3, 5, -24, 1], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2", 2, True, [0, "xfn_nilm_neg_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -32, 7], [28, 6, 6], [5, "e", 78], [142, 5, -32, 7], [0, 78], [2, 0, 5, -32], [12, 0, 1], [34, 0, 3], [3, 5, -24, 0], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]),
        xav_amir_neg("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3", 2, True, [0, "xfn_nilm_neg_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 7], [2, 1, 0, -1], [35, 1, 8], [12, 1, 8], [3, 5, -24, 1], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21])
    ]

# Expected rejection reasons for `xav-air-neg-nilm-cases`.
def xav_air_neg_nilm_expected() -> XaiStrPairList:
    return [
        cons(
            "air-mir-neg-nilm-merge-param-and-7",
            "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-nilm-slot-merge-param-and-7",
            "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-nilm-const7-hdr-launder",
            "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        )
    ]

