# [Alien pure view (python) | 84 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when r is an encodable AArch64 register index in 0..31.
def xca_reg_ok_p(r) -> bool:
    return ((al_bool((r >= 0)) and al_bool((r <= 31))) if al_truthy(fixnump(r)) else None)

# True when k is a fixnum in [lo, hi].
def xca_imm_ok_p(k, lo: int, hi: int) -> bool:
    return ((al_bool((k >= lo)) and al_bool((k <= hi))) if al_truthy(fixnump(k)) else None)

# Value of operand register r where 31 encodes xzr.
def xca_rz(st, r: int):
    if al_num_eq(r, 31):
        return xct_const(0)
    else:
        return xcb_reg(st, r)

# Write register r (31 = xzr, discarded) with a value number.
def xca_wz(st, r: int, av, vn):
    if al_num_eq(r, 31):
        return st
    else:
        return xcb_set_vn(st, r, av, vn)

# Current sp offset relative to the entry sp, or nil when untracked.
def xca_sp(st):
    return xct_so(xcb_reg(st, 31))

# Key of vector register n.
def xca_v(n: int) -> int:
    return al_wrap((32 + n))

# Abstract value of the thread control block pointer held in x28 (position 0 tracks offsets added to it).
def xca_tc_av():
    return xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, "tcb", True), None), 0)

# Exact thread-control-block byte offset of base value b plus disp, or nil when b is not the TCB pointer.
def xca_tc_off(b, disp: int):
    rs = xct_rs(b)
    if ((not (rs is None)) and
        ("tcb" in rs) and
        al_num_eq(xav_list_len(map_keys(rs)), 1) and
        numberp(xct_po(b)) and
        (xct_so(b) is None)):
        return xcb_fx_add(xct_po(b), disp)
    else:
        return None

# Canonical x86-64 condition name for an AArch64 condition after a compare (al is kept as "al").
def xca_cc(cc: str) -> str:
    if al_equal(cc, "eq"):
        return "e"
    elif (al_equal(cc, "cs") or al_equal(cc, "hs")):
        return "ae"
    elif (al_equal(cc, "cc") or al_equal(cc, "lo")):
        return "b"
    elif al_equal(cc, "mi"):
        return "s"
    elif al_equal(cc, "pl"):
        return "ns"
    elif al_equal(cc, "vs"):
        return "o"
    elif al_equal(cc, "vc"):
        return "no"
    elif al_equal(cc, "hi"):
        return "a"
    elif al_equal(cc, "ls"):
        return "be"
    elif al_equal(cc, "lt"):
        return "l"
    elif al_equal(cc, "gt"):
        return "g"
    else:
        return cc

# Decide AArch64 condition cc from the current flags source: 1 always, 0 never, -1 data dependent.
def xca_decide(cc: str, src) -> int:
    k = xca_cc(cc)
    if (al_equal(k, "al") or al_equal(k, "nv")):
        return 1
    elif (pairp(src) and al_equal(head(src), "nzcv")):
        return xca_nzcv_decide(cc, nth(1, src))
    else:
        return xcb_decide(k, src)

# Flags source of a logical result r (ands/tst set C = V = 0, so only Z is decided).
def xca_logic_src(r):
    if (al_truthy(xct_known_p(r)) and al_num_eq(xct_ko(r), 0)):
        return ["zf", 1]
    elif (not al_num_eq(xct_ko(r), 0)):
        return ["zf", 0]
    else:
        return None

# Element size of a logical immediate (N, imms): 64 when N = 1, else 32/16/8/4/2 from the leading ones of imms.
def xca_bm_esize(n: int, imms: int) -> int:
    if al_num_eq(n, 1):
        return 64
    elif al_num_eq((imms & 32), 0):
        return 32
    elif al_num_eq((imms & 16), 0):
        return 16
    elif al_num_eq((imms & 8), 0):
        return 8
    elif al_num_eq((imms & 4), 0):
        return 4
    else:
        return 2

# Bit i (0..63) of the decoded logical immediate (N, immr, imms): an element of S+1 ones rotated right by R.
def xca_bm_bit(n: int, immr: int, imms: int, i: int) -> bool:
    e = xca_bm_esize(n, imms)
    m = al_wrap((e - 1))
    j = (i & m)
    return al_bool(((al_wrap((j + (immr & m))) & m) <= (imms & m)))

# Low-16-bit pattern of the logical immediate from bit i (accumulated into acc).
def xca_bm_lo(n: int, immr: int, imms: int, i: int, acc: int) -> int:
    if (i >= 16):
        return acc
    else:
        return xca_bm_lo(n, immr, imms, al_wrap((i + 1)), ((acc | al_wrap((1 << (i & 63)))) if al_truthy(xca_bm_bit(n, immr, imms, i)) else acc))

# True when any bit i..hi of the logical immediate is set.
def xca_bm_any(n: int, immr: int, imms: int, i: int, hi: int) -> bool:
    if (i > hi):
        return None
    elif al_truthy(xca_bm_bit(n, immr, imms, i)):
        return True
    else:
        return xca_bm_any(n, immr, imms, al_wrap((i + 1)), hi)

# Public abstract value of a logical immediate: exact low 16 bits, hz when bits 16..63 are clear, a fixnum when bits
# 60..63 agree, nn when bit 63 is clear.
def xca_bm_av(n: int, immr: int, imms: int):
    lo = xca_bm_lo(n, immr, imms, 0, 0)
    hz = al_bool((not al_truthy(xca_bm_any(n, immr, imms, 16, 63))))
    top = xca_bm_bit(n, immr, imms, 63)
    fx = (
        hz
        if al_truthy(hz)
        else (
            al_eq(top, xca_bm_bit(n, immr, imms, 62)) and
            (al_eq(top, xca_bm_bit(n, immr, imms, 61)) and al_eq(top, xca_bm_bit(n, immr, imms, 60)))
        )
    )
    v = xct_mk(None, (lo ^ 65535), lo, hz, fx, None, None)
    if (al_truthy(hz) or (not al_truthy(xca_bm_bit(n, immr, imms, 63)))):
        return xct_with_nn(v)
    else:
        return v

# 2^(16*hw) for a wide-move halfword index.
def xca_pow16(hw: int) -> int:
    if al_num_eq(hw, 0):
        return 1
    elif al_num_eq(hw, 1):
        return 65536
    elif al_num_eq(hw, 2):
        return 4294967296
    else:
        return 281474976710656

# movk into bits 48..63 with imm: the low 16 bits of old are kept, and imm alone fixes the sign and magnitude class, so
# the result is a fixnum when bits 60..63 all agree (imm <= 0x0fff or imm >= 0xf000) and non-negative when bit 63
# is clear.
def xca_movk_top(old, imm: int):
    r = xct_mk(
        xct_s(old),
        xct_kz(old),
        xct_ko(old),
        None,
        (al_bool((imm <= 4095)) or al_bool((imm >= 61440))),
        None,
        None
    )
    if (imm <= 32767):
        return xct_with_nn(r)
    else:
        return r

# Public value of a wide constant u (any integer, read as the signed 64-bit register value it denotes): exact when
# that value is a fixnum, else only its low 16 bits lo.
def xca_wide_av(u, lo: int):
    w = xca_wrap64(u)
    if al_truthy(xct_fix_p(w)):
        return xct_const(w)
    else:
        return xct_mk(None, (lo ^ 65535), lo, None, None, None, None)

# The signed 64-bit two's-complement value of the integer u (e.g. a movn result -1 - imm * 2^(16 hw)).
def xca_wrap64(u):
    m = (u % 18446744073709551616)
    if (m >= 9223372036854775808):
        return (m - 18446744073709551616)
    else:
        return m

# Carry the pointer provenance of source a onto a partial rewrite r (movk, sbfm): a stack pointer whose offset is
# lost becomes unattributed, and the exact offset positions are dropped (a TCB pointer then fails closed).
def xca_keep_rs(r, a):
    rs = xct_mem_rs(a)
    if (rs is None):
        return r
    else:
        return xct_with_po(xct_with_rs(r, rs, None), None)

