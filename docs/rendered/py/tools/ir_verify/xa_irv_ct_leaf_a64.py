# [Alien pure view (python) | 21 fns, 0 structs | 0 effectful]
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

# Unsigned bit field w[lo, lo + n).
def xcl_ab(w: int, lo: int, n: int) -> int:
    return ((w >> (lo & 63)) & al_wrap((al_wrap((1 << (n & 63))) - 1)))

# Sign extension of the n-bit value v.
def xcl_asx(v: int, n: int) -> int:
    if (v >= al_wrap((1 << (al_wrap((n - 1)) & 63)))):
        return al_wrap((v - al_wrap((1 << (n & 63)))))
    else:
        return v

# Source key list of a zero-register-capable GPR field.
def xcl_az(r: int):
    if al_num_eq(r, 31):
        return None
    else:
        return [r]

# Key of vector register n.
def xcl_avk(n: int) -> int:
    return al_wrap((32 + n))

# Generic 4-byte data instruction.
def xcl_a4(ds, ss, txt: str):
    return xcl_ins(4, 0, ds, ss, None, -1, txt)

# Decode the A64 word at p (address addr) into an instruction record.
def xcl_a64_dec(code: str, p: int, end: int, addr: int):
    if (al_wrap((p + 4)) > end):
        return xcl_bad(0, "truncated")
    else:
        w = bytes_u32_at(code, p)
        op0 = xcl_ab(w, 25, 4)
        if (al_num_eq(op0, 8) or al_num_eq(op0, 9)):
            return xcl_a64_dpi(w)
        elif (al_num_eq(op0, 10) or al_num_eq(op0, 11)):
            return xcl_a64_br(w, addr)
        elif al_num_eq((op0 & 5), 4):
            return xcl_a64_ls(w)
        elif al_num_eq((op0 & 7), 5):
            return xcl_a64_dpr(w)
        elif al_num_eq((op0 & 7), 7):
            return xcl_a64_simd(w)
        else:
            return xcl_bad(4, ("unknown A64 word 0x" + xcl_hex(w)))

# Branches, returns and hints.
def xcl_a64_br(w: int, addr: int):
    if al_num_eq(w, 3573751839):
        return xcl_ins(4, 14, None, None, None, -1, "nop")
    elif al_num_eq(w, 3596551104):
        return xcl_ins(4, 6, None, None, None, -1, "ret")
    elif al_num_eq((w & 4227858432), 335544320):
        return xcl_ins(4, 5, None, None, None, al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 0, 26), 26))))), "b")
    elif al_num_eq((w & 4278190096), 1409286144):
        cc = (w & 15)
        tgt = al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 19), 19)))))
        if (cc >= 14):
            return xcl_ins(4, 5, None, None, None, tgt, "b.al")
        else:
            return xcl_jcc(
                4,
                tgt,
                (1 if al_num_eq(cc, 3) else (2 if al_num_eq(cc, 2) else (3 if al_num_eq(cc, 9) else (4 if al_num_eq(cc, 8) else 0)))),
                "b.cond"
            )
    elif (al_num_eq((w & 2113929216), 872415232) and (not al_num_eq((w & 31), 31))):
        return vec_set(
            xcl_ins(
                4,
                4,
                None,
                [(w & 31)],
                None,
                al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 19), 19))))),
                "cbz/cbnz"
            ),
            9,
            al_wrap((al_wrap((10 + xcl_ab(w, 24, 1))) + (0 if al_num_eq(xcl_ab(w, 31, 1), 1) else 2)))
        )
    elif (al_num_eq((w & 2113929216), 905969664) and (not al_num_eq((w & 31), 31))):
        return xcl_ins(
            4,
            4,
            None,
            [(w & 31)],
            None,
            al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 5, 14), 14))))),
            "tbz/tbnz"
        )
    elif al_num_eq((w & 4227858432), 2483027968):
        return xcl_ins(
            4,
            18,
            None,
            None,
            None,
            al_wrap((addr + al_wrap((4 * xcl_asx(xcl_ab(w, 0, 26), 26))))),
            "bl"
        )
    else:
        return xcl_bad(4, ("unmodeled branch/system word 0x" + xcl_hex(w)))

