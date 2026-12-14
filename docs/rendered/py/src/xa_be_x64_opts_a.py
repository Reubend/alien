# [Alien pure view (python) | 171 fns, 0 structs | 0 effectful]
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

# src/xa_be_x64_opts_a.aln -- x86-64 AIR-L Backend Kit: Backend Optimizations Part A (section 8b: liveness rewriter, br-clean, stub/ddb, dead-slot-stores, lcse, loop rotation)
# Shard of the x86-64 AIR-L backend kit (src/xa_be_x64.aln holds the module overview and shard list);
# pure Stage-0, xa-be-x64- namespace.
# Map a known fixed call arity `k` (0..5) to the SysV GPR argument mask plus `r10`, `rsp`, `rbp`, `r12`, `r13`.
def xa_be_x64_lv_arity_use_mask(k):
    __xar_case_k = k
    if al_equal(__xar_case_k, 0):
        return 13360
    elif al_equal(__xar_case_k, 1):
        return 13488
    elif al_equal(__xar_case_k, 2):
        return 13552
    elif al_equal(__xar_case_k, 3):
        return 13556
    elif al_equal(__xar_case_k, 4):
        return 13558
    elif al_equal(__xar_case_k, 5):
        return 13814
    else:
        return 14326

# Return the exact conservative GPR use mask read by a direct call to `tgt` (using `call-arity-m` and known RT ABIs).
def xa_be_x64_lv_call_use_mask(tgt, call_arity_m):
    arity = (None if (call_arity_m is None) else call_arity_m.get(tgt))
    if (al_equal(tgt, "rt_tail_guard_chk") or al_equal(tgt, "rt_tail_guard")):
        return 65535
    elif (al_equal(tgt, "rt_call_clo") or al_equal(tgt, "rt_call_clo_vec")):
        return 13556
    elif (not (arity is None)):
        return xa_be_x64_lv_arity_use_mask(arity)
    elif (stringp(tgt) and (al_len(tgt) >= 4) and al_truthy(string_eq_at(tgt, 0, "rt_"))):
        if (al_equal(tgt, "rt_prim_oob") or
            al_equal(tgt, "rt_prim_oob_val") or
            al_equal(tgt, "rt_div_zero") or
            al_equal(tgt, "rt_gc_oom") or
            al_equal(tgt, "rt_sandbox_fuel_err") or
            al_equal(tgt, "rt_sb_stack_err") or
            al_equal(tgt, "rt_err_catch_depth")):
            return 13360
        elif al_equal(tgt, "rt_fatal_str"):
            return 13488
        elif al_truthy(xa_be_x64_rt_variadic_p(tgt)):
            return 13552
        elif (al_equal(tgt, "rt_err_type") or
            al_equal(tgt, "rt_err_pair") or
            al_equal(tgt, "rt_err_not_num") or
            al_equal(tgt, "rt_err_i64_val") or
            al_equal(tgt, "rt_err_arity") or
            al_equal(tgt, "rt_err_i64raw_ovf") or
            al_equal(tgt, "rt_err_not_str") or
            al_equal(tgt, "rt_err_not_vec") or
            al_equal(tgt, "rt_err_not_map") or
            al_equal(tgt, "rt_err_not_slice") or
            al_equal(tgt, "rt_err_notfn") or
            al_equal(tgt, "rt_err_expects")):
            return 13552
        else:
            rk = xa_be_x64_rt_fixed_arity_1(tgt)
            if (rk >= 0):
                return (xa_be_x64_lv_arity_use_mask(rk) & 64511)
            else:
                return 14326
    elif (stringp(tgt) and (al_len(tgt) >= 4) and al_truthy(string_eq_at(tgt, 0, "xfn_"))):
        return 14326
    else:
        return 14327

# A lane of -1 was never written. Some cold-call root checks distinguish an absent lane from an explicit zero.
def xa_be_x64_lv_get(live_in, bid):
    v = al_vec_ref(live_in, bid)
    if (v < 0):
        return None
    else:
        return v

# Compute the 17-bit liveness mask (bits 0..15 = GPRs, bit 16 = RFLAGS) immediately BEFORE `ins` given `live` after.
# Conservatively over-approximates reads and under-approximates defs for every x86-64 IR opcode 0..176. A call also
# reads the GC root registers rbx/r14/r15 (49160): a callee saves them into GC-scanned slots, so the nil scrub of a
# dead arena pointer before `rt_arena_exit` (xa-be-x64-emit-arena-exit) must never be deleted as a dead def.
def xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186):
        return live
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        tgt = nth(2, ins)
        tbid = lbl_to_bid.get(tgt)
        t_raw = (None if (tbid is None) else xa_be_x64_lv_get(live_in_m, tbid))
        t_in = ((0 if (t_raw is None) else t_raw) if (not (tbid is None)) else (13360 if al_equal(tgt, "rt_sb_stack_err") else 65535))
        return (live | (65536 | t_in))
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        tgt = head(tail(ins))
        tbid = lbl_to_bid.get(tgt)
        if (not (tbid is None)):
            tr = xa_be_x64_lv_get(live_in_m, tbid)
            if (tr is None):
                return 0
            else:
                return tr
        else:
            return ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))
    elif al_equal(__xar_case_k, 21):
        return ret_mask
    elif al_equal(__xar_case_k, 60):
        return 65535
    elif al_equal(__xar_case_k, 9):
        tgt = head(tail(ins))
        if al_equal(tgt, "rt_tail_guard_chk"):
            return 65535
        else:
            return ((live & 61496) | (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)))
    elif al_equal(__xar_case_k, 59):
        return ((live & 61496) | (63486 | al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 1):
        return ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132):
        return (live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        return ((live & 65535) | al_wrap((1 << (head(tail(ins)) & 63))))
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        db = al_wrap((1 << (head(tail(ins)) & 63)))
        if al_truthy(xa_peep_nop_p(ins)):
            return (live | db)
        else:
            return ((live & 65535) | db)
    elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92):
        return (live | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 18):
        return (live | (16 | al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 19):
        return ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | 16)
    elif al_equal(__xar_case_k, 20):
        return (live | 16)
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28):
        return ((live & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 263):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26):
        return ((live & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        d = head(tail(ins))
        s = nth(2, ins)
        if al_num_eq(d, s):
            return (live & (131071 ^ (65536 | al_wrap((1 << (d & 63))))))
        else:
            return ((live & 65535) | (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63)))))
    elif al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
        return (live | (65536 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))))
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141):
        return (live | al_wrap((1 << (head(tail(ins)) & 63))))
    elif al_equal(__xar_case_k, 37):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return (live | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 211):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 52):
        return ((live & (131071 ^ 4)) | 1)
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
        return (live | 194)
    elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return (live | 131)
    elif al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139):
        return ((live & (131071 ^ al_wrap((1 << (head(tail(ins)) & 63))))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67):
        return (live | (2 | al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
        return ((live & (131071 ^ 5)) | (1 | al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238):
        return (live | (5 | al_wrap((1 << (head(tail(ins)) & 63)))))
    elif al_equal(__xar_case_k, 68):
        return (live & (131071 ^ 5))
    elif al_equal(__xar_case_k, 69):
        return ((live & (131071 ^ (65536 | al_wrap((1 << (head(tail(ins)) & 63)))))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return (live | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 74):
        return ((live & 65535) | (1 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
    elif al_equal(__xar_case_k, 76):
        return (live | (65536 | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))))
    elif al_equal(__xar_case_k, 140):
        return (live | (65536 | al_wrap((1 << (nth(2, ins) & 63)))))
    elif al_equal(__xar_case_k, 142):
        return (live | al_wrap((1 << (head(tail(ins)) & 63))))
    elif al_equal(__xar_case_k, 145):
        return ((live & (131071 ^ al_wrap((1 << (nth(2, ins) & 63))))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 150):
        return live
    elif al_equal(__xar_case_k, 91):
        return (live & 65535)
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        return (live | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        return (live | al_wrap((1 << (head(tail(ins)) & 63))))
    elif al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265):
        return live
    else:
        return 131071

# Summarize reversed straight-line IR (calls read the GC roots just as in `lv-step`).
# Return packed `(use | kill << 17)`, or pair it with the unconsumed tail at the first conditional branch.
def xa_be_x64_lv_body_ud(rev_body, u, k, call_arity_m):
    if (rev_body is None):
        return (u | al_wrap((k << 17)))
    else:
        ins = head(rev_body)
        op = head(ins)
        rem = tail(rev_body)
        __xar_case_k = op
        if al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
            return cons((u | al_wrap((k << 17))), rev_body)
        elif al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 186) or al_equal(__xar_case_k, 150) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 202) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226) or al_equal(__xar_case_k, 262) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 265):
            return xa_be_x64_lv_body_ud(rem, u, k, call_arity_m)
        elif al_equal(__xar_case_k, 9):
            tgt = head(tail(ins))
            if al_equal(tgt, "rt_tail_guard_chk"):
                return xa_be_x64_lv_body_ud(rem, 65535, (k | 65536), call_arity_m)
            else:
                return xa_be_x64_lv_body_ud(rem, ((u & 61496) | (49160 | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))), (k | 69575), call_arity_m)
        elif al_equal(__xar_case_k, 59):
            return xa_be_x64_lv_body_ud(rem, ((u & 61496) | (63486 | al_wrap((1 << (head(tail(ins)) & 63))))), (k | 69575), call_arity_m)
        elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
            db = al_wrap((1 << (head(tail(ins)) & 63)))
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(2, ins) & 63)))), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132):
            db = al_wrap((1 << (head(tail(ins)) & 63)))
            return xa_be_x64_lv_body_ud(rem, (u & (131071 ^ db)), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
            return xa_be_x64_lv_body_ud(rem, ((u & 65535) | al_wrap((1 << (head(tail(ins)) & 63)))), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
            db = al_wrap((1 << (head(tail(ins)) & 63)))
            if al_truthy(xa_peep_nop_p(ins)):
                return xa_be_x64_lv_body_ud(rem, (u | db), k, call_arity_m)
            else:
                return xa_be_x64_lv_body_ud(rem, ((u & 65535) | db), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92):
            return xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (nth(2, ins) & 63)))), k, call_arity_m)
        elif al_equal(__xar_case_k, 18):
            return xa_be_x64_lv_body_ud(rem, (u | (16 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 19):
            db = al_wrap((1 << (head(tail(ins)) & 63)))
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | 16), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 20):
            return xa_be_x64_lv_body_ud(rem, (u | 16), k, call_arity_m)
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 28):
            return xa_be_x64_lv_body_ud(rem, ((u & 65535) | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 263):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
            d = head(tail(ins))
            s = nth(2, ins)
            if al_num_eq(d, s):
                db = (65536 | al_wrap((1 << (d & 63))))
                return xa_be_x64_lv_body_ud(rem, (u & (131071 ^ db)), (k | db), call_arity_m)
            else:
                return xa_be_x64_lv_body_ud(rem, ((u & 65535) | (al_wrap((1 << (d & 63))) | al_wrap((1 << (s & 63))))), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
            return xa_be_x64_lv_body_ud(rem, (u | (65536 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63)))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207):
            return xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (head(tail(ins)) & 63)))), k, call_arity_m)
        elif al_equal(__xar_case_k, 141):
            d = head(tail(ins))
            if (pairp(rem) and al_num_eq(head(head(rem)), 140) and al_num_eq(nth(2, head(rem)), d)):
                db = al_wrap((1 << (d & 63)))
                return xa_be_x64_lv_body_ud(tail(rem), ((u & (131071 ^ db)) | 65536), (k | db), call_arity_m)
            else:
                return xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (d & 63)))), k, call_arity_m)
        elif al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
            return xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (head(tail(ins)) & 63)))), k, call_arity_m)
        elif al_equal(__xar_case_k, 37):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
            db = al_wrap((1 << (head(tail(ins)) & 63)))
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 52):
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ 4)) | 1), (k | 4), call_arity_m)
        elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55):
            return xa_be_x64_lv_body_ud(rem, (u | 194), k, call_arity_m)
        elif al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
            return xa_be_x64_lv_body_ud(rem, (u | 131), k, call_arity_m)
        elif al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 67):
            return xa_be_x64_lv_body_ud(rem, (u | (2 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64):
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ 5)) | (1 | al_wrap((1 << (head(tail(ins)) & 63))))), (k | 5), call_arity_m)
        elif al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238):
            return xa_be_x64_lv_body_ud(rem, (u | (5 | al_wrap((1 << (head(tail(ins)) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 68):
            return xa_be_x64_lv_body_ud(rem, (u & (131071 ^ 5)), (k | 5), call_arity_m)
        elif al_equal(__xar_case_k, 69):
            db = (65536 | al_wrap((1 << (head(tail(ins)) & 63))))
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(2, ins) & 63)))), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 74):
            return xa_be_x64_lv_body_ud(rem, ((u & 65535) | (1 | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 76):
            return xa_be_x64_lv_body_ud(rem, (u | (65536 | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 140):
            return xa_be_x64_lv_body_ud(rem, (u | (65536 | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 145):
            db = al_wrap((1 << (nth(2, ins) & 63)))
            return xa_be_x64_lv_body_ud(rem, ((u & (131071 ^ db)) | al_wrap((1 << (nth(3, ins) & 63)))), (k | db), call_arity_m)
        elif al_equal(__xar_case_k, 91):
            return xa_be_x64_lv_body_ud(rem, (u & 65535), (k | 65536), call_arity_m)
        elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
            return xa_be_x64_lv_body_ud(rem, (u | al_wrap((1 << (nth(2, ins) & 63)))), k, call_arity_m)
        elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))), k, call_arity_m)
        elif al_equal(__xar_case_k, 211):
            return xa_be_x64_lv_body_ud(rem, (u | (al_wrap((1 << (head(tail(ins)) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))), k, call_arity_m)
        else:
            return xa_be_x64_lv_body_ud(rem, 131071, k, call_arity_m)

# Split a flat x86-64 IR list into basic blocks at labels and unconditional terminators (keeping mid-block jccs
# inside their block to keep block counts small), dropping unreferenced local labels inline (preserving `cold-first`),
# tracking per-block `has-jcc-p` and whole-function `mv-ret-p` in a single pass.
# !unique: lbl_map: !map
def xa_be_x64_lv_split(xs, ref_m, cold_first, bid, cur_lbls, cur_rev, cur_jcc, mv_p, blks_acc, lbl_map: dict[Any, Any]):
    if (xs is None):
        b_final = (
            blks_acc
            if ((cur_lbls is None) and (cur_rev is None))
            else cons([bid, reverse(cur_lbls), cur_rev, None, cur_jcc], blks_acc)
        )
        return [reverse(b_final), lbl_map, mv_p]
    else:
        ins = head(xs)
        op = head(ins)
        if al_num_eq(op, 0):
            lbl = nth(1, ins)
            if ((not (ref_m is None)) and
                al_truthy(xa_be_x64_peep_local_lbl_p(lbl)) and
                (not (lbl in ref_m)) and
                (not al_equal(ins, cold_first))):
                return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cur_rev, cur_jcc, mv_p, blks_acc, lbl_map)
            elif (cur_rev is None):
                return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cons(ins, cur_lbls), None, None, mv_p, blks_acc, map_put(lbl_map, lbl, bid))
            else:
                nbid = al_wrap((bid + 1))
                return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, nbid, [ins], None, None, mv_p, cons([bid, reverse(cur_lbls), cur_rev, True, cur_jcc], blks_acc), map_put(lbl_map, lbl, nbid))
        elif (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 21) or al_num_eq(op, 60)):
            nbid = al_wrap((bid + 1))
            return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, nbid, None, None, None, mv_p, cons([bid, reverse(cur_lbls), cons(ins, cur_rev), None, cur_jcc], blks_acc), lbl_map)
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cons(ins, cur_rev), True, mv_p, blks_acc, lbl_map)
        else:
            mv1 = (
                mv_p
                if al_truthy(mv_p)
                else (
                    (
                        al_bool(al_num_eq(op, 71)) and
                        (al_bool(al_num_eq(nth(1, ins), 216)) or al_bool(al_num_eq(nth(1, ins), 224)))
                    ) or
                    (al_bool(al_num_eq(op, 70)) and al_bool(al_num_eq(nth(2, ins), 224)))
                )
            )
            return xa_be_x64_lv_split(tail(xs), ref_m, cold_first, bid, cur_lbls, cons(ins, cur_rev), cur_jcc, mv1, blks_acc, lbl_map)

# Pre-resolve each mid-block conditional branch and summarize the straight-line segment after it.
# The segments are consumed backwards, in the same order as the original instruction transfers.
# local
def xa_be_x64_lv_jcc_segments(rev_body, lbl_to_bid, call_arity_m, acc):
    uk = xa_be_x64_lv_body_ud(rev_body, 0, 0, call_arity_m)
    if (not pairp(uk)):
        return cons(uk, reverse(acc))
    else:
        rest = tail(uk)
        tgt = nth(2, head(rest))
        bid = lbl_to_bid.get(tgt)
        edge = ((-13361 if al_equal(tgt, "rt_sb_stack_err") else -65536) if (bid is None) else bid)
        return xa_be_x64_lv_jcc_segments(tail(rest), lbl_to_bid, call_arity_m, cons(cons(head(uk), edge), acc))

# Prepare the terminal transfer and the ordered straight-line summaries of a block with internal branches.
# local
def xa_be_x64_lv_prep_jcc(rev_insts, lbl_to_bid, call_arity_m, ret_mask):
    ins = head(rev_insts)
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        tgt = head(tail(ins))
        bid = lbl_to_bid.get(tgt)
        segs = xa_be_x64_lv_jcc_segments(tail(rev_insts), lbl_to_bid, call_arity_m, None)
        if (bid is None):
            return [head(segs), 3, ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m)), tail(segs)]
        else:
            return [head(segs), 2, bid, tail(segs)]
    elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60):
        segs = xa_be_x64_lv_jcc_segments(tail(rev_insts), lbl_to_bid, call_arity_m, None)
        return [head(segs), 3, (ret_mask if al_num_eq(op, 21) else 65535), tail(segs)]
    else:
        segs = xa_be_x64_lv_jcc_segments(rev_insts, lbl_to_bid, call_arity_m, None)
        return [head(segs), 0, 0, tail(segs)]

# Precompute body and terminal transfers once so the sweeps visit only blocks and conditional edges.
def xa_be_x64_lv_prep_blks(blks_list, lbl_to_bid, call_arity_m, ret_mask, acc):
    if (blks_list is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = head(blks_list)
        rev_insts = b[2]
        ft_p = b[3]
        has_jcc = b[4]
        if al_truthy(has_jcc):
            summary = xa_be_x64_lv_prep_jcc(rev_insts, lbl_to_bid, call_arity_m, ret_mask)
            uk = head(summary)
            return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons([b[0], b[1], rev_insts, ft_p, (uk & 131071), (uk >> 17), 4, tail(summary)], acc))
        else:
            last_ins = (head(rev_insts) if pairp(rev_insts) else None)
            lop = (-1 if (last_ins is None) else head(last_ins))
            if (al_num_eq(lop, 7) or al_num_eq(lop, 8)):
                tgt = nth(1, last_ins)
                tbid = lbl_to_bid.get(tgt)
                uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m)
                if (not (tbid is None)):
                    return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons([b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 2, tbid], acc))
                else:
                    return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons(
                        [
                            b[0],
                            b[1],
                            rev_insts,
                            None,
                            (uk & 131071),
                            (uk >> 17),
                            3,
                            ((ret_mask & 49160) | xa_be_x64_lv_call_use_mask(tgt, call_arity_m))
                        ],
                        acc
                    ))
            elif al_num_eq(lop, 21):
                uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m)
                return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons([b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 3, ret_mask], acc))
            elif al_num_eq(lop, 60):
                uk = xa_be_x64_lv_body_ud(tail(rev_insts), 0, 0, call_arity_m)
                return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons([b[0], b[1], rev_insts, None, (uk & 131071), (uk >> 17), 3, 65535], acc))
            else:
                uk = xa_be_x64_lv_body_ud(rev_insts, 0, 0, call_arity_m)
                return xa_be_x64_lv_prep_blks(tail(blks_list), lbl_to_bid, call_arity_m, ret_mask, cons([b[0], b[1], rev_insts, ft_p, (uk & 131071), (uk >> 17), 0, 0], acc))

# Apply the precomputed straight-line transfer after the terminator or the last internal edge.
# local
def xa_be_x64_lv_block_in(blk, tail_in):
    return (blk[4] | (tail_in & (131071 ^ blk[5])))

# Apply each cached conditional edge, threading ownership back to the descending block sweep.
# local
# !unique: live_in: !i64-vec
def xa_be_x64_lv_sweep_jcc(blks, i, nb, live_in: list[int], iter, chg, segs, live):
    if (segs is None):
        old = al_vec_ref(live_in, i)
        new_in = xa_be_x64_lv_block_in(al_vec_ref(blks, i), live)
        if al_num_eq(new_in, (0 if (old < 0) else old)):
            return xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, live_in, iter, chg)
        else:
            return xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, i64_vec_set(live_in, i, new_in), iter, True)
    else:
        seg = head(segs)
        uk = head(seg)
        edge = tail(seg)
        edge_in = (al_wrap((-1 - edge)) if (edge < 0) else al_vec_ref(live_in, edge))
        v = ((uk & 131071) | (live & (131071 ^ (uk >> 17))))
        return xa_be_x64_lv_sweep_jcc(blks, i, nb, live_in, iter, chg, tail(segs), (65536 | (v | (0 if (edge_in < 0) else edge_in))))

# Sweep backwards using dense live-in masks. Keep the original update order and 24-sweep fail-closed bound.
# local
# !unique: live_in: !i64-vec
def xa_be_x64_lv_sweep(blks, i, nb, live_in: list[int], iter, chg):
    if (i < 0):
        if (not al_truthy(chg)):
            return live_in
        elif (iter >= 23):
            return None
        else:
            return xa_be_x64_lv_sweep(blks, al_wrap((nb - 1)), nb, live_in, al_wrap((iter + 1)), None)
    else:
        blk = al_vec_ref(blks, i)
        tk0 = blk[6]
        ta0 = blk[7]
        mixed_p = al_bool(al_num_eq(tk0, 4))
        tk = (head(ta0) if al_truthy(mixed_p) else tk0)
        ta = (nth(1, ta0) if al_truthy(mixed_p) else ta0)
        next = al_wrap((i + 1))
        raw = (lambda __xar_k: ((al_vec_ref(live_in, next) if (al_truthy(blk[3]) and (next < nb)) else 0) if al_equal(__xar_k, 0) else (al_vec_ref(live_in, ta) if al_equal(__xar_k, 2) else ta)))(tk)
        tail_in = (0 if (raw < 0) else raw)
        if al_truthy(mixed_p):
            return xa_be_x64_lv_sweep_jcc(blks, i, nb, live_in, iter, chg, nth(2, ta0), tail_in)
        else:
            old = al_vec_ref(live_in, i)
            new_in = xa_be_x64_lv_block_in(blk, tail_in)
            if al_num_eq(new_in, (0 if (old < 0) else old)):
                return xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, live_in, iter, chg)
            else:
                return xa_be_x64_lv_sweep(blks, al_wrap((i - 1)), nb, i64_vec_set(live_in, i, new_in), iter, True)

# Solve from an untouched live-in table; retain unwritten lanes for the cold-call root analysis.
def xa_be_x64_lv_solve(blks, nb):
    return xa_be_x64_lv_sweep(blks, al_wrap((nb - 1)), nb, ([-1] * nb), 0, None)

# Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination is dead
# (respecting stack-only loads for non-faulting safety and requiring flags dead for flag-setting ops).
def xa_be_x64_lv_dead_def_p(ins, live):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 148):
        d = nth(1, ins)
        return (
            al_bool((not al_num_eq(d, 4))) and
            (al_bool((not al_num_eq(d, 5))) and al_bool(al_num_eq((live & al_wrap((1 << (d & 63)))), 0)))
        )
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 145):
        d = nth(2, ins)
        return (
            al_bool((not al_num_eq(d, 4))) and
            (al_bool((not al_num_eq(d, 5))) and al_bool(al_num_eq((live & al_wrap((1 << (d & 63)))), 0)))
        )
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        d = nth(1, ins)
        return (
            al_bool(al_num_eq(nth(2, ins), 5)) and
            (
                numberp(nth(3, ins)) and
                (
                    al_bool((nth(3, ins) < 0)) and
                    (
                        al_bool((not al_num_eq(d, 4))) and
                        (al_bool((not al_num_eq(d, 5))) and al_bool(al_num_eq((live & al_wrap((1 << (d & 63)))), 0)))
                    )
                )
            )
        )
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 163):
        d = nth(1, ins)
        return (
            al_bool((not al_num_eq(d, 4))) and
            (
                al_bool((not al_num_eq(d, 5))) and
                (
                    al_bool(al_num_eq((live & al_wrap((1 << (d & 63)))), 0)) and
                    al_bool(al_num_eq((live & 65536), 0))
                )
            )
        )
    else:
        return None

# Retarget a single-def producer instruction's destination GPR from `r` to `dst`, returning the rewritten
# instruction (or `'drop` if `(1 dst dst)`), or nil when `ins` is not a retargetable producer of `r`.
def xa_be_x64_lv_retarget_prod(ins, r, dst, flag_free_only_p):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        if al_num_eq(nth(1, ins), r):
            if al_num_eq(dst, nth(2, ins)):
                return sym("drop")
            else:
                return [1, dst, nth(2, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 132):
        if al_num_eq(nth(1, ins), r):
            return [op, dst, nth(2, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        if (al_num_eq(nth(1, ins), r) and
            (not (al_num_eq(nth(2, ins), 5) and numberp(nth(3, ins)) and (nth(3, ins) >= 16)))):
            return [op, dst, nth(2, ins), nth(3, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 145):
        if al_num_eq(nth(2, ins), r):
            return [145, nth(1, ins), dst, nth(3, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 148):
        if al_num_eq(nth(1, ins), r):
            return [148, dst, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        if al_num_eq(nth(1, ins), r):
            t4 = tail(tail(tail(tail(ins))))
            if pairp(t4):
                return [op, dst, nth(2, ins), nth(3, ins), head(t4)]
            else:
                return [op, dst, nth(2, ins), nth(3, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 163):
        if ((not al_truthy(flag_free_only_p)) and al_num_eq(nth(1, ins), r) and al_num_eq(nth(2, ins), r)):
            return [163, dst, dst]
        else:
            return None
    elif al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139):
        if ((not al_truthy(flag_free_only_p)) and al_num_eq(nth(1, ins), r)):
            return [op, dst, nth(2, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 77):
        if ((not al_truthy(flag_free_only_p)) and al_num_eq(nth(1, ins), r)):
            return [77, dst, nth(2, ins), nth(3, ins)]
        else:
            return None
    else:
        return None

# Retarget a 2-op read-modify-write ALU instruction on `r` to operate on `dst` (when `dst` is not its rhs).
def xa_be_x64_lv_retarget_rmw(ins, r, dst):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        if al_num_eq(nth(1, ins), r):
            return [op, dst, nth(2, ins)]
        else:
            return None
    elif al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62):
        if al_num_eq(nth(1, ins), r):
            return [op, dst]
        else:
            return None
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37):
        if (al_num_eq(nth(1, ins), r) and (not al_num_eq(nth(2, ins), dst))):
            return [op, dst, (dst if al_num_eq(nth(2, ins), r) else nth(2, ins))]
        else:
            return None
    else:
        return None

# Extract the read GPR bitmask of a flag-free producer instruction (for 1-instruction commute hazard check).
def xa_be_x64_lv_prod_use_mask(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 145):
        return al_wrap((1 << (nth(3, ins) & 63)))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    else:
        return 0

# Fold `(14 r base disp)` into a directly following memory op `ins1` whose base is `r` (when `r` is dead after `ins1`,
# even when `dst != r`), returning the folded memory op or nil.
def xa_be_x64_lv_fold_lea_mem(r, base, disp, ins1):
    op1 = head(ins1)
    if ((al_num_eq(op1, 2) or
            al_num_eq(op1, 38) or
            al_num_eq(op1, 135) or
            al_num_eq(op1, 143) or
            al_num_eq(op1, 245) or
            al_num_eq(op1, 261)) and
        al_num_eq(nth(2, ins1), r)):
        sum_2 = (disp + nth(3, ins1))
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            return [op1, nth(1, ins1), base, sum_2]
        else:
            return None
    elif ((al_num_eq(op1, 3) or al_num_eq(op1, 39) or al_num_eq(op1, 136) or al_num_eq(op1, 144)) and
        al_num_eq(nth(1, ins1), r) and
        (not al_num_eq(nth(3, ins1), r))):
        sum_2 = (disp + nth(2, ins1))
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            return [op1, base, sum_2, nth(3, ins1)]
        else:
            return None
    elif ((al_num_eq(op1, 40) or
            al_num_eq(op1, 42) or
            al_num_eq(op1, 44) or
            al_num_eq(op1, 187) or
            al_num_eq(op1, 120) or
            al_num_eq(op1, 246) or
            al_num_eq(op1, 247)) and
        al_num_eq(nth(2, ins1), r) and
        (not al_num_eq(nth(3, ins1), r)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1)))):
        t4 = tail(tail(tail(tail(ins1))))
        disp2 = (head(t4) if pairp(t4) else 0)
        sum_2 = (disp + disp2)
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            if al_num_eq(sum_2, 0):
                return [op1, nth(1, ins1), base, nth(3, ins1)]
            else:
                return [op1, nth(1, ins1), base, nth(3, ins1), sum_2]
        else:
            return None
    elif ((al_num_eq(op1, 41) or
            al_num_eq(op1, 43) or
            al_num_eq(op1, 45) or
            al_num_eq(op1, 188) or
            al_num_eq(op1, 248)) and
        al_num_eq(nth(1, ins1), r) and
        (not al_num_eq(nth(2, ins1), r)) and
        (not al_num_eq(nth(3, ins1), r)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(base, nth(2, ins1)))):
        t4 = tail(tail(tail(tail(ins1))))
        disp2 = (head(t4) if pairp(t4) else 0)
        sum_2 = (disp + disp2)
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            if al_num_eq(sum_2, 0):
                return [op1, base, nth(2, ins1), nth(3, ins1)]
            else:
                return [op1, base, nth(2, ins1), nth(3, ins1), sum_2]
        else:
            return None
    elif (al_num_eq(op1, 148) and
        al_num_eq(nth(2, ins1), r) and
        (not al_num_eq(nth(3, ins1), r)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(base, nth(3, ins1)))):
        sum_2 = (disp + nth(5, ins1))
        if (al_truthy(xa_be_x64_i32_fits(sum_2)) and (not (al_num_eq(base, 5) and (sum_2 < 0)))):
            return [148, nth(1, ins1), base, nth(3, ins1), nth(4, ins1), sum_2]
        else:
            return None
    else:
        return xa_be_x64_lv_fold_lea_idx(r, base, disp, ins1)

# True when the value a `lea r, ...` leaves in `r` is dead after memory op `o0` (`l0` = live after `o0`): `r` is not
# live there, or `o0` is a load or `lea-sib` overwriting `r` after forming its address from it.
def xa_be_x64_lv_lea_dies_p(r, o0, l0):
    return (
        True
        if al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0)
        else (
            (lambda __xar_k: (al_bool(al_num_eq(nth(1, o0), r)) if al_equal(__xar_k, 2) or al_equal(__xar_k, 38) or al_equal(__xar_k, 135) or al_equal(__xar_k, 143) or al_equal(__xar_k, 245) or al_equal(__xar_k, 261) or al_equal(__xar_k, 40) or al_equal(__xar_k, 42) or al_equal(__xar_k, 44) or al_equal(__xar_k, 187) or al_equal(__xar_k, 120) or al_equal(__xar_k, 148) or al_equal(__xar_k, 246) or al_equal(__xar_k, 247) else None))(head(o0))
            if pairp(o0)
            else None
        )
    )

# Index scale (1, 4 or 8) of indexed load or store opcode `op`, or 0 for any other opcode.
# local
def xa_be_x64_lv_idx_scale(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248):
        return 1
    elif al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 120):
        return 4
    elif al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 45):
        return 8
    else:
        return 0

