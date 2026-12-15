# [Alien pure view (python) | 247 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free.
# local
def xa_chk_i32_lbl(n: int, lbl):
    if ((n >= -2147483648) and (n <= 2147483647)):
        return n
    else:
        raise RuntimeError(("32-bit immediate/disp/rel out of range: " + xa_gas_lbl(lbl)))

# Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail.
def xa_mem_tail_len(base: int, disp: int) -> int:
    bl = (base & 7)
    sib = (1 if al_num_eq(bl, 4) else 0)
    if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))):
        return al_wrap((1 + sib))
    elif ((disp >= -128) and (disp <= 127)):
        return al_wrap((2 + sib))
    else:
        return al_wrap((5 + sib))

# Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0).
def xa_idx_disp(ins: list[Any]) -> int:
    t4 = tail(tail(tail(tail(ins))))
    if pairp(t4):
        return head(t4)
    else:
        return 0

# Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0).
def xa_idx_disp_tail_len(base: int, disp: int) -> int:
    bl = (base & 7)
    if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))):
        return 2
    elif ((disp >= -128) and (disp <= 127)):
        return 3
    else:
        return 6

# Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary.
def xa_align8_pad(n: int) -> int:
    return (al_wrap((0 - n)) & 7)

# Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary.
def xa_align16_pad(n: int) -> int:
    return (al_wrap((0 - n)) & 15)

# Compute bytes (0..31) needed to align an offset up to a 32-byte boundary.
def xa_align32_pad(n: int) -> int:
    return (al_wrap((0 - n)) & 31)

# Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary.
def xa_align64_pad(n: int) -> int:
    return (al_wrap((0 - n)) & 63)

# Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos.
def xa_align_op_pad(ins, pos: int, mask: int) -> int:
    if pairp(tail(ins)):
        return nth(1, ins)
    else:
        return (al_wrap((0 - pos)) & mask)

# Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw).
def xa_inst_size(ins, pos):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, 0):
        return 0
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 261):
        return al_wrap((2 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39):
        return al_wrap((2 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 135):
        return al_wrap(((2 if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)) else 1) + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
    elif al_equal(__xar_case_k, 136):
        return al_wrap(((2 if ((nth(3, ins) >= 8) or (nth(1, ins) >= 8)) else 1) + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 137):
        if (nth(1, ins) >= 8):
            return 4
        else:
            return 3
    elif al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 263):
        return 4
    elif al_equal(__xar_case_k, 138):
        if (nth(1, ins) >= 8):
            return 3
        else:
            return 2
    elif al_equal(__xar_case_k, 207):
        return 3
    elif al_equal(__xar_case_k, 4):
        return xa_movri_size(nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 5):
        return 6
    elif al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234) or al_equal(__xar_case_k, 243):
        return 2
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93):
        return 5
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        return xa_aluri_size(nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 266):
        return xa_add32ri_size(nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 13):
        return xa_testri_size(nth(1, ins), nth(2, ins))
    elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17):
        return 7
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19):
        return al_wrap((1 + xa_reg_hi(nth(1, ins))))
    elif al_equal(__xar_case_k, 20):
        return xa_pushi_size(nth(1, ins))
    elif al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 237):
        return 1
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        return xa_shiftri_size(nth(2, ins))
    elif al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 235) or al_equal(__xar_case_k, 236):
        return 4
    elif al_equal(__xar_case_k, 189):
        return 5
    elif al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 245):
        return al_wrap((3 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
    elif al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 246):
        return al_wrap((3 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
    elif al_equal(__xar_case_k, 41) or al_equal(__xar_case_k, 43) or al_equal(__xar_case_k, 45) or al_equal(__xar_case_k, 188) or al_equal(__xar_case_k, 190) or al_equal(__xar_case_k, 248):
        return al_wrap((2 + xa_idx_disp_tail_len(nth(1, ins), xa_idx_disp(ins))))
    elif al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 247):
        return al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197) or al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
        return xa_xidx_size(ins)
    elif al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 225):
        return 5
    elif al_equal(__xar_case_k, 226):
        return 6
    elif al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 223):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 5
        else:
            return 4
    elif al_equal(__xar_case_k, 220):
        if (nth(1, ins) >= 8):
            return 6
        else:
            return 5
    elif al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47):
        return 8
    elif al_equal(__xar_case_k, 48):
        return al_len(nth(1, ins))
    elif al_equal(__xar_case_k, 49):
        return nth(1, ins)
    elif al_equal(__xar_case_k, 50):
        return xa_align8_pad(pos)
    elif al_equal(__xar_case_k, 51):
        return xa_align16_pad(pos)
    elif al_equal(__xar_case_k, 191):
        return xa_align_op_pad(ins, pos, 31)
    elif al_equal(__xar_case_k, 267):
        return xa_align_op_pad(ins, pos, 63)
    elif al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60):
        return al_wrap((2 + xa_reg_hi(nth(1, ins))))
    elif al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 71):
        return 9
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 74):
        return al_wrap((4 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 73):
        return al_wrap((3 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 77):
        return xa_imm8_or32_size(nth(3, ins))
    elif al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 168):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 5
        else:
            return 4
    elif al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 114):
        tl = xa_mem_tail_len(nth(2, ins), nth(3, ins))
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return al_wrap((4 + tl))
        else:
            return al_wrap((3 + tl))
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 151):
        tl = xa_mem_tail_len(nth(1, ins), nth(2, ins))
        if ((nth(1, ins) >= 8) or (nth(3, ins) >= 8)):
            return al_wrap((4 + tl))
        else:
            return al_wrap((3 + tl))
    elif al_equal(__xar_case_k, 103):
        return 2
    elif al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 186):
        return 3
    elif al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134):
        return al_wrap((4 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
    elif al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128):
        return al_wrap((4 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162):
        return 5
    elif al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 257) or al_equal(__xar_case_k, 258) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 270):
        return 6
    elif al_equal(__xar_case_k, 265):
        return 7
    elif al_equal(__xar_case_k, 120):
        return al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), xa_idx_disp(ins))))
    elif al_equal(__xar_case_k, 140):
        if (nth(2, ins) >= 4):
            return 4
        else:
            return 3
    elif al_equal(__xar_case_k, 141):
        if (nth(1, ins) >= 4):
            return 4
        else:
            return 3
    elif al_equal(__xar_case_k, 142):
        return al_wrap((6 + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 144):
        return al_wrap(((3 if ((nth(1, ins) >= 8) or (nth(3, ins) >= 8)) else 2) + xa_mem_tail_len(nth(1, ins), nth(2, ins))))
    elif al_equal(__xar_case_k, 145):
        if al_num_eq(nth(1, ins), 32):
            return 3
        else:
            return 4
    elif al_equal(__xar_case_k, 148):
        return al_wrap((2 + xa_idx_disp_tail_len(nth(2, ins), nth(5, ins))))
    elif al_equal(__xar_case_k, 150):
        return 13
    elif al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 5
        else:
            return 4
    elif al_equal(__xar_case_k, 180):
        if (nth(1, ins) >= 8):
            return 9
        else:
            return 8
    elif al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 165) or al_equal(__xar_case_k, 166) or al_equal(__xar_case_k, 167) or al_equal(__xar_case_k, 172) or al_equal(__xar_case_k, 173) or al_equal(__xar_case_k, 174) or al_equal(__xar_case_k, 175) or al_equal(__xar_case_k, 176) or al_equal(__xar_case_k, 177) or al_equal(__xar_case_k, 178) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213) or al_equal(__xar_case_k, 214) or al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 256) or al_equal(__xar_case_k, 259) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return 5
    elif al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 202):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 4
        else:
            return 3
    elif al_equal(__xar_case_k, 171):
        return al_wrap((4 + xa_mem_tail_len(nth(2, ins), nth(3, ins))))
    elif al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 239):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 6
        else:
            return 5
    elif al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 262):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 7
        else:
            return 6
    elif al_equal(__xar_case_k, 163):
        if ((nth(1, ins) >= 8) or (nth(2, ins) >= 8)):
            return 3
        else:
            return 2
    elif al_equal(__xar_case_k, 238):
        if (nth(1, ins) >= 8):
            return 3
        else:
            return 2
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 182) or al_equal(__xar_case_k, 244):
        return 3
    else:
        return xa_x64_mir_unknown_err(head(ins))

# Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32).
def xa_pushi_size(imm):
    if al_truthy(xa_i8_fits(imm)):
        return 2
    else:
        return 5

# Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64).
def xa_movri_size(dst, imm):
    if al_truthy(xa_u32_fits(imm)):
        return al_wrap((5 + xa_reg_hi(dst)))
    elif al_truthy(xa_i32_fits(imm)):
        return 7
    else:
        return 10

# Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32.
def xa_testri_size(dst, imm):
    if ((imm >= 0) and (imm <= 127)):
        return xa_testri8_size(dst)
    else:
        return 7

# Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX).
def xa_testri8_size(dst):
    if al_num_eq(dst, 0):
        return 2
    elif (dst <= 3):
        return 3
    else:
        return 4

# Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32.
def xa_imm8_or32_size(imm):
    if al_truthy(xa_i8_fits(imm)):
        return 4
    else:
        return 7

# Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte.
def xa_aluri_size(dst, imm):
    if al_truthy(xa_i8_fits(imm)):
        return 4
    elif al_num_eq(dst, 0):
        return 6
    else:
        return 7

# x86 has an implicit-one immediate shift encoding that omits the count byte.
def xa_shiftri_size(cnt):
    if al_num_eq(cnt, 1):
        return 3
    else:
        return 4

# Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte.
def xa_alu_rr_opcode(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 23):
        return 1
    elif al_equal(__xar_case_k, 25):
        return 9
    elif al_equal(__xar_case_k, 29):
        return 17
    elif al_equal(__xar_case_k, 30):
        return 25
    elif al_equal(__xar_case_k, 26):
        return 33
    elif al_equal(__xar_case_k, 24):
        return 41
    elif al_equal(__xar_case_k, 27):
        return 49
    elif al_equal(__xar_case_k, 22):
        return 57
    elif al_equal(__xar_case_k, 28):
        return 133
    else:
        return 137

# Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7).
def xa_alu_ri_ext(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 11):
        return 0
    elif al_equal(__xar_case_k, 32):
        return 1
    elif al_equal(__xar_case_k, 31):
        return 4
    elif al_equal(__xar_case_k, 12):
        return 5
    elif al_equal(__xar_case_k, 33):
        return 6
    else:
        return 7

# Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7).
def xa_unary_ext(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 62):
        return 2
    elif al_equal(__xar_case_k, 61):
        return 3
    elif al_equal(__xar_case_k, 63):
        return 4
    elif al_equal(__xar_case_k, 64):
        return 5
    elif al_equal(__xar_case_k, 65):
        return 6
    else:
        return 7

# Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7).
def xa_shift_ext(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 34):
        return 4
    elif al_equal(__xar_case_k, 35):
        return 5
    else:
        return 7

# Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation.
def xa_alist_get_val(k, xs):
    if (xs is None):
        return None
    else:
        e = head(xs)
        if al_equal(head(e), k):
            return tail(e)
        else:
            return xa_alist_get_val(k, tail(xs))

# Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`.
def xa_lbl_get_val(lbl, tbl):
    if (tbl is None):
        return None
    elif pairp(tbl):
        return xa_alist_get_val(lbl, tbl)
    else:
        return tbl.get(lbl)

# Resolve a label's virtual address from the symbol table or abort on an undefined label.
def xa_lookup_label(lbl, tbl):
    dst = xa_lbl_get_val(lbl, tbl)
    if (dst is None):
        raise RuntimeError(("Unknown x86 label: " + xa_gas_lbl(lbl)))
    else:
        return dst

# Represent cnt zero-padding bytes compactly as a negative integer run-length chunk.
def xa_push_zeros_raw(cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        return cons(al_wrap((0 - cnt)), acc)

# Push a non-empty raw byte string directly onto the packed machine-code chunk list.
def xa_push_ascii_raw(s, acc):
    if al_num_eq(al_len(s), 0):
        return acc
    else:
        return cons(s, acc)

# Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately.
def xa_enc_rr_word(opc: int, dst: int, src: int) -> int:
    return (216172782126366792 | ((4 if (src >= 8) else 0) | ((1 if (dst >= 8) else 0) | (al_wrap((opc << 8)) | (al_wrap(((src & 7) << 19)) | al_wrap(((dst & 7) << 16)))))))

# Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk.
def xa_enc_movrr_raw(dst, src, acc):
    return cons(xa_enc_rr_word(137, dst, src), acc)

# Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks.
# local
def xa_enc_inst_raw_low(ins, vaddr, lbls, acc):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0):
        return acc
    elif al_equal(__xar_case_k, 1):
        return xa_enc_movrr_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 2):
        return xa_enc_memop_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 3):
        return xa_enc_memop_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 4):
        return xa_enc_movri_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 5):
        return xa_enc_jcc_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 6):
        return xa_enc_jccs_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 7):
        return xa_enc_rel5_raw(233, nth(1, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 8):
        return xa_enc_jmps_raw_to(nth(1, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 9):
        return xa_enc_rel5_raw(232, nth(1, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33):
        return xa_enc_aluri_raw(op, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 13):
        return xa_enc_testri_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 14):
        return xa_enc_memop_raw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 15):
        return xa_enc_ripop_raw(141, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 16):
        return xa_enc_ripop_raw(139, nth(1, ins), nth(2, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 17):
        return xa_enc_ripop_raw(137, nth(2, ins), nth(1, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 18):
        return xa_enc_pushpop_raw(80, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 19):
        return xa_enc_pushpop_raw(88, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 20):
        return xa_enc_pushi_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 21):
        return cons(xa_pk1(195), acc)
    elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
        return xa_enc_alurr_raw(ins, op, acc)
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
        return xa_enc_shiftr_raw(op, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 37):
        return xa_enc_imulrr_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 38):
        return xa_enc_movx_rm_raw(182, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 39):
        return xa_enc_memop_raw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 40):
        return xa_enc_movzx_idx_disp_raw(182, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 41):
        return xa_enc_idxop_disp_raw(0, 136, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 42):
        return xa_enc_idxop_disp_raw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 43):
        return xa_enc_idxop_disp_raw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 44):
        return xa_enc_idxop_disp_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 3, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 45):
        return xa_enc_idxop_disp_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 3, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 46):
        return xa_push_u64_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 47):
        return xa_push_u64_raw(xa_lookup_label(nth(1, ins), lbls), acc)
    elif al_equal(__xar_case_k, 48):
        return xa_push_ascii_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 49):
        return xa_push_zeros_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 50):
        return xa_push_zeros_raw(xa_align8_pad(vaddr), acc)
    elif al_equal(__xar_case_k, 51):
        return xa_push_nops_raw(xa_align16_pad(vaddr), acc)
    elif al_equal(__xar_case_k, 52):
        return cons(xa_pk2(72, 153), acc)
    elif al_equal(__xar_case_k, 53):
        return cons(xa_pk2(15, 5), acc)
    elif al_equal(__xar_case_k, 54):
        return cons(xa_pk2(243, 164), acc)
    elif al_equal(__xar_case_k, 55):
        return cons(xa_pk3(243, 72, 165), acc)
    elif al_equal(__xar_case_k, 56):
        return xa_enc_movrr32_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 57):
        return xa_enc_shiftcl_raw(4, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 58):
        return xa_enc_shiftcl_raw(5, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 59):
        return xa_enc_regff_raw(2, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 60):
        return xa_enc_regff_raw(4, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 67):
        return xa_enc_shiftcl_raw(7, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 68):
        return cons(xa_pk2(15, 49), acc)
    elif al_equal(__xar_case_k, 69):
        return xa_enc_popcnt_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 70):
        return xa_enc_gsop_raw(139, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 71):
        return xa_enc_gsop_raw(137, nth(2, ins), nth(1, ins), acc)
    elif al_equal(__xar_case_k, 72):
        return xa_enc_lock0f_raw(193, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 73):
        return xa_enc_lockxchg_raw(nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 74):
        return xa_enc_lock0f_raw(177, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 75):
        return cons(xa_pk2(243, 144), acc)
    elif al_equal(__xar_case_k, 76):
        return xa_enc_cmovcc_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 77):
        return xa_enc_imulrri_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 78):
        return xa_enc_bsf_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 79):
        return xa_enc_pfx_rexw_xr_raw(102, 110, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66):
        return xa_enc_unary_raw(op, nth(1, ins), acc)
    else:
        return xa_x64_mir_unknown_err(op)

# Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks.
# local
def xa_enc_inst_raw_mid(ins, vaddr, lbls, acc):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 80):
        return xa_enc_pfx_rexw_xr_raw(102, 126, nth(2, ins), nth(1, ins), acc)
    elif al_equal(__xar_case_k, 81):
        return xa_enc_movdquxm_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102):
        return xa_enc_xx_raw(102, (lambda __xar_k: (116 if al_equal(__xar_k, 82) else (235 if al_equal(__xar_k, 83) else (108 if al_equal(__xar_k, 85) else (46 if al_equal(__xar_k, 91) else (88 if al_equal(__xar_k, 99) else (89 if al_equal(__xar_k, 100) else (20 if al_equal(__xar_k, 101) else 21))))))))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 84):
        return xa_enc_pmovmskb_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 117):
        return xa_enc_xx_raw(242, (lambda __xar_k: (88 if al_equal(__xar_k, 86) else (92 if al_equal(__xar_k, 87) else (89 if al_equal(__xar_k, 88) else (94 if al_equal(__xar_k, 89) else (81 if al_equal(__xar_k, 90) else (16 if al_equal(__xar_k, 94) else 90)))))))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 92):
        return xa_enc_pfx_rexw_xr_raw(242, 42, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 93):
        return xa_enc_cvttsd2si_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 114):
        return xa_enc_pfx_xmem_raw((lambda __xar_k: (242 if al_equal(__xar_k, 95) else (102 if al_equal(__xar_k, 97) else 243)))(op), 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 115):
        return xa_enc_pfx_xmem_raw((lambda __xar_k: (242 if al_equal(__xar_k, 96) else (102 if al_equal(__xar_k, 98) else 243)))(op), 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 103):
        return cons(xa_pk2(15, 162), acc)
    elif al_equal(__xar_case_k, 104):
        return cons(xa_pk3(15, 1, 208), acc)
    elif al_equal(__xar_case_k, 105):
        return cons(xa_pk3(197, 248, 119), acc)
    elif al_equal(__xar_case_k, 106):
        return xa_enc_vex_ymem_raw(1, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 107):
        return xa_enc_vex_ymem_raw(1, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 113):
        return xa_enc_vex_yyy_raw(1, 0, (lambda __xar_k: (88 if al_equal(__xar_k, 108) else (89 if al_equal(__xar_k, 109) else 239)))(op), nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 110):
        return xa_enc_vex_rrr_pp_raw(2, 1, 1, (0 if al_equal(nth(4, ins), 0) else 1), 184, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 111):
        return xa_enc_vex_ymem_raw(2, 25, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 112):
        return xa_enc_vextractf128_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119):
        return xa_enc_xx_raw(243, (lambda __xar_k: (90 if al_equal(__xar_k, 116) else (88 if al_equal(__xar_k, 118) else 89)))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 120):
        return xa_enc_idxop_disp_raw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 121):
        return xa_enc_vex_ymem_pp_raw(1, 0, 16, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 122):
        return xa_enc_vex_ymem_pp_raw(1, 0, 17, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 123):
        return xa_enc_vex_yyy_pp_raw(1, 0, 0, 88, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 124):
        return xa_enc_vex_yyy_pp_raw(1, 0, 0, 89, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 125):
        return xa_enc_vex_rrr_pp_raw(2, 1, 0, (0 if al_equal(nth(4, ins), 0) else 1), 184, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 126):
        return xa_enc_vex_ymem_pp_raw(2, 1, 24, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 127):
        return xa_enc_vex_ymem_pp_raw(1, 2, 111, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 128):
        return xa_enc_vex_ymem_pp_raw(1, 2, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 129):
        return xa_enc_vex_yyy_pp_raw(1, 1, 0, 254, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    else:
        return xa_x64_mir_unknown_err(op)

# Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks.
# local
def xa_enc_inst_raw_high(ins, vaddr, lbls, acc):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 135):
        return xa_enc_memop32_raw(139, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 261):
        return xa_enc_memop_raw(1, 99, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 263):
        b = nth(1, ins)
        k = nth(2, ins)
        return cons(
            xa_pk4(xa_rex(1, xa_reg_hi(k), 0, xa_reg_hi(b)), 15, 163, xa_modrm(3, xa_reg_lo(k), xa_reg_lo(b))),
            acc
        )
    elif al_equal(__xar_case_k, 266):
        return xa_enc_add32ri_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 136):
        return xa_enc_memop32_raw(137, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 137):
        return xa_enc_ror32_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 183):
        return xa_enc_ror64_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 182):
        raise RuntimeError("xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object")
    elif al_equal(__xar_case_k, 138):
        return xa_enc_bswap32_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 207):
        return xa_enc_bswap64_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 139):
        return xa_enc_bsr_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 134):
        return xa_enc_vex_ymem_pp_raw(1, 0, 90, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 130):
        return xa_enc_vex_yyy_pp_raw(2, 1, 0, 64, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 131):
        return xa_enc_vex_yyy_pp_raw(1, 1, 0, 116, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 132):
        return xa_enc_vex_yy_pp_raw(1, 1, 215, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 133):
        return xa_enc_vex_yy_pp_raw(2, 1, 120, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 140):
        return xa_enc_setcc_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 141):
        return xa_enc_movzx_rb_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 142):
        return xa_enc_mov_mi64_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 143):
        return xa_enc_movx_rm_raw(191, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 144):
        return xa_enc_mov_mr16_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 145):
        return xa_enc_movsx_rr_raw(nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 148):
        return xa_enc_idxop_disp_raw(1, 141, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
    elif al_equal(__xar_case_k, 150):
        return xa_enc_mov_gsi64_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 151):
        return xa_enc_pfx_xmem_raw(243, 127, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 179) or al_equal(__xar_case_k, 181) or al_equal(__xar_case_k, 192) or al_equal(__xar_case_k, 193) or al_equal(__xar_case_k, 194) or al_equal(__xar_case_k, 195) or al_equal(__xar_case_k, 199) or al_equal(__xar_case_k, 201) or al_equal(__xar_case_k, 203) or al_equal(__xar_case_k, 204) or al_equal(__xar_case_k, 205) or al_equal(__xar_case_k, 206) or al_equal(__xar_case_k, 208) or al_equal(__xar_case_k, 209):
        return xa_enc_xx_raw(102, (lambda __xar_k: (111 if al_equal(__xar_k, 152) else (109 if al_equal(__xar_k, 153) else (254 if al_equal(__xar_k, 154) else (239 if al_equal(__xar_k, 168) else (252 if al_equal(__xar_k, 179) else (100 if al_equal(__xar_k, 181) else (212 if al_equal(__xar_k, 192) else (251 if al_equal(__xar_k, 193) else (92 if al_equal(__xar_k, 194) else (219 if al_equal(__xar_k, 195) else (250 if al_equal(__xar_k, 199) else (93 if al_equal(__xar_k, 201) else (95 if al_equal(__xar_k, 203) else (102 if al_equal(__xar_k, 204) else (244 if al_equal(__xar_k, 205) else (98 if al_equal(__xar_k, 206) else (94 if al_equal(__xar_k, 208) else 81))))))))))))))))))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 169) or al_equal(__xar_case_k, 170) or al_equal(__xar_case_k, 198) or al_equal(__xar_case_k, 200) or al_equal(__xar_case_k, 202):
        return xa_enc_0f_xx_raw((lambda __xar_k: (88 if al_equal(__xar_k, 169) else (89 if al_equal(__xar_k, 170) else (92 if al_equal(__xar_k, 198) else (93 if al_equal(__xar_k, 200) else 95)))))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 240) or al_equal(__xar_case_k, 241) or al_equal(__xar_case_k, 242):
        return xa_enc_0f38_xx_raw((lambda __xar_k: (203 if al_equal(__xar_k, 158) else (204 if al_equal(__xar_k, 159) else (205 if al_equal(__xar_k, 160) else (200 if al_equal(__xar_k, 240) else (201 if al_equal(__xar_k, 241) else 202))))))(op), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 155):
        return xa_enc_xxi_raw(102, 112, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 156):
        return xa_enc_pfx_0f38_xx_raw(102, 0, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 157):
        return xa_enc_pfx_0f3a_xxi_raw(102, 15, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 262):
        return xa_enc_pfx_0f3a_xxi_raw(102, 11, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 239):
        return xa_enc_0f3a_xxi_raw(204, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 243):
        return cons(xa_pk2(243, 170), acc)
    elif al_equal(__xar_case_k, 244):
        return cons(xa_pk3(243, 72, 171), acc)
    elif al_equal(__xar_case_k, 245):
        return xa_enc_movx_rm_raw(183, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 246):
        return xa_enc_movzx_idx_disp_raw(183, nth(1, ins), nth(2, ins), nth(3, ins), xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 247):
        return xa_enc_idxop_disp_raw(0, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 248):
        return xa_enc_idxop_disp_raw(0, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 161):
        return xa_enc_vex_rrr_pp_raw(2, 1, 1, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 162):
        return xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 185, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 163):
        return xa_enc_xorrr32_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 164):
        return xa_enc_vex_yy_pp_raw(1, 1, 40, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 165):
        return xa_enc_vex_yy_pp_raw(2, 1, 25, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 166):
        return xa_enc_vex_yy_pp_raw(2, 1, 24, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 167):
        return xa_enc_vex_yy_pp_raw(1, 0, 90, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 171):
        return xa_enc_vex_ymem_pp_raw(2, 1, 37, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 172):
        return xa_enc_vex_yyy_pp_raw(1, 1, 0, 212, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 173):
        return xa_enc_vex_yy_pp_raw(2, 1, 37, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 174):
        return xa_enc_vex_yyy_pp_raw(1, 1, 0, 235, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 175):
        return xa_enc_vex_yyy_raw(2, 1, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 176):
        return xa_enc_vex_yyy_pp_raw(2, 1, 0, 168, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 177):
        return xa_enc_gsbase_raw(1, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 178):
        return xa_enc_gsbase_raw(3, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 180):
        return xa_enc_movdqu_xrip_raw(nth(1, ins), nth(2, ins), vaddr, lbls, acc)
    elif al_equal(__xar_case_k, 184):
        return xa_enc_xx_raw(242, 93, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 185):
        return xa_enc_xx_raw(242, 95, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 212):
        return xa_enc_vex_yyy_raw(1, 0, 92, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 213):
        return xa_enc_vex_yyy_raw(1, 0, 94, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 214):
        return xa_enc_vex_yy_pp_raw(1, 1, 81, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 186):
        return xa_enc_fence_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 187):
        return xa_enc_idxop_disp_raw(1, 139, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 188):
        return xa_enc_idxop_disp_raw(1, 137, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 196):
        return xa_enc_pfx_xidx_raw(242, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
    elif al_equal(__xar_case_k, 197):
        return xa_enc_pfx_xidx_raw(243, 16, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
    elif al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
        return xa_enc_vsib_raw(ins, acc)
    elif al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216) or al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 220) or al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 223) or al_equal(__xar_case_k, 224) or al_equal(__xar_case_k, 225) or al_equal(__xar_case_k, 226):
        return xa_enc_fpx_raw(op, ins, acc)
    elif al_equal(__xar_case_k, 227) or al_equal(__xar_case_k, 229) or al_equal(__xar_case_k, 230) or al_equal(__xar_case_k, 232) or al_equal(__xar_case_k, 237):
        return cons(
            xa_pk1((lambda __xar_k: (236 if al_equal(__xar_k, 227) else (237 if al_equal(__xar_k, 229) else (238 if al_equal(__xar_k, 230) else (239 if al_equal(__xar_k, 232) else 244)))))(op)),
            acc
        )
    elif al_equal(__xar_case_k, 228) or al_equal(__xar_case_k, 231) or al_equal(__xar_case_k, 233) or al_equal(__xar_case_k, 234):
        return cons(
            (lambda __xar_k: (xa_pk2(102, 237) if al_equal(__xar_k, 228) else (xa_pk2(102, 239) if al_equal(__xar_k, 231) else (xa_pk2(15, 50) if al_equal(__xar_k, 233) else xa_pk2(15, 48)))))(op),
            acc
        )
    elif al_equal(__xar_case_k, 235):
        r = xa_chk_reg16(nth(1, ins), "rdrand")
        return cons(xa_pk4((72 | xa_reg_hi(r)), 15, 199, (240 | (r & 7))), acc)
    elif al_equal(__xar_case_k, 236):
        r = xa_chk_reg16(nth(1, ins), "rdseed")
        return cons(xa_pk4((72 | xa_reg_hi(r)), 15, 199, (248 | (r & 7))), acc)
    elif al_equal(__xar_case_k, 238):
        return xa_enc_div32_raw(nth(1, ins), acc)
    elif al_equal(__xar_case_k, 189):
        return xa_enc_tzcnt_raw(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 191):
        return xa_push_nops_raw(xa_align_op_pad(ins, vaddr, 31), acc)
    elif al_equal(__xar_case_k, 267):
        return xa_push_nops_raw(xa_align_op_pad(ins, vaddr, 63), acc)
    elif al_equal(__xar_case_k, 190):
        return xa_enc_idxop_disp_raw(1, xa_alu_rr_opcode(nth(5, ins)), nth(3, ins), nth(1, ins), nth(2, ins), 0, nth(4, ins), acc)
    else:
        return xa_x64_mir_unknown_err(op)

# Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
# Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
def xa_enc_fence_raw(k, acc):
    if al_num_eq(k, 0):
        return cons(xa_pk3(15, 174, 232), acc)
    elif al_num_eq(k, 1):
        return cons(xa_pk3(15, 174, 248), acc)
    elif al_num_eq(k, 2):
        return cons(xa_pk3(15, 174, 240), acc)
    else:
        raise RuntimeError(("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): " + str(k)))

# Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks.
def xa_enc_inst_raw(ins, vaddr, lbls, acc):
    op = head(ins)
    if (op < 80):
        return xa_enc_inst_raw_low(ins, vaddr, lbls, acc)
    elif (op < 130):
        return xa_enc_inst_raw_mid(ins, vaddr, lbls, acc)
    elif (((op >= 249) and (op <= 260)) or
        al_num_eq(op, 264) or
        al_num_eq(op, 265) or
        ((op >= 268) and (op <= 272))):
        return xa_enc_avx2_int_raw(op, ins, acc)
    else:
        return xa_enc_inst_raw_high(ins, vaddr, lbls, acc)

# Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1).
# local
def xa_chk_u1(n, what):
    if (numberp(n) and (not f64p(n)) and (al_num_eq(n, 0) or al_num_eq(n, 1))):
        return n
    else:
        raise RuntimeError(("Invalid 0..1 lane immediate in " + what + ": " + str(n)))

# Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272.
def xa_enc_avx2_int_raw(op, ins, acc):
    d = xa_chk_reg16(nth(1, ins), "avx2-int")
    s = xa_chk_reg16(nth(2, ins), "avx2-int")
    __xar_case_k = op
    if al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269):
        return xa_enc_vex_yyy_pp_raw(1, 1, 0, (lambda __xar_k: (251 if al_equal(__xar_k, 249) else (219 if al_equal(__xar_k, 250) else (244 if al_equal(__xar_k, 251) else (100 if al_equal(__xar_k, 268) else (102 if al_equal(__xar_k, 269) else 108))))))(op), d, s, xa_chk_reg16(nth(3, ins), "avx2-int"), acc)
    elif al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254):
        b1 = xa_vex_b1(0, xa_reg_hi(s), 1)
        b2 = xa_vex_b2_pp(0, d, 1, 1)
        mrm = xa_modrm(3, (2 if al_num_eq(op, 253) else 6), xa_reg_lo(s))
        ib = xa_chk_u8(nth(3, ins), "vpsrlq/vpsllq")
        return cons(xa_pk6(196, b1, b2, 115, mrm, ib), acc)
    elif al_equal(__xar_case_k, 255):
        b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s), 1)
        b2 = xa_vex_b2_pp(0, 0, 1, 1)
        mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
        ib = xa_chk_u8(nth(3, ins), "vpshufd")
        return cons(xa_pk6(196, b1, b2, 112, mrm, ib), acc)
    elif al_equal(__xar_case_k, 256):
        return xa_enc_vex_yy_pp_raw(2, 1, 89, d, s, acc)
    elif al_equal(__xar_case_k, 257):
        s2 = xa_chk_reg16(nth(3, ins), "vinserti128")
        ib = xa_chk_u1(nth(4, ins), "vinserti128")
        b1 = xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), 3)
        b2 = xa_vex_b2_pp(0, s, 1, 1)
        mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2))
        return cons(xa_pk6(196, b1, b2, 56, mrm, ib), acc)
    elif al_equal(__xar_case_k, 258):
        ib = xa_chk_u1(nth(3, ins), "vextracti128")
        b1 = xa_vex_b1(xa_reg_hi(s), xa_reg_hi(d), 3)
        b2 = xa_vex_b2_pp(0, 0, 1, 1)
        mrm = xa_modrm(3, xa_reg_lo(s), xa_reg_lo(d))
        return cons(xa_pk6(196, b1, b2, 57, mrm, ib), acc)
    elif al_equal(__xar_case_k, 259):
        return xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 110, d, 0, s, acc)
    elif al_equal(__xar_case_k, 260):
        return xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 126, s, 0, d, acc)
    elif al_equal(__xar_case_k, 264):
        s2 = xa_chk_reg16(nth(3, ins), "vpmullq")
        b1 = (82 | (al_wrap((al_wrap((1 - xa_reg_hi(d))) << 7)) | al_wrap((al_wrap((1 - xa_reg_hi(s2))) << 5))))
        return cons(
            xa_pk6(
                98,
                b1,
                (133 | al_wrap((al_wrap((15 - s)) << 3))),
                40,
                64,
                xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2))
            ),
            acc
        )
    elif al_equal(__xar_case_k, 265):
        ib = xa_chk_u8(nth(3, ins), "vprolq")
        b1 = (209 | al_wrap((al_wrap((1 - xa_reg_hi(s))) << 5)))
        return cons(
            xa_pk1(ib),
            cons(
                xa_pk6(98, b1, (133 | al_wrap((al_wrap((15 - d)) << 3))), 40, 114, xa_modrm(3, 1, xa_reg_lo(s))),
                acc
            )
        )
    elif al_equal(__xar_case_k, 270):
        s2 = xa_chk_reg16(nth(3, ins), "vcmppd")
        ib = nth(4, ins)
        if (numberp(ib) and (not f64p(ib)) and (ib >= 0) and (ib <= 31)):
            return cons(
                xa_pk6(
                    196,
                    xa_vex_b1(xa_reg_hi(d), xa_reg_hi(s2), 1),
                    xa_vex_b2_pp(0, s, 1, 1),
                    194,
                    xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s2)),
                    ib
                ),
                acc
            )
        else:
            raise RuntimeError(("vcmppd: predicate imm8 out of range 0..31: " + str(ib)))
    elif al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return xa_enc_vex_yy_pp_raw(1, (0 if al_num_eq(op, 271) else 1), 80, d, s, acc)
    else:
        return xa_x64_mir_unknown_err(op)

# Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS.
def xa_gas_avx2_int(op, ins):
    d = xa_chk_reg16(nth(1, ins), "avx2-int")
    s = xa_chk_reg16(nth(2, ins), "avx2-int")
    __xar_case_k = op
    if al_equal(__xar_case_k, 249) or al_equal(__xar_case_k, 250) or al_equal(__xar_case_k, 251) or al_equal(__xar_case_k, 252) or al_equal(__xar_case_k, 264) or al_equal(__xar_case_k, 268) or al_equal(__xar_case_k, 269):
        return xa_gas_yyy(
            (lambda __xar_k: ("  vpsubq " if al_equal(__xar_k, 249) else ("  vpand " if al_equal(__xar_k, 250) else ("  vpmuludq " if al_equal(__xar_k, 251) else ("  vpmullq " if al_equal(__xar_k, 264) else ("  vpcmpgtb " if al_equal(__xar_k, 268) else ("  vpcmpgtd " if al_equal(__xar_k, 269) else "  vpunpcklqdq ")))))))(op),
            d,
            s,
            xa_chk_reg16(nth(3, ins), "avx2-int")
        )
    elif al_equal(__xar_case_k, 253) or al_equal(__xar_case_k, 254) or al_equal(__xar_case_k, 255) or al_equal(__xar_case_k, 265):
        return xa_cat5(
            (lambda __xar_k: ("  vpsrlq " if al_equal(__xar_k, 253) else ("  vpsllq " if al_equal(__xar_k, 254) else ("  vprolq " if al_equal(__xar_k, 265) else "  vpshufd "))))(op),
            xa_ymm_name(d),
            ", ",
            xa_ymm_name(s),
            xa_cat3(", ", str(xa_chk_u8(nth(3, ins), "avx2-int")), "\n")
        )
    elif al_equal(__xar_case_k, 256):
        return xa_cat5("  vpbroadcastq ", xa_ymm_name(d), ", ", xa_xmm_name(s), "\n")
    elif al_equal(__xar_case_k, 257):
        return xa_cat5(
            "  vinserti128 ",
            xa_ymm_name(d),
            ", ",
            xa_ymm_name(s),
            xa_cat5(
                ", ",
                xa_xmm_name(xa_chk_reg16(nth(3, ins), "vinserti128")),
                ", ",
                str(xa_chk_u1(nth(4, ins), "vinserti128")),
                "\n"
            )
        )
    elif al_equal(__xar_case_k, 258):
        return xa_cat5(
            "  vextracti128 ",
            xa_xmm_name(d),
            ", ",
            xa_ymm_name(s),
            xa_cat3(", ", str(xa_chk_u1(nth(3, ins), "vextracti128")), "\n")
        )
    elif al_equal(__xar_case_k, 259):
        return xa_cat5("  vmovq ", xa_xmm_name(d), ", ", xa_reg_name(s), "\n")
    elif al_equal(__xar_case_k, 260):
        return xa_cat5("  vmovq ", xa_reg_name(d), ", ", xa_xmm_name(s), "\n")
    elif al_equal(__xar_case_k, 270):
        ib = nth(4, ins)
        if (numberp(ib) and (not f64p(ib)) and (ib >= 0) and (ib <= 31)):
            return xa_cat5(
                "  vcmppd ",
                xa_ymm_name(d),
                ", ",
                xa_ymm_name(s),
                xa_cat5(", ", xa_ymm_name(xa_chk_reg16(nth(3, ins), "vcmppd")), ", ", str(ib), "\n")
            )
        else:
            raise RuntimeError(("vcmppd: predicate imm8 out of range 0..31: " + str(ib)))
    elif al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        return xa_cat5(
            ("  vmovmskps " if al_num_eq(op, 271) else "  vmovmskpd "),
            xa_reg32_name(d),
            ", ",
            xa_ymm_name(s),
            "\n"
        )
    else:
        return xa_x64_mir_unknown_err(op)

# Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r.
def xa_enc_gsbase_raw(ext, r, acc):
    return cons(xa_pk5(243, xa_rex_b(xa_reg_hi(r)), 15, 174, xa_modrm(3, ext, xa_reg_lo(r))), acc)

# Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8.
def xa_enc_jmps_raw_to(lbl, vaddr, lbls, acc):
    dst = xa_lookup_label(lbl, lbls)
    nxt = al_wrap((vaddr + 2))
    rel = al_wrap((dst - nxt))
    if (xa_i8_fits(rel) is None):
        raise RuntimeError(("Short jmp out of range: " + xa_gas_lbl(lbl)))
    else:
        return cons(xa_pk2(235, rel), acc)

# Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8.
def xa_enc_jccs_raw(cc, lbl, vaddr, lbls, acc):
    ccnum = xa_cc_code(cc)
    dst = xa_lookup_label(lbl, lbls)
    nxt = al_wrap((vaddr + 2))
    rel = al_wrap((dst - nxt))
    if (xa_i8_fits(rel) is None):
        raise RuntimeError(("Short jcc out of range: " + xa_gas_lbl(lbl)))
    else:
        opc = al_wrap((112 + ccnum))
        return cons(xa_pk2(opc, rel), acc)

# Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address.
def xa_enc_rel5_dst(opc, lbl, dst, vaddr, acc):
    nxt = al_wrap((vaddr + 5))
    rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl)
    return cons((360287970189639680 | (opc | al_wrap(((rel & 4294967295) << 8)))), acc)

# Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr.
def xa_enc_rel5_raw(opc, lbl, vaddr, lbls, acc):
    return xa_enc_rel5_dst(opc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)

# Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address.
def xa_enc_jcc_dst(cc, lbl, dst, vaddr, acc):
    ccnum = xa_cc_code(cc)
    nxt = al_wrap((vaddr + 6))
    rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl)
    return cons(
        (432345564227567631 | (al_wrap((al_wrap((128 + ccnum)) << 8)) | al_wrap(((rel & 4294967295) << 16)))),
        acc
    )

# Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr.
def xa_enc_jcc_raw(cc, lbl, vaddr, lbls, acc):
    return xa_enc_jcc_dst(cc, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)

# Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM).
def xa_enc_movrr32_raw(dst, src, acc):
    rex = xa_rex(0, xa_reg_hi(src), 0, xa_reg_hi(dst))
    mrm = xa_modrm(3, xa_reg_lo(src), xa_reg_lo(dst))
    return cons(xa_pk3(rex, 137, mrm), acc)

# Emit a 32-bit XOR with only the REX bits needed to address extended registers.
def xa_enc_xorrr32_raw(dst, src, acc):
    r = xa_reg_hi(src)
    b = xa_reg_hi(dst)
    mrm = xa_modrm(3, xa_reg_lo(src), xa_reg_lo(dst))
    if al_num_eq((r | b), 0):
        return cons(xa_pk2(49, mrm), acc)
    else:
        return cons(xa_pk3(xa_rex(0, r, 0, b), 49, mrm), acc)

# Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits.
def xa_chk_reg16(r, what):
    if (numberp(r) and (not f64p(r)) and (r >= 0) and (r <= 15)):
        return r
    else:
        raise RuntimeError((what + ": register out of range 0..15: " + str(r)))

# 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
# Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
def xa_enc_ror32_raw(dst, cnt, acc):
    d = xa_chk_reg16(dst, "ror-ri32")
    mrm = xa_modrm(3, 1, xa_reg_lo(d))
    c = xa_chk_shift(cnt)
    if al_num_eq(xa_reg_hi(d), 1):
        return cons(xa_pk4(65, 193, mrm, c), acc)
    else:
        return cons(xa_pk3(193, mrm, c), acc)

# Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom.
def xa_enc_ror64_raw(dst, cnt, acc):
    d = xa_chk_reg16(dst, "ror-ri64")
    mrm = xa_modrm(3, 1, xa_reg_lo(d))
    if ((cnt >= 0) and (cnt <= 63)):
        return cons(xa_pk4(xa_rex(1, 0, 0, xa_reg_hi(d)), 193, mrm, cnt), acc)
    else:
        raise RuntimeError(("ror-ri64: rotate count out of range 0..63: " + str(cnt)))

# Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions.
def xa_enc_bswap32_raw(dst, acc):
    d = xa_chk_reg16(dst, "bswap32")
    if al_num_eq(xa_reg_hi(d), 1):
        return cons(xa_pk3(65, 15, al_wrap((200 + xa_reg_lo(d)))), acc)
    else:
        return cons(xa_pk2(15, al_wrap((200 + xa_reg_lo(d)))), acc)

# Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions.
def xa_enc_bswap64_raw(dst, acc):
    d = xa_chk_reg16(dst, "bswap64")
    return cons(xa_pk3(al_wrap((72 + xa_reg_hi(d))), 15, al_wrap((200 + xa_reg_lo(d)))), acc)

# mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15
def xa_enc_memop32_raw(opc, r, base, disp, acc):
    rr = xa_chk_reg16(r, "mov r32,[m]")
    bb = xa_chk_reg16(base, "mov r32,[m]")
    if (al_num_eq(xa_reg_hi(rr), 0) and al_num_eq(xa_reg_hi(bb), 0)):
        return xa_enc_memop32_nr(opc, rr, bb, disp, acc)
    else:
        return xa_enc_memop_raw(0, opc, rr, bb, disp, acc)

# Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi.
def xa_enc_memop32_nr(opc, r, base, disp, acc):
    rl = xa_reg_lo(r)
    bl = xa_reg_lo(base)
    hassib = al_equal(bl, 4)
    if (al_equal(disp, 0) and (not al_equal(bl, 5))):
        if al_truthy(hassib):
            return cons(xa_pk3(opc, xa_modrm(0, rl, bl), 36), acc)
        else:
            return cons(xa_pk2(opc, xa_modrm(0, rl, bl)), acc)
    elif al_truthy(xa_i8_fits(disp)):
        if al_truthy(hassib):
            return cons(xa_pk4(opc, xa_modrm(1, rl, bl), 36, disp), acc)
        else:
            return cons(xa_pk3(opc, xa_modrm(1, rl, bl), disp), acc)
    else:
        d32 = xa_chk_i32(disp, "mem32")
        if al_truthy(hassib):
            return cons(xa_pk1_u32(36, d32), cons(xa_pk2(opc, xa_modrm(2, rl, bl)), acc))
        else:
            return cons(xa_pk2_u32(opc, xa_modrm(2, rl, bl), d32), acc)

# Validate that a 32-bit rotate immediate lies in 0..31 before encoding.
def xa_chk_shift(n):
    if ((n >= 0) and (n <= 31)):
        return n
    else:
        raise RuntimeError(("ror-ri32: rotate count out of range 0..31: " + str(n)))

# Encode 64-bit variable shift by cl (REX.W 0xD3 /ext).
def xa_enc_shiftcl_raw(ext, dst, acc):
    rex = xa_rex(1, 0, 0, xa_reg_hi(dst))
    mrm = xa_modrm(3, ext, xa_reg_lo(dst))
    return cons(xa_pk3(rex, 211, mrm), acc)

# Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15.
def xa_enc_pushpop_raw(baseop, r, acc):
    opb = al_wrap((baseop + xa_reg_lo(r)))
    if al_num_eq(xa_reg_hi(r), 1):
        return cons(xa_pk2(65, opb), acc)
    else:
        return cons(xa_pk1(opb), acc)

# Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32.
def xa_enc_pushi_raw(imm, acc):
    if al_truthy(xa_i8_fits(imm)):
        return cons(xa_pk2(106, imm), acc)
    else:
        return cons(xa_pk1_u32(104, xa_chk_i32(imm, "push-i")), acc)

# Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15.
def xa_enc_regff_raw(ext, r, acc):
    mrm = xa_modrm(3, ext, xa_reg_lo(r))
    if al_num_eq(xa_reg_hi(r), 1):
        return cons(xa_pk3(65, 255, mrm), acc)
    else:
        return cons(xa_pk2(255, mrm), acc)

# Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM).
def xa_enc_cmovcc_raw(cc, dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    opc2 = (64 + xa_cc_code(cc))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk4(rex, 15, opc2, mrm), acc)

# Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32).
def xa_enc_imulrri_raw(dst, src, imm, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    if al_truthy(xa_i8_fits(imm)):
        return cons(xa_pk4(rex, 107, mrm, imm), acc)
    else:
        return cons(xa_pk3_u32(rex, 105, mrm, xa_chk_i32(imm, "imul-rri")), acc)

# Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts.
def xa_enc_bsf_raw(dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk4(rex, 15, 188, mrm), acc)

# Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
# so the backend only selects it for an `l.ctz` operand proven nonzero.
def xa_enc_tzcnt_raw(dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk5(243, rex, 15, 188, mrm), acc)

# Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ.
def xa_enc_bsr_raw(dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk4(rex, 15, 189, mrm), acc)

# Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd).
def xa_enc_pfx_rexw_xr_raw(pfx, opc2, xmm, gpr, acc):
    rex = xa_rex(1, xa_reg_hi(xmm), 0, xa_reg_hi(gpr))
    mrm = xa_modrm(3, xa_reg_lo(xmm), xa_reg_lo(gpr))
    return cons(xa_pk5(pfx, rex, 15, opc2, mrm), acc)

# Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX.
def xa_enc_pfx_xmem_raw(pfx, opc2, xmm, base, disp, acc):
    x = xa_chk_reg16(xmm, "pfx-xmem")
    b = xa_chk_reg16(base, "pfx-xmem")
    xhi = xa_reg_hi(x)
    bhi = xa_reg_hi(b)
    xlo = xa_reg_lo(x)
    blo = xa_reg_lo(b)
    a1 = (
        cons(xa_pk4(pfx, xa_rex(0, xhi, 0, bhi), 15, opc2), acc)
        if (al_num_eq(xhi, 1) or al_num_eq(bhi, 1))
        else cons(xa_pk3(pfx, 15, opc2), acc)
    )
    return xa_enc_mem_tail_raw(xlo, blo, disp, a1)

# Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]).
def xa_enc_movdquxm_raw(xmm, base, disp, acc):
    return xa_enc_pfx_xmem_raw(243, 111, xmm, base, disp, acc)

# Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX.
def xa_enc_xx_raw(pfx, opc2, xdst, xsrc, acc):
    d = xa_chk_reg16(xdst, "xx")
    s = xa_chk_reg16(xsrc, "xx")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk5(pfx, xa_rex(0, dhi, 0, shi), 15, opc2, mrm), acc)
    else:
        return cons(xa_pk4(pfx, 15, opc2, mrm), acc)

# Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions.
def xa_chk_u8(n, what):
    if (numberp(n) and (not f64p(n)) and (n >= 0) and (n <= 255)):
        return n
    else:
        raise RuntimeError(("Invalid u8 immediate in " + what + ": " + str(n)))

# Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8).
def xa_enc_xxi_raw(pfx, opc2, xdst, xsrc, imm8, acc):
    d = xa_chk_reg16(xdst, "xxi")
    s = xa_chk_reg16(xsrc, "xxi")
    ib = xa_chk_u8(imm8, "xxi")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, opc2, mrm, ib), acc)
    else:
        return cons(xa_pk5(pfx, 15, opc2, mrm, ib), acc)

# Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM).
def xa_enc_pfx_0f38_xx_raw(pfx, opc3, xdst, xsrc, acc):
    d = xa_chk_reg16(xdst, "pfx-0f38")
    s = xa_chk_reg16(xsrc, "pfx-0f38")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
    else:
        return cons(xa_pk5(pfx, 15, 56, opc3, mrm), acc)

# Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8).
def xa_enc_pfx_0f3a_xxi_raw(pfx, opc3, xdst, xsrc, imm8, acc):
    d = xa_chk_reg16(xdst, "pfx-0f3a")
    s = xa_chk_reg16(xsrc, "pfx-0f3a")
    ib = xa_chk_u8(imm8, "pfx-0f3a")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk1(ib), cons(xa_pk6(pfx, xa_rex(0, dhi, 0, shi), 15, 58, opc3, mrm), acc))
    else:
        return cons(xa_pk6(pfx, 15, 58, opc3, mrm, ib), acc)

# Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
def xa_enc_0f38_xx_raw(opc3, xdst, xsrc, acc):
    d = xa_chk_reg16(xdst, "0f38-xx")
    s = xa_chk_reg16(xsrc, "0f38-xx")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk5(xa_rex(0, dhi, 0, shi), 15, 56, opc3, mrm), acc)
    else:
        return cons(xa_pk4(15, 56, opc3, mrm), acc)

# Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4).
def xa_enc_0f3a_xxi_raw(opc3, xdst, xsrc, imm8, acc):
    d = xa_chk_reg16(xdst, "0f3a-xxi")
    s = xa_chk_reg16(xsrc, "0f3a-xxi")
    ib = xa_chk_u8(imm8, "0f3a-xxi")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk6(xa_rex(0, dhi, 0, shi), 15, 58, opc3, mrm, ib), acc)
    else:
        return cons(xa_pk5(15, 58, opc3, mrm, ib), acc)

# Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps).
def xa_enc_0f_xx_raw(opc2, xdst, xsrc, acc):
    d = xa_chk_reg16(xdst, "0f-xx")
    s = xa_chk_reg16(xsrc, "0f-xx")
    dhi = xa_reg_hi(d)
    shi = xa_reg_hi(s)
    mrm = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(s))
    if (al_num_eq(dhi, 1) or al_num_eq(shi, 1)):
        return cons(xa_pk4(xa_rex(0, dhi, 0, shi), 15, opc2, mrm), acc)
    else:
        return cons(xa_pk3(15, opc2, mrm), acc)

# Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits.
def xa_enc_pmovmskb_raw(gpr, xsrc, acc):
    ghi = xa_reg_hi(gpr)
    xhi = xa_reg_hi(xsrc)
    mrm = xa_modrm(3, xa_reg_lo(gpr), xa_reg_lo(xsrc))
    if (al_num_eq(ghi, 1) or al_num_eq(xhi, 1)):
        return cons(xa_pk5(102, xa_rex(0, ghi, 0, xhi), 15, 215, mrm), acc)
    else:
        return cons(xa_pk4(102, 15, 215, mrm), acc)

# Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM).
def xa_enc_cvttsd2si_raw(gpr, xmm, acc):
    rex = xa_rex(1, xa_reg_hi(gpr), 0, xa_reg_hi(xmm))
    mrm = xa_modrm(3, xa_reg_lo(gpr), xa_reg_lo(xmm))
    return cons(xa_pk5(242, rex, 15, 44, mrm), acc)

# Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension.
def xa_vex_b1(r, b, m5):
    return ((al_wrap((al_wrap((1 - r)) << 7)) | 64) | (al_wrap((al_wrap((1 - b)) << 5)) | m5))

# Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA.
def xa_vex_b2_pp(w, vreg, l, pp):
    return (al_wrap((w << 7)) | (al_wrap((al_wrap((15 - (vreg & 15))) << 3)) | (al_wrap((l << 2)) | pp)))

# Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops.
def xa_vex_b2(w, vreg):
    return xa_vex_b2_pp(w, vreg, 1, 1)

# Encode a 3-operand VEX register instruction with the selected vector length.
def xa_enc_vex_rrr_pp_raw(m5, pp, w, l, opc, dst, src1, src2, acc):
    b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src2), m5)
    b2 = xa_vex_b2_pp(w, src1, l, pp)
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src2))
    return cons(xa_pk5(196, b1, b2, opc, mrm), acc)

# Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM).
def xa_enc_vex_yyy_pp_raw(m5, pp, w, opc, ydst, ysrc1, ysrc2, acc):
    return xa_enc_vex_rrr_pp_raw(m5, pp, w, 1, opc, ydst, ysrc1, ysrc2, acc)

# Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1).
def xa_enc_vex_yyy_raw(m5, w, opc, ydst, ysrc1, ysrc2, acc):
    return xa_enc_vex_yyy_pp_raw(m5, 1, w, opc, ydst, ysrc1, ysrc2, acc)

# Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail.
def xa_enc_vex_ymem_pp_raw(m5, pp, opc, yreg, base, disp, acc):
    b1 = xa_vex_b1(xa_reg_hi(yreg), xa_reg_hi(base), m5)
    b2 = xa_vex_b2_pp(0, 0, 1, pp)
    a1 = cons(xa_pk4(196, b1, b2, opc), acc)
    return xa_enc_mem_tail_raw(xa_reg_lo(yreg), xa_reg_lo(base), disp, a1)

# Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1).
def xa_enc_vex_ymem_raw(m5, opc, yreg, base, disp, acc):
    return xa_enc_vex_ymem_pp_raw(m5, 1, opc, yreg, base, disp, acc)

# Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0.
def xa_enc_vex_yy_pp_raw(m5, pp, opc, dst, src, acc):
    b1 = xa_vex_b1(xa_reg_hi(dst), xa_reg_hi(src), m5)
    b2 = xa_vex_b2_pp(0, 0, 1, pp)
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk5(196, b1, b2, opc, mrm), acc)

# Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands.
def xa_enc_fpx_raw(op, ins, acc):
    d = xa_chk_reg16(nth(1, ins), "fpx")
    s = nth(2, ins)
    u = nth(3, ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 215) or al_equal(__xar_case_k, 216):
        return xa_enc_vex_rrr_pp_raw(2, 1, (1 if al_num_eq(op, 215) else 0), 0, 189, d, xa_chk_reg16(s, "vfnmadd231"), xa_chk_reg16(u, "vfnmadd231"), acc)
    elif al_equal(__xar_case_k, 217) or al_equal(__xar_case_k, 218) or al_equal(__xar_case_k, 219) or al_equal(__xar_case_k, 222) or al_equal(__xar_case_k, 224):
        return xa_enc_xx_raw(102, (lambda __xar_k: (245 if al_equal(__xar_k, 217) else (96 if al_equal(__xar_k, 218) else (104 if al_equal(__xar_k, 219) else (107 if al_equal(__xar_k, 222) else 223)))))(op), d, s, acc)
    elif al_equal(__xar_case_k, 220):
        imm = xa_chk_u8(s, "psraw")
        m = xa_modrm(3, 4, xa_reg_lo(d))
        if (d >= 8):
            return cons(xa_pk6(102, 65, 15, 113, m, imm), acc)
        else:
            return cons(xa_pk5(102, 15, 113, m, imm), acc)
    elif al_equal(__xar_case_k, 221) or al_equal(__xar_case_k, 223):
        r = xa_chk_reg16(s, "shufps/cmpps")
        imm = xa_chk_u8(u, "shufps/cmpps")
        opc = (198 if al_num_eq(op, 221) else 194)
        m = xa_modrm(3, xa_reg_lo(d), xa_reg_lo(r))
        if ((d >= 8) or (r >= 8)):
            return cons(xa_pk5(xa_rex(0, xa_reg_hi(d), 0, xa_reg_hi(r)), 15, opc, m, imm), acc)
        else:
            return cons(xa_pk4(15, opc, m, imm), acc)
    elif al_equal(__xar_case_k, 225):
        return xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 19, d, 0, xa_chk_reg16(s, "vcvtph2ps"), acc)
    else:
        r = xa_chk_reg16(s, "vcvtps2ph")
        b1 = xa_vex_b1(xa_reg_hi(r), xa_reg_hi(d), 3)
        m = xa_modrm(3, xa_reg_lo(r), xa_reg_lo(d))
        if al_equal(u, 0):
            return cons(xa_pk6(196, b1, 121, 29, m, 0), acc)
        else:
            raise RuntimeError("vcvtps2ph requires the RNE immediate 0")

# Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19).
def xa_enc_vextractf128_raw(xdst, ysrc, imm8, acc):
    b1 = xa_vex_b1(xa_reg_hi(ysrc), xa_reg_hi(xdst), 3)
    b2 = xa_vex_b2(0, 0)
    mrm = xa_modrm(3, xa_reg_lo(ysrc), xa_reg_lo(xdst))
    return cons(xa_pk6(196, b1, b2, 25, mrm, (imm8 & 255)), acc)

# Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields.
def xa_enc_alurr_raw(ins, op, acc):
    operands = tail(ins)
    return cons(xa_enc_rr_word(xa_alu_rr_opcode(op), head(operands), head(tail(operands))), acc)

# Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address.
def xa_enc_ripop_dst(opc, r, lbl, dst, vaddr, acc):
    rex = xa_rex_w1(xa_reg_hi(r), 0)
    mrm = xa_modrm(0, xa_reg_lo(r), 5)
    nxt = al_wrap((vaddr + 7))
    rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl)
    return cons(
        (504403158265495552 | (rex | (al_wrap((opc << 8)) | (al_wrap((mrm << 16)) | al_wrap(((rel & 4294967295) << 24)))))),
        acc
    )

# Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32).
def xa_enc_ripop_raw(opc, r, lbl, vaddr, lbls, acc):
    return xa_enc_ripop_dst(opc, r, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)

# Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target.
def xa_enc_movdqu_xrip_dst(xmm, lbl, dst, vaddr, acc):
    x = xa_chk_reg16(xmm, "movdqu-xrip")
    hi = xa_reg_hi(x)
    mrm = xa_modrm(0, xa_reg_lo(x), 5)
    sz = (9 if al_num_eq(hi, 1) else 8)
    rel = xa_chk_i32_lbl(al_wrap((dst - al_wrap((vaddr + sz)))), lbl)
    pfx = (xa_pk5(243, 68, 15, 111, mrm) if al_num_eq(hi, 1) else xa_pk4(243, 15, 111, mrm))
    return cons(xa_pk_u32(rel), cons(pfx, acc))

# Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`).
def xa_enc_movdqu_xrip_raw(xmm, lbl, vaddr, lbls, acc):
    return xa_enc_movdqu_xrip_dst(xmm, lbl, xa_lookup_label(lbl, lbls), vaddr, acc)

# Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15).
def xa_enc_movdqu_xrip_ext(xmm, acc):
    x = xa_chk_reg16(xmm, "movdqu-xrip")
    hi = xa_reg_hi(x)
    mrm = xa_modrm(0, xa_reg_lo(x), 5)
    pfx = (xa_pk5(243, 68, 15, 111, mrm) if al_num_eq(hi, 1) else xa_pk4(243, 15, 111, mrm))
    return cons(xa_pk_u32(0), cons(pfx, acc))

# Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs.
def xa_enc_movri_raw(dst, imm, acc):
    hi = xa_reg_hi(dst)
    dlo = xa_reg_lo(dst)
    if al_truthy(xa_u32_fits(imm)):
        return xa_enc_movri_u32(hi, dlo, imm, acc)
    else:
        rex = xa_rex(1, 0, 0, hi)
        if al_truthy(xa_i32_fits(imm)):
            return cons(xa_pk3_u32(rex, 199, xa_modrm(3, 0, dlo), imm), acc)
        else:
            opb = (184 + dlo)
            a1 = cons(xa_pk2(rex, opb), acc)
            return xa_push_u64_raw(imm, a1)

# Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR.
def xa_enc_movri_u32(hi, dlo, imm, acc):
    opb = (184 + dlo)
    if al_equal(hi, 1):
        return cons(xa_pk2_u32(65, opb, imm), acc)
    else:
        return cons(xa_pk1_u32(opb, imm), acc)

# Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling.
def xa_enc_memop_raw(w, opc, r, base, disp, acc):
    rex = xa_rex(w, xa_reg_hi(r), 0, xa_reg_hi(base))
    rl = xa_reg_lo(r)
    bl = xa_reg_lo(base)
    hassib = al_equal(bl, 4)
    if (al_equal(disp, 0) and (not al_equal(bl, 5))):
        return xa_enc_mem0_raw(rex, opc, xa_modrm(0, rl, bl), hassib, acc)
    elif al_truthy(xa_i8_fits(disp)):
        return xa_enc_mem8_raw(rex, opc, xa_modrm(1, rl, bl), hassib, disp, acc)
    else:
        return xa_enc_mem32_raw(rex, opc, xa_modrm(2, rl, bl), hassib, disp, acc)

# Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12.
def xa_enc_mem0_raw(rex, opc, mrm, hassib, acc):
    if al_truthy(hassib):
        return cons(xa_pk4(rex, opc, mrm, 36), acc)
    else:
        return cons(xa_pk3(rex, opc, mrm), acc)

# Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte.
def xa_enc_mem8_raw(rex, opc, mrm, hassib, disp, acc):
    if al_truthy(hassib):
        return cons(xa_pk5(rex, opc, mrm, 36, disp), acc)
    else:
        return cons(xa_pk4(rex, opc, mrm, disp), acc)

# Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte.
def xa_enc_mem32_raw(rex, opc, mrm, hassib, disp, acc):
    d32 = xa_chk_i32(disp, "mem32")
    if al_truthy(hassib):
        return cons(xa_pk1_u32(36, d32), cons(xa_pk3(rex, opc, mrm), acc))
    else:
        return cons(xa_pk3_u32(rex, opc, mrm, d32), acc)

# Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM).
def xa_enc_popcnt_raw(dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk5(243, rex, 15, 184, mrm), acc)

# Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32).
def xa_enc_gsop_raw(opc, r, off, acc):
    rex = xa_rex(1, xa_reg_hi(r), 0, 0)
    mrm = xa_modrm(0, xa_reg_lo(r), 4)
    a1 = cons(xa_pk5(101, rex, opc, mrm, 37), acc)
    return cons(xa_pk_u32(xa_chk_i32(off, "gs-offset")), a1)

# Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode.
def xa_enc_mem_tail0_raw(rl, bl, hassib, acc):
    mrm = xa_modrm(0, rl, bl)
    if al_truthy(hassib):
        return cons(xa_pk2(mrm, 36), acc)
    else:
        return cons(xa_pk1(mrm), acc)

# Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode.
def xa_enc_mem_tail8_raw(rl, bl, hassib, disp, acc):
    mrm = xa_modrm(1, rl, bl)
    if al_truthy(hassib):
        return cons(xa_pk3(mrm, 36, disp), acc)
    else:
        return cons(xa_pk2(mrm, disp), acc)

# Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode.
def xa_enc_mem_tail32_raw(rl, bl, hassib, disp, acc):
    d32 = xa_chk_i32(disp, "mem-tail32")
    mrm = xa_modrm(2, rl, bl)
    if al_truthy(hassib):
        return cons(xa_pk2_u32(mrm, 36, d32), acc)
    else:
        return cons(xa_pk1_u32(mrm, d32), acc)

# Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops.
def xa_enc_mem_tail_raw(rl, bl, disp, acc):
    hassib = al_equal(bl, 4)
    if (al_equal(disp, 0) and (not al_equal(bl, 5))):
        return xa_enc_mem_tail0_raw(rl, bl, hassib, acc)
    elif al_truthy(xa_i8_fits(disp)):
        return xa_enc_mem_tail8_raw(rl, bl, hassib, disp, acc)
    else:
        return xa_enc_mem_tail32_raw(rl, bl, hassib, disp, acc)

# Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1).
def xa_enc_lock0f_raw(opc2, r, base, disp, acc):
    rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(base))
    rl = xa_reg_lo(r)
    bl = xa_reg_lo(base)
    a1 = cons(xa_pk4(240, rex, 15, opc2), acc)
    return xa_enc_mem_tail_raw(rl, bl, disp, a1)

# Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail).
def xa_enc_lockxchg_raw(r, base, disp, acc):
    rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(base))
    rl = xa_reg_lo(r)
    bl = xa_reg_lo(base)
    a1 = cons(xa_pk3(240, rex, 135), acc)
    return xa_enc_mem_tail_raw(rl, bl, disp, a1)

# Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq.
def xa_enc_movx_rm_raw(opc2, rd, base, disp, acc):
    r = xa_chk_reg16(rd, "movx-rm")
    b = xa_chk_reg16(base, "movx-rm")
    rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(b))
    a1 = cons(xa_pk3(rex, 15, opc2), acc)
    return xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1)

# Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index.
def xa_enc_movzx_idx_disp_raw(opc2, r, base, idx, disp, acc):
    if al_equal(idx, 4):
        raise RuntimeError("x86-64 SIB index cannot be rsp (reg 4)")
    else:
        rex = xa_rex(1, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base))
        rl = xa_reg_lo(r)
        bl = xa_reg_lo(base)
        il = xa_reg_lo(idx)
        sib = ((il * 8) + bl)
        if (al_equal(disp, 0) and (not al_equal(bl, 5))):
            return cons(xa_pk5(rex, 15, opc2, xa_modrm(0, rl, 4), sib), acc)
        elif al_truthy(xa_i8_fits(disp)):
            return cons(xa_pk3(xa_modrm(1, rl, 4), sib, disp), cons(xa_pk3(rex, 15, opc2), acc))
        else:
            d32 = xa_chk_i32(disp, "mz-idx32")
            return cons(xa_pk_u32(d32), cons(xa_pk5(rex, 15, opc2, xa_modrm(2, rl, 4), sib), acc))

# Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3.
def xa_enc_idxop_disp_raw(w, opc, r, base, idx, sc, disp, acc):
    if al_equal(idx, 4):
        raise RuntimeError("x86-64 SIB index cannot be rsp (reg 4)")
    else:
        _sc = (sc if ((sc >= 0) and (sc <= 3)) else raise_err(("Invalid SIB scale log2: " + str(sc))))
        rex = xa_rex(w, xa_reg_hi(r), xa_reg_hi(idx), xa_reg_hi(base))
        rl = xa_reg_lo(r)
        bl = xa_reg_lo(base)
        il = xa_reg_lo(idx)
        sib = (((_sc * 64) + (il * 8)) + bl)
        if (al_equal(disp, 0) and (not al_equal(bl, 5))):
            return cons(xa_pk4(rex, opc, xa_modrm(0, rl, 4), sib), acc)
        elif al_truthy(xa_i8_fits(disp)):
            return cons(xa_pk5(rex, opc, xa_modrm(1, rl, 4), sib, disp), acc)
        else:
            d32 = xa_chk_i32(disp, "idxop-disp32")
            return cons(xa_pk_u32(d32), cons(xa_pk4(rex, opc, xa_modrm(2, rl, 4), sib), acc))

# Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
# store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
# a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
def xa_xidx_size(ins):
    return al_wrap(((
        4
        if (((head(ins) >= 210) and (nth(6, ins) >= 2)) or
            (nth(1, ins) >= 8) or
            (nth(2, ins) >= 8) or
            (nth(3, ins) >= 8))
        else 3
    ) + xa_idx_disp_tail_len((nth(1, ins) if al_num_eq(head(ins), 211) else nth(2, ins)), nth(4, ins))))

# Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
# 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
# rsp index is rejected and r12 is a legal index.
def xa_enc_pfx_xidx_raw(pfx, opc2, xmm, base, idx, sc, disp, acc):
    x = xa_chk_reg16(xmm, "pfx-xidx")
    b = xa_chk_reg16(base, "pfx-xidx")
    i = xa_chk_sib_idx(idx, sc)
    rex = xa_rex(0, xa_reg_hi(x), xa_reg_hi(i), xa_reg_hi(b))
    return xa_enc_sib_tail_raw(xa_reg_lo(x), b, i, sc, disp, (
        cons(xa_pk3(pfx, 15, opc2), acc)
        if al_num_eq(rex, 64)
        else cons(xa_pk4(pfx, rex, 15, opc2), acc)
    ))

# Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3.
def xa_chk_sib_idx(idx, sc):
    i = xa_chk_reg16(idx, "sib-index")
    if al_num_eq(i, 4):
        raise RuntimeError("x86-64 SIB index cannot be rsp (reg 4)")
    elif ((sc >= 0) and (sc <= 3)):
        return i
    else:
        raise RuntimeError(("Invalid SIB scale log2: " + str(sc)))

# Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
# rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
def xa_enc_sib_tail_raw(rl, b, i, sc, disp, acc):
    bl = xa_reg_lo(b)
    sib = al_wrap((al_wrap((al_wrap((sc * 64)) + al_wrap((xa_reg_lo(i) * 8)))) + xa_reg_lo(b)))
    if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))):
        return cons(xa_pk2(xa_modrm(0, rl, 4), sib), acc)
    elif al_truthy(xa_i8_fits(disp)):
        return cons(xa_pk3(xa_modrm(1, rl, 4), sib, disp), acc)
    else:
        return cons(xa_pk_u32(xa_chk_i32(disp, "sib-disp32")), cons(xa_pk2(xa_modrm(2, rl, 4), sib), acc))

# Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
# movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
# ~R, ~X and ~B; vvvv unused).
def xa_enc_vsib_raw(ins, acc):
    st_p = al_bool(al_num_eq(head(ins), 211))
    x = (nth(3, ins) if al_truthy(st_p) else nth(1, ins))
    b = (nth(1, ins) if al_truthy(st_p) else nth(2, ins))
    i = (nth(2, ins) if al_truthy(st_p) else nth(3, ins))
    k = nth(6, ins)
    opc = ((17 if al_truthy(st_p) else 16) if al_num_eq((k & 1), 0) else (127 if al_truthy(st_p) else 111))
    if (not ((k >= 0) and (k <= 3))):
        raise RuntimeError(("Invalid SIB vector move kind (0..3): " + str(k)))
    elif (k < 2):
        return xa_enc_pfx_xidx_raw((102 if al_num_eq(k, 0) else 243), opc, x, b, i, nth(5, ins), nth(4, ins), acc)
    else:
        xc = xa_chk_reg16(x, "vsib")
        bc = xa_chk_reg16(b, "vsib")
        ic = xa_chk_sib_idx(i, nth(5, ins))
        return xa_enc_sib_tail_raw(xa_reg_lo(xc), bc, ic, nth(5, ins), nth(4, ins), cons(
            xa_pk4(
                196,
                (xa_vex_b1(xa_reg_hi(xc), xa_reg_hi(bc), 1) ^ al_wrap((xa_reg_hi(ic) << 6))),
                xa_vex_b2_pp(0, 0, 1, al_wrap((k - 1))),
                opc
            ),
            acc
        ))

# Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b.
def xa_enc_setcc_raw(cc, dst, acc):
    d = xa_chk_reg16(dst, "setcc")
    opc2 = al_wrap((144 + xa_cc_code(cc)))
    mrm = xa_modrm(3, 0, xa_reg_lo(d))
    if (d <= 3):
        return cons(xa_pk3(15, opc2, mrm), acc)
    elif (d <= 7):
        return cons(xa_pk4(64, 15, opc2, mrm), acc)
    else:
        return cons(xa_pk4(65, 15, opc2, mrm), acc)

# Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15.
def xa_enc_movzx_rb_raw(dst, acc):
    d = xa_chk_reg16(dst, "movzx-rb")
    dl = xa_reg_lo(d)
    mrm = xa_modrm(3, dl, dl)
    if (d <= 3):
        return cons(xa_pk3(15, 182, mrm), acc)
    elif (d <= 7):
        return cons(xa_pk4(64, 15, 182, mrm), acc)
    else:
        return cons(xa_pk4(69, 15, 182, mrm), acc)

# Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32).
def xa_enc_mov_mi64_raw(base, disp, imm, acc):
    b = xa_chk_reg16(base, "mov-mi64")
    i32 = xa_chk_i32(imm, "mov-mi64")
    rex = xa_rex(1, 0, 0, xa_reg_hi(b))
    __th_1 = acc
    __th_2 = cons(xa_pk2(rex, 199), __th_1)
    __th_3 = xa_enc_mem_tail_raw(0, xa_reg_lo(b), disp, __th_2)
    return cons(xa_pk_u32(i32), __th_3)

# Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16).
def xa_enc_mov_mr16_raw(base, disp, rs, acc):
    b = xa_chk_reg16(base, "mov-mr16")
    r = xa_chk_reg16(rs, "mov-mr16")
    rhi = xa_reg_hi(r)
    bhi = xa_reg_hi(b)
    a1 = (
        cons(xa_pk3(102, xa_rex(0, rhi, 0, bhi), 137), acc)
        if (al_num_eq(rhi, 1) or al_num_eq(bhi, 1))
        else cons(xa_pk2(102, 137), acc)
    )
    return xa_enc_mem_tail_raw(xa_reg_lo(r), xa_reg_lo(b), disp, a1)

# Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63).
def xa_enc_movsx_rr_raw(wty, rd, rs, acc):
    r = xa_chk_reg16(rd, "movsx-rr")
    s = xa_chk_reg16(rs, "movsx-rr")
    rex = xa_rex(1, xa_reg_hi(r), 0, xa_reg_hi(s))
    mrm = xa_modrm(3, xa_reg_lo(r), xa_reg_lo(s))
    __xar_case_k = wty
    if al_equal(__xar_case_k, 32):
        return cons(xa_pk3(rex, 99, mrm), acc)
    elif al_equal(__xar_case_k, 16):
        return cons(xa_pk4(rex, 15, 191, mrm), acc)
    elif al_equal(__xar_case_k, 8):
        return cons(xa_pk4(rex, 15, 190, mrm), acc)
    else:
        raise RuntimeError(("movsx-rr: invalid width: " + str(wty)))

# Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32).
def xa_enc_mov_gsi64_raw(off, imm, acc):
    o32 = xa_chk_i32(off, "mov-gsi64-off")
    i32 = xa_chk_i32(imm, "mov-gsi64-imm")
    __th_1 = acc
    __th_2 = cons(xa_pk5(101, 72, 199, 4, 37), __th_1)
    __th_3 = cons(xa_pk_u32(o32), __th_2)
    return cons(xa_pk_u32(i32), __th_3)

# Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM).
def xa_enc_imulrr_raw(dst, src, acc):
    rex = xa_rex(1, xa_reg_hi(dst), 0, xa_reg_hi(src))
    mrm = xa_modrm(3, xa_reg_lo(dst), xa_reg_lo(src))
    return cons(xa_pk4(rex, 15, 175, mrm), acc)

# Encode 64-bit immediate shift, using 0xD1 with an implicit count of one.
def xa_enc_shiftr_raw(op, dst, cnt, acc):
    rex = xa_rex(1, 0, 0, xa_reg_hi(dst))
    mrm = xa_modrm(3, xa_shift_ext(op), xa_reg_lo(dst))
    if al_num_eq(cnt, 1):
        return cons(xa_pk3(rex, 209, mrm), acc)
    else:
        return cons(xa_pk4(rex, 193, mrm, cnt), acc)

# Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv).
def xa_enc_unary_raw(op, dst, acc):
    rex = xa_rex(1, 0, 0, xa_reg_hi(dst))
    mrm = xa_modrm(3, xa_unary_ext(op), xa_reg_lo(dst))
    return cons(xa_pk3(rex, 247, mrm), acc)

# Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX.
def xa_enc_div32_raw(dst, acc):
    mrm = xa_modrm(3, 6, xa_reg_lo(dst))
    if (dst >= 8):
        return cons(xa_pk3(65, 247, mrm), acc)
    else:
        return cons(xa_pk2(247, mrm), acc)

# Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise.
def xa_enc_testri_raw(dst, imm, acc):
    if ((imm >= 0) and (imm <= 127)):
        return xa_enc_testri8_raw(dst, imm, acc)
    else:
        rex = xa_rex(1, 0, 0, xa_reg_hi(dst))
        mrm = xa_modrm(3, 0, xa_reg_lo(dst))
        return cons(xa_pk3_u32(rex, 247, mrm, xa_chk_i32(imm, "test-ri")), acc)

# Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b).
def xa_enc_testri8_raw(dst, imm, acc):
    if al_num_eq(dst, 0):
        return cons(xa_pk2(168, imm), acc)
    elif (dst <= 3):
        return cons(xa_pk3(246, xa_modrm(3, 0, dst), imm), acc)
    elif (dst <= 7):
        return cons(xa_pk4(64, 246, xa_modrm(3, 0, dst), imm), acc)
    else:
        return cons(xa_pk4(65, 246, xa_modrm(3, 0, xa_reg_lo(dst)), imm), acc)

# Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available.
def xa_enc_aluri_raw(op, dst, imm, acc):
    rex = xa_rex(1, 0, 0, xa_reg_hi(dst))
    ext = xa_alu_ri_ext(op)
    mrm = xa_modrm(3, ext, xa_reg_lo(dst))
    if al_truthy(xa_i8_fits(imm)):
        return cons(xa_pk4(rex, 131, mrm, imm), acc)
    elif al_num_eq(dst, 0):
        return cons(xa_pk2_u32(rex, al_wrap((5 + al_wrap((ext << 3)))), xa_chk_i32(imm, "alu-ri")), acc)
    else:
        return cons(xa_pk3_u32(rex, 129, mrm, xa_chk_i32(imm, "alu-ri")), acc)

# Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
# Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
def xa_pass1_loop(insts, pos, vbase, tbl):
    if (insts is None):
        return cons(pos, tbl)
    else:
        ins = head(insts)
        rest = tail(insts)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_pass1_loop(rest, pos, vbase, xa_lbl_put(head(tail(ins)), al_wrap((vbase + pos)), tbl))
        elif al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47):
            return xa_pass1_loop(rest, al_wrap((pos + 8)), vbase, tbl)
        elif al_equal(__xar_case_k, 48):
            return xa_pass1_loop(rest, al_wrap((pos + al_len(head(tail(ins))))), vbase, tbl)
        elif al_equal(__xar_case_k, 49):
            return xa_pass1_loop(rest, al_wrap((pos + head(tail(ins)))), vbase, tbl)
        elif al_equal(__xar_case_k, 50):
            return xa_pass1_loop(rest, al_wrap((pos + xa_align8_pad(pos))), vbase, tbl)
        else:
            if numberp(op):
                return xa_pass1_loop(rest, al_wrap((pos + xa_inst_size(ins, pos))), vbase, tbl)
            else:
                return None

# Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
# position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
# sizes its data the same way, so a per-module XAO build must link it.
def xa_pass1_data(insts, pos, vbase, tbl):
    p1 = xa_pass1_loop(insts, pos, vbase, tbl)
    if (p1 is None):
        norm = xa_norm_insts_loop(insts, None)
        return cons(norm, xa_pass1_loop(norm, pos, vbase, tbl))
    else:
        return cons(insts, p1)

# Use one chunk for common data words. The generic encoder handles arbitrary-precision integers.
def xa_push_data_u64_raw(n, acc):
    if al_eq(n, 0):
        return cons(-8, acc)
    elif ((n >= -1152921504606846976) and (n <= 1152921504606846975)):
        return cons(bytes_u64(n), acc)
    else:
        return xa_push_u64_raw(n, acc)

# Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word.
def xa_pass2_raw_loop(insts, pos, vbase, lbls, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        rest = tail(insts)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_pass2_raw_loop(rest, pos, vbase, lbls, acc)
        elif al_equal(__xar_case_k, 46):
            return xa_pass2_raw_loop(rest, al_wrap((pos + 8)), vbase, lbls, xa_push_data_u64_raw(head(tail(ins)), acc))
        elif al_equal(__xar_case_k, 47):
            return xa_pass2_raw_loop(rest, al_wrap((pos + 8)), vbase, lbls, xa_push_data_u64_raw(xa_lookup_label(head(tail(ins)), lbls), acc))
        elif al_equal(__xar_case_k, 48):
            s = head(tail(ins))
            n = al_len(s)
            return xa_pass2_raw_loop(rest, al_wrap((pos + n)), vbase, lbls, (acc if al_num_eq(n, 0) else cons(s, acc)))
        elif al_equal(__xar_case_k, 49):
            n = head(tail(ins))
            return xa_pass2_raw_loop(rest, al_wrap((pos + n)), vbase, lbls, xa_push_zeros_raw(n, acc))
        elif al_equal(__xar_case_k, 50):
            pad = xa_align8_pad(pos)
            return xa_pass2_raw_loop(rest, al_wrap((pos + pad)), vbase, lbls, xa_push_zeros_raw(xa_align8_pad(al_wrap((vbase + pos))), acc))
        else:
            sz = xa_inst_size(ins, pos)
            va = al_wrap((vbase + pos))
            nacc = xa_enc_inst_raw(ins, va, lbls, acc)
            return xa_pass2_raw_loop(rest, al_wrap((pos + sz)), vbase, lbls, nacc)

# Round a byte offset up to the next 4096-byte Linux ELF page boundary.
def xa_page_align(n):
    rem = (n % 4096)
    if al_equal(rem, 0):
        return n
    else:
        diff = (4096 - rem)
        return (n + diff)

# Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64.
def xa_push_elf_ehdr_phnum_raw(entry, phnum, acc):
    __th_1 = acc
    __th_2 = cons(xa_pk4(127, 69, 76, 70), __th_1)
    __th_3 = cons(xa_pk4(2, 1, 1, 0), __th_2)
    __th_4 = cons(-8, __th_3)
    __th_5 = cons(xa_pk4(2, 0, 62, 0), __th_4)
    __th_6 = cons(xa_pk4(1, 0, 0, 0), __th_5)
    __th_7 = xa_push_u64_raw(entry, __th_6)
    __th_8 = xa_push_u64_raw(64, __th_7)
    __th_9 = cons(-12, __th_8)
    __th_10 = cons(xa_pk4(64, 0, 56, 0), __th_9)
    __th_11 = cons(xa_pk_u32(phnum), __th_10)
    return cons(-4, __th_11)

# Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs).
def xa_push_elf_ehdr_raw(entry, acc):
    return xa_push_elf_ehdr_phnum_raw(entry, 2, acc)

# First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0).
def xa_elf_code_off():
    return 192

# First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
# padded to a 32-byte boundary (288B = 0x120).
def xa_elf_air_jit_code_off():
    return 288

# Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count.
def xa_elf_hdr_pad(code_off, hdr_bytes):
    pad = (code_off - hdr_bytes)
    if ((not al_num_eq((code_off & 31), 0)) or (pad < 0)):
        raise RuntimeError(("ELF code-off not 32-byte aligned or < headers: " + str(code_off)))
    else:
        return pad

# Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
# (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
# AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
def xa_push_air_jit_note_raw(vbase, desc, acc):
    if (not (stringp(desc) and al_num_eq(al_len(desc), 15))):
        raise RuntimeError("AIR JIT ELF note descriptor must be a 15-byte string")
    else:
        nva = (vbase + 232)
        __th_1 = acc
        __th_2 = cons(xa_pk_u32(4), __th_1)
        __th_3 = cons(xa_pk_u32(4), __th_2)
        __th_4 = xa_push_u64_raw(232, __th_3)
        __th_5 = xa_push_u64_raw(nva, __th_4)
        __th_6 = xa_push_u64_raw(nva, __th_5)
        __th_7 = xa_push_u64_raw(40, __th_6)
        __th_8 = xa_push_u64_raw(40, __th_7)
        __th_9 = xa_push_u64_raw(4, __th_8)
        __th_10 = cons(xa_pk_u32(12), __th_9)
        __th_11 = cons(xa_pk_u32(16), __th_10)
        __th_12 = cons(xa_pk_u32(1095324161), __th_11)
        __th_13 = cons(("ALIEN_" + "AIR_1"), __th_12)
        __th_14 = cons(-1, __th_13)
        __th_15 = cons(desc, __th_14)
        return cons(-1, __th_15)

# Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment.
def xa_push_elf_phdr_raw(flags, off, vaddr, filesz, memsz, acc):
    __th_1 = acc
    __th_2 = cons(xa_pk_u32(1), __th_1)
    __th_3 = cons(xa_pk_u32(flags), __th_2)
    __th_4 = xa_push_u64_raw(off, __th_3)
    __th_5 = xa_push_u64_raw(vaddr, __th_4)
    __th_6 = xa_push_u64_raw(vaddr, __th_5)
    __th_7 = xa_push_u64_raw(filesz, __th_6)
    __th_8 = xa_push_u64_raw(memsz, __th_7)
    return xa_push_u64_raw(4096, __th_8)

# Return the non-negative magnitude of an integer for branch-relaxation distance bounds.
def xa_abs_val(n):
    if (n < 0):
        return (0 - n)
    else:
        return n

# Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count.
def xa_pass1_align_loop(insts, pos, vbase, acnt, tbl):
    if (insts is None):
        return cons(pos, tbl)
    else:
        ins = head(insts)
        op = head(ins)
        if al_num_eq(op, 0):
            return xa_pass1_align_loop(tail(insts), pos, vbase, acnt, xa_lbl_put(nth(1, ins), cons(al_wrap((vbase + pos)), acnt), tbl))
        else:
            sz = xa_inst_size(ins, pos)
            if (al_num_eq(op, 51) or al_num_eq(op, 50)):
                return xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + 1)), tbl)
            elif ((al_num_eq(op, 191) or al_num_eq(op, 267)) and (tail(ins) is None)):
                return xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, al_wrap((acnt + (5 if al_num_eq(op, 267) else 3))), tbl)
            else:
                return xa_pass1_align_loop(tail(insts), al_wrap((pos + sz)), vbase, acnt, tbl)

# Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
# Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
# local
def xa_rel8_span_p(dst, pos, aligns, near_size):
    gap = al_wrap((dst - pos))
    pad = al_wrap((xa_abs_val(aligns) * 15))
    if (gap > 0):
        return al_bool((al_wrap((al_wrap((gap - near_size)) + pad)) <= 127))
    else:
        return al_bool((al_wrap((al_wrap((2 - gap)) + pad)) <= 128))

# Test a branch's short displacement against the pre-relaxation label table.
def xa_can_short_br_p(lbl, va, acnt, tbl, near_size):
    info = xa_sb_get_val(lbl, tbl)
    return (
        xa_rel8_span_p(head(info), va, al_wrap((tail(info) - acnt)), near_size)
        if (not (info is None))
        else None
    )

# Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs.
def xa_relax_pass1_loop(insts, oldp, newp, vbase, acnt, tbla, tbl1, acc):
    if (insts is None):
        return [newp, tbl1, reverse(acc)]
    else:
        ins = head(insts)
        op = head(ins)
        if al_num_eq(op, 0):
            return xa_relax_pass1_loop(tail(insts), oldp, newp, vbase, acnt, tbla, xa_lbl_put(nth(1, ins), al_wrap((vbase + newp)), tbl1), cons(ins, acc))
        elif al_num_eq(op, 51):
            return xa_relax_p1_align16(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
        elif al_num_eq(op, 50):
            return xa_relax_p1_align8(ins, tail(insts), oldp, newp, vbase, acnt, tbla, tbl1, acc)
        elif ((al_num_eq(op, 191) or al_num_eq(op, 267)) and (tail(ins) is None)):
            m = (63 if al_num_eq(op, 267) else 31)
            osz = (al_wrap((0 - oldp)) & m)
            nsz = (al_wrap((0 - newp)) & m)
            return xa_relax_pass1_loop(tail(insts), al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + (5 if al_num_eq(op, 267) else 3))), tbla, tbl1, cons([op, nsz], acc))
        else:
            va = al_wrap((vbase + oldp))
            if (al_num_eq(op, 5) and al_truthy(xa_can_short_br_p(nth(2, ins), va, acnt, tbla, 6))):
                return xa_relax_pass1_loop(tail(insts), al_wrap((oldp + 6)), al_wrap((newp + 2)), vbase, acnt, tbla, tbl1, cons([6, nth(1, ins), nth(2, ins)], acc))
            elif (al_num_eq(op, 7) and al_truthy(xa_can_short_br_p(nth(1, ins), va, acnt, tbla, 5))):
                return xa_relax_pass1_loop(tail(insts), al_wrap((oldp + 5)), al_wrap((newp + 2)), vbase, acnt, tbla, tbl1, cons([8, nth(1, ins)], acc))
            else:
                sz = xa_inst_size(ins, oldp)
                return xa_relax_pass1_loop(tail(insts), al_wrap((oldp + sz)), al_wrap((newp + sz)), vbase, acnt, tbla, tbl1, cons(ins, acc))

# Track old vs relaxed 16-byte alignment padding deltas during branch relaxation.
def xa_relax_p1_align16(ins, rem, oldp, newp, vbase, acnt, tbla, tbl1, acc):
    osz = xa_align16_pad(oldp)
    nsz = xa_align16_pad(newp)
    return xa_relax_pass1_loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1)), tbla, tbl1, cons(ins, acc))

# Track old vs relaxed 8-byte alignment padding deltas during branch relaxation.
def xa_relax_p1_align8(ins, rem, oldp, newp, vbase, acnt, tbla, tbl1, acc):
    osz = xa_align8_pad(oldp)
    nsz = xa_align8_pad(newp)
    return xa_relax_pass1_loop(rem, al_wrap((oldp + osz)), al_wrap((newp + nsz)), vbase, al_wrap((acnt + 1)), tbla, tbl1, cons(ins, acc))

# A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
# Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
# local
def xa_x64_tc_store_src(prev, ins):
    imm = nth(2, ins)
    op = head(prev)
    if (al_eq(op, 4) and al_equal(nth(2, prev), imm) and al_truthy(xa_i32_fits(imm))):
        return head(tail(prev))
    elif ((al_eq(op, 27) or al_eq(op, 163)) and al_eq(imm, 0) and al_eq(head(tail(prev)), nth(2, prev))):
        return head(tail(prev))
    else:
        return None

# Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR.
def xa_x64_compact_tc_prefix(xs, end, acc):
    if al_eq(xs, end):
        return acc
    else:
        return xa_x64_compact_tc_prefix(tail(xs), end, cons(head(xs), acc))

# Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers.
# local
def xa_x64_compact_tc_loop(xs, prev, start, acc):
    if (xs is None):
        return xa_rev_prepend(acc, start)
    elif al_eq(caar(xs), 150):
        reg = xa_x64_tc_store_src(prev, head(xs))
        if (reg is None):
            return xa_x64_compact_tc_loop(tail(xs), head(xs), start, acc)
        else:
            return xa_x64_compact_tc_loop(tail(xs), head(xs), tail(xs), cons([71, head(tail(head(xs))), reg], xa_x64_compact_tc_prefix(start, xs, acc)))
    else:
        return xa_x64_compact_tc_loop(tail(xs), head(xs), start, acc)

# Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations.
def xa_x64_compact_tc_stores(insts):
    return xa_x64_compact_tc_loop(insts, None, insts, None)

# Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR.
def xa_relax_code_chunk(insts, startpos, vbase, seedtbl):
    ninsts = xa_x64_compact_tc_stores(xa_norm_insts(insts))
    p1a = xa_pass1_align_loop(ninsts, startpos, vbase, 0, None)
    return xa_relax_pass1_loop(ninsts, startpos, startpos, vbase, 0, tail(p1a), seedtbl, None)

# Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000.
def xa_emit_elf_core(codeinsts, datainsts, bsssize):
    vbase = 4194304
    codeoff = xa_elf_code_off()
    rel = xa_relax_code_chunk(codeinsts, codeoff, vbase, None)
    codeend = head(rel)
    tbl1 = nth(1, rel)
    rcode = nth(2, rel)
    dnorm = xa_norm_insts(datainsts)
    dataoff = xa_page_align(codeend)
    datavaddr = (vbase + dataoff)
    p1d = xa_pass1_loop(dnorm, 0, datavaddr, tbl1)
    datasz = head(p1d)
    tbl2 = tail(p1d)
    bsspad = xa_align8_pad(datasz)
    bssvaddr = ((datavaddr + datasz) + bsspad)
    tbl3 = xa_lbl_put("xa_bss_base", bssvaddr, tbl2)
    entry = xa_lookup_label("_start", tbl3)
    dmemsz = ((datasz + bsspad) + bsssize)
    r0 = xa_push_elf_ehdr_raw(entry, None)
    r1 = xa_push_elf_phdr_raw(5, 0, vbase, codeend, codeend, r0)
    r2 = xa_push_elf_phdr_raw(6, dataoff, datavaddr, datasz, dmemsz, r1)
    r2p = xa_push_zeros_raw(xa_elf_hdr_pad(codeoff, 176), r2)
    r3 = xa_pass2_raw_loop(rcode, codeoff, vbase, tbl3, r2p)
    padlen = (dataoff - codeend)
    r4 = xa_push_zeros_raw(padlen, r3)
    r5 = xa_pass2_raw_loop(dnorm, 0, datavaddr, tbl3, r4)
    chunks = reverse(r5)
    totbytes = (dataoff + datasz)
    codesz = (codeend - codeoff)
    return [chunks, totbytes, codesz, datasz, tbl3]

# Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output.
def xa_emit_elf_packed(codeinsts, datainsts, bsssize):
    core = xa_emit_elf_core(codeinsts, datainsts, bsssize)
    return cons(nth(1, core), head(core))

# Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc).
def xa_stream_new(startpos, seedtbl):
    return [startpos, seedtbl, None]

# Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder.
def xa_stream_push_rel5(opc, lbl, vaddr, acc):
    pfx = xa_pk1(opc)
    a1 = cons(pfx, acc)
    nxt = al_wrap((vaddr + 5))
    ref = cons(lbl, nxt)
    return cons(ref, a1)

# Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref.
def xa_stream_enc_rel5(opc, lbl, vaddr, lbls, acc):
    dst = xa_lbl_get_val(lbl, lbls)
    if (dst is None):
        return xa_stream_push_rel5(opc, lbl, vaddr, acc)
    else:
        return xa_enc_rel5_dst(opc, lbl, dst, vaddr, acc)

# Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder.
def xa_stream_push_jcc(cc, lbl, vaddr, acc):
    ccnum = xa_cc_code(cc)
    opc2 = al_wrap((128 + ccnum))
    pfx = xa_pk2(15, opc2)
    a1 = cons(pfx, acc)
    nxt = al_wrap((vaddr + 6))
    ref = cons(lbl, nxt)
    return cons(ref, a1)

# Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref.
def xa_stream_enc_jcc(cc, lbl, vaddr, lbls, acc):
    dst = xa_lbl_get_val(lbl, lbls)
    if (dst is None):
        return xa_stream_push_jcc(cc, lbl, vaddr, acc)
    else:
        return xa_enc_jcc_dst(cc, lbl, dst, vaddr, acc)

# Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder.
def xa_stream_push_ripop(opc, r, lbl, vaddr, acc):
    rex = xa_rex_w1(xa_reg_hi(r), 0)
    mrm = xa_modrm(0, xa_reg_lo(r), 5)
    pfx = (216172782113783808 | (rex | (al_wrap((opc << 8)) | al_wrap((mrm << 16)))))
    a1 = cons(pfx, acc)
    nxt = al_wrap((vaddr + 7))
    ref = cons(lbl, nxt)
    return cons(ref, a1)

# Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref.
def xa_stream_enc_ripop(opc, r, lbl, vaddr, lbls, acc):
    dst = xa_lbl_get_val(lbl, lbls)
    if (dst is None):
        return xa_stream_push_ripop(opc, r, lbl, vaddr, acc)
    else:
        return xa_enc_ripop_dst(opc, r, lbl, dst, vaddr, acc)

# Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref.
def xa_stream_enc_movdqu_xrip(xmm, lbl, vaddr, lbls, acc):
    dst = xa_lbl_get_val(lbl, lbls)
    if (dst is None):
        x = xa_chk_reg16(xmm, "movdqu-xrip")
        hi = xa_reg_hi(x)
        mrm = xa_modrm(0, xa_reg_lo(x), 5)
        sz = (9 if al_num_eq(hi, 1) else 8)
        pfx = (xa_pk5(243, 68, 15, 111, mrm) if al_num_eq(hi, 1) else xa_pk4(243, 15, 111, mrm))
        return cons(cons(lbl, al_wrap((vaddr + sz))), cons(pfx, acc))
    else:
        return xa_enc_movdqu_xrip_dst(xmm, lbl, dst, vaddr, acc)

# Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
# cons pair) for allocation-free short-branch checks.
def xa_pack_pos_acnt(pos, acnt):
    if ((pos >= 0) and (pos < 1099511627776) and (acnt >= 0) and (acnt < 1048576)):
        return (al_wrap((pos << 20)) | acnt)
    else:
        return cons(pos, acnt)

# Apply the same rel8 bound to the compact streaming label table.
def xa_can_short_br_pos_p(lbl, pos, acnt, tbl, near_size):
    info = xa_lbl_get_val(lbl, tbl)
    if (info is None):
        return None
    else:
        dstp = (head(info) if pairp(info) else (info >> 20))
        dstac = (tail(info) if pairp(info) else (info & 1048575))
        return xa_rel8_span_p(dstp, pos, al_wrap((dstac - acnt)), near_size)

# Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
# the inner loop keeps the run's origin fixed and only computes its length when it records an event.
def xa_stream_pass1_align_fn(insts, pos, run, evts, meta):
    return xa_stream_pass1_align_cursor(insts, pos, al_wrap((pos - run)), evts, meta)

# Sizes instructions and records compact label, branch and alignment events. `meta` packs
# hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
# local
def xa_stream_pass1_align_cursor(insts, pos, origin, evts, meta):
    if (insts is None):
        return [pos, al_wrap((pos - origin)), evts, (meta >> 21), al_bool((not al_num_eq((meta & 1), 0)))]
    else:
        ins = head(insts)
        rest = tail(insts)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            lbl = head(tail(ins))
            pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575))
            return xa_stream_pass1_align_cursor(rest, pos, pos, cons(cons(al_wrap((al_wrap((pos - origin)) << 6)), cons(pa, lbl)), evts), al_wrap((meta + 2097152)))
        elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 3)), origin, evts, meta)
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14):
            t1 = tail(ins)
            t2 = tail(t1)
            bl = (head(t2) & 7)
            disp = head(tail(t2))
            sib = (1 if al_num_eq(bl, 4) else 0)
            sz = (al_wrap((3 + sib)) if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))) else (al_wrap((4 + sib)) if ((disp >= -128) and (disp <= 127)) else al_wrap((7 + sib))))
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39):
            t1 = tail(ins)
            bl = (head(t1) & 7)
            disp = head(tail(t1))
            sib = (1 if al_num_eq(bl, 4) else 0)
            sz = (al_wrap((3 + sib)) if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))) else (al_wrap((4 + sib)) if ((disp >= -128) and (disp <= 127)) else al_wrap((7 + sib))))
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 4):
            t1 = tail(ins)
            sz = xa_movri_size(head(t1), head(tail(t1)))
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 5):
            lbl = head(tail(tail(ins)))
            pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575))
            next = al_wrap((pos + 6))
            return xa_stream_pass1_align_cursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6)) | 5), cons(pa, lbl)), evts), (meta | 1))
        elif al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 8):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 2)), origin, evts, meta)
        elif al_equal(__xar_case_k, 7):
            lbl = head(tail(ins))
            pa = xa_pack_pos_acnt(pos, ((meta >> 1) & 1048575))
            next = al_wrap((pos + 5))
            return xa_stream_pass1_align_cursor(rest, next, next, cons(cons((al_wrap((al_wrap((pos - origin)) << 6)) | 7), cons(pa, lbl)), evts), (meta | 1))
        elif al_equal(__xar_case_k, 9):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 5)), origin, evts, meta)
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 266):
            args = tail(ins)
            sz = (
                xa_add32ri_size(head(args), head(tail(args)))
                if al_num_eq(op, 266)
                else xa_aluri_size(head(args), head(tail(args)))
            )
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 13):
            t1 = tail(ins)
            sz = xa_testri_size(head(t1), head(tail(t1)))
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 7)), origin, evts, meta)
        elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19):
            sz = (2 if (head(tail(ins)) >= 8) else 1)
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + sz)), origin, evts, meta)
        elif al_equal(__xar_case_k, 21):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 1)), origin, evts, meta)
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + xa_shiftri_size(nth(2, ins)))), origin, evts, meta)
        elif al_equal(__xar_case_k, 37):
            return xa_stream_pass1_align_cursor(rest, al_wrap((pos + 4)), origin, evts, meta)
        elif al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51):
            next = al_wrap((pos + (xa_align16_pad(pos) if al_num_eq(op, 51) else xa_align8_pad(pos))))
            return xa_stream_pass1_align_cursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6)) | op), evts), al_wrap((meta + 2)))
        else:
            if ((al_num_eq(op, 191) or al_num_eq(op, 267)) and (tail(ins) is None)):
                m = (63 if al_num_eq(op, 267) else 31)
                next = al_wrap((pos + (al_wrap((0 - pos)) & m)))
                return xa_stream_pass1_align_cursor(rest, next, next, cons((al_wrap((al_wrap((pos - origin)) << 6)) | m), evts), al_wrap((meta + (10 if al_num_eq(op, 267) else 6))))
            elif numberp(op):
                return xa_stream_pass1_align_cursor(rest, al_wrap((pos + xa_inst_size(ins, pos))), origin, evts, meta)
            else:
                return None

# Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels).
def xa_build_tbla_map(fevts, tbl):
    if (fevts is None):
        return tbl
    else:
        ev = head(fevts)
        if (pairp(ev) and al_num_eq((head(ev) & 63), 0)):
            pl = tail(ev)
            return xa_build_tbla_map(tail(fevts), map_put(tbl, tail(pl), head(pl)))
        else:
            return xa_build_tbla_map(tail(fevts), tbl)

# Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels).
def xa_build_tbla_alist(fevts, tbl):
    if (fevts is None):
        return tbl
    else:
        ev = head(fevts)
        if (pairp(ev) and al_num_eq((head(ev) & 63), 0)):
            pl = tail(ev)
            return xa_build_tbla_alist(tail(fevts), cons(cons(tail(pl), head(pl)), tbl))
        else:
            return xa_build_tbla_alist(tail(fevts), tbl)

# Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches.
def xa_apply_evts_nobr(fevts, vbase, usemap, gtbl, ltbl):
    if (fevts is None):
        return cons(gtbl, ltbl)
    else:
        ev = head(fevts)
        if (pairp(ev) and al_num_eq((head(ev) & 63), 0)):
            pl = tail(ev)
            pa = head(pl)
            lbl = tail(pl)
            pos = (head(pa) if pairp(pa) else (pa >> 20))
            addr = al_wrap((vbase + pos))
            if numberp(lbl):
                return xa_apply_evts_nobr(tail(fevts), vbase, usemap, gtbl, (map_put(ltbl, lbl, addr) if al_truthy(usemap) else cons(cons(lbl, addr), ltbl)))
            else:
                return xa_apply_evts_nobr(tail(fevts), vbase, usemap, map_put(({} if (gtbl is None) else gtbl), lbl, addr), ltbl)
        else:
            return xa_apply_evts_nobr(tail(fevts), vbase, usemap, gtbl, ltbl)

# Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator.
def xa_stream_add_ir(insts, vbase, sst):
    return xa_stream_add_fn_ir(insts, vbase, sst)

# Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
# align padding and label addresses, and record per-branch short flags.
def xa_relax_fn_events(evts, newp, vbase, tbla, usemap, gtbl, ltbl, brflags):
    if (evts is None):
        return [newp, gtbl, ltbl, reverse(brflags)]
    else:
        ev = head(evts)
        rest = tail(evts)
        if pairp(ev):
            hdr = head(ev)
            op = (hdr & 63)
            p0 = al_wrap((newp + (hdr >> 6)))
            pl = tail(ev)
            pa = head(pl)
            lbl = tail(pl)
            __xar_case_k = op
            if al_equal(__xar_case_k, 0):
                addr = al_wrap((vbase + p0))
                if numberp(lbl):
                    return xa_relax_fn_events(rest, p0, vbase, tbla, usemap, gtbl, (map_put(ltbl, lbl, addr) if al_truthy(usemap) else cons(cons(lbl, addr), ltbl)), brflags)
                else:
                    return xa_relax_fn_events(rest, p0, vbase, tbla, usemap, map_put(({} if (gtbl is None) else gtbl), lbl, addr), ltbl, brflags)
            elif al_equal(__xar_case_k, 5):
                oldp = (head(pa) if pairp(pa) else (pa >> 20))
                acnt = (tail(pa) if pairp(pa) else (pa & 1048575))
                if al_truthy(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, 6)):
                    return xa_relax_fn_events(rest, al_wrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, cons(True, brflags))
                else:
                    return xa_relax_fn_events(rest, al_wrap((p0 + 6)), vbase, tbla, usemap, gtbl, ltbl, cons(None, brflags))
            else:
                oldp = (head(pa) if pairp(pa) else (pa >> 20))
                acnt = (tail(pa) if pairp(pa) else (pa & 1048575))
                if al_truthy(xa_can_short_br_pos_p(lbl, oldp, acnt, tbla, 5)):
                    return xa_relax_fn_events(rest, al_wrap((p0 + 2)), vbase, tbla, usemap, gtbl, ltbl, cons(True, brflags))
                else:
                    return xa_relax_fn_events(rest, al_wrap((p0 + 5)), vbase, tbla, usemap, gtbl, ltbl, cons(None, brflags))
        else:
            op = (ev & 63)
            p0 = al_wrap((newp + (ev >> 6)))
            if al_num_eq(op, 51):
                return xa_relax_fn_events(rest, al_wrap((p0 + xa_align16_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            elif al_num_eq(op, 31):
                return xa_relax_fn_events(rest, al_wrap((p0 + xa_align32_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            elif al_num_eq(op, 63):
                return xa_relax_fn_events(rest, al_wrap((p0 + xa_align64_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)
            else:
                return xa_relax_fn_events(rest, al_wrap((p0 + xa_align8_pad(p0))), vbase, tbla, usemap, gtbl, ltbl, brflags)

# Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl.
def xa_stream_fn_enc_inst(ins, vaddr, gtbl, ltbl, acc):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 7):
        lbl = nth(1, ins)
        return xa_stream_enc_rel5(233, lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 9):
        lbl = nth(1, ins)
        return xa_stream_enc_rel5(232, lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 5):
        lbl = nth(2, ins)
        return xa_stream_enc_jcc(nth(1, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 15):
        lbl = nth(2, ins)
        return xa_stream_enc_ripop(141, nth(1, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 16):
        lbl = nth(2, ins)
        return xa_stream_enc_ripop(139, nth(1, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 17):
        lbl = nth(1, ins)
        return xa_stream_enc_ripop(137, nth(2, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 180):
        lbl = nth(2, ins)
        return xa_stream_enc_movdqu_xrip(nth(1, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 6):
        lbl = nth(2, ins)
        return xa_enc_jccs_raw(nth(1, ins), lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 8):
        lbl = nth(1, ins)
        return xa_enc_jmps_raw_to(lbl, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    elif al_equal(__xar_case_k, 47):
        lbl = nth(1, ins)
        return xa_enc_inst_raw(ins, vaddr, (ltbl if numberp(lbl) else gtbl), acc)
    else:
        return xa_enc_inst_raw(ins, vaddr, gtbl, acc)

# 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
# Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
def xa_stream_fn_pass2_loop(insts, va, gtbl, ltbl, brflags, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        rest = tail(insts)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_stream_fn_pass2_loop(rest, va, gtbl, ltbl, brflags, acc)
        elif al_equal(__xar_case_k, 1):
            fields = tail(ins)
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons(xa_enc_rr_word(137, head(fields), head(tail(fields))), acc))
        elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14):
            t1 = tail(ins)
            t2 = tail(t1)
            r = head(t1)
            base = head(t2)
            disp = head(tail(t2))
            opc8 = (35584 if al_num_eq(op, 2) else 36096)
            bl = (base & 7)
            hassib = al_bool(al_num_eq(bl, 4))
            rex = ((76 if (r >= 8) else 72) | (1 if (base >= 8) else 0))
            hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7) << 3)) | bl) << 16)))
            if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))):
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376755691520 | hdr), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113783808 | hdr), acc))
            elif ((disp >= -128) and (disp <= 127)):
                h3 = (hdr | 4194304)
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970793619456 | (h3 | al_wrap(((disp & 255) << 32)))), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151711744 | (h3 | al_wrap(((disp & 255) << 24)))), acc))
            else:
                d32 = (xa_chk_i32(disp, "mem32") & 4294967295)
                h3 = (hdr | 8388608)
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 8)), gtbl, ltbl, brflags, cons((360287970189639716 | al_wrap((d32 << 8))), cons((216172782113783808 | h3), acc)))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons((504403158265495552 | (h3 | al_wrap((d32 << 24)))), acc))
        elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39):
            t1 = tail(ins)
            t2 = tail(t1)
            base = head(t1)
            disp = head(t2)
            r = head(tail(t2))
            is3 = al_bool(al_num_eq(op, 3))
            opc8 = (35072 if al_truthy(is3) else 34816)
            bl = (base & 7)
            hassib = al_bool(al_num_eq(bl, 4))
            rex = ((72 if al_truthy(is3) else 64) | ((4 if (r >= 8) else 0) | (1 if (base >= 8) else 0)))
            hdr = ((rex | opc8) | al_wrap(((al_wrap(((r & 7) << 3)) | bl) << 16)))
            if (al_num_eq(disp, 0) and (not al_num_eq(bl, 5))):
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376755691520 | hdr), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113783808 | hdr), acc))
            elif ((disp >= -128) and (disp <= 127)):
                h3 = (hdr | 4194304)
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970793619456 | (h3 | al_wrap(((disp & 255) << 32)))), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151711744 | (h3 | al_wrap(((disp & 255) << 24)))), acc))
            else:
                d32 = (xa_chk_i32(disp, "mem32") & 4294967295)
                h3 = (hdr | 8388608)
                if al_truthy(hassib):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 8)), gtbl, ltbl, brflags, cons((360287970189639716 | al_wrap((d32 << 8))), cons((216172782113783808 | h3), acc)))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons((504403158265495552 | (h3 | al_wrap((d32 << 24)))), acc))
        elif al_equal(__xar_case_k, 4):
            t1 = tail(ins)
            dst = head(t1)
            imm = head(tail(t1))
            hi = xa_reg_hi(dst)
            dlo = xa_reg_lo(dst)
            if al_truthy(xa_u32_fits(imm)):
                opb = al_wrap((184 + dlo))
                if al_num_eq(hi, 1):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 6)), gtbl, ltbl, brflags, cons((432345564227567681 | (al_wrap((opb << 8)) | al_wrap((imm << 16)))), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, cons((360287970189639680 | (opb | al_wrap((imm << 8)))), acc))
            else:
                rex = xa_rex_b(hi)
                if al_truthy(xa_i32_fits(imm)):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons(
                        (504403158265546496 | (rex | (al_wrap((xa_modrm(3, 0, dlo) << 16)) | al_wrap(((imm & 4294967295) << 24))))),
                        acc
                    ))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 10)), gtbl, ltbl, brflags, xa_push_u64_raw(imm, cons(xa_pk2(rex, al_wrap((184 + dlo))), acc)))
        elif al_equal(__xar_case_k, 5):
            t1 = tail(ins)
            cc = head(t1)
            lbl = head(tail(t1))
            issh = (head(brflags) if pairp(brflags) else None)
            nbr = (tail(brflags) if pairp(brflags) else None)
            if al_truthy(issh):
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, nbr, xa_enc_jccs_raw(cc, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
            else:
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 6)), gtbl, ltbl, nbr, xa_stream_enc_jcc(cc, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 6):
            t1 = tail(ins)
            cc = head(t1)
            lbl = head(tail(t1))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, xa_enc_jccs_raw(cc, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 7):
            lbl = head(tail(ins))
            issh = (head(brflags) if pairp(brflags) else None)
            nbr = (tail(brflags) if pairp(brflags) else None)
            if al_truthy(issh):
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, nbr, xa_enc_jmps_raw_to(lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
            else:
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, nbr, xa_stream_enc_rel5(233, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 8):
            lbl = head(tail(ins))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, xa_enc_jmps_raw_to(lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 9):
            lbl = head(tail(ins))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 5)), gtbl, ltbl, brflags, xa_stream_enc_rel5(232, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 266):
            args = tail(ins)
            dst = head(args)
            imm = head(tail(args))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + (xa_add32ri_size(dst, imm) if al_num_eq(op, 266) else xa_aluri_size(dst, imm)))), gtbl, ltbl, brflags, (
                xa_enc_add32ri_raw(dst, imm, acc)
                if al_num_eq(op, 266)
                else xa_enc_aluri_raw(op, dst, imm, acc)
            ))
        elif al_equal(__xar_case_k, 13):
            t1 = tail(ins)
            dst = head(t1)
            imm = head(tail(t1))
            if ((imm >= 0) and (imm <= 127)):
                if al_num_eq(dst, 0):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons(xa_pk2(168, imm), acc))
                elif (dst <= 3):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons((216172782113784054 | (al_wrap((xa_modrm(3, 0, dst) << 8)) | al_wrap((imm << 16)))), acc))
                elif (dst <= 7):
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons((288230376151774784 | (al_wrap((xa_modrm(3, 0, dst) << 16)) | al_wrap((imm << 24)))), acc))
                else:
                    return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, cons(
                        (288230376151774785 | (al_wrap((xa_modrm(3, 0, xa_reg_lo(dst)) << 16)) | al_wrap((imm << 24)))),
                        acc
                    ))
            else:
                rex = xa_rex_b(xa_reg_hi(dst))
                mrm = xa_modrm(3, 0, xa_reg_lo(dst))
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, cons(
                    (504403158265558784 | (rex | (al_wrap((mrm << 16)) | al_wrap(((xa_chk_i32(imm, "test-ri") & 4294967295) << 24))))),
                    acc
                ))
        elif al_equal(__xar_case_k, 15):
            t1 = tail(ins)
            r = head(t1)
            lbl = head(tail(t1))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(141, r, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 16):
            t1 = tail(ins)
            r = head(t1)
            lbl = head(tail(t1))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(139, r, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 17):
            t1 = tail(ins)
            lbl = head(t1)
            r = head(tail(t1))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 7)), gtbl, ltbl, brflags, xa_stream_enc_ripop(137, r, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 18):
            r = head(tail(ins))
            hi = xa_reg_hi(r)
            opb = al_wrap((80 + xa_reg_lo(r)))
            if al_num_eq(hi, 1):
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons((144115188075855937 | al_wrap((opb << 8))), acc))
            else:
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons((72057594037927936 | opb), acc))
        elif al_equal(__xar_case_k, 19):
            r = head(tail(ins))
            hi = xa_reg_hi(r)
            opb = al_wrap((88 + xa_reg_lo(r)))
            if al_num_eq(hi, 1):
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 2)), gtbl, ltbl, brflags, cons((144115188075855937 | al_wrap((opb << 8))), acc))
            else:
                return xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons((72057594037927936 | opb), acc))
        elif al_equal(__xar_case_k, 21):
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 1)), gtbl, ltbl, brflags, cons(72057594037928131, acc))
        elif al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30):
            fields = tail(ins)
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 3)), gtbl, ltbl, brflags, cons(xa_enc_rr_word(xa_alu_rr_opcode(op), head(fields), head(tail(fields))), acc))
        elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36):
            args = tail(ins)
            dst = head(args)
            cnt = head(tail(args))
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + xa_shiftri_size(cnt))), gtbl, ltbl, brflags, xa_enc_shiftr_raw(op, dst, cnt, acc))
        elif al_equal(__xar_case_k, 37):
            t1 = tail(ins)
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + 4)), gtbl, ltbl, brflags, xa_enc_imulrr_raw(head(t1), head(tail(t1)), acc))
        else:
            sz = xa_inst_size(ins, va)
            nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc)
            return xa_stream_fn_pass2_loop(rest, al_wrap((va + sz)), gtbl, ltbl, brflags, nacc)

# Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`.
def xa_stream_fn_pass2_unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        rest = tail(insts)
        op = head(ins)
        va = al_wrap((vbase + pos))
        __xar_case_k = op
        if al_equal(__xar_case_k, 50):
            pad = xa_align8_pad(pos)
            return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xa_push_zeros_raw(pad, acc))
        elif al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 191) or al_equal(__xar_case_k, 267):
            pad = (
                xa_align16_pad(pos)
                if al_num_eq(op, 51)
                else xa_align_op_pad(ins, pos, (63 if al_num_eq(op, 267) else 31))
            )
            return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + pad)), vbase, gtbl, ltbl, brflags, xa_push_nops_raw(pad, acc))
        elif al_equal(__xar_case_k, 5):
            t1 = tail(ins)
            cc = head(t1)
            lbl = head(tail(t1))
            issh = (head(brflags) if pairp(brflags) else None)
            nbr = (tail(brflags) if pairp(brflags) else None)
            if al_truthy(issh):
                return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 2)), vbase, gtbl, ltbl, nbr, xa_enc_jccs_raw(cc, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
            else:
                return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 6)), vbase, gtbl, ltbl, nbr, xa_stream_enc_jcc(cc, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        elif al_equal(__xar_case_k, 7):
            lbl = head(tail(ins))
            issh = (head(brflags) if pairp(brflags) else None)
            nbr = (tail(brflags) if pairp(brflags) else None)
            if al_truthy(issh):
                return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 2)), vbase, gtbl, ltbl, nbr, xa_enc_jmps_raw_to(lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
            else:
                return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + 5)), vbase, gtbl, ltbl, nbr, xa_stream_enc_rel5(233, lbl, va, (ltbl if numberp(lbl) else gtbl), acc))
        else:
            sz = xa_inst_size(ins, pos)
            nacc = xa_stream_fn_enc_inst(ins, va, gtbl, ltbl, acc)
            return xa_stream_fn_pass2_unaligned(rest, al_wrap((pos + sz)), vbase, gtbl, ltbl, brflags, nacc)

# Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path.
def xa_align_req_mask(insts, m: int) -> int:
    if (insts is None):
        return m
    else:
        op = head(head(insts))
        if al_num_eq(op, 267):
            return 63
        elif al_num_eq(op, 191):
            return xa_align_req_mask(tail(insts), 31)
        else:
            return xa_align_req_mask(tail(insts), m)

# Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback.
def xa_stream_fn_pass2(insts, pos, vbase, gtbl, ltbl, brflags, acc):
    if (al_num_eq((vbase & 63), 0) or al_num_eq((vbase & xa_align_req_mask(insts, 15)), 0)):
        return xa_stream_fn_pass2_loop(insts, al_wrap((vbase + pos)), gtbl, ltbl, brflags, acc)
    else:
        return xa_stream_fn_pass2_unaligned(insts, pos, vbase, gtbl, ltbl, brflags, acc)

# Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
# or relaxed label layout, and encodes pass-2 bytes.
def xa_stream_add_fn_ir_norm(ninsts, pos, vbase, gtbl, acc):
    p1 = xa_stream_pass1_align_fn(ninsts, pos, 0, None, 0)
    if (p1 is None):
        return xa_stream_add_fn_ir_norm(xa_norm_insts_loop(ninsts, None), pos, vbase, gtbl, acc)
    else:
        endpos = nth(0, p1)
        tailrun = nth(1, p1)
        evts = nth(2, p1)
        nlbls = nth(3, p1)
        hasbr = nth(4, p1)
        if al_num_eq(nlbls, 0):
            return [endpos, gtbl, xa_stream_fn_pass2(ninsts, pos, vbase, gtbl, None, None, acc)]
        elif (hasbr is None):
            fevts = reverse(evts)
            usemap = al_bool((nlbls > 8))
            tp = xa_apply_evts_nobr(fevts, vbase, usemap, gtbl, ({} if al_truthy(usemap) else None))
            gtbl1 = head(tp)
            ltbl1 = tail(tp)
            nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, None, acc)
            return [endpos, gtbl1, nacc]
        else:
            fevts = reverse(evts)
            usemap = al_bool((nlbls > 8))
            tbla = (xa_build_tbla_map(fevts, {}) if al_truthy(usemap) else xa_build_tbla_alist(fevts, None))
            rel = xa_relax_fn_events(fevts, pos, vbase, tbla, usemap, gtbl, ({} if al_truthy(usemap) else None), None)
            newpos = al_wrap((head(rel) + tailrun))
            gtbl1 = nth(1, rel)
            ltbl1 = nth(2, rel)
            brflags = nth(3, rel)
            nacc = xa_stream_fn_pass2(ninsts, pos, vbase, gtbl1, ltbl1, brflags, acc)
            return [newpos, gtbl1, nacc]

# Relax and stream-encode one function's IR without polluting the global label table with numeric local labels.
def xa_stream_add_fn_ir(insts, vbase, sst):
    return xa_stream_add_fn_ir_norm(xa_x64_compact_tc_stores(xa_norm_insts(insts)), head(sst), vbase, nth(1, sst), nth(2, sst))

# Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
# `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
def xa_stream_resolve_rels_rev(rrels, last, cvbase, tbl, acc):
    if (rrels is None):
        return list(acc)
    else:
        rent = head(rrels)
        fwd_idx = al_wrap((last - head(rent)))
        el = tail(rent)
        lbl = head(el)
        dst = tbl.get(lbl)
        if (dst is None):
            raise RuntimeError(("Unknown x86 label: " + xa_gas_lbl(lbl)))
        else:
            nxt = al_wrap((cvbase + tail(el)))
            rel = al_wrap((dst - nxt))
            if ((rel >= -2147483648) and (rel <= 2147483647)):
                pk = (288230376151711744 | (rel & 4294967295))
                return xa_stream_resolve_rels_rev(tail(rrels), last, cvbase, tbl, cons(fwd_idx, cons(pk, acc)))
            else:
                raise RuntimeError(("32-bit immediate/disp/rel out of range: " + xa_gas_lbl(lbl)))

# Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches.
def xa_stream_resolve_rels(rels, last, cvbase, tbl, acc):
    if (rels is None):
        return list(None)
    elif (tbl is None):
        raise RuntimeError(("Unknown x86 label: " + xa_gas_lbl(head(tail(head(rels))))))
    else:
        return xa_stream_resolve_rels_rev(reverse(rels), last, cvbase, tbl, None)

# Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map.
def xa_stream_resolve_chunk(el, tbl):
    pvec = al_at(el, 0)
    plen = al_at(el, 1)
    rels = al_at(el, 2)
    cvbase = al_at(el, 3)
    rvec = xa_stream_resolve_rels(rels, al_wrap((plen - 1)), cvbase, tbl, None)
    return [pvec, rvec]

# Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk.
def xa_stream_resolve_ref(el, rem, tbl, out):
    lbl = head(el)
    dst = xa_lookup_label(lbl, tbl)
    nxt = tail(el)
    rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl)
    pk = xa_pk_u32(rel)
    return xa_stream_resolve_loop(rem, tbl, cons(pk, out))

# Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
# `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
def xa_stream_resolve_chunk_task(task):
    el = head(task)
    return xa_stream_resolve_rels(al_at(el, 2), al_wrap((al_at(el, 1) - 1)), al_at(el, 3), tail(task), None)

# Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution.
def xa_stream_collect_vec_tasks(revacc, tbl, cnt, acc):
    if (revacc is None):
        return cons(cnt, acc)
    else:
        el = head(revacc)
        if vecp(el):
            return xa_stream_collect_vec_tasks(tail(revacc), tbl, al_wrap((cnt + 1)), cons(cons(el, tbl), acc))
        else:
            return xa_stream_collect_vec_tasks(tail(revacc), tbl, cnt, acc)

# Convert a list of tasks into a vector for `pmap-vec`.
def xa_stream_tasks_to_vec(xs):
    if (xs is None):
        return []
    else:
        return vec(*xs)

# Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
# patching scalar rel32 refs.
def xa_stream_resolve_par_loop(revacc, tbl, res_vec, vidx, out):
    if (revacc is None):
        return out
    else:
        el = head(revacc)
        if pairp(el):
            lbl = head(el)
            dst = xa_lookup_label(lbl, tbl)
            nxt = tail(el)
            rel = xa_chk_i32_lbl(al_wrap((dst - nxt)), lbl)
            pk = xa_pk_u32(rel)
            return xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, vidx, cons(pk, out))
        elif vecp(el):
            return xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, al_wrap((vidx + 1)), cons([al_at(el, 0), al_at(res_vec, vidx)], out))
        else:
            return xa_stream_resolve_par_loop(tail(revacc), tbl, res_vec, vidx, cons(el, out))

# Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist.
def xa_stream_resolve_all(revacc, tbl, out):
    vc = xa_stream_collect_vec_tasks(revacc, tbl, 0, None)
    cnt = head(vc)
    if (cnt >= 4):
        tasks = xa_stream_tasks_to_vec(reverse(tail(vc)))
        res_vec = pmap_vec(xa_stream_resolve_chunk_task, tasks)
        return xa_stream_resolve_par_loop(revacc, tbl, res_vec, 0, out)
    else:
        return xa_stream_resolve_loop(revacc, tbl, out)

# Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector.
def xa_stream_resolve_loop(revacc, tbl, out):
    if (revacc is None):
        return out
    else:
        el = head(revacc)
        if pairp(el):
            return xa_stream_resolve_ref(el, tail(revacc), tbl, out)
        elif vecp(el):
            return xa_stream_resolve_loop(tail(revacc), tbl, cons(xa_stream_resolve_chunk(el, tbl), out))
        else:
            return xa_stream_resolve_loop(tail(revacc), tbl, cons(el, out))

# Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
# initialized records, or members of a range traversed through start/end labels.
def xa_rt_bss_buffer_p(lbl):
    return (
        al_equal(lbl, "rt_actor_buckets") or
        (
            al_equal(lbl, "rt_pool_l0_inline_job") or
            (
                al_equal(lbl, "rt_pool_l1_inline_job") or
                (
                    al_equal(lbl, "rt_peer_buckets") or
                    (
                        al_equal(lbl, "rt_conn_pend") or
                        (
                            al_equal(lbl, "rt_hs_slots") or
                            (
                                al_equal(lbl, "rt_unix_fd_tab") or
                                (
                                    al_equal(lbl, "rt_shm_tab") or
                                    (
                                        al_equal(lbl, "rt_proc_tab") or
                                        (
                                            al_equal(lbl, "rt_mmap_tab") or
                                            (
                                                al_equal(lbl, "rt_uring_tab") or
                                                (
                                                    al_equal(lbl, "rt_pal_futex_table") or
                                                    (
                                                        al_equal(lbl, "rt_lib_init_errbuf") or
                                                        (
                                                            al_equal(lbl, "rt_lib_pool_thr") or
                                                            (al_equal(lbl, "rt_slab_pool") or al_equal(lbl, "xa_qs_cells"))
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

# Recognize an optional alignment before the next object in either target's data IR.
# local
def xa_rt_bss_next_label_p(forms, label_op):
    op = caar(forms)
    return (
        al_bool((forms is None)) or
        (
            al_eq(op, label_op) or
            (
                (al_eq(op, 50) or (al_eq(op, 51) or (al_eq(op, sym("align8")) or al_eq(op, sym("align16"))))) and
                al_eq(head(head(tail(forms))), label_op)
            )
        )
    )

# Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
# so every remaining directive sees the same offset modulo the strongest data alignment (16).
# local
def xa_rt_bss_split_loop(forms, label_op, zero_op, acc, size, labels):
    if (forms is None):
        return cons(reverse(acc), cons(size, reverse(labels)))
    else:
        f = head(forms)
        rem = tail(forms)
        z = head(rem)
        n = (nth(1, z) if (al_eq(head(f), label_op) and al_eq(head(z), zero_op)) else 0)
        if ((n > 0) and
            al_num_eq((n & 15), 0) and
            al_truthy(xa_rt_bss_buffer_p(nth(1, f))) and
            (not al_eq(caar(acc), label_op)) and
            al_truthy(xa_rt_bss_next_label_p(tail(rem), label_op))):
            return xa_rt_bss_split_loop(tail(rem), label_op, zero_op, acc, al_wrap((size + n)), cons(cons(nth(1, f), size), labels))
        else:
            return xa_rt_bss_split_loop(rem, label_op, zero_op, cons(f, acc), size, labels)

# Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets).
def xa_rt_bss_split(forms, label_op, zero_op):
    return xa_rt_bss_split_loop(forms, label_op, zero_op, None, 0, None)

# Bind the relocated zero-buffer labels in a static address table or an object offset map.
def xa_rt_bss_bind_labels(labels, base, tbl):
    if (labels is None):
        return tbl
    else:
        lbl_off = head(labels)
        return xa_rt_bss_bind_labels(tail(labels), base, xa_lbl_put(head(lbl_off), al_wrap((base + tail(lbl_off))), tbl))

# Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
# `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
def xa_stream_finish_elf_opts(sst, rtdata, udata, bsssize, note_desc):
    return al_at(xa_stream_finish_elf_parts(sst, rtdata, udata, bsssize, note_desc), 0)

# `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
# data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
# build (src/xa_dwarf.aln) describes the unchanged image.
def xa_stream_finish_elf_parts(sst, rtdata, udata, bsssize, note_desc):
    vbase = 4194304
    codeend = head(sst)
    tbl1 = nth(1, sst)
    codeacc = nth(2, sst)
    dataoff = xa_page_align(codeend)
    datavaddr = (vbase + dataoff)
    rt_split = xa_rt_bss_split(rtdata, 0, 49)
    u_split = xa_rt_bss_split(udata, 0, 49)
    prd = xa_pass1_data(head(rt_split), 0, datavaddr, tbl1)
    rtnorm = head(prd)
    rtdsz = head(tail(prd))
    pud = xa_pass1_data(head(u_split), rtdsz, datavaddr, tail(tail(prd)))
    unorm = head(pud)
    datasz = head(tail(pud))
    tbl2 = tail(tail(pud))
    bssbase = al_wrap((datasz + xa_align8_pad(datasz)))
    bssend = al_wrap((bssbase + bsssize))
    rt_bss_size = head(tail(rt_split))
    rt_bss_base = (bssend if al_num_eq(rt_bss_size, 0) else al_wrap((bssend + xa_align16_pad(bssend))))
    u_bss_size = head(tail(u_split))
    u_bss_base = (
        lambda e:
            (e if al_num_eq(u_bss_size, 0) else al_wrap((e + xa_align16_pad(e))))
    )(al_wrap((rt_bss_base + rt_bss_size)))
    tbl3a = xa_rt_bss_bind_labels(tail(tail(rt_split)), al_wrap((datavaddr + rt_bss_base)), xa_lbl_put("xa_bss_base", al_wrap((datavaddr + bssbase)), tbl2))
    tbl3 = xa_rt_bss_bind_labels(tail(tail(u_split)), al_wrap((datavaddr + u_bss_base)), tbl3a)
    entry = xa_lookup_label("_start", tbl3)
    dmemsz = al_wrap((u_bss_base + u_bss_size))
    padlen = (dataoff - codeend)
    r5a = xa_pass2_raw_loop(rtnorm, 0, datavaddr, tbl3, None)
    r5 = xa_pass2_raw_loop(unorm, rtdsz, datavaddr, tbl3, r5a)
    datachunks = reverse(r5)
    bodychunks = xa_stream_resolve_all(codeacc, tbl3, xa_push_zeros_raw(padlen, datachunks))
    note_p = al_bool((not (note_desc is None)))
    h0 = xa_push_elf_ehdr_phnum_raw(entry, (3 if al_truthy(note_p) else 2), None)
    h1 = xa_push_elf_phdr_raw(5, 0, vbase, codeend, codeend, h0)
    h2 = xa_push_elf_phdr_raw(6, dataoff, datavaddr, datasz, dmemsz, h1)
    h3 = xa_push_zeros_raw(xa_elf_hdr_pad((xa_elf_air_jit_code_off() if al_truthy(note_p) else xa_elf_code_off()), (272 if al_truthy(note_p) else 176)), (xa_push_air_jit_note_raw(vbase, note_desc, h2) if al_truthy(note_p) else h2))
    chunks = xa_rev_prepend(h3, bodychunks)
    totbytes = (dataoff + datasz)
    return [cons(totbytes, chunks), tbl3, codeend, dataoff, datasz, dmemsz, note_p]

# Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses.
def xa_stream_finish_jit(sst, udata, jitvbase):
    codeend = head(sst)
    tbl1 = nth(1, sst)
    codeacc = nth(2, sst)
    dnorm = xa_norm_insts(udata)
    dataoff = xa_page_align(codeend)
    datavaddr = (jitvbase + dataoff)
    p1d = xa_pass1_loop(dnorm, 0, datavaddr, tbl1)
    datasz = head(p1d)
    tbl2 = tail(p1d)
    initaddr = xa_lookup_label("xa_init_program", tbl2)
    expaddr = xa_lookup_label("xa_exports_table", tbl2)
    gsaddr = xa_lookup_label("xa_user_globals_start", tbl2)
    geaddr = xa_lookup_label("xa_user_globals_end", tbl2)
    padlen = (dataoff - codeend)
    r2 = xa_push_zeros_raw(padlen, codeacc)
    r3 = xa_pass2_raw_loop(dnorm, 0, datavaddr, tbl2, r2)
    chunks = xa_stream_resolve_loop(r3, tbl2, None)
    totbytes = (dataoff + datasz)
    return [totbytes, dataoff, initaddr, expaddr, gsaddr, geaddr, chunks]

# Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text.
def xa_pk_hex_loop(val: int, cnt: int, acc: XaIrStrList) -> str:
    if (cnt <= 0):
        return xa_join_rev(acc)
    else:
        b = (val & 255)
        nxt = (val >> 8)
        return xa_pk_hex_loop(nxt, al_wrap((cnt - 1)), cons(xa_hex_byte(b), acc))

# Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order.
def xa_pvec_chunk_hex_loop(pvec: list[int], plen: int, rvec: list[int], rlen: int, pi: int, ri: int, acc: XaIrStrList) -> str:
    if (pi >= plen):
        return xa_join_rev(acc)
    else:
        has_rel = (al_bool((ri < rlen)) and al_bool(al_num_eq(pi, al_vec_ref(rvec, ri))))
        v = (al_vec_ref(rvec, al_wrap((ri + 1))) if al_truthy(has_rel) else al_vec_ref(pvec, pi))
        nri = (al_wrap((ri + 2)) if al_truthy(has_rel) else ri)
        h = (xa_hex_zeros_loop((0 - v), None) if (v < 0) else xa_pk_hex_loop(v, (v >> 56), None))
        return xa_pvec_chunk_hex_loop(pvec, plen, rvec, rlen, al_wrap((pi + 1)), nri, cons(h, acc))

# Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex.
def xa_chunk_to_hex(ch) -> str:
    if stringp(ch):
        return xa_hex_ascii(ch)
    elif vecp(ch):
        pvec = al_at(ch, 0)
        rvec = al_at(ch, 1)
        return xa_pvec_chunk_hex_loop(pvec, al_len(pvec), rvec, al_len(rvec), 0, 0, None)
    elif (ch < 0):
        return xa_hex_zeros_loop((0 - ch), None)
    else:
        cnt = (ch >> 56)
        return xa_pk_hex_loop(ch, cnt, None)

# Tail-recursively convert an entire packed ELF chunk list into one hex string.
def xa_chunks_to_hex_loop(xs: list[Any], acc: XaIrStrList) -> str:
    if (xs is None):
        return xa_join_rev(acc)
    else:
        return xa_chunks_to_hex_loop(tail(xs), cons(xa_chunk_to_hex(head(xs)), acc))

# Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
# within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
def xa_chunks_to_hex_safe_loop(xs: list[Any], tot: int, acc: XaIrStrList):
    if (xs is None):
        if (tot <= 67108864):
            return xa_join_rev(acc)
        else:
            return reverse(acc)
    else:
        h = xa_chunk_to_hex(head(xs))
        return xa_chunks_to_hex_safe_loop(tail(xs), (tot + al_len(h)), cons(h, acc))

# Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF).
def xa_chunks_to_hex_safe(xs: list[Any]):
    return xa_chunks_to_hex_safe_loop(xs, 0, None)

# Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc.
def xa_obj_unpack_pk(val, cnt, acc):
    if (cnt <= 0):
        return acc
    else:
        return xa_obj_unpack_pk((val >> 8), al_wrap((cnt - 1)), cons((val & 255), acc))

# Push raw bytes of string s[i..lim) onto reversed byte list acc.
def xa_obj_unpack_str(s, i, lim, acc):
    if (i >= lim):
        return acc
    else:
        return xa_obj_unpack_str(s, al_wrap((i + 1)), lim, cons(al_at(s, i), acc))

# Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255).
def xa_obj_unpack_chunks_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ch = head(xs)
        return xa_obj_unpack_chunks_loop(tail(xs), (xa_obj_unpack_str(ch, 0, al_len(ch), acc) if stringp(ch) else (xa_gcd_zeros((0 - ch), acc) if (ch < 0) else xa_obj_unpack_pk(ch, (ch >> 56), acc))))

# Grow zero padding geometrically so a large .zero form never allocates one cell per byte.
# local
def xa_obj_zero_str_loop(n, zeros):
    sz = al_len(zeros)
    left = al_wrap((n - sz))
    if al_num_eq(left, 0):
        return zeros
    elif (left < 0):
        return al_sub(zeros, 0, n)
    elif (left < sz):
        return (zeros + al_sub(zeros, 0, left))
    else:
        return xa_obj_zero_str_loop(n, (zeros + zeros))

# Decode one raw-encoder chunk without exploding its packed bytes into individual cells.
# local
def xa_obj_chunk_str(ch):
    if stringp(ch):
        return ch
    elif (ch < 0):
        return xa_obj_zero_str_loop(al_wrap((0 - ch)), bytes_u64(0))
    else:
        n = (ch >> 56)
        __xar_case_k = n
        if al_equal(__xar_case_k, 1):
            return bytes_byte((ch & 255))
        elif al_equal(__xar_case_k, 4):
            return bytes_u32((ch & 4294967295))
        else:
            return al_sub(bytes_u64(ch), 0, n)

# Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy.
# local
def xa_obj_chunks_str_loop(xs, blk, nblk, done):
    if (xs is None):
        return bytes_concat((done if (blk is None) else cons(bytes_concat(blk), done)))
    elif (nblk >= 1024):
        return xa_obj_chunks_str_loop(xs, None, 0, cons(bytes_concat(blk), done))
    else:
        return xa_obj_chunks_str_loop(tail(xs), cons(xa_obj_chunk_str(head(xs)), blk), al_wrap((nblk + 1)), done)

# Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives.
def xa_obj_chunks_str(xs):
    return xa_obj_chunks_str_loop(xs, None, 0, None)

# Return true when label string starts with '.' (compiler-internal basic-block label).
def xa_obj_dot_lbl_p(s):
    return (
        (
            (
                True
                if al_num_eq(al_at(s, 0), 46)
                else (string_eq_at(s, 0, "xdbg_") if (al_len(s) >= 5) else None)
            )
            if (al_len(s) > 0)
            else None
        )
        if stringp(s)
        else None
    )

# Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
# a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
def xa_obj_x64_pass1(insts, pos, lmap, rev_ord):
    if (insts is None):
        return [pos, lmap, reverse(rev_ord)]
    else:
        ins = head(insts)
        op = head(ins)
        if al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in lmap):
                raise RuntimeError(("xa-emit-x64-obj-bundle: duplicate label definition: " + str(lbl)))
            else:
                return xa_obj_x64_pass1(tail(insts), pos, map_put(lmap, lbl, pos), cons(cons(lbl, pos), rev_ord))
        else:
            return xa_obj_x64_pass1(tail(insts), al_wrap((pos + xa_inst_size(ins, pos))), lmap, rev_ord)

# Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none.
def xa_obj_x64_next_nondot_off(ord, sec_end):
    if (ord is None):
        return sec_end
    elif ((not stringp(head(head(ord)))) or al_truthy(xa_obj_dot_lbl_p(head(head(ord))))):
        return xa_obj_x64_next_nondot_off(tail(ord), sec_end)
    else:
        return tail(head(ord))

# Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size.
def xa_obj_x64_mk_sec_syms(ord, sec, sec_end, kind, acc):
    if (ord is None):
        return reverse(acc)
    else:
        cur = head(ord)
        nm = head(cur)
        off = tail(cur)
        if (not stringp(nm)):
            return xa_obj_x64_mk_sec_syms(tail(ord), sec, sec_end, kind, acc)
        else:
            sz = (0 if al_truthy(xa_obj_dot_lbl_p(nm)) else (al_wrap((xa_obj_x64_next_nondot_off(tail(ord), sec_end) - off)) if al_eq(kind, sym("func")) else (al_wrap((tail(head(tail(ord))) - off)) if pairp(tail(ord)) else al_wrap((sec_end - off)))))
            return xa_obj_x64_mk_sec_syms(tail(ord), sec, sec_end, kind, cons([nm, sec, off, (0 if (sz < 0) else sz), kind], acc))

# Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined.
def xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m):
    if (lbl in text_m):
        return sym("text")
    elif (lbl in data_m):
        return sym("data")
    elif (lbl in bss_m):
        return sym("bss")
    elif (lbl in ext_m):
        return sym("ext")
    else:
        raise RuntimeError(("xa-emit-x64-obj-bundle: undefined symbol reference: " + lbl))

# Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`.
# local
def xa_obj_x64_enc_movdqu_xrip(ins, pos, sz, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc):
    x = xa_chk_reg16(nth(1, ins), "movdqu-xrip")
    lbl = nth(2, ins)
    hi = xa_reg_hi(x)
    mrm = xa_modrm(0, xa_reg_lo(x), 5)
    skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m)
    local_p = (al_eq(skind, sym("text")) and al_bool((not stringp(lbl))))
    disp = (al_wrap((text_m.get(lbl) - al_wrap((pos + sz)))) if al_truthy(local_p) else 0)
    pfx = (xa_pk5(243, 68, 15, 111, mrm) if al_num_eq(hi, 1) else xa_pk4(243, 15, 111, mrm))
    nb = cons(xa_pk_u32(disp), cons(pfx, bytes_acc))
    nr = (
        rels_acc
        if al_truthy(local_p)
        else cons(
            [
                al_wrap((pos + (5 if al_num_eq(hi, 1) else 4))),
                sym("x64-pc32"),
                skind,
                lbl,
                0,
                al_wrap((pos + sz))
            ],
            rels_acc
        )
    )
    return cons(nb, nr)

# Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
# RIP and external PLT32 relocs.
def xa_obj_x64_pass2_code(insts, pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc):
    if (insts is None):
        return cons(bytes_acc, reverse(rels_acc))
    else:
        ins = head(insts)
        op = head(ins)
        sz = xa_inst_size(ins, pos)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_obj_x64_pass2_code(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 9):
            lbl = nth(1, ins)
            if (lbl in text_m):
                return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_rel5_dst((232 if al_num_eq(op, 9) else 233), lbl, text_m.get(lbl), pos, bytes_acc), rels_acc)
            elif (lbl in ext_m):
                return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, cons(xa_pk1_u32((232 if al_num_eq(op, 9) else 233), 0), bytes_acc), cons([al_wrap((pos + 1)), sym("x64-plt32"), sym("ext"), lbl, 0, al_wrap((pos + 5))], rels_acc))
            else:
                raise RuntimeError(("xa-emit-x64-obj-bundle: undefined call/jmp target: " + lbl))
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 8):
            lbl = (nth(1, ins) if al_num_eq(op, 8) else nth(2, ins))
            dst = text_m.get(lbl)
            if (dst is None):
                raise RuntimeError(("xa-emit-x64-obj-bundle: undefined intra-text branch target: " + lbl))
            else:
                nb = (lambda __xar_k: (xa_enc_jcc_dst(nth(1, ins), lbl, dst, pos, bytes_acc) if al_equal(__xar_k, 5) else (xa_enc_jccs_raw(nth(1, ins), lbl, pos, text_m, bytes_acc) if al_equal(__xar_k, 6) else xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc))))(op)
                return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, rels_acc)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17):
            lbl = (nth(1, ins) if al_num_eq(op, 17) else nth(2, ins))
            r = (nth(2, ins) if al_num_eq(op, 17) else nth(1, ins))
            opc = (lambda __xar_k: (141 if al_equal(__xar_k, 15) else (139 if al_equal(__xar_k, 16) else 137)))(op)
            skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m)
            local_p = (al_eq(skind, sym("text")) and al_bool((not stringp(lbl))))
            disp = (al_wrap((text_m.get(lbl) - al_wrap((pos + 7)))) if al_truthy(local_p) else 0)
            nb = cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(r), 0), opc, xa_modrm(0, xa_reg_lo(r), 5), disp), bytes_acc)
            nr = (
                rels_acc
                if al_truthy(local_p)
                else cons([al_wrap((pos + 3)), sym("x64-pc32"), skind, lbl, 0, al_wrap((pos + 7))], rels_acc)
            )
            return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, nr)
        elif al_equal(__xar_case_k, 180):
            res = xa_obj_x64_enc_movdqu_xrip(ins, pos, sz, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
            return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, head(res), tail(res))
        elif al_equal(__xar_case_k, 47):
            raise RuntimeError(("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: " + str(nth(1, ins))))
        else:
            return xa_obj_x64_pass2_code(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_inst_raw(ins, pos, text_m, bytes_acc), rels_acc)

# Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries.
def xa_obj_x64_pass2_data(insts, pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc):
    if (insts is None):
        return cons(bytes_acc, reverse(rels_acc))
    else:
        ins = head(insts)
        op = head(ins)
        sz = xa_inst_size(ins, pos)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_obj_x64_pass2_data(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
        elif al_equal(__xar_case_k, 46):
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + 8)), text_m, data_m, bss_m, ext_m, xa_push_data_u64_raw(nth(1, ins), bytes_acc), rels_acc)
        elif al_equal(__xar_case_k, 47):
            lbl = nth(1, ins)
            skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m)
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + 8)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(8, bytes_acc), cons([pos, skind, lbl, 0], rels_acc))
        elif al_equal(__xar_case_k, 48):
            s = nth(1, ins)
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + al_len(s))), text_m, data_m, bss_m, ext_m, xa_push_ascii_raw(s, bytes_acc), rels_acc)
        elif al_equal(__xar_case_k, 49):
            n = nth(1, ins)
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + n)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(n, bytes_acc), rels_acc)
        elif al_equal(__xar_case_k, 50):
            pad = xa_align8_pad(pos)
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + pad)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(pad, bytes_acc), rels_acc)
        elif al_equal(__xar_case_k, 51):
            pad = xa_align16_pad(pos)
            return xa_obj_x64_pass2_data(tail(insts), al_wrap((pos + pad)), text_m, data_m, bss_m, ext_m, xa_push_zeros_raw(pad, bytes_acc), rels_acc)
        else:
            raise RuntimeError(("xa-emit-x64-obj-bundle: unsupported .data opcode: " + str(op)))

# Build a lookup map from a list of string keys to t.
def xa_obj_x64_str_set(xs, m):
    if (xs is None):
        return m
    else:
        return xa_obj_x64_str_set(tail(xs), map_put(m, head(xs), True))

# Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records.
def xa_obj_x64_index_bss(pairs, m, syms):
    if (pairs is None):
        return cons(m, reverse(syms))
    else:
        p = head(pairs)
        nm = head(p)
        off = tail(p)
        return xa_obj_x64_index_bss(tail(pairs), map_put(m, nm, off), cons([nm, sym("bss"), off, 0, sym("obj")], syms))

# Build a name -> sym-record lookup map from local symbol definitions.
def xa_obj_x64_sym_map(syms, m):
    if (syms is None):
        return m
    else:
        return xa_obj_x64_sym_map(tail(syms), map_put(m, nth(0, head(syms)), head(syms)))

# Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs.
def xa_obj_x64_resolve_globals(gdefs, sym_m, acc):
    if (gdefs is None):
        return reverse(acc)
    else:
        g = head(gdefs)
        if pairp(g):
            return xa_obj_x64_resolve_globals(tail(gdefs), sym_m, cons(g, acc))
        else:
            hit = sym_m.get(g)
            if (hit is None):
                raise RuntimeError(("xa-emit-x64-obj-bundle: exported global symbol not defined: " + str(g)))
            else:
                return xa_obj_x64_resolve_globals(tail(gdefs), sym_m, cons(hit, acc))

# Look up an optional key in opts alist, returning default when absent.
def xa_obj_x64_opt_get(opts, key, defval):
    if (opts is None):
        return defval
    elif (pairp(head(opts)) and al_equal(head(head(opts)), key)):
        return tail(head(opts))
    else:
        return xa_obj_x64_opt_get(tail(opts), key, defval)

# Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling.
def xa_obj_x64_apply_sym_names(syms, name_m, acc):
    if (syms is None):
        return reverse(acc)
    else:
        s = head(syms)
        hit = (None if (name_m is None) else name_m.get(nth(0, s)))
        return xa_obj_x64_apply_sym_names(tail(syms), name_m, cons(([nth(0, s), nth(1, s), nth(2, s), nth(3, s), nth(4, s), hit] if stringp(hit) else s), acc))

# Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads.
# local
def xa_obj_x64_section_payload(chunks, flat_p):
    if al_truthy(flat_p):
        return xa_obj_chunks_str(chunks)
    else:
        return xa_obj_unpack_chunks_loop(reverse(chunks), None)

# Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
# relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
# old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
# local
def xa_obj_x64_chk_sec_size(bytes, sz, what):
    if al_num_eq(al_len(bytes), sz):
        return bytes
    else:
        raise RuntimeError(("xa-emit-x64-obj-bundle: pass 2 emitted " + (str(al_len(bytes)) + (" " + (what + (" bytes but pass 1 sized " + str(sz)))))))

# Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks.
# local
def xa_emit_x64_obj_bundle_format(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, flat_p):
    ncode0 = xa_norm_insts(code_insts)
    ncode = (nth(2, xa_relax_code_chunk(ncode0, 0, 0, None)) if al_truthy(flat_p) else ncode0)
    ndata = xa_norm_insts(data_insts)
    cp1 = xa_obj_x64_pass1(ncode, 0, {}, None)
    text_sz = nth(0, cp1)
    text_m = nth(1, cp1)
    text_ord = nth(2, cp1)
    dp1 = xa_obj_x64_pass1(ndata, 0, {}, None)
    data_sz = nth(0, dp1)
    data_m = nth(1, dp1)
    data_ord = nth(2, dp1)
    bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None)
    bss_pairs = (
        cons(cons("xa_bss_base", 0), bss_pairs0)
        if (assoc("xa_bss_base", bss_pairs0) is None)
        else bss_pairs0
    )
    bss_r = xa_obj_x64_index_bss(bss_pairs, {}, None)
    rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None)
    bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r))
    bss_syms = xa_append_fast(
        tail(bss_r),
        xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
    )
    ext_m = xa_obj_x64_str_set(ext_syms, {})
    sym_names = xa_obj_x64_opt_get(opts, sym("sym-names"), None)
    text_syms0 = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None)
    text_syms = (text_syms0 if (sym_names is None) else xa_obj_x64_apply_sym_names(text_syms0, sym_names, None))
    data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None)
    local_defs = append(text_syms, append(data_syms, bss_syms))
    sym_m = xa_obj_x64_sym_map(local_defs, {})
    gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None)
    cp2 = xa_obj_x64_pass2_code(ncode, 0, text_m, data_m, bss_m, ext_m, None, None)
    text_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(cp2), flat_p), text_sz, ".text")
    dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None)
    data_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(dp2), flat_p), data_sz, ".data")
    tmap = xa_obj_map_num_trelocs(tail(cp2), text_m, data_m, {}, None, None)
    dmap = xa_obj_map_num_drelocs(tail(dp2), text_m, data_m, nth(2, tmap), nth(1, tmap), None)
    trelocs = nth(0, tmap)
    drelocs = nth(0, dmap)
    local_defs_all = xa_append_fast(local_defs, reverse(nth(1, dmap)))
    lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None)
    lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "")
    return [
        "x86-64",
        "linux",
        "elf64",
        lib_p,
        lib_pfx,
        0,
        0,
        text_bytes,
        data_bytes,
        bss_size,
        trelocs,
        drelocs,
        local_defs_all,
        gdefs_resolved,
        ext_syms
    ]

# Preserve the byte-list bundle interface for direct, unoptioned assembler callers.
def xa_emit_x64_obj_bundle(code_insts, data_insts, bss_size, global_defs, ext_syms, opts):
    return xa_emit_x64_obj_bundle_format(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, None)

# Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32).
def xa_enc_r15op_raw(opc, r, off, acc):
    rex = xa_rex(1, xa_reg_hi(r), 0, 1)
    mrm = xa_modrm(2, xa_reg_lo(r), 7)
    d32 = xa_chk_i32(off, "tc-r15-offset")
    return cons(xa_pk3_u32(rex, opc, mrm, d32), acc)

# Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32).
def xa_enc_mov_r15i64_raw(off, imm, acc):
    o32 = xa_chk_i32(off, "tc-r15-imm-off")
    i32 = xa_chk_i32(imm, "tc-r15-imm-val")
    __th_1 = acc
    __th_2 = cons(xa_pk3_u32(73, 199, 135, o32), __th_1)
    return cons(xa_pk_u32(i32), __th_2)

# Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
# pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
def xa_inst_size_opts(ins, pos, tc_r15_p):
    op = head(ins)
    if al_num_eq(op, 182):
        return 8
    elif (al_truthy(tc_r15_p) and (al_num_eq(op, 70) or al_num_eq(op, 71))):
        return 7
    elif (al_truthy(tc_r15_p) and al_num_eq(op, 150)):
        return 11
    else:
        return xa_inst_size(ins, pos)

# Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks.
def xa_enc_inst_raw_opts(ins, vaddr, lbls, acc, tc_r15_p, win64_p):
    op = head(ins)
    if (al_truthy(win64_p) and al_num_eq(op, 53)):
        raise RuntimeError("xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64")
    elif (al_truthy(tc_r15_p) and (al_num_eq(op, 177) or al_num_eq(op, 178))):
        raise RuntimeError("xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode")
    elif (al_truthy(tc_r15_p) and al_num_eq(op, 70)):
        return xa_enc_r15op_raw(139, nth(1, ins), nth(2, ins), acc)
    elif (al_truthy(tc_r15_p) and al_num_eq(op, 71)):
        return xa_enc_r15op_raw(137, nth(2, ins), nth(1, ins), acc)
    elif (al_truthy(tc_r15_p) and al_num_eq(op, 150)):
        return xa_enc_mov_r15i64_raw(nth(1, ins), nth(2, ins), acc)
    elif (al_truthy(win64_p) and al_num_eq(op, 182)):
        return cons(xa_pk_u32(xa_chk_i32(nth(1, ins), "win64-probe")), cons(xa_pk4(72, 133, 164, 36), acc))
    else:
        return xa_enc_inst_raw(ins, vaddr, lbls, acc)

# Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error).
def xa_obj_x64_pass1_opts(insts, pos, lmap, rev_ord, tc_r15_p):
    if (insts is None):
        return [pos, lmap, reverse(rev_ord)]
    else:
        ins = head(insts)
        op = head(ins)
        if al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in lmap):
                raise RuntimeError(("xa-emit-x64-obj-bundle-opts: duplicate label definition: " + str(lbl)))
            else:
                return xa_obj_x64_pass1_opts(tail(insts), pos, map_put(lmap, lbl, pos), cons(cons(lbl, pos), rev_ord), tc_r15_p)
        else:
            return xa_obj_x64_pass1_opts(tail(insts), al_wrap((pos + xa_inst_size_opts(ins, pos, tc_r15_p))), lmap, rev_ord, tc_r15_p)

# Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
# are resolved in place).
def xa_obj_x64_pass2_code_opts(insts, pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc, tc_r15_p, win64_p):
    if (insts is None):
        return cons(bytes_acc, reverse(rels_acc))
    else:
        ins = head(insts)
        op = head(ins)
        sz = xa_inst_size_opts(ins, pos, tc_r15_p)
        __xar_case_k = op
        if al_equal(__xar_case_k, 0):
            return xa_obj_x64_pass2_code_opts(tail(insts), pos, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc, tc_r15_p, win64_p)
        elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 9):
            lbl = nth(1, ins)
            if (lbl in text_m):
                return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_rel5_dst((232 if al_num_eq(op, 9) else 233), lbl, text_m.get(lbl), pos, bytes_acc), rels_acc, tc_r15_p, win64_p)
            elif (lbl in ext_m):
                return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, cons(xa_pk1_u32((232 if al_num_eq(op, 9) else 233), 0), bytes_acc), cons([al_wrap((pos + 1)), sym("x64-plt32"), sym("ext"), lbl, 0, al_wrap((pos + 5))], rels_acc), tc_r15_p, win64_p)
            else:
                raise RuntimeError(("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: " + lbl))
        elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 8):
            lbl = (nth(1, ins) if al_num_eq(op, 8) else nth(2, ins))
            dst = text_m.get(lbl)
            if (dst is None):
                raise RuntimeError(("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: " + lbl))
            else:
                nb = (lambda __xar_k: (xa_enc_jcc_dst(nth(1, ins), lbl, dst, pos, bytes_acc) if al_equal(__xar_k, 5) else (xa_enc_jccs_raw(nth(1, ins), lbl, pos, text_m, bytes_acc) if al_equal(__xar_k, 6) else xa_enc_jmps_raw_to(lbl, pos, text_m, bytes_acc))))(op)
                return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, rels_acc, tc_r15_p, win64_p)
        elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17):
            lbl = (nth(1, ins) if al_num_eq(op, 17) else nth(2, ins))
            r = (nth(2, ins) if al_num_eq(op, 17) else nth(1, ins))
            opc = (lambda __xar_k: (141 if al_equal(__xar_k, 15) else (139 if al_equal(__xar_k, 16) else 137)))(op)
            skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m)
            local_p = (al_eq(skind, sym("text")) and al_bool((not stringp(lbl))))
            disp = (al_wrap((text_m.get(lbl) - al_wrap((pos + 7)))) if al_truthy(local_p) else 0)
            nb = cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(r), 0), opc, xa_modrm(0, xa_reg_lo(r), 5), disp), bytes_acc)
            nr = (
                rels_acc
                if al_truthy(local_p)
                else cons([al_wrap((pos + 3)), sym("x64-pc32"), skind, lbl, 0, al_wrap((pos + 7))], rels_acc)
            )
            return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, nb, nr, tc_r15_p, win64_p)
        elif al_equal(__xar_case_k, 180):
            res = xa_obj_x64_enc_movdqu_xrip(ins, pos, sz, text_m, data_m, bss_m, ext_m, bytes_acc, rels_acc)
            return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, head(res), tail(res), tc_r15_p, win64_p)
        elif al_equal(__xar_case_k, 47):
            raise RuntimeError(("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: " + str(nth(1, ins))))
        else:
            return xa_obj_x64_pass2_code_opts(tail(insts), al_wrap((pos + sz)), text_m, data_m, bss_m, ext_m, xa_enc_inst_raw_opts(ins, pos, text_m, bytes_acc, tc_r15_p, win64_p), rels_acc, tc_r15_p, win64_p)

# Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15).
def xa_obj_x64_win64_nonvol_p(r):
    return (
        al_bool(al_num_eq(r, 3)) or
        (
            al_bool(al_num_eq(r, 5)) or
            (
                al_bool(al_num_eq(r, 6)) or
                (
                    al_bool(al_num_eq(r, 7)) or
                    (
                        al_bool(al_num_eq(r, 12)) or
                        (al_bool(al_num_eq(r, 13)) or (al_bool(al_num_eq(r, 14)) or al_bool(al_num_eq(r, 15))))
                    )
                )
            )
        )
    )

# Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
# ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
def xa_obj_x64_unw_pre_ok_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 19):
        return None
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 40) or al_equal(__xar_case_k, 42) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 245) or al_equal(__xar_case_k, 246) or al_equal(__xar_case_k, 247) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 77) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 120) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 141) or al_equal(__xar_case_k, 143) or al_equal(__xar_case_k, 145) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 183) or al_equal(__xar_case_k, 260) or al_equal(__xar_case_k, 261) or al_equal(__xar_case_k, 266) or al_equal(__xar_case_k, 271) or al_equal(__xar_case_k, 272):
        d = nth(1, ins)
        return al_bool((not (al_equal(d, 4) or al_equal(d, 5))))
    elif al_equal(__xar_case_k, 76):
        d = nth(2, ins)
        return al_bool((not (al_equal(d, 4) or al_equal(d, 5))))
    else:
        return True

# Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
# rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
# With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
# the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
# unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
# reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
def xa_obj_x64_unw_fp_close(fn, ops, pro, nk):
    if (nk <= 30):
        pad = (8 if al_num_eq((nk & 1), 1) else 0)
        f = (al_wrap((al_wrap((nk * 8)) + pad)) >> 4)
        ops1 = (cons([sym("alloc"), pro, 8], ops) if al_num_eq(pad, 8) else ops)
        return cons([sym("set-fpreg"), pro, 5, f], ops1)
    else:
        kept = xa_obj_x64_unw_drop_allocs(fn, ops, al_wrap((nk - 30)))
        return cons([sym("set-fpreg"), nth(1, head(kept)), 5, 15], kept)

# Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
# (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
def xa_obj_x64_unw_drop_allocs(fn, ops, k):
    if (k <= 0):
        return ops
    elif al_eq(head(head(ops)), sym("alloc")):
        return xa_obj_x64_unw_drop_allocs(fn, tail(ops), al_wrap((k - 1)))
    else:
        raise RuntimeError(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " + str(fn)))

# Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
# left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
# prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
def xa_obj_x64_unw_chk_cutoff(fn, mode, insts):
    if al_eq(mode, sym("fppush")):
        return xa_obj_x64_unw_chk_tail_pushes(fn, insts)
    elif (al_eq(mode, sym("nofp")) and
        pairp(insts) and
        al_truthy(xa_obj_x64_unw_prolog_op_p(head(insts)))):
        raise RuntimeError(("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in " + str(fn)))
    else:
        return True

# Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register.
def xa_obj_x64_unw_chk_tail_pushes(fn, insts):
    if (insts is None):
        return True
    elif al_num_eq(head(head(insts)), 20):
        return xa_obj_x64_unw_chk_tail_pushes(fn, tail(insts))
    elif (al_num_eq(head(head(insts)), 18) and
        (not al_truthy(xa_obj_x64_win64_nonvol_p(nth(1, head(insts)))))):
        return xa_obj_x64_unw_chk_tail_pushes(fn, tail(insts))
    elif al_num_eq(head(head(insts)), 18):
        raise RuntimeError(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " + str(fn)))
    else:
        return True

# True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save).
def xa_obj_x64_unw_prolog_op_p(ins):
    op = head(ins)
    return (
        al_bool(al_num_eq(op, 18)) or
        (
            al_bool(al_num_eq(op, 20)) or
            (
                al_bool(al_num_eq(op, 182)) or
                (
                    (
                        al_bool(al_num_eq(op, 1)) and
                        (al_bool(al_num_eq(nth(1, ins), 5)) and al_bool(al_num_eq(nth(2, ins), 4)))
                    ) or
                    (
                        (
                            al_bool(al_num_eq(op, 12)) and
                            (
                                al_bool(al_num_eq(nth(1, ins), 4)) and
                                (al_bool((nth(2, ins) > 0)) and al_bool(al_num_eq((nth(2, ins) & 7), 0)))
                            )
                        ) or
                        (
                            (
                                al_bool(al_num_eq(op, 14)) and
                                (al_bool(al_num_eq(nth(1, ins), 5)) and al_bool(al_num_eq(nth(2, ins), 4)))
                            ) or
                            (
                                (al_bool(al_num_eq(op, 151)) or al_bool(al_num_eq(op, 98))) and
                                (al_bool(al_num_eq(nth(1, ins), 4)) and al_bool((nth(3, ins) >= 6)))
                            )
                        )
                    )
                )
            )
        )
    )

# Finish the reversed op list of the current collection mode (only an open rbp frame needs closing).
def xa_obj_x64_unw_final(fn, mode, ops, pro, nk):
    if al_eq(mode, sym("fppush")):
        return xa_obj_x64_unw_fp_close(fn, ops, pro, nk)
    else:
        return ops

# Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap).
def xa_obj_x64_unw_emit(fn, start, pos, pro, ops, acc):
    if ((not (fn is None)) and pairp(ops)):
        return cons([fn, start, pos, (nth(1, head(ops)) if (nth(1, head(ops)) < pro) else pro), reverse(ops)], acc)
    else:
        return acc

# Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch).
def xa_obj_x64_unw_zero_offs(ops, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        return xa_obj_x64_unw_zero_offs(tail(ops), cons(cons(head(o), cons(0, tail(tail(o)))), acc))

# Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc).
def xa_obj_x64_unw_push_op(r, rel):
    if al_truthy(xa_obj_x64_win64_nonvol_p(r)):
        return [sym("push-nonvol"), rel, r]
    else:
        return [sym("alloc"), rel, 8]

# Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
# Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
# follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
# rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
# rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
# Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
def xa_obj_x64_collect_unwind(insts, pos, tc_r15_p, fn, start, mode, pro, ops, nk, acc):
    if (insts is None):
        return reverse(xa_obj_x64_unw_emit(fn, start, pos, pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), acc))
    else:
        ins = head(insts)
        op = head(ins)
        if al_num_eq(op, 0):
            lbl = nth(1, ins)
            if al_equal(lbl, "rt_tail_guard_ret"):
                return xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("done"), 0, [[sym("set-fpreg"), 0, 5, 1], [sym("alloc"), 0, 16], [sym("push-nonvol"), 0, 5]], 0, xa_obj_x64_unw_emit(fn, start, pos, pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), acc))
            elif al_equal(lbl, "rt_try_catch"):
                return xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("done"), 0, xa_obj_x64_unw_zero_offs(xa_obj_x64_unw_final(fn, mode, ops, pro, nk), None), 0, xa_obj_x64_unw_emit(fn, start, pos, pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), acc))
            elif (stringp(lbl) and (not al_truthy(xa_obj_dot_lbl_p(lbl)))):
                return xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, lbl, pos, sym("pre"), 0, None, 0, xa_obj_x64_unw_emit(fn, start, pos, pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), acc))
            elif al_eq(mode, sym("pre")):
                return xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, fn, start, mode, pro, ops, nk, acc)
            else:
                return xa_obj_x64_collect_unwind(tail(insts), pos, tc_r15_p, fn, start, sym("done"), pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), 0, acc)
        else:
            npos = al_wrap((pos + xa_inst_size_opts(ins, pos, tc_r15_p)))
            rel = al_wrap((npos - start))
            if (al_eq(mode, sym("done")) or ((not al_eq(mode, sym("pre"))) and (rel > 255))):
                _cut = xa_obj_x64_unw_chk_cutoff(fn, mode, insts)
                return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), pro, xa_obj_x64_unw_final(fn, mode, ops, pro, nk), 0, acc)
            elif al_eq(mode, sym("pre")):
                if (al_num_eq(op, 18) and al_num_eq(nth(1, ins), 5)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, pos, sym("fpwait"), al_wrap((npos - pos)), [[sym("push-nonvol"), al_wrap((npos - pos)), 5]], 0, acc)
                elif (al_num_eq(op, 18) or al_num_eq(op, 20) or (al_num_eq(op, 12) and al_num_eq(nth(1, ins), 4))):
                    return xa_obj_x64_collect_unwind(insts, pos, tc_r15_p, fn, pos, sym("nofp"), 0, ops, nk, acc)
                elif al_truthy(xa_obj_x64_unw_pre_ok_p(ins)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("pre"), pro, ops, nk, acc)
                else:
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), pro, ops, 0, acc)
            elif al_eq(mode, sym("fpwait")):
                if (al_num_eq(op, 1) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), 4)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("fppush"), rel, ops, 0, acc)
                else:
                    return xa_obj_x64_collect_unwind(insts, pos, tc_r15_p, fn, start, sym("nofp"), pro, ops, nk, acc)
            elif al_eq(mode, sym("fppush")):
                if al_num_eq(op, 18):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("fppush"), rel, cons(xa_obj_x64_unw_push_op(nth(1, ins), rel), ops), al_wrap((nk + 1)), acc)
                elif al_num_eq(op, 20):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("fppush"), rel, cons([sym("alloc"), rel, 8], ops), al_wrap((nk + 1)), acc)
                else:
                    lc = xa_obj_x64_leaf_unw_close(fn, ins, ops, pro, rel, nk)
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), head(lc), tail(lc), 0, acc)
            else:
                if al_num_eq(op, 18):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("nofp"), rel, cons(xa_obj_x64_unw_push_op(nth(1, ins), rel), ops), nk, acc)
                elif al_num_eq(op, 20):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("nofp"), rel, cons([sym("alloc"), rel, 8], ops), nk, acc)
                elif al_num_eq(op, 182):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("nofp"), pro, ops, nk, acc)
                elif (al_num_eq(op, 1) and al_num_eq(nth(1, ins), 5) and al_num_eq(nth(2, ins), 4)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), rel, cons([sym("set-fpreg"), rel, 5, 0], ops), 0, acc)
                elif (al_num_eq(op, 12) and
                    al_num_eq(nth(1, ins), 4) and
                    (nth(2, ins) > 0) and
                    al_num_eq((nth(2, ins) & 7), 0)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("nofp"), rel, cons([sym("alloc"), rel, nth(2, ins)], ops), nk, acc)
                elif (al_num_eq(op, 14) and
                    al_num_eq(nth(1, ins), 5) and
                    al_num_eq(nth(2, ins), 4) and
                    (nth(3, ins) >= 0) and
                    (nth(3, ins) <= 240) and
                    al_num_eq((nth(3, ins) & 15), 0)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), rel, cons([sym("set-fpreg"), rel, 5, (nth(3, ins) >> 4)], ops), 0, acc)
                elif ((al_num_eq(op, 151) or al_num_eq(op, 98)) and
                    al_num_eq(nth(1, ins), 4) and
                    (nth(3, ins) >= 6) and
                    (nth(2, ins) >= 0) and
                    al_num_eq((nth(2, ins) & 15), 0)):
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("nofp"), rel, cons([sym("save-xmm128"), rel, nth(3, ins), nth(2, ins)], ops), nk, acc)
                else:
                    return xa_obj_x64_collect_unwind(tail(insts), npos, tc_r15_p, fn, start, sym("done"), pro, ops, 0, acc)

# Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n.
def xa_obj_x64_win64_probes(k, n, acc):
    if (k > n):
        if al_num_eq((n & 4095), 0):
            return acc
        else:
            return cons([182, al_wrap((0 - n))], acc)
    else:
        return xa_obj_x64_win64_probes(al_wrap((k + 4096)), n, cons([182, al_wrap((0 - k))], acc))

# Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
# skip the thread's guard page on a partially committed stack.
def xa_obj_x64_win64_probe_expand(insts, acc):
    if (insts is None):
        return reverse(acc)
    else:
        ins = head(insts)
        if (al_num_eq(head(ins), 12) and al_num_eq(nth(1, ins), 4) and (nth(2, ins) >= 4096)):
            return xa_obj_x64_win64_probe_expand(tail(insts), cons(ins, xa_obj_x64_win64_probes(4096, nth(2, ins), acc)))
        else:
            return xa_obj_x64_win64_probe_expand(tail(insts), cons(ins, acc))

# Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections.
def xa_emit_x64_obj_bundle_opts(code_insts, data_insts, bss_size, global_defs, ext_syms, opts):
    tc_r15_p = al_bool((not (xa_obj_x64_opt_get(opts, sym("tc-r15"), None) is None)))
    win64_p = al_bool((not (xa_obj_x64_opt_get(opts, sym("win64"), None) is None)))
    flat_p = al_bool((not (assoc(sym("target"), opts) is None)))
    if ((not al_truthy(tc_r15_p)) and (not al_truthy(win64_p))):
        return xa_emit_x64_obj_bundle_format(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, flat_p)
    else:
        ncode0 = xa_norm_insts(code_insts)
        ncode = (xa_obj_x64_win64_probe_expand(ncode0, None) if al_truthy(win64_p) else ncode0)
        ndata = xa_norm_insts(data_insts)
        cp1 = xa_obj_x64_pass1_opts(ncode, 0, {}, None, tc_r15_p)
        text_sz = nth(0, cp1)
        text_m = nth(1, cp1)
        text_ord = nth(2, cp1)
        dp1 = xa_obj_x64_pass1_opts(ndata, 0, {}, None, None)
        data_sz = nth(0, dp1)
        data_m = nth(1, dp1)
        data_ord = nth(2, dp1)
        bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None)
        bss_pairs = (
            cons(cons("xa_bss_base", 0), bss_pairs0)
            if (assoc("xa_bss_base", bss_pairs0) is None)
            else bss_pairs0
        )
        bss_r = xa_obj_x64_index_bss(bss_pairs, {}, None)
        rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None)
        bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r))
        bss_syms = xa_append_fast(
            tail(bss_r),
            xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
        )
        ext_m = xa_obj_x64_str_set(ext_syms, {})
        text_syms = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None)
        data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None)
        local_defs = append(text_syms, append(data_syms, bss_syms))
        sym_m = xa_obj_x64_sym_map(local_defs, {})
        gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None)
        cp2 = xa_obj_x64_pass2_code_opts(ncode, 0, text_m, data_m, bss_m, ext_m, None, None, tc_r15_p, win64_p)
        text_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(cp2), flat_p), text_sz, ".text")
        trelocs = tail(cp2)
        dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None)
        data_bytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(head(dp2), flat_p), data_sz, ".data")
        drelocs = tail(dp2)
        lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None)
        lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "")
        td = xa_obj_x64_opt_get(opts, sym("target"), None)
        os_name = ("windows" if al_truthy(win64_p) else (nth(2, td) if pairp(td) else "android"))
        obj_fmt = ("coff64" if al_truthy(win64_p) else "elf64")
        if al_truthy(win64_p):
            unw = xa_obj_x64_collect_unwind(ncode, 0, tc_r15_p, None, 0, sym("pre"), 0, None, 0, None)
            return [
                "x86-64",
                os_name,
                obj_fmt,
                lib_p,
                lib_pfx,
                0,
                0,
                text_bytes,
                data_bytes,
                bss_size,
                trelocs,
                drelocs,
                local_defs,
                gdefs_resolved,
                ext_syms,
                unw
            ]
        else:
            return [
                "x86-64",
                os_name,
                obj_fmt,
                lib_p,
                lib_pfx,
                0,
                0,
                text_bytes,
                data_bytes,
                bss_size,
                trelocs,
                drelocs,
                local_defs,
                gdefs_resolved,
                ext_syms
            ]

