# [Alien pure view (python) | 143 fns, 0 structs | 0 effectful]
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

# One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
# (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
def xa_dwc_op1_tbl():
    return "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000??00000011"

# Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder.
def xa_dwc_op2_tbl():
    return "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111"

# Pack a decoded instruction; 0 is reserved for an undecodable byte sequence.
def xa_dwc_pk(len_2, kind, arg):
    return al_wrap((al_wrap((len_2 + al_wrap((kind << 5)))) + al_wrap((al_wrap((arg + 1099511627776)) << 10))))

# Byte length of a packed instruction record.
def xa_dwc_pk_len(pk):
    return (pk & 31)

# Kind code of a packed instruction record.
def xa_dwc_pk_kind(pk):
    return ((pk >> 5) & 31)

# Signed argument of a packed instruction record.
def xa_dwc_pk_arg(pk):
    return al_wrap(((pk >> 10) - 1099511627776))

# Call argument of an indirect call: a displacement no function can have, so it never names an internal target.
def xa_dwc_no_target():
    return 549755813888

# Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`.
def xa_dwc_simm(s, i, n):
    if al_num_eq(n, 1):
        b = al_at(s, i)
        if (b >= 128):
            return al_wrap((b - 256))
        else:
            return b
    elif al_num_eq(n, 2):
        v = (al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1))) << 8)))
        if (v >= 32768):
            return al_wrap((v - 65536))
        else:
            return v
    elif al_num_eq(n, 4):
        v = ((al_at(s, i) | al_wrap((al_at(s, al_wrap((i + 1))) << 8))) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24))))
        if (v >= 2147483648):
            return al_wrap((v - 4294967296))
        else:
            return v
    else:
        return 0

# Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`.
def xa_dwc_modrm_size(s, j, end):
    if (j >= end):
        return -1
    else:
        m = al_at(s, j)
        md = (m >> 6)
        rm = (m & 7)
        if al_num_eq(md, 3):
            return 1
        else:
            sib_p = al_bool(al_num_eq(rm, 4))
            base = ((al_at(s, al_wrap((j + 1))) & 7) if (al_truthy(sib_p) and (al_wrap((j + 1)) < end)) else -1)
            disp = (1 if al_num_eq(md, 1) else (4 if al_num_eq(md, 2) else (4 if al_num_eq(rm, 5) else (4 if (al_truthy(sib_p) and al_num_eq(base, 5)) else 0))))
            n = al_wrap((1 + al_wrap(((1 if al_truthy(sib_p) else 0) + disp))))
            if (al_wrap((j + n)) > end):
                return -1
            else:
                return n

# Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
# ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
def xa_dwc_imm_size(ik, op, fl, rex, reg):
    if al_num_eq(ik, 0):
        return 0
    elif al_num_eq(ik, 1):
        return 1
    elif al_num_eq(ik, 2):
        if al_num_eq((fl & 1), 0):
            return 4
        else:
            return 2
    elif al_num_eq(ik, 3):
        return 2
    elif al_num_eq(ik, 4):
        if (not al_num_eq((rex & 8), 0)):
            return 8
        elif (not al_num_eq((fl & 1), 0)):
            return 2
        else:
            return 4
    elif al_num_eq(ik, 5):
        if al_num_eq((fl & 2), 0):
            return 8
        else:
            return 4
    elif al_num_eq(ik, 6):
        return 3
    elif (reg >= 2):
        return 0
    elif al_num_eq(op, 246):
        return 1
    elif al_num_eq((fl & 1), 0):
        return 4
    else:
        return 2

# ModRM reg field extended by REX.R.
def xa_dwc_mreg(m, rex):
    return (((m >> 3) & 7) | (0 if al_num_eq((rex & 4), 0) else 8))

# ModRM rm field extended by REX.B.
def xa_dwc_mrm(m, rex):
    return ((m & 7) | (0 if al_num_eq((rex & 1), 0) else 8))

# Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
# AH/CH rather than SPL/BPL and clobbers neither.
def xa_dwc_dest_mask(r, is8, rex):
    if (al_truthy(is8) and al_num_eq(rex, 0)):
        return 0
    elif al_num_eq(r, 4):
        return 1
    elif al_num_eq(r, 5):
        return 2
    else:
        return 0

# Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write.
def xa_dwc_rm_dest_mask(m, rex, is8):
    if al_num_eq((m >> 6), 3):
        return xa_dwc_dest_mask(xa_dwc_mrm(m, rex), is8, rex)
    else:
        return 0

# Packed record for an instruction whose only frame effect is the clobber `mask`.
def xa_dwc_clobber(len_2, mask):
    if al_num_eq(mask, 0):
        return xa_dwc_pk(len_2, 0, 0)
    else:
        return xa_dwc_pk(len_2, al_wrap((12 + mask)), 0)

# Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
# immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
# clobber.
def xa_dwc_cls_grp1(s, k, isz, len_2, op, m, rex):
    reg = ((m >> 3) & 7)
    is8 = (al_bool(al_num_eq(op, 128)) or al_bool(al_num_eq(op, 130)))
    rsp64 = (
        al_bool(al_num_eq((m >> 6), 3)) and
        (al_bool(al_num_eq(xa_dwc_mrm(m, rex), 4)) and al_bool((not al_num_eq((rex & 8), 0))))
    )
    if al_num_eq(reg, 7):
        return xa_dwc_pk(len_2, 0, 0)
    elif (al_truthy(rsp64) and (not al_truthy(is8)) and al_num_eq(reg, 5)):
        return xa_dwc_pk(len_2, 3, xa_dwc_simm(s, k, isz))
    elif (al_truthy(rsp64) and (not al_truthy(is8)) and al_num_eq(reg, 0)):
        return xa_dwc_pk(len_2, 4, xa_dwc_simm(s, k, isz))
    else:
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, is8))

# Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
# rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
def xa_dwc_cls_mov(len_2, m, rex, dst, src):
    if (al_num_eq((m >> 6), 3) and
        (not al_num_eq((rex & 8), 0)) and
        al_num_eq(dst, 5) and
        al_num_eq(src, 4)):
        return xa_dwc_pk(len_2, 5, 0)
    elif (al_num_eq((m >> 6), 3) and
        (not al_num_eq((rex & 8), 0)) and
        al_num_eq(dst, 4) and
        al_num_eq(src, 5)):
        return xa_dwc_pk(len_2, 6, 0)
    else:
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(dst, None, rex))

# Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
# frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
def xa_dwc_cls_store(s, j, len_2, m, rex):
    src = xa_dwc_mreg(m, rex)
    d = al_wrap((0 - xa_dwc_mem_disp(s, j)))
    if ((not al_num_eq((rex & 8), 0)) and
        al_truthy(xa_dwc_mem_rbp_p(s, j, rex)) and
        al_truthy(xa_dwc_cs_reg_p(src)) and
        (d > 0) and
        al_num_eq((d & 7), 0)):
        return xa_dwc_pk(len_2, 23, al_wrap((src + al_wrap((32 * d)))))
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none).
def xa_dwc_mem_disp(s, j):
    m = al_at(s, j)
    md = (m >> 6)
    at = (al_wrap((j + 2)) if al_num_eq((m & 7), 4) else al_wrap((j + 1)))
    if al_num_eq(md, 1):
        return xa_dwc_simm(s, at, 1)
    elif al_num_eq(md, 2):
        return xa_dwc_simm(s, at, 4)
    else:
        return 0

# True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X).
def xa_dwc_mem_rsp_p(s, j, rex):
    m = al_at(s, j)
    return (
        (
            (
                (
                    lambda sib:
                        (al_bool(al_num_eq((sib & 7), 4)) and al_bool(al_num_eq(((sib >> 3) & 7), 4)))
                )(al_at(s, al_wrap((j + 1))))
                if al_num_eq((rex & 3), 0)
                else None
            )
            if al_num_eq((m & 7), 4)
            else None
        )
        if (not al_num_eq((m >> 6), 3))
        else None
    )

# True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B).
def xa_dwc_mem_rbp_p(s, j, rex):
    m = al_at(s, j)
    md = (m >> 6)
    return (
        (al_bool(al_num_eq(md, 1)) or al_bool(al_num_eq(md, 2))) and
        (al_bool(al_num_eq((m & 7), 5)) and al_bool(al_num_eq((rex & 1), 0)))
    )

# Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
# `lea` into rsp or rbp is a clobber.
def xa_dwc_cls_lea(s, j, len_2, m, rex):
    dst = xa_dwc_mreg(m, rex)
    w = al_bool((not al_num_eq((rex & 8), 0)))
    if (al_truthy(w) and al_num_eq(dst, 4) and al_truthy(xa_dwc_mem_rbp_p(s, j, rex))):
        return xa_dwc_pk(len_2, 16, xa_dwc_mem_disp(s, j))
    elif (al_truthy(w) and al_num_eq(dst, 4) and al_truthy(xa_dwc_mem_rsp_p(s, j, rex))):
        d = xa_dwc_mem_disp(s, j)
        if (d < 0):
            return xa_dwc_pk(len_2, 3, al_wrap((0 - d)))
        else:
            return xa_dwc_pk(len_2, 4, d)
    elif (al_truthy(w) and al_num_eq(dst, 5) and al_truthy(xa_dwc_mem_rsp_p(s, j, rex))):
        return xa_dwc_pk(len_2, 17, xa_dwc_mem_disp(s, j))
    else:
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(dst, None, rex))

# Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
# immediate); `cmp` (row 7) writes nothing.
def xa_dwc_cls_alu(len_2, op, m, rex):
    lo = (op & 7)
    if al_num_eq((op >> 3), 7):
        return xa_dwc_pk(len_2, 0, 0)
    elif al_num_eq(lo, 0):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, True))
    elif al_num_eq(lo, 1):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif al_num_eq(lo, 2):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), True, rex))
    elif al_num_eq(lo, 3):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push.