# Fold `(14 r base disp)` into a directly following indexed load, store or `lea-sib` `ins1` that uses `r` only as its
# index (the caller proves `r` dead after `ins1`): `[b + (base + disp) * sc + d2]` is `[b + base * sc + (d2 + disp * sc)]`
# in wrapping 64-bit address arithmetic. The new index is never rsp, rbp or r11 and the memory base is never rbp, so no
# frame-slot access shape changes. Returns the folded instruction or nil.
# local
def xa_be_x64_lv_fold_lea_idx(r, base, disp, ins1):
    op1 = head(ins1)
    sc = (al_wrap((1 << (nth(4, ins1) & 63))) if al_num_eq(op1, 148) else xa_be_x64_lv_idx_scale(op1))
    if (al_num_eq(sc, 0) or
        al_num_eq(base, 4) or
        al_num_eq(base, 5) or
        al_num_eq(base, 11) or
        (not numberp(disp))):
        return None
    elif ((al_num_eq(op1, 40) or
            al_num_eq(op1, 42) or
            al_num_eq(op1, 44) or
            al_num_eq(op1, 187) or
            al_num_eq(op1, 120) or
            al_num_eq(op1, 246) or
            al_num_eq(op1, 247)) and
        al_num_eq(nth(3, ins1), r) and
        (not al_num_eq(nth(2, ins1), r)) and
        (not al_num_eq(nth(2, ins1), 5)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(nth(2, ins1), base))):
        sum_2 = (xa_idx_disp(ins1) + (disp * sc))
        if (not al_truthy(xa_be_x64_i32_fits(sum_2))):
            return None
        elif al_num_eq(sum_2, 0):
            return [op1, nth(1, ins1), nth(2, ins1), base]
        else:
            return [op1, nth(1, ins1), nth(2, ins1), base, sum_2]
    elif ((al_num_eq(op1, 41) or
            al_num_eq(op1, 43) or
            al_num_eq(op1, 45) or
            al_num_eq(op1, 188) or
            al_num_eq(op1, 248)) and
        al_num_eq(nth(2, ins1), r) and
        (not al_num_eq(nth(1, ins1), r)) and
        (not al_num_eq(nth(3, ins1), r)) and
        (not al_num_eq(nth(1, ins1), 5)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(nth(1, ins1), base))):
        sum_2 = (xa_idx_disp(ins1) + (disp * sc))
        if (not al_truthy(xa_be_x64_i32_fits(sum_2))):
            return None
        elif al_num_eq(sum_2, 0):
            return [op1, nth(1, ins1), base, nth(3, ins1)]
        else:
            return [op1, nth(1, ins1), base, nth(3, ins1), sum_2]
    elif (al_num_eq(op1, 148) and
        al_num_eq(nth(3, ins1), r) and
        (not al_num_eq(nth(2, ins1), r)) and
        (not al_num_eq(nth(2, ins1), 5)) and
        al_truthy(xa_be_x64_sib_regs_ok_p(nth(2, ins1), base))):
        sum_2 = (nth(5, ins1) + (disp * sc))
        if al_truthy(xa_be_x64_i32_fits(sum_2)):
            return [148, nth(1, ins1), nth(2, ins1), base, nth(4, ins1), sum_2]
        else:
            return None
    else:
        return None

# Check whether a flag-free instruction `ins` touches (reads or writes) register `r` (for `setcc+cmovcc` collapse).
def xa_be_x64_lv_transp_touches_p(ins, r):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
        return al_bool(al_num_eq(nth(1, ins), r))
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return (al_bool(al_num_eq(nth(1, ins), r)) or al_bool(al_num_eq(nth(2, ins), r)))
    elif al_equal(__xar_case_k, 148):
        return (
            al_bool(al_num_eq(nth(1, ins), r)) or
            (al_bool(al_num_eq(nth(2, ins), r)) or al_bool(al_num_eq(nth(3, ins), r)))
        )
    else:
        return True

# Check whether `ins` is a pure flag-free GPR/load op safe to keep across `setcc+movzx+test+cmovcc` collapse.
def xa_be_x64_lv_cmov_transp_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 148):
        return True
    else:
        return None

# Scan up to `rem` flag-transparent instructions after `test r, r` to find a `(76 "e"|"ne" dst src)` with flags dead.
def xa_be_x64_lv_find_cmov_post(xs, ls, rem, post_acc):
    if (xs is None):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        op = head(x)
        if (al_num_eq(op, 76) and
            (al_equal(nth(1, x), "e") or al_equal(nth(1, x), "ne")) and
            al_num_eq((lx & 65536), 0)):
            return [reverse(post_acc), x, lx, tail(xs), tail(ls)]
        elif ((rem > 0) and al_truthy(xa_be_x64_lv_cmov_transp_p(x))):
            return xa_be_x64_lv_find_cmov_post(tail(xs), tail(ls), al_wrap((rem - 1)), cons(x, post_acc))
        else:
            return None

# Scan up to `rem` flag-transparent instructions (not touching `r`) after `movzx-rb r` to find `(28 r r)` + `cmovcc`.
def xa_be_x64_lv_find_cmov_pre(r, xs, ls, rem, pre_acc):
    if (xs is None):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        op = head(x)
        if (al_num_eq(op, 28) and
            al_num_eq(nth(1, x), r) and
            al_num_eq(nth(2, x), r) and
            al_num_eq((lx & al_wrap((1 << (r & 63)))), 0)):
            post = xa_be_x64_lv_find_cmov_post(tail(xs), tail(ls), 2, None)
            if (post is None):
                return None
            else:
                return cons(reverse(pre_acc), post)
        elif ((rem > 0) and
            al_truthy(xa_be_x64_lv_cmov_transp_p(x)) and
            (not al_truthy(xa_be_x64_lv_transp_touches_p(x, r)))):
            return xa_be_x64_lv_find_cmov_pre(r, tail(xs), tail(ls), al_wrap((rem - 1)), cons(x, pre_acc))
        else:
            return None

# Prepend a reversed list of rewritten instructions onto `(out . out-lives)` recomputing exact live-after masks.
def xa_be_x64_lv_prepend_rewritten(rev_xs, live, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if (rev_xs is None):
        return [live, out, out_lives]
    else:
        x = head(rev_xs)
        nl = xa_be_x64_lv_step(x, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        return xa_be_x64_lv_prepend_rewritten(tail(rev_xs), nl, cons(x, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask)

# Return the bitmask of GPRs read or written by a straight-line instruction allowed inside spill-cache promotion, or -1 if disallowed.
def xa_be_x64_lv_sc_rw_mask(ins, off):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 163):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 141):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 71):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 150):
        return 0
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 14):
        if (al_num_eq(nth(2, ins), 5) and (nth(3, ins) < 0)):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        if (al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) <= al_wrap((off + 7))) and
            (nth(2, ins) >= al_wrap((off - 7)))):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 142):
        if (al_num_eq(nth(1, ins), 5) and
            (nth(2, ins) <= al_wrap((off + 7))) and
            (nth(2, ins) >= al_wrap((off - 7)))):
            return -1
        else:
            return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 211):
        if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 148):
        if (al_num_eq(nth(2, ins), 5) and (nth(5, ins) < 0)):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        if al_num_eq(nth(1, ins), 5):
            return -1
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 76):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 140):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 145):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    else:
        return -1

# Pick a free caller-saved GPR from `(10 0 1 2 6 7 8 9)` not set in `busy-m`, preferring `pref` when eligible.
def xa_be_x64_lv_pick_free_sc(pref, busy_m, cands):
    if ((pref >= 0) and
        (al_num_eq(pref, 0) or
            al_num_eq(pref, 1) or
            al_num_eq(pref, 2) or
            al_num_eq(pref, 6) or
            al_num_eq(pref, 7) or
            al_num_eq(pref, 8) or
            al_num_eq(pref, 9) or
            al_num_eq(pref, 10)) and
        al_num_eq((busy_m & al_wrap((1 << (pref & 63)))), 0)):
        return pref
    elif (cands is None):
        return -1
    elif al_num_eq((busy_m & al_wrap((1 << (head(cands) & 63)))), 0):
        return head(cands)
    else:
        return xa_be_x64_lv_pick_free_sc(-1, busy_m, tail(cands))

# Scan up to `steps` straight-line instructions after `(3 5 off 11)` for a reload `(2 r_use 5 off)` where a free
# caller-saved GPR can cache `[rbp+off]` in place of `r11`, avoiding the store-to-load reload stall.
def xa_be_x64_lv_sc_find(xs, ls, off, steps, busy_m, mid_rev):
    if ((xs is None) or (steps <= 0)):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        xop = head(x)
        if (al_num_eq(xop, 2) and
            al_num_eq(nth(2, x), 5) and
            al_num_eq(nth(3, x), off) and
            (not al_num_eq(nth(1, x), 4)) and
            (not al_num_eq(nth(1, x), 5))):
            r_use = nth(1, x)
            rf = xa_be_x64_lv_pick_free_sc(r_use, busy_m, [10, 0, 1, 2, 6, 7, 8, 9])
            if (rf < 0):
                return None
            else:
                return [rf, r_use, mid_rev, lx, tail(xs), tail(ls)]
        else:
            rw = xa_be_x64_lv_sc_rw_mask(x, off)
            if (rw < 0):
                return None
            else:
                return xa_be_x64_lv_sc_find(tail(xs), tail(ls), off, al_wrap((steps - 1)), (busy_m | (lx | rw)), cons(x, mid_rev))

