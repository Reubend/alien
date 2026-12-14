# [Alien pure view (python) | 88 fns, 0 structs | 0 effectful]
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

# Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp.
def xa_be_a64_leaf_gmask(cs_p):
    return (262143 | (267911168 if al_truthy(cs_p) else 0))

# Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden).
def xa_be_a64_leaf_fmask():
    return 4294902015

# NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code.
def xa_be_a64_leaf_cc4(cc):
    m = xa_be_a64_leaf_cc_mask(cc)
    if (m < 0):
        return -1
    else:
        return (m >> 20)

# True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP).
def xa_be_a64_leaf_gread_p(r, g, zr_p):
    return al_or(
        (al_equal(r, 31) if al_truthy(zr_p) else None),
        lambda: (
            numberp(r) and
            (
                al_bool((r >= 0)) and
                (al_bool((r <= 30)) and al_bool((not al_num_eq((g & al_wrap((1 << (r & 63)))), 0))))
            )
        )
    )

# True when every GPR read of ins at positions ps is defined.
def xa_be_a64_leaf_greads_p(ins, ps, g, zr_p):
    return (
        True
        if (ps is None)
        else (
            xa_be_a64_leaf_greads_p(ins, tail(ps), g, zr_p)
            if al_truthy(xa_be_a64_leaf_gread_p(nth(head(ps), ins), g, zr_p))
            else None
        )
    )

# True when every FPR read of ins at positions ps is an allowed, defined register.
def xa_be_a64_leaf_freads_ok_p(ins, ps, f):
    return (
        True
        if (ps is None)
        else (
            lambda r:
                (
                    (
                        (
                            (
                                (
                                    xa_be_a64_leaf_freads_ok_p(ins, tail(ps), f)
                                    if (not al_num_eq((xa_be_a64_leaf_fmask() & al_wrap((1 << (r & 63)))), 0))
                                    else None
                                )
                                if (not al_num_eq((f & al_wrap((1 << (r & 63)))), 0))
                                else None
                            )
                            if (r <= 31)
                            else None
                        )
                        if (r >= 0)
                        else None
                    )
                    if numberp(r)
                    else None
                )
        )(nth(head(ps), ins))
    )

# One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
# reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
# 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
def xa_be_a64_leaf_xfer(ins, s, arity, gr, fr, zr_p, wk, cc_pos, flags_def, amask):
    g = s[0]
    f = s[1]
    n = s[2]
    cc = (xa_be_a64_leaf_cc4(nth(cc_pos, ins)) if al_truthy(cc_pos) else 0)
    d1 = nth(1, ins)
    d2 = nth(2, ins)
    gok = xa_be_a64_leaf_gw_ok_p(d1, amask)
    if (al_num_eq(xa_list_len(ins), arity) and
        (cc >= 0) and
        al_num_eq((cc & n), cc) and
        al_truthy(xa_be_a64_leaf_greads_p(ins, gr, g, zr_p)) and
        al_truthy(xa_be_a64_leaf_freads_ok_p(ins, fr, f)) and
        al_truthy((True if (wk is None) else (gok if al_eq(wk, sym("g")) else ((
            numberp(d1) and
            (
                al_bool((d1 >= 0)) and
                (
                    al_bool((d1 <= 31)) and
                    al_bool((not al_num_eq((xa_be_a64_leaf_fmask() & al_wrap((1 << (d1 & 63)))), 0)))
                )
            )
        ) if al_eq(wk, sym("f")) else (
            (al_bool((not al_equal(d1, d2))) if al_truthy(xa_be_a64_leaf_gw_ok_p(d2, amask)) else None)
            if al_truthy(gok)
            else None
        )))))):
        return [
            ((g | al_wrap((1 << (d1 & 63)))) if al_eq(wk, sym("g")) else (((g | al_wrap((1 << (d1 & 63)))) | al_wrap((1 << (d2 & 63)))) if al_eq(wk, sym("gg")) else g)),
            ((f | al_wrap((1 << (d1 & 63)))) if al_eq(wk, sym("f")) else f),
            (n | flags_def)
        ]
    else:
        return sym("fail")

# True when r is an allowed GPR destination under amask.
def xa_be_a64_leaf_gw_ok_p(r, amask):
    return (
        numberp(r) and
        (
            al_bool((r >= 0)) and
            (al_bool((r <= 30)) and al_bool((not al_num_eq((amask & al_wrap((1 << (r & 63)))), 0))))
        )
    )

# True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr).
def xa_be_a64_leaf_base_ok_p(r, s, amask):
    return (xa_be_a64_leaf_gread_p(r, s[0], None) if al_truthy(xa_be_a64_leaf_gw_ok_p(r, amask)) else None)

# Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
# sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
# loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
def xa_be_a64_leaf_u_mins(ins, s, amask, mo):
    mem_p = (mo[0] if vecp(mo) else mo)
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("lbl")):
        return s
    elif al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("ret")):
        return xa_be_a64_leaf_xfer(ins, s, 1, None, None, None, None, None, 0, amask)
    elif al_equal(__xar_case_k, sym("b")):
        return xa_be_a64_leaf_xfer(ins, s, 2, None, None, None, None, None, 0, amask)
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")):
        return xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, None, 1, 0, amask)
    elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
        return xa_be_a64_leaf_xfer(ins, s, 3, [1], None, None, None, None, 0, amask)
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, None, None, None, 0, amask)
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")):
        return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("movk")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")):
        return xa_be_a64_leaf_xfer(ins, s, 3, [2], None, None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [2], None, None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [2], None, None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm0")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [2], None, True, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [2, 3], None, True, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")):
        return xa_be_a64_leaf_xfer(ins, s, (5 if al_truthy(xa_be_leaf_div_tag_p(nth(4, ins))) else 4), [2, 3], None, True, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [2, 3, 4], None, True, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [2, 3], None, True, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [2, 3], None, True, sym("g"), None, 15, amask)
    elif al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [2], None, None, sym("g"), None, 15, amask)
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")):
        return xa_be_a64_leaf_xfer(ins, s, 3, [1], None, None, None, None, 15, amask)
    elif al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, None, None, None, 15, amask)
    elif al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("tst-r")):
        return xa_be_a64_leaf_xfer(ins, s, 3, [1, 2], None, True, None, None, 15, amask)
    elif al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return xa_be_a64_leaf_xfer(ins, s, 4, [1, 2], None, True, None, None, 15, amask)
    elif al_equal(__xar_case_k, sym("ccmp-i")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [1], None, True, None, 4, 15, amask)
    elif al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")):
        return xa_be_a64_leaf_xfer(ins, s, 5, [2, 3], None, True, sym("g"), 4, 0, amask)
    elif al_equal(__xar_case_k, sym("cset")):
        return xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, sym("g"), 2, 0, amask)
    elif al_equal(__xar_case_k, sym("adr-ldr-x")):
        if al_equal(nth(2, ins), "rt_val_t"):
            return xa_be_a64_leaf_xfer(ins, s, 3, None, None, None, sym("g"), None, 0, amask)
        else:
            return sym("fail")
    elif al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")):
        return xa_be_a64_leaf_xfer(ins, s, 4, None, [2, 3], None, sym("f"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")):
        return xa_be_a64_leaf_xfer(ins, s, 3, None, [2], None, sym("f"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")):
        return xa_be_a64_leaf_xfer(ins, s, 5, None, [2, 3, 4], None, sym("f"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
        return xa_be_a64_leaf_xfer(ins, s, 3, [2], None, True, sym("f"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("fmov-xd")):
        return xa_be_a64_leaf_xfer(ins, s, 3, None, [2], None, sym("g"), None, 0, amask)
    elif al_equal(__xar_case_k, sym("fcmp-d")):
        return xa_be_a64_leaf_xfer(ins, s, 3, None, [1, 2], None, None, None, 15, amask)
    elif al_equal(__xar_case_k, sym("fcsel-d")):
        return xa_be_a64_leaf_xfer(ins, s, 5, None, [2, 3], None, sym("f"), 4, 0, amask)
    else:
        fpx = xa_be_a64_leaf_fp_xfer(ins, s, amask, mo)
        if (not al_eq(fpx, sym("none"))):
            return fpx
        elif al_truthy(mem_p):
            return xa_be_a64_leaf_u_mem(ins, s, amask)
        else:
            return sym("fail")

# Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
# `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
def xa_be_a64_leaf_fp_xfer(ins, s, amask, mo):
    op = head(ins)
    if (not (vecp(mo) and
        al_num_eq(xa_list_len(ins), 4) and
        al_equal(nth(2, ins), 29) and
        numberp(nth(3, ins)))):
        return sym("none")
    else:
        off = nth(3, ins)
        if (off < 0):
            if (al_num_eq((off & 7), 0) and (off >= mo[1]) and (al_wrap((off + 8)) <= mo[2])):
                __xar_case_k = op
                if al_equal(__xar_case_k, sym("ldur-x")):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                elif al_equal(__xar_case_k, sym("stur-x")):
                    return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, True, None, None, 0, amask)
                elif al_equal(__xar_case_k, sym("ldur-d")):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
                elif al_equal(__xar_case_k, sym("stur-d")):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, [1], None, None, None, 0, amask)
                else:
                    return sym("fail")
            else:
                return sym("fail")
        elif ((off >= 16) and (al_len(mo) > 3) and pairp(mo[3])):
            e = xa_be_leaf_stk_entry(mo[3], off)
            if ((e is None) or
                al_eq(nth(3, e), sym("dead")) or
                (not al_truthy(xa_be_a64_leaf_scaled_ok_p(off, nth(2, e))))):
                return sym("fail")
            else:
                tg = nth(1, e)
                h = nth(3, e)
                if al_equal(tg, "raw-f64"):
                    if (pairp(h) and al_eq(head(h), sym("mem"))):
                        if (al_eq(op, sym("ldr-x")) and al_equal(nth(1, ins), 16)):
                            return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                        else:
                            return sym("fail")
                    elif al_eq(op, sym("ldr-d")):
                        return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
                    else:
                        return sym("fail")
                elif (al_equal(tg, "raw-i32") and al_eq(op, sym("ldrsw-x"))):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                elif (al_equal(tg, "raw-u32") and al_eq(op, sym("ldr-w"))):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                elif (al_equal(tg, "raw-bool") and al_eq(op, sym("ldr-b"))):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                elif (al_truthy(member(tg, ["raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-ptr56"])) and
                    al_eq(op, sym("ldr-x"))):
                    return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
                else:
                    return sym("fail")
        else:
            return sym("fail")

# Byte width of a scaled / unscaled load or store opcode, or 0.
def xa_be_a64_leaf_ldst_size(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("str-rd")):
        return 8
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("str-rs")):
        return 4
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")):
        return 2
    elif al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")):
        return 1
    else:
        return 0

# Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
# and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
def xa_be_a64_leaf_u_mem(ins, s, amask):
    op = head(ins)
    sz = xa_be_a64_leaf_ldst_size(op)
    off = nth(3, ins)
    if al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x")
        ]
    )):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_scaled_ok_p(off, sz))):
            return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x")
        ]
    )):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_simm9_p(off))):
            return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("g"), None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-x"), sym("str-w"), sym("str-h"), sym("str-b")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_scaled_ok_p(off, sz))):
            return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, True, None, None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("stur-x"), sym("stur-w"), sym("stur-h"), sym("stur-b")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_simm9_p(off))):
            return xa_be_a64_leaf_xfer(ins, s, 4, [1], None, True, None, None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldr-d"), sym("ldr-s"), sym("ldur-d"), sym("ldur-s")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy((
                xa_be_a64_leaf_scaled_ok_p(off, sz)
                if al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldr-d"), sym("ldr-s")]))
                else xa_be_a64_leaf_simm9_p(off)
            ))):
            return xa_be_a64_leaf_xfer(ins, s, 4, None, None, None, sym("f"), None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-d"), sym("str-s"), sym("stur-d"), sym("stur-s")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy((
                xa_be_a64_leaf_scaled_ok_p(off, sz)
                if al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-d"), sym("str-s")]))
                else xa_be_a64_leaf_simm9_p(off)
            ))):
            return xa_be_a64_leaf_xfer(ins, s, 4, None, [1], None, None, None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    )):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_x64_leaf_in_p(nth(4, ins), [0, 1]))):
            return xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("g"), None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-rx"), sym("str-rw"), sym("str-rh"), sym("str-rb")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_x64_leaf_in_p(nth(4, ins), [0, 1]))):
            return xa_be_a64_leaf_xfer(ins, s, 5, [1], None, True, None, None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldr-rd"), sym("ldr-rs")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_x64_leaf_in_p(nth(4, ins), [0, 1]))):
            return xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("f"), None, 0, amask)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("str-rd"), sym("str-rs")])):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(2, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_x64_leaf_in_p(nth(4, ins), [0, 1]))):
            return xa_be_a64_leaf_xfer(ins, s, 5, None, [1], None, None, None, 0, amask)
        else:
            return sym("fail")
    elif al_eq(op, sym("ldp-off")):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_imm7_p(nth(4, ins)))):
            return xa_be_a64_leaf_xfer(ins, s, 5, None, None, None, sym("gg"), None, 0, amask)
        else:
            return sym("fail")
    elif al_eq(op, sym("stp-off")):
        if (al_truthy(xa_be_a64_leaf_base_ok_p(nth(3, ins), s, amask)) and
            al_truthy(xa_be_a64_leaf_imm7_p(nth(4, ins)))):
            return xa_be_a64_leaf_xfer(ins, s, 5, [1, 2], None, True, None, None, 0, amask)
        else:
            return sym("fail")
    else:
        return sym("fail")

