# [Alien pure view (python) | 230 fns, 0 structs | 4 effectful]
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

# Register accessor (an absent register is fail-closed top).
def xcb_reg(st, r: int):
    v = (al_at(st, 0)).get(r)
    if (v is None):
        return xct_top()
    else:
        return v

# Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15).
def xcb_yh_key(x: int) -> str:
    return ("yh" + str(x))

# Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent.
def xcb_yh(st, x: int):
    v = (al_at(st, 0)).get(xcb_yh_key(x))
    if (v is None):
        return xct_top()
    else:
        return v

# Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x].
def xcb_ymm(st, x: int):
    return xct_join(xcb_reg(st, al_wrap((16 + x))), xcb_yh(st, x))

# Write the upper 128-bit lane of x86-64 ymm register x (0..15).
def xcb_set_yh(st, x: int, av):
    return [map_put(al_at(st, 0), xcb_yh_key(x), av), al_at(st, 1), al_at(st, 2), al_at(st, 3)]

# Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15).
def xcb_set_ymm(st, x: int, lo, hi):
    return xcb_set_yh(xcb_set(st, al_wrap((16 + x)), lo), x, hi)

# Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper).
def xcb_vzeroupper(st, r: int):
    if (r >= 16):
        return st
    else:
        return xcb_vzeroupper(xcb_set_yh(st, r, xct_const(0)), al_wrap((r + 1)))

# True when lbl is the table label of an audited jump-table entry belonging to the current function.
def xcb_fn_has_jtbl_p(c: XaiCfgMap, lbl) -> bool:
    return (
        xav_list_any_p((lambda jt: (pairp(jt) and al_equal(head(jt), lbl))), c.get("jtbls"))
        if stringp(lbl)
        else None
    )

# Number of target slots in the function's jump table tlbl (0 when absent or empty).
def xcb_jtbl_span(c: XaiCfgMap, tlbl: str) -> int:
    return xav_list_fold(
        (lambda acc, jt: (al_wrap((acc + xav_list_len(tail(jt)))) if (pairp(jt) and al_equal(head(jt), tlbl)) else acc)),
        0,
        c.get("jtbls")
    )

# Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil.
def xcb_jtbl_load_lbl(c: XaiCfgMap, st, b: int, ix: int):
    tl = xcb_jtb_of(st, b)
    span = (0 if (tl is None) else xcb_jtbl_span(c, tl))
    bv = xcb_reg(st, b)
    ixv = xcb_reg(st, ix)
    uub = xct_uub_of(ixv)
    if ((not (tl is None)) and
        (span > 0) and
        (not al_truthy(xct_s(bv))) and
        (not al_truthy(xct_s(ixv))) and
        al_truthy(xct_scalar_p(ixv)) and
        (not (uub is None)) and
        (uub <= span)):
        return tl
    else:
        return None

# Record in block-local loc that register r's current VN holds the base address of jump table lbl.
def xcb_mark_jtb(st, r: int, lbl: str):
    vn = xcb_vn(st, r)
    if (vn is None):
        return st
    else:
        return [al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), ("jtb:" + vn), lbl)]

# Record in block-local loc that register r's current VN holds a target loaded from jump table lbl.
def xcb_mark_jtt(st, r: int, lbl: str):
    vn = xcb_vn(st, r)
    if (vn is None):
        return st
    else:
        return [al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), ("jtt:" + vn), lbl)]

# Jump-table label whose base address register r's current VN holds, or nil.
def xcb_jtb_of(st, r: int):
    vn = xcb_vn(st, r)
    if (vn is None):
        return None
    else:
        return (al_at(st, 3)).get(("jtb:" + vn))

# Jump-table label whose loaded target register r's current VN holds, or nil.
def xcb_jtt_of(st, r: int):
    vn = xcb_vn(st, r)
    if (vn is None):
        return None
    else:
        return (al_at(st, 3)).get(("jtt:" + vn))

# Write register r, dropping its block-local identity.
def xcb_set(st, r: int, av):
    return [map_put(al_at(st, 0), r, av), al_at(st, 1), al_at(st, 2), map_del(al_at(st, 3), r)]

# Write register r with a known dynamic value number vn (nil = unknown).
def xcb_set_vn(st, r: int, av, vn):
    st2 = xcb_set(st, r, av)
    if (vn is None):
        return st2
    else:
        return [al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_put(al_at(st2, 3), r, vn)]

# Dynamic value number of register r in the current block, or nil.
def xcb_vn(st, r: int):
    return (al_at(st, 3)).get(r)

# Record that value number vn is (shl orig 3) in the current block.
def xcb_set_sh3(st, vn, orig):
    if ((vn is None) or (orig is None)):
        return st
    else:
        return [al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), ("h" + str(vn)), orig)]

# Flags accessor: (vec s src).
def xcb_flags(st):
    return al_at(st, 1)

# Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares).
def xcb_set_flags(st, s, src):
    return [al_at(st, 0), [s, src, None], al_at(st, 2), al_at(st, 3)]

# Replace the flags, recording compare operand facts x.
def xcb_set_flags_x(st, s, src, x):
    return [al_at(st, 0), [s, src, x], al_at(st, 2), al_at(st, 3)]

# Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`).
def xcb_set_flags_xk(st, s, src, x, k):
    return [al_at(st, 0), [s, src, x, k], al_at(st, 2), al_at(st, 3)]

# Known right operand value recorded by the last compare, or nil.
def xcb_flags_k(fl):
    if (al_len(fl) > 3):
        return al_at(fl, 3)
    else:
        return None

# Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil.
def xcb_small_k(b):
    if ((not al_truthy(xct_s(b))) and (xct_rs(b) is None) and (xct_so(b) is None)):
        if al_truthy(xct_known_p(b)):
            return xct_ko(b)
        elif (al_truthy(xct_nn(b)) and numberp(xct_max_of(b)) and (xct_max_of(b) <= 65535)):
            return xct_max_of(b)
        elif al_truthy(xct_hz(b)):
            return 65535
        else:
            return None
    else:
        return None

# Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
# every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
# when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
# public pure scalar register or active slot holding orig lies in [0, 2^16) too.
def xcb_ub_refine(st, sp, fl, holds: bool):
    x = al_at(fl, 2)
    if ((not al_truthy(holds)) or
        al_truthy(al_at(fl, 0)) or
        (not pairp(x)) or
        (xcb_flags_k(fl) is None)):
        return st
    else:
        st1 = xcb_vn_map(st, sp, head(x), (lambda v: (
            map_put(map_put(xct_with_nn(v), 3, True), 4, True)
            if (al_truthy(xct_nn(v)) and (not al_truthy(xct_s(v))))
            else v
        )))
        orig = (al_at(st1, 3)).get(("h" + str(head(x))))
        if (orig is None):
            return st1
        else:
            return xcb_vn_map(st1, sp, orig, (lambda v: (
                map_put(map_put(xct_with_nn(v), 3, True), 4, True)
                if (al_truthy(xct_nn(v)) and al_truthy(xct_fx(v)) and (not al_truthy(xct_s(v))))
                else v
            )))

# Current rsp offset relative to the entry rsp, or nil when untracked.
def xcb_sp(st):
    return xct_so(xcb_reg(st, 4))

# Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil.
def xcb_cur_sp(c: XaiCfgMap, st):
    return xct_so(xcb_reg(st, al_map_get_or(c, "spreg", 4)))

# True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0).
def xcb_active_slot_p(sp, off) -> bool:
    return (
        (
            (al_bool((off >= sp)) and (al_bool((off < 0)) and al_bool(al_num_eq((off & 7), 0))))
            if al_truthy(fixnump(off))
            else None
        )
        if al_truthy(fixnump(sp))
        else None
    )

# Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top).
def xcb_slot(st, sp, off: int):
    v = (al_at(st, 2)).get(off)
    if ((v is None) or (not al_truthy(xcb_active_slot_p(sp, off)))):
        return xct_top()
    else:
        return v

# Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
# active private frame [sp, 0) drop the slot instead of recording stale memory.
def xcb_set_slot(st, sp, off: int, av):
    s = (
        map_put(al_at(st, 2), off, av)
        if al_truthy(xcb_active_slot_p(sp, off))
        else map_del(al_at(st, 2), off)
    )
    return [al_at(st, 0), al_at(st, 1), s, map_del(al_at(st, 3), ("sv" + str(off)))]

# Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar.
def xcb_set_slot_vn(st, sp, off: int, av, vn):
    st2 = xcb_set_slot(st, sp, off, av)
    if (al_truthy(xcb_active_slot_p(sp, off)) and
        (not (vn is None)) and
        (not al_truthy(xct_s(av))) and
        (xct_rs(av) is None) and
        (xct_so(av) is None)):
        return [
            al_at(st2, 0),
            al_at(st2, 1),
            al_at(st2, 2),
            map_put(al_at(st2, 3), ("sv" + str(off)), cons(off, vn))
        ]
    else:
        return st2

# Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil).
def xcb_kill_below_sp(st, sp):
    slots = (
        {}
        if (sp is None)
        else xav_list_fold(
            (lambda acc, k: (acc if (numberp(k) and al_truthy(xcb_active_slot_p(sp, k))) else map_del(acc, k))),
            al_at(st, 2),
            map_keys(al_at(st, 2))
        )
    )
    loc = xav_list_fold(
        (lambda acc, k: (
            (
                lambda e:
                    (
                        acc
                        if (pairp(e) and numberp(head(e)) and al_truthy(xcb_active_slot_p(sp, head(e))))
                        else map_del(acc, k)
                    )
            )(acc.get(k))
            if (stringp(k) and al_truthy(xav_str_starts_with_p(k, "sv")))
            else acc
        )),
        al_at(st, 3),
        map_keys(al_at(st, 3))
    )
    return [al_at(st, 0), al_at(st, 1), slots, loc]

# Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
# pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
def xcb_sp_norm(c: XaiCfgMap, st0, st1):
    if (st1 is None):
        return None
    else:
        sp0 = xcb_cur_sp(c, st0)
        sp1 = xcb_cur_sp(c, st1)
        if ((sp0 is None) or (sp1 is None)):
            return xcb_kill_below_sp(st1, None)
        elif (sp1 > sp0):
            return xcb_kill_below_sp(st1, sp1)
        else:
            return st1

# Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores).
def xcb_drop_sv(st):
    return [
        al_at(st, 0),
        al_at(st, 1),
        al_at(st, 2),
        xav_list_fold(
            (lambda acc, k: (map_del(acc, k) if (stringp(k) and al_truthy(xav_str_starts_with_p(k, "sv"))) else acc)),
            al_at(st, 3),
            map_keys(al_at(st, 3))
        )
    ]

# Set rsp to offset off.
def xcb_set_sp(st, off):
    return xcb_set(st, 4, xct_mk(None, 0, 0, None, None, None, off))

# Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path).
def xcb_join_map(a: XctAmap, b: XctAmap) -> XctAmap:
    ks = map_keys(xav_map_union(xcb_keyset(a), xcb_keyset(b)))
    return xav_list_fold(
        (lambda acc, k: (
            lambda x, y:
                map_put(acc, k, (xct_top() if ((x is None) or (y is None)) else xct_join(x, y)))
        )(a.get(k), b.get(k))),
        {},
        ks
    )

# The key set of a map as a set map.
def xcb_keyset(m: XctAmap) -> XctAmap:
    return xav_build_set_loop(map_keys(m), {})

# Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked.
def xcb_join(a, b, spk: int):
    if (a is None):
        if (b is None):
            return None
        else:
            return xcb_kill_below_sp(b, xct_so(xcb_reg(b, spk)))
    elif (b is None):
        return xcb_kill_below_sp(a, xct_so(xcb_reg(a, spk)))
    else:
        fa = al_at(a, 1)
        fb = al_at(b, 1)
        regs = xcb_join_map(al_at(a, 0), al_at(b, 0))
        sp = (lambda v: (None if (v is None) else xct_so(v)))(regs.get(spk))
        return [
            regs,
            [
                al_or(al_at(fa, 0), lambda: al_at(fb, 0)),
                (al_at(fa, 1) if al_equal(al_at(fa, 1), al_at(fb, 1)) else None),
                None
            ],
            ({} if (sp is None) else xcb_join_map(al_at(a, 2), al_at(b, 2))),
            {}
        ]

# Canonical string of a register map (for change detection and call keys).
def xcb_ser_map(m: XctAmap) -> str:
    return xav_list_fold((lambda acc, k: (acc + " " + str(k) + "=" + xct_ser(m.get(k)))), "", map_keys(m))

# Canonical string of a state.
def xcb_ser(st) -> str:
    if (st is None):
        return "_"
    else:
        return (xcb_ser_map(al_at(st, 0)) + "|" + str(al_at(al_at(st, 1), 0)) + str(al_at(al_at(st, 1), 1)) + "|" + xcb_ser_map(al_at(st, 2)))

# Location string for violation messages.
def xcb_where(c: XaiCfgMap, idx: int) -> str:
    iv = c.get("iv")
    return ("[B] " + c.get("fnname") + " (" + c.get("fn") + "): inst " + str(idx) + ((" " + str(al_at(iv, idx))) if (vecp(iv) and (idx >= 0) and (idx < al_len(iv))) else ""))