# movz / movn / movk rd, imm, lsl #16*hw.
def xca_step_movw(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    d = nth(1, ins)
    imm = nth(2, ins)
    hw = nth(3, ins)
    if (not (al_num_eq(xav_list_len(ins), 4) and
        al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_imm_ok_p(imm, 0, 65535)) and
        al_truthy(xca_imm_ok_p(hw, 0, 3)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 register or wide-move operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        u = (imm * xca_pow16(hw))
        old = xca_rz(st, d)
        r = (xca_wide_av(u, (imm if al_num_eq(hw, 0) else 0)) if al_eq(op, sym("movz")) else (xca_wide_av((-1 - u), ((imm ^ 65535) if al_num_eq(hw, 0) else 65535)) if al_eq(op, sym("movn")) else (xca_keep_rs(xct_const(imm), old) if (al_num_eq(hw, 0) and al_truthy(xct_hz(old))) else (xca_keep_rs(xct_mk(xct_s(old), (imm ^ 65535), imm, None, None, None, None), old) if al_num_eq(hw, 0) else (xca_keep_rs(xca_wide_av((xct_ko(old) + u), xct_ko(old)), old) if al_truthy(xct_known_p(old)) else (xca_keep_rs(xca_movk_top(old, imm), old) if al_num_eq(hw, 3) else xca_keep_rs(xct_mk(xct_s(old), xct_kz(old), xct_ko(old), None, None, None, None), old)))))))
        return (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)

# Apply a constant shift kind ("lsl" / "lsr" / "asr") by k to av; a known small constant stays an exact constant. A
# shifted stack address loses its offset, so its region set becomes unattributed (xct-mem-rs).
def xca_shift_av(av, kind: str, k: int):
    if al_num_eq(k, 0):
        return av
    elif (al_truthy(xct_known_p(av)) and al_equal(kind, "lsl") and (al_wrap((k + 16)) < 60)):
        return xct_with_rs(xct_const(al_wrap((xct_ko(av) << (k & 63)))), xct_mem_rs(av), None)
    elif (al_truthy(xct_known_p(av)) and (not al_equal(kind, "lsl"))):
        return xct_with_rs(xct_const((xct_ko(av) >> (k & 63))), xct_mem_rs(av), None)
    elif al_equal(kind, "lsl"):
        return xct_shl_k(av, k)
    elif al_equal(kind, "lsr"):
        return xct_with_nn(xct_shr_k(av, k, None))
    else:
        return xct_shr_k(av, k, True)

# Shift kind of a shifted-register mnemonic suffix, or nil for the plain register form.
def xca_sh_kind(op) -> Any:
    s = str(op)
    if al_truthy(xav_str_ends_with_p(s, "-lsl")):
        return "lsl"
    elif al_truthy(xav_str_ends_with_p(s, "-lsr")):
        return "lsr"
    elif al_truthy(xav_str_ends_with_p(s, "-asr")):
        return "asr"
    else:
        return None

# Result of a two-operand integer op family (add/sub/and/bic/orr/orn/eor) on abstract values a and b.
def xca_alu2(fam: str, a, b):
    if al_equal(fam, "add"):
        return xct_addsub(a, b, None)
    elif al_equal(fam, "sub"):
        return xct_addsub(a, b, True)
    elif al_equal(fam, "and"):
        return xct_and(a, b)
    elif al_equal(fam, "bic"):
        return xct_and(a, xct_not(b))
    elif al_equal(fam, "orr"):
        return xct_or(a, b)
    elif al_equal(fam, "orn"):
        return xct_or(a, xct_not(b))
    else:
        return xct_xor(a, b)

# Operation family of a register ALU mnemonic.
def xca_alu_fam(op) -> str:
    s = str(op)
    if al_truthy(xav_str_starts_with_p(s, "adds")):
        return "add"
    elif al_truthy(xav_str_starts_with_p(s, "add")):
        return "add"
    elif al_truthy(xav_str_starts_with_p(s, "subs")):
        return "sub"
    elif al_truthy(xav_str_starts_with_p(s, "sub")):
        return "sub"
    elif al_truthy(xav_str_starts_with_p(s, "and")):
        return "and"
    elif al_truthy(xav_str_starts_with_p(s, "bic")):
        return "bic"
    elif al_truthy(xav_str_starts_with_p(s, "orr")):
        return "orr"
    elif al_truthy(xav_str_starts_with_p(s, "orn")):
        return "orn"
    else:
        return "eor"

# Register ALU forms (add/sub/adds/subs/and/bic/orr/orn/eor, shifted forms, add-ext/sub-ext, mvn, neg). x - x and
# x ^ x are public zeros; adds/subs set the flags (subs with compare semantics).
def xca_step_alu(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    d = nth(1, ins)
    unary = (al_eq(op, sym("mvn-r")) or al_eq(op, sym("neg-r")))
    ext = (al_eq(op, sym("add-ext")) or al_eq(op, sym("sub-ext")))
    n = (31 if al_truthy(unary) else nth(2, ins))
    m = (nth(2, ins) if al_truthy(unary) else nth(3, ins))
    kind = xca_sh_kind(op)
    ok = (
        (
            (
                (
                    (True if (kind is None) else xca_imm_ok_p(nth(4, ins), 0, 63))
                    if al_truthy(xca_reg_ok_p(m))
                    else None
                )
                if al_truthy(xca_reg_ok_p(n))
                else None
            )
            if al_truthy(xca_reg_ok_p(d))
            else None
        )
        if al_num_eq(xav_list_len(ins), (3 if al_truthy(unary) else (5 if (not (kind is None)) else 4)))
        else None
    )
    if (not al_truthy(ok)):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 register or shift operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        fam = ("orn" if al_eq(op, sym("mvn-r")) else ("sub" if al_eq(op, sym("neg-r")) else xca_alu_fam(op)))
        a = (xcb_reg(st, n) if al_truthy(ext) else xca_rz(st, n))
        b = (xca_rz(st, m) if (kind is None) else xca_shift_av(xca_rz(st, m), kind, nth(4, ins)))
        same = (
            al_bool((kind is None)) and
            (
                al_bool((not al_truthy(ext))) and
                (
                    al_bool((not al_truthy(unary))) and
                    (
                        al_bool(al_num_eq(n, m)) and
                        (al_bool((not al_num_eq(n, 31))) and (al_equal(fam, "sub") or al_equal(fam, "eor")))
                    )
                )
            )
        )
        r = (xct_const(0) if al_truthy(same) else xca_alu2(fam, a, b))
        st1 = (
            xcb_set(st, 31, r)
            if (al_truthy(ext) and al_num_eq(d, 31))
            else xca_wz(st, d, r, xcb_fresh(idx))
        )
        if al_eq(op, sym("subs-r")):
            va0 = (None if (al_num_eq(n, 31) or al_num_eq(d, n)) else xcb_vn(st, n))
            need_vn = (
                al_bool((not al_num_eq(n, 31))) and
                (al_bool((not al_num_eq(d, n))) and al_bool((va0 is None)))
            )
            va = (("n" + str(idx)) if al_truthy(need_vn) else va0)
            st2 = (xcb_set_vn(st1, n, a, va) if al_truthy(need_vn) else st1)
            return (c, xcb_set_flags_xk(
                st2,
                al_or(xct_s(a), lambda: xct_s(b)),
                xcb_cmp_src(a, b, same),
                (None if (va is None) else cons(va, xcb_bnd(b))),
                xcb_small_k(b)
            ), 0, None)
        elif al_eq(op, sym("adds-r")):
            return (c, xcb_set_flags(st1, al_or(xct_s(a), lambda: xct_s(b)), xcb_arith_src(r)), 0, None)
        else:
            return (c, st1, 0, None)

# Immediate add/sub (rn and rd 31 = sp; the flag-setting forms write xzr), with exact stack-offset tracking
# and strict AArch64 0..4095 imm12 and 0..31 register validation before scaling or negation.
def xca_step_addi(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    s = str(op)
    d = nth(1, ins)
    rn = nth(2, ins)
    imm = nth(3, ins)
    if (not (al_num_eq(xav_list_len(ins), 4) and
        al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_reg_ok_p(rn)) and
        al_truthy(xca_imm_ok_p(imm, 0, 4095)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid register or imm12 out of AArch64 0..4095 range in " + s + " (fail closed)")
        ), st, 3, None)
    else:
        fl = (
            al_eq(op, sym("adds-i")) or
            (al_eq(op, sym("adds-i12")) or (al_eq(op, sym("subs-i")) or al_eq(op, sym("subs-i12"))))
        )
        sub_p = xav_str_starts_with_p(s, "sub")
        k0 = (al_wrap((imm * 4096)) if al_truthy(xav_str_ends_with_p(s, "12")) else imm)
        k = (al_wrap((0 - k0)) if al_truthy(sub_p) else k0)
        a = xcb_reg(st, rn)
        b = xct_const(k0)
        iv = c.get("iv")
        nx = (al_at(iv, al_wrap((idx + 1))) if (al_wrap((idx + 1)) < al_len(iv)) else None)
        defer_al = (
            (
                (
                    (
                        (al_equal(nth(1, nx), d) and al_equal(nth(2, nx), d))
                        if al_truthy(al_or(
                            (al_eq(head(nx), sym("sub-i")) if al_truthy(sub_p) else None),
                            lambda: (al_bool((not al_truthy(sub_p))) and al_eq(head(nx), sym("add-i")))
                        ))
                        else None
                    )
                    if al_num_eq(xav_list_len(nx), 4)
                    else None
                )
                if pairp(nx)
                else None
            )
            if al_truthy(xav_str_ends_with_p(s, "12"))
            else None
        )
        c2, alv = (
    (c, None)
    if (al_truthy(fl) or al_num_eq(d, 31) or al_truthy(defer_al))
    else xcb_try_alloca_mat(c, a, k)
)
        if (not (alv is None)):
            return (c2, xcb_set_vn(st, d, alv, xcb_fresh(idx)), 0, None)
        else:
            r = xcb_so_imm(xct_addsub(a, b, sub_p), a, k)
            if ((not al_truthy(fl)) and al_num_eq(d, 31) and (not (xct_so(a) is None)) and (xct_so(r) is None)):
                return (xct_viol(c, (xcb_where(c, idx) + ": sp arithmetic offset overflow (fail closed)")), st, 3, None)
            else:
                st1 = (xca_wz(st, d, r, xcb_fresh(idx)) if al_truthy(fl) else (xcb_set(st, 31, r) if al_num_eq(d, 31) else xcb_off_vn(
                    xcb_set_vn(st, d, r, xcb_fresh(idx)),
                    (None if al_num_eq(rn, 31) else xcb_vn(st, rn)),
                    k,
                    idx
                )))
                if al_truthy(fl):
                    va0 = (None if (al_num_eq(rn, 31) or al_num_eq(d, rn)) else xcb_vn(st, rn))
                    need_vn = (
                        (
                            al_bool((not al_num_eq(rn, 31))) and
                            (al_bool((not al_num_eq(d, rn))) and al_bool((va0 is None)))
                        )
                        if al_truthy(sub_p)
                        else None
                    )
                    va = (("n" + str(idx)) if al_truthy(need_vn) else va0)
                    st2 = (xcb_set_vn(st1, rn, a, va) if al_truthy(need_vn) else st1)
                    return (c, xcb_set_flags_xk(
                        st2,
                        xct_s(a),
                        (xcb_cmp_src(a, b, None) if al_truthy(sub_p) else xcb_arith_src(r)),
                        (cons(va, xcb_bnd(b)) if (al_truthy(sub_p) and (not (va is None))) else None),
                        (xcb_small_k(b) if al_truthy(sub_p) else None)
                    ), 0, None)
                else:
                    return (c, st1, 0, None)

# Logical immediates (and/orr/eor with N = 1 or the replicated N = 0 forms). Rd = 31 encodes sp here, so such a
# write replaces the stack pointer with an untracked value (fail closed on later stack accesses).
def xca_step_bm(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    s = str(op)
    d = nth(1, ins)
    rn = nth(2, ins)
    immr = nth(3, ins)
    imms = nth(4, ins)
    if (not (al_num_eq(xav_list_len(ins), 5) and
        al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_reg_ok_p(rn)) and
        al_truthy(xca_imm_ok_p(immr, 0, 63)) and
        al_truthy(xca_imm_ok_p(imms, 0, 63)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 logical bitmask operand in " + s + " (fail closed)")
        ), st, 3, None)
    else:
        n = (0 if al_truthy(xav_str_ends_with_p(s, "0")) else 1)
        mask = xca_bm_av(n, immr, imms)
        a = xca_rz(st, rn)
        r = (xct_and(a, mask) if al_truthy(xav_str_starts_with_p(s, "and")) else (xct_or(a, mask) if al_truthy(xav_str_starts_with_p(s, "orr")) else xct_xor(a, mask)))
        return (c, (
            xcb_set(st, 31, xct_with_rs(r, xct_rs(r), None))
            if al_num_eq(d, 31)
            else xcb_set_vn(st, d, r, xcb_fresh(idx))
        ), 0, None)

# ubfm/sbfm: lsr/asr/lsl aliases are exact shifts (with the block-local (asr (lsl x 3) 3) == x identity and
# non-wrapping public pure-scalar source VN minting for lsl #3 UB back-propagation), ubfx and ubfiz are masks plus
# shifts, sign extensions keep their low known bits, and other bitfields are plain data flow.
def xca_step_bfm(c: XaiCfgMap, st, ins, idx: int):
    sg = al_eq(head(ins), sym("sbfm"))
    d = nth(1, ins)
    s = nth(2, ins)
    immr = nth(3, ins)
    imms = nth(4, ins)
    if (not (al_num_eq(xav_list_len(ins), 5) and
        al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_reg_ok_p(s)) and
        al_truthy(xca_imm_ok_p(immr, 0, 63)) and
        al_truthy(xca_imm_ok_p(imms, 0, 63)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 bitfield operand in " + str(head(ins)) + " (fail closed)")
        ), st, 3, None)
    else:
        a = xca_rz(st, s)
        vn0 = (None if al_num_eq(s, 31) else xcb_vn(st, s))
        lsl_k = (
            al_wrap((64 - immr))
            if ((not al_truthy(sg)) and (imms < 63) and al_num_eq(al_wrap((imms + 1)), immr))
            else -1
        )
        mint = (
            (
                (
                    (
                        (
                            (
                                ((xct_scalar_p(a) if (not al_truthy(xct_s(a))) else None) if al_truthy(xct_fx(a)) else None)
                                if al_truthy(xct_nn(a))
                                else None
                            )
                            if (not al_num_eq(d, s))
                            else None
                        )
                        if (not al_num_eq(d, 31))
                        else None
                    )
                    if (not al_num_eq(s, 31))
                    else None
                )
                if (vn0 is None)
                else None
            )
            if al_num_eq(lsl_k, 3)
            else None
        )
        vn = (("s" + str(idx)) if al_truthy(mint) else vn0)
        st0 = (xcb_set_vn(st, s, a, vn) if al_truthy(mint) else st)
        orig = (
            (al_at(st0, 3)).get(("h" + str(vn)))
            if (al_truthy(sg) and al_num_eq(imms, 63) and al_num_eq(immr, 3) and (not (vn is None)))
            else None
        )
        nvn = (xcb_fresh(idx) if (orig is None) else orig)
        r = (xct_shr_k(a, immr, True) if (al_num_eq(imms, 63) and al_truthy(sg)) else (xca_shift_av(a, "lsr", immr) if al_num_eq(imms, 63) else (xct_shl_k(a, lsl_k) if (lsl_k >= 0) else (xca_sext(a, immr, imms) if al_truthy(sg) else (xca_ubfx(xca_shift_av(a, "lsr", immr), al_wrap((al_wrap((imms - immr)) + 1))) if (imms >= immr) else xct_shl_k(xca_ubfx(a, al_wrap((imms + 1))), al_wrap((64 - immr))))))))
        st1 = xca_wz(st0, d, r, nvn)
        return (c, (
            xcb_set_sh3(st1, nvn, vn)
            if (al_num_eq(lsl_k, 3) and al_truthy(xct_fx(a)) and (not (vn is None)) and (not al_num_eq(d, 31)))
            else st1
        ), 0, None)

# Keep the low w bits of a (ubfx / uxtb / uxth / uxtw): non-negative, and a fixnum when w <= 60; a stack address
# loses its offset (xct-mem-rs).
def xca_ubfx(a, w: int):
    r = (xct_and(a, xct_const(al_wrap((al_wrap((1 << (w & 63))) - 1)))) if (w <= 16) else xct_mk(xct_s(a), xct_kz(a), xct_ko(a), None, al_bool((w <= 60)), xct_mem_rs(a), None))
    return xct_with_nn(r)

# Signed bitfield extract: sxtb/sxth/sxtw (immr = 0) keep the low imms+1 known bits; the result of a field no wider
# than 61 bits is a fixnum (a signed 61-bit field spans exactly the fixnum range).
def xca_sext(a, immr: int, imms: int):
    w = al_wrap((al_wrap((imms - immr)) + 1))
    fx = (al_bool((imms >= immr)) and al_bool((w <= 61)))
    if al_num_eq(immr, 0):
        m = (65535 if (w >= 16) else al_wrap((al_wrap((1 << (w & 63))) - 1)))
        return xca_keep_rs(xct_mk(xct_s(a), (xct_kz(a) & m), (xct_ko(a) & m), None, fx, None, None), a)
    else:
        return xca_keep_rs(xct_mk(xct_s(a), 0, 0, None, fx, None, None), a)

# Constant rotates (ror-i32 zero-extends), bit reversal, byte reversal and count-leading-zeros: data flow.
def xca_step_bits(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    d = nth(1, ins)
    s = nth(2, ins)
    rot = (al_eq(op, sym("ror-i32")) or al_eq(op, sym("ror-i64")))
    lim = (31 if al_eq(op, sym("ror-i32")) else 63)
    if (not (al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_reg_ok_p(s)) and
        al_truthy((
            (xca_imm_ok_p(nth(3, ins), 0, lim) if al_num_eq(xav_list_len(ins), 4) else None)
            if al_truthy(rot)
            else al_bool(al_num_eq(xav_list_len(ins), 3))
        )))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 register or rotate operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        a = xca_rz(st, s)
        r = (xct_mk(xct_s(a), 65408, 0, True, True, None, None) if al_eq(op, sym("clz")) else (xct_zext(xct_data([a]), 32) if (al_eq(op, sym("ror-i32")) or al_eq(op, sym("rev32"))) else xct_data([a])))
        return (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)

# Record block-local fixnum*k (0..8) multiply tag so smulh+mul+cmp-r-asr63 proves no signed 64-bit overflow.
def xca_mul_fix_tag(st, rn: int, a, rm: int, b):
    vn = (None if al_num_eq(rn, 31) else xcb_vn(st, rn))
    vm = (None if al_num_eq(rm, 31) else xcb_vn(st, rm))
    if ((not (vn is None)) and al_truthy(xct_fix_mul_no_ovf_p(a, b))):
        return [vn, xct_ko(b)]
    elif ((not (vm is None)) and al_truthy(xct_fix_mul_no_ovf_p(b, a))):
        return [vm, xct_ko(a)]
    else:
        return None

# Multiply, multiply-add/sub, high multiplies (constant time on AArch64), divisions (a sink on secrets), variable
# shifts and rotates (a secret count is a sink, matching the x86-64 cl rule) and CRC32C (data flow).
def xca_step_mul(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    d = nth(1, ins)
    rn = nth(2, ins)
    rm = nth(3, ins)
    m4 = (al_eq(op, sym("madd")) or al_eq(op, sym("msub")))
    if (not (al_truthy(xca_reg_ok_p(d)) and
        al_truthy(xca_reg_ok_p(rn)) and
        al_truthy(xca_reg_ok_p(rm)) and
        al_truthy((
            (xca_reg_ok_p(nth(4, ins)) if al_num_eq(xav_list_len(ins), 5) else None)
            if al_truthy(m4)
            else al_bool(al_num_eq(xav_list_len(ins), 4))
        )))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 register operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        a = xca_rz(st, rn)
        b = xca_rz(st, rm)
        acc = (xca_rz(st, nth(4, ins)) if al_truthy(m4) else None)
        div = (al_eq(op, sym("sdiv")) or (al_eq(op, sym("udiv")) or al_eq(op, sym("udiv32"))))
        vsh = (
            al_eq(op, sym("lslv")) or
            (
                al_eq(op, sym("lsrv")) or
                (al_eq(op, sym("asrv")) or (al_eq(op, sym("rorv")) or al_eq(op, sym("rorv32"))))
            )
        )
        c1 = (xct_viol(c, (xcb_where(c, idx) + ": secret operand to variable-latency " + str(op))) if (al_truthy(div) and (al_truthy(xct_s(a)) or al_truthy(xct_s(b)))) else (xct_viol(c, (xcb_where(c, idx) + ": secret variable shift count in " + str(op))) if (al_truthy(vsh) and al_truthy(xct_s(b))) else c))
        ftag = (
            xca_mul_fix_tag(st, rn, a, rm, b)
            if (al_eq(op, sym("mul")) or al_eq(op, sym("smulh")))
            else None
        )
        r = ((xct_shl_k(a, 3) if (al_truthy(xct_known_p(b)) and al_num_eq(xct_ko(b), 8)) else (xct_shl_k(b, 3) if (al_truthy(xct_known_p(a)) and al_num_eq(xct_ko(a), 8)) else xct_mul(a, b))) if al_eq(op, sym("mul")) else (xct_addsub(acc, xct_mul(a, b), None) if al_eq(op, sym("madd")) else (xct_addsub(acc, xct_mul(a, b), True) if al_eq(op, sym("msub")) else (xca_vshift_k(op, a, (xct_ko(b) & (31 if al_eq(op, sym("rorv32")) else 63))) if (al_truthy(vsh) and al_truthy(xct_known_p(b))) else (map_put(xct_data([a, b]), 4, True) if (al_eq(op, sym("asrv")) and al_truthy(xct_fx(a))) else (xct_zext(xct_data([a, b]), 32) if (al_eq(op, sym("udiv32")) or
            al_eq(op, sym("rorv32")) or
            al_truthy(xav_str_starts_with_p(str(op), "crc32c"))) else xct_data([a, b])))))))
        nvn = xcb_fresh(idx)
        st1 = xca_wz(st, d, r, nvn)
        st2 = (
            [
                al_at(st1, 0),
                al_at(st1, 1),
                al_at(st1, 2),
                map_put(al_at(st1, 3), (("mh" if al_eq(op, sym("smulh")) else "ml") + str(nvn)), ftag)
            ]
            if ((not (ftag is None)) and (not al_num_eq(d, 31)))
            else st1
        )
        return (c1, st2, 0, None)

# A variable shift whose count is a known constant k.
def xca_vshift_k(op, a, k: int):
    if al_eq(op, sym("lslv")):
        return xca_shift_av(a, "lsl", k)
    elif al_eq(op, sym("lsrv")):
        return xca_shift_av(a, "lsr", k)
    elif al_eq(op, sym("asrv")):
        return xca_shift_av(a, "asr", k)
    elif al_eq(op, sym("rorv32")):
        return xct_zext(xct_data([a]), 32)
    else:
        return xct_data([a])

# Register moves: mov-rr with operand 31 moves to or from sp; pure public scalar copies mint a block-local VN if absent.
def xca_step_mov(c: XaiCfgMap, st, ins, idx: int):
    d = nth(1, ins)
    s = nth(2, ins)
    if (not (al_num_eq(xav_list_len(ins), 3) and al_truthy(xca_reg_ok_p(d)) and al_truthy(xca_reg_ok_p(s)))):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid AArch64 register operand in mov-rr (fail closed)")), st, 3, None)
    elif al_num_eq(d, 31):
        return (c, xcb_set(st, 31, xcb_reg(st, s)), 0, None)
    elif (al_num_eq(s, 27) and al_truthy(xct_hp_reg_p(xcb_reg(st, 27)))):
        c2, st2 = xcb_hp_copy(c, st, d, 27, idx)
        return (c2, st2, 0, None)
    else:
        v = xcb_reg(st, s)
        vn0 = xcb_vn(st, s)
        mint = (
            (
                (
                    (
                        (xct_scalar_p(v) if (not al_truthy(xct_s(v))) else None)
                        if (not al_truthy(xct_hp_reg_p(v)))
                        else None
                    )
                    if (not al_num_eq(s, 31))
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

# Validate AArch64 cmp/cmn/tst/ccmp operand registers and encodable immediate ranges; returns nil or diagnostic suffix.
def xca_cmp_op_err(op, ins: list[Any]) -> str | None:
    al = xav_list_len(ins)
    n = nth(1, ins)
    kind = xca_sh_kind(op)
    if (not al_truthy(xca_reg_ok_p(n))):
        return "invalid AArch64 register in compare (fail closed)"
    elif (al_eq(op, sym("cmp-i")) or
        al_eq(op, sym("cmp-i12")) or
        al_eq(op, sym("cmn-i")) or
        al_eq(op, sym("cmn-i12"))):
        if (al_num_eq(al, 3) and al_truthy(xca_imm_ok_p(nth(2, ins), 0, 4095))):
            return None
        else:
            return "compare immediate out of AArch64 0..4095 range (fail closed)"
    elif al_eq(op, sym("ccmp-i")):
        if (al_num_eq(al, 5) and
            al_truthy(xca_imm_ok_p(nth(2, ins), 0, 31)) and
            al_truthy(xca_imm_ok_p(nth(3, ins), 0, 15)) and
            stringp(nth(4, ins))):
            return None
        else:
            return "invalid AArch64 ccmp-i operand (fail closed)"
    elif (al_eq(op, sym("tst-bm")) or al_eq(op, sym("tst-bm0"))):
        if (al_num_eq(al, 4) and
            al_truthy(xca_imm_ok_p(nth(2, ins), 0, 63)) and
            al_truthy(xca_imm_ok_p(nth(3, ins), 0, 63))):
            return None
        else:
            return "invalid AArch64 tst-bm operand (fail closed)"
    elif (not (kind is None)):
        if (al_num_eq(al, 4) and
            al_truthy(xca_reg_ok_p(nth(2, ins))) and
            al_truthy(xca_imm_ok_p(nth(3, ins), 0, 63))):
            return None
        else:
            return "invalid AArch64 shifted compare operand (fail closed)"
    elif (not (al_num_eq(al, 3) and al_truthy(xca_reg_ok_p(nth(2, ins))))):
        return "invalid AArch64 register in compare (fail closed)"
    else:
        return None

# cmp/cmn/tst (register, shifted, immediate, sp, bitmask) and ccmp: flags only. The compare (asr (lsl x 3) 3)
# == x of a fixnum range check is decided through the block-local identity map.
def xca_step_cmp(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    cerr = xca_cmp_op_err(op, ins)
    if (not (cerr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + cerr)), st, 3, None)
    else:
        s = str(op)
        imm_p = (
            al_eq(op, sym("cmp-i")) or
            (
                al_eq(op, sym("cmp-i12")) or
                (al_eq(op, sym("cmn-i")) or (al_eq(op, sym("cmn-i12")) or al_eq(op, sym("ccmp-i"))))
            )
        )
        bm_p = (al_eq(op, sym("tst-bm")) or al_eq(op, sym("tst-bm0")))
        n = nth(1, ins)
        sp_n = (
            al_bool((not al_eq(op, sym("ccmp-i"))))
            if al_truthy((imm_p if al_truthy(imm_p) else al_eq(op, sym("cmp-sp"))))
            else None
        )
        a = (xcb_reg(st, n) if al_truthy(sp_n) else xca_rz(st, n))
        kind = ("asr" if al_eq(op, sym("cmp-r-asr63")) else xca_sh_kind(op))
        k = (63 if al_eq(op, sym("cmp-r-asr63")) else (0 if (kind is None) else nth(3, ins)))
        b = (xct_const(al_wrap((nth(2, ins) * 4096))) if al_truthy(xav_str_ends_with_p(s, "12")) else (xct_const(nth(2, ins)) if al_truthy(imm_p) else (xca_bm_av((0 if al_eq(op, sym("tst-bm0")) else 1), nth(2, ins), nth(3, ins)) if al_truthy(bm_p) else xca_shift_av(xca_rz(st, nth(2, ins)), ("lsl" if (kind is None) else kind), k))))
        va = (None if (al_num_eq(n, 31) and (not al_truthy(sp_n))) else xcb_vn(st, n))
        vm = (
            None
            if (al_truthy(imm_p) or al_truthy(bm_p) or al_num_eq(nth(2, ins), 31))
            else xcb_vn(st, nth(2, ins))
        )
        sh3 = (
            al_equal(kind, "asr") and
            (
                al_bool(al_num_eq(k, 3)) and
                (
                    al_bool((not (vm is None))) and
                    (al_bool((not (va is None))) and al_equal((al_at(st, 3)).get(("h" + str(vm))), va))
                )
            )
        )
        mh = (
            (al_at(st, 3)).get(("mh" + str(va)))
            if (al_eq(op, sym("cmp-r-asr63")) and (not (va is None)))
            else None
        )
        ml = (
            (al_at(st, 3)).get(("ml" + str(vm)))
            if (al_eq(op, sym("cmp-r-asr63")) and (not (vm is None)))
            else None
        )
        movf = (al_bool((not (mh is None))) and al_equal(mh, ml))
        same = (
            sh3
            if al_truthy(sh3)
            else (
                movf
                if al_truthy(movf)
                else (
                    (
                        al_bool((not al_truthy(imm_p))) and
                        (
                            al_bool((not al_truthy(bm_p))) and
                            (
                                al_bool((kind is None)) and
                                (al_bool(al_num_eq(n, nth(2, ins))) and al_bool((not al_num_eq(n, 31))))
                            )
                        )
                    ) or
                    (al_bool((kind is None)) and (al_bool((not (va is None))) and al_equal(va, vm)))
                )
            )
        )
        fs = al_or(xct_s(a), lambda: xct_s(b))
        if al_eq(op, sym("ccmp-i")):
            return xca_step_ccmp(c, st, ins, a, b, same, fs)
        elif (al_eq(op, sym("cmn-i")) or al_eq(op, sym("cmn-i12"))):
            return (c, xcb_set_flags(st, fs, xcb_arith_src(xct_addsub(a, b, None))), 0, None)
        elif al_truthy(xav_str_starts_with_p(s, "tst")):
            return (c, xcb_set_flags(st, fs, xca_logic_src((a if al_truthy(same) else xct_and(a, b)))), 0, None)
        else:
            need_vn = (al_bool((va is None)) and al_bool((not al_num_eq(n, 31))))
            va1 = (xcb_fresh(idx) if al_truthy(need_vn) else va)
            st1 = (xcb_set_vn(st, n, a, va1) if al_truthy(need_vn) else st)
            return (c, xcb_set_flags_xk(
                st1,
                fs,
                xcb_cmp_src(a, b, same),
                (None if (va1 is None) else cons(va1, xcb_bnd(b))),
                xcb_small_k(b)
            ), 0, None)

# ccmp-i rn #imm #nzcv cond: when cond is decided on the current flags the result is either the compare of rn with
# imm or the constant NZCV nibble (both carry only their own taint); an undecided cond joins both and the flags taint.
def xca_step_ccmp(c: XaiCfgMap, st, ins, a, b, same: bool, fs: bool):
    fl = xcb_flags(st)
    dec = xca_decide(nth(4, ins), al_at(fl, 1))
    if al_num_eq(dec, 1):
        return (c, xcb_set_flags(st, fs, xcb_cmp_src(a, b, same)), 0, None)
    elif al_num_eq(dec, 0):
        return (c, xcb_set_flags(st, None, ["nzcv", nth(3, ins)]), 0, None)
    else:
        return (c, xcb_set_flags(st, (fs if al_truthy(fs) else al_at(fl, 0)), None), 0, None)

# Decision of AArch64 condition cc on the constant flags nibble nz (N = 8, Z = 4, C = 2, V = 1): 1, 0, or -1 when
# cc is not a condition name.
def xca_nzcv_decide(cc: str, nz: int) -> int:
    n = al_bool(al_num_eq((nz & 8), 8))
    z = al_bool(al_num_eq((nz & 4), 4))
    cf = al_bool(al_num_eq((nz & 2), 2))
    v = al_bool(al_num_eq((nz & 1), 1))
    r = (z if al_equal(cc, "eq") else (al_bool((not al_truthy(z))) if al_equal(cc, "ne") else (cf if (al_equal(cc, "cs") or al_equal(cc, "hs")) else (al_bool((not al_truthy(cf))) if (al_equal(cc, "cc") or al_equal(cc, "lo")) else (n if al_equal(cc, "mi") else (al_bool((not al_truthy(n))) if al_equal(cc, "pl") else (v if al_equal(cc, "vs") else (al_bool((not al_truthy(v))) if al_equal(cc, "vc") else ((al_bool((not al_truthy(z))) if al_truthy(cf) else None) if al_equal(cc, "hi") else ((True if (not al_truthy(cf)) else z) if al_equal(cc, "ls") else (al_eq(n, v) if al_equal(cc, "ge") else (al_bool((not al_eq(n, v))) if al_equal(cc, "lt") else ((al_bool((not al_truthy(z))) and al_eq(n, v)) if al_equal(cc, "gt") else ((z if al_truthy(z) else al_bool((not al_eq(n, v)))) if al_equal(cc, "le") else (True if (al_equal(cc, "al") or al_equal(cc, "nv")) else sym("unk"))))))))))))))))
    if al_eq(r, sym("unk")):
        return -1
    elif al_truthy(r):
        return 1
    else:
        return 0

# csel/csinc/csinv/csneg and cset: constant-time selects whose result joins both arms and the flags taint.
def xca_step_csel(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    d = nth(1, ins)
    cset_p = al_eq(op, sym("cset"))
    cc = (nth(2, ins) if al_truthy(cset_p) else nth(4, ins))
    ok = (
        (
            (
                al_bool(al_num_eq(xav_list_len(ins), 3))
                if al_truthy(cset_p)
                else (
                    (xca_reg_ok_p(nth(3, ins)) if al_truthy(xca_reg_ok_p(nth(2, ins))) else None)
                    if al_num_eq(xav_list_len(ins), 5)
                    else None
                )
            )
            if stringp(cc)
            else None
        )
        if al_truthy(xca_reg_ok_p(d))
        else None
    )
    if (not al_truthy(ok)):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 select operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        fl = xcb_flags(st)
        fs = al_at(fl, 0)
        dec = xca_decide(cc, al_at(fl, 1))
        a = (xct_const(1) if al_truthy(cset_p) else xca_rz(st, nth(2, ins)))
        m = (xct_const(0) if al_truthy(cset_p) else xca_rz(st, nth(3, ins)))
        b = (xct_addsub(m, xct_const(1), None) if al_eq(op, sym("csinc")) else (xct_not(m) if al_eq(op, sym("csinv")) else (xct_addsub(xct_const(0), m, True) if al_eq(op, sym("csneg")) else m)))
        r = (a if al_num_eq(dec, 1) else (b if al_num_eq(dec, 0) else (xct_mk(fs, 65534, 0, True, True, None, None) if al_truthy(cset_p) else (lambda j: xct_with_s(j, al_or(xct_s(j), lambda: fs)))(xct_join(a, b)))))
        return (c, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)

# Access shape of a single-register load/store mnemonic: (list width signed-p vector-p) or nil.
def xca_mem_shape(op) -> Any:
    s = str(op)
    if (al_truthy(xav_str_ends_with_p(s, "sw-x")) or al_truthy(xav_str_ends_with_p(s, "sw-rx"))):
        return [4, True, None]
    elif (al_truthy(xav_str_ends_with_p(s, "sh-x")) or al_truthy(xav_str_ends_with_p(s, "sh-rx"))):
        return [2, True, None]
    elif (al_truthy(xav_str_ends_with_p(s, "sb-x")) or al_truthy(xav_str_ends_with_p(s, "sb-rx"))):
        return [1, True, None]
    elif (al_truthy(xav_str_ends_with_p(s, "-x")) or al_truthy(xav_str_ends_with_p(s, "-rx"))):
        return [8, None, None]
    elif (al_truthy(xav_str_ends_with_p(s, "-w")) or al_truthy(xav_str_ends_with_p(s, "-rw"))):
        return [4, None, None]
    elif (al_truthy(xav_str_ends_with_p(s, "-h")) or al_truthy(xav_str_ends_with_p(s, "-rh"))):
        return [2, None, None]
    elif (al_truthy(xav_str_ends_with_p(s, "-b")) or al_truthy(xav_str_ends_with_p(s, "-rb"))):
        return [1, None, None]
    elif (al_truthy(xav_str_ends_with_p(s, "-d")) or al_truthy(xav_str_ends_with_p(s, "-rd"))):
        return [8, None, True]
    elif (al_truthy(xav_str_ends_with_p(s, "-s")) or al_truthy(xav_str_ends_with_p(s, "-rs"))):
        return [4, None, True]
    elif (al_truthy(xav_str_ends_with_p(s, "-q")) or al_truthy(xav_str_ends_with_p(s, "-rq"))):
        return [16, None, True]
    else:
        return None

# Register key of transfer register rt for a GPR (31 = xzr) or vector access.
def xca_rt_key(rt: int, vec_p: bool) -> int:
    if al_truthy(vec_p):
        return xca_v(rt)
    else:
        return rt

# Value stored from transfer register rt.
def xca_st_val(st, rt: int, vec_p: bool):
    if al_truthy(vec_p):
        return xcb_reg(st, xca_v(rt))
    else:
        return xca_rz(st, rt)

# Load w bytes into key dst from [b + ix*sc + disp] (ix -1 = none) as dynamic value number vn, routing x28-relative
# accesses to the TCB map.
def xca_ld(c: XaiCfgMap, st, idx: int, dst: int, b: int, ix: int, sc: int, disp: int, w: int, signed_p: bool, vn: str):
    tco = (xca_tc_off(xcb_reg(st, b), disp) if (ix < 0) else None)
    if (not (tco is None)):
        c1, v = xcb_tc_load_w(c, st, tco, w, signed_p, xcb_where(c, idx))
        return (xcb_addr_check(c1, st, b, ix, idx), (st if al_num_eq(dst, 31) else xcb_set_vn(st, dst, v, vn)), 0, None)
    else:
        c2, av = xcb_load_sc(c, st, b, ix, sc, disp, w, signed_p, idx)
        return (c2, (st if al_num_eq(dst, 31) else (xcb_bind_stack_ld_vn(c2, st, dst, b, ix, disp, w, av, vn) if (dst < 31) else xcb_set_vn(st, dst, av, vn))), 0, None)

# An exact TCB slot value joined with the taint the "tcb" region record collected from stores through TCB pointers
# (read raw here: xct-rg-get reads the region as fully secret) and with sticky "unkst" for unattributed secret
# stores, so the "gs" map and region store never disagree or launder an unattributed secret store through TCB.
def xca_tc_region_join(c: XaiCfgMap, v):
    r = c.get("store").get("tcb")
    if (al_truthy(c.get("unkst")) or
        ((not (r is None)) and (not (al_or(al_at(r, 0), lambda: al_at(r, 1)) is None)))):
        return xct_join(v, xct_mk(True, 0, 0, None, None, None, None))
    else:
        return v

# True when base value b may point into the thread control block.
def xca_tc_p(b) -> bool:
    rs = xct_rs(b)
    return (al_bool((not (rs is None))) and al_bool(("tcb" in rs)))

# Store w bytes of v to [b + ix*sc + disp]. Any store through a pointer that may reach the thread control block
# (exact, indexed via either base or index reg, computed or joined) passes the TCB sink check (xcb-tc-store-check: a
# secret value is a sink unless it is an exact 8-byte write of a tagged fixnum or of a public pointer into a GC-scanned
# value slot, whose region taint the slot carries back to its reader as a GC frame slot would; a stack address only
# as the multi-value marker; never over the self-pointer word); exact offsets update "gs" and the path-tracked slots,
# and any other offset may land anywhere, so xcb-store treats it as an unattributed store.
def xca_st(c: XaiCfgMap, st, idx: int, b: int, ix: int, sc: int, disp: int, w: int, v):
    base = xcb_reg(st, b)
    tco = (xca_tc_off(base, disp) if (ix < 0) else None)
    tc_p = al_or(xca_tc_p(base), lambda: (xca_tc_p(xcb_reg(st, ix)) if (ix >= 0) else None))
    c1 = (xcb_tc_store_check(c, tco, w, v, xcb_where(c, idx)) if al_truthy(tc_p) else c)
    if (not (tco is None)):
        c2 = xcb_addr_check(c1, st, b, ix, idx)
        return (xcb_tc_gs_store(c2, tco, w, v), xcb_tc_store_path(st, tco, w, v), 0, None)
    else:
        c2, st2 = xcb_store_sc(c1, st, b, ix, sc, disp, w, v, idx)
        return (c2, (xcb_drop_tc(st2) if al_truthy(tc_p) else st2), 0, None)

# True when single-register AArch64 memory mnemonic string s is a register-offset form (ldr-r* / str-r*).
def xca_reg_mem_p(s: str) -> bool:
    return al_or(
        xav_str_ends_with_p(s, "-rx"),
        lambda: al_or(
            xav_str_ends_with_p(s, "-rw"),
            lambda: al_or(
                xav_str_ends_with_p(s, "-rh"),
                lambda: al_or(
                    xav_str_ends_with_p(s, "-rb"),
                    lambda: al_or(
                        xav_str_ends_with_p(s, "-rd"),
                        lambda: al_or(xav_str_ends_with_p(s, "-rs"), lambda: xav_str_ends_with_p(s, "-rq"))
                    )
                )
            )
        )
    )

# Validate AArch64 single-register memory operands (registers 0..31 and encodable offset/shift); nil or diagnostic suffix.
def xca_mem_op_err(s: str, w: int, ins: list[Any]) -> str | None:
    al = xav_list_len(ins)
    rt = nth(1, ins)
    b = nth(2, ins)
    reg_p = xca_reg_mem_p(s)
    acq = al_or(xav_str_starts_with_p(s, "ldar"), lambda: xav_str_starts_with_p(s, "stlr"))
    unsc = al_or(xav_str_starts_with_p(s, "ldur"), lambda: xav_str_starts_with_p(s, "stur"))
    if ((not al_truthy(xca_reg_ok_p(rt))) or (not al_truthy(xca_reg_ok_p(b)))):
        return "invalid AArch64 register in memory operand (fail closed)"
    elif al_truthy(acq):
        if al_num_eq(al, 3):
            return None
        else:
            return "malformed AArch64 acquire/release memory operand (fail closed)"
    elif al_truthy(reg_p):
        if (al_num_eq(al, 5) and
            al_truthy(xca_reg_ok_p(nth(3, ins))) and
            al_truthy(xca_imm_ok_p(nth(4, ins), 0, 1))):
            return None
        else:
            return "invalid AArch64 register-offset memory operand (fail closed)"
    elif al_truthy(unsc):
        if (al_num_eq(al, 4) and al_truthy(xca_imm_ok_p(nth(3, ins), -256, 255))):
            return None
        else:
            return "unscaled memory offset out of AArch64 -256..255 simm9 range (fail closed)"
    elif (not (al_num_eq(al, 4) and
        al_truthy(xca_imm_ok_p(nth(3, ins), 0, al_wrap((4095 * w)))) and
        al_num_eq((nth(3, ins) % w), 0))):
        return "scaled memory offset out of AArch64 range or unaligned (fail closed)"
    else:
        return None

# Single-register loads and stores: unscaled (ldur/stur), scaled (ldr/str byte offset), register offset
# (ldr-r*/str-r*, index 31 = xzr, shift 1 scales index by access width w) and acquire/release (ldar/stlr at [rn]).
def xca_step_mem(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    s = str(op)
    sh = xca_mem_shape(op)
    w = nth(0, sh)
    merr = xca_mem_op_err(s, w, ins)
    if (not (merr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + merr)), xcb_drop_sv(st), 3, None)
    else:
        vec_p = nth(2, sh)
        rt = nth(1, ins)
        b = nth(2, ins)
        reg_p = xca_reg_mem_p(s)
        acq = al_or(xav_str_starts_with_p(s, "ldar"), lambda: xav_str_starts_with_p(s, "stlr"))
        ix = (nth(3, ins) if (al_truthy(reg_p) and (not al_num_eq(nth(3, ins), 31))) else -1)
        sc = (w if (al_truthy(reg_p) and (ix >= 0) and al_num_eq(nth(4, ins), 1)) else 1)
        disp = (0 if al_truthy(reg_p) else (0 if al_truthy(acq) else nth(3, ins)))
        load_p = xav_str_starts_with_p(s, "ld")
        if al_truthy(load_p):
            jtlbl = (
                xcb_jtbl_load_lbl(c, st, b, ix)
                if (al_eq(op, sym("ldr-rx")) and al_num_eq(sc, 8) and (ix >= 0) and (not al_num_eq(rt, 31)))
                else None
            )
            c2, st2, ctl, tgt = xca_ld(c, st, idx, xca_rt_key(rt, vec_p), b, ix, sc, disp, w, nth(1, sh), xcb_fresh(idx))
            return (c2, (st2 if (jtlbl is None) else xcb_mark_jtt(st2, rt, jtlbl)), ctl, tgt)
        else:
            return xca_st(c, st, idx, b, ix, sc, disp, w, xca_st_val(st, rt, vec_p))

# Register pairs: ldp/stp with signed imm7 (-64..63) scaled by register size, stp-pre / ldp-post with writeback.
def xca_step_pair(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    s = str(op)
    w = (16 if al_truthy(xav_str_starts_with_p(s, "ldp-q")) else (16 if al_truthy(xav_str_starts_with_p(s, "stp-q")) else 8))
    vec_p = al_or(xav_str_ends_with_p(s, "-d-off"), lambda: xav_str_ends_with_p(s, "-q-off"))
    r1 = nth(1, ins)
    r2 = nth(2, ins)
    b = nth(3, ins)
    imm7 = nth(4, ins)
    ldp_p = xav_str_starts_with_p(s, "ldp")
    if (not (al_num_eq(xav_list_len(ins), 5) and
        al_truthy(xca_reg_ok_p(r1)) and
        al_truthy(xca_reg_ok_p(r2)) and
        al_truthy(xca_reg_ok_p(b)) and
        al_truthy(xca_imm_ok_p(imm7, -64, 63)))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid register or imm7 out of AArch64 -64..63 range in " + s + " (fail closed)")
        ), xcb_drop_sv(st), 3, None)
    elif (al_truthy(ldp_p) and al_num_eq(r1, r2)):
        return (xct_viol(c, (xcb_where(c, idx) + ": AArch64 ldp destination registers must differ (fail closed)")), st, 3, None)
    elif (al_eq(op, sym("ldp-post")) and
        (not al_num_eq(b, 31)) and
        (al_num_eq(r1, b) or al_num_eq(r2, b))):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": AArch64 ldp-post writeback base cannot alias destination (fail closed)")
        ), st, 3, None)
    else:
        off = al_wrap((imm7 * w))
        if al_eq(op, sym("stp-pre")):
            bv = xcb_reg(st, b)
            nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), None), bv, off)
            if ((not (xct_so(bv) is None)) and (xct_so(nbv) is None)):
                return (xct_viol(c, (xcb_where(c, idx) + ": stp-pre stack offset overflow (fail closed)")), xcb_drop_sv(st), 3, None)
            else:
                st1 = xcb_set(st, b, nbv)
                c1, st2, k1, t1 = xca_st(c, st1, idx, b, -1, 1, 0, 8, xca_rz(st, r1))
                return xca_st(c1, st2, idx, b, -1, 1, 8, 8, xca_rz(st, r2))
        elif al_eq(op, sym("ldp-post")):
            c1, st1 = xca_ld_pair(c, st, idx, r1, r2, b, 0, 8)
            bv = xcb_reg(st1, b)
            nbv = xcb_so_imm(xct_addsub(bv, xct_const(off), None), bv, off)
            if ((not (xct_so(bv) is None)) and (xct_so(nbv) is None)):
                return (xct_viol(c1, (xcb_where(c, idx) + ": ldp-post stack offset overflow (fail closed)")), xcb_drop_sv(st1), 3, None)
            else:
                return (c1, xcb_set(st1, b, nbv), 0, None)
        elif al_truthy(xav_str_starts_with_p(s, "stp")):
            c1, st1, k1, t1 = xca_st(c, st, idx, b, -1, 1, off, w, xca_st_val(st, r1, vec_p))
            return xca_st(c1, st1, idx, b, -1, 1, al_wrap((off + w)), w, xca_st_val(st, r2, vec_p))
        else:
            c1, st1 = xca_ld_pair(c, st, idx, xca_rt_key(r1, vec_p), xca_rt_key(r2, vec_p), b, off, w)
            return (c1, st1, 0, None)

# Load a register pair from [b + off] and [b + off + w], both addressed through the base value before the pair
# writes it, with distinct value numbers for the two loaded words: (values c st).
def xca_ld_pair(c: XaiCfgMap, st, idx: int, k1: int, k2: int, b: int, off: int, w: int):
    c1, st1, x1, y1 = xca_ld(c, st, idx, k1, b, -1, 1, off, w, None, xcb_fresh(idx))
    c2, st2, x2, y2 = xca_ld(c1, st, idx, k2, b, -1, 1, al_wrap((off + w)), w, None, (xcb_fresh(idx) + "p"))
    return (c2, (st2 if al_num_eq(k1, 31) else xcb_set_vn(st2, k1, xcb_reg(st1, k1), xcb_vn(st1, k1))))

# PC-relative address materialization and literal-pool style global loads/stores.
def xca_step_adr(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    al = xav_list_len(ins)
    r1 = nth(1, ins)
    lbl = nth(2, ins)
    ok = ((
        (al_bool((not (lbl is None))) if al_truthy(xca_reg_ok_p(r1)) else None)
        if al_num_eq(al, 3)
        else None
    ) if (al_eq(op, sym("adr-lbl")) or al_eq(op, sym("adr-ldr-x"))) else ((
        (
            (xca_imm_ok_p(nth(3, ins), 0, 7) if (not (lbl is None)) else None)
            if al_truthy(xca_reg_ok_p(r1))
            else None
        )
        if al_num_eq(al, 4)
        else None
    ) if al_eq(op, sym("adr-lbl-add")) else (
        (
            (al_bool((not (nth(3, ins) is None))) if al_truthy(xca_reg_ok_p(nth(2, ins))) else None)
            if al_truthy(xca_reg_ok_p(r1))
            else None
        )
        if al_num_eq(al, 4)
        else None
    )))
    if (not al_truthy(ok)):
        return (xct_viol(c, (xcb_where(c, idx) + ": invalid AArch64 operand in " + str(op) + " (fail closed)")), st, 3, None)
    else:
        code_p = al_or(xav_a64_local_lbl_p(lbl), lambda: al_bool((not stringp(lbl))))
        p = (xct_pub() if al_truthy(code_p) else xct_ptr_av(("g:" + str(lbl)), "obj"))
        if al_eq(op, sym("adr-lbl")):
            st1 = xca_wz(st, r1, p, xcb_fresh(idx))
            return (c, (
                xcb_mark_jtb(st1, r1, lbl)
                if ((not al_num_eq(r1, 31)) and al_truthy(xcb_fn_has_jtbl_p(c, lbl)))
                else st1
            ), 0, None)
        elif al_eq(op, sym("adr-lbl-add")):
            return (c, xca_wz(st, r1, xct_addsub(p, xct_const(nth(3, ins)), None), xcb_fresh(idx)), 0, None)
        elif al_eq(op, sym("adr-ldr-x")):
            return (c, xca_wz(st, r1, xct_cell_load_av(c, lbl), xcb_fresh(idx)), 0, None)
        else:
            lbl3 = nth(3, ins)
            return (xct_rg_write_loop(c, [("g:" + str(lbl3))], None, xct_store_taint(c, xca_rz(st, r1)), None), xca_wz(st, nth(2, ins), xct_ptr_av(("g:" + str(lbl3)), "obj"), None), 0, None)

# Floating-point scalar/vector mnemonics (variable latency on subnormals and division: a sink on secrets).
def xca_float_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("scvtf-dx")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-fcvtl")) or al_equal(__xar_case_k, sym("v-fcvtl2")) or al_equal(__xar_case_k, sym("v-fcvtl-h")) or al_equal(__xar_case_k, sym("v-fcvtl2-h")) or al_equal(__xar_case_k, sym("v-fcvtn-h")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")) or al_equal(__xar_case_k, sym("v-faddp-d")):
        return True
    else:
        return None

# True when arr is an encodable AArch64 NEON arrangement for opcode op.
def xca_v_arr_p(op, arr) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-fmls")):
        return (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2")))
    elif al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")):
        return (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
    elif al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (al_eq(arr, sym("h8")) or (al_eq(arr, sym("s2")) or al_eq(arr, sym("s4"))))
                )
            )
        )
    elif al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")):
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (al_eq(arr, sym("h4")) or (al_eq(arr, sym("h8")) or al_eq(arr, sym("s4"))))
            )
        )
    elif al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-eor")) or al_equal(__xar_case_k, sym("v-bsl")):
        return (al_eq(arr, sym("b8")) or al_eq(arr, sym("b16")))
    else:
        return (
            al_eq(arr, sym("b8")) or
            (
                al_eq(arr, sym("b16")) or
                (
                    al_eq(arr, sym("h4")) or
                    (
                        al_eq(arr, sym("h8")) or
                        (al_eq(arr, sym("s2")) or (al_eq(arr, sym("s4")) or al_eq(arr, sym("d2"))))
                    )
                )
            )
        )

# Element bit-width of a NEON arrangement symbol, or 0 if invalid.
def xca_v_ebits(arr) -> int:
    __xar_case_k = arr
    if al_equal(__xar_case_k, sym("b8")) or al_equal(__xar_case_k, sym("b16")):
        return 8
    elif al_equal(__xar_case_k, sym("h4")) or al_equal(__xar_case_k, sym("h8")):
        return 16
    elif al_equal(__xar_case_k, sym("s2")) or al_equal(__xar_case_k, sym("s4")):
        return 32
    elif al_equal(__xar_case_k, sym("d2")):
        return 64
    else:
        return 0

# True when idx is a valid lane index for an ebits-bit element in a 128-bit NEON register.
def xca_v_lane_p(ebits: int, idx) -> bool:
    return xca_imm_ok_p(idx, 0, (lambda __xar_k: (15 if al_equal(__xar_k, 8) else (7 if al_equal(__xar_k, 16) else (3 if al_equal(__xar_k, 32) else (1 if al_equal(__xar_k, 64) else -1)))))(ebits))

# Validate exact arity, 0..31 vector/GPR register indices, arrangements, and shift/lane bounds for every FP/SIMD op.
def xca_simd_op_err(op, ins: list[Any]) -> str | None:
    al = xav_list_len(ins)
    a1 = nth(1, ins)
    a2 = nth(2, ins)
    a3 = nth(3, ins)
    a4 = nth(4, ins)
    ok = (lambda __xar_k: ((xca_reg_ok_p(a1) if al_num_eq(al, 2) else None) if al_equal(__xar_k, sym("v-movi0")) else (((xca_reg_ok_p(a2) if al_truthy(xca_reg_ok_p(a1)) else None) if al_num_eq(al, 3) else None) if al_equal(__xar_k, sym("fmov-dd")) or al_equal(__xar_k, sym("fmov-ss")) or al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("fmov-sx")) or al_equal(__xar_k, sym("fmov-xd")) or al_equal(__xar_k, sym("fmov-xs")) or al_equal(__xar_k, sym("scvtf-dx")) or al_equal(__xar_k, sym("fcvtzs-xd")) or al_equal(__xar_k, sym("fsqrt-d")) or al_equal(__xar_k, sym("frintm-d")) or al_equal(__xar_k, sym("frintp-d")) or al_equal(__xar_k, sym("frintz-d")) or al_equal(__xar_k, sym("fsqrt-s")) or al_equal(__xar_k, sym("fcvt-ds")) or al_equal(__xar_k, sym("fcvt-sd")) or al_equal(__xar_k, sym("fcvt-sh")) or al_equal(__xar_k, sym("fcvt-hs")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fcmp-s")) or al_equal(__xar_k, sym("cnt-8b")) or al_equal(__xar_k, sym("addv-8b")) or al_equal(__xar_k, sym("v-mov")) or al_equal(__xar_k, sym("v-fcvtl")) or al_equal(__xar_k, sym("v-fcvtl2")) or al_equal(__xar_k, sym("v-fcvtl-h")) or al_equal(__xar_k, sym("v-fcvtl2-h")) or al_equal(__xar_k, sym("v-fcvtn-h")) or al_equal(__xar_k, sym("v-fcvtn2-h")) or al_equal(__xar_k, sym("v-sxtl")) or al_equal(__xar_k, sym("v-addp-d")) or al_equal(__xar_k, sym("v-faddp-d")) or al_equal(__xar_k, sym("v-rev32")) or al_equal(__xar_k, sym("v-sha1h")) or al_equal(__xar_k, sym("v-sha1su1")) or al_equal(__xar_k, sym("v-sha256su0")) or al_equal(__xar_k, sym("v-saddlp-s4")) else ((
        (
            (xca_reg_ok_p(a3) if al_truthy(xca_reg_ok_p(a2)) else None)
            if al_truthy(xca_reg_ok_p(a1))
            else None
        )
        if al_num_eq(al, 4)
        else None
    ) if al_equal(__xar_k, sym("fadd-d")) or al_equal(__xar_k, sym("fsub-d")) or al_equal(__xar_k, sym("fmul-d")) or al_equal(__xar_k, sym("fdiv-d")) or al_equal(__xar_k, sym("fadd-s")) or al_equal(__xar_k, sym("fsub-s")) or al_equal(__xar_k, sym("fmul-s")) or al_equal(__xar_k, sym("fdiv-s")) or al_equal(__xar_k, sym("v-sha1c")) or al_equal(__xar_k, sym("v-sha1p")) or al_equal(__xar_k, sym("v-sha1m")) or al_equal(__xar_k, sym("v-sha1su0")) or al_equal(__xar_k, sym("v-sha256h")) or al_equal(__xar_k, sym("v-sha256h2")) or al_equal(__xar_k, sym("v-sha256su1")) or al_equal(__xar_k, sym("v-sdot-s4")) or al_equal(__xar_k, sym("v-smull-h8")) or al_equal(__xar_k, sym("v-smull2-h8")) or al_equal(__xar_k, sym("v-smull-s4")) or al_equal(__xar_k, sym("v-smull2-s4")) or al_equal(__xar_k, sym("v-addp-s4")) or al_equal(__xar_k, sym("v-zip1-d")) else ((
        (
            (
                (xca_reg_ok_p(a4) if al_truthy(xca_reg_ok_p(a3)) else None)
                if al_truthy(xca_reg_ok_p(a2))
                else None
            )
            if al_truthy(xca_reg_ok_p(a1))
            else None
        )
        if al_num_eq(al, 5)
        else None
    ) if al_equal(__xar_k, sym("fmadd-d")) or al_equal(__xar_k, sym("fmsub-d")) or al_equal(__xar_k, sym("fmadd-s")) or al_equal(__xar_k, sym("fmsub-s")) else (al_or(
        (
            (
                (xca_reg_ok_p(a3) if al_truthy(xca_reg_ok_p(a2)) else None)
                if al_truthy(xca_reg_ok_p(a1))
                else None
            )
            if al_num_eq(al, 4)
            else None
        ),
        lambda: (
            (
                (
                    (xca_reg_ok_p(a4) if al_truthy(xca_reg_ok_p(a3)) else None)
                    if al_truthy(xca_reg_ok_p(a2))
                    else None
                )
                if al_truthy(xca_v_arr_p(op, a1))
                else None
            )
            if al_num_eq(al, 5)
            else None
        )
    ) if al_equal(__xar_k, sym("v-eor")) else ((
        (
            (
                (xca_reg_ok_p(a4) if al_truthy(xca_reg_ok_p(a3)) else None)
                if al_truthy(xca_reg_ok_p(a2))
                else None
            )
            if al_truthy(xca_v_arr_p(op, a1))
            else None
        )
        if al_num_eq(al, 5)
        else None
    ) if al_equal(__xar_k, sym("v-add")) or al_equal(__xar_k, sym("v-sub")) or al_equal(__xar_k, sym("v-mul")) or al_equal(__xar_k, sym("v-mla")) or al_equal(__xar_k, sym("v-smin")) or al_equal(__xar_k, sym("v-smax")) or al_equal(__xar_k, sym("v-cmeq")) or al_equal(__xar_k, sym("v-cmgt")) or al_equal(__xar_k, sym("v-orr")) or al_equal(__xar_k, sym("v-and")) or al_equal(__xar_k, sym("v-bsl")) or al_equal(__xar_k, sym("v-fadd")) or al_equal(__xar_k, sym("v-fsub")) or al_equal(__xar_k, sym("v-fmul")) or al_equal(__xar_k, sym("v-fdiv")) or al_equal(__xar_k, sym("v-fmla")) or al_equal(__xar_k, sym("v-fmls")) or al_equal(__xar_k, sym("v-fcmeq")) or al_equal(__xar_k, sym("v-fcmgt")) else ((
        (
            (xca_reg_ok_p(a3) if al_truthy(xca_reg_ok_p(a2)) else None)
            if al_truthy(xca_v_arr_p(op, a1))
            else None
        )
        if al_num_eq(al, 4)
        else None
    ) if al_equal(__xar_k, sym("v-addv")) or al_equal(__xar_k, sym("v-sminv")) or al_equal(__xar_k, sym("v-smaxv")) or al_equal(__xar_k, sym("v-dup-gpr")) or al_equal(__xar_k, sym("v-fsqrt")) else ((
        (
            (
                (xca_imm_ok_p(a4, 1, xca_v_ebits(a1)) if al_truthy(xca_reg_ok_p(a3)) else None)
                if al_truthy(xca_reg_ok_p(a2))
                else None
            )
            if al_truthy(xca_v_arr_p(op, a1))
            else None
        )
        if al_num_eq(al, 5)
        else None
    ) if al_equal(__xar_k, sym("v-ushr")) or al_equal(__xar_k, sym("v-usra")) else ((
        (
            (
                (xca_v_lane_p(xca_v_ebits(a1), a4) if al_truthy(xca_reg_ok_p(a3)) else None)
                if al_truthy(xca_reg_ok_p(a2))
                else None
            )
            if al_truthy(xca_v_arr_p(op, a1))
            else None
        )
        if al_num_eq(al, 5)
        else None
    ) if al_equal(__xar_k, sym("v-dup-elt")) else ((
        lambda eb:
            (
                (
                    (xca_v_lane_p(eb, a3) if al_truthy(xca_reg_ok_p(a2)) else None)
                    if al_truthy(xca_reg_ok_p(a1))
                    else None
                )
                if al_num_eq(al, 4)
                else None
            )
    )((lambda __xar_k_2: (8 if al_equal(__xar_k_2, sym("v-umov-b")) or al_equal(__xar_k_2, sym("v-smov-b")) else (16 if al_equal(__xar_k_2, sym("v-umov-h")) or al_equal(__xar_k_2, sym("v-smov-h")) else (32 if al_equal(__xar_k_2, sym("v-dup-s")) or al_equal(__xar_k_2, sym("v-umov-s")) or al_equal(__xar_k_2, sym("v-smov-s")) else 64))))(op)) if al_equal(__xar_k, sym("v-dup-s")) or al_equal(__xar_k, sym("v-dup-d")) or al_equal(__xar_k, sym("v-umov-b")) or al_equal(__xar_k, sym("v-umov-h")) or al_equal(__xar_k, sym("v-umov-s")) or al_equal(__xar_k, sym("v-umov-d")) or al_equal(__xar_k, sym("v-smov-b")) or al_equal(__xar_k, sym("v-smov-h")) or al_equal(__xar_k, sym("v-smov-s")) else None)))))))))))(op)
    if al_truthy(ok):
        return None
    else:
        return ("invalid AArch64 FP/SIMD operand in " + str(op) + " (fail closed)")

# Source register keys read by an FP/SIMD instruction (destination included when it accumulates or `v-fcvtn2-h`
# inserts into it). v-eor has 5-operand (arr vd vn vm) and 4-operand 16B forms; either reads exactly vn and vm.
def xca_simd_srcs(ins: list[Any]) -> list[Any]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-eor")):
        if al_num_eq(xav_list_len(ins), 4):
            return [xca_v(nth(2, ins)), xca_v(nth(3, ins))]
        else:
            return [xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")):
        return [xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    elif al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-bsl")):
        return [xca_v(nth(2, ins)), xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    elif al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        return [xca_v(nth(3, ins))]
    elif al_equal(__xar_case_k, sym("v-usra")):
        return [xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    elif al_equal(__xar_case_k, sym("v-dup-gpr")):
        return [nth(3, ins)]
    elif al_equal(__xar_case_k, sym("v-sha1c")) or al_equal(__xar_case_k, sym("v-sha1p")) or al_equal(__xar_case_k, sym("v-sha1m")) or al_equal(__xar_case_k, sym("v-sha1su0")) or al_equal(__xar_case_k, sym("v-sha256h")) or al_equal(__xar_case_k, sym("v-sha256h2")) or al_equal(__xar_case_k, sym("v-sha256su1")) or al_equal(__xar_case_k, sym("v-sdot-s4")):
        return [xca_v(nth(1, ins)), xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    elif al_equal(__xar_case_k, sym("v-sha1su1")) or al_equal(__xar_case_k, sym("v-sha256su0")) or al_equal(__xar_case_k, sym("v-fcvtn2-h")):
        return [xca_v(nth(1, ins)), xca_v(nth(2, ins))]
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("v-smull-h8")) or al_equal(__xar_case_k, sym("v-smull2-h8")) or al_equal(__xar_case_k, sym("v-smull-s4")) or al_equal(__xar_case_k, sym("v-smull2-s4")) or al_equal(__xar_case_k, sym("v-addp-s4")) or al_equal(__xar_case_k, sym("v-zip1-d")):
        return [xca_v(nth(2, ins)), xca_v(nth(3, ins))]
    elif al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")):
        return [xca_v(nth(2, ins)), xca_v(nth(3, ins)), xca_v(nth(4, ins))]
    elif al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")):
        return [xca_v(nth(1, ins)), xca_v(nth(2, ins))]
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return [nth(2, ins)]
    elif al_equal(__xar_case_k, sym("v-movi0")):
        return None
    else:
        return [xca_v(nth(2, ins))]

# Destination key of an FP/SIMD instruction (GPR for fmov-xd/fmov-xs/fcvtzs-xd/umov/smov), or -1 for fcmp.
def xca_simd_dst(ins: list[Any]) -> int:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("v-eor")):
        return xca_v(nth((1 if al_num_eq(xav_list_len(ins), 4) else 2), ins))
    elif al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcmp-s")):
        return -1
    elif al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")) or al_equal(__xar_case_k, sym("v-umov-b")) or al_equal(__xar_case_k, sym("v-umov-h")) or al_equal(__xar_case_k, sym("v-umov-s")) or al_equal(__xar_case_k, sym("v-umov-d")) or al_equal(__xar_case_k, sym("v-smov-b")) or al_equal(__xar_case_k, sym("v-smov-h")) or al_equal(__xar_case_k, sym("v-smov-s")):
        return nth(1, ins)
    elif al_equal(__xar_case_k, sym("v-add")) or al_equal(__xar_case_k, sym("v-sub")) or al_equal(__xar_case_k, sym("v-mul")) or al_equal(__xar_case_k, sym("v-mla")) or al_equal(__xar_case_k, sym("v-smin")) or al_equal(__xar_case_k, sym("v-smax")) or al_equal(__xar_case_k, sym("v-cmeq")) or al_equal(__xar_case_k, sym("v-cmgt")) or al_equal(__xar_case_k, sym("v-orr")) or al_equal(__xar_case_k, sym("v-and")) or al_equal(__xar_case_k, sym("v-bsl")) or al_equal(__xar_case_k, sym("v-fadd")) or al_equal(__xar_case_k, sym("v-fsub")) or al_equal(__xar_case_k, sym("v-fmul")) or al_equal(__xar_case_k, sym("v-fmla")) or al_equal(__xar_case_k, sym("v-fmls")) or al_equal(__xar_case_k, sym("v-fcmeq")) or al_equal(__xar_case_k, sym("v-fcmgt")) or al_equal(__xar_case_k, sym("v-ushr")) or al_equal(__xar_case_k, sym("v-usra")) or al_equal(__xar_case_k, sym("v-addv")) or al_equal(__xar_case_k, sym("v-sminv")) or al_equal(__xar_case_k, sym("v-smaxv")) or al_equal(__xar_case_k, sym("v-dup-gpr")) or al_equal(__xar_case_k, sym("v-dup-elt")) or al_equal(__xar_case_k, sym("v-fdiv")) or al_equal(__xar_case_k, sym("v-fsqrt")):
        return xca_v(nth(2, ins))
    else:
        return xca_v(nth(1, ins))

# FP/SIMD transfer: integer SIMD and register moves are data flow (xzr reads as zero for fmov from a GPR);
# floating-point arithmetic, compares and conversions on secrets are sinks; fcmp writes the flags.
def xca_step_simd(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    serr = xca_simd_op_err(op, ins)
    if (not (serr is None)):
        return (xct_viol(c, (xcb_where(c, idx) + ": " + serr)), st, 3, None)
    else:
        avs = xav_list_fold(
            (lambda acc, k: cons((xca_rz(st, k) if (k < 32) else xcb_reg(st, k)), acc)),
            None,
            xca_simd_srcs(ins)
        )
        r0 = (xct_const(0) if (avs is None) else xct_data(avs))
        r = ((r0 if (avs is None) else head(avs)) if (al_eq(op, sym("v-mov")) or
            al_eq(op, sym("fmov-dd")) or
            al_eq(op, sym("fmov-dx")) or
            al_eq(op, sym("fmov-xd"))) else (xct_zext(r0, 32) if (al_eq(op, sym("fmov-xs")) or
            al_eq(op, sym("v-umov-b")) or
            al_eq(op, sym("v-umov-h")) or
            al_eq(op, sym("v-umov-s"))) else r0))
        c1 = (
            xct_viol(c, (xcb_where(c, idx) + ": secret operand to floating-point MIR opcode " + str(op)))
            if (al_truthy(xca_float_op_p(op)) and al_truthy(xct_s(r0)))
            else c
        )
        d = xca_simd_dst(ins)
        if (d < 0):
            return (c1, xcb_set_flags(st, xct_s(r0), None), 0, None)
        else:
            return (c1, xca_wz(st, d, r, xcb_fresh(idx)), 0, None)

# Argument registers of the AArch64 runtime helper ABI (x0..x7).
def xca_arg_avs(st) -> list[Any]:
    return [
        xcb_reg(st, 0),
        xcb_reg(st, 1),
        xcb_reg(st, 2),
        xcb_reg(st, 3),
        xcb_reg(st, 4),
        xcb_reg(st, 5),
        xcb_reg(st, 6),
        xcb_reg(st, 7)
    ]

# State after a runtime helper call: x0..x17, x30 and every vector register become fail-closed top.
def xca_clobber(st, k: int):
    if (k >= 64):
        return st
    elif ((k <= 17) or al_num_eq(k, 30) or (k >= 32)):
        return xca_clobber(xcb_set(st, k, xct_top()), al_wrap((k + 1)))
    else:
        return xca_clobber(st, al_wrap((k + 1)))

# Audited runtime helper call: (values c st-after-or-nil). Unaudited helpers fail closed (no blind whitelist).
def xca_rt_call(c: XaiCfgMap, st, name: str, idx: int):
    where = xcb_where(c, idx)
    base_args = xca_arg_avs(st)
    site = (c.get("fn") + "@" + str(idx))
    c1, args = (
    lambda nex:
        (xcb_rt_load_extra(c, st, 0, nex, where, base_args) if (nex > 0) else (c, base_args))
)(xcb_rt_extra_arg_n(name, "a64"))
    c2, r, handled = xct_rt_apply(c1, name, args, site, where)
    if (not al_truthy(handled)):
        return (xct_viol(c2, (where + ": call to unaudited runtime helper " + name + " (fail closed)")), None)
    elif (r is None):
        return (c2, None)
    else:
        c3, st3 = xcb_rt_unk_write(c2, xca_clobber(st, 0), name, args, where)
        c4, st4, r4 = xcb_rt_consume(c3, st3, name, args, r, site, where)
        return (c4, xcb_drop_sv(
            xcb_kill_below_sp(
                xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(st4, 0, r4), 30, xct_pub()), True, None)),
                xca_sp(st4)
            )
        ))

# bl: module function (callee entry sp = caller sp, x30 = public return address), audited helper, or fail closed.
def xca_step_call(c: XaiCfgMap, st, ins, idx: int):
    tgt = nth(1, ins)
    sp = xca_sp(st)
    if (sp is None):
        return (xct_viol(c, (xcb_where(c, idx) + ": call with untracked stack pointer")), st, 3, None)
    elif (sp > 0):
        return (xct_viol(c, (xcb_where(c, idx) + ": call with stack pointer above entry frame (fail closed)")), st, 3, None)
    elif (stringp(tgt) and (tgt in c.get("mfns"))):
        c2, st2 = xcb_user_call(c, xcb_set(st, 30, xct_pub()), tgt, sp, None, idx)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, xcb_set(st2, 30, xct_pub()), 0, None)
    elif (stringp(tgt) and al_truthy(xcb_rt_target_p(c, tgt))):
        c2, st2 = xca_rt_call(c, st, tgt, idx)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, st2, 0, None)
    elif (stringp(tgt) and
        al_truthy(c.get("rt-mode")) and
        (al_equal(tgt, "getenv") or al_equal(tgt, "getauxval"))):
        c2, st2 = xcb_rt_ext_call(c, st, tgt, idx, True)
        if (st2 is None):
            return (c2, st, 3, None)
        else:
            return (c2, st2, 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": call to unknown target " + str(tgt) + " (fail closed)")), st, 3, None)