# Try Rule 5/5b/5c/6 when the next emitted instruction `o0` is a register move `(1 dst r)` with `r` dead in `l0`,
# True when `ins` is the `movsxd dst, r11d` second half of a Wave 4A-3 caller-stack `raw-i32` load pair.
# local
def xa_be_x64_lv_stk_i32_p(ins, rem):
    return (
        pairp(ins) and
        (
            al_bool(al_num_eq(head(ins), 145)) and
            (
                al_bool(al_num_eq(nth(1, ins), 32)) and
                (
                    al_bool(al_num_eq(nth(3, ins), 11)) and
                    (
                        pairp(rem) and
                        (
                            pairp(head(rem)) and
                            (
                                al_bool(al_num_eq(head(head(rem)), 135)) and
                                (
                                    al_bool(al_num_eq(nth(1, head(rem)), 11)) and
                                    (
                                        al_bool(al_num_eq(nth(2, head(rem)), 5)) and
                                        (numberp(nth(3, head(rem))) and al_bool((nth(3, head(rem)) >= 16)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True when any leaf-clone tagged `div`/`idiv` (`(65|66 rd (xa-div nm aloc bloc))`) within `steps` instructions of `xs`
# names `(gpr . r)` as its AIR operand location, so copy-retargeting must not eliminate the write to `r`.
# local
def xa_be_x64_lv_div_tag_uses_p(xs, r, steps):
    if ((xs is None) or (steps <= 0)):
        return None
    else:
        x = head(xs)
        op = head(x)
        if al_num_eq(op, 50):
            return xa_be_x64_lv_div_tag_uses_p(tail(xs), r, steps)
        elif (al_num_eq(op, 0) or al_num_eq(op, 7) or al_num_eq(op, 8)):
            return None
        elif ((al_num_eq(op, 65) or al_num_eq(op, 66)) and pairp(tail(tail(x)))):
            tag = nth(2, x)
            if (pairp(tag) and
                al_eq(head(tag), sym("xa-div")) and
                (al_equal(nth(2, tag), cons(sym("gpr"), r)) or al_equal(nth(3, tag), cons(sym("gpr"), r)))):
                return True
            else:
                return xa_be_x64_lv_div_tag_uses_p(tail(xs), r, al_wrap((steps - 1)))
        else:
            return xa_be_x64_lv_div_tag_uses_p(tail(xs), r, al_wrap((steps - 1)))

# returning `(list next-rem nlive new-out new-lives)` or nil.
def xa_be_x64_lv_try_mov_next(ins, op, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    dst = nth(1, o0)
    r = nth(2, o0)
    if (al_num_eq(dst, r) or
        al_num_eq(dst, 4) or
        al_num_eq(dst, 5) or
        al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        (not al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0)) or
        al_truthy(xa_be_x64_lv_div_tag_uses_p(tail(out), r, 12))):
        return None
    else:
        rw1 = (
            None
            if al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem))
            else xa_be_x64_lv_retarget_prod(ins, r, dst, None)
        )
        if (not (rw1 is None)):
            if al_eq(rw1, sym("drop")):
                return [rem, l0, tail(out), tail(out_lives)]
            else:
                nlive = xa_be_x64_lv_step(rw1, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                return [rem, nlive, cons(rw1, tail(out)), cons(l0, tail(out_lives))]
        elif ((al_num_eq(op, 23) or
                al_num_eq(op, 25) or
                al_num_eq(op, 26) or
                al_num_eq(op, 27) or
                al_num_eq(op, 37)) and
            al_num_eq(nth(1, ins), r) and
            al_num_eq(nth(2, ins), dst)):
            nins = [op, dst, r]
            nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        elif ((al_num_eq(op, 11) or al_num_eq(op, 12)) and
            al_num_eq(nth(1, ins), r) and
            al_num_eq((l0 & 65536), 0) and
            (not (pairp(rem) and al_num_eq(head(head(rem)), 15) and al_num_eq(nth(1, head(rem)), r))) and
            al_truthy((
                lambda disp:
                    xa_be_x64_i32_fits(disp)
            )((nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))))):
            disp = (nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))
            nins = ([1, dst, r] if al_num_eq(disp, 0) else [14, dst, r, disp])
            nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        elif (al_num_eq(op, 23) and
            al_num_eq(nth(1, ins), r) and
            al_num_eq((l0 & 65536), 0) and
            al_truthy((
                lambda s:
                    (
                        al_bool((not al_num_eq(s, 4))) and
                        (
                            al_bool((not al_num_eq(s, 5))) and
                            (al_bool((not al_num_eq((r & 7), 4))) or al_bool((not al_num_eq((s & 7), 4))))
                        )
                    )
            )(nth(2, ins)))):
            s = nth(2, ins)
            swp = al_bool(al_num_eq((s & 7), 4))
            nins = [148, dst, (s if al_truthy(swp) else r), (r if al_truthy(swp) else s), 0, 0]
            nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
        elif (al_num_eq(op, 4) or al_num_eq(op, 15) or al_num_eq(op, 16)):
            return xa_be_x64_lv_fold_const_swap(ins, op, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        elif pairp(rem):
            alu_rw = xa_be_x64_lv_retarget_rmw(ins, r, dst)
            if ((alu_rw is None) or al_truthy(xa_be_x64_lv_stk_i32_p(head(rem), tail(rem)))):
                return None
            else:
                prod_rw = xa_be_x64_lv_retarget_prod(head(rem), r, dst, None)
                if (prod_rw is None):
                    return None
                else:
                    l_mid = xa_be_x64_lv_step(alu_rw, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    if al_eq(prod_rw, sym("drop")):
                        return [tail(rem), l_mid, cons(alu_rw, tail(out)), cons(l0, tail(out_lives))]
                    else:
                        l_pre = xa_be_x64_lv_step(prod_rw, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                        return [tail(rem), l_pre, cons(prod_rw, cons(alu_rw, tail(out))), cons(l_mid, cons(l0, tail(out_lives)))]
        else:
            return None

# Destination GPR written by a retargetable single-def producer instruction, or -1 otherwise.
# local
def xa_be_x64_lv_prod_dst(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 261):
        return nth(1, ins)
    elif al_equal(__xar_case_k, 163):
        if al_num_eq(nth(1, ins), nth(2, ins)):
            return nth(1, ins)
        else:
            return -1
    elif al_equal(__xar_case_k, 145):
        return nth(2, ins)
    else:
        return -1

# Scan up to 3 independent straight-line ops past `ins` (producing `r`) for a terminal `(1 dst r)` with `r` dead,
# retargeting `ins` in place without reordering loads/stores. Returns `(list nlive new-out new-lives)` or nil.
# local
def xa_be_x64_lv_retarget_scan(ins, r, xs, ls, touched, steps, mid_rev, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if (xs is None):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        if (pairp(mid_rev) and
            al_num_eq(head(x), 1) and
            al_num_eq(nth(2, x), r) and
            al_truthy((
                lambda dst:
                    (
                        al_bool((not al_num_eq(dst, r))) and
                        (
                            al_bool((not al_num_eq(dst, 4))) and
                            (
                                al_bool((not al_num_eq(dst, 5))) and
                                (
                                    al_bool(al_num_eq((lx & al_wrap((1 << (r & 63)))), 0)) and
                                    al_bool(al_num_eq((touched & (al_wrap((1 << (r & 63))) | al_wrap((1 << (dst & 63))))), 0))
                                )
                            )
                        )
                    )
            )(nth(1, x)))):
            rw = xa_be_x64_lv_retarget_prod(ins, r, nth(1, x), None)
            if (rw is None):
                return None
            else:
                all_rev = (mid_rev if al_eq(rw, sym("drop")) else xa_append_fast(mid_rev, [rw]))
                return xa_be_x64_lv_prepend_rewritten(all_rev, lx, tail(xs), tail(ls), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        elif (steps <= 0):
            return None
        else:
            mw = xa_be_x64_lv_straight_rw_mask(x)
            if ((mw < 0) or (not al_num_eq((mw & al_wrap((1 << (r & 63)))), 0))):
                return None
            else:
                return xa_be_x64_lv_retarget_scan(ins, r, tail(xs), tail(ls), (touched | mw), al_wrap((steps - 1)), cons(x, mid_rev), lbl_to_bid, live_in_m, call_arity_m, ret_mask)

# Try Rule 5d/7 (1-op add/sub->lea commute past `o0`, or in-place producer retarget across 1..3 independent ops),
# returning `(list nlive new-out new-lives)` or nil.
def xa_be_x64_lv_try_mov_next2(ins, op, rem, o0, o1, l1, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    op0 = head(o0)
    dst = (nth(1, o1) if pairp(o1) else -1)
    r = (nth(2, o1) if pairp(o1) else -1)
    if (pairp(o1) and
        al_num_eq(head(o1), 1) and
        (not al_num_eq(dst, r)) and
        (not al_num_eq(dst, 4)) and
        (not al_num_eq(dst, 5)) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        al_num_eq((l1 & al_wrap((1 << (r & 63)))), 0) and
        (al_num_eq(op, 11) or al_num_eq(op, 12)) and
        al_num_eq(nth(1, ins), r) and
        (not (pairp(rem) and al_num_eq(head(head(rem)), 15) and al_num_eq(nth(1, head(rem)), r))) and
        al_num_eq((l1 & 65536), 0) and
        (al_num_eq(op0, 1) or al_num_eq(op0, 2) or al_num_eq(op0, 4) or al_num_eq(op0, 14)) and
        (not al_num_eq(nth(1, o0), r)) and
        (not al_num_eq(nth(1, o0), dst)) and
        (al_num_eq(op0, 4) or (not al_num_eq(nth(2, o0), r))) and
        al_truthy(xa_be_x64_i32_fits((nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))))):
        disp = (nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))
        nins = ([1, dst, r] if al_num_eq(disp, 0) else [14, dst, r, disp])
        l_mid = xa_be_x64_lv_step(nins, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        nlive = xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        return [nlive, cons(o0, cons(nins, tail(tail(out)))), cons(l_mid, cons(l1, tail(tail(out_lives))))]
    else:
        pr = xa_be_x64_lv_prod_dst(ins)
        if ((pr < 0) or
            al_num_eq(pr, 4) or
            al_num_eq(pr, 5) or
            al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem))):
            return None
        else:
            return xa_be_x64_lv_retarget_scan(ins, pr, out, out_lives, 0, 3, None, lbl_to_bid, live_in_m, call_arity_m, ret_mask)

# Return the 16-bit GPR read/write mask for a straight-line instruction with no implicit GPRs, or -1 otherwise.
def xa_be_x64_lv_straight_rw_mask(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 163):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 151):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 140) or al_equal(__xar_case_k, 171):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 248):
        return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 211):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 145):
        return (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63))))
    elif al_equal(__xar_case_k, 150):
        return 0
    else:
        return -1

# True when `(145 w r r)` is followed within `steps` straight-line instructions not touching `r` by an equal-or-narrower
# store of `r` (not using `r` as base or index) after which `r` is dead in `ls`.
# local
def xa_be_x64_lv_dead_sext_p(w, r, xs, ls, steps):
    if (xs is None):
        return None
    else:
        x = head(xs)
        lx = head(ls)
        xop = head(x)
        rbit = al_wrap((1 << (r & 63)))
        if ((al_num_eq(xop, 39) or
                (al_num_eq(xop, 144) and (w >= 16)) or
                (al_num_eq(xop, 136) and (w >= 32))) and
            al_num_eq(nth(3, x), r) and
            (not al_num_eq(nth(1, x), r))):
            return al_bool(al_num_eq((lx & rbit), 0))
        elif ((al_num_eq(xop, 41) or ((al_num_eq(xop, 43) or al_num_eq(xop, 248)) and (w >= 32))) and
            al_num_eq(nth(3, x), r) and
            (not al_num_eq(nth(1, x), r)) and
            (not al_num_eq(nth(2, x), r))):
            return al_bool(al_num_eq((lx & rbit), 0))
        elif (steps <= 0):
            return None
        else:
            rw = xa_be_x64_lv_straight_rw_mask(x)
            if ((rw >= 0) and al_num_eq((rw & rbit), 0)):
                return xa_be_x64_lv_dead_sext_p(w, r, tail(xs), tail(ls), al_wrap((steps - 1)))
            else:
                return None

# Return the GPR tested against zero by `(28 r r)` or `(10 r 0)`, or -1 otherwise.
# local
def xa_be_x64_lv_nz_test_reg(ins):
    op = head(ins)
    if (al_num_eq(op, 28) and al_num_eq(nth(1, ins), nth(2, ins))):
        return nth(1, ins)
    elif (al_num_eq(op, 10) and numberp(nth(2, ins)) and al_num_eq(nth(2, ins), 0)):
        return nth(1, ins)
    else:
        return -1

# True when `(xs, ls)` begins with `mov $imm, r11; bsf/bsr dst, src; cmove dst, r11` with `src/dst != r11` and `r11` dead after `cmove`.
# local
def xa_be_x64_lv_ctz_guard_match_p(src, xs, ls):
    if ((src >= 0) and
        (not al_num_eq(src, 11)) and
        pairp(xs) and
        pairp(tail(xs)) and
        pairp(tail(tail(xs)))):
        x0 = nth(0, xs)
        x1 = nth(1, xs)
        x2 = nth(2, xs)
        l2 = nth(2, ls)
        return (
            (
                (
                    (
                        (
                            lambda dst:
                                (
                                    al_bool((not al_num_eq(dst, 11))) and
                                    (
                                        al_bool(al_num_eq(head(x2), 76)) and
                                        (
                                            al_equal(nth(1, x2), "e") and
                                            (
                                                al_bool(al_num_eq(nth(2, x2), dst)) and
                                                (al_bool(al_num_eq(nth(3, x2), 11)) and al_bool(al_num_eq((l2 & 2048), 0)))
                                            )
                                        )
                                    )
                                )
                        )(nth(1, x1))
                        if al_num_eq(nth(2, x1), src)
                        else None
                    )
                    if (al_num_eq(head(x1), 78) or al_num_eq(head(x1), 139))
                    else None
                )
                if al_num_eq(nth(1, x0), 11)
                else None
            )
            if al_num_eq(head(x0), 4)
            else None
        )
    else:
        return None

# Drop redundant `mov $imm, r11; ...; cmove dst, r11` around `bsf`/`bsr` immediately after `test/cmp src, 0; je lbl`.
# local
def xa_be_x64_lv_rw_nz_ctz(ins, rem, o0, o0_op, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    src = xa_be_x64_lv_nz_test_reg(ins)
    if ((src >= 0) and
        (al_num_eq(o0_op, 5) or al_num_eq(o0_op, 6)) and
        al_equal(nth(1, o0), "e") and
        al_truthy(xa_be_x64_lv_ctz_guard_match_p(src, tail(out), tail(out_lives)))):
        o2 = nth(2, out)
        l3 = nth(3, out_lives)
        tail_o = tail(tail(tail(tail(out))))
        tail_l = tail(tail(tail(tail(out_lives))))
        l0_new = xa_be_x64_lv_step(o2, l3, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        l_ins = xa_be_x64_lv_step(o0, l0_new, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        nlive = xa_be_x64_lv_step(ins, l_ins, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
        return [rem, nlive, cons(ins, cons(o0, cons(o2, tail_o))), cons(l_ins, cons(l0_new, cons(l3, tail_l)))]
    else:
        return None

# Finalize a rewritten block, stripping a leading `mov $imm, r11; ...; cmove dst, r11` when `nz-r` is proven non-zero on entry.
# local
def xa_be_x64_lv_finish_blk(nz_r, out, out_lives):
    if al_truthy(xa_be_x64_lv_ctz_guard_match_p(nz_r, out, out_lives)):
        return cons(nth(1, out), tail(tail(tail(out))))
    else:
        return out

# Live-in mask of local jump target `lbl`, or -1 when it is not a block of this function or liveness is unsolved.
def xa_be_x64_lv_tgt_in(lbl, lbl_to_bid, live_in_m):
    tbid = (None if ((live_in_m is None) or (lbl_to_bid is None)) else lbl_to_bid.get(lbl))
    if (tbid is None):
        return -1
    else:
        v = xa_be_x64_lv_get(live_in_m, tbid)
        if (v is None):
            return 0
        else:
            return v

# True when RFLAGS (bit 65536) is dead at jump target `lbl` (local block or external non-local ABI/trap label).
def xa_be_x64_lv_tgt_fl_dead_p(lbl, lbl_to_bid, live_in_m):
    tin = xa_be_x64_lv_tgt_in(lbl, lbl_to_bid, live_in_m)
    if (tin >= 0):
        return al_bool(al_num_eq((tin & 65536), 0))
    else:
        return al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(lbl))))

# True when flags consumer `o0` (jcc, setcc or cmovcc) reads only ZF or SF (`e`, `ne`, `s`, `ns`) and RFLAGS is dead
# after it on every path (`l0` = live after `o0`; a jcc needs a local or external target whose live-in lacks RFLAGS).
# local
def xa_be_x64_lv_zs_use_p(o0, l0, lbl_to_bid, live_in_m):
    return (
        (
            (lambda __xar_k: (xa_be_x64_lv_tgt_fl_dead_p(nth(2, o0), lbl_to_bid, live_in_m) if al_equal(__xar_k, 5) or al_equal(__xar_k, 6) else (True if al_equal(__xar_k, 76) or al_equal(__xar_k, 140) else None)))(head(o0))
            if al_truthy((
                lambda cc:
                    (al_equal(cc, "e") or (al_equal(cc, "ne") or (al_equal(cc, "s") or al_equal(cc, "ns"))))
            )(nth(1, o0)))
            else None
        )
        if al_num_eq((l0 & 65536), 0)
        else None
    )

# True when `p` leaves ZF and SF exactly as `test r, r` on its 64-bit result in `r` would: add, sub, and, or, xor, neg,
# or a shift by a count that is nonzero mod 64 (a zero count leaves RFLAGS untouched). Immediate forms with a zero
# operand are excluded because the assembler peepholes may delete them; `imul` leaves ZF and SF undefined.
# local
def xa_be_x64_lv_zs_src_p(p, r):
    return (
        (lambda __xar_k: (al_bool(al_num_eq(nth(1, p), r)) if al_equal(__xar_k, 23) or al_equal(__xar_k, 24) or al_equal(__xar_k, 25) or al_equal(__xar_k, 26) or al_equal(__xar_k, 27) or al_equal(__xar_k, 61) else ((
            al_bool(al_num_eq(nth(1, p), r)) and
            (numberp(nth(2, p)) and al_bool((not al_equal(nth(2, p), 0))))
        ) if al_equal(__xar_k, 11) or al_equal(__xar_k, 12) or al_equal(__xar_k, 31) or al_equal(__xar_k, 32) or al_equal(__xar_k, 33) else ((
            al_bool(al_num_eq(nth(1, p), r)) and
            (numberp(nth(2, p)) and al_bool((not al_num_eq((nth(2, p) & 63), 0))))
        ) if al_equal(__xar_k, 34) or al_equal(__xar_k, 35) or al_equal(__xar_k, 36) else None))))(head(p))
        if pairp(p)
        else None
    )

# `shr t, 63` (after an optional `mov t, r`) right before `test t, t` whose jcc `o0` reads ZF only: when `t` is dead
# after the jcc on both paths, returns `(cons src rest)` (the register whose sign bit the jcc can test directly and the
# instructions before the idiom), else nil.
# local
def xa_be_x64_lv_sign_src(tr, rem, o0, l0, lbl_to_bid, live_in_m):
    p = head(rem)
    if ((al_num_eq(head(o0), 5) or al_num_eq(head(o0), 6)) and
        (al_equal(nth(1, o0), "e") or al_equal(nth(1, o0), "ne")) and
        al_num_eq(head(p), 35) and
        al_num_eq(nth(1, p), tr) and
        al_equal(nth(2, p), 63) and
        al_num_eq((l0 & al_wrap((1 << (tr & 63)))), 0) and
        al_num_eq((xa_be_x64_lv_tgt_in(nth(2, o0), lbl_to_bid, live_in_m) & al_wrap((1 << (tr & 63)))), 0)):
        q = (nth(1, rem) if pairp(tail(rem)) else None)
        if (pairp(q) and
            al_num_eq(head(q), 1) and
            al_num_eq(nth(1, q), tr) and
            (not al_num_eq(nth(2, q), tr)) and
            (not al_num_eq(nth(2, q), 4)) and
            (not al_num_eq(nth(2, q), 5))):
            return cons(nth(2, q), tail(tail(rem)))
        else:
            return cons(tr, tail(rem))
    else:
        return None

# Zero-test elision at `ins` = `test r, r` / `cmp r, 0` feeding only the ZF/SF consumer `o0`: the test vanishes when
# the instruction before it already set ZF and SF from `r`, and `mov t, r; shr t, 63; test t, t; jne/je L` with `t`
# dead becomes `test r, r; js/jns L`. Returns the rewrite continuation `(rem live out out-lives)` or nil.
# local
def xa_be_x64_lv_rw_test_elide(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = xa_be_x64_lv_nz_test_reg(ins)
    if ((r < 0) or
        al_num_eq(r, 4) or
        al_num_eq(r, 5) or
        (not pairp(rem)) or
        (not al_truthy(xa_be_x64_lv_zs_use_p(o0, l0, lbl_to_bid, live_in_m)))):
        return None
    else:
        sg = xa_be_x64_lv_sign_src(r, rem, o0, l0, lbl_to_bid, live_in_m)
        if (not (sg is None)):
            nt = [28, head(sg), head(sg)]
            nj = [head(o0), ("s" if al_equal(nth(1, o0), "ne") else "ns"), nth(2, o0)]
            lj = xa_be_x64_lv_step(nj, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [
                tail(sg),
                xa_be_x64_lv_step(nt, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                cons(nt, cons(nj, tail(out))),
                cons(lj, cons(l0, tail(out_lives)))
            ]
        elif al_truthy(xa_be_x64_lv_zs_src_p(head(rem), r)):
            return [rem, live, out, out_lives]
        else:
            return None

# Zero-test rewrites at `ins` = `test r, r` / `cmp r, 0`: the guarded `bsf`/`bsr` cleanup, else zero-test elision.
# local
def xa_be_x64_lv_rw_test(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    h = xa_be_x64_lv_rw_nz_ctz(ins, rem, o0, head(o0), out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    if (h is None):
        return xa_be_x64_lv_rw_test_elide(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
    else:
        return h

# Merge label `lbl`'s incoming non-zero register provenance (`r >= 0` or `-1` for mixed/poisoned) into `m`.
# local
def xa_be_x64_lv_nz_lbl_merge(m, lbl, r):
    cur = m.get(lbl)
    if (cur is None):
        return map_put(m, lbl, r)
    elif al_num_eq(cur, r):
        return m
    else:
        return map_put(m, lbl, -1)

# Scan one block's reversed instructions for `test/cmp r, 0; jne lbl` provenance, poisoning all other label uses;
# returns `nil` if an indirect `jmp-r` (op 60) is present.
# local
def xa_be_x64_lv_nz_scan_rev(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        __xar_case_k = op
        if al_equal(__xar_case_k, 60):
            return None
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
            r = (xa_be_x64_lv_nz_test_reg(head(rest)) if (al_equal(nth(1, ins), "ne") and pairp(rest)) else -1)
            return xa_be_x64_lv_nz_scan_rev(rest, xa_be_x64_lv_nz_lbl_merge(m, nth(2, ins), r))
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            return xa_be_x64_lv_nz_scan_rev(rest, map_put(m, nth(1, ins), -1))
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 180):
            return xa_be_x64_lv_nz_scan_rev(rest, map_put(m, nth(2, ins), -1))
        else:
            return xa_be_x64_lv_nz_scan_rev(rest, m)

# Build a map from local labels to a GPR guaranteed non-zero on every incoming edge, or `nil` if indirect jumps exist.
# local
def xa_be_x64_lv_nz_lbls(blks, i, nb, m):
    if (i >= nb):
        return m
    else:
        m1 = xa_be_x64_lv_nz_scan_rev((al_vec_ref(blks, i))[2], m)
        if (m1 is None):
            return None
        else:
            return xa_be_x64_lv_nz_lbls(blks, al_wrap((i + 1)), nb, m1)

# Per-opcode backward liveness folds for `xa-be-x64-lv-rewrite-blk`, falling through to `xa-be-x64-lv-rw-extra`.
# local
def xa_be_x64_lv_rw_op(ins, op, rem, live, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, local_slot_m):
    hit = (lambda __xar_k: (xa_be_x64_lv_rw_test(ins, rem, live, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask) if al_equal(__xar_k, 10) or al_equal(__xar_k, 28) else (xa_be_x64_lv_rw_setcc(ins, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask) if al_equal(__xar_k, 140) else ((
        lambda r:
            ((
                lambda nd:
                    (
                        lambda nins:
                            [
                                rem,
                                xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                                cons(nins, tail(out)),
                                cons(l0, tail(out_lives))
                            ]
                    )((
                            [120, nd, nth(2, ins), nth(3, ins), nth(4, ins)]
                            if pairp(tail(tail(tail(tail(ins)))))
                            else [120, nd, nth(2, ins), nth(3, ins)]
                        ))
            )(nth(2, o0)) if (al_num_eq(op, 42) and
                al_num_eq(o0_op, 145) and
                al_num_eq(nth(1, o0), 32) and
                al_num_eq(nth(3, o0), r) and
                (al_num_eq(nth(2, o0), r) or al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0))) else ((
                lambda k:
                    (
                        lambda ch:
                            (
                                None
                                if (ch is None)
                                else (
                                    lambda res:
                                        [rem, nth(0, res), nth(1, res), nth(2, res)]
                                )(xa_be_x64_lv_prepend_rewritten(xa_append_fast(nth(0, ch), [ins]), nth(1, ch), nth(2, ch), nth(3, ch), lbl_to_bid, live_in_m, call_arity_m, ret_mask))
                            )
                    )(xa_be_x64_lv_shl_cmp_chain(
                            r,
                            k,
                            al_wrap((al_wrap((1 << (k & 63))) - 1)),
                            tail(out),
                            tail(out_lives),
                            lbl_to_bid,
                            live_in_m,
                            8,
                            None
                        ))
            )(nth(2, o0)) if (al_num_eq(o0_op, 34) and
                al_num_eq(nth(1, o0), r) and
                (not al_num_eq(r, 4)) and
                (not al_num_eq(r, 5)) and
                numberp(nth(2, o0)) and
                (nth(2, o0) >= 1) and
                (nth(2, o0) <= 3)) else None))
    )(nth(1, ins)) if al_equal(__xar_k, 38) or al_equal(__xar_k, 40) or al_equal(__xar_k, 135) or al_equal(__xar_k, 42) else ((
        lambda r:
            (
                (
                    lambda lbl:
                        (
                            lambda nins:
                                (
                                    lambda nlive:
                                        [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
                                )(xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask))
                        )(([16, nth(1, o0), lbl] if al_num_eq(o0_op, 2) else [17, lbl, nth(3, o0)]))
                )(nth(2, ins))
                if (al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0) and
                    ((al_num_eq(o0_op, 2) and al_num_eq(nth(2, o0), r) and al_num_eq(nth(3, o0), 0)) or
                        (al_num_eq(o0_op, 3) and
                            al_num_eq(nth(1, o0), r) and
                            al_num_eq(nth(2, o0), 0) and
                            (not al_num_eq(nth(3, o0), r)) and
                            (not al_num_eq(nth(3, o0), 11)) and
                            al_num_eq((l0 & 2048), 0))))
                else None
            )
    )(nth(1, ins)) if al_equal(__xar_k, 15) else ((
        lambda d, dp:
            (
                (
                    lambda f:
                        [
                            rem,
                            xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                            cons(f, tail(out)),
                            cons(l0, tail(out_lives))
                        ]
                )([148, d, d, nth(2, o0), 0, dp])
                if (al_num_eq(o0_op, 23) and
                    al_num_eq(nth(1, o0), d) and
                    (not al_num_eq(d, 4)) and
                    (not al_num_eq(d, 5)) and
                    al_truthy((
                        lambda s:
                            (
                                al_bool((not al_num_eq(s, d))) and
                                (al_bool((not al_num_eq(s, 4))) and al_bool((not al_num_eq(s, 5))))
                            )
                    )(nth(2, o0))) and
                    al_num_eq((l0 & 65536), 0) and
                    al_truthy(xa_be_x64_i32_fits(dp)))
                else None
            )
    )(nth(1, ins), (nth(2, ins) if al_num_eq(op, 11) else al_wrap((0 - nth(2, ins))))) if al_equal(__xar_k, 11) or al_equal(__xar_k, 12) else (xa_be_x64_lv_rw_lea(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask) if al_equal(__xar_k, 14) else ((
        lambda f:
            (
                None
                if (f is None)
                else [
                    rem,
                    xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                    cons(f, tail(out)),
                    cons(l0, tail(out_lives))
                ]
            )
    )(xa_be_x64_lv_fold_add_sib(nth(1, ins), nth(2, ins), o0, l0)) if al_equal(__xar_k, 23) else ((
        lambda f:
            (
                None
                if (f is None)
                else [
                    rem,
                    xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                    cons(f, tail(out)),
                    cons(l0, tail(out_lives))
                ]
            )
    )(xa_be_x64_lv_fold_shl_add(nth(1, ins), nth(2, ins), o0, l0)) if al_equal(__xar_k, 34) else ((
        lambda f:
            (
                None
                if (f is None)
                else [
                    rem,
                    xa_be_x64_lv_step(f, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                    cons(f, tail(out)),
                    cons(l0, tail(out_lives))
                ]
            )
    )(xa_be_x64_lv_fold_leasib(ins, o0, l0)) if al_equal(__xar_k, 148) else (xa_be_x64_lv_rw_mov(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask) if al_equal(__xar_k, 1) else None)))))))))))(op)
    if (not (hit is None)):
        return hit
    else:
        return xa_be_x64_lv_rw_extra(
            ins,
            op,
            rem,
            o0,
            o0_op,
            l0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask,
            local_slot_m
        )

# Rewrite one basic block backwards using exact 17-bit liveness (`out-lives` parallels `out`, holding the exact
# live-after mask of each instruction in `out`): dead-def deletion, zero-idiom `xor32`, dead-dst `and->test`,
# `setcc+movzx+test+jcc/cmovcc` collapse, zero-test elision, `lea`/`add`/`shl`/`lea-sib` SIB folding, multi-cmp
# `movzx/movl+shl+cmp` elision, spill-cache promotion, emergency-scratch elimination, and producer-to-copy retargeting.
def xa_be_x64_lv_rewrite_blk(rev_insts, live, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m):
    if (rev_insts is None):
        return xa_be_x64_lv_finish_blk(nz_r, out, out_lives)
    else:
        ins0 = head(rev_insts)
        rem = tail(rev_insts)
        op0_in = head(ins0)
        ins = ([163, nth(1, ins0), nth(1, ins0)] if (al_num_eq(op0_in, 4) and al_equal(nth(2, ins0), 0) and al_num_eq((live & 65536), 0)) else ([13, nth(1, ins0), nth(2, ins0)] if (al_num_eq(op0_in, 31) and
            al_truthy((
                lambda r, imm:
                    (
                        (
                            (
                                (
                                    al_bool(al_num_eq((live & al_wrap((1 << (r & 63)))), 0)) and
                                    al_bool((not al_num_eq((live & 65536), 0)))
                                )
                                if al_truthy((
                                    True
                                    if ((imm >= 0) and (imm <= 127))
                                    else (xa_be_x64_i32_fits(imm) if (not al_num_eq(r, 0)) else None)
                                ))
                                else None
                            )
                            if (not al_num_eq(r, 5))
                            else None
                        )
                        if (not al_num_eq(r, 4))
                        else None
                    )
            )(nth(1, ins0), nth(2, ins0)))) else ([28, nth(1, ins0), nth(2, ins0)] if (al_num_eq(op0_in, 26) and
            (not al_num_eq(nth(1, ins0), 4)) and
            (not al_num_eq(nth(1, ins0), 5)) and
            al_num_eq((live & al_wrap((1 << (nth(1, ins0) & 63)))), 0) and
            (not al_num_eq((live & 65536), 0))) else ([148, nth(1, ins0), nth(2, ins0), nth(2, ins0), xa_be_x64_mul_lea_sc(nth(3, ins0)), 0] if (al_num_eq(op0_in, 77) and
            al_num_eq((live & 65536), 0) and
            al_truthy((
                lambda d, s:
                    (
                        al_bool((not al_num_eq(d, 4))) and
                        (
                            al_bool((not al_num_eq(d, 5))) and
                            (
                                al_bool((not al_num_eq(s, 4))) and
                                (
                                    al_bool((not al_num_eq(s, 5))) and
                                    (al_bool((not al_num_eq((s & 7), 4))) and al_bool((xa_be_x64_mul_lea_sc(nth(3, ins0)) > 0)))
                                )
                            )
                        )
                    )
            )(nth(1, ins0), nth(2, ins0)))) else ins0))))
        op = head(ins)
        if ((al_truthy(xa_be_x64_lv_dead_def_p(ins, live)) and
                (not al_truthy(xa_be_x64_lv_stk_i32_p(ins, rem)))) or
            (al_num_eq(op, 3) and
                (not (local_slot_m is None)) and
                al_num_eq(nth(1, ins), 5) and
                (nth(2, ins) in local_slot_m) and
                al_truthy(xa_be_x64_lv_local_slot_dead_p(out, nth(2, ins)))) or
            (al_num_eq(op, 145) and
                al_num_eq(nth(2, ins), nth(3, ins)) and
                al_truthy((
                    lambda w:
                        (
                            xa_be_x64_lv_dead_sext_p(w, nth(2, ins), out, out_lives, 8)
                            if (al_num_eq(w, 8) or al_num_eq(w, 16) or al_num_eq(w, 32))
                            else None
                        )
                )(nth(1, ins))))):
            return xa_be_x64_lv_rewrite_blk(rem, live, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
        elif (out is None):
            nlive = xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return xa_be_x64_lv_rewrite_blk(rem, nlive, cons(ins, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
        else:
            o0 = head(out)
            o0_op = head(o0)
            l0 = head(out_lives)
            res_sp = (
                xa_be_x64_lv_sc_find(tail(out), tail(out_lives), nth(2, o0), 6, l0, None)
                if (al_num_eq(o0_op, 3) and
                    (not (safe_slot_min is None)) and
                    al_num_eq(nth(1, o0), 5) and
                    al_num_eq(nth(3, o0), 11) and
                    (nth(2, o0) < 0) and
                    (nth(2, o0) >= safe_slot_min) and
                    al_num_eq((l0 & 2048), 0) and
                    (not (al_num_eq(op, 2) and al_num_eq(nth(2, ins), 5) and (nth(3, ins) >= 16))) and
                    (not (xa_be_x64_lv_retarget_prod(ins, 11, 10, True) is None)))
                else None
            )
            if (not (res_sp is None)):
                off = nth(2, o0)
                rf = nth(0, res_sp)
                r_use = nth(1, res_sp)
                mid_rev = nth(2, res_sp)
                l_ld = nth(3, res_sp)
                tail_o = nth(4, res_sp)
                tail_l = nth(5, res_sp)
                ins_rw = xa_be_x64_lv_retarget_prod(ins, 11, rf, True)
                o0_rw = [3, 5, off, rf]
                pre_rev = (mid_rev if al_num_eq(rf, r_use) else cons([1, r_use, rf], mid_rev))
                all_rev = (
                    lambda w0:
                        (w0 if al_eq(ins_rw, sym("drop")) else xa_append_fast(w0, [ins_rw]))
                )(xa_append_fast(pre_rev, [o0_rw]))
                res = xa_be_x64_lv_prepend_rewritten(all_rev, l_ld, tail_o, tail_l, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                return xa_be_x64_lv_rewrite_blk(rem, nth(0, res), nth(1, res), nth(2, res), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
            else:
                op_hit = xa_be_x64_lv_rw_op(ins, op, rem, live, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask, local_slot_m)
                if (not (op_hit is None)):
                    return xa_be_x64_lv_rewrite_blk(nth(0, op_hit), nth(1, op_hit), nth(2, op_hit), nth(3, op_hit), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                else:
                    mv1 = (
                        xa_be_x64_lv_try_mov_next(ins, op, rem, o0, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                        if al_num_eq(o0_op, 1)
                        else None
                    )
                    if (not (mv1 is None)):
                        return xa_be_x64_lv_rewrite_blk(nth(0, mv1), nth(1, mv1), nth(2, mv1), nth(3, mv1), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                    else:
                        mv2 = (
                            xa_be_x64_lv_try_mov_next2(ins, op, rem, o0, nth(1, out), nth(1, out_lives), out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                            if pairp(tail(out))
                            else None
                        )
                        if (not (mv2 is None)):
                            return xa_be_x64_lv_rewrite_blk(rem, nth(0, mv2), nth(1, mv2), nth(2, mv2), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
                        else:
                            nlive = (
                                ((l0 & (131071 ^ al_wrap((1 << (nth(2, ins) & 63))))) | 65536)
                                if (al_num_eq(op, 140) and al_num_eq(o0_op, 141) and al_num_eq(nth(1, o0), nth(2, ins)))
                                else xa_be_x64_lv_step(ins, live, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                            )
                            return xa_be_x64_lv_rewrite_blk(rem, nlive, cons(ins, out), cons(live, out_lives), lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)

# Setcc-after-movzx-rb peephole: when the current `setcc r` is followed by a `movzx r, r` and a test/jcc on r,
# collapse into a direct `jcc` (materializing fallthrough constant 0/1 after `jcc` when `r` is dead at target for
# macro-fusion, or propagating through a subsequent `cmov`).
def xa_be_x64_lv_rw_setcc(ins, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if (al_num_eq(head(o0), 141) and al_num_eq(nth(1, o0), nth(2, ins))):
        r = nth(2, ins)
        if (pairp(tail(out)) and
            pairp(tail(tail(out))) and
            al_truthy((
                lambda o1, o2, l2:
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_x64_lv_tgt_fl_dead_p(nth(2, o2), lbl_to_bid, live_in_m)
                                        if al_num_eq((l2 & 65536), 0)
                                        else None
                                    )
                                    if al_truthy((True if al_equal(nth(1, o2), "ne") else xa_be_x64_invertible_cc_p(nth(1, ins))))
                                    else None
                                )
                                if (al_equal(nth(1, o2), "e") or al_equal(nth(1, o2), "ne"))
                                else None
                            )
                            if (al_num_eq(head(o2), 5) or al_num_eq(head(o2), 6))
                            else None
                        )
                        if ((al_num_eq(head(o1), 28) and al_num_eq(nth(1, o1), r) and al_num_eq(nth(2, o1), r)) or
                            (al_num_eq(head(o1), 10) and al_num_eq(nth(1, o1), r) and al_equal(nth(2, o1), 0)))
                        else None
                    )
            )(nth(1, out), nth(2, out), nth(2, out_lives)))):
            o2 = nth(2, out)
            l1 = nth(1, out_lives)
            l2 = nth(2, out_lives)
            cc = nth(1, ins)
            eff_cc = (xa_be_x64_invert_cc(cc) if al_equal(nth(1, o2), "e") else cc)
            njcc = [head(o2), eff_cc, nth(2, o2)]
            tail_o = tail(tail(tail(out)))
            tail_l = tail(tail(tail(out_lives)))
            tin = xa_be_x64_lv_tgt_in(nth(2, o2), lbl_to_bid, live_in_m)
            if al_num_eq((l1 & al_wrap((1 << (r & 63)))), 0):
                nlive = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                return [rem, nlive, cons(njcc, tail_o), cons(l2, tail_l)]
            elif ((tin >= 0) and
                al_num_eq((tin & al_wrap((1 << (r & 63)))), 0) and
                (not al_num_eq(r, 4)) and
                (not al_num_eq(r, 5))):
                fv = (1 if al_equal(nth(1, o2), "e") else 0)
                mi = ([163, r, r] if (al_num_eq(fv, 0) and al_num_eq((l2 & 65536), 0)) else [4, r, fv])
                lm = xa_be_x64_lv_step(mi, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                nlive = xa_be_x64_lv_step(njcc, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                return [rem, nlive, cons(njcc, cons(mi, tail_o)), cons(lm, cons(l2, tail_l))]
            else:
                lj = xa_be_x64_lv_step(njcc, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                lzx = xa_be_x64_lv_step(o0, lj, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                nlive = ((lj & (131071 ^ al_wrap((1 << (r & 63))))) | 65536)
                return [rem, nlive, cons(ins, cons(o0, cons(njcc, tail_o))), cons(lzx, cons(lj, cons(l2, tail_l)))]
        else:
            ex = xa_be_x64_lv_rw_setcc_extra(
                ins,
                rem,
                o0,
                out,
                out_lives,
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
            if (not (ex is None)):
                return ex
            else:
                m = xa_be_x64_lv_find_cmov_pre(r, tail(out), tail(out_lives), 2, None)
                if ((m is None) or
                    (al_equal(nth(1, nth(2, m)), "e") and (not al_truthy(xa_be_x64_invertible_cc_p(nth(1, ins)))))):
                    return None
                else:
                    pre_ts = nth(0, m)
                    post_ts = nth(1, m)
                    cmov = nth(2, m)
                    l_cmov = nth(3, m)
                    tail_o = nth(4, m)
                    tail_l = nth(5, m)
                    eff_cc = (xa_be_x64_invert_cc(nth(1, ins)) if al_equal(nth(1, cmov), "e") else nth(1, ins))
                    cmov_rw = [76, eff_cc, nth(2, cmov), nth(3, cmov)]
                    rev_seq = cons(cmov_rw, xa_append_fast(reverse(post_ts), reverse(pre_ts)))
                    res = xa_be_x64_lv_prepend_rewritten(rev_seq, l_cmov, tail_o, tail_l, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
                    return [rem, nth(0, res), nth(1, res), nth(2, res)]
    else:
        return None

# True when `o0` unconditionally overwrites `r` after reading it (so `mov r, s` can substitute `s` even if `r` is live).
# local
def xa_be_x64_lv_mov_ovw_p(o0, o0_op, r):
    __xar_case_k = o0_op
    if al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 189):
        return al_bool(al_num_eq(nth(1, o0), r))
    elif al_equal(__xar_case_k, 145):
        return al_bool(al_num_eq(nth(2, o0), r))
    else:
        return None

# `mov r, s` peephole: fold `and r,m; cmp r,k; jcc` into `test s,m; jcc` (for k=0 or single-bit k=m) or
# `lea r,[s-k]; test r,m; jcc`, and substitute source `s` into `o0` when `r` dies or `o0` overwrites `r`.
def xa_be_x64_lv_rw_mov(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = nth(1, ins)
    s = nth(2, ins)
    if ((not al_num_eq(r, s)) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        al_num_eq(o0_op, 31) and
        al_num_eq(nth(1, o0), r) and
        numberp(nth(2, o0)) and
        pairp(tail(out)) and
        pairp(tail(tail(out))) and
        al_truthy((
            lambda o1, o2, l1, l2:
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            xa_be_x64_lv_tgt_fl_dead_p(nth(2, o2), lbl_to_bid, live_in_m)
                                            if al_num_eq((l2 & 65536), 0)
                                            else None
                                        )
                                        if (al_equal(nth(1, o2), "e") or al_equal(nth(1, o2), "ne"))
                                        else None
                                    )
                                    if (al_num_eq(head(o2), 5) or al_num_eq(head(o2), 6))
                                    else None
                                )
                                if al_num_eq((l1 & al_wrap((1 << (r & 63)))), 0)
                                else None
                            )
                            if numberp(nth(2, o1))
                            else None
                        )
                        if al_num_eq(nth(1, o1), r)
                        else None
                    )
                    if al_num_eq(head(o1), 10)
                    else None
                )
        )(nth(1, out), nth(2, out), nth(1, out_lives), nth(2, out_lives)))):
        m = nth(2, o0)
        k = nth(2, nth(1, out))
        o2 = nth(2, out)
        l2 = nth(2, out_lives)
        tail_o = tail(tail(tail(out)))
        tail_l = tail(tail(tail(out_lives)))
        tok = (
            True
            if ((m >= 0) and (m <= 127))
            else (xa_be_x64_i32_fits(m) if (not al_num_eq(s, 0)) else None)
        )
        if (al_truthy(tok) and al_num_eq(k, 0)):
            nt = [13, s, m]
            lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nt, cons(o2, tail_o)), cons(lo2, cons(l2, tail_l))]
        elif (al_truthy(tok) and (m > 0) and al_equal(k, m) and al_num_eq((m & al_wrap((m - 1))), 0)):
            nt = [13, s, m]
            nj = [head(o2), xa_be_x64_invert_cc(nth(1, o2)), nth(2, o2)]
            lo2 = xa_be_x64_lv_step(nj, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            nlive = xa_be_x64_lv_step(nt, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nt, cons(nj, tail_o)), cons(lo2, cons(l2, tail_l))]
        elif ((m > 0) and (m <= 127) and al_num_eq((m & al_wrap((m + 1))), 0) and (k > 0) and (k <= m)):
            nlea = [14, r, s, al_wrap((0 - k))]
            ntst = [13, r, m]
            lo2 = xa_be_x64_lv_step(o2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            ltst = xa_be_x64_lv_step(ntst, lo2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            nlive = xa_be_x64_lv_step(nlea, ltst, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nlea, cons(ntst, cons(o2, tail_o))), cons(ltst, cons(lo2, cons(l2, tail_l)))]
        else:
            return None
    elif ((not al_num_eq(r, s)) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        (not al_num_eq(s, 4)) and
        (not al_num_eq(s, 5)) and
        (al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0) or
            al_truthy(xa_be_x64_lv_mov_ovw_p(o0, o0_op, r)))):
        nins = xa_be_x64_lv_rw_mov_subst(o0, o0_op, r, s, al_bool(al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0)))
        if (nins is None):
            return xa_be_x64_lv_fold_mov_rmw_st(
                r,
                s,
                rem,
                o0,
                out,
                out_lives,
                lbl_to_bid,
                live_in_m,
                call_arity_m,
                ret_mask
            )
        else:
            nlive = xa_be_x64_lv_step(nins, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(out_lives))]
    else:
        return xa_be_x64_lv_fold_mov_rmw_st(
            r,
            s,
            rem,
            o0,
            out,
            out_lives,
            lbl_to_bid,
            live_in_m,
            call_arity_m,
            ret_mask
        )

# Attempt to rewrite `o0` by substituting source `s` for `r` (when `r` is dead in `l0`, or `o0` overwrites `r`).
def xa_be_x64_lv_rw_mov_subst(o0, o0_op, r, s, r_dead_p):
    __xar_case_k = o0_op
    if al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13):
        if (al_truthy(r_dead_p) and al_num_eq(nth(1, o0), r)):
            return [o0_op, s, nth(2, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 31):
        if (al_truthy(r_dead_p) and
            al_num_eq(nth(1, o0), r) and
            (((nth(2, o0) >= 0) and (nth(2, o0) <= 127)) or
                ((not al_num_eq(s, 0)) and al_truthy(xa_be_x64_i32_fits(nth(2, o0)))))):
            return [13, s, nth(2, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263):
        if (al_truthy(r_dead_p) and (al_num_eq(nth(1, o0), r) or al_num_eq(nth(2, o0), r))):
            return [
                o0_op,
                (s if al_num_eq(nth(1, o0), r) else nth(1, o0)),
                (s if al_num_eq(nth(2, o0), r) else nth(2, o0))
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 261):
        if (al_num_eq(nth(2, o0), r) and (al_truthy(r_dead_p) or al_num_eq(nth(1, o0), r))):
            return [o0_op, nth(1, o0), s, nth(3, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247):
        b = nth(2, o0)
        ix = nth(3, o0)
        if ((al_num_eq(b, r) or al_num_eq(ix, r)) and (al_truthy(r_dead_p) or al_num_eq(nth(1, o0), r))):
            nb = (s if al_num_eq(b, r) else b)
            nix = (s if al_num_eq(ix, r) else ix)
            t4 = tail(tail(tail(tail(o0))))
            if pairp(t4):
                return [o0_op, nth(1, o0), nb, nix, head(t4)]
            else:
                return [o0_op, nth(1, o0), nb, nix]
        else:
            return None
    elif al_equal(__xar_case_k, 148):
        b = nth(2, o0)
        ix = nth(3, o0)
        if ((al_num_eq(b, r) or al_num_eq(ix, r)) and (al_truthy(r_dead_p) or al_num_eq(nth(1, o0), r))):
            return [
                148,
                nth(1, o0),
                (s if al_num_eq(b, r) else b),
                (s if al_num_eq(ix, r) else ix),
                nth(4, o0),
                nth(5, o0)
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 248):
        b = nth(1, o0)
        ix = nth(2, o0)
        v = nth(3, o0)
        if (al_truthy(r_dead_p) and (al_num_eq(b, r) or al_num_eq(ix, r) or al_num_eq(v, r))):
            nb = (s if al_num_eq(b, r) else b)
            nix = (s if al_num_eq(ix, r) else ix)
            nv = (s if al_num_eq(v, r) else v)
            t4 = tail(tail(tail(tail(o0))))
            if pairp(t4):
                return [o0_op, nb, nix, nv, head(t4)]
            else:
                return [o0_op, nb, nix, nv]
        else:
            return None
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144):
        if (al_truthy(r_dead_p) and (al_num_eq(nth(1, o0), r) or al_num_eq(nth(3, o0), r))):
            return [
                o0_op,
                (s if al_num_eq(nth(1, o0), r) else nth(1, o0)),
                nth(2, o0),
                (s if al_num_eq(nth(3, o0), r) else nth(3, o0))
            ]
        else:
            return None
    elif al_equal(__xar_case_k, 142):
        if (al_truthy(r_dead_p) and al_num_eq(nth(1, o0), r)):
            return [142, s, nth(2, o0), nth(3, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 37):
        if (al_truthy(r_dead_p) and al_num_eq(nth(2, o0), r) and (not al_num_eq(nth(1, o0), r))):
            return [o0_op, nth(1, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 189):
        if (al_num_eq(nth(2, o0), r) and (al_truthy(r_dead_p) or al_num_eq(nth(1, o0), r))):
            return [o0_op, nth(1, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139):
        if (al_truthy(r_dead_p) and al_num_eq(nth(2, o0), r) and (not al_num_eq(nth(1, o0), r))):
            return [o0_op, nth(1, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 77):
        if (al_num_eq(nth(2, o0), r) and (al_truthy(r_dead_p) or al_num_eq(nth(1, o0), r))):
            return [77, nth(1, o0), s, nth(3, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 76):
        if (al_truthy(r_dead_p) and al_num_eq(nth(3, o0), r) and (not al_num_eq(nth(2, o0), r))):
            return [76, nth(1, o0), nth(2, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 145):
        if (al_num_eq(nth(3, o0), r) and (al_truthy(r_dead_p) or al_num_eq(nth(2, o0), r))):
            return [145, nth(1, o0), nth(2, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 17):
        if (al_truthy(r_dead_p) and al_num_eq(nth(2, o0), r) and (not al_num_eq(s, 11))):
            return [17, nth(1, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92):
        if (al_truthy(r_dead_p) and al_num_eq(nth(2, o0), r)):
            return [o0_op, nth(1, o0), s]
        else:
            return None
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 171):
        if (al_truthy(r_dead_p) and al_num_eq(nth(2, o0), r)):
            return [o0_op, nth(1, o0), s, nth(3, o0)]
        else:
            return None
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        if (al_truthy(r_dead_p) and al_num_eq(nth(1, o0), r)):
            return [o0_op, s, nth(2, o0), nth(3, o0)]
        else:
            return None
    else:
        return None

# Rewrite from the last block to the first, prepending each rewritten body once.
# Keep the accumulated suffix out of the block rewriter so its local folds cannot cross labels.
# local
def xa_be_x64_lv_emit_blks(blks, i, nb, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_m, local_slot_m, acc):
    if (i < 0):
        return acc
    else:
        blk = al_vec_ref(blks, i)
        next = al_wrap((i + 1))
        ft_raw = (xa_be_x64_lv_get(live_in_m, next) if (al_truthy(blk[3]) and (next < nb)) else None)
        live_out = (0 if (ft_raw is None) else ft_raw)
        lbls = blk[1]
        nz_r = (
            (lambda v: (-1 if (v is None) else v))(nz_m.get(nth(1, head(lbls))))
            if ((not (nz_m is None)) and
                (i > 0) and
                (not al_truthy((al_vec_ref(blks, al_wrap((i - 1))))[3])) and
                pairp(lbls) and
                (tail(lbls) is None) and
                al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(lbls)))))
            else -1
        )
        rw_insts = xa_be_x64_lv_rewrite_blk(blk[2], live_out, None, None, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_r, local_slot_m)
        return xa_be_x64_lv_emit_blks(blks, al_wrap((i - 1)), nb, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_m, local_slot_m, xa_append_fast(lbls, xa_append_fast(rw_insts, acc)))

# Exact 17-bit (16 GPR + RFLAGS) backward liveness and dead-def/copy-retarget optimization over one function's IR,
# stripping unreferenced local labels inline (preserving `cold-first`), fast-pathing single-block leaf functions,
# seeding `mv-ret-p` so `raw-mv` and multi-return `no-tc` functions keep `rdx`/`rcx`/`r8` live at `ret`,
# and using pre-summarized O(1) block fixpoint sweeps for multi-block functions.
def xa_be_x64_liveness_opt_r3(ir_list, ref_m, cold_first, call_arity_m, safe_slot_min, mv_ret_p):
    if (ir_list is None):
        return ir_list
    else:
        dcl = xa_be_x64_lv_dup_cold_load(ir_list, ref_m, cold_first)
        ir0 = head(dcl)
        ref0 = tail(dcl)
        lslots = xa_be_x64_lv_local_slots(ir0, safe_slot_min)
        sp = xa_be_x64_lv_split(ir0, ref0, cold_first, 0, None, None, None, mv_ret_p, None, {})
        blks_raw = nth(0, sp)
        lbl_to_bid = nth(1, sp)
        ret_mask = (61759 if al_truthy(nth(2, sp)) else 61497)
        if (blks_raw is None):
            return ir0
        elif ((tail(blks_raw) is None) and (not al_truthy(al_at(head(blks_raw), 4)))):
            b0 = head(blks_raw)
            rev0 = b0[2]
            lop = (head(head(rev0)) if pairp(rev0) else -1)
            self_jmp = (
                (al_bool(al_num_eq(lop, 7)) or al_bool(al_num_eq(lop, 8))) and
                al_bool((nth(1, head(rev0)) in lbl_to_bid))
            )
            if (not al_truthy(self_jmp)):
                rw0 = xa_be_x64_lv_rewrite_blk(rev0, 0, None, None, lbl_to_bid, None, call_arity_m, ret_mask, safe_slot_min, -1, lslots)
                return xa_append_fast(b0[1], rw0)
            else:
                blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None)
                live_in_m = xa_be_x64_lv_solve(blks, 1)
                if (live_in_m is None):
                    return ir0
                else:
                    return xa_be_x64_lv_emit_blks(blks, 0, 1, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, None, lslots, None)
        else:
            blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, call_arity_m, ret_mask, None)
            nb = al_len(blks)
            live_in_m = xa_be_x64_lv_solve(blks, nb)
            if (live_in_m is None):
                return ir0
            else:
                nz_m = (xa_be_x64_lv_nz_lbls(blks, 0, nb, {}) if (nb > 1) else None)
                out_ir = xa_be_x64_lv_emit_blks(blks, al_wrap((nb - 1)), nb, lbl_to_bid, live_in_m, call_arity_m, ret_mask, safe_slot_min, nz_m, lslots, None)
                s1 = xa_be_x64_lv_sink_setcc_cold(out_ir, cold_first, lbl_to_bid, live_in_m)
                return xa_be_x64_lv_sink_rot_loops(
                    s1,
                    cold_first,
                    safe_slot_min,
                    lbl_to_bid,
                    live_in_m,
                    call_arity_m,
                    ret_mask
                )

# Backwards-compatible 5-argument liveness pass entry point (`mv-ret-p` inferred from TC ops only).
def xa_be_x64_liveness_opt_r2(ir_list, ref_m, cold_first, call_arity_m, safe_slot_min):
    return xa_be_x64_liveness_opt_r3(ir_list, ref_m, cold_first, call_arity_m, safe_slot_min, None)

# Backwards-compatible 4-argument liveness pass entry point (spill-cache promotion disabled).
def xa_be_x64_liveness_opt_ex(ir_list, ref_m, cold_first, call_arity_m):
    return xa_be_x64_liveness_opt_r2(ir_list, ref_m, cold_first, call_arity_m, None)

# Backwards-compatible 1-argument liveness pass entry point.
def xa_be_x64_liveness_opt(ir_list):
    return xa_be_x64_liveness_opt_ex(ir_list, None, None, None)

# Copy the unchanged run up to `stop` onto the reversed edited prefix, only when an edit needs it.
# local
def xa_be_x64_br_flush(xs, stop, acc):
    if al_eq(xs, stop):
        return acc
    else:
        return xa_be_x64_br_flush(tail(xs), stop, cons(head(xs), acc))

# Trim exposed fallthrough branches, sharing the untouched suffix. `prev` is the last emitted instruction,
# whether it lives in the pending original run or the already edited prefix.
# local
def xa_be_x64_br_clean_loop(xs, pending, prev, has_lj, acc):
    if (xs is None):
        return cons(xa_rev_prepend(acc, pending), has_lj)
    else:
        ins = head(xs)
        r1 = tail(xs)
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, 5):
            dst = nth(2, ins)
            if al_truthy(xa_be_x64_peep_leading_lbl_p(r1, dst)):
                return xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc))
            elif (pairp(r1) and
                al_num_eq(caar(r1), 7) and
                al_truthy(xa_be_x64_peep_local_lbl_p(head(tail(head(r1))))) and
                al_truthy(xa_be_x64_peep_leading_lbl_p(tail(r1), dst))):
                dst2 = head(tail(head(r1)))
                rest = tail(r1)
                pre = xa_be_x64_br_flush(pending, xs, acc)
                if al_truthy(xa_be_x64_peep_leading_lbl_p(rest, dst2)):
                    return xa_be_x64_br_clean_loop(rest, rest, prev, has_lj, pre)
                else:
                    j = [5, xa_be_x64_invert_cc(head(tail(ins))), dst2]
                    return xa_be_x64_br_clean_loop(rest, rest, j, has_lj, cons(j, pre))
            else:
                return xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc)
        elif al_equal(__xar_case_k, 7):
            dst = head(tail(ins))
            if al_truthy(xa_be_x64_peep_leading_lbl_p(r1, dst)):
                return xa_be_x64_br_clean_loop(r1, r1, prev, has_lj, xa_be_x64_br_flush(pending, xs, acc))
            elif (pairp(prev) and
                al_num_eq(head(prev), 5) and
                al_truthy(xa_be_x64_peep_local_lbl_p(dst)) and
                al_truthy(xa_be_x64_peep_leading_lbl_p(r1, nth(2, prev)))):
                j = [5, xa_be_x64_invert_cc(head(tail(prev))), dst]
                pre = xa_be_x64_br_flush(pending, xs, acc)
                return xa_be_x64_br_clean_loop(r1, r1, j, has_lj, cons(j, tail(pre)))
            else:
                return xa_be_x64_br_clean_loop(r1, pending, ins, (has_lj if al_truthy(has_lj) else xa_be_x64_peep_local_lbl_p(dst)), acc)
        else:
            return xa_be_x64_br_clean_loop(r1, pending, ins, has_lj, acc)

# Return `(cleaned-ir . has-local-jmp)` to let the caller skip stub analysis on straight-line code.
# local
def xa_be_x64_br_clean(ir):
    return xa_be_x64_br_clean_loop(ir, ir, None, None, None)

# Scan IR to count direct branch refs to local labels, detect fallthrough/aliased labels, and mark indirect targets.
def xa_be_x64_stub_scan(xs, prev_term_p, ref_cnt, fall_m, bad_m):
    if (xs is None):
        return [ref_cnt, fall_m, bad_m]
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            l = nth(1, ins)
            next_lbl = (pairp(r1) and al_bool(al_num_eq(head(head(r1)), 0)))
            fm1 = (map_put(fall_m, l, True) if ((not al_truthy(prev_term_p)) or al_truthy(next_lbl)) else fall_m)
            return xa_be_x64_stub_scan(r1, None, ref_cnt, fm1, bad_m)
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
            l = nth(2, ins)
            c = ref_cnt.get(l)
            return xa_be_x64_stub_scan(r1, None, map_put(ref_cnt, l, (1 if (c is None) else al_wrap((c + 1)))), fall_m, bad_m)
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            l = nth(1, ins)
            c = ref_cnt.get(l)
            return xa_be_x64_stub_scan(r1, True, map_put(ref_cnt, l, (1 if (c is None) else al_wrap((c + 1)))), fall_m, bad_m)
        elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 60):
            return xa_be_x64_stub_scan(r1, True, ref_cnt, fall_m, bad_m)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
            return xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, map_put(bad_m, nth(2, ins), True))
        elif al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
            return xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, map_put(bad_m, nth(1, ins), True))
        else:
            return xa_be_x64_stub_scan(r1, None, ref_cnt, fall_m, bad_m)

# Run post-liveness micro-peepholes with optional `align32-p` and explicit `single-ret-p` ABI guarantee.
def xa_be_x64_post_peep_raw_opts(ir, align32_p, single_ret_p):
    if (ir is None):
        return ir
    else:
        ir1 = xa_be_x64_pp_raw_loop(ir, xa_be_x64_pp_lbl_tails(ir, {}), align32_p, single_ret_p, None)
        if al_truthy(single_ret_p):
            return xa_be_x64_pp_ext_pass(ir1)
        else:
            return ir1

# Run post-liveness micro-peepholes conservatively without assuming single-register return ABI.
def xa_be_x64_post_peep_raw(ir):
    return xa_be_x64_post_peep_raw_opts(ir, None, None)

# True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
# local
def xa_be_x64_no_mv_fwd_blks_p(blks, i, n):
    if (i >= n):
        return True
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_equal(top, "tailcall") or
            al_equal(top, "tailcall.u") or
            al_equal(top, "tailcall.rt") or
            al_equal(top, "tailcall.clo") or
            al_equal(top, "h.catch-ret")):
            return None
        else:
            return xa_be_x64_no_mv_fwd_blks_p(blks, al_wrap((i + 1)), n)

# True when `air-fn` can only return at most 1 GPR value (in `rax`), never multi-value `rax:rdx:rcx:r8`.
# local
def xa_be_x64_single_ret_fn_p(air_fn):
    return (
        (
            lambda blks:
                xa_be_x64_no_mv_fwd_blks_p(blks, 0, xa_air_v_nblks(blks))
        )(xa_air_fn_blocks(air_fn))
        if (xa_list_len(xa_air_fn_rets(air_fn)) <= 1)
        else None
    )

# Replace rbp-framed prologue/epilogue in spill-free uncounted functions (`no-tc`+`noguard`, or call/trap-free leaves)
# with compact push/pop, and strip redundant `gs:[224]` clears on verified `"sv-nomv"` functions.
def xa_be_x64_compact_raw_frame(ir, air_fn, fr, noguard_p, has_fp_get_p):
    return xa_be_x64_compact_raw_frame_ex(ir, air_fn, fr, noguard_p, has_fp_get_p, None)

def xa_be_x64_compact_raw_frame_ex(ir, air_fn, fr, noguard_p, has_fp_get_p, sysv_self_ok_p):
    ir0 = xa_be_x64_dedup_lea_r11(xa_be_x64_strip_sv_nomv(ir, air_fn))
    no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "no-tc")
    raw_ok = (no_tc_p if al_truthy(noguard_p) else None)
    fname = xa_air_fn_name(air_fn)
    is_rt_fn = ((string_eq_at(fname, 0, "rt_") if (al_len(fname) >= 3) else None) if stringp(fname) else None)
    single_ret_p = (xa_be_x64_single_ret_fn_p(air_fn) if al_truthy(noguard_p) else None)
    ir1 = (
        xa_be_x64_post_peep_raw_opts(ir0, (
            (
                al_bool((not al_truthy(is_rt_fn))) and
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "opt-size"))))
            )
            if al_truthy(no_tc_p)
            else None
        ), True)
        if al_truthy(single_ret_p)
        else ir0
    )
    res = (
        ir1
        if ((ir1 is None) or
            al_truthy(has_fp_get_p) or
            (xa_be_x64_fr_tier2_out_bytes(fr) > 0) or
            al_truthy(xa_be_x64_tier2_in_p(air_fn)) or
            al_truthy(xa_be_x64_fr_counted_p(fr)) or
            al_truthy(xa_be_x64_fr_frameless_p(fr)) or
            (al_truthy(is_rt_fn) and (not al_truthy(raw_ok))))
        else (
            lambda sc:
                (
                    (
                        xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), al_bool((not al_truthy(is_rt_fn))))
                        if al_truthy(raw_ok)
                        else ir1
                    )
                    if ((sc is None) or
                        ((not al_truthy(raw_ok)) and
                            (al_truthy(nth(1, sc)) or al_truthy(nth(2, sc)) or al_truthy(nth(3, sc))) and
                            (not (al_truthy(sysv_self_ok_p) and
                                (not al_truthy(is_rt_fn)) and
                                al_truthy(xa_be_x64_crf_self_nogc_ok_p(ir1, nth(0, sc), nth(4, sc), nth(3, sc)))))))
                    else (
                        lambda saves:
                            (
                                lambda has_ret_call:
                                    (
                                        lambda has_trap_call:
                                            (
                                                lambda has_trap_jmp:
                                                    (
                                                        lambda used_cs:
                                                            (
                                                                lambda kept0:
                                                                    (
                                                                        lambda dem:
                                                                            (
                                                                                lambda ir2:
                                                                                    (
                                                                                        lambda kept:
                                                                                            (
                                                                                                lambda k:
                                                                                                    (
                                                                                                        lambda even_k:
                                                                                                            (
                                                                                                                lambda tail_opt:
                                                                                                                    (
                                                                                                                        lambda eff_ret_call:
                                                                                                                            (
                                                                                                                                lambda pad8:
                                                                                                                                    (
                                                                                                                                        lambda pad_traps:
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    xa_be_x64_framed_raw_opt(xa_be_x64_trim_framed_cs(ir1), al_bool((not al_truthy(is_rt_fn))))
                                                                                                                                                    if al_truthy(raw_ok)
                                                                                                                                                    else ir1
                                                                                                                                                )
                                                                                                                                                if (al_truthy(xa_be_x64_crf_has_heap_p(kept)) or
                                                                                                                                                    (al_truthy(has_trap_jmp) and ((not al_truthy(even_k)) or al_truthy(pad8))))
                                                                                                                                                else xa_be_x64_crf_rewrite(
                                                                                                                                                    ir2,
                                                                                                                                                    saves,
                                                                                                                                                    xa_be_x64_crf_push_rev(kept, pad8, None),
                                                                                                                                                    xa_be_x64_crf_pop_rev(kept, pad8),
                                                                                                                                                    pad_traps,
                                                                                                                                                    tail_opt,
                                                                                                                                                    None,
                                                                                                                                                    None
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                    )(((even_k if al_truthy(has_trap_call) else None) if (not al_truthy(eff_ret_call)) else None))
                                                                                                                            )((even_k if al_truthy(eff_ret_call) else None))
                                                                                                                    )((al_bool((not al_truthy(tail_opt))) if al_truthy(has_ret_call) else None))
                                                                                                            )((
                                                                                                                    (xa_be_x64_crf_all_tail_p(ir2, saves) if al_truthy(has_ret_call) else None)
                                                                                                                    if al_num_eq(k, 0)
                                                                                                                    else None
                                                                                                                ))
                                                                                                    )(al_bool(al_num_eq((k & 1), 0)))
                                                                                            )(xa_list_len(kept))
                                                                                    )(tail(dem))
                                                                            )(head(dem))
                                                                    )(xa_be_x64_crf_demote_loop(ir1, kept0, xa_be_x64_pp_lbl_tails(ir1, {}), None))
                                                            )(xa_be_x64_crf_filter_saves(saves, used_cs, None))
                                                    )(nth(4, sc))
                                            )(nth(3, sc))
                                    )(nth(2, sc))
                            )(nth(1, sc))
                    )(nth(0, sc))
                )
        )(xa_be_x64_crf_scan(ir1, xa_be_x64_crf_lbls(ir1, {}), None, None, None, None, 0))
    )
    return xa_be_x64_uarch_post(xa_be_x64_pp_add_jcc_pass(res), fr, has_fp_get_p)

