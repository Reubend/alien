# [Alien pure view (python) | 186 fns, 0 structs | 0 effectful]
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

# Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
# unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
def xav_fp_base_ea(base: int, rsp: int, framed: bool, fpm: XaiFpMap):
    if al_num_eq(base, 4):
        return rsp
    elif al_num_eq(base, 5):
        if al_truthy(framed):
            return -8
        else:
            return sym("raw")
    elif al_num_eq(al_len(fpm), 0):
        return None
    else:
        return al_map_get_or(fpm, base, None)

# 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
# every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
def xav_fp_mask(fpm: XaiFpMap) -> int:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return 48
    else:
        return xav_fp_mask_loop(fpm, 0, 48)

# Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived.
def xav_fp_mask_loop(fpm: XaiFpMap, r: int, acc: int) -> int:
    if (r >= 16):
        return acc
    else:
        return xav_fp_mask_loop(fpm, al_wrap((r + 1)), ((acc | xav_bitm(r)) if (r in fpm) else acc))

# Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping.
def xav_fpm_del_reg(fpm: XaiFpMap, r: int) -> XaiFpMap:
    if al_truthy(xav_fpm_bare_p(fpm)):
        return fpm
    else:
        f1 = (map_del(fpm, r) if (r in fpm) else fpm)
        if (al_wrap((r + 16)) in f1):
            return map_del(f1, al_wrap((r + 16)))
        else:
            return f1

# Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
# catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
def xav_fpm_del_mask_loop(fpm: XaiFpMap, mask: int, r: int) -> XaiFpMap:
    if (al_num_eq(mask, 0) or (r >= 16) or al_num_eq(al_len(fpm), 0)):
        return fpm
    elif al_num_eq((mask & 1), 0):
        return xav_fpm_del_mask_loop(fpm, (mask >> 1), al_wrap((r + 1)))
    else:
        f1 = (map_del(fpm, r) if (r in fpm) else fpm)
        f2 = (map_del(f1, al_wrap((r + 16))) if (al_wrap((r + 16)) in f1) else f1)
        return xav_fpm_del_mask_loop(f2, (mask >> 1), al_wrap((r + 1)))

# Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
# set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
def xav_fpm_del_mask(fpm: XaiFpMap, mask: int) -> XaiFpMap:
    if (al_num_eq(mask, 0) or al_truthy(xav_fpm_bare_p(fpm))):
        return fpm
    else:
        ret_rdi_fp = al_bool((not al_num_eq((mask & 65536), 0)))
        be = (al_map_get_or(fpm, 7, None) if al_truthy(ret_rdi_fp) else None)
        f1 = xav_fpm_del_mask_loop(fpm, (mask & 65535), 0)
        if (al_truthy(ret_rdi_fp) and (not (be is None))):
            return map_put(f1, 0, be)
        else:
            return f1

# Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
# any catch-record provenance it carried.
def xav_fpm_taint_mask(fpm: XaiFpMap, mask: int, r: int) -> XaiFpMap:
    if (r >= 16):
        return fpm
    elif (al_num_eq((mask & xav_bitm(r)), 0) or al_num_eq(r, 4) or al_num_eq(r, 5)):
        return xav_fpm_taint_mask(fpm, mask, al_wrap((r + 1)))
    else:
        return xav_fpm_taint_mask(map_put((map_del(fpm, al_wrap((r + 16))) if (al_wrap((r + 16)) in fpm) else fpm), r, sym("raw")), mask, al_wrap((r + 1)))

# Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
# `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
# offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
# record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
def xav_fpm_tc_prov(fpm: XaiFpMap, r: int):
    if al_truthy(xav_fpm_bare_p(fpm)):
        return None
    else:
        return al_map_get_or(fpm, al_wrap((r + 16)), None)

# Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
# offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
# exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
def xav_fpm_tc_kind(fpm: XaiFpMap, r: int):
    if al_truthy(xav_fpm_bare_p(fpm)):
        return None
    else:
        p = al_map_get_or(fpm, al_wrap((r + 16)), None)
        if (pairp(p) and al_equal(tail(p), 0)):
            return head(p)
        else:
            return None

# Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
# free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
def xav_tc_canon(p):
    if (pairp(p) and (not numberp(tail(p)))):
        return sym("raw")
    else:
        return p

# TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
# `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
# non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
# record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
# offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
# 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
# through nor become gs:[208].
def xav_tc_canon_fpm(fpm: XaiFpMap, p):
    cf = al_map_get_or(fpm, 32, None)
    if (not pairp(p)):
        return p
    elif (al_eq(head(p), sym("ctop")) and al_equal(tail(p), 32)):
        if al_eq(cf, sym("cnonempty")):
            return cons(sym("cslot"), 0)
        else:
            return sym("raw")
    elif (al_eq(cf, sym("cempty")) and al_eq(head(p), sym("tcb")) and al_equal(tail(p), 8704)):
        return cons(sym("cslot"), 0)
    else:
        return p

# Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
# current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
# record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
# 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
# is kept: every verified function leaves gs:[208] as it found it.
def xav_fpm_drop_catch_facts(fpm: XaiFpMap) -> XaiFpMap:
    f1 = (map_del(fpm, 32) if (32 in fpm) else fpm)
    f2 = (map_del(f1, 33) if (33 in f1) else f1)
    if (34 in f2):
        return map_del(f2, 34)
    else:
        return f2

# Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
# or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
def xav_tc_prov_add(p, imm):
    if (p is None):
        return None
    elif pairp(p):
        return xav_tc_canon(cons(head(p), xav_fpm_add_off(tail(p), imm)))
    else:
        return sym("raw")

# Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
# only included, widens to 'raw.
def xav_tc_join(a, b):
    if ((a is None) and (b is None)):
        return None
    elif al_equal(a, b):
        return a
    else:
        return sym("raw")

# True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`).
def xav_tc_any_p(fpm: XaiFpMap, mask: int, r: int) -> bool:
    if ((r >= 16) or al_num_eq((mask >> (r & 63)), 0) or al_truthy(xav_fpm_bare_p(fpm))):
        return None
    elif ((not al_num_eq((mask & xav_bit(r)), 0)) and (al_wrap((r + 16)) in fpm)):
        return True
    else:
        return xav_tc_any_p(fpm, mask, al_wrap((r + 1)))

# Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw).
def xav_fpm_tc_taint_mask(fpm: XaiFpMap, mask: int, r: int) -> XaiFpMap:
    if (r >= 16):
        return fpm
    elif (al_num_eq((mask & xav_bit(r)), 0) or al_num_eq(r, 4) or al_num_eq(r, 5)):
        return xav_fpm_tc_taint_mask(fpm, mask, al_wrap((r + 1)))
    else:
        return xav_fpm_tc_taint_mask(map_put(fpm, al_wrap((r + 16)), sym("raw")), mask, al_wrap((r + 1)))

# True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
# fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
# (TC pointers) and saved rbp/rsp words.
# local
def xav_tc_catch_stack_overlap_p(off: int, w: int) -> bool:
    end = al_wrap((off + w))
    return (
        (al_bool((off < 63392)) and al_bool((end > 8704))) or
        (al_bool((off < 69632)) and al_bool((end > 66624)))
    )

# Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
# holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
# audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
# gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
# cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
# gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
# chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
# unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
# outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
def xav_tc_clean_p(off: int, w: int) -> bool:
    end = al_wrap((off + w))
    return (
        (al_bool((off >= 16)) and al_bool((end <= 24))) or
        (
            (al_bool((off >= 32)) and al_bool((end <= 40))) or
            (
                (al_bool((off >= 40)) and al_bool((end <= 48))) or
                (
                    (al_bool((off >= 56)) and al_bool((end <= 64))) or
                    (
                        (al_bool((off >= 200)) and al_bool((end <= 208))) or
                        (
                            (al_bool((off >= 216)) and al_bool((end <= 224))) or
                            (
                                (al_bool((off >= 232)) and al_bool((end <= 264))) or
                                (
                                    (al_bool((off >= 320)) and al_bool((end <= 336))) or
                                    (
                                        (al_bool((off >= 512)) and al_bool((end <= 8704))) or
                                        (
                                            (al_bool((off >= 65480)) and al_bool((end <= 65504))) or
                                            (
                                                (al_bool((off >= 69744)) and al_bool((end <= 69800))) or
                                                (al_bool((off >= 70016)) and al_bool((end <= 70032)))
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

# Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
# 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
# (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
# bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
# is nil.
def xav_tc_load_taint(p, disp, w: int) -> int:
    if (p is None):
        return 0
    elif ((not pairp(p)) or
        (not numberp(tail(p))) or
        (not (numberp(disp) and (disp >= -1000000000) and (disp <= 1000000000)))):
        return 3
    else:
        e = al_wrap((tail(p) + disp))
        end = al_wrap((e + w))
        if al_eq(head(p), sym("tcb")):
            if al_truthy(xav_tc_clean_p(e, w)):
                return 0
            else:
                return 3
        elif ((e < 0) or (end > 32)):
            return 3
        else:
            return ((1 if (e < 8) else 0) | (2 if ((e < 24) and (end > 8)) else 0))

# True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
# base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
# local
def xav_fpm_tc_stack_load_p(fpm: XaiFpMap, base: int, disp: Any, w: int) -> bool:
    return al_bool((not al_num_eq((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & 2), 0)))

# True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1).
# local
def xav_fpm_tc_ptr_load_p(fpm: XaiFpMap, base: int, disp: Any, w: int) -> bool:
    return al_bool((not al_num_eq((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & 1), 0)))

# Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
# a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
# local
def xav_fpm_load_dst(f0: XaiFpMap, fpm: XaiFpMap, d: int, base: int, disp: Any, w: int) -> XaiFpMap:
    tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w)
    f1 = (f0 if al_num_eq((tm & 2), 0) else map_put(f0, d, sym("raw")))
    if al_num_eq((tm & 1), 0):
        return f1
    else:
        return map_put(f1, al_wrap((d + 16)), sym("raw"))

# TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
# plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
def xav_tc_gs_load_prov(off, w: int):
    if (not (numberp(off) and (off >= -1000000000) and (off <= 1000000000))):
        return sym("raw")
    elif (al_num_eq(off, 0) and al_num_eq(w, 8)):
        return cons(sym("tcb"), 0)
    elif (al_num_eq(off, 208) and al_num_eq(w, 8)):
        return cons(sym("ctop"), 0)
    elif al_truthy(xav_tc_clean_p(off, w)):
        return None
    else:
        return sym("raw")

# True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
# unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
def xav_tc_gs_stack_load_p(off, w: int) -> bool:
    if (not (numberp(off) and (off >= -1000000000) and (off <= 1000000000))):
        return True
    elif (al_num_eq(w, 8) and (al_num_eq(off, 0) or al_num_eq(off, 208))):
        return None
    else:
        return al_bool((not al_truthy(xav_tc_clean_p(off, w))))

# Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base.
def xav_fpm_add_off(base_ea, imm):
    if (numberp(base_ea) and
        numberp(imm) and
        (base_ea >= -1000000000) and
        (base_ea <= 1000000000) and
        (imm >= -1000000000) and
        (imm <= 1000000000)):
        return al_wrap((base_ea + imm))
    else:
        return sym("raw")

# Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
# or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
# offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
# joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
# 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
# 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
# intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
# shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
# nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
def xav_step_fpm_core(ins: list[Any], rsp: int, framed: bool, fpm: XaiFpMap, rmask: int, wmask: int) -> XaiFpMap:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
        return fpm
    elif al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return xav_fpm_del_mask(fpm, wmask)
        else:
            src = xav_fp_base_ea(s, rsp, framed, fpm)
            tp = xav_fpm_tc_prov(fpm, s)
            f0 = xav_fpm_del_reg(fpm, d)
            f1 = (f0 if (src is None) else map_put(f0, d, src))
            if (tp is None):
                return f1
            else:
                return map_put(f1, al_wrap((d + 16)), tp)
    elif al_equal(__xar_case_k, 14):
        d = xav_i1(ins)
        base = xav_i2(ins)
        disp = xav_i3(ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return xav_fpm_del_mask(fpm, wmask)
        else:
            be = xav_fp_base_ea(base, rsp, framed, fpm)
            tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, base), disp))
            f0 = xav_fpm_del_reg(fpm, d)
            f1 = (f0 if (be is None) else map_put(f0, d, xav_fpm_add_off(be, disp)))
            if (tp is None):
                return f1
            else:
                return map_put(f1, al_wrap((d + 16)), tp)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        delta = (imm if al_num_eq(op, 11) else (al_wrap((0 - imm)) if (numberp(imm) and (imm >= -1000000000) and (imm <= 1000000000)) else sym("raw")))
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return xav_fpm_del_mask(fpm, wmask)
        else:
            tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, d), delta))
            f0 = xav_fpm_del_reg(fpm, d)
            f1 = (map_put(f0, d, xav_fpm_add_off(fpm.get(d), delta)) if (d in fpm) else f0)
            if (tp is None):
                return f1
            else:
                return map_put(f1, al_wrap((d + 16)), tp)
    elif al_equal(__xar_case_k, 76):
        d = xav_i2(ins)
        s = xav_i3(ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return xav_fpm_del_mask(fpm, wmask)
        else:
            da = (fpm.get(d) if (d in fpm) else None)
            sa = xav_fp_base_ea(s, rsp, framed, fpm)
            tp = xav_tc_join(xav_fpm_tc_prov(fpm, d), xav_fpm_tc_prov(fpm, s))
            f0 = xav_fpm_del_reg(fpm, d)
            f1 = (f0 if ((da is None) and (sa is None)) else (map_put(f0, d, da) if al_equal(da, sa) else map_put(f0, d, sym("raw"))))
            if (tp is None):
                return f1
            else:
                return map_put(f1, al_wrap((d + 16)), tp)
    elif al_equal(__xar_case_k, 148):
        d = xav_i1(ins)
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return xav_fpm_del_mask(fpm, wmask)
        else:
            f0 = xav_fpm_del_reg(fpm, d)
            f1 = (
                map_put(f0, d, sym("raw"))
                if ((not (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) is None)) or
                    (not (xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm) is None)))
                else f0
            )
            if ((not (xav_fpm_tc_prov(fpm, xav_i2(ins)) is None)) or
                (not (xav_fpm_tc_prov(fpm, xav_i3(ins)) is None))):
                return map_put(f1, al_wrap((d + 16)), sym("raw"))
            else:
                return f1
    elif al_equal(__xar_case_k, 70):
        d = xav_i1(ins)
        off = xav_i2(ins)
        f0 = xav_fpm_del_reg(fpm, xav_i1(ins))
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return f0
        else:
            f1 = (map_put(f0, d, sym("raw")) if al_truthy(xav_tc_gs_stack_load_p(off, 8)) else f0)
            tp = xav_tc_gs_load_prov(off, 8)
            if (tp is None):
                return f1
            else:
                return map_put(f1, al_wrap((d + 16)), tp)
    elif al_equal(__xar_case_k, 2):
        d = xav_i1(ins)
        base = xav_i2(ins)
        disp = xav_i3(ins)
        f0 = xav_fpm_del_reg(fpm, xav_i1(ins))
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return f0
        elif (al_eq(xav_fpm_tc_kind(fpm, base), sym("ctop")) and al_equal(disp, 0)):
            return map_put(f0, al_wrap((d + 16)), cons(sym("cprev"), 0))
        else:
            return xav_fpm_load_dst(f0, fpm, d, base, disp, 8)
    elif al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245):
        d = xav_i1(ins)
        w = (lambda __xar_k: (1 if al_equal(__xar_k, 38) else (2 if al_equal(__xar_k, 143) or al_equal(__xar_k, 245) else 4)))(op)
        f0 = xav_fpm_del_reg(fpm, xav_i1(ins))
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return f0
        else:
            return xav_fpm_load_dst(f0, fpm, d, xav_i2(ins), xav_i3(ins), w)
    elif al_equal(__xar_case_k, 261):
        d = xav_i1(ins)
        f0 = xav_fpm_del_reg(fpm, xav_i1(ins))
        if (al_num_eq(d, 4) or al_num_eq(d, 5) or (xav_fpm_tc_prov(fpm, xav_i2(ins)) is None)):
            return f0
        else:
            return map_put(map_put(f0, d, sym("raw")), al_wrap((d + 16)), sym("raw"))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        d = xav_i1(ins)
        f0 = xav_fpm_del_reg(fpm, xav_i1(ins))
        if (al_num_eq(d, 4) or
            al_num_eq(d, 5) or
            ((xav_fpm_tc_prov(fpm, xav_i2(ins)) is None) and (xav_fpm_tc_prov(fpm, xav_i3(ins)) is None))):
            return f0
        else:
            return map_put(map_put(f0, d, sym("raw")), al_wrap((d + 16)), sym("raw"))
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        d = xav_i3(ins)
        f0 = xav_fpm_del_reg(fpm, xav_i3(ins))
        if (al_num_eq(d, 4) or al_num_eq(d, 5)):
            return f0
        else:
            return xav_fpm_load_dst(f0, fpm, d, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 74):
        f0 = xav_fpm_del_reg(fpm, 0)
        tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, xav_i1(ins)), xav_i2(ins), 8)
        f1 = (map_put(f0, 0, sym("raw")) if ((0 in fpm) or (not al_num_eq((tm & 2), 0))) else f0)
        if ((16 in fpm) or (not al_num_eq((tm & 1), 0))):
            return map_put(f1, 16, sym("raw"))
        else:
            return f1
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 93):
        return xav_fpm_del_reg(fpm, xav_i1(ins))
    else:
        if al_num_eq(wmask, 0):
            return fpm
        else:
            zero_p = (
                (al_bool(al_num_eq(op, 24)) or (al_bool(al_num_eq(op, 27)) or al_bool(al_num_eq(op, 163)))) and
                al_equal(xav_i1(ins), xav_i2(ins))
            )
            f0 = (
                xav_fpm_taint_mask(fpm, wmask, 0)
                if ((not al_truthy(zero_p)) and (not al_num_eq((rmask & xav_fp_mask(fpm)), 0)))
                else xav_fpm_del_mask(fpm, wmask)
            )
            if ((not al_truthy(zero_p)) and al_truthy(xav_tc_any_p(fpm, rmask, 0))):
                return xav_fpm_tc_taint_mask(f0, wmask, 0)
            else:
                return f0

# Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
# at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
def xav_step_fpm(ins: list[Any], rsp: int, framed: bool, fpm: XaiFpMap, rmask: int, wmask: int) -> XaiFpMap:
    op = head(ins)
    return xav_step_fpm_core(ins, rsp, framed, (
        xav_fpm_catch_changed(fpm)
        if (al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 53) or
            ((al_num_eq(op, 71) or al_num_eq(op, 150)) and
                al_truthy((
                    lambda off:
                        (al_bool((not numberp(off))) or (al_bool((off < 216)) and al_bool((off > 200))))
                )(nth(1, ins)))))
        else fpm
    ), rmask, wmask)

# State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
# still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
# unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
def xav_fpm_catch_changed(fpm: XaiFpMap) -> XaiFpMap:
    f0 = (map_del(fpm, 42) if (42 in fpm) else fpm)
    if al_truthy(xav_fpm_bare_p(f0)):
        return f0
    else:
        return xav_fpm_catch_changed_loop(xav_fpm_drop_catch_facts(f0), 0)

# Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw.
def xav_fpm_catch_changed_loop(fpm: XaiFpMap, r: int) -> XaiFpMap:
    if (r >= 16):
        return fpm
    else:
        p = al_map_get_or(fpm, al_wrap((r + 16)), None)
        return xav_fpm_catch_changed_loop((
            map_put(fpm, al_wrap((r + 16)), sym("raw"))
            if (pairp(p) and (not al_eq(head(p), sym("tcb"))))
            else fpm
        ), al_wrap((r + 1)))

# Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
# non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
def xav_fpm_us(fpm: XaiFpMap):
    if al_num_eq(al_len(fpm), 0):
        return None
    else:
        return al_map_get_or(fpm, 40, None)

# `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty.
def xav_fpm_us_put(fpm: XaiFpMap, u) -> XaiFpMap:
    if (not (u is None)):
        return map_put(fpm, 40, u)
    elif (40 in fpm):
        return map_del(fpm, 40)
    else:
        return fpm

# True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
# GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
def xav_fpm_bare_p(fpm: XaiFpMap) -> bool:
    n = al_len(fpm)
    if al_num_eq(n, 0):
        return True
    elif (n > 3):
        return None
    else:
        return al_bool(al_num_eq(n, al_wrap(((1 if (40 in fpm) else 0) + al_wrap(((1 if (41 in fpm) else 0) + (1 if (42 in fpm) else 0)))))))

# Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point.
def xav_fpm_nz(fpm: XaiFpMap) -> int:
    if al_num_eq(al_len(fpm), 0):
        return 0
    else:
        return al_map_get_or(fpm, 42, 0)

# `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0.
def xav_fpm_nz_put(fpm: XaiFpMap, nz: int) -> XaiFpMap:
    if (not al_num_eq(nz, 0)):
        return map_put(fpm, 42, nz)
    elif (42 in fpm):
        return map_del(fpm, 42)
    else:
        return fpm

# Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty.
def xav_fpm_hp(fpm: XaiFpMap):
    if al_num_eq(al_len(fpm), 0):
        return None
    else:
        return al_map_get_or(fpm, 41, None)