# Tail transfer to an external label (b / conditional branch to xfn_N or rt_x): the callee's exit is this function's
# exit. Returning transfers require a public balanced stack pointer (sp == 0) and a public link register x30
# (matching ret); noreturn abort traps permit an active private frame (sp <= 0) while still rejecting an untracked,
# secret, or above-entry stack pointer.
def xca_tail(c: XaiCfgMap, st, tgt: str, idx: int):
    spv = xcb_reg(st, 31)
    sp = xct_so(spv)
    mfn_p = al_bool((tgt in c.get("mfns")))
    abort_p = xcb_rt_abort_tgt_p(c, tgt)
    if ((sp is None) or al_truthy(xct_s(spv))):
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
    elif ((not al_truthy(abort_p)) and al_truthy(xct_s(xca_rz(st, 30)))):
        return xct_viol(c, (xcb_where(c, idx) + ": tail transfer on secret link register x30"))
    elif al_truthy(mfn_p):
        c2, ex = xcb_user_call(c, st, tgt, sp, True, idx)
        return xcb_add_exit(c2, ex)
    elif al_truthy(xcb_rt_target_p(c, tgt)):
        c2, st2 = xca_rt_call(c, st, tgt, idx)
        return xcb_add_exit(c2, st2)
    else:
        return xct_viol(c, (xcb_where(c, idx) + ": jump to unknown target " + str(tgt) + " (fail closed)"))