# True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes.
def xa_be_a64_leaf_scaled_ok_p(off, sz):
    return (
        numberp(off) and
        (
            al_bool((sz > 0)) and
            (
                al_bool((off >= 0)) and
                (al_bool(al_num_eq((off % sz), 0)) and al_bool((off <= al_wrap((4095 * sz)))))
            )
        )
    )

# True when off fits the unscaled simm9 range [-256, 255].
def xa_be_a64_leaf_simm9_p(off):
    return (numberp(off) and (al_bool((off >= -256)) and al_bool((off <= 255))))

# True when k fits a pair simm7 (scaled by 8): [-64, 63].
def xa_be_a64_leaf_imm7_p(k):
    return (numberp(k) and (al_bool((k >= -64)) and al_bool((k <= 63))))

# True when two split states are equal component by component.
def xa_be_a64_leaf_st_eq_p(a, b):
    return (
        al_bool(al_num_eq(a[0], b[0])) and
        (al_bool(al_num_eq(a[1], b[1])) and al_bool(al_num_eq(a[2], b[2])))
    )

# Join two states by intersection (a value or flag is defined only when defined on every incoming path).
def xa_be_a64_leaf_meet(a, b):
    return [(a[0] & b[0]), (a[1] & b[1]), (a[2] & b[2])]

# Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
# exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
# clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
def xa_be_a64_leaf_u_walk(code, labels, wl, seen, ret_ty, bail, amask, mem_p):
    if (wl is None):
        return seen
    else:
        pc = head(head(wl))
        incoming = tail(head(wl))
        old = seen.get(pc)
        s = (incoming if (old is None) else xa_be_a64_leaf_meet(old, incoming))
        if ((pc is None) or (pc >= al_len(code))):
            return sym("fail")
        elif ((not (old is None)) and al_truthy(xa_be_a64_leaf_st_eq_p(s, old))):
            return xa_be_a64_leaf_u_walk(code, labels, tail(wl), seen, ret_ty, bail, amask, mem_p)
        else:
            ins = al_at(code, pc)
            op = head(ins)
            bp = xa_be_a64_leaf_branch_pos(op)
            lbl = (nth(bp, ins) if al_truthy(bp) else None)
            bail_p = (al_equal(lbl, bail) if al_truthy(bp) else None)
            next = xa_be_a64_leaf_u_mins(ins, s, amask, mem_p)
            target = (labels.get(lbl) if (al_truthy(bp) and (not al_truthy(bail_p))) else None)
            seen1 = map_put(seen, pc, s)
            if (al_eq(next, sym("fail")) or (al_truthy(bp) and (not al_truthy(bail_p)) and (target is None))):
                return sym("fail")
            elif al_eq(op, sym("ret")):
                if al_truthy((
                    xa_be_a64_leaf_freads_ok_p([sym("ret"), 0], [1], s[1])
                    if al_equal(ret_ty, "f64")
                    else xa_be_a64_leaf_gread_p(0, s[0], None)
                )):
                    return xa_be_a64_leaf_u_walk(code, labels, tail(wl), seen1, ret_ty, bail, amask, mem_p)
                else:
                    return sym("fail")
            else:
                return xa_be_a64_leaf_u_walk(code, labels, (
                    lambda fall:
                        (cons(cons(target, next), fall) if (al_truthy(bp) and (not al_truthy(bail_p))) else fall)
                )((tail(wl) if al_eq(op, sym("b")) else cons(cons(al_wrap((pc + 1)), next), tail(wl)))), seen1, ret_ty, bail, amask, mem_p)

# Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
# capped at 2048 instructions), a branch to the bailout label keeps it.
def xa_be_a64_leaf_u_emit(code, i, labels, seen, pfx, bail, acc):
    if (i >= al_len(code)):
        return reverse(acc)
    else:
        ins = al_at(code, i)
        op = head(ins)
        pos = xa_be_a64_leaf_branch_pos(op)
        raw = (nth(pos, ins) if al_truthy(pos) else None)
        l = (None if (pos is None) else (bail if al_equal(raw, bail) else xa_be_a64_leaf_label(pfx, labels.get(raw))))
        a = (acc if (not (i in seen)) else (cons([sym("lbl"), xa_be_a64_leaf_label(pfx, i)], acc) if al_eq(op, sym("lbl")) else (cons([sym("b"), l], acc) if al_eq(op, sym("b")) else (cons(
            [
                (lambda __xar_k: (sym("bcond") if al_equal(__xar_k, sym("bcond-far")) else (sym("cbz") if al_equal(__xar_k, sym("cbz-far")) else (sym("cbnz") if al_equal(__xar_k, sym("cbnz-far")) else op))))(op),
                nth(1, ins),
                l
            ],
            acc
        ) if al_truthy(xa_be_a64_in_list_p(
            op,
            [sym("bcond"), sym("bcond-far"), sym("cbz"), sym("cbnz"), sym("cbz-far"), sym("cbnz-far")]
        )) else (cons(
            [
                (
                    sym("tbz")
                    if al_truthy(xa_be_a64_in_list_p(op, [sym("tbz"), sym("tbz-far")]))
                    else sym("tbnz")
                ),
                nth(1, ins),
                nth(2, ins),
                l
            ],
            acc
        ) if (not (pos is None)) else cons(ins, acc))))))
        return xa_be_a64_leaf_u_emit(code, al_wrap((i + 1)), labels, seen, pfx, bail, a)

# GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off).
def xa_be_a64_leaf_gw(ins):
    op = head(ins)
    if al_eq(op, sym("ldp-off")):
        return [nth(1, ins), nth(2, ins)]
    elif al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("movz"),
            sym("movn"),
            sym("movk"),
            sym("mov-rr"),
            sym("neg-r"),
            sym("mvn-r"),
            sym("clz"),
            sym("rbit"),
            sym("rev"),
            sym("rev32"),
            sym("add-i"),
            sym("sub-i"),
            sym("add-i12"),
            sym("sub-i12"),
            sym("ror-i32"),
            sym("ror-i64"),
            sym("ubfm"),
            sym("sbfm"),
            sym("and-bm"),
            sym("orr-bm"),
            sym("eor-bm"),
            sym("and-bm0"),
            sym("orr-bm0"),
            sym("eor-bm0"),
            sym("add-r"),
            sym("sub-r"),
            sym("and-r"),
            sym("bic-r"),
            sym("orr-r"),
            sym("orn-r"),
            sym("eor-r"),
            sym("mul"),
            sym("smulh"),
            sym("umulh"),
            sym("lslv"),
            sym("lsrv"),
            sym("asrv"),
            sym("rorv"),
            sym("rorv32"),
            sym("sdiv"),
            sym("udiv"),
            sym("madd"),
            sym("msub"),
            sym("add-r-lsl"),
            sym("add-r-lsr"),
            sym("add-r-asr"),
            sym("sub-r-lsl"),
            sym("sub-r-lsr"),
            sym("sub-r-asr"),
            sym("and-r-lsl"),
            sym("and-r-lsr"),
            sym("and-r-asr"),
            sym("orr-r-lsl"),
            sym("orr-r-lsr"),
            sym("orr-r-asr"),
            sym("eor-r-lsl"),
            sym("eor-r-lsr"),
            sym("eor-r-asr"),
            sym("adds-r"),
            sym("subs-r"),
            sym("adds-i"),
            sym("subs-i"),
            sym("adds-i12"),
            sym("subs-i12"),
            sym("csel"),
            sym("csinc"),
            sym("csinv"),
            sym("csneg"),
            sym("cset"),
            sym("adr-ldr-x"),
            sym("fmov-xd"),
            sym("ldr-x"),
            sym("ldr-w"),
            sym("ldrsw-x"),
            sym("ldr-h"),
            sym("ldrsh-x"),
            sym("ldr-b"),
            sym("ldrsb-x"),
            sym("ldur-x"),
            sym("ldur-w"),
            sym("ldursw-x"),
            sym("ldur-h"),
            sym("ldursh-x"),
            sym("ldur-b"),
            sym("ldursb-x"),
            sym("ldr-rx"),
            sym("ldr-rw"),
            sym("ldr-rh"),
            sym("ldr-rb"),
            sym("ldrsw-rx"),
            sym("ldrsh-rx"),
            sym("ldrsb-rx")
        ]
    )):
        return [nth(1, ins)]
    else:
        return None