# `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty.
def xav_fpm_hp_put(fpm: XaiFpMap, hp) -> XaiFpMap:
    if ((hp is None) or
        (al_num_eq(nth(0, hp), 0) and
            al_num_eq(nth(1, hp), 0) and
            al_num_eq(nth(2, hp), 0) and
            al_num_eq(nth(3, hp), 0) and
            (nth(4, hp) is None))):
        if (41 in fpm):
            return map_del(fpm, 41)
        else:
            return fpm
    else:
        return map_put(fpm, 41, hp)

# Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1.
# local
def xav_hp_pre_get(pre, r: int) -> int:
    if (pre is None):
        return -1
    elif al_num_eq(head(head(pre)), r):
        return tail(head(pre))
    elif (head(head(pre)) > r):
        return -1
    else:
        return xav_hp_pre_get(tail(pre), r)

# Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`.
# local
def xav_hp_pre_put(pre, r: int, d: int, acc):
    if (pre is None):
        return xav_us_revapp(acc, [cons(r, d)])
    elif al_num_eq(head(head(pre)), r):
        return xav_us_revapp(acc, cons(cons(r, d), tail(pre)))
    elif (head(head(pre)) > r):
        return xav_us_revapp(acc, cons(cons(r, d), pre))
    else:
        return xav_hp_pre_put(tail(pre), r, d, cons(head(pre), acc))

# Remove every register in `wmask` from ascending `hp-pre` alist `pre`.
# local
def xav_hp_pre_del_mask(pre, wmask: int, acc):
    if (pre is None):
        return xav_us_revapp(acc, None)
    elif (not al_num_eq((wmask & xav_bit(head(head(pre)))), 0)):
        return xav_hp_pre_del_mask(tail(pre), wmask, acc)
    else:
        return xav_hp_pre_del_mask(tail(pre), wmask, cons(head(pre), acc))

# Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`.
# local
def xav_hp_pre_inter(a, b, acc):
    if ((a is None) or (b is None)):
        return xav_us_revapp(acc, None)
    elif (head(head(a)) < head(head(b))):
        return xav_hp_pre_inter(tail(a), b, acc)
    elif (head(head(a)) > head(head(b))):
        return xav_hp_pre_inter(a, tail(b), acc)
    elif al_num_eq(tail(head(a)), tail(head(b))):
        return xav_hp_pre_inter(tail(a), tail(b), cons(head(a), acc))
    else:
        return xav_hp_pre_inter(tail(a), tail(b), acc)

# Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`.
def xav_hp_join(a, b):
    if ((a is None) or (b is None)):
        return None
    elif al_equal(a, b):
        return a
    else:
        r1 = nth(0, a)
        r2 = nth(0, b)
        g1 = nth(1, a)
        g2 = nth(1, b)
        k1 = nth(2, a)
        k2 = nth(2, b)
        rem = (r1 if (r1 < r2) else r2)
        g = (g1 if (g1 < g2) else g2)
        rk = (k1 if al_num_eq(k1, k2) else 0)
        hc = (nth(3, a) & nth(3, b))
        pre = xav_hp_pre_inter(nth(4, a), nth(4, b), None)
        if (al_num_eq(rem, 0) and
            al_num_eq(g, 0) and
            al_num_eq(rk, 0) and
            al_num_eq(hc, 0) and
            (pre is None)):
            return None
        else:
            return [rem, g, rk, hc, pre]

# True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
# (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
def xav_amir_hp_r12_ok_p(ins: list[Any], fpm: XaiFpMap, r12b: int) -> bool:
    op = head(ins)
    hp = xav_fpm_hp(fpm)
    rem = (0 if (hp is None) else nth(0, hp))
    grant = (0 if (hp is None) else nth(1, hp))
    hc = (0 if (hp is None) else nth(3, hp))
    if (al_num_eq(op, 11) and al_num_eq(xav_i1(ins), 12)):
        step = xav_i2(ins)
        return (
            (al_bool((step > 0)) and (al_bool(al_num_eq((step & 7), 0)) and al_bool((step <= rem))))
            if al_truthy(fixnump(step))
            else None
        )
    elif (al_num_eq(op, 14) and al_num_eq(xav_i1(ins), 12)):
        base = xav_i2(ins)
        step = xav_i3(ins)
        return (
            (
                al_bool((step > 0)) and
                (
                    al_bool(al_num_eq((step & 7), 0)) and
                    (
                        (al_bool(al_num_eq(base, 0)) and (al_bool((grant > 0)) and al_bool((step <= grant)))) or
                        (al_bool(al_num_eq(base, 12)) and al_bool((step <= rem)))
                    )
                )
            )
            if al_truthy(fixnump(step))
            else None
        )
    elif (al_num_eq(op, 1) and al_num_eq(xav_i1(ins), 12)):
        src = xav_i2(ins)
        return (
            (
                al_bool((src >= 0)) and
                (
                    al_bool((src < 16)) and
                    (
                        al_bool((not al_num_eq((r12b & xav_bit(src)), 0))) and
                        al_bool((not al_num_eq((hc & xav_bit(src)), 0)))
                    )
                )
            )
            if al_truthy(fixnump(src))
            else None
        )
    else:
        return None

# Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
# onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
def xav_amir_hp_step(ins: list[Any], op: int, wmask: int, r12_borrowed_p: bool, fpm: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap:
    if al_truthy(r12_borrowed_p):
        if (al_eq(fpm_out, fpm) and (xav_fpm_hp(fpm) is None)):
            return fpm_out
        else:
            return xav_fpm_hp_put(fpm_out, None)
    else:
        hp = xav_fpm_hp(fpm)
        if ((hp is None) and (not (al_num_eq(op, 4) or al_num_eq(op, 14) or al_num_eq(op, 1)))):
            if al_eq(fpm_out, fpm):
                return fpm_out
            else:
                return xav_fpm_hp_put(fpm_out, None)
        else:
            rem = (0 if (hp is None) else nth(0, hp))
            grant = (0 if (hp is None) else nth(1, hp))
            rk = (0 if (hp is None) else nth(2, hp))
            hc = (0 if (hp is None) else nth(3, hp))
            pre = (None if (hp is None) else nth(4, hp))
            rk1 = ((
                lambda k:
                    (k if (al_truthy(fixnump(k)) and (k > 0) and al_num_eq((k & 7), 0)) else 0)
            )(xav_i2(ins)) if (al_num_eq(op, 4) and al_num_eq(xav_i1(ins), 7)) else (0 if (not al_num_eq((wmask & 128), 0)) else rk))
            if (not al_num_eq((wmask & 8192), 0)):
                if ((hp is None) and al_num_eq(rk1, 0) and al_eq(fpm_out, fpm)):
                    return fpm_out
                else:
                    return xav_fpm_hp_put(fpm_out, [0, 0, rk1, 0, None])
            elif (not al_num_eq((wmask & 4096), 0)):
                rem1 = (al_wrap((rem - xav_i2(ins))) if (al_num_eq(op, 11) and
                    al_num_eq(xav_i1(ins), 12) and
                    al_truthy(fixnump(xav_i2(ins))) and
                    (rem >= xav_i2(ins))) else (al_wrap((grant - xav_i3(ins))) if (al_num_eq(op, 14) and
                    al_num_eq(xav_i1(ins), 12) and
                    al_num_eq(xav_i2(ins), 0) and
                    al_truthy(fixnump(xav_i3(ins))) and
                    (grant >= xav_i3(ins))) else (al_wrap((rem - xav_i3(ins))) if (al_num_eq(op, 14) and
                    al_num_eq(xav_i1(ins), 12) and
                    al_num_eq(xav_i2(ins), 12) and
                    al_truthy(fixnump(xav_i3(ins))) and
                    (rem >= xav_i3(ins))) else 0)))
                if ((hp is None) and al_num_eq(rem1, 0) and al_num_eq(rk1, 0) and al_eq(fpm_out, fpm)):
                    return fpm_out
                else:
                    return xav_fpm_hp_put(fpm_out, [rem1, 0, rk1, 0, None])
            else:
                grant1 = (grant if al_num_eq((wmask & 1), 0) else 0)
                hc1 = (hc & ((wmask ^ 65535) & 65535))
                pre0 = (None if (pre is None) else xav_hp_pre_del_mask(pre, wmask, None))
                pre1 = ((
                    lambda b:
                        (xav_hp_pre_put(pre0, xav_i1(ins), xav_i3(ins), None) if al_num_eq(b, 12) else (xav_hp_pre_put(pre0, xav_i1(ins), al_wrap((xav_hp_pre_get(pre, b) + xav_i3(ins))), None) if (xav_hp_pre_get(pre, b) >= 0) else pre0))
                )(xav_i2(ins)) if (al_num_eq(op, 14) and
                    (not al_num_eq(xav_i1(ins), 12)) and
                    al_truthy(fixnump(xav_i3(ins))) and
                    (xav_i3(ins) > 0) and
                    al_num_eq((xav_i3(ins) & 7), 0)) else (xav_hp_pre_put(pre0, xav_i1(ins), al_wrap((xav_hp_pre_get(pre, xav_i1(ins)) + xav_i2(ins))), None) if (al_num_eq(op, 11) and
                    (not al_num_eq(xav_i1(ins), 12)) and
                    al_truthy(fixnump(xav_i2(ins))) and
                    (xav_i2(ins) > 0) and
                    al_num_eq((xav_i2(ins) & 7), 0) and
                    (xav_hp_pre_get(pre, xav_i1(ins)) >= 0)) else ((
                    lambda s:
                        (xav_hp_pre_put(pre0, xav_i1(ins), 0, None) if al_num_eq(s, 12) else (xav_hp_pre_put(pre0, xav_i1(ins), xav_hp_pre_get(pre, s), None) if (xav_hp_pre_get(pre, s) >= 0) else pre0))
                )(xav_i2(ins)) if (al_num_eq(op, 1) and (not al_num_eq(xav_i1(ins), 12))) else pre0)))
                if (al_eq(fpm_out, fpm) and
                    al_num_eq(grant1, grant) and
                    al_num_eq(rk1, rk) and
                    al_num_eq(hc1, hc) and
                    al_eq(pre1, pre)):
                    return fpm_out
                elif (al_num_eq(rem, 0) and
                    al_num_eq(grant1, 0) and
                    al_num_eq(rk1, 0) and
                    al_num_eq(hc1, 0) and
                    (pre1 is None)):
                    if ((hp is None) and al_eq(fpm_out, fpm)):
                        return fpm_out
                    else:
                        return xav_fpm_hp_put(fpm_out, None)
                else:
                    return xav_fpm_hp_put(fpm_out, [rem, grant1, rk1, hc1, pre1])

# Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
# (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
def xav_amir_hp_step_call(tgt, fpm_in: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap:
    if al_equal(tgt, "rt_alloc"):
        hp = xav_fpm_hp(fpm_in)
        rk = (0 if (hp is None) else nth(2, hp))
        return xav_fpm_hp_put(fpm_out, ([0, rk, 0, 0, None] if ((rk > 0) and (rk <= 32768)) else None))
    else:
        return xav_fpm_hp_put(fpm_out, None)

# Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
# ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
def xav_amir_hp_prove_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, fpm: XaiFpMap) -> tuple[int, int, int]:
    hp = xav_fpm_hp(fpm)
    if ((hp is None) or (nth(4, hp) is None) or (al_wrap((e - s)) < 2)):
        return (-1, -1, 0)
    else:
        ins1 = al_at(imap, al_wrap((e - 2)))
        ins0 = al_at(imap, al_wrap((e - 1)))
        op1 = head(ins1)
        op0 = head(ins0)
        if (not (al_num_eq(op1, 22) and (al_num_eq(op0, 5) or al_num_eq(op0, 6)))):
            return (-1, -1, 0)
        else:
            r1 = xav_i1(ins1)
            r2 = xav_i2(ins1)
            cc = xav_i1(ins0)
            tgt = xav_i2(ins0)
            tk = xav_lbl_key(tgt)
            tb = (l2b.get(tk) if (tk in l2b) else -1)
            pre = nth(4, hp)
            if al_num_eq(r2, 13):
                d = xav_hp_pre_get(pre, r1)
                if (d <= 0):
                    return (-1, -1, 0)
                elif (al_equal(cc, "a") and
                    (al_truthy(xav_trap_label_p(tgt)) or ((tb >= 0) and (not al_num_eq(tb, fall_blk))))):
                    return (fall_blk, r1, d)
                elif (al_equal(cc, "be") and (tb >= 0) and (not al_num_eq(tb, fall_blk))):
                    return (tb, r1, d)
                else:
                    return (-1, -1, 0)
            elif al_num_eq(r1, 13):
                d = xav_hp_pre_get(pre, r2)
                if (d <= 0):
                    return (-1, -1, 0)
                elif (al_equal(cc, "b") and
                    (al_truthy(xav_trap_label_p(tgt)) or ((tb >= 0) and (not al_num_eq(tb, fall_blk))))):
                    return (fall_blk, r2, d)
                elif (al_equal(cc, "ae") and (tb >= 0) and (not al_num_eq(tb, fall_blk))):
                    return (tb, r2, d)
                else:
                    return (-1, -1, 0)
            else:
                return (-1, -1, 0)

# Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`.
def xav_amir_mark_hp_edges(edges: XaiEdgeList, hp_blk: int, hp_reg: int, hp_d: int, acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        ed = head(edges)
        st = tail(ed)
        if (not al_num_eq(head(ed), hp_blk)):
            return xav_amir_mark_hp_edges(tail(edges), hp_blk, hp_reg, hp_d, cons(ed, acc))
        else:
            fpm = al_at(st, 10)
            hp = xav_fpm_hp(fpm)
            rem = (0 if (hp is None) else nth(0, hp))
            grant = (0 if (hp is None) else nth(1, hp))
            rk = (0 if (hp is None) else nth(2, hp))
            hc = (0 if (hp is None) else nth(3, hp))
            pre = (None if (hp is None) else nth(4, hp))
            rem1 = (hp_d if (hp_d > rem) else rem)
            hc1 = (hc | xav_bit(hp_reg))
            nfpm = xav_fpm_hp_put(fpm, [rem1, grant, rk, hc1, pre])
            nst = xav_amir_st_cfi_of(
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
                    nfpm,
                    al_at(st, 11),
                    al_at(st, 12),
                    al_at(st, 13)
                ),
                st
            )
            return xav_amir_mark_hp_edges(tail(edges), hp_blk, hp_reg, hp_d, cons(cons(head(ed), nst), acc))

# The reversed range list `acc` prepended onto `tail`.
# local
def xav_us_revapp(acc, tail_2):
    if (acc is None):
        return tail_2
    else:
        return xav_us_revapp(tail(acc), cons(head(acc), tail_2))

# Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
# below `a`, reversed.
def xav_us_add(u, a: int, b: int, acc):
    if (a >= b):
        return xav_us_revapp(acc, u)
    elif (u is None):
        return xav_us_revapp(acc, [cons(a, b)])
    elif (tail(head(u)) < a):
        return xav_us_add(tail(u), a, b, cons(head(u), acc))
    elif (b < head(head(u))):
        return xav_us_revapp(acc, cons(cons(a, b), u))
    else:
        return xav_us_add(tail(u), (head(head(u)) if (head(head(u)) < a) else a), (tail(head(u)) if (tail(head(u)) > b) else b), acc)

# Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed.
def xav_us_sub(u, a: int, b: int, acc):
    if ((u is None) or (a >= b)):
        return xav_us_revapp(acc, u)
    elif (tail(head(u)) <= a):
        return xav_us_sub(tail(u), a, b, cons(head(u), acc))
    elif (b <= head(head(u))):
        return xav_us_revapp(acc, u)
    else:
        lo = head(head(u))
        hi = tail(head(u))
        acc1 = (cons(cons(lo, a), acc) if (lo < a) else acc)
        if (b < hi):
            return xav_us_revapp(acc1, cons(cons(b, hi), tail(u)))
        else:
            return xav_us_sub(tail(u), a, b, acc1)

# Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet.
def xav_us_cut(u, a: int, b: int):
    if al_truthy(xav_us_hit_p(u, a, b)):
        return xav_us_sub(u, a, b, None)
    else:
        return u

# True when byte range set `u` meets the non-empty byte range `[a, b)`.
def xav_us_hit_p(u, a: int, b: int) -> bool:
    return al_bool((xav_us_first_hit(u, a, b) >= 0))

# Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is.
def xav_us_first_hit(u, a: int, b: int) -> int:
    if ((u is None) or (a >= b) or (b <= head(head(u)))):
        return -1
    elif (a < tail(head(u))):
        if (head(head(u)) > a):
            return al_wrap((head(head(u)) - a))
        else:
            return 0
    else:
        return xav_us_first_hit(tail(u), a, b)

# Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees.
def xav_us_drop_below(u, r: int):
    if (u is None):
        return None
    elif (tail(head(u)) <= r):
        return xav_us_drop_below(tail(u), r)
    elif (head(head(u)) < r):
        return cons(cons(r, tail(head(u))), tail(u))
    else:
        return u

# Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so.
def xav_us_union(u, v):
    if (v is None):
        return u
    elif ((u is None) or al_equal(u, v)):
        return v
    else:
        return xav_us_union_loop(u, v)

# Loop of xav-us-union adding the ranges of `v` one by one.
# local
def xav_us_union_loop(u, v):
    if (v is None):
        return u
    else:
        return xav_us_union_loop(xav_us_add(u, head(head(v)), tail(head(v)), None), tail(v))

# Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged.
# local
def xav_fpm_merge_left(ks: XaiIntList, a: XaiFpMap, b: XaiFpMap) -> XaiFpMap:
    if (ks is None):
        return a
    else:
        k = head(ks)
        va = a.get(k)
        a1 = ((
            lambda m:
                (a if al_num_eq(m, va) else (map_del(a, k) if al_num_eq(m, 0) else map_put(a, k, m)))
        )((va | al_map_get_or(b, k, 0))) if (al_num_eq(k, 36) or al_num_eq(k, 37) or al_num_eq(k, 39)) else ((
            lambda m:
                (a if al_equal(m, va) else map_put(a, k, m))
        )(xav_us_union(va, al_map_get_or(b, k, None))) if al_num_eq(k, 40) else ((
            lambda m:
                (map_del(a, k) if (m is None) else (a if al_equal(m, va) else map_put(a, k, m)))
        )(xav_hp_join(va, al_map_get_or(b, k, None))) if al_num_eq(k, 41) else ((
            lambda m:
                (a if al_num_eq(m, va) else (map_del(a, 42) if al_num_eq(m, 0) else map_put(a, 42, m)))
        )((va & al_map_get_or(b, 42, 0))) if al_num_eq(k, 42) else (a if ((k in b) and al_equal(va, b.get(k))) else (map_del(a, k) if (k >= 32) else (a if al_eq(va, sym("raw")) else map_put(a, k, sym("raw")))))))))
        return xav_fpm_merge_left(tail(ks), a1, b)

# Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join.
# local
def xav_fpm_merge_right(ks: XaiIntList, orig_a: XaiFpMap, b: XaiFpMap, acc: XaiFpMap) -> XaiFpMap:
    if (ks is None):
        return acc
    else:
        k = head(ks)
        if (k in orig_a):
            return xav_fpm_merge_right(tail(ks), orig_a, b, acc)
        else:
            acc1 = ((lambda vb: (acc if al_num_eq(vb, 0) else map_put(acc, k, vb)))(b.get(k)) if (al_num_eq(k, 36) or al_num_eq(k, 37) or al_num_eq(k, 39)) else (map_put(acc, k, b.get(k)) if al_num_eq(k, 40) else (acc if (k >= 32) else map_put(acc, k, sym("raw")))))
            return xav_fpm_merge_right(tail(ks), orig_a, b, acc1)

# Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`.
def xav_fpm_merge(a: XaiFpMap, b: XaiFpMap) -> XaiFpMap:
    if al_eq(a, b):
        return a
    elif (al_num_eq(al_len(a), 0) and al_num_eq(al_len(b), 0)):
        return a
    elif al_num_eq(al_len(a), 0):
        return xav_fpm_merge_right(map_keys(b), a, b, a)
    elif al_num_eq(al_len(b), 0):
        return xav_fpm_merge_left(map_keys(a), a, b)
    else:
        return xav_fpm_merge_right(map_keys(b), a, b, xav_fpm_merge_left(map_keys(a), a, b))

# Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans.
# local
def xav_fpm_eq_loop(ks: XaiIntList, a: XaiFpMap, b: XaiFpMap) -> bool:
    if (ks is None):
        return True
    elif al_truthy((
        lambda k:
            ((lambda va, vb: (al_eq(va, vb) or al_equal(va, vb)))(a.get(k), b.get(k)) if (k in b) else None)
    )(head(ks))):
        return xav_fpm_eq_loop(tail(ks), a, b)
    else:
        return None

# Fast pointer-first equality for `fp-map` instances.
def xav_fpm_eq_p(a: XaiFpMap, b: XaiFpMap) -> bool:
    if al_eq(a, b):
        return True
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    elif al_num_eq(al_len(a), 0):
        return True
    else:
        return xav_fpm_eq_loop(map_keys(a), a, b)

# Set a bit in the abstract state's frame/provenance flags word.
def xav_flag_set(flags: int, bit: int) -> int:
    return (flags | bit)

# Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept).
def xav_flag_clr(flags: int, bit: int) -> int:
    return (flags & (bit ^ -1))

# Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word.
def xav_vk_get(vk: int, r: int) -> int:
    return ((vk >> (al_wrap((r << 1)) & 63)) & 3)

# Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word.
def xav_vk_set(vk: int, r: int, v: int) -> int:
    sh = al_wrap((r << 1))
    clr = ((al_wrap((3 << (sh & 63))) ^ 4294967295) & 4294967295)
    return ((vk & clr) | al_wrap(((v & 3) << (sh & 63))))

# Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2)
def xav_vk_rank(v: int) -> int:
    __xar_case_k = v
    if al_equal(__xar_case_k, 1):
        return 0
    elif al_equal(__xar_case_k, 3):
        return 1
    elif al_equal(__xar_case_k, 0):
        return 2
    else:
        return 3

# Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw).
def xav_vk_join1(a: int, b: int) -> int:
    if al_num_eq(a, b):
        return a
    elif (xav_vk_rank(a) >= xav_vk_rank(b)):
        return a
    else:
        return b

# Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
# the original high bit is the low rank bit. Select the right lane only when its rank is larger.
def xav_vk_join(v1: int, v2: int) -> int:
    diff = (v1 ^ v2)
    hi_diff = (diff & 1431655765)
    right_hi_wins = (v1 & hi_diff)
    right_lo_wins = ((v2 >> 1) & (diff >> 1))
    right = (right_hi_wins | (right_lo_wins & (1431655765 ^ hi_diff)))
    lanes = (right | al_wrap((right << 1)))
    return (v1 ^ (lanes & diff))

# Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction
def xav_inst_rw_masks(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 186):
        return (0, 0, 0, 0)
    elif al_equal(__xar_case_k, 1):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 261):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
    elif al_equal(__xar_case_k, 142):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70):
        return (0, xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 9):
        return (0, 0, 0, 0)
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 266):
        b = xav_bitm(xav_i1(ins))
        return (b, b, 0, 0)
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71):
        return (xav_bitm(xav_i2(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 18):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 19):
        return (0, xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, 0, 0)
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if al_num_eq(d, s):
            return (0, xav_bitm(d), 0, 0)
        else:
            return ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return ((xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), 0, 0, 0)
    elif al_equal(__xar_case_k, 52):
        return (1, 4, 0, 0)
    elif al_equal(__xar_case_k, 53):
        return (1, 2051, 0, 0)
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
        return (194, 194, 0, 0)
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return (131, 130, 0, 0)
    elif al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 189):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67):
        return ((xav_bitm(xav_i1(ins)) | 2), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
        return ((1 | xav_bitm(xav_i1(ins))), 5, 0, 0)
    elif al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238):
        return ((5 | xav_bitm(xav_i1(ins))), 5, 0, 0)
    elif al_equal(__xar_case_k, 68):
        return (0, 5, 0, 0)
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i3(ins)), 0, 0)
    elif al_equal(__xar_case_k, 74):
        return ((1 | (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins)))), 1, 0, 0)
    elif al_equal(__xar_case_k, 76):
        d = xav_i2(ins)
        s = xav_i3(ins)
        return ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
    elif al_equal(__xar_case_k, 77):
        return (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 259):
        return (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return (0, xav_bitm(xav_i1(ins)), xav_bitm(xav_i2(ins)), 0)
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134):
        return (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), 0, 0, xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 211):
        return ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, xav_bitm(xav_i3(ins)), 0)
    elif al_equal(__xar_case_k, 180):
        return (0, 0, 0, xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
    elif al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 262):
        return (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 158):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return (0, 0, (1 | (xav_bitm(d) | xav_bitm(s))), xav_bitm(d))
    elif al_equal(__xar_case_k, 91):
        return (0, 0, (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0)
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        return (xav_bitm(xav_i1(ins)), 0, xav_bitm(xav_i3(ins)), 0)
    elif al_equal(__xar_case_k, 103):
        return (3, 15, 0, 0)
    elif al_equal(__xar_case_k, 104):
        return (2, 5, 0, 0)
    elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229):
        return (4, 1, 0, 0)
    elif al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232):
        return (5, 0, 0, 0)
    elif al_equal(__xar_case_k, 233):
        return (2, 5, 0, 0)
    elif al_equal(__xar_case_k, 234):
        return (7, 0, 0, 0)
    elif al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236):
        return (0, xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 237):
        return (0, 0, 0, 0)
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213):
        return (0, 0, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216):
        return (0, 0, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 112):
        return (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 113):
        d = xav_i1(ins)
        s1 = xav_i2(ins)
        s2 = xav_i3(ins)
        if al_num_eq(s1, s2):
            return (0, 0, 0, xav_bitm(d))
        else:
            return (0, 0, (xav_bitm(s1) | xav_bitm(s2)), xav_bitm(d))
    elif al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 265):
        return (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 168):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if al_num_eq(d, s):
            return (0, 0, 0, xav_bitm(d))
        else:
            return (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
    elif al_equal(__xar_case_k, 220):
        return (0, 0, xav_bitm(xav_i1(ins)), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
    elif al_equal(__xar_case_k, 171):
        return (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return (0, 0, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176):
        return (0, 0, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)))
    elif al_equal(__xar_case_k, 177):
        return (0, xav_bitm(xav_i1(ins)), 0, 0)
    elif al_equal(__xar_case_k, 178):
        return (xav_bitm(xav_i1(ins)), 0, 0, 0)
    else:
        return (0, 0, 0, 0)

# Find first set bit index in 16-bit mask (for diagnostic reporting)
def xav_first_bit_loop(mask: int, i: int) -> int:
    if (i >= 16):
        return -1
    elif (not al_num_eq((mask & al_wrap((1 << (i & 63)))), 0)):
        return i
    else:
        return xav_first_bit_loop(mask, al_wrap((i + 1)))

# Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks).
def xav_a64_first_bit(mask: int, i: int) -> int:
    if (i >= 32):
        return -1
    elif (not al_num_eq((mask & al_wrap((1 << (i & 63)))), 0)):
        return i
    else:
        return xav_a64_first_bit(mask, al_wrap((i + 1)))

# Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40]
def xav_is_gc_slot_p(framed: bool, nslots: int, off: int) -> bool:
    return (
        (
            al_bool((nslots > 3)) and
            (al_bool((off <= -40)) and al_bool((off >= al_wrap((-8 * al_wrap((nslots + 1)))))))
        )
        if al_truthy(framed)
        else None
    )

# Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask
def xav_align_down_8(x: int) -> int:
    return (x & -8)

# Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`.
def xav_taint_gc_loop(slot: int, end_slot: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    if (slot > end_slot):
        return rslots
    else:
        return xav_taint_gc_loop(al_wrap((slot + 8)), end_slot, (
            lambda tg:
                (
                    rslots
                    if (al_eq(tg, sym("clob")) or al_eq(tg, sym("adr")))
                    else xav_rs_put(rslots, slot, True)
                )
        )(xav_rs_get(rslots, slot)))

# Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
# while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
# provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
def xav_taint_store_loop(slot: int, end_slot: int, lo: int, hi: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    if (slot > end_slot):
        return rslots
    else:
        return xav_taint_store_loop(al_wrap((slot + 8)), end_slot, lo, hi, (
            lambda tag:
                (
                    rslots
                    if (al_eq(tag, sym("clob")) or
                        (((slot < lo) or (al_wrap((slot + 8)) > hi)) and
                            (al_eq(tag, sym("uninit")) or al_eq(tag, sym("adr")))))
                    else xav_rs_put(rslots, slot, True)
                )
        )(xav_rs_get(rslots, slot)))

# Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
# raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
def xav_taint_store_range(lo: int, hi: int, rslots: XaiRslotsMap) -> XaiRslotsMap:
    ahi = (hi if (hi < -32) else -32)
    if (lo >= ahi):
        return rslots
    else:
        return xav_taint_store_loop(xav_align_down_8(lo), xav_align_down_8(al_wrap((ahi - 1))), lo, hi, rslots)

# Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
# spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
def xav_uninit_range_loop(off, end, rslots, keep_raw):
    if (off < end):
        return rslots
    else:
        return xav_uninit_range_loop(al_wrap((off - 8)), end, (
            lambda tag:
                (
                    rslots
                    if (al_eq(tag, sym("clob")) or
                        al_eq(tag, sym("adr")) or
                        (al_truthy(keep_raw) and al_eq(tag, True)))
                    else xav_rs_put(rslots, off, sym("uninit"))
                )
        )(xav_rs_get(rslots, off)), keep_raw)

# Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
# tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
# scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
# "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
# Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
# word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
# arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
def xav_frame_load_kind(roff: int, top: int, rslots: XaiRslotsMap, gc_p: bool) -> int:
    if (not al_num_eq((roff & 7), 0)):
        return 2
    elif (roff > top):
        if ((roff >= -8) and (roff < 16)):
            return 2
        else:
            return 3
    else:
        rtag = xav_rs_get(rslots, roff)
        if (al_eq(rtag, sym("nfx")) or al_eq(rtag, sym("nfx-nil")) or al_eq(rtag, sym("fx"))):
            return 1
        elif al_eq(rtag, sym("uninit")):
            if al_truthy(gc_p):
                return 2
            else:
                return 3
        elif (not (rtag is None)):
            return 2
        elif al_truthy(gc_p):
            return 1
        else:
            return 3

# Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
# have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
def xav_hi(flags):
    return (flags >> 16)

# Replace HI in a frame flags word.
def xav_hi_set(flags, h):
    return ((flags & 65535) | al_wrap((h << 16)))

# Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16.
def xav_vsib_width(ins: list[Any]) -> int:
    k = nth(6, ins)
    if (al_truthy(fixnump(k)) and (k >= 2)):
        return 32
    else:
        return 16

# Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
#   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
#          5=flt/simd-store, 6=sib-load, 7=sib-store
def xav_mem_access_info(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 2):
        return (1, xav_i2(ins), xav_i3(ins), 8)
    elif al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 261):
        return (1, xav_i2(ins), xav_i3(ins), 4)
    elif al_equal(__xar_case_k, 136):
        return (4, xav_i1(ins), xav_i2(ins), 4)
    elif al_equal(__xar_case_k, 38):
        return (1, xav_i2(ins), xav_i3(ins), 1)
    elif al_equal(__xar_case_k, 81):
        return (2, xav_i2(ins), xav_i3(ins), 16)
    elif al_equal(__xar_case_k, 95):
        return (2, xav_i2(ins), xav_i3(ins), 8)
    elif al_equal(__xar_case_k, 97):
        return (2, xav_i2(ins), xav_i3(ins), 16)
    elif al_equal(__xar_case_k, 106):
        return (2, xav_i2(ins), xav_i3(ins), 32)
    elif al_equal(__xar_case_k, 111):
        return (2, xav_i2(ins), xav_i3(ins), 8)
    elif al_equal(__xar_case_k, 114):
        return (2, xav_i2(ins), xav_i3(ins), 4)
    elif al_equal(__xar_case_k, 121):
        return (2, xav_i2(ins), xav_i3(ins), 32)
    elif al_equal(__xar_case_k, 134):
        return (2, xav_i2(ins), xav_i3(ins), 16)
    elif al_equal(__xar_case_k, 171):
        return (2, xav_i2(ins), xav_i3(ins), 16)
    elif al_equal(__xar_case_k, 126):
        return (2, xav_i2(ins), xav_i3(ins), 4)
    elif al_equal(__xar_case_k, 127):
        return (2, xav_i2(ins), xav_i3(ins), 32)
    elif al_equal(__xar_case_k, 3):
        return (3, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 142):
        return (3, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 39):
        return (4, xav_i1(ins), xav_i2(ins), 1)
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        return (4, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 96):
        return (5, xav_i1(ins), xav_i2(ins), 8)
    elif al_equal(__xar_case_k, 98):
        return (5, xav_i1(ins), xav_i2(ins), 16)
    elif al_equal(__xar_case_k, 151):
        return (5, xav_i1(ins), xav_i2(ins), 16)
    elif al_equal(__xar_case_k, 107):
        return (5, xav_i1(ins), xav_i2(ins), 32)
    elif al_equal(__xar_case_k, 115):
        return (5, xav_i1(ins), xav_i2(ins), 4)
    elif al_equal(__xar_case_k, 122):
        return (5, xav_i1(ins), xav_i2(ins), 32)
    elif al_equal(__xar_case_k, 128):
        return (5, xav_i1(ins), xav_i2(ins), 32)
    elif al_equal(__xar_case_k, 40):
        return (6, xav_i2(ins), 0, 1)
    elif al_equal(__xar_case_k, 246):
        return (6, xav_i2(ins), 0, 2)
    elif al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 247):
        return (6, xav_i2(ins), 0, 4)
    elif al_equal(__xar_case_k, 44):
        return (6, xav_i2(ins), 0, 8)
    elif al_equal(__xar_case_k, 187):
        return (6, xav_i2(ins), 0, 8)
    elif al_equal(__xar_case_k, 196):
        return (6, xav_i2(ins), 0, 8)
    elif al_equal(__xar_case_k, 197):
        return (6, xav_i2(ins), 0, 4)
    elif al_equal(__xar_case_k, 210):
        return (6, xav_i2(ins), 0, xav_vsib_width(ins))
    elif al_equal(__xar_case_k, 120):
        return (6, xav_i2(ins), 0, 4)
    elif al_equal(__xar_case_k, 41):
        return (7, xav_i1(ins), 0, 1)
    elif al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 248):
        return (7, xav_i1(ins), 0, 4)
    elif al_equal(__xar_case_k, 45):
        return (7, xav_i1(ins), 0, 8)
    elif al_equal(__xar_case_k, 188):
        return (7, xav_i1(ins), 0, 8)
    elif al_equal(__xar_case_k, 190):
        return (7, xav_i1(ins), 0, 8)
    elif al_equal(__xar_case_k, 211):
        return (7, xav_i1(ins), 0, xav_vsib_width(ins))
    else:
        return (0, 0, 0, 0)

# Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
# own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
# name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
# runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
# laundered!
def xav_static_data_tag_p(lbl, tag: int, code_lbls: XaiStrSet) -> bool:
    if ((not stringp(lbl)) or
        ((not (code_lbls is None)) and (xav_lbl_key(lbl) in code_lbls)) or
        al_truthy(xav_amir_user_ns_p(lbl, "xfn_")) or
        al_truthy(xav_amir_user_ns_p(lbl, "xfn:")) or
        al_equal(lbl, "rt_clo_name") or
        al_equal(lbl, "rt_clo_name_in_table")):
        return None
    else:
        __xar_case_k = tag
        if al_equal(__xar_case_k, 2):
            return al_or(xav_amir_user_ns_p(lbl, "xstr_"), lambda: xav_amir_user_ns_p(lbl, "xbx_db_"))
        elif al_equal(__xar_case_k, 4):
            return al_or(
                xav_amir_user_ns_p(lbl, "xclo_"),
                lambda: al_or(xav_amir_user_ns_p(lbl, "xclo:"), lambda: xav_str_starts_with_p(lbl, "rt_clo_"))
            )
        elif al_equal(__xar_case_k, 5):
            return al_or(xav_amir_user_ns_p(lbl, "xbx_df64_"), lambda: xav_amir_user_ns_p(lbl, "xbx_dtv_"))
        else:
            return None

# Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
# namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
def xav_rrip_nonfx_lbl_p(lbl):
    return (
        (
            True
            if al_equal(lbl, "rt_val_t")
            else (
                True
                if al_equal(lbl, "rt_val_empty_str")
                else al_or(
                    xav_amir_user_ns_p(lbl, "xsym_"),
                    lambda: al_or(xav_amir_user_ns_p(lbl, "xbig_"), lambda: xav_amir_user_ns_p(lbl, "xq_"))
                )
            )
        )
        if stringp(lbl)
        else None
    )

# Runtime helpers known to return non-fixnum tagged pointers (never fixnums)
def xav_rt_nonfx_ret_p(tgt):
    return (
        stringp(tgt) and
        (
            al_equal(tgt, "rt_b_cons") or
            (
                al_equal(tgt, "rt_alloc_clo") or
                (
                    al_equal(tgt, "rt_make_clo") or
                    (
                        al_equal(tgt, "rt_b_vec") or
                        (
                            al_equal(tgt, "rt_b_cat") or
                            (
                                al_equal(tgt, "rt_b_str") or
                                (al_equal(tgt, "rt_b_list") or (al_equal(tgt, "rt_b_map") or al_equal(tgt, "rt_b_f64_box")))
                            )
                        )
                    )
                )
            )
        )
    )

# Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
# raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
# Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
def xav_update_vkind(ins: list[Any], prev_ins, prev_vk: int, prev_nfx: int, rsp: int, framed: bool, nslots: int, vk: int, rslots: XaiRslotsMap, r10_alloc: bool, nfx: int, code_lbls: XaiStrSet, fpm: XaiFpMap):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        d = xav_i1(ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 53):
        return (xav_vk_set(xav_vk_set(xav_vk_set(vk, 0, 2), 1, 2), 11, 2), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, 0), 1), 11))
    elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 229):
        return (xav_vk_set(vk, 0, 2), rslots, xav_nfx_clr(nfx, 0))
    elif al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        dst = xav_i1(ins)
        cnt = xav_i2(ins)
        is_pow2_mod = (
            al_bool(al_num_eq(op, 35)) and
            (
                al_bool((not (prev_ins is None))) and
                (
                    al_bool(al_num_eq(head(prev_ins), 34)) and
                    (
                        al_bool(al_num_eq(xav_i1(prev_ins), dst)) and
                        (
                            al_bool(al_num_eq(xav_i2(prev_ins), cnt)) and
                            (
                                al_bool(al_num_eq(xav_vk_get(prev_vk, dst), 1)) and
                                al_bool((not al_truthy(xav_nfx_p(prev_nfx, dst))))
                            )
                        )
                    )
                )
            )
        )
        if al_num_eq(cnt, 0):
            return (vk, rslots, nfx)
        elif al_truthy(is_pow2_mod):
            return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
        else:
            return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67):
        d = xav_i1(ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 34):
        dst = xav_i1(ins)
        cnt = (xav_i2(ins) & 63)
        cur = xav_vk_get(vk, dst)
        k = (cur if al_num_eq(cnt, 0) else (1 if (cnt >= 3) else (2 if (al_num_eq(cur, 2) or al_truthy(xav_nfx_p(nfx, dst))) else (1 if al_num_eq(cur, 1) else 3))))
        nnfx = (nfx if al_num_eq(cnt, 0) else xav_nfx_clr(nfx, dst))
        return (xav_vk_set(vk, dst, k), rslots, nnfx)
    elif al_equal(__xar_case_k, 52):
        return (xav_vk_set(vk, 2, 2), rslots, xav_nfx_clr(nfx, 2))
    elif al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 238):
        return (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
    elif al_equal(__xar_case_k, 77):
        dst = xav_i1(ins)
        src = xav_i2(ins)
        imm = xav_i3(ins)
        sk = xav_vk_get(vk, src)
        k = (1 if al_num_eq((imm & 7), 0) else (2 if (al_num_eq(sk, 2) or al_truthy(xav_nfx_p(nfx, src))) else (1 if al_num_eq(sk, 1) else 3)))
        return (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 4):
        dst = xav_i1(ins)
        imm = xav_i2(ins)
        is_nil = al_equal(imm, 7)
        k = (1 if (al_truthy(is_nil) or al_equal((imm % 8), 0)) else 2)
        return (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, is_nil))
    elif al_equal(__xar_case_k, 16):
        dst = xav_i1(ins)
        lbl = xav_i2(ins)
        return (xav_vk_set(vk, dst, 1), rslots, xav_nfx_put(nfx, dst, xav_rrip_nonfx_lbl_p(lbl)))
    elif al_equal(__xar_case_k, 15):
        dst = xav_i1(ins)
        return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 14):
        dst = xav_i1(ins)
        base = xav_i2(ins)
        disp = xav_i3(ins)
        lo = (disp & 7)
        bk = xav_vk_get(vk, base)
        bnfx = xav_nfx_p(nfx, base)
        is_static_tag = (
            (
                (
                    xav_static_data_tag_p(xav_i2(prev_ins), disp, code_lbls)
                    if al_num_eq(xav_i1(prev_ins), base)
                    else None
                )
                if al_num_eq(head(prev_ins), 15)
                else None
            )
            if (not (prev_ins is None))
            else None
        )
        is_ptr_tag = (
            is_static_tag
            if al_truthy(is_static_tag)
            else (
                True
                if (al_num_eq(base, 12) and numberp(disp) and (disp >= 1) and (disp <= 6))
                else (
                    (((r10_alloc if (disp <= 6) else None) if (disp >= 1) else None) if numberp(disp) else None)
                    if al_num_eq(base, 10)
                    else None
                )
            )
        )
        k = (1 if al_truthy(is_ptr_tag) else (2 if (al_num_eq(base, 12) and al_num_eq(lo, 0)) else (2 if al_num_eq(bk, 2) else (2 if (not al_num_eq(lo, 0)) else (2 if (al_truthy(bnfx) and (not al_num_eq(disp, 0))) else (1 if al_num_eq(bk, 1) else 3))))))
        dnfx = (
            is_ptr_tag
            if al_truthy(is_ptr_tag)
            else ((al_bool(al_num_eq(disp, 0)) and al_bool((not al_num_eq(k, 2)))) if al_truthy(bnfx) else None)
        )
        return (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx))
    elif al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        return (xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)))
    elif al_equal(__xar_case_k, 2):
        dst = xav_i1(ins)
        base = xav_i2(ins)
        off = xav_i3(ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if al_eq(be, sym("raw")):
            return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
        elif (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            return (xav_vk_set(vk, dst, xav_frame_load_kind(roff, -40, rslots, xav_is_gc_slot_p(framed, nslots, roff))), rslots, xav_nfx_put(
                nfx,
                dst,
                (
                    (lambda rt: (al_eq(rt, sym("nfx")) or al_eq(rt, sym("nfx-nil"))))(xav_rs_get(rslots, roff))
                    if al_num_eq((roff & 7), 0)
                    else None
                )
            ))
        elif numberp(be):
            return (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
        else:
            return (xav_vk_set(vk, dst, 3), rslots, xav_nfx_clr(nfx, dst))
    else:
        return xav_update_vkind_mem(ins, prev_ins, prev_vk, prev_nfx, rsp, framed, nslots, vk, rslots, r10_alloc, nfx, code_lbls, fpm)

# Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops.
# local
def xav_update_vkind_mem(ins: list[Any], prev_ins, prev_vk: int, prev_nfx: int, rsp: int, framed: bool, nslots: int, vk: int, rslots: XaiRslotsMap, r10_alloc: bool, nfx: int, code_lbls: XaiStrSet, fpm: XaiFpMap):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 3):
        base = nth(1, ins)
        off = nth(2, ins)
        src = nth(3, ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            if (al_num_eq((roff & 7), 0) and (roff <= -40)):
                sk = xav_vk_get(vk, src)
                if (al_num_eq(sk, 2) or al_num_eq(sk, 0)):
                    return (vk, xav_rs_put(rslots, roff, True), nfx)
                elif al_truthy(xav_nfx_p(nfx, src)):
                    return (vk, xav_rs_put(rslots, roff, sym("nfx")), nfx)
                else:
                    return (vk, xav_rs_del(rslots, roff), nfx)
            else:
                return (vk, xav_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 142):
        base = nth(1, ins)
        off = nth(2, ins)
        imm = nth(3, ins)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            if (al_num_eq((roff & 7), 0) and (roff <= -40)):
                return (vk, (xav_rs_put(rslots, roff, sym("nfx")) if al_equal(imm, 7) else (xav_rs_del(rslots, roff) if al_num_eq((imm & 7), 0) else xav_rs_put(rslots, roff, True))), nfx)
            else:
                return (vk, xav_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136):
        base = nth(1, ins)
        off = nth(2, ins)
        width = (4 if al_num_eq(op, 136) else 1)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            return (vk, xav_taint_store_range(roff, al_wrap((roff + width)), rslots), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        base = nth(1, ins)
        off = nth(2, ins)
        d = (0 if al_num_eq(op, 74) else nth(3, ins))
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        fp = (numberp(be) if al_truthy(framed) else None)
        roff = (al_wrap((al_wrap((be + off)) + 8)) if al_truthy(fp) else 0)
        lk = (2 if al_eq(be, sym("raw")) else (xav_frame_load_kind(roff, -40, rslots, xav_is_gc_slot_p(framed, nslots, roff)) if al_truthy(fp) else (2 if numberp(be) else 3)))
        dk = (xav_vk_join1(lk, xav_vk_get(vk, 0)) if al_num_eq(op, 74) else lk)
        ln = (
            (
                (lambda rt: (al_eq(rt, sym("nfx")) or al_eq(rt, sym("nfx-nil"))))(xav_rs_get(rslots, roff))
                if al_num_eq((roff & 7), 0)
                else None
            )
            if al_truthy(fp)
            else None
        )
        dnfx = ((ln if al_truthy(ln) else xav_nfx_p(nfx, 0)) if al_num_eq(op, 74) else ln)
        nrslots = (xav_taint_store_range(roff, al_wrap((roff + 8)), rslots) if al_truthy(fp) else rslots)
        return (xav_vk_set(vk, d, dk), nrslots, xav_nfx_put(nfx, d, dnfx))
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        base = nth(1, ins)
        off = nth(2, ins)
        width = (lambda __xar_k: (4 if al_equal(__xar_k, 115) else (8 if al_equal(__xar_k, 96) else (16 if al_equal(__xar_k, 98) or al_equal(__xar_k, 151) else 32))))(op)
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if (al_truthy(framed) and numberp(be)):
            roff = al_wrap((al_wrap((be + off)) + 8))
            return (vk, xav_taint_store_range(roff, al_wrap((roff + width)), rslots), nfx)
        else:
            return (vk, rslots, nfx)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        dst = nth(1, ins)
        imm = nth(2, ins)
        cur = xav_vk_get(vk, dst)
        dnfx = xav_nfx_p(nfx, dst)
        is_static_tag = (
            (
                (
                    (
                        xav_static_data_tag_p(nth(2, prev_ins), imm, code_lbls)
                        if al_num_eq(nth(1, prev_ins), dst)
                        else None
                    )
                    if al_num_eq(head(prev_ins), 15)
                    else None
                )
                if (not (prev_ins is None))
                else None
            )
            if al_num_eq(op, 11)
            else None
        )
        is_alloc_tag = (
            (
                ((al_bool((imm >= 1)) and al_bool((imm <= 6))) if al_truthy(r10_alloc) else None)
                if al_num_eq(dst, 10)
                else None
            )
            if al_num_eq(op, 11)
            else None
        )
        k = (1 if (al_truthy(is_static_tag) or al_truthy(is_alloc_tag)) else (2 if al_num_eq(cur, 2) else (2 if (not al_num_eq((imm & 7), 0)) else (2 if (al_truthy(dnfx) and (not al_equal(imm, 0))) else cur))))
        nnfx = (xav_nfx_set(nfx, dst) if (al_truthy(is_static_tag) or al_truthy(is_alloc_tag)) else (nfx if (al_truthy(dnfx) and al_equal(imm, 0) and (not al_num_eq(k, 2))) else xav_nfx_clr(nfx, dst)))
        return (xav_vk_set(vk, dst, k), rslots, nnfx)
    elif al_equal(__xar_case_k, 31):
        dst = nth(1, ins)
        imm = nth(2, ins)
        k = (1 if al_num_eq((imm & 7), 0) else 2)
        return (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27):
        d = nth(1, ins)
        s = nth(2, ins)
        if al_num_eq(d, s):
            return (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
        else:
            dk = xav_vk_get(vk, d)
            sk = xav_vk_get(vk, s)
            return (xav_vk_set(vk, d, (2 if (al_num_eq(dk, 2) or
                al_num_eq(sk, 2) or
                al_truthy(xav_nfx_p(nfx, d)) or
                al_truthy(xav_nfx_p(nfx, s))) else (1 if (al_num_eq(dk, 1) and al_num_eq(sk, 1)) else 3))), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 163):
        d = nth(1, ins)
        return (xav_vk_set(vk, d, (1 if al_num_eq(d, nth(2, ins)) else 2)), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26):
        d = nth(1, ins)
        s = nth(2, ins)
        dk = xav_vk_get(vk, d)
        sk = xav_vk_get(vk, s)
        return (xav_vk_set(vk, d, (2 if (al_num_eq(dk, 2) or
            al_num_eq(sk, 2) or
            al_truthy(xav_nfx_p(nfx, d)) or
            al_truthy(xav_nfx_p(nfx, s))) else (1 if (al_num_eq(dk, 1) and al_num_eq(sk, 1)) else 3))), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
        d = nth(1, ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    else:
        return xav_update_vkind_alu(ins, prev_ins, prev_vk, prev_nfx, rsp, framed, nslots, vk, rslots, r10_alloc, nfx, code_lbls, fpm)

# Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state.
# local
def xav_update_vkind_alu(ins: list[Any], prev_ins, prev_vk: int, prev_nfx: int, rsp: int, framed: bool, nslots: int, vk: int, rslots: XaiRslotsMap, r10_alloc: bool, nfx: int, code_lbls: XaiStrSet, fpm: XaiFpMap):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 37):
        d = nth(1, ins)
        s = nth(2, ins)
        dk = xav_vk_get(vk, d)
        sk = xav_vk_get(vk, s)
        is_fx_mul = (
            (
                (
                    al_or(
                        (
                            (
                                lambda pk:
                                    (
                                        (al_bool(al_num_eq(pk, 1)) or al_bool(al_num_eq(pk, 3))) and
                                        (
                                            al_bool((not al_truthy(xav_nfx_p(prev_nfx, d)))) and
                                            (
                                                (al_bool(al_num_eq(sk, 1)) or al_bool(al_num_eq(sk, 3))) and
                                                al_bool((not al_truthy(xav_nfx_p(nfx, s))))
                                            )
                                        )
                                    )
                            )(xav_vk_get(prev_vk, d))
                            if al_num_eq(nth(1, prev_ins), d)
                            else None
                        ),
                        lambda: (
                            (
                                lambda pk:
                                    (
                                        (al_bool(al_num_eq(pk, 1)) or al_bool(al_num_eq(pk, 3))) and
                                        (
                                            al_bool((not al_truthy(xav_nfx_p(prev_nfx, s)))) and
                                            (
                                                (al_bool(al_num_eq(dk, 1)) or al_bool(al_num_eq(dk, 3))) and
                                                al_bool((not al_truthy(xav_nfx_p(nfx, d))))
                                            )
                                        )
                                    )
                            )(xav_vk_get(prev_vk, s))
                            if al_num_eq(nth(1, prev_ins), s)
                            else None
                        )
                    )
                    if al_num_eq(nth(2, prev_ins), 3)
                    else None
                )
                if al_num_eq(head(prev_ins), 36)
                else None
            )
            if (not (prev_ins is None))
            else None
        )
        return (xav_vk_set(vk, d, (1 if al_truthy(is_fx_mul) else (xav_imul_imm_kind(nth(2, prev_ins)) if al_truthy(xav_imm_mov_p(prev_ins, s, d)) else (xav_imul_imm_kind(nth(2, prev_ins)) if al_truthy(xav_imm_mov_p(prev_ins, d, s)) else (2 if (al_num_eq(dk, 2) or
            al_num_eq(sk, 2) or
            al_truthy(xav_nfx_p(nfx, d)) or
            al_truthy(xav_nfx_p(nfx, s))) else (1 if (al_num_eq(dk, 1) and al_num_eq(sk, 1)) else 3)))))), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 61):
        d = nth(1, ins)
        dk = xav_vk_get(vk, d)
        k = (2 if (al_num_eq(dk, 2) or al_truthy(xav_nfx_p(nfx, d))) else (1 if al_num_eq(dk, 1) else 3))
        return (xav_vk_set(vk, d, k), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 62):
        d = nth(1, ins)
        return (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187):
        d = nth(1, ins)
        be = xav_fp_base_ea(nth(2, ins), rsp, framed, fpm)
        return (xav_vk_set(vk, d, (2 if (not (be is None)) else 3)), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 19):
        d = nth(1, ins)
        return (xav_vk_set(vk, d, (2 if (al_num_eq(d, 5) or (not al_truthy(framed))) else 3)), rslots, xav_nfx_clr(nfx, d))
    elif al_equal(__xar_case_k, 70):
        dst = nth(1, ins)
        off = nth(2, ins)
        return (xav_vk_set(vk, dst, (2 if (not al_truthy(xav_tc_value_off_p(off))) else (1 if ((off >= 232) and (off <= 256)) else 3))), rslots, xav_nfx_clr(nfx, dst))
    elif al_equal(__xar_case_k, 76):
        d = nth(2, ins)
        s = nth(3, ins)
        return (xav_vk_set(vk, d, xav_vk_join1(xav_vk_get(vk, d), xav_vk_get(vk, s))), rslots, xav_nfx_put(nfx, d, al_or(xav_nfx_p(nfx, d), lambda: xav_nfx_p(nfx, s))))
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
        return (xav_vk_set(xav_vk_set(xav_vk_set(vk, 1, 2), 6, 2), 7, 2), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, 1), 6), 7))
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return (xav_vk_set(xav_vk_set(vk, 1, 2), 7, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 1), 7))
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
        r = nth(1, ins)
        k = (
            2
            if (al_num_eq(xav_vk_get(vk, 0), 2) or
                al_num_eq(xav_vk_get(vk, r), 2) or
                al_truthy(xav_nfx_p(nfx, 0)) or
                al_truthy(xav_nfx_p(nfx, r)))
            else 3
        )
        return (xav_vk_set(xav_vk_set(vk, 0, k), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
    elif al_equal(__xar_case_k, 104):
        return (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
    elif al_equal(__xar_case_k, 103):
        return (xav_vk_set(xav_vk_set(xav_vk_set(xav_vk_set(vk, 0, 2), 1, 2), 2, 2), 3, 2), rslots, (nfx & (15 ^ -1)))
    else:
        return (vk, rslots, nfx)

# True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
# other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
def xav_imm_mov_p(prev_ins, r: int, other: int) -> bool:
    return (
        al_bool((not (prev_ins is None))) and
        (
            al_bool(al_num_eq(head(prev_ins), 4)) and
            (
                al_bool(al_num_eq(nth(1, prev_ins), r)) and
                (al_bool((not al_num_eq(r, other))) and numberp(nth(2, prev_ins)))
            )
        )
    )

# Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
# (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
# non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
# `aux.fx` already proved the other operand is a fixnum.
def xav_imul_imm_kind(imm) -> int:
    if al_equal((imm % 8), 0):
        return 1
    else:
        return 2

# Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops.
def xav_gpr_write_superset(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59):
        return 65535
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 20):
        return 16
    elif al_equal(__xar_case_k, 19):
        return (xav_bitm(xav_i1(ins)) | 16)
    elif al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 237) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270):
        return 0
    else:
        _r, wm, _xr, _xw = xav_amir_rw_masks(ins)
        if al_num_eq(wm, 0):
            return 65535
        else:
            return wm

# Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`.
def xav_vid_kill_mask(vids: XaiIntIntMap, wmask: int, r: int, nid: int):
    if (al_num_eq(wmask, 0) or (r >= 16)):
        return (vids, nid)
    elif al_num_eq((wmask & 1), 0):
        return xav_vid_kill_mask(vids, (wmask >> 1), al_wrap((r + 1)), nid)
    else:
        return xav_vid_kill_mask(map_put(vids, r, nid), (wmask >> 1), al_wrap((r + 1)), al_wrap((nid + 1)))

# Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents.
def xav_vid_sim_loop(imap: XaiInstVec, idx: int, limit: int, vids: XaiIntIntMap, nid: int) -> XaiIntIntMap:
    if (idx >= limit):
        return vids
    else:
        ins = al_at(imap, idx)
        op = head(ins)
        if al_num_eq(op, 1):
            d = xav_i1(ins)
            s = xav_i2(ins)
            return xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, (vids if al_num_eq(d, s) else map_put(vids, d, al_map_get_or(vids, s, s))), nid)
        elif al_num_eq(al_len(vids), 0):
            return xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, vids, nid)
        else:
            wm = xav_gpr_write_superset(ins)
            if al_num_eq(wm, 0):
                return xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, vids, nid)
            elif al_num_eq(wm, 65535):
                return xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, {}, 16)
            else:
                v2, nid2 = xav_vid_kill_mask(vids, wm, 0, nid)
                return xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, v2, nid2)

# Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`.
def xav_vid_match_mask_loop(vids: XaiIntIntMap, v1: int, v2: int, r: int, acc: int) -> int:
    if (r >= 16):
        return acc
    else:
        vr = al_map_get_or(vids, r, r)
        return xav_vid_match_mask_loop(vids, v1, v2, al_wrap((r + 1)), ((acc | xav_bit(r)) if (al_num_eq(vr, v1) or al_num_eq(vr, v2)) else acc))

# Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
# value), so `(0 1 ... 15)` means no two registers are known equal.
def xav_eq_identity() -> list[Any]:
    return [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]

# Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity.
def xav_eq_to_vids(eq0, r: int, m: XaiIntIntMap) -> XaiIntIntMap:
    if (not pairp(eq0)):
        return m
    elif al_num_eq(head(eq0), r):
        return xav_eq_to_vids(tail(eq0), al_wrap((r + 1)), m)
    else:
        return xav_eq_to_vids(tail(eq0), al_wrap((r + 1)), map_put(m, r, head(eq0)))

# Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
# remembers the first register seen per vid), in one pass.
def xav_eq_canon(vids: XaiIntIntMap, r: int, first: XaiIntIntMap, acc: list[Any]) -> list[Any]:
    if (r >= 16):
        return reverse(acc)
    else:
        id = al_map_get_or(vids, r, r)
        f = first.get(id)
        if (f is None):
            return xav_eq_canon(vids, al_wrap((r + 1)), map_put(first, id, r), cons(r, acc))
        else:
            return xav_eq_canon(vids, al_wrap((r + 1)), first, cons(f, acc))

# One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
# in both.
def xav_eq_meet_loop(a: list[Any], b: list[Any], r: int, first: XaiIntIntMap, acc: list[Any]) -> list[Any]:
    if ((a is None) or (b is None)):
        return reverse(acc)
    else:
        k = al_wrap((al_wrap((head(a) * 16)) + head(b)))
        f = first.get(k)
        if (f is None):
            return xav_eq_meet_loop(tail(a), tail(b), al_wrap((r + 1)), map_put(first, k, r), cons(r, acc))
        else:
            return xav_eq_meet_loop(tail(a), tail(b), al_wrap((r + 1)), first, cons(f, acc))

# Meet (intersection) of two copy partitions at a CFG join.
def xav_eq_meet(a: list[Any], b: list[Any]) -> list[Any]:
    if al_equal(a, b):
        return a
    else:
        return xav_eq_meet_loop(a, b, 0, {}, None)

# Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
# fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
def xav_impl_kill(impl: list[Any], wm: int, acc: list[Any]) -> list[Any]:
    if (impl is None):
        return reverse(acc)
    elif ((not al_num_eq((wm & xav_bit(head(head(impl)))), 0)) or
        (not al_num_eq((wm & xav_bit((tail(head(impl)) & 15))), 0))):
        return xav_impl_kill(tail(impl), wm, acc)
    else:
        return xav_impl_kill(tail(impl), wm, cons(head(impl), acc))

# Insert implication `(f . w)` into a sorted alist that holds no entry for `f`.
def xav_impl_add(impl: list[Any], f: int, w: int, acc: list[Any]) -> list[Any]:
    if ((impl is None) or (head(head(impl)) > f)):
        return xav_append_fast(reverse(acc), cons(cons(f, w), impl))
    else:
        return xav_impl_add(tail(impl), f, w, cons(head(impl), acc))

# Witness register an implication alist records for flag `f`, or -1.
def xav_impl_get(impl: list[Any], f: int) -> int:
    if (impl is None):
        return -1
    elif al_num_eq(head(head(impl)), f):
        return tail(head(impl))
    else:
        return xav_impl_get(tail(impl), f)

# Meet of sorted implication alists at a CFG join: keep the entries both paths carry.
def xav_impl_meet(a: list[Any], b: list[Any], acc: list[Any]) -> list[Any]:
    if ((a is None) or (b is None)):
        return reverse(acc)
    elif (head(head(a)) < head(head(b))):
        return xav_impl_meet(tail(a), b, acc)
    elif (head(head(a)) > head(head(b))):
        return xav_impl_meet(a, tail(b), acc)
    elif al_num_eq(tail(head(a)), tail(head(b))):
        return xav_impl_meet(tail(a), tail(b), cons(head(a), acc))
    else:
        return xav_impl_meet(tail(a), tail(b), acc)

# Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
# starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
def xav_impl_idiom_w(imap: XaiInstVec, lo: int, idx: int, f: int) -> int:
    if (al_wrap((idx - 3)) < lo):
        return -1
    else:
        i1 = al_at(imap, al_wrap((idx - 1)))
        i2 = al_at(imap, al_wrap((idx - 2)))
        i3 = al_at(imap, al_wrap((idx - 3)))
        if (al_num_eq(head(i1), 140) and
            al_equal(nth(1, i1), "e") and
            al_equal(nth(2, i1), f) and
            al_num_eq(head(i2), 31) and
            al_equal(nth(2, i2), 7) and
            al_num_eq(head(i3), 1) and
            al_equal(nth(1, i3), nth(1, i2)) and
            numberp(nth(2, i3)) and
            (not al_equal(nth(2, i3), nth(1, i2))) and
            (not al_equal(nth(2, i3), f))):
            return nth(2, i3)
        else:
            return -1

# Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
# meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
# local
def xav_impl_tag7_w(imap: XaiInstVec, lo: int, idx: int, f: int) -> int:
    if (idx <= lo):
        return -1
    else:
        i1 = al_at(imap, al_wrap((idx - 1)))
        if (al_num_eq(head(i1), 1) and
            al_equal(xav_i1(i1), f) and
            al_truthy(fixnump(xav_i2(i1))) and
            (xav_i2(i1) >= 0) and
            (xav_i2(i1) < 16) and
            (not al_num_eq(xav_i2(i1), f))):
            return al_wrap((xav_i2(i1) + 16))
        else:
            return -1

# True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality).
# local
def xav_slot_eq_pure_op_p(op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 239) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 270) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return True
    else:
        return None

# Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written.
# local
def xav_slot_eq_kill_mask(slots: XaiIntIntMap, wm: int) -> XaiIntIntMap:
    if al_num_eq(al_len(slots), 0):
        return slots
    elif (not al_num_eq((wm & 32), 0)):
        return {}
    else:
        keep = ((wm ^ 65535) & 65535)
        return al_map_fold((lambda acc, k, rm: (
            lambda nrm:
                (acc if al_num_eq(nrm, rm) else (map_del(acc, k) if al_num_eq(nrm, 0) else map_put(acc, k, nrm)))
        )((rm & keep))), slots, slots)

# Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp).
# local
def xav_slot_eq_copy(slots: XaiIntIntMap, d: int, s: int) -> XaiIntIntMap:
    if al_num_eq(d, 5):
        return {}
    elif (al_num_eq(d, s) or al_num_eq(al_len(slots), 0)):
        return slots
    else:
        db = xav_bitm(d)
        sb = xav_bitm(s)
        ndb = ((xav_bitm(d) ^ 65535) & 65535)
        return al_map_fold((lambda acc, k, rm: (
            lambda nrm:
                (acc if al_num_eq(nrm, rm) else (map_del(acc, k) if al_num_eq(nrm, 0) else map_put(acc, k, nrm)))
        )(((rm | db) if (not al_num_eq((rm & sb), 0)) else (rm & ndb)))), slots, slots)

# Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
# other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
# local
def xav_slot_eq_step(ins: list[Any], vids: XaiIntIntMap, slots: XaiIntIntMap) -> XaiIntIntMap:
    op = head(ins)
    if al_num_eq(op, 1):
        return xav_slot_eq_copy(slots, xav_i1(ins), xav_i2(ins))
    elif al_num_eq(op, 3):
        b = xav_i1(ins)
        disp = xav_i2(ins)
        r = xav_i3(ins)
        if (al_equal(b, 5) and
            numberp(disp) and
            (disp <= -16) and
            al_num_eq((disp & 7), 0) and
            al_truthy(fixnump(r)) and
            (r >= 0) and
            (r < 16) and
            (not al_num_eq(r, 4)) and
            (not al_num_eq(r, 5))):
            vr = al_map_get_or(vids, r, r)
            rm = (xav_vid_match_mask_loop(vids, vr, vr, 0, 0) & 65487)
            if al_num_eq(rm, 0):
                return map_del(slots, disp)
            else:
                return map_put(slots, disp, rm)
        else:
            return {}
    elif al_num_eq(op, 2):
        d = xav_i1(ins)
        b = xav_i2(ins)
        disp = xav_i3(ins)
        if al_equal(d, 5):
            return {}
        else:
            s1 = xav_slot_eq_kill_mask(slots, xav_bitm(d))
            if (al_equal(b, 5) and
                numberp(disp) and
                (disp <= -16) and
                al_num_eq((disp & 7), 0) and
                al_truthy(fixnump(d)) and
                (d >= 0) and
                (d < 16) and
                (not al_num_eq(d, 4))):
                return map_put(s1, disp, (al_map_get_or(s1, disp, 0) | xav_bitm(d)))
            else:
                return s1
    elif al_num_eq(op, 142):
        b = xav_i1(ins)
        disp = xav_i2(ins)
        if (al_equal(b, 5) and numberp(disp) and (disp <= -16) and al_num_eq((disp & 7), 0)):
            return map_del(slots, disp)
        elif (al_equal(b, 5) and al_equal(disp, -8)):
            return slots
        else:
            return {}
    elif al_truthy(xav_slot_eq_pure_op_p(op)):
        wm = xav_gpr_write_superset(ins)
        if al_num_eq(wm, 0):
            return slots
        elif al_num_eq(wm, 65535):
            return {}
        else:
            return xav_slot_eq_kill_mask(slots, wm)
    else:
        return {}

# Meet (intersection) of two rbp-slot equality maps at a CFG join.
# local
def xav_slot_eq_meet(a: XaiIntIntMap, b: XaiIntIntMap) -> XaiIntIntMap:
    if (al_num_eq(al_len(a), 0) or al_num_eq(al_len(b), 0)):
        return {}
    elif al_eq(a, b):
        return a
    else:
        return al_map_fold((lambda acc, k, rm: (
            lambda nrm:
                (acc if al_num_eq(nrm, 0) else map_put(acc, k, nrm))
        )((rm & al_map_get_or(b, k, 0)))), {}, a)

# Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`.
def xav_slot_eq_match_list(slots: XaiIntIntMap, mask: int) -> XaiIntList:
    if (al_num_eq(mask, 0) or al_num_eq(al_len(slots), 0)):
        return None
    else:
        return al_map_fold((lambda acc, k, rm: (acc if al_num_eq((rm & mask), 0) else cons(k, acc))), None, slots)

# Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
# starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
# implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
def xav_eqi_sim_loop(imap: XaiInstVec, lo: int, idx: int, limit: int, vids: XaiIntIntMap, nid: int, impl: list[Any], slots: XaiIntIntMap):
    if (idx >= limit):
        return (vids, impl, slots)
    else:
        ins = al_at(imap, idx)
        op = head(ins)
        slots2 = xav_slot_eq_step(ins, vids, slots)
        if al_num_eq(op, 1):
            d = xav_i1(ins)
            s = xav_i2(ins)
            return xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, (vids if al_num_eq(d, s) else map_put(vids, d, al_map_get_or(vids, s, s))), nid, (impl if (impl is None) else xav_impl_kill(impl, xav_bitm(d), None)), slots2)
        elif (al_num_eq(al_len(vids), 0) and
            (impl is None) and
            (not al_num_eq(op, 141)) and
            (not (al_num_eq(op, 31) and al_equal(xav_i2(ins), 7)))):
            return xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, vids, nid, None, slots2)
        else:
            wm = xav_gpr_write_superset(ins)
            if al_num_eq(wm, 0):
                return xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, vids, nid, impl, slots2)
            elif al_num_eq(wm, 65535):
                return xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, {}, 16, None, slots2)
            else:
                v2, nid2 = ((vids, nid) if al_num_eq(al_len(vids), 0) else xav_vid_kill_mask(vids, wm, 0, nid))
                k = (impl if (impl is None) else xav_impl_kill(impl, wm, None))
                w = (xav_impl_idiom_w(imap, lo, idx, xav_i1(ins)) if (al_num_eq(op, 141) and numberp(xav_i1(ins))) else (xav_impl_tag7_w(imap, lo, idx, xav_i1(ins)) if (al_num_eq(op, 31) and al_equal(xav_i2(ins), 7) and numberp(xav_i1(ins))) else -1))
                return xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, v2, nid2, (k if (w < 0) else xav_impl_add(k, xav_i1(ins), w, None)), slots2)

# Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching.
def xav_slot_eq_sim(imap: XaiInstVec, s: int, limit: int, eq0, slots0: XaiIntIntMap):
    vids, _impl, slots = xav_eqi_sim_loop(imap, s, s, limit, xav_eq_to_vids(eq0, 0, {}), 16, None, slots0)
    return (vids, slots)

# Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities.
def xav_eqi_identity() -> list[Any]:
    return [xav_eq_identity(), None, {}]

# Meet of pre-pass facts `(partition impl slots)` at a CFG join.
def xav_eqi_meet(a: list[Any], b: list[Any]) -> list[Any]:
    if al_equal(a, b):
        return a
    else:
        return [
            xav_eq_meet(nth(0, a), nth(0, b)),
            xav_impl_meet(nth(1, a), nth(1, b), None),
            xav_slot_eq_meet(nth(2, a), nth(2, b))
        ]

# Exit facts of block `[s, e)` entered with pre-pass facts `st`.
def xav_eqi_transfer(imap: XaiInstVec, s: int, e: int, st: list[Any]) -> list[Any]:
    vids, impl, slots = xav_eqi_sim_loop(imap, s, s, e, xav_eq_to_vids(nth(0, st), 0, {}), 16, nth(1, st), nth(2, st))
    return [
        (xav_eq_identity() if al_num_eq(al_len(vids), 0) else xav_eq_canon(vids, 0, {}, None)),
        impl,
        slots
    ]

# Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
# to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
def xav_impl_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, impl0):
    i0 = al_wrap((e - 1))
    if ((not pairp(impl0)) or (al_wrap((i0 - 1)) < s)):
        return (-1, 0)
    else:
        ins0 = al_at(imap, i0)
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        if (not ((al_num_eq(head(ins0), 5) or al_num_eq(head(ins0), 6)) and
            al_num_eq(head(ins1), 28) and
            numberp(nth(1, ins1)) and
            al_equal(nth(1, ins1), nth(2, ins1)))):
            return (-1, 0)
        else:
            cc = nth(1, ins0)
            if (not (al_equal(cc, "e") or al_equal(cc, "ne"))):
                return (-1, 0)
            else:
                _vids, impl, _slots = xav_eqi_sim_loop(imap, s, s, al_wrap((i0 - 1)), {}, 16, impl0, {})
                w = xav_impl_get(impl, nth(1, ins1))
                if (w < 0):
                    return (-1, 0)
                else:
                    tgt = nth(2, ins0)
                    tk = xav_lbl_key(tgt)
                    zpol = al_bool((w >= 16))
                    on_tgt = (al_equal(cc, "e") if al_truthy(zpol) else al_equal(cc, "ne"))
                    blk = ((l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1) if al_truthy(on_tgt) else (fall_blk if (al_truthy(xav_trap_label_p(tgt)) or ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk)))) else -1))
                    if (blk < 0):
                        return (-1, 0)
                    else:
                        return (blk, xav_bit((w & 15)))

# Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
# entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
def xav_eq_addr_blks(imap: XaiInstVec, i: int, n: int, l2b: XaiStrIntMap, acc: XaiIntSet) -> XaiIntSet:
    if (i >= n):
        return acc
    else:
        ins = al_at(imap, i)
        return xav_eq_addr_blks(imap, al_wrap((i + 1)), n, l2b, (
            map_put(acc, l2b.get(xav_lbl_key(nth(2, ins))), True)
            if (al_num_eq(head(ins), 15) and (xav_lbl_key(nth(2, ins)) in l2b))
            else acc
        ))

# True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
# the pre-pass facts; other functions skip the pre-pass.
def xav_eq_has_fx_test_p(imap: XaiInstVec, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_at(imap, i)
        if ((al_num_eq(head(ins), 13) or al_num_eq(head(ins), 31)) and al_equal(nth(2, ins), 7)):
            return True
        else:
            return xav_eq_has_fx_test_p(imap, al_wrap((i + 1)), n)

# Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity.
def xav_eq_prop(succs: XaiIntList, out: list[Any], addr: XaiIntSet, in_m: dict[Any, Any], wl: XaiIntList):
    if (succs is None):
        return (in_m, wl)
    else:
        sb = head(succs)
        old = in_m.get(sb)
        new = (xav_eqi_identity() if (sb in addr) else (out if (old is None) else xav_eqi_meet(old, out)))
        if al_equal(new, old):
            return xav_eq_prop(tail(succs), out, addr, in_m, wl)
        else:
            return xav_eq_prop(tail(succs), out, addr, map_put(in_m, sb, new), cons(sb, wl))

# Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity).
def xav_eq_wl(wl: XaiIntList, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, addr: XaiIntSet, in_m: dict[Any, Any], steps: int):
    if (wl is None):
        return in_m
    elif (steps <= 0):
        return {}
    else:
        b = head(wl)
        br = al_at(bmap, b)
        out = xav_eqi_transfer(imap, head(br), tail(br), in_m.get(b))
        succs, _is_jtbl, err, _disp = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map)
        if (not (err is None)):
            return xav_eq_wl(tail(wl), nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, in_m, al_wrap((steps - 1)))
        else:
            in2, wl2 = xav_eq_prop(succs, out, addr, in_m, tail(wl))
            return xav_eq_wl(wl2, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, in2, al_wrap((steps - 1)))

# Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots).
def xav_eq_seed_roots(bs: XaiIntList, in_m: dict[Any, Any]) -> dict[Any, Any]:
    if (bs is None):
        return in_m
    else:
        return xav_eq_seed_roots(tail(bs), map_put(in_m, head(bs), xav_eqi_identity()))

# Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
# fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
# (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
# successors meet the handler path too. Only fixnum-guard edges consume the result.
def xav_amir_copy_eq(n: int, nb: int, bmap: XaiBlkVec, imap: XaiInstVec, llist: list[Any], l2b: XaiStrIntMap, fn_name: str, has_jtbl_meta: bool, jtbl_map: XaiJtblMap) -> dict[Any, Any]:
    if (not al_truthy(xav_eq_has_fx_test_p(imap, 0, n))):
        return {}
    else:
        addr = xav_eq_addr_blks(imap, 0, n, l2b, {})
        roots = map_keys(addr)
        return xav_eq_wl(cons(0, roots), nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, xav_eq_seed_roots(roots, map_put({}, 0, xav_eqi_identity())), al_wrap((1000 + al_wrap((64 * nb)))))

# Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
# scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
# local
def xav_fx_slot_skip_p(ins: list[Any], tr: int) -> bool:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261):
        d = nth(1, ins)
        return (numberp(d) and (al_bool((not al_num_eq(d, tr))) and al_bool((not al_num_eq(d, 5)))))
    else:
        return None

# True when integer `x` appears in integer list `xs`.
# local
def xav_fx_slot_memq(x: int, xs: XaiIntList) -> bool:
    if (xs is None):
        return None
    elif al_num_eq(head(xs), x):
        return True
    else:
        return xav_fx_slot_memq(x, tail(xs))

# Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
# instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
# overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
# local
def xav_fx_guard_slot_scan(imap: XaiInstVec, s: int, j: int, tr: int, killed: XaiIntList):
    if (j < s):
        return None
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_num_eq(op, 2) and al_num_eq(nth(1, ins), tr) and al_num_eq(nth(2, ins), 5)):
            off = nth(3, ins)
            if (numberp(off) and
                al_num_eq((off & 7), 0) and
                (off <= -16) and
                (not al_truthy(xav_fx_slot_memq(off, killed)))):
                return off
            else:
                return None
        elif (al_num_eq(op, 3) and al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if (not (numberp(off) and al_num_eq((off & 7), 0) and (off <= -16))):
                return None
            elif (al_num_eq(nth(3, ins), tr) and (not al_truthy(xav_fx_slot_memq(off, killed)))):
                return off
            else:
                return xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, cons(off, killed))
        elif (al_num_eq(op, 142) and al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if (numberp(off) and al_num_eq((off & 7), 0) and (off <= -16)):
                return xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, cons(off, killed))
            else:
                return None
        elif (al_num_eq(op, 1) and
            al_num_eq(nth(1, ins), tr) and
            numberp(nth(2, ins)) and
            (not al_num_eq(nth(2, ins), 5))):
            return xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), nth(2, ins), killed)
        elif al_truthy(xav_fx_slot_skip_p(ins, tr)):
            return xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, killed)
        else:
            return None

# Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
# by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
# flag-setting instruction index and `kill-mask` masks out `f`.
def xav_fx_guard_pre_jcc(imap: XaiInstVec, s: int, i0: int) -> tuple[int, int]:
    k1 = al_wrap((i0 - 1))
    if ((al_wrap((i0 - 3)) >= s) and
        al_truthy((
            lambda a, b:
                (
                    al_bool(al_num_eq(head(a), 141)) and
                    (
                        numberp(nth(1, a)) and
                        (
                            al_bool((nth(1, a) >= 0)) and
                            (
                                al_bool((nth(1, a) < 16)) and
                                (al_bool(al_num_eq(head(b), 140)) and al_equal(nth(2, b), nth(1, a)))
                            )
                        )
                    )
                )
        )(al_at(imap, k1), al_at(imap, al_wrap((i0 - 2)))))):
        return (al_wrap((i0 - 3)), xav_bitm(nth(1, al_at(imap, k1))))
    elif ((al_wrap((i0 - 2)) >= s) and
        al_truthy((
            lambda a:
                (
                    al_bool(al_num_eq(head(a), 140)) and
                    (numberp(nth(2, a)) and (al_bool((nth(2, a) >= 0)) and al_bool((nth(2, a) < 16))))
                )
        )(al_at(imap, k1)))):
        return (al_wrap((i0 - 2)), xav_bitm(nth(2, al_at(imap, k1))))
    else:
        return (k1, 0)

# List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
# ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
# `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
# on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
def xav_fx_guard_slot(imap: XaiInstVec, s: int, e: int) -> XaiIntList:
    i0 = al_wrap((e - 1))
    if (al_wrap((i0 - 2)) < s):
        return None
    else:
        k, kill_m = xav_fx_guard_pre_jcc(imap, s, i0)
        if (k <= s):
            return None
        else:
            ins1 = al_at(imap, k)
            tr = (nth(1, ins1) if (al_num_eq(head(ins1), 13) and al_num_eq(nth(2, ins1), 7)) else -1)
            if ((tr < 0) or al_num_eq(tr, 5) or (not al_num_eq((kill_m & xav_bitm(tr)), 0))):
                return None
            else:
                prev = al_at(imap, al_wrap((k - 1)))
                if (al_num_eq(head(prev), 25) and al_num_eq(nth(1, prev), tr) and (al_wrap((k - 2)) >= s)):
                    r2 = nth(2, prev)
                    s1 = xav_fx_guard_slot_scan(imap, s, al_wrap((k - 2)), tr, None)
                    s2 = (
                        xav_fx_guard_slot_scan(imap, s, al_wrap((k - 2)), r2, None)
                        if (numberp(r2) and (not al_num_eq(r2, 5)) and (not al_num_eq(r2, tr)))
                        else None
                    )
                    if ((not (s1 is None)) and (not (s2 is None)) and (not al_num_eq(s1, s2))):
                        return [s1, s2]
                    elif (not (s1 is None)):
                        return [s1]
                    elif (not (s2 is None)):
                        return [s2]
                    else:
                        return None
                else:
                    s1 = xav_fx_guard_slot_scan(imap, s, al_wrap((k - 1)), tr, None)
                    if (s1 is None):
                        return None
                    else:
                        return [s1]

# Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
# pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
# local
def xav_fx_flag_slot_find(imap: XaiInstVec, s: int, j: int, f: int, killed: XaiIntList) -> tuple[int, int, str, XaiIntList]:
    if (al_wrap((j - 2)) < s):
        return (-1, -1, "", None)
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_num_eq(op, 141) and al_equal(nth(1, ins), f)):
            b = al_at(imap, al_wrap((j - 1)))
            c = al_at(imap, al_wrap((j - 2)))
            if (al_num_eq(head(b), 140) and
                al_equal(nth(2, b), f) and
                (al_equal(nth(1, b), "e") or al_equal(nth(1, b), "ne")) and
                al_num_eq(head(c), 13) and
                al_equal(nth(2, c), 7) and
                numberp(nth(1, c)) and
                (nth(1, c) >= 0) and
                (nth(1, c) < 16) and
                (not al_num_eq(nth(1, c), 5))):
                return (al_wrap((j - 2)), nth(1, c), nth(1, b), killed)
            else:
                return (-1, -1, "", None)
        elif ((al_num_eq(op, 3) or al_num_eq(op, 142)) and al_num_eq(nth(1, ins), 5)):
            off = nth(2, ins)
            if (numberp(off) and al_num_eq((off & 7), 0) and (off <= -16)):
                return xav_fx_flag_slot_find(imap, s, al_wrap((j - 1)), f, cons(off, killed))
            else:
                return (-1, -1, "", None)
        elif al_truthy(xav_fx_slot_skip_p(ins, f)):
            return xav_fx_flag_slot_find(imap, s, al_wrap((j - 1)), f, killed)
        else:
            return (-1, -1, "", None)

# Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
# (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
def xav_fx_flag_slot_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int) -> tuple[int, XaiIntList]:
    i0 = al_wrap((e - 1))
    if (al_wrap((i0 - 4)) < s):
        return (-1, None)
    else:
        ins0 = al_at(imap, i0)
        op0 = head(ins0)
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        op1 = head(ins1)
        f = (nth(1, ins1) if (al_num_eq(op1, 28) and numberp(nth(1, ins1)) and al_equal(nth(1, ins1), nth(2, ins1))) else (nth(1, ins1) if (al_num_eq(op1, 10) and numberp(nth(1, ins1)) and al_equal(nth(2, ins1), 0)) else -1))
        if ((not (al_num_eq(op0, 5) or al_num_eq(op0, 6))) or
            (not (al_equal(nth(1, ins0), "e") or al_equal(nth(1, ins0), "ne"))) or
            (f < 0) or
            (f >= 16) or
            al_num_eq(f, 5)):
            return (-1, None)
        else:
            k, tr, cc_s, killed = xav_fx_flag_slot_find(imap, s, al_wrap((i0 - 2)), f, None)
            if (k <= s):
                return (-1, None)
            else:
                cc = nth(1, ins0)
                tgt = nth(2, ins0)
                tk = xav_lbl_key(tgt)
                fall_p = (al_equal(cc, "e") if al_equal(cc_s, "e") else al_equal(cc, "ne"))
                fl_blk = ((
                    fall_blk
                    if (al_truthy(xav_trap_label_p(tgt)) or ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))))
                    else -1
                ) if al_truthy(fall_p) else (l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1))
                s1 = (None if (fl_blk < 0) else xav_fx_guard_slot_scan(imap, s, al_wrap((k - 1)), tr, killed))
                if (s1 is None):
                    return (-1, None)
                else:
                    return (fl_blk, [s1])

# Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
# `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
# local
def xav_fx_guard_mask(imap: XaiInstVec, s: int, k: int, reg: int, kill_m: int, eq0) -> int:
    km = ((65535 ^ kill_m) & 65535)
    if ((al_wrap((k - 1)) >= s) and
        al_truthy((
            lambda p:
                (al_bool(al_num_eq(head(p), 25)) and al_bool(al_num_eq(nth(1, p), reg)))
        )(al_at(imap, al_wrap((k - 1)))))):
        p = al_at(imap, al_wrap((k - 1)))
        r2 = nth(2, p)
        vids = xav_vid_sim_loop(imap, s, al_wrap((k - 1)), xav_eq_to_vids(eq0, 0, {}), 16)
        v1 = al_map_get_or(vids, reg, reg)
        v2 = al_map_get_or(vids, r2, r2)
        return (xav_vid_match_mask_loop(vids, v1, v2, 0, 0) & km)
    else:
        vids = xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, 0, {}), 16)
        v1 = al_map_get_or(vids, reg, reg)
        return (xav_vid_match_mask_loop(vids, v1, v1, 0, 0) & km)

# Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
# intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
# local
def xav_fx_guard_find_and7(imap: XaiInstVec, s: int, j: int, tmp: int, kill_m: int) -> tuple[int, int]:
    if (j < s):
        return (-1, kill_m)
    else:
        ins = al_at(imap, j)
        op = head(ins)
        if (al_num_eq(op, 9) or al_num_eq(op, 53) or al_num_eq(op, 59)):
            return (-1, kill_m)
        elif (al_num_eq(op, 31) and al_num_eq(nth(1, ins), tmp) and al_num_eq(nth(2, ins), 7)):
            return (j, kill_m)
        else:
            wm = xav_gpr_write_superset(ins)
            if (not al_num_eq((wm & xav_bitm(tmp)), 0)):
                return (-1, kill_m)
            else:
                return xav_fx_guard_find_and7(imap, s, al_wrap((j - 1)), tmp, (kill_m | wm))

# Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
# Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
# `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
# Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
# simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
def xav_fx_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, eq0):
    i0 = al_wrap((e - 1))
    if (i0 < al_wrap((s + 1))):
        return (-1, 0)
    else:
        ins0 = al_at(imap, i0)
        op0 = head(ins0)
        fx_blk = (
            -1
            if (not (al_num_eq(op0, 5) or al_num_eq(op0, 6)))
            else (
                lambda cc, tgt:
                    ((
                        fall_blk
                        if (al_truthy(xav_trap_label_p(tgt)) or
                            al_truthy((
                                lambda tk:
                                    (al_bool((tk in l2b)) and al_bool((not al_num_eq(l2b.get(tk), fall_blk))))
                            )(xav_lbl_key(tgt))))
                        else -1
                    ) if al_equal(cc, "ne") else ((
                        lambda tk:
                            (l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1)
                    )(xav_lbl_key(tgt)) if al_equal(cc, "e") else -1))
            )(nth(1, ins0), nth(2, ins0))
        )
        if (fx_blk < 0):
            return (-1, 0)
        else:
            k, kill_m = xav_fx_guard_pre_jcc(imap, s, i0)
            ins1 = al_at(imap, k)
            if (al_num_eq(head(ins1), 13) and al_num_eq(nth(2, ins1), 7)):
                return (fx_blk, xav_fx_guard_mask(imap, s, k, nth(1, ins1), kill_m, eq0))
            elif (al_num_eq(head(ins1), 31) and al_num_eq(nth(2, ins1), 7)):
                return (fx_blk, xav_fx_guard_mask(imap, s, k, nth(1, ins1), kill_m, eq0))
            elif ((k >= al_wrap((s + 1))) and
                ((al_num_eq(head(ins1), 28) and al_num_eq(nth(1, ins1), nth(2, ins1))) or
                    (al_num_eq(head(ins1), 10) and al_num_eq(nth(2, ins1), 0)))):
                j, km = xav_fx_guard_find_and7(imap, s, al_wrap((k - 1)), nth(1, ins1), kill_m)
                if (j >= s):
                    return (fx_blk, xav_fx_guard_mask(imap, s, j, nth(1, ins1), km, eq0))
                else:
                    return (-1, 0)
            else:
                return (-1, 0)

# Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown.
# local
def xav_cc_neg(cc: str) -> str:
    match cc:
        case "e":
            return "ne"
        case "ne":
            return "e"
        case "g":
            return "le"
        case "le":
            return "g"
        case "ge":
            return "l"
        case "l":
            return "ge"
        case "a":
            return "be"
        case "be":
            return "a"
        case "ae":
            return "b"
        case "b":
            return "ae"
        case "s":
            return "ns"
        case "ns":
            return "s"
        case "o":
            return "no"
        case "no":
            return "o"
        case _:
            return ""

# Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`.
def xav_zero_guard_skip_xmm(imap: XaiInstVec, s: int, k: int) -> int:
    if (k < s):
        return k
    else:
        __xar_case_k = head(al_at(imap, k))
        if al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 180):
            return xav_zero_guard_skip_xmm(imap, s, al_wrap((k - 1)))
        else:
            return k

# Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
# guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
# fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
# r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
# r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
# pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
# local
def xav_zero_guard_shape(imap: XaiInstVec, s: int, i0: int) -> tuple[int, str, bool]:
    k = xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1)))
    if (k < s):
        return (-1, "", None)
    else:
        cc0 = nth(1, al_at(imap, i0))
        ins1 = al_at(imap, k)
        op1 = head(ins1)
        if (al_num_eq(op1, 28) and numberp(nth(1, ins1)) and al_equal(nth(1, ins1), nth(2, ins1))):
            return (nth(1, ins1), cc0, True)
        elif (al_num_eq(op1, 10) and
            numberp(nth(1, ins1)) and
            numberp(nth(2, ins1)) and
            (not f64p(nth(2, ins1))) and
            al_truthy(xav_i32_ok_p(nth(2, ins1))) and
            al_num_eq((nth(2, ins1) & 7), 0)):
            return (nth(1, ins1), cc0, True)
        elif (al_num_eq(op1, 31) and
            numberp(nth(1, ins1)) and
            numberp(nth(2, ins1)) and
            (not f64p(nth(2, ins1))) and
            al_truthy(xav_i32_ok_p(nth(2, ins1)))):
            return (nth(1, ins1), cc0, None)
        elif ((al_num_eq(op1, 25) or al_num_eq(op1, 26) or al_num_eq(op1, 27)) and
            al_truthy(xav_reg_ok_p(nth(1, ins1))) and
            al_truthy(xav_reg_ok_p(nth(2, ins1)))):
            return (nth(1, ins1), cc0, None)
        elif (al_num_eq(op1, 141) and numberp(nth(1, ins1)) and (al_wrap((k - 1)) >= s)):
            ins2 = al_at(imap, al_wrap((k - 1)))
            r = nth(1, ins1)
            if (not (al_num_eq(head(ins2), 140) and stringp(nth(1, ins2)) and al_equal(nth(2, ins2), r))):
                return (-1, "", None)
            elif al_equal(cc0, nth(1, ins2)):
                return (r, "ne", None)
            elif al_equal(cc0, xav_cc_neg(nth(1, ins2))):
                return (r, "e", None)
            else:
                return (-1, "", None)
        elif (al_num_eq(op1, 140) and
            stringp(nth(1, ins1)) and
            numberp(nth(2, ins1)) and
            (al_wrap((k - 2)) >= s)):
            ins2 = al_at(imap, al_wrap((k - 1)))
            ins3 = al_at(imap, al_wrap((k - 2)))
            r = nth(2, ins1)
            if (not ((al_num_eq(head(ins2), 10) or al_num_eq(head(ins2), 22)) and
                al_num_eq(head(ins3), 163) and
                al_equal(nth(1, ins3), r) and
                al_equal(nth(2, ins3), r))):
                return (-1, "", None)
            elif al_equal(cc0, nth(1, ins1)):
                return (r, "ne", None)
            elif al_equal(cc0, xav_cc_neg(nth(1, ins1))):
                return (r, "e", None)
            else:
                return (-1, "", None)
        else:
            return (-1, "", None)

# Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
# `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
# `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
# (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
# copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
# `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
def xav_zero_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, eq0):
    i0 = al_wrap((e - 1))
    if ((i0 < al_wrap((s + 1))) or
        (not (al_num_eq(head(al_at(imap, i0)), 5) or al_num_eq(head(al_at(imap, i0)), 6)))):
        return (-1, 0)
    else:
        r, cc, copies_p = xav_zero_guard_shape(imap, s, i0)
        if ((r < 0) or (r >= 16)):
            return (-1, 0)
        else:
            tgt = nth(2, al_at(imap, i0))
            tk = xav_lbl_key(tgt)
            z_blk = ((
                fall_blk
                if (al_truthy(xav_trap_label_p(tgt)) or ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))))
                else -1
            ) if al_equal(cc, "ne") else ((l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1) if al_equal(cc, "e") else -1))
            if (z_blk < 0):
                return (-1, 0)
            elif (not al_truthy(copies_p)):
                return (z_blk, xav_bitm(r))
            else:
                vids = xav_vid_sim_loop(imap, s, al_wrap((i0 - 1)), xav_eq_to_vids(eq0, 0, {}), 16)
                v1 = al_map_get_or(vids, r, r)
                return (z_blk, xav_vid_match_mask_loop(vids, v1, v1, 0, 0))

# Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
# comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
def xav_nonnil_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int) -> tuple[int, int]:
    i0 = al_wrap((e - 1))
    if ((i0 < al_wrap((s + 1))) or
        (not (al_num_eq(head(al_at(imap, i0)), 5) or al_num_eq(head(al_at(imap, i0)), 6)))):
        return (-1, -1)
    else:
        ins0 = al_at(imap, i0)
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        cc = nth(1, ins0)
        tgt = nth(2, ins0)
        r = (
            nth(1, ins1)
            if (al_num_eq(head(ins1), 10) and
                numberp(nth(1, ins1)) and
                numberp(nth(2, ins1)) and
                (not f64p(nth(2, ins1))) and
                al_truthy(xav_i32_ok_p(nth(2, ins1))))
            else -1
        )
        if ((r < 0) or (r >= 16)):
            return (-1, -1)
        else:
            imm = nth(2, ins1)
            tk = xav_lbl_key(tgt)
            t_blk = (l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1)
            f_blk = (fall_blk if (al_truthy(xav_trap_label_p(tgt)) or (t_blk >= 0)) else -1)
            nn_blk = ((f_blk if al_num_eq(imm, 7) else t_blk) if al_equal(cc, "e") else ((t_blk if al_num_eq(imm, 7) else f_blk) if al_equal(cc, "ne") else ((f_blk if (imm > 7) else t_blk) if al_equal(cc, "l") else ((f_blk if (imm >= 7) else t_blk) if al_equal(cc, "le") else ((t_blk if (imm >= 7) else f_blk) if al_equal(cc, "g") else ((t_blk if (imm > 7) else f_blk) if al_equal(cc, "ge") else -1))))))
            if (nn_blk < 0):
                return (-1, -1)
            else:
                return (nn_blk, r)

# True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`.
def xav_a64_sclo_mark_p(c: int) -> bool:
    return (al_bool((c <= -281474976711000)) and al_bool((c >= -281474976712023)))

# Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1.
def xav_a64_xstr_base_len(c: int) -> int:
    if ((c <= -281474976720001) and (c >= -281474993497215)):
        return al_wrap((-281474976720000 - c))
    else:
        return -1

# Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1.
def xav_a64_xstr_pay_rem(c: int) -> int:
    if ((c <= -281474995000001) and (c >= -281475011777215)):
        return al_wrap((-281474995000000 - c))
    else:
        return -1

# True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots.
def xav_a64_ro_mark_p(v: int) -> bool:
    return (
        True
        if al_num_eq(v, -281474976710667)
        else al_or(
            xav_a64_sclo_mark_p(v),
            lambda: (al_bool((xav_a64_xstr_base_len(v) > 0)) or al_bool((xav_a64_xstr_pay_rem(v) > 0)))
        )
    )

# Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
# payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
def xav_a64_xstr_step_add(op: str, ins: list[Any], sc: int) -> int:
    delta = (xav_i3(ins) if (al_eq(op, sym("add-i")) and al_truthy(fixnump(xav_i3(ins))) and (xav_i3(ins) >= 0)) else (al_wrap((4096 * xav_i3(ins))) if (al_eq(op, sym("add-i12")) and al_truthy(fixnump(xav_i3(ins))) and (xav_i3(ins) >= 1)) else -1))
    blen = xav_a64_xstr_base_len(sc)
    rem0 = xav_a64_xstr_pay_rem(sc)
    if (delta < 0):
        return 0
    elif ((blen > 0) and (delta >= 14)):
        rem = al_wrap((blen - al_wrap((delta - 14))))
        if (rem > 0):
            return al_wrap((-281474995000000 - rem))
        else:
            return 0
    elif (rem0 > 0):
        rem = al_wrap((rem0 - delta))
        if (rem > 0):
            return al_wrap((-281474995000000 - rem))
        else:
            return 0
    else:
        return 0