# True when the instructions from i form a declassified result-selection tail: constant/register/stack moves, constant
# data loads, frame teardown, public TCB zero stores and a ret (following local jumps), with no data-dependent access (depth-bounded).
def xca_pure_tail_p(c: XaiCfgMap, i: int, n: int) -> bool:
    iv = c.get("iv")
    ins = (al_at(iv, i) if (i < al_len(iv)) else None)
    al = (-1 if (ins is None) else xav_list_len(ins))
    op = (head(ins) if (al >= 1) else None)
    if ((ins is None) or (al < 1) or (n > 32)):
        return None
    elif al_eq(op, sym("ret")):
        return al_bool(al_num_eq(al, 1))
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("nop")) or al_equal(__xar_k, sym("adr-ldr-x")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) else None))(op)):
        return xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif ((al_eq(op, sym("ldur-x")) or al_eq(op, sym("ldr-x"))) and
        al_num_eq(al, 4) and
        (al_equal(nth(2, ins), 29) or al_equal(nth(2, ins), 31))):
        return xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif (al_eq(op, sym("ldp-off")) and
        al_num_eq(al, 5) and
        (al_equal(nth(3, ins), 29) or al_equal(nth(3, ins), 31))):
        return xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif (al_eq(op, sym("str-x")) and
        al_num_eq(al, 4) and
        al_equal(nth(1, ins), 31) and
        al_equal(nth(2, ins), 28)):
        return xca_pure_tail_p(c, al_wrap((i + 1)), al_wrap((n + 1)))
    elif (al_eq(op, sym("b")) and al_num_eq(al, 2) and al_truthy(xcb_local_tgt_p(c, nth(1, ins)))):
        return xca_pure_tail_p(c, c.get("lmap").get(nth(1, ins)), al_wrap((n + 1)))
    else:
        return None