# Data processing (immediate): add/sub (stack and bound tracking), logical, move wide, bitfield, extract, adr.
def xcl_a64_dpi(w: int):
    rd = (w & 31)
    rn = xcl_ab(w, 5, 5)
    k = xcl_ab(w, 23, 3)
    s = al_bool(al_num_eq(xcl_ab(w, 29, 1), 1))
    if (k < 2):
        return xcl_ins(4, 12, xcl_az(rd), None, [-2, -1, 0, 0, 0, 1], -1, "adr")
    elif al_num_eq(k, 2):
        imm = al_wrap((xcl_ab(w, 10, 12) << ((12 if al_num_eq(xcl_ab(w, 22, 1), 1) else 0) & 63)))
        sub = al_bool(al_num_eq(xcl_ab(w, 30, 1), 1))
        sf = al_bool(al_num_eq(xcl_ab(w, 31, 1), 1))
        ds = (cons(80, xcl_az(rd)) if al_truthy(s) else [rd])
        ins = (
            vec_set(
                xcl_ins(4, 11, ds, [rn], None, -1, ("sub" if al_truthy(sub) else "add")),
                9,
                (al_wrap((0 - imm)) if al_truthy(sub) else imm)
            )
            if al_truthy(sf)
            else xcl_a4(ds, [rn], ("sub" if al_truthy(sub) else "add"))
        )
        if (al_truthy(s) and
            al_truthy(sub) and
            al_num_eq(rd, 31) and
            (not al_num_eq(rn, 31)) and
            al_truthy(sf)):
            return vec_set(ins, 10, [rn, -1, imm])
        else:
            return ins
    elif al_num_eq(k, 4):
        opc = xcl_ab(w, 29, 2)
        if (al_num_eq(opc, 1) and al_num_eq(rn, 31)):
            return xcl_pub(4, [rd], -1, "mov")
        elif al_num_eq(opc, 3):
            return xcl_a4(cons(80, xcl_az(rd)), xcl_az(rn), "ands")
        else:
            return xcl_a4([rd], xcl_az(rn), "logic-imm")
    elif al_num_eq(k, 5):
        opc = xcl_ab(w, 29, 2)
        hw = xcl_ab(w, 21, 2)
        i16 = xcl_ab(w, 5, 16)
        if al_num_eq(opc, 2):
            return xcl_pub(4, xcl_az(rd), (al_wrap((i16 << (al_wrap((16 * hw)) & 63))) if (hw < 2) else -1), "movz")
        elif al_num_eq(opc, 0):
            return xcl_pub(4, xcl_az(rd), -1, "movn")
        elif al_num_eq(opc, 3):
            return xcl_a4(xcl_az(rd), xcl_az(rd), "movk")
        else:
            return xcl_bad(4, "unallocated move wide")
    elif al_num_eq(k, 3):
        return xcl_bad(4, "add/sub immediate with tags")
    elif (al_num_eq(k, 6) and
        al_num_eq(xcl_ab(w, 29, 3), 6) and
        al_num_eq(xcl_ab(w, 16, 7), 64) and
        (xcl_ab(w, 10, 6) <= 30)):
        return vec_set(
            xcl_ins(4, 16, xcl_az(rd), xcl_az(rn), None, -1, "ubfx lo"),
            9,
            al_wrap((al_wrap((2 << (xcl_ab(w, 10, 6) & 63))) - 1))
        )
    elif al_num_eq(k, 6):
        return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), (xcl_az(rd) if al_num_eq(xcl_ab(w, 29, 2), 1) else None)), "bitfield")
    else:
        return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(xcl_ab(w, 16, 5))), "extr")

# Data processing (register): logical / add / sub shifted, add/sub extended, adc, csel, ccmp, 1/2/3-source.
def xcl_a64_dpr(w: int):
    rd = (w & 31)
    rn = xcl_ab(w, 5, 5)
    rm = xcl_ab(w, 16, 5)
    s = al_bool(al_num_eq(xcl_ab(w, 29, 1), 1))
    sh0 = al_bool(al_num_eq(xcl_ab(w, 10, 6), 0))
    if al_num_eq((w & 520093696), 167772160):
        opc = xcl_ab(w, 29, 2)
        nb = xcl_ab(w, 21, 1)
        if (al_num_eq(opc, 2) and
            al_num_eq(nb, 0) and
            al_num_eq(rn, rm) and
            al_truthy(sh0) and
            (not al_num_eq(rn, 31))):
            return xcl_pub(4, xcl_az(rd), 0, "eor zero")
        elif (al_num_eq(opc, 1) and al_num_eq(nb, 0) and al_num_eq(rn, 31) and al_truthy(sh0)):
            if al_num_eq(rm, 31):
                return xcl_pub(4, xcl_az(rd), 0, "mov")
            elif al_num_eq(xcl_ab(w, 31, 1), 1):
                return xcl_ins(4, 1, xcl_az(rd), [rm], None, -1, "mov")
            else:
                return xcl_a4(xcl_az(rd), [rm], "mov")
        elif al_num_eq(opc, 3):
            return xcl_a4(cons(80, xcl_az(rd)), xav_append_fast(xcl_az(rn), xcl_az(rm)), "ands")
        elif (al_num_eq(opc, 1) and
            al_num_eq(nb, 0) and
            al_truthy(sh0) and
            al_num_eq(xcl_ab(w, 31, 1), 1) and
            (not al_num_eq(rn, rm)) and
            (not al_num_eq(rn, 31)) and
            (not al_num_eq(rm, 31))):
            return xcl_vd(xcl_a4(xcl_az(rd), [rn, rm], "orr"))
        else:
            return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "logic")
    elif al_num_eq((w & 522190848), 184549376):
        sub = al_bool(al_num_eq(xcl_ab(w, 30, 1), 1))
        ds = (cons(80, xcl_az(rd)) if al_truthy(s) else xcl_az(rd))
        ss = xav_append_fast(xcl_az(rn), xcl_az(rm))
        if (al_truthy(sub) and
            (not al_truthy(s)) and
            al_num_eq(rn, rm) and
            al_truthy(sh0) and
            (not al_num_eq(rn, 31))):
            return xcl_pub(4, xcl_az(rd), 0, "sub zero")
        elif ((not al_truthy(sub)) and
            (not al_truthy(s)) and
            al_truthy(sh0) and
            (not al_num_eq(rn, 31)) and
            (not al_num_eq(rm, 31)) and
            al_num_eq(xcl_ab(w, 31, 1), 1)):
            return xcl_ins(4, 15, ds, [rn, rm], None, -1, "add")
        elif (al_truthy(sub) and
            al_truthy(s) and
            al_num_eq(rd, 31) and
            al_truthy(sh0) and
            (not al_num_eq(rn, 31)) and
            (not al_num_eq(rm, 31)) and
            al_num_eq(xcl_ab(w, 31, 1), 1)):
            return vec_set(xcl_a4([80], ss, "cmp"), 10, [rn, rm, 0])
        else:
            return xcl_a4(ds, ss, ("sub" if al_truthy(sub) else "add"))
    elif al_num_eq((w & 522190848), 186646528):
        ds = (cons(80, xcl_az(rd)) if al_truthy(s) else [rd])
        if ((not al_truthy(s)) and
            al_num_eq(xcl_ab(w, 30, 1), 0) and
            al_num_eq(xcl_ab(w, 10, 3), 0) and
            al_num_eq((xcl_ab(w, 13, 3) & 3), 3) and
            (not al_num_eq(rm, 31)) and
            al_num_eq(xcl_ab(w, 31, 1), 1)):
            return xcl_ins(4, 15, ds, [rn, rm], None, -1, "add")
        else:
            return xcl_a4(ds, cons(rn, xcl_az(rm)), "addsub-ext")
    elif al_num_eq((w & 534838272), 436207616):
        return xcl_a4((cons(80, xcl_az(rd)) if al_truthy(s) else xcl_az(rd)), cons(80, xav_append_fast(xcl_az(rn), xcl_az(rm))), ("adcs/sbcs" if al_truthy(s) else "adc/sbc"))
    elif al_num_eq((w & 534773760), 440401920):
        return xcl_a4([80], cons(80, xav_append_fast(xcl_az(rn), (xcl_az(rm) if al_num_eq(xcl_ab(w, 11, 1), 0) else None))), "ccmp")
    elif al_num_eq((w & 534773760), 444596224):
        return xcl_a4(xcl_az(rd), cons(80, xav_append_fast(xcl_az(rn), xcl_az(rm))), "csel")
    else:
        return xcl_a64_dpr2(w, rd, rn, rm)