# Union mask of the GPRs written by xs.
def xa_be_a64_leaf_gw_mask(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_a64_leaf_gw_mask(tail(xs), xa_be_a64_leaf_or_regs(xa_be_a64_leaf_gw(head(xs)), acc))

def xa_be_a64_leaf_or_regs(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_a64_leaf_or_regs(tail(rs), ((acc | al_wrap((1 << (head(rs) & 63)))) if numberp(head(rs)) else acc))

# Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
# [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
# negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
# when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
def xa_be_a64_leaf_ra_unframe(xs):
    if (not (pairp(xs) and al_equal(head(xs), [sym("stp-pre"), 29, 30, 31, -2]))):
        return [xs, 0, 0]
    elif (not (pairp(tail(xs)) and al_equal(nth(1, xs), [sym("mov-rr"), 29, 31]))):
        return sym("fail")
    else:
        r1 = tail(tail(xs))
        s = (
            nth(3, head(r1))
            if (pairp(r1) and
                pairp(head(r1)) and
                al_eq(head(head(r1)), sym("sub-i")) and
                al_equal(nth(1, head(r1)), 31) and
                al_equal(nth(2, head(r1)), 31) and
                numberp(nth(3, head(r1))))
            else 0
        )
        r2 = (tail(r1) if (s > 0) else r1)
        r3 = (tail(r2) if (pairp(r2) and al_equal(head(r2), [sym("stur-x"), 31, 29, -8])) else r2)
        body = xa_be_a64_leaf_unframe_exits(r3, None)
        mneg = xa_be_a64_leaf_min_neg_fp(body, 0)
        if ((not al_num_eq((s & 15), 0)) or (s > 2048) or al_eq(mneg, sym("bad"))):
            return sym("fail")
        elif (mneg < 0):
            return [body, 8, al_wrap((-8 - mneg))]
        else:
            return [body, 0, 0]

# Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`.
def xa_be_a64_leaf_unframe_exits(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (al_equal(head(xs), [sym("mov-rr"), 31, 29]) and
        pairp(tail(xs)) and
        al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2]) and
        pairp(tail(tail(xs))) and
        al_equal(nth(2, xs), [sym("ret")])):
        return xa_be_a64_leaf_unframe_exits(tail(tail(tail(xs))), cons([sym("ret")], acc))
    else:
        return xa_be_a64_leaf_unframe_exits(tail(xs), cons(head(xs), acc))

# Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`).
def xa_be_a64_leaf_min_neg_fp(xs, mn):
    if (xs is None):
        return mn
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if (al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")])) and
            al_equal(nth(2, ins), 29) and
            numberp(nth(3, ins)) and
            (nth(3, ins) < 0)):
            off = nth(3, ins)
            if ((not al_num_eq((off & 7), 0)) or (off > -16) or (off < -256)):
                return sym("bad")
            else:
                return xa_be_a64_leaf_min_neg_fp(tail(xs), (off if (off < mn) else mn))
        else:
            return xa_be_a64_leaf_min_neg_fp(tail(xs), mn)

# Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact.
def xa_be_a64_leaf_remap_spills(xs, delta, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        return xa_be_a64_leaf_remap_spills(tail(xs), delta, cons(
            (
                [op, nth(1, ins), 29, al_wrap((nth(3, ins) + delta))]
                if (al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")])) and
                    al_equal(nth(2, ins), 29) and
                    numberp(nth(3, ins)) and
                    (nth(3, ins) < 0))
                else ins
            ),
            acc
        ))

# True when AArch64 MIR list xs references private slot `[x29, #off]`.
def xa_be_a64_leaf_uses_fp_off_p(xs, off):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                lambda op:
                    (
                        (al_equal(nth(2, ins), 29) and al_equal(nth(3, ins), off))
                        if al_truthy(xa_be_x64_leaf_in_p(op, [sym("ldur-x"), sym("stur-x"), sym("ldur-d"), sym("stur-d")]))
                        else None
                    )
            )((head(ins) if pairp(ins) else None))
    )(head(xs))):
        return True
    else:
        return xa_be_a64_leaf_uses_fp_off_p(tail(xs), off)

# AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
# returns `#(body tier used-cs spill h)` or nil.
def xa_be_a64_leaf_clone_u_ex(ir, flbl, c_sym, fixr, ngpr, nfpr, ret_ty, cs_p, mem_p, spill_p, stk_desc):
    bail = xa_be_leaf_bail_lbl(c_sym)
    stk_p = pairp(stk_desc)
    rest0 = (
        xa_be_a64_leaf_strip_dbg(tail(ir), None)
        if (pairp(ir) and al_equal(head(ir), [sym("lbl"), flbl]))
        else sym("fail")
    )
    body_raw = (
        sym("fail")
        if (al_eq(rest0, sym("fail")) or (xa_list_len(rest0) > 2048))
        else xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(rest0), None)
    )
    uf = (sym("fail") if al_eq(body_raw, sym("fail")) else (xa_be_a64_leaf_ra_unframe(body_raw) if (al_truthy(spill_p) or al_truthy(stk_p)) else [body_raw, 0, 0]))
    rest = (sym("fail") if al_eq(uf, sym("fail")) else uf[0])
    if al_eq(rest, sym("fail")):
        return None
    else:
        body = xa_be_a64_leaf_strip_head(rest, fixr, None)
        labels = xa_be_a64_leaf_labels(body, 0, {}, map_put(map_put({}, str(flbl), True), bail, True))
        code = xa_air_list_to_vec(body)
        amask = xa_be_a64_leaf_gmask(cs_p)
        mo = (
            [mem_p, al_wrap((0 - al_wrap((uf[1] + uf[2])))), al_wrap((0 - uf[1])), stk_desc]
            if ((uf[2] > 0) or al_truthy(stk_p))
            else mem_p
        )
        init = [al_wrap((al_wrap((1 << (ngpr & 63))) - 1)), al_wrap((al_wrap((1 << (nfpr & 63))) - 1)), 0]
        seen = (
            sym("fail")
            if al_eq(labels, sym("fail"))
            else xa_be_a64_leaf_u_walk(code, labels, [cons(0, init)], {}, ret_ty, bail, amask, mo)
        )
        if al_eq(seen, sym("fail")):
            return None
        else:
            out = xa_be_a64_leaf_u_emit(code, 0, labels, seen, (".Llf_a64_" + str(al_len(c_sym)) + "_" + c_sym + "_"), bail, [[sym("lbl"), (".Lleaf_a64_" + c_sym)]])
            mneg = (xa_be_a64_leaf_min_neg_fp(out, 0) if al_truthy(stk_p) else 0)
            spill1 = (uf[2] if (not al_truthy(stk_p)) else (al_wrap((-8 - mneg)) if (numberp(mneg) and (mneg < 0)) else 0))
            h1 = (uf[1] if (not al_truthy(stk_p)) else (8 if (numberp(mneg) and (mneg < 0)) else 0))
            if (al_eq(mneg, sym("bad")) or ((not al_truthy(spill_p)) and (spill1 > 0))):
                return None
            else:
                return [
                    out,
                    (2 if (xa_be_a64_leaf_bail_refs(out, bail, 0) > 0) else 1),
                    xa_be_leaf_used_cs([19, 20, 21, 22, 23, 24, 25, 26, 27], xa_be_a64_leaf_gw_mask(out, 0), None),
                    spill1,
                    h1
                ]

# Number of branches to the bailout label left in an AArch64 swept stream.
def xa_be_a64_leaf_bail_refs(xs, bail, n):
    if (xs is None):
        return n
    elif al_equal(xa_be_leaf_mir_br_lbl(head(xs), "aarch64"), bail):
        return xa_be_a64_leaf_bail_refs(tail(xs), bail, al_wrap((n + 1)))
    else:
        return xa_be_a64_leaf_bail_refs(tail(xs), bail, n)

# True when AArch64 MIR ins may write GPR r (unknown opcodes write everything).
def xa_be_a64_leaf_writes_p(ins, r):
    op = head(ins)
    if al_truthy(xa_be_x64_leaf_in_p(
        op,
        [
            sym("lbl"),
            sym("nop"),
            sym("ret"),
            sym("b"),
            sym("bcond"),
            sym("cbz"),
            sym("cbnz"),
            sym("tbz"),
            sym("tbnz"),
            sym("cmp-i"),
            sym("cmn-i"),
            sym("cmp-i12"),
            sym("cmn-i12"),
            sym("tst-bm"),
            sym("tst-bm0"),
            sym("cmp-r"),
            sym("cmp-r-asr63"),
            sym("tst-r"),
            sym("cmp-r-lsl"),
            sym("cmp-r-lsr"),
            sym("cmp-r-asr"),
            sym("tst-r-lsl"),
            sym("tst-r-lsr"),
            sym("tst-r-asr"),
            sym("ccmp-i"),
            sym("fcmp-d"),
            sym("str-x"),
            sym("str-w"),
            sym("str-h"),
            sym("str-b"),
            sym("stur-x"),
            sym("stur-w"),
            sym("stur-h"),
            sym("stur-b"),
            sym("str-d"),
            sym("str-s"),
            sym("stur-d"),
            sym("stur-s"),
            sym("str-rx"),
            sym("str-rw"),
            sym("str-rh"),
            sym("str-rb"),
            sym("str-rd"),
            sym("str-rs"),
            sym("stp-off"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmov-dd"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fmov-dx"),
            sym("scvtf-dx"),
            sym("fcsel-d"),
            sym("ldr-d"),
            sym("ldr-s"),
            sym("ldur-d"),
            sym("ldur-s"),
            sym("ldr-rd"),
            sym("ldr-rs")
        ]
    )):
        return None
    elif pairp(xa_be_a64_leaf_gw(ins)):
        return xa_be_x64_leaf_in_p(r, xa_be_a64_leaf_gw(ins))
    else:
        return True

# The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
# writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
# is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
# other write to cur, a label, or the clone entry.
def xa_be_a64_leaf_imm_word(code, p, cur, ks):
    if (p < 0):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return None
        elif (not al_truthy(xa_be_a64_leaf_writes_p(ins, cur))):
            return xa_be_a64_leaf_imm_word(code, al_wrap((p - 1)), cur, ks)
        elif (al_eq(op, sym("movk")) and
            al_equal(nth(1, ins), cur) and
            al_truthy(xa_be_a64_leaf_hw_ok_p(ins))):
            return xa_be_a64_leaf_imm_word(code, al_wrap((p - 1)), cur, cons(ins, ks))
        elif (al_truthy(xa_be_x64_leaf_in_p(op, [sym("movz"), sym("movn")])) and
            al_equal(nth(1, ins), cur) and
            al_truthy(xa_be_a64_leaf_hw_ok_p(ins))):
            return xa_be_a64_leaf_movk_apply(ks, (
                lambda v:
                    (v if al_eq(op, sym("movz")) else (xa_be_leaf_iv_umax() - v))
            )((nth(2, ins) * xa_be_leaf_iv_pow2(al_wrap((16 * nth(3, ins)))))))
        elif ((ks is None) and
            al_truthy(xa_be_x64_leaf_in_p(op, [sym("orr-bm"), sym("orr-bm0")])) and
            al_equal(nth(1, ins), cur) and
            al_equal(nth(2, ins), 31)):
            return xa_be_a64_leaf_bm_word((1 if al_eq(op, sym("orr-bm")) else 0), nth(3, ins), nth(4, ins))
        else:
            return None

def xa_be_a64_leaf_hw_ok_p(ins):
    return (
        al_bool(al_num_eq(xa_list_len(ins), 4)) and
        (
            numberp(nth(2, ins)) and
            (
                al_bool((nth(2, ins) >= 0)) and
                (
                    al_bool((nth(2, ins) <= 65535)) and
                    (numberp(nth(3, ins)) and (al_bool((nth(3, ins) >= 0)) and al_bool((nth(3, ins) <= 3))))
                )
            )
        )
    )

def xa_be_a64_leaf_movk_apply(ks, v):
    if (ks is None):
        return v
    else:
        sc = xa_be_leaf_iv_pow2(al_wrap((16 * nth(3, head(ks)))))
        old = (xa_be_leaf_iv_fdiv(v, sc) % 65536)
        return xa_be_a64_leaf_movk_apply(tail(ks), ((v - (old * sc)) + (nth(2, head(ks)) * sc)))

# Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved.
def xa_be_a64_leaf_bm_word(n, immr, imms):
    if (not (numberp(immr) and
        numberp(imms) and
        (immr >= 0) and
        (immr <= 63) and
        (imms >= 0) and
        (imms <= 63))):
        return None
    else:
        len_2 = xa_be_a64_leaf_hibit((al_wrap((n << 6)) | (imms ^ 63)), 6)
        if (len_2 < 1):
            return None
        else:
            es = al_wrap((1 << (len_2 & 63)))
            lv = al_wrap((es - 1))
            sv = (imms & lv)
            r = (immr & lv)
            if al_num_eq(sv, lv):
                return None
            else:
                w = (xa_be_leaf_iv_pow2(al_wrap((sv + 1))) - 1)
                m = (xa_be_leaf_iv_pow2(es) - 1)
                e = ((xa_be_leaf_iv_fdiv(w, xa_be_leaf_iv_pow2(r)) + (w * xa_be_leaf_iv_pow2(al_wrap((es - r))))) % (m + 1))
                return xa_be_a64_leaf_bm_rep(e, es, 0, 0)

def xa_be_a64_leaf_hibit(v, k):
    if (k < 0):
        return -1
    elif (not al_num_eq((v & al_wrap((1 << (k & 63)))), 0)):
        return k
    else:
        return xa_be_a64_leaf_hibit(v, al_wrap((k - 1)))