# Control result of a conditional branch given its decision (local edge or external tail/trap via xca-tail).
def xca_cond_out(c: XaiCfgMap, sts, idx: int, dec: int, tgt):
    local = xcb_local_tgt_p(c, tgt)
    st = head(sts)
    if al_num_eq(dec, 0):
        return (c, st, 0, None)
    elif (al_truthy(local) and al_num_eq(dec, 1)):
        return (c, tail(sts), 2, c.get("lmap").get(tgt))
    elif al_truthy(local):
        return (xcb_propagate(c, c.get("lmap").get(tgt), tail(sts)), st, 0, None)
    elif stringp(tgt):
        return (xca_tail(c, tail(sts), tgt, idx), st, (3 if al_num_eq(dec, 1) else 0), None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": branch to unknown label " + str(tgt))), st, 3, None)

# Decision of cbz/cbnz (zero test) or tbz/tbnz (bit test) on abstract value v: 1 taken, 0 not taken, -1 unknown.
def xca_test_decide(op, v, bit: int) -> int:
    z = ((1 if (al_truthy(xct_known_p(v)) and al_num_eq(xct_ko(v), 0)) else (0 if (not al_num_eq(xct_ko(v), 0)) else -1)) if (al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) else ((1 if al_num_eq(((xct_kz(v) >> (bit & 63)) & 1), 1) else (0 if al_num_eq(((xct_ko(v) >> (bit & 63)) & 1), 1) else -1)) if (bit < 16) else (1 if al_truthy(xct_hz(v)) else -1)))
    if (z < 0):
        return -1
    elif (al_eq(op, sym("cbz")) or al_eq(op, sym("tbz"))):
        return z
    else:
        return al_wrap((1 - z))