# Data processing (register), remaining groups: 2-source (divides forbidden), 1-source (clz/cls are bit scans;
# pointer authentication fails closed), 3-source multiplies.
def xcl_a64_dpr2(w: int, rd: int, rn: int, rm: int):
    if al_num_eq((w & 1608515584), 448790528):
        o = xcl_ab(w, 10, 6)
        if (al_num_eq(o, 2) or al_num_eq(o, 3)):
            return xcl_bad(
                4,
                ("udiv (variable-latency divide)" if al_num_eq(o, 2) else "sdiv (variable-latency divide)")
            )
        elif ((o >= 8) and (o <= 11)):
            if al_num_eq(rm, 31):
                return xcl_a4(xcl_az(rd), xcl_az(rn), "shiftv")
            else:
                return vec_set(xcl_ins(4, 17, xcl_az(rd), xav_append_fast(xcl_az(rn), [rm]), None, -1, "shiftv"), 9, rm)
        elif ((o >= 16) and (o <= 23)):
            return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "crc32")
        else:
            return xcl_bad(4, "unmodeled 2-source")
    elif al_num_eq((w & 1608515584), 1522532352):
        o = xcl_ab(w, 10, 6)
        if ((not al_num_eq(xcl_ab(w, 16, 5), 0)) or al_num_eq(xcl_ab(w, 29, 1), 1)):
            return xcl_bad(4, "unmodeled 1-source (pointer authentication)")
        elif (o <= 3):
            return xcl_a4(xcl_az(rd), xcl_az(rn), "rbit/rev")
        elif (o <= 5):
            return xcl_ins(4, 13, xcl_az(rd), xcl_az(rn), None, -1, "clz/cls")
        else:
            return xcl_bad(4, "unmodeled 1-source")
    elif al_num_eq((w & 4292934656), 2613083136):
        return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xcl_az(rm)), "umulh")
    elif al_num_eq((w & 520093696), 452984832):
        return xcl_a4(xcl_az(rd), xav_append_fast(xcl_az(rn), xav_append_fast(xcl_az(rm), xcl_az(xcl_ab(w, 10, 5)))), "mul")
    else:
        return xcl_bad(4, ("unmodeled data-processing word 0x" + xcl_hex(w)))

# Load/store record for register(s) keys with mem (vec base index disp width dir scale); stores of one register
# keep its exact value (mov), other stores join their sources; sign-extending loads (sx) drop bounds (gen).
def xcl_als(ld: bool, keys, mem, txt: str, sx: bool):
    if (al_truthy(ld) and al_truthy(sx)):
        return xcl_ins(4, 0, keys, None, mem, -1, txt)
    elif al_truthy(ld):
        return xcl_ins(4, 1, keys, None, mem, -1, txt)
    elif (keys is None):
        return vec_set(xcl_ins(4, 2, None, None, mem, -1, txt), 9, 0)
    elif al_num_eq(xav_list_len(keys), 1):
        return xcl_ins(4, 1, None, keys, mem, -1, txt)
    else:
        return xcl_ins(4, 0, None, keys, mem, -1, txt)