def xa_be_a64_leaf_bm_rep(e, es, sh, acc):
    if (sh >= 64):
        return acc
    else:
        return xa_be_a64_leaf_bm_rep(e, es, al_wrap((sh + es)), (acc + (e * xa_be_leaf_iv_pow2(sh))))

# True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link).
def xa_be_a64_leaf_gpr_p(x):
    return (numberp(x) and (al_bool((x >= 0)) and al_bool((x <= 30))))

# Inverse AArch64 condition code ("" for unknown).
def xa_be_a64_leaf_inv_cc(cc):
    if al_equal(cc, "eq"):
        return "ne"
    elif al_equal(cc, "ne"):
        return "eq"
    elif al_equal(cc, "gt"):
        return "le"
    elif al_equal(cc, "le"):
        return "gt"
    elif al_equal(cc, "ge"):
        return "lt"
    elif al_equal(cc, "lt"):
        return "ge"
    elif al_equal(cc, "hi"):
        return "ls"
    elif al_equal(cc, "ls"):
        return "hi"
    elif al_equal(cc, "hs"):
        return "lo"
    elif al_equal(cc, "lo"):
        return "hs"
    elif al_equal(cc, "cs"):
        return "cc"
    elif al_equal(cc, "cc"):
        return "cs"
    else:
        return ""

# True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
# equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
def xa_be_a64_leaf_same_val_p(code, p, a, b):
    if (not (al_truthy(xa_be_a64_leaf_gpr_p(a)) and al_truthy(xa_be_a64_leaf_gpr_p(b)))):
        return None
    elif al_equal(a, b):
        return True
    elif (p < 0):
        return None
    else:
        ins = al_vec_ref(code, p)
        if al_eq(head(ins), sym("lbl")):
            return None
        elif (al_equal(ins, [sym("mov-rr"), a, b]) or al_equal(ins, [sym("mov-rr"), b, a])):
            return True
        elif (al_truthy(xa_be_a64_leaf_writes_p(ins, a)) or al_truthy(xa_be_a64_leaf_writes_p(ins, b))):
            return None
        else:
            return xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), a, b)

# True when no instruction in index range [lo, hi) writes AArch64 GPR r.
def xa_be_a64_leaf_no_write_in(code, lo, hi, r):
    if (lo >= hi):
        return True
    elif al_truthy(xa_be_a64_leaf_writes_p(al_vec_ref(code, lo), r)):
        return None
    else:
        return xa_be_a64_leaf_no_write_in(code, al_wrap((lo + 1)), hi, r)

# Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
# branches, or NZCV writers, or nil.
def xa_be_a64_leaf_reach_nzcv_any(code, p):
    return xa_be_a64_leaf_rna_loop(code, al_wrap((p - 1)))

def xa_be_a64_leaf_rna_loop(code, q):
    if (q < 0):
        return None
    else:
        ins = al_vec_ref(code, q)
        op = head(ins)
        if (al_eq(op, sym("lbl")) or
            al_eq(op, sym("ret")) or
            (not (xa_be_leaf_mir_br_lbl(ins, "aarch64") is None))):
            return None
        elif al_truthy(xa_be_a64_leaf_nzcv_may_write_p(ins)):
            return cons(q, ins)
        else:
            return xa_be_a64_leaf_rna_loop(code, al_wrap((q - 1)))

# True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`.
def xa_be_a64_leaf_nzcv_sat_p(nzcv, cc):
    n = al_bool((not al_num_eq((nzcv & 8), 0)))
    z = al_bool((not al_num_eq((nzcv & 4), 0)))
    c = al_bool((not al_num_eq((nzcv & 2), 0)))
    v = al_bool((not al_num_eq((nzcv & 1), 0)))
    if al_equal(cc, "eq"):
        return z
    elif al_equal(cc, "ne"):
        return al_bool((not al_truthy(z)))
    elif al_equal(cc, "le"):
        return (z if al_truthy(z) else al_bool((not al_eq(n, v))))
    elif al_equal(cc, "gt"):
        return (al_bool((not al_truthy(z))) and al_eq(n, v))
    elif al_equal(cc, "lt"):
        return al_bool((not al_eq(n, v)))
    elif al_equal(cc, "ge"):
        return al_eq(n, v)
    elif al_equal(cc, "ls"):
        return (True if (not al_truthy(c)) else z)
    elif al_equal(cc, "hi"):
        return (al_bool((not al_truthy(z))) if al_truthy(c) else None)
    elif (al_equal(cc, "lo") or al_equal(cc, "cc")):
        return al_bool((not al_truthy(c)))
    elif (al_equal(cc, "hs") or al_equal(cc, "cs")):
        return c
    else:
        return None

# Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil).
def xa_be_a64_leaf_cmp_reg(ti):
    op = (head(ti) if pairp(ti) else None)
    r = (nth(1, ti) if al_truthy(xa_be_x64_leaf_in_p(op, [sym("cmp-i"), sym("cmp-i12"), sym("cmn-i"), sym("cmn-i12"), sym("ccmp-i")])) else (nth(1, ti) if (al_eq(op, sym("cmp-r")) and al_equal(nth(2, ti), 31)) else (nth(2, ti) if (al_eq(op, sym("cmp-r")) and al_equal(nth(1, ti), 31)) else None)))
    if al_truthy(xa_be_a64_leaf_gpr_p(r)):
        return r
    else:
        return None

# True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
# proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
# `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
# `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
def xa_be_a64_leaf_nz_at_p(code, p, cc, taken_p, cur, fuel):
    if (fuel <= 0):
        return None
    else:
        rf = xa_be_a64_leaf_reach_nzcv_any(code, p)
        q = (head(rf) if al_truthy(rf) else -1)
        ti = (tail(rf) if al_truthy(rf) else None)
        op = (head(ti) if al_truthy(ti) else None)
        if (ti is None):
            return None
        elif (al_eq(op, sym("ccmp-i")) and
            al_num_eq(xa_list_len(ti), 5) and
            al_truthy(xa_be_a64_leaf_gpr_p(nth(1, ti))) and
            numberp(nth(2, ti)) and
            (nth(2, ti) >= 0) and
            (nth(2, ti) <= 31) and
            numberp(nth(3, ti)) and
            (nth(3, ti) >= 0) and
            (nth(3, ti) <= 15) and
            stringp(nth(4, ti))):
            r2 = nth(1, ti)
            imm2 = nth(2, ti)
            nzcv = nth(3, ti)
            cc1 = nth(4, ti)
            sat = xa_be_a64_leaf_nzcv_sat_p(nzcv, cc)
            if (al_truthy(xa_be_x64_leaf_in_p(cc, ["eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs"])) and
                al_eq(sat, al_bool((not al_truthy(taken_p))))):
                return al_or(
                    (
                        (
                            xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), r2, cur)
                            if al_truthy(xa_be_a64_leaf_nz_bcond_p([sym("cmp-i"), r2, imm2], cc, taken_p, r2))
                            else None
                        )
                        if al_truthy(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, r2))
                        else None
                    ),
                    lambda: (
                        xa_be_a64_leaf_nz_at_p(code, q, cc1, True, cur, al_wrap((fuel - 1)))
                        if al_truthy(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, cur))
                        else None
                    )
                )
            else:
                return None
        else:
            tr = xa_be_a64_leaf_cmp_reg(ti)
            return (
                (
                    (
                        xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), tr, cur)
                        if al_truthy(xa_be_a64_leaf_nz_bcond_p(ti, cc, taken_p, tr))
                        else None
                    )
                    if al_truthy(xa_be_a64_leaf_no_write_in(code, al_wrap((q + 1)), p, tr))
                    else None
                )
                if al_truthy(tr)
                else None
            )

# True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
# `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
def xa_be_a64_leaf_nz_bcond_p(test_ins, cc, taken_p, cur):
    if (test_ins is None):
        return None
    else:
        ecc = (cc if al_truthy(taken_p) else xa_be_a64_leaf_inv_cc(cc))
        op = head(test_ins)
        if ((al_eq(op, sym("cmp-i")) and
                al_equal(nth(1, test_ins), cur) and
                numberp(nth(2, test_ins)) and
                (nth(2, test_ins) >= 0) and
                (nth(2, test_ins) <= 4095)) or
            (al_eq(op, sym("cmp-i12")) and
                al_equal(nth(1, test_ins), cur) and
                numberp(nth(2, test_ins)) and
                (nth(2, test_ins) >= 1) and
                (nth(2, test_ins) <= 4095)) or
            (al_eq(op, sym("cmp-r")) and al_equal(nth(1, test_ins), cur) and al_equal(nth(2, test_ins), 31))):
            c = (0 if al_eq(op, sym("cmp-r")) else (al_wrap((nth(2, test_ins) * 4096)) if al_eq(op, sym("cmp-i12")) else nth(2, test_ins)))
            if al_equal(ecc, "ne"):
                return al_bool(al_num_eq(c, 0))
            elif (al_equal(ecc, "gt") or al_equal(ecc, "hi")):
                return al_bool((c >= 0))
            elif (al_equal(ecc, "ge") or al_equal(ecc, "hs") or al_equal(ecc, "cs")):
                return al_bool((c >= 1))
            elif al_equal(ecc, "lt"):
                return al_bool(al_num_eq(c, 0))
            else:
                return None
        elif (al_truthy(xa_be_x64_leaf_in_p(op, [sym("cmn-i"), sym("cmn-i12")])) and
            al_equal(nth(1, test_ins), cur) and
            numberp(nth(2, test_ins)) and
            (nth(2, test_ins) >= 1) and
            (nth(2, test_ins) <= 4095)):
            return (al_equal(ecc, "le") or al_equal(ecc, "lt"))
        elif (al_eq(op, sym("cmp-r")) and al_equal(nth(1, test_ins), 31) and al_equal(nth(2, test_ins), cur)):
            return xa_be_x64_leaf_in_p(ecc, ["ne", "gt", "lt", "lo", "cc"])
        else:
            return None

# W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
# (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
# `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
# reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
# or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
# True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
def xa_be_a64_leaf_slot_written_p(ins, off):
    op = head(ins)
    return (
        (
            (
                al_equal(nth(2, ins), 29) and
                (
                    numberp(nth(3, ins)) and
                    (al_bool((nth(3, ins) < al_wrap((off + 8)))) and al_bool((off < al_wrap((nth(3, ins) + 8)))))
                )
            ) or
            al_bool((not al_truthy(xa_be_x64_leaf_in_p(op, [sym("stur-x"), sym("stur-d")]))))
        )
        if al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                sym("stur-x"),
                sym("stur-w"),
                sym("stur-h"),
                sym("stur-b"),
                sym("stur-d"),
                sym("stur-s"),
                sym("str-x"),
                sym("str-w"),
                sym("str-h"),
                sym("str-b"),
                sym("str-d"),
                sym("str-s"),
                sym("stp-off")
            ]
        ))
        else None
    )