def xa_dwc_cls_ff(len_2, m, rex):
    reg = ((m >> 3) & 7)
    if (reg <= 1):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif (reg <= 3):
        return xa_dwc_pk(len_2, 18, xa_dwc_no_target())
    elif (reg <= 5):
        return xa_dwc_pk(len_2, 11, 0)
    elif al_num_eq(reg, 6):
        return xa_dwc_pk(len_2, 1, 16)
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg).
def xa_dwc_cls_1b_mid(s, j, k, isz, len_2, op, m, rex):
    if ((op >= 80) and (op <= 87)):
        return xa_dwc_pk(len_2, 1, ((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)))
    elif ((op >= 88) and (op <= 95)):
        return xa_dwc_pk(len_2, 2, ((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)))
    elif (al_num_eq(op, 99) or al_num_eq(op, 105) or al_num_eq(op, 107)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    elif (al_num_eq(op, 104) or al_num_eq(op, 106)):
        return xa_dwc_pk(len_2, 1, 16)
    elif ((op >= 112) and (op <= 127)):
        return xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    elif ((op >= 128) and (op <= 131)):
        return xa_dwc_cls_grp1(s, k, isz, len_2, op, m, rex)
    elif (al_num_eq(op, 134) or al_num_eq(op, 135)):
        return xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), al_bool(al_num_eq(op, 134)), rex) | xa_dwc_rm_dest_mask(m, rex, al_bool(al_num_eq(op, 134)))))
    elif al_num_eq(op, 136):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, True))
    elif al_num_eq(op, 137):
        if al_num_eq((m >> 6), 3):
            return xa_dwc_cls_mov(len_2, m, rex, xa_dwc_mrm(m, rex), xa_dwc_mreg(m, rex))
        else:
            return xa_dwc_cls_store(s, j, len_2, m, rex)
    elif al_num_eq(op, 138):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), True, rex))
    elif al_num_eq(op, 139):
        return xa_dwc_cls_mov(len_2, m, rex, xa_dwc_mreg(m, rex), (xa_dwc_mrm(m, rex) if al_num_eq((m >> 6), 3) else -1))
    elif al_num_eq(op, 140):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif al_num_eq(op, 141):
        return xa_dwc_cls_lea(s, j, len_2, m, rex)
    elif al_num_eq(op, 143):
        if al_num_eq((m >> 6), 3):
            return xa_dwc_pk(len_2, 2, xa_dwc_mrm(m, rex))
        else:
            return xa_dwc_pk(len_2, 2, 16)
    elif ((op >= 145) and (op <= 151)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)), None, rex))
    elif al_num_eq(op, 144):
        return xa_dwc_clobber(len_2, (0 if al_num_eq((rex & 1), 0) else xa_dwc_dest_mask(8, None, rex)))
    elif al_num_eq(op, 156):
        return xa_dwc_pk(len_2, 1, 16)
    elif al_num_eq(op, 157):
        return xa_dwc_pk(len_2, 2, 16)
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
# calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
def xa_dwc_cls_1b_hi(s, k, isz, len_2, op, m, rex):
    if ((op >= 176) and (op <= 183)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)), True, rex))
    elif ((op >= 184) and (op <= 191)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)), None, rex))
    elif (al_num_eq(op, 192) or al_num_eq(op, 208) or al_num_eq(op, 210) or al_num_eq(op, 198)):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, True))
    elif (al_num_eq(op, 193) or al_num_eq(op, 209) or al_num_eq(op, 211) or al_num_eq(op, 199)):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif (al_num_eq(op, 194) or al_num_eq(op, 195) or al_num_eq(op, 202) or al_num_eq(op, 203)):
        return xa_dwc_pk(len_2, 8, 0)
    elif al_num_eq(op, 200):
        return xa_dwc_pk(len_2, 15, 0)
    elif al_num_eq(op, 201):
        return xa_dwc_pk(len_2, 7, 0)
    elif (al_num_eq(op, 204) or al_num_eq(op, 244)):
        return xa_dwc_pk(len_2, 12, 0)
    elif ((op >= 224) and (op <= 227)):
        return xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    elif al_num_eq(op, 232):
        return xa_dwc_pk(len_2, 18, xa_dwc_simm(s, k, isz))
    elif (al_num_eq(op, 233) or al_num_eq(op, 235)):
        return xa_dwc_pk(len_2, 9, xa_dwc_simm(s, k, isz))
    elif (al_num_eq(op, 246) or al_num_eq(op, 247)):
        reg = ((m >> 3) & 7)
        if (al_num_eq(reg, 2) or al_num_eq(reg, 3)):
            return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, al_bool(al_num_eq(op, 246))))
        else:
            return xa_dwc_pk(len_2, 0, 0)
    elif al_num_eq(op, 254):
        if (((m >> 3) & 7) <= 1):
            return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, True))
        else:
            return xa_dwc_pk(len_2, 0, 0)
    elif al_num_eq(op, 255):
        return xa_dwc_cls_ff(len_2, m, rex)
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
# immediate.
def xa_dwc_cls_1b(s, j, k, isz, len_2, op, rex):
    m = (0 if (j < 0) else al_at(s, j))
    if (op < 64):
        if (j < 0):
            return xa_dwc_pk(len_2, 0, 0)
        else:
            return xa_dwc_cls_alu(len_2, op, m, rex)
    elif (op < 160):
        return xa_dwc_cls_1b_mid(s, j, k, isz, len_2, op, m, rex)
    else:
        return xa_dwc_cls_1b_hi(s, k, isz, len_2, op, m, rex)

# Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
# write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
def xa_dwc_cls_0f(s, k, isz, len_2, op, m, rex, fl):
    if al_num_eq(op, 11):
        return xa_dwc_pk(len_2, 12, 0)
    elif ((op >= 128) and (op <= 143)):
        return xa_dwc_pk(len_2, 10, xa_dwc_simm(s, k, isz))
    elif (al_num_eq(op, 160) or al_num_eq(op, 168)):
        return xa_dwc_pk(len_2, 1, 16)
    elif (al_num_eq(op, 161) or al_num_eq(op, 169)):
        return xa_dwc_pk(len_2, 2, 16)
    elif ((op >= 200) and (op <= 207)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(((op & 7) | (0 if al_num_eq((rex & 1), 0) else 8)), None, rex))
    elif ((op >= 144) and (op <= 159)):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, True))
    elif (((op >= 64) and (op <= 79)) or
        al_num_eq(op, 175) or
        al_num_eq(op, 182) or
        al_num_eq(op, 183) or
        al_num_eq(op, 190) or
        al_num_eq(op, 191) or
        al_num_eq(op, 184) or
        al_num_eq(op, 188) or
        al_num_eq(op, 189) or
        al_num_eq(op, 80) or
        al_num_eq(op, 197) or
        al_num_eq(op, 215) or
        al_num_eq(op, 44) or
        al_num_eq(op, 45)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    elif (al_num_eq(op, 171) or
        al_num_eq(op, 179) or
        al_num_eq(op, 187) or
        al_num_eq(op, 164) or
        al_num_eq(op, 165) or
        al_num_eq(op, 172) or
        al_num_eq(op, 173) or
        al_num_eq(op, 176) or
        al_num_eq(op, 177)):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, al_bool(al_num_eq(op, 176))))
    elif al_num_eq(op, 186):
        if (((m >> 3) & 7) >= 5):
            return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
        else:
            return xa_dwc_pk(len_2, 0, 0)
    elif (al_num_eq(op, 192) or al_num_eq(op, 193)):
        return xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), al_bool(al_num_eq(op, 192)), rex) | xa_dwc_rm_dest_mask(m, rex, al_bool(al_num_eq(op, 192)))))
    elif al_num_eq(op, 126):
        if al_num_eq((fl & 4), 0):
            return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
        else:
            return xa_dwc_pk(len_2, 0, 0)
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
# extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
def xa_dwc_cls_vex(len_2, mp, op, m, rex, pp, vv):
    if (al_num_eq(mp, 1) and al_num_eq(op, 126) and (not al_num_eq(pp, 2))):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif (al_num_eq(mp, 1) and
        (al_num_eq(op, 80) or al_num_eq(op, 197) or al_num_eq(op, 215) or al_num_eq(op, 147))):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    elif (al_num_eq(mp, 2) and al_num_eq(op, 243)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(vv, None, rex))
    elif (al_num_eq(mp, 2) and al_num_eq(op, 246)):
        return xa_dwc_clobber(len_2, (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex) | xa_dwc_dest_mask(vv, None, rex)))
    elif (al_num_eq(mp, 2) and (al_num_eq(op, 242) or al_num_eq(op, 245) or al_num_eq(op, 247))):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    elif (al_num_eq(mp, 3) and (op >= 20) and (op <= 23)):
        return xa_dwc_clobber(len_2, xa_dwc_rm_dest_mask(m, rex, None))
    elif (al_num_eq(mp, 3) and al_num_eq(op, 240)):
        return xa_dwc_clobber(len_2, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
    else:
        return xa_dwc_pk(len_2, 0, 0)

# Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`).
def xa_dwc_dec_1b(s, st, i, end, fl, rex):
    op = al_at(s, i)
    code = al_wrap((al_at(xa_dwc_op1_tbl(), op) - 48))
    j = al_wrap((i + 1))
    if al_num_eq((code & 1), 0):
        isz = xa_dwc_imm_size((code >> 1), op, fl, rex, 0)
        e = al_wrap((j + isz))
        if (e > end):
            return 0
        else:
            return xa_dwc_cls_1b(s, -1, j, isz, al_wrap((e - st)), op, rex)
    else:
        msz = xa_dwc_modrm_size(s, j, end)
        if (msz < 0):
            return 0
        else:
            k = al_wrap((j + msz))
            isz = xa_dwc_imm_size((code >> 1), op, fl, rex, ((al_at(s, j) >> 3) & 7))
            e = al_wrap((k + isz))
            if (e > end):
                return 0
            else:
                return xa_dwc_cls_1b(s, j, k, isz, al_wrap((e - st)), op, rex)

# Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`.
def xa_dwc_dec_0f3(s, st, i, end, rex, imm):
    msz = xa_dwc_modrm_size(s, al_wrap((i + 1)), end)
    if ((i >= end) or (msz < 0)):
        return 0
    else:
        op = al_at(s, i)
        j = al_wrap((i + 1))
        m = al_at(s, j)
        e = al_wrap((al_wrap((j + msz)) + imm))
        if (e > end):
            return 0
        elif (al_num_eq(imm, 0) and (al_num_eq(op, 240) or al_num_eq(op, 241))):
            return xa_dwc_clobber(al_wrap((e - st)), xa_dwc_dest_mask(xa_dwc_mreg(m, rex), None, rex))
        elif (al_num_eq(imm, 1) and (op >= 20) and (op <= 23)):
            return xa_dwc_clobber(al_wrap((e - st)), xa_dwc_rm_dest_mask(m, rex, None))
        else:
            return xa_dwc_pk(al_wrap((e - st)), 0, 0)

# Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`.
def xa_dwc_dec_0f(s, st, i, end, fl, rex):
    if (i >= end):
        return 0
    else:
        op = al_at(s, i)
        if al_num_eq(op, 56):
            return xa_dwc_dec_0f3(s, st, al_wrap((i + 1)), end, rex, 0)
        elif al_num_eq(op, 58):
            return xa_dwc_dec_0f3(s, st, al_wrap((i + 1)), end, rex, 1)
        else:
            code = al_wrap((al_at(xa_dwc_op2_tbl(), op) - 48))
            j = al_wrap((i + 1))
            if al_num_eq((code & 1), 0):
                isz = xa_dwc_imm_size((code >> 1), op, fl, rex, 0)
                e = al_wrap((j + isz))
                if (e > end):
                    return 0
                else:
                    return xa_dwc_cls_0f(s, j, isz, al_wrap((e - st)), op, 0, rex, fl)
            else:
                msz = xa_dwc_modrm_size(s, j, end)
                if (msz < 0):
                    return 0
                else:
                    k = al_wrap((j + msz))
                    isz = (1 if al_num_eq((code >> 1), 1) else 0)
                    e = al_wrap((k + isz))
                    if (e > end):
                        return 0
                    else:
                        return xa_dwc_cls_0f(s, k, isz, al_wrap((e - st)), op, al_at(s, j), rex, fl)

# True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
# `shufps`).
def xa_dwc_vex_imm_p(mp, op):
    return (
        al_bool(al_num_eq(mp, 3)) or
        (
            al_bool(al_num_eq(mp, 1)) and
            (
                (al_bool((op >= 112)) and al_bool((op <= 115))) or
                (
                    al_bool(al_num_eq(op, 194)) or
                    (al_bool(al_num_eq(op, 196)) or (al_bool(al_num_eq(op, 197)) or al_bool(al_num_eq(op, 198))))
                )
            )
        )
    )

# Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`.
def xa_dwc_dec_vex_body(s, st, i, end, rex, mp, pp, vv):
    if (i >= end):
        return 0
    else:
        op = al_at(s, i)
        j = al_wrap((i + 1))
        if (al_num_eq(mp, 1) and al_num_eq(op, 119)):
            return xa_dwc_pk(al_wrap((j - st)), 0, 0)
        else:
            msz = xa_dwc_modrm_size(s, j, end)
            if (msz < 0):
                return 0
            else:
                e = al_wrap((al_wrap((j + msz)) + (1 if al_truthy(xa_dwc_vex_imm_p(mp, op)) else 0)))
                if (e > end):
                    return 0
                else:
                    return xa_dwc_cls_vex(al_wrap((e - st)), mp, op, al_at(s, j), rex, pp, vv)

# Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`.
def xa_dwc_dec_vex(s, st, i, end, b):
    if (al_num_eq(b, 197) and (al_wrap((i + 1)) < end)):
        p = al_at(s, al_wrap((i + 1)))
        return xa_dwc_dec_vex_body(s, st, al_wrap((i + 2)), end, (64 if (p >= 128) else 68), 1, (p & 3), (((p >> 3) & 15) ^ 15))
    elif (al_num_eq(b, 196) and (al_wrap((i + 2)) < end)):
        p0 = al_at(s, al_wrap((i + 1)))
        p1 = al_at(s, al_wrap((i + 2)))
        rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (8 if (p1 >= 128) else 0)))
        return xa_dwc_dec_vex_body(s, st, al_wrap((i + 3)), end, rex, (p0 & 31), (p1 & 3), (((p1 >> 3) & 15) ^ 15))
    elif (al_num_eq(b, 98) and (al_wrap((i + 3)) < end)):
        p0 = al_at(s, al_wrap((i + 1)))
        p1 = al_at(s, al_wrap((i + 2)))
        rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (8 if (p1 >= 128) else 0)))
        return xa_dwc_dec_vex_body(s, st, al_wrap((i + 4)), end, rex, (p0 & 7), (p1 & 3), (((p1 >> 3) & 15) ^ 15))
    else:
        return 0