# Memory width, load flag and sign-extend flag of a single-register load/store (size, V, opc):
# (vec width load-p sx-p) or nil (unmodeled); ldrsb/ldrsh/ldrsw access 1 << size bytes whatever the target width.
def xcl_als_wl(size: int, v: int, opc: int):
    if al_num_eq(v, 1):
        if (al_num_eq(size, 0) and (opc >= 2)):
            return [16, al_bool(al_num_eq(opc, 3)), None]
        elif (opc < 2):
            return [al_wrap((1 << (size & 63))), al_bool(al_num_eq(opc, 1)), None]
        else:
            return None
    elif al_num_eq(opc, 0):
        return [al_wrap((1 << (size & 63))), None, None]
    elif al_num_eq(opc, 1):
        return [al_wrap((1 << (size & 63))), True, None]
    elif (al_num_eq(opc, 2) and (size < 3)):
        return [al_wrap((1 << (size & 63))), True, True]
    elif (al_num_eq(opc, 3) and (size < 2)):
        return [al_wrap((1 << (size & 63))), True, True]
    else:
        return None

# Loads and stores: unsigned offset, unscaled immediate and register offset single registers, and signed-offset
# pairs; literal loads, writeback forms, exclusives and structure loads fail closed.
def xcl_a64_ls(w: int):
    rt = (w & 31)
    rn = xcl_ab(w, 5, 5)
    v = xcl_ab(w, 26, 1)
    size = xcl_ab(w, 30, 2)
    opc = xcl_ab(w, 22, 2)
    key = (xcl_avk(rt) if al_num_eq(v, 1) else rt)
    keys = (None if (al_num_eq(v, 0) and al_num_eq(rt, 31)) else [key])
    if (al_num_eq((w & 1073740800), 148896768) and (al_num_eq(size, 0) or al_num_eq(size, 3))):
        return xcl_ins(4, 24, keys, None, [rn, -1, 0, al_wrap((1 << (size & 63))), 1, 1], -1, "ldar")
    elif al_num_eq((w & 4294966272), 3361733632):
        return xcl_ins(4, 23, keys, [rn], None, -1, "ldaxr")
    elif al_num_eq((w & 4292934656), 3355507712):
        return xcl_ins(4, 23, xcl_az(xcl_ab(w, 16, 5)), cons(rn, keys), None, -1, "stlxr")
    elif al_num_eq((w & 989855744), 402653184):
        return xcl_bad(4, "pc-relative literal load (inline data in .text)")
    elif al_num_eq((w & 989855744), 956301312):
        wl = xcl_als_wl(size, v, opc)
        if (wl is None):
            return xcl_bad(4, "unmodeled load/store")
        else:
            return xcl_als(al_at(wl, 1), keys, [
                rn,
                -1,
                al_wrap((xcl_ab(w, 10, 12) * al_at(wl, 0))),
                al_at(wl, 0),
                (1 if al_truthy(al_at(wl, 1)) else 2),
                1
            ], "ldr/str", al_at(wl, 2))
    elif al_num_eq((w & 991952896), 939524096):
        wl = xcl_als_wl(size, v, opc)
        m = xcl_ab(w, 10, 2)
        if ((wl is None) or (not al_num_eq(m, 0))):
            return xcl_bad(4, "unmodeled load/store (writeback or unprivileged)")
        else:
            return xcl_als(al_at(wl, 1), keys, [rn, -1, xcl_asx(xcl_ab(w, 12, 9), 9), al_at(wl, 0), (1 if al_truthy(al_at(wl, 1)) else 2), 1], "ldur/stur", al_at(wl, 2))
    elif al_num_eq((w & 991955968), 941623296):
        wl = xcl_als_wl(size, v, opc)
        rm = xcl_ab(w, 16, 5)
        opt = xcl_ab(w, 13, 3)
        if ((wl is None) or al_num_eq(rm, 31) or (not (al_num_eq(opt, 2) or al_num_eq(opt, 3)))):
            return xcl_bad(4, "unmodeled register-offset load/store (only uxtw/lsl index)")
        else:
            return xcl_als(al_at(wl, 1), keys, [
                rn,
                rm,
                0,
                al_at(wl, 0),
                (1 if al_truthy(al_at(wl, 1)) else 2),
                (al_at(wl, 0) if al_num_eq(xcl_ab(w, 12, 1), 1) else 1)
            ], "ldr/str reg", al_at(wl, 2))
    elif al_num_eq((w & 973078528), 671088640):
        m = xcl_ab(w, 23, 2)
        ld = al_bool(al_num_eq(xcl_ab(w, 22, 1), 1))
        o2 = xcl_ab(w, 30, 2)
        wd = (al_wrap((4 << (o2 & 63))) if al_num_eq(v, 1) else (8 if al_num_eq(o2, 2) else 4))
        rt2 = xcl_ab(w, 10, 5)
        k2 = (xcl_avk(rt2) if al_num_eq(v, 1) else rt2)
        ks = xav_append_fast(keys, (None if (al_num_eq(v, 0) and al_num_eq(rt2, 31)) else [k2]))
        if (al_num_eq(v, 0) and
            al_num_eq(o2, 2) and
            ((al_num_eq(m, 3) and (not al_truthy(ld))) or (al_num_eq(m, 1) and al_truthy(ld))) and
            al_num_eq(rn, 31)):
            return vec_set(
                vec_set(
                    xcl_ins(
                        4,
                        22,
                        (ks if al_truthy(ld) else None),
                        (None if al_truthy(ld) else ks),
                        [rn, -1, 0, 16, (1 if al_truthy(ld) else 2), 1],
                        -1,
                        "ldp/stp-wb"
                    ),
                    9,
                    al_wrap((xcl_asx(xcl_ab(w, 15, 7), 7) * wd))
                ),
                10,
                [rt, rt2]
            )
        elif (al_num_eq(m, 1) or
            al_num_eq(m, 3) or
            al_num_eq(o2, 3) or
            (al_num_eq(v, 0) and al_num_eq(o2, 1))):
            return xcl_bad(4, "unmodeled load/store pair (writeback)")
        else:
            return xcl_ins(
                4,
                0,
                (ks if al_truthy(ld) else None),
                (None if al_truthy(ld) else ks),
                [
                    rn,
                    -1,
                    al_wrap((xcl_asx(xcl_ab(w, 15, 7), 7) * wd)),
                    al_wrap((2 * wd)),
                    (1 if al_truthy(ld) else 2),
                    1
                ],
                -1,
                "ldp/stp"
            )
    else:
        return xcl_bad(4, ("unmodeled load/store word 0x" + xcl_hex(w)))