# Conditional branches (b.cond, cbz/cbnz, tbz/tbnz): decided conditions prune an edge; an undecided secret condition
# is a sink unless the function result is declassified and both successors are pure result-selection tails.
def xca_step_cond(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    al = xav_list_len(ins)
    bc = al_eq(op, sym("bcond"))
    tb = (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz")))
    ok = ((al_bool(al_num_eq(al, 3)) and (stringp(nth(1, ins)) and al_bool((not (nth(2, ins) is None))))) if al_truthy(bc) else ((
        (
            (al_bool((not (nth(3, ins) is None))) if al_truthy(xca_imm_ok_p(nth(2, ins), 0, 63)) else None)
            if al_truthy(xca_reg_ok_p(nth(1, ins)))
            else None
        )
        if al_num_eq(al, 4)
        else None
    ) if al_truthy(tb) else (
        (al_bool((not (nth(2, ins) is None))) if al_truthy(xca_reg_ok_p(nth(1, ins))) else None)
        if al_num_eq(al, 3)
        else None
    )))
    if (not al_truthy(ok)):
        return (xct_viol(
            c,
            (xcb_where(c, idx) + ": invalid AArch64 branch operand in " + str(op) + " (fail closed)")
        ), st, 3, None)
    else:
        fl = xcb_flags(st)
        v = (None if al_truthy(bc) else xca_rz(st, nth(1, ins)))
        dec = (
            xca_decide(nth(1, ins), al_at(fl, 1))
            if al_truthy(bc)
            else xca_test_decide(op, v, (nth(2, ins) if al_truthy(tb) else 0))
        )
        tgt = nth((3 if al_truthy(tb) else 2), ins)
        secret = (al_at(fl, 0) if al_truthy(bc) else xct_s(v))
        local = xcb_local_tgt_p(c, tgt)
        sel = (
            (
                (
                    xca_pure_tail_p(c, al_wrap((idx + 1)), 0)
                    if al_truthy(xca_pure_tail_p(c, c.get("lmap").get(tgt), 0))
                    else None
                )
                if al_truthy(xct_declass_p(c, c.get("fnname")))
                else None
            )
            if al_truthy(local)
            else None
        )
        c1 = (c if ((dec >= 0) or (not al_truthy(secret)) or al_truthy(sel)) else (xct_viol(
            c,
            (xcb_where(c, idx) + ": b." + str(nth(1, ins)) + " on secret NZCV flags (secret branch)")
        ) if al_truthy(bc) else xct_viol(
            c,
            (xcb_where(c, idx) + ": " + str(op) + " on secret register x" + str(nth(1, ins)) + " (secret branch)")
        )))
        sg = (
            (
                (al_bool(al_num_eq(nth(2, ins), 63)) and al_bool((not (xcb_vn(st, nth(1, ins)) is None))))
                if al_truthy(tb)
                else None
            )
            if (not al_truthy(secret))
            else None
        )
        sp = xca_sp(st)
        sts = (xcb_edge_states(st, sp, xca_cc(nth(1, ins)), fl) if al_truthy(bc) else (cons(xcb_sgn_refine(st, sp, xcb_vn(st, nth(1, ins))), st) if (al_truthy(sg) and al_eq(op, sym("tbnz"))) else (cons(st, xcb_sgn_refine(st, sp, xcb_vn(st, nth(1, ins)))) if al_truthy(sg) else cons(st, st))))
        return xca_cond_out(c1, sts, idx, dec, tgt)

# Unconditional and indirect transfers: b (local or tail), ret (balanced sp), br through a public register to every
# target of the function's jump-table manifest, blr and secret targets (fail closed), brk (trap stop).
def xca_step_jmp(c: XaiCfgMap, st, ins, idx: int):
    op = head(ins)
    al = xav_list_len(ins)
    if al_eq(op, sym("ret")):
        if (not al_num_eq(al, 1)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed AArch64 ret instruction (fail closed)")), st, 3, None)
        elif al_truthy(xct_s(xca_rz(st, 30))):
            return (xct_viol(c, (xcb_where(c, idx) + ": ret on secret link register x30")), st, 3, None)
        elif ((not (xca_sp(st) is None)) and al_num_eq(xca_sp(st), 0)):
            return (xcb_add_exit(c, st), st, 3, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": ret with unbalanced or untracked stack (fail closed)")), st, 3, None)
    elif al_eq(op, sym("b")):
        tgt = nth(1, ins)
        if (not (al_num_eq(al, 2) and (not (tgt is None)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed AArch64 b instruction (fail closed)")), st, 3, None)
        elif al_truthy(xcb_local_tgt_p(c, tgt)):
            return (c, st, 2, c.get("lmap").get(tgt))
        elif stringp(tgt):
            return (xca_tail(c, st, tgt, idx), st, 3, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": jump to unknown target " + str(tgt) + " (fail closed)")), st, 3, None)
    elif al_eq(op, sym("brk")):
        if (al_num_eq(al, 2) and al_truthy(xca_imm_ok_p(nth(1, ins), 0, 65535))):
            return (c, st, 3, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed AArch64 brk instruction (fail closed)")), st, 3, None)
    elif (al_eq(op, sym("br")) or al_eq(op, sym("blr"))):
        if (not (al_num_eq(al, 2) and al_truthy(xca_reg_ok_p(nth(1, ins))))):
            return (xct_viol(
                c,
                (xcb_where(c, idx) + ": invalid AArch64 target register in " + str(op) + " (fail closed)")
            ), st, 3, None)
        elif al_truthy(xct_s(xca_rz(st, nth(1, ins)))):
            return (xct_viol(c, (xcb_where(c, idx) + ": indirect " + str(op) + " on secret target register")), st, 3, None)
        elif al_eq(op, sym("blr")):
            return (xct_viol(c, (xcb_where(c, idx) + ": indirect blr (unaudited control transfer, fail closed)")), st, 3, None)
        else:
            tlbl = xcb_jtt_of(st, nth(1, ins))
            js = (
                None
                if ((tlbl is None) or al_truthy(c.get("unkwr")) or (("g:" + tlbl) in c.get("store")))
                else xcb_jtbl_idxs_for(c, tlbl)
            )
            if (al_eq(js, sym("bad")) or (js is None)):
                return (xct_viol(c, (xcb_where(c, idx) + ": indirect br without audited jump table (fail closed)")), st, 3, None)
            else:
                return (xav_list_fold((lambda acc, j: xcb_propagate(acc, j, st)), c, js), st, 3, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed branch")), st, 3, None)

# Dispatch one AArch64 MIR instruction: (values c st ctl tgt) as in xcb-step. Unmodeled opcodes fail closed, and so
# does any write that changes x28: the runtime reaches its thread control block through x28 (compiled code never
# writes it), so a helper called after a rewrite would read and write thread state the model never sees.
def xca_step(c: XaiCfgMap, st, ins, idx: int):
    c2, st2, ctl, tgt = xca_step_op(c, st, ins, idx)
    if ((st2 is None) or al_truthy(xct_same_p(xcb_reg(st, 28), xcb_reg(st2, 28)))):
        return (c2, st2, ctl, tgt)
    else:
        return (xct_viol(c2, (xcb_where(c, idx) + ": write to the TCB register x28 (fail closed)")), st2, ctl, tgt)

# Per-opcode dispatch of xca-step.
def xca_step_op(c: XaiCfgMap, st, ins, idx: int):
    op = (head(ins) if (xav_list_len(ins) >= 1) else None)
    if (not symbolp(op)):
        return (xct_viol(c, (xcb_where(c, idx) + ": malformed AArch64 MIR instruction")), st, 3, None)
    elif al_eq(op, sym("align32")):
        if (al_num_eq(idx, 0) and al_num_eq(xav_list_len(ins), 1)):
            return (c, st, 0, None)
        else:
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid AArch64 align32 placement or arity (fail closed)")), st, 3, None)
    elif al_truthy(xca_nop_p(op)):
        return (c, st, 0, None)
    elif al_truthy(xca_alu_op_p(op)):
        return xca_step_alu(c, st, ins, idx)
    elif al_truthy(xca_addi_op_p(op)):
        return xca_step_addi(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("eor-bm")) or al_equal(__xar_k, sym("and-bm0")) or al_equal(__xar_k, sym("orr-bm0")) or al_equal(__xar_k, sym("eor-bm0")) else None))(op)):
        return xca_step_bm(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("movk")) else None))(op)):
        return xca_step_movw(c, st, ins, idx)
    elif al_eq(op, sym("mov-rr")):
        return xca_step_mov(c, st, ins, idx)
    elif (al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))):
        return xca_step_bfm(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ror-i32")) or al_equal(__xar_k, sym("ror-i64")) or al_equal(__xar_k, sym("clz")) or al_equal(__xar_k, sym("rbit")) or al_equal(__xar_k, sym("rev")) or al_equal(__xar_k, sym("rev32")) else None))(op)):
        return xca_step_bits(c, st, ins, idx)
    elif al_truthy(xca_mul_op_p(op)):
        return xca_step_mul(c, st, ins, idx)
    elif al_truthy(xca_cmp_op_p(op)):
        return xca_step_cmp(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("csel")) or al_equal(__xar_k, sym("csinc")) or al_equal(__xar_k, sym("csinv")) or al_equal(__xar_k, sym("csneg")) or al_equal(__xar_k, sym("cset")) else None))(op)):
        return xca_step_csel(c, st, ins, idx)
    elif al_truthy(xca_mem_op_p(op)):
        return xca_step_mem(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("ldp-q-off")) else None))(op)):
        return xca_step_pair(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) or al_equal(__xar_k, sym("adr-str-x")) else None))(op)):
        return xca_step_adr(c, st, ins, idx)
    elif al_eq(op, sym("bl")):
        return xca_step_call(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else None))(op)):
        return xca_step_cond(c, st, ins, idx)
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("brk")) else None))(op)):
        return xca_step_jmp(c, st, ins, idx)
    elif al_truthy(xca_simd_op_p(op)):
        return xca_step_simd(c, st, ins, idx)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled AArch64 MIR opcode " + str(op) + " (fail closed)")), st, 3, None)