def xa_be_a64_leaf_wwalk(code, preds, p, cur, sar_p, w, zin, seen, fuel):
    if ((p < 0) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            l = nth(1, ins)
            prev = (seen.get(l) if (l in seen) else None)
            st = cons(cur, sar_p)
            if al_truthy(member(st, prev)):
                return True
            elif (al_num_eq(p, 0) or ((not (l in preds)) and (xa_be_leaf_mir_fall_pred(code, p, "aarch64") < 0))):
                return None
            else:
                return xa_be_a64_leaf_wpreds(code, preds, (preds.get(l) if (l in preds) else None), xa_be_leaf_mir_fall_pred(code, p, "aarch64"), cur, sar_p, w, zin, map_put(seen, l, cons(st, prev)), al_wrap((fuel - 1)))
        elif (cur < 0):
            if (al_eq(op, sym("stur-x")) and
                al_equal(nth(2, ins), 29) and
                al_equal(nth(3, ins), cur) and
                al_truthy(xa_be_a64_leaf_gpr_p(nth(1, ins)))):
                return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(1, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
            elif al_truthy(xa_be_a64_leaf_slot_written_p(ins, cur)):
                return None
            else:
                return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_truthy(xa_be_leaf_w2_p(w)) and
            al_eq(op, sym("cbz")) and
            al_truthy(xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), nth(1, ins), cur))):
            return True
        elif (al_truthy(xa_be_leaf_w2_p(w)) and
            al_eq(op, sym("tbz")) and
            al_equal(nth(2, ins), 63) and
            al_truthy(xa_be_a64_leaf_same_val_p(code, al_wrap((p - 1)), nth(1, ins), cur))):
            return True
        elif (al_truthy(xa_be_leaf_w2_p(w)) and
            al_eq(op, sym("bcond")) and
            al_truthy(xa_be_a64_leaf_nz_at_p(code, p, nth(1, ins), None, cur, 8))):
            return True
        elif (al_eq(op, sym("cbnz")) and al_equal(nth(1, ins), cur)):
            return None
        elif (not al_truthy(xa_be_a64_leaf_writes_p(ins, cur))):
            return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), cur, sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_eq(op, sym("mov-rr")) and al_truthy(xa_be_a64_leaf_gpr_p(nth(2, ins)))):
            return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(2, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            numberp(nth(3, ins)) and
            (nth(3, ins) < 0)):
            return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(3, ins), sar_p, w, zin, seen, al_wrap((fuel - 1)))
        elif (al_eq(op, sym("sbfm")) and
            al_equal(nth(3, ins), 3) and
            al_equal(nth(4, ins), 63) and
            (not al_truthy(sar_p)) and
            al_truthy(xa_be_leaf_sar_ok_p(w)) and
            al_truthy(xa_be_a64_leaf_gpr_p(nth(2, ins))) and
            al_truthy(xa_be_a64_leaf_zwalk(code, preds, al_wrap((p - 1)), nth(2, ins), zin, {}, 256))):
            return xa_be_a64_leaf_wwalk(code, preds, al_wrap((p - 1)), nth(2, ins), True, w, zin, seen, al_wrap((fuel - 1)))
        elif al_truthy(sar_p):
            return None
        elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")])):
            return xa_be_leaf_w1_word_ok_p(xa_be_a64_leaf_imm_word(code, p, cur, None), w)
        else:
            return None

# Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
# `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
# branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
def xa_be_a64_leaf_wpreds(code, preds, js, fp, cur, sar_p, w, zin, seen, fuel):
    if (js is None):
        if (fp >= 0):
            return xa_be_a64_leaf_wwalk(code, preds, fp, cur, sar_p, w, zin, seen, fuel)
        else:
            return True
    else:
        j = head(js)
        b = al_vec_ref(code, j)
        rf = (
            xa_be_a64_leaf_reach_nzcv_any(code, j)
            if ((cur >= 0) and al_eq(head(b), sym("bcond")))
            else None
        )
        ti = (tail(rf) if al_truthy(rf) else None)
        return (
            xa_be_a64_leaf_wpreds(code, preds, tail(js), fp, cur, sar_p, w, zin, seen, fuel)
            if al_truthy((True if ((cur >= 0) and
                al_truthy(xa_be_leaf_w2_p(w)) and
                al_eq(head(b), sym("cbnz")) and
                al_truthy(xa_be_a64_leaf_same_val_p(code, al_wrap((j - 1)), nth(1, b), cur))) else (True if ((cur >= 0) and
                al_truthy(xa_be_leaf_w2_p(w)) and
                al_eq(head(b), sym("tbnz")) and
                al_equal(nth(2, b), 63) and
                al_truthy(xa_be_a64_leaf_same_val_p(code, al_wrap((j - 1)), nth(1, b), cur))) else (True if ((cur >= 0) and
                al_truthy(xa_be_leaf_w2_p(w)) and
                al_eq(head(b), sym("bcond")) and
                al_truthy(xa_be_a64_leaf_nz_at_p(code, j, nth(1, b), True, cur, 8))) else (None if ((cur >= 0) and al_eq(head(b), sym("cbz")) and al_equal(nth(1, b), cur)) else (None if ((cur >= 0) and
                al_eq(head(b), sym("bcond")) and
                al_equal(nth(1, b), "eq") and
                ((ti is None) or
                    al_eq(head(ti), sym("ccmp-i")) or
                    al_equal(ti, [sym("cmp-i"), cur, 0]) or
                    al_equal(ti, [sym("cmp-r"), cur, 31]) or
                    al_equal(ti, [sym("cmp-r"), 31, cur]))) else xa_be_a64_leaf_wwalk(code, preds, al_wrap((j - 1)), cur, sar_p, w, zin, seen, fuel)))))))
            else None
        )

# MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
# just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
# the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
# and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
# bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
# operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
def xa_be_a64_leaf_zwalk(code, preds, p, r, zin, seen, fuel):
    if ((p < 0) or (fuel <= 0) or (not al_truthy(xa_be_a64_leaf_gpr_p(r)))):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            l = nth(1, ins)
            prev = (seen.get(l) if (l in seen) else None)
            fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64")
            if al_truthy(member(r, prev)):
                return True
            elif al_num_eq(p, 0):
                return (xa_be_x64_leaf_in_p(r, zin) if (not (l in preds)) else None)
            elif ((not (l in preds)) and (fp < 0)):
                return None
            else:
                return xa_be_a64_leaf_zpreds(code, preds, (preds.get(l) if (l in preds) else None), fp, r, zin, map_put(seen, l, cons(r, prev)), al_wrap((fuel - 1)))
        elif (not al_truthy(xa_be_a64_leaf_writes_p(ins, r))):
            return xa_be_a64_leaf_zwalk(code, preds, al_wrap((p - 1)), r, zin, seen, al_wrap((fuel - 1)))
        elif (not al_equal(nth(1, ins), r)):
            return None
        else:
            return xa_be_a64_leaf_zdef(code, preds, p, ins, op, r, zin, seen, al_wrap((fuel - 1)), (fuel >> 1))

def xa_be_a64_leaf_zpreds(code, preds, js, fp, r, zin, seen, fuel):
    if (js is None):
        return (True if (fp < 0) else xa_be_a64_leaf_zwalk(code, preds, fp, r, zin, seen, fuel))
    else:
        return (
            xa_be_a64_leaf_zpreds(code, preds, tail(js), fp, r, zin, seen, fuel)
            if al_truthy(xa_be_a64_leaf_zwalk(code, preds, head(js), r, zin, seen, fuel))
            else None
        )

# Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
# the fuel h between its two operand walks.
def xa_be_a64_leaf_zdef(code, preds, p, ins, op, r, zin, seen, f1, h):
    a = nth(2, ins)
    b = nth(3, ins)
    q = al_wrap((p - 1))
    if al_eq(op, sym("mov-rr")):
        return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")])):
        v = xa_be_a64_leaf_imm_word(code, p, r, None)
        return (numberp(v) and al_bool(al_num_eq((v % 8), 0)))
    elif al_eq(op, sym("ubfm")):
        return (
            (
                (
                    (
                        True
                        if (al_wrap((63 - nth(4, ins))) >= 3)
                        else xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
                    )
                    if al_num_eq(b, (al_wrap((nth(4, ins) + 1)) & 63))
                    else None
                )
                if numberp(nth(4, ins))
                else None
            )
            if numberp(b)
            else None
        )
    elif al_eq(op, sym("neg-r")):
        return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("and-bm"), sym("and-bm0")])):
        v = xa_be_a64_leaf_bm_word((1 if al_eq(op, sym("and-bm")) else 0), b, nth(4, ins))
        return (
            True
            if (numberp(v) and al_num_eq((v % 8), 0))
            else xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("add-i"), sym("sub-i")])):
        return (
            (xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1) if al_num_eq((b % 8), 0) else None)
            if numberp(b)
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("add-i12"), sym("sub-i12")])):
        return xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, f1)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("and-r"), sym("mul")])):
        return al_or(
            xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h),
            lambda: xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h)
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("add-r"), sym("sub-r"), sym("orr-r"), sym("eor-r")])):
        return (
            xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h)
            if al_truthy(xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h))
            else None
        )
    elif al_eq(op, sym("csel")):
        return (
            (True if al_equal(b, 31) else xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h))
            if al_truthy((True if al_equal(a, 31) else xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h)))
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [sym("add-r-lsl"), sym("sub-r-lsl"), sym("orr-r-lsl"), sym("eor-r-lsl")])):
        return (
            (
                (True if (nth(4, ins) >= 3) else xa_be_a64_leaf_zwalk(code, preds, q, b, zin, seen, h))
                if al_truthy(xa_be_a64_leaf_zwalk(code, preds, q, a, zin, seen, h))
                else None
            )
            if numberp(nth(4, ins))
            else None
        )
    else:
        return None

# Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
# of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
# word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
# point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
# the entry fails.
def xa_be_a64_leaf_bind_p(code, preds, p, r, loc):
    return (
        (
            (
                (
                    xa_be_a64_leaf_bwalk(code, preds, p, r, loc, None, {}, 512)
                    if al_truthy(xa_be_a64_leaf_gpr_p(r))
                    else None
                )
                if numberp(tail(loc))
                else None
            )
            if al_truthy(xa_be_x64_leaf_in_p(head(loc), [sym("imm"), sym("gpr")]))
            else None
        )
        if pairp(loc)
        else None
    )

def xa_be_a64_leaf_bwalk(code, preds, p, cur, loc, dirty, seen, fuel):
    if (al_eq(head(loc), sym("gpr")) and al_equal(cur, tail(loc)) and (not al_truthy(dirty))):
        return True
    elif ((p < 0) or (fuel <= 0)):
        return None
    else:
        ins = al_vec_ref(code, p)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            l = nth(1, ins)
            fp = xa_be_leaf_mir_fall_pred(code, p, "aarch64")
            if ((l in seen) or al_num_eq(p, 0) or ((not (l in preds)) and (fp < 0))):
                return None
            else:
                return xa_be_a64_leaf_bpreds(code, preds, (preds.get(l) if (l in preds) else None), fp, cur, loc, dirty, map_put(seen, l, True), al_wrap((fuel - 1)))
        elif ((not al_truthy(dirty)) and
            al_eq(head(loc), sym("gpr")) and
            al_equal(ins, [sym("mov-rr"), tail(loc), cur])):
            return True
        elif (not al_truthy(xa_be_a64_leaf_writes_p(ins, cur))):
            return xa_be_a64_leaf_bwalk(code, preds, al_wrap((p - 1)), cur, loc, (
                dirty
                if al_truthy(dirty)
                else (xa_be_a64_leaf_writes_p(ins, tail(loc)) if al_eq(head(loc), sym("gpr")) else None)
            ), seen, al_wrap((fuel - 1)))
        elif (al_eq(op, sym("mov-rr")) and al_truthy(xa_be_a64_leaf_gpr_p(nth(2, ins)))):
            return xa_be_a64_leaf_bwalk(code, preds, al_wrap((p - 1)), nth(2, ins), loc, dirty, seen, al_wrap((fuel - 1)))
        elif (al_eq(head(loc), sym("imm")) and
            al_truthy(xa_be_x64_leaf_in_p(op, [sym("movz"), sym("movn"), sym("movk"), sym("orr-bm"), sym("orr-bm0")]))):
            v = xa_be_a64_leaf_imm_word(code, p, cur, None)
            return (numberp(v) and al_bool(al_num_eq(v, tail(loc))))
        else:
            return None

def xa_be_a64_leaf_bpreds(code, preds, js, fp, cur, loc, dirty, seen, fuel):
    if (js is None):
        return (True if (fp < 0) else xa_be_a64_leaf_bwalk(code, preds, fp, cur, loc, dirty, seen, fuel))
    else:
        return (
            xa_be_a64_leaf_bpreds(code, preds, tail(js), fp, cur, loc, dirty, seen, fuel)
            if al_truthy(xa_be_a64_leaf_bwalk(code, preds, head(js), cur, loc, dirty, seen, fuel))
            else None
        )

# Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
# (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
# `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
# and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
# that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
def xa_be_a64_leaf_div_ok_p(body, wits, zin):
    code = xa_air_list_to_vec(body)
    return xa_be_a64_leaf_div_scan(code, xa_be_leaf_mir_preds(code, 0, "aarch64", {}), 0, wits, zin, {})

def xa_be_a64_leaf_div_scan(code, preds, i, wits, zin, done):
    if (i >= al_len(code)):
        return True
    else:
        ins = al_vec_ref(code, i)
        if al_eq(head(ins), sym("udiv32")):
            return None
        elif al_truthy(xa_be_x64_leaf_in_p(head(ins), [sym("sdiv"), sym("udiv")])):
            tag = (nth(4, ins) if al_num_eq(xa_list_len(ins), 5) else None)
            nm = (nth(1, tag) if al_truthy(xa_be_leaf_div_tag_p(tag)) else None)
            w = (xa_be_leaf_wit_of(wits, nm) if (al_truthy(nm) and (not (nm in done))) else None)
            return (
                (
                    (
                        (
                            (
                                (
                                    xa_be_a64_leaf_div_scan(code, preds, al_wrap((i + 1)), wits, zin, map_put(done, nm, True))
                                    if al_truthy(xa_be_a64_leaf_wwalk(code, preds, al_wrap((i - 1)), nth(3, ins), None, w, zin, {}, 512))
                                    else None
                                )
                                if al_truthy(xa_be_a64_leaf_bind_p(code, preds, al_wrap((i - 1)), nth(3, ins), nth(3, tag)))
                                else None
                            )
                            if al_truthy(xa_be_a64_leaf_bind_p(code, preds, al_wrap((i - 1)), nth(2, ins), nth(2, tag)))
                            else None
                        )
                        if al_truthy(xa_be_a64_leaf_gpr_p(nth(3, ins)))
                        else None
                    )
                    if al_truthy(xa_be_a64_leaf_gpr_p(nth(2, ins)))
                    else None
                )
                if al_truthy(w)
                else None
            )
        else:
            return xa_be_a64_leaf_div_scan(code, preds, al_wrap((i + 1)), wits, zin, done)

# Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order.
def xa_be_a64_leaf_arg_regs(params, gi, fi, acc):
    if (params is None):
        return reverse(acc)
    elif al_equal(xa_be_x64_param_fty(head(params)), "f64"):
        return xa_be_a64_leaf_arg_regs(tail(params), gi, al_wrap((fi + 1)), cons(cons(sym("f"), fi), acc))
    else:
        return xa_be_a64_leaf_arg_regs(tail(params), al_wrap((gi + 1)), fi, cons(cons(sym("g"), gi), acc))

# Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
# register paired with xzr (MIR register 31).
def xa_be_a64_leaf_cs_pairs(cs, store_p, off, acc):
    if (cs is None):
        return reverse(acc)
    else:
        r2 = (head(tail(cs)) if pairp(tail(cs)) else 31)
        return xa_be_a64_leaf_cs_pairs((tail(tail(cs)) if pairp(tail(cs)) else None), store_p, al_wrap((off - 16)), cons(
            [
                (sym("stp-off") if al_truthy(store_p) else sym("ldp-off")),
                head(cs),
                r2,
                29,
                al_div(al_wrap((off - 16)), 8)
            ],
            acc
        ))

# Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off].
def xa_be_a64_leaf_slot_moves(saves, store_p, acc):
    if (saves is None):
        return reverse(acc)
    else:
        s = head(saves)
        g_p = al_eq(nth(0, s), sym("g"))
        return xa_be_a64_leaf_slot_moves(tail(saves), store_p, cons(
            [
                (sym("stur-x") if (al_truthy(store_p) and al_truthy(g_p)) else (sym("stur-d") if al_truthy(store_p) else (sym("ldur-x") if al_truthy(g_p) else sym("ldur-d")))),
                nth(1, s),
                29,
                nth(2, s)
            ],
            acc
        ))

# Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
# and the Tier-2 raw arguments above the new sp.
def xa_be_a64_leaf_prologue(d):
    n = xa_be_leaf_desc_n(d)
    return xa_append_fast(
        (
            [[sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31], [sym("sub-i"), 31, 31, n]]
            if (n > 0)
            else [[sym("stp-pre"), 29, 30, 31, -2], [sym("mov-rr"), 29, 31]]
        ),
        xa_append_fast(
            xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), True, 0, None),
            (
                xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), True, None)
                if al_truthy(xa_be_leaf_desc_raw_p(d))
                else None
            )
        )
    )

# Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`.
def xa_be_a64_leaf_epilogue(d, tail_2):
    return xa_append_fast(
        xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(d), None, 0, None),
        [[sym("mov-rr"), 31, 29], [sym("ldp-post"), 29, 30, 31, 2], tail_2]
    )

# Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`.
def xa_be_a64_leaf_bail_stub(d, c_sym):
    return cons(
        [sym("lbl"), xa_be_leaf_bail_lbl(c_sym)],
        xa_append_fast(
            xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(d), None, None),
            xa_be_a64_leaf_epilogue(d, [sym("b"), xa_be_leaf_slow_lbl(c_sym)])
        )
    )

# Replace every `ret` of a framed clone body with the epilogue.
def xa_be_a64_leaf_frame_rets(body, d, acc):
    if (body is None):
        return reverse(acc)
    elif (al_truthy(xa_be_leaf_desc_framed_p(d)) and al_equal(head(body), [sym("ret")])):
        return xa_be_a64_leaf_frame_rets(tail(body), d, xa_rev_prepend(xa_be_a64_leaf_epilogue(d, [sym("ret")]), acc))
    else:
        return xa_be_a64_leaf_frame_rets(tail(body), d, cons(head(body), acc))

# The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub).
def xa_be_a64_leaf_fast_body(c_sym, body, d, tier, pack):
    return cons(
        [sym("lbl"), xa_be_leaf_fast_lbl(c_sym)],
        xa_append_fast(
            (xa_be_a64_leaf_prologue(d) if al_truthy(xa_be_leaf_desc_framed_p(d)) else None),
            xa_append_fast(
                pack,
                xa_append_fast(
                    xa_be_a64_leaf_frame_rets(body, d, None),
                    (xa_be_a64_leaf_bail_stub(d, c_sym) if al_num_eq(tier, 2) else None)
                )
            )
        )
    )

# Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
# epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
def xa_be_a64_leaf_final_ok_p(fast, d, tier, c_sym):
    code = xa_air_list_to_vec(fast)
    lbls = xa_be_leaf_mir_labels(code, 0, sym("lbl"), {})
    slow = xa_be_leaf_slow_lbl(c_sym)
    epi_n = al_wrap(((al_wrap((xa_list_len(xa_be_leaf_desc_cs(d)) + 1)) >> 1) + 2))
    return (
        (
            (
                (
                    xa_be_a64_leaf_final_scan(code, 0, lbls, d, epi_n, slow)
                    if al_truthy((
                        al_bool((xa_be_leaf_bail_lbl(c_sym) in lbls))
                        if al_num_eq(tier, 2)
                        else al_bool((not (xa_be_leaf_bail_lbl(c_sym) in lbls)))
                    ))
                    else None
                )
                if al_truthy(xa_be_leaf_prefix_eq_p(
                    code,
                    1,
                    (xa_be_a64_leaf_prologue(d) if al_truthy(xa_be_leaf_desc_framed_p(d)) else None)
                ))
                else None
            )
            if al_truthy(xa_be_leaf_mir_cap_ok_p(fast, 0))
            else None
        )
        if al_equal(code[0], [sym("lbl"), xa_be_leaf_fast_lbl(c_sym)])
        else None
    )

def xa_be_a64_leaf_final_scan(code, i, lbls, d, epi_n, slow):
    if (i >= al_len(code)):
        return True
    else:
        ins = al_vec_ref(code, i)
        l = xa_be_leaf_mir_br_lbl(ins, "aarch64")
        tail_p = (al_eq(head(ins), sym("ret")) or (al_eq(head(ins), sym("b")) and al_equal(l, slow)))
        return (
            (
                xa_be_a64_leaf_final_scan(code, al_wrap((i + 1)), lbls, d, epi_n, slow)
                if al_truthy((
                    (
                        xa_be_leaf_prefix_eq_p(code, al_wrap((i - epi_n)), xa_be_a64_leaf_epilogue(d, ins))
                        if (i >= epi_n)
                        else None
                    )
                    if (al_truthy(xa_be_leaf_desc_framed_p(d)) and al_truthy(tail_p))
                    else al_bool((not (al_eq(head(ins), sym("b")) and al_equal(l, slow))))
                ))
                else None
            )
            if ((l is None) or (l in lbls) or (al_equal(l, slow) and al_eq(head(ins), sym("b"))))
            else None
        )

# Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
# returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
def xa_be_a64_leaf_cabi_split(params, cls_list, tags, loc_map, vmap, live_m, reg_pairs, stk_loads):
    if ((params is None) or (cls_list is None) or (tags is None)):
        return [reverse(reg_pairs), reverse(stk_loads)]
    else:
        p = head(params)
        e = head(cls_list)
        tg = head(tags)
        cls = nth(1, e)
        slot = nth(2, e)
        sz = nth(3, e)
        vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(p))
        vid = (-1 if (vh is None) else vh)
        loc = (xa_be_a64_ra_loc(loc_map, vid) if ((vid >= 0) and (vid in live_m)) else None)
        if al_equal(cls, "gpr"):
            return xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, (
                reg_pairs
                if (loc is None)
                else cons(cons(loc, nth(slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])), reg_pairs)
            ), stk_loads)
        elif al_equal(cls, "fpr"):
            return xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, (
                reg_pairs
                if (loc is None)
                else cons(cons(loc, nth(slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])), reg_pairs)
            ), stk_loads)
        elif al_equal(cls, "stack"):
            return xa_be_a64_leaf_cabi_split(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, reg_pairs, (stk_loads if (loc is None) else cons([slot, sz, tg, loc], stk_loads)))
        else:
            raise RuntimeError(("A64 leaf-c-abi: unexpected arg class: " + str(cls)))

# Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8).
def xa_be_a64_leaf_cabi_load_stk(stk_loads, fr, st):
    if (stk_loads is None):
        return st
    else:
        it = head(stk_loads)
        slot = nth(0, it)
        tg = nth(2, it)
        xloc = xa_be_a64_resolve_loc(nth(3, it), fr)
        disp = al_wrap((16 + slot))
        gpr_p = al_eq(head(xloc), sym("gpr"))
        fpr_p = al_eq(head(xloc), sym("fpr"))
        r = (tail(xloc) if al_truthy(gpr_p) else 16)
        st1 = ((
            xa_be_a64_emit([sym("ldr-d"), tail(xloc), 29, disp], st)
            if al_truthy(fpr_p)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_store_gpr(xloc, 16, __th_2)
                    )(xa_be_a64_emit([sym("ldr-x"), 16, 29, disp], __th_1))
            )(st)
        ) if al_equal(tg, "raw-f64") else ((
            lambda s0:
                (s0 if al_truthy(gpr_p) else xa_be_a64_store_gpr(xloc, 16, s0))
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("ubfm"), r, r, 61, 60], __th_2)
                    )(xa_be_a64_emit([sym("ldrsw-x"), r, 29, disp], __th_1))
            )(st)) if al_equal(tg, "raw-i32") else ((
            lambda s0:
                (s0 if al_truthy(gpr_p) else xa_be_a64_store_gpr(xloc, 16, s0))
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("ubfm"), r, r, 61, 60], __th_2)
                    )(xa_be_a64_emit([sym("ldr-w"), r, 29, disp], __th_1))
            )(st)) if al_equal(tg, "raw-u32") else ((
            lambda s0:
                (s0 if al_truthy(gpr_p) else xa_be_a64_store_gpr(xloc, 16, s0))
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    xa_be_a64_emit([sym("cset"), r, "ne"], __th_3)
                            )(xa_be_a64_emit([sym("tst-bm"), r, 0, 7], __th_2))
                    )(xa_be_a64_emit([sym("ldr-b"), r, 29, disp], __th_1))
            )(st)) if al_equal(tg, "raw-bool") else ((
            lambda s0:
                (s0 if al_truthy(gpr_p) else xa_be_a64_store_gpr(xloc, 16, s0))
        )(xa_be_a64_emit([sym("ldr-x"), r, 29, disp], st)) if (al_equal(tg, "raw-u64-mod") or al_equal(tg, "raw-ptr56")) else (
            lambda s0:
                (s0 if al_truthy(gpr_p) else xa_be_a64_store_gpr(xloc, 16, s0))
        )((
                lambda __th_1:
                    (
                        lambda __th_2:
                            xa_be_a64_emit([sym("ubfm"), r, r, 61, 60], __th_2)
                    )(xa_be_a64_emit([sym("ldr-x"), r, 29, disp], __th_1))
            )(st)))))))
        return xa_be_a64_leaf_cabi_load_stk(tail(stk_loads), fr, st1)

# Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads.
def xa_be_a64_emit_entry_params_leaf_c_abi(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, plan, st):
    params = xa_air_fn_params(air_fn)
    live_m = xa_be_a64_fr_live_m(fr)
    sp = xa_be_a64_leaf_cabi_split(params, plan[1], plan[2], loc_map, vmap, live_m, None, None)
    reg_pairs = xa_append_fast(nth(0, sp), xa_be_a64_clo_self_pairs(clo_self_vids, loc_map, live_m, None))
    movs = xa_be_a64_resolve_parcopy_fast(reg_pairs)
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("A64 leaf-c-abi parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_parcopy_movs(movs, fr, __th_1)
        return xa_be_a64_leaf_cabi_load_stk(nth(1, sp), fr, __th_2)

# Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
# (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
def xa_be_a64_leaf_param_homes(air_fn, plan, loc_map, vmap, fr):
    return xa_be_a64_leaf_param_homes_loop(xa_air_fn_params(air_fn), plan[1], plan[2], loc_map, vmap, xa_be_a64_fr_live_m(fr), fr, None)

def xa_be_a64_leaf_param_homes_loop(params, cls_list, tags, loc_map, vmap, live_m, fr, acc):
    if ((params is None) or (cls_list is None) or (tags is None)):
        return reverse(acc)
    else:
        e = head(cls_list)
        tg = head(tags)
        if (not al_equal(nth(1, e), "stack")):
            return xa_be_a64_leaf_param_homes_loop(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, fr, acc)
        else:
            vh = xa_air_ra_vmap_get(vmap, xa_air_v_param_name(head(params)))
            vid = (-1 if (vh is None) else vh)
            loc = (xa_be_a64_ra_loc(loc_map, vid) if ((vid >= 0) and (vid in live_m)) else None)
            xloc = (None if (loc is None) else xa_be_a64_resolve_loc(loc, fr))
            home = (sym("dead") if (xloc is None) else (cons(sym("mem"), tail(xloc)) if al_eq(head(xloc), sym("mem")) else (cons(sym("gpr"), tail(xloc)) if al_eq(head(xloc), sym("gpr")) else (cons(sym("fpr"), tail(xloc)) if al_eq(head(xloc), sym("fpr")) else sym("bad")))))
            return xa_be_a64_leaf_param_homes_loop(tail(params), tail(cls_list), tail(tags), loc_map, vmap, live_m, fr, cons([al_wrap((16 + nth(2, e))), tg, nth(3, e), home], acc))

# Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`).
def xa_be_a64_leaf_arg_regs_cls(cls_list, acc):
    if (cls_list is None):
        return reverse(acc)
    else:
        e = head(cls_list)
        cls = nth(1, e)
        slot = nth(2, e)
        return xa_be_a64_leaf_arg_regs_cls(tail(cls_list), (cons(cons(sym("g"), slot), acc) if al_equal(cls, "gpr") else (cons(cons(sym("f"), slot), acc) if al_equal(cls, "fpr") else acc)))

# Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`).
def xa_be_a64_leaf_fix_regs_cls(cls_list, tags, acc):
    if ((cls_list is None) or (tags is None)):
        return acc
    else:
        e = head(cls_list)
        tg = head(tags)
        return xa_be_a64_leaf_fix_regs_cls(tail(cls_list), tail(tags), (
            cons(nth(2, e), acc)
            if (al_equal(nth(1, e), "gpr") and
                al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])))
            else acc
        ))

# Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
# reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
def xa_be_a64_leaf_check_cls(cls_list, tags, slow, acc):
    if ((cls_list is None) or (tags is None)):
        return acc
    else:
        e = head(cls_list)
        cls = nth(1, e)
        slot = nth(2, e)
        tg = head(tags)
        a1 = (((
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: cons([sym("bcond"), "ne", slow], __th_3))(cons([sym("cmp-r"), slot, 9], __th_2))
                )(cons([sym("sbfm"), 9, slot, 0, 60], __th_1))
        )(acc) if al_equal(tg, "tagged-61-signed") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        cons([sym("cbnz"), 9, slow], __th_2)
                )(cons([sym("ubfm"), 9, slot, (60 if al_equal(tg, "tagged-60-unsigned") else 56), 63], __th_1))
        )(acc) if (al_equal(tg, "tagged-60-unsigned") or
            al_equal(tg, "tagged-56-ptr") or
            al_equal(tg, "raw-ptr56")) else acc)) if al_equal(cls, "gpr") else (((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: cons([sym("bcond"), "ne", slow], __th_4))(cons([sym("cmp-r"), 9, 10], __th_3))
                        )(cons([sym("sbfm"), 10, 9, 0, 60], __th_2))
                )(cons([sym("ldr-x"), 9, 31, slot], __th_1))
        )(acc) if al_equal(tg, "tagged-61-signed") else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                cons([sym("cbnz"), 9, slow], __th_3)
                        )(cons([sym("ubfm"), 9, 9, (60 if al_equal(tg, "tagged-60-unsigned") else 56), 63], __th_2))
                )(cons([sym("ldr-x"), 9, 31, slot], __th_1))
        )(acc) if (al_equal(tg, "tagged-60-unsigned") or
            al_equal(tg, "tagged-56-ptr") or
            al_equal(tg, "raw-ptr56")) else acc)) if al_equal(cls, "stack") else acc))
        return xa_be_a64_leaf_check_cls(tail(cls_list), tail(tags), slow, a1)

# Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched).
def xa_be_a64_leaf_tag_cls(cls_list, tags, acc):
    if ((cls_list is None) or (tags is None)):
        return acc
    else:
        e = head(cls_list)
        tg = head(tags)
        a1 = (
            acc
            if (not al_equal(nth(1, e), "gpr"))
            else (
                lambda i:
                    (cons([sym("ubfm"), i, i, 61, 60], acc) if (al_equal(tg, "tagged-61-signed") or
                        al_equal(tg, "tagged-60-unsigned") or
                        al_equal(tg, "tagged-56-ptr")) else (acc if (al_equal(tg, "raw-u64-mod") or al_equal(tg, "raw-ptr56")) else ((
                        lambda __th_1:
                            (
                                lambda __th_2:
                                    cons([sym("ubfm"), i, i, 61, 60], __th_2)
                            )(cons([sym("sbfm"), i, i, 0, 31], __th_1))
                    )(acc) if al_equal(tg, "raw-i32") else (cons([sym("ubfm"), i, i, 61, 31], acc) if al_equal(tg, "raw-u32") else ((
                        lambda __th_1:
                            (lambda __th_2: cons([sym("cset"), i, "ne"], __th_2))(cons([sym("tst-bm"), i, 0, 7], __th_1))
                    )(acc) if al_equal(tg, "raw-bool") else acc)))))
            )(nth(2, e))
        )
        return xa_be_a64_leaf_tag_cls(tail(cls_list), tail(tags), a1)

# Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used).
def xa_be_a64_leaf_ra_tgt_cs():
    return xa_air_ra_mk_target(
        "aarch64",
        None,
        None,
        [
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15",
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27"
        ],
        [
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        None,
        ["x18", "x28", "x29", "x30", "sp", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"],
        ["x16", "x17"],
        16,
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    )

# Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil.
def xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, ra_tgt, plan):
    fm = map_put({}, xa_air_fn_name(lfn), [flbl, ""])
    cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        xa_be_leaf_nojt_fn(lfn, True),
        fm,
        xa_be_leaf_ctx_data_map(c_sym, plan),
        xa_cmod_new(),
        None,
        True,
        ra_tgt,
        {},
        None
    )
    if (al_truthy(xa_air_err_p(cr)) or (not (xa_cmod_xcmdata(nth(1, tail(cr))) is None))):
        return None
    else:
        meta = nth(2, tail(cr))
        homes = (nth(4, meta) if (pairp(meta) and (xa_list_len(meta) > 4)) else None)
        return cons(nth(0, tail(cr)), homes)

# Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
# classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
# Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
def xa_be_a64_leaf_u_clone_checked_ex(ir_h, flbl, c_sym, fixr, ngpr, nfpr, ret_ty, cs_p, mem_p, spill_p, wits):
    ir = (head(ir_h) if pairp(ir_h) else None)
    homes = (tail(ir_h) if pairp(ir_h) else None)
    r = (
        None
        if (ir is None)
        else xa_be_a64_leaf_clone_u_ex(ir, flbl, c_sym, fixr, ngpr, nfpr, ret_ty, cs_p, mem_p, spill_p, homes)
    )
    div_ok = (xa_be_a64_leaf_div_ok_p(r[0], wits, fixr) if (not (r is None)) else None)
    if (al_truthy(div_ok) and
        (pairp(homes) or
            al_num_eq(r[1], 1) or
            al_truthy(xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(r[0]),
                "aarch64",
                xa_be_leaf_bail_lbl(c_sym),
                None,
                -256,
                0,
                None,
                True
            )))):
        return [xa_be_leaf_strip_div_tags(r[0], None), r[1], r[2], r[3], r[4], homes, True]
    else:
        return None

# Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
# signatures up to 16 total parameters via `xa-be-a64-classify-args`.
def xa_be_a64_leaf_u_sig_p(ps, rt):
    return (
        (
            al_or(xa_be_a64_leaf_sig_ok_2(ps, "i64", 0, 0), lambda: al_bool((xa_list_len(ps) <= 16)))
            if al_truthy(xa_be_leaf_c_params_ok_p(ps))
            else None
        )
        if al_truthy(xa_be_x64_leaf_in_p(rt, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
        else None
    )

# Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil.
def xa_be_a64_leaf_u_try_td(d, flbl, idx, td):
    r = xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, True)
    if ((head(r) is None) and al_truthy(tail(r))):
        return head(xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, None))
    else:
        return head(r)