# Advanced SIMD and crypto extension instructions.
def xcl_a64_simd(w: int):
    rd = xcl_avk((w & 31))
    rn = xcl_avk(xcl_ab(w, 5, 5))
    rm = xcl_avk(xcl_ab(w, 16, 5))
    if (al_num_eq((w & 4294904832), 1311246336) and
        (xcl_ab(w, 12, 5) >= 4) and
        (xcl_ab(w, 12, 5) <= 7)):
        return xcl_a4([rd], ([rd, rn] if (xcl_ab(w, 12, 5) < 6) else [rn]), "aes")
    elif (al_num_eq((w & 4292905984), 1577058304) and (xcl_ab(w, 12, 3) <= 6)):
        return xcl_a4([rd], [rd, rn, rm], "sha 3-reg")
    elif al_num_eq((w & 4294966272), 1579681792):
        return xcl_a4([rd], [rn], "sha1h")
    elif (al_num_eq((w & 4294966272), 1579685888) or al_num_eq((w & 4294966272), 1579689984)):
        return xcl_a4([rd], [rd, rn], "sha1su1/sha256su0")
    elif al_num_eq((w & 4292934656), 3462433792):
        return xcl_a4([rd], [rn, rm], "rax1")
    elif (al_num_eq((w & 4292931584), 3462430720) and (xcl_ab(w, 10, 2) <= 2)):
        return xcl_a4([rd], [rd, rn, rm], "sha512 3-reg")
    elif al_num_eq((w & 4294963200), 3468722176):
        return xcl_a4([rd], [rd, rn], "sha512su0")
    elif al_num_eq((w & 4290805760), 3456106496):
        return xcl_a4([rd], [rn, rm, xcl_avk(xcl_ab(w, 10, 5))], "eor3/bcax")
    elif al_num_eq((w & 4292870144), 3464495104):
        return xcl_a4([rd], [rn, rm], "xar")
    elif al_num_eq((w & 2669675520), 236979200):
        return xcl_a64_3same(w, rd, rn, rm)
    elif al_num_eq((w & 2669677568), 236978176):
        o = xcl_ab(w, 12, 4)
        return xcl_a4([rd], (
            [rd, rn, rm]
            if (al_truthy(member(o, [5, 8, 9, 10, 11])) or
                (al_truthy(member(o, [4, 6])) and al_num_eq(xcl_ab(w, 30, 1), 1)))
            else [rn, rm]
        ), "simd 3-diff")
    elif (al_num_eq((w & 2671643648), 236980224) and
        al_num_eq(xcl_ab(w, 12, 5), 31) and
        al_num_eq(xcl_ab(w, 29, 1), 1) and
        (xcl_ab(w, 22, 2) >= 2)):
        return xcl_bad(4, "fsqrt (variable latency)")
    elif al_num_eq((w & 2671643648), 236980224):
        o = xcl_ab(w, 12, 5)
        return xcl_a4([rd], (
            [rd, rn]
            if (al_num_eq(o, 3) or
                al_num_eq(o, 6) or
                (al_truthy(member(o, [18, 20, 22])) and al_num_eq(xcl_ab(w, 30, 1), 1)))
            else [rn]
        ), "simd 2-misc")
    elif al_num_eq((w & 2671643648), 238028800):
        return xcl_a4([rd], [rn], "simd across")
    elif al_num_eq((w & 2682291200), 234882048):
        return xcl_a64_copy(w, rd, rn)
    elif al_num_eq((w & 3219162112), 771751936):
        return xcl_a4([rd], [rn, rm], "ext")
    elif al_num_eq((w & 3206581248), 234883072):
        return xcl_a4([rd], [rn, rm], "zip/uzp/trn")
    elif al_num_eq((w & 3206585344), 234881024):
        return xcl_a4([rd], cons(
            rm,
            xav_append_fast(
                ([rd] if al_num_eq(xcl_ab(w, 12, 1), 1) else None),
                xcl_mapl(
                    (lambda i: xcl_avk((al_wrap((xcl_ab(w, 5, 5) + i)) & 31))),
                    xcl_range(0, al_wrap((1 + xcl_ab(w, 13, 2))), None)
                )
            )
        ), "tbl/tbx")
    elif (al_num_eq((w & 2675966976), 251659264) and al_num_eq(xcl_ab(w, 19, 4), 0)):
        return xcl_a64_modimm(w, rd)
    elif al_num_eq((w & 2675966976), 251659264):
        o = xcl_ab(w, 11, 5)
        u = xcl_ab(w, 29, 1)
        q = xcl_ab(w, 30, 1)
        return xcl_a4([rd], (
            [rd, rn]
            if (al_truthy(member(o, [2, 6, 8])) or
                (al_num_eq(o, 10) and al_num_eq(u, 1)) or
                ((o >= 16) and (o <= 19) and al_num_eq(q, 1)))
            else [rn]
        ), "simd shift-imm")
    else:
        return xcl_bad(4, ("unmodeled SIMD/FP word 0x" + xcl_hex(w)))