# Classify an IR opcode for the scalar XMM passes: 0 touches no XMM register, 1 is an allowed scalar (low-lane) XMM
# op, 2 is a branch, call or return ending straight-line facts, 3 is a vector op that can observe or move bits 127:64
# of an XMM register (it disqualifies the whole function; unknown future opcodes count as vector ops).
def xa_be_x64_xs_class(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 262):
        return 1
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
        return 2
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 151) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 171) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181):
        return 3
    else:
        if (op >= 192):
            return 3
        else:
            return 0

# True when `xs` touches XMM registers only through scalar ops, so no instruction reads, stores or moves bits 127:64
# into a low lane, a GPR, memory or RFLAGS, and touches at least one: every XMM register is then a 64-bit scalar.
def xa_be_x64_xs_scalar_ir_p(xs, seen):
    if (xs is None):
        return seen
    else:
        __xar_case_k = xa_be_x64_xs_class(head(head(xs)))
        if al_equal(__xar_case_k, 3):
            return None
        elif al_equal(__xar_case_k, 1):
            return xa_be_x64_xs_scalar_ir_p(tail(xs), True)
        else:
            return xa_be_x64_xs_scalar_ir_p(tail(xs), seen)

# Packed scalar-view XMM effect of an allowed op: bits 0..15 = registers read, bits 16..31 = registers whose low lane
# is overwritten without being read. Read-modify-write ops (`addsd`, `cvtsd2ss`, `addss`, `vfmadd`) only read.
def xa_be_x64_xs_ud(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
        return al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63)))
    elif al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 93):
        return al_wrap((1 << (nth(2, ins) & 63)))
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 115):
        return al_wrap((1 << (nth(3, ins) & 63)))
    elif al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 262):
        return (al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185):
        return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    elif al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162):
        return (al_wrap((1 << (nth(1, ins) & 63))) | (al_wrap((1 << (nth(2, ins) & 63))) | al_wrap((1 << (nth(3, ins) & 63)))))
    elif al_equal(__xar_case_k, 168):
        if al_num_eq(nth(1, ins), nth(2, ins)):
            return al_wrap((1 << (al_wrap((16 + nth(1, ins))) & 63)))
        else:
            return (al_wrap((1 << (nth(1, ins) & 63))) | al_wrap((1 << (nth(2, ins) & 63))))
    else:
        return 0

# Scalar-view XMM liveness before `ins` from the 16-bit mask `live` after it. Branches, calls and returns make every
# XMM register live (their targets and callees are not analysed); labels pass liveness through to the fallthrough.
def xa_be_x64_xs_live_before(ins, live):
    cls = xa_be_x64_xs_class(head(ins))
    if al_num_eq(cls, 2):
        return 65535
    elif al_num_eq(cls, 1):
        ud = xa_be_x64_xs_ud(ins)
        return ((live & (65535 ^ (ud >> 16))) | (ud & 65535))
    else:
        return live

# The XMM register an allowed scalar op writes, fully or partially, or -1 when it writes none.
def xa_be_x64_xs_dst(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 180) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 262):
        return nth(1, ins)
    else:
        return -1

# True for a scalar op whose only effect is writing the low lane of its first operand without reading it (a register
# copy, a GPR move, a frame/pool load or a zero idiom), so it can be deleted once that register is dead.
def xa_be_x64_xs_pure_def_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 180):
        return True
    elif al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114):
        return (al_bool(al_num_eq(nth(2, ins), 5)) and (numberp(nth(3, ins)) and al_bool((nth(3, ins) < 0))))
    elif al_equal(__xar_case_k, 168):
        return al_bool(al_num_eq(nth(1, ins), nth(2, ins)))
    else:
        return None

# Retarget a pure low-lane producer of XMM `(nth 1 ins)` (load, SIB load, pool load, GPR move, int conversion, copy,
# `sqrtsd`, `cvtss2sd`) to write `b` instead, reading the same sources at the same point; nil for any other op.
def xa_be_x64_xs_retarget(ins, b):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 180):
        return [head(ins), b, nth(2, ins)]
    elif al_equal(__xar_case_k, 262):
        return [262, b, nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 114):
        if (al_num_eq(nth(2, ins), 5) and numberp(nth(3, ins)) and (nth(3, ins) >= 16)):
            return None
        else:
            return [head(ins), b, nth(2, ins), nth(3, ins)]
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
        return [head(ins), b, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)]
    else:
        return None

# Fold `ins` with the instruction `o0` emitted right after it (`l0` = XMM live after `o0`): `movsd d, s; sqrtsd d, d`
# becomes `sqrtsd d, s`, and a pure producer of `a` whose value `o0` = `movsd b, a` copies on while `a` dies is
# retargeted to write `b`. Returns the replacement for both instructions, `'drop` when both vanish, or nil.
def xa_be_x64_xs_pair_rw(ins, o0, l0):
    op = head(ins)
    op0 = head(o0)
    if (al_num_eq(op, 94) and
        (al_num_eq(op0, 90) or al_num_eq(op0, 116)) and
        al_num_eq(nth(1, o0), nth(1, ins)) and
        al_num_eq(nth(2, o0), nth(1, ins))):
        return [op0, nth(1, ins), nth(2, ins)]
    elif (al_num_eq(op, 94) and
        al_num_eq(op0, 262) and
        al_num_eq(nth(1, o0), nth(1, ins)) and
        al_num_eq(nth(2, o0), nth(1, ins))):
        return [262, nth(1, ins), nth(2, ins), nth(3, o0)]
    elif ((al_num_eq(op0, 94) or al_num_eq(op0, 152)) and
        al_num_eq(nth(2, o0), nth(1, ins)) and
        (not al_num_eq(nth(1, o0), nth(1, ins))) and
        al_num_eq((l0 & al_wrap((1 << (nth(1, ins) & 63)))), 0)):
        n = xa_be_x64_xs_retarget(ins, nth(1, o0))
        if (n is None):
            return None
        elif ((al_num_eq(head(n), 94) or al_num_eq(head(n), 152)) and al_num_eq(nth(1, n), nth(2, n))):
            return sym("drop")
        elif al_num_eq(head(n), 94):
            return [152, nth(1, n), nth(2, n)]
        else:
            return n
    else:
        return None

# Emit `ins` (a scalar `movsd d, s` register copy becomes the full-width `movdqa d, s`, which register renaming
# eliminates and which carries no false dependency on `d`) or fold it into the next emitted instruction.
def xa_be_x64_xs_bwd_pair(ins, rem, live, out, outl):
    o0 = (head(out) if pairp(out) else None)
    l0 = (head(outl) if pairp(outl) else 65535)
    n = (None if (o0 is None) else xa_be_x64_xs_pair_rw(ins, o0, l0))
    if (n is None):
        e = ([152, nth(1, ins), nth(2, ins)] if al_num_eq(head(ins), 94) else ins)
        return xa_be_x64_xs_bwd(rem, xa_be_x64_xs_live_before(ins, live), cons(e, out), cons(live, outl))
    elif al_eq(n, sym("drop")):
        return xa_be_x64_xs_bwd(rem, l0, tail(out), tail(outl))
    else:
        return xa_be_x64_xs_bwd(rem, xa_be_x64_xs_live_before(n, l0), cons(n, tail(out)), cons(l0, tail(outl)))

# Backward block-local scalar XMM liveness rewrite of reversed IR `rev` (`live` = XMM live after `(car rev)`, `outl`
# parallels `out` with each instruction's live-after mask): drops self copies and dead pure defs, then folds pairs.
def xa_be_x64_xs_bwd(rev, live, out, outl):
    if (rev is None):
        return out
    else:
        ins = head(rev)
        op = head(ins)
        cls = xa_be_x64_xs_class(op)
        if al_num_eq(cls, 2):
            return xa_be_x64_xs_bwd(tail(rev), 65535, cons(ins, out), cons(live, outl))
        elif (not al_num_eq(cls, 1)):
            return xa_be_x64_xs_bwd(tail(rev), live, cons(ins, out), cons(live, outl))
        elif ((al_num_eq(op, 94) or al_num_eq(op, 152)) and al_num_eq(nth(1, ins), nth(2, ins))):
            return xa_be_x64_xs_bwd(tail(rev), live, out, outl)
        elif (al_truthy(xa_be_x64_xs_pure_def_p(ins)) and
            al_num_eq((live & al_wrap((1 << (nth(1, ins) & 63)))), 0)):
            return xa_be_x64_xs_bwd(tail(rev), live, out, outl)
        else:
            return xa_be_x64_xs_bwd_pair(ins, tail(rev), live, out, outl)

# Drop every `(key . x)` fact of alist `m` whose XMM register is `x`.
def xa_be_x64_xs_kill_reg(m, x, acc):
    if (m is None):
        return acc
    elif al_num_eq(tail(head(m)), x):
        return xa_be_x64_xs_kill_reg(tail(m), x, acc)
    else:
        return xa_be_x64_xs_kill_reg(tail(m), x, cons(head(m), acc))

# Drop every register-equality fact `(a . b)` of alist `m` naming XMM register `x` on either side.
def xa_be_x64_xs_kill_eq(m, x, acc):
    if (m is None):
        return acc
    elif (al_num_eq(head(head(m)), x) or al_num_eq(tail(head(m)), x)):
        return xa_be_x64_xs_kill_eq(tail(m), x, acc)
    else:
        return xa_be_x64_xs_kill_eq(tail(m), x, cons(head(m), acc))

# Drop every slot fact `(off . x)` whose 8-byte slot `[rbp + off]` overlaps the written bytes `[k, k + w)`.
def xa_be_x64_xs_kill_slot(m, k, w, acc):
    if (m is None):
        return acc
    elif al_truthy((
        lambda off:
            (al_bool((off < al_wrap((k + w)))) and al_bool((k < al_wrap((off + 8)))))
    )(head(head(m)))):
        return xa_be_x64_xs_kill_slot(tail(m), k, w, acc)
    else:
        return xa_be_x64_xs_kill_slot(tail(m), k, w, cons(head(m), acc))

# The XMM register a slot fact records for `[rbp + off]`, or -1.
def xa_be_x64_xs_slot_get(m, off):
    if (m is None):
        return -1
    elif al_num_eq(head(head(m)), off):
        return tail(head(m))
    else:
        return xa_be_x64_xs_slot_get(tail(m), off)

# True when equality alist `m` records that XMM registers `a` and `b` hold the same low lane.
def xa_be_x64_xs_eq_p(m, a, b):
    if (m is None):
        return None
    elif al_truthy((
        lambda p:
            (
                (al_bool(al_num_eq(head(p), a)) and al_bool(al_num_eq(tail(p), b))) or
                (al_bool(al_num_eq(head(p), b)) and al_bool(al_num_eq(tail(p), a)))
            )
    )(head(m))):
        return True
    else:
        return xa_be_x64_xs_eq_p(tail(m), a, b)