# Barriers, hints, entry alignment and labels: no data or control effect on the taint state.
def xca_nop_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")):
        return True
    else:
        return None

# Register ALU mnemonics handled by xca-step-alu.
def xca_alu_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
        return True
    else:
        return None

# Immediate add/sub mnemonics handled by xca-step-addi.
def xca_addi_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("subs-i12")):
        return True
    else:
        return None

# Multiply/divide/variable-shift/CRC mnemonics handled by xca-step-mul.
def xca_mul_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("crc32cb")) or al_equal(__xar_case_k, sym("crc32ch")) or al_equal(__xar_case_k, sym("crc32cw")) or al_equal(__xar_case_k, sym("crc32cx")):
        return True
    else:
        return None

# Compare/test mnemonics handled by xca-step-cmp.
def xca_cmp_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("ccmp-i")):
        return True
    else:
        return None

# Single-register load/store mnemonics handled by xca-step-mem (exclusive and LSE atomics are not modeled).
def xca_mem_op_p(op) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("stlr-b")):
        return True
    else:
        return None

# FP/SIMD mnemonics handled by xca-step-simd.
def xca_simd_op_p(op) -> bool:
    return al_or(
        xca_float_op_p(op),
        lambda: (lambda __xar_k: (True if al_equal(__xar_k, sym("fmov-dd")) or al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("fmov-xd")) or al_equal(__xar_k, sym("fmov-ss")) or al_equal(__xar_k, sym("fmov-sx")) or al_equal(__xar_k, sym("fmov-xs")) or al_equal(__xar_k, sym("cnt-8b")) or al_equal(__xar_k, sym("addv-8b")) or al_equal(__xar_k, sym("v-add")) or al_equal(__xar_k, sym("v-sub")) or al_equal(__xar_k, sym("v-mul")) or al_equal(__xar_k, sym("v-mla")) or al_equal(__xar_k, sym("v-smin")) or al_equal(__xar_k, sym("v-smax")) or al_equal(__xar_k, sym("v-cmeq")) or al_equal(__xar_k, sym("v-cmgt")) or al_equal(__xar_k, sym("v-orr")) or al_equal(__xar_k, sym("v-and")) or al_equal(__xar_k, sym("v-eor")) or al_equal(__xar_k, sym("v-bsl")) or al_equal(__xar_k, sym("v-mov")) or al_equal(__xar_k, sym("v-sxtl")) or al_equal(__xar_k, sym("v-ushr")) or al_equal(__xar_k, sym("v-usra")) or al_equal(__xar_k, sym("v-addv")) or al_equal(__xar_k, sym("v-sminv")) or al_equal(__xar_k, sym("v-smaxv")) or al_equal(__xar_k, sym("v-addp-d")) or al_equal(__xar_k, sym("v-dup-gpr")) or al_equal(__xar_k, sym("v-dup-elt")) or al_equal(__xar_k, sym("v-dup-s")) or al_equal(__xar_k, sym("v-dup-d")) or al_equal(__xar_k, sym("v-movi0")) or al_equal(__xar_k, sym("v-umov-b")) or al_equal(__xar_k, sym("v-umov-h")) or al_equal(__xar_k, sym("v-umov-s")) or al_equal(__xar_k, sym("v-umov-d")) or al_equal(__xar_k, sym("v-smov-b")) or al_equal(__xar_k, sym("v-smov-h")) or al_equal(__xar_k, sym("v-smov-s")) or al_equal(__xar_k, sym("v-rev32")) or al_equal(__xar_k, sym("v-sha1c")) or al_equal(__xar_k, sym("v-sha1p")) or al_equal(__xar_k, sym("v-sha1m")) or al_equal(__xar_k, sym("v-sha1su0")) or al_equal(__xar_k, sym("v-sha1h")) or al_equal(__xar_k, sym("v-sha1su1")) or al_equal(__xar_k, sym("v-sha256h")) or al_equal(__xar_k, sym("v-sha256h2")) or al_equal(__xar_k, sym("v-sha256su0")) or al_equal(__xar_k, sym("v-sha256su1")) or al_equal(__xar_k, sym("v-sdot-s4")) or al_equal(__xar_k, sym("v-smull-h8")) or al_equal(__xar_k, sym("v-smull2-h8")) or al_equal(__xar_k, sym("v-smull-s4")) or al_equal(__xar_k, sym("v-smull2-s4")) or al_equal(__xar_k, sym("v-addp-s4")) or al_equal(__xar_k, sym("v-saddlp-s4")) or al_equal(__xar_k, sym("v-zip1-d")) else None))(op)
    )

# Entry register file: integer arguments in x0..x7 and FP arguments in v0..v7 (keys 32..39) according to AIR-L
# parameter types (positional GPRs when ps is nil); x28 is TC, x27 is pinned heap, sp at offset 0, caller-owned
# NZCV flags start secret/undefined, "tcself" ([x28, #0] holds the TCB address) and an empty "sbfree" set.
def xca_entry_state(avs: list[Any], ps):
    regs = xca_entry_pub_loop(0, {})
    regs2 = xcb_bind_typed_args(regs, [0, 1, 2, 3, 4, 5, 6, 7], [32, 33, 34, 35, 36, 37, 38, 39], ps, avs)
    return [
        map_put(map_put(map_put(map_put(map_put(regs2, 27, xct_hp_entry_av()), 28, xca_tc_av()), 31, xct_mk(None, 0, 0, None, None, None, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        [True, None, None],
        {},
        {}
    ]

# Public values for register keys k..63.
def xca_entry_pub_loop(k: int, m: XctAmap) -> XctAmap:
    if (k >= 64):
        return m
    else:
        return xca_entry_pub_loop(al_wrap((k + 1)), map_put(m, k, xct_pub()))