# Advanced SIMD three-same: eor v, v (same register) is a zero idiom, orr v, v a move; bsl/bit/bif, mla/mls,
# saba/uaba, fmla/fmls, fmlal/fmlsl (opcode 29, U = 0) and fmlal2/fmlsl2 also read the destination.
def xcl_a64_3same(w: int, rd: int, rn: int, rm: int):
    o = xcl_ab(w, 11, 5)
    u = xcl_ab(w, 29, 1)
    sz = xcl_ab(w, 22, 2)
    if (al_num_eq(o, 31) and al_num_eq(u, 1) and (sz < 2)):
        return xcl_bad(4, "fdiv (variable-latency divide)")
    elif (al_num_eq(o, 3) and al_num_eq(u, 1) and al_num_eq(sz, 0) and al_num_eq(rn, rm)):
        return xcl_pub(4, [rd], 0, "eor zero")
    elif (al_num_eq(o, 3) and al_num_eq(u, 0) and al_num_eq(sz, 2) and al_num_eq(rn, rm)):
        return xcl_ins(4, 1, [rd], [rn], None, -1, "mov")
    elif ((al_num_eq(o, 3) and al_num_eq(u, 1) and (sz > 0)) or
        al_num_eq(o, 15) or
        al_num_eq(o, 18) or
        al_num_eq(o, 25) or
        (al_num_eq(o, 29) and al_num_eq(u, 0))):
        return xcl_a4([rd], [rd, rn, rm], "simd 3-same acc")
    else:
        return xcl_a4([rd], [rn, rm], "simd 3-same")

# Advanced SIMD copy: dup (element / general), ins (general / element), smov, umov.
def xcl_a64_copy(w: int, rd: int, rn: int):
    op = xcl_ab(w, 29, 1)
    i4 = xcl_ab(w, 11, 4)
    gd = (w & 31)
    gn = xcl_ab(w, 5, 5)
    if al_num_eq(op, 1):
        if al_num_eq(xcl_ab(w, 30, 1), 1):
            return xcl_a4([rd], [rd, rn], "ins element")
        else:
            return xcl_bad(4, "unallocated copy")
    elif al_num_eq(i4, 0):
        return xcl_a4([rd], [rn], "dup element")
    elif al_num_eq(i4, 1):
        return xcl_a4([rd], xcl_az(gn), "dup general")
    elif al_num_eq(i4, 3):
        return xcl_a4([rd], cons(rd, xcl_az(gn)), "ins general")
    elif (al_num_eq(i4, 5) or al_num_eq(i4, 7)):
        return xcl_a4(xcl_az(gd), [rn], "umov/smov")
    else:
        return xcl_bad(4, "unmodeled SIMD copy")

# Advanced SIMD modified immediate: orr/bic immediate read the destination; movi/mvni/fmov write a public constant
# (zero when every immediate bit is clear and the form is movi).
def xcl_a64_modimm(w: int, rd: int):
    op = xcl_ab(w, 29, 1)
    cm = xcl_ab(w, 12, 4)
    imm = (al_wrap((xcl_ab(w, 16, 3) << 5)) | xcl_ab(w, 5, 5))
    if (al_num_eq((cm & 1), 1) and (cm < 12)):
        return xcl_a4([rd], [rd], "orr/bic imm")
    else:
        return xcl_pub(
            4,
            [rd],
            (0 if (al_num_eq(imm, 0) and (al_num_eq(op, 0) or al_num_eq(cm, 14))) else -1),
            "movi"
        )