# Collapse `(4/15/16 cr val); (1 t s); (1 s cr); (1 cr t)` (or symmetric `(1 t cr); (1 cr s); (1 s t)`) with dead `t`
# into `(1 cr s); (4/15/16 s val)`, eliminating 2-cycle parallel-copy swaps after rematerialized return constants.
def xa_be_x64_lv_fold_const_swap(ins, op, rem, o0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    if ((al_num_eq(op, 4) or al_num_eq(op, 15) or al_num_eq(op, 16)) and
        pairp(tail(out)) and
        pairp(tail(tail(out)))):
        cr = nth(1, ins)
        t0 = nth(1, o0)
        s0 = nth(2, o0)
        o1 = nth(1, out)
        o2 = nth(2, out)
        l2 = nth(2, out_lives)
        s = (s0 if (al_num_eq(head(o1), 1) and
            al_num_eq(head(o2), 1) and
            al_num_eq(nth(1, o1), s0) and
            al_num_eq(nth(2, o1), cr) and
            al_num_eq(nth(1, o2), cr) and
            al_num_eq(nth(2, o2), t0)) else (nth(2, o1) if (al_num_eq(head(o1), 1) and
            al_num_eq(head(o2), 1) and
            al_num_eq(s0, cr) and
            al_num_eq(nth(1, o1), cr) and
            al_num_eq(nth(1, o2), nth(2, o1)) and
            al_num_eq(nth(2, o2), t0)) else -1))
        if ((s >= 0) and
            (not al_num_eq(s, cr)) and
            (not al_num_eq(t0, cr)) and
            (not al_num_eq(t0, s)) and
            (not al_num_eq(cr, 4)) and
            (not al_num_eq(cr, 5)) and
            (not al_num_eq(s, 4)) and
            (not al_num_eq(s, 5)) and
            (not al_num_eq(t0, 4)) and
            (not al_num_eq(t0, 5)) and
            al_num_eq((l2 & al_wrap((1 << (t0 & 63)))), 0)):
            n2 = [op, s, nth(2, ins)]
            n1 = [1, cr, s]
            lm = xa_be_x64_lv_step(n2, l2, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            nl = xa_be_x64_lv_step(n1, lm, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [
                rem,
                nl,
                cons(n1, cons(n2, tail(tail(tail(out))))),
                cons(lm, cons(l2, tail(tail(tail(out_lives)))))
            ]
        else:
            return None
    else:
        return None

# True when `(3 5 off r)` precedes `ins` within `fuel` non-clobbering ops (proving `r` still caches `[rbp+off]`).
# local
def xa_be_x64_lv_has_prior_spill_p(r, off, rem, fuel: int):
    if ((rem is None) or (fuel <= 0)):
        return None
    else:
        x = head(rem)
        op = head(x)
        if (al_num_eq(op, 3) and
            al_num_eq(nth(1, x), 5) and
            al_num_eq(nth(2, x), off) and
            al_num_eq(nth(3, x), r)):
            return True
        elif (al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 10) or
            al_num_eq(op, 13) or
            al_num_eq(op, 22) or
            al_num_eq(op, 28) or
            al_num_eq(op, 263) or
            ((al_num_eq(op, 1) or
                    al_num_eq(op, 2) or
                    al_num_eq(op, 4) or
                    al_num_eq(op, 14) or
                    al_num_eq(op, 38) or
                    al_num_eq(op, 135) or
                    al_num_eq(op, 245) or
                    al_num_eq(op, 261)) and
                (not al_num_eq(nth(1, x), r)))):
            return xa_be_x64_lv_has_prior_spill_p(r, off, tail(rem), al_wrap((fuel - 1)))
        else:
            return None

# Handle `(14 r base disp)` folds in `lv-rewrite-blk`: preserve cached spill reg across `lea; test; jcc; reload`,
# or fold `lea` directly into a following memory/SIB op (at distance 0 or across 1..2 independent pure/load ops).
def xa_be_x64_lv_rw_lea(ins, rem, o0, o0_op, l0, out, out_lives, lbl_to_bid, live_in_m, call_arity_m, ret_mask):
    r = nth(1, ins)
    base = nth(2, ins)
    disp = nth(3, ins)
    f0 = (
        xa_be_x64_lv_fold_lea_mem(r, base, disp, o0)
        if al_truthy(xa_be_x64_lv_lea_dies_p(r, o0, l0))
        else None
    )
    if (not (f0 is None)):
        return [
            rem,
            xa_be_x64_lv_step(f0, l0, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
            cons(f0, tail(out)),
            cons(l0, tail(out_lives))
        ]
    elif (al_num_eq(r, base) and
        (not al_num_eq(r, 4)) and
        (not al_num_eq(r, 5)) and
        al_num_eq(o0_op, 13) and
        al_num_eq(nth(1, o0), r) and
        al_num_eq((l0 & al_wrap((1 << (r & 63)))), 0) and
        pairp(tail(out)) and
        pairp(tail(tail(out))) and
        al_truthy((
            lambda o1, o2:
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_x64_lv_has_prior_spill_p(r, nth(3, o2), rem, 6)
                                        if (not al_num_eq(nth(1, o2), 5))
                                        else None
                                    )
                                    if (not al_num_eq(nth(1, o2), 4))
                                    else None
                                )
                                if (nth(3, o2) < -8)
                                else None
                            )
                            if al_num_eq(nth(2, o2), 5)
                            else None
                        )
                        if al_num_eq(head(o2), 2)
                        else None
                    )
                    if (al_num_eq(head(o1), 5) or al_num_eq(head(o1), 6))
                    else None
                )
        )(nth(1, out), nth(2, out)))):
        o1 = nth(1, out)
        o2 = nth(2, out)
        l2 = nth(2, out_lives)
        dst = nth(1, o2)
        tin = xa_be_x64_lv_tgt_in(nth(2, o1), lbl_to_bid, live_in_m)
        tf = (
            -1
            if (tin < 0)
            else xa_be_x64_lv_pick_free_sc(-1, (l2 | (tin | (al_wrap((1 << (r & 63))) | al_wrap((1 << (dst & 63)))))), (
                [10, 0, 1, 2, 6, 7, 8, 9]
                if (numberp(nth(2, o0)) and (nth(2, o0) >= 0) and (nth(2, o0) <= 127))
                else [10, 1, 2, 6, 7, 8, 9]
            ))
        )
        if (tf < 0):
            return None
        else:
            bseq = [o1, [13, tf, nth(2, o0)], [14, tf, r, disp]]
            rev = (bseq if al_num_eq(dst, r) else cons([1, dst, r], bseq))
            res = xa_be_x64_lv_prepend_rewritten(rev, l2, tail(tail(tail(out))), tail(tail(tail(out_lives))), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
    elif (pairp(tail(out)) and
        al_truthy(xa_be_x64_lv_lea_dies_p(r, nth(1, out), nth(1, out_lives))) and
        al_truthy((
            lambda mw:
                (
                    al_bool((mw >= 0)) and
                    (
                        al_bool(al_num_eq((mw & (al_wrap((1 << (r & 63))) | al_wrap((1 << (base & 63))))), 0)) and
                        (
                            al_bool((not al_num_eq(o0_op, 3))) and
                            (
                                al_bool((not al_num_eq(o0_op, 39))) and
                                (
                                    al_bool((not al_num_eq(o0_op, 136))) and
                                    (al_bool((not al_num_eq(o0_op, 144))) and al_bool((not al_num_eq(o0_op, 142))))
                                )
                            )
                        )
                    )
                )
        )(xa_be_x64_lv_straight_rw_mask(o0)))):
        f1 = xa_be_x64_lv_fold_lea_mem(r, base, disp, nth(1, out))
        if (f1 is None):
            return None
        else:
            l1 = nth(1, out_lives)
            l_mid = xa_be_x64_lv_step(f1, l1, lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [
                rem,
                xa_be_x64_lv_step(o0, l_mid, lbl_to_bid, live_in_m, call_arity_m, ret_mask),
                cons(o0, cons(f1, tail(tail(out)))),
                cons(l_mid, cons(l1, tail(tail(out_lives))))
            ]
    elif (pairp(tail(out)) and
        pairp(tail(tail(out))) and
        al_truthy(xa_be_x64_lv_lea_dies_p(r, nth(2, out), nth(2, out_lives))) and
        al_truthy((
            lambda m0, m1, rb:
                (al_bool((m0 >= 0)) and (al_bool((m1 >= 0)) and al_bool(al_num_eq(((m0 | m1) & rb), 0))))
        )(xa_be_x64_lv_straight_rw_mask(o0), xa_be_x64_lv_straight_rw_mask(nth(1, out)), (al_wrap((1 << (r & 63))) | al_wrap((1 << (base & 63))))))):
        f2 = xa_be_x64_lv_fold_lea_mem(r, base, disp, nth(2, out))
        if (f2 is None):
            return None
        else:
            res = xa_be_x64_lv_prepend_rewritten([f2, nth(1, out), o0], nth(2, out_lives), tail(tail(tail(out))), tail(tail(tail(out_lives))), lbl_to_bid, live_in_m, call_arity_m, ret_mask)
            return [rem, nth(0, res), nth(1, res), nth(2, res)]
    else:
        return None

# The frame bytes `(off . width)` that `ins` stores at `[rbp + off]`, `'all` when it may write any frame slot
# (rbp-based indexed stores and atomics, string moves, writing rbp or letting the frame address escape), else nil.
# Stores through any other base register never reach the unescaped frame, as in the forward GPR slot cache.
def xa_be_x64_xs_frame_write(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 142) or al_equal(__xar_case_k, 96):
        if al_num_eq(nth(1, ins), 5):
            return cons(nth(2, ins), 8)
        else:
            return None
    elif al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 115):
        if al_num_eq(nth(1, ins), 5):
            return cons(nth(2, ins), 4)
        else:
            return None
    elif al_equal(__xar_case_k, 144):
        if al_num_eq(nth(1, ins), 5):
            return cons(nth(2, ins), 2)
        else:
            return None
    elif al_equal(__xar_case_k, 39):
        if al_num_eq(nth(1, ins), 5):
            return cons(nth(2, ins), 1)
        else:
            return None
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 211) or al_equal(__xar_case_k, 248):
        if (al_num_eq(nth(1, ins), 5) or al_num_eq(nth(2, ins), 5)):
            return sym("all")
        else:
            return None
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74):
        if al_num_eq(nth(1, ins), 5):
            return sym("all")
        else:
            return None
    elif al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return sym("all")
    else:
        if (al_truthy(xa_be_x64_sh_rbp_escape_p(ins)) or
            (not al_num_eq((xa_be_x64_rcs_def_mask(ins, None) & 32), 0))):
            return sym("all")
        else:
            return None

# Same-block XMM fact update for an instruction kept as is: kill slot facts its frame store overlaps and every fact
# about the XMM register it writes, then record a frame spill `movsd [rbp + off], x` (off within `smin..-8`).
def xa_be_x64_xs_fwd_step(ins, smin, sm, em):
    w = xa_be_x64_xs_frame_write(ins)
    sm1 = (None if al_eq(w, sym("all")) else (sm if (w is None) else xa_be_x64_xs_kill_slot(sm, head(w), tail(w), None)))
    x = xa_be_x64_xs_dst(ins)
    sm2 = (sm1 if (x < 0) else xa_be_x64_xs_kill_reg(sm1, x, None))
    em2 = (em if (x < 0) else xa_be_x64_xs_kill_eq(em, x, None))
    if (al_num_eq(head(ins), 96) and
        al_num_eq(nth(1, ins), 5) and
        (nth(2, ins) < 0) and
        (nth(2, ins) >= smin) and
        (not al_truthy(xa_be_x64_list_longer_p(sm2, 24)))):
        return cons(cons(cons(nth(2, ins), nth(3, ins)), sm2), em2)
    else:
        return cons(sm2, em2)

# Forward same-block XMM store-to-load forwarding and copy elimination over straight-line code: a reload of a frame
# slot whose spilled value still sits in an XMM register becomes a register copy (or vanishes), and a copy between
# registers already holding the same low lane vanishes. Labels, calls, jumps and returns clear every fact; frame
# slots are raw (non-GC) scalar spills, so no copying-GC update can reach them.
def xa_be_x64_xs_fwd(xs, smin, sm, em, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) or
            (al_num_eq(xa_be_x64_xs_class(op), 2) and (not al_num_eq(op, 5)) and (not al_num_eq(op, 6)))):
            return xa_be_x64_xs_fwd(r1, smin, None, None, cons(ins, acc))
        elif (al_num_eq(op, 95) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) < 0) and
            (nth(3, ins) >= smin)):
            x = nth(1, ins)
            off = nth(3, ins)
            y = xa_be_x64_xs_slot_get(sm, off)
            sm1 = xa_be_x64_xs_kill_reg(sm, x, None)
            em1 = xa_be_x64_xs_kill_eq(em, x, None)
            if al_num_eq(y, x):
                return xa_be_x64_xs_fwd(r1, smin, sm, em, acc)
            elif (y >= 0):
                return xa_be_x64_xs_fwd(r1, smin, cons(cons(off, x), sm1), cons(cons(x, y), em1), cons([94, x, y], acc))
            else:
                return xa_be_x64_xs_fwd(r1, smin, (None if al_truthy(xa_be_x64_list_longer_p(sm1, 24)) else cons(cons(off, x), sm1)), em1, cons(ins, acc))
        elif ((al_num_eq(op, 94) or al_num_eq(op, 152)) and
            (al_num_eq(nth(1, ins), nth(2, ins)) or
                al_truthy(xa_be_x64_xs_eq_p(em, nth(1, ins), nth(2, ins))))):
            return xa_be_x64_xs_fwd(r1, smin, sm, em, acc)
        elif (al_num_eq(op, 94) or al_num_eq(op, 152)):
            d = nth(1, ins)
            return xa_be_x64_xs_fwd(r1, smin, xa_be_x64_xs_kill_reg(sm, d, None), cons(cons(d, nth(2, ins)), xa_be_x64_xs_kill_eq(em, d, None)), cons(ins, acc))
        else:
            st = xa_be_x64_xs_fwd_step(ins, smin, sm, em)
            return xa_be_x64_xs_fwd(r1, smin, head(st), tail(st), cons(ins, acc))

# Break partial-register false XMM dependencies before `cvtsi2sd d, r` and cross-register `sqrtsd`/`cvtss2sd`/
# `cvtsd2ss` (`d != s`) by inserting a 0-latency `pxor d, d` (op 168, flag-preserving) unless `prev` already zeroed `d`.
# local
def xa_be_x64_xs_dep_break(xs, prev, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        need_p = (
            al_bool(al_num_eq(op, 92)) or
            (
                (al_bool(al_num_eq(op, 90)) or (al_bool(al_num_eq(op, 116)) or al_bool(al_num_eq(op, 117)))) and
                al_bool((not al_num_eq(nth(1, ins), nth(2, ins))))
            )
        )
        if (al_truthy(need_p) and
            (not (pairp(prev) and
                al_num_eq(head(prev), 168) and
                al_num_eq(nth(1, prev), nth(1, ins)) and
                al_num_eq(nth(2, prev), nth(1, ins))))):
            d = nth(1, ins)
            return xa_be_x64_xs_dep_break(tail(xs), ins, cons(ins, cons([168, d, d], acc)))
        else:
            return xa_be_x64_xs_dep_break(tail(xs), ins, cons(ins, acc))

# Rewrite `jb Lf; je Lt; [jmp Lf]` (from ordered FP `==`) to `jne Lf; jb Lf; [jmp Lt]` (dropping `jmp Lt` when `Lt`
# follows), or to the 2-branch `jne Lf; jae Lt` when `Lf:` is the immediate fallthrough label, so `<` and `>` share
# one predictable `jne` and the carry branch only fires on NaN (0% taken on finite floats).
# local
def xa_be_x64_fcmp_br_opt(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        i0 = head(xs)
        r1 = tail(xs)
        i1 = (head(r1) if pairp(r1) else None)
        r2 = (tail(r1) if pairp(r1) else None)
        i2 = (head(r2) if pairp(r2) else None)
        if (al_num_eq(head(i0), 5) and
            al_equal(nth(1, i0), "b") and
            pairp(i1) and
            al_num_eq(head(i1), 5) and
            al_equal(nth(1, i1), "e") and
            (not al_equal(nth(2, i0), nth(2, i1))) and
            pairp(i2)):
            lf = nth(2, i0)
            lt = nth(2, i1)
            if (al_num_eq(head(i2), 7) and al_equal(nth(1, i2), lf)):
                r3 = tail(r2)
                fall_t = (pairp(r3) and (al_bool(al_num_eq(head(head(r3)), 0)) and al_equal(nth(1, head(r3)), lt)))
                a1 = cons([5, "b", lf], cons([5, "ne", lf], acc))
                return xa_be_x64_fcmp_br_opt(r3, (a1 if al_truthy(fall_t) else cons([7, lt], a1)))
            elif (al_num_eq(head(i2), 0) and al_equal(nth(1, i2), lf)):
                return xa_be_x64_fcmp_br_opt(r2, cons([5, "ae", lt], cons([5, "ne", lf], acc)))
            else:
                return xa_be_x64_fcmp_br_opt(r1, cons(i0, acc))
        else:
            return xa_be_x64_fcmp_br_opt(r1, cons(i0, acc))

# Scalar XMM machine peepholes for a function whose XMM use is purely scalar (never SIMD): same-block XMM
# store-to-load forwarding and copy elimination (framed functions with an unescaped frame), then block-local XMM
# liveness rewrites, emitting every remaining `movsd` register copy as a rename-eliminated full `movdqa`, followed by
# low-mispredict `f64=` branch ordering and partial-XMM dependency breaking (`pxor` before `cvtsi2sd`/`sqrtsd`).
def xa_be_x64_xs_peep(ir, fr, has_fp_get_p, safe_slot_min):
    if (ir is None):
        return ir
    else:
        s1 = (
            ir
            if (al_truthy(xa_be_x64_fr_has_simd(fr)) or (not al_truthy(xa_be_x64_xs_scalar_ir_p(ir, None))))
            else (
                lambda f:
                    xa_be_x64_xs_bwd(reverse(f), 65535, None, None)
            )((
                    ir
                    if (al_truthy(has_fp_get_p) or al_truthy(xa_be_x64_fr_frameless_p(fr)))
                    else xa_be_x64_xs_fwd(ir, safe_slot_min, None, None, None)
                ))
        )
        return xa_be_x64_xs_dep_break(xa_be_x64_fcmp_br_opt(s1, None), None, None)

# Scan template DAG `tdag` to compute node use-counts, `iv-uses`, `ones`/`zero`/`mul` flags, and `mul-inv`.
# local
def xa_be_x64_avx_dag_info_loop(tdag, i, n, uses, iv_uses, flg, mul_inv):
    if (i >= n):
        return [uses, iv_uses, nth(0, flg), nth(1, flg), nth(2, flg), mul_inv]
    else:
        nd = al_vec_ref(tdag, i)
        tag = head(nd)
        ones = nth(0, flg)
        zr = nth(1, flg)
        hmul = nth(2, flg)
        if (al_eq(tag, sym("iv")) or
            al_eq(tag, sym("inv")) or
            al_eq(tag, sym("ld")) or
            al_eq(tag, sym("acc"))):
            return xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, uses, iv_uses, flg, mul_inv)
        elif al_eq(tag, sym("un")):
            op = nth(1, nd)
            a = nth(2, nd)
            u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)))
            return xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u1, iv_uses, [
                (ones if al_truthy(ones) else al_eq(op, sym("not"))),
                (zr if al_truthy(zr) else al_eq(op, sym("neg"))),
                hmul
            ], mul_inv)
        elif al_eq(tag, sym("sh")):
            a = nth(2, nd)
            u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)))
            return xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u1, iv_uses, flg, mul_inv)
        else:
            op = nth(1, nd)
            a = nth(2, nd)
            b = nth(3, nd)
            u1 = i64_vec_set(uses, a, al_wrap((al_vec_ref(uses, a) + 1)))
            u2 = i64_vec_set(u1, b, al_wrap((al_vec_ref(u1, b) + 1)))
            mp = al_eq(op, sym("mul"))
            mi1 = (
                (
                    lambda na, nb:
                        (map_put(mul_inv, nth(1, nb), True) if al_eq(head(nb), sym("inv")) else (map_put(mul_inv, nth(1, na), True) if al_eq(head(na), sym("inv")) else mul_inv))
                )(al_vec_ref(tdag, a), al_vec_ref(tdag, b))
                if al_truthy(mp)
                else mul_inv
            )
            return xa_be_x64_avx_dag_info_loop(tdag, al_wrap((i + 1)), n, u2, iv_uses, [ones, zr, (hmul if al_truthy(hmul) else mp)], mi1)

# Add accumulator root references into `uses`.
# local
def xa_be_x64_avx_dag_add_roots(roots, uses):
    if (roots is None):
        return uses
    else:
        tid = nth(2, head(roots))
        return xa_be_x64_avx_dag_add_roots(tail(roots), i64_vec_set(uses, tid, al_wrap((al_vec_ref(uses, tid) + 1))))

# Sum total DAG uses per deduplicated `iv-vec` index into `iv-uses`.
# local
def xa_be_x64_avx_dag_sum_ivs(tdag, i, n, uses, iv_uses):
    if (i >= n):
        return iv_uses
    else:
        nd = al_vec_ref(tdag, i)
        return xa_be_x64_avx_dag_sum_ivs(tdag, al_wrap((i + 1)), n, uses, (
            (
                lambda idx:
                    i64_vec_set(iv_uses, idx, al_wrap((al_vec_ref(iv_uses, idx) + al_vec_ref(uses, i))))
            )(nth(1, nd))
            if al_eq(head(nd), sym("iv"))
            else iv_uses
        ))

# Build a list `(0 1 k k+1 ... 15)` of free YMM register indices with reserved scratch `0` and `1` first.
def xa_be_x64_avx_free_list(k, acc):
    if (k >= 16):
        return cons(0, cons(1, reverse(acc)))
    else:
        return xa_be_x64_avx_free_list(al_wrap((k + 1)), cons(k, acc))

# Allocate sequential YMM registers for list `xs` starting at `nxt`, returning `(list vec-of-ymms next-ymm)`.
# local
def xa_be_x64_avx_alloc_seq(xs, nxt, acc):
    if (xs is None):
        return [xa_air_list_to_vec(reverse(acc)), nxt]
    else:
        return xa_be_x64_avx_alloc_seq(tail(xs), al_wrap((nxt + 1)), cons(nxt, acc))

# Allocate sequential YMM registers for each key in `ks`, returning `(list map next-ymm)`.
# local
def xa_be_x64_avx_alloc_map(ks, nxt, m):
    if (ks is None):
        return [m, nxt]
    else:
        return xa_be_x64_avx_alloc_map(tail(ks), al_wrap((nxt + 1)), map_put(m, head(ks), nxt))

# Extract IV register numbers from `ivs` alist.
# local
def xa_be_x64_avx_iv_regs(ivs, acc):
    if (ivs is None):
        return reverse(acc)
    else:
        return xa_be_x64_avx_iv_regs(tail(ivs), cons(head(head(ivs)), acc))

# Assign pinned YMM registers (starting at `ymm2`, keeping `ymm0`/`ymm1` always free) for `nv` (`1` or `2`) 4-lane groups.
# Returns a 10-slot vec: `0:inv-ys 1:mhi-m 2:ones-y 3:zero-y 4:delta-m 5:iv0 6:iv1 7:acc0 8:acc1 9:free`.
# local
def xa_be_x64_avx_alloc_pins(plan, info, nv: int):
    iv_vecs = nth(1, plan)
    inv_consts = nth(2, plan)
    acc_roots = nth(3, plan)
    ivs = nth(4, plan)
    ones_p = nth(2, info)
    zero_p = nth(3, info)
    mul_inv = nth(5, info)
    r0 = xa_be_x64_avx_alloc_seq(inv_consts, 2, None)
    r1 = xa_be_x64_avx_alloc_map(map_keys(mul_inv), nth(1, r0), {})
    n0 = nth(1, r1)
    ones_y = (n0 if al_truthy(ones_p) else -1)
    n1 = (al_wrap((n0 + 1)) if al_truthy(ones_p) else n0)
    zero_y = (n1 if al_truthy(zero_p) else -1)
    n2 = (al_wrap((n1 + 1)) if al_truthy(zero_p) else n1)
    rd = xa_be_x64_avx_alloc_map(xa_be_x64_avx_iv_regs(ivs, None), n2, {})
    ri0 = xa_be_x64_avx_alloc_seq(iv_vecs, nth(1, rd), None)
    ri1 = (
        xa_be_x64_avx_alloc_seq(iv_vecs, nth(1, ri0), None)
        if al_num_eq(nv, 2)
        else [None, nth(1, ri0)]
    )
    ra0 = xa_be_x64_avx_alloc_seq(acc_roots, nth(1, ri1), None)
    ra1 = (
        xa_be_x64_avx_alloc_seq(acc_roots, nth(1, ra0), None)
        if al_num_eq(nv, 2)
        else [None, nth(1, ra0)]
    )
    end_y = nth(1, ra1)
    if (end_y > 16):
        return None
    else:
        return [
            nth(0, r0),
            nth(0, r1),
            ones_y,
            zero_y,
            nth(0, rd),
            nth(0, ri0),
            nth(0, ri1),
            nth(0, ra0),
            nth(0, ra1),
            xa_be_x64_avx_free_list(end_y, None)
        ]

# Emit GPR instructions computing affine `(base pos neg imm)` into `tmp`, prepended onto reversed `acc`.
# local
def xa_be_x64_avx_emit_aff(tmp, base, pos, neg, imm, acc):
    init_st = ([cons([1, tmp, base], acc), pos, imm] if (not (base is None)) else ([cons([4, tmp, imm], acc), pos, 0] if (not al_num_eq(imm, 0)) else ([cons([1, tmp, head(pos)], acc), tail(pos), imm] if pairp(pos) else [cons([163, tmp, tmp], acc), None, 0])))
    a2 = xa_be_x64_avx_emit_aff_ops(tmp, 24, neg, xa_be_x64_avx_emit_aff_ops(tmp, 23, nth(1, init_st), nth(0, init_st)))
    rem_i = nth(2, init_st)
    if al_num_eq(rem_i, 0):
        return a2
    else:
        return cons([11, tmp, rem_i], a2)

# Emit `(op tmp r)` for each register `r` in `rs`, prepended onto reversed `acc`.
# local
def xa_be_x64_avx_emit_aff_ops(tmp, op, rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_x64_avx_emit_aff_ops(tmp, op, tail(rs), cons([op, tmp, head(rs)], acc))

# Emit 256-bit AVX2 preheader broadcasts for invariant constants and `vpshufd $0xB1` high-dword multiplier copies.
def xa_be_x64_avx_emit_consts(ics, i, inv_ys, mhi_m, tmp, acc):
    if (ics is None):
        return acc
    else:
        ck = head(ics)
        y = al_vec_ref(inv_ys, i)
        a1 = (
            xa_be_x64_avx_v256_bcast(y, tail(ck), acc)
            if al_eq(head(ck), sym("reg"))
            else xa_be_x64_avx_v256_bcast_imm(y, tail(ck), tmp, acc)
        )
        mh = mhi_m.get(i)
        return xa_be_x64_avx_emit_consts(tail(ics), al_wrap((i + 1)), inv_ys, mhi_m, tmp, (a1 if (mh is None) else cons([255, mh, y, 177], a1)))

# Emit 256-bit `ones` (`vpcmpeqb`) and `zero` (`vpxor`) constant masks when needed by `not`/`neg`.
def xa_be_x64_avx_emit_v256_masks(pins, acc):
    oy = pins[2]
    a1 = (acc if (oy < 0) else cons([131, oy, oy, oy], acc))
    zy = pins[3]
    if (zy < 0):
        return a1
    else:
        return cons([113, zy, zy, zy], a1)

# Broadcast `1 * D` into each IV's delta YMM register `delta-m[r]`.
# local
def xa_be_x64_avx_emit_deltas1(ivs, delta_m, tmp, acc):
    if (ivs is None):
        return acc
    else:
        ent = head(ivs)
        d = tail(ent)
        return xa_be_x64_avx_emit_deltas1(tail(ivs), delta_m, tmp, xa_be_x64_avx_v256_bcast(
            delta_m.get(head(ent)),
            tmp,
            xa_be_x64_avx_emit_aff(tmp, None, nth(1, d), nth(2, d), nth(3, d), acc)
        ))

# Scale every IV delta YMM in `delta-m` from `1 * D` to `scale-k * D` (`1..4`).
# local
def xa_be_x64_avx_scale_deltas(ivs, delta_m, scale_k: int, acc):
    if (ivs is None):
        return acc
    else:
        return xa_be_x64_avx_scale_deltas(tail(ivs), delta_m, scale_k, xa_be_x64_avx_scale_y(delta_m.get(head(head(ivs))), scale_k, acc))

# Pack four 64-bit lanes `[r+o0, r+o1, r+o2, r+o3]` into `ymm_y` (`y >= 2`) via 100% VEX ops using scratch `ymm0`/`ymm1`/`tmp`.
# local
def xa_be_x64_avx_pack4(y, r, o0, o1, o2, o3, tmp, acc):
    a0 = cons([259, y, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o0), nth(2, o0), nth(3, o0), acc))
    a1 = cons(
        [252, y, y, 0],
        cons([259, 0, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o1), nth(2, o1), nth(3, o1), a0))
    )
    a2 = cons([259, 0, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o2), nth(2, o2), nth(3, o2), a1))
    a3 = cons(
        [252, 0, 0, 1],
        cons([259, 1, tmp], xa_be_x64_avx_emit_aff(tmp, r, nth(1, o3), nth(2, o3), nth(3, o3), a2))
    )
    return cons([257, y, y, 0, 1], a3)

# Pack 4-lane AVX2 IV vectors `iv0` (and `iv1 = iv0 + D` when `nv = 2`), optionally shifting `iv0` by `+D` for hybrid modes.
# local
def xa_be_x64_avx_pack_ivs(iv_vecs, i, iv0_ys, iv1_ys, delta_m, nv: int, shift0_p, tmp, acc):
    if (iv_vecs is None):
        return acc
    else:
        ivk = head(iv_vecs)
        r = nth(0, ivk)
        y0 = al_vec_ref(iv0_ys, i)
        yd = delta_m.get(r)
        a1 = xa_be_x64_avx_pack4(y0, r, nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), tmp, acc)
        a2 = (cons([172, y0, y0, yd], a1) if al_truthy(shift0_p) else a1)
        a3 = (cons([172, al_vec_ref(iv1_ys, i), y0, yd], a2) if al_num_eq(nv, 2) else a2)
        return xa_be_x64_avx_pack_ivs(tail(iv_vecs), al_wrap((i + 1)), iv0_ys, iv1_ys, delta_m, nv, shift0_p, tmp, a3)

# Add invariant affine delta `d = (nil pos neg imm)` into GPR `tmp`.
# local
def xa_be_x64_avx_emit_aff_add(tmp, d, acc):
    a2 = xa_be_x64_avx_emit_aff_ops(tmp, 24, nth(2, d), xa_be_x64_avx_emit_aff_ops(tmp, 23, nth(1, d), acc))
    im = nth(3, d)
    if al_num_eq(im, 0):
        return a2
    else:
        return cons([11, tmp, im], a2)

# Emit identity initialization (`0` via `vpxor`, `-1` via `vpcmpeqb`) for each 256-bit AVX2 accumulator in `acc-roots`.
# local
def xa_be_x64_avx_emit_acc_inits(acc_roots, i, acc_ys, acc):
    if (acc_roots is None):
        return acc
    else:
        rop = nth(1, head(acc_roots))
        ya = al_vec_ref(acc_ys, i)
        return xa_be_x64_avx_emit_acc_inits(tail(acc_roots), al_wrap((i + 1)), acc_ys, cons(([131, ya, ya, ya] if al_eq(rop, sym("and")) else [113, ya, ya, ya]), acc))