# True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size).
def xa_dwc_legacy_pfx_p(b):
    return (
        al_bool(al_num_eq(b, 102)) or
        (
            al_bool(al_num_eq(b, 103)) or
            (
                al_bool(al_num_eq(b, 240)) or
                (
                    al_bool(al_num_eq(b, 242)) or
                    (
                        al_bool(al_num_eq(b, 243)) or
                        (
                            al_bool(al_num_eq(b, 38)) or
                            (
                                al_bool(al_num_eq(b, 46)) or
                                (
                                    al_bool(al_num_eq(b, 54)) or
                                    (al_bool(al_num_eq(b, 62)) or (al_bool(al_num_eq(b, 100)) or al_bool(al_num_eq(b, 101))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
# 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
def xa_dwc_dec_pfx(s, st, i, end, fl, rex):
    if ((i >= end) or (al_wrap((i - st)) > 14)):
        return 0
    else:
        b = al_at(s, i)
        if al_truthy(xa_dwc_legacy_pfx_p(b)):
            return xa_dwc_dec_pfx(s, st, al_wrap((i + 1)), end, (fl | (1 if al_num_eq(b, 102) else (2 if al_num_eq(b, 103) else (4 if al_num_eq(b, 243) else (8 if al_num_eq(b, 242) else 0))))), 0)
        elif ((b >= 64) and (b <= 79)):
            return xa_dwc_dec_pfx(s, st, al_wrap((i + 1)), end, fl, b)
        elif al_num_eq(b, 15):
            return xa_dwc_dec_0f(s, st, al_wrap((i + 1)), end, fl, rex)
        elif (al_num_eq(b, 196) or al_num_eq(b, 197) or al_num_eq(b, 98)):
            if al_num_eq(rex, 0):
                return xa_dwc_dec_vex(s, st, i, end, b)
            else:
                return 0
        else:
            return xa_dwc_dec_1b(s, st, i, end, fl, rex)

# Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
# bytes are not a complete instruction.
def xa_dwc_decode(s, i, end):
    return xa_dwc_dec_pfx(s, i, i, end, 0, 0)

# Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown).
def xa_dwc_st_fld(x):
    if ((x < -1) or (x > 262142)):
        return -1
    else:
        return x

# Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown).
def xa_dwc_st_sv_fld(x):
    if ((x < -1) or (x > 65534)):
        return -1
    else:
        return x

# Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58).
def xa_dwc_st(sp, fp, sv):
    return al_wrap((al_wrap((al_wrap((xa_dwc_st_fld(sp) + 1)) + al_wrap((al_wrap((xa_dwc_st_fld(fp) + 1)) << 18)))) + al_wrap((al_wrap((xa_dwc_st_sv_fld(sv) + 1)) << 36))))

# CFA - rsp of a state, or -1.
def xa_dwc_st_sp(st):
    return al_wrap(((st & 262143) - 1))

# CFA - rbp of a state, or -1 when rbp is not the frame pointer.
def xa_dwc_st_fp(st):
    return al_wrap((((st >> 18) & 262143) - 1))

# Caller-rbp save slot of a state (0 = in rbp, -1 = lost).
def xa_dwc_st_sv(st):
    return al_wrap((((st >> 36) & 65535) - 1))

# True when a state reached its block only through a call's fall-through.
def xa_dwc_st_weak_p(st):
    return al_bool((not al_num_eq((st & 288230376151711744), 0)))

# State without its weak bit (the saved callee-saved bitmask stays).
def xa_dwc_st_strip(st):
    return (st & 288230376151711743)

# 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64).
def xa_dwc_st_csm(st):
    return ((st >> 52) & 63)

# True when any callee-saved register of the function is in its save slot.
def xa_dwc_st_cs_p(st):
    return al_bool((not al_num_eq(xa_dwc_st_csm(st), 0)))

# State `st` with callee-saved bitmask `m` (0..63).
def xa_dwc_st_with_csm(st, m):
    return ((st & 292733975779082239) | al_wrap(((m & 63) << 52)))

# State `st` with all callee-saved registers marked saved (`on`) or cleared.
def xa_dwc_st_with_cs(st, on):
    return xa_dwc_st_with_csm(st, (63 if al_truthy(on) else 0))

# Weak copy of a state.
def xa_dwc_st_weak(st):
    return (st | 288230376151711744)

# Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0.
def xa_dwc_cs_bit(r):
    if al_num_eq(r, 3):
        return 1
    elif ((r >= 12) and (r <= 15)):
        return al_wrap((1 << (al_wrap((r - 11)) & 63)))
    else:
        return 0

# Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp.
def xa_dwc_st_entry():
    return xa_dwc_st(8, -1, 0)

# State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live).
def xa_dwc_st_frame():
    return xa_dwc_st(-1, 16, 16)

# State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
# caller's value saves it in the new slot.
def xa_dwc_st_push(sp, fp, sv, r):
    sp2 = (-1 if (sp < 0) else al_wrap((sp + 8)))
    return xa_dwc_st(sp2, fp, (sp2 if (al_num_eq(r, 5) and al_num_eq(sv, 0) and (sp2 > 0)) else sv))

# State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
# any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
def xa_dwc_st_pop(sp, fp, sv, r):
    sp2 = (-1 if ((sp < 8) or al_num_eq(r, 4)) else al_wrap((sp - 8)))
    if (not al_num_eq(r, 5)):
        return xa_dwc_st(sp2, fp, sv)
    elif ((sp >= 8) and al_num_eq(sv, sp)):
        return xa_dwc_st(sp2, -1, 0)
    else:
        return xa_dwc_st(sp2, -1, (-1 if al_num_eq(sv, 0) else sv))

# Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
# returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
def xa_dwc_step(st0, pk, a64):
    r = xa_dwc_step_strong(xa_dwc_st_strip(st0), pk, a64)
    if al_truthy(xa_dwc_st_weak_p(st0)):
        return xa_dwc_st_weak(r)
    else:
        return r

# AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
# holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
def xa_dwc_st_pair_push(sp, fp, sv, n):
    sp2 = (-1 if (sp < 0) else al_wrap((sp + n)))
    return xa_dwc_st(sp2, fp, (sp2 if (al_num_eq(sv, 0) and (sp2 > 0)) else sv))

# AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
# reload of x29 ends the frame pointer.
def xa_dwc_st_pair_pop(sp, fp, sv, n):
    sp2 = (-1 if (sp < n) else al_wrap((sp - n)))
    if ((sp >= n) and al_num_eq(sv, sp)):
        return xa_dwc_st(sp2, -1, 0)
    else:
        return xa_dwc_st(sp2, -1, (-1 if al_num_eq(sv, 0) else sv))

# AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
# when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
# (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
def xa_dwc_st_pair_pop_nested(sp, fp, sv, n):
    sp2 = (-1 if (sp < n) else al_wrap((sp - n)))
    if ((sp >= n) and al_num_eq(sv, sp)):
        return xa_dwc_st(sp2, -1, 0)
    else:
        return xa_dwc_st(sp2, fp, sv)

# Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
# (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
# and frame teardowns clear all).
def xa_dwc_step_strong(st, pk, a64):
    k = xa_dwc_pk_kind(pk)
    a = xa_dwc_pk_arg(pk)
    r = xa_dwc_step_frame(st, pk, a64)
    cm = xa_dwc_st_csm(st)
    if al_num_eq(k, 26):
        return xa_dwc_st_with_csm(r, (cm | xa_dwc_cs_bit(a)))
    elif (al_num_eq(k, 21) or al_num_eq(k, 25)):
        return xa_dwc_st_with_csm(r, 63)
    elif (al_num_eq(k, 6) or
        al_num_eq(k, 7) or
        al_num_eq(k, 14) or
        al_num_eq(k, 15) or
        al_num_eq(k, 20) or
        (al_num_eq(k, 22) and al_num_eq(xa_dwc_st_sv(r), 0)) or
        (al_num_eq(k, 2) and al_num_eq(a, 5))):
        return xa_dwc_st_with_csm(r, 0)
    elif ((not al_truthy(a64)) and
        (xa_dwc_st_fp(st) < 0) and
        al_num_eq(k, 2) and
        (not al_num_eq(xa_dwc_cs_bit(a), 0))):
        return xa_dwc_st_with_csm(r, (cm & al_wrap((63 - xa_dwc_cs_bit(a)))))
    else:
        return xa_dwc_st_with_csm(r, cm)

# Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
# overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
def xa_dwc_step_frame(st, pk, a64):
    a = xa_dwc_pk_arg(pk)
    sp = xa_dwc_st_sp(st)
    fp = xa_dwc_st_fp(st)
    sv = xa_dwc_st_sv(st)
    lost = (-1 if al_num_eq(sv, 0) else sv)
    __xar_case_k = xa_dwc_pk_kind(pk)
    if al_equal(__xar_case_k, 1):
        return xa_dwc_st_push(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 21):
        if al_truthy(a64):
            return st
        else:
            return xa_dwc_st_push(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 26):
        return xa_dwc_st_push(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 2):
        return xa_dwc_st_pop(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 3):
        return xa_dwc_st((-1 if (sp < 0) else al_wrap((sp + a))), fp, sv)
    elif al_equal(__xar_case_k, 4):
        return xa_dwc_st((-1 if ((sp < 0) or (sp < a)) else al_wrap((sp - a))), fp, sv)
    elif al_equal(__xar_case_k, 5):
        return xa_dwc_st(sp, sp, lost)
    elif al_equal(__xar_case_k, 6):
        return xa_dwc_st(fp, fp, sv)
    elif al_equal(__xar_case_k, 7):
        return xa_dwc_st_pop(fp, fp, sv, 5)
    elif al_equal(__xar_case_k, 13):
        return xa_dwc_st(-1, fp, sv)
    elif al_equal(__xar_case_k, 14):
        return xa_dwc_st(sp, -1, lost)
    elif al_equal(__xar_case_k, 15):
        return xa_dwc_st(-1, -1, lost)
    elif al_equal(__xar_case_k, 16):
        return xa_dwc_st((-1 if (fp < 0) else al_wrap((fp - a))), fp, sv)
    elif al_equal(__xar_case_k, 17):
        return xa_dwc_st(sp, (-1 if (sp < 0) else al_wrap((sp - a))), lost)
    elif al_equal(__xar_case_k, 18):
        if (al_truthy(a64) and al_num_eq(sv, 0)):
            return xa_dwc_st(sp, fp, -1)
        else:
            return st
    elif al_equal(__xar_case_k, 19):
        return xa_dwc_st_pair_push(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 20):
        return xa_dwc_st_pair_pop(sp, fp, sv, a)
    elif al_equal(__xar_case_k, 22):
        return xa_dwc_st_pair_pop_nested(sp, fp, sv, a)
    else:
        return st

# True for an instruction kind after which execution never falls through (return, jump, trap).
def xa_dwc_path_end_p(kind):
    return (
        al_bool(al_num_eq(kind, 8)) or
        (al_bool(al_num_eq(kind, 9)) or (al_bool(al_num_eq(kind, 11)) or al_bool(al_num_eq(kind, 12))))
    )

# Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
# two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
def xa_dwc_meet(a, b):
    sp = xa_dwc_st_sp(a)
    fp = xa_dwc_st_fp(a)
    sv = xa_dwc_st_sv(a)
    return xa_dwc_st_with_csm(xa_dwc_st((sp if al_num_eq(sp, xa_dwc_st_sp(b)) else -1), (fp if al_num_eq(fp, xa_dwc_st_fp(b)) else -1), (sv if al_num_eq(sv, xa_dwc_st_sv(b)) else -1)), (xa_dwc_st_csm(a) & xa_dwc_st_csm(b)))

# Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
# one replaces a weak one, and two states of equal strength meet field-wise.
def xa_dwc_merge(old, new):
    ow = xa_dwc_st_weak_p(old)
    nw = xa_dwc_st_weak_p(new)
    if (old < 0):
        return new
    elif (al_truthy(nw) and (not al_truthy(ow))):
        return old
    elif (al_truthy(ow) and (not al_truthy(nw))):
        return new
    elif al_truthy(ow):
        return xa_dwc_st_weak(xa_dwc_meet(xa_dwc_st_strip(old), xa_dwc_st_strip(new)))
    else:
        return xa_dwc_meet(old, new)

# Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
# relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
# instruction overruns `end`.
def xa_dwc_fn_decode(s, i, end, base, evs, a64):
    if (i >= end):
        return cons(al_bool(al_num_eq(i, end)), evs)
    else:
        pk = (xa_dwa_decode(s, i, end) if al_truthy(a64) else xa_dwc_decode(s, i, end))
        if al_num_eq(pk, 0):
            return cons(None, evs)
        else:
            return xa_dwc_fn_decode(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, (evs if al_num_eq(xa_dwc_pk_kind(pk), 0) else cons(cons(al_wrap((i - base)), pk), evs)), a64)

# True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
# `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
# is caught.
def xa_dwc_fn_check_targets(s, i, end, base, tgts, a64):
    if (tgts is None):
        return True
    elif (head(tgts) < al_wrap((i - base))):
        return None
    elif al_num_eq(head(tgts), al_wrap((i - base))):
        return xa_dwc_fn_check_targets(s, i, end, base, tail(tgts), a64)
    elif (i >= end):
        return None
    else:
        pk = (xa_dwa_decode(s, i, end) if al_truthy(a64) else xa_dwc_decode(s, i, end))
        if al_num_eq(pk, 0):
            return None
        else:
            return xa_dwc_fn_check_targets(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, tgts, a64)

# Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
# `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
# unrelocated reference to another section or symbol in an object file, never a local subroutine.
def xa_dwc_ev_target(ev, fnlen, a64):
    k = xa_dwc_pk_kind(tail(ev))
    a = xa_dwc_pk_arg(tail(ev))
    if ((al_num_eq(k, 9) and (not (al_truthy(a64) and al_num_eq(a, -4)))) or
        al_num_eq(k, 10) or
        (al_num_eq(k, 18) and (not al_num_eq(a, 0)) and (not (al_truthy(a64) and al_num_eq(a, -4))))):
        t2 = al_wrap((al_wrap((head(ev) + xa_dwc_pk_len(tail(ev)))) + a))
        if ((t2 >= 0) and (t2 < fnlen)):
            return t2
        else:
            return -1
    else:
        return -1

# Internal targets of the (forward) events, unsorted.
def xa_dwc_fn_targets(evs, fnlen, acc, a64):
    if (evs is None):
        return acc
    else:
        tg = xa_dwc_ev_target(head(evs), fnlen, a64)
        return xa_dwc_fn_targets(tail(evs), fnlen, (acc if (tg < 0) else cons(tg, acc)), a64)

# Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it.
def xa_dwc_ev_points(evs, fnlen, acc):
    if (evs is None):
        return reverse(acc)
    else:
        ev = head(evs)
        nxt = al_wrap((head(ev) + xa_dwc_pk_len(tail(ev))))
        return xa_dwc_ev_points(tail(evs), fnlen, (cons(nxt, cons(head(ev), acc)) if (nxt < fnlen) else cons(head(ev), acc)))

# Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list.
def xa_dwc_merge_asc(a, b, acc):
    if (a is None):
        return xa_dwc_rev_onto(acc, b)
    elif (b is None):
        return xa_dwc_rev_onto(acc, a)
    elif (head(b) < head(a)):
        return xa_dwc_merge_asc(a, tail(b), cons(head(b), acc))
    else:
        return xa_dwc_merge_asc(tail(a), b, cons(head(a), acc))

# Prepend the reverse of `rev` onto `tail`.
def xa_dwc_rev_onto(rev, tail_2):
    if (rev is None):
        return tail_2
    else:
        return xa_dwc_rev_onto(tail(rev), cons(head(rev), tail_2))

# One pairwise merge pass over a list of ascending runs.
def xa_dwc_merge_pass(runs, acc):
    if (runs is None):
        return reverse(acc)
    elif (tail(runs) is None):
        return reverse(cons(head(runs), acc))
    else:
        return xa_dwc_merge_pass(tail(tail(runs)), cons(xa_dwc_merge_asc(head(runs), head(tail(runs)), None), acc))

# Merge passes until one run remains.
def xa_dwc_merge_runs(runs):
    if (tail(runs) is None):
        return head(runs)
    else:
        return xa_dwc_merge_runs(xa_dwc_merge_pass(runs, None))

# Split an integer list into ascending runs (one element each when out of order), in order.
def xa_dwc_runs(xs, cur, acc):
    if (xs is None):
        return reverse((acc if (cur is None) else cons(reverse(cur), acc)))
    elif ((cur is None) or (head(xs) >= head(cur))):
        return xa_dwc_runs(tail(xs), cons(head(xs), cur), acc)
    else:
        return xa_dwc_runs(tail(xs), [head(xs)], cons(reverse(cur), acc))

# Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout).
def xa_dwc_isort(xs):
    if ((xs is None) or (tail(xs) is None)):
        return xs
    else:
        return xa_dwc_merge_runs(xa_dwc_runs(xs, None, None))

# Drop adjacent duplicates of an ascending integer list.
def xa_dwc_dedup(xs, prev, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(head(xs), prev):
        return xa_dwc_dedup(tail(xs), prev, acc)
    else:
        return xa_dwc_dedup(tail(xs), head(xs), cons(head(xs), acc))

# Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
# or nil); -1 when neither exists.
def xa_dwc_join_in(cur, pd):
    if ((cur < 0) and (pd is None)):
        return -1
    elif (cur < 0):
        return pd
    elif (pd is None):
        return cur
    else:
        return xa_dwc_merge(cur, pd)

# Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
# `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
# this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
# (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
def xa_dwc_record_edge(pending, ev, fnlen, p, out, a64):
    tg = xa_dwc_ev_target(ev, fnlen, a64)
    if (tg < 0):
        return cons(pending, None)
    else:
        st = (
            (xa_dwc_st_entry_a64() if al_truthy(a64) else xa_dwc_st_entry())
            if al_num_eq(xa_dwc_pk_kind(tail(ev)), 18)
            else out
        )
        old = pending.get(tg)
        nw = (st if (old is None) else xa_dwc_merge(old, st))
        if ((not (old is None)) and al_num_eq(old, nw)):
            return cons(pending, None)
        else:
            return cons(map_put(pending, tg, nw), al_bool((tg <= p)))

# Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
# `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
# a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
# every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
# jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
# at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
def xa_dwc_sp_lookahead(evs, all, fnlen, d, fuel):
    return xa_dwc_sp_walk([cons(evs, d)], all, fnlen, fuel, -1)

# Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
# (-1 none yet, -2 two paths disagree).
def xa_dwc_sp_walk(work, all, fnlen, fuel, res):
    if al_num_eq(res, -2):
        return -1
    elif ((work is None) or (fuel <= 0)):
        if (res < 0):
            return -1
        else:
            return res
    elif (head(head(work)) is None):
        return xa_dwc_sp_walk(tail(work), all, fnlen, al_wrap((fuel - 1)), res)
    else:
        es = head(head(work))
        d = tail(head(work))
        rest = tail(work)
        pk = tail(head(es))
        k = xa_dwc_pk_kind(pk)
        a = xa_dwc_pk_arg(pk)
        tg = xa_dwc_ev_target(head(es), fnlen, None)
        f = al_wrap((fuel - 1))
        if (al_num_eq(k, 1) or al_num_eq(k, 21) or al_num_eq(k, 26)):
            return xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d + 8))), rest), all, fnlen, f, res)
        elif al_num_eq(k, 2):
            return xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d - 8))), rest), all, fnlen, f, res)
        elif al_num_eq(k, 3):
            return xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d + a))), rest), all, fnlen, f, res)
        elif al_num_eq(k, 4):
            return xa_dwc_sp_walk(cons(cons(tail(es), al_wrap((d - a))), rest), all, fnlen, f, res)
        elif (al_num_eq(k, 18) or al_num_eq(k, 23) or al_num_eq(k, 25)):
            return xa_dwc_sp_walk(cons(cons(tail(es), d), rest), all, fnlen, f, res)
        elif (al_num_eq(k, 8) or (al_num_eq(k, 9) and (tg < 0))):
            return xa_dwc_sp_walk(rest, all, fnlen, f, xa_dwc_sp_merge(res, (al_wrap((8 - d)) if (al_wrap((8 - d)) >= 8) else -1)))
        elif al_num_eq(k, 9):
            return xa_dwc_sp_walk(cons(cons(xa_dwc_evs_from(all, tg), d), rest), all, fnlen, f, res)
        elif al_num_eq(k, 10):
            return xa_dwc_sp_walk(cons(cons(tail(es), d), (rest if (tg < 0) else cons(cons(xa_dwc_evs_from(all, tg), d), rest))), all, fnlen, f, res)
        else:
            return xa_dwc_sp_walk(rest, all, fnlen, f, res)

# Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`.
def xa_dwc_sp_merge(res, v):
    if (v < 0):
        return res
    elif al_num_eq(res, -1):
        return v
    elif al_num_eq(res, v):
        return res
    else:
        return -2

# The events of `all` from code offset `t2` on (the first event at or after it, and the rest).
def xa_dwc_evs_from(all, t2):
    if (all is None):
        return None
    elif (head(head(all)) >= t2):
        return all
    else:
        return xa_dwc_evs_from(tail(all), t2)

# State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
# depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
# known stack depth (weakness preserved).
def xa_dwc_step_ev(in_, pk, kind, rest, all, fnlen, a64):
    out = xa_dwc_step(in_, pk, a64)
    if (al_truthy(a64) or (not al_num_eq(kind, 13))):
        return out
    else:
        v = xa_dwc_sp_lookahead(rest, all, fnlen, 0, 64)
        if (v < 0):
            return out
        elif al_truthy(xa_dwc_st_weak_p(out)):
            return xa_dwc_st_weak(xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out)))
        else:
            return xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out))

# The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
# frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
# before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
# callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
# that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
def xa_dwc_body_next(in_, body):
    if (xa_dwc_st_fp(in_) < 0):
        return body
    elif (al_truthy(xa_dwc_st_cs_p(body)) and (not al_truthy(xa_dwc_st_cs_p(in_)))):
        return body
    elif (not al_truthy(xa_dwc_st_weak_p(in_))):
        return xa_dwc_st_strip(in_)
    elif (xa_dwc_st_fp(body) < 0):
        return xa_dwc_st_strip(in_)
    else:
        return body

# Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`).
def xa_dwc_prune_csm_loop(cs, sp, cm):
    if ((cs is None) or al_num_eq(cm, 0)):
        return cm
    else:
        e = head(cs)
        b = xa_dwc_cs_bit(head(e))
        return xa_dwc_prune_csm_loop(tail(cs), sp, ((cm & al_wrap((63 - b))) if ((not al_num_eq(b, 0)) and (tail(e) > sp)) else cm))

def xa_dwc_prune_csm(st, cs):
    cm = xa_dwc_st_csm(st)
    if (al_num_eq(cm, 0) or (cs is None)):
        return st
    else:
        return xa_dwc_st_with_csm(st, xa_dwc_prune_csm_loop(cs, xa_dwc_st_sp(st), cm))

# One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
# state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
# indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
# weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
# changed means a backward edge brought new information.
def xa_dwc_sweep(pts, evs, all, pending, fnlen, cur, prev, loc, body, changed, ops, a64, cs):
    if (pts is None):
        return [ops, pending, changed]
    else:
        p = head(pts)
        in0 = xa_dwc_join_in(cur, pending.get(p))
        in_ = (xa_dwc_st_weak(body) if (in0 < 0) else in0)
        rule = xa_dwc_rule(in_)
        moved = al_bool((not al_num_eq(rule, prev)))
        ops2 = (
            xa_dwc_emit_rule(prev, rule, xa_dwc_emit_advance(((al_wrap((p - loc)) >> 2) if al_truthy(a64) else al_wrap((p - loc))), ops), a64, cs)
            if al_truthy(moved)
            else ops
        )
        body2 = xa_dwc_body_next(in_, body)
        if (not (pairp(evs) and al_num_eq(head(head(evs)), p))):
            return xa_dwc_sweep(tail(pts), evs, all, pending, fnlen, in_, rule, (p if al_truthy(moved) else loc), body2, changed, ops2, a64, cs)
        else:
            pk = tail(head(evs))
            kind = xa_dwc_pk_kind(pk)
            out0 = xa_dwc_step_ev(in_, pk, kind, tail(evs), all, fnlen, a64)
            out = (xa_dwc_prune_csm(out0, cs) if ((not al_truthy(a64)) and (xa_dwc_st_fp(out0) < 0)) else out0)
            rec = xa_dwc_record_edge(pending, head(evs), fnlen, p, out, a64)
            cur2 = (-1 if al_truthy(xa_dwc_path_end_p(kind)) else (xa_dwc_st_weak(out) if al_num_eq(kind, 18) else out))
            return xa_dwc_sweep(tail(pts), tail(evs), all, head(rec), fnlen, cur2, rule, (p if al_truthy(moved) else loc), body2, (changed if al_truthy(changed) else tail(rec)), ops2, a64, cs)

# Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
# instructions (a single nop when the rule never changes), or nil when the states do not settle.
def xa_dwc_sweep_fix(pts, evs, pending, fnlen, seed, left, a64, cs):
    r = xa_dwc_sweep(pts, evs, evs, pending, fnlen, seed, xa_dwc_rule_entry(a64), 0, xa_dwc_st_strip(seed), None, None, a64, cs)
    if (not al_truthy(al_at(r, 2))):
        if (al_at(r, 0) is None):
            return [0]
        else:
            return al_at(r, 0)
    elif (left <= 0):
        return None
    else:
        return xa_dwc_sweep_fix(pts, evs, al_at(r, 1), fnlen, seed, al_wrap((left - 1)), a64, cs)

# Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
# its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
def xa_dwc_fn_rows(s, off, fnlen, seed, a64):
    dec = xa_dwc_fn_decode(s, off, al_wrap((off + fnlen)), off, None, a64)
    evs0 = reverse(tail(dec))
    tgts = (
        xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(evs0, fnlen, None, a64)), -1, None)
        if al_truthy(head(dec))
        else None
    )
    evs1 = (
        xa_dwa_mark_call_brackets(evs0, fnlen, tgts, None)
        if (al_truthy(a64) and al_truthy(head(dec)))
        else evs0
    )
    csr = (None if (not al_truthy(head(dec))) else ((xa_dwa_cs_scan(s, off, fnlen, evs1, tgts) if al_num_eq(seed, xa_dwc_st_entry_a64()) else None) if al_truthy(a64) else (xa_dwc_cs_scan_checked(s, off, fnlen, evs1, tgts) if al_num_eq(seed, xa_dwc_st_entry()) else None)))
    evs = (evs1 if (csr is None) else (xa_dwa_cs_mark(evs1, tail(csr), None) if al_truthy(a64) else xa_dwc_cs_mark(evs1, tail(csr), None)))
    if ((not al_truthy(head(dec))) or
        (not al_truthy(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tgts, a64)))):
        return None
    else:
        pts = xa_dwc_dedup(xa_dwc_merge_asc(cons(0, xa_dwc_ev_points(evs, fnlen, None)), tgts, None), -1, None)
        return xa_dwc_sweep_fix(pts, evs, {}, fnlen, seed, 8, a64, (None if (csr is None) else head(csr)))

# True for a register a prologue push may save: rbx (3) or r12-r15.
def xa_dwc_cs_reg_p(r):
    return (al_bool(al_num_eq(r, 3)) or (al_bool((r >= 12)) and al_bool((r <= 15))))