# True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code.
def xcb_cc_ok_p(cc) -> bool:
    return (
        stringp(cc) and
        (
            al_equal(cc, "o") or
            (
                al_equal(cc, "no") or
                (
                    al_equal(cc, "b") or
                    (
                        al_equal(cc, "ae") or
                        (
                            al_equal(cc, "e") or
                            (
                                al_equal(cc, "ne") or
                                (
                                    al_equal(cc, "be") or
                                    (
                                        al_equal(cc, "a") or
                                        (
                                            al_equal(cc, "s") or
                                            (
                                                al_equal(cc, "ns") or
                                                (al_equal(cc, "l") or (al_equal(cc, "ge") or (al_equal(cc, "le") or al_equal(cc, "g"))))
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

# Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed).
def xcb_cc(cc: str) -> str:
    if al_truthy(xcb_cc_ok_p(cc)):
        return cc
    else:
        return ""

# Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
# ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
def xcb_decide(cc0: str, src) -> int:
    cc = xcb_cc(cc0)
    k = (head(src) if pairp(src) else None)
    if (k is None):
        return -1
    elif al_equal(k, "eq"):
        if (al_equal(cc, "e") or
            al_equal(cc, "ae") or
            al_equal(cc, "be") or
            al_equal(cc, "ns") or
            al_equal(cc, "no") or
            al_equal(cc, "ge") or
            al_equal(cc, "le")):
            return 1
        elif (al_equal(cc, "ne") or
            al_equal(cc, "b") or
            al_equal(cc, "a") or
            al_equal(cc, "s") or
            al_equal(cc, "o") or
            al_equal(cc, "l") or
            al_equal(cc, "g")):
            return 0
        else:
            return -1
    elif al_equal(k, "zf"):
        if al_equal(cc, "e"):
            return nth(1, src)
        elif al_equal(cc, "ne"):
            return al_wrap((1 - nth(1, src)))
        else:
            return -1
    elif al_equal(k, "no-ovf"):
        if al_equal(cc, "o"):
            return 0
        elif al_equal(cc, "no"):
            return 1
        else:
            return -1
    elif al_equal(k, "vals"):
        return xcb_decide_vals(cc, nth(1, src), nth(2, src))
    else:
        return -1

# Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow).
def xcb_decide_vals(cc: str, x: int, y: int) -> int:
    r = (al_bool(al_num_eq(x, y)) if al_equal(cc, "e") else (al_bool((not al_num_eq(x, y))) if al_equal(cc, "ne") else (al_bool((x < y)) if (al_equal(cc, "b") or al_equal(cc, "l") or al_equal(cc, "s")) else (al_bool((x >= y)) if (al_equal(cc, "ae") or al_equal(cc, "ge") or al_equal(cc, "ns")) else (al_bool((x <= y)) if (al_equal(cc, "be") or al_equal(cc, "le")) else (al_bool((x > y)) if (al_equal(cc, "a") or al_equal(cc, "g")) else (None if al_equal(cc, "o") else (True if al_equal(cc, "no") else sym("unk")))))))))
    if al_eq(r, sym("unk")):
        return -1
    elif al_truthy(r):
        return 1
    else:
        return 0

# Flags source for a compare of a and b (same-p = same dynamic value).
def xcb_cmp_src(a, b, same_p: bool):
    if al_truthy(same_p):
        return ["eq"]
    elif ((not (xct_so(a) is None)) and (not (xct_so(b) is None)) and al_num_eq(xct_so(a), xct_so(b))):
        return ["eq"]
    elif (al_truthy(xct_known_p(a)) and al_truthy(xct_known_p(b))):
        return ["vals", xct_ko(a), xct_ko(b)]
    elif (not al_num_eq(((xct_kz(a) & xct_ko(b)) | (xct_ko(a) & xct_kz(b))), 0)):
        return ["zf", 0]
    else:
        return None

# Flags source for a logic result r (and/or/xor/test: CF=OF=0).
def xcb_logic_src(r):
    if (al_truthy(xct_known_p(r)) and al_num_eq(xct_ko(r), 0)):
        return ["eq"]
    elif (not al_num_eq(xct_ko(r), 0)):
        return ["zf", 0]
    else:
        return None

# Flags source for an arithmetic result r (only ZF can be known).
def xcb_arith_src(r):
    if (al_truthy(xct_known_p(r)) and al_num_eq(xct_ko(r), 0)):
        return ["zf", 1]
    elif (not al_num_eq(xct_ko(r), 0)):
        return ["zf", 0]
    else:
        return None

# Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address.
def xcb_addr_check(c: XaiCfgMap, st, b: int, ix: int, idx: int) -> XaiCfgMap:
    c1 = (
        xct_viol(c, (xcb_where(c, idx) + ": secret base address register in memory operand"))
        if al_truthy(xct_s(xcb_reg(st, b)))
        else c
    )
    if ((ix >= 0) and al_truthy(xct_s(xcb_reg(st, ix)))):
        return xct_viol(
            c1,
            (xcb_where(c, idx) + ": secret index register in memory operand (secret table lookup)")
        )
    else:
        return c1

# Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
# means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
# pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
# to public data that xor with another pointer would re-attribute), so it is unattributed.
def xcb_loaded_av(s, fx, w: int, signed_p: bool, raw_p: bool):
    rs = (None if al_truthy(raw_p) else xct_unk_rs())
    if al_num_eq(w, 8):
        return xct_mk(s, 0, 0, None, fx, rs, None)
    elif (w > 8):
        return xct_mk(s, 0, 0, None, None, rs, None)
    elif al_truthy(signed_p):
        return xct_mk(s, 0, 0, None, True, rs, None)
    else:
        return xct_zext(xct_mk(s, 0, 0, None, None, rs, None), al_wrap((w * 8)))

# Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
# pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
def xcb_narrow(v, w: int, signed_p: bool):
    if (w >= 8):
        return v
    elif al_truthy(signed_p):
        return xct_mk(xct_s(v), 0, 0, None, True, xct_mem_rs(v), None)
    else:
        return xct_zext(xct_with_rs(v, xct_mem_rs(v), None), al_wrap((w * 8)))

# Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
# load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
# Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
# and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
# join the "tcb" region taint.
def xcb_tc_load_w(c: XaiCfgMap, st, off: int, w: int, signed_p: bool, where: str):
    if (not al_truthy(xct_tc_in_block_p(off, w))):
        return (xct_viol(c, (where + ": thread-context load outside the 128 KiB block (fail closed)")), xcb_narrow(xct_top(), w, signed_p))
    elif (al_num_eq(off, 0) and al_num_eq(w, 8)):
        return xcb_tc_self_av(c, st, where)
    elif al_truthy(xct_tc_self_overlap_p(off, w)):
        return (xct_viol(
            c,
            (where + ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)")
        ), xcb_narrow(xct_top(), w, signed_p))
    elif (al_num_eq((off & 7), 0) and (w <= 8)):
        c1, v0 = xcb_tc_path_load(c, st, off, where)
        return (c1, xcb_narrow(xca_tc_region_join(c1, v0), w, signed_p))
    else:
        c1, v0 = xct_tc_load_span(c, off, w, where)
        v1 = xca_tc_region_join(c1, v0)
        return (c1, (xcb_narrow(v1, w, signed_p) if (w < 8) else v1))

# The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
# TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
# seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
# violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
def xcb_tc_self_av(c: XaiCfgMap, st, where: str):
    sv = (al_at(st, 0)).get("tcself")
    if ((sv is None) or al_truthy(xct_top_like_p(sv))):
        return (xct_viol(
            c,
            (where + ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)")
        ), xct_top())
    else:
        return (c, (xca_tc_region_join(c, xca_tc_av()) if al_truthy(c.get("unkst")) else xca_tc_av()))

# Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
# SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
# [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
def xcb_mem_op_err(c: XaiCfgMap, b, ix, disp) -> str | None:
    if al_equal(c.get("arch"), "a64"):
        if (not (al_truthy(fixnump(b)) and (b >= 0) and (b <= 31))):
            return "invalid AArch64 base register in memory operand (fail closed)"
        elif (not (al_equal(ix, -1) or (al_truthy(fixnump(ix)) and (ix >= 0) and (ix <= 30)))):
            return "invalid AArch64 index register in memory operand (fail closed)"
        elif (not (al_truthy(fixnump(disp)) and (disp >= -1024) and (disp <= 65520))):
            return "memory displacement out of AArch64 range (fail closed)"
        else:
            return None
    elif (not al_truthy(xav_reg_ok_p(b))):
        return "invalid base register in memory operand (fail closed)"
    elif (not (al_equal(ix, -1) or (al_truthy(xav_reg_ok_p(ix)) and (not al_num_eq(ix, 4))))):
        return "invalid or rsp SIB index register in memory operand (fail closed)"
    elif (not al_truthy(xav_i32_ok_p(disp))):
        return "memory displacement out of x86-64 i32 range (fail closed)"
    else:
        return None

# Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av).
def xcb_load(c: XaiCfgMap, st, b, ix, disp, w: int, signed_p: bool, idx: int):
    return xcb_load_sc(c, st, b, ix, 1, disp, w, signed_p, idx)

# Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
# stack access (an indexed one is top), and the regions an index register may point into join the base's
# (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
# TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
# secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
def xcb_load_sc(c: XaiCfgMap, st, b, ix, sc: int, disp, w: int, signed_p: bool, idx: int):
    merr = xcb_mem_op_err(c, b, ix, disp)
    if (not (merr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + merr)), xcb_narrow(xct_top(), w, signed_p))
    else:
        c1 = xcb_addr_check(c, st, b, ix, idx)
        base = xcb_reg(st, b)
        ixv = (xcb_reg(st, ix) if (ix >= 0) else None)
        so = xct_so(base)
        tc_p = al_or(xca_tc_p(base), lambda: (xca_tc_p(ixv) if (ix >= 0) else None))
        tco = (xca_tc_off(base, disp) if (al_truthy(tc_p) and (ix < 0)) else None)
        if ((not (so is None)) and (ix < 0)):
            off = xcb_fx_add(so, disp)
            end = (None if (off is None) else xcb_fx_add(off, w))
            serr = (None if ((off is None) or (end is None)) else xcb_alloca_spill_err(c1, off, w))
            if ((off is None) or (end is None)):
                return (xct_viol(c1, (xcb_where(c, idx) + ": stack load offset overflow (fail closed)")), xcb_narrow(xct_top(), w, signed_p))
            elif (not (serr is None)):
                return (xct_viol(c1, (xcb_where(c, idx) + ": " + serr)), xcb_narrow(xct_top(), w, signed_p))
            else:
                return (c1, xcb_stack_load(st, xcb_cur_sp(c, st), off, w, signed_p))
        elif ((not (so is None)) or ((ix >= 0) and (not (xct_so(ixv) is None)))):
            return (c1, xct_top())
        elif (not (tco is None)):
            return xcb_tc_load_w(c1, st, tco, w, signed_p, xcb_where(c, idx))
        elif al_truthy(tc_p):
            return (c1, (xcb_narrow(xct_top(), w, signed_p) if (w < 8) else xct_top()))
        else:
            ab = xcb_access_base(base, ixv)
            ids0 = xct_base_ids(ab)
            raw_orel = xct_objrel(ab, disp, al_bool((ix >= 0)), xcb_scaled_idx_nn_p(st, ix, sc))
            orel = xct_orel_w(raw_orel, w)
            oerr, alw = xcb_alloca_access_check(c1, ids0, ab, ix, ixv, sc, disp, raw_orel, w)
            c1b = (c1 if (oerr is None) else xct_viol(c1, (xcb_where(c, idx) + ": " + oerr)))
            rids = (xcb_alloca_all_ids(c1, ids0) if al_truthy(alw) else ids0)
            rorel = (None if al_truthy(alw) else orel)
            s0, fx = xct_rg_read_word(c1b, rids, rorel, (w if ((ix < 0) and (not al_truthy(alw))) else 0))
            s = (s0 if al_truthy(s0) else (xcb_any_stack_sec_p(st) if al_truthy(alw) else None))
            v = xcb_loaded_av(s, fx, w, signed_p, xcb_raw_regions_p(c1b, ab))
            fv = (xct_fld_load(c1b, ids0, orel, w) if ((ix < 0) and (not al_truthy(alw))) else None)
            return (c1b, (fv if (not (fv is None)) else (xct_meta_av(v, orel) if ((ix < 0) and
                (not al_truthy(alw)) and
                (not al_truthy(signed_p)) and
                al_truthy(xct_meta_load_p(c1b, ab, orel, w))) else v)))

# Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
# pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
# copy whose region set also holds the index's and whose object position is unknown.
def xcb_access_base(base, ixv):
    if ((ixv is None) or (xct_mem_rs(ixv) is None)):
        return base
    else:
        return xct_with_po(
            xct_with_rs(
                base,
                xct_rs_union((xct_unk_rs() if (xct_rs(base) is None) else xct_rs(base)), xct_mem_rs(ixv)),
                None
            ),
            None
        )

# The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow.
def xcb_span(off, w) -> list[Any]:
    end = xcb_fx_add(off, w)
    if ((end is None) or (not al_truthy(fixnump(w))) or (w <= 0)):
        return None
    else:
        return xcb_span_loop(al_wrap((off - (off & 7))), end, None)

# Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap.
def xcb_span_loop(a: int, end: int, acc: list[Any]) -> list[Any]:
    if (a >= end):
        return reverse(acc)
    else:
        na = xcb_fx_add(a, 8)
        if (na is None):
            return reverse(cons(a, acc))
        else:
            return xcb_span_loop(na, end, cons(a, acc))

# Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
# other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
# 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
# reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
def xcb_stack_load(st, sp, off, w: int, signed_p: bool):
    span = xcb_span(off, w)
    if (span is None):
        return xcb_narrow(xct_top(), w, signed_p)
    elif (al_num_eq((off & 7), 0) and (w <= 8)):
        return xcb_narrow(xcb_slot(st, sp, off), w, signed_p)
    else:
        s = xav_list_any_p((lambda a: al_bool((not (xct_s(xcb_slot(st, sp, a)) is None)))), span)
        rs = xav_list_fold((lambda acc, a: xct_rs_union(acc, xct_mem_rs(xcb_slot(st, sp, a)))), None, span)
        if al_num_eq(w, 8):
            return xct_mk(s, 0, 0, None, None, xct_unk_rs(), None)
        else:
            return xcb_narrow(xct_mk(s, 0, 0, None, None, xct_span_rs(rs, off), None), w, signed_p)

# True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers).
def xcb_raw_regions_p(c: XaiCfgMap, base) -> bool:
    return (
        xav_list_all_p((lambda id: xct_meta_kind_p(al_at(xct_rg_get(c, id), 3))), map_keys(xct_rs(base)))
        if (not (xct_rs(base) is None))
        else None
    )

# True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check).
def xcb_idx_nn_p(st, ix: int) -> bool:
    return (
        al_or(
            xct_nn(xcb_reg(st, ix)),
            lambda: (
                lambda vn:
                    (al_bool((not (vn is None))) and al_bool((("nn" + vn) in al_at(st, 3))))
            )(xcb_vn(st, ix))
        )
        if (ix >= 0)
        else None
    )

# True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap.
def xcb_scaled_idx_nn_p(st, ix: int, sc: int) -> bool:
    return (xct_scaled_idx_nn_p(xcb_reg(st, ix), xcb_idx_nn_p(st, ix), sc) if (ix >= 0) else None)

# Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st).
def xcb_store(c: XaiCfgMap, st, b, ix, disp, w: int, v, idx: int):
    return xcb_store_vn_sc(c, st, b, ix, 1, disp, w, v, None, idx)

# Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st).
def xcb_store_sc(c: XaiCfgMap, st, b, ix, sc: int, disp, w: int, v, idx: int):
    return xcb_store_vn_sc(c, st, b, ix, sc, disp, w, v, None, idx)

# Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st).
def xcb_store_vn(c: XaiCfgMap, st, b, ix, disp, w: int, v, vn, idx: int):
    return xcb_store_vn_sc(c, st, b, ix, 1, disp, w, v, vn, idx)

# Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
# aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
# stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
def xcb_store_vn_sc(c: XaiCfgMap, st, b, ix, sc: int, disp, w: int, v, vn, idx: int):
    merr = xcb_mem_op_err(c, b, ix, disp)
    if (not (merr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + merr)), xcb_drop_sv(st))
    else:
        c1 = xcb_addr_check(c, st, b, ix, idx)
        base = xcb_reg(st, b)
        ixv = (xcb_reg(st, ix) if (ix >= 0) else None)
        so = xct_so(base)
        if ((not (so is None)) and (ix < 0)):
            off = xcb_fx_add(so, disp)
            end = (None if (off is None) else xcb_fx_add(off, w))
            serr = (None if ((off is None) or (end is None)) else xcb_alloca_spill_err(c1, off, w))
            if ((off is None) or (end is None)):
                return (xct_viol(c1, (xcb_where(c, idx) + ": stack store offset overflow (fail closed)")), xcb_drop_sv(st))
            elif (end > 0):
                return (xct_viol(c1, (xcb_where(c, idx) + ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(st))
            elif (not (serr is None)):
                return (xct_viol(c1, (xcb_where(c, idx) + ": " + serr)), xcb_drop_sv(st))
            else:
                return (c1, xcb_stack_store_vn(st, xcb_cur_sp(c, st), off, w, v, vn))
        elif ((not (so is None)) or ((ix >= 0) and (not (xct_so(ixv) is None)))):
            return (xct_viol(c1, (xcb_where(c, idx) + ": indexed stack store (unmodeled, fail closed)")), xcb_drop_sv(st))
        else:
            tc_p = al_or(xca_tc_p(base), lambda: (xca_tc_p(ixv) if (ix >= 0) else None))
            tco = (xca_tc_off(base, disp) if (al_truthy(tc_p) and (ix < 0)) else None)
            c1b = (xcb_tc_store_check(c1, tco, w, v, xcb_where(c, idx)) if al_truthy(tc_p) else c1)
            ab = xcb_access_base(base, ixv)
            ids0 = xct_base_ids(ab)
            raw_orel = xct_objrel(ab, disp, al_bool((ix >= 0)), xcb_scaled_idx_nn_p(st, ix, sc))
            orel = xct_orel_w(raw_orel, w)
            oerr, alw = xcb_alloca_access_check(c1b, ids0, ab, ix, ixv, sc, disp, raw_orel, w)
            c1c = (c1b if (oerr is None) else xct_viol(c1b, (xcb_where(c, idx) + ": " + oerr)))
            unk0 = (alw if al_truthy(alw) else xav_list_any_p((lambda id: al_equal(id, "unk")), ids0))
            tcu = ((al_bool((tco is None)) and al_bool((not al_truthy(unk0)))) if al_truthy(tc_p) else None)
            ids1 = (xcb_alloca_all_ids(c1c, ids0) if al_truthy(alw) else ids0)
            ids = (cons("unk", ids1) if (al_truthy(tcu) or al_truthy(alw)) else ids1)
            sorel = (None if al_truthy(alw) else orel)
            c2 = xct_heap_store(
                c1c,
                ids,
                sorel,
                (w if ((ix < 0) and (not al_truthy(alw))) else 0),
                v,
                xct_store_taint(c1c, v),
                (xct_fx(v) if al_num_eq(w, 8) else None)
            )
            c3 = (xcb_tc_gs_store(c2, tco, w, v) if (not (tco is None)) else c2)
            st1 = (xcb_tc_store_path(st, tco, w, v) if al_truthy(tc_p) else st)
            if (al_truthy(unk0) or al_truthy(tcu)):
                return xcb_unk_store(c3, st1, v)
            else:
                return (c3, st1)

# A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
# any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
# path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
# sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
def xcb_unk_store(c: XaiCfgMap, st, v):
    s = xct_store_taint(c, v)
    ptr = (al_bool((not (xct_rs(v) is None))) or al_bool((not (xct_so(v) is None))))
    d = xct_mk(s, 0, 0, None, None, (xct_unk_rs() if al_truthy(ptr) else None), None)
    st2 = xcb_drop_sv(xcb_drop_tc(xcb_taint_slots(st, xcb_cur_sp(c, st), d)))
    return (xcb_sticky(xcb_sticky(xcb_sticky(c, "unkwr", True), "unkptr", ptr), "unkst", s), st2)

# Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set.
def xcb_sticky(c: XaiCfgMap, k: str, p) -> XaiCfgMap:
    if (al_truthy(p) and (not al_truthy(c.get(k)))):
        return map_put(map_put(c, k, True), "sver", al_wrap((al_map_get_or(c, "sver", 0) + 1)))
    else:
        return c

# Join d into every tracked active stack slot of st.
def xcb_taint_slots(st, sp, d):
    return xav_list_fold(
        (lambda acc, a: xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d))),
        st,
        map_keys(al_at(st, 2))
    )

# Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number.
def xcb_stack_store(st, sp, off, w: int, v):
    return xcb_stack_store_vn(st, sp, off, w, v, None)

# Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
# and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
def xcb_stack_store_vn(st, sp, off, w: int, v, vn):
    end = xcb_fx_add(off, w)
    span = (None if (end is None) else xcb_span(off, w))
    if ((end is None) or (span is None)):
        return xcb_drop_sv(xcb_kill_below_sp(st, None))
    elif (al_num_eq(w, 8) and al_num_eq((off & 7), 0)):
        return xcb_set_slot_vn(st, sp, off, v, vn)
    else:
        d = xct_mk(xct_s(v), 0, 0, None, None, xct_span_rs(xct_mem_rs(v), off), None)
        return xav_list_fold(
            (lambda acc, a: (
                lambda a8:
                    (
                        xcb_set_slot(acc, sp, a, d)
                        if ((not (a8 is None)) and (a >= off) and (a8 <= end))
                        else xcb_set_slot(acc, sp, a, xct_join(xcb_slot(acc, sp, a), d))
                    )
            )(xcb_fx_add(a, 8))),
            st,
            span
        )

# Displacement operand of an indexed MIR form (optional trailing element).
def xcb_idx_disp(ins: list[Any]):
    if (xav_list_len(ins) > 4):
        return nth(4, ins)
    else:
        return 0

# Fresh dynamic value number for the value defined at instruction idx.
def xcb_fresh(idx: int) -> str:
    return ("v" + str(idx))

# Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
# domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
def xcb_so_imm(r, a, k):
    so = xct_so(a)
    if (so is None):
        return r
    else:
        nso = xcb_fx_add(so, k)
        if (nso is None):
            return xct_with_rs(r, xct_rs_add_unk(xct_rs(a)), None)
        else:
            return xct_with_rs(r, xct_rs(a), nso)

# Register-register / register-immediate ALU op result and flags source: (values av src).
def xcb_alu(op: int, a, b):
    if al_num_eq(op, 266):
        return (xct_and(xct_addsub(a, b, None), xct_const(4294967295)), None)
    elif (al_num_eq(op, 23) or al_num_eq(op, 11)):
        r = xct_addsub(a, b, None)
        return (r, xcb_arith_src(r))
    elif (al_num_eq(op, 24) or al_num_eq(op, 12)):
        r = xct_addsub(a, b, True)
        return (r, xcb_arith_src(r))
    elif (al_num_eq(op, 26) or al_num_eq(op, 31)):
        r = xct_and(a, b)
        return (r, xcb_logic_src(r))
    elif (al_num_eq(op, 25) or al_num_eq(op, 32)):
        r = xct_or(a, b)
        return (r, xcb_logic_src(r))
    elif (al_num_eq(op, 27) or al_num_eq(op, 33)):
        r = xct_xor(a, b)
        return (r, xcb_logic_src(r))
    else:
        return (xct_mul(a, b), None)

# ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
# Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
def xcb_step_alu(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    d = nth(1, ins)
    ri = (
        al_bool(al_num_eq(op, 11)) or
        (
            al_bool(al_num_eq(op, 12)) or
            (
                al_bool(al_num_eq(op, 31)) or
                (al_bool(al_num_eq(op, 32)) or (al_bool(al_num_eq(op, 33)) or al_bool(al_num_eq(op, 266))))
            )
        )
    )
    s2 = nth(2, ins)
    if (not al_num_eq(al, 3)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed ALU operand arity (fail closed)")), st, 3, None)
    elif (not al_truthy(xav_reg_ok_p(d))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid destination register in ALU (fail closed)")), st, 3, None)
    elif (al_truthy(ri) and (not al_truthy(xav_i32_ok_p(s2)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": ALU immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
    elif ((not al_truthy(ri)) and (not al_truthy(xav_reg_ok_p(s2)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid source register in ALU (fail closed)")), st, 3, None)
    else:
        same = (al_bool((not al_truthy(ri))) and al_bool(al_num_eq(d, s2)))
        a = xcb_reg(st, d)
        b = (xct_const(s2) if al_truthy(ri) else xcb_reg(st, s2))
        if (al_truthy(same) and (al_num_eq(op, 27) or al_num_eq(op, 24))):
            return (c, xcb_set_flags(xcb_set_vn(st, d, xct_const(0), xcb_fresh(idx)), None, ["eq"]), 0, None)
        else:
            r0, src = xcb_alu(op, a, b)
            k = (s2 if al_num_eq(op, 11) else (xcb_fx_sub(0, s2) if al_num_eq(op, 12) else None))
            r = (r0 if (k is None) else xcb_so_imm(xcb_imm_add(a, k), a, k))
            rsp_ovf = (
                (
                    al_or(
                        (
                            (xct_known_p(b) if (not (xct_so(a) is None)) else None)
                            if (al_num_eq(op, 23) or al_num_eq(op, 24))
                            else None
                        ),
                        lambda: ((xct_known_p(a) if (not (xct_so(b) is None)) else None) if al_num_eq(op, 23) else None)
                    )
                    if (xct_so(r) is None)
                    else None
                )
                if al_num_eq(d, 4)
                else None
            )
            fs = (
                al_or(al_at(xcb_flags(st), 0), lambda: al_or(xct_s(a), lambda: xct_s(b)))
                if al_num_eq(op, 37)
                else al_or(xct_s(a), lambda: xct_s(b))
            )
            st2 = xcb_set_flags(xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, d), k, idx), fs, src)
            if al_truthy(rsp_ovf):
                return (xct_viol(c, (xcb_where(c, idx) + ": rsp arithmetic offset overflow (fail closed)")), st, 3, None)
            else:
                return (c, st2, 0, None)

# a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN.
def xcb_imm_add(a, k):
    if (not al_truthy(fixnump(k))):
        return xct_addsub(a, xct_const(k), None)
    elif (k < 0):
        nk = xcb_fx_sub(0, k)
        if (nk is None):
            return xct_addsub(a, xct_const(k), None)
        else:
            return xct_addsub(a, xct_const(nk), True)
    else:
        return xct_addsub(a, xct_const(k), None)

# Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`).
def xcb_off_vn(st, src, k, idx: int):
    if ((src is None) or (k is None)):
        return st
    else:
        return [
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            map_put(al_at(st, 3), ("o" + xcb_fresh(idx)), cons(src, k))
        ]

# Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
# or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
# holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
def xcb_sgn_refine(st, sp, vn):
    o = (al_at(st, 3)).get(("o" + str(vn)))
    st1 = xcb_vn_map(st, sp, vn, (lambda v: xct_with_nn(v)))
    if (pairp(o) and (tail(o) < 0)):
        return xcb_vn_map(st1, sp, head(o), (lambda v: (
            map_put(v, 11, al_wrap((0 - tail(o))))
            if (al_truthy(xct_nn(v)) and
                al_truthy(xct_fx(v)) and
                ((xct_lb(v) is None) or (xct_lb(v) < al_wrap((0 - tail(o))))))
            else v
        )))
    else:
        return st1

# Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn.
def xcb_vn_map(st, sp, vn, f):
    if (vn is None):
        return st
    else:
        return xav_list_fold(
            (lambda acc, k: ((
                lambda v:
                    (
                        acc
                        if ((not (xct_rs(v) is None)) or (not (xct_so(v) is None)))
                        else xcb_set_vn(acc, k, f(v), vn)
                    )
            )(xcb_reg(acc, k)) if (numberp(k) and al_equal((al_at(acc, 3)).get(k), vn)) else ((
                lambda e:
                    (
                        (
                            lambda v:
                                (
                                    acc
                                    if (al_truthy(xct_s(v)) or (not (xct_rs(v) is None)) or (not (xct_so(v) is None)))
                                    else xcb_set_slot_vn(acc, sp, head(e), f(v), vn)
                                )
                        )(xcb_slot(acc, sp, head(e)))
                        if (pairp(e) and
                            al_equal(tail(e), vn) and
                            numberp(head(e)) and
                            al_truthy(xcb_active_slot_p(sp, head(e))))
                        else acc
                    )
            )((al_at(acc, 3)).get(k)) if (stringp(k) and al_truthy(xav_str_starts_with_p(k, "sv"))) else acc))),
            st,
            map_keys(al_at(st, 3))
        )

# Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity.
def xcb_step_shift_k(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    d = nth(1, ins)
    k0 = nth(2, ins)
    if ((not al_num_eq(xav_list_len(ins), 3)) or
        (not al_truthy(xav_reg_ok_p(d))) or
        (not al_truthy(fixnump(k0))) or
        (k0 < 0) or
        (k0 > 63)):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid register or shift immediate out of 0..63 (fail closed)")
        ), st, 3, None)
    else:
        k = (k0 & 63)
        a = xcb_reg(st, d)
        vn = xcb_vn(st, d)
        r = (xct_shl_k(a, k) if al_num_eq(op, 34) else (xct_shr_k(a, k, None) if al_num_eq(op, 35) else xct_shr_k(a, k, True)))
        orig = (
            (al_at(st, 3)).get(("h" + str(vn)))
            if (al_num_eq(op, 36) and al_num_eq(k, 3) and (not (vn is None)))
            else None
        )
        nvn = (xcb_fresh(idx) if (orig is None) else orig)
        st1 = xcb_set_vn(st, d, r, nvn)
        st2 = (
            xcb_set_sh3(st1, nvn, vn)
            if (al_num_eq(op, 34) and al_num_eq(k, 3) and al_truthy(xct_fx(a)) and (not (vn is None)))
            else st1
        )
        return (c, (st2 if al_num_eq(k, 0) else (xcb_set_flags(st2, al_or(al_at(xcb_flags(st), 0), lambda: xct_s(a)), None) if (k > 1) else xcb_set_flags(st2, xct_s(a), xcb_arith_src(r)))), 0, None)

# Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15.
def xcb_step_shift_cl(c: XaiCfgMap, st, ins, idx: int):
    if (not (al_num_eq(xav_list_len(ins), 2) and al_truthy(xav_reg_ok_p(nth(1, ins))))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in variable shift (fail closed)")), st, 3, None)
    else:
        d = nth(1, ins)
        a = xcb_reg(st, d)
        cnt = xcb_reg(st, 1)
        c1 = (
            xct_viol(c, (xcb_where(c, idx) + ": secret variable shift count in cl"))
            if al_truthy(xct_s(cnt))
            else c
        )
        r0 = xct_data([a, cnt])
        r = (map_put(r0, 4, True) if (al_num_eq(nth(0, ins), 67) and al_truthy(xct_fx(a))) else r0)
        return (c1, xcb_set_flags(xcb_set(st, d, r), al_or(al_at(xcb_flags(st), 0), lambda: xct_s(r)), None), 0, None)

# cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability.
def xcb_step_cmp(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    ri = (al_bool(al_num_eq(op, 10)) or al_bool(al_num_eq(op, 13)))
    cmp_p = (al_bool(al_num_eq(op, 10)) or al_bool(al_num_eq(op, 22)))
    r1 = nth(1, ins)
    s2 = nth(2, ins)
    if (not al_num_eq(xav_list_len(ins), 3)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed cmp/test operand arity (fail closed)")), st, 3, None)
    elif (not al_truthy(xav_reg_ok_p(r1))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in cmp/test (fail closed)")), st, 3, None)
    elif (al_truthy(ri) and (not al_truthy(xav_i32_ok_p(s2)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": cmp/test immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
    elif ((not al_truthy(ri)) and (not al_truthy(xav_reg_ok_p(s2)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid second register in cmp/test (fail closed)")), st, 3, None)
    else:
        a = xcb_reg(st, r1)
        b = (xct_const(s2) if al_truthy(ri) else xcb_reg(st, s2))
        va0 = xcb_vn(st, r1)
        vb = (None if al_truthy(ri) else xcb_vn(st, s2))
        same = (
            (al_bool((not al_truthy(ri))) and al_bool(al_num_eq(r1, s2))) or
            (al_bool((not (va0 is None))) and al_equal(va0, vb))
        )
        s = al_or(xct_s(a), lambda: xct_s(b))
        va = (xcb_fresh(idx) if (al_truthy(cmp_p) and (va0 is None)) else va0)
        st1 = (xcb_set_vn(st, r1, a, va) if (al_truthy(cmp_p) and (va0 is None)) else st)
        if al_truthy(cmp_p):
            return (c, xcb_set_flags_xk(st1, s, xcb_cmp_src(a, b, same), cons(va, xcb_bnd(b)), xcb_small_k(b)), 0, None)
        elif (al_num_eq(op, 28) and al_num_eq(r1, s2) and (not (va0 is None))):
            return (c, xcb_set_flags_x(st, s, xcb_logic_src(a), cons(va0, "sgn")), 0, None)
        else:
            return (c, xcb_set_flags(st, s, xcb_logic_src((a if al_truthy(same) else xct_and(a, b)))), 0, None)

# Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
# and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
def xcb_step_flag_use(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    fl = xcb_flags(st)
    fs = al_at(fl, 0)
    if (al_num_eq(op, 29) or al_num_eq(op, 30)):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in adc/sbb (fail closed)")), st, 3, None)
        else:
            d = nth(1, ins)
            same = al_bool(al_num_eq(d, nth(2, ins)))
            s = (
                fs
                if al_truthy(fs)
                else (
                    al_or(xct_s(xcb_reg(st, d)), lambda: xct_s(xcb_reg(st, nth(2, ins))))
                    if (not (al_truthy(same) and al_num_eq(op, 30)))
                    else None
                )
            )
            rs = (
                None
                if (al_truthy(same) and al_num_eq(op, 30))
                else xct_rs_union(xct_mem_rs(xcb_reg(st, d)), xct_mem_rs(xcb_reg(st, nth(2, ins))))
            )
            return (c, xcb_set_flags(xcb_set(st, d, xct_mk(s, 0, 0, None, None, rs, None)), s, None), 0, None)
    elif al_num_eq(op, 76):
        if (not (al_num_eq(al, 4) and
            al_truthy(xcb_cc_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid condition code or register in cmovcc (fail closed)")), st, 3, None)
        else:
            d = nth(2, ins)
            dec = xcb_decide(nth(1, ins), al_at(fl, 1))
            a = xcb_reg(st, d)
            b = xcb_reg(st, nth(3, ins))
            return (c, (xcb_set(st, d, b) if al_num_eq(dec, 1) else (st if al_num_eq(dec, 0) else (lambda j: xcb_set(st, d, xct_with_s(j, al_or(xct_s(j), lambda: fs))))(xct_join(a, b)))), 0, None)
    elif (not (al_num_eq(al, 3) and
        al_truthy(xcb_cc_ok_p(nth(1, ins))) and
        al_truthy(xav_reg_ok_p(nth(2, ins))))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid condition code or register in setcc (fail closed)")), st, 3, None)
    else:
        d = nth(2, ins)
        dec = xcb_decide(nth(1, ins), al_at(fl, 1))
        old = xcb_reg(st, d)
        bit = (xct_mk(fs, 0, 0, None, None, None, None) if (dec < 0) else xct_const(dec))
        vn = xcb_fresh(idx)
        st1 = xcb_set_vn(st, d, xct_mk(
            al_or(xct_s(old), lambda: xct_s(bit)),
            (xct_kz(old) & 65280),
            (xct_ko(old) & 65280),
            None,
            None,
            xct_mem_rs(old),
            None
        ), vn)
        return (c, [
            al_at(st1, 0),
            al_at(st1, 1),
            al_at(st1, 2),
            map_put(al_at(st1, 3), ("lb" + str(d)), cons(vn, bit))
        ], 0, None)

# mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
# A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
def xcb_step_mov(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if al_num_eq(op, 1):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in mov (fail closed)")), st, 3, None)
        elif (al_num_eq(nth(2, ins), 12) and al_truthy(xct_hp_reg_p(xcb_reg(st, 12)))):
            c2, st2 = xcb_hp_copy(c, st, nth(1, ins), 12, idx)
            return (c2, st2, 0, None)
        else:
            d = nth(1, ins)
            s = nth(2, ins)
            v = xcb_reg(st, s)
            vn0 = xcb_vn(st, s)
            mint = (
                (
                    (
                        (
                            (
                                (xct_scalar_p(v) if (not al_truthy(xct_s(v))) else None)
                                if (not al_truthy(xct_hp_reg_p(v)))
                                else None
                            )
                            if (not al_num_eq(s, 4))
                            else None
                        )
                        if (not al_num_eq(d, 4))
                        else None
                    )
                    if (not al_num_eq(d, s))
                    else None
                )
                if (vn0 is None)
                else None
            )
            vn = (xcb_fresh(idx) if al_truthy(mint) else vn0)
            st0 = (xcb_set_vn(st, s, v, vn) if al_truthy(mint) else st)
            return (c, xcb_set_vn(st0, d, v, vn), 0, None)
    elif al_num_eq(op, 4):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            numberp(nth(2, ins)) and
            (not f64p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register or immediate in mov-imm (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set_vn(st, nth(1, ins), xct_const(nth(2, ins)), xcb_fresh(idx)), 0, None)
    elif al_num_eq(op, 56):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in mov32 (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set(st, nth(1, ins), xct_zext(xcb_reg(st, nth(2, ins)), 32)), 0, None)
    elif al_num_eq(op, 163):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in xor32 (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set_flags(xcb_set(st, nth(1, ins), (
                xct_const(0)
                if al_num_eq(nth(1, ins), nth(2, ins))
                else xct_zext(xct_xor(xcb_reg(st, nth(1, ins)), xcb_reg(st, nth(2, ins))), 32)
            )), (
                al_or(xct_s(xcb_reg(st, nth(1, ins))), lambda: xct_s(xcb_reg(st, nth(2, ins))))
                if (not al_num_eq(nth(1, ins), nth(2, ins)))
                else None
            ), None), 0, None)
    elif al_num_eq(op, 14):
        d = nth(1, ins)
        b = nth(2, ins)
        disp = nth(3, ins)
        if ((not al_num_eq(al, 4)) or (not al_truthy(xav_reg_ok_p(d))) or (not al_truthy(xav_reg_ok_p(b)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in lea (fail closed)")), st, 3, None)
        elif (not al_truthy(xav_i32_ok_p(disp))):
            return (xct_viol(c, (xcb_where(c, idx) + ": lea displacement out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            a = xcb_reg(st, b)
            c2, alv = ((c, None) if al_num_eq(d, 4) else xcb_try_alloca_mat(c, a, disp))
            if (not (alv is None)):
                return (c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), 0, None)
            else:
                r = xcb_so_imm(xcb_imm_add(a, disp), a, disp)
                if (al_num_eq(d, 4) and (not (xct_so(a) is None)) and (xct_so(r) is None)):
                    return (xct_viol(c, (xcb_where(c, idx) + ": rsp lea offset overflow (fail closed)")), st, 3, None)
                else:
                    return (c, xcb_off_vn(xcb_set_vn(st, d, r, xcb_fresh(idx)), xcb_vn(st, b), disp, idx), 0, None)
    elif al_num_eq(op, 148):
        d = nth(1, ins)
        b = nth(2, ins)
        ix = nth(3, ins)
        sc = nth(4, ins)
        disp = nth(5, ins)
        if ((not al_num_eq(al, 6)) or
            (not al_truthy(xav_reg_ok_p(d))) or
            (not al_truthy(xav_reg_ok_p(b))) or
            (not al_truthy(xav_reg_ok_p(ix)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in indexed lea (fail closed)")), st, 3, None)
        elif al_num_eq(ix, 4):
            return (xct_viol(c, (xcb_where(c, idx) + ": rsp cannot be an x86-64 SIB index in lea (fail closed)")), st, 3, None)
        elif (not (al_truthy(fixnump(sc)) and (sc >= 0) and (sc <= 3))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid SIB scale in indexed lea (fail closed)")), st, 3, None)
        elif (not al_truthy(xav_i32_ok_p(disp))):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": indexed lea displacement out of x86-64 i32 range (fail closed)")
            ), st, 3, None)
        else:
            bv = xcb_reg(st, b)
            ixr0 = xcb_reg(st, ix)
            ixr = (
                xct_with_nn(ixr0)
                if (al_truthy(xcb_idx_nn_p(st, ix)) and al_truthy(xct_scalar_p(ixr0)))
                else ixr0
            )
            ixv = xct_shl_k(ixr, sc)
            dv = xct_const(disp)
            s1 = xct_addsub(bv, ixv, None)
            sum_2 = xct_addsub(s1, dv, None)
            rsp_ovf = (
                (
                    (
                        al_or(
                            (xct_known_p(ixv) if (not (xct_so(bv) is None)) else None),
                            lambda: (xct_known_p(bv) if (not (xct_so(ixv) is None)) else None)
                        )
                        if al_truthy(xct_known_p(dv))
                        else None
                    )
                    if (xct_so(sum_2) is None)
                    else None
                )
                if al_num_eq(d, 4)
                else None
            )
            if al_truthy(rsp_ovf):
                return (xct_viol(c, (xcb_where(c, idx) + ": rsp lea offset overflow (fail closed)")), st, 3, None)
            else:
                return (c, xcb_set(st, d, xct_with_rs(sum_2, xct_rs_union(xct_rs(bv), xct_rs(sum_2)), xct_so(sum_2))), 0, None)
    elif al_num_eq(op, 141):
        if (not (al_num_eq(al, 2) and al_truthy(xav_reg_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in movzx8 (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set(st, nth(1, ins), xcb_movzx8(st, nth(1, ins))), 0, None)
    elif al_num_eq(op, 145):
        w = nth(1, ins)
        if (not (al_num_eq(al, 4) and
            al_truthy(fixnump(w)) and
            (al_num_eq(w, 8) or al_num_eq(w, 16) or al_num_eq(w, 32)) and
            al_truthy(xav_reg_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid width or register in movsx (fail closed)")), st, 3, None)
        else:
            a = xcb_reg(st, nth(3, ins))
            return (c, xcb_set(st, nth(2, ins), xct_mk(xct_s(a), 0, 0, None, al_bool((w <= 32)), xct_mem_rs(a), None)), 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled mov MIR opcode " + str(op) + " (fail closed)")), st, 3, None)

# Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
# starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
# the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
# "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
# value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
def xcb_hp_copy(c: XaiCfgMap, st, d: int, hp: int, idx: int):
    v = xcb_reg(st, hp)
    vn = xcb_vn(st, hp)
    if (not al_truthy(xct_hp_fresh_p(v))):
        return (c, xcb_set_vn(st, d, xct_with_po(v, None), vn))
    else:
        c2, av = xct_hp_copy(c, idx)
        st1 = xcb_set_vn(xcb_set_vn(st, d, av, xcb_fresh(idx)), hp, xct_with_po(v, None), vn)
        return (c2, [al_at(st1, 0), al_at(st1, 1), al_at(st1, 2), map_put(al_at(st1, 3), "hpc", vn)])

# Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
# h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
# and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
# field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
# left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
def xcb_hp_fresh_norm(c: XaiCfgMap, st0, st, ins, idx: int):
    a64_p = al_equal(c.get("arch"), "a64")
    hp = (27 if al_truthy(a64_p) else 12)
    v0 = (al_at(st0, 0)).get(hp)
    v = (None if (st is None) else (al_at(st, 0)).get(hp))
    if ((v is None) or (not al_truthy(xct_hp_reg_p(v)))):
        return st
    elif al_truthy((al_eq(head(ins), sym("bl")) if al_truthy(a64_p) else al_equal(head(ins), 9))):
        st2 = xcb_set_vn(st, hp, v, ("c" + str(idx)))
        return [al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_del(al_at(st2, 3), "hpc")]
    elif al_eq(v, v0):
        if (xcb_vn(st, hp) is None):
            return xcb_set_vn(st, hp, v, ("c" + str(idx)))
        else:
            return st
    else:
        vn = xcb_vn(st, hp)
        o = (None if (vn is None) else (al_at(st, 3)).get(("o" + str(vn))))
        src = (head(o) if (pairp(o) and (tail(o) > 0)) else None)
        fresh = (
            (
                True
                if al_equal(src, (al_at(st, 3)).get("hpc"))
                else (
                    (al_equal(src, xcb_vn(st0, hp)) if al_truthy(xct_hp_fresh_p(v0)) else None)
                    if (not (v0 is None))
                    else None
                )
            )
            if (not (src is None))
            else None
        )
        st2 = xcb_set_vn(st, hp, xct_with_po(v, (0 if al_truthy(fresh) else None)), (("c" + str(idx)) if (vn is None) else vn))
        if al_truthy(fresh):
            return [al_at(st2, 0), al_at(st2, 1), al_at(st2, 2), map_del(al_at(st2, 3), "hpc")]
        else:
            return st2

# movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
# the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
def xcb_movzx8(st, d: int):
    e = (al_at(st, 3)).get(("lb" + str(d)))
    if (pairp(e) and (not (xcb_vn(st, d) is None)) and al_equal(head(e), xcb_vn(st, d))):
        return xct_zext(tail(e), 1)
    else:
        return xct_zext(xcb_reg(st, d), 8)

# Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
# neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
def xcb_step_unary(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if al_num_eq(op, 52):
        if (not al_num_eq(al, 1)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed cqo arity (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set(st, 2, xct_mk(xct_s(xcb_reg(st, 0)), 0, 0, None, True, None, None)), 0, None)
    elif (al_num_eq(op, 61) or
        al_num_eq(op, 62) or
        al_num_eq(op, 63) or
        al_num_eq(op, 64) or
        al_num_eq(op, 65) or
        al_num_eq(op, 66) or
        al_num_eq(op, 238)):
        if (not (al_num_eq(al, 2) and al_truthy(xav_reg_ok_p(nth(1, ins))))):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": invalid register in unary/mul/div op " + str(op) + " (fail closed)")
            ), st, 3, None)
        elif al_num_eq(op, 62):
            return (c, xcb_set(st, nth(1, ins), xct_not(xcb_reg(st, nth(1, ins)))), 0, None)
        elif al_num_eq(op, 61):
            a = xcb_reg(st, nth(1, ins))
            return (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_mk(xct_s(a), xct_lomask(xct_tz(a, 0)), 0, None, None, xct_mem_rs(a), None)), xct_s(a), None), 0, None)
        elif (al_num_eq(op, 63) or al_num_eq(op, 64)):
            a = xcb_reg(st, 0)
            b = xcb_reg(st, nth(1, ins))
            lo = xct_mul(a, b)
            hi = xct_data([a, b])
            return (c, xcb_set_flags(xcb_set(xcb_set(st, 0, lo), 2, hi), al_or(al_at(xcb_flags(st), 0), lambda: xct_s(hi)), None), 0, None)
        else:
            avs = [xcb_reg(st, 0), xcb_reg(st, 2), xcb_reg(st, nth(1, ins))]
            r0 = xct_data(avs)
            r = (xct_zext(r0, 32) if al_num_eq(op, 238) else r0)
            nm = ("div" if al_num_eq(op, 65) else ("idiv" if al_num_eq(op, 66) else "div-r32"))
            c1 = (
                xct_viol(c, (xcb_where(c, idx) + ": secret operand to variable-latency " + nm))
                if al_truthy(xct_s(r))
                else c
            )
            return (c1, xcb_set_flags(xcb_set(xcb_set(st, 0, r), 2, r), al_or(al_at(xcb_flags(st), 0), lambda: xct_s(r)), None), 0, None)
    elif al_num_eq(op, 77):
        d = nth(1, ins)
        s = nth(2, ins)
        imm = nth(3, ins)
        if ((not al_num_eq(al, 4)) or
            (not al_truthy(xav_reg_ok_p(d))) or
            (not al_truthy(xav_reg_ok_p(s))) or
            (not al_truthy(xav_i32_ok_p(imm)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": imul-rri operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            a = xcb_reg(st, s)
            no_ovf = ((al_bool((imm >= 0)) and al_bool((imm <= 8))) if al_truthy(xct_fx(a)) else None)
            res = (xct_shl_k(a, 3) if al_num_eq(imm, 8) else xct_mul(a, xct_const(imm)))
            return (c, xcb_set_flags(xcb_set(st, d, res), al_or(al_at(xcb_flags(st), 0), lambda: xct_s(a)), (["no-ovf"] if al_truthy(no_ovf) else (["pub-o"] if (not al_truthy(xct_s(a))) else None))), 0, None)
    elif (al_num_eq(op, 69) or al_num_eq(op, 78) or al_num_eq(op, 189) or al_num_eq(op, 139)):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_reg_ok_p(nth(2, ins))))):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": invalid register in bit-scan/popcnt op " + str(op) + " (fail closed)")
            ), st, 3, None)
        else:
            a = xcb_reg(st, nth(2, ins))
            if al_num_eq(op, 69):
                return (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_mk(xct_s(a), 65408, 0, True, True, None, None)), xct_s(a), None), 0, None)
            else:
                old = xcb_reg(st, nth(1, ins))
                r = (
                    xct_join(old, xct_mk(xct_s(a), 65408, 0, True, True, None, None))
                    if al_num_eq(xct_ko(a), 0)
                    else xct_mk(xct_s(a), 65408, 0, True, True, None, None)
                )
                return (c, xcb_set_flags(xcb_set(st, nth(1, ins), xct_with_s(r, al_or(xct_s(r), lambda: xct_s(a)))), al_or(al_at(xcb_flags(st), 0), lambda: xct_s(a)), None), 0, None)
    else:
        return xcb_step_rot(c, st, ins, idx)

# ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
# only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
# keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
def xcb_step_rot(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    d = nth(1, ins)
    bsw = (al_bool(al_num_eq(op, 138)) or al_bool(al_num_eq(op, 207)))
    cnt = (0 if al_truthy(bsw) else nth(2, ins))
    if ((not al_num_eq(al, (2 if al_truthy(bsw) else 3))) or
        (not al_truthy(xav_reg_ok_p(d))) or
        (not al_truthy(fixnump(cnt))) or
        (cnt < 0) or
        (cnt > 31)):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid register or rotate immediate out of 0..31 (fail closed)")
        ), st, 3, None)
    else:
        a = xcb_reg(st, d)
        st1 = xcb_set(st, d, xct_mk(xct_s(a), 0, 0, None, al_bool((not al_num_eq(op, 207))), xct_mem_rs(a), None))
        if (al_truthy(bsw) or al_num_eq((cnt & 31), 0)):
            return (c, st1, 0, None)
        else:
            return (c, xcb_set_flags(st1, al_or(al_at(xcb_flags(st), 0), lambda: xct_s(a)), None), 0, None)

# Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation.
def xcb_step_mem(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if (al_num_eq(op, 2) or
        al_num_eq(op, 38) or
        al_num_eq(op, 135) or
        al_num_eq(op, 143) or
        al_num_eq(op, 245) or
        al_num_eq(op, 261)):
        if (not al_num_eq(al, 4)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed GPR load arity (fail closed)")), st, 3, None)
        else:
            w = (8 if al_num_eq(op, 2) else (1 if al_num_eq(op, 38) else (4 if (al_num_eq(op, 135) or al_num_eq(op, 261)) else 2)))
            return xcb_ld_gpr(c, st, idx, nth(1, ins), nth(2, ins), -1, nth(3, ins), w, (al_bool(al_num_eq(op, 143)) or al_bool(al_num_eq(op, 261))))
    elif (al_num_eq(op, 40) or
        al_num_eq(op, 246) or
        al_num_eq(op, 42) or
        al_num_eq(op, 247) or
        al_num_eq(op, 44) or
        al_num_eq(op, 187) or
        al_num_eq(op, 120)):
        if (not (al_num_eq(al, 4) or al_num_eq(al, 5))):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed indexed GPR load arity (fail closed)")), st, 3, None)
        else:
            sc = (4 if (al_num_eq(op, 42) or al_num_eq(op, 120)) else (8 if al_num_eq(op, 44) else 1))
            w = (1 if al_num_eq(op, 40) else (2 if al_num_eq(op, 246) else (8 if (al_num_eq(op, 44) or al_num_eq(op, 187)) else 4)))
            return xcb_ld_gpr_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), sc, xcb_idx_disp(ins), w, al_bool(al_num_eq(op, 120)))
    elif (al_num_eq(op, 196) or al_num_eq(op, 197)):
        sc = nth(5, ins)
        if (not al_num_eq(al, 6)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed SSE SIB load arity (fail closed)")), st, 3, None)
        elif (not (al_truthy(fixnump(sc)) and (sc >= 0) and (sc <= 3))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid SIB scale in SSE load (fail closed)")), st, 3, None)
        else:
            return xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), al_wrap((1 << (sc & 63))), nth(4, ins), (8 if al_num_eq(op, 196) else 4), None, None)
    elif al_num_eq(op, 210):
        sc = nth(5, ins)
        kd = nth(6, ins)
        if (not al_num_eq(al, 7)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed vector SIB load arity (fail closed)")), st, 3, None)
        elif (not (al_truthy(fixnump(sc)) and
            (sc >= 0) and
            (sc <= 3) and
            al_truthy(fixnump(kd)) and
            (kd >= 0) and
            (kd <= 3))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid SIB scale or kind in vector load (fail closed)")), st, 3, None)
        else:
            return xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins), al_wrap((1 << (sc & 63))), nth(4, ins), xav_vsib_width(ins), None, al_bool((kd >= 2)))
    elif al_num_eq(op, 211):
        sc = nth(5, ins)
        kd = nth(6, ins)
        if (not (al_num_eq(al, 7) and
            al_truthy(fixnump(sc)) and
            (sc >= 0) and
            (sc <= 3) and
            al_truthy(fixnump(kd)) and
            (kd >= 0) and
            (kd <= 3))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid SIB scale or kind in vector store (fail closed)")), xcb_drop_sv(st), 3, None)
        else:
            return xcb_st_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), al_wrap((1 << (sc & 63))), nth(4, ins), xav_vsib_width(ins), nth(3, ins))
    elif al_truthy(xcb_xmm_load_w(op)):
        return xcb_ld_x(c, st, ins, idx)
    elif al_num_eq(op, 3):
        if (not al_num_eq(al, 4)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        else:
            return xcb_st_reg(c, st, idx, nth(1, ins), nth(2, ins), nth(3, ins))
    elif (al_num_eq(op, 39) or al_num_eq(op, 136) or al_num_eq(op, 144)):
        if (not al_num_eq(al, 4)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        else:
            return xcb_st_gpr(c, st, idx, nth(1, ins), -1, nth(2, ins), (1 if al_num_eq(op, 39) else (4 if al_num_eq(op, 136) else 2)), nth(3, ins))
    elif al_num_eq(op, 142):
        if ((not al_num_eq(al, 4)) or (not al_truthy(xav_i32_ok_p(nth(3, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": mov-mi64 immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            return xcb_st(c, st, idx, nth(1, ins), -1, nth(2, ins), 8, xct_const(nth(3, ins)))
    elif (al_num_eq(op, 41) or
        al_num_eq(op, 43) or
        al_num_eq(op, 248) or
        al_num_eq(op, 45) or
        al_num_eq(op, 188)):
        if (not (al_num_eq(al, 4) or al_num_eq(al, 5))):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed indexed GPR store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        else:
            sc = (4 if al_num_eq(op, 43) else (8 if al_num_eq(op, 45) else 1))
            w = (1 if al_num_eq(op, 41) else (4 if (al_num_eq(op, 43) or al_num_eq(op, 248)) else 8))
            return xcb_st_gpr_sc(c, st, idx, nth(1, ins), nth(2, ins), sc, xcb_idx_disp(ins), w, nth(3, ins))
    elif al_truthy(xcb_xmm_store_w(op)):
        if (not al_num_eq(al, 4)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed XMM/YMM store arity (fail closed)")), xcb_drop_sv(st), 3, None)
        else:
            return xcb_st_xmm(c, st, idx, nth(1, ins), -1, nth(2, ins), xcb_xmm_store_w(op), nth(3, ins))
    elif al_num_eq(op, 190):
        return xcb_step_rmw(c, st, ins, idx)
    else:
        return xcb_step_stack(c, st, ins, idx)

# `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
# add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
def xcb_step_rmw(c: XaiCfgMap, st, ins, idx: int):
    if (not al_num_eq(xav_list_len(ins), 6)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed read-modify-write arity (fail closed)")), st, 3, None)
    elif (not (al_truthy(fixnump(nth(5, ins))) and (nth(5, ins) >= 23) and (nth(5, ins) <= 27))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)")
        ), st, 3, None)
    elif (not al_truthy(xav_reg_ok_p(nth(3, ins)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid source register in read-modify-write (fail closed)")), st, 3, None)
    else:
        c2, av = xcb_load(c, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, None, idx)
        b = xcb_reg(st, nth(3, ins))
        r, src = xcb_alu(nth(5, ins), av, b)
        c3, st3 = xcb_store(c2, st, nth(1, ins), nth(2, ins), nth(4, ins), 8, r, idx)
        return (c3, xcb_set_flags(st3, al_or(xct_s(av), lambda: xct_s(b)), src), 0, None)

# Byte width of an XMM/YMM load opcode, or nil when op is not one.
def xcb_xmm_load_w(op: int):
    if (al_num_eq(op, 81) or al_num_eq(op, 97) or al_num_eq(op, 134) or al_num_eq(op, 171)):
        return 16
    elif (al_num_eq(op, 106) or al_num_eq(op, 121) or al_num_eq(op, 127)):
        return 32
    elif (al_num_eq(op, 114) or al_num_eq(op, 126)):
        return 4
    elif (al_num_eq(op, 95) or al_num_eq(op, 111)):
        return 8
    else:
        return None

# True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]).
def xcb_xmm_load_vex256_p(op: int) -> bool:
    return (
        al_bool(al_num_eq(op, 106)) or
        (
            al_bool(al_num_eq(op, 111)) or
            (
                al_bool(al_num_eq(op, 121)) or
                (
                    al_bool(al_num_eq(op, 126)) or
                    (al_bool(al_num_eq(op, 127)) or (al_bool(al_num_eq(op, 134)) or al_bool(al_num_eq(op, 171))))
                )
            )
        )
    )

# Byte width of an XMM/YMM store opcode, or nil when op is not one.
def xcb_xmm_store_w(op: int):
    if al_num_eq(op, 96):
        return 8
    elif al_num_eq(op, 115):
        return 4
    elif (al_num_eq(op, 98) or al_num_eq(op, 151)):
        return 16
    elif (al_num_eq(op, 107) or al_num_eq(op, 122) or al_num_eq(op, 128)):
        return 32
    else:
        return None

# XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
# Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
def xcb_ld_x(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    if (not al_num_eq(xav_list_len(ins), 4)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed XMM/YMM load arity (fail closed)")), st, 3, None)
    else:
        c2, st2, ctl, tgt = xcb_ld_xmm_sc(c, st, idx, nth(1, ins), nth(2, ins), -1, 1, nth(3, ins), xcb_xmm_load_w(op), None, xcb_xmm_load_vex256_p(op))
        if (al_num_eq(op, 134) and
            (not al_num_eq(ctl, 3)) and
            al_truthy(xct_s(xcb_reg(st2, al_wrap((16 + nth(1, ins))))))):
            return (xct_viol(c2, (xcb_where(c, idx) + ": secret operand to floating-point MIR opcode 134")), st2, ctl, tgt)
        else:
            return (c2, st2, ctl, tgt)

# GPR load helper (scale 1): writes the loaded value into GPR dst (0..15).
def xcb_ld_gpr(c: XaiCfgMap, st, idx: int, dst, b, ix, disp, w: int, signed_p: bool):
    return xcb_ld_gpr_sc(c, st, idx, dst, b, ix, 1, disp, w, signed_p)

# Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
# subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
def xcb_bind_stack_ld_vn(c: XaiCfgMap, st, dst, b, ix, disp, w: int, av, vn: str):
    so = (xct_so(xcb_reg(st, b)) if (al_num_eq(w, 8) and (ix < 0)) else None)
    off = (None if (so is None) else xcb_fx_add(so, disp))
    sp = (None if (off is None) else xcb_cur_sp(c, st))
    if ((not (off is None)) and
        al_num_eq((off & 7), 0) and
        al_truthy(xcb_active_slot_p(sp, off)) and
        (not al_truthy(xct_s(av))) and
        (xct_rs(av) is None) and
        (xct_so(av) is None)):
        ex = (al_at(st, 3)).get(("sv" + str(off)))
        if (pairp(ex) and (not (tail(ex) is None))):
            return xcb_set_vn(st, dst, av, tail(ex))
        else:
            return xcb_set_vn(xcb_set_slot_vn(st, sp, off, av, vn), dst, av, vn)
    else:
        return xcb_set_vn(st, dst, av, vn)

# Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
# Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
def xcb_ld_gpr_sc(c: XaiCfgMap, st, idx: int, dst, b, ix, sc: int, disp, w: int, signed_p: bool):
    if (not al_truthy(xav_reg_ok_p(dst))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid destination GPR register in load (fail closed)")), st, 3, None)
    else:
        jtlbl = (
            xcb_jtbl_load_lbl(c, st, b, ix)
            if (al_num_eq(sc, 8) and
                al_num_eq(w, 8) and
                (not al_truthy(signed_p)) and
                (ix >= 0) and
                al_equal(disp, 0) and
                al_truthy(xav_reg_ok_p(b)) and
                al_truthy(xav_reg_ok_p(ix)))
            else None
        )
        c2, av = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx)
        st1 = xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, xcb_fresh(idx))
        return (c2, (st1 if (jtlbl is None) else xcb_mark_jtt(st1, dst, jtlbl)), 0, None)

# Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE.
def xcb_ld_xmm_sc(c: XaiCfgMap, st, idx: int, xdst, b, ix, sc: int, disp, w: int, signed_p: bool, vex256_p: bool):
    if (not al_truthy(xav_reg_ok_p(xdst))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid destination XMM register in load (fail closed)")), st, 3, None)
    else:
        c2, av = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx)
        st1 = xcb_set_vn(st, al_wrap((16 + xdst)), av, xcb_fresh(idx))
        return (c2, (xcb_set_yh(st1, xdst, av) if al_truthy(vex256_p) else st1), 0, None)

# Store helper (scale 1).
def xcb_st(c: XaiCfgMap, st, idx: int, b, ix, disp, w: int, v):
    return xcb_st_sc(c, st, idx, b, ix, 1, disp, w, v)

# Scaled store helper writing v to [b + ix*sc + disp].
def xcb_st_sc(c: XaiCfgMap, st, idx: int, b, ix, sc: int, disp, w: int, v):
    c2, st2 = xcb_store_sc(c, st, b, ix, sc, disp, w, v, idx)
    return (c2, st2, 0, None)

# GPR store helper (scale 1) validating the source register index before reading it.
def xcb_st_gpr(c: XaiCfgMap, st, idx: int, b, ix, disp, w: int, src):
    return xcb_st_gpr_sc(c, st, idx, b, ix, 1, disp, w, src)

# Scaled GPR store helper validating the source register index before reading it.
def xcb_st_gpr_sc(c: XaiCfgMap, st, idx: int, b, ix, sc: int, disp, w: int, src):
    if (not al_truthy(xav_reg_ok_p(src))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid source register in store (fail closed)")), xcb_drop_sv(st), 3, None)
    else:
        return xcb_st_sc(c, st, idx, b, ix, sc, disp, w, xcb_reg(st, src))

# XMM/YMM store helper (scale 1) validating the source vector register index before reading it.
def xcb_st_xmm(c: XaiCfgMap, st, idx: int, b, ix, disp, w: int, xsrc):
    return xcb_st_xmm_sc(c, st, idx, b, ix, 1, disp, w, xsrc)

# Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128).
def xcb_st_xmm_sc(c: XaiCfgMap, st, idx: int, b, ix, sc: int, disp, w: int, xsrc):
    if (not al_truthy(xav_reg_ok_p(xsrc))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid source XMM register in store (fail closed)")), xcb_drop_sv(st), 3, None)
    else:
        return xcb_st_sc(c, st, idx, b, ix, sc, disp, w, (xcb_ymm(st, xsrc) if (w > 16) else xcb_reg(st, al_wrap((16 + xsrc)))))

# Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
# when storing a pure public scalar to an active aligned private stack slot via a public base register.
def xcb_st_reg(c: XaiCfgMap, st, idx: int, b, disp, src):
    if ((not al_truthy(xav_reg_ok_p(src))) or
        (not al_truthy(xav_reg_ok_p(b))) or
        (not al_truthy(xav_i32_ok_p(disp)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid register or memory displacement out of x86-64 i32 range (fail closed)")
        ), xcb_drop_sv(st), 3, None)
    else:
        v = xcb_reg(st, src)
        bv = xcb_reg(st, b)
        so = xct_so(bv)
        sp = xcb_sp(st)
        off = (None if (so is None) else xcb_fx_add(so, disp))
        can_vn = (
            (
                (
                    (
                        al_bool((not al_truthy(xct_s(v)))) and
                        (
                            al_bool((xct_rs(v) is None)) and
                            (al_bool((xct_so(v) is None)) and (al_bool((src >= 0)) and al_bool((src < 16))))
                        )
                    )
                    if al_truthy(xcb_active_slot_p(sp, off))
                    else None
                )
                if (not al_truthy(xct_s(bv)))
                else None
            )
            if (not (off is None))
            else None
        )
        vn0 = (xcb_vn(st, src) if al_truthy(can_vn) else None)
        vn = (xcb_fresh(idx) if (al_truthy(can_vn) and (vn0 is None)) else vn0)
        st0 = (xcb_set_vn(st, src, v, vn) if (al_truthy(can_vn) and (vn0 is None)) else st)
        c2, st2 = xcb_store_vn(c, st0, b, -1, disp, 8, v, vn, idx)
        return (c2, st2, 0, None)

# push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots).
def xcb_step_stack(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    sp = xcb_sp(st)
    if (sp is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": untracked stack pointer (fail closed)")), st, 3, None)
    elif (al_num_eq(op, 18) or al_num_eq(op, 20)):
        if (not al_num_eq(al, 2)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed push arity (fail closed)")), st, 3, None)
        elif (al_num_eq(op, 18) and (not al_truthy(xav_reg_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in push (fail closed)")), st, 3, None)
        elif (al_num_eq(op, 20) and (not al_truthy(xav_i32_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": push immediate out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            nsp = xcb_fx_sub(sp, 8)
            if (nsp is None):
                return (xct_viol(c, (xcb_where(c, idx) + ": push stack offset underflow (fail closed)")), st, 3, None)
            else:
                v = (xcb_reg(st, nth(1, ins)) if al_num_eq(op, 18) else xct_const(nth(1, ins)))
                st1 = xcb_set_sp(st, nsp)
                serr = xcb_alloca_spill_err(c, nsp, 8)
                if (sp > 0):
                    return (xct_viol(c, (xcb_where(c, idx) + ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(st1), 0, None)
                elif (not (serr is None)):
                    return (xct_viol(c, (xcb_where(c, idx) + ": " + serr)), xcb_drop_sv(st1), 0, None)
                else:
                    return (c, xcb_stack_store(st1, nsp, nsp, 8, v), 0, None)
    elif al_num_eq(op, 19):
        r = nth(1, ins)
        if ((not al_num_eq(al, 2)) or (not al_truthy(xav_reg_ok_p(r)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid register in pop (fail closed)")), st, 3, None)
        elif al_num_eq(r, 4):
            return (xct_viol(c, (xcb_where(c, idx) + ": pop rsp (unmodeled, fail closed)")), st, 3, None)
        else:
            nsp = xcb_fx_add(sp, 8)
            if (nsp is None):
                return (xct_viol(c, (xcb_where(c, idx) + ": pop stack offset overflow (fail closed)")), st, 3, None)
            else:
                v = xcb_slot(st, sp, sp)
                serr = xcb_alloca_spill_err(c, sp, 8)
                if (not (serr is None)):
                    return (xct_viol(c, (xcb_where(c, idx) + ": " + serr)), xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, xct_top()), nsp), 0, None)
                else:
                    return (c, xcb_kill_below_sp(xcb_set(xcb_set_sp(st, nsp), r, v), nsp), 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled MIR opcode " + str(op) + " (fail closed)")), st, 3, None)

# Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
# multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
# The key travels with the register map into callees (which read their extra arguments through it) and back with
# their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
# whether they wrote it, and is dropped at every runtime helper call.
def xcb_tc_key(off: int):
    if (al_num_eq(off, 216) or al_num_eq(off, 224) or al_truthy(xct_tc_val_slot_p(off))):
        return ("tc" + str(off))
    else:
        return None

# Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers.
def xcb_tc_path_store(st, off: int, v):
    k = xcb_tc_key(off)
    if (k is None):
        return st
    else:
        return [map_put(al_at(st, 0), k, v), al_at(st, 1), al_at(st, 2), al_at(st, 3)]

# Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
# 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
# it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
def xcb_tc_gs_store(c: XaiCfgMap, off: int, w: int, v) -> XaiCfgMap:
    d = (
        v
        if (al_num_eq((off & 7), 0) and al_num_eq(w, 8))
        else xct_mk(xct_s(v), 0, 0, None, None, xct_span_rs(xct_mem_rs(v), off), None)
    )
    return xav_list_fold(
        (lambda acc, s: map_put(acc, "gs", map_put(acc.get("gs"), s, xct_join(acc.get("gs").get(s), d)))),
        c,
        xcb_span(off, w)
    )

# True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
# code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
def xct_tc_self_overlap_p(off: int, w: int) -> bool:
    return (al_bool((off < 8)) and al_bool((al_wrap((off + w)) > 0)))

# TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
# treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
# address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
# TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
# secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
# public value, whose taint the slot keeps for every reader.
def xcb_tc_store_check(c: XaiCfgMap, tco, w: int, v, where: str) -> XaiCfgMap:
    c0 = (
        xct_viol(c, (where + ": store outside the 128 KiB thread-context block (fail closed)"))
        if ((not (tco is None)) and (not al_truthy(xct_tc_in_block_p(tco, w))))
        else c
    )
    c1 = (
        xct_viol(c0, (where + ": store overlapping the TCB self-pointer word [0, 8) (fail closed)"))
        if ((not (tco is None)) and al_truthy(xct_tc_self_overlap_p(tco, w)))
        else c0
    )
    c2 = (
        xct_viol(
            c1,
            (where + ": stack address stored into the thread control block outside the multi-value marker word 224")
        )
        if ((not (xct_so(v) is None)) and (not (al_equal(tco, 224) and al_num_eq(w, 8))))
        else c1
    )
    fix_ok = (
        (
            al_or(
                xct_tc_fix_slot_p(tco, v),
                lambda: (al_bool((not al_truthy(xct_s(v)))) if al_truthy(xct_tc_val_slot_p(tco)) else None)
            )
            if al_num_eq(w, 8)
            else None
        )
        if (not (tco is None))
        else None
    )
    if (al_truthy(xct_reach_taint(c2, v)) and (not al_truthy(fix_ok))):
        return xct_viol(c2, (where + ": secret store into the thread control block"))
    else:
        return c2

# Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
# unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
# into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
# forgets "tcself", so a later `mov r, gs:[0]` fails closed.
def xcb_tc_store_path(st, tco, w: int, v):
    if ((tco is None) or al_truthy(xct_tc_self_overlap_p(tco, w))):
        return xcb_drop_tc(st)
    elif (al_num_eq((tco & 7), 0) and al_num_eq(w, 8)):
        return xcb_tc_path_store(st, tco, v)
    else:
        return xcb_drop_tc_words(st)

# Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
# the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
# (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
# so every word read from it, tracked or not, is widened (xct-tc-widen).
def xcb_tc_path_load(c: XaiCfgMap, st, off: int, where: str):
    k = xcb_tc_key(off)
    v = (None if (k is None) else (al_at(st, 0)).get(k))
    if ((not (v is None)) and (not al_truthy(xct_top_like_p(v)))):
        return (c, v)
    else:
        c1, gv = xct_tc_load(c, off, where)
        return (c1, xct_tc_widen(gv))

# Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
# (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
# still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
# range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
def xct_tc_widen(v):
    return xct_mk(xct_s(v), 0, 0, None, None, xct_mem_rs(v), None)

# Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
# its prologue reloads them exactly (the "gs" fallback is widened).
def xcb_seed_tc_args(st, avs: list[Any], i: int, nreg: int):
    if (avs is None):
        return st
    elif (i < nreg):
        return xcb_seed_tc_args(st, tail(avs), al_wrap((i + 1)), nreg)
    else:
        return xcb_seed_tc_args(xcb_tc_path_store(st, al_wrap((512 + al_wrap((8 * al_wrap((i - nreg)))))), head(avs)), tail(avs), al_wrap((i + 1)), nreg)

# True when v carries no more information than fail-closed top (what a join with a path lacking the key yields).
def xct_top_like_p(v) -> bool:
    return (
        (
            al_bool(al_num_eq(xct_kz(v), 0)) and
            (
                al_bool(al_num_eq(xct_ko(v), 0)) and
                (al_bool((not (xct_rs(v) is None))) and al_bool(("unk" in xct_rs(v))))
            )
        )
        if al_truthy(xct_s(v))
        else None
    )

# Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
# (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
def xcb_drop_tc(st):
    return [
        xav_list_fold(
            (lambda acc, k: (map_del(acc, k) if (stringp(k) and al_truthy(xav_str_starts_with_p(k, "tc"))) else acc)),
            al_at(st, 0),
            map_keys(al_at(st, 0))
        ),
        al_at(st, 1),
        al_at(st, 2),
        al_at(st, 3)
    ]

# Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
# outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
def xcb_drop_tc_words(st):
    sv = (al_at(st, 0)).get("tcself")
    st2 = xcb_drop_tc(st)
    if (sv is None):
        return st2
    else:
        return [map_put(al_at(st2, 0), "tcself", sv), al_at(st2, 1), al_at(st2, 2), al_at(st2, 3)]

# GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
# gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
def xcb_step_global(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if al_num_eq(op, 70):
        if ((not al_num_eq(al, 3)) or
            (not al_truthy(xav_reg_ok_p(nth(1, ins)))) or
            (not al_truthy(xav_i32_ok_p(nth(2, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": gs load operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            c1, v = xcb_tc_load_w(c, st, nth(2, ins), 8, None, xcb_where(c, idx))
            return (c1, xcb_set_vn(st, nth(1, ins), v, xcb_fresh(idx)), 0, None)
    elif (al_num_eq(op, 71) or al_num_eq(op, 150)):
        off = nth(1, ins)
        s2 = nth(2, ins)
        if ((not al_num_eq(al, 3)) or
            (not al_truthy(xav_i32_ok_p(off))) or
            al_truthy((
                al_bool((not al_truthy(xav_reg_ok_p(s2))))
                if al_num_eq(op, 71)
                else al_bool((not al_truthy(xav_i32_ok_p(s2))))
            ))):
            return (xct_viol(c, (xcb_where(c, idx) + ": gs store operand out of x86-64 i32 range (fail closed)")), st, 3, None)
        else:
            v = (xcb_reg(st, s2) if al_num_eq(op, 71) else xct_const(s2))
            return (xcb_tc_gs_store(xcb_tc_store_check(c, off, 8, v, xcb_where(c, idx)), off, 8, v), xcb_tc_store_path(st, off, 8, v), 0, None)
    elif (al_num_eq(op, 15) or al_num_eq(op, 16) or al_num_eq(op, 180)):
        if (not (al_num_eq(al, 3) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_lbl_operand_ok_p(nth(2, ins))))):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": invalid x86-64 global operand in op " + str(op) + " (fail closed)")
            ), st, 3, None)
        elif al_num_eq(op, 15):
            r = nth(1, ins)
            lbl = nth(2, ins)
            st1 = xcb_set_vn(st, r, xct_ptr_av(("g:" + str(lbl)), "obj"), xcb_fresh(idx))
            return (c, (xcb_mark_jtb(st1, r, lbl) if al_truthy(xcb_fn_has_jtbl_p(c, lbl)) else st1), 0, None)
        elif al_num_eq(op, 16):
            return (c, xcb_set_vn(st, nth(1, ins), xct_cell_load_av(c, nth(2, ins)), xcb_fresh(idx)), 0, None)
        else:
            s, fx = xct_rg_read_loop(c, [("g:" + str(nth(2, ins)))], None, None, True)
            return (c, xcb_set_vn(st, al_wrap((nth(1, ins) + 16)), xct_mk(s, 0, 0, None, fx, xct_unk_rs(), None), xcb_fresh(idx)), 0, None)
    elif (not (al_num_eq(al, 3) and
        al_truthy(xav_lbl_operand_ok_p(nth(1, ins))) and
        al_truthy(xav_reg_ok_p(nth(2, ins))))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid x86-64 global operand in op " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        return (xct_rg_write_loop(
            c,
            [("g:" + str(nth(1, ins)))],
            None,
            xct_store_taint(c, xcb_reg(st, nth(2, ins))),
            None
        ), st, 0, None)

# Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode.
def xcb_simd_op_err(op: int, ins: list[Any]) -> str | None:
    al = xav_list_len(ins)
    r1 = nth(1, ins)
    r2 = nth(2, ins)
    r3 = nth(3, ins)
    ok = (
        ((
            ((al_bool((r2 >= 0)) and al_bool((r2 <= 255))) if al_truthy(fixnump(r2)) else None)
            if al_num_eq(al, 3)
            else None
        ) if al_num_eq(op, 220) else ((
            (
                (al_bool(al_num_eq(r3, 0)) if al_truthy(fixnump(r3)) else None)
                if al_truthy(xav_reg_ok_p(r2))
                else None
            )
            if al_num_eq(al, 4)
            else None
        ) if al_num_eq(op, 226) else ((
            (
                ((al_bool(al_num_eq(r3, 0)) or al_bool(al_num_eq(r3, 1))) if al_truthy(fixnump(r3)) else None)
                if al_truthy(xav_reg_ok_p(r2))
                else None
            )
            if al_num_eq(al, 4)
            else None
        ) if al_num_eq(op, 258) else ((
            (
                (
                    (
                        (al_bool(al_num_eq(nth(4, ins), 0)) or al_bool(al_num_eq(nth(4, ins), 1)))
                        if al_truthy(fixnump(nth(4, ins)))
                        else None
                    )
                    if al_truthy(xav_reg_ok_p(r3))
                    else None
                )
                if al_truthy(xav_reg_ok_p(r2))
                else None
            )
            if al_num_eq(al, 5)
            else None
        ) if al_num_eq(op, 257) else ((
            (
                ((al_bool((r3 >= 0)) and al_bool((r3 <= 255))) if al_truthy(fixnump(r3)) else None)
                if al_truthy(xav_reg_ok_p(r2))
                else None
            )
            if al_num_eq(al, 4)
            else None
        ) if (al_num_eq(op, 112) or
            al_num_eq(op, 155) or
            al_num_eq(op, 157) or
            al_num_eq(op, 221) or
            al_num_eq(op, 223) or
            al_num_eq(op, 239) or
            al_num_eq(op, 253) or
            al_num_eq(op, 254) or
            al_num_eq(op, 255) or
            al_num_eq(op, 262) or
            al_num_eq(op, 265)) else ((
            (xav_reg_ok_p(r3) if al_truthy(xav_reg_ok_p(r2)) else None)
            if (al_num_eq(al, 4) or (al_num_eq(al, 5) and al_equal(nth(4, ins), 0)))
            else None
        ) if (al_num_eq(op, 110) or al_num_eq(op, 125)) else (((xav_reg_ok_p(r3) if al_truthy(xav_reg_ok_p(r2)) else None) if al_num_eq(al, 4) else None) if (al_truthy(xcb_fma_p(op)) or al_truthy(xcb_simd_three_p(op))) else (xav_reg_ok_p(r2) if al_num_eq(al, 3) else None))))))))
        if al_truthy(xav_reg_ok_p(r1))
        else None
    )
    if al_truthy(ok):
        return None
    else:
        return ("invalid x86-64 SIMD operand in op " + str(op) + " (fail closed)")

# True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero).
def xcb_simd_vex128_p(op: int, ins: list[Any]) -> bool:
    return (
        al_bool(al_num_eq(op, 112)) or
        (
            al_bool(al_num_eq(op, 161)) or
            (
                al_bool(al_num_eq(op, 162)) or
                (
                    al_bool(al_num_eq(op, 215)) or
                    (
                        al_bool(al_num_eq(op, 216)) or
                        (
                            al_bool(al_num_eq(op, 225)) or
                            (
                                al_bool(al_num_eq(op, 226)) or
                                (
                                    al_bool(al_num_eq(op, 258)) or
                                    (
                                        al_bool(al_num_eq(op, 259)) or
                                        (
                                            (al_bool(al_num_eq(op, 110)) or al_bool(al_num_eq(op, 125))) and
                                            (al_bool(al_num_eq(xav_list_len(ins), 5)) and al_equal(nth(4, ins), 0))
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

# True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm).
def xcb_simd_vex256_p(op: int, ins: list[Any]) -> bool:
    return (
        al_or(
            xcb_simd_three_p(op),
            lambda: xav_list_any_p(
                (lambda x: al_bool(al_num_eq(x, op))),
                [133, 164, 165, 166, 167, 173, 214, 253, 254, 255, 256, 265]
            )
        )
        if (not al_truthy(xcb_simd_vex128_p(op, ins)))
        else None
    )

# Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources).
def xcb_simd_read(st, op: int, ins: list[Any]) -> list[Any]:
    x1 = nth(1, ins)
    d = al_wrap((16 + nth(1, ins)))
    x2 = nth(2, ins)
    v256 = xcb_simd_vex256_p(op, ins)
    if (al_num_eq(op, 79) or al_num_eq(op, 259)):
        return [xcb_reg(st, x2)]
    elif al_num_eq(op, 132):
        return [xcb_ymm(st, x2)]
    elif (al_num_eq(op, 80) or al_num_eq(op, 84) or al_num_eq(op, 93) or al_num_eq(op, 260)):
        return [xcb_reg(st, al_wrap((16 + x2)))]
    elif (al_num_eq(op, 112) or al_num_eq(op, 258)):
        return [(xcb_reg(st, al_wrap((16 + x2))) if al_num_eq((nth(3, ins) & 1), 0) else xcb_yh(st, x2))]
    elif al_num_eq(op, 92):
        return [xcb_reg(st, d), xcb_reg(st, x2)]
    elif al_num_eq(op, 94):
        return [xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, d)]
    elif (al_num_eq(op, 152) or
        al_num_eq(op, 133) or
        al_num_eq(op, 165) or
        al_num_eq(op, 166) or
        al_num_eq(op, 167) or
        al_num_eq(op, 173) or
        al_num_eq(op, 225) or
        al_num_eq(op, 226) or
        al_num_eq(op, 256)):
        return [xcb_reg(st, al_wrap((16 + x2)))]
    elif (al_num_eq(op, 164) or
        al_num_eq(op, 214) or
        al_num_eq(op, 253) or
        al_num_eq(op, 254) or
        al_num_eq(op, 255) or
        al_num_eq(op, 265)):
        return [xcb_ymm(st, x2)]
    elif al_num_eq(op, 220):
        return [xcb_reg(st, d)]
    elif al_num_eq(op, 257):
        return [xcb_ymm(st, x2), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
    elif al_truthy(xcb_fma_p(op)):
        if al_truthy(v256):
            return [xcb_ymm(st, x1), xcb_ymm(st, x2), xcb_ymm(st, nth(3, ins))]
        else:
            return [xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
    elif al_truthy(xcb_simd_three_p(op)):
        if al_truthy(v256):
            return [xcb_ymm(st, x2), xcb_ymm(st, nth(3, ins))]
        else:
            return [xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, al_wrap((16 + nth(3, ins))))]
    elif al_num_eq(op, 158):
        return [xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2))), xcb_reg(st, 16)]
    else:
        return [xcb_reg(st, d), xcb_reg(st, al_wrap((16 + x2)))]

# Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
# legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
def xcb_simd_write(st, op: int, ins: list[Any], avs: list[Any], r):
    x1 = nth(1, ins)
    d = al_wrap((16 + nth(1, ins)))
    if al_num_eq(op, 91):
        return xcb_set_flags(st, xct_s(r), None)
    elif (al_num_eq(op, 80) or al_num_eq(op, 260)):
        return xcb_set(st, x1, head(avs))
    elif (al_num_eq(op, 84) or al_num_eq(op, 93) or al_num_eq(op, 132)):
        return xcb_set(st, x1, r)
    elif al_num_eq(op, 94):
        return xcb_set(st, d, xct_join(head(avs), nth(1, avs)))
    elif (al_num_eq(op, 79) or al_num_eq(op, 152)):
        return xcb_set(st, d, head(avs))
    elif al_num_eq(op, 259):
        return xcb_set_ymm(st, x1, head(avs), xct_const(0))
    elif al_num_eq(op, 164):
        return xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(2, ins)))), xcb_yh(st, nth(2, ins)))
    elif al_num_eq(op, 257):
        if al_num_eq(nth(4, ins), 0):
            return xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(3, ins)))), xcb_yh(st, nth(2, ins)))
        else:
            return xcb_set_ymm(st, x1, xcb_reg(st, al_wrap((16 + nth(2, ins)))), xcb_reg(st, al_wrap((16 + nth(3, ins)))))
    elif (al_num_eq(op, 113) and al_num_eq(nth(2, ins), nth(3, ins))):
        return xcb_set_ymm(st, x1, xct_const(0), xct_const(0))
    elif al_truthy(xcb_simd_vex128_p(op, ins)):
        return xcb_set_ymm(st, x1, r, xct_const(0))
    elif al_truthy(xcb_simd_vex256_p(op, ins)):
        return xcb_set_ymm(st, x1, r, r)
    else:
        return xcb_set(st, d, r)

# SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink.
def xcb_step_simd(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    serr = xcb_simd_op_err(op, ins)
    if (not (serr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + serr)), st, 3, None)
    else:
        fl = xcb_simd_float_p(op)
        avs = xcb_simd_read(st, op, ins)
        r = xct_data(avs)
        c1 = (
            xct_viol(c, (xcb_where(c, idx) + ": secret operand to floating-point MIR opcode " + str(op)))
            if (al_truthy(fl) and al_truthy(xct_s(r)))
            else c
        )
        return (c1, xcb_simd_write(st, op, ins, avs, r), 0, None)

# Floating-point SIMD opcodes (variable latency on subnormals/division).
def xcb_simd_float_p(op: int) -> bool:
    return xav_list_any_p(
        (lambda x: al_bool(al_num_eq(x, op))),
        [
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            93,
            99,
            100,
            108,
            109,
            110,
            116,
            117,
            118,
            119,
            123,
            124,
            125,
            161,
            162,
            167,
            169,
            170,
            175,
            176,
            194,
            198,
            200,
            201,
            202,
            203,
            208,
            209,
            212,
            213,
            214,
            215,
            216,
            223,
            225,
            226,
            184,
            185,
            262
        ]
    )

# Fused multiply-add forms, which also read their destination.
def xcb_fma_p(op: int) -> bool:
    return xav_list_any_p((lambda x: al_bool(al_num_eq(x, op))), [110, 125, 161, 162, 175, 176, 215, 216])

# Three-operand AVX forms (dst, src1, src2).
def xcb_simd_three_p(op: int) -> bool:
    return xav_list_any_p(
        (lambda x: al_bool(al_num_eq(x, op))),
        [
            108,
            109,
            110,
            113,
            123,
            124,
            125,
            129,
            130,
            131,
            161,
            162,
            172,
            174,
            175,
            176,
            212,
            213,
            249,
            250,
            251,
            252,
            257,
            264
        ]
    )

# Modeled SIMD register opcodes.
def xcb_simd_op_p(op: int) -> bool:
    return al_or(
        xcb_simd_float_p(op),
        lambda: al_or(
            xcb_simd_three_p(op),
            lambda: xav_list_any_p(
                (lambda x: al_bool(al_num_eq(x, op))),
                [
                    79,
                    80,
                    82,
                    83,
                    84,
                    85,
                    94,
                    101,
                    102,
                    112,
                    132,
                    133,
                    152,
                    153,
                    154,
                    155,
                    156,
                    157,
                    158,
                    159,
                    160,
                    164,
                    165,
                    166,
                    168,
                    173,
                    179,
                    181,
                    192,
                    193,
                    195,
                    199,
                    204,
                    205,
                    206,
                    217,
                    218,
                    219,
                    220,
                    221,
                    222,
                    224,
                    239,
                    240,
                    241,
                    242,
                    253,
                    254,
                    255,
                    256,
                    258,
                    259,
                    260,
                    265
                ]
            )
        )
    )

# Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9).
def xcb_arg_avs(st) -> list[Any]:
    return [xcb_reg(st, 7), xcb_reg(st, 6), xcb_reg(st, 2), xcb_reg(st, 1), xcb_reg(st, 8), xcb_reg(st, 9)]

# Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top.
def xcb_clobber(st, mask: int, base: int, r: int):
    if (r >= 16):
        return st
    elif al_num_eq(((mask >> (r & 63)) & 1), 1):
        st1 = xcb_set(st, al_wrap((base + r)), xct_top())
        return xcb_clobber((xcb_set_yh(st1, r, xct_top()) if al_num_eq(base, 16) else st1), mask, base, al_wrap((r + 1)))
    else:
        return xcb_clobber(st, mask, base, al_wrap((r + 1)))

# Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public.
# local
def xcb_wr_slow_tc_check(c: XaiCfgMap, st, offs: list[Any], where: str, sec: bool):
    if (offs is None):
        return (c, sec)
    else:
        c1, v = xcb_tc_load_w(c, st, head(offs), 8, None, where)
        s = al_bool((not (xct_s(v) is None)))
        c2 = (
            xct_viol(
                c1,
                (where + ": secret thread-context word gs:[" + str(head(offs)) + "] read by rt_x64_wr_slow")
            )
            if al_truthy(s)
            else c1
        )
        return xcb_wr_slow_tc_check(c2, st, tail(offs), where, (sec if al_truthy(sec) else s))

# True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
# freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
# pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
# never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
# metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
# runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
# `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
# local
def xcb_wr_slow_id_sec(c: XaiCfgMap, id: str) -> bool:
    fv = xct_fld_load(c, [id], 0, 8)
    if (not (fv is None)):
        return al_bool((not ((not al_truthy(xct_s(fv))) and (not al_num_eq((xct_kz(fv) & 4), 0)))))
    elif al_equal(id, "const"):
        return None
    else:
        r = xct_rg_get(c, id)
        dm = c.get("dhdr")
        if (al_truthy(xct_meta_kind_p(al_at(r, 3))) and
            (not al_truthy(c.get("unkwr"))) and
            (not al_truthy(c.get("unkdhdr"))) and
            (not ((not (dm is None)) and (id in dm)))):
            return al_bool((not (al_at(r, 0) is None)))
        else:
            return True

# Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
# requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
# public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
# `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
# Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
# on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
# only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
# local
def xcb_rt_wr_slow(c: XaiCfgMap, st, idx: int):
    where = xcb_where(c, idx)
    obj = xcb_reg(st, 10)
    c1 = xct_need_pub(c, obj, "object pointer in r10 passed to rt_x64_wr_slow", where)
    c2 = (
        c1
        if (xct_so(obj) is None)
        else xct_viol(c1, (where + ": stack address in r10 passed to rt_x64_wr_slow (fail closed)"))
    )
    c3, tc_sec = xcb_wr_slow_tc_check(c2, st, [65488, 65496, 320, 40, 56], where, None)
    hdr_sec = (
        True
        if (not al_equal(xct_po(obj), 0))
        else xav_list_any_p((lambda id: xcb_wr_slow_id_sec(c3, id)), xct_base_ids(obj))
    )
    c4 = (
        xct_viol(
            c3,
            (where + ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow")
        )
        if al_truthy(hdr_sec)
        else c3
    )
    sec = (True if (not (xct_s(obj) is None)) else (tc_sec if al_truthy(tc_sec) else hdr_sec))
    r10_out = xct_mk(sec, 65534, 0, True, True, None, None)
    r11_out = xct_mk(sec, 0, 0, None, None, xct_mem_rs(obj), None)
    st1 = xcb_set(xcb_set(st, 10, r10_out), 11, r11_out)
    return (c4, xcb_set_flags(st1, sec, None))

# Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
# Level B (no blind whitelist), whatever the apparent register taint.
def xcb_rt_call(c: XaiCfgMap, st, name: str, idx: int):
    if al_equal(name, "rt_x64_wr_slow"):
        return xcb_rt_wr_slow(c, st, idx)
    else:
        where = xcb_where(c, idx)
        c0 = xcb_rt_self_check(c, st, name, idx)
        base_args = xcb_arg_avs(st)
        site = (c.get("fn") + "@" + str(idx))
        c1, args = (
    lambda nex:
        (xcb_rt_load_extra(c0, st, 0, nex, where, base_args) if (nex > 0) else (c0, base_args))
)(xcb_rt_extra_arg_n(name, "x64"))
        c2, r, handled = xct_rt_apply(c1, name, args, site, where)
        if (not al_truthy(handled)):
            return (xct_viol(c2, (where + ": call to unaudited runtime helper " + name + " (fail closed)")), None)
        elif (r is None):
            return (c2, None)
        else:
            gset0, gclr, xset, xclr = xav_call_clobber_masks(name, c.get("rt"), {})
            kind = xct_rt_kind(name)
            gset = ((gset0 | 4038) if (al_equal(kind, "unbox") or al_equal(kind, "box")) else gset0)
            st2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(st), gset, 0, 0), xset, 16, 0)
            c3, st3 = xcb_rt_unk_write(c2, st2, name, args, where)
            c4, st4, r4 = xcb_rt_consume(c3, st3, name, args, r, site, where)
            return (c4, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(st4, 0, r4), True, None), xcb_sp(st4))))

# x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
# access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
# gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
def xcb_rt_self_check(c: XaiCfgMap, st, name: str, idx: int) -> XaiCfgMap:
    sv = (al_at(st, 0)).get("tcself")
    if ((not (sv is None)) and (not al_truthy(xct_top_like_p(sv)))):
        return c
    else:
        return xct_viol(
            c,
            (xcb_where(c, idx) + ": runtime helper " + name + " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)")
        )

# Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
# transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
def xcb_rt_write_av(name: str, args: list[Any]):
    kind = xct_rt_kind(name)
    if al_equal(kind, "vset"):
        return xct_arg(args, 2)
    elif al_equal(kind, "sbpush"):
        return xct_arg(args, 1)
    elif (al_truthy(xav_str_starts_with_p(name, "rt_fbip_")) and
        (al_equal(kind, "vntt") or
            al_equal(kind, "vpqmul") or
            al_equal(kind, "vecc") or
            al_equal(kind, "sbstr") or
            al_equal(kind, "sbpush-str") or
            al_equal(kind, "sbpush-slice") or
            al_equal(kind, "argon2-fill") or
            al_equal(kind, "sslot-seal-into") or
            al_equal(kind, "sslot-open-into") or
            al_equal(kind, "sslot-quic-seal") or
            al_equal(kind, "sslot-quic-open"))):
        return xct_sec()
    else:
        return None

# A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
# unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
# offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
# any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
# region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
# pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
def xcb_rt_unk_write(c: XaiCfgMap, st, name: str, args: list[Any], where: str):
    v = xcb_rt_write_av(name, args)
    a0 = xct_arg(args, 0)
    if (v is None):
        return (c, st)
    elif al_truthy(xca_tc_p(a0)):
        c1 = xcb_tc_store_check(c, None, 8, v, where)
        return xcb_unk_store(xct_rg_write_loop(c1, ["unk"], None, xct_store_taint(c1, v), None), st, v)
    elif al_truthy(xav_list_any_p((lambda id: al_equal(id, "unk")), xct_base_ids(a0))):
        return xcb_unk_store(c, st, v)
    else:
        return (c, st)

# After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
# now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
# pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
# holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
# pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
# fails closed. Every other helper returns st and r unchanged.
def xcb_rt_consume(c: XaiCfgMap, st, name: str, args: list[Any], r, site: str, where: str):
    if (not al_equal(name, "rt_fbip_strbuf_to_str")):
        return (c, st, r)
    else:
        all = xct_base_ids(xct_arg(args, 0))
        ids = xav_list_fold(
            (lambda acc, id: (acc if (al_equal(id, "unk") or al_equal(id, "tcb")) else cons(id, acc))),
            None,
            all
        )
        rs = xav_list_fold(
            (lambda acc, id: (acc if al_truthy(xav_list_any_p((lambda d: al_equal(d, id)), ids)) else map_put(acc, id, True))),
            map_put({}, site, True),
            map_keys(xct_rs(r))
        )
        return (xcb_dangle_fld((
            xct_viol(c, (where + ": " + name + " consumes a builder of unattributed region (fail closed)"))
            if al_truthy(xav_list_any_p((lambda id: al_equal(id, "unk")), all))
            else c
        ), ids), xcb_sbfree_add(xcb_dangle(st, ids), ids), xct_with_rs(r, rs, None))

# Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
# the unattributed region, so a load through it reads secret and a store through it may reach anything.
def xcb_dangle(st, ids: XaiStrList):
    if (ids is None):
        return st
    else:
        return [xcb_dangle_map(al_at(st, 0), ids), al_at(st, 1), xcb_dangle_map(al_at(st, 2), ids), al_at(st, 3)]

# Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
# c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
# every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
def xcb_dangle_fld(c: XaiCfgMap, ids: XaiStrList) -> XaiCfgMap:
    if (ids is None):
        return c
    else:
        return xav_list_fold(
            (lambda acc, id: (
                acc
                if (not al_truthy(xct_fld_live_p(acc, id)))
                else (
                    lambda m:
                        (
                            lambda m2:
                                (
                                    acc
                                    if al_equal(xcb_ser_map(m), xcb_ser_map(m2))
                                    else map_put(map_put(acc, "fld", map_put(acc.get("fld"), id, m2)), "sver", al_wrap((al_map_get_or(acc, "sver", 0) + 1)))
                                )
                        )(xcb_dangle_map(m, ids))
                )(acc.get("fld").get(id))
            )),
            c,
            map_keys(c.get("fld"))
        )

# xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer.
def xcb_dangle_map(m: XctAmap, ids: XaiStrList) -> XctAmap:
    return xav_list_fold(
        (lambda acc, k: (
            lambda v:
                (
                    map_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), xct_so(v)))
                    if ((not al_equal(k, "sbfree")) and
                        (not (xct_rs(v) is None)) and
                        al_truthy(xav_list_any_p((lambda id: (al_equal(id, "unk") or al_bool((id in xct_rs(v))))), ids)))
                    else acc
                )
        )(m.get(k))),
        m,
        map_keys(m)
    )

# Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
# region set, so a join is the union.
def xcb_sbfree0():
    return xct_mk(None, 0, 0, None, None, map_put({}, "-", True), None)

# The regions of st's "sbfree" set, "-" excluded.
def xcb_sbfree_ids(st) -> XaiStrList:
    v = (al_at(st, 0)).get("sbfree")
    if (v is None):
        return None
    else:
        return xav_list_fold(
            (lambda acc, id: (acc if al_equal(id, "-") else cons(id, acc))),
            None,
            map_keys(xct_rs(v))
        )

# Add regions ids to st's "sbfree" set.
def xcb_sbfree_add(st, ids: XaiStrList):
    if (ids is None):
        return st
    else:
        v = al_map_get_or(al_at(st, 0), "sbfree", xcb_sbfree0())
        return [
            map_put(al_at(st, 0), "sbfree", xct_with_rs(v, xav_list_fold((lambda acc, id: map_put(acc, id, True)), xct_rs(v), ids), None)),
            al_at(st, 1),
            al_at(st, 2),
            al_at(st, 3)
        ]

# Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows.
def xcb_fx_add(a, b) -> int | None:
    if ((not al_truthy(fixnump(a))) or (not al_truthy(fixnump(b)))):
        return None
    elif (b >= 0):
        if (a <= al_wrap((1152921504606846975 - b))):
            return al_wrap((a + b))
        else:
            return None
    else:
        if (a >= al_wrap((-1152921504606846976 - b))):
            return al_wrap((a + b))
        else:
            return None

# Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows.
def xcb_fx_sub(a, b) -> int | None:
    if ((not al_truthy(fixnump(a))) or (not al_truthy(fixnump(b)))):
        return None
    elif (b >= 0):
        if (a >= al_wrap((-1152921504606846976 + b))):
            return al_wrap((a - b))
        else:
            return None
    else:
        if (a <= al_wrap((1152921504606846975 + b))):
            return al_wrap((a - b))
        else:
            return None

# Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
# caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
def xcb_rebase(m: XctAmap, delta, floor) -> XctAmap:
    return xav_list_fold(
        (lambda acc, k: (
            lambda v:
                (
                    lambda so:
                        (
                            map_put(acc, k, v)
                            if (so is None)
                            else (
                                lambda nso:
                                    (
                                        map_put(acc, k, xct_with_rs(v, xct_rs_add_unk(xct_rs(v)), None))
                                        if ((nso is None) or ((not (floor is None)) and (nso < floor)))
                                        else map_put(acc, k, xct_with_rs(v, xct_rs(v), nso))
                                    )
                            )(xcb_fx_add(so, delta))
                        )
                )(xct_so(v))
        )(m.get(k))),
        {},
        map_keys(m)
    )

# Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
# offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
# (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
# The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
# them in this frame's slots (its registers come back retired) and join this activation's set.
def xcb_user_call(c: XaiCfgMap, st, lbl: str, entry_off: int, tail_p: bool, idx: int):
    neg_off = xcb_fx_sub(0, entry_off)
    if (neg_off is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": call stack offset overflow (fail closed)")), None)
    else:
        spk = al_map_get_or(c, "spreg", 4)
        sp = xct_so(xcb_reg(st, spk))
        st_live = xcb_kill_below_sp(st, sp)
        cregs = xcb_rebase(al_at(st, 0), neg_off, None)
        cst = [
            map_put(map_put(cregs, spk, xct_mk(None, 0, 0, None, None, None, 0)), "sbfree", xcb_sbfree0()),
            [True, None, None],
            {},
            {}
        ]
        cmod = (
            None
            if al_equal(c.get("arch"), "a64")
            else (lambda m: (None if (m is None) else (al_wrap((m + (entry_off & 15))) & 15)))(c.get("spmod"))
        )
        c2, ex = xcb_call_fn(c, lbl, cst, cmod)
        if (ex is None):
            return (c2, None)
        else:
            back = xcb_rebase(al_at(ex, 0), entry_off, (None if al_truthy(tail_p) else sp))
            regs = map_put((back if al_truthy(tail_p) else map_put(back, spk, xcb_reg(st, spk))), "sbfree", al_map_get_or(al_at(st, 0), "sbfree", xcb_sbfree0()))
            fr = xcb_sbfree_ids(ex)
            return (c2, xcb_after_call(c2, xcb_sbfree_add([regs, [True, None, None], xcb_dangle_map(al_at(st_live, 2), fr), {}], fr)))

# Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
# overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
# secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
def xcb_after_call(c: XaiCfgMap, st):
    if (al_truthy(c.get("unkwr")) or al_truthy(c.get("unkst"))):
        return xcb_taint_slots(st, xcb_cur_sp(c, st), xct_mk(
            c.get("unkst"),
            0,
            0,
            None,
            None,
            (xct_unk_rs() if al_truthy(c.get("unkptr")) else None),
            None
        ))
    else:
        return st

# Record a function exit state (ret or tail transfer).
def xcb_add_exit(c: XaiCfgMap, st) -> XaiCfgMap:
    if (st is None):
        return c
    else:
        old = c.get("exit")
        nv = xcb_join(old, st, al_map_get_or(c, "spreg", 4))
        if ((not (old is None)) and al_equal(xcb_ser(old), xcb_ser(nv))):
            return c
        else:
            return map_put(map_put(c, "exit", nv), "chg", True)

# True when a branch stays inside the current function, not when it targets a module function entry.
def xcb_local_tgt_p(c: XaiCfgMap, tgt) -> bool:
    return (al_bool((tgt in c.get("lmap"))) and al_bool((not (stringp(tgt) and (tgt in c.get("mfns"))))))

# A runtime target must be external, not shadowed by a function entry or textual label in the dump.
def xcb_rt_target_p(c: XaiCfgMap, tgt: str) -> bool:
    return (
        (
            al_bool((not (tgt in c.get("mfns")))) and
            (al_bool((not (tgt in c.get("lmap")))) and al_bool((not (tgt in c.get("mlbls")))))
        )
        if al_truthy(xav_str_starts_with_p(tgt, "rt_"))
        else None
    )

# The relaxed frame rule is exclusive to external traps audited as non-returning.
def xcb_rt_abort_tgt_p(c: XaiCfgMap, tgt: str) -> bool:
    return (al_equal(xct_rt_kind(tgt), "abort") if al_truthy(xcb_rt_target_p(c, tgt)) else None)

# Direct call (9): module function, audited runtime helper, or fail closed.
def xcb_step_call(c: XaiCfgMap, st, ins, idx: int):
    al = xav_list_len(ins)
    tgt = nth(1, ins)
    sp = xcb_sp(st)
    eoff = (None if (sp is None) else xcb_fx_sub(sp, 8))
    if (not (al_num_eq(al, 2) and stringp(tgt))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid call target operand (fail closed)")), st, 3, None)
    elif (sp is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": call with untracked stack pointer")), st, 3, None)
    elif (sp > 0):
        return (xct_viol(c, (xcb_where(c, idx) + ": call with stack pointer above entry frame (fail closed)")), st, 3, None)
    elif (eoff is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": call stack offset underflow (fail closed)")), st, 3, None)
    elif (stringp(tgt) and (tgt in c.get("mfns"))):
        c2, st2 = xcb_user_call(c, st, tgt, eoff, None, idx)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, st2, 0, None)
    elif (stringp(tgt) and al_truthy(xcb_rt_target_p(c, tgt))):
        c2, st2 = xcb_rt_call(c, st, tgt, idx)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, st2, 0, None)
    elif (stringp(tgt) and
        al_truthy(c.get("rt-mode")) and
        (al_equal(tgt, "getenv") or al_equal(tgt, "getauxval"))):
        c2, st2 = xcb_rt_ext_call(c, st, tgt, idx, None)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, st2, 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": call to unknown target " + str(tgt) + " (fail closed)")), st, 3, None)

# Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
# Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
# an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
def xcb_tail(c: XaiCfgMap, st, tgt: str, idx: int):
    spv = xcb_reg(st, 4)
    sp = xct_so(spv)
    mfn_p = al_bool((tgt in c.get("mfns")))
    abort_p = xcb_rt_abort_tgt_p(c, tgt)
    if al_equal(tgt, "rt_x64_wr_slow"):
        return xct_viol(
            c,
            (xcb_where(c, idx) + ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)")
        )
    elif ((sp is None) or al_truthy(xct_s(spv))):
        return xct_viol(
            c,
            (xcb_where(c, idx) + ": tail transfer with untracked or secret stack pointer (fail closed)")
        )
    elif (sp > 0):
        return xct_viol(
            c,
            (xcb_where(c, idx) + ": tail transfer with stack pointer above entry frame (fail closed)")
        )
    elif ((not al_truthy(abort_p)) and (not al_num_eq(sp, 0))):
        return xct_viol(c, (xcb_where(c, idx) + ": tail transfer with unbalanced stack pointer (fail closed)"))
    elif al_truthy(mfn_p):
        c2, ex = xcb_user_call(c, st, tgt, sp, True, idx)
        return xcb_add_exit(c2, ex)
    elif al_truthy(xcb_rt_target_p(c, tgt)):
        c2, st2 = xcb_rt_call(c, st, tgt, idx)
        return xcb_add_exit(c2, st2)
    else:
        return xct_viol(c, (xcb_where(c, idx) + ": jump to unknown target " + str(tgt) + " (fail closed)"))

# True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
# teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
def xcb_pure_tail_p(c: XaiCfgMap, i: int, n: int) -> bool:
    iv = c.get("iv")
    ins = (al_at(iv, i) if (i < al_len(iv)) else None)
    op = (-1 if (ins is None) else nth(0, ins))
    if ((ins is None) or (n > 32) or (xav_list_len(ins) < 1)):
        return None
    elif al_num_eq(op, 21):
        return True
    elif (al_num_eq(op, 0) or
        al_num_eq(op, 4) or
        al_num_eq(op, 1) or
        al_num_eq(op, 16) or
        al_num_eq(op, 150) or
        al_num_eq(op, 19)):
        return xcb_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif (al_num_eq(op, 2) and
        al_num_eq(xav_list_len(ins), 4) and
        (al_equal(nth(2, ins), 5) or al_equal(nth(2, ins), 4))):
        return xcb_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif ((al_num_eq(op, 7) or al_num_eq(op, 8)) and
        al_num_eq(xav_list_len(ins), 2) and
        al_truthy(xcb_local_tgt_p(c, nth(1, ins)))):
        return xcb_pure_tail_p(c, c.get("lmap").get(nth(1, ins)), al_wrap((n + 1)))
    else:
        return None

# Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
# result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
def xcb_step_jcc(c: XaiCfgMap, st, ins, idx: int):
    if (not (al_num_eq(xav_list_len(ins), 3) and
        al_truthy(xcb_cc_ok_p(nth(1, ins))) and
        al_truthy(xav_lbl_operand_ok_p(nth(2, ins))))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid x86-64 jcc condition code or operand (fail closed)")), st, 3, None)
    else:
        fl = xcb_flags(st)
        dec = xcb_decide(nth(1, ins), al_at(fl, 1))
        tgt = nth(2, ins)
        local = xcb_local_tgt_p(c, tgt)
        sel = (
            (
                (
                    xcb_pure_tail_p(c, al_wrap((idx + 1)), 0)
                    if al_truthy(xcb_pure_tail_p(c, c.get("lmap").get(tgt), 0))
                    else None
                )
                if al_truthy(xct_declass_p(c, c.get("fnname")))
                else None
            )
            if al_truthy(local)
            else None
        )
        cc = xcb_cc(nth(1, ins))
        pub_o = (
            pairp(al_at(fl, 1)) and
            (al_equal(head(al_at(fl, 1)), "pub-o") and (al_equal(cc, "o") or al_equal(cc, "no")))
        )
        c1 = (
            xct_viol(c, (xcb_where(c, idx) + ": jcc " + str(nth(1, ins)) + " on secret RFLAGS (secret branch)"))
            if ((dec < 0) and al_truthy(al_at(fl, 0)) and (not al_truthy(pub_o)) and (not al_truthy(sel)))
            else c
        )
        return xcb_jcc_out(c, c1, xcb_edge_states(st, xcb_sp(st), cc, fl), ins, idx, dec, tgt, local)

# Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
# compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
def xcb_uub_refine(st, sp, fl, cc: str, taken_p: bool):
    x = al_at(fl, 2)
    k = xcb_flags_k(fl)
    uns_u = (None if (al_truthy(al_at(fl, 0)) or (not pairp(x)) or (k is None)) else (k if ((not al_truthy(taken_p)) and al_equal(cc, "ae")) else (al_wrap((k + 1)) if ((not al_truthy(taken_p)) and al_equal(cc, "a")) else (k if (al_truthy(taken_p) and al_equal(cc, "b")) else (al_wrap((k + 1)) if (al_truthy(taken_p) and al_equal(cc, "be")) else None)))))
    sgn_u = (None if ((not (uns_u is None)) or al_truthy(al_at(fl, 0)) or (not pairp(x)) or (k is None)) else (k if ((not al_truthy(taken_p)) and al_equal(cc, "ge")) else (al_wrap((k + 1)) if ((not al_truthy(taken_p)) and al_equal(cc, "g")) else (k if (al_truthy(taken_p) and al_equal(cc, "l")) else (al_wrap((k + 1)) if (al_truthy(taken_p) and al_equal(cc, "le")) else None)))))
    u = (uns_u if (not (uns_u is None)) else sgn_u)
    need_nn = al_bool((uns_u is None))
    if ((u is None) or (u <= 0)):
        return st
    else:
        return xcb_vn_map(st, sp, head(x), (lambda v: (
            (
                lambda old:
                    map_put(xct_with_nn(v), 12, (old if (numberp(old) and (old < u)) else u))
            )(xct_uub(v))
            if ((not al_truthy(xct_s(v))) and
                al_truthy(xct_scalar_p(v)) and
                ((not al_truthy(need_nn)) or al_truthy(xct_nn(v))))
            else v
        )))

# (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
# facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
def xcb_edge_states(st, sp, cc: str, fl):
    sg = (
        al_bool((not al_truthy(al_at(fl, 0)))) and
        (pairp(al_at(fl, 2)) and al_equal(tail(al_at(fl, 2)), "sgn"))
    )
    return cons(
        xcb_uub_refine(xcb_ub_refine(xcb_fall_facts((xcb_sgn_refine(st, sp, head(al_at(fl, 2))) if (al_truthy(sg) and al_equal(cc, "s")) else st), sp, (al_equal(cc, "ae") or al_equal(cc, "a")), fl), sp, fl, (al_equal(cc, "ge") or al_equal(cc, "g"))), sp, fl, cc, None),
        xcb_uub_refine(xcb_ub_refine(xcb_fall_facts((xcb_sgn_refine(st, sp, head(al_at(fl, 2))) if (al_truthy(sg) and al_equal(cc, "ns")) else st), sp, (al_equal(cc, "b") or al_equal(cc, "be")), fl), sp, fl, (al_equal(cc, "l") or al_equal(cc, "le"))), sp, fl, cc, True)
    )

# Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
# non-negative scalar, else nil.
def xcb_bnd(b):
    if (al_truthy(xct_s(b)) or (not (xct_rs(b) is None)) or (not (xct_so(b) is None))):
        return None
    elif (al_truthy(xct_nn(b)) and al_truthy(xct_fx(b))):
        return 2
    elif al_truthy(xct_nn(b)):
        return True
    else:
        return None

# Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
# n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
def xcb_fall_facts(st, sp, holds_p: bool, fl):
    x = al_at(fl, 2)
    if ((not al_truthy(al_at(fl, 0))) and
        pairp(x) and
        (al_eq(tail(x), True) or al_equal(tail(x), 2)) and
        al_truthy(holds_p)):
        st1 = [al_at(st, 0), al_at(st, 1), al_at(st, 2), map_put(al_at(st, 3), ("nn" + head(x)), True)]
        if al_equal(tail(x), 2):
            return xcb_vn_map(st1, sp, head(x), (lambda v: xct_with_nn(map_put(v, 4, True))))
        else:
            return st1
    else:
        return st

# Control result of a conditional jump given its decision and its (fallthrough . taken) edge states.
def xcb_jcc_out(c0: XaiCfgMap, c1: XaiCfgMap, sts, ins, idx: int, dec: int, tgt, local):
    c = c0
    st = head(sts)
    if al_num_eq(dec, 0):
        return (c1, st, 0, None)
    elif (al_truthy(local) and al_num_eq(dec, 1)):
        return (c1, tail(sts), 2, c.get("lmap").get(tgt))
    elif al_truthy(local):
        return (xcb_propagate(c1, c.get("lmap").get(tgt), tail(sts)), st, 0, None)
    elif stringp(tgt):
        c2 = xcb_tail(c1, tail(sts), tgt, idx)
        return (c2, st, (3 if al_num_eq(dec, 1) else 0), None)
    else:
        return (xct_viol(c1, (xcb_where(c, idx) + ": jcc to unknown label " + str(tgt))), st, 3, None)

# Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved).
def xcb_jtbl_resolve(c: XaiCfgMap, tgts: list[Any]):
    return xav_list_fold(
        (lambda acc, tg: (
            lambda k:
                (
                    sym("bad")
                    if (al_eq(acc, sym("bad")) or (k is None) or (not (k in c.get("lmap"))))
                    else cons(c.get("lmap").get(k), acc)
                )
        )((tg if numberp(tg) else (tg if (stringp(tg) and (tg in c.get("lmap"))) else (xcb_digits(tg, 0, 0) if (stringp(tg) and (al_len(tg) > 0) and al_truthy(xav_all_digits_p(tg, 0, al_len(tg)))) else None))))),
        None,
        tgts
    )

# Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
# indices ('bad when any is unresolved).
def xcb_jtbl_idxs(c: XaiCfgMap):
    tgts = xav_list_fold(
        (lambda acc, jt: xav_append_fast((tail(jt) if pairp(jt) else None), acc)),
        None,
        c.get("jtbls")
    )
    return xcb_jtbl_resolve(c, tgts)

# Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved.
def xcb_jtbl_idxs_for(c: XaiCfgMap, tlbl: str):
    tgts = xav_list_fold(
        (lambda acc, jt: (xav_append_fast(tail(jt), acc) if (pairp(jt) and al_equal(head(jt), tlbl)) else acc)),
        None,
        c.get("jtbls")
    )
    if (tgts is None):
        return None
    else:
        return xcb_jtbl_resolve(c, tgts)

# Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
# GPR (0..15) to hold a value loaded from an audited jump table of this function.
def xcb_step_jmp(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if al_num_eq(op, 21):
        if (not al_num_eq(al, 1)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed ret arity (fail closed)")), st, 3, None)
        elif ((not (xcb_sp(st) is None)) and al_num_eq(xcb_sp(st), 0)):
            return (xcb_add_exit(c, st), st, 3, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": ret with unbalanced or untracked stack (fail closed)")), st, 3, None)
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        if (not (al_num_eq(al, 2) and al_truthy(xav_lbl_operand_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid jump target operand (fail closed)")), st, 3, None)
        elif al_truthy(xcb_local_tgt_p(c, nth(1, ins))):
            return (c, st, 2, c.get("lmap").get(nth(1, ins)))
        elif (al_num_eq(op, 7) and stringp(nth(1, ins))):
            return (xcb_tail(c, st, nth(1, ins), idx), st, 3, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": jump to unknown target " + str(nth(1, ins)) + " (fail closed)")), st, 3, None)
    elif al_num_eq(op, 59):
        if (not (al_num_eq(al, 2) and al_truthy(xav_reg_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid target register in indirect call (fail closed)")), st, 3, None)
        else:
            return (xct_viol(
                c,
                (xcb_where(c, idx) + (
                    ": indirect call on secret target register"
                    if al_truthy(xct_s(xcb_reg(st, nth(1, ins))))
                    else ": indirect call (unaudited control transfer, fail closed)"
                ))
            ), st, 3, None)
    elif al_num_eq(op, 60):
        if (not (al_num_eq(al, 2) and al_truthy(xav_reg_ok_p(nth(1, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid target register in indirect jmp (fail closed)")), st, 3, None)
        elif al_truthy(xct_s(xcb_reg(st, nth(1, ins)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": indirect jmp on secret target register")), st, 3, None)
        else:
            tlbl = xcb_jtt_of(st, nth(1, ins))
            js = (
                None
                if ((tlbl is None) or al_truthy(c.get("unkwr")) or (("g:" + tlbl) in c.get("store")))
                else xcb_jtbl_idxs_for(c, tlbl)
            )
            if (al_eq(js, sym("bad")) or (js is None)):
                return (xct_viol(c, (xcb_where(c, idx) + ": indirect jmp without audited jump table (fail closed)")), st, 3, None)
            else:
                return (xav_list_fold((lambda acc, j: xcb_propagate(acc, j, st)), c, js), st, 3, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed jump")), st, 3, None)

# rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow).
def xcb_step_rsp(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    sp = xcb_sp(st)
    k = nth(2, ins)
    if (not al_num_eq(xav_list_len(ins), 3)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed rsp arithmetic arity (fail closed)")), st, 3, None)
    elif (sp is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": untracked stack pointer (fail closed)")), st, 3, None)
    elif (not al_truthy(xav_i32_ok_p(k))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)")
        ), st, 3, None)
    elif (al_num_eq(op, 12) or al_num_eq(op, 11)):
        nsp = (xcb_fx_sub(sp, k) if al_num_eq(op, 12) else xcb_fx_add(sp, k))
        if (nsp is None):
            return (xct_viol(c, (xcb_where(c, idx) + ": rsp arithmetic offset overflow (fail closed)")), st, 3, None)
        else:
            return (c, xcb_set_flags(xcb_set_sp(st, nsp), None, None), 0, None)
    elif (al_num_eq(op, 31) and (al_num_eq(k, -16) or al_num_eq(k, -8))):
        m = c.get("spmod")
        if (m is None):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)")
            ), st, 3, None)
        else:
            adj = (al_wrap((m + (sp & 15))) & al_wrap((0 - al_wrap((k + 1)))))
            nsp = xcb_fx_sub(sp, adj)
            if (nsp is None):
                return (xct_viol(c, (xcb_where(c, idx) + ": rsp alignment offset underflow (fail closed)")), st, 3, None)
            else:
                return (c, xcb_set_flags(xcb_set_sp(st, nsp), None, None), 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled rsp arithmetic (fail closed)")), st, 3, None)

# Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
# fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
def xcb_step(c: XaiCfgMap, st, ins, idx: int):
    op = (head(ins) if (xav_list_len(ins) >= 1) else None)
    if (not al_truthy(fixnump(op))):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed or non-numeric MIR opcode")), st, 3, None)
    elif al_num_eq(op, 0):
        return (c, st, 0, None)
    elif ((al_num_eq(op, 11) or al_num_eq(op, 12) or al_num_eq(op, 31)) and al_equal(nth(1, ins), 4)):
        return xcb_step_rsp(c, st, ins, idx)
    elif al_truthy(xav_list_any_p(
        (lambda x: al_bool(al_num_eq(x, op))),
        [11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 37, 266]
    )):
        return xcb_step_alu(c, st, ins, idx)
    elif (al_num_eq(op, 34) or al_num_eq(op, 35) or al_num_eq(op, 36)):
        return xcb_step_shift_k(c, st, ins, idx)
    elif (al_num_eq(op, 57) or al_num_eq(op, 58) or al_num_eq(op, 67)):
        return xcb_step_shift_cl(c, st, ins, idx)
    elif (al_num_eq(op, 10) or
        al_num_eq(op, 22) or
        al_num_eq(op, 13) or
        al_num_eq(op, 28) or
        al_num_eq(op, 263)):
        return xcb_step_cmp(c, st, ins, idx)
    elif (al_num_eq(op, 29) or al_num_eq(op, 30) or al_num_eq(op, 76) or al_num_eq(op, 140)):
        return xcb_step_flag_use(c, st, ins, idx)
    elif al_truthy(xav_list_any_p((lambda x: al_bool(al_num_eq(x, op))), [1, 4, 14, 56, 141, 145, 148, 163])):
        return xcb_step_mov(c, st, ins, idx)
    elif al_truthy(xav_list_any_p(
        (lambda x: al_bool(al_num_eq(x, op))),
        [52, 61, 62, 63, 64, 65, 66, 238, 69, 77, 78, 189, 137, 138, 207, 139]
    )):
        return xcb_step_unary(c, st, ins, idx)
    elif al_truthy(xav_list_any_p(
        (lambda x: al_bool(al_num_eq(x, op))),
        [
            2,
            3,
            18,
            19,
            20,
            38,
            39,
            40,
            41,
            42,
            43,
            44,
            187,
            45,
            188,
            190,
            196,
            197,
            210,
            211,
            245,
            246,
            247,
            248,
            81,
            95,
            96,
            97,
            98,
            106,
            107,
            111,
            114,
            115,
            120,
            121,
            122,
            126,
            127,
            128,
            134,
            135,
            136,
            142,
            143,
            144,
            151,
            171,
            261
        ]
    )):
        return xcb_step_mem(c, st, ins, idx)
    elif al_truthy(xav_list_any_p((lambda x: al_bool(al_num_eq(x, op))), [15, 16, 17, 70, 71, 150, 180])):
        return xcb_step_global(c, st, ins, idx)
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        return xcb_step_jcc(c, st, ins, idx)
    elif al_num_eq(op, 9):
        return xcb_step_call(c, st, ins, idx)
    elif al_truthy(xav_list_any_p((lambda x: al_bool(al_num_eq(x, op))), [7, 8, 21, 59, 60])):
        return xcb_step_jmp(c, st, ins, idx)
    elif al_num_eq(op, 105):
        if al_num_eq(xav_list_len(ins), 1):
            return (c, xcb_vzeroupper(st, 0), 0, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed vzeroupper arity (fail closed)")), st, 3, None)
    elif (al_num_eq(op, 75) or al_num_eq(op, 51)):
        if al_num_eq(xav_list_len(ins), 1):
            return (c, st, 0, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed nop/align arity (fail closed)")), st, 3, None)
    elif (al_num_eq(op, 191) or al_num_eq(op, 267)):
        al = xav_list_len(ins)
        if (al_num_eq(al, 1) or (al_num_eq(al, 2) and al_truthy(fixnump(nth(1, ins))))):
            return (c, st, 0, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed align operand (fail closed)")), st, 3, None)
    elif (al_num_eq(op, 54) or al_num_eq(op, 55) or al_num_eq(op, 73)):
        return xcb_step_zc_ops(c, st, ins, idx)
    elif al_truthy(xcb_simd_op_p(op)):
        return xcb_step_simd(c, st, ins, idx)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled MIR opcode " + str(op) + " (fail closed)")), st, 3, None)

# Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp.
def xcb_loc_eq(loc: XctAmap, n: int, sp: int, hp: int) -> XctAmap:
    return xcb_loc_eq_loop(loc, 0, n, sp, hp, {}, {})

# Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r.
def xcb_loc_eq_loop(loc: XctAmap, r: int, n: int, sp: int, hp: int, seen: XctAmap, out: XctAmap) -> XctAmap:
    if (r >= n):
        return out
    elif (al_num_eq(r, sp) or al_num_eq(r, hp)):
        return xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, out)
    else:
        vn = loc.get(r)
        if (vn is None):
            return xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, out)
        elif (vn in seen):
            return xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, seen, map_put(out, r, seen.get(vn)))
        else:
            return xcb_loc_eq_loop(loc, al_wrap((r + 1)), n, sp, hp, map_put(seen, vn, r), out)

# Canonical representative of GPR r in equality map eq (r itself when absent).
def xcb_eq_rep(eq: XctAmap, r: int) -> int:
    return al_map_get_or(eq, r, r)

# Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b.
def xcb_eq_inter(a: XctAmap, b: XctAmap, n: int) -> XctAmap:
    return xcb_eq_inter_loop(a, b, 0, n, {}, {})

# Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair.
def xcb_eq_inter_loop(a: XctAmap, b: XctAmap, r: int, n: int, seen: XctAmap, out: XctAmap) -> XctAmap:
    if (r >= n):
        return out
    else:
        k = (str(xcb_eq_rep(a, r)) + ":" + str(xcb_eq_rep(b, r)))
        if (k in seen):
            return xcb_eq_inter_loop(a, b, al_wrap((r + 1)), n, seen, map_put(out, r, seen.get(k)))
        else:
            return xcb_eq_inter_loop(a, b, al_wrap((r + 1)), n, map_put(seen, k, r), out)

# Canonical string of a GPR equality map (for fixpoint change detection).
def xcb_ser_eq(eq: XctAmap) -> str:
    return xav_list_fold((lambda acc, k: (acc + " " + str(k) + "=" + str(eq.get(k)))), "", map_keys(eq))

# Join state st into the entry state of the label at instruction index j, queueing it when it changed.
def xcb_propagate(c: XaiCfgMap, j: int, st) -> XaiCfgMap:
    old = c.get("states").get(j)
    a64_p = al_equal(c.get("arch"), "a64")
    ngpr = (31 if al_truthy(a64_p) else 16)
    eq_in = xcb_loc_eq(al_at(st, 3), ngpr, (31 if al_truthy(a64_p) else 4), (27 if al_truthy(a64_p) else 12))
    old_eq = al_map_get_or(c.get("leq"), j, {})
    neq = (eq_in if (old is None) else xcb_eq_inter(old_eq, eq_in, ngpr))
    nst = xcb_join(old, [al_at(st, 0), al_at(st, 1), al_at(st, 2), {}], al_map_get_or(c, "spreg", 4))
    if ((not (old is None)) and
        al_equal(xcb_ser(old), xcb_ser(nst)) and
        al_equal(xcb_ser_eq(old_eq), xcb_ser_eq(neq))):
        return c
    else:
        return map_put(map_put(map_put(map_put(c, "states", map_put(c.get("states"), j, nst)), "leq", map_put(c.get("leq"), j, neq)), "work", cons(j, c.get("work"))), "chg", True)

# Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label.
def xcb_walk(c: XaiCfgMap, st, i: int, start: int) -> XaiCfgMap:
    iv = c.get("iv")
    if (i >= al_len(iv)):
        return xct_viol(c, ("[B] " + c.get("fnname") + ": control falls off the end of the function"))
    elif ((i > start) and al_truthy(xcb_lbl_p(al_at(iv, i)))):
        return xcb_propagate(c, i, st)
    elif (al_num_eq(i, start) and al_num_eq(xav_list_len(map_keys(al_at(st, 3))), 0)):
        return xcb_walk(c, [
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            xcb_entry_vns(start, 0, al_map_get_or(c, "nregs", 32), al_map_get_or(c.get("leq"), start, {}), {})
        ], i, start)
    else:
        c2, st1, ctl, tgt = (
    xca_step(c, st, al_at(iv, i), i)
    if al_equal(c.get("arch"), "a64")
    else xcb_step(c, st, al_at(iv, i), i)
)
        st2 = xcb_hp_fresh_norm(c, st, xcb_sp_norm(c, st, st1), al_at(iv, i), i)
        if al_num_eq(ctl, 0):
            return xcb_walk(c2, st2, al_wrap((i + 1)), start)
        elif al_num_eq(ctl, 1):
            return xcb_walk(xcb_propagate(c2, tgt, st2), st2, al_wrap((i + 1)), start)
        elif al_num_eq(ctl, 2):
            return xcb_propagate(c2, tgt, st2)
        else:
            return c2

# Block-entry value numbers: every register key below n gets a value number unique to this block execution,
# sharing the canonical representative's number for registers proven equal on all paths into start.
def xcb_entry_vns(start: int, r: int, n: int, eq: XctAmap, m: XctAmap) -> XctAmap:
    if (r >= n):
        return m
    else:
        return xcb_entry_vns(start, al_wrap((r + 1)), n, eq, map_put(m, r, ("e" + str(start) + "r" + str(xcb_eq_rep(eq, r)))))

# True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR.
def xcb_lbl_p(ins) -> bool:
    return (
        pairp(ins) and
        ((numberp(head(ins)) and al_bool(al_num_eq(head(ins), 0))) or al_eq(head(ins), sym("lbl")))
    )

# Drain the worklist (bounded; failing to converge is a violation).
def xcb_work_loop(c: XaiCfgMap, n: int) -> XaiCfgMap:
    w = c.get("work")
    if (w is None):
        return c
    elif (n > 20000):
        return xct_viol(
            map_put(c, "check", True),
            ("[B] " + c.get("fnname") + ": taint fixpoint did not converge (fail closed)")
        )
    else:
        j = head(w)
        c1 = map_put(c, "work", tail(w))
        return xcb_work_loop(xcb_walk(c1, c1.get("states").get(j), j, j), al_wrap((n + 1)))

# Final checking pass: walk every reached label once with violations enabled.
def xcb_check_pass(c: XaiCfgMap) -> XaiCfgMap:
    c1 = map_put(c, "check", True)
    return xav_list_fold(
        (lambda acc, j: xcb_walk(acc, acc.get("states").get(j), j, j)),
        c1,
        map_keys(c1.get("states"))
    )

# Index local labels of an instruction vector: label -> instruction index.
def xcb_index_labels(iv: Any, i: int, m: XctAmap) -> XctAmap:
    if (i >= al_len(iv)):
        return m
    elif al_truthy(xcb_lbl_p(al_at(iv, i))):
        return xcb_index_labels(iv, al_wrap((i + 1)), map_put(m, nth(1, al_at(iv, i)), i))
    else:
        return xcb_index_labels(iv, al_wrap((i + 1)), m)

# Keys of the per-function Level B frame saved around nested calls.
def xcb_frame_keys() -> XaiStrList:
    return [
        "fn",
        "fnname",
        "iv",
        "lmap",
        "jtbls",
        "states",
        "leq",
        "work",
        "exit",
        "chg",
        "check",
        "spmod",
        "almap",
        "altop"
    ]

# Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state).
def xcb_run_fn(c: XaiCfgMap, lbl: str, st, spmod):
    ent = c.get("mfns").get(lbl)
    iv = vec(*(nth(4, ent)))
    c0 = xct_copy_keys({}, c, xcb_frame_keys())
    almap, altop = xcb_build_alloca_map(c, lbl, (nth(2, ent) if numberp(nth(2, ent)) else 0), iv)
    c1 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(c, "fn", lbl), "fnname", al_map_get_or(c.get("mnames"), lbl, lbl)), "iv", iv), "lmap", xcb_index_labels(iv, 0, {})), "spmod", spmod), "almap", almap), "altop", altop)
    c2 = map_put(map_put(map_put(map_put(map_put(map_put(c1, "jtbls", (nth(5, ent) if (xav_list_len(ent) > 5) else None)), "states", map_put({}, 0, st)), "leq", {}), "work", [0]), "exit", None), "check", None)
    c3 = xcb_work_loop(c2, 0)
    c4 = xcb_check_pass(c3)
    ex = c4.get("exit")
    return (xct_copy_keys(c4, c0, xcb_frame_keys()), ex)

# Widen a register map for call contexts once a function has many contexts.
def xcb_widen_map(m: XctAmap) -> XctAmap:
    return xav_list_fold((lambda acc, k: map_put(acc, k, xct_widen(m.get(k)))), {}, map_keys(m))

# Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs.
def xcb_call_key(lbl: str, spmod, regs: XctAmap) -> str:
    return (lbl + "|" + ("u" if (spmod is None) else str(spmod)) + "|" + xcb_ser_map(regs))

# Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
# Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
# entry alignments widen to nil while ABI alignment 8 is preserved.
def xcb_call_fn(c: XaiCfgMap, lbl: str, st0, spmod0):
    key0 = xcb_call_key(lbl, spmod0, al_at(st0, 0))
    if ((key0 in c.get("rdone")) or (key0 in c.get("inprog"))):
        return (c, c.get("memo").get(key0))
    else:
        n = al_map_get_or(c.get("nctx"), lbl, 0)
        widen_p = al_bool((n >= (128 if al_truthy(c.get("rt-mode")) else 16)))
        st = (
            [xcb_widen_map(al_at(st0, 0)), al_at(st0, 1), al_at(st0, 2), {}]
            if al_truthy(widen_p)
            else st0
        )
        spmod = (None if (al_truthy(widen_p) and (not al_equal(spmod0, 8))) else spmod0)
        key = (xcb_call_key(lbl, spmod, al_at(st, 0)) if al_truthy(widen_p) else key0)
        if (al_truthy(widen_p) and ((key in c.get("rdone")) or (key in c.get("inprog")))):
            return (c, c.get("memo").get(key))
        else:
            c2, ex = xcb_run_fn(map_put(map_put(c, "nctx", map_put(c.get("nctx"), lbl, al_wrap((n + 1)))), "inprog", map_put(c.get("inprog"), key, True)), lbl, st, spmod)
            old = c2.get("memo").get(key)
            c3 = (
                c2
                if ((key in c2.get("memo")) and al_equal(xcb_ser(old), xcb_ser(ex)))
                else map_put(c2, "mchg", True)
            )
            return (map_put(map_put(map_put(c3, "memo", map_put(c3.get("memo"), key, ex)), "rdone", map_put(c3.get("rdone"), key, True)), "inprog", map_del(c3.get("inprog"), key)), ex)

# Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test.
def xcb_coord_selftest_ok_p() -> bool:
    fmin = -1152921504606846976
    fmax = 1152921504606846975
    fmax7 = 1152921504606846968
    big = 18446744073709551600
    c0 = map_put(map_put(map_put(map_put(xcb_arch_ctx(xct_new_ctx(None), "x64"), "check", True), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", [])
    st_min = xcb_set_sp(xcb_entry_state(None, None), fmin)
    st_max7 = xcb_set_sp(xcb_entry_state(None, None), fmax7)
    sp_min = xct_mk(None, 0, 0, None, None, None, fmin)
    sp_max = xct_mk(None, 0, 0, None, None, None, fmax)
    sp_0 = xct_mk(None, 0, 0, None, None, None, 0)
    v_imm_min = xcb_so_imm(xcb_imm_add(sp_min, -16), sp_min, -16)
    v_imm_big = xcb_so_imm(xcb_imm_add(sp_0, big), sp_0, big)
    v_as_min = xct_addsub(sp_min, xct_const(16), True)
    v_as_max = xct_addsub(sp_max, xct_const(1), None)
    v_as_rev = xct_addsub(xct_const(1), sp_max, None)
    rb_ovf = (xcb_rebase(map_put({}, 3, xct_mk(None, 0, 0, None, None, None, fmax7)), 16, None)).get(3)
    rb_unf = (xcb_rebase(map_put({}, 3, sp_min), -16, None)).get(3)
    rb_flr = (xcb_rebase(map_put({}, 3, xct_mk(None, 0, 0, None, None, None, -8)), -32, -32)).get(3)
    rb_ok = (xcb_rebase(map_put({}, 3, sp_0), -32, -32)).get(3)
    ld_top = xcb_stack_load(st_max7, fmax7, fmax7, 8, None)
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
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    xcb_unop_selftest_ok_p()
                                                                                                                    if al_truthy(xcb_coord_step_selftest_ok_p(c0, st_min, st_max7, fmin))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_equal(xct_so(rb_ok), -32)
                                                                                                                else None
                                                                                                            )
                                                                                                            if ("unk" in xct_rs(rb_flr))
                                                                                                            else None
                                                                                                        )
                                                                                                        if (xct_so(rb_flr) is None)
                                                                                                        else None
                                                                                                    )
                                                                                                    if ("unk" in xct_rs(rb_unf))
                                                                                                    else None
                                                                                                )
                                                                                                if (xct_so(rb_unf) is None)
                                                                                                else None
                                                                                            )
                                                                                            if ("unk" in xct_rs(rb_ovf))
                                                                                            else None
                                                                                        )
                                                                                        if (xct_so(rb_ovf) is None)
                                                                                        else None
                                                                                    )
                                                                                    if ("unk" in xct_rs(v_as_rev))
                                                                                    else None
                                                                                )
                                                                                if (xct_so(v_as_rev) is None)
                                                                                else None
                                                                            )
                                                                            if ("unk" in xct_rs(v_as_max))
                                                                            else None
                                                                        )
                                                                        if (xct_so(v_as_max) is None)
                                                                        else None
                                                                    )
                                                                    if ("unk" in xct_rs(v_as_min))
                                                                    else None
                                                                )
                                                                if (xct_so(v_as_min) is None)
                                                                else None
                                                            )
                                                            if ("unk" in xct_rs(v_imm_big))
                                                            else None
                                                        )
                                                        if (xct_so(v_imm_big) is None)
                                                        else None
                                                    )
                                                    if ("unk" in xct_rs(v_imm_min))
                                                    else None
                                                )
                                                if (xct_so(v_imm_min) is None)
                                                else None
                                            )
                                            if ("unk" in xct_rs(ld_top))
                                            else None
                                        )
                                        if al_truthy(xct_s(ld_top))
                                        else None
                                    )
                                    if (xcb_span(big, 8) is None)
                                    else None
                                )
                                if al_equal(xcb_span(fmin, 8), [fmin])
                                else None
                            )
                            if al_equal(xcb_span(fmax7, 4), [fmax7])
                            else None
                        )
                        if (xcb_span(fmax7, 8) is None)
                        else None
                    )
                    if (xcb_fx_add(big, 1) is None)
                    else None
                )
                if (xcb_fx_sub(fmin, 1) is None)
                else None
            )
            if (xcb_fx_add(fmax, 1) is None)
            else None
        )
        if al_equal(xcb_fx_add(fmin, 1), -1152921504606846975)
        else None
    )

# Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0.
# local
def xcb_unop_selftest_ok_p() -> bool:
    rs = map_put({}, "r0", True)
    c0 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(xct_new_ctx(None), "check", True), "fn", "u"), "blk", "e"), "vals", map_put(map_put(map_put({}, "pu", xct_mk(True, 0, 0, None, None, rs, None)), "pa", xct_with_po(xct_mk(None, 7, 0, None, None, rs, None), 0)), "ks", xct_sec())), "loc", {}), "cdefs", {}), "facts", {}), "tys", {})
    c1 = xct_eval_unop(c0, "l.tag", "vu", [sym("pu"), [sym("i"), 1]], None)
    vu = c1.get("vals").get("vu")
    c2 = xct_eval_unop(c0, "l.tag", "va", [sym("pa"), [sym("i"), 5]], None)
    va = c2.get("vals").get("va")
    c3 = xct_eval_unop(c0, "l.tag", "vb0", [sym("pa"), [sym("i"), 0]], None)
    c4 = xct_eval_unop(c0, "l.tag", "vb7", [sym("pa"), [sym("i"), 7]], None)
    c5 = xct_eval_unop(c0, "l.tag", "vba", [sym("pa")], None)
    c6 = xct_eval_unop(c0, "l.fix.word", "fw0", [sym("ks")], None)
    fw0 = c6.get("vals").get("fw0")
    c7 = xct_eval_unop(c0, "l.fix.word", "fw1", [sym("ks")], [[sym("attr"), sym("tag0"), True]])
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
                                                            al_bool(al_num_eq(xct_low3(fw0), 0)) and
                                                            (al_bool((c6.get("loc").get("fw0") is None)) and al_equal(c7.get("loc").get("fw1"), "ks"))
                                                        )
                                                        if al_truthy(xct_s(fw0))
                                                        else None
                                                    )
                                                    if (not (fw0 is None))
                                                    else None
                                                )
                                                if pairp(c5.get("viol"))
                                                else None
                                            )
                                            if pairp(c4.get("viol"))
                                            else None
                                        )
                                        if pairp(c3.get("viol"))
                                        else None
                                    )
                                    if al_equal(xct_po(va), 5)
                                    else None
                                )
                                if al_num_eq(xct_low3(va), 5)
                                else None
                            )
                            if (not al_truthy(xct_s(va)))
                            else None
                        )
                        if (not (va is None))
                        else None
                    )
                    if ("r0" in xct_rs(vu))
                    else None
                )
                if al_num_eq(xct_low3(vu), -1)
                else None
            )
            if al_truthy(xct_s(vu))
            else None
        )
        if (not (vu is None))
        else None
    )

# Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call.
# local
def xcb_coord_step_selftest_ok_p(c0: XaiCfgMap, st_min, st_max7, fmin: int) -> bool:
    st_min_r6 = xcb_set(st_min, 6, xct_const(16))
    st_max7_r6 = xcb_set(st_max7, 6, xct_const(0))
    cs, _s = xcb_store_vn(c0, st_max7, 4, -1, 0, 8, xct_sec(), None, 0)
    cl, vl = xcb_load(c0, st_max7, 4, -1, 8, 8, None, 0)
    cp, _s1, _c1, _t1 = xcb_step_stack(c0, st_min, [18, 0], 0)
    co, _s2, _c2, _t2 = xcb_step_stack(c0, st_max7, [19, 0], 0)
    cr, _s3, _c3, _t3 = xcb_step_rsp(c0, st_min, [12, 4, 16], 0)
    ca, _s4, _c4, _t4 = xcb_step_rsp(c0, st_min, [31, 4, -16], 0)
    cm, _s5, _c5, _t5 = xcb_step_mov(c0, st_min, [14, 4, 4, -16], 0)
    cx, _s6, _c6, _t6 = xcb_step_mov(c0, st_max7_r6, [148, 4, 4, 6, 0, 16], 0)
    cd, _s7, _c7, _t7 = xcb_step_alu(c0, st_min_r6, [24, 4, 6], 0)
    cc, _s8, _c8, _t8 = xcb_step_call(c0, st_min, [9, "xfn_u"], 0)
    cu, _s9 = xcb_user_call(c0, st_min, "xfn_u", fmin, None, 0)
    return (
        (
            (
                (
                    pairp(cp.get("viol")) and
                    (
                        pairp(co.get("viol")) and
                        (
                            pairp(cr.get("viol")) and
                            (
                                pairp(ca.get("viol")) and
                                (
                                    pairp(cm.get("viol")) and
                                    (
                                        pairp(cx.get("viol")) and
                                        (pairp(cd.get("viol")) and (pairp(cc.get("viol")) and pairp(cu.get("viol"))))
                                    )
                                )
                            )
                        )
                    )
                )
                if al_truthy(xct_s(vl))
                else None
            )
            if pairp(cl.get("viol"))
            else None
        )
        if pairp(cs.get("viol"))
        else None
    )