# Emit common 256-bit AVX2 preheader: constants, masks, `1*D` deltas, packed IVs (`iv0`/`iv1`), scaled deltas, and acc inits.
# local
def xa_be_x64_avx_emit_v256_pre(plan, pins, nv: int, shift0_p, scale_k: int, tmp, acc):
    a1 = xa_be_x64_avx_emit_consts(nth(2, plan), 0, pins[0], pins[1], tmp, acc)
    a2 = xa_be_x64_avx_emit_v256_masks(pins, a1)
    a3 = xa_be_x64_avx_emit_deltas1(nth(4, plan), pins[4], tmp, a2)
    a4 = xa_be_x64_avx_pack_ivs(nth(1, plan), 0, pins[5], pins[6], pins[4], nv, shift0_p, tmp, a3)
    a5 = xa_be_x64_avx_scale_deltas(nth(4, plan), pins[4], scale_k, a4)
    a6 = xa_be_x64_avx_emit_acc_inits(nth(3, plan), 0, pins[7], a5)
    if al_num_eq(nv, 2):
        return xa_be_x64_avx_emit_acc_inits(nth(3, plan), 0, pins[8], a6)
    else:
        return a6

# Copy an `i64-vec` of length `n` into a fresh `i64-vec`.
# local
def xa_be_x64_avx_copy_iv(src, i, n, dst):
    if (i >= n):
        return dst
    else:
        return xa_be_x64_avx_copy_iv(src, al_wrap((i + 1)), n, i64_vec_set(dst, i, al_vec_ref(src, i)))

# Decrement remaining use of `cid`: frees dead temp YMM, or advances IV via `vpaddq` on final consumer.
# local
def xa_be_x64_avx_v256_dec(cid, keep_y, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, acc):
    r1 = al_wrap((al_vec_ref(rem, cid) - 1))
    rem1 = i64_vec_set(rem, cid, r1)
    nd = al_vec_ref(tdag, cid)
    tag = head(nd)
    if al_eq(tag, sym("iv")):
        idx = nth(1, nd)
        ir1 = al_wrap((al_vec_ref(iv_rem, idx) - 1))
        ivr1 = i64_vec_set(iv_rem, idx, ir1)
        if al_num_eq(ir1, 0):
            yiv = al_vec_ref(iv_ys, idx)
            yd = delta_m.get(nth(0, nth(idx, iv_vecs)))
            return [rem1, ivr1, free, cons([172, yiv, yiv, yd], acc)]
        else:
            return [rem1, ivr1, free, acc]
    elif (al_eq(tag, sym("inv")) or al_eq(tag, sym("acc"))):
        return [rem1, iv_rem, free, acc]
    elif (al_num_eq(r1, 0) and (not al_num_eq(al_vec_ref(loc, cid), keep_y))):
        return [rem1, iv_rem, cons(al_vec_ref(loc, cid), free), acc]
    else:
        return [rem1, iv_rem, free, acc]

# True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op (`rem[cid] == 1`).
# local
def xa_be_x64_avx_temp_dies_p(cid, tdag, rem):
    tag = head(al_vec_ref(tdag, cid))
    return (
        al_bool((not al_eq(tag, sym("iv")))) and
        (
            al_bool((not al_eq(tag, sym("inv")))) and
            (al_bool((not al_eq(tag, sym("acc")))) and al_bool(al_num_eq(al_vec_ref(rem, cid), 1)))
        )
    )

# Emit first-class 256-bit AVX2 64-bit shift or rotate `(op ra k)` (4×64-bit lanes); returns `(list dst rem iv-rem free acc)` or nil.
# local
def xa_be_x64_avx_emit_v256_sh(op, a, k, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, acc):
    ra = al_vec_ref(loc, a)
    reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem)
    if (al_eq(op, sym("ror")) and (not al_num_eq(k, 32))):
        if ((free is None) or ((not al_truthy(reuse)) and (tail(free) is None))):
            return None
        else:
            t0 = (ra if al_truthy(reuse) else head(free))
            t1 = (head(free) if al_truthy(reuse) else head(tail(free)))
            f1 = (tail(free) if al_truthy(reuse) else tail(tail(free)))
            a1 = cons([174, t0, t0, t1], cons([253, t0, ra, k], cons([254, t1, ra, al_wrap((64 - k))], acc)))
            return cons(
                t0,
                xa_be_x64_avx_v256_dec(a, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, f1), a1)
            )
    elif ((not al_truthy(reuse)) and (free is None)):
        return None
    else:
        dst = (ra if al_truthy(reuse) else head(free))
        f1 = (free if al_truthy(reuse) else tail(free))
        ins = ([253, dst, ra, k] if al_eq(op, sym("shr")) else ([254, dst, ra, k] if al_eq(op, sym("shl")) else [255, dst, ra, 177]))
        return cons(
            dst,
            xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, cons(ins, acc))
        )

# Emit first-class 256-bit AVX2 64-bit multiply `(a * b)` mod 2^64 (invariant or variable); returns `(list dst rem iv-rem free acc)` or nil.
# local
def xa_be_x64_avx_emit_v256_mul(a, b, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc):
    na = al_vec_ref(tdag, a)
    nb = al_vec_ref(tdag, b)
    inv_b = al_eq(head(nb), sym("inv"))
    inv_a = (al_bool((not al_truthy(inv_b))) and al_eq(head(na), sym("inv")))
    if (al_truthy(inv_b) or al_truthy(inv_a)):
        xid = (a if al_truthy(inv_b) else b)
        mid = (b if al_truthy(inv_b) else a)
        inv_idx = nth(1, (nb if al_truthy(inv_b) else na))
        rx = al_vec_ref(loc, xid)
        ym = al_vec_ref(pins[0], inv_idx)
        ymh = pins[1].get(inv_idx)
        reuse_x = xa_be_x64_avx_temp_dies_p(xid, tdag, rem)
        if ((free is None) or
            (tail(free) is None) or
            ((not al_truthy(reuse_x)) and (tail(tail(free)) is None))):
            return None
        else:
            t0 = (rx if al_truthy(reuse_x) else head(free))
            t1 = (head(free) if al_truthy(reuse_x) else head(tail(free)))
            t2 = (head(tail(free)) if al_truthy(reuse_x) else nth(2, free))
            f1 = (tail(tail(free)) if al_truthy(reuse_x) else tail(tail(tail(free))))
            a1 = cons(
                [172, t0, t0, t1],
                cons(
                    [254, t1, t1, 32],
                    cons(
                        [172, t1, t1, t2],
                        cons(
                            [251, t1, t1, ym],
                            cons([251, t0, rx, ym], cons([251, t2, rx, ymh], cons([255, t1, rx, 177], acc)))
                        )
                    )
                )
            )
            d1 = xa_be_x64_avx_v256_dec(xid, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, cons(t2, f1)), a1)
            d2 = xa_be_x64_avx_v256_dec(mid, t0, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1))
            return cons(t0, d2)
    elif ((free is None) or (tail(free) is None) or (tail(tail(free)) is None)):
        return None
    else:
        ra = al_vec_ref(loc, a)
        rb = al_vec_ref(loc, b)
        t0 = head(free)
        t1 = head(tail(free))
        t2 = nth(2, free)
        f1 = tail(tail(tail(free)))
        a1 = cons(
            [172, t0, t0, t1],
            cons(
                [254, t1, t1, 32],
                cons(
                    [172, t1, t1, t2],
                    cons(
                        [251, t0, ra, rb],
                        cons(
                            [251, t2, t2, ra],
                            cons([251, t1, t1, rb], cons([255, t2, rb, 177], cons([255, t1, ra, 177], acc)))
                        )
                    )
                )
            )
        )
        d1 = xa_be_x64_avx_v256_dec(a, t0, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, cons(t1, cons(t2, f1)), a1)
        d2 = xa_be_x64_avx_v256_dec(b, t0, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1))
        return cons(t0, d2)

# Emit one 256-bit AVX2 template DAG node `i`, returning `(list loc rem iv-rem free acc)` or nil on YMM exhaustion.
# local
def xa_be_x64_avx_emit_v256_node(i, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc):
    nd = al_vec_ref(tdag, i)
    tag = head(nd)
    if al_eq(tag, sym("iv")):
        return [i64_vec_set(loc, i, al_vec_ref(iv_ys, nth(1, nd))), rem, iv_rem, free, acc]
    elif al_eq(tag, sym("inv")):
        return [i64_vec_set(loc, i, al_vec_ref(pins[0], nth(1, nd))), rem, iv_rem, free, acc]
    elif al_eq(tag, sym("un")):
        op = nth(1, nd)
        a = nth(2, nd)
        ra = al_vec_ref(loc, a)
        reuse = xa_be_x64_avx_temp_dies_p(a, tdag, rem)
        if ((not al_truthy(reuse)) and (free is None)):
            return None
        else:
            dst = (ra if al_truthy(reuse) else head(free))
            f1 = (free if al_truthy(reuse) else tail(free))
            ins = ([113, dst, ra, pins[2]] if al_eq(op, sym("not")) else [249, dst, pins[3], ra])
            return cons(
                i64_vec_set(loc, i, dst),
                xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, cons(ins, acc))
            )
    elif al_eq(tag, sym("sh")):
        sr = xa_be_x64_avx_emit_v256_sh(nth(1, nd), nth(2, nd), nth(3, nd), tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, acc)
        if (sr is None):
            return None
        else:
            return cons(i64_vec_set(loc, i, head(sr)), tail(sr))
    else:
        op = nth(1, nd)
        a = nth(2, nd)
        b = nth(3, nd)
        if al_eq(op, sym("mul")):
            mr = xa_be_x64_avx_emit_v256_mul(a, b, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc)
            if (mr is None):
                return None
            else:
                return cons(i64_vec_set(loc, i, head(mr)), tail(mr))
        else:
            ra = al_vec_ref(loc, a)
            rb = al_vec_ref(loc, b)
            ra_ok = xa_be_x64_avx_temp_dies_p(a, tdag, rem)
            rb_ok = (xa_be_x64_avx_temp_dies_p(b, tdag, rem) if (not al_truthy(ra_ok)) else None)
            reuse = (ra_ok if al_truthy(ra_ok) else rb_ok)
            if ((not al_truthy(reuse)) and (free is None)):
                return None
            else:
                dst = (ra if al_truthy(ra_ok) else (rb if al_truthy(rb_ok) else head(free)))
                f1 = (free if al_truthy(reuse) else tail(free))
                a1 = cons(xa_be_x64_avx_v256_bin(op, dst, ra, rb), acc)
                d1 = xa_be_x64_avx_v256_dec(a, dst, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, f1, a1)
                d2 = xa_be_x64_avx_v256_dec(b, dst, tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, nth(2, d1), nth(3, d1))
                return cons(i64_vec_set(loc, i, dst), d2)

# Emit all 256-bit AVX2 DAG nodes `0..n-1`, returning `(list loc rem iv-rem free acc)` or nil.
def xa_be_x64_avx_emit_v256_loop(i, n, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc):
    if (i >= n):
        return [loc, rem, iv_rem, free, acc]
    else:
        r = xa_be_x64_avx_emit_v256_node(i, tdag, iv_vecs, rem, iv_rem, loc, pins, iv_ys, delta_m, free, acc)
        if (r is None):
            return None
        else:
            return xa_be_x64_avx_emit_v256_loop(al_wrap((i + 1)), n, tdag, iv_vecs, nth(1, r), nth(2, r), nth(0, r), pins, iv_ys, delta_m, nth(3, r), nth(4, r))

# Fold each DAG accumulator root into its 256-bit AVX2 accumulator `acc-ys[j]`.
# local
def xa_be_x64_avx_emit_v256_accs(roots, j, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, acc_ys, free, acc):
    if (roots is None):
        return acc
    else:
        rt = head(roots)
        rop = nth(1, rt)
        tid = nth(2, rt)
        ya = al_vec_ref(acc_ys, j)
        ins = xa_be_x64_avx_v256_bin(rop, ya, ya, al_vec_ref(loc, tid))
        d1 = xa_be_x64_avx_v256_dec(tid, -1, tdag, iv_vecs, rem, iv_rem, loc, iv_ys, delta_m, free, cons(ins, acc))
        return xa_be_x64_avx_emit_v256_accs(tail(roots), al_wrap((j + 1)), tdag, iv_vecs, nth(0, d1), nth(1, d1), loc, iv_ys, delta_m, acc_ys, nth(2, d1), nth(3, d1))

# Emit one complete 4-lane 256-bit AVX2 DAG body + accumulator updates; returns reversed IR or nil.
# local
def xa_be_x64_avx_emit_v256_dag(plan, info, pins, iv_ys, delta_m, acc_ys, free, acc):
    tdag = nth(0, plan)
    nt = al_len(tdag)
    iv_vecs = nth(1, plan)
    ni = xa_list_len(iv_vecs)
    rem = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, ([0] * nt))
    iv_rem = xa_be_x64_avx_copy_iv(nth(1, info), 0, ni, ([0] * ni))
    r = xa_be_x64_avx_emit_v256_loop(0, nt, tdag, iv_vecs, rem, iv_rem, ([-1] * nt), pins, iv_ys, delta_m, free, acc)
    if (r is None):
        return None
    else:
        return xa_be_x64_avx_emit_v256_accs(nth(3, plan), 0, tdag, iv_vecs, nth(1, r), nth(2, r), nth(0, r), iv_ys, delta_m, acc_ys, nth(3, r), nth(4, r))

# Decrement scalar DAG node use in hybrid emitter; advances scalar IV on final use unless ping-pong already stepped it.
# local
def xa_be_x64_avx_sc_dec(cid, keep_r, tdag, inv_consts, rem, loc, pp_p, iv_step, free, acc):
    r1 = al_wrap((al_vec_ref(rem, cid) - 1))
    rem1 = i64_vec_set(rem, cid, r1)
    tag = head(al_vec_ref(tdag, cid))
    pin_p = (
        (al_eq(tag, sym("iv")) and al_bool((not al_truthy(pp_p)))) or
        (
            al_eq(tag, sym("inv")) and
            al_eq(head(nth(nth(1, al_vec_ref(tdag, cid)), inv_consts)), sym("reg"))
        )
    )
    if (al_eq(tag, sym("iv")) and (not al_truthy(pp_p)) and al_num_eq(r1, 0)):
        return [rem1, free, cons(iv_step, acc)]
    elif (al_truthy(pin_p) or (not al_num_eq(r1, 0)) or al_num_eq(al_vec_ref(loc, cid), keep_r)):
        return [rem1, free, acc]
    else:
        return [rem1, cons(al_vec_ref(loc, cid), free), acc]

# True when scalar DAG node `cid` is a modifiable temp dying at this use (`rem[cid] == 1`).
# local
def xa_be_x64_avx_sc_dies_p(cid, tdag, inv_consts, rem, pp_p):
    nd = al_vec_ref(tdag, cid)
    return (
        al_or(
            (pp_p if al_eq(head(nd), sym("iv")) else None),
            lambda: (
                al_bool((not al_eq(head(nd), sym("iv")))) and
                al_bool((not (al_eq(head(nd), sym("inv")) and al_eq(head(nth(nth(1, nd), inv_consts)), sym("reg")))))
            )
        )
        if al_num_eq(al_vec_ref(rem, cid), 1)
        else None
    )

# Emit one scalar GPR DAG node `i` for a hybrid scalar lane; returns `(list loc rem free acc)` or nil.
# local
def xa_be_x64_avx_emit_sc_node(i, tdag, inv_consts, rem, loc, r_iv, pp_p, iv_step, free, acc):
    nd = al_vec_ref(tdag, i)
    tag = head(nd)
    if al_eq(tag, sym("iv")):
        return [i64_vec_set(loc, i, r_iv), rem, free, acc]
    elif al_eq(tag, sym("inv")):
        ck = nth(nth(1, nd), inv_consts)
        if al_eq(head(ck), sym("reg")):
            return [i64_vec_set(loc, i, tail(ck)), rem, free, acc]
        elif (free is None):
            return None
        else:
            dst = head(free)
            return [i64_vec_set(loc, i, dst), rem, tail(free), cons([4, dst, tail(ck)], acc)]
    elif (al_eq(tag, sym("un")) or al_eq(tag, sym("sh"))):
        op = nth(1, nd)
        a = nth(2, nd)
        ra = al_vec_ref(loc, a)
        reuse = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p)
        if ((not al_truthy(reuse)) and (free is None)):
            return None
        else:
            dst = (ra if al_truthy(reuse) else head(free))
            f1 = (free if al_truthy(reuse) else tail(free))
            a0 = (acc if al_truthy(reuse) else cons([1, dst, ra], acc))
            ins = ([62, dst] if al_eq(op, sym("not")) else ([61, dst] if al_eq(op, sym("neg")) else ([34, dst, nth(3, nd)] if al_eq(op, sym("shl")) else ([35, dst, nth(3, nd)] if al_eq(op, sym("shr")) else [183, dst, nth(3, nd)]))))
            d1 = xa_be_x64_avx_sc_dec(a, dst, tdag, inv_consts, rem, loc, pp_p, iv_step, f1, cons(ins, a0))
            return cons(i64_vec_set(loc, i, dst), d1)
    else:
        op = nth(1, nd)
        a = nth(2, nd)
        b = nth(3, nd)
        ra = al_vec_ref(loc, a)
        rb = al_vec_ref(loc, b)
        ra_ok = xa_be_x64_avx_sc_dies_p(a, tdag, inv_consts, rem, pp_p)
        rb_ok = (
            (
                xa_be_x64_avx_sc_dies_p(b, tdag, inv_consts, rem, pp_p)
                if (not al_eq(op, sym("sub")))
                else None
            )
            if (not al_truthy(ra_ok))
            else None
        )
        reuse = (ra_ok if al_truthy(ra_ok) else rb_ok)
        if ((not al_truthy(reuse)) and (free is None)):
            return None
        else:
            dst = (ra if al_truthy(ra_ok) else (rb if al_truthy(rb_ok) else head(free)))
            f1 = (free if al_truthy(reuse) else tail(free))
            a1 = (cons(xa_be_x64_avx_sc_bin(op, ra, rb), acc) if al_truthy(ra_ok) else (cons(xa_be_x64_avx_sc_bin(op, rb, ra), acc) if al_truthy(rb_ok) else cons(xa_be_x64_avx_sc_bin(op, dst, rb), cons([1, dst, ra], acc))))
            d1 = xa_be_x64_avx_sc_dec(a, dst, tdag, inv_consts, rem, loc, pp_p, iv_step, f1, a1)
            d2 = xa_be_x64_avx_sc_dec(b, dst, tdag, inv_consts, nth(0, d1), loc, pp_p, iv_step, nth(1, d1), nth(2, d1))
            return cons(i64_vec_set(loc, i, dst), d2)

# Loop emitting all scalar DAG nodes `0..n-1` for one hybrid scalar lane.
# local
def xa_be_x64_avx_emit_sc_loop(i, n, tdag, inv_consts, rem, loc, r_iv, pp_p, iv_step, free, acc):
    if (i >= n):
        return [loc, rem, free, acc]
    else:
        r = xa_be_x64_avx_emit_sc_node(i, tdag, inv_consts, rem, loc, r_iv, pp_p, iv_step, free, acc)
        if (r is None):
            return None
        else:
            return xa_be_x64_avx_emit_sc_loop(al_wrap((i + 1)), n, tdag, inv_consts, nth(1, r), nth(0, r), r_iv, pp_p, iv_step, nth(2, r), nth(3, r))

# Emit one complete scalar lane for single-IV/single-acc hybrid loop, returning forward IR list or nil.
# local
def xa_be_x64_avx_emit_sc_lane(plan, info, r_iv, pp_p, iv_step, r_acc, free):
    tdag = nth(0, plan)
    nt = al_len(tdag)
    inv_consts = nth(2, plan)
    rt = head(nth(3, plan))
    rop = nth(1, rt)
    tid = nth(2, rt)
    rem = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, ([0] * nt))
    a0 = ([iv_step] if al_truthy(pp_p) else None)
    r = xa_be_x64_avx_emit_sc_loop(0, nt, tdag, inv_consts, rem, ([-1] * nt), r_iv, pp_p, iv_step, free, a0)
    if (r is None):
        return None
    else:
        loc = nth(0, r)
        a1 = cons(xa_be_x64_avx_sc_bin(rop, r_acc, al_vec_ref(loc, tid)), nth(3, r))
        d1 = xa_be_x64_avx_sc_dec(tid, -1, tdag, inv_consts, nth(1, r), loc, pp_p, iv_step, nth(2, r), a1)
        return reverse(nth(2, d1))

# Split forward instruction list `xs` by taking up to `k` elements onto reversed `acc`; returns `(cons new-acc rest)`.
# local
def xa_be_x64_avx_take_rev(xs, k: int, acc):
    if ((xs is None) or (k <= 0)):
        return cons(acc, xs)
    else:
        return xa_be_x64_avx_take_rev(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Interleave forward AVX2 instruction list `vxs` evenly across a list of forward scalar lane lists `slanes` onto reversed `acc`.
def xa_be_x64_avx_interleave(slanes, vxs, n_rem: int, acc):
    if (slanes is None):
        return xa_rev_prepend(vxs, acc)
    else:
        a1 = xa_rev_prepend(head(slanes), acc)
        vlen = xa_list_len(vxs)
        q = (vlen if (n_rem <= 1) else al_div(al_wrap((vlen + al_wrap((n_rem - 1)))), n_rem))
        tk = xa_be_x64_avx_take_rev(vxs, q, a1)
        return xa_be_x64_avx_interleave(tail(slanes), tail(tk), al_wrap((n_rem - 1)), head(tk))

# Collect bitmask of GPRs referenced as `(reg . r)` inside `inv-consts`.
# local
def xa_be_x64_avx_inv_reg_mask(ics, m):
    if (ics is None):
        return m
    else:
        ck = head(ics)
        return xa_be_x64_avx_inv_reg_mask(tail(ics), ((m | al_wrap((1 << (tail(ck) & 63)))) if al_eq(head(ck), sym("reg")) else m))

# Collect all caller-saved GPRs in `cands` whose bit is 0 in `mask`.
# local
def xa_be_x64_avx_free_gprs(mask, cands, acc):
    if (cands is None):
        return reverse(acc)
    else:
        return xa_be_x64_avx_free_gprs(mask, tail(cands), (cons(head(cands), acc) if al_num_eq((mask & al_wrap((1 << (head(cands) & 63)))), 0) else acc))

# Pair up to `need` stashable GPRs from `cands` (absent from `forbid`) with spare XMMs (keeping `>= 3` XMMs free).
# local
def xa_be_x64_avx_stash_gprs(cands, forbid, free_xs, need: int, acc):
    if ((cands is None) or (need <= 0) or (xa_list_len(free_xs) <= 3)):
        return [reverse(acc), free_xs]
    else:
        r = head(cands)
        if (not al_num_eq((forbid & al_wrap((1 << (r & 63)))), 0)):
            return xa_be_x64_avx_stash_gprs(tail(cands), forbid, free_xs, need, acc)
        else:
            rx = reverse(free_xs)
            xs = head(rx)
            f1 = reverse(tail(rx))
            return xa_be_x64_avx_stash_gprs(tail(cands), (forbid | al_wrap((1 << (r & 63)))), f1, al_wrap((need - 1)), cons(cons(r, xs), acc))

# Emit `(259 x r)` (`vmovq xmm, r`) saves for stashed `(r . x)` pairs, prepended onto reversed `acc`.
# local
def xa_be_x64_avx_emit_stashes(stashes, acc):
    if (stashes is None):
        return acc
    else:
        return xa_be_x64_avx_emit_stashes(tail(stashes), cons([259, tail(head(stashes)), head(head(stashes))], acc))

# Emit `(260 r x)` (`vmovq r, xmm`) restores for stashed `(r . x)` pairs, prepended onto reversed `acc`.
# local
def xa_be_x64_avx_emit_restores(stashes, acc):
    if (stashes is None):
        return acc
    else:
        return xa_be_x64_avx_emit_restores(tail(stashes), cons([260, head(head(stashes)), tail(head(stashes))], acc))

# Emit scalar accumulator identity init (`xor r, r` for xor/add/or, `mov r, -1` for and) onto reversed `acc`.
# local
def xa_be_x64_avx_init_sc_acc(r, rop, acc):
    return cons(([4, r, -1] if al_eq(rop, sym("and")) else [163, r, r]), acc)

# Merge 2nd-group 256-bit AVX2 accumulators `acc1-ys` into `acc0-ys`.
# local
def xa_be_x64_avx_merge_accs(roots, j, acc0_ys, acc1_ys, acc):
    if (roots is None):
        return acc
    else:
        rop = nth(1, head(roots))
        y0 = al_vec_ref(acc0_ys, j)
        y1 = al_vec_ref(acc1_ys, j)
        return xa_be_x64_avx_merge_accs(tail(roots), al_wrap((j + 1)), acc0_ys, acc1_ys, cons(xa_be_x64_avx_v256_bin(rop, y0, y0, y1), acc))

# Horizontally reduce each 4-lane 256-bit AVX2 accumulator `acc0-ys[j]` into its scalar GPR `r` via scratch `ymm0`/`tmp`.
# local
def xa_be_x64_avx_hreduce_accs(roots, j, acc0_ys, tmp, acc):
    if (roots is None):
        return acc
    else:
        rt = head(roots)
        r = nth(0, rt)
        rop = nth(1, rt)
        y0 = al_vec_ref(acc0_ys, j)
        a1 = cons(
            xa_be_x64_avx_sc_bin(rop, r, tmp),
            cons(
                [260, tmp, y0],
                cons(
                    xa_be_x64_avx_v256_bin(rop, y0, y0, 0),
                    cons([255, 0, y0, 238], cons(xa_be_x64_avx_v256_bin(rop, y0, y0, 0), cons([258, 0, y0, 1], acc)))
                )
            )
        )
        return xa_be_x64_avx_hreduce_accs(tail(roots), al_wrap((j + 1)), acc0_ys, tmp, a1)

# Locate the first `iv-vec` entry whose base GPR is `r`, returning `(cons index lane0-offset)`.
# local
def xa_be_x64_avx_find_iv_vec(r, iv_vecs, i):
    if al_num_eq(nth(0, head(iv_vecs)), r):
        return cons(i, nth(1, head(iv_vecs)))
    else:
        return xa_be_x64_avx_find_iv_vec(r, tail(iv_vecs), al_wrap((i + 1)))

# Recover final scalar value for each IV `r` as `lane0(ymmIV0) - off_0` (exact mod 2^64).
# local
def xa_be_x64_avx_recover_ivs(ivs, iv_vecs, iv0_ys, tmp, acc):
    if (ivs is None):
        return acc
    else:
        r = head(head(ivs))
        iv_info = xa_be_x64_avx_find_iv_vec(r, iv_vecs, 0)
        o0 = tail(iv_info)
        a1 = cons([260, r, al_vec_ref(iv0_ys, head(iv_info))], acc)
        a2 = (
            cons([24, r, tmp], xa_be_x64_avx_emit_aff(tmp, None, nth(1, o0), nth(2, o0), nth(3, o0), a1))
            if (pairp(nth(1, o0)) or pairp(nth(2, o0)) or (not al_num_eq(nth(3, o0), 0)))
            else a1
        )
        return xa_be_x64_avx_recover_ivs(tail(ivs), iv_vecs, iv0_ys, tmp, a2)

# Recover scalar IV `r` directly from live scalar `r = s_final + o0` as `r - o0` via `tmp`.
# local
def xa_be_x64_avx_recover_sc_iv(r, o0, tmp, acc):
    if (pairp(nth(1, o0)) or pairp(nth(2, o0)) or (not al_num_eq(nth(3, o0), 0))):
        return cons([24, r, tmp], xa_be_x64_avx_emit_aff(tmp, None, nth(1, o0), nth(2, o0), nth(3, o0), acc))
    else:
        return acc

# Emit trip-count guard jumping to `skip-lbl` unless strictly more than `4 * vstep` counter units remain.
# local
def xa_be_x64_avx_emit_guard(kind, cnt, vstep0, lim, tmp, skip_lbl, acc):
    return xa_be_x64_avx_emit_guard_k(kind, cnt, (
        vstep0
        if (al_eq(kind, sym("jl-i")) and (not al_truthy(xa_be_x64_i32_fits((lim - (4 * vstep0))))))
        else al_wrap((4 * vstep0))
    ), lim, tmp, skip_lbl, acc)

# Emit the guard of `xa-be-x64-avx-emit-guard` for minimum remaining counter units `vstep`.
# local
def xa_be_x64_avx_emit_guard_k(kind, cnt, vstep, lim, tmp, skip_lbl, acc):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("js")):
        return cons([5, "ge", skip_lbl], cons([10, cnt, al_wrap((0 - vstep))], acc))
    elif al_equal(__xar_case_k, sym("jl-i")):
        return cons([5, "ge", skip_lbl], cons([10, cnt, al_wrap((lim - vstep))], acc))
    elif al_equal(__xar_case_k, sym("jl-r")):
        return cons(
            [5, "le", skip_lbl],
            cons([10, tmp, vstep], cons([5, "o", skip_lbl], cons([24, tmp, cnt], cons([1, tmp, lim], acc))))
        )
    elif al_equal(__xar_case_k, sym("jl-m")):
        return cons(
            [5, "le", skip_lbl],
            cons(
                [10, tmp, vstep],
                cons([5, "o", skip_lbl], cons([24, tmp, cnt], cons([2, tmp, 5, head(lim)], acc)))
            )
        )
    else:
        return cons([5, "le", skip_lbl], cons([10, cnt, vstep], acc))

# Emit counter bias (`js`/`jg`/`jne1`) or `tmp = lim - vstep` (`jl-r`/`jl-m`) right before entering a stepped loop.
# local
def xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, acc):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("js")):
        return cons([11, cnt, vstep], acc)
    elif al_equal(__xar_case_k, sym("jl-r")):
        return cons([12, tmp, vstep], cons([1, tmp, lim], acc))
    elif al_equal(__xar_case_k, sym("jl-m")):
        return cons([12, tmp, vstep], cons([2, tmp, 5, head(lim)], acc))
    elif al_equal(__xar_case_k, sym("jg")) or al_equal(__xar_case_k, sym("jne1")):
        return cons([12, cnt, vstep], acc)
    else:
        return acc

# Emit counter unbias after exiting a biased loop.
# local
def xa_be_x64_avx_emit_unbias(kind, cnt, vstep, acc):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("js")):
        return cons([12, cnt, vstep], acc)
    elif al_equal(__xar_case_k, sym("jg")) or al_equal(__xar_case_k, sym("jne1")):
        return cons([11, cnt, vstep], acc)
    else:
        return acc