# True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`).
def xa_dwc_evs_has_rbp_p(evs):
    if (evs is None):
        return None
    else:
        pk = tail(head(evs))
        k = xa_dwc_pk_kind(pk)
        if ((al_num_eq(k, 1) and al_num_eq(xa_dwc_pk_arg(pk), 5)) or al_num_eq(k, 5) or al_num_eq(k, 17)):
            return True
        else:
            return xa_dwc_evs_has_rbp_p(tail(evs))

# Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
# `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
def xa_dwc_cs_phase_tag(phase):
    if al_num_eq(phase, 6):
        return sym("rsp")
    elif (phase >= 4):
        return True
    else:
        return None

# Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
# `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
# raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
# never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
# after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
# `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
def xa_dwc_cs_scan_acc(evs, phase, sp, end, acc, tgts):
    if (evs is None):
        if (acc is None):
            return None
        else:
            return cons(xa_dwc_cs_phase_tag(phase), acc)
    else:
        ev = head(evs)
        k = xa_dwc_pk_kind(tail(ev))
        a = xa_dwc_pk_arg(tail(ev))
        adj = al_bool(al_num_eq(head(ev), end))
        nend = al_wrap((head(ev) + xa_dwc_pk_len(tail(ev))))
        if (al_num_eq(phase, 0) and (al_num_eq(k, 10) or al_num_eq(k, 23))):
            return xa_dwc_cs_scan_acc(tail(evs), 0, 8, -1, None, tgts)
        elif (al_num_eq(phase, 0) and al_num_eq(k, 1) and al_num_eq(a, 5)):
            return xa_dwc_cs_scan_acc(tail(evs), 1, 16, nend, None, tgts)
        elif (al_num_eq(phase, 0) and
            al_num_eq(k, 1) and
            al_truthy(xa_dwc_cs_reg_p(a)) and
            (al_num_eq(head(ev), 0) or (not al_truthy(xa_dwc_cs_target_in_p(tgts, head(ev))))) and
            (not al_truthy(xa_dwc_evs_has_rbp_p(tail(evs))))):
            return xa_dwc_cs_scan_acc(tail(evs), 6, 16, nend, [[a, 16, head(ev)]], tgts)
        elif al_num_eq(phase, 0):
            return None
        elif (not al_truthy(adj)):
            if (acc is None):
                return None
            else:
                return cons(xa_dwc_cs_phase_tag(phase), acc)
        elif al_truthy(xa_dwc_cs_target_in_p(tgts, head(ev))):
            if ((phase >= 4) and (phase <= 5)):
                if (acc is None):
                    return None
                else:
                    return cons(True, acc)
            elif al_truthy(xa_dwc_cs_consumes_p(phase, k, a, sp, acc)):
                return None
            else:
                if (acc is None):
                    return None
                else:
                    return cons(xa_dwc_cs_phase_tag(phase), acc)
        elif (al_num_eq(phase, 1) and al_num_eq(k, 5)):
            return xa_dwc_cs_scan_acc(tail(evs), 2, sp, nend, None, tgts)
        elif (al_num_eq(phase, 2) and al_num_eq(k, 1) and al_num_eq(a, 16)):
            return xa_dwc_cs_scan_acc(tail(evs), 3, al_wrap((sp + 8)), nend, None, tgts)
        elif ((phase >= 2) and (phase <= 3) and al_num_eq(k, 1) and al_truthy(xa_dwc_cs_reg_p(a))):
            return xa_dwc_cs_scan_acc(tail(evs), 3, al_wrap((sp + 8)), nend, cons([a, al_wrap((sp + 8)), head(ev)], acc), tgts)
        elif ((phase >= 2) and (phase <= 3) and al_num_eq(k, 3) and (acc is None)):
            return xa_dwc_cs_scan_acc(tail(evs), (5 if al_num_eq(phase, 3) else 4), al_wrap((sp + a)), nend, None, tgts)
        elif ((phase >= 4) and
            (phase <= 5) and
            al_num_eq(k, 23) and
            al_truthy((
                lambda slot, r:
                    (
                        al_bool((slot >= (32 if al_num_eq(phase, 5) else 24))) and
                        (
                            al_bool((slot <= sp)) and
                            (
                                al_bool((not al_truthy(xa_dwc_cs_has_reg_p(acc, r)))) and
                                al_bool((not al_truthy(xa_dwc_cs_has_slot_p(acc, slot))))
                            )
                        )
                    )
            )(al_wrap((16 + (a >> 5))), (a & 31)))):
            return xa_dwc_cs_scan_acc(tail(evs), phase, sp, nend, cons([(a & 31), al_wrap((16 + (a >> 5))), head(ev)], acc), tgts)
        elif (al_num_eq(phase, 6) and
            al_num_eq(k, 1) and
            al_truthy(xa_dwc_cs_reg_p(a)) and
            (not al_truthy(xa_dwc_cs_has_reg_p(acc, a)))):
            return xa_dwc_cs_scan_acc(tail(evs), 6, al_wrap((sp + 8)), nend, cons([a, al_wrap((sp + 8)), head(ev)], acc), tgts)
        else:
            if (acc is None):
                return None
            else:
                return cons(xa_dwc_cs_phase_tag(phase), acc)

# Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil.
def xa_dwc_cs_scan(evs, phase, sp, end, acc, tgts):
    r = xa_dwc_cs_scan_acc(evs, phase, sp, end, acc, tgts)
    if (r is None):
        return None
    elif al_eq(head(r), sym("rsp")):
        return xa_dwc_cs_result_rsp(tail(r))
    else:
        return xa_dwc_cs_result(tail(r))

# Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
# whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
def xa_dwc_cs_scan_checked(s, off, fnlen, evs, tgts):
    r = xa_dwc_cs_scan_acc(evs, 0, 0, -1, None, tgts)
    if (r is None):
        return None
    elif al_eq(head(r), sym("rsp")):
        return xa_dwc_cs_result_rsp(tail(r))
    elif (not al_truthy(head(r))):
        return xa_dwc_cs_result(tail(r))
    else:
        acc = tail(r)
        last_off = al_at(head(acc), 2)
        pk = xa_dwc_decode(s, al_wrap((off + last_off)), al_wrap((off + fnlen)))
        start = al_wrap((al_wrap((off + last_off)) + xa_dwc_pk_len(pk)))
        saves = xa_dwc_cs_saves(acc, None)
        bad = xa_dwc_cs_raw_clobbers(s, start, al_wrap((off + fnlen)), saves, 0, None)
        if al_eq(bad, sym("all")):
            return None
        else:
            return xa_dwc_cs_result(xa_dwc_cs_keep_clean(reverse(acc), bad, None))

# True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair.
def xa_dwc_cs_match_save_p(saves, r, slot):
    if (saves is None):
        return None
    elif (al_num_eq(head(head(saves)), r) and al_num_eq(tail(head(saves)), slot)):
        return True
    else:
        return xa_dwc_cs_match_save_p(tail(saves), r, slot)

# True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`).
def xa_dwc_cs_slot_hit_p(slot, disp, w):
    lo = al_wrap((16 - slot))
    return (al_bool((disp < al_wrap((lo + 8)))) and al_bool((al_wrap((disp + w)) > lo)))

# True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`.
def xa_dwc_cs_slot_clob_p(slot, bad):
    if (bad is None):
        return None
    elif al_truthy(xa_dwc_cs_slot_hit_p(slot, head(head(bad)), tail(head(bad)))):
        return True
    else:
        return xa_dwc_cs_slot_clob_p(slot, tail(bad))

# Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
# reversed (matching `xa-dwc-cs-result`).
def xa_dwc_cs_keep_clean(fwd, bad, acc):
    if (fwd is None):
        return acc
    elif al_truthy(xa_dwc_cs_slot_clob_p(al_at(head(fwd), 1), bad)):
        return acc
    else:
        return xa_dwc_cs_keep_clean(tail(fwd), bad, cons(head(fwd), acc))

# True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B).
def xa_dwc_mem_rbp_sib_p(s, j, rex, end):
    m = al_at(s, j)
    md = (m >> 6)
    return (
        (al_bool(al_num_eq(md, 1)) or al_bool(al_num_eq(md, 2))) and
        (
            al_bool(al_num_eq((m & 7), 4)) and
            (
                al_bool(al_num_eq((rex & 1), 0)) and
                (al_bool((al_wrap((j + 1)) < end)) and al_bool(al_num_eq((al_at(s, al_wrap((j + 1))) & 7), 5)))
            )
        )
    )

# Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
# indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
def xa_dwc_rbp_wr_modrm(s, j, rex, end, w):
    if ((w <= 0) or (j >= end) or al_num_eq((al_at(s, j) >> 6), 3)):
        return None
    elif al_truthy(xa_dwc_mem_rbp_p(s, j, rex)):
        return cons(xa_dwc_mem_disp(s, j), w)
    elif al_truthy(xa_dwc_mem_rbp_sib_p(s, j, rex, end)):
        return sym("all")
    else:
        return None

# Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0.
def xa_dwc_wr_w_1b(op, reg):
    if ((op < 56) and ((op & 7) <= 1)):
        return 8
    elif ((op >= 128) and (op <= 131) and (not al_num_eq(reg, 7))):
        return 8
    elif (al_num_eq(op, 134) or
        al_num_eq(op, 135) or
        al_num_eq(op, 136) or
        al_num_eq(op, 137) or
        al_num_eq(op, 140) or
        al_num_eq(op, 141) or
        al_num_eq(op, 143) or
        al_num_eq(op, 192) or
        al_num_eq(op, 193) or
        al_num_eq(op, 198) or
        al_num_eq(op, 199) or
        ((op >= 208) and (op <= 211))):
        return 8
    elif ((al_num_eq(op, 246) or al_num_eq(op, 247)) and (al_num_eq(reg, 2) or al_num_eq(reg, 3))):
        return 8
    elif ((al_num_eq(op, 254) or al_num_eq(op, 255)) and (reg <= 1)):
        return 8
    else:
        return 0

# Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0.
def xa_dwc_wr_w_0f(op, reg, fl):
    if (al_num_eq(op, 17) or
        al_num_eq(op, 19) or
        al_num_eq(op, 23) or
        al_num_eq(op, 41) or
        al_num_eq(op, 43) or
        al_num_eq(op, 127) or
        al_num_eq(op, 214) or
        al_num_eq(op, 231) or
        (al_num_eq(op, 126) and al_num_eq((fl & 4), 0))):
        return 16
    elif (((op >= 144) and (op <= 159)) or
        al_num_eq(op, 164) or
        al_num_eq(op, 165) or
        al_num_eq(op, 171) or
        al_num_eq(op, 172) or
        al_num_eq(op, 173) or
        al_num_eq(op, 176) or
        al_num_eq(op, 177) or
        al_num_eq(op, 179) or
        al_num_eq(op, 187) or
        al_num_eq(op, 192) or
        al_num_eq(op, 193) or
        (al_num_eq(op, 186) and (reg >= 5))):
        return 8
    else:
        return 0

# Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0.
def xa_dwc_wr_w_vex(mp, op, pp):
    if (al_num_eq(mp, 1) and
        (al_num_eq(op, 17) or
            al_num_eq(op, 19) or
            al_num_eq(op, 23) or
            al_num_eq(op, 41) or
            al_num_eq(op, 43) or
            al_num_eq(op, 127) or
            al_num_eq(op, 214) or
            al_num_eq(op, 231) or
            (al_num_eq(op, 126) and (not al_num_eq(pp, 2))))):
        return 32
    elif (al_num_eq(mp, 3) and
        (((op >= 20) and (op <= 23)) or al_num_eq(op, 25) or al_num_eq(op, 29) or al_num_eq(op, 57))):
        return 16
    else:
        return 0

# `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
# or nil when it does not write or take the address of an `rbp`-relative stack slot.
def xa_dwc_rbp_wr_pfx(s, st, i, end, fl, rex):
    if ((i >= end) or (al_wrap((i - st)) > 14)):
        return None
    else:
        b = al_at(s, i)
        if al_truthy(xa_dwc_legacy_pfx_p(b)):
            return xa_dwc_rbp_wr_pfx(s, st, al_wrap((i + 1)), end, (fl | (1 if al_num_eq(b, 102) else (2 if al_num_eq(b, 103) else (4 if al_num_eq(b, 243) else (8 if al_num_eq(b, 242) else 0))))), 0)
        elif ((b >= 64) and (b <= 79)):
            return xa_dwc_rbp_wr_pfx(s, st, al_wrap((i + 1)), end, fl, b)
        elif al_num_eq(b, 15):
            return xa_dwc_rbp_wr_0f(s, al_wrap((i + 1)), end, fl, rex)
        elif (al_num_eq(rex, 0) and (al_num_eq(b, 196) or al_num_eq(b, 197) or al_num_eq(b, 98))):
            return xa_dwc_rbp_wr_vex(s, i, end, b)
        else:
            code = al_wrap((al_at(xa_dwc_op1_tbl(), b) - 48))
            j = al_wrap((i + 1))
            if (al_num_eq((code & 1), 0) or (j >= end)):
                return None
            else:
                return xa_dwc_rbp_wr_modrm(s, j, rex, end, xa_dwc_wr_w_1b(b, ((al_at(s, j) >> 3) & 7)))

# `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`.
def xa_dwc_rbp_wr_0f(s, i, end, fl, rex):
    if (i >= end):
        return None
    else:
        op = al_at(s, i)
        if (al_num_eq(op, 56) or al_num_eq(op, 58)):
            if (al_wrap((i + 2)) >= end):
                return None
            else:
                op3 = al_at(s, al_wrap((i + 1)))
                j = al_wrap((i + 2))
                return xa_dwc_rbp_wr_modrm(s, j, rex, end, (
                    8
                    if ((al_num_eq(op, 56) and al_num_eq(op3, 241)) or
                        (al_num_eq(op, 58) and (op3 >= 20) and (op3 <= 23)))
                    else 0
                ))
        else:
            code = al_wrap((al_at(xa_dwc_op2_tbl(), op) - 48))
            j = al_wrap((i + 1))
            if (al_num_eq((code & 1), 0) or (j >= end)):
                return None
            else:
                return xa_dwc_rbp_wr_modrm(s, j, rex, end, xa_dwc_wr_w_0f(op, ((al_at(s, j) >> 3) & 7), fl))

# `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`.
def xa_dwc_rbp_wr_vex(s, i, end, b):
    if (al_num_eq(b, 197) and (al_wrap((i + 3)) < end)):
        p = al_at(s, al_wrap((i + 1)))
        return xa_dwc_rbp_wr_modrm(s, al_wrap((i + 3)), (64 if (p >= 128) else 68), end, xa_dwc_wr_w_vex(1, al_at(s, al_wrap((i + 2))), (p & 3)))
    elif (al_num_eq(b, 196) and (al_wrap((i + 4)) < end)):
        p0 = al_at(s, al_wrap((i + 1)))
        p1 = al_at(s, al_wrap((i + 2)))
        rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (8 if (p1 >= 128) else 0)))
        return xa_dwc_rbp_wr_modrm(s, al_wrap((i + 4)), rex, end, xa_dwc_wr_w_vex((p0 & 31), al_at(s, al_wrap((i + 3))), (p1 & 3)))
    elif (al_num_eq(b, 98) and (al_wrap((i + 5)) < end)):
        p0 = al_at(s, al_wrap((i + 1)))
        p1 = al_at(s, al_wrap((i + 2)))
        rex = (64 | ((((p0 >> 5) & 7) ^ 7) | (8 if (p1 >= 128) else 0)))
        return xa_dwc_rbp_wr_modrm(s, al_wrap((i + 5)), rex, end, xa_dwc_wr_w_vex((p0 & 7), al_at(s, al_wrap((i + 4))), (p1 & 3)))
    else:
        return None

# Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
# (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
def xa_dwc_cs_raw_clobbers(s, i, end, saves, dup, acc):
    if (i >= end):
        return acc
    else:
        pk = xa_dwc_decode(s, i, end)
        if al_num_eq(pk, 0):
            return sym("all")
        else:
            len_2 = xa_dwc_pk_len(pk)
            k = xa_dwc_pk_kind(pk)
            a = xa_dwc_pk_arg(pk)
            ni = al_wrap((i + len_2))
            dup_save = (
                (
                    xa_dwc_cs_match_save_p(saves, (a & 31), al_wrap((16 + (a >> 5))))
                    if al_num_eq(k, 23)
                    else None
                )
                if al_num_eq(dup, 4)
                else None
            )
            ndup = (4 if al_truthy(dup_save) else (1 if (al_num_eq(k, 1) and al_num_eq(a, 5)) else (2 if (al_num_eq(dup, 1) and al_num_eq(k, 5)) else (3 if (al_num_eq(dup, 2) and al_num_eq(k, 1) and al_num_eq(a, 16)) else (4 if ((al_num_eq(dup, 2) or al_num_eq(dup, 3)) and al_num_eq(k, 3)) else 0)))))
            if al_truthy(dup_save):
                return xa_dwc_cs_raw_clobbers(s, ni, end, saves, 4, acc)
            else:
                wr = xa_dwc_rbp_wr_pfx(s, i, i, end, 0, 0)
                if al_eq(wr, sym("all")):
                    return sym("all")
                elif (wr is None):
                    return xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, acc)
                else:
                    return xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, cons(wr, acc))

# True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
# target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
def xa_dwc_cs_consumes_p(phase, k, a, sp, acc):
    return (
        True
        if (al_num_eq(phase, 1) and al_num_eq(k, 5))
        else (
            True
            if (al_num_eq(phase, 2) and al_num_eq(k, 1) and al_num_eq(a, 16))
            else al_or(
                (
                    (
                        al_or(
                            (xa_dwc_cs_reg_p(a) if al_num_eq(k, 1) else None),
                            lambda: (al_bool(al_num_eq(k, 3)) and al_bool((acc is None)))
                        )
                        if (phase <= 3)
                        else None
                    )
                    if (phase >= 2)
                    else None
                ),
                lambda: (
                    (
                        (
                            al_bool((not al_truthy(xa_dwc_cs_has_reg_p(acc, a))))
                            if al_truthy(xa_dwc_cs_reg_p(a))
                            else None
                        )
                        if al_num_eq(k, 1)
                        else None
                    )
                    if al_num_eq(phase, 6)
                    else None
                )
            )
        )
    )

# True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save).
def xa_dwc_cs_has_reg_p(acc, r):
    if (acc is None):
        return None
    elif al_num_eq(al_at(head(acc), 0), r):
        return True
    else:
        return xa_dwc_cs_has_reg_p(tail(acc), r)

# True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue).
def xa_dwc_cs_has_slot_p(acc, slot):
    if (acc is None):
        return None
    elif al_num_eq(al_at(head(acc), 1), slot):
        return True
    else:
        return xa_dwc_cs_has_slot_p(tail(acc), slot)

# True when an internal branch target equals offset `p`.
def xa_dwc_cs_target_in_p(tgts, p):
    if (tgts is None):
        return None
    elif al_num_eq(head(tgts), p):
        return True
    else:
        return xa_dwc_cs_target_in_p(tail(tgts), p)

# `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none.
def xa_dwc_cs_result(acc):
    if (acc is None):
        return None
    else:
        return cons(xa_dwc_cs_saves(acc, None), al_at(head(acc), 2))

# `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules).
def xa_dwc_cs_result_rsp(acc):
    if (acc is None):
        return None
    else:
        return cons(xa_dwc_cs_saves(acc, None), xa_dwc_cs_offs(acc, None))

# Ascending offset list of the reversed `#(reg slot offset)` pushes.
def xa_dwc_cs_offs(acc, out):
    if (acc is None):
        return out
    else:
        return xa_dwc_cs_offs(tail(acc), cons(al_at(head(acc), 2), out))

# `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15).
def xa_dwc_cs_saves(acc, out):
    if (acc is None):
        return out
    else:
        return xa_dwc_cs_saves(tail(acc), cons(cons(al_at(head(acc), 0), al_at(head(acc), 1)), out))

# Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push).
def xa_dwc_cs_mark_rsp(evs, ps, acc):
    if ((evs is None) or (ps is None)):
        return xa_dwc_rev_onto(acc, evs)
    elif al_num_eq(head(head(evs)), head(ps)):
        pk = tail(head(evs))
        return xa_dwc_cs_mark_rsp(tail(evs), tail(ps), cons(cons(head(ps), xa_dwc_pk(xa_dwc_pk_len(pk), 26, xa_dwc_pk_arg(pk))), acc))
    else:
        return xa_dwc_cs_mark_rsp(tail(evs), ps, cons(head(evs), acc))

# Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26.
def xa_dwc_cs_mark(evs, p, acc):
    if pairp(p):
        return xa_dwc_cs_mark_rsp(evs, p, acc)
    elif (evs is None):
        return reverse(acc)
    elif al_num_eq(head(head(evs)), p):
        pk = tail(head(evs))
        k2 = (25 if al_num_eq(xa_dwc_pk_kind(pk), 23) else 21)
        return xa_dwc_rev_onto(cons(cons(p, xa_dwc_pk(xa_dwc_pk_len(pk), k2, xa_dwc_pk_arg(pk))), acc), tail(evs))
    else:
        return xa_dwc_cs_mark(tail(evs), p, cons(head(evs), acc))