# Synthetic machine-code units (arch hex expect-pass needle): secret branches, secret addresses, divides, missing
# register / stack zeroization, unknown opcodes, calls, literal pools, partial-width writes, verdict loops and their
# zeroized or public twins (an optional fifth element names the leaf policy).
def xcl_unit_cases():
    return [
        ["x86-64", "488b07 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 488b1c06 c3", None, "secret-indexed memory access"],
        ["x86-64", "48f7f9 c3", None, "variable-latency divide"],
        ["x86-64", "f30f6f07 c3", None, "secret left in xmm0"],
        ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 4883c410 c3", None, "stack cells hold secret"],
        ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 f30f7f0424 4883c410 c3", True, ""],
        ["x86-64", "c5fe6f07 660fefc0 c3", None, "ymm0.hi"],
        ["x86-64", "c5fe6f07 c5f877 660fefc0 c3", True, ""],
        ["x86-64", "0f0b c3", None, "unknown opcode"],
        ["x86-64", "488b07 b005 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "c3 0000", None, "possible inline data"],
        ["aarch64", "010040f9 410000b4 c0035fd6 c0035fd6", None, "conditional branch on secret data"],
        ["aarch64", "010040f9 626861f8 c0035fd6", None, "secret-indexed memory access"],
        ["aarch64", "2008c29a c0035fd6", None, "variable-latency divide"],
        ["aarch64", "0000c03d c0035fd6", None, "secret left in v0"],
        [
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f ff430091 c0035fd6",
            None,
            "stack cells hold secret"
        ],
        ["aarch64", "ff4300d1 0000c03d e003803d 00e4006f e003803d ff430091 c0035fd6", True, ""],
        ["aarch64", "41000058 c0035fd6", None, "literal load"],
        ["x86-64", "488b07 30c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 30e4 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 6631c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 28c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 31c0 4885c0 7400 c3", True, ""],
        [
            "x86-64",
            "4881ec00010000 31c9 6681c18000 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4881c400010000 c3",
            None,
            "unbounded offset"
        ],
        ["x86-64", "488b07 660fb6c1 4885c0 7400 c3", None, "conditional branch on secret data"],
        ["x86-64", "488b07 668d4101 4885c0 7400 c3", None, "conditional branch on secret data"],
        [
            "x86-64",
            "4883ec10 48896740 488b4740 488b7708 f30f6f06 f30f7f00 660fefc0 4883c410 c3",
            None,
            "stack pointer stored outside",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "4883ec20 c7042405000000 c744240405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            None,
            "unbounded offset"
        ],
        [
            "x86-64",
            "4883ec20 48c7042405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            True,
            ""
        ],
        [
            "x86-64",
            "488b7708 488b5710 31c9 4531c9 0fb6040e 440fb6040a 4431c0 4c09c8 750d 4883c101 4883f910 72e5 31c0 c3 b801000000 c3",
            None,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        ["x86-64", "488b7708 488b06 488b4e08 4809c8 7400 c3", True, "", "rt_aead_aes128_gcm_hw"],
        ["x86-64", "488b442408 4885c0 7400 c3", None, "stack load above the entry stack pointer"],
        ["x86-64", "488b4424c0 4885c0 7400 c3", None, "conditional branch on secret data"],
        [
            "aarch64",
            "ff4300d1 e10340f9 610000b4 ff430091 c0035fd6 ff430091 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "488b7708 488b06 488b4e08 08c8 7a00 c3",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "488b7708 488b06 488b4e08 09c8 7800 c3",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 740a 48c7042400000000 eb02 eb00 488b0424 4885c0 7400 4883c410 c3",
            None,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 7408 48c7042400000000 488b0424 4885c0 7400 4883c410 c3",
            None,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 7416 48c7042400000000 488b0424 4885c0 7400 4883c410 c3 48c7042401000000 ebe8",
            True,
            ""
        ],
        [
            "aarch64",
            "ff4300d1 610000b4 ff0300f9 02000014 01000014 e20340f9 220000b4 ff430091 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 740d f30f6f07 f30f7f0424 660fefc0 eb00 4883c410 c3",
            None,
            "stack cells hold secret"
        ],
        [
            "aarch64",
            "010440f9 020840f9 030080d2 24686338 45686338 8400054a 840007aa a40000b5 63040091 7f4000f1 23ffff54 c0035fd6 c0035fd6",
            None,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 240000b4 c0035fd6",
            True,
            "",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 8400052a 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 84fc45aa 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000034 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000036 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 400000b4 840005aa 240000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        ["aarch64", "0000c03d 2028a14e c0035fd6", None, "secret left in v0"],
        ["aarch64", "0000c03d 2040a14e c0035fd6", None, "secret left in v0"],
        ["aarch64", "0000c03d 038c65ce 00e4006f c0035fd6", None, "secret left in v3"],
        ["aarch64", "0000c03d 038c65ce 00e4006f 03e4006f c0035fd6", True, ""],
        ["aarch64", "0000c03d 808c65ce c0035fd6", True, ""],
        ["aarch64", "ff831ff8 c0035fd6", None, "outside the allocated frame"],
        ["aarch64", "e10340f9 c0035fd6", None, "outside the allocated frame"],
        ["aarch64", "ff4308d1 212040d3 e06ba13c 00e4006f ff430891 c0035fd6", True, ""],
        [
            "aarch64",
            "010040f9 212040d3 410000b4 c0035fd6 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        ["aarch64", "0b0040f9 610140b9 c0035fd6", None, "secret left in x1", "rt_aead_aes128_ecb_hw"],
        ["aarch64", "0b0040f9 610140b9 010080d2 c0035fd6", True, "", "rt_aead_aes128_ecb_hw"],
        [
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa 280000b4 c0035fd6",
            True,
            "",
            "rt_aead_chacha20_avx2"
        ],
        [
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 1f2003d5 080109aa 280000b4 c0035fd6",
            None,
            "conditional branch on secret data",
            "rt_aead_chacha20_avx2"
        ],
        [
            "aarch64",
            "ff8300d1 0000c03d e003803d e10b8039 00e4006f e003803d ff830091 410000b4 c0035fd6 c0035fd6",
            None,
            "conditional branch on secret data"
        ],
        [
            "aarch64",
            "ff0304d1 021080d2 e20300f9 e1038039 0000c03d e06ba13c 00e4006f e003803d e007803d e00b803d e00f803d e013803d e017803d e01b803d e01f803d e023803d ff030491 c0035fd6",
            None,
            "unbounded offset"
        ],
        [
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e003803d e10b8039 ff430091 410000b4 c0035fd6 c0035fd6",
            True,
            ""
        ],
        [
            "x86-64",
            "4883ec20 48c744240200001000 8b4c2404 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            None,
            "unbounded offset"
        ],
        [
            "x86-64",
            "4883ec20 488b4f08 31c0 4889f7 aa f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            None,
            "stos without rep",
            "rt_aead_aes128_gcm_hw"
        ],
        ["x86-64", "488b07 6651 6658 4885c0 7400 c3", None, "16-bit push"],
        ["x86-64", "488b07 51 6658 4885c0 7400 c3", None, "16-bit pop"],
        ["x86-64", "488b07 50 5c c3", None, "unbalanced stack pointer"],
        ["x86-64", "62e1fe486f07 c5f877 c3", None, "secret left in xmm16"],
        ["x86-64", "62e1fe486f07 62a17d40efc0 c3", True, ""],
        ["x86-64", "62e1fe496f07 c3", None, "unmodeled EVEX"],
        [
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 4881c480000000 c3",
            None,
            "stack cells hold secret"
        ],
        [
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 62f1fe487f842440000000 4881c480000000 c3",
            True,
            ""
        ],
        ["aarch64", "010040f9 20005fd6", None, "unmodeled branch"],
        ["aarch64", "1e0040f9 c0035fd6", None, "secret link register x30"],
        [
            "x86-64",
            "4883ec10 f30f6f07 f30f7f0424 660fefc0 89e0 f30f7f00 4883c410 c3",
            None,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e1030011 2000803d ff430091 c0035fd6",
            None,
            "missing zeroization"
        ],
        [
            "x86-64",
            "4883ec20 4889642410 4889642418 488b442414 f30f6f07 f30f7f0424 660fefc0 f30f7f00 4883c420 c3",
            None,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff8300d1 e1030091 e10b00f9 e2434039 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            None,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff8300d1 e1030091 e17f01a9 e20f40f9 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            None,
            "missing zeroization"
        ],
        ["aarch64", "200040f9 4000c1da 400000b4 c0035fd6 c0035fd6", None, "pointer authentication"],
        ["aarch64", "200040f9 4010c1da 400000b4 c0035fd6 c0035fd6", None, "pointer authentication"],
        ["aarch64", "0000c03d 01e4006f 2068204e 01e4006f c0035fd6", None, "secret left in v0"],
        ["aarch64", "0000c03d 01e4006f 2068204e 00e4006f 01e4006f c0035fd6", True, ""],
        [
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20ec220e 01e4006f 02e4006f c0035fd6",
            None,
            "secret left in v0"
        ],
        [
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20eca20e 01e4006f 02e4006f c0035fd6",
            None,
            "secret left in v0"
        ],
        ["x86-64", "488b07 31c9 660f8500000000 c3", None, "operand-size prefixed"],
        ["x86-64", "66eb00 c3", None, "operand-size prefixed"],
        ["x86-64", "66c3", None, "operand-size prefixed"],
        ["x86-64", "f3c3", True, ""],
        ["x86-64", "31c9 480f8500000000 c3", True, ""],
        ["x86-64", "488b0f 48d3e0 c3", None, "secret variable shift count"],
        ["x86-64", "b903000000 488b07 48d3e0 c3", True, ""],
        ["aarch64", "020040f9 2020c29a c0035fd6", None, "secret variable shift count"],
        ["aarch64", "010040f9 620080d2 2020c29a c0035fd6", True, ""]
    ]

# True when some message of errs contains needle.
def xcl_errs_has(errs, needle: str) -> bool:
    if (errs is None):
        return None
    elif (string_find(head(errs), needle, 0) >= 0):
        return True
    else:
        return xcl_errs_has(tail(errs), needle)

# Run the units: (pair ok-p "<passed>/<total>" or the failing unit).
def xcl_selftest_loop(cases, n: int):
    if (cases is None):
        return cons(True, (str(n) + "/" + str(n)))
    else:
        c = head(cases)
        code = xcl_unhex(nth(1, c), 0, None)
        pol = (xcl_policy(nth(0, c), nth(4, c)) if (xav_list_len(c) > 4) else [2, 0])
        r = xcl_audit(code, 0, al_len(code), 4194304, nth(0, c), "unit", pol)
        ok = (
            al_at(r, 0)
            if al_truthy(nth(2, c))
            else (xcl_errs_has(al_at(r, 1), nth(3, c)) if (not al_truthy(al_at(r, 0))) else None)
        )
        if al_truthy(ok):
            return xcl_selftest_loop(tail(cases), al_wrap((n + 1)))
        else:
            return cons(None, (nth(0, c) + " " + nth(1, c)))

# Leaf auditor and CT jump-table overflow regression self-test entry used by `alien-ir-verify --self-test`.
def xcl_selftest():
    jtbl_ok = (
        al_equal(xcb_digits("1152921504606846975", 0, 0), 1152921504606846975) and
        (
            al_bool((xcb_digits("1152921504606846976", 0, 0) is None)) and
            (
                al_bool((xcb_digits("2305843009213693953", 0, 0) is None)) and
                al_eq(xcb_jtbl_idxs(map_put(map_put({}, "lmap", map_put({}, 1, 10)), "jtbls", [cons("t", ["2305843009213693953"])])), sym("bad"))
            )
        )
    )
    if (not al_truthy(jtbl_ok)):
        return cons(None, "xcb-digits 61-bit overflow wraparound regression")
    elif (not al_truthy(xcb_coord_selftest_ok_p())):
        return cons(None, "xcb 61-bit checked stack-coordinate regression")
    else:
        return xcl_selftest_loop(xcl_unit_cases(), 0)