# Emit backedge latch for a biased stepped loop.
# local
def xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, lbl, acc):
    __xar_case_k = kind
    if al_equal(__xar_case_k, sym("js")):
        return cons([5, "s", lbl], cons([11, cnt, vstep], acc))
    elif al_equal(__xar_case_k, sym("jl-i")):
        return cons([5, "l", lbl], cons([10, cnt, al_wrap((lim - vstep))], cons([11, cnt, vstep], acc)))
    elif al_equal(__xar_case_k, sym("jl-r")) or al_equal(__xar_case_k, sym("jl-m")):
        return cons([5, "l", lbl], cons([22, cnt, tmp], cons([11, cnt, vstep], acc)))
    else:
        return cons([5, "g", lbl], cons([12, cnt, vstep], acc))

# Rewrite `orig-loop` (instructions between `L_hdr` and its backedge) with its backedge targeting `l-sc`.
def xa_be_x64_avx_retarget_sc(orig_rev, l_sc):
    jcc = head(orig_rev)
    return reverse(cons([head(jcc), nth(1, jcc), l_sc], tail(orig_rev)))

# Allocate `k` module-unique numeric local labels from `cmod`, returning `(cons lbls new-cmod)`.
def xa_be_x64_avx_alloc_lbls(k: int, cmod, acc):
    if (k <= 0):
        return cons(reverse(acc), cmod)
    else:
        lp = xa_cmod_label(".Lavx_", cmod)
        return xa_be_x64_avx_alloc_lbls(al_wrap((k - 1)), tail(lp), cons(head(lp), acc))

# Count `(iv ...)` nodes in `tdag`; hybrid scalar modes require exactly one `(iv 0)` node (at index 0).
# local
def xa_be_x64_avx_count_iv_nodes(tdag, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_x64_avx_count_iv_nodes(tdag, al_wrap((i + 1)), n, (al_wrap((acc + 1)) if al_eq(head(al_vec_ref(tdag, i)), sym("iv")) else acc))

# Compute bitmask of all GPRs in list `rs`.
# local
def xa_be_x64_avx_reg_list_mask(rs, m):
    if (rs is None):
        return m
    else:
        return xa_be_x64_avx_reg_list_mask(tail(rs), (m | al_wrap((1 << (head(rs) & 63)))))

# Emit a pair of zero-mov Mode-1 scalar lanes `(r0, stp0)` and `(r1, stp1)`; when `a1 < 0` and both results land in
# `r0`/`r1`, tree-fold `(r1 rop r0)` then `(a0 rop r1)` to halve the `a0` dependency chain with zero extra GPRs/insns.
# local
def xa_be_x64_avx_emit_pp_pair(plan, info, r0, stp0, r1, stp1, a0, a1):
    tdag = nth(0, plan)
    nt = al_len(tdag)
    ics = nth(2, plan)
    rt = head(nth(3, plan))
    rop = nth(1, rt)
    tid = nth(2, rt)
    rem0 = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, ([0] * nt))
    rem1 = xa_be_x64_avx_copy_iv(nth(0, info), 0, nt, ([0] * nt))
    c0 = xa_be_x64_avx_emit_sc_loop(0, nt, tdag, ics, rem0, ([-1] * nt), r0, True, stp0, None, [stp0])
    c1 = (
        None
        if (c0 is None)
        else xa_be_x64_avx_emit_sc_loop(0, nt, tdag, ics, rem1, ([-1] * nt), r1, True, stp1, None, [stp1])
    )
    if (c1 is None):
        return None
    else:
        k0 = al_vec_ref(nth(0, c0), tid)
        k1 = al_vec_ref(nth(0, c1), tid)
        if ((a1 < 0) and al_num_eq(k0, r0) and al_num_eq(k1, r1) and (not al_num_eq(r0, r1))):
            return [
                reverse(nth(3, c0)),
                reverse(cons(xa_be_x64_avx_sc_bin(rop, a0, r1), cons(xa_be_x64_avx_sc_bin(rop, r1, r0), nth(3, c1))))
            ]
        else:
            return [
                reverse(cons(xa_be_x64_avx_sc_bin(rop, a0, k0), nth(3, c0))),
                reverse(cons(xa_be_x64_avx_sc_bin(rop, (a1 if (a1 >= 0) else a0), k1), nth(3, c1)))
            ]

# Build Hybrid Mode 1 (`8s + 16v` zero-mov 2-round ping-pong = 24 lanes/iter, `vstep = 6 * step`), or nil.
# local
def xa_be_x64_avx_try_hyb_pp(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod):
    kind = nth(0, latch)
    cnt = nth(1, latch)
    step = nth(2, latch)
    lim = nth(3, latch)
    tdag = nth(0, plan)
    iv_vecs = nth(1, plan)
    acc_roots = nth(3, plan)
    ivs = nth(4, plan)
    u = nth(5, plan)
    s6 = al_wrap((6 * step))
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
                                                (True if (not al_eq(kind, sym("jl-i"))) else xa_be_x64_i32_fits((lim - (6 * step))))
                                                if al_truthy(xa_be_x64_i32_fits((6 * step)))
                                                else None
                                            )
                                            if (xa_list_len(free_gs) >= 4)
                                            else None
                                        )
                                        if al_num_eq((nth(0, info))[0], 1)
                                        else None
                                    )
                                    if (al_len(tdag) <= 6)
                                    else None
                                )
                                if (not al_truthy(nth(4, info)))
                                else None
                            )
                            if al_eq(head(tdag[0]), sym("iv"))
                            else None
                        )
                        if al_num_eq(xa_be_x64_avx_count_iv_nodes(tdag, 0, al_len(tdag), 0), 1)
                        else None
                    )
                    if al_num_eq(xa_list_len(acc_roots), 1)
                    else None
                )
                if al_num_eq(xa_list_len(iv_vecs), 1)
                else None
            )
            if al_num_eq(xa_list_len(ivs), 1)
            else None
        )
        if al_num_eq(u, 4)
        else None
    )
    if (not al_truthy(ok)):
        return None
    else:
        pins = xa_be_x64_avx_alloc_pins(plan, info, 2)
        if (pins is None):
            return None
        else:
            s0 = head(head(ivs))
            d = tail(head(ivs))
            ivk = head(iv_vecs)
            o0 = nth(1, ivk)
            o1 = nth(2, ivk)
            o2 = nth(3, ivk)
            o3 = nth(4, ivk)
            a0 = nth(0, head(acc_roots))
            rop = nth(1, head(acc_roots))
            s1 = nth(0, free_gs)
            s2 = nth(1, free_gs)
            s3 = nth(2, free_gs)
            st12 = nth(3, free_gs)
            rest_gs = tail(tail(tail(tail(free_gs))))
            need_st = al_wrap((3 - xa_list_len(rest_gs)))
            fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, 0))
            sr = (
                xa_be_x64_avx_stash_gprs([7, 8, 9, 10, 11, 0, 1, 2, 6], fb, pins[9], need_st, None)
                if (need_st > 0)
                else [None, pins[9]]
            )
            stashes = nth(0, sr)
            fys = nth(1, sr)
            pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, None))
            if (xa_list_len(pool) < 2):
                return None
            else:
                p0 = nth(0, pool)
                p1 = nth(1, pool)
                a1 = (nth(2, pool) if (xa_list_len(pool) >= 3) else -1)
                q0 = xa_be_x64_avx_emit_pp_pair(plan, info, s0, [148, p0, s0, st12, 0, 0], s1, [148, p1, s1, st12, 0, 0], a0, a1)
                q1 = (
                    None
                    if (q0 is None)
                    else xa_be_x64_avx_emit_pp_pair(plan, info, s2, [148, s0, s2, st12, 0, 0], s3, [148, s1, s3, st12, 0, 0], a0, a1)
                )
                q2 = (
                    None
                    if (q1 is None)
                    else xa_be_x64_avx_emit_pp_pair(plan, info, s0, [148, s2, s0, st12, 0, 0], s1, [148, s3, s1, st12, 0, 0], a0, a1)
                )
                q3 = (
                    None
                    if (q2 is None)
                    else xa_be_x64_avx_emit_pp_pair(plan, info, p0, [148, s0, p0, st12, 0, 0], p1, [148, s1, p1, st12, 0, 0], a0, a1)
                )
                v0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None)
                v1 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, None)
                if ((q3 is None) or (v0 is None) or (v1 is None)):
                    return None
                else:
                    al = xa_be_x64_avx_alloc_lbls(2, cmod, None)
                    ls = head(al)
                    cm1 = tail(al)
                    l_hyb = nth(0, ls)
                    l_sc = nth(1, ls)
                    jlr_p = al_eq(kind, sym("jl-r"))
                    p_00 = (
                        cons([5, "o", l_sc], cons([11, tmp, s6], cons([1, tmp, lim], [[0, l_hdr]])))
                        if al_truthy(jlr_p)
                        else [[0, l_hdr]]
                    )
                    p_0 = xa_be_x64_avx_emit_guard(kind, cnt, s6, lim, tmp, l_sc, p_00)
                    p_1 = cons([5, "e", l_sc], cons([28, tmp, tmp], cons([16, tmp, "rt_has_avx2_fma"], p_0)))
                    p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, 2, True, 3, tmp, p_1)
                    p_3 = xa_be_x64_avx_emit_aff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p_2)
                    p_4 = xa_be_x64_avx_emit_aff(s2, s0, nth(1, o2), nth(2, o2), nth(3, o2), p_3)
                    p_5 = xa_be_x64_avx_emit_aff(s3, s0, nth(1, o3), nth(2, o3), nth(3, o3), p_4)
                    p_6 = xa_be_x64_avx_emit_aff_add(s0, o0, p_5)
                    p_7 = cons(
                        [148, st12, st12, st12, 1, 0],
                        xa_be_x64_avx_emit_aff(st12, None, nth(1, d), nth(2, d), nth(3, d), p_6)
                    )
                    p_8 = xa_be_x64_avx_emit_stashes(stashes, p_7)
                    p_9 = (xa_be_x64_avx_init_sc_acc(a1, rop, p_8) if (a1 >= 0) else p_8)
                    p_10 = (
                        cons([11, cnt, s6], p_9)
                        if al_truthy(jlr_p)
                        else xa_be_x64_avx_emit_bias(kind, cnt, s6, lim, tmp, p_9)
                    )
                    b_0 = cons([0, l_hyb], cons([191], p_10))
                    b_1 = xa_be_x64_avx_interleave(q0, reverse(v0), 2, b_0)
                    b_2 = xa_be_x64_avx_interleave(q1, reverse(v1), 2, b_1)
                    b_3 = xa_be_x64_avx_interleave(q2, reverse(v0), 2, b_2)
                    b_4 = xa_be_x64_avx_interleave(q3, reverse(v1), 2, b_3)
                    e_0 = (
                        cons([5, "l", l_hyb], cons([22, cnt, lim], cons([11, cnt, s6], b_4)))
                        if al_truthy(jlr_p)
                        else xa_be_x64_avx_emit_latch(kind, cnt, s6, lim, tmp, l_hyb, b_4)
                    )
                    e_1 = (cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0) if (a1 >= 0) else e_0)
                    e_2 = xa_be_x64_avx_merge_accs(acc_roots, 0, pins[7], pins[8], e_1)
                    e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, 0, pins[7], p0, e_2)
                    e_4 = cons([105], xa_be_x64_avx_emit_restores(stashes, e_3))
                    e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4)
                    e_6 = (
                        cons([12, cnt, s6], e_5)
                        if al_truthy(jlr_p)
                        else xa_be_x64_avx_emit_unbias(kind, cnt, s6, e_5)
                    )
                    sc = cons([0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc))
                    return cons(xa_rev_prepend(e_6, sc), cm1)

# Build Hybrid Mode 2 (`4s + 8v` = 12 lanes/iter for `nv=2`, or `4s + 4v` = 8 lanes/iter for `nv=1`), or nil.
# local
def xa_be_x64_avx_try_hyb_heavy_nv(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod, nv: int):
    kind = nth(0, latch)
    cnt = nth(1, latch)
    step = nth(2, latch)
    lim = nth(3, latch)
    tdag = nth(0, plan)
    iv_vecs = nth(1, plan)
    acc_roots = nth(3, plan)
    ivs = nth(4, plan)
    u = nth(5, plan)
    mult = al_wrap((nv + 1))
    vstep = al_wrap((mult * step))
    step2 = (
        (
            lambda ivk:
                xa_be_x64_avx_step2(nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), tail(head(ivs)))
        )(head(iv_vecs))
        if (al_num_eq(u, 4) and
            al_num_eq(xa_list_len(ivs), 1) and
            al_num_eq(xa_list_len(iv_vecs), 1) and
            al_num_eq(xa_list_len(acc_roots), 1) and
            al_num_eq(xa_be_x64_avx_count_iv_nodes(tdag, 0, al_len(tdag), 0), 1))
        else None
    )
    ok = (
        (
            (
                (True if (not al_eq(kind, sym("jl-i"))) else xa_be_x64_i32_fits((lim - (mult * step))))
                if al_truthy(xa_be_x64_i32_fits((mult * step)))
                else None
            )
            if (xa_list_len(free_gs) >= 2)
            else None
        )
        if (not (step2 is None))
        else None
    )
    if (not al_truthy(ok)):
        return None
    else:
        pins = xa_be_x64_avx_alloc_pins(plan, info, nv)
        if (pins is None):
            return None
        else:
            s0 = head(head(ivs))
            ivk = head(iv_vecs)
            o0 = nth(1, ivk)
            o1 = nth(2, ivk)
            a0 = nth(0, head(acc_roots))
            rop = nth(1, head(acc_roots))
            s1 = nth(0, free_gs)
            st2 = nth(1, free_gs)
            rest_gs = tail(tail(free_gs))
            need_st = al_wrap((4 - xa_list_len(rest_gs)))
            fb = (forbid_st | xa_be_x64_avx_reg_list_mask(free_gs, 0))
            sr = (
                xa_be_x64_avx_stash_gprs([10, 8, 9, 11, 0, 1, 2, 6, 7], fb, pins[9], need_st, None)
                if (need_st > 0)
                else [None, pins[9]]
            )
            stashes = nth(0, sr)
            fys = nth(1, sr)
            pool = xa_append_fast(rest_gs, xa_be_x64_avx_iv_regs(stashes, None))
            if (xa_list_len(pool) < 3):
                return None
            else:
                sc_t0 = nth(0, pool)
                sc_t1 = nth(1, pool)
                st_big = nth(2, pool)
                a1 = (nth(3, pool) if (xa_list_len(pool) >= 4) else -1)
                acc_b = (a1 if (a1 >= 0) else a0)
                sc_free = [sc_t0, sc_t1]
                l0 = xa_be_x64_avx_emit_sc_lane(plan, info, s0, None, [23, s0, st2], a0, sc_free)
                l1 = xa_be_x64_avx_emit_sc_lane(plan, info, s1, None, [23, s1, st2], acc_b, sc_free)
                l2 = xa_be_x64_avx_emit_sc_lane(plan, info, s0, None, [23, s0, st_big], a0, sc_free)
                l3 = xa_be_x64_avx_emit_sc_lane(plan, info, s1, None, [23, s1, st_big], acc_b, sc_free)
                v0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None)
                v1 = (
                    v0
                    if ((v0 is None) or al_num_eq(nv, 1))
                    else xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, None)
                )
                if ((l0 is None) or (l1 is None) or (l2 is None) or (l3 is None) or (v0 is None) or (v1 is None)):
                    return None
                else:
                    al = xa_be_x64_avx_alloc_lbls(2, cmod, None)
                    ls = head(al)
                    cm1 = tail(al)
                    l_hyb = nth(0, ls)
                    l_sc = nth(1, ls)
                    p_0 = xa_be_x64_avx_emit_guard(kind, cnt, vstep, lim, tmp, l_sc, [[0, l_hdr]])
                    p_1 = cons([5, "e", l_sc], cons([28, tmp, tmp], cons([16, tmp, "rt_has_avx2_fma"], p_0)))
                    p_2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, True, mult, tmp, p_1)
                    p_3 = xa_be_x64_avx_emit_aff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p_2)
                    p_4 = xa_be_x64_avx_emit_aff_add(s0, o0, p_3)
                    p_5 = xa_be_x64_avx_emit_aff(st2, None, nth(1, step2), nth(2, step2), nth(3, step2), p_4)
                    p_6 = xa_be_x64_avx_emit_stashes(stashes, p_5)
                    p_7 = cons([148, st_big, st2, st2, (2 if al_num_eq(nv, 2) else 1), 0], p_6)
                    p_8 = (xa_be_x64_avx_init_sc_acc(a1, rop, p_7) if (a1 >= 0) else p_7)
                    p_9 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, p_8)
                    b_0 = cons([0, l_hyb], cons([191], p_9))
                    b_1 = (
                        xa_be_x64_avx_interleave([l2, l3], reverse(v1), 2, xa_be_x64_avx_interleave([l0, l1], reverse(v0), 2, b_0))
                        if al_num_eq(nv, 2)
                        else xa_be_x64_avx_interleave([l0, l1, l2, l3], reverse(v0), 4, b_0)
                    )
                    e_0 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_hyb, b_1)
                    e_1 = (cons(xa_be_x64_avx_sc_bin(rop, a0, a1), e_0) if (a1 >= 0) else e_0)
                    e_2 = (xa_be_x64_avx_merge_accs(acc_roots, 0, pins[7], pins[8], e_1) if al_num_eq(nv, 2) else e_1)
                    e_3 = xa_be_x64_avx_hreduce_accs(acc_roots, 0, pins[7], sc_t0, e_2)
                    e_4 = cons([105], xa_be_x64_avx_emit_restores(stashes, e_3))
                    e_5 = xa_be_x64_avx_recover_sc_iv(s0, o0, s1, e_4)
                    e_6 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, e_5)
                    sc = cons([0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc))
                    return cons(xa_rev_prepend(e_6, sc), cm1)

# Build Pure 256-bit AVX2 mode (`0s + 8v` for `u=4, nv=2` or `0s + 4v` for `u=1,2,4, nv=1`), or nil.
# local
def xa_be_x64_avx_try_pure_v256_nv(l_hdr, latch, plan, info, orig_rev, tmp, cmod, nv: int):
    kind = nth(0, latch)
    cnt = nth(1, latch)
    step = nth(2, latch)
    lim = nth(3, latch)
    u = nth(5, plan)
    scale_k = (lambda __xar_k: (nv if al_equal(__xar_k, 4) else (2 if al_equal(__xar_k, 2) else 4)))(u)
    vstep = al_wrap((scale_k * step))
    lim_ok = (
        (True if (not al_eq(kind, sym("jl-i"))) else xa_be_x64_i32_fits((lim - (scale_k * step))))
        if al_truthy(xa_be_x64_i32_fits((scale_k * step)))
        else None
    )
    if (not al_truthy(lim_ok)):
        return None
    else:
        pins = xa_be_x64_avx_alloc_pins(plan, info, nv)
        if (pins is None):
            return None
        else:
            fys = pins[9]
            b0 = xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[5], pins[4], pins[7], fys, None)
            b1 = (
                b0
                if ((b0 is None) or al_num_eq(nv, 1))
                else xa_be_x64_avx_emit_v256_dag(plan, info, pins, pins[6], pins[4], pins[8], fys, b0)
            )
            if (b1 is None):
                return None
            else:
                al = xa_be_x64_avx_alloc_lbls(2, cmod, None)
                ls = head(al)
                cm1 = tail(al)
                l_vec = nth(0, ls)
                l_sc = nth(1, ls)
                a0 = xa_be_x64_avx_emit_guard(kind, cnt, vstep, lim, tmp, l_sc, [[0, l_hdr]])
                a1 = cons([5, "e", l_sc], cons([28, tmp, tmp], cons([16, tmp, "rt_has_avx2_fma"], a0)))
                a2 = xa_be_x64_avx_emit_v256_pre(plan, pins, nv, None, scale_k, tmp, a1)
                a3 = xa_be_x64_avx_emit_bias(kind, cnt, vstep, lim, tmp, a2)
                a4 = xa_append_fast(b1, cons([0, l_vec], cons([191], a3)))
                a5 = xa_be_x64_avx_emit_latch(kind, cnt, vstep, lim, tmp, l_vec, a4)
                a6 = (xa_be_x64_avx_merge_accs(nth(3, plan), 0, pins[7], pins[8], a5) if al_num_eq(nv, 2) else a5)
                a7 = xa_be_x64_avx_hreduce_accs(nth(3, plan), 0, pins[7], tmp, a6)
                a8 = cons([105], xa_be_x64_avx_recover_ivs(nth(4, plan), nth(1, plan), pins[5], tmp, a7))
                a9 = xa_be_x64_avx_emit_unbias(kind, cnt, vstep, a8)
                sc = cons([0, l_sc], xa_be_x64_avx_retarget_sc(orig_rev, l_sc))
                return cons(xa_rev_prepend(a9, sc), cm1)

# Build guarded Hybrid Scalar+AVX2 or Pure 256-bit AVX2 loop IR using 100% first-class opcodes 0..260.
# local
def xa_be_x64_avx_build_loop(l_hdr, latch, plan, orig_rev, entry_live, exit_live, cmod):
    kind = nth(0, latch)
    cnt = nth(1, latch)
    lim = nth(3, latch)
    copy_r = nth(5, latch)
    def_m = nth(6, plan)
    use_m = nth(7, plan)
    tdag = nth(0, plan)
    nt = al_len(tdag)
    ni = xa_list_len(nth(1, plan))
    busy_all = (48 | (entry_live | (exit_live | (def_m | (use_m | (al_wrap((1 << (cnt & 63))) | ((al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0) | (al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0))))))))
    tmp_cands = xa_be_x64_avx_free_gprs(busy_all, [11, 10, 0, 1, 2, 6, 7, 8, 9], None)
    tmp = (-1 if (tmp_cands is None) else head(tmp_cands))
    if ((tmp < 0) or
        (not al_num_eq((entry_live & 65536), 0)) or
        (not al_num_eq((exit_live & 65536), 0))):
        return None
    else:
        i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, ([0] * nt), ([0] * ni), [None, None, None], {})
        u1 = xa_be_x64_avx_dag_add_roots(nth(3, plan), nth(0, i0))
        info = [
            u1,
            xa_be_x64_avx_dag_sum_ivs(tdag, 0, nt, u1, nth(1, i0)),
            nth(2, i0),
            nth(3, i0),
            nth(4, i0),
            nth(5, i0)
        ]
        inv_rm = xa_be_x64_avx_inv_reg_mask(nth(2, plan), 0)
        keep_tmp = (al_wrap((1 << (tmp & 63))) if (al_eq(kind, sym("jl-r")) or al_eq(kind, sym("jl-m"))) else 0)
        live_hyb = (48 | (entry_live | (exit_live | (inv_rm | (keep_tmp | (al_wrap((1 << (cnt & 63))) | ((al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0) | (al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0))))))))
        free_gs = xa_be_x64_avx_free_gprs(live_hyb, [2, 11, 6, 7, 9, 10, 0, 1, 8], None)
        forbid_st = (61496 | ((exit_live & 65535) | (inv_rm | (keep_tmp | (al_wrap((1 << (cnt & 63))) | ((al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0) | ((al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0) | ((al_wrap((1 << (head(head(nth(4, plan))) & 63))) if pairp(nth(4, plan)) else 0) | (al_wrap((1 << (nth(0, head(nth(3, plan))) & 63))) if pairp(nth(3, plan)) else 0)))))))))
        free_pp = (cons(tmp, free_gs) if al_eq(kind, sym("jl-r")) else free_gs)
        r1 = xa_be_x64_avx_try_hyb_pp(l_hdr, latch, plan, info, orig_rev, free_pp, forbid_st, tmp, cmod)
        if (not (r1 is None)):
            return r1
        else:
            r2 = xa_be_x64_avx_try_hyb_heavy_nv(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod, 2)
            if (not (r2 is None)):
                return r2
            else:
                r3 = xa_be_x64_avx_try_hyb_heavy_nv(l_hdr, latch, plan, info, orig_rev, free_gs, forbid_st, tmp, cmod, 1)
                if (not (r3 is None)):
                    return r3
                else:
                    r4 = (
                        xa_be_x64_avx_try_pure_v256_nv(l_hdr, latch, plan, info, orig_rev, tmp, cmod, 2)
                        if al_num_eq(nth(5, plan), 4)
                        else None
                    )
                    if (not (r4 is None)):
                        return r4
                    else:
                        return xa_be_x64_avx_try_pure_v256_nv(l_hdr, latch, plan, info, orig_rev, tmp, cmod, 1)

# Compute live-mask right after the exact backedge `jcc` at `skip-n` instructions from the end of `rev-body`
# (fails closed with -1 if `skip-n < 0` or `rev-body` does not land on `jcc`, so a later backedge to the same header
# inside the same `lv-split` block can never mask live uses between the first and second backedges).
def xa_be_x64_avx_exit_live(rev_body, skip_n, live, jcc, lbl_to_bid, live_in_m, ret_mask):
    if ((rev_body is None) or (skip_n < 0)):
        return -1
    elif al_num_eq(skip_n, 0):
        if al_equal(head(rev_body), jcc):
            return live
        else:
            return -1
    else:
        return xa_be_x64_avx_exit_live(tail(rev_body), al_wrap((skip_n - 1)), xa_be_x64_lv_step(head(rev_body), live, lbl_to_bid, live_in_m, None, ret_mask), jcc, lbl_to_bid, live_in_m, ret_mask)

# Collect instructions of a single-block loop starting right after `(0 l-hdr)` up to `(5/6 cc l-hdr)`.
# Returns `(cons rev-loop-insts-incl-jcc rest-after-jcc)` or nil if another label/branch/call occurs first.
# local
def xa_be_x64_avx_collect_loop(xs, l_hdr, n, acc):
    if ((xs is None) or (n > 160)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((al_num_eq(op, 5) or al_num_eq(op, 6)) and al_equal(nth(2, ins), l_hdr)):
            return cons(cons(ins, acc), tail(xs))
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 6) or
            al_num_eq(op, 7) or
            al_num_eq(op, 8) or
            al_num_eq(op, 9) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return None
        else:
            return xa_be_x64_avx_collect_loop(tail(xs), l_hdr, al_wrap((n + 1)), cons(ins, acc))

# Retarget final write-only VEX destination in reversed `prep-rev` from `res-y` to `dst-y`, or prepend `vpor`.
def xa_be_x64_avx_retarget_y(prep_rev, res_y, dst_y):
    if al_num_eq(res_y, dst_y):
        return prep_rev
    elif (pairp(prep_rev) and
        al_num_eq(nth(1, head(prep_rev)), res_y) and
        al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 113) or al_equal(__xar_k, 172) or al_equal(__xar_k, 174) or al_equal(__xar_k, 249) or al_equal(__xar_k, 250) or al_equal(__xar_k, 251) or al_equal(__xar_k, 252) or al_equal(__xar_k, 253) or al_equal(__xar_k, 254) or al_equal(__xar_k, 255) or al_equal(__xar_k, 264) or al_equal(__xar_k, 265) else None))(head(head(prep_rev))))):
        return cons(cons(head(head(prep_rev)), cons(dst_y, tail(tail(head(prep_rev))))), tail(prep_rev))
    else:
        return cons([174, dst_y, res_y, res_y], prep_rev)