# Push the ULEB128 encoding of a non-negative integer onto a reversed byte list.
def xa_dwc_uleb(v, acc):
    lo = (v & 127)
    hi = (v >> 7)
    if al_num_eq(hi, 0):
        return cons(lo, acc)
    else:
        return xa_dwc_uleb(hi, cons((lo | 128), acc))

# Push a little-endian unsigned integer of `n` bytes onto a reversed byte list.
def xa_dwc_uint(v, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_dwc_uint((v >> 8), al_wrap((n - 1)), cons((v & 255), acc))

# Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
# where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
# the 6-bit saved callee-saved register mask.
def xa_dwc_rule(st0):
    st = xa_dwc_st_strip(st0)
    sp = xa_dwc_st_sp(st)
    fp = xa_dwc_st_fp(st)
    sv = xa_dwc_st_sv(st)
    svr = (-1 if ((sv > 0) and (not al_num_eq((sv & 7), 0))) else sv)
    csm = al_wrap((xa_dwc_st_csm(st) << 44))
    if (fp >= 0):
        return al_wrap((al_wrap((al_wrap((6 + al_wrap((fp << 3)))) + al_wrap((al_wrap((svr + 1)) << 24)))) + csm))
    elif (sp >= 0):
        return al_wrap((al_wrap((al_wrap((7 + al_wrap((sp << 3)))) + al_wrap((al_wrap((svr + 1)) << 24)))) + csm))
    else:
        return 0

# 6-bit callee-saved register bitmask of rule `r`.
def xa_dwc_rule_csm(r):
    return ((r >> 44) & 63)

# True when rule `r` has any callee-saved register in its save slot.
def xa_dwc_rule_cs_p(r):
    return al_bool((not al_num_eq(xa_dwc_rule_csm(r), 0)))

# Frame-pointer rule field of rule `r` (save slot + 1).
def xa_dwc_rule_sv(r):
    return ((r >> 24) & 524287)

# Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored.
def xa_dwc_emit_cs(cs, on, acc):
    if (cs is None):
        return acc
    else:
        return xa_dwc_emit_cs(tail(cs), on, (
            xa_dwc_uleb(al_wrap((tail(head(cs)) // 8)), cons((128 | head(head(cs))), acc))
            if al_truthy(on)
            else cons((192 | head(head(cs))), acc)
        ))

# Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`.
def xa_dwc_emit_cs_diff_x64(cs, pm, cm, acc):
    if (cs is None):
        return acc
    else:
        e = head(cs)
        r = head(e)
        b = xa_dwc_cs_bit(r)
        on0 = al_bool((not al_num_eq((pm & b), 0)))
        on1 = al_bool((not al_num_eq((cm & b), 0)))
        return xa_dwc_emit_cs_diff_x64(tail(cs), pm, cm, (acc if al_eq(on0, on1) else (xa_dwc_uleb(al_wrap((tail(e) // 8)), cons((128 | r), acc)) if al_truthy(on1) else cons((192 | r), acc))))

def xa_dwc_emit_cs_diff(cs, pm, cm, a64, acc):
    if ((cs is None) or al_num_eq(pm, cm)):
        return acc
    elif al_truthy(a64):
        on0 = al_bool((not al_num_eq(pm, 0)))
        on1 = al_bool((not al_num_eq(cm, 0)))
        if al_eq(on0, on1):
            return acc
        else:
            return xa_dwc_emit_cs(cs, on1, acc)
    else:
        return xa_dwc_emit_cs_diff_x64(cs, pm, cm, acc)

# Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged.
def xa_dwc_rule_entry(a64):
    return xa_dwc_rule((xa_dwc_st_entry_a64() if al_truthy(a64) else xa_dwc_st_entry()))

# AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29.
def xa_dwc_st_entry_a64():
    return xa_dwc_st(0, -1, 0)

# Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined).
def xa_dwc_emit_a64_reg(r, slot, acc):
    if (slot > 0):
        return xa_dwc_uleb(al_wrap((slot // 8)), cons((128 | r), acc))
    elif al_num_eq(slot, 0):
        return cons((192 | r), acc)
    else:
        return cons(r, cons(7, acc))

# Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it.
def xa_dwc_emit_a64_pair(svr, acc):
    return xa_dwc_emit_a64_reg(30, (al_wrap((svr - 8)) if (svr > 0) else svr), xa_dwc_emit_a64_reg(29, svr, acc))

# Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined).
def xa_dwc_emit_rbp(svr, acc):
    if (svr > 0):
        return xa_dwc_uleb(al_wrap((svr // 8)), cons(134, acc))
    elif al_num_eq(svr, 0):
        return cons(198, acc)
    else:
        return cons(6, cons(7, acc))

# Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
# x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
# function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
# `prev` of 0 always means that none are described.
def xa_dwc_emit_rule(prev, cur, acc, a64, cs):
    if al_num_eq(cur, 0):
        if al_num_eq(prev, 0):
            return acc
        elif al_truthy(xa_dwc_rule_cs_p(prev)):
            return xa_dwc_emit_cs_diff(cs, xa_dwc_rule_csm(prev), 0, a64, cons((30 if al_truthy(a64) else 16), cons(7, acc)))
        else:
            return cons((30 if al_truthy(a64) else 16), cons(7, acc))
    else:
        a1 = (cons(1, cons(144, acc)) if (al_num_eq(prev, 0) and (not al_truthy(a64))) else acc)
        cfa_same = (al_bool((not al_num_eq(prev, 0))) and al_bool(al_num_eq((prev & 16777215), (cur & 16777215))))
        reg = ((29 if al_num_eq((cur & 7), 6) else 31) if al_truthy(a64) else (cur & 7))
        a2 = (
            a1
            if al_truthy(cfa_same)
            else xa_dwc_uleb(((cur >> 3) & 2097151), xa_dwc_uleb(reg, cons(12, a1)))
        )
        svr = al_wrap((xa_dwc_rule_sv(cur) - 1))
        a3 = (a2 if ((not al_num_eq(prev, 0)) and al_num_eq(xa_dwc_rule_sv(prev), xa_dwc_rule_sv(cur))) else (xa_dwc_emit_a64_pair(svr, a2) if al_truthy(a64) else xa_dwc_emit_rbp(svr, a2)))
        pm = (0 if al_num_eq(prev, 0) else xa_dwc_rule_csm(prev))
        return xa_dwc_emit_cs_diff(cs, pm, xa_dwc_rule_csm(cur), a64, a3)

# Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
# instructions on AArch64).
def xa_dwc_emit_advance(d, acc):
    if (d <= 0):
        return acc
    elif (d < 64):
        return cons((64 | d), acc)
    elif (d < 256):
        return cons(d, cons(2, acc))
    elif (d < 65536):
        return xa_dwc_uint(d, 2, cons(3, acc))
    else:
        return xa_dwc_uint(d, 4, cons(4, acc))

# Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
# Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
# there is no return address, so unwinding stops here).
def xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64):
    if al_num_eq(seed_kind, 2):
        return [(30 if al_truthy(a64) else 16), 7]
    elif al_num_eq(seed_kind, 1):
        return xa_dwc_fn_rows(s, off, fnlen, xa_dwc_st_frame(), a64)
    else:
        return xa_dwc_fn_rows(s, off, fnlen, (xa_dwc_st_entry_a64() if al_truthy(a64) else xa_dwc_st_entry()), a64)

# Byte string of a reversed byte list (head = last byte).
def xa_dwc_bytes(rev):
    if (rev is None):
        return ""
    else:
        return bytes_concat(xa_dwc_bytes_loop(rev, None))

# Turn a reversed list of byte values into the forward list of their one-byte strings.
def xa_dwc_bytes_loop(rev, acc):
    if (rev is None):
        return acc
    else:
        return xa_dwc_bytes_loop(tail(rev), cons(bytes_byte(head(rev)), acc))

# Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8.
def xa_dwc_pad8(n, acc):
    if al_num_eq((n & 7), 0):
        return acc
    else:
        return xa_dwc_pad8(al_wrap((n + 1)), cons(0, acc))

# The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
# initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
# 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
def xa_dwc_cie(a64):
    body = reverse(
        (
            [255, 255, 255, 255, 1, 0, 4, 120, 30, 12, 31, 0, 8, 30]
            if al_truthy(a64)
            else [255, 255, 255, 255, 1, 0, 1, 120, 16, 12, 7, 8, 144, 1]
        )
    )
    n = al_wrap((4 + al_len(body)))
    padded = xa_dwc_pad8(n, body)
    total = al_wrap((n + al_wrap((al_len(padded) - al_len(body)))))
    return xa_dwc_bytes(append(padded, xa_dwc_uint(al_wrap((total - 4)), 4, None)))

# One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`.
def xa_dwc_fde(addr, flen, ops):
    n = al_wrap((24 + al_len(ops)))
    pad = (al_wrap((8 - (n & 7))) & 7)
    hdr = xa_dwc_uint(flen, 8, xa_dwc_uint(addr, 8, xa_dwc_uint(0, 4, xa_dwc_uint(al_wrap((al_wrap((n + pad)) - 4)), 4, None))))
    return xa_dwc_bytes(xa_dwc_pad8(n, append(ops, hdr)))

# Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
# `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
# field, measured from the start of the FDE list (the CIE precedes it).
def xa_dwc_frames_loop(s, base, funcs, pos, acc, rel, nf, nbad, a64):
    if (funcs is None):
        return [("" if (acc is None) else bytes_concat(reverse(acc))), nf, nbad, reverse(rel)]
    else:
        f = head(funcs)
        off = nth(0, f)
        flen = nth(1, f)
        ops = (None if (flen <= 0) else xa_dwc_fn_ops(s, off, flen, nth(2, f), a64))
        if (ops is None):
            return xa_dwc_frames_loop(s, base, tail(funcs), pos, acc, rel, nf, (nbad if (flen <= 0) else al_wrap((nbad + 1))), a64)
        else:
            fde = xa_dwc_fde(al_wrap((base + off)), flen, ops)
            return xa_dwc_frames_loop(s, base, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons(cons(al_wrap((pos + 8)), off), rel), al_wrap((nf + 1)), nbad, a64)

# Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
# the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
# relocation field offsets relative to the section start.
def xa_dwc_debug_frame(s, base, funcs, a64):
    cie = xa_dwc_cie(a64)
    r = xa_dwc_frames_loop(s, base, funcs, al_len(cie), None, None, 0, 0, a64)
    return [bytes_concat([cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]