# Run Level B rounds until the region store, TCB map and call summaries are stable (bounded).
def xcb_rounds(c: XaiCfgMap, lbl: str, st, n: int) -> XaiCfgMap:
    sv = al_map_get_or(c, "sver", 0)
    gs0 = xcb_ser_map(c.get("gs"))
    c1 = map_put(map_put(map_put(map_put(map_put(map_put(c, "viol", None), "vseen", {}), "rdone", {}), "mchg", None), "inprog", {}), "nctx", {})
    c2, ex = xcb_call_fn(c1, lbl, st, c1.get("spmod"))
    if ((not al_truthy(c2.get("mchg"))) and
        al_num_eq(sv, al_map_get_or(c2, "sver", 0)) and
        al_equal(gs0, xcb_ser_map(c2.get("gs")))):
        return xct_noret_check(c2, ("[B] " + lbl), ex)
    elif (n > 40):
        return map_put(c2, "viol", cons(
            ("[B] " + lbl + ": interprocedural taint rounds did not converge (fail closed)"),
            c2.get("viol")
        ))
    else:
        return xcb_rounds(c2, lbl, st, al_wrap((n + 1)))

# True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers).
def xcb_fp_param_p(p) -> bool:
    ty = (xav_air_type_str(nth(1, p)) if (pairp(p) and pairp(tail(p))) else "unknown")
    return (al_equal(ty, "f64") or al_equal(ty, "f32"))

# Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
# (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
def xcb_bind_typed_args(regs: XctAmap, grs: list[Any], frs: list[Any], ps, avs: list[Any]) -> XctAmap:
    if (avs is None):
        return regs
    elif (pairp(ps) and al_truthy(xcb_fp_param_p(head(ps)))):
        if (frs is None):
            return regs
        else:
            return xcb_bind_typed_args(map_put(regs, head(frs), head(avs)), grs, tail(frs), tail(ps), tail(avs))
    elif (grs is None):
        return regs
    else:
        return xcb_bind_typed_args(map_put(regs, head(grs), head(avs)), tail(grs), frs, (tail(ps) if pairp(ps) else None), tail(avs))

# True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count.
def xcb_mixed_overflow_p(ps, nreg: int, ng: int, nf: int) -> bool:
    if (ps is None):
        return (al_bool((nf > 8)) or (al_bool((nf > 0)) and al_bool((ng > nreg))))
    elif al_truthy(xcb_fp_param_p(head(ps))):
        return xcb_mixed_overflow_p(tail(ps), nreg, ng, al_wrap((nf + 1)))
    else:
        return xcb_mixed_overflow_p(tail(ps), nreg, al_wrap((ng + 1)), nf)

# Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
# parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
# rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
def xcb_entry_state(avs: list[Any], ps):
    regs0 = xav_list_fold(
        (lambda acc, r: map_put(acc, r, xct_pub())),
        {},
        [
            0,
            1,
            2,
            3,
            5,
            6,
            7,
            8,
            9,
            10,
            11,
            12,
            13,
            14,
            15,
            16,
            17,
            18,
            19,
            20,
            21,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            29,
            30,
            31
        ]
    )
    regs = xcb_entry_yh_loop(0, regs0)
    argr = [7, 6, 2, 1, 8, 9]
    fpr = [16, 17, 18, 19, 20, 21, 22, 23]
    regs2 = xcb_bind_typed_args(regs, argr, fpr, ps, avs)
    return [
        map_put(map_put(map_put(map_put(regs2, 12, xct_hp_entry_av()), 4, xct_mk(None, 0, 0, None, None, None, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        [True, None, None],
        {},
        {}
    ]

# Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map.
def xcb_entry_yh_loop(k: int, m: XctAmap) -> XctAmap:
    if (k >= 16):
        return m
    else:
        return xcb_entry_yh_loop(al_wrap((k + 1)), map_put(m, xcb_yh_key(k), xct_pub()))

# Place argument values into argument registers.
def xcb_bind_arg_regs(regs: XctAmap, rs: list[Any], avs: list[Any]) -> XctAmap:
    if ((rs is None) or (avs is None)):
        return regs
    else:
        return xcb_bind_arg_regs(map_put(regs, head(rs), head(avs)), tail(rs), tail(avs))

# Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels).
def xcb_index_mir(mir: list[Any], lnames: list[Any], m: XaiCfgMap, nm: XaiCfgMap, labels: list[Any]):
    if (mir is None):
        return (m, nm, reverse(labels))
    else:
        e = head(mir)
        lbl = (nth(0, e) if pairp(e) else None)
        if (not stringp(lbl)):
            return xcb_index_mir(tail(mir), (tail(lnames) if pairp(lnames) else None), m, nm, labels)
        else:
            return xcb_index_mir(tail(mir), (tail(lnames) if pairp(lnames) else None), map_put(m, lbl, e), (map_put(nm, lbl, head(lnames)) if pairp(lnames) else nm), cons(lbl, labels))

# Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules.
# local
def xcb_admit_sec_lbl_err(fn: str, idx: int, l, arch: str) -> str | None:
    if al_truthy(fixnump(l)):
        return None
    elif (not (stringp(l) and (al_len(l) > 0))):
        return (fn + "@" + str(idx) + ": malformed MIR label definition")
    elif al_truthy(xav_str_starts_with_p(l, "rt_")):
        return (fn + "@" + str(idx) + ": forbidden rt_* label definition in MIR: " + l)
    elif al_truthy(xav_amir_rt_reserved_lbl_p(l)):
        return (fn + "@" + str(idx) + ": forbidden label definition in a runtime-reserved namespace: " + l)
    elif al_truthy(xav_str_contains_p(l, "#")):
        return (fn + "@" + str(idx) + ": forbidden label definition outside local code namespaces: " + l)
    elif al_equal(arch, "a64"):
        if al_truthy(xav_a64_local_lbl_p(l)):
            return None
        else:
            return (fn + "@" + str(idx) + ": forbidden label definition outside local code namespaces: " + l)
    else:
        if al_truthy(xav_amir_text_lbl_ok_p(l, None)):
            return None
        else:
            return (fn + "@" + str(idx) + ": forbidden label definition outside local code namespaces: " + l)

# Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
# Returns (values ok-p err owners mlbls).
# local
def xcb_admit_inst_lbls(insts, idx: int, entry_idx: int, fn: str, arch: str, fn_seen: XaiStrSet, owners: XaiStrStrMap, mlbls: XaiStrSet):
    if (insts is None):
        return (True, None, owners, mlbls)
    else:
        ins = head(insts)
        x64_lbl = (pairp(ins) and (numberp(head(ins)) and al_bool(al_num_eq(head(ins), 0))))
        a64_lbl = (pairp(ins) and al_eq(head(ins), sym("lbl")))
        if (not (al_truthy(x64_lbl) or al_truthy(a64_lbl))):
            return xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn, arch, fn_seen, owners, mlbls)
        elif al_truthy((x64_lbl if al_equal(arch, "a64") else a64_lbl)):
            return (None, (fn + "@" + str(idx) + ": mismatched MIR label opcode for " + arch), owners, mlbls)
        elif (not (al_num_eq(xav_list_len(ins), 2) and al_truthy(xav_lbl_operand_ok_p(nth(1, ins))))):
            return (None, (fn + "@" + str(idx) + ": malformed MIR label definition"), owners, mlbls)
        else:
            l = nth(1, ins)
            k = xav_lbl_key(l)
            if al_num_eq(idx, entry_idx):
                return xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn, arch, map_put(fn_seen, k, True), owners, mlbls)
            else:
                se = xcb_admit_sec_lbl_err(fn, idx, l, arch)
                if (not (se is None)):
                    return (None, se, owners, mlbls)
                elif (k in fn_seen):
                    return (None, (fn + "@" + str(idx) + ": duplicate label definition " + str(l)), owners, mlbls)
                elif (k in owners):
                    return (None, (fn + "@" + str(idx) + ": duplicate MIR label definition " + str(l) + " (already defined by " + owners.get(k) + ")"), owners, mlbls)
                else:
                    return xcb_admit_inst_lbls(tail(insts), al_wrap((idx + 1)), entry_idx, fn, arch, map_put(fn_seen, k, True), map_put(owners, k, fn), (map_put(mlbls, l, True) if stringp(l) else mlbls))

# Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*).
# local
def xcb_admit_jtbls(jtbls, fn: str, owners: XaiStrStrMap, mlbls: XaiStrSet):
    if (jtbls is None):
        return (True, None, owners, mlbls)
    elif (not pairp(jtbls)):
        return (None, (fn + ": malformed MIR jump-table metadata"), owners, mlbls)
    else:
        jt = head(jtbls)
        if (not (pairp(jt) and (xav_list_len(jt) >= 2) and stringp(head(jt)) and (al_len(head(jt)) > 0))):
            return (None, (fn + ": malformed MIR jump-table entry"), owners, mlbls)
        elif al_truthy(xav_str_starts_with_p(head(jt), "rt_")):
            return (None, (fn + ": forbidden rt_* jump-table label in MIR: " + head(jt)), owners, mlbls)
        elif (not al_truthy(xav_str_starts_with_p(head(jt), "xjtbl_"))):
            return (None, (fn + ": forbidden MIR jump-table label outside xjtbl_ namespace: " + head(jt)), owners, mlbls)
        elif (head(jt) in owners):
            return (None, (fn + ": duplicate MIR label definition " + head(jt) + " (already defined by " + owners.get(head(jt)) + ")"), owners, mlbls)
        else:
            return xcb_admit_jtbls(tail(jtbls), fn, map_put(owners, head(jt), fn), map_put(mlbls, head(jt), True))

# Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls).
# local
def xcb_admit_mir_loop(mir, arch: str, rt_mode: bool, owners: XaiStrStrMap, mlbls: XaiStrSet):
    if (mir is None):
        return (True, None, mlbls)
    else:
        e = head(mir)
        if (not (pairp(e) and
            (xav_list_len(e) >= 5) and
            stringp(nth(0, e)) and
            (al_len(nth(0, e)) > 0) and
            pairp(nth(4, e)) and
            (xav_list_len(nth(4, e)) > 0))):
            return (None, "malformed MIR function entry", mlbls)
        else:
            fn = nth(0, e)
            insts = nth(4, e)
            jtbls = (nth(5, e) if (xav_list_len(e) > 5) else None)
            i0 = head(insts)
            has_align = (
                (
                    (
                        al_eq(head(i0), sym("align32"))
                        if al_equal(arch, "a64")
                        else (numberp(head(i0)) and (al_bool(al_num_eq(head(i0), 191)) or al_bool(al_num_eq(head(i0), 267))))
                    )
                    if pairp(tail(insts))
                    else None
                )
                if pairp(i0)
                else None
            )
            entry_idx = (1 if al_truthy(has_align) else 0)
            entry_ins = (head(tail(insts)) if al_truthy(has_align) else i0)
            entry_ok = (
                (
                    (
                        al_equal(nth(1, entry_ins), fn)
                        if al_truthy((
                            al_eq(head(entry_ins), sym("lbl"))
                            if al_equal(arch, "a64")
                            else (numberp(head(entry_ins)) and al_bool(al_num_eq(head(entry_ins), 0)))
                        ))
                        else None
                    )
                    if al_num_eq(xav_list_len(entry_ins), 2)
                    else None
                )
                if pairp(entry_ins)
                else None
            )
            if ((not al_truthy(rt_mode)) and al_truthy(xav_str_starts_with_p(fn, "rt_"))):
                return (None, ("forbidden rt_* function label in MIR: " + fn), mlbls)
            elif (al_truthy(xav_amir_rt_reserved_lbl_p(fn)) or al_truthy(xav_amir_rt_tramp_code_lbl_p(fn))):
                return (None, ("forbidden reserved function label in MIR: " + fn), mlbls)
            elif ((not al_truthy(rt_mode)) and (not al_truthy(xav_a64_fn_lbl_ok_p(fn, None)))):
                return (None, ("forbidden MIR function label outside user code namespaces: " + fn), mlbls)
            elif (al_truthy(rt_mode) and
                (not al_truthy(xav_str_starts_with_p(fn, "rt_"))) and
                (not al_truthy(xav_a64_fn_lbl_ok_p(fn, None)))):
                return (None, ("forbidden MIR function label outside user/rt_ namespaces: " + fn), mlbls)
            elif (fn in owners):
                return (None, ("duplicate MIR function label: " + fn), mlbls)
            elif (not al_truthy(entry_ok)):
                return (None, (fn + ": MIR function must start with its entry label"), mlbls)
            else:
                ok1, err1, owners1, mlbls1 = xcb_admit_inst_lbls(insts, 0, entry_idx, fn, arch, {}, map_put(owners, fn, fn), map_put(mlbls, fn, True))
                if (ok1 is None):
                    return (None, err1, mlbls1)
                else:
                    ok2, err2, owners2, mlbls2 = xcb_admit_jtbls(jtbls, fn, owners1, mlbls1)
                    if (ok2 is None):
                        return (None, err2, mlbls2)
                    else:
                        return xcb_admit_mir_loop(tail(mir), arch, rt_mode, owners2, mlbls2)

# Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries).
def xcb_admit_mir_labels_opts(mir, arch: str, rt_mode: bool):
    if ((not (mir is None)) and (xav_list_len(mir) < 0)):
        return (None, "malformed MIR function list", {})
    else:
        return xcb_admit_mir_loop(mir, arch, rt_mode, {}, {})

# Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
# non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
def xcb_admit_mir_labels(mir, arch: str):
    return xcb_admit_mir_labels_opts(mir, arch, None)

# Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations).
def xcb_check_mir_opts(lmod, mir: list[Any], want: str, idxs: list[Any], ovr: XctAmap, declass: list[Any], rt_tbls: list[Any], arch: str, rt_mode: bool):
    okl, lerr, mlbls = xcb_admit_mir_labels_opts(mir, arch, rt_mode)
    if (okl is None):
        return (None, lerr, None)
    else:
        okf, fns, lnames, errf = xct_index_funcs((tail(lmod) if pairp(lmod) else None), {}, None)
        mfns, mnames, labels = xcb_index_mir(mir, (lnames if al_truthy(okf) else None), {}, {}, None)
        by_air, rerr = (
    xct_resolve_name(lnames, want)
    if (al_truthy(okf) and (not (lnames is None)))
    else (None, None)
)
        lbl = (want if (want in mfns) else (None if (by_air is None) else xav_list_fold((lambda acc, l: (l if al_equal(mnames.get(l), by_air) else acc)), None, labels)))
        f = (None if (by_air is None) else fns.get(by_air))
        kinds = (
            xcb_raw_kinds(idxs)
            if (f is None)
            else reverse(xav_list_fold((lambda acc, p: cons(xct_param_kind(p), acc)), None, nth(2, f)))
        )
        if (lbl is None):
            return (None, (("MIR function not found: " + want) if (rerr is None) else rerr), None)
        elif ((not (by_air is None)) and (not al_num_eq(xav_list_len(labels), xav_list_len(lnames)))):
            return (None, ("AIR-L/MIR function count mismatch (" + str(xav_list_len(lnames)) + " vs " + str(xav_list_len(labels)) + "): cannot map " + want + " to its MIR label"), None)
        elif ((not (f is None)) and al_truthy(xcb_mixed_overflow_p(nth(2, f), xcb_nreg(arch), 0, 0))):
            return (None, (want + ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), None)
        elif (al_truthy(xav_list_any_p((lambda i: al_bool((i >= xcb_nreg(arch)))), idxs)) and
            ((f is None) or (not al_truthy(xcb_gpr_params_p(nth(2, f)))))):
            return (None, (want + ": secret parameter index >= " + str(xcb_nreg(arch)) + " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), None)
        elif al_truthy(xav_list_any_p((lambda i: al_bool((i >= xav_list_len(kinds)))), idxs)):
            return (None, (want + ": secret parameter index out of range"), None)
        else:
            c0 = xct_hp_init(xcb_arch_ctx(map_put(map_put(map_put(map_put(map_put(map_put(map_put(xct_new_ctx(declass), "rt-mode", rt_mode), "afns", (fns if al_truthy(okf) else {})), "mfns", mfns), "mnames", mnames), "mlbls", mlbls), "rt", rt_tbls), "gs", {}), arch))
            ps = (None if (f is None) else nth(2, f))
            c1a, avs = xct_entry_args_loop(c0, kinds, 0, idxs, ovr, None)
            c1 = xcb_seed_extra_args(c1a, avs, 0, xcb_nreg(arch))
            est = (xca_entry_state(avs, ps) if al_equal(arch, "a64") else xcb_entry_state(avs, ps))
            viols = reverse((xcb_rounds(c1, lbl, xcb_seed_tc_args(est, avs, 0, xcb_nreg(arch)), 0)).get("viol"))
            return (al_bool((viols is None)), ("OK" if (viols is None) else head(viols)), viols)

# Level B entry point over a dump's MIR list: (values ok-p message violations).
def xcb_check_mir(lmod, mir: list[Any], want: str, idxs: list[Any], ovr: XctAmap, declass: list[Any], rt_tbls: list[Any], arch: str):
    return xcb_check_mir_opts(lmod, mir, want, idxs, ovr, declass, rt_tbls, arch, None)

# Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7).
def xcb_nreg(arch: str) -> int:
    if al_equal(arch, "a64"):
        return 8
    else:
        return 6

# True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
# so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
def xcb_gpr_params_p(ps) -> bool:
    return xav_list_all_p(
        (lambda p: (
            lambda ty:
                (al_equal(ty, "val") or (al_equal(ty, "i64") or al_equal(ty, "ptr")))
        )((xav_air_type_str(nth(1, p)) if (pairp(p) and pairp(tail(p))) else "unknown"))),
        ps
    )

# Seed the entry function's arguments past the register limit into the thread-context extra-argument words
# gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
def xcb_seed_extra_args(c: XaiCfgMap, avs: list[Any], i: int, nreg: int) -> XaiCfgMap:
    if (avs is None):
        return c
    elif (i < nreg):
        return xcb_seed_extra_args(c, tail(avs), al_wrap((i + 1)), nreg)
    else:
        return xcb_seed_extra_args(map_put(c, "gs", map_put(c.get("gs"), al_wrap((512 + al_wrap((8 * al_wrap((i - nreg)))))), head(avs))), tail(avs), al_wrap((i + 1)), nreg)

# Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
# x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
def xcb_arch_ctx(c: XaiCfgMap, arch: str) -> XaiCfgMap:
    if al_equal(arch, "a64"):
        return map_put(map_put(map_put(c, "arch", "a64"), "spreg", 31), "nregs", 64)
    else:
        return map_put(map_put(c, "arch", "x64"), "spmod", 8)

# Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed.
def xcb_digits(s: str, i: int, acc: int) -> int | None:
    if (i >= al_len(s)):
        return acc
    else:
        d = al_wrap((al_at(s, i) - 48))
        if ((acc > 115292150460684697) or (al_num_eq(acc, 115292150460684697) and (d > 5))):
            return None
        else:
            return xcb_digits(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + d)))

# Parameter kinds for a MIR-only check: raw scalars up to the largest secret index.
def xcb_raw_kinds(idxs: list[Any]) -> XaiStrList:
    mx = xav_list_fold((lambda acc, i: (i if (i > acc) else acc)), -1, idxs)
    return xcb_raw_kinds_loop(al_wrap((mx + 1)), None)

# n copies of "raw".
def xcb_raw_kinds_loop(n: int, acc: XaiStrList) -> XaiStrList:
    if (n <= 0):
        return acc
    else:
        return xcb_raw_kinds_loop(al_wrap((n - 1)), cons("raw", acc))

# Read and parse a dump file into its single top-level form: (values ok form err).
# !caps: (!fs-ro !try)
def xcb_read_dump(path: str):
    if (not al_truthy(xav_file_exists_p(path))):
        return (None, None, ("dump file not found: " + path))
    else:
        rf = xa_try((lambda : read_file(path)))
        if (not (vecp(rf) and al_eq(al_at(rf, 0), sym("ok")))):
            return (None, None, ("cannot read " + path))
        else:
            pr = xa_try((lambda : parse_lisp(al_at(rf, 1))))
            if (not (vecp(pr) and al_eq(al_at(pr, 0), sym("ok")))):
                return (None, None, ("parse error in " + path + ": " + str(al_at(pr, 1))))
            elif ((al_at(pr, 1) is None) or (not (tail(al_at(pr, 1)) is None))):
                return (None, None, ("expected exactly one form in " + path))
            else:
                return (True, head(al_at(pr, 1)), None)

# Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
# (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
# `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
def xcb_split_dump(form):
    ri = (xav_mir_dump_root_info(head(form)) if pairp(form) else None)
    if (not pairp(form)):
        return (None, None, None, "dump root must be a list", "x64")
    elif al_equal(xav_air_id(head(form)), "air-module"):
        return (True, form, None, None, "x64")
    elif (pairp(ri) and al_equal(head(ri), "x64") and al_num_eq(xav_list_len(form), 6)):
        return (None, None, None, "rt-air-v1 requires linked-image verification with --image", "x64")
    elif (pairp(ri) and al_truthy(xav_mir_dump_len_ok_p(ri, form))):
        ee = xav_mir_dump_ev_err(nth(1, ri), nth(4, form))
        if (ee is None):
            return (True, nth(3, form), xav_mir_dump_strip_ev_fns(nth(4, form)), None, nth(0, ri))
        else:
            return (None, None, None, ee, nth(0, ri))
    else:
        return (None, None, None, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64")

# Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
# type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
def xcb_check_form(form, spec: str, tag: str, level: str, declass: list[Any], rt_tbls: list[Any]):
    return xcb_check_form_pre(form, spec, tag, level, declass, rt_tbls, None, None, None)

# Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump.
def xcb_check_form_pre(form, spec: str, tag: str, level: str, declass: list[Any], rt_tbls: list[Any], air_verified_p: bool, air_err, rt_mode: bool):
    oks, fname, idxs, ovr, serr = xct_parse_spec(spec)
    okd, lmod, mir, derr, arch = xcb_split_dump(form)
    okv, verr, _nfv = ((al_bool((air_err is None)), ("OK" if (air_err is None) else air_err), 0) if al_truthy(air_verified_p) else (xav_air_verify_mod_ex(lmod, None, rt_mode) if (al_truthy(okd) and (not (lmod is None))) else (True, "OK", 0)))
    if (oks is None):
        return (None, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: " + serr)])
    elif (okd is None):
        return (None, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: " + derr)])
    elif (okv is None):
        return (None, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: IR-VERIFY failed: " + verr)])
    elif al_truthy(xcb_level_missing(level, lmod, mir)):
        return (None, [("CT-CHECK FAIL [" + tag + "] " + spec + " " + xcb_level_missing(level, lmod, mir))])
    else:
        oka, msga, va, namea = (
    xct_check_air_opts(lmod, fname, idxs, ovr, declass, rt_mode)
    if ((not al_equal(level, "b")) and (not (lmod is None)))
    else (True, "skipped", None, fname)
)
        okb, msgb, vb = (
    xcb_check_mir_opts(lmod, mir, fname, idxs, ovr, declass, rt_tbls, arch, rt_mode)
    if ((not al_equal(level, "a")) and (not (mir is None)))
    else (True, "skipped", None)
)
        ok = (okb if al_truthy(oka) else None)
        head_2 = ("CT-CHECK " + ("PASS" if al_truthy(ok) else "FAIL") + " [" + tag + "] " + spec + " levelA=" + (("pass" if al_truthy(oka) else "fail") if (not al_equal(msga, "skipped")) else "skipped") + " levelB=" + (("pass" if al_truthy(okb) else "fail") if (not al_equal(msgb, "skipped")) else "skipped") + " isa=" + ("none" if (mir is None) else ("aarch64" if al_equal(arch, "a64") else "x86-64")) + " opt=" + xcb_opt_of(tag) + " fn=" + (namea if stringp(namea) else fname) + " secret=" + xcb_secret_desc(idxs, ovr))
        return (ok, cons(
            head_2,
            xav_append_fast(
                xav_append_fast(
                    ([("  error: " + msga)] if ((oka is None) and (va is None)) else xcb_viol_lines(va)),
                    ([("  error: " + msgb)] if ((okb is None) and (vb is None)) else xcb_viol_lines(vb))
                ),
                (None if al_truthy(ok) else xcb_kind_note(idxs, ovr))
            )
        ))

# Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim.
def xcb_opt_of(tag: str) -> str:
    if al_truthy(xav_str_contains_p(tag, "O1")):
        return "-O1"
    elif al_truthy(xav_str_contains_p(tag, "O2")):
        return "-O2"
    else:
        return tag

# Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list).
def xcb_secret_desc(idxs: list[Any], ovr: XctAmap) -> str:
    if (idxs is None):
        return "none"
    else:
        return string_join(
            reverse(
                xav_list_fold(
                    (lambda acc, i: (
                        lambda k:
                            cons(("#" + str(i) + ":" + ("auto" if (k is None) else (k if stringp(k) else "struct"))), acc)
                    )(ovr.get(i))),
                    None,
                    idxs
                )
            ),
            ","
        )

# Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
# itself checked as a secret branch.
def xcb_kind_note(idxs: list[Any], ovr: XctAmap) -> XaiStrList:
    if al_truthy(xav_list_any_p((lambda i: al_bool((ovr.get(i) is None))), idxs)):
        return ["  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed"]
    else:
        return None

# Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil.
def xcb_level_missing(level: str, lmod, mir):
    if (al_equal(level, "a") and (lmod is None)):
        return "error: --ct-level a requested but the dump has no AIR-L module"
    elif (al_equal(level, "b") and (mir is None)):
        return "error: --ct-level b requested but the dump has no MIR"
    elif ((lmod is None) and (mir is None)):
        return "error: the dump has neither AIR-L nor MIR, so no CT level can run"
    else:
        return None

# Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint.
def xcb_viol_lines(vs: list[Any]) -> XaiStrList:
    return reverse(
        xav_list_fold(
            (lambda acc, v: (
                lambda cls, hint:
                    cons(("    class: " + cls + "; hint: " + hint), cons(("  violation: " + v), acc))
            )(*(xcb_viol_class(v)))),
            None,
            vs
        )
    )

# True when msg contains any of the needles.
def xcb_has_any(msg: str, needles: XaiStrList) -> bool:
    return xav_list_any_p((lambda n: xav_str_contains_p(msg, n)), needles)

# Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
# more specific sinks are tested before the generic branch and memory patterns.
def xcb_viol_class(m: str):
    if al_truthy(xcb_has_any(m, ["floating-point"])):
        return ("secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data")
    elif al_truthy(xcb_has_any(m, ["variable shift"])):
        return ("secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result")
    elif al_truthy(xcb_has_any(m, ["variable-latency"])):
        return ("secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse")
    elif al_truthy(xcb_has_any(m, ["allocation size", "capacity", "length passed to", "allocation length"])):
        return ("secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets")
    elif al_truthy(xcb_has_any(m, ["secret branch", "secret switch", "secret target register"])):
        return ("secret branch", ("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;" + " if it only builds the returned verdict, pass --ct-declassify <fn>"))
    elif al_truthy(xcb_has_any(m, [
        "secret index",
        "secret base address",
        "secret address offset",
        "table lookup",
        "secret pointer",
        "pointer passed to"
    ])):
        return ("secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret")
    elif al_truthy(xcb_has_any(m, ["passed to trap"])):
        return ("secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven")
    elif al_truthy(xcb_has_any(m, ["unaudited runtime helper", "non-CT-summarized"])):
        return ("unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative")
    elif al_truthy(xcb_has_any(m, ["thread control block"])):
        return ("secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values")
    elif al_truthy(xcb_has_any(m, ["fail closed", "unmodeled", "malformed", "unknown", "mismatch", "not found", "converge"])):
        return ("unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function")
    else:
        return ("constant-time violation", "remove the dependency of timing on secret data")

# Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`.
# !caps: (!io !fs-ro !try)
def xcb_run_dump_opts(path: str, specs: list[Any], tag: str, level: str, declass: list[Any], rt_tbls: list[Any], rt_mode: bool):
    ok, form, err = xcb_read_dump(path)
    if (ok is None):
        print(("CT-CHECK FAIL [" + tag + "] " + err))
        return cons(0, 1)
    else:
        okd, lmod, _mir, _derr, _arch = xcb_split_dump(form)
        okv, verr, _nfv = (
    xav_air_verify_mod_ex(lmod, None, rt_mode)
    if (al_truthy(okd) and (not (lmod is None)))
    else (True, "OK", 0)
)
        aerr = (None if al_truthy(okv) else verr)
        return xav_list_fold(
            (lambda acc, spec: (
                lambda okc, lines:
                    (xav_list_fold((lambda a, l: (print(l), a)[-1]), None, lines), (
                        cons(al_wrap((head(acc) + 1)), tail(acc))
                        if al_truthy(okc)
                        else cons(head(acc), al_wrap((tail(acc) + 1)))
                    ))[-1]
            )(*(xcb_check_form_pre(form, spec, tag, level, declass, rt_tbls, True, aerr, rt_mode)))),
            cons(0, 0),
            specs
        )

# Run every spec against one unprivileged dump file; returns (pair passed failed) report counts.
# !caps: (!io !fs-ro !try)
def xcb_run_dump(path: str, specs: list[Any], tag: str, level: str, declass: list[Any], rt_tbls: list[Any]):
    return xcb_run_dump_opts(path, specs, tag, level, declass, rt_tbls, None)

# CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
# With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
# !caps: (!io !fs-ro !exec !try)
def xcb_run_file(comp: str, src: str, td: str, specs: list[Any], level: str, declass: list[Any], a64_p: bool):
    rt_tbls = xav_make_rt_tables()
    pre = ("a64-" if al_truthy(a64_p) else "")
    t1 = (pre + "O1")
    t2 = (pre + "O2")
    p1 = xav_path_join(td, (pre + "ct_o1.airdump"))
    p2 = xav_path_join(td, (pre + "ct_o2.airdump"))
    ok1, m1 = xav_run_cmd(
    [
        comp,
        "--call",
        ("xa-dump-air-a64-mir-to" if al_truthy(a64_p) else "xa-dump-air-mir-to"),
        "--aln-file-arg",
        src,
        "--arg",
        p1
    ],
    ("dump-air " + t1)
)
    if (ok1 is None):
        print(("CT-CHECK FAIL [" + t1 + "] " + m1))
        return cons(0, 1)
    else:
        ok2, m2 = xav_run_cmd(
    [
        comp,
        "--call",
        ("xa-dump-air-a64-mir-o2-to" if al_truthy(a64_p) else "xa-dump-air-mir-o2-to"),
        "--aln-file-arg",
        src,
        "--arg",
        p2
    ],
    ("dump-air " + t2)
)
        if (ok2 is None):
            print(("CT-CHECK FAIL [" + t2 + "] " + m2))
            return cons(0, 1)
        else:
            r1 = xcb_run_dump(p1, specs, t1, level, declass, rt_tbls)
            r2 = xcb_run_dump(p2, specs, t2, level, declass, rt_tbls)
            return cons(al_wrap((head(r1) + head(r2))), al_wrap((tail(r1) + tail(r2))))