# True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
# using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
def xav_a64_ro_load_bounded_p(ins: list[Any], bc: int, ub0: int) -> bool:
    op = head(ins)
    ub = (ub0 & 2147483647)
    if (al_eq(op, sym("ldur-d")) or al_eq(op, sym("ldr-d"))):
        off = xav_i3(ins)
        blen = xav_a64_xstr_base_len(bc)
        rem = xav_a64_xstr_pay_rem(bc)
        return (
            (
                (al_bool(al_num_eq(off, 0)) and al_bool(al_num_eq(bc, -281474976710667))) or
                (
                    (al_bool((blen > 0)) and (al_bool((off >= 14)) and al_bool((al_wrap((off - 6)) <= blen)))) or
                    (al_bool((rem > 0)) and (al_bool((off >= 0)) and al_bool((al_wrap((off + 8)) <= rem))))
                )
            )
            if al_truthy(fixnump(off))
            else None
        )
    elif (al_eq(op, sym("ldr-rd")) or
        al_eq(op, sym("ldr-rb")) or
        al_eq(op, sym("ldr-rx")) or
        al_eq(op, sym("ldr-rw")) or
        al_eq(op, sym("ldr-rh"))):
        rem = xav_a64_xstr_pay_rem(bc)
        sh = xav_i4(ins)
        w = (lambda __xar_k: (8 if al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rx")) else (4 if al_equal(__xar_k, sym("ldr-rw")) else (2 if al_equal(__xar_k, sym("ldr-rh")) else 1))))(op)
        return (
            (
                (
                    (al_bool((al_wrap((al_wrap((ub - 1)) + w)) <= rem)) if al_num_eq(sh, 0) else (al_bool((al_wrap((ub * w)) <= rem)) if al_num_eq(sh, 1) else None))
                    if al_truthy(fixnump(sh))
                    else None
                )
                if (ub > 0)
                else None
            )
            if (rem > 0)
            else None
        )
    else:
        return None

# Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`.
def xav_a64_ro_load_ok_p(ins: list[Any], bc: int, ubnds: XaiIntIntMap, um: int) -> bool:
    if (bc >= -281474976710666):
        return None
    else:
        op = head(ins)
        ub = (
            (
                lambda di:
                    (
                        ubnds.get(di)
                        if (al_truthy(fixnump(di)) and (di >= 0) and (di < 31) and (not al_num_eq((um & xav_bit(di)), 0)))
                        else 0
                    )
            )(xav_i3(ins))
            if (al_eq(op, sym("ldr-rd")) or
                al_eq(op, sym("ldr-rb")) or
                al_eq(op, sym("ldr-rx")) or
                al_eq(op, sym("ldr-rw")) or
                al_eq(op, sym("ldr-rh")))
            else 0
        )
        return xav_a64_ro_load_bounded_p(ins, bc, ub)

# Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`.
def xav_a64_ro_sa_load_ok_p(ins: list[Any], sp_off) -> bool:
    if (sp_off is None):
        return None
    else:
        op = head(ins)
        b = xav_i2(ins)
        bc = (al_map_get_or(sp_off, al_wrap((300 + b)), 0) if al_truthy(fixnump(b)) else 0)
        if (bc >= -281474976710666):
            return None
        else:
            ub = (
                (
                    lambda di:
                        (al_map_get_or(sp_off, al_wrap((500 + di)), 0) if al_truthy(fixnump(di)) else 0)
                )(xav_i3(ins))
                if (al_eq(op, sym("ldr-rd")) or
                    al_eq(op, sym("ldr-rb")) or
                    al_eq(op, sym("ldr-rx")) or
                    al_eq(op, sym("ldr-rw")) or
                    al_eq(op, sym("ldr-rh")))
                else 0
            )
            return xav_a64_ro_load_bounded_p(ins, bc, ub)

# Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
# so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
def xav_a64_ubnd_alu_val(op: str, ins: list[Any], sub0: int) -> int:
    sub = (sub0 & 2147483647)
    hi = (sub0 & 2147483648)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("and-bm")):
        immr = xav_i3(ins)
        imms = xav_i4(ins)
        if (al_num_eq(immr, 0) and (imms >= 0) and (imms <= 30)):
            return al_wrap((1 << (al_wrap((imms + 1)) & 63)))
        elif ((immr > 0) and
            (immr < 64) and
            (imms >= 0) and
            (imms < immr) and
            (al_wrap((al_wrap((64 - immr)) + al_wrap((imms + 1)))) <= 31)):
            return al_wrap((al_wrap((al_wrap((al_wrap((1 << (al_wrap((imms + 1)) & 63))) - 1)) << (al_wrap((64 - immr)) & 63))) + 1))
        elif (sub > 0):
            return sub0
        else:
            return 0
    elif al_equal(__xar_case_k, sym("ubfm")):
        immr = xav_i3(ins)
        imms = xav_i4(ins)
        if (al_num_eq(imms, 63) and (immr >= 33)):
            return al_wrap((1 << (al_wrap((64 - immr)) & 63)))
        elif ((imms >= immr) and (al_wrap((imms - immr)) <= 30)):
            return al_wrap((1 << (al_wrap((al_wrap((imms - immr)) + 1)) & 63)))
        elif ((sub > 0) and al_num_eq(immr, al_wrap((imms + 1))) and (immr >= 34) and (immr <= 63)):
            sh = al_wrap((64 - immr))
            mx = al_wrap((sub - 1))
            if (mx <= (2147483646 >> (sh & 63))):
                return (2147483648 | al_wrap((al_wrap((mx << (sh & 63))) + 1)))
            else:
                return 0
        else:
            return 0
    elif al_equal(__xar_case_k, sym("sbfm")):
        immr = xav_i3(ins)
        imms = xav_i4(ins)
        if ((sub > 0) and al_num_eq(imms, 63) and (immr >= 1) and (immr <= 31)):
            return (hi | al_wrap(((al_wrap((sub - 1)) >> (immr & 63)) + 1)))
        else:
            return 0
    elif al_equal(__xar_case_k, sym("add-i")):
        k = xav_i3(ins)
        if ((sub > 0) and al_truthy(fixnump(k)) and (k >= 0) and (k <= al_wrap((2147483647 - sub)))):
            return (2147483648 | al_wrap((sub + k)))
        else:
            return 0
    else:
        return 0

# Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
# alignment bitmask stored under key `100` via bitwise `and`.
def xav_a64_hp_pre_merge(a: XaiIntIntMap, b: XaiIntIntMap) -> XaiIntIntMap:
    if al_eq(a, b):
        return a
    elif (al_num_eq(al_len(a), 0) or al_num_eq(al_len(b), 0)):
        return {}
    else:
        a8 = (al_map_get_or(a, 100, 0) & al_map_get_or(b, 100, 0))
        m0 = al_map_fold((lambda acc, k, v: (map_put(acc, k, v) if ((k < 31) and (k in b) and al_num_eq(v, b.get(k))) else acc)), {}, a)
        if al_num_eq(a8, 0):
            return m0
        else:
            return map_put(m0, 100, a8)

# Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
# non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
def xav_a64_hp_pre_step(ins: list[Any], hp_pre: XaiIntIntMap, consts: XaiIntIntMap, ubnds: XaiIntIntMap, um: int, wmask: int) -> XaiIntIntMap:
    if (not al_num_eq((wmask & (xav_bit(27) | xav_bit(26))), 0)):
        return {}
    else:
        op = head(ins)
        hp0 = (
            hp_pre
            if al_num_eq(al_len(hp_pre), 0)
            else al_map_fold((lambda acc, k, _v: (map_del(acc, k) if ((k < 31) and (not al_num_eq((wmask & xav_bit(k)), 0))) else acc)), hp_pre, hp_pre)
        )
        a8_in = al_map_get_or(hp_pre, 100, 0)
        a8_0 = (a8_in & (wmask ^ 2147483647))
        rd = (xav_i1(ins) if (pairp(tail(ins)) and al_truthy(fixnump(xav_i1(ins)))) else -1)
        a8_gen = (0 if ((rd < 0) or (rd >= 31)) else (xav_bit(rd) if (al_eq(op, sym("and-bm")) and al_equal(xav_i3(ins), 61) and al_equal(xav_i4(ins), 60)) else (xav_bit(rd) if (al_eq(op, sym("ubfm")) and
            al_truthy(fixnump(xav_i3(ins))) and
            al_truthy(fixnump(xav_i4(ins))) and
            (xav_i3(ins) >= 1) and
            (xav_i3(ins) <= 61) and
            (xav_i4(ins) >= 0) and
            (xav_i4(ins) < xav_i3(ins))) else (xav_bit(rd) if (al_eq(op, sym("mov-rr")) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) < 31) and
            (not al_num_eq((a8_in & xav_bit(xav_i2(ins))), 0))) else (xav_bit(rd) if ((al_eq(op, sym("add-i")) or al_eq(op, sym("sub-i"))) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) < 31) and
            (not al_num_eq((a8_in & xav_bit(xav_i2(ins))), 0)) and
            al_num_eq((xav_i3(ins) & 7), 0)) else (xav_bit(rd) if ((al_eq(op, sym("add-i12")) or al_eq(op, sym("sub-i12"))) and
            al_truthy(fixnump(xav_i2(ins))) and
            (xav_i2(ins) < 31) and
            (not al_num_eq((a8_in & xav_bit(xav_i2(ins))), 0))) else 0))))))
        a8_1 = (a8_0 | a8_gen)
        hp1 = (map_put(hp0, 100, a8_1) if (not al_num_eq(a8_1, 0)) else (map_del(hp0, 100) if (100 in hp0) else hp0))
        if ((rd < 0) or (rd >= 31)):
            return hp1
        elif ((al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and al_num_eq(xav_i2(ins), 27)):
            d = (al_wrap((xav_i3(ins) * 4096)) if al_eq(op, sym("add-i12")) else xav_i3(ins))
            if ((d > 0) and al_num_eq((d & 7), 0) and (d <= 1073741824)):
                return map_put(hp1, rd, d)
            else:
                return hp1
        elif ((al_eq(op, sym("add-i")) or al_eq(op, sym("add-i12"))) and
            (xav_i2(ins) < 31) and
            (xav_i2(ins) in hp_pre)):
            b = hp_pre.get(xav_i2(ins))
            d = (al_wrap((xav_i3(ins) * 4096)) if al_eq(op, sym("add-i12")) else xav_i3(ins))
            if ((b > 0) and
                al_num_eq((b & 7), 0) and
                (d > 0) and
                al_num_eq((d & 7), 0) and
                (al_wrap((b + d)) <= 1073741824)):
                return map_put(hp1, rd, al_wrap((b + d)))
            else:
                return hp1
        elif ((al_eq(op, sym("add-r")) or al_eq(op, sym("add-ext"))) and al_num_eq(xav_i2(ins), 27)):
            rm = xav_i3(ins)
            if (rm in consts):
                c = consts.get(rm)
                if ((c > 0) and (c <= 1073741824) and al_num_eq((c & 7), 0)):
                    return map_put(hp1, rd, c)
                else:
                    return hp1
            elif ((rm < 31) and
                (not al_num_eq((um & xav_bit(rm)), 0)) and
                (not al_num_eq((a8_in & xav_bit(rm)), 0)) and
                al_truthy((lambda u: (al_bool((u > 0)) and al_bool((u <= 1073741824))))((ubnds.get(rm) & 2147483647)))):
                return map_put(hp1, rd, -1)
            else:
                return hp1
        else:
            return hp1

# Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`).
def xav_a64_consts_inval_cset(consts: XaiIntIntMap, wmask: int) -> XaiIntIntMap:
    if (al_num_eq(wmask, 0) or (not (5030 in consts))):
        return consts
    else:
        c1 = al_map_fold((lambda m, k, v: (
            map_del(m, k)
            if ((k >= 5000) and
                (k < 5030) and
                (not al_num_eq((wmask & (xav_bit(al_wrap((k - 5000))) | xav_bit(((v >> 12) & 31)))), 0)))
            else m
        )), consts, consts)
        if al_truthy(al_map_fold((lambda a, k, _v: (a if al_truthy(a) else (al_bool((k >= 5000)) and al_bool((k < 5030))))), None, c1)):
            return c1
        else:
            return map_del(c1, 5030)

# Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`.
# local
def xav_a64_lmod_data_fns(items: list[Any], dmap: XaiStrIntMap, fmap: dict[Any, Any]) -> tuple[XaiStrIntMap, dict[Any, Any]]:
    if (items is None):
        return (dmap, fmap)
    else:
        it = head(items)
        h = (xav_air_id(head(it)) if pairp(it) else "")
        if (al_equal(h, "data") and (xav_list_len(it) >= 4)):
            dn = xav_air_id(nth(1, it))
            dk = xav_air_id(nth(2, it))
            p = nth(3, it)
            bl = (
                (al_len(p) if stringp(p) else (al_len(p) if vecp(p) else (xav_list_len(p) if pairp(p) else -1)))
                if (al_equal(dk, "string") or al_equal(dk, "bytes"))
                else -1
            )
            return xav_a64_lmod_data_fns(tail(items), (map_put(dmap, dn, bl) if (bl >= 0) else dmap), fmap)
        elif (al_equal(h, "func") and pairp(tail(it))):
            return xav_a64_lmod_data_fns(tail(items), dmap, map_put(fmap, xav_air_id(nth(1, it)), it))
        else:
            return xav_a64_lmod_data_fns(tail(items), dmap, fmap)

# Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "".
# local
def xav_a64_air_const_data_nm(ains) -> str:
    if (pairp(ains) and al_equal(xav_air_id(head(ains)), "=") and pairp(tail(tail(ains)))):
        rhs = nth(2, ains)
        if (pairp(rhs) and
            (al_equal(xav_air_id(head(rhs)), "h.const") or al_equal(xav_air_id(head(rhs)), "l.const")) and
            pairp(tail(rhs)) and
            pairp(nth(1, rhs)) and
            al_equal(xav_air_id(head(nth(1, rhs))), "data") and
            pairp(tail(nth(1, rhs)))):
            return xav_air_id(nth(1, nth(1, rhs)))
        else:
            return ""
    else:
        return ""

# Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`.
# local
def xav_a64_air_fn_bvecs(afn) -> list[Any]:
    b0 = (tail(tail(tail(tail(tail(afn))))) if (pairp(afn) and (xav_list_len(afn) >= 5)) else None)
    blks = (
        tail(b0)
        if (pairp(b0) and pairp(head(b0)) and al_equal(xav_air_id(head(head(b0))), "attrs"))
        else b0
    )
    return vec(*(reverse(
        xav_list_fold(
            (lambda acc, bf: (
                (
                    lambda i0:
                        (
                            lambda is_:
                                cons(vec(*is_), acc)
                        )((
                                tail(i0)
                                if (pairp(i0) and pairp(head(i0)) and al_equal(xav_air_id(head(head(i0))), "attrs"))
                                else i0
                            ))
                )(tail(tail(tail(bf))))
                if (pairp(bf) and al_equal(xav_air_id(head(bf)), "block") and (xav_list_len(bf) >= 3))
                else acc
            )),
            None,
            blks
        )
    )))

# Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil.
# local
def xav_a64_imap_find(entries: list[Any], idx: int) -> Any:
    if (entries is None):
        return None
    else:
        e = head(entries)
        if (pairp(e) and
            (xav_list_len(e) >= 5) and
            al_truthy(fixnump(nth(3, e))) and
            al_truthy(fixnump(nth(4, e))) and
            (nth(3, e) <= idx) and
            (idx < nth(4, e))):
            return cons(nth(0, e), nth(1, e))
        else:
            return xav_a64_imap_find(tail(entries), idx)

# Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
# exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
# local
def xav_a64_scan_xstr_fn(insts: list[Any], idx: int, entries: list[Any], bvecs: list[Any], dmap: XaiStrIntMap, xlens: XaiStrIntMap) -> XaiStrIntMap:
    if (insts is None):
        return xlens
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_eq(head(ins), sym("adr-lbl-add")) and
            al_equal(xav_i3(ins), 2) and
            stringp(xav_i2(ins)) and
            al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_"))):
            lbl = xav_i2(ins)
            loc = xav_a64_imap_find(entries, idx)
            bl = (
                (
                    lambda iv:
                        (
                            (
                                lambda dn:
                                    (-1 if al_equal(dn, "") else al_map_get_or(dmap, dn, -1))
                            )(xav_a64_air_const_data_nm(al_at(iv, tail(loc))))
                            if ((tail(loc) >= 0) and (tail(loc) < al_len(iv)))
                            else -1
                        )
                )(al_at(bvecs, head(loc)))
                if (pairp(loc) and
                    al_truthy(fixnump(head(loc))) and
                    al_truthy(fixnump(tail(loc))) and
                    (head(loc) >= 0) and
                    (head(loc) < al_len(bvecs)))
                else -1
            )
            nv = (-1 if (bl < 0) else ((bl if al_num_eq(xlens.get(lbl), bl) else -1) if (lbl in xlens) else bl))
            return xav_a64_scan_xstr_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, dmap, map_put(xlens, lbl, nv))
        else:
            return xav_a64_scan_xstr_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, dmap, xlens)

# True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`.
# local
def xav_a64_insts_has_xstr_p(insts: list[Any], fl: int) -> bool:
    if (not al_num_eq(fl, 0)):
        return True
    elif (insts is None):
        return None
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else None)
        f1 = (
            1
            if (al_eq(op, sym("adr-lbl-add")) and
                al_equal(xav_i3(ins), 2) and
                stringp(xav_i2(ins)) and
                al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xstr_")))
            else fl
        )
        return xav_a64_insts_has_xstr_p(tail(insts), f1)

# Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`.
# local
def xav_a64_xstr_lens_loop(fents: list[Any], ro_set: XaiStrSet, dmap: XaiStrIntMap, fmap: dict[Any, Any], xlens: XaiStrIntMap) -> XaiStrIntMap:
    if (fents is None):
        return xlens
    else:
        fe = head(fents)
        nm = (nth(0, fe) if (pairp(fe) and stringp(nth(0, fe))) else "")
        if (al_equal(nm, "") or
            (not al_num_eq(xav_list_len(fe), 7)) or
            (not pairp(nth(4, fe))) or
            (not al_truthy(xav_a64_insts_has_xstr_p(nth(4, fe), 0)))):
            return xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xlens)
        else:
            ev = nth(6, fe)
            sec = (
                xav_list_fold(
                    (lambda acc, x: (x if ((acc is None) and pairp(x) and al_equal(xav_air_id(head(x)), "csp-v1")) else acc)),
                    None,
                    tail(tail(ev))
                )
                if (pairp(ev) and pairp(tail(ev)) and pairp(tail(tail(ev))))
                else None
            )
            im = (nth(3, sec) if (pairp(sec) and (xav_list_len(sec) >= 4)) else None)
            fnf = (nth(1, im) if (pairp(im) and pairp(tail(im))) else None)
            afn = (
                al_map_get_or(fmap, xav_air_id(nth(1, fnf)), None)
                if (pairp(fnf) and al_equal(xav_air_id(head(fnf)), "fn") and pairp(tail(fnf)))
                else None
            )
            if (afn is None):
                return xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xlens)
            else:
                return xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xav_a64_scan_xstr_fn(nth(4, fe), 0, tail(tail(im)), xav_a64_air_fn_bvecs(afn), dmap, xlens))

# Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
# so literal exemptions fail closed without AIR data).
def xav_a64_build_xstr_lens(mir_fns: list[Any], lmod, ro_set: XaiStrSet) -> XaiStrIntMap:
    if ((lmod is None) or (not pairp(lmod)) or (not pairp(tail(lmod)))):
        return {}
    else:
        dmap, fmap = xav_a64_lmod_data_fns(tail(tail(lmod)), {}, {})
        if al_num_eq(al_len(dmap), 0):
            return {}
        else:
            return xav_a64_xstr_lens_loop(mir_fns, ro_set, dmap, fmap, {})

# True when every element of vector `v[i..n)` is a fixnum (`fixnump`).
# local
def xav_a64_fixvec_elems_ok_p(v: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif (not al_truthy(fixnump(al_at(v, i)))):
        return None
    else:
        return xav_a64_fixvec_elems_ok_p(v, al_wrap((i + 1)), n)

# Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`.
# local
def xav_a64_lmod_fixvecs(xs, fv: XaiStrSet, fmap: dict[Any, Any]) -> tuple[XaiStrSet, dict[Any, Any]]:
    if (not pairp(xs)):
        return (fv, fmap)
    else:
        it = head(xs)
        if pairp(it):
            tag = xav_air_id(head(it))
            if (al_equal(tag, "data") and
                (xav_list_len(it) >= 4) and
                al_equal(xav_air_id(nth(2, it)), "vec") and
                vecp(nth(3, it)) and
                al_truthy(xav_a64_fixvec_elems_ok_p(nth(3, it), 0, al_len(nth(3, it))))):
                return xav_a64_lmod_fixvecs(tail(xs), map_put(fv, xav_air_id(nth(1, it)), True), fmap)
            elif (al_equal(tag, "func") and (xav_list_len(it) >= 5)):
                return xav_a64_lmod_fixvecs(tail(xs), fv, map_put(fmap, xav_air_id(nth(1, it)), it))
            else:
                return xav_a64_lmod_fixvecs(tail(xs), fv, fmap)
        else:
            return xav_a64_lmod_fixvecs(tail(xs), fv, fmap)

# True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load.
# local
def xav_a64_insts_has_xq_p(insts: list[Any]) -> bool:
    if (insts is None):
        return None
    elif (pairp(head(insts)) and
        al_eq(head(head(insts)), sym("adr-ldr-x")) and
        stringp(xav_i2(head(insts))) and
        al_truthy(xav_amir_user_ns_p(xav_i2(head(insts)), "xq_"))):
        return True
    else:
        return xav_a64_insts_has_xq_p(tail(insts))

# Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
# (`-1` on any missing/non-fixvec use to fail closed).
# local
def xav_a64_scan_fxv_fn(insts: list[Any], idx: int, entries: list[Any], bvecs: list[Any], fv: XaiStrSet, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_eq(head(ins), sym("adr-ldr-x")) and
            stringp(xav_i2(ins)) and
            al_truthy(xav_amir_user_ns_p(xav_i2(ins), "xq_"))):
            lbl = xav_i2(ins)
            loc = xav_a64_imap_find(entries, idx)
            ok = (
                (
                    (
                        (
                            (
                                (
                                    lambda iv:
                                        (
                                            (
                                                (
                                                    lambda dn:
                                                        (al_bool((not al_equal(dn, ""))) and al_bool((dn in fv)))
                                                )(xav_a64_air_const_data_nm(al_at(iv, tail(loc))))
                                                if (tail(loc) < al_len(iv))
                                                else None
                                            )
                                            if (tail(loc) >= 0)
                                            else None
                                        )
                                )(al_at(bvecs, head(loc)))
                                if (head(loc) < al_len(bvecs))
                                else None
                            )
                            if (head(loc) >= 0)
                            else None
                        )
                        if al_truthy(fixnump(tail(loc)))
                        else None
                    )
                    if al_truthy(fixnump(head(loc)))
                    else None
                )
                if pairp(loc)
                else None
            )
            nv = (-1 if (not al_truthy(ok)) else ((256 if al_num_eq(acc.get(lbl), 256) else -1) if (lbl in acc) else 256))
            return xav_a64_scan_fxv_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, fv, map_put(acc, lbl, nv))
        else:
            return xav_a64_scan_fxv_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, fv, acc)

# Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`.
# local
def xav_a64_fxv_loop(fents: list[Any], fv: XaiStrSet, fmap: dict[Any, Any], acc: XaiStrIntMap) -> XaiStrIntMap:
    if (fents is None):
        return acc
    else:
        fe = head(fents)
        if ((not pairp(fe)) or
            (not al_num_eq(xav_list_len(fe), 7)) or
            (not pairp(nth(4, fe))) or
            (not al_truthy(xav_a64_insts_has_xq_p(nth(4, fe))))):
            return xav_a64_fxv_loop(tail(fents), fv, fmap, acc)
        else:
            ev = nth(6, fe)
            sec = (
                xav_list_fold(
                    (lambda a, x: (x if ((a is None) and pairp(x) and al_equal(xav_air_id(head(x)), "csp-v1")) else a)),
                    None,
                    tail(tail(ev))
                )
                if (pairp(ev) and pairp(tail(ev)) and pairp(tail(tail(ev))))
                else None
            )
            im = (nth(3, sec) if (pairp(sec) and (xav_list_len(sec) >= 4)) else None)
            fnf = (nth(1, im) if (pairp(im) and pairp(tail(im))) else None)
            afn = (
                al_map_get_or(fmap, xav_air_id(nth(1, fnf)), None)
                if (pairp(fnf) and al_equal(xav_air_id(head(fnf)), "fn") and pairp(tail(fnf)))
                else None
            )
            if (afn is None):
                return xav_a64_fxv_loop(tail(fents), fv, fmap, acc)
            else:
                return xav_a64_fxv_loop(tail(fents), fv, fmap, xav_a64_scan_fxv_fn(nth(4, fe), 0, tail(tail(im)), xav_a64_air_fn_bvecs(afn), fv, acc))

# Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`).
def xav_a64_gc_add_fixvecs(mir_fns: list[Any], lmod, lf: XaiStrIntMap) -> XaiStrIntMap:
    if ((lmod is None) or (not pairp(lmod)) or (not pairp(tail(lmod)))):
        return lf
    else:
        fv, fmap = xav_a64_lmod_fixvecs(tail(tail(lmod)), {}, {})
        if al_num_eq(al_len(fv), 0):
            return lf
        else:
            found = xav_a64_fxv_loop(mir_fns, fv, fmap, {})
            return al_map_fold((lambda m, k, v: (map_put(m, k, (al_map_get_or(m, k, 0) | 256)) if al_num_eq(v, 256) else m)), lf, found)

# Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
# bounds from pre-write `old-so` and writing into post-delete `new-so`.
def xav_a64_sa_step_ro_ubnd(op: str, ins: list[Any], imap: list[Any], i: int, old_so, new_so):
    d = (xav_i1(ins) if (pairp(tail(ins)) and al_truthy(fixnump(xav_i1(ins)))) else -1)
    if ((d < 0) or (d >= 30)):
        return new_so
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("movz")):
            if al_equal(xav_i3(ins), 0):
                return map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), al_wrap((xav_i2(ins) + 1)))
            else:
                return new_so
        elif al_equal(__xar_case_k, sym("mov-rr")):
            sr = xav_i2(ins)
            if ((not (old_so is None)) and
                al_truthy(fixnump(sr)) and
                (sr >= 0) and
                (sr < 30) and
                (al_wrap((500 + sr)) in old_so)):
                return map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), old_so.get(al_wrap((500 + sr))))
            else:
                return new_so
        elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("add-i")):
            sr = xav_i2(ins)
            sub = (
                al_map_get_or(old_so, al_wrap((500 + sr)), 0)
                if ((not (old_so is None)) and al_truthy(fixnump(sr)) and (sr >= 0) and (sr < 30))
                else 0
            )
            ub = xav_a64_ubnd_alu_val(op, ins, sub)
            if (ub > 0):
                return map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), ub)
            else:
                return new_so
        elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-rb")):
            return map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), 256)
        elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-rh")):
            return map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), 65536)
        elif al_equal(__xar_case_k, sym("cset")):
            s1 = map_put(({} if (new_so is None) else new_so), al_wrap((500 + d)), 2)
            cc = xav_i2(ins)
            if ((al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")) and (i > 0)):
                p1 = al_at(imap, al_wrap((i - 1)))
                if (al_eq(head(p1), sym("cmp-i")) and
                    al_truthy(fixnump(xav_i1(p1))) and
                    (xav_i1(p1) >= 0) and
                    (xav_i1(p1) < 30) and
                    (not al_num_eq(xav_i1(p1), d)) and
                    al_truthy(fixnump(xav_i2(p1))) and
                    (xav_i2(p1) >= 1) and
                    (xav_i2(p1) < 4096)):
                    return map_put(map_put(s1, al_wrap((5000 + d)), (al_wrap((xav_i1(p1) << 12)) | xav_i2(p1))), 5030, 1)
                else:
                    return s1
            else:
                return s1
        else:
            return new_so

# Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
# already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
def xav_a64_sa_refine_ro_ubnd(sv: list[Any], imap: list[Any], s: int, i0: int, taken: bool) -> list[Any]:
    ins0 = al_at(imap, i0)
    op0 = head(ins0)
    so = al_at(sv, 15)
    if (al_eq(op0, sym("cbz")) and
        (not al_truthy(taken)) and
        (not (so is None)) and
        (al_wrap((5000 + xav_i1(ins0))) in so)):
        pv = so.get(al_wrap((5000 + xav_i1(ins0))))
        sr = ((pv >> 12) & 31)
        k = (pv & 4095)
        ov = al_map_get_or(so, al_wrap((500 + sr)), 0)
        if ((ov > 0) and ((ov & 2147483647) <= k)):
            return sv
        else:
            return map_put(sv, 15, map_put(so, al_wrap((500 + sr)), k))
    elif (al_eq(op0, sym("bcond")) and (i0 >= al_wrap((s + 1)))):
        p1 = al_at(imap, al_wrap((i0 - 1)))
        cc = xav_i1(ins0)
        if (al_eq(head(p1), sym("cmp-i")) and
            al_truthy(fixnump(xav_i1(p1))) and
            (xav_i1(p1) >= 0) and
            (xav_i1(p1) < 30) and
            al_truthy(fixnump(xav_i2(p1)))):
            r = xav_i1(p1)
            k = xav_i2(p1)
            nb = (k if ((not al_truthy(taken)) and
                (al_equal(cc, "cs") or al_equal(cc, "hs") or al_equal(cc, "ae")) and
                (k >= 1)) else (al_wrap((k + 1)) if ((not al_truthy(taken)) and (al_equal(cc, "hi") or al_equal(cc, "a")) and (k >= 0)) else (k if (al_truthy(taken) and
                (al_equal(cc, "cc") or al_equal(cc, "lo") or al_equal(cc, "b")) and
                (k >= 1)) else (al_wrap((k + 1)) if (al_truthy(taken) and (al_equal(cc, "ls") or al_equal(cc, "be")) and (k >= 0)) else 0))))
            if (nb <= 0):
                return sv
            else:
                ov = (0 if (so is None) else al_map_get_or(so, al_wrap((500 + r)), 0))
                so1 = (
                    so
                    if ((ov > 0) and ((ov & 2147483647) <= nb))
                    else map_put(({} if (so is None) else so), al_wrap((500 + r)), nb)
                )
                so2 = (
                    (
                        lambda p2:
                            (
                                (
                                    lambda sr:
                                        (
                                            lambda c:
                                                (
                                                    lambda sub:
                                                        (
                                                            lambda nb2:
                                                                (map_put(so1, al_wrap((500 + sr)), nb2) if ((sub > 0) and (nb2 < sub)) else so1)
                                                        )(al_wrap((nb - c)))
                                                )((0 if (so is None) else (al_map_get_or(so, al_wrap((500 + sr)), 0) & 2147483647)))
                                        )(xav_i3(p2))
                                )(xav_i2(p2))
                                if (al_eq(head(p2), sym("add-i")) and
                                    al_equal(xav_i1(p2), r) and
                                    al_truthy(fixnump(xav_i2(p2))) and
                                    (xav_i2(p2) >= 0) and
                                    (xav_i2(p2) < 30) and
                                    (not al_num_eq(xav_i2(p2), r)) and
                                    al_truthy(fixnump(xav_i3(p2))) and
                                    (xav_i3(p2) >= 1) and
                                    (xav_i3(p2) < nb))
                                else so1
                            )
                    )(al_at(imap, al_wrap((i0 - 2))))
                    if (i0 >= al_wrap((s + 2)))
                    else so1
                )
                if al_eq(so2, so):
                    return sv
                else:
                    return map_put(sv, 15, so2)
        else:
            return sv
    else:
        return sv

# Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
# overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
def xav_a64_sa_spoff_store(op: str, ins: list[Any], sp_rel: int, sp_off, spm: int, tcm: int, p0: int, p1: int, p2: int, p3: int, p4: int, p5: int):
    so1a = (
        None
        if (sp_off is None)
        else (
            lambda is_st, b, lo, hi:
                (sp_off if (not al_truthy(is_st)) else (xav_a64_spoff_inval_slot(sp_off, lo, hi, None) if al_num_eq(b, 29) else (xav_a64_spoff_inval_slot(sp_off, al_wrap((sp_rel + lo)), al_wrap((sp_rel + hi)), None) if (al_num_eq(b, 31) and (sp_rel <= 0)) else ((
                    lambda xo:
                        xav_a64_spoff_inval_slot(sp_off, al_wrap((xo + lo)), al_wrap((xo + hi)), None)
                )(sp_off.get(b)) if ((b >= 0) and (b < 30) and (b in sp_off)) else (xav_a64_spoff_inval_slot(sp_off, 0, 0, True) if (al_num_eq(b, 31) or ((b >= 0) and (b < 30) and (not al_num_eq((spm & xav_bit(b)), 0)))) else sp_off)))))
        )(*(xav_a64_store_span(ins)))
    )
    so1b = (map_put(({} if (so1a is None) else so1a), 380, xav_i3(ins)) if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
        al_equal(xav_i2(ins), 29) and
        (xav_i3(ins) < 0) and
        al_truthy(fixnump(xav_i1(ins))) and
        al_truthy(xav_a64_tcm_nt5_p(tcm, xav_i1(ins))) and
        (not al_num_eq((xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5) & 1024), 0))) else (xav_a64_sa_generic_spoff(op, ins, so1a, tcm, p0, p1, p2, p3, p4, p5) if (al_eq(op, sym("stp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (xav_i4(ins) < 0)) else (map_del(so1a, 380) if ((not (so1a is None)) and
        (380 in so1a) and
        al_truthy((
            lambda is_st, b, lo, hi:
                (
                    (
                        al_bool(al_num_eq(b, 29)) and
                        (al_bool((lo < al_wrap((so1a.get(380) + 8)))) and al_bool((hi > so1a.get(380))))
                    )
                    if al_truthy(is_st)
                    else None
                )
        )(*(xav_a64_store_span(ins))))) else so1a)))
    if ((al_eq(op, sym("stur-x")) or al_eq(op, sym("str-x"))) and
        al_equal(xav_i2(ins), 29) and
        (xav_i3(ins) < 0) and
        (xav_i3(ins) >= -1000) and
        al_truthy(fixnump(xav_i1(ins))) and
        (not (sp_off is None))):
        k = al_wrap((4000 + xav_i3(ins)))
        v = al_map_get_or(sp_off, al_wrap((300 + xav_i1(ins))), 0)
        if al_truthy(xav_a64_ro_mark_p(v)):
            return map_put(map_put(({} if (so1b is None) else so1b), k, v), 4000, 1)
        elif ((not (so1b is None)) and (k in so1b)):
            return map_del(so1b, k)
        else:
            return so1b
    elif (al_eq(op, sym("stp-off")) and
        al_equal(xav_i3(ins), 29) and
        al_truthy(fixnump(xav_i4(ins))) and
        (xav_i4(ins) < 0) and
        (xav_i4(ins) >= -125) and
        (not (sp_off is None))):
        o1 = al_wrap((8 * xav_i4(ins)))
        o2 = al_wrap((o1 + 8))
        k1 = al_wrap((4000 + o1))
        k2 = al_wrap((4000 + o2))
        r1 = xav_i1(ins)
        r2 = xav_i2(ins)
        v1 = (al_map_get_or(sp_off, al_wrap((300 + r1)), 0) if al_truthy(fixnump(r1)) else 0)
        v2 = (al_map_get_or(sp_off, al_wrap((300 + r2)), 0) if al_truthy(fixnump(r2)) else 0)
        s1 = (map_put(map_put(({} if (so1b is None) else so1b), k1, v1), 4000, 1) if al_truthy(xav_a64_ro_mark_p(v1)) else (map_del(so1b, k1) if ((not (so1b is None)) and (k1 in so1b)) else so1b))
        if al_truthy(xav_a64_ro_mark_p(v2)):
            return map_put(map_put(({} if (s1 is None) else s1), k2, v2), 4000, 1)
        elif ((not (s1 is None)) and (k2 in s1)):
            return map_del(s1, k2)
        else:
            return s1
    else:
        return so1b

# Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`.
# local
def xav_a64_sa_bfs_enq(ns: list[Any], cfgm: dict[Any, Any], qb: list[Any], seen: XaiStrSet) -> tuple[list[Any], XaiStrSet]:
    if (ns is None):
        return (qb, seen)
    else:
        c = head(ns)
        if ((not stringp(c)) or (c in seen) or (not (c in cfgm))):
            return xav_a64_sa_bfs_enq(tail(ns), cfgm, qb, seen)
        else:
            return xav_a64_sa_bfs_enq(tail(ns), cfgm, cons(c, qb), map_put(seen, c, True))

# Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
# propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
# local
def xav_a64_sa_cangen_bfs(qf: list[Any], qb: list[Any], callers: dict[Any, Any], cfgm: dict[Any, Any], ataken: dict[Any, Any], icall_ls: list[Any], ic_done: bool, seen: XaiStrSet) -> XaiStrSet:
    if ((qf is None) and (qb is None)):
        return seen
    elif (qf is None):
        return xav_a64_sa_cangen_bfs(reverse(qb), None, callers, cfgm, ataken, icall_ls, ic_done, seen)
    else:
        u = head(qf)
        trig = (
            al_bool((not al_truthy(ic_done))) and
            (al_bool(al_num_eq(al_len(ataken), 0)) or al_bool((u in ataken)))
        )
        qb1, s1 = xav_a64_sa_bfs_enq(al_map_get_or(callers, u, None), cfgm, qb, seen)
        qb2, s2 = (
    xav_a64_sa_bfs_enq(icall_ls, cfgm, qb1, s1)
    if (al_truthy(trig) and pairp(icall_ls))
    else (qb1, s1)
)
        return xav_a64_sa_cangen_bfs(tail(qf), qb2, callers, cfgm, ataken, icall_ls, (ic_done if al_truthy(ic_done) else trig), s2)

# Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
# including all `ataken` closures when an indirect call site is reachable.
# local
def xav_a64_sa_need_bfs(qf: list[Any], qb: list[Any], cfgm: dict[Any, Any], icalls: XaiStrSet, at_ls: list[Any], at_done: bool, seen: XaiStrSet) -> XaiStrSet:
    if ((qf is None) and (qb is None)):
        return seen
    elif (qf is None):
        return xav_a64_sa_need_bfs(reverse(qb), None, cfgm, icalls, at_ls, at_done, seen)
    else:
        u = head(qf)
        cfg = al_map_get_or(cfgm, u, None)
        trig = (al_bool((not al_truthy(at_done))) and al_bool((u in icalls)))
        qb1, s1 = (xav_a64_sa_bfs_enq(nth(6, cfg), cfgm, qb, seen) if pairp(cfg) else (qb, seen))
        qb2, s2 = (xav_a64_sa_bfs_enq(at_ls, cfgm, qb1, s1) if (al_truthy(trig) and pairp(at_ls)) else (qb1, s1))
        return xav_a64_sa_need_bfs(tail(qf), qb2, cfgm, icalls, at_ls, (at_done if al_truthy(at_done) else trig), s2)

# Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
# returning `(values pruned-order need-set)`.
def xav_a64_sa_prune_order(order: list[Any], adr_fns: list[Any], callers: dict[Any, Any], cfgm: dict[Any, Any], icalls: XaiStrSet, icall_ls: list[Any], ataken: dict[Any, Any], ext_clo: bool) -> tuple[list[Any], XaiStrSet]:
    seeds0 = (append(icall_ls, adr_fns) if al_truthy(ext_clo) else adr_fns)
    cg0 = xav_list_fold((lambda m, nm: map_put(m, nm, True)), {}, seeds0)
    cangen = xav_a64_sa_cangen_bfs(map_keys(cg0), None, callers, cfgm, ataken, icall_ls, ext_clo, cg0)
    need = xav_a64_sa_need_bfs(map_keys(cangen), None, cfgm, icalls, map_keys(ataken), None, cangen)
    return (reverse(xav_list_fold((lambda acc, nm: (cons(nm, acc) if (nm in need) else acc)), None, order)), need)

# Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
# or `-281474976710657` if absent.
def xav_a64_sa_imm_before(imap: list[Any], s: int, cmp_i: int, rc: int) -> int:
    if (cmp_i <= s):
        return -281474976710657
    else:
        p1 = al_at(imap, al_wrap((cmp_i - 1)))
        if (al_eq(head(p1), sym("movz")) and al_equal(xav_i1(p1), rc) and (xav_i3(p1) <= 2)):
            return al_wrap((xav_i2(p1) << (al_wrap((xav_i3(p1) * 16)) & 63)))
        elif (al_eq(head(p1), sym("movk")) and
            al_equal(xav_i1(p1), rc) and
            (xav_i3(p1) <= 2) and
            (cmp_i >= al_wrap((s + 2)))):
            p2 = al_at(imap, al_wrap((cmp_i - 2)))
            if (al_eq(head(p2), sym("movz")) and al_equal(xav_i1(p2), rc) and (xav_i3(p2) <= 2)):
                lo = al_wrap((xav_i2(p2) << (al_wrap((xav_i3(p2) * 16)) & 63)))
                hw = xav_i3(p1)
                return ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(p1) << (al_wrap((hw * 16)) & 63))))
            else:
                return -281474976710657
        else:
            return -281474976710657

# Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`.
def xav_a64_sa_sum_used8(sv: list[Any]) -> int:
    g0 = al_at(sv, 1)
    g1 = al_at(sv, 2)
    f0 = al_at(sv, 3)
    f1 = al_at(sv, 4)
    m = al_at(sv, 5)
    u = ((m & 255) | (((m >> 10) & 255) | ((m >> 20) & 255)))
    u1 = (u | ((g0 & 255) | (((g0 >> 10) & 255) | (((g0 >> 20) & 255) | ((g0 >> 30) & 255)))))
    u2 = (u1 | ((g1 & 255) | (((g1 >> 10) & 255) | (((g1 >> 20) & 255) | ((g1 >> 30) & 255)))))
    u3 = (u2 | ((f0 & 255) | (((f0 >> 10) & 255) | (((f0 >> 20) & 255) | ((f0 >> 30) & 255)))))
    return (u3 | ((f1 & 255) | (((f1 >> 10) & 255) | (((f1 >> 20) & 255) | ((f1 >> 30) & 255)))))

# Exact equality of two 8-element function summaries.
def xav_a64_sa_sum_eq_p(a: list[Any], b: list[Any]) -> bool:
    return (
        al_bool(al_num_eq(al_at(a, 0), al_at(b, 0))) and
        (
            al_bool(al_num_eq(al_at(a, 1), al_at(b, 1))) and
            (
                al_bool(al_num_eq(al_at(a, 2), al_at(b, 2))) and
                (
                    al_bool(al_num_eq(al_at(a, 3), al_at(b, 3))) and
                    (
                        al_bool(al_num_eq(al_at(a, 4), al_at(b, 4))) and
                        (
                            al_bool(al_num_eq(al_at(a, 5), al_at(b, 5))) and
                            (al_bool(al_num_eq(al_at(a, 6), al_at(b, 6))) and al_bool(al_num_eq(al_at(a, 7), al_at(b, 7))))
                        )
                    )
                )
            )
        )
    )

# True when an 8-element function summary is completely empty (all provenance & TC-read words zero).
def xav_a64_sa_sum_zero_p(s: list[Any]) -> bool:
    return (
        al_bool(al_num_eq(al_at(s, 0), 0)) and
        (
            al_bool(al_num_eq(al_at(s, 1), 0)) and
            (
                al_bool(al_num_eq(al_at(s, 2), 0)) and
                (
                    al_bool(al_num_eq(al_at(s, 3), 0)) and
                    (
                        al_bool(al_num_eq(al_at(s, 4), 0)) and
                        (al_bool(al_num_eq(al_at(s, 5), 0)) and al_bool(al_num_eq(al_at(s, 7), 0)))
                    )
                )
            )
        )
    )

# Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`.
# local
def xav_a64_sa_fp_enq(cs: list[Any], qb: list[Any], fpfns: XaiStrSet) -> tuple[list[Any], XaiStrSet]:
    if (cs is None):
        return (qb, fpfns)
    else:
        c = head(cs)
        if (c in fpfns):
            return xav_a64_sa_fp_enq(tail(cs), qb, fpfns)
        else:
            return xav_a64_sa_fp_enq(tail(cs), cons(c, qb), map_put(fpfns, c, True))

# Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP.
def xav_a64_sa_fp_bfs(qf: list[Any], qb: list[Any], callers: dict[Any, Any], fpfns: XaiStrSet) -> XaiStrSet:
    if ((qf is None) and (qb is None)):
        return fpfns
    elif (qf is None):
        return xav_a64_sa_fp_bfs(reverse(qb), None, callers, fpfns)
    else:
        qb1, fp1 = xav_a64_sa_fp_enq(al_map_get_or(callers, head(qf), None), qb, fpfns)
        return xav_a64_sa_fp_bfs(tail(qf), qb1, callers, fp1)

# Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`.
def xav_a64_sa_wl_enq(ns: list[Any], cfgm: dict[Any, Any], qb: list[Any], inq: XaiStrSet) -> tuple[list[Any], XaiStrSet]:
    if (ns is None):
        return (qb, inq)
    else:
        c = head(ns)
        if ((c in inq) or (not (c in cfgm))):
            return xav_a64_sa_wl_enq(tail(ns), cfgm, qb, inq)
        else:
            return xav_a64_sa_wl_enq(tail(ns), cfgm, cons(c, qb), map_put(inq, c, True))

# True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`.
def xav_a64_mv_flags_active_p(op, ins: list[Any], f0b: int, is_call: bool, ctx: list[Any]) -> bool:
    return (
        True
        if (not al_num_eq((f0b & 65536), 0))
        else al_or(
            (
                (
                    is_call
                    if al_truthy(is_call)
                    else ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and al_equal(xav_i2(ins), 28))
                )
                if al_truthy(al_at(ctx, 7))
                else None
            ),
            lambda: (
                (
                    is_call
                    if al_truthy(is_call)
                    else (
                        al_eq(op, sym("ldp-post")) or
                        (
                            ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and al_equal(xav_i2(ins), 28)) or
                            (
                                (
                                    (al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))) and
                                    (al_equal(xav_i2(ins), 29) and al_equal(xav_i3(ins), 0))
                                ) or
                                al_bool((((f0b >> 10) & 31) < 30))
                            )
                        )
                    )
                )
                if al_truthy(al_at(ctx, 8))
                else None
            )
        )
    )

# True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold).
def xav_a64_word_bit_overlap_p(m: XaiIntIntMap, lo: int, hi: int, bit: int) -> bool:
    return (
        al_map_fold((lambda acc, k, v: (
            acc
            if al_truthy(acc)
            else (
                al_bool((k < hi)) and
                (al_bool((al_wrap((k + 8)) > lo)) and al_bool((not al_num_eq((v & bit), 0))))
            )
        )), None, m)
        if (al_len(m) > 0)
        else None
    )

# Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op.
def xav_a64_load_width(op) -> int:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rd")):
        return 8
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rs")):
        return 4
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")):
        return 2
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return 1
    elif al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-d-off")):
        return 16
    elif al_equal(__xar_case_k, sym("ldp-q-off")):
        return 32
    else:
        return 0

# Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`).
def xav_a64_load_off(ins: list[Any]) -> int:
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-d-off")):
        return al_wrap((8 * xav_i4(ins)))
    elif al_equal(__xar_case_k, sym("ldp-q-off")):
        return al_wrap((16 * xav_i4(ins)))
    elif al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")):
        return 0
    else:
        return xav_i3(ins)

# Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
# handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
def xav_a64_code_lbl_mark() -> int:
    return -1152921504606846975

# True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
# provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
def xav_a64_crec_field_ok_p(rt: int, f: int, st: list[Any]) -> bool:
    if al_num_eq(f, 0):
        return (al_bool((rt < 31)) and al_bool((not al_num_eq((al_at(st, 17) & xav_bit(rt)), 0))))
    elif al_num_eq(f, 8):
        return al_bool(al_num_eq(rt, 29))
    elif al_num_eq(f, 16):
        return al_bool((rt in al_at(st, 15)))
    elif al_num_eq(f, 24):
        return (
            al_bool((rt in al_at(st, 13))) and
            al_bool(al_num_eq((al_at(st, 13)).get(rt), xav_a64_code_lbl_mark()))
        )
    else:
        return None

# True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
# or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
def xav_a64_crec_store_ok_p(ins: list[Any], f: int, st: list[Any]) -> bool:
    if al_eq(head(ins), sym("str-x")):
        return xav_a64_crec_field_ok_p(xav_i1(ins), f, st)
    elif al_eq(head(ins), sym("stp-off")):
        return al_or(
            (
                (
                    xav_a64_crec_field_ok_p(xav_i2(ins), 8, st)
                    if al_truthy(xav_a64_crec_field_ok_p(xav_i1(ins), 0, st))
                    else None
                )
                if al_num_eq(f, 0)
                else None
            ),
            lambda: (
                (
                    xav_a64_crec_field_ok_p(xav_i2(ins), 24, st)
                    if al_truthy(xav_a64_crec_field_ok_p(xav_i1(ins), 16, st))
                    else None
                )
                if al_num_eq(f, 16)
                else None
            )
        )
    else:
        return None

# True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
# installs the TC initial catch frame (x28 + 8704).
def xav_a64_catch_top_src_ok_p(ins: list[Any], st: list[Any]) -> bool:
    rt = xav_i1(ins)
    return (
        al_eq(head(ins), sym("str-x")) and
        (
            al_bool((rt < 31)) and
            (
                al_bool((not al_num_eq(((al_at(st, 17) | al_at(st, 19)) & xav_bit(rt)), 0))) or
                (al_bool((rt in al_at(st, 14))) and al_bool(al_num_eq((al_at(st, 14)).get(rt), 8704)))
            )
        )
    )

# True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
# frame), as opposed to restoring a previous catch top.
def xav_a64_crec_install_src_p(rt: int, st: list[Any]) -> bool:
    return (
        al_bool((rt < 31)) and
        (
            al_bool((not al_num_eq((al_at(st, 19) & xav_bit(rt)), 0))) or
            (al_bool((rt in al_at(st, 14))) and al_bool(al_num_eq((al_at(st, 14)).get(rt), 8704)))
        )
    )