# Build guarded 4-lane 256-bit AVX2 u64 load-prep + serial scalar fold loop IR (64 B hybrid or 64 B pure-AVX2 pipeline).
# local
def xa_be_x64_lf_build(lh, lf, entry_live, exit_live, orig_rev, cmod):
    kind = nth(0, lf)
    cnt = nth(1, lf)
    lim = nth(2, lf)
    idx_r = nth(3, lf)
    step = nth(4, lf)
    base = nth(5, lf)
    disp = nth(6, lf)
    tdag = nth(7, lf)
    inv_consts = nth(8, lf)
    k_out = nth(9, lf)
    k_tid = nth(10, lf)
    fold = nth(11, lf)
    lane_wm = nth(12, lf)
    lane_rm = nth(13, lf)
    inv_rm = nth(14, lf)
    lane0 = nth(16, lf)
    busy = (48 | (entry_live | (exit_live | (lane_wm | (lane_rm | (inv_rm | (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | (al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0)))))))))
    u_cands = xa_be_x64_avx_free_gprs(busy, [9, 10, 11, 2, 8, 6, 7, 0, 1], None)
    lim_ok = (
        True
        if al_eq(kind, sym("jl-r"))
        else (xa_be_x64_i32_fits((4 * step)) if al_truthy(xa_be_x64_i32_fits((lim + step))) else None)
    )
    if ((u_cands is None) or (not al_truthy(lim_ok))):
        return None
    else:
        u_idx = head(u_cands)
        nt = al_len(tdag)
        i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, ([0] * nt), ([0] * 1), [None, None, None], {})
        u1 = i64_vec_set(nth(0, i0), k_tid, al_wrap((al_vec_ref(nth(0, i0), k_tid) + 1)))
        r0 = xa_be_x64_avx_alloc_seq(inv_consts, 2, None)
        r1 = xa_be_x64_avx_alloc_map(map_keys(nth(5, i0)), nth(1, r0), {})
        n0 = nth(1, r1)
        oy = (n0 if al_truthy(nth(2, i0)) else -1)
        n1 = (al_wrap((n0 + 1)) if al_truthy(nth(2, i0)) else n0)
        zy = (n1 if al_truthy(nth(3, i0)) else -1)
        n2 = (al_wrap((n1 + 1)) if al_truthy(nth(3, i0)) else n1)
        if (n2 > 13):
            return None
        else:
            pins = [nth(0, r0), nth(0, r1), oy, zy, None, None, None, None, None, None]
            idx_ok = (
                al_bool(al_num_eq((lane_rm & al_wrap((1 << (cnt & 63)))), 0)) and
                (
                    al_bool((idx_r < 0)) or
                    (
                        (
                            al_bool(al_num_eq(idx_r, nth(15, lf))) or
                            al_bool(al_num_eq((lane_rm & al_wrap((1 << (idx_r & 63)))), 0))
                        ) and
                        (al_bool((not al_eq(kind, sym("jl-r")))) or al_bool((not al_num_eq(idx_r, lim))))
                    )
                )
            )
            hyb_ok = (
                (
                    (
                        (
                            (
                                (
                                    pairp(tail(u_cands))
                                    if al_eq(kind, sym("jl-r"))
                                    else xa_be_x64_i32_fits((lim - al_wrap((2 * step))))
                                )
                                if (not al_truthy(xa_be_x64_lf_has_mul_p(fold)))
                                else None
                            )
                            if al_truthy(xa_be_x64_i32_fits((disp + 64)))
                            else None
                        )
                        if pairp(lane0)
                        else None
                    )
                    if (n2 <= 12)
                    else None
                )
                if al_truthy(idx_ok)
                else None
            )
            h64 = (
                xa_be_x64_lf_build_hyb64(
                    lh,
                    lf,
                    u_idx,
                    (head(tail(u_cands)) if al_eq(kind, sym("jl-r")) else -1),
                    pins,
                    n2,
                    tdag,
                    u1,
                    orig_rev,
                    cmod
                )
                if al_truthy(hyb_ok)
                else None
            )
            sc32_ok = (
                (
                    (
                        (
                            (xa_be_x64_i32_fits((disp + 24)) if (xa_be_x64_lf_prep_mul_cnt(tdag, 0, nt, 0) <= 2) else None)
                            if al_truthy(xa_be_x64_lf_has_mul_p(fold))
                            else None
                        )
                        if pairp(lane0)
                        else None
                    )
                    if al_truthy(idx_ok)
                    else None
                )
                if (h64 is None)
                else None
            )
            sc32 = (
                xa_be_x64_lf_build_sc32(lh, lf, u_idx, exit_live, orig_rev, cmod)
                if al_truthy(sc32_ok)
                else None
            )
            p64_ok = (
                (
                    (
                        (
                            (
                                (
                                    (True if al_eq(kind, sym("jl-r")) else xa_be_x64_i32_fits((lim + al_wrap((2 * step)))))
                                    if al_truthy(xa_be_x64_i32_fits((2 * step)))
                                    else None
                                )
                                if al_truthy(xa_be_x64_i32_fits((disp + 64)))
                                else None
                            )
                            if (n2 <= 11)
                            else None
                        )
                        if al_truthy(idx_ok)
                        else None
                    )
                    if (sc32 is None)
                    else None
                )
                if (h64 is None)
                else None
            )
            p64 = (
                xa_be_x64_lf_build_pipe64(lh, lf, u_idx, pins, n2, tdag, u1, orig_rev, cmod)
                if al_truthy(p64_ok)
                else None
            )
            if (not (h64 is None)):
                return h64
            elif (not (sc32 is None)):
                return sc32
            elif (not (p64 is None)):
                return p64
            else:
                fys = tail(xa_be_x64_avx_free_list(n2, None))
                loc0 = i64_vec_set(([-1] * nt), 0, 0)
                dr = xa_be_x64_avx_emit_v256_loop(1, nt, tdag, None, u1, ([0] * 1), loc0, pins, None, None, fys, None)
                if ((dr is None) or (nth(3, dr) is None) or (tail(nth(3, dr)) is None)):
                    return None
                else:
                    res_y = al_vec_ref(nth(0, dr), k_tid)
                    t_y = head(nth(3, dr))
                    hi_y = head(tail(nth(3, dr)))
                    al = xa_be_x64_avx_alloc_lbls(3, cmod, None)
                    ls = head(al)
                    cm1 = tail(al)
                    l_vec = nth(0, ls)
                    l_sc = nth(1, ls)
                    l_done = nth(2, ls)
                    p0 = cons(
                        [5, "ge", l_sc],
                        cons(([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]), [[0, lh]])
                    )
                    p1 = (
                        cons([5, "o", l_sc], cons([11, u_idx, step], cons([1, u_idx, lim], p0)))
                        if al_eq(kind, sym("jl-r"))
                        else p0
                    )
                    p2 = cons(
                        [5, "l", l_sc],
                        cons(
                            [10, u_idx, al_wrap((4 * step))],
                            cons(
                                [5, "o", l_sc],
                                cons([24, u_idx, cnt], cons(([1, u_idx, lim] if al_eq(kind, sym("jl-r")) else [4, u_idx, lim]), p1))
                            )
                        )
                    )
                    p3 = cons([5, "e", l_sc], cons([28, u_idx, u_idx], cons([16, u_idx, "rt_has_avx2_fma"], p2)))
                    p4 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(inv_consts, 0, pins[0], pins[1], u_idx, p3))
                    p5 = (
                        cons([36, u_idx, 3], cons([1, u_idx, cnt], p4))
                        if al_num_eq(step, 256)
                        else cons([1, u_idx, cnt], p4)
                    )
                    b1 = xa_append_fast(
                        nth(4, dr),
                        cons([210, 0, base, u_idx, disp, 0, 3], cons([0, l_vec], cons([191], p5)))
                    )
                    b5 = xa_be_x64_lf_emit_fold4(res_y, hi_y, t_y, k_out, fold, b1)
                    b6 = cons(
                        [5, "l", l_vec],
                        cons(
                            ([22, cnt, lim] if al_eq(kind, sym("jl-r")) else [10, cnt, lim]),
                            cons([11, cnt, step], cons([11, u_idx, 32], b5))
                        )
                    )
                    e0 = cons([105], b6)
                    e1 = (
                        cons([36, idx_r, 3], cons([1, idx_r, cnt], e0))
                        if ((idx_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (idx_r & 63)))), 0)))
                        else e0
                    )
                    sc = cons([0, l_sc], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), [[0, l_done]]))
                    return cons(xa_rev_prepend(cons([7, l_done], e1), sc), cm1)

# Emit scalar fold ops `fops` updating accumulator `v` using lane input `k-tmp`, prepended onto reversed `acc`.
# local
def xa_be_x64_st_emit_fold(v, k_tmp, fops, acc):
    if (fops is None):
        return acc
    else:
        f = head(fops)
        op = nth(0, f)
        arg = nth(1, f)
        if (pairp(arg) and al_eq(head(arg), sym("imm")) and (not al_truthy(xa_be_x64_i32_fits(tail(arg))))):
            return xa_be_x64_st_emit_fold(v, k_tmp, tail(fops), cons(xa_be_x64_avx_sc_bin(op, v, k_tmp), cons([4, k_tmp, tail(arg)], acc)))
        else:
            ins = ([62, v] if al_eq(op, sym("not")) else ([61, v] if al_eq(op, sym("neg")) else ([34, v, arg] if al_eq(op, sym("shl")) else ([35, v, arg] if al_eq(op, sym("shr")) else ([183, v, arg] if al_eq(op, sym("ror")) else (xa_be_x64_avx_sc_bin(op, v, k_tmp) if al_eq(arg, sym("k")) else (xa_be_x64_avx_sc_bin(op, v, tail(arg)) if al_eq(head(arg), sym("reg")) else ([77, v, v, tail(arg)] if al_eq(op, sym("mul")) else [
                (lambda __xar_k: (11 if al_equal(__xar_k, sym("add")) else (12 if al_equal(__xar_k, sym("sub")) else (31 if al_equal(__xar_k, sym("and")) else (32 if al_equal(__xar_k, sym("or")) else 33)))))(op),
                v,
                tail(arg)
            ]))))))))
            return xa_be_x64_st_emit_fold(v, k_tmp, tail(fops), cons(ins, acc))

# Emit Mode 5 preheader guards (trip-count, signed overflow, and `rt_has_avx2_fma`) using only `g-tmp`.
# local
def xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc):
    a0 = [[0, lh]]
    a1 = (cons(
        [5, "o", l_sc],
        cons(
            [11, g_tmp, step],
            cons([5, "ge", l_sc], cons([22, cnt, g_tmp], cons([2, g_tmp, 5, head(lim)], a0)))
        )
    ) if al_eq(kind, sym("jl-m")) else (cons(
        [5, "o", l_sc],
        cons([11, g_tmp, step], cons([1, g_tmp, lim], cons([5, "ge", l_sc], cons([22, cnt, lim], a0))))
    ) if al_eq(kind, sym("jl-r")) else cons([5, "ge", l_sc], cons([10, cnt, lim], a0))))
    a2 = cons(
        [5, "l", l_sc],
        cons(
            [10, g_tmp, al_wrap((4 * step))],
            cons(
                [5, "o", l_sc],
                cons(
                    [24, g_tmp, cnt],
                    cons(
                        ([2, g_tmp, 5, head(lim)] if al_eq(kind, sym("jl-m")) else ([1, g_tmp, lim] if al_eq(kind, sym("jl-r")) else [4, g_tmp, lim])),
                        a1
                    )
                )
            )
        )
    )
    return cons([5, "e", l_sc], cons([28, g_tmp, g_tmp], cons([16, g_tmp, "rt_has_avx2_fma"], a2)))

# Build 4 forward lane extract+fold lists for prepped Mode 5H vector `py`.
# local
def xa_be_x64_st_fold_lanes(py, hi, ty, k, vs, fops):
    return [
        cons(
            [258, hi, py, 1],
            cons([260, k, py], reverse(xa_be_x64_st_emit_fold(nth(0, vs), k, fops, None)))
        ),
        cons(
            [255, ty, py, 238],
            cons([260, k, ty], reverse(xa_be_x64_st_emit_fold(nth(1, vs), k, fops, None)))
        ),
        cons([260, k, hi], reverse(xa_be_x64_st_emit_fold(nth(2, vs), k, fops, None))),
        cons(
            [255, ty, hi, 238],
            cons([260, k, ty], reverse(xa_be_x64_st_emit_fold(nth(3, vs), k, fops, None)))
        )
    ]

# Emit one software-pipelined Mode 5H step: load `[base+u-idx+ndisp]` and interleave next prep with folding `psrc`.
# local
def xa_be_x64_st_pipe_step(base, u_idx, ndisp, prep_fwd, psrc, pdst, hi, ty, k, vs, fops, acc):
    fs = xa_be_x64_st_fold_lanes(psrc, hi, ty, k, vs, fops)
    a0 = cons([210, 0, base, u_idx, ndisp, 0, 3], acc)
    if al_num_eq(psrc, pdst):
        return xa_be_x64_avx_interleave([xa_append_fast(nth(0, fs), nth(1, fs)), nth(2, fs), nth(3, fs)], prep_fwd, 3, a0)
    else:
        return xa_be_x64_avx_interleave(fs, prep_fwd, 4, a0)

# Emit epilogue-only 4-lane scalar fold of Mode 5H prepped vector `py` onto reversed `acc`.
# local
def xa_be_x64_st_fold_only(py, hi, ty, k, vs, fops, acc):
    fs = xa_be_x64_st_fold_lanes(py, hi, ty, k, vs, fops)
    return xa_rev_prepend(
        nth(3, fs),
        xa_rev_prepend(nth(2, fs), xa_rev_prepend(nth(1, fs), xa_rev_prepend(nth(0, fs), acc)))
    )

# Emit 1 or 2 unpipelined stripes of Mode 5H onto reversed `acc`.
# local
def xa_be_x64_st_emit_hyb(base, u_idx, disp, ns: int, prep_rev, res_y, t_y, hi_y, k_tmp, vs, fops, acc):
    b4 = xa_be_x64_st_fold_only(res_y, hi_y, t_y, k_tmp, vs, fops, xa_append_fast(prep_rev, cons([210, 0, base, u_idx, disp, 0, 3], acc)))
    if (ns <= 1):
        return b4
    else:
        return xa_be_x64_st_emit_hyb(base, u_idx, (disp + 32), al_wrap((ns - 1)), prep_rev, res_y, t_y, hi_y, k_tmp, vs, fops, b4)

# Emit 1 or 2 stripes of Mode 5P (pure 256-bit AVX2 4-lane stripe) onto reversed `acc`.
# local
def xa_be_x64_st_emit_pure(base, u_idx, disp, ns: int, dag_rev, res_y, ymm_v, acc):
    b0 = xa_append_fast(dag_rev, cons([210, 0, base, u_idx, disp, 0, 3], acc))
    b1 = (b0 if al_num_eq(res_y, ymm_v) else cons([174, ymm_v, res_y, res_y], b0))
    if (ns <= 1):
        return b1
    else:
        return xa_be_x64_st_emit_pure(base, u_idx, (disp + 32), al_wrap((ns - 1)), dag_rev, res_y, ymm_v, b1)

# Build software-pipelined Mode 5H loop IR (`ns=2` 64 B/iter ping-pong or `ns=1` 32 B/iter), or nil on YMM exhaustion.
# local
def xa_be_x64_st_build_pipe(lh, st, exit_live, orig_rev, cmod, g_tmp, u_idx, k_tmp, lim2, pins, n2, tdag, invs, rtid, u1, fops):
    kind = nth(0, st)
    cnt = nth(1, st)
    lim = nth(2, st)
    idx_r = nth(3, st)
    copy_r = nth(4, st)
    step = nth(5, st)
    tgd = nth(6, st)
    ns = nth(7, st)
    base = nth(8, st)
    disp = nth(9, st)
    vs = nth(10, st)
    lim_r = (tail(lim) if al_eq(kind, sym("jl-m")) else lim2)
    pa = n2
    pb = (al_wrap((n2 + 1)) if al_num_eq(ns, 2) else n2)
    hi = (al_wrap((n2 + 2)) if al_num_eq(ns, 2) else al_wrap((n2 + 1)))
    ty = al_wrap((hi + 1))
    fys = tail(xa_be_x64_avx_free_list(al_wrap((ty + 1)), None))
    loc0 = i64_vec_set(([-1] * al_len(tdag)), 0, 0)
    dr = xa_be_x64_avx_emit_v256_loop(1, al_len(tdag), tdag, None, u1, ([0] * 1), loc0, pins, None, None, fys, None)
    if (dr is None):
        return None
    else:
        res_y = al_vec_ref(nth(0, dr), rtid)
        pa_rev = xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pa)
        pb_rev = (xa_be_x64_avx_retarget_y(nth(4, dr), res_y, pb) if al_num_eq(ns, 2) else pa_rev)
        pa_fwd = reverse(pa_rev)
        pb_fwd = reverse(pb_rev)
        al = xa_be_x64_avx_alloc_lbls(3, cmod, None)
        ls = head(al)
        cm1 = tail(al)
        l_vec = nth(0, ls)
        l_sc = nth(1, ls)
        l_done = nth(2, ls)
        p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc)
        p1 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(invs, 0, pins[0], pins[1], u_idx, p0))
        p3 = (cons([12, lim_r, step], cons([2, lim_r, 5, head(lim)], p1)) if al_eq(kind, sym("jl-m")) else (cons([12, lim2, step], cons([1, lim2, lim], p1)) if al_eq(kind, sym("jl-r")) else p1))
        p4 = (
            cons([36, u_idx, 3], cons([1, u_idx, cnt], p3))
            if al_truthy(tgd)
            else cons([1, u_idx, cnt], p3)
        )
        p5 = xa_append_fast(pa_rev, cons([210, 0, base, u_idx, disp, 0, 3], p4))
        b0 = cons([0, l_vec], cons([191], p5))
        b1 = (
            xa_be_x64_st_pipe_step(base, u_idx, (disp + 64), pa_fwd, pb, pa, hi, ty, k_tmp, vs, fops, xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, pb, hi, ty, k_tmp, vs, fops, b0))
            if al_num_eq(ns, 2)
            else xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pa_fwd, pa, pa, hi, ty, k_tmp, vs, fops, b0)
        )
        b2 = cons(
            [5, "l", l_vec],
            cons(
                ([10, cnt, (lim - step)] if al_eq(kind, sym("jl-i")) else [22, cnt, lim_r]),
                cons([11, cnt, step], cons([11, u_idx, al_wrap((32 * ns))], b1))
            )
        )
        ep0 = (
            xa_be_x64_st_fold_only(pb, hi, ty, k_tmp, vs, fops, xa_be_x64_st_pipe_step(base, u_idx, (disp + 32), pb_fwd, pa, pb, hi, ty, k_tmp, vs, fops, b2))
            if al_num_eq(ns, 2)
            else xa_be_x64_st_fold_only(pa, hi, ty, k_tmp, vs, fops, b2)
        )
        e1 = cons([105], cons([11, cnt, step], ep0))
        e1b = (
            cons([2, lim_r, 5, head(lim)], e1)
            if (al_eq(kind, sym("jl-m")) and (not al_num_eq((exit_live & al_wrap((1 << (lim_r & 63)))), 0)))
            else e1
        )
        e2 = (
            cons([1, copy_r, cnt], e1b)
            if ((copy_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (copy_r & 63)))), 0)))
            else e1b
        )
        e3 = (
            cons([36, idx_r, 3], cons([1, idx_r, cnt], e2))
            if ((idx_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (idx_r & 63)))), 0)))
            else e2
        )
        sc = cons([0, l_sc], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), [[0, l_done]]))
        return cons(xa_rev_prepend(cons([7, l_done], e3), sc), cm1)

# Build guarded Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or software-pipelined Hybrid 5H) loop IR.
# local
def xa_be_x64_st_build(lh, st, entry_live, exit_live, orig_rev, cmod):
    kind = nth(0, st)
    cnt = nth(1, st)
    lim = nth(2, st)
    idx_r = nth(3, st)
    copy_r = nth(4, st)
    step = nth(5, st)
    tgd = nth(6, st)
    ns = nth(7, st)
    base = nth(8, st)
    disp = nth(9, st)
    vs = nth(10, st)
    mode = nth(11, st)
    inv_rm = nth(12, st)
    pure_p = al_eq(head(mode), sym("pure"))
    v_m = xa_be_x64_avx_reg_list_mask(vs, 0)
    lim_r = (lim if al_eq(kind, sym("jl-r")) else (tail(lim) if al_eq(kind, sym("jl-m")) else -1))
    ci_m = ((al_wrap((1 << (copy_r & 63))) if (copy_r >= 0) else 0) | (al_wrap((1 << (idx_r & 63))) if (idx_r >= 0) else 0))
    core_m = (48 | (al_wrap((1 << (base & 63))) | (al_wrap((1 << (cnt & 63))) | (v_m | (inv_rm | (al_wrap((1 << (lim & 63))) if al_eq(kind, sym("jl-r")) else 0))))))
    g_cs = xa_be_x64_avx_free_gprs((core_m | (entry_live | (exit_live | ci_m))), [11, 10, 9, 2, 8, 6, 7, 0, 1], None)
    v_cs = xa_be_x64_avx_free_gprs((core_m | ((exit_live & (65535 ^ ci_m)) | (al_wrap((1 << (lim_r & 63))) if (lim_r >= 0) else 0))), [0, 2, 9, 10, 11, 8, 6, 7, 1], None)
    lim_ok = (
        (True if (not al_eq(kind, sym("jl-i"))) else xa_be_x64_i32_fits((lim + step)))
        if al_truthy(xa_be_x64_i32_fits((4 * step)))
        else None
    )
    if ((g_cs is None) or
        (v_cs is None) or
        ((not al_truthy(pure_p)) and (tail(v_cs) is None)) or
        (not al_truthy(lim_ok))):
        return None
    else:
        g_tmp = head(g_cs)
        u_idx = head(v_cs)
        k_tmp = (-1 if al_truthy(pure_p) else head(tail(v_cs)))
        tdag = nth(1, mode)
        invs = nth(2, mode)
        rtid = nth(3, mode)
        nt = al_len(tdag)
        i0 = xa_be_x64_avx_dag_info_loop(tdag, 0, nt, ([0] * nt), ([0] * 1), [None, None, None], {})
        u1 = i64_vec_set(nth(0, i0), rtid, al_wrap((al_vec_ref(nth(0, i0), rtid) + 1)))
        r0 = xa_be_x64_avx_alloc_seq(invs, 2, None)
        r1 = xa_be_x64_avx_alloc_map(map_keys(nth(5, i0)), nth(1, r0), {})
        n0 = nth(1, r1)
        oy = (n0 if al_truthy(nth(2, i0)) else -1)
        n1 = (al_wrap((n0 + 1)) if al_truthy(nth(2, i0)) else n0)
        zy = (n1 if al_truthy(nth(3, i0)) else -1)
        n2 = (al_wrap((n1 + 1)) if al_truthy(nth(3, i0)) else n1)
        if (n2 > (12 if al_truthy(pure_p) else 13)):
            return None
        else:
            pins = [nth(0, r0), nth(0, r1), oy, zy, None, None, None, None, None, None]
            pipe_ok = (
                (
                    (
                        (True if al_eq(kind, sym("jl-m")) else (xa_be_x64_i32_fits((lim - step)) if al_eq(kind, sym("jl-i")) else pairp(tail(tail(v_cs)))))
                        if al_truthy(xa_be_x64_i32_fits((disp + al_wrap((32 * ns)))))
                        else None
                    )
                    if (al_wrap((n2 + (4 if al_num_eq(ns, 2) else 3))) <= 14)
                    else None
                )
                if (not al_truthy(pure_p))
                else None
            )
            pp0 = (
                xa_be_x64_st_build_pipe(lh, st, exit_live, orig_rev, cmod, g_tmp, u_idx, k_tmp, (nth(2, v_cs) if al_eq(kind, sym("jl-r")) else -1), pins, n2, tdag, invs, rtid, u1, nth(4, mode))
                if al_truthy(pipe_ok)
                else None
            )
            pp = (
                xa_be_x64_st_try_avx512(
                    lh,
                    st,
                    exit_live,
                    pp0,
                    g_tmp,
                    u_idx,
                    tdag,
                    invs,
                    rtid,
                    u1,
                    nth(2, i0),
                    nth(3, i0),
                    nth(4, mode)
                )
                if ((not al_truthy(pure_p)) and (not (pp0 is None)))
                else pp0
            )
            if (not (pp is None)):
                return pp
            else:
                ymm_v = (n2 if al_truthy(pure_p) else -1)
                fys = tail(xa_be_x64_avx_free_list((al_wrap((n2 + 1)) if al_truthy(pure_p) else n2), None))
                loc0 = (
                    lambda l:
                        (i64_vec_set(l, 1, ymm_v) if al_truthy(pure_p) else l)
                )(i64_vec_set(([-1] * nt), 0, 0))
                dr = xa_be_x64_avx_emit_v256_loop((2 if al_truthy(pure_p) else 1), nt, tdag, None, u1, ([0] * 1), loc0, pins, None, None, fys, None)
                if ((dr is None) or
                    ((not al_truthy(pure_p)) and ((nth(3, dr) is None) or (tail(nth(3, dr)) is None)))):
                    return None
                else:
                    res_y = al_vec_ref(nth(0, dr), rtid)
                    al = xa_be_x64_avx_alloc_lbls(3, cmod, None)
                    ls = head(al)
                    cm1 = tail(al)
                    l_vec = nth(0, ls)
                    l_sc = nth(1, ls)
                    l_done = nth(2, ls)
                    p0 = xa_be_x64_st_emit_guards(lh, kind, cnt, lim, step, g_tmp, l_sc)
                    p1 = xa_be_x64_avx_emit_v256_masks(pins, xa_be_x64_avx_emit_consts(invs, 0, pins[0], pins[1], u_idx, p0))
                    p2 = (
                        p1
                        if (not al_truthy(pure_p))
                        else cons(
                            [257, ymm_v, ymm_v, 0, 1],
                            cons(
                                [252, 0, 0, 1],
                                cons(
                                    [259, 1, nth(3, vs)],
                                    cons(
                                        [259, 0, nth(2, vs)],
                                        cons([252, ymm_v, ymm_v, 0], cons([259, 0, nth(1, vs)], cons([259, ymm_v, nth(0, vs)], p1)))
                                    )
                                )
                            )
                        )
                    )
                    p3 = (cons([2, lim_r, 5, head(lim)], p2) if al_eq(kind, sym("jl-m")) else p2)
                    p4 = (
                        cons([36, u_idx, 3], cons([1, u_idx, cnt], p3))
                        if al_truthy(tgd)
                        else cons([1, u_idx, cnt], p3)
                    )
                    b0 = cons([0, l_vec], cons([191], p4))
                    b1 = (
                        xa_be_x64_st_emit_pure(base, u_idx, disp, ns, nth(4, dr), res_y, ymm_v, b0)
                        if al_truthy(pure_p)
                        else xa_be_x64_st_emit_hyb(base, u_idx, disp, ns, nth(4, dr), res_y, head(nth(3, dr)), head(tail(nth(3, dr))), k_tmp, vs, nth(4, mode), b0)
                    )
                    b2 = cons(
                        [5, "l", l_vec],
                        cons(
                            ([10, cnt, lim] if al_eq(kind, sym("jl-i")) else [22, cnt, lim_r]),
                            cons([11, cnt, step], cons([11, u_idx, al_wrap((32 * ns))], b1))
                        )
                    )
                    e0 = (
                        b2
                        if (not al_truthy(pure_p))
                        else cons(
                            [260, nth(3, vs), 1],
                            cons(
                                [255, 1, 0, 238],
                                cons(
                                    [260, nth(2, vs), 0],
                                    cons(
                                        [260, nth(1, vs), 1],
                                        cons([255, 1, ymm_v, 238], cons([260, nth(0, vs), ymm_v], cons([258, 0, ymm_v, 1], b2)))
                                    )
                                )
                            )
                        )
                    )
                    e1 = cons([105], e0)
                    e2 = (
                        cons([1, copy_r, cnt], e1)
                        if ((copy_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (copy_r & 63)))), 0)))
                        else e1
                    )
                    e3 = (
                        cons([36, idx_r, 3], cons([1, idx_r, cnt], e2))
                        if ((idx_r >= 0) and (not al_num_eq((exit_live & al_wrap((1 << (idx_r & 63)))), 0)))
                        else e2
                    )
                    sc = cons([0, l_sc], xa_append_fast(xa_be_x64_avx_retarget_sc(orig_rev, l_sc), [[0, l_done]]))
                    return cons(xa_rev_prepend(cons([7, l_done], e3), sc), cm1)

# Walk IR `xs`, rewriting eligible single-block counted loops (up to `budget` loops per function).
# local
def xa_be_x64_avx_rewrite_ir(xs, ir_all, prev_lbl_p, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi: int, cmod, budget: int, chg, acc):
    if (xs is None):
        return [reverse(acc), cmod, chg]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (al_num_eq(op, 0) and
            (budget > 0) and
            (not al_truthy(prev_lbl_p)) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))) and
            (not (pairp(r1) and al_num_eq(head(head(r1)), 0)))):
            lh = nth(1, ins)
            col = xa_be_x64_avx_collect_loop(r1, lh, 0, None)
            bid = (None if (col is None) else lbl_to_bid.get(lh))
            if ((col is None) or (bid is None)):
                return xa_be_x64_avx_rewrite_ir(r1, ir_all, True, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))
            else:
                orig_rev = head(col)
                after_jcc = tail(col)
                blk = al_vec_ref(blks, bid)
                nxt_b = al_wrap((bid + 1))
                ft_raw = (xa_be_x64_lv_get(live_in_m, nxt_b) if (al_truthy(blk[3]) and (nxt_b < nb)) else None)
                ft_live = (0 if (ft_raw is None) else ft_raw)
                ent_raw = xa_be_x64_lv_get(live_in_m, bid)
                entry_live = (131071 if (ent_raw is None) else ent_raw)
                exit_live = xa_be_x64_avx_exit_live(blk[2], al_wrap((xa_list_len(blk[2]) - xa_list_len(orig_rev))), ft_live, head(orig_rev), lbl_to_bid, live_in_m, ret_mask)
                latch = (None if (exit_live < 0) else xa_be_x64_avx_match_latch(tail(orig_rev), head(orig_rev)))
                plan = (None if (latch is None) else xa_be_x64_avx_analyze(latch, exit_live))
                built = (xa_be_x64_avx_build_loop(lh, latch, plan, orig_rev, entry_live, exit_live, cmod) if (not (plan is None)) else (None if (exit_live < 0) else (
                    lambda rc:
                        (
                            lambda lf:
                                (
                                    xa_be_x64_lf_build(lh, lf, entry_live, exit_live, orig_rev, cmod)
                                    if (not (lf is None))
                                    else (
                                        lambda st:
                                            (None if (st is None) else xa_be_x64_st_build(lh, st, entry_live, exit_live, orig_rev, cmod))
                                    )(xa_be_x64_st_analyze_x(orig_rev, after_jcc, acc, entry_live, exit_live, rc, ir_all, lh, raw_hi))
                                )
                        )(xa_be_x64_lf_analyze(orig_rev, acc, entry_live, exit_live, rc))
                )(xa_be_x64_lf_count_refs(ir_all, lh, 0))))
                if (built is None):
                    return xa_be_x64_avx_rewrite_ir(r1, ir_all, True, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))
                else:
                    return xa_be_x64_avx_rewrite_ir(after_jcc, ir_all, None, blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, tail(built), al_wrap((budget - 1)), True, xa_rev_prepend(head(built), acc))
        else:
            return xa_be_x64_avx_rewrite_ir(r1, ir_all, al_bool(al_num_eq(op, 0)), blks, nb, lbl_to_bid, live_in_m, ret_mask, raw_hi, cmod, budget, chg, cons(ins, acc))

# General-purpose x86-64 Hybrid Scalar + 256-bit AVX2 counted-loop auto-vectorizer over `(cons ir cmod)`.
# Vectorizes pure 64-bit integer affine-IV, load-prep+fold, and 4-lane stripe loops behind `rt_has_avx2_fma`.
def xa_be_x64_avx2_vec_wrap(pair, air_fn, fr):
    ir = head(pair)
    cmod = tail(pair)
    if (not al_truthy(xa_be_x64_avx_fn_ok_p(ir, air_fn, fr, cmod))):
        return pair
    else:
        ref_m = xa_be_x64_collect_ref_lbls(ir, {})
        mv_ret_p = al_bool((xa_be_x64_ret_gpr_count(xa_air_fn_rets(air_fn), 0) >= 2))
        sp = xa_be_x64_lv_split(ir, ref_m, None, 0, None, None, None, mv_ret_p, None, {})
        blks_raw = nth(0, sp)
        lbl_to_bid = nth(1, sp)
        ret_mask = (61759 if al_truthy(nth(2, sp)) else 61497)
        if (blks_raw is None):
            return pair
        else:
            blks = xa_be_x64_lv_prep_blks(blks_raw, lbl_to_bid, None, ret_mask, None)
            nb = al_len(blks)
            live_in_m = xa_be_x64_lv_solve(blks, nb)
            rhi0 = (
                0
                if ((fr is None) or
                    al_truthy(xa_be_x64_fr_frameless_p(fr)) or
                    (not (xa_be_x64_fr_prof_fid(fr) is None)) or
                    (xa_be_x64_fr_alloca_base(fr) < 0))
                else al_wrap((0 - al_wrap((xa_be_x64_fr_top_used(fr) + al_wrap((8 * xa_list_len(xa_be_x64_fr_saved_raw_offs(fr))))))))
            )
            rhi = (
                rhi0
                if ((rhi0 < 0) and
                    al_truthy((
                        lambda ok:
                            (tail(ok) if (not (ok is None)) else None)
                    )(xa_be_x64_lr_fn_ok(ir, rhi0, -1000000000, True))))
                else 0
            )
            if (live_in_m is None):
                return pair
            else:
                rw = xa_be_x64_avx_rewrite_ir(ir, ir, None, blks, nb, lbl_to_bid, live_in_m, ret_mask, rhi, cmod, 4, None, None)
                if al_truthy(nth(2, rw)):
                    return cons(nth(0, rw), nth(1, rw))
                else:
                    return pair