# One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
# when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
# such a clone is retried without the untagging passes.
def xa_be_a64_leaf_u_try_td_opt(d, flbl, idx, td, untag_p):
    hit = (None if (idx is None) else idx.get(flbl))
    c_sym = xa_ffi_exp_c_sym(d)
    ps = xa_ffi_exp_params(d)
    rt = str(xa_ffi_exp_ret(d))
    ok = (
        (
            al_equal(string_downcase(str(xa_air_fn_name(head(hit)))), string_downcase(str(xa_ffi_exp_alien_fn(d))))
            if al_truthy(xa_be_a64_leaf_u_sig_p(ps, rt))
            else None
        )
        if pairp(hit)
        else None
    )
    cls_list = (xa_be_a64_classify_args(ps, td, 0) if al_truthy(ok) else None)
    has_stk_p = (xa_be_leaf_cls_has_stack_p(cls_list) if al_truthy(ok) else None)
    u = (
        xa_be_leaf_unbox_air_wits_mod_data_opt(
            head(hit),
            (xa_be_leaf_idx_fn_map(idx) if al_truthy(xa_be_leaf_fn_has_calls_p(head(hit))) else None),
            ps,
            rt,
            xa_be_leaf_idx_mod_data(idx),
            untag_p
        )
        if (al_truthy(ok) and ((not al_truthy(has_stk_p)) or (xa_list_len(ps) <= 16)))
        else None
    )
    return cons(
        (
            None
            if (u is None)
            else (
                lambda lfn:
                    (
                        lambda tags:
                            (
                                lambda wits:
                                    (
                                        lambda fplan:
                                            (
                                                lambda plan:
                                                    (
                                                        lambda eps:
                                                            (
                                                                lambda fixr:
                                                                    (
                                                                        lambda rc:
                                                                            (
                                                                                lambda rty:
                                                                                    (
                                                                                        lambda mem_p:
                                                                                            (
                                                                                                lambda r0:
                                                                                                    (
                                                                                                        lambda r1:
                                                                                                            (
                                                                                                                lambda r:
                                                                                                                    (
                                                                                                                        None
                                                                                                                        if (r is None)
                                                                                                                        else xa_be_a64_leaf_u_assemble(c_sym, ps, r, tags, (cls_list if al_truthy(has_stk_p) else None))
                                                                                                                    )
                                                                                                            )((
                                                                                                                    xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), fplan), flbl, c_sym, fixr, head(rc), tail(rc), rty, None, mem_p, True, wits)
                                                                                                                    if (r1 is None)
                                                                                                                    else r1
                                                                                                                ))
                                                                                                    )((
                                                                                                            xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt_cs(), fplan), flbl, c_sym, fixr, head(rc), tail(rc), rty, True, mem_p, True, wits)
                                                                                                            if (r0 is None)
                                                                                                            else r0
                                                                                                        ))
                                                                                            )(xa_be_a64_leaf_u_clone_checked_ex(xa_be_a64_leaf_u_compile_plan(lfn, flbl, c_sym, xa_be_a64_leaf_ra_tgt(), plan), flbl, c_sym, fixr, head(rc), tail(rc), rty, None, mem_p, None, wits))
                                                                                    )(xa_be_leaf_mem_ok_p(lfn, tags))
                                                                            )(xa_be_leaf_clone_ret_ty(lfn))
                                                                    )((
                                                                            xa_be_leaf_cls_reg_counts(cls_list, 0, 0)
                                                                            if al_truthy(has_stk_p)
                                                                            else xa_be_leaf_count_regs(ps, 0, 0)
                                                                        ))
                                                            )((
                                                                    xa_be_a64_leaf_fix_regs_cls(cls_list, tags, None)
                                                                    if al_truthy(has_stk_p)
                                                                    else xa_be_a64_leaf_fix_regs(eps, 0, None)
                                                                ))
                                                    )(xa_be_leaf_entry_params(ps, tags))
                                            )((fplan if al_truthy(has_stk_p) else None))
                                    )([sym("leaf-c-abi"), cls_list, tags, (xa_tgt_lookup("aarch64-linux") if (td is None) else td)])
                            )(nth(2, u))
                    )(nth(1, u))
            )(nth(0, u))
        ),
        (nth(3, u) if pairp(u) else None)
    )

# Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream.
def xa_be_a64_leaf_u_assemble(c_sym, ps, r, tags, stk_cls):
    tier = r[1]
    raw_p = al_bool(al_num_eq(tier, 2))
    has_stk_p = al_bool((not (stk_cls is None)))
    eps = xa_be_leaf_entry_params(ps, tags)
    args = (
        xa_be_a64_leaf_arg_regs_cls(stk_cls, None)
        if al_truthy(has_stk_p)
        else xa_be_a64_leaf_arg_regs(ps, 0, 0, None)
    )
    cs = r[2]
    spill = r[3]
    h = r[4]
    desc = xa_be_a64_leaf_mk_desc_ex(cs, raw_p, args, spill, has_stk_p)
    cs_bytes = al_wrap((16 * (al_wrap((xa_list_len(cs) + 1)) >> 1)))
    ns = xa_list_len(xa_be_leaf_desc_saves(desc))
    delta = al_wrap((h - al_wrap((cs_bytes + al_wrap((8 * ns))))))
    body0 = r[0]
    body1 = (xa_be_a64_leaf_remap_spills(body0, delta, None) if (spill > 0) else body0)
    stk_desc = (
        xa_be_leaf_remap_stk_desc_body_ex(
            r[5],
            delta,
            body0,
            "aarch64",
            16,
            (xa_be_leaf_bail_lbl(c_sym) if al_truthy(raw_p) else None)
        )
        if al_truthy(has_stk_p)
        else None
    )
    flo = al_wrap((0 - xa_be_leaf_desc_n(desc)))
    fhi = al_wrap((0 - al_wrap((cs_bytes + al_wrap((8 * ns))))))
    div_ok = (r[6] if (al_len(r) > 6) else None)
    stk_ok = (
        True
        if (not al_truthy(has_stk_p))
        else (
            (
                xa_be_leaf_prefix_ok_ex2_p(
                    xa_air_list_to_vec(body1),
                    "aarch64",
                    (xa_be_leaf_bail_lbl(c_sym) if al_truthy(raw_p) else None),
                    stk_desc,
                    flo,
                    fhi,
                    None,
                    div_ok
                )
                if al_truthy(xa_be_leaf_stk_desc_matches_cls_p(stk_desc, stk_cls, tags))
                else None
            )
            if al_truthy(xa_be_leaf_desc_framed_p(desc))
            else None
        )
    )
    pack = (None if (not al_truthy(raw_p)) else (reverse(xa_be_a64_leaf_tag_cls(stk_cls, tags, None)) if al_truthy(has_stk_p) else reverse(xa_be_a64_leaf_tag_args(eps, 0, None))))
    fast = xa_be_a64_leaf_fast_body(c_sym, body1, desc, tier, pack)
    if (al_truthy(stk_ok) and
        al_truthy(xa_be_leaf_desc_ok_p(desc, tier)) and
        al_truthy(xa_be_a64_leaf_final_ok_p(fast, desc, tier, c_sym)) and
        (al_wrap((0 - xa_be_leaf_desc_n(desc))) >= -256)):
        return [sym("leaf-clone"), fast, desc, tier, tags, stk_cls]
    else:
        return None

# Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
# checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
# and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
def xa_be_a64_leaf_emit_tramp3(c_sym, params0, cl, general):
    tags = cl[4]
    stk_cls = (cl[5] if (al_len(cl) > 5) else None)
    params = xa_be_leaf_entry_params(params0, tags)
    slow = xa_be_leaf_slow_lbl(c_sym)
    guards = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([sym("cbnz"), 9, slow], __th_10))(cons([sym("ldar-b"), 9, 9], __th_9))
                                                                    )(cons([sym("adr-lbl"), 9, "rt_lib_init_errbuf"], __th_8))
                                                            )(cons([sym("cbnz"), 9, slow], __th_7))
                                                    )(cons([sym("ldar-x"), 9, 9], __th_6))
                                            )(cons([sym("adr-lbl"), 9, "rt_lib_err_active"], __th_5))
                                    )(cons([sym("bcond"), "ne", slow], __th_4))
                            )(cons([sym("cmp-i"), 9, 1], __th_3))
                    )(cons([sym("ldar-x"), 9, 9], __th_2))
            )(cons([sym("adr-lbl"), 9, "rt_lib_init_state"], __th_1))
    )([[sym("lbl"), c_sym]])
    chk = (
        xa_be_a64_leaf_check_cls(stk_cls, tags, slow, guards)
        if (not (stk_cls is None))
        else xa_be_a64_leaf_check_args(params, 0, slow, guards)
    )
    entry = (chk if al_truthy(xa_be_leaf_desc_raw_p(cl[2])) else (xa_be_a64_leaf_tag_cls(stk_cls, tags, chk) if (not (stk_cls is None)) else xa_be_a64_leaf_tag_args(params, 0, chk)))
    return xa_rev_prepend(entry, xa_append_fast(cl[1], cons([sym("lbl"), slow], tail(general))))

# Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
# frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
# local
def xa_be_a64_leaf_zc_fast_body(c_sym, rt_zc_sym, nparams):
    if (nparams <= 6):
        return [[sym("lbl"), xa_be_leaf_fast_lbl(c_sym)], [sym("b"), rt_zc_sym]]
    else:
        d = xa_be_leaf_mk_desc("aarch64", "aapcs64", True, None, None, 96, None)
        return cons(
            [sym("lbl"), xa_be_leaf_fast_lbl(c_sym)],
            xa_append_fast(
                xa_be_a64_leaf_prologue(d),
                xa_append_fast(
                    [
                        [sym("stp-off"), 0, 1, 31, 0],
                        [sym("stp-off"), 2, 3, 31, 2],
                        [sym("stp-off"), 4, 5, 31, 4],
                        [sym("stp-off"), 6, 7, 31, 6],
                        [sym("ldp-off"), 9, 10, 29, 2],
                        [sym("ldp-off"), 11, 12, 29, 4],
                        [sym("stp-off"), 9, 10, 31, 8],
                        [sym("stp-off"), 11, 12, 31, 10],
                        [sym("mov-rr"), 0, 31],
                        [sym("bl"), rt_zc_sym]
                    ],
                    xa_be_a64_leaf_epilogue(d, [sym("ret")])
                )
            )
        )

# Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
# or keep `general` unchanged when `d` does not match.
# local
def xa_be_a64_leaf_zc_tramp_try(d, flbl, idx, general):
    m = xa_be_leaf_zc_crypto_match(d, flbl, idx)
    if (m is None):
        return general
    else:
        c_sym = xa_ffi_exp_c_sym(d)
        slow = xa_be_leaf_slow_lbl(c_sym)
        guards = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (lambda __th_10: cons([sym("cbnz"), 9, slow], __th_10))(cons([sym("ldar-b"), 9, 9], __th_9))
                                                                        )(cons([sym("adr-lbl"), 9, "rt_lib_init_errbuf"], __th_8))
                                                                )(cons([sym("cbnz"), 9, slow], __th_7))
                                                        )(cons([sym("ldar-x"), 9, 9], __th_6))
                                                )(cons([sym("adr-lbl"), 9, "rt_lib_err_active"], __th_5))
                                        )(cons([sym("bcond"), "ne", slow], __th_4))
                                )(cons([sym("cmp-i"), 9, 1], __th_3))
                        )(cons([sym("ldar-x"), 9, 9], __th_2))
                )(cons([sym("adr-lbl"), 9, "rt_lib_init_state"], __th_1))
        )([[sym("lbl"), c_sym]])
        fast = xa_be_a64_leaf_zc_fast_body(c_sym, head(m), tail(m))
        return xa_rev_prepend(guards, xa_append_fast(fast, cons([sym("lbl"), slow], tail(general))))

# Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots).
def xa_be_a64_leaf_tramp3_try_td(d, flbl, idx, general, td):
    ok = (pairp(general) and al_equal(head(general), [sym("lbl"), xa_ffi_exp_c_sym(d)]))
    u = (
        xa_be_a64_leaf_u_try_td(d, flbl, idx, td)
        if (pairp(general) and al_equal(head(general), [sym("lbl"), xa_ffi_exp_c_sym(d)]))
        else None
    )
    if (not (u is None)):
        return xa_be_a64_leaf_emit_tramp3(xa_ffi_exp_c_sym(d), xa_ffi_exp_params(d), u, general)
    elif al_truthy(ok):
        return xa_be_a64_leaf_zc_tramp_try(d, flbl, idx, general)
    else:
        return general

