# [Alien pure view (python) | 276 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))

# Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
# local
def xa_aead_emit_bytes(acc, bs):
    return xa_asm(acc, ascii(xa_md_bytes_loop(bs, None)))

# Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
# local
def xa_aead_store_u32s(acc, tmp, off, ws):
    if (ws is None):
        return acc
    else:
        return xa_aead_store_u32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))

# Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
# local
def xa_aead_load_xmm128(acc, xmm, tmp, off, ws):
    return xa_asm(xa_aead_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))

# Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB).
# local
def xa_aead_sse2(acc, opc2, dst, src):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_aead_emit_bytes(acc, ([102, 15, opc2, m] if al_num_eq(rex, 0) else [102, rex, 15, opc2, m]))

# Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD).
# local
def xa_aead_sse38(acc, opc3, dst, src):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_aead_emit_bytes(acc, ([102, 15, 56, opc3, m] if al_num_eq(rex, 0) else [102, rex, 15, 56, opc3, m]))

# Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44).
# local
def xa_aead_sse3a_imm(acc, opc3, dst, src, imm):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_aead_emit_bytes(acc, ([102, 15, 58, opc3, m, imm] if al_num_eq(rex, 0) else [102, rex, 15, 58, opc3, m, imm]))

# Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad).
# local
def xa_aead_sse_shift(acc, opc, ext, dst, imm):
    rex = xa_md_rex(0, dst)
    m = xa_md_modrm(ext, dst)
    return xa_aead_emit_bytes(acc, ([102, 15, opc, m, imm] if al_num_eq(rex, 0) else [102, rex, 15, opc, m, imm]))

# Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8).
# local
def xa_aead_vex256(acc, mmmmm, vvvv, opc, reg, rm, imm):
    r_inv = (0 if (reg >= 8) else 128)
    b_inv = (0 if (rm >= 8) else 32)
    b1 = (r_inv + 64 + b_inv + mmmmm)
    b2 = (((15 - vvvv) * 8) + 5)
    m = xa_md_modrm(reg, rm)
    return xa_aead_emit_bytes(acc, ([196, b1, b2, opc, m] if (imm < 0) else [196, b1, b2, opc, m, imm]))

# Emit `aesenc dst, src`.
# local
def xa_aead_aesenc(acc, dst, src):
    return xa_aead_sse38(acc, 220, dst, src)

# Emit `aesenclast dst, src`.
# local
def xa_aead_aesenclast(acc, dst, src):
    return xa_aead_sse38(acc, 221, dst, src)

# Emit `aeskeygenassist dst, src, imm8`.
# local
def xa_aead_aeskeygen(acc, dst, src, imm):
    return xa_aead_sse3a_imm(acc, 223, dst, src, imm)

# Emit `pclmulqdq dst, src, imm8`.
# local
def xa_aead_pclmul(acc, dst, src, imm):
    return xa_aead_sse3a_imm(acc, 68, dst, src, imm)

# Emit `pslldq dst, imm8` (byte shift left).
# local
def xa_aead_pslldq(acc, dst, imm):
    return xa_aead_sse_shift(acc, 115, 7, dst, imm)

# Emit `psrldq dst, imm8` (byte shift right).
# local
def xa_aead_psrldq(acc, dst, imm):
    return xa_aead_sse_shift(acc, 115, 3, dst, imm)

# Emit `psllq dst, imm8` (64-bit lane shift left).
# local
def xa_aead_psllq(acc, dst, imm):
    return xa_aead_sse_shift(acc, 115, 6, dst, imm)

# Emit `psrlq dst, imm8` (64-bit lane shift right).
# local
def xa_aead_psrlq(acc, dst, imm):
    return xa_aead_sse_shift(acc, 115, 2, dst, imm)

# Emit `psrad dst, imm8` (32-bit lane arithmetic shift right).
# local
def xa_aead_psrad(acc, dst, imm):
    return xa_aead_sse_shift(acc, 114, 4, dst, imm)

# Emit `pand dst, src`.
# local
def xa_aead_pand(acc, dst, src):
    return xa_aead_sse2(acc, 219, dst, src)

# Emit `por dst, src`.
# local
def xa_aead_por(acc, dst, src):
    return xa_aead_sse2(acc, 235, dst, src)

# Emit `vpshufd dst, src, imm8` (256-bit AVX2).
# local
def xa_aead_vpshufd(acc, dst, src, imm):
    return xa_aead_vex256(acc, 1, 0, 112, dst, src, imm)

# Emit `vpslld dst, src, imm8` (256-bit AVX2).
# local
def xa_aead_vpslld(acc, dst, src, imm):
    return xa_aead_vex256(acc, 1, dst, 114, 6, src, imm)

# Emit `vpsrld dst, src, imm8` (256-bit AVX2).
# local
def xa_aead_vpsrld(acc, dst, src, imm):
    return xa_aead_vex256(acc, 1, dst, 114, 2, src, imm)

# Emit `vpor dst, src1, src2` (256-bit AVX2).
# local
def xa_aead_vpor(acc, dst, src1, src2):
    return xa_aead_vex256(acc, 1, src1, 235, dst, src2, -1)

# Emit `vinserti128 dst, src1, xmm_src2, imm8`.
# local
def xa_aead_vinserti128(acc, dst, src1, src2, imm):
    return xa_aead_vex256(acc, 3, src1, 56, dst, src2, imm)

# Emit `vextracti128 xmm_dst, ymm_src, imm8`.
# local
def xa_aead_vextracti128(acc, dst, src, imm):
    return xa_aead_vex256(acc, 3, 0, 57, src, dst, imm)

# Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4).
# local
def xa_aead_le(v, n):
    if al_num_eq(n, 1):
        return [(v & 255)]
    else:
        return [(v & 255), ((v >> 8) & 255), ((v >> 16) & 255), ((v >> 24) & 255)]

# ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
# exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
# and rbp/r13 never use the displacement-free mod 00 form).
# local
def xa_aead_memopn(reg, base, disp, sc):
    rm = (base % 8)
    q = al_div(disp, sc)
    n = (1 if (al_num_eq((q * sc), disp) and (q >= -128) and (q <= 127)) else 4)
    m = ((64 if al_num_eq(n, 1) else 128) + ((reg % 8) * 8) + rm)
    d = (xa_aead_le(q, 1) if al_num_eq(n, 1) else xa_aead_le(disp, 4))
    return cons(m, (cons(36, d) if al_num_eq(rm, 4) else d))

# ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8).
# local
def xa_aead_memop(reg, base, disp):
    return xa_aead_memopn(reg, base, disp, 1)

# Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
# and trailing bytes `tail` (an imm8 or nil).
# local
def xa_aead_gm(acc, opcs, reg, base, disp, tail_2):
    return xa_aead_emit_bytes(acc, cons(
        (72 + (4 if (reg >= 8) else 0) + (1 if (base >= 8) else 0)),
        append(opcs, append(xa_aead_memop(reg, base, disp), tail_2))
    ))

# Emit `mov r64, [base + disp]`.
# local
def xa_aead_ldq(acc, r, base, disp):
    return xa_aead_gm(acc, [139], r, base, disp, None)

# Emit `mov [base + disp], r64`.
# local
def xa_aead_stq(acc, base, disp, r):
    return xa_aead_gm(acc, [137], r, base, disp, None)

# Emit `add r64, [base + disp]`.
# local
def xa_aead_addq_m(acc, r, base, disp):
    return xa_aead_gm(acc, [3], r, base, disp, None)

# Emit `adc r64, [base + disp]`.
# local
def xa_aead_adcq_m(acc, r, base, disp):
    return xa_aead_gm(acc, [19], r, base, disp, None)

# Emit `xor r64, [base + disp]`.
# local
def xa_aead_xorq_m(acc, r, base, disp):
    return xa_aead_gm(acc, [51], r, base, disp, None)

# Emit `imul r64, [base + disp]` (low 64 bits of the product).
# local
def xa_aead_imulq_m(acc, r, base, disp):
    return xa_aead_gm(acc, [15, 175], r, base, disp, None)

# Emit `adc r64, imm8` (sign-extended imm8).
# local
def xa_aead_adc_ri8(acc, r, imm):
    return xa_aead_emit_bytes(acc, [(72 + (1 if (r >= 8) else 0)), 131, (208 + (r % 8)), (imm & 255)])

# Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
# 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
# local
def xa_aead_vx(acc, l, pp, mm, v, opc, reg, rm, imm):
    b1 = ((0 if (reg >= 8) else 128) + 64 + (0 if (rm >= 8) else 32) + mm)
    b2 = (((15 - v) * 8) + (l * 4) + pp)
    m = xa_md_modrm(reg, rm)
    return xa_aead_emit_bytes(acc, ([196, b1, b2, opc, m] if (imm < 0) else [196, b1, b2, opc, m, imm]))

# As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`.
# local
def xa_aead_vxm(acc, l, pp, mm, v, opc, reg, base, disp, imm):
    b1 = ((0 if (reg >= 8) else 128) + 64 + (0 if (base >= 8) else 32) + mm)
    b2 = (((15 - v) * 8) + (l * 4) + pp)
    return xa_aead_emit_bytes(acc, cons(
        196,
        cons(
            b1,
            cons(b2, cons(opc, append(xa_aead_memop(reg, base, disp), (None if (imm < 0) else [imm]))))
        )
    ))

# Emit `vmovdqu ymm, [base + disp]`.
# local
def xa_aead_yld(acc, y, base, disp):
    return xa_aead_vxm(acc, 1, 2, 1, 0, 111, y, base, disp, -1)

# Emit `vmovdqu [base + disp], ymm`.
# local
def xa_aead_yst(acc, base, disp, y):
    return xa_aead_vxm(acc, 1, 2, 1, 0, 127, y, base, disp, -1)

# Emit `vpaddd ymm_dst, ymm_src, [base + disp]`.
# local
def xa_aead_ypaddd_m(acc, dst, src, base, disp):
    return xa_aead_vxm(acc, 1, 1, 1, src, 254, dst, base, disp, -1)

# Emit `vpxor ymm_dst, ymm_src, [base + disp]`.
# local
def xa_aead_ypxor_m(acc, dst, src, base, disp):
    return xa_aead_vxm(acc, 1, 1, 1, src, 239, dst, base, disp, -1)

# Emit `vpshufb ymm_dst, ymm_src, [base + disp]`.
# local
def xa_aead_ypshufb_m(acc, dst, src, base, disp):
    return xa_aead_vxm(acc, 1, 1, 2, src, 0, dst, base, disp, -1)

# Emit `vbroadcasti128 ymm, [base + disp]`.
# local
def xa_aead_ybcast_m(acc, y, base, disp):
    return xa_aead_vxm(acc, 1, 1, 2, 0, 90, y, base, disp, -1)

# Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`.
# local
def xa_aead_vperm2i128(acc, dst, src1, src2, imm):
    return xa_aead_vx(acc, 1, 1, 3, src1, 70, dst, src2, imm)

# Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15).
# local
def xa_aead_vprold(acc, dst, src, imm):
    return xa_aead_emit_bytes(acc, [98, (209 + (0 if (src >= 8) else 32)), (((15 - dst) * 8) + 5), 40, 114, (200 + (src % 8)), imm])

# EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
# `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
# `mem` (EVEX.X stays set).
def xa_aead_evp(ll, pp, mm, w, v, reg, rm, mem):
    return [
        98,
        ((128 if al_num_eq((reg & 8), 0) else 0) + (64 if (al_truthy(mem) or (rm < 16)) else 0) + (32 if al_num_eq((rm & 8), 0) else 0) + (16 if (reg < 16) else 0) + mm),
        ((w * 128) + ((15 - (v & 15)) * 8) + 4 + pp),
        ((ll * 32) + (8 if (v < 16) else 0))
    ]

# Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8.
# local
def xa_aead_ev(acc, ll, pp, mm, w, v, opc, reg, rm, imm):
    return xa_aead_emit_bytes(acc, append(
        xa_aead_evp(ll, pp, mm, w, v, reg, rm, None),
        cons(opc, cons(xa_md_modrm(reg, rm), (None if (imm < 0) else [imm])))
    ))

# As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`.
# local
def xa_aead_evm(acc, ll, pp, mm, w, v, opc, reg, base, disp, n, imm):
    return xa_aead_emit_bytes(acc, append(
        xa_aead_evp(ll, pp, mm, w, v, reg, base, True),
        cons(opc, append(xa_aead_memopn(reg, base, disp, n), (None if (imm < 0) else [imm])))
    ))

# Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
# vpclmulqdq, vpternlogq, vshufi64x2).
# local
def xa_aead_z3(acc, mm, w, opc, dst, a, b, imm):
    return xa_aead_ev(acc, 2, 1, mm, w, a, opc, dst, b, imm)

# Emit `vmovdqu64 zmm, [base + disp]`.
# local
def xa_aead_zld(acc, z, base, disp):
    return xa_aead_evm(acc, 2, 2, 1, 1, 0, 111, z, base, disp, 64, -1)

# Emit `vmovdqu64 [base + disp], zmm`.
# local
def xa_aead_zst(acc, base, disp, z):
    return xa_aead_evm(acc, 2, 2, 1, 1, 0, 127, z, base, disp, 64, -1)

# Emit `vpxord zmm_dst, zmm_a, zmm_b`.
# local
def xa_aead_zxor(acc, dst, a, b):
    return xa_aead_z3(acc, 1, 0, 239, dst, a, b, -1)

# Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes).
# local
def xa_aead_zbcast(acc, z, off):
    return xa_aead_evm(acc, 2, 1, 2, 0, 0, 90, z, 4, off, 16, -1)

# Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched).
# local
def xa_aead_mulx(acc, hi, lo, src):
    return xa_aead_emit_bytes(acc, [
        196,
        ((0 if (hi >= 8) else 128) + 64 + (0 if (src >= 8) else 32) + 2),
        (128 + ((15 - lo) * 8) + 3),
        246,
        xa_md_modrm(hi, src)
    ])

# Emit BMI2 `mulx hi, lo, [base + disp]`.
# local
def xa_aead_mulx_m(acc, hi, lo, base, disp):
    return xa_aead_emit_bytes(acc, cons(
        196,
        cons(
            ((0 if (hi >= 8) else 128) + 64 + (0 if (base >= 8) else 32) + 2),
            cons((128 + ((15 - lo) * 8) + 3), cons(246, xa_aead_memop(hi, base, disp)))
        )
    ))

# Emit `vzeroall` (clears every ymm register, including key and keystream material).
# local
def xa_aead_vzeroall(acc):
    return xa_aead_emit_bytes(acc, [197, 252, 119])

# Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores.
# local
def xa_aead_wipe16(acc, off, n):
    if al_num_eq(n, 0):
        return acc
    else:
        return xa_aead_wipe16(xa_asm(acc, movdqu_mx(4, off, 1)), (off + 16), (n - 1))

# Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement).
# local
def xa_aead_zero_xmms(acc, i):
    if (i > 15):
        return acc
    else:
        return xa_aead_zero_xmms(xa_asm(acc, pxor_xx(i, i)), (i + 1))

# Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region.
# local
def xa_aead_wipe_frame(acc, off, n):
    if al_num_eq(n, 0):
        return acc
    else:
        return xa_aead_wipe_frame(xa_aead_yst(acc, 4, off, 0), (off + 32), (n - 1))

# Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
# `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
# 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
# local
def xa_rt_aead_probe_onto(acc):
    return xa_asm(
        acc,
        label("rt_aead_hw_probe"),
        mov_ri(7, -1),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Laead_probe_cpuid"),
        sub_ri(4, 24),
        mov_ri(0, 1162431553),
        mov_mr32(4, 0, 0),
        mov_ri(0, 1330536270),
        mov_mr32(4, 4, 0),
        mov_ri(0, 1599555679),
        mov_mr32(4, 8, 0),
        mov_ri(0, 1145128257),
        mov_mr32(4, 12, 0),
        mov_ri(0, 61),
        mov_mr8(4, 16, 0),
        label(".Laead_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Laead_env_none"),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 17),
        label(".Laead_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Laead_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Laead_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Laead_env_cmp"),
        label(".Laead_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 0),
        jcc("e", ".Laead_env_lp"),
        movzx_rm8(10, 9, 1),
        cmp_ri(10, 0),
        jcc("ne", ".Laead_env_lp"),
        cmp_ri(0, 49),
        jcc("e", ".Laead_env_sw"),
        mov_ri(7, -193),
        cmp_ri(0, 51),
        jcc("e", ".Laead_env_none"),
        mov_ri(7, -129),
        cmp_ri(0, 52),
        jcc("e", ".Laead_env_none"),
        mov_ri(7, -1),
        cmp_ri(0, 50),
        jcc("ne", ".Laead_env_lp"),
        mov_ri(7, -217),
        jmp(".Laead_env_none"),
        label(".Laead_env_sw"),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret(),
        label(".Laead_env_none"),
        add_ri(4, 24),
        label(".Laead_probe_cpuid"),
        push(3),
        mov_ri(8, 1),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 1),
        mov_rr(10, 9),
        and_ri(10, 33554946),
        cmp_ri(10, 33554946),
        jcc("ne", ".Laead_probe_chk_avx2"),
        or_ri(8, 2),
        label(".Laead_probe_chk_avx2"),
        mov_rr(10, 9),
        and_ri(10, 402653184),
        cmp_ri(10, 402653184),
        jcc("ne", ".Laead_probe_done"),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(11, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Laead_probe_done"),
        xor_rr(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Laead_probe_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 32),
        jcc("e", ".Laead_probe_done"),
        or_ri(8, 4),
        mov_rr(10, 1),
        and_ri(10, 1536),
        cmp_ri(10, 1536),
        jcc("ne", ".Laead_probe_avx512"),
        test_ri(8, 2),
        jcc("e", ".Laead_probe_avx512"),
        or_ri(8, 8),
        label(".Laead_probe_avx512"),
        mov_ri(9, 2147549440),
        mov_rr(10, 3),
        and_rr(10, 9),
        cmp_rr(10, 9),
        jcc("ne", ".Laead_probe_done"),
        and_ri(11, 230),
        cmp_ri(11, 230),
        jcc("ne", ".Laead_probe_done"),
        or_ri(8, 16),
        test_ri(3, 2097152),
        jcc("e", ".Laead_probe_bw"),
        or_ri(8, 128),
        label(".Laead_probe_bw"),
        test_ri(3, 1073741824),
        jcc("e", ".Laead_probe_done"),
        test_ri(8, 8),
        jcc("e", ".Laead_probe_done"),
        or_ri(8, 64),
        label(".Laead_probe_done"),
        and_rr(8, 7),
        xor_rr(11, 11),
        pop(3),
        mov_rr(0, 8),
        ret()
    )

# Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
# `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
# local
def xa_aead_rk_step(acc, dst, src, rcon, shuf, off):
    a1 = xa_aead_aeskeygen(acc, 1, src, rcon)
    a2 = xa_asm(a1, pshufd_xxi(1, 1, shuf), movdqa_xx(2, dst))
    a3 = xa_aead_pslldq(a2, 2, 4)
    a4 = xa_asm(a3, pxor_xx(dst, 2))
    a5 = xa_aead_pslldq(a4, 2, 4)
    a6 = xa_asm(a5, pxor_xx(dst, 2))
    a7 = xa_aead_pslldq(a6, 2, 4)
    return xa_asm(a7, pxor_xx(dst, 2), pxor_xx(dst, 1), movdqu_mx(4, off, dst))

# Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`.
# local
def xa_aead_aes128_expand_loop(acc, rcons, off):
    if (rcons is None):
        return acc
    else:
        return xa_aead_aes128_expand_loop(xa_aead_rk_step(acc, 0, 0, head(rcons), 255, off), tail(rcons), (off + 16))

# Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`.
# local
def xa_aead_aes128_expand_onto(acc):
    return xa_aead_aes128_expand_loop(xa_asm(acc, movdqu_xm(0, 7, 0), movdqu_mx(4, 0, 0)), [1, 2, 4, 8, 16, 32, 64, 128, 27, 54], 16)

# Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
# odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
# local
def xa_aead_aes256_expand_loop(acc, rcons, off):
    a1 = xa_aead_rk_step(acc, 0, 3, head(rcons), 255, off)
    if (tail(rcons) is None):
        return a1
    else:
        return xa_aead_aes256_expand_loop(xa_aead_rk_step(a1, 3, 0, 0, 170, (off + 16)), tail(rcons), (off + 32))

# Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`.
# local
def xa_aead_aes256_expand_onto(acc):
    return xa_aead_aes256_expand_loop(xa_asm(acc, movdqu_xm(0, 7, 0), movdqu_xm(3, 7, 16), movdqu_mx(4, 0, 0), movdqu_mx(4, 16, 3)), [1, 2, 4, 8, 16, 32, 64], 32)

# Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`.
# local
def xa_aead_expand_onto(acc, nr):
    if al_num_eq(nr, 14):
        return xa_aead_aes256_expand_onto(acc)
    else:
        return xa_aead_aes128_expand_onto(acc)

# Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15).
# local
def xa_aead_enc1_loop(acc, blk, rk_off, last):
    if al_num_eq(rk_off, last):
        return xa_aead_aesenclast(xa_asm(acc, movdqu_xm(15, 4, last)), blk, 15)
    else:
        return xa_aead_enc1_loop(xa_aead_aesenc(xa_asm(acc, movdqu_xm(15, 4, rk_off)), blk, 15), blk, (rk_off + 16), last)

# Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`.
# local
def xa_aead_enc1(acc, blk, nr):
    return xa_aead_enc1_loop(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(blk, 15)), blk, 16, (nr * 16))

# Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15).
# local
def xa_aead_enc4_loop(acc, rk_off, last):
    if al_num_eq(rk_off, last):
        a0 = xa_asm(acc, movdqu_xm(15, 4, last))
        a1 = xa_aead_aesenclast(a0, 0, 15)
        a2 = xa_aead_aesenclast(a1, 1, 15)
        a3 = xa_aead_aesenclast(a2, 2, 15)
        return xa_aead_aesenclast(a3, 3, 15)
    else:
        a0 = xa_asm(acc, movdqu_xm(15, 4, rk_off))
        a1 = xa_aead_aesenc(a0, 0, 15)
        a2 = xa_aead_aesenc(a1, 1, 15)
        a3 = xa_aead_aesenc(a2, 2, 15)
        a4 = xa_aead_aesenc(a3, 3, 15)
        return xa_aead_enc4_loop(a4, (rk_off + 16), last)

# Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
# local
def xa_aead_enc4(acc, nr):
    return xa_aead_enc4_loop(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)), 16, (nr * 16))

# Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15).
# local
def xa_aead_enc1_base_loop(acc, base, blk, off, last):
    a0 = xa_asm(acc, movdqu_xm(15, base, off))
    a1 = (xa_aead_aesenclast(a0, blk, 15) if al_num_eq(off, last) else xa_aead_aesenc(a0, blk, 15))
    if al_num_eq(off, last):
        return a1
    else:
        return xa_aead_enc1_base_loop(a1, base, blk, (off + 16), last)

# Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
# On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
# local
def xa_rt_aead_ecb_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_aead_aes128_ecb_hw"),
        mov_rr(8, 7),
        mov_rm(0, 8, 32),
        cmp_ri(0, 2),
        jcc("ne", ".Lecb_slow"),
        mov_rm(10, 8, 24),
        mov_rm(6, 8, 8),
        mov_rm(2, 8, 16),
        movdqu_xm(3, 6, 0),
        movdqu_xm(15, 10, 64),
        pxor_xx(3, 15)
    )
    a1 = xa_asm(
        xa_aead_enc1_base_loop(a0, 10, 3, 80, 224),
        movdqu_mx(2, 0, 3),
        pxor_xx(3, 3),
        pxor_xx(15, 15),
        xor_rr(0, 0),
        ret(),
        label(".Lecb_slow"),
        sub_ri(4, 184),
        mov_rm(7, 8, 0)
    )
    a2 = xa_asm(
        xa_aead_aes128_expand_onto(a1),
        mov_rm(0, 8, 32),
        cmp_ri(0, 1),
        jcc("ne", ".Lecb_enc"),
        mov_rm(10, 8, 24)
    )
    a3 = xa_asm(
        xa_aead_gcm_copy16(a2, 10, 64, 4, 0, 11),
        label(".Lecb_enc"),
        mov_rm(6, 8, 8),
        movdqu_xm(3, 6, 0)
    )
    a4 = xa_aead_enc1(a3, 3, 10)
    return xa_asm(
        xa_aead_zero_xmms(xa_aead_wipe16(xa_asm(a4, mov_rm(2, 8, 16), movdqu_mx(2, 0, 3), pxor_xx(1, 1)), 0, 11), 0),
        add_ri(4, 184),
        xor_rr(0, 0),
        ret()
    )

# Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
# with two PCLMULQDQ folds (clobbers xmm12, xmm14).
# local
def xa_aead_ghash_reduce(acc):
    a8 = xa_asm(acc, movdqa_xx(14, 12))
    a9 = xa_aead_pclmul(a8, 14, 7, 0)
    a10 = xa_asm(a9, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(14, 12))
    a11 = xa_aead_pclmul(a10, 14, 7, 0)
    return xa_asm(a11, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(10, 13), pxor_xx(10, 12))

# Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
# into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
# local
def xa_aead_ghash_fold(acc):
    a4 = xa_asm(acc, pxor_xx(14, 12), pxor_xx(14, 13), movdqa_xx(15, 14))
    a5 = xa_aead_pslldq(a4, 15, 8)
    a6 = xa_aead_psrldq(a5, 14, 8)
    return xa_aead_ghash_reduce(xa_asm(a6, pxor_xx(12, 15), pxor_xx(13, 14)))

# Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
# Clobbers xmm12, xmm13, xmm14, xmm15.
# local
def xa_aead_ghash_mul(acc):
    a0 = xa_asm(acc, movdqa_xx(12, 10), movdqa_xx(13, 10), pshufd_xxi(14, 10, 78), pxor_xx(14, 10))
    a1 = xa_aead_pclmul(a0, 12, 8, 0)
    a2 = xa_aead_pclmul(a1, 13, 8, 17)
    a3 = xa_aead_pclmul(a2, 14, 9, 0)
    return xa_aead_ghash_fold(a3)

# Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
# Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
# local
def xa_aead_ghash_init_h(acc):
    a0 = xa_asm(acc, pshufd_xxi(12, 8, 255))
    a1 = xa_aead_psrad(a0, 12, 31)
    a2 = xa_asm(a1, movdqa_xx(13, 8), movdqa_xx(14, 8))
    a3 = xa_aead_psllq(a2, 13, 1)
    a4 = xa_aead_psrlq(a3, 14, 63)
    a5 = xa_aead_pslldq(a4, 14, 8)
    a6 = xa_aead_por(a5, 13, 14)
    a7 = xa_aead_load_xmm128(a6, 14, 0, 256, [1, 0, 0, 3254779904])
    a8 = xa_aead_pand(a7, 12, 14)
    return xa_asm(a8, movdqa_xx(8, 13), pxor_xx(8, 12), pshufd_xxi(9, 8, 78), pxor_xx(9, 8))

# Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12).
# local
def xa_aead_store_hpow(acc, hoff):
    return xa_asm(
        acc,
        movdqu_mx(4, hoff, 10),
        pshufd_xxi(12, 10, 78),
        pxor_xx(12, 10),
        movdqu_mx(4, (hoff + 64), 12)
    )

# Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`.
# local
def xa_aead_gcm_hpowers_onto(acc):
    a0 = xa_asm(acc, movdqu_mx(4, 320, 8), movdqu_mx(4, 384, 9), movdqa_xx(10, 8))
    a1 = xa_aead_store_hpow(xa_aead_ghash_mul(a0), 336)
    a2 = xa_aead_store_hpow(xa_aead_ghash_mul(a1), 352)
    return xa_aead_store_hpow(xa_aead_ghash_mul(a2), 368)

# Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15).
# local
def xa_aead_ghash_block(acc, blk):
    return xa_aead_ghash_mul(xa_asm(acc, pshufb_xx(blk, 6), pxor_xx(10, blk)))

# Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
# `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
# local
def xa_aead_ghash_acc(acc, blk, hoff, moff, first):
    a0 = xa_asm(acc, movdqu_xm(15, 4, hoff), movdqa_xx(4, blk), movdqa_xx(5, blk))
    a1 = xa_aead_pclmul(xa_aead_pclmul(a0, 4, 15, 0), 5, 15, 17)
    a2 = xa_asm(a1, pshufd_xxi(15, blk, 78), pxor_xx(15, blk), movdqu_xm(blk, 4, moff))
    a3 = xa_aead_pclmul(a2, 15, blk, 0)
    if al_truthy(first):
        return xa_asm(a3, movdqa_xx(12, 4), movdqa_xx(13, 5), movdqa_xx(14, 15))
    else:
        return xa_asm(a3, pxor_xx(12, 4), pxor_xx(13, 5), pxor_xx(14, 15))

# Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
# X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
# local
def xa_aead_ghash4(acc):
    a0 = xa_asm(acc, pshufb_xx(0, 6), pshufb_xx(1, 6), pshufb_xx(2, 6), pshufb_xx(3, 6), pxor_xx(0, 10))
    a1 = xa_aead_ghash_acc(a0, 0, 368, 432, True)
    a2 = xa_aead_ghash_acc(a1, 1, 352, 416, None)
    a3 = xa_aead_ghash_acc(a2, 2, 336, 400, None)
    a4 = xa_aead_ghash_acc(a3, 3, 320, 384, None)
    return xa_aead_ghash_fold(a4)

# GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
# The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
# local
def xa_aead_ghash_partial(acc, lbl_pfx, fast_aad_p):
    a0 = (
        xa_asm(
            acc,
            cmp_ri(1, 12),
            jcc("e", (lbl_pfx + "_12")),
            cmp_ri(1, 5),
            jcc("ne", (lbl_pfx + "_cp")),
            mov_rm32(0, 6, 0),
            movzx_rm8(2, 6, 4),
            shl_ri(2, 32),
            or_rr(0, 2),
            movq_xr(0, 0),
            jmp((lbl_pfx + "_gh")),
            label((lbl_pfx + "_cp"))
        )
        if al_truthy(fast_aad_p)
        else acc
    )
    a1 = xa_asm(
        a0,
        pxor_xx(0, 0),
        movdqu_mx(4, 256, 0),
        xor_rr(2, 2),
        label((lbl_pfx + "_cpl")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 256),
        add_rr(10, 2),
        mov_mr8(10, 0, 0),
        add_ri(6, 1),
        add_ri(2, 1),
        cmp_rr(2, 1),
        jcc("b", (lbl_pfx + "_cpl")),
        movdqu_xm(0, 4, 256)
    )
    a2 = (
        xa_asm(
            xa_aead_sse2(xa_aead_emit_bytes(xa_asm(a1, jmp((lbl_pfx + "_gh")), label((lbl_pfx + "_12"))), [243, 15, 126, 6, 102, 15, 110, 78, 8]), 108, 0, 1),
            label((lbl_pfx + "_gh"))
        )
        if al_truthy(fast_aad_p)
        else a1
    )
    return xa_aead_ghash_block(a2, 0)

# Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast).
# local
def xa_aead_yaes_m(acc, y, off, last):
    return xa_aead_vxm(acc, 1, 1, 2, y, (221 if al_truthy(last) else 220), y, 4, off, -1)

# Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`.
# local
def xa_aead_yclmul_m(acc, dst, src, off, imm):
    return xa_aead_vxm(acc, 1, 1, 3, src, 68, dst, 4, off, imm)

# Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination).
# local
def xa_aead_xvpxor(acc, dst, a, b):
    return xa_aead_vx(acc, 0, 1, 1, a, 239, dst, b, -1)

# Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`.
# local
def xa_aead_yenc4_loop(acc, r, nr):
    off = (448 + (32 * r))
    lst = al_bool(al_num_eq(r, nr))
    a0 = xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(acc, 0, off, lst), 1, off, lst), 2, off, lst), 3, off, lst)
    if al_truthy(lst):
        return a0
    else:
        return xa_aead_yenc4_loop(a0, (r + 1), nr)

# Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR).
# local
def xa_aead_yenc4(acc, nr):
    return xa_aead_yenc4_loop(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448), 3, 3, 4, 448), 1, nr)

# Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
# ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
# local
def xa_aead_yghash_acc(acc, c, j, first):
    off = (928 + (32 * j))
    if al_truthy(first):
        return xa_asm(
            xa_aead_yclmul_m(xa_aead_yclmul_m(xa_aead_yclmul_m(xa_aead_yclmul_m(acc, 12, c, off, 0), 13, c, off, 17), 14, c, off, 1), 15, c, off, 16),
            vpxor_yyy(14, 14, 15)
        )
    else:
        a0 = xa_asm(xa_aead_yclmul_m(acc, 15, c, off, 0), vpxor_yyy(12, 12, 15))
        a1 = xa_asm(xa_aead_yclmul_m(a0, 15, c, off, 17), vpxor_yyy(13, 13, 15))
        a2 = xa_asm(xa_aead_yclmul_m(a1, 15, c, off, 1), vpxor_yyy(14, 14, 15))
        return xa_asm(xa_aead_yclmul_m(a2, c, c, off, 16), vpxor_yyy(14, 14, c))

# Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15).
# local
def xa_aead_yfold_lanes(acc, r):
    return xa_aead_xvpxor(xa_aead_vextracti128(acc, 15, r, 1), r, r, 15)

# Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
# X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
# lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
# local
def xa_aead_yghash8(acc, c0, c1, c2, c3):
    a0 = xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(acc, c0, c0, 4, 1216), c1, c1, 4, 1216), c2, c2, 4, 1216), c3, c3, 4, 1216)
    a1 = xa_aead_yghash_acc(xa_aead_yghash_acc(a0, c0, 0, True), c1, 1, None)
    a2 = xa_aead_yghash_acc(xa_aead_yghash_acc(a1, c2, 2, None), c3, 3, None)
    a3 = xa_aead_yfold_lanes(xa_aead_yfold_lanes(xa_aead_yfold_lanes(a2, 12), 13), 14)
    a4 = xa_aead_xvpxor(xa_aead_vxm(a3, 0, 1, 3, 10, 68, 15, 4, 928, 0), 12, 12, 15)
    a5 = xa_aead_xvpxor(xa_aead_vxm(a4, 0, 1, 3, 10, 68, 15, 4, 928, 17), 13, 13, 15)
    a6 = xa_aead_xvpxor(xa_aead_vxm(a5, 0, 1, 3, 10, 68, 15, 4, 928, 1), 14, 14, 15)
    a7 = xa_aead_xvpxor(xa_aead_vxm(a6, 0, 1, 3, 10, 68, 15, 4, 928, 16), 14, 14, 15)
    a8 = xa_aead_xvpxor(xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a7, 0, 1, 1, 15, 115, 7, 14, 8), 0, 1, 1, 14, 115, 3, 14, 8), 12, 12, 15), 13, 13, 14)
    a9 = xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a8, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78), 12, 12, 14)
    a10 = xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a9, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78), 12, 12, 14)
    return xa_aead_xvpxor(a10, 10, 13, 12)

# Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest).
def xa_aead_push_n(acc, xs, k):
    if (al_num_eq(k, 0) or (xs is None)):
        return cons(acc, xs)
    else:
        return xa_aead_push_n(cons(head(xs), acc), tail(xs), (k - 1))

# Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3.
# local
def xa_aead_yround(acc, r, nr):
    if al_num_eq(r, 0):
        return xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448), 3, 3, 4, 448)
    else:
        off = (448 + (32 * r))
        lst = al_bool(al_num_eq(r, nr))
        return xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(acc, 0, off, lst), 1, off, lst), 2, off, lst), 3, off, lst)

# Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
# forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
# follow the last round.
# local
def xa_aead_ystitch(acc, r, nr, g, k, z):
    pr = xa_aead_push_n((xa_aead_zround(acc, r, nr) if al_truthy(z) else xa_aead_yround(acc, r, nr)), g, k)
    if al_num_eq(r, nr):
        return head(xa_aead_push_n(head(pr), tail(pr), 1000000))
    else:
        return xa_aead_ystitch(head(pr), (r + 1), nr, tail(pr), k, z)

# Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9.
# local
def xa_aead_yenc_ghash(acc, nr):
    g = reverse(xa_aead_yghash8(None, 4, 5, 8, 9))
    k = al_div((al_len(g) + nr), (nr + 1))
    return xa_aead_ystitch(acc, 0, nr, g, k, None)

# Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8.
# local
def xa_aead_yctr(acc):
    a0 = xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(acc, 0, 11, 4, 1056), 1, 11, 4, 1088), 2, 11, 4, 1120), 3, 11, 4, 1152)
    return xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypaddd_m(a0, 11, 11, 4, 1184), 0, 0, 4, 1216), 1, 1, 4, 1216), 2, 2, 4, 1216), 3, 3, 4, 1216)

# Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`.
# local
def xa_aead_yxor_out(acc, ds, i):
    if (ds is None):
        return acc
    else:
        return xa_aead_yxor_out(xa_aead_yst(xa_aead_vxm(acc, 1, 1, 1, i, 239, head(ds), 6, (32 * i), -1), 2, (32 * i), head(ds)), tail(ds), (i + 1))

# Emit `rsi += 128; rdx += 128; rcx -= 128`.
# local
def xa_aead_yadvance(acc):
    return xa_asm(acc, add_ri(6, 128), add_ri(2, 128), sub_ri(1, 128))

# Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15).
# local
def xa_aead_dup_slot(acc, src, dst):
    return xa_asm(acc, movdqu_xm(15, 4, src), movdqu_mx(4, dst, 15), movdqu_mx(4, (dst + 16), 15))

# Copy round keys rk[r..nr] into their broadcast slots.
# local
def xa_aead_yrk_loop(acc, r, nr):
    if (r > nr):
        return acc
    else:
        return xa_aead_yrk_loop(xa_aead_dup_slot(acc, (16 * r), (448 + (32 * r))), (r + 1), nr)

# Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`.
# local
def xa_aead_hpair(acc, lo_src, hi_src, dst):
    return xa_asm(
        acc,
        movdqu_xm(15, 4, lo_src),
        movdqu_mx(4, dst, 15),
        movdqu_xm(15, 4, hi_src),
        movdqu_mx(4, (dst + 16), 15)
    )

# Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`.
# local
def xa_aead_vaes_frame_tail(acc, nr):
    a6 = xa_aead_store_u32s(xa_aead_store_u32s(xa_aead_yrk_loop(acc, 0, nr), 0, 1056, [1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0]), 0, 1120, [5, 0, 0, 0, 6, 0, 0, 0, 7, 0, 0, 0, 8, 0, 0, 0])
    a7 = xa_aead_store_u32s(a6, 0, 1184, [8, 0, 0, 0, 8, 0, 0, 0])
    return xa_aead_store_u32s(a7, 0, 1216, [202182159, 134810123, 67438087, 66051, 202182159, 134810123, 67438087, 66051])

# With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
# H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
# local
def xa_aead_vaes_setup(acc, nr, p):
    a0 = xa_asm(acc, mov_rm(0, 8, 72), and_ri(0, 72), cmp_ri(0, 8), jcc("ne", (p + "_novaes")))
    a1 = xa_asm(xa_aead_ghash_mul(a0), movdqu_mx(4, 1248, 10))
    a2 = xa_asm(xa_aead_ghash_mul(a1), movdqu_mx(4, 1264, 10))
    a3 = xa_asm(xa_aead_ghash_mul(a2), movdqu_mx(4, 1280, 10))
    a4 = xa_asm(xa_aead_ghash_mul(a3), movdqu_mx(4, 1296, 10))
    a5 = xa_aead_hpair(xa_aead_hpair(xa_aead_hpair(xa_aead_hpair(a4, 1296, 1280, 928), 1264, 1248, 960), 368, 352, 992), 336, 320, 1024)
    return xa_asm(xa_aead_vaes_frame_tail(a5, nr), label((p + "_novaes")))

# Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
# r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
# previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
# 8 ciphertext blocks it is decrypting.
# local
def xa_aead_vaes_ctr(acc, nr, p):
    a0 = xa_asm(
        xa_aead_vinserti128(xa_asm(
            acc,
            mov_rm(0, 8, 72),
            and_ri(0, 72),
            cmp_ri(0, 8),
            jcc("ne", (p + "_bulk4")),
            cmp_ri(1, 128),
            jcc("b", (p + "_bulk4")),
            vzeroupper()
        ), 11, 11, 11, 1),
        cmp_ri(9, 0),
        jcc("ne", (p + "_v8o"))
    )
    a1 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc4(xa_aead_yctr(a0), nr), [4, 5, 8, 9], 0))
    a2 = xa_asm(a1, label((p + "_v8s")), cmp_ri(1, 128), jcc("b", (p + "_v8s_end")))
    a3 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(xa_aead_yctr(a2), nr), [4, 5, 8, 9], 0))
    a4 = xa_aead_yghash8(xa_asm(a3, jmp((p + "_v8s")), label((p + "_v8s_end"))), 4, 5, 8, 9)
    a5 = xa_asm(a4, jmp((p + "_v8_end")), label((p + "_v8o")), cmp_ri(1, 128), jcc("b", (p + "_v8_end")))
    a6 = xa_aead_yctr(xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a5, 4, 6, 0), 5, 6, 32), 8, 6, 64), 9, 6, 96))
    a7 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(a6, nr), [0, 1, 2, 3], 0))
    return xa_asm(
        a7,
        jmp((p + "_v8o")),
        label((p + "_v8_end")),
        vzeroupper(),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    )

# Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
# `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
# local
def xa_aead_zreduce(acc, lo, hi, mid, t):
    a0 = xa_aead_ev(xa_aead_ev(acc, 2, 1, 1, 0, t, 115, 7, mid, 8), 2, 1, 1, 0, mid, 115, 3, mid, 8)
    a1 = xa_aead_evm(xa_aead_zxor(xa_aead_zxor(a0, lo, lo, t), hi, hi, mid), 2, 1, 3, 0, lo, 68, t, 4, 1472, 64, 0)
    a2 = xa_aead_evm(xa_aead_zxor(xa_aead_ev(a1, 2, 1, 1, 0, 0, 112, lo, lo, 78), lo, lo, t), 2, 1, 3, 0, lo, 68, t, 4, 1472, 64, 0)
    return xa_aead_z3(xa_aead_ev(a2, 2, 1, 1, 0, 0, 112, lo, lo, 78), 3, 1, 37, hi, lo, t, 150)

# Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
# and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
# and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
# local
def xa_aead_zghash_part(acc, nr, q, qk, xin, init, red):
    a0 = xa_aead_gcm_zghash_k_pair(
        xa_aead_gcm_zghash_k_pair(acc, 0, init, nr, q, qk, xin),
        2,
        None,
        nr,
        q,
        qk,
        xin
    )
    if al_truthy(red):
        return xa_aead_xvpxor(xa_aead_vextracti128(xa_aead_vx(xa_aead_ev(xa_aead_zreduce(xa_aead_z3(a0, 3, 1, 37, 14, 8, 9, 150), 8, 9, 14, 12), 2, 1, 3, 1, 0, 59, 9, 12, 1), 1, 1, 1, 9, 239, 9, 12, -1), 12, 9, 1), 10, 9, 12)
    else:
        return a0

# Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r).
# local
def xa_aead_zround(acc, r, nr):
    k = (16 + r)
    o = (239 if al_num_eq(r, 0) else (221 if al_num_eq(r, nr) else 220))
    m = (1 if al_num_eq(r, 0) else 2)
    return xa_aead_z3(xa_aead_z3(xa_aead_z3(xa_aead_z3(acc, m, 0, o, 0, 0, k, -1), m, 0, o, 1, 1, k, -1), m, 0, o, 2, 2, k, -1), m, 0, o, 3, 3, k, -1)

# Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16.
# local
def xa_aead_zctr(acc):
    a0 = xa_aead_z3(xa_aead_z3(acc, 1, 0, 254, 1, 13, 15, -1), 2, 0, 0, 0, 13, 31, -1)
    a1 = xa_aead_z3(xa_aead_z3(a0, 1, 0, 254, 2, 1, 15, -1), 2, 0, 0, 1, 1, 31, -1)
    a2 = xa_aead_z3(xa_aead_z3(a1, 1, 0, 254, 3, 2, 15, -1), 2, 0, 0, 2, 2, 31, -1)
    return xa_aead_z3(xa_aead_z3(a2, 1, 0, 254, 13, 3, 15, -1), 2, 0, 0, 3, 3, 31, -1)

# Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
# then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
# local
def xa_aead_zxor_out(acc, ds, i):
    if (ds is None):
        return xa_asm(acc, add_ri(6, 256), add_ri(2, 256), sub_ri(1, 256))
    else:
        return xa_aead_zxor_out(xa_aead_zst(xa_aead_evm(acc, 2, 1, 1, 0, i, 239, head(ds), 6, (64 * i), 64, -1), 2, (64 * i), head(ds)), tail(ds), (i + 1))

# Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
# list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
# local
def xa_aead_zstep(acc, nr, g, ds):
    gl = reverse(g)
    return xa_aead_zxor_out(xa_aead_ystitch(xa_aead_zctr(acc), 0, nr, gl, al_div((al_len(gl) + nr), (nr + 1)), True), ds, 0)

# Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7.
# local
def xa_aead_zld4(acc):
    return xa_aead_zld(xa_aead_zld(xa_aead_zld(xa_aead_zld(acc, 4, 6, 0), 5, 6, 64), 6, 6, 128), 7, 6, 192)

# Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r).
# local
def xa_aead_zrk_loop(acc, base, off0, r, nr):
    if (r > nr):
        return acc
    else:
        return xa_aead_zrk_loop(xa_aead_evm(acc, 2, 1, 2, 0, 0, 90, (16 + r), base, (off0 + (16 * r)), 16, -1), base, off0, (r + 1), nr)

# Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
# round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
# local
def xa_aead_zsetup(acc, nr, p):
    a0 = xa_aead_vxm(xa_aead_vxm(xa_aead_vxm(xa_aead_vxm(acc, 0, 1, 1, 11, 254, 0, 4, 304, -1), 0, 1, 1, 0, 254, 1, 4, 304, -1), 0, 1, 1, 1, 254, 2, 4, 304, -1), 0, 1, 1, 2, 254, 3, 4, 304, -1)
    a1 = xa_aead_ev(xa_aead_ev(xa_aead_ev(a0, 2, 1, 3, 0, 0, 56, 13, 1, 1), 2, 1, 3, 0, 13, 56, 13, 2, 2), 2, 1, 3, 0, 13, 56, 13, 3, 3)
    a2 = xa_aead_zbcast(xa_asm(a1, movdqu_mx(4, 1536, 6)), 31, 1536)
    a3 = xa_aead_zst(xa_aead_zbcast(xa_asm(a2, movdqu_mx(4, 256, 7)), 12, 256), 4, 1472, 12)
    a4 = xa_asm(a3, mov_rm(0, 8, 96), cmp_ri(0, 0), jcc("ne", (p + "_z_ch")))
    a5 = xa_aead_gcm_zhpow_to(xa_aead_zrk_loop(a4, 4, 0, 0, nr), 4)
    a6 = (
        xa_aead_ev(xa_aead_ev(xa_aead_ev(xa_aead_ev(a5, 2, 1, 1, 1, 0, 111, 27, 8, -1), 2, 1, 1, 1, 0, 111, 28, 4, -1), 2, 1, 1, 1, 0, 111, 29, 2, -1), 2, 1, 1, 1, 0, 111, 30, 0, -1)
        if al_num_eq(nr, 10)
        else a5
    )
    a7 = xa_aead_zrk_loop(xa_asm(a6, mov_rr(10, 4), jmp((p + "_z_hd")), label((p + "_z_ch")), mov_rm(10, 8, 88)), 10, 64, 0, nr)
    a8 = (
        xa_aead_zld(xa_aead_zld(xa_aead_zld(xa_aead_zld(a7, 27, 10, 960), 28, 10, 1024), 29, 10, 1088), 30, 10, 1152)
        if al_num_eq(nr, 10)
        else a7
    )
    return xa_aead_zbcast(xa_aead_store_u32s(xa_asm(a8, label((p + "_z_hd"))), 0, 256, [4, 0, 0, 0]), 15, 256)

# Zero zmm`i`..zmm31 (vzeroupper does not reach them).
# local
def xa_aead_zwipe_regs(acc, i):
    if (i > 31):
        return acc
    else:
        return xa_aead_zwipe_regs(xa_aead_zxor(acc, i, i, i), (i + 1))

# Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
# (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
# local
def xa_aead_zexit(acc):
    a0 = xa_aead_vxm(xa_aead_ev(acc, 2, 1, 3, 0, 0, 57, 13, 11, 0), 0, 1, 1, 11, 250, 11, 4, 304, -1)
    a1 = xa_asm(
        a0,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    )
    return xa_aead_zwipe_regs(xa_aead_zxor(a1, 16, 16, 16), 17)

# Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
# fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
# (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
# the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
# local
def xa_aead_zaes_ctr(acc, nr, p):
    a0 = xa_asm(
        acc,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", (p + "_z_skip")),
        cmp_ri(1, 256),
        jcc("b", (p + "_z_skip")),
        vzeroupper()
    )
    a1 = xa_asm(
        xa_aead_zstep(xa_asm(xa_aead_zsetup(a0, nr, p), cmp_ri(9, 0), jcc("ne", (p + "_zo"))), nr, None, [4, 5, 6, 7]),
        label((p + "_zs1")),
        cmp_ri(1, 256),
        jcc("b", (p + "_zf1"))
    )
    a2 = xa_asm(
        xa_aead_zstep(a1, nr, xa_aead_zghash_part(None, nr, 1216, 704, True, True, None), [4, 5, 6, 7]),
        cmp_ri(1, 256),
        jcc("b", (p + "_zf2"))
    )
    a3 = xa_asm(
        xa_aead_zstep(a2, nr, xa_aead_zghash_part(None, nr, 960, 448, None, None, True), [4, 5, 6, 7]),
        jmp((p + "_zs1")),
        label((p + "_zf1"))
    )
    a4 = xa_asm(
        xa_aead_zghash_part(a3, nr, 960, 448, True, True, True),
        jmp((p + "_zx")),
        label((p + "_zf2")),
        cmp_ri(1, 176),
        jcc("b", (p + "_zf2p"))
    )
    a4b = xa_asm(
        xa_aead_gcm_ztail11_stitched(a4, nr, p, xa_aead_zghash_part(None, nr, 960, 448, None, None, True)),
        label((p + "_zf2p"))
    )
    a5 = xa_asm(
        xa_aead_zghash_part(a4b, nr, 960, 448, None, None, True),
        jmp((p + "_zx")),
        label((p + "_zo")),
        cmp_ri(1, 512),
        jcc("b", (p + "_zo1"))
    )
    a6 = xa_aead_zstep(xa_aead_zld4(a5), nr, xa_aead_zghash_part(None, nr, 1216, 704, True, True, None), [0, 1, 2, 3])
    a7 = xa_asm(
        xa_aead_zstep(xa_aead_zld4(a6), nr, xa_aead_zghash_part(None, nr, 960, 448, None, None, True), [0, 1, 2, 3]),
        jmp((p + "_zo")),
        label((p + "_zo1")),
        cmp_ri(1, 256),
        jcc("b", (p + "_zx"))
    )
    a8 = xa_aead_zstep(xa_aead_zld4(a7), nr, xa_aead_zghash_part(None, nr, 960, 448, True, True, True), [0, 1, 2, 3])
    return xa_asm(
        xa_aead_zexit(xa_aead_gcm_ztail(xa_asm(a8, label((p + "_zx"))), nr, p)),
        label((p + "_z_skip"))
    )

# Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
# On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
# local
def xa_aead_gcm_bulk4_onto(acc, nr, p):
    a0 = xa_asm(
        acc,
        label((p + "_bulk4")),
        cmp_ri(1, 64),
        jcc("b", (p + "_bulk1")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6),
        paddd_xx(11, 12),
        movdqa_xx(1, 11),
        pshufb_xx(1, 6),
        paddd_xx(11, 12),
        movdqa_xx(2, 11),
        pshufb_xx(2, 6),
        paddd_xx(11, 12),
        movdqa_xx(3, 11),
        pshufb_xx(3, 6)
    )
    a1 = xa_aead_enc4(a0, nr)
    a2 = xa_asm(
        a1,
        movdqu_xm(4, 6, 0),
        movdqu_xm(5, 6, 16),
        pxor_xx(0, 4),
        pxor_xx(1, 5),
        movdqu_mx(2, 0, 0),
        movdqu_mx(2, 16, 1),
        movdqu_xm(12, 6, 32),
        movdqu_xm(13, 6, 48),
        pxor_xx(2, 12),
        pxor_xx(3, 13),
        movdqu_mx(2, 32, 2),
        movdqu_mx(2, 48, 3),
        cmp_ri(9, 0),
        jcc("e", (p + "_bulk4_h")),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 12),
        movdqa_xx(3, 13),
        label((p + "_bulk4_h"))
    )
    a3 = xa_aead_ghash4(a2)
    return xa_asm(a3, add_ri(6, 64), add_ri(2, 64), sub_ri(1, 64), jmp((p + "_bulk4")))

# Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
# ciphertext it writes, open the ciphertext it reads).
# local
def xa_aead_gcm_tail_onto(acc, nr, p):
    a0 = xa_asm(
        acc,
        label((p + "_bulk1")),
        cmp_ri(1, 16),
        jcc("b", (p + "_rem")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    )
    a1 = xa_aead_enc1(a0, 0, nr)
    a2 = xa_asm(
        a1,
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(2, 0, 0),
        cmp_ri(9, 0),
        jcc("e", (p + "_bulk1_h")),
        movdqa_xx(0, 4),
        label((p + "_bulk1_h"))
    )
    a3 = xa_aead_ghash_block(a2, 0)
    a4 = xa_asm(
        a3,
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(1, 16),
        jmp((p + "_bulk1")),
        label((p + "_rem")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(1, 0),
        jcc("ne", (p + "_rem_go")),
        cmp_ri(9, 0),
        jcc("ne", (p + "_payload_done")),
        cmp_ri(0, 0),
        jcc("e", (p + "_payload_done")),
        label((p + "_rem_go")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    )
    a5 = xa_aead_enc1(a4, 0, nr)
    a6 = xa_asm(
        a5,
        movdqu_mx(4, 256, 0),
        pxor_xx(1, 1),
        movdqu_mx(4, 288, 1),
        xor_rr(10, 10),
        cmp_ri(1, 0),
        jcc("e", (p + "_rem_tail")),
        label((p + "_rem_lp")),
        movzx_rm8(0, 6, 0),
        mov_rr(11, 4),
        add_ri(11, 256),
        add_rr(11, 10),
        movzx_rm8(8, 11, 0),
        xor_rr(8, 0),
        mov_mr8(2, 0, 8),
        cmp_ri(9, 0),
        cmovcc("ne", 8, 0),
        mov_rr(11, 4),
        add_ri(11, 288),
        add_rr(11, 10),
        mov_mr8(11, 0, 8),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(10, 1),
        cmp_rr(10, 1),
        jcc("b", (p + "_rem_lp")),
        label((p + "_rem_tail")),
        cmp_ri(9, 0),
        jcc("ne", (p + "_rem_gh")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(0, 0),
        jcc("e", (p + "_rem_gh")),
        and_ri(0, 255),
        mov_rr(11, 4),
        add_ri(11, 256),
        add_rr(11, 10),
        movzx_rm8(8, 11, 0),
        xor_rr(8, 0),
        mov_mr8(2, 0, 8),
        mov_rr(11, 4),
        add_ri(11, 288),
        add_rr(11, 10),
        mov_mr8(11, 0, 8),
        label((p + "_rem_gh")),
        movdqu_xm(0, 4, 288)
    )
    return xa_aead_ghash_block(a6, 0)

# Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
# Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
# local
def xa_aead_gcm_j0_onto(acc, p):
    a0 = xa_asm(
        acc,
        mov_rm(6, 8, 8),
        mov_rm(1, 8, 80),
        cmp_ri(1, 12),
        jcc("ne", (p + "_j0_iv")),
        mov_rm(0, 6, 0),
        mov_mr(4, 256, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 264, 0),
        mov_ri(0, 16777216),
        mov_mr32(4, 268, 0),
        movdqu_xm(11, 4, 256),
        jmp((p + "_j0_done")),
        label((p + "_j0_iv")),
        pxor_xx(10, 10),
        label((p + "_iv_lp")),
        cmp_ri(1, 16),
        jcc("b", (p + "_iv_rem")),
        movdqu_xm(0, 6, 0)
    )
    a1 = xa_aead_ghash_block(a0, 0)
    a2 = xa_asm(
        a1,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp((p + "_iv_lp")),
        label((p + "_iv_rem")),
        cmp_ri(1, 0),
        jcc("e", (p + "_iv_len"))
    )
    a3 = xa_asm(
        xa_aead_ghash_partial(a2, (p + "_iv"), None),
        label((p + "_iv_len")),
        mov_rm(0, 8, 80),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        xor_rr(0, 0),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    )
    a4 = xa_aead_ghash_mul(a3)
    return xa_asm(a4, movdqa_xx(11, 10), pshufb_xx(11, 6), label((p + "_j0_done")))

# Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
# 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
# local
def xa_aead_gcm_key_setup(acc, nr, p):
    a0 = xa_aead_load_xmm128(xa_aead_load_xmm128(xa_aead_store_u32s(acc, 0, 304, [1, 0, 0, 0]), 6, 0, 256, [202182159, 134810123, 67438087, 66051]), 7, 0, 256, [0, 3254779904, 0, 0])
    a1 = xa_asm(
        a0,
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 96),
        cmp_ri(0, 2),
        jcc("e", (p + "_chit")),
        mov_rm(7, 8, 0)
    )
    a2 = xa_aead_enc1(xa_asm(xa_aead_expand_onto(a1, nr), pxor_xx(8, 8)), 8, nr)
    a3 = xa_aead_vaes_setup(xa_asm(
        xa_aead_gcm_hpowers_onto(xa_aead_ghash_init_h(xa_asm(a2, pshufb_xx(8, 6)))),
        mov_rm(8, 4, 272)
    ), nr, p)
    a4 = xa_asm(a3, mov_rm(0, 8, 96), cmp_ri(0, 1), jcc("ne", (p + "_sj0")), mov_rm(10, 8, 88))
    a5 = xa_aead_gcm_copy16(xa_aead_gcm_copy16(a4, 10, 64, 4, 0, (nr + 1)), 10, 320, 4, 320, 8)
    a6 = xa_asm(
        a5,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("ne", (p + "_cmz")),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", (p + "_sj0"))
    )
    a7 = xa_asm(
        xa_aead_gcm_copy16(a6, 10, 1472, 4, 928, 8),
        jmp((p + "_sj0")),
        label((p + "_cmz")),
        vzeroupper(),
        movdqu_mx(4, 1536, 6),
        movdqu_mx(4, 256, 7)
    )
    a8 = xa_aead_gcm_zhpow_to(xa_aead_zst(xa_aead_zbcast(a7, 12, 256), 4, 1472, 12), 10)
    a9 = xa_asm(
        a8,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384),
        jmp((p + "_sj0")),
        label((p + "_chit")),
        mov_rm(10, 8, 88)
    )
    a10 = xa_asm(
        xa_aead_gcm_copy16(a9, 4, 0, 10, 64, (nr + 1)),
        movdqu_xm(8, 10, 320),
        movdqu_xm(9, 10, 384),
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", (p + "_ch4")),
        mov_rm(0, 8, 40),
        cmp_ri(0, 256),
        jcc("b", (p + "_ch4")),
        movdqu_mx(4, 320, 8),
        movdqu_mx(4, 384, 9),
        jmp((p + "_sj0")),
        label((p + "_ch4"))
    )
    a11 = xa_asm(
        xa_aead_gcm_copy16(a10, 4, 320, 10, 320, 8),
        mov_rm(0, 8, 72),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", (p + "_sj0"))
    )
    return xa_asm(
        xa_aead_vaes_frame_tail(xa_aead_gcm_copy16(a11, 4, 928, 10, 1472, 8), nr),
        label((p + "_sj0"))
    )

# Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
# then GHASH AAD. Leaves r8 = ctx.
# local
def xa_aead_gcm_setup_onto(acc, nr, p):
    a5 = xa_asm(xa_aead_gcm_j0_onto(xa_aead_gcm_key_setup(acc, nr, p), p), movdqa_xx(0, 11))
    a6 = xa_aead_enc1(a5, 0, nr)
    a7 = xa_asm(
        a6,
        movdqu_mx(4, 240, 0),
        pshufb_xx(11, 6),
        pxor_xx(10, 10),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        label((p + "_aad_lp")),
        cmp_ri(1, 16),
        jcc("b", (p + "_aad_rem")),
        movdqu_xm(0, 6, 0)
    )
    a8 = xa_aead_ghash_block(a7, 0)
    a9 = xa_asm(
        a8,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp((p + "_aad_lp")),
        label((p + "_aad_rem")),
        cmp_ri(1, 0),
        jcc("e", (p + "_aad_done"))
    )
    return xa_asm(xa_aead_ghash_partial(a9, (p + "_aad"), True), label((p + "_aad_done")), mov_rm(8, 4, 272))

# Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
# before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
# zmm loop wiped zmm16..zmm31).
# local
def xa_aead_gcm_wipe(acc):
    return xa_aead_zero_xmms(xa_aead_wipe16(xa_asm(acc, pxor_xx(1, 1)), 0, 92), 0)

# Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
# (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
# local
def xa_aead_gcm_wipe_any(acc, p):
    a0 = xa_asm(acc, mov_rm(9, 8, 72), test_ri(9, 64), jcc("e", (p + "_wsse")))
    return xa_asm(
        xa_aead_gcm_wipe(xa_asm(
            xa_aead_vzeroall(xa_aead_zwipe_frame(xa_aead_zxor(a0, 0, 0, 0), 0, 23)),
            jmp((p + "_wdone")),
            label((p + "_wsse"))
        )),
        label((p + "_wdone"))
    )

# Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`.
# local
def xa_aead_zwipe_frame(acc, off, n):
    if al_num_eq(n, 0):
        return acc
    else:
        return xa_aead_zwipe_frame(xa_aead_zst(acc, 4, off, 0), (off + 64), (n - 1))

# Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
# writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
# on mismatch. Return 1 on success, 0 on tag mismatch.
# local
def xa_rt_aead_gcm_onto(acc, nr, name, p):
    a0 = xa_asm(acc, label(name), sub_ri(4, 1600), mov_mr(4, 272, 7))
    a11 = xa_asm(
        xa_aead_gcm_setup_onto(a0, nr, p),
        mov_rm(8, 4, 272),
        mov_rm(6, 8, 32),
        mov_rm(1, 8, 40),
        mov_rm(2, 8, 48),
        mov_rm(9, 8, 64)
    )
    a13 = xa_aead_gcm_tail_onto(xa_aead_gcm_bulk4_onto(xa_aead_vaes_ctr(xa_aead_zaes_ctr(a11, nr, p), nr, p), nr, p), nr, p)
    a14 = xa_asm(
        a13,
        label((p + "_payload_done")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 40),
        cmp_ri(9, 0),
        jcc("ne", (p + "_len_nt")),
        mov_rm(10, 8, 104),
        cmp_ri(10, 0),
        jcc("e", (p + "_len_nt")),
        add_ri(0, 1),
        label((p + "_len_nt")),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        mov_rm(0, 8, 24),
        shl_ri(0, 3),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    )
    a15 = xa_aead_ghash_mul(a14)
    a16 = xa_asm(
        a15,
        pshufb_xx(10, 6),
        movdqu_xm(0, 4, 240),
        pxor_xx(10, 0),
        mov_rm(2, 8, 56),
        cmp_ri(9, 0),
        jcc("e", (p + "_store_tag")),
        movdqu_xm(0, 2, 0),
        pxor_xx(10, 0),
        movdqu_mx(4, 256, 10),
        mov_rm(0, 4, 256),
        mov_rm(2, 4, 264),
        or_rr(0, 2),
        jcc("e", (p + "_success")),
        mov_rm(1, 8, 40),
        mov_rm(7, 8, 48),
        xor_rr(0, 0),
        ascii(xa_md_bytes_loop([243, 170], None)),
        xor_rr(0, 0),
        jmp((p + "_exit")),
        label((p + "_store_tag")),
        movdqu_mx(2, 0, 10),
        label((p + "_success")),
        mov_ri(0, 1),
        label((p + "_exit")),
        mov_rm(8, 4, 272)
    )
    return xa_asm(xa_aead_gcm_wipe_any(a16, p), add_ri(4, 1600), ret())

# Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds).
# local
def xa_rt_aead_gcm128_onto(acc):
    return xa_rt_aead_gcm_onto(acc, 10, "rt_aead_aes128_gcm_hw", ".Lgcm")

# Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds).
# local
def xa_rt_aead_gcm256_onto(acc):
    return xa_rt_aead_gcm_onto(acc, 14, "rt_aead_aes256_gcm_hw", ".Lg256")

# Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
# else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
# local
def xa_aead_poly_head(acc, base, disp, bmi2):
    a0 = xa_aead_adc_ri8(xa_aead_adcq_m(xa_aead_addq_m(acc, 14, base, disp), 3, base, (disp + 8)), 5, 1)
    if al_truthy(bmi2):
        a1 = xa_aead_mulx_m(xa_aead_mulx(xa_asm(a0, mov_rr(2, 14)), 8, 14, 11), 10, 9, 4, 920)
        a2 = xa_aead_mulx_m(xa_asm(a1, mov_rr(2, 3)), 3, 0, 4, 928)
        return xa_asm(xa_aead_mulx(xa_asm(a2, add_rr(14, 0), adc_rr(8, 3)), 3, 0, 11), add_rr(9, 0), adc_rr(10, 3))
    else:
        a1 = xa_asm(
            xa_aead_ldq(a0, 0, 4, 920),
            mul_r(14),
            mov_rr(9, 0),
            mov_rr(10, 2),
            mov_rr(0, 11),
            mul_r(14),
            mov_rr(14, 0),
            mov_rr(8, 2),
            mov_rr(0, 11),
            mul_r(3),
            add_rr(9, 0),
            adc_rr(10, 2)
        )
        return xa_asm(xa_aead_ldq(a1, 0, 4, 928), mul_r(3), add_rr(14, 0), adc_rr(8, 2))

# Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
# `[base + disp]` (clobbers rax, rdx, r8..r10).
# local
def xa_aead_poly_blk(acc, base, disp, bmi2):
    a0 = xa_aead_adc_ri8(xa_asm(
        xa_aead_imulq_m(xa_asm(xa_aead_poly_head(acc, base, disp, bmi2), mov_rr(3, 5)), 3, 4, 928),
        add_rr(9, 3),
        mov_rr(3, 8)
    ), 10, 0)
    return xa_aead_adc_ri8(xa_aead_adc_ri8(xa_asm(
        a0,
        imul_rr(5, 11),
        add_rr(3, 9),
        mov_ri(0, -4),
        adc_rr(10, 5),
        and_rr(0, 10),
        mov_rr(5, 10),
        shr_ri(10, 2),
        and_ri(5, 3),
        add_rr(0, 10),
        add_rr(14, 0)
    ), 3, 0), 5, 0)

# Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
# `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
# label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
# local
def xa_aead_poly_buf(acc, p):
    a0 = xa_asm(acc, label((p + "_16")), cmp_ri(6, 16), jcc("b", (p + "_rem")))
    a1 = xa_asm(
        xa_aead_poly_blk(a0, 1, 0, None),
        add_ri(1, 16),
        sub_ri(6, 16),
        jmp((p + "_16")),
        label((p + "_rem")),
        cmp_ri(6, 0),
        jcc("e", (p + "_done")),
        xor_rr(0, 0)
    )
    a2 = xa_asm(
        xa_aead_stq(xa_aead_stq(a1, 4, 896, 0), 4, 904, 0),
        xor_rr(7, 7),
        label((p + "_cp")),
        movzx_rm8(0, 1, 0),
        mov_rr(8, 4),
        add_ri(8, 896),
        add_rr(8, 7),
        mov_mr8(8, 0, 0),
        add_ri(1, 1),
        add_ri(7, 1),
        cmp_rr(7, 6),
        jcc("b", (p + "_cp"))
    )
    return xa_asm(xa_aead_poly_blk(a2, 4, 896, None), label((p + "_done")))

# Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`.
# local
def xa_aead_yrot(acc, b, tmp, n, v512):
    if al_truthy(v512):
        return xa_aead_vprold(acc, b, b, n)
    else:
        return xa_aead_vpor(xa_aead_vpslld(xa_aead_vpsrld(acc, tmp, b, (32 - n)), b, b, n), b, b, tmp)

# Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
# at `[rsp + moff]` (224 for 16, 256 for 8).
# local
def xa_aead_cc8_ad(acc, moff, v512):
    a0 = xa_asm(
        acc,
        vpaddd_yyy(0, 0, 1),
        vpaddd_yyy(4, 4, 5),
        vpaddd_yyy(8, 8, 9),
        vpaddd_yyy(12, 12, 13),
        vpxor_yyy(3, 3, 0),
        vpxor_yyy(7, 7, 4),
        vpxor_yyy(11, 11, 8),
        vpxor_yyy(15, 15, 12)
    )
    n = (16 if al_num_eq(moff, 224) else 8)
    if al_truthy(v512):
        return xa_aead_vprold(xa_aead_vprold(xa_aead_vprold(xa_aead_vprold(a0, 3, 3, n), 7, 7, n), 11, 11, n), 15, 15, n)
    else:
        return xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(a0, 3, 3, 4, moff), 7, 7, 4, moff), 11, 11, 4, moff), 15, 15, 4, moff)

# Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
# rotate temporaries.
# local
def xa_aead_cc8_cb(acc, n, v512):
    a0 = xa_asm(
        acc,
        vpaddd_yyy(2, 2, 3),
        vpaddd_yyy(6, 6, 7),
        vpaddd_yyy(10, 10, 11),
        vpaddd_yyy(14, 14, 15),
        vpxor_yyy(1, 1, 2),
        vpxor_yyy(5, 5, 6),
        vpxor_yyy(9, 9, 10),
        vpxor_yyy(13, 13, 14)
    )
    if al_truthy(v512):
        return xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(a0, 1, 0, n, True), 5, 0, n, True), 9, 0, n, True), 13, 0, n, True)
    else:
        a1 = xa_aead_yst(xa_aead_yst(a0, 4, 320, 11), 4, 352, 15)
        a2 = xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(a1, 1, 11, n, None), 5, 15, n, None), 9, 11, n, None), 13, 15, n, None)
        return xa_aead_yld(xa_aead_yld(a2, 11, 4, 320), 15, 4, 352)

# Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize).
# local
def xa_aead_cc8_shuf(acc, ib, ic, id):
    a0 = xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(acc, 1, 1, ib), 5, 5, ib), 9, 9, ib), 13, 13, ib)
    a1 = xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(a0, 2, 2, ic), 6, 6, ic), 10, 10, ic), 14, 14, ic)
    return xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(a1, 3, 3, id), 7, 7, id), 11, 11, id), 15, 15, id)

# Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
# `fast`).
# local
def xa_aead_cc8_maybe_poly(acc, poly, disp, fast):
    if al_truthy(poly):
        return xa_aead_poly_blk(acc, 1, disp, fast)
    else:
        return acc

# Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
# `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
# local
def xa_aead_cc8_dround(acc, poly, fast):
    a0 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(acc, 224, fast), 12, fast), poly, 0, fast)
    a1 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(a0, 256, fast), 7, fast), poly, 16, fast)
    a2 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_shuf(a1, 57, 78, 147), 224, fast), 12, fast)
    a3 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_maybe_poly(a2, poly, 32, fast), 256, fast), 7, fast)
    return xa_aead_cc8_shuf(a3, 147, 78, 57)

# Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
# or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
# local
def xa_aead_cc8_out(acc, g, t, ks):
    a = (4 * g)
    b = (a + 1)
    c = (a + 2)
    d = (a + 3)
    off = (128 * g)
    a0 = xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(acc, a, a, 4, 0), b, b, 4, 32), c, c, 4, 64), d, d, 4, (96 + (32 * g)))
    a1 = xa_aead_vperm2i128(xa_aead_vperm2i128(xa_aead_vperm2i128(xa_aead_vperm2i128(a0, t, a, b, 32), a, a, b, 49), b, c, d, 32), c, c, d, 49)
    if al_truthy(ks):
        return xa_aead_yst(xa_aead_yst(xa_aead_yst(xa_aead_yst(a1, 4, (384 + off), t), 4, (416 + off), b), 4, (448 + off), a), 4, (480 + off), c)
    else:
        x0 = xa_aead_yst(xa_aead_ypxor_m(a1, t, t, 6, off), 7, off, t)
        x1 = xa_aead_yst(xa_aead_ypxor_m(x0, b, b, 6, (off + 32)), 7, (off + 32), b)
        x2 = xa_aead_yst(xa_aead_ypxor_m(x1, a, a, 6, (off + 64)), 7, (off + 64), a)
        return xa_aead_yst(xa_aead_ypxor_m(x2, c, c, 6, (off + 96)), 7, (off + 96), c)

# Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0).
# local
def xa_aead_cc8_step_ctrs(acc, off):
    if (off > 192):
        return acc
    else:
        return xa_aead_cc8_step_ctrs(xa_aead_yst(xa_aead_ypaddd_m(xa_aead_yld(acc, 0, 4, off), 0, 0, 4, 288), 4, off, 0), (off + 32))

# Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
# `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
# local
def xa_aead_cc8_batch(acc, p, poly, ks, fast):
    a4 = xa_aead_cc8_dround(xa_asm(xa_aead_stq(xa_asm(xa_aead_cc8_ld(acc), mov_ri(0, 10)), 4, 960, 0), label((p + "_rnd"))), poly, fast)
    a5 = xa_aead_stq(xa_asm(xa_aead_ldq((xa_asm(a4, add_ri(1, 48)) if al_truthy(poly) else a4), 0, 4, 960), sub_ri(0, 1)), 4, 960, 0)
    a6 = xa_asm(a5, jcc("ne", (p + "_rnd")))
    return xa_aead_cc8_fin((
        xa_asm(xa_aead_poly_blk(xa_aead_poly_blk(a6, 1, 0, fast), 1, 16, fast), add_ri(1, 32))
        if al_truthy(poly)
        else a6
    ), ks)

# Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15.
# local
def xa_aead_cc8_ld(acc):
    a0 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(acc, 0, 4, 0), 1, 4, 32), 2, 4, 64), 3, 4, 96)
    a1 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a0, 4, 4, 0), 5, 4, 32), 6, 4, 64), 7, 4, 128)
    a2 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a1, 8, 4, 0), 9, 4, 32), 10, 4, 64), 11, 4, 160)
    return xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a2, 12, 4, 0), 13, 4, 32), 14, 4, 64), 15, 4, 192)

# Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks.
# local
def xa_aead_cc8_fin(acc, ks):
    a8 = xa_aead_cc8_out(xa_aead_cc8_out(xa_aead_cc8_out(xa_aead_yst(acc, 4, 320, 15), 0, 15, ks), 1, 15, ks), 2, 15, ks)
    return xa_aead_cc8_step_ctrs(xa_aead_cc8_out(xa_aead_yld(a8, 15, 4, 320), 3, 0, ks), 96)

# Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
# pad s at `[rsp + 936..951]`, and h = 0.
# local
def xa_aead_cc8_poly_key(acc, off):
    a0 = xa_aead_ldq(acc, 11, 4, off)
    a1 = xa_aead_ldq(xa_asm(a0, mov_ri(8, 1152921487695413247), and_rr(11, 8)), 9, 4, (off + 8))
    a2 = xa_aead_stq(xa_asm(a1, mov_ri(8, 1152921487695413244), and_rr(9, 8)), 4, 920, 9)
    a3 = xa_aead_stq(xa_asm(a2, mov_rr(10, 9), shr_ri(10, 2), add_rr(10, 9)), 4, 928, 10)
    a4 = xa_aead_stq(xa_aead_ldq(xa_aead_stq(xa_aead_ldq(a3, 8, 4, (off + 16)), 4, 936, 8), 8, 4, (off + 24)), 4, 944, 8)
    return xa_asm(a4, xor_rr(14, 14), xor_rr(3, 3), xor_rr(5, 5))

# Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
# `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
# falls through (`.Lcc_mb`).
# local
def xa_aead_cc8_setup(acc):
    a0 = xa_aead_stq(xa_asm(acc, label("rt_aead_chacha20_avx2"), push(3), push(5), push(14), sub_ri(4, 2272)), 4, 912, 7)
    a1 = xa_aead_store_u32s(a0, 0, 0, [1634760805, 857760878, 2036477234, 1797285236, 1634760805, 857760878, 2036477234, 1797285236])
    a2 = xa_aead_ybcast_m(xa_aead_ldq(a1, 0, 7, 0), 0, 0, 0)
    a3 = xa_aead_yst(xa_aead_ybcast_m(xa_aead_yst(a2, 4, 32, 0), 0, 0, 16), 4, 64, 0)
    a4 = xa_asm(
        xa_aead_ldq(a3, 6, 7, 8),
        mov_ri(0, 1),
        mov_mr32(4, 896, 0),
        mov_rm32(0, 6, 0),
        mov_mr32(4, 900, 0),
        mov_rm32(0, 6, 4),
        mov_mr32(4, 904, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 908, 0)
    )
    a5 = xa_aead_ypaddd_m(xa_aead_store_u32s(xa_aead_ybcast_m(a4, 0, 4, 896), 0, 320, [0, 0, 0, 0, 1, 0, 0, 0]), 0, 0, 4, 320)
    a6 = xa_aead_store_u32s(xa_aead_yst(a5, 4, 96, 0), 0, 320, [2, 0, 0, 0, 2, 0, 0, 0])
    a7 = xa_aead_yst(xa_aead_ypaddd_m(xa_aead_yst(xa_aead_ypaddd_m(a6, 0, 0, 4, 320), 4, 128, 0), 0, 0, 4, 320), 4, 160, 0)
    a8 = xa_aead_yst(xa_aead_ypaddd_m(a7, 0, 0, 4, 320), 4, 192, 0)
    a9 = xa_aead_store_u32s(a8, 0, 224, [16777986, 84150022, 151522058, 218894094, 16777986, 84150022, 151522058, 218894094])
    a10 = xa_aead_store_u32s(a9, 0, 256, [33619971, 100992007, 168364043, 235736079, 33619971, 100992007, 168364043, 235736079])
    return xa_asm(
        xa_aead_ldq(xa_aead_store_u32s(a10, 0, 288, [8, 0, 0, 0, 8, 0, 0, 0]), 8, 7, 40),
        cmp_ri(8, 448),
        jcc("be", ".Lcc_small"),
        cmp_ri(8, 512),
        jcc("ae", ".Lcc_vg")
    )

# in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
# (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
# local
def xa_aead_cc8_small(acc):
    a0 = xa_aead_cc8_batch(xa_asm(acc, label(".Lcc_small"), mov_ri(0, 0), mov_mr32(4, 208, 0)), ".Lcc_bs", None, True, None)
    return xa_asm(
        xa_aead_ldq(xa_aead_cc8_aad(xa_aead_cc8_poly_key(a0, 832), ".Lcc_saad"), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest"),
        jmp(".Lcc_tgo")
    )

# Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
# out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
# local
def xa_aead_cc8_aad(acc, p):
    return xa_aead_cc8_io(xa_aead_poly_buf(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 7, 4, 912), 1, 7, 16), 6, 7, 24), p))

# Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above).
# local
def xa_aead_cc8_io(acc):
    a2 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 0, 4, 912), 6, 0, 32), 7, 0, 48), 8, 0, 40)
    a3 = xa_aead_ldq(xa_asm(xa_aead_stq(a2, 4, 952, 8), mov_rr(1, 7)), 8, 0, 64)
    return xa_aead_stq(xa_asm(a3, test_rr(8, 8), cmovcc("ne", 1, 6)), 4, 968, 1)

# Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`.
# local
def xa_aead_cc8_advance(acc):
    return xa_aead_stq(xa_asm(xa_aead_ldq(xa_asm(acc, add_ri(6, 512), add_ri(7, 512)), 0, 4, 952), sub_ri(0, 512)), 4, 952, 0)

# Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
# (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
# local
def xa_aead_cc8_bulk(acc, p, fast):
    a2 = xa_asm(
        xa_aead_ldq(xa_asm(acc, label((p + "_loop"))), 0, 4, 952),
        cmp_ri(0, 512),
        jcc("b", ".Lcc_tail")
    )
    return xa_asm(
        xa_aead_cc8_advance(xa_aead_cc8_batch(a2, (p + "_b1"), True, None, fast)),
        jmp((p + "_loop"))
    )

# Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
# ciphertext hash from rcx to the end, and the length block.
# local
def xa_aead_cc8_tail(acc):
    a0 = xa_asm(
        xa_aead_ldq(xa_asm(acc, label(".Lcc_tail")), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest")
    )
    a2 = xa_simd_ks_tail(
        xa_aead_cc8_batch(a0, ".Lcc_bt", None, True, None),
        ".Lcc_txor",
        952,
        384,
        ".Lcc_hrest"
    )
    a3 = xa_aead_ldq(xa_aead_addq_m(xa_aead_ldq(xa_aead_ldq(a2, 0, 4, 912), 6, 0, 40), 6, 4, 968), 0, 4, 912)
    a4 = xa_aead_poly_buf(xa_asm(a3, sub_rr(6, 1)), ".Lcc_ct")
    a5 = xa_aead_ldq(xa_aead_stq(xa_aead_ldq(xa_aead_ldq(a4, 0, 4, 912), 8, 0, 24), 4, 896, 8), 8, 0, 40)
    return xa_aead_poly_blk(xa_aead_stq(a5, 4, 904, 8), 4, 896, None)

# Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
# back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
# local
def xa_aead_cc8_final(acc):
    a0 = xa_aead_adc_ri8(xa_asm(acc, mov_rr(8, 14), add_ri(8, 5), mov_rr(9, 3)), 9, 0)
    a1 = xa_asm(xa_aead_adc_ri8(a0, 5, 0), shr_ri(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9))
    a2 = xa_aead_adcq_m(xa_aead_addq_m(a1, 14, 4, 936), 3, 4, 944)
    a3 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a2, 0, 4, 912), 2, 0, 56), 8, 0, 64)
    a4 = xa_asm(
        xa_aead_stq(xa_aead_stq(xa_asm(a3, test_rr(8, 8), jcc("ne", ".Lcc_chk")), 2, 0, 14), 2, 8, 3),
        mov_ri(8, 1),
        jmp(".Lcc_exit"),
        label(".Lcc_chk")
    )
    a5 = xa_asm(
        xa_aead_xorq_m(xa_aead_xorq_m(a4, 14, 2, 0), 3, 2, 8),
        xor_rr(8, 8),
        or_rr(14, 3),
        jcc("e", ".Lcc_dec")
    )
    a7 = xa_aead_wipe_frame(xa_asm(a5, label(".Lcc_exit"), vpxor_yyy(0, 0, 0)), 0, 31)
    return xa_asm(
        xa_aead_vzeroall(a7),
        mov_rr(0, 8),
        xor_rr(11, 11),
        xor_rr(10, 10),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(2, 2),
        xor_rr(1, 1),
        xor_rr(6, 6),
        xor_rr(7, 7),
        add_ri(4, 2272),
        pop(14),
        pop(5),
        pop(3),
        ret()
    )

# Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
# local
def xa_rt_aead_chacha20_onto(acc):
    a0 = xa_simd_cc8_mid(xa_aead_cc8_setup(acc))
    return xa_simd_cc8_dec(xa_simd_cc8_vg(xa_aead_cc8_small(xa_aead_cc8_final(xa_aead_cc8_tail(xa_aead_cc8_bulk(xa_aead_cc8_bulk(a0, ".Lcz", True), ".Lcc", None))))))

# Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags).
# local
def xa_aead_rorx(acc, dst, src, imm):
    return xa_aead_emit_bytes(acc, [
        196,
        ((0 if (dst >= 8) else 128) + 64 + (0 if (src >= 8) else 32) + 3),
        251,
        240,
        xa_md_modrm(dst, src),
        imm
    ])

# Emit BMI1 `andn dst, a, b` (dst = ~a & b).
# local
def xa_aead_andn(acc, dst, a, b):
    return xa_aead_emit_bytes(acc, [
        196,
        ((0 if (dst >= 8) else 128) + 64 + (0 if (b >= 8) else 32) + 2),
        (128 + ((15 - a) * 8)),
        242,
        xa_md_modrm(dst, b)
    ])

# Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`.
# local
def xa_aead_xshq(acc, ext, dst, src, imm):
    return xa_aead_vx(acc, 0, 1, 1, dst, 115, ext, src, imm)

# Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`.
# local
def xa_aead_xpaddq(acc, dst, a, b):
    return xa_aead_vx(acc, 0, 1, 1, a, 212, dst, b, -1)

# Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`).
# local
def xa_aead_xrotr_acc(acc, t, u, x, r):
    return xa_aead_xvpxor(xa_aead_xvpxor(xa_aead_xshq(xa_aead_xshq(acc, 2, u, x, r), 6, 12, x, (64 - r)), t, t, u), t, t, 12)

# Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1.
# local
def xa_aead_xsigma(acc, t, u, x, r1, r2, s):
    return xa_aead_xrotr_acc(xa_aead_xrotr_acc(xa_aead_xshq(acc, 2, t, x, s), t, u, x, r1), t, u, x, r2)

# Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
# W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
# local
def xa_aead_sha512_xsched(acc, s):
    j = (s % 8)
    x0 = j
    x1 = ((j + 1) % 8)
    x4 = ((j + 4) % 8)
    x5 = ((j + 5) % 8)
    x7 = ((j + 7) % 8)
    a0 = xa_aead_vx(xa_aead_vx(acc, 0, 1, 3, x1, 15, 8, x0, 8), 0, 1, 3, x5, 15, 9, x4, 8)
    a1 = xa_aead_xsigma(xa_aead_xsigma(a0, 10, 11, 8, 1, 8, 7), 8, 11, x7, 19, 61, 6)
    a2 = xa_aead_xpaddq(xa_aead_xpaddq(xa_aead_xpaddq(a1, x0, x0, 10), x0, x0, 9), x0, x0, 8)
    return xa_aead_vxm(xa_aead_vxm(a2, 0, 1, 1, x0, 212, 9, 4, (832 + (16 * s)), -1), 0, 2, 1, 0, 127, 9, 4, (128 + (16 * s)), -1)

# Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127].
# local
def xa_aead_sha512_xload(acc, i):
    if (i > 7):
        return acc
    else:
        a0 = xa_aead_vxm(xa_aead_vxm(acc, 0, 2, 1, 0, 111, i, 6, (16 * i), -1), 0, 1, 2, i, 0, i, 4, 640, -1)
        a1 = xa_aead_vxm(xa_aead_vxm(a0, 0, 1, 1, i, 212, 9, 4, (704 + (16 * i)), -1), 0, 2, 1, 0, 127, 9, 4, (16 * i), -1)
        return xa_aead_sha512_xload(a1, (i + 1))

# Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
# in `ab` (the two alternate), temporaries r10, r11.
# local
def xa_aead_sha512_round(acc, t, sv, bc, ab):
    a = nth(0, sv)
    b = nth(1, sv)
    c = nth(2, sv)
    d = nth(3, sv)
    e = nth(4, sv)
    f = nth(5, sv)
    g = nth(6, sv)
    h = nth(7, sv)
    a0 = xa_aead_addq_m(xa_aead_rorx(xa_aead_rorx(acc, 10, e, 14), 11, e, 18), h, 4, (8 * t))
    a1 = xa_aead_andn(xa_asm(xa_aead_rorx(xa_asm(a0, xor_rr(10, 11)), 11, e, 41), xor_rr(10, 11)), 11, e, g)
    a2 = xa_asm(
        a1,
        add_rr(10, 11),
        mov_rr(11, e),
        and_rr(11, f),
        add_rr(10, 11),
        add_rr(h, 10),
        add_rr(d, h)
    )
    a3 = xa_asm(
        xa_aead_rorx(xa_asm(xa_aead_rorx(xa_aead_rorx(a2, 10, a, 28), 11, a, 34), xor_rr(10, 11)), 11, a, 39),
        xor_rr(10, 11)
    )
    return xa_asm(
        a3,
        add_rr(h, 10),
        mov_rr(ab, a),
        xor_rr(ab, b),
        and_rr(bc, ab),
        xor_rr(bc, b),
        add_rr(h, bc)
    )

# Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
# accumulator until both are empty.
# local
def xa_aead_interleave(acc, r, v):
    if ((r is None) and (v is None)):
        return acc
    else:
        pr = xa_aead_push_n(acc, r, 2)
        pv = xa_aead_push_n(head(pr), v, 1)
        return xa_aead_interleave(head(pv), tail(pr), tail(pv))

# State register names after one round: (h a b c d e f g).
def xa_aead_sha512_rot(sv):
    return [nth(7, sv), nth(0, sv), nth(1, sv), nth(2, sv), nth(3, sv), nth(4, sv), nth(5, sv), nth(6, sv)]

# Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2.
# local
def xa_aead_sha512_rounds(acc, t, sv, bc, ab):
    if (t > 79):
        return acc
    else:
        r = reverse(xa_aead_sha512_round(xa_aead_sha512_round(None, t, sv, bc, ab), (t + 1), xa_aead_sha512_rot(sv), ab, bc))
        v = (reverse(xa_aead_sha512_xsched(None, al_div(t, 2))) if (t < 64) else None)
        return xa_aead_sha512_rounds(xa_aead_interleave(acc, r, v), (t + 2), xa_aead_sha512_rot(xa_aead_sha512_rot(sv)), bc, ab)

# Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st).
# local
def xa_aead_sha512_addback(acc, regs, i):
    if (regs is None):
        return acc
    else:
        return xa_aead_sha512_addback(xa_aead_gm(acc, [1], head(regs), 14, (8 * i), None), tail(regs), (i + 1))

# Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i.
# local
def xa_aead_sha512_loadst(acc, regs, i):
    if (regs is None):
        return acc
    else:
        return xa_aead_sha512_loadst(xa_aead_ldq(acc, head(regs), 14, (8 * i)), tail(regs), (i + 1))

# Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
# schedule addresses it from rsp while every other GPR holds round state.
# local
def xa_aead_sha512_kcopy(acc, i):
    if (i > 39):
        return acc
    else:
        return xa_aead_sha512_kcopy(xa_asm(acc, movdqu_xm(8, 1, (16 * i)), movdqu_mx(4, (704 + (16 * i)), 8)), (i + 1))

# Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15.
# local
def xa_aead_sha512_wipe(acc):
    return xa_aead_zero_xmms(xa_aead_wipe16(acc, 0, 84), 0)

# Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
# rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
# local
def xa_rt_sha512_blocks_onto(acc):
    sv = [0, 3, 1, 2, 6, 7, 8, 9]
    a0 = xa_aead_sha512_kcopy(xa_asm(acc, label("rt_sha512_blocks_hw"), push(3), push(5), push(14), sub_ri(4, 1344)), 0)
    a1 = xa_aead_stq(xa_aead_stq(xa_aead_stq(xa_aead_stq(a0, 4, 656, 7), 4, 664, 6), 4, 672, 2), 4, 680, 1)
    a2 = xa_aead_store_u32s(a1, 0, 640, [67438087, 66051, 202182159, 134810123])
    a3 = xa_asm(a2, label(".Lsha512_blk"), mov_rm(6, 4, 664))
    a4 = xa_aead_sha512_loadst(xa_asm(xa_aead_sha512_xload(a3, 0), mov_rm(14, 4, 656)), sv, 0)
    a5 = xa_aead_sha512_rounds(xa_asm(a4, mov_rr(5, 3), xor_rr(5, 1)), 0, sv, 5, 14)
    a6 = xa_aead_sha512_addback(xa_asm(a5, mov_rm(14, 4, 656)), sv, 0)
    return xa_asm(
        a6,
        mov_rm(0, 4, 664),
        add_ri(0, 128),
        mov_mr(4, 664, 0),
        mov_rm(0, 4, 672),
        sub_ri(0, 1),
        mov_mr(4, 672, 0),
        jcc("ne", ".Lsha512_blk"),
        pxor_xx(1, 1),
        xa_aead_sha512_wipe,
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(7, 7),
        xor_rr(6, 6),
        xor_rr(2, 2),
        xor_rr(1, 1),
        mov_ri(0, 1),
        add_ri(4, 1344),
        pop(14),
        pop(5),
        pop(3),
        ret()
    )

# Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
# the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
# local
def xa_rt_sha512_probe_onto(acc):
    return xa_asm(
        acc,
        label("rt_sha512_hw_probe"),
        xor_rr(11, 11),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", ".Lshap_cpuid"),
        sub_ri(4, 24),
        mov_ri(0, 1162431553),
        mov_mr32(4, 0, 0),
        mov_ri(0, 1330536270),
        mov_mr32(4, 4, 0),
        mov_ri(0, 1599555679),
        mov_mr32(4, 8, 0),
        mov_ri(0, 1027688531),
        mov_mr32(4, 12, 0),
        label(".Lshap_env_lp"),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", ".Lshap_env_none"),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 16),
        label(".Lshap_env_cmp"),
        cmp_ri(11, 0),
        jcc("e", ".Lshap_env_hit"),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", ".Lshap_env_lp"),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(".Lshap_env_cmp"),
        label(".Lshap_env_hit"),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", ".Lshap_env_chk2"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", ".Lshap_env_lp"),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret(),
        label(".Lshap_env_chk2"),
        cmp_ri(0, 50),
        jcc("ne", ".Lshap_env_lp"),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", ".Lshap_env_lp"),
        mov_ri(11, 1),
        jmp(".Lshap_env_done"),
        label(".Lshap_env_none"),
        xor_rr(11, 11),
        label(".Lshap_env_done"),
        add_ri(4, 24),
        label(".Lshap_cpuid"),
        push(3),
        mov_ri(8, 1),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        and_ri(1, 402653184),
        cmp_ri(1, 402653184),
        jcc("ne", ".Lshap_done"),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(10, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", ".Lshap_done"),
        xor_rr(0, 0),
        xor_rr(1, 1),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lshap_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 3),
        and_ri(3, 264),
        cmp_ri(3, 264),
        jcc("ne", ".Lshap_done"),
        mov_ri(8, 3),
        test_rr(11, 11),
        jcc("ne", ".Lshap_done"),
        and_ri(10, 230),
        cmp_ri(10, 230),
        jcc("ne", ".Lshap_done"),
        mov_ri(0, 3221291040),
        and_rr(9, 0),
        cmp_rr(9, 0),
        jcc("ne", ".Lshap_done"),
        mov_ri(8, 7),
        label(".Lshap_done"),
        pop(3),
        mov_rr(0, 8),
        ret()
    )

# Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2.
# local
def xa_pq_v3(acc, mm, opc, dst, src1, src2, imm):
    return xa_aead_vx(acc, 1, 1, mm, src1, opc, dst, src2, imm)

# Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst.
# local
def xa_pq_vsh(acc, opc, ext, dst, src, imm):
    return xa_aead_vx(acc, 1, 1, 1, dst, opc, ext, src, imm)

# Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`).
# local
def xa_pq_bcast(acc, y, k):
    return xa_aead_vx(xa_aead_vx(xa_asm(acc, mov_ri(0, k)), 0, 1, 1, 0, 110, y, 0, -1), 1, 1, 2, 0, 88, y, y, -1)

# Keccak rho rotation offset of lane i = x + 5y.
def xa_pq_kk_rho(i):
    return nth(
        i,
        [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]
    )

# Theta column parities C[x] into ymm x (x..4) from the state at base register s.
# local
def xa_pq_kk_cols(acc, s, x):
    if (x > 4):
        return acc
    else:
        return xa_pq_kk_cols(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_yld(acc, x, s, (32 * x)), x, x, s, (32 * (x + 5))), x, x, s, (32 * (x + 10))), x, x, s, (32 * (x + 15))), x, x, s, (32 * (x + 20))), s, (x + 1))

# Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch).
# local
def xa_pq_kk_ds(acc, x):
    if (x > 4):
        return acc
    else:
        c1 = ((x + 1) % 5)
        c4 = ((x + 4) % 5)
        return xa_pq_kk_ds(xa_pq_v3(xa_pq_v3(xa_pq_v3(xa_pq_vsh(acc, 115, 2, 10, c1, 63), 1, 212, 11, c1, c1, -1), 1, 235, 10, 10, 11, -1), 1, 239, (5 + x), 10, c4, -1), (x + 1))

# B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
# theta-applied from memory and rotated by rho[i] (ymm10 scratch).
# local
def xa_pq_kk_bload(acc, s, yo, xo):
    xs = (((3 * yo) + xo) % 5)
    i = (xs + (5 * xo))
    r = xa_pq_kk_rho(i)
    a1 = xa_aead_ypxor_m(acc, xo, (5 + xs), s, (32 * i))
    if al_num_eq(r, 0):
        return a1
    else:
        return xa_pq_v3(xa_pq_vsh(xa_pq_vsh(a1, 115, 6, 10, xo, r), 115, 2, xo, xo, (64 - r)), 1, 235, xo, xo, 10, -1)

# Load B[xo..4] of output row yo.
# local
def xa_pq_kk_bloads(acc, s, yo, xo):
    if (xo > 4):
        return acc
    else:
        return xa_pq_kk_bloads(xa_pq_kk_bload(acc, s, yo, xo), s, yo, (xo + 1))

# Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0.
# local
def xa_pq_kk_chi(acc, d, yo, xo):
    if (xo > 4):
        return acc
    else:
        a1 = xa_pq_v3(xa_pq_v3(acc, 1, 223, 10, ((xo + 1) % 5), ((xo + 2) % 5), -1), 1, 239, 10, 10, xo, -1)
        a2 = (xa_pq_v3(a1, 1, 239, 10, 10, 12, -1) if (al_num_eq(yo, 0) and al_num_eq(xo, 0)) else a1)
        return xa_pq_kk_chi(xa_aead_yst(a2, d, (32 * (xo + (5 * yo))), 10), d, yo, (xo + 1))

# Rho, pi, chi and iota for output rows yo..4.
# local
def xa_pq_kk_rows(acc, s, d, yo):
    if (yo > 4):
        return acc
    else:
        return xa_pq_kk_rows(xa_pq_kk_chi(xa_pq_kk_bloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))

# One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant.
# local
def xa_pq_kk_round(acc, s, d):
    a1 = xa_pq_kk_ds(xa_pq_kk_cols(acc, s, 0), 0)
    return xa_pq_kk_rows(xa_asm(xa_aead_vxm(a1, 1, 1, 2, 0, 89, 12, 6, 0, -1), add_ri(6, 8)), s, d, 0)

# Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm.
# local
def xa_rt_keccak4x_onto(acc):
    a0 = xa_asm(acc, label("rt_keccak4x_hw"), sub_ri(4, 800), mov_ri(1, 12), label(".Lk4_loop"))
    a1 = xa_pq_kk_round(xa_pq_kk_round(a0, 7, 4), 4, 7)
    a2 = xa_asm(a1, sub_ri(1, 1), jcc("ne", ".Lk4_loop"))
    a3 = xa_aead_wipe_frame(xa_pq_v3(a2, 1, 239, 0, 0, 0, -1), 0, 25)
    return xa_asm(xa_aead_vzeroall(a3), add_ri(4, 800), mov_ri(0, 1), ret())

# Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12.
# local
def xa_pq_sk_b(x):
    return nth(x, [0, 3, 1, 2, 5])

# Theta column parities C[x..4] into the B registers from the state at base register s.
# local
def xa_pq_sk_cols(acc, s, x):
    if (x > 4):
        return acc
    else:
        c = xa_pq_sk_b(x)
        return xa_pq_sk_cols(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_ldq(acc, c, s, (8 * x)), c, s, (8 * (x + 5))), c, s, (8 * (x + 10))), c, s, (8 * (x + 15))), c, s, (8 * (x + 20))), s, (x + 1))

# Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4.
# local
def xa_pq_sk_ds(acc, x):
    if (x > 4):
        return acc
    else:
        d = (8 + x)
        return xa_pq_sk_ds(xa_asm(
            acc,
            mov_rr(d, xa_pq_sk_b(((x + 1) % 5))),
            ror_ri64(d, 63),
            xor_rr(d, xa_pq_sk_b(((x + 4) % 5)))
        ), (x + 1))

# B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated.
# local
def xa_pq_sk_bloads(acc, s, yo, xo):
    if (xo > 4):
        return acc
    else:
        xs = (((3 * yo) + xo) % 5)
        i = (xs + (5 * xo))
        r = xa_pq_kk_rho(i)
        b = xa_pq_sk_b(xo)
        a1 = xa_asm(xa_aead_ldq(acc, b, s, (8 * i)), xor_rr(b, (8 + xs)))
        return xa_pq_sk_bloads((a1 if al_num_eq(r, 0) else xa_asm(a1, ror_ri64(b, (64 - r)))), s, yo, (xo + 1))

# Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0.
# local
def xa_pq_sk_chi(acc, d, yo, xo):
    if (xo > 4):
        return acc
    else:
        a1 = xa_asm(
            acc,
            mov_rr(13, xa_pq_sk_b(((xo + 1) % 5))),
            not_r(13),
            and_rr(13, xa_pq_sk_b(((xo + 2) % 5))),
            xor_rr(13, xa_pq_sk_b(xo))
        )
        a2 = (xa_aead_xorq_m(a1, 13, 6, 0) if (al_num_eq(yo, 0) and al_num_eq(xo, 0)) else a1)
        return xa_pq_sk_chi(xa_aead_stq(a2, d, (8 * (xo + (5 * yo))), 13), d, yo, (xo + 1))

# Rho, pi, chi and iota for output rows yo..4.
# local
def xa_pq_sk_rows(acc, s, d, yo):
    if (yo > 4):
        return acc
    else:
        return xa_pq_sk_rows(xa_pq_sk_chi(xa_pq_sk_bloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))

# One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant.
# local
def xa_pq_sk_round(acc, s, d):
    return xa_asm(xa_pq_sk_rows(xa_pq_sk_ds(xa_pq_sk_cols(acc, s, 0), 0), s, d, 0), add_ri(6, 8))

# Store rax (zero) over the 25 frame lanes i..24.
# local
def xa_pq_sk_wipe(acc, i):
    if (i > 24):
        return acc
    else:
        return xa_pq_sk_wipe(xa_aead_stq(acc, 4, (8 * i), 0), (i + 1))

# Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
# two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
# local
def xa_rt_keccak1x_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_keccak1x_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 200),
        mov_ri(15, 12),
        label(".Lk1_loop")
    )
    a1 = xa_pq_sk_round(xa_pq_sk_round(a0, 7, 4), 4, 7)
    a2 = xa_pq_sk_wipe(xa_asm(a1, sub_ri(15, 1), jcc("ne", ".Lk1_loop"), xor_rr(0, 0)), 0)
    return xa_asm(
        a2,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        add_ri(4, 200),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        mov_ri(0, 1),
        ret()
    )

# ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t).
# local
def xa_pq_dmont(acc, r, t):
    return xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_v3(acc, 2, 40, t, r, 14, -1), 2, 40, t, t, 15, -1), 1, 251, r, r, t, -1), 115, 2, r, r, 32)

# ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t).
# local
def xa_pq_dred(acc, r, t):
    return xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_v3(acc, 1, 254, t, r, 13, -1), 114, 4, t, t, 23), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1)

# ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t).
# local
def xa_pq_kmont(acc, r, t):
    return xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_vsh(xa_pq_v3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1), 114, 4, r, r, 16)

# ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t).
# local
def xa_pq_kbarrett(acc, r, t):
    return xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_pq_v3(acc, 2, 64, t, r, 12, -1), 1, 254, t, t, 13, -1), 114, 4, t, t, 26), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1)

# Sign-extend the low dword of every qword of ymm r (scratch t).
# local
def xa_pq_fix(acc, r, t):
    return xa_pq_v3(xa_aead_vx(xa_pq_vsh(acc, 114, 4, t, r, 31), 1, 1, 1, 0, 112, t, t, 160), 3, 2, r, r, t, 170)

# One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
# bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
# Barrett on the sum.
# local
def xa_pq_bf(acc, bf):
    if al_num_eq(bf, 0):
        return xa_pq_dred(xa_pq_dred(xa_pq_v3(xa_pq_v3(xa_pq_dmont(xa_pq_v3(acc, 2, 40, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1), 1, 250, 4, 0, 1, -1), 3, 2), 4, 5)
    elif al_num_eq(bf, 1):
        return xa_pq_dmont(xa_pq_v3(xa_pq_v3(xa_pq_dred(xa_pq_v3(acc, 1, 254, 3, 0, 1, -1), 3, 2), 1, 250, 4, 0, 1, -1), 2, 40, 4, 11, 4, -1), 4, 5)
    elif al_num_eq(bf, 2):
        return xa_pq_v3(xa_pq_v3(xa_pq_kmont(xa_pq_v3(acc, 2, 64, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1), 1, 250, 4, 0, 1, -1)
    else:
        a1 = xa_pq_v3(acc, 1, 254, 3, 0, 1, -1)
        return xa_pq_kmont(xa_pq_v3(xa_pq_v3((xa_pq_kbarrett(a1, 3, 2) if al_num_eq(bf, 4) else a1), 1, 250, 4, 1, 0, -1), 2, 64, 4, 11, 4, -1), 4, 5)

# Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse).
# local
def xa_pq_zstep(acc, dz):
    if (dz < 0):
        return xa_asm(acc, sub_ri(9, (0 - dz)))
    else:
        return xa_asm(acc, add_ri(9, dz))

# One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
# ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
# local
def xa_pq_ntt_layer(acc, lbl, s, dz, neg, bf):
    a0 = xa_asm(acc, mov_rr(8, 7), mov_ri(10, al_div(128, s)), label((lbl + "b")))
    a1 = xa_aead_vxm(a0, 1, 1, 2, 0, 88, 11, 9, 0, -1)
    a2 = xa_pq_zstep((xa_pq_v3(a1, 1, 250, 11, 10, 11, -1) if al_truthy(neg) else a1), dz)
    a3 = xa_asm(a2, mov_rr(0, 8), mov_ri(11, al_div(s, 4)), label((lbl + "i")))
    a4 = xa_pq_bf(xa_aead_yld(xa_aead_yld(a3, 0, 0, 0), 1, 0, (8 * s)), bf)
    a5 = xa_aead_yst(xa_aead_yst(a4, 0, 0, 3), 0, (8 * s), 4)
    return xa_asm(
        a5,
        add_ri(0, 32),
        sub_ri(11, 1),
        jcc("ne", (lbl + "i")),
        add_ri(8, (16 * s)),
        sub_ri(10, 1),
        jcc("ne", (lbl + "b"))
    )

# Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords).
# local
def xa_pq_split(acc, kind):
    if al_num_eq(kind, 2):
        return xa_aead_vperm2i128(xa_aead_vperm2i128(acc, 0, 5, 6, 32), 1, 5, 6, 49)
    else:
        return xa_pq_v3(xa_pq_v3(acc, 1, 108, 0, 5, 6, -1), 1, 109, 1, 5, 6, -1)

# Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6.
# local
def xa_pq_join(acc, kind):
    if al_num_eq(kind, 2):
        return xa_aead_vperm2i128(xa_aead_vperm2i128(acc, 5, 3, 4, 32), 6, 3, 4, 49)
    else:
        return xa_pq_v3(xa_pq_v3(acc, 1, 108, 5, 3, 4, -1), 1, 109, 6, 3, 4, -1)

# One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
# (vpmovsxdq) from the small-step table at rcx + aoff.
# local
def xa_pq_ntt_small(acc, lbl, kind, aoff, bf):
    a0 = xa_asm(acc, mov_rr(0, 7), mov_rr(8, 1), add_ri(8, aoff), mov_ri(10, 32), label(lbl))
    a1 = xa_pq_split(xa_aead_yld(xa_aead_yld(a0, 5, 0, 0), 6, 0, 32), kind)
    a2 = xa_pq_join(xa_pq_bf(xa_aead_vxm(a1, 1, 1, 2, 0, 37, 11, 8, 0, -1), bf), kind)
    a3 = xa_aead_yst(xa_aead_yst(a2, 0, 0, 5), 0, 32, 6)
    return xa_asm(a3, add_ri(0, 64), add_ri(8, 16), sub_ri(10, 1), jcc("ne", lbl))

# Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
# inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
# local
def xa_pq_ntt_final(acc, lbl, fin):
    a0 = xa_aead_yld(xa_asm(acc, mov_rr(0, 7), mov_ri(10, 64), label(lbl)), 0, 0, 0)
    a1 = (a0 if al_num_eq(fin, 0) else (xa_pq_kbarrett(a0, 0, 2) if al_num_eq(fin, 2) else xa_pq_dmont(xa_pq_v3(a0, 2, 40, 0, 0, 11, -1), 0, 2)))
    a2 = xa_aead_yst(xa_pq_fix(a1, 0, 2), 0, 0, 0)
    return xa_asm(a2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", lbl))

# ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended.
# local
def xa_pq_ntt_kem_last(acc, lbl):
    a0 = xa_asm(xa_pq_bcast(xa_pq_bcast(acc, 11, 1441), 10, 1397), mov_rr(0, 7), mov_ri(10, 32), label(lbl))
    a1 = xa_pq_v3(xa_pq_v3(xa_aead_yld(xa_aead_yld(a0, 0, 0, 0), 1, 0, 1024), 1, 254, 3, 0, 1, -1), 2, 64, 3, 3, 11, -1)
    a2 = xa_pq_v3(xa_pq_v3(xa_pq_kmont(a1, 3, 2), 1, 250, 4, 1, 0, -1), 2, 64, 4, 4, 10, -1)
    a3 = xa_pq_fix(xa_pq_fix(xa_pq_kmont(a2, 4, 5), 3, 2), 4, 5)
    a4 = xa_aead_yst(xa_aead_yst(a3, 0, 0, 3), 0, 1024, 4)
    return xa_asm(a4, add_ri(0, 32), sub_ri(10, 1), jcc("ne", lbl))

# Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15.
# local
def xa_pq_ntt_consts(acc, dsa):
    if al_truthy(dsa):
        return xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(acc, 15, 8380417), 14, 58728449), 13, 4194304)
    else:
        return xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(acc, 15, 3329), 14, 62209), 13, 33554432), 12, 20159)

# Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards.
# local
def xa_pq_ntt_fwd_layers(acc, pfx, s, bf):
    if (s < 4):
        return acc
    else:
        return xa_pq_ntt_fwd_layers(xa_pq_ntt_layer(acc, (pfx + str(s)), s, 4, None, bf), pfx, al_div(s, 2), bf)

# Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
# layers of step 8 and 32 add the Barrett reduction (bf 4).
# local
def xa_pq_ntt_inv_layers(acc, pfx, s, top, neg, bf):
    if (s > top):
        return acc
    else:
        return xa_pq_ntt_inv_layers(xa_pq_ntt_layer(xa_asm(acc, mov_rr(9, 2), add_ri(9, (4 * (al_div(256, s) - 1)))), (pfx + str(s)), s, -4, neg, (4 if (al_num_eq(bf, 3) and (al_num_eq(s, 8) or al_num_eq(s, 32))) else bf)), pfx, (s * 2), top, neg, bf)

# The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit.
# local
def xa_pq_ntt_modes(acc):
    m0 = xa_pq_ntt_final(xa_pq_ntt_small(xa_pq_ntt_small(xa_pq_ntt_fwd_layers(xa_asm(xa_pq_ntt_consts(xa_asm(acc, label(".Lntt_m0")), True), mov_rr(9, 2), add_ri(9, 4)), ".Lntt0_", 128, 0), ".Lntt0_s2", 2, 0, 0), ".Lntt0_s1", 1, 512, 0), ".Lntt0_f", 0)
    m1a = xa_pq_ntt_small(xa_pq_ntt_small(xa_pq_v3(xa_pq_ntt_consts(xa_asm(m0, jmp(".Lntt_done"), label(".Lntt_m1")), True), 1, 239, 10, 10, 10, -1), ".Lntt1_s1", 1, 1024, 1), ".Lntt1_s2", 2, 1536, 1)
    m1 = xa_pq_ntt_final(xa_pq_bcast(xa_pq_ntt_inv_layers(m1a, ".Lntt1_", 4, 128, True, 1), 11, 41978), ".Lntt1_f", 1)
    m2 = xa_pq_ntt_final(xa_pq_ntt_small(xa_pq_ntt_fwd_layers(xa_asm(
        xa_pq_ntt_consts(xa_asm(m1, jmp(".Lntt_done"), label(".Lntt_m2")), None),
        mov_rr(9, 2),
        add_ri(9, 4)
    ), ".Lntt2_", 128, 2), ".Lntt2_s2", 2, 2048, 2), ".Lntt2_f", 2)
    m3 = xa_pq_ntt_inv_layers(xa_pq_ntt_small(xa_pq_ntt_consts(xa_asm(m2, jmp(".Lntt_done"), label(".Lntt_m3")), None), ".Lntt3_s2", 2, 2560, 3), ".Lntt3_", 4, 64, None, 3)
    return xa_pq_ntt_kem_last(m3, ".Lntt3_last")

# Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7).
# local
def xa_pq_vmovq_rax(acc, x):
    return xa_aead_emit_bytes(acc, [196, 225, 249, 110, (192 + (8 * x))])

# Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
# (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
# local
def xa_pq_ntt_gate(acc, pfx, b):
    a0 = xa_aead_vx(xa_pq_vmovq_rax(xa_asm(acc, mov_ri(0, 1), shl_ri(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1)
    a1 = xa_asm(xa_pq_v3(a0, 1, 239, 8, 8, 8, -1), mov_rr(0, 7), mov_ri(10, 64), label((pfx + "g")))
    a2 = xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_aead_yld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)), 1, 235, 8, 8, 0, -1)
    return xa_asm(
        xa_aead_vx(xa_asm(a2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", (pfx + "g"))), 1, 1, 2, 0, 23, 8, 8, -1),
        jcc("ne", ".Lntt_skip")
    )

# Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
# return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
# local
def xa_rt_ntt_avx2_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_ntt_avx2"),
        cmp_ri(6, 0),
        jcc("e", ".Lntt_g0"),
        cmp_ri(6, 1),
        jcc("e", ".Lntt_g1"),
        cmp_ri(6, 2),
        jcc("e", ".Lntt_g2"),
        cmp_ri(6, 3),
        jcc("e", ".Lntt_g3"),
        xor_rr(0, 0),
        ret()
    )
    g0 = xa_asm(xa_pq_ntt_gate(xa_asm(a0, label(".Lntt_g0")), ".Lntt_g0", 30), jmp(".Lntt_m0"))
    g1 = xa_asm(xa_pq_ntt_gate(xa_asm(g0, label(".Lntt_g1")), ".Lntt_g1", 29), jmp(".Lntt_m1"))
    g2 = xa_asm(xa_pq_ntt_gate(xa_asm(g1, label(".Lntt_g2")), ".Lntt_g2", 15), jmp(".Lntt_m2"))
    g3 = xa_asm(xa_pq_ntt_gate(xa_asm(g2, label(".Lntt_g3")), ".Lntt_g3", 13), jmp(".Lntt_m3"))
    sk = xa_asm(xa_aead_vzeroall(xa_asm(g3, label(".Lntt_skip"))), xor_rr(0, 0), ret())
    return xa_asm(xa_aead_vzeroall(xa_asm(xa_pq_ntt_modes(sk), label(".Lntt_done"))), mov_ri(0, 1), ret())

# Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
# per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
# local
def xa_pq_gate_loop(acc, pfx, base, n, b):
    a1 = xa_asm(acc, mov_rr(0, base), mov_ri(10, n), label(pfx))
    return xa_asm(
        xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_aead_yld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)), 1, 235, 8, 8, 0, -1),
        add_ri(0, 32),
        sub_ri(10, 1),
        jcc("ne", pfx)
    )

# Set ymm9 = 2^b in every qword and clear the ymm8 accumulator.
# local
def xa_pq_gate_init(acc, b):
    return xa_pq_v3(xa_aead_vx(xa_pq_vmovq_rax(xa_asm(acc, mov_ri(0, 1), shl_ri(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1), 1, 239, 8, 8, 8, -1)

# ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
# 2^22, q^-1 and q), each sign-extended into its qword.
# local
def xa_pq_mul_dsa(acc, lbl, accp):
    a0 = xa_asm(acc, mov_ri(10, 64), label(lbl))
    a1 = xa_pq_dmont(xa_pq_v3(xa_aead_yld(xa_aead_yld(a0, 0, 6, 0), 1, 2, 0), 2, 40, 0, 0, 1, -1), 0, 2)
    a2 = (
        xa_pq_dred(xa_pq_v3(xa_aead_yld(a1, 1, 7, 0), 1, 254, 0, 0, 1, -1), 0, 2)
        if al_truthy(accp)
        else a1
    )
    a3 = xa_aead_yst(xa_pq_fix(a2, 0, 2), 7, 0, 0)
    return xa_asm(a3, add_ri(6, 32), add_ri(2, 32), add_ri(7, 32), sub_ri(10, 1), jcc("ne", lbl))

# One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
# (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
# local
def xa_pq_kem_term(acc):
    a0 = xa_aead_yld(xa_aead_yld(acc, 0, 0, 0), 1, 10, 0)
    a1 = xa_pq_v3(xa_pq_v3(a0, 2, 40, 2, 0, 1, -1), 1, 212, 3, 3, 2, -1)
    return xa_pq_v3(xa_pq_v3(xa_aead_vx(a1, 1, 1, 1, 0, 112, 1, 1, 78), 2, 40, 2, 0, 1, -1), 1, 212, 4, 4, 2, -1)

# ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
# the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
# local
def xa_pq_kmont64(acc, r, t):
    return xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_vsh(xa_pq_v3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16), 2, 40, t, t, 15, -1), 1, 251, r, r, t, -1), 115, 2, r, r, 16)

# ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
# per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
# and r1 = mont(S01) in the odd lanes.
# local
def xa_pq_mul_kem(acc, lbl):
    a0 = xa_asm(acc, mov_ri(11, 64), label(lbl), mov_rr(0, 6), mov_rr(10, 2), mov_rr(1, 3))
    a1 = xa_pq_v3(xa_pq_v3(a0, 1, 239, 3, 3, 3, -1), 1, 239, 4, 4, 4, -1)
    a2 = xa_asm(
        xa_pq_kem_term(xa_asm(a1, label((lbl + "t")))),
        add_rr(0, 8),
        add_ri(10, 2048),
        sub_ri(1, 1),
        jcc("ne", (lbl + "t"))
    )
    a3 = xa_pq_v3(xa_aead_vx(a2, 1, 1, 1, 0, 112, 5, 4, 78), 1, 212, 4, 4, 5, -1)
    a4 = xa_aead_vx(xa_pq_kmont64(xa_pq_v3(a3, 1, 235, 5, 3, 3, -1), 5, 2), 1, 1, 1, 0, 112, 5, 5, 78)
    a5 = xa_pq_v3(xa_pq_v3(xa_aead_vxm(a4, 1, 1, 2, 0, 37, 6, 9, 0, -1), 2, 40, 5, 5, 6, -1), 1, 212, 5, 5, 3, -1)
    a6 = xa_pq_kmont64(xa_pq_kmont64(a5, 5, 2), 4, 2)
    a7 = xa_aead_yst(xa_pq_fix(xa_pq_v3(a6, 3, 2, 5, 5, 4, 204), 5, 2), 7, 0, 5)
    return xa_asm(
        a7,
        add_ri(6, 32),
        add_ri(2, 32),
        add_ri(7, 32),
        add_ri(9, 16),
        sub_ri(11, 1),
        jcc("ne", lbl)
    )

# ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
# rax, rcx, r10 and r11 are scratch.
# local
def xa_pq_kem_gate(acc):
    a1 = xa_asm(acc, mov_rr(1, 6), mov_rr(11, 3), label(".Lpm_kga2"))
    a2 = xa_asm(
        xa_pq_gate_loop(a1, ".Lpm_kga", 1, 64, 15),
        add_rr(1, 8),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kga2"),
        mov_rr(1, 2),
        mov_rr(11, 3),
        label(".Lpm_kgb2")
    )
    return xa_asm(
        xa_pq_gate_loop(a2, ".Lpm_kgb", 1, 64, 15),
        add_ri(1, 2048),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kgb2")
    )

# Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
# r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
# when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
# every ML-KEM term); every ymm is cleared and rbx restored before return.
# local
def xa_rt_pqmul_avx2_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_pqmul_avx2"),
        push(3),
        mov_rr(3, 1),
        shr_ri(3, 2),
        cmp_ri(1, 2),
        jcc("ae", ".Lpm_kem")
    )
    g0 = xa_pq_gate_loop(xa_pq_gate_loop(xa_pq_gate_init(a0, 29), ".Lpm_ga", 6, 64, 29), ".Lpm_gb", 2, 64, 29)
    g1 = xa_asm(g0, cmp_ri(1, 0), jcc("e", ".Lpm_gd"))
    g2 = xa_asm(xa_pq_gate_loop(g1, ".Lpm_gc", 7, 64, 29), label(".Lpm_gd"))
    g3 = xa_asm(xa_aead_vx(g2, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"))
    d0 = xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(g3, 15, 8380417), 14, 58728449), 13, 4194304)
    d1 = xa_asm(d0, cmp_ri(1, 0), jcc("ne", ".Lpm_dacc"))
    d2 = xa_asm(xa_pq_mul_dsa(d1, ".Lpm_d0", None), jmp(".Lpm_done"), label(".Lpm_dacc"))
    d3 = xa_asm(xa_pq_mul_dsa(d2, ".Lpm_d1", True), jmp(".Lpm_done"), label(".Lpm_kem"))
    k1 = xa_pq_kem_gate(xa_pq_gate_init(d3, 15))
    k2 = xa_asm(xa_aead_vx(k1, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"))
    k3 = xa_pq_mul_kem(xa_pq_bcast(xa_pq_bcast(k2, 15, 3329), 14, 62209), ".Lpm_k")
    sk = xa_asm(
        xa_aead_vzeroall(xa_asm(k3, jmp(".Lpm_done"), label(".Lpm_skip"))),
        pop(3),
        xor_rr(0, 0),
        ret()
    )
    return xa_asm(xa_aead_vzeroall(xa_asm(sk, label(".Lpm_done"))), pop(3), mov_ri(0, 1), ret())

# Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
# the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
# (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
# and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
# local
def xa_rt_env_cpuid_probe_onto(acc, lbl, pfx, envw, ebx_mask, fail_val, ok_val, zmask, zval):
    a0 = xa_asm(
        acc,
        label(lbl),
        xor_rr(11, 11),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", (pfx + "cpuid")),
        sub_ri(4, 24),
        mov_ri(0, nth(0, envw)),
        mov_mr32(4, 0, 0),
        mov_ri(0, nth(1, envw)),
        mov_mr32(4, 4, 0),
        mov_ri(0, nth(2, envw)),
        mov_mr32(4, 8, 0),
        mov_ri(0, nth(3, envw)),
        mov_mr32(4, 12, 0),
        label((pfx + "env_lp")),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", (pfx + "env_none")),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 16),
        label((pfx + "env_cmp")),
        cmp_ri(11, 0),
        jcc("e", (pfx + "env_hit")),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", (pfx + "env_lp")),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp((pfx + "env_cmp")),
        label((pfx + "env_hit")),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", ((pfx + "env_c2") if (zmask > 0) else (pfx + "env_lp"))),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", (pfx + "env_lp")),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret()
    )
    a1 = (
        xa_asm(
            a0,
            label((pfx + "env_c2")),
            cmp_ri(0, 50),
            jcc("ne", (pfx + "env_lp")),
            movzx_rm8(0, 9, 1),
            cmp_ri(0, 0),
            jcc("ne", (pfx + "env_lp")),
            mov_ri(11, 1),
            jmp((pfx + "env_done")),
            label((pfx + "env_none")),
            xor_rr(11, 11),
            label((pfx + "env_done")),
            add_ri(4, 24)
        )
        if (zmask > 0)
        else xa_asm(a0, label((pfx + "env_none")), add_ri(4, 24))
    )
    a2 = xa_asm(
        a1,
        label((pfx + "cpuid")),
        push(3),
        mov_ri(8, fail_val),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        and_ri(1, 402653184),
        cmp_ri(1, 402653184),
        jcc("ne", (pfx + "done")),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(10, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", (pfx + "done")),
        xor_rr(0, 0),
        xor_rr(1, 1),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", (pfx + "done")),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 3),
        and_ri(3, ebx_mask),
        cmp_ri(3, ebx_mask),
        jcc("ne", (pfx + "done")),
        mov_ri(8, ok_val)
    )
    a3 = (
        xa_asm(
            a2,
            test_rr(11, 11),
            jcc("ne", (pfx + "done")),
            and_ri(10, 230),
            cmp_ri(10, 230),
            jcc("ne", (pfx + "done")),
            mov_ri(0, zmask),
            and_rr(9, 0),
            cmp_rr(9, 0),
            jcc("ne", (pfx + "done")),
            mov_ri(8, zval)
        )
        if (zmask > 0)
        else a2
    )
    return xa_asm(a3, label((pfx + "done")), pop(3), mov_rr(0, 8), ret())

# Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
# Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
# (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
# local
def xa_rt_pqc_probe_onto(acc):
    return xa_rt_env_cpuid_probe_onto(acc, "rt_pqc_hw_probe", ".Lpqp_", [1162431553, 1330536270, 1599555679, 1027821904], 32, 5, 7, 2147549184, 15)

# True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`.
def xa_rt_aead_needed_p(rt_names):
    return (
        True
        if (not (xa_sb_has_p("rt_b_bytes_aes128_ecb_block", rt_names) is None))
        else (
            True
            if (not (xa_sb_has_p("rt_b_bytes_aes128_gcm_seal", rt_names) is None))
            else (
                True
                if (not (xa_sb_has_p("rt_b_bytes_aes128_gcm_open", rt_names) is None))
                else (
                    True
                    if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_seal", rt_names) is None))
                    else (
                        True
                        if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_open", rt_names) is None))
                        else (
                            True
                            if (not (xa_sb_has_p("rt_b_bytes_aes128_gcm_seal_iv", rt_names) is None))
                            else (
                                True
                                if (not (xa_sb_has_p("rt_b_bytes_aes128_gcm_open_iv", rt_names) is None))
                                else (
                                    True
                                    if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_seal_iv", rt_names) is None))
                                    else (
                                        True
                                        if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_open_iv", rt_names) is None))
                                        else (
                                            True
                                            if (not (xa_sb_has_p("rt_b_bytes_chacha20_poly1305_seal", rt_names) is None))
                                            else (
                                                True
                                                if (not (xa_sb_has_p("rt_b_bytes_chacha20_poly1305_open", rt_names) is None))
                                                else (
                                                    True
                                                    if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_seal", rt_names) is None))
                                                    else (
                                                        True
                                                        if (not (xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_open", rt_names) is None))
                                                        else (
                                                            True
                                                            if (not (xa_sb_has_p("rt_b_secret_slot_aead_seal", rt_names) is None))
                                                            else (
                                                                True
                                                                if (not (xa_sb_has_p("rt_b_secret_slot_aead_open", rt_names) is None))
                                                                else (
                                                                    True
                                                                    if (not (xa_sb_has_p("rt_b_secret_slot_aead_seal_into", rt_names) is None))
                                                                    else (
                                                                        True
                                                                        if (not (xa_sb_has_p("rt_fbip_secret_slot_aead_seal_into", rt_names) is None))
                                                                        else (
                                                                            True
                                                                            if (not (xa_sb_has_p("rt_b_secret_slot_aead_open_into", rt_names) is None))
                                                                            else (
                                                                                True
                                                                                if (not (xa_sb_has_p("rt_fbip_secret_slot_aead_open_into", rt_names) is None))
                                                                                else (
                                                                                    True
                                                                                    if (not (xa_sb_has_p("rt_b_secret_slot_tls13_seal", rt_names) is None))
                                                                                    else (
                                                                                        True
                                                                                        if (not (xa_sb_has_p("rt_b_secret_slot_tls13_open", rt_names) is None))
                                                                                        else (
                                                                                            True
                                                                                            if (not (xa_sb_has_p("rt_b_secret_slot_quic_1rtt_seal_into", rt_names) is None))
                                                                                            else (
                                                                                                True
                                                                                                if (not (xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_seal_into", rt_names) is None))
                                                                                                else (
                                                                                                    True
                                                                                                    if (not (xa_sb_has_p("rt_b_secret_slot_quic_1rtt_open_into", rt_names) is None))
                                                                                                    else (
                                                                                                        True
                                                                                                        if (not (xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_open_into", rt_names) is None))
                                                                                                        else (
                                                                                                            True
                                                                                                            if (not (xa_sb_has_p("rt_b_secret_slot_aes128_ecb", rt_names) is None))
                                                                                                            else (
                                                                                                                True
                                                                                                                if (not (xa_sb_has_p("rt_b_secret_slot_hmac_into", rt_names) is None))
                                                                                                                else (
                                                                                                                    True
                                                                                                                    if (not (xa_sb_has_p("rt_b_secret_slot_hkdf_expand", rt_names) is None))
                                                                                                                    else (
                                                                                                                        True
                                                                                                                        if (not (xa_sb_has_p("rt_b_bytes_sha512", rt_names) is None))
                                                                                                                        else (
                                                                                                                            True
                                                                                                                            if (not (xa_sb_has_p("rt_b_bytes_sha384", rt_names) is None))
                                                                                                                            else (
                                                                                                                                True
                                                                                                                                if (not (xa_sb_has_p("rt_b_i32_vec_argon2_fill_block", rt_names) is None))
                                                                                                                                else (
                                                                                                                                    True
                                                                                                                                    if (not (xa_sb_has_p("rt_fbip_i32_vec_argon2_fill_block", rt_names) is None))
                                                                                                                                    else (
                                                                                                                                        True
                                                                                                                                        if (not (xa_sb_has_p("rt_w1d_aead_hw_flags", rt_names) is None))
                                                                                                                                        else (
                                                                                                                                            True
                                                                                                                                            if (not (xa_sb_has_p("rt_w1d_pqc_hw_flags", rt_names) is None))
                                                                                                                                            else xa_rt_aead_simd_needed_p(rt_names)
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
                        )
                    )
                )
            )
        )
    )

# Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions).
def xa_rt_aead_x64_ir():
    return xa_append_fast(
        reverse(
            (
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
                                                                                    (
                                                                                        lambda __th_10:
                                                                                            (
                                                                                                lambda __th_11:
                                                                                                    (lambda __th_12: xa_rt_pqmul_avx2_onto(__th_12))(xa_rt_ntt_avx2_onto(__th_11))
                                                                                            )(xa_rt_keccak4x_onto(__th_10))
                                                                                    )(xa_rt_keccak1x_onto(__th_9))
                                                                            )(xa_rt_pqc_probe_onto(__th_8))
                                                                    )(xa_rt_sha512_blocks_onto(__th_7))
                                                            )(xa_rt_sha512_probe_onto(__th_6))
                                                    )(xa_rt_aead_chacha20_onto(__th_5))
                                            )(xa_rt_aead_gcm256_onto(__th_4))
                                    )(xa_rt_aead_gcm128_onto(__th_3))
                            )(xa_rt_aead_ecb_onto(__th_2))
                    )(xa_rt_aead_probe_onto(__th_1))
            )(None)
        ),
        xa_rt_aead_simd_x64_ir()
    )

# Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`.
# local
def xa_ecc_adx(acc, pfx, dst, src):
    return xa_aead_emit_bytes(acc, [
        pfx,
        (72 + (4 if (dst >= 8) else 0) + (1 if (src >= 8) else 0)),
        15,
        56,
        246,
        xa_md_modrm(dst, src)
    ])

# Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended).
# local
def xa_ecc_grp1_i8(acc, ext, r, imm):
    return xa_aead_emit_bytes(acc, [(72 + (1 if (r >= 8) else 0)), 131, (192 + (ext * 8) + (r % 8)), (imm & 255)])

# Emit `cmovc r64 dst, r64 src`.
# local
def xa_ecc_cmovc(acc, dst, src):
    return xa_aead_emit_bytes(acc, [(72 + (4 if (dst >= 8) else 0) + (1 if (src >= 8) else 0)), 15, 66, xa_md_modrm(dst, src)])

# One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags).
# local
def xa_ecc_row(acc, i, bb):
    t = (8 + i)
    a0 = xa_asm(xa_aead_ldq(acc, 2, bb, (8 * i)), xor_rr(0, 0))
    a1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a0, 5, 1, 6, 0), 102, t, 1), 243, (t + 1), 5)
    a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a1, 5, 1, 6, 8), 102, (t + 1), 1), 243, (t + 2), 5)
    a3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a2, 5, 1, 6, 16), 102, (t + 2), 1), 243, (t + 3), 5)
    return xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a3, (t + 4), 1, 6, 24), 102, (t + 3), 1), 243, (t + 4), 0), 102, (t + 4), 0)

# t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square).
# local
def xa_ecc_prod(acc, bb):
    a0 = xa_aead_mulx_m(xa_aead_ldq(acc, 2, bb, 0), 9, 8, 6, 0)
    a1 = xa_asm(xa_aead_mulx_m(a0, 10, 1, 6, 8), add_rr(9, 1))
    a2 = xa_asm(xa_aead_mulx_m(a1, 11, 1, 6, 16), adc_rr(10, 1))
    a3 = xa_aead_adc_ri8(xa_asm(xa_aead_mulx_m(a2, 12, 1, 6, 24), adc_rr(11, 1)), 12, 0)
    return xa_ecc_row(xa_ecc_row(xa_ecc_row(a3, 1, bb), 2, bb), 3, bb)

# t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
# (rcx, rbp, rbx scratch).
# local
def xa_ecc_sqr(acc):
    a0 = xa_aead_mulx_m(xa_aead_mulx_m(xa_aead_ldq(acc, 2, 6, 0), 10, 9, 6, 8), 11, 1, 6, 16)
    a1 = xa_asm(
        xa_aead_mulx_m(xa_asm(a0, xor_rr(0, 0), adc_rr(10, 1)), 12, 5, 6, 24),
        mov_rm(2, 6, 8),
        adc_rr(11, 5)
    )
    a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(xa_asm(xa_aead_adc_ri8(a1, 12, 0), xor_rr(13, 13)), 5, 1, 6, 16), 102, 11, 1), 243, 12, 5)
    a3 = xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx_m(a2, 5, 1, 6, 24), mov_rm(2, 6, 16)), 102, 12, 1), 243, 13, 5)
    a4 = xa_asm(xa_aead_mulx_m(xa_aead_adc_ri8(a3, 13, 0), 14, 1, 6, 24), mov_rm(2, 6, 0), xor_rr(15, 15))
    a5 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(a4, 102, 9, 9), 243, 13, 1), 102, 10, 10), 243, 14, 15)
    a6 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a5, 5, 8, 2), mov_rm(2, 6, 8)), 102, 11, 11), 243, 9, 5), 102, 12, 12)
    a7 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a6, 3, 1, 2), mov_rm(2, 6, 16)), 102, 13, 13), 243, 10, 1), 102, 14, 14)
    a8 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a7, 5, 1, 2), mov_rm(2, 6, 24)), 243, 11, 3), 102, 15, 15), 243, 12, 1), 243, 13, 5)
    return xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a8, 3, 1, 2), 243, 14, 1), 243, 15, 3)

# Store r(base)..r(base + 3) to [rdi].
# local
def xa_ecc_store4(acc, base):
    return xa_aead_stq(xa_aead_stq(xa_aead_stq(xa_aead_stq(acc, 7, 0, base), 7, 8, (base + 1)), 7, 16, (base + 2)), 7, 24, (base + 3))

# [rdi] = r8..r11 + 38 r12..r15, folded below 2^256.
# local
def xa_ecc_red25519(acc):
    a0 = xa_asm(acc, mov_ri(2, 38), xor_rr(0, 0))
    a1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a0, 5, 1, 12), 102, 8, 1), 243, 9, 5)
    a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a1, 5, 1, 13), 102, 9, 1), 243, 10, 5)
    a3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a2, 5, 1, 14), 102, 10, 1), 243, 11, 5)
    a4 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a3, 12, 1, 15), 102, 11, 1), 243, 12, 0), 102, 12, 0)
    a5 = xa_asm(
        xa_aead_mulx(a4, 5, 1, 12),
        add_rr(8, 1),
        adc_rr(9, 0),
        adc_rr(10, 0),
        adc_rr(11, 0),
        sbb_rr(1, 1),
        and_ri(1, 38),
        add_rr(8, 1)
    )
    return xa_ecc_store4(a5, 8)

# One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
# deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
# local
def xa_ecc_pstep(acc, i):
    t = (8 + i)
    c = (3 if al_num_eq(i, 3) else t)
    a0 = xa_asm(xa_aead_mulx(xa_asm(acc, mov_rr(2, t)), 5, 1, 6), mov_rr(0, t), shl_ri(0, 32), shr_ri(2, 32))
    a1 = (a0 if al_num_eq(i, 3) else xa_asm(a0, xor_rr(t, t)))
    return xa_aead_adc_ri8(xa_asm(a1, add_rr((t + 1), 0), adc_rr((t + 2), 2), adc_rr((t + 3), 1), adc_rr((t + 4), 5)), c, 0)

# Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p).
# local
def xa_ecc_redp256_reg(acc):
    a0 = xa_asm(acc, mov_ri(6, -4294967295), xor_rr(3, 3))
    a1 = xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(a0, 0), 1), 2), 3)
    a2 = xa_asm(
        xa_aead_adc_ri8(xa_asm(a1, add_rr(13, 8), adc_rr(14, 9), adc_rr(15, 10)), 3, 0),
        mov_rr(8, 12),
        mov_rr(9, 13),
        mov_rr(10, 14),
        mov_rr(11, 15),
        mov_ri(0, 4294967295)
    )
    a3 = xa_ecc_grp1_i8(xa_asm(xa_ecc_grp1_i8(a2, 5, 12, -1), sbb_rr(13, 0)), 3, 14, 0)
    a4 = xa_ecc_grp1_i8(xa_asm(a3, sbb_rr(15, 6)), 3, 3, 0)
    return xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(a4, 12, 8), 13, 9), 14, 10), 15, 11)

# [rdi] = r8..r15 * 2^-256 mod p, canonical.
# local
def xa_ecc_redp256(acc):
    return xa_ecc_store4(xa_ecc_redp256_reg(acc), 12)

# Reduction for field f (0 = 2^255 - 19, 1 = P-256).
# local
def xa_ecc_red(acc, f):
    if al_num_eq(f, 0):
        return xa_ecc_red25519(acc)
    else:
        return xa_ecc_redp256(acc)

# Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1.
# local
def xa_ecc_exit(acc):
    return xa_asm(
        acc,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        mov_ri(0, 1),
        ret()
    )

# Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f.
# local
def xa_rt_ecc_mul_onto(acc, lbl, f):
    a0 = xa_asm(acc, label(lbl), push(3), push(5), push(12), push(13), push(14), push(15), mov_rr(3, 2))
    return xa_ecc_exit(xa_ecc_red(xa_ecc_prod(a0, 3), f))

# Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]).
# local
def xa_rt_ecc_sq_onto(acc, lbl, f):
    lp = (".L" + lbl + "_lp")
    a0 = xa_asm(
        acc,
        label(lbl),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        push(2),
        label(lp)
    )
    a1 = xa_ecc_red(xa_ecc_sqr(a0), f)
    return xa_ecc_exit(xa_asm(
        a1,
        mov_rr(6, 7),
        mov_rm(0, 4, 0),
        sub_ri(0, 1),
        mov_mr(4, 0, 0),
        jcc("ne", lp),
        pop(0),
        xor_rr(0, 0)
    ))

# Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain.
# local
def xa_ecc_load_op(acc, sub_p):
    a0 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24)
    return xa_aead_gm(xa_aead_gm(xa_aead_gm(xa_aead_gm(a0, ([43] if al_truthy(sub_p) else [3]), 8, 2, 0, None), ([27] if al_truthy(sub_p) else [19]), 9, 2, 8, None), ([27] if al_truthy(sub_p) else [19]), 10, 2, 16, None), ([27] if al_truthy(sub_p) else [19]), 11, 2, 24, None)

# Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256).
# local
def xa_ecc_fold38(acc, sub_p):
    e = (3 if al_truthy(sub_p) else 2)
    a0 = xa_asm(acc, sbb_rr(0, 0), and_ri(0, 38))
    a1 = (xa_asm(a0, sub_rr(8, 0)) if al_truthy(sub_p) else xa_asm(a0, add_rr(8, 0)))
    a2 = xa_ecc_grp1_i8(xa_ecc_grp1_i8(xa_ecc_grp1_i8(a1, e, 9, 0), e, 10, 0), e, 11, 0)
    a3 = xa_asm(a2, sbb_rr(0, 0), and_ri(0, 38))
    if al_truthy(sub_p):
        return xa_asm(a3, sub_rr(8, 0))
    else:
        return xa_asm(a3, add_rr(8, 0))

# With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered).
# local
def xa_ecc_addp_mask(acc):
    return xa_asm(
        acc,
        mov_ri(1, 4294967295),
        mov_ri(2, -4294967295),
        and_rr(1, 0),
        and_rr(2, 0),
        add_rr(8, 0),
        adc_rr(9, 1),
        adc_rr(10, 6),
        adc_rr(11, 2)
    )

# Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11).
# local
def xa_ecc_addsub_body(acc, f, sub_p):
    a0 = xa_asm(acc, xor_rr(0, 0))
    a1 = xa_ecc_load_op(a0, sub_p)
    a2 = (xa_ecc_fold38(a1, sub_p) if al_num_eq(f, 0) else (xa_ecc_addp_mask(xa_asm(a1, sbb_rr(0, 0), xor_rr(6, 6))) if al_truthy(sub_p) else xa_ecc_addp_mask(xa_ecc_grp1_i8(xa_asm(
        xa_ecc_grp1_i8(xa_asm(a1, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)), 5, 8, -1),
        sbb_rr(9, 1),
        sbb_rr(10, 6),
        sbb_rr(11, 2)
    ), 3, 0, 0))))
    return xa_ecc_store4(a2, 8)

# Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only.
# local
def xa_rt_ecc_addsub_onto(acc, lbl, f, sub_p):
    return xa_asm(
        xa_ecc_addsub_body(xa_asm(acc, label(lbl)), f, sub_p),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    )

# Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r).
# local
def xa_ecc_vmovq(acc, xmm, gpr):
    return xa_aead_emit_bytes(acc, [
        196,
        ((0 if (xmm >= 8) else 128) + 64 + (0 if (gpr >= 8) else 32) + 1),
        249,
        110,
        xa_md_modrm(xmm, gpr)
    ])

# Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`.
# local
def xa_ecc_addr(acc, reg, op, po, qo):
    if (not pairp(op)):
        return xa_asm(acc, lea_rm(reg, 4, op))
    else:
        so = (po if al_eq(head(op), sym("p")) else qo)
        d = tail(op)
        a0 = xa_asm(acc, mov_rm(reg, 4, so))
        if al_num_eq(d, 0):
            return a0
        else:
            return xa_asm(a0, add_ri(reg, d))

# Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi).
# local
def xa_ecc_p256_csub(acc):
    return xa_ecc_addp_mask(xa_ecc_grp1_i8(xa_asm(
        xa_ecc_grp1_i8(xa_asm(acc, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)), 5, 8, -1),
        sbb_rr(9, 1),
        sbb_rr(10, 6),
        sbb_rr(11, 2)
    ), 3, 0, 0))

# Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15).
# local
def xa_ecc_p256_dbl_reg(acc):
    return xa_ecc_p256_csub(xa_asm(acc, xor_rr(0, 0), add_rr(8, 8), adc_rr(9, 9), adc_rr(10, 10), adc_rr(11, 11)))

# Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4).
# local
def xa_ecc_mv12_8(acc):
    return xa_asm(acc, mov_rr(8, 12), mov_rr(9, 13), mov_rr(10, 14), mov_rr(11, 15))

# Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3).
# local
def xa_ecc_emit_op(acc, f, po, qo, ins):
    k = head(ins)
    d = nth(1, ins)
    a = nth(2, ins)
    if al_eq(k, sym("mul")):
        a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
        return xa_ecc_red(xa_ecc_prod(a0, 3), f)
    elif al_eq(k, sym("sqr")):
        a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo)
        return xa_ecc_red(xa_ecc_sqr(a0), f)
    elif al_eq(k, sym("copy")):
        a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo)
        return xa_ecc_store4(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24), 8)
    elif al_eq(k, sym("dbl")):
        a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo)
        a1 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24)
        return xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), 8)
    elif al_eq(k, sym("mul-dbl")):
        a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
        a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3)))
        return xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), 8)
    elif al_eq(k, sym("sqr-dbl3")):
        a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo)
        a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_sqr(a0)))
        return xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1))), 8)
    elif al_eq(k, sym("mul-dbl48")):
        a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
        a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3)))
        a2 = xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1)), 8)
        return xa_ecc_store4(xa_ecc_addr(xa_ecc_p256_dbl_reg(a2), 7, nth(4, ins), po, qo), 8)
    elif al_eq(k, sym("mul-mul3")):
        a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo)
        a1 = xa_ecc_p256_dbl_reg(xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3))))
        a2 = xa_ecc_p256_csub(xa_asm(a1, xor_rr(0, 0), add_rr(8, 12), adc_rr(9, 13), adc_rr(10, 14), adc_rr(11, 15)))
        return xa_ecc_store4(a2, 8)
    else:
        a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 2, nth(3, ins), po, qo)
        return xa_ecc_addsub_body(a0, f, al_eq(k, sym("sub")))

# Emit a sequence of fused field operations in field `f`.
# local
def xa_ecc_run_seq(acc, f, po, qo, ops):
    if (ops is None):
        return acc
    else:
        return xa_ecc_run_seq(xa_ecc_emit_op(acc, f, po, qo, head(ops)), f, po, qo, tail(ops))

# Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`.
# local
def xa_ecc_cswap4(acc, oa, ob, k):
    if al_num_eq(k, 32):
        return acc
    else:
        return xa_ecc_cswap4(xa_aead_stq(xa_aead_stq(xa_asm(
            xa_aead_ldq(xa_aead_ldq(acc, 8, 4, (oa + k)), 9, 4, (ob + k)),
            mov_rr(10, 8),
            xor_rr(10, 9),
            and_rr(10, 0),
            xor_rr(8, 10),
            xor_rr(9, 10)
        ), 4, (oa + k), 8), 4, (ob + k), 9), oa, ob, (k + 8))

# Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1.
# local
def xa_ecc_cswap_stk(acc, oa, ob, bit_off):
    return xa_ecc_cswap4(xa_asm(acc, mov_rm(0, 4, bit_off), and_ri(0, 1), neg_r(0)), oa, ob, 0)

# Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
# bytes, zero scratch GPRs and return 1.
# local
def xa_ecc_fused_exit(acc, fsz, ny):
    return xa_ecc_exit(xa_asm(xa_aead_wipe16(xa_asm(acc, pxor_xx(1, 1)), 0, (ny * 2)), add_ri(4, fsz)))

# Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z).
# local
def xa_rt_p256_dbl_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_p256_dbl_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 256),
        mov_mr(4, 224, 7),
        mov_mr(4, 232, 6),
        label(".Lpdbl_lp")
    )
    ops = [
        [sym("sqr"), 0, cons(sym("p"), 64)],
        [sym("sqr"), 32, cons(sym("p"), 32)],
        [sym("mul-dbl48"), 128, cons(sym("p"), 0), 32, 160],
        [sym("sub"), 96, cons(sym("p"), 0), 0],
        [sym("add"), 64, cons(sym("p"), 0), 0],
        [sym("mul-mul3"), 96, 96, 64],
        [sym("sqr"), 192, 96],
        [sym("sub"), cons(sym("p"), 0), 192, 160],
        [sym("mul-dbl"), cons(sym("p"), 64), cons(sym("p"), 32), cons(sym("p"), 64)],
        [sym("sub"), 160, 128, cons(sym("p"), 0)],
        [sym("mul"), 160, 96, 160],
        [sym("sqr-dbl3"), 192, 32],
        [sym("sub"), cons(sym("p"), 32), 160, 192]
    ]
    a1 = xa_ecc_run_seq(a0, 1, 224, 224, ops)
    return xa_ecc_fused_exit(xa_asm(a1, mov_rm(0, 4, 232), sub_ri(0, 1), mov_mr(4, 232, 0), jcc("ne", ".Lpdbl_lp")), 256, 8)

# Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
# storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
# local
def xa_rt_p256_madd_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_p256_madd_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 320),
        mov_mr(4, 256, 7),
        mov_mr(4, 264, 6),
        mov_mr(4, 272, 1),
        mov_rr(5, 2)
    )
    a1 = xa_ecc_addp_mask(xa_asm(
        xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a0, 12, 6, 32), 13, 6, 40), 14, 6, 48), 15, 6, 56),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        sub_rr(8, 12),
        sbb_rr(9, 13),
        sbb_rr(10, 14),
        sbb_rr(11, 15),
        sbb_rr(0, 0),
        xor_rr(6, 6)
    ))
    a2 = xa_ecc_store4(xa_asm(
        xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_asm(a1, shr_ri(5, 1)), 12, 8), 13, 9), 14, 10), 15, 11),
        lea_rm(7, 4, 224)
    ), 12)
    a3 = xa_asm(
        xa_ecc_run_seq(a2, 1, 256, 264, [
            [sym("sqr"), 0, cons(sym("p"), 64)],
            [sym("mul"), 32, cons(sym("q"), 0), 0],
            [sym("mul"), 64, cons(sym("p"), 64), 0],
            [sym("sub"), 0, 32, cons(sym("p"), 0)],
            [sym("mul"), 64, 224, 64],
            [sym("sqr"), 128, 0],
            [sym("sub"), 32, 64, cons(sym("p"), 32)]
        ]),
        or_rr(8, 9),
        or_rr(10, 11),
        or_rr(8, 10),
        mov_mr(4, 288, 8)
    )
    a4 = xa_asm(
        xa_ecc_run_seq(a3, 1, 256, 264, [
            [sym("mul"), 96, 0, 128],
            [sym("sqr"), 160, 32],
            [sym("mul"), 64, cons(sym("p"), 0), 128],
            [sym("sub"), 160, 160, 96],
            [sym("dbl"), 192, 64],
            [sym("mul"), 128, cons(sym("p"), 32), 96],
            [sym("sub"), cons(sym("p"), 0), 160, 192],
            [sym("sub"), 160, 64, cons(sym("p"), 0)],
            [sym("mul"), cons(sym("p"), 64), cons(sym("p"), 64), 0]
        ]),
        or_rr(12, 13),
        or_rr(14, 15),
        or_rr(12, 14),
        mov_mr(4, 280, 12)
    )
    a5 = xa_asm(
        xa_ecc_run_seq(a4, 1, 256, 264, [[sym("mul"), 160, 32, 160], [sym("sub"), cons(sym("p"), 32), 160, 128]]),
        mov_rm(8, 4, 280),
        mov_rr(9, 8),
        neg_r(9),
        or_rr(8, 9),
        shr_ri(8, 63),
        xor_ri(8, 1),
        mov_rm(10, 4, 288),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        shr_ri(10, 63),
        xor_ri(10, 1),
        shl_ri(10, 1),
        or_rr(8, 10),
        mov_rm(7, 4, 272),
        mov_mr(7, 0, 8)
    )
    return xa_ecc_fused_exit(a5, 320, 10)

# Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
# computing T = E * H after the final iteration when public `want_t != 0`.
# local
def xa_rt_ed_dbl_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_fe25519_ed_dbl_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 256),
        mov_mr(4, 224, 7),
        mov_mr(4, 232, 6),
        mov_mr(4, 240, 2),
        label(".Ledbl_lp")
    )
    ops = [
        [sym("sqr"), 0, cons(sym("p"), 0)],
        [sym("sqr"), 32, cons(sym("p"), 32)],
        [sym("sqr"), 64, cons(sym("p"), 64)],
        [sym("add"), 64, 64, 64],
        [sym("add"), 192, 0, 32],
        [sym("add"), 96, cons(sym("p"), 0), cons(sym("p"), 32)],
        [sym("sqr"), 96, 96],
        [sym("sub"), 96, 192, 96],
        [sym("sub"), 160, 0, 32],
        [sym("add"), 128, 64, 160],
        [sym("mul"), cons(sym("p"), 0), 96, 128],
        [sym("mul"), cons(sym("p"), 32), 160, 192],
        [sym("mul"), cons(sym("p"), 64), 128, 160]
    ]
    a1 = xa_asm(
        xa_ecc_run_seq(a0, 0, 224, 224, ops),
        mov_rm(0, 4, 232),
        sub_ri(0, 1),
        mov_mr(4, 232, 0),
        jcc("ne", ".Ledbl_lp"),
        mov_rm(0, 4, 240),
        cmp_ri(0, 0),
        jcc("e", ".Ledbl_dn")
    )
    a2 = xa_ecc_run_seq(a1, 0, 224, 224, [[sym("mul"), cons(sym("p"), 96), 96, 192]])
    return xa_ecc_fused_exit(xa_asm(a2, label(".Ledbl_dn")), 256, 8)

# Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
# (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
# local
def xa_rt_ed_add_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_fe25519_ed_add_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 352),
        mov_mr(4, 320, 7),
        mov_mr(4, 328, 6),
        mov_mr(4, 336, 2),
        mov_mr(4, 344, 1)
    )
    a1 = xa_ecc_cswap_stk(xa_ecc_run_seq(a0, 0, 320, 328, [[sym("copy"), 256, cons(sym("q"), 0)], [sym("copy"), 288, cons(sym("q"), 32)]]), 256, 288, 336)
    a2 = xa_asm(
        xa_ecc_run_seq(a1, 0, 320, 328, [
            [sym("sub"), 0, cons(sym("p"), 32), cons(sym("p"), 0)],
            [sym("add"), 32, cons(sym("p"), 32), cons(sym("p"), 0)],
            [sym("mul"), 0, 0, 288],
            [sym("mul"), 32, 32, 256]
        ]),
        mov_rm(0, 4, 344),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("ne", ".Leda_c")
    )
    a3 = xa_asm(
        xa_ecc_run_seq(a2, 0, 320, 328, [
            [sym("mul"), 64, cons(sym("p"), 96), cons(sym("q"), 64)],
            [sym("add"), 96, cons(sym("p"), 64), cons(sym("p"), 64)]
        ]),
        jmp(".Leda_t"),
        label(".Leda_c")
    )
    a4 = xa_ecc_run_seq(a3, 0, 320, 328, [
        [sym("mul"), 64, cons(sym("p"), 96), cons(sym("q"), 96)],
        [sym("mul"), 96, cons(sym("p"), 64), cons(sym("q"), 64)]
    ])
    a5 = xa_ecc_cswap_stk(xa_ecc_run_seq(xa_asm(a4, label(".Leda_t")), 0, 320, 328, [
        [sym("sub"), 128, 32, 0],
        [sym("add"), 224, 32, 0],
        [sym("sub"), 160, 96, 64],
        [sym("add"), 192, 96, 64]
    ]), 160, 192, 336)
    a6 = xa_asm(
        xa_ecc_run_seq(a5, 0, 320, 328, [
            [sym("mul"), cons(sym("p"), 0), 128, 160],
            [sym("mul"), cons(sym("p"), 32), 192, 224],
            [sym("mul"), cons(sym("p"), 64), 160, 192]
        ]),
        mov_rm(0, 4, 344),
        and_ri(0, 1),
        cmp_ri(0, 0),
        jcc("e", ".Leda_d")
    )
    a7 = xa_ecc_run_seq(a6, 0, 320, 328, [[sym("mul"), cons(sym("p"), 96), 128, 224]])
    return xa_ecc_fused_exit(xa_asm(a7, label(".Leda_d")), 352, 11)

# One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`.
# local
def xa_ecc_lkp_body(acc, c, lp):
    a0 = xa_asm(
        acc,
        label(lp),
        mov_rr(10, 9),
        xor_rr(10, 8),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    )
    a1 = xa_aead_vx(xa_ecc_vmovq(a0, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1)
    a2 = xa_aead_vpor(xa_aead_vxm(a1, 1, 1, 1, 3, 219, 4, 6, 0, -1), 0, 0, 4)
    a3 = xa_aead_vpor(xa_aead_vxm(a2, 1, 1, 1, 3, 219, 4, 6, 32, -1), 1, 1, 4)
    a4 = (
        xa_aead_vpor(xa_aead_vxm(a3, 1, 1, 1, 3, 219, 4, 6, 64, -1), 2, 2, 4)
        if al_num_eq(c, 3)
        else a3
    )
    return xa_asm(a4, add_ri(6, (c * 32)), add_ri(9, 1), cmp_rr(9, 1), jcc("b", lp))

# Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1.
# local
def xa_ecc_lkp_exit(acc):
    return xa_asm(
        xa_aead_vzeroall(acc),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    )

# Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
# for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
# local
def xa_rt_ecc_lookup_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_ecc_lookup_hw"),
        cmp_ri(2, 3),
        jcc("e", ".Llkp_c3"),
        cmp_ri(1, 8),
        jcc("ne", ".Llkp_c2"),
        mov_ri(10, 8),
        cmp_ri(8, 8),
        cmovcc("b", 10, 8)
    )
    a1 = xa_aead_vx(xa_aead_vpsrld(xa_aead_vx(xa_aead_vx(xa_aead_vx(xa_ecc_vmovq(a0, 7, 10), 1, 1, 2, 0, 88, 7, 7, -1), 1, 1, 1, 8, 239, 8, 8, -1), 1, 1, 1, 8, 118, 9, 8, -1), 9, 9, 31), 1, 1, 1, 9, 254, 6, 9, -1)
    a2 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_exit(xa_ecc_lkp_c2e8(a1, 0)), label(".Llkp_c2"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    )
    a3 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_body(a2, 2, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    )
    a4 = xa_asm(xa_ecc_lkp_body(a3, 3, ".Llkp_3"), label(".Llkp_st"))
    a5 = xa_asm(xa_aead_yst(xa_aead_yst(a4, 7, 0, 0), 7, 32, 1), cmp_ri(2, 3), jcc("ne", ".Llkp_dn"))
    return xa_ecc_lkp_exit(xa_asm(xa_aead_yst(a5, 7, 64, 2), label(".Llkp_dn")))

# Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
# and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
# local
def xa_rt_ecc_probe_onto(acc):
    return xa_rt_env_cpuid_probe_onto(acc, "rt_ecc_hw_probe", ".Lecp_", [1162431553, 1330536270, 1599555679, 1027818309], 524576, 1, 3, 0, 0)

# True when the field VM is present in the shaken runtime routine set `rt-names`.
def xa_rt_ecc_needed_p(rt_names):
    return al_bool((not (xa_sb_has_p("rt_w1d_ecc_hw_flags", rt_names) is None)))

# Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves.
def xa_rt_ecc_x64_ir():
    return xa_append_fast(
        reverse(xa_rt_ecc_lookup_onto(xa_rt_ed_add_onto(xa_rt_ed_dbl_onto(xa_rt_p256_madd_onto(xa_rt_p256_dbl_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_sq_onto(xa_rt_ecc_mul_onto(xa_rt_ecc_sq_onto(xa_rt_ecc_mul_onto(xa_rt_ecc_probe_onto(None), "rt_fe25519_mul_hw", 0), "rt_fe25519_sq_hw", 0), "rt_p256_mont_mul_hw", 1), "rt_p256_mont_sq_hw", 1), "rt_fe25519_add_hw", 0, None), "rt_fe25519_sub_hw", 0, True), "rt_p256_add_hw", 1, None), "rt_p256_sub_hw", 1, True))))))),
        xa_rt_p384_x64_ir()
    )

# Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`.
# local
def xa_modexp_adx_m(acc, pfx, dst, base, disp):
    return xa_aead_emit_bytes(acc, cons(
        pfx,
        cons(
            (72 + (4 if (dst >= 8) else 0) + (1 if (base >= 8) else 0)),
            cons(15, cons(56, cons(246, xa_aead_memop(dst, base, disp))))
        )
    ))

# Emit `sbb r64, [base + disp]`.
# local
def xa_modexp_sbbq_m(acc, dst, base, disp):
    return xa_aead_gm(acc, [27], dst, base, disp, None)

# Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`.
# local
def xa_modexp_limb(acc, k, lo, hi_dst, hi_prev):
    o = (k * 8)
    a0 = xa_aead_mulx_m(acc, hi_dst, lo, 6, o)
    a1 = xa_modexp_adx_m(a0, 102, lo, 7, o)
    a2 = xa_ecc_adx(a1, 243, lo, hi_prev)
    return xa_aead_stq(a2, 7, o, lo)

# Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`).
# local
def xa_modexp_limb4(acc, k0):
    return xa_modexp_limb(xa_modexp_limb(xa_modexp_limb(xa_modexp_limb(acc, k0, 0, 11, 10), (k0 + 1), 9, 10, 11), (k0 + 2), 0, 11, 10), (k0 + 3), 9, 10, 11)

# Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`).
# local
def xa_modexp_madd_loop(acc, lp8, lp4, lp1c, lp1, lpd):
    lp16 = (lp8 + "x")
    a0 = xa_asm(acc, cmp_ri(1, 16), jcc("b", (lp8 + "c")), label(lp16), xor_rr(0, 0))
    a1 = xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(a0, 0), 4), 8), 12)
    a2 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a1, 102, 10, 8), 243, 10, 8),
        add_ri(6, 128),
        add_ri(7, 128),
        sub_ri(1, 16),
        cmp_ri(1, 16),
        jcc("ae", lp16),
        label((lp8 + "c")),
        cmp_ri(1, 8),
        jcc("b", (lp4 + "c")),
        label(lp8),
        xor_rr(0, 0)
    )
    a3 = xa_modexp_limb4(xa_modexp_limb4(a2, 0), 4)
    a4 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a3, 102, 10, 8), 243, 10, 8),
        add_ri(6, 64),
        add_ri(7, 64),
        sub_ri(1, 8),
        label((lp4 + "c")),
        cmp_ri(1, 4),
        jcc("b", lp1c),
        label(lp4),
        xor_rr(0, 0)
    )
    a5 = xa_modexp_limb4(a4, 0)
    a6 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a5, 102, 10, 8), 243, 10, 8),
        add_ri(6, 32),
        add_ri(7, 32),
        sub_ri(1, 4),
        label(lp1c),
        cmp_ri(1, 0),
        jcc("e", lpd),
        label(lp1),
        xor_rr(0, 0)
    )
    a7 = xa_modexp_limb(a6, 0, 0, 11, 10)
    return xa_asm(
        xa_ecc_adx(xa_ecc_adx(xa_asm(a7, mov_rr(10, 11)), 102, 10, 8), 243, 10, 8),
        add_ri(6, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", lp1),
        label(lpd)
    )

# Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
# `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
# local
def xa_modexp_sos_reduce(acc, pfx):
    a0 = xa_asm(
        acc,
        xor_rr(8, 8),
        xor_rr(12, 12),
        mov_rr(5, 15),
        mov_mr(4, 8, 14),
        label((pfx + "ro")),
        mov_rm(7, 4, 8)
    )
    a1 = xa_aead_imulq_m(xa_aead_ldq(a0, 2, 7, 0), 2, 14, 1040)
    a2 = xa_asm(a1, mov_rr(6, 13), mov_rr(1, 15), xor_rr(10, 10))
    a3 = xa_modexp_madd_loop(a2, (pfx + "r8"), (pfx + "r4"), (pfx + "r1c"), (pfx + "r1"), (pfx + "rd"))
    a4 = xa_aead_stq(xa_asm(
        xa_aead_ldq(a3, 0, 7, 0),
        add_rr(0, 10),
        mov_rr(9, 8),
        adc_rr(9, 8),
        add_rr(0, 12),
        adc_rr(9, 8)
    ), 7, 0, 0)
    a5 = xa_asm(
        a4,
        mov_rr(12, 9),
        mov_rm(0, 4, 8),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        sub_ri(5, 1),
        jcc("ne", (pfx + "ro")),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(8, 13),
        mov_rr(1, 15),
        xor_rr(9, 9),
        label((pfx + "sb"))
    )
    a6 = xa_aead_stq(xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_ldq(a5, 0, 6, 0), add_rr(9, 9)), 0, 8, 0), sbb_rr(9, 9)), 7, 0, 0)
    a7 = xa_asm(
        a6,
        add_ri(6, 8),
        add_ri(8, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", (pfx + "sb")),
        mov_rr(0, 12),
        add_rr(9, 9)
    )
    a8 = xa_asm(
        xa_ecc_grp1_i8(a7, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(1, 15),
        label((pfx + "sl"))
    )
    a9 = xa_asm(xa_aead_ldq(xa_aead_ldq(a8, 0, 7, 0), 2, 6, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2))
    return xa_asm(xa_aead_stq(a9, 7, 0, 0), add_ri(7, 8), add_ri(6, 8), sub_ri(1, 1), jcc("ne", (pfx + "sl")))

# Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub.
# local
def xa_modexp_leaf_exit(acc, fsz):
    return xa_asm(
        acc,
        add_ri(4, fsz),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    )

# Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
# 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
# local
def xa_rt_mont_mul_hw_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_mont_mul_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 24),
        mov_mr(4, 0, 7),
        mov_mr(4, 8, 2),
        mov_rr(12, 6),
        mov_rr(13, 1),
        mov_rr(14, 8),
        mov_rr(15, 9),
        mov_rr(3, 9),
        shl_ri(3, 3),
        xor_rr(0, 0),
        mov_rr(7, 14),
        mov_rr(1, 15),
        shl_ri(1, 1),
        label(".Lmm_z")
    )
    a1 = xa_asm(
        xa_aead_stq(a0, 7, 0, 0),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmm_z"),
        mov_rr(5, 15),
        xor_rr(8, 8),
        mov_mr(4, 16, 14),
        label(".Lmm_out"),
        mov_rm(0, 4, 8)
    )
    a2 = xa_asm(
        xa_aead_ldq(a1, 2, 0, 0),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        mov_rr(6, 12),
        mov_rm(7, 4, 16),
        mov_rr(1, 15),
        xor_rr(10, 10)
    )
    a3 = xa_modexp_madd_loop(a2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md")
    a4 = xa_asm(
        xa_aead_stq(a3, 7, 0, 10),
        mov_rm(0, 4, 16),
        add_ri(0, 8),
        mov_mr(4, 16, 0),
        sub_ri(5, 1),
        jcc("ne", ".Lmm_out")
    )
    return xa_modexp_leaf_exit(xa_modexp_sos_reduce(a4, ".Lmm_"), 24)

# Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
# Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
# local
def xa_rt_mont_sqr_hw_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_mont_sqr_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 40),
        mov_mr(4, 0, 7),
        mov_mr(4, 16, 9),
        mov_rr(12, 6),
        mov_rr(13, 2),
        mov_rr(14, 1),
        mov_rr(15, 8),
        mov_rr(3, 8),
        shl_ri(3, 3),
        label(".Lms_cnt"),
        xor_rr(0, 0),
        mov_rr(7, 14),
        mov_rr(1, 15),
        shl_ri(1, 1),
        label(".Lms_z")
    )
    a1 = xa_asm(
        xa_aead_stq(a0, 7, 0, 0),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lms_z"),
        cmp_ri(15, 1),
        jcc("be", ".Lms_dg0"),
        xor_rr(8, 8),
        mov_rr(5, 15),
        sub_ri(5, 1),
        mov_mr(4, 24, 12),
        mov_rr(0, 14),
        add_ri(0, 8),
        mov_mr(4, 32, 0),
        label(".Lms_tri"),
        mov_rm(6, 4, 24)
    )
    a2 = xa_asm(
        xa_aead_ldq(a1, 2, 6, 0),
        add_ri(6, 8),
        mov_mr(4, 24, 6),
        mov_rm(7, 4, 32),
        mov_rr(1, 5),
        xor_rr(10, 10)
    )
    a3 = xa_modexp_madd_loop(a2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td")
    a4 = xa_asm(
        xa_aead_stq(a3, 7, 0, 10),
        mov_rm(0, 4, 32),
        add_ri(0, 16),
        mov_mr(4, 32, 0),
        sub_ri(5, 1),
        jcc("ne", ".Lms_tri"),
        label(".Lms_dg0"),
        mov_rr(6, 12),
        mov_rr(7, 14),
        mov_rr(1, 15),
        xor_rr(10, 10),
        xor_rr(11, 11),
        label(".Lms_dg")
    )
    a5 = xa_aead_ldq(xa_aead_ldq(xa_aead_mulx(xa_aead_ldq(a4, 2, 6, 0), 9, 0, 2), 8, 7, 0), 5, 7, 8)
    a6 = xa_asm(
        a5,
        add_rr(8, 8),
        adc_rr(5, 5),
        sbb_rr(2, 2),
        neg_r(2),
        or_rr(8, 10),
        mov_rr(10, 2),
        add_rr(11, 11),
        adc_rr(8, 0),
        adc_rr(5, 9),
        sbb_rr(11, 11)
    )
    a7 = xa_asm(
        xa_aead_stq(xa_aead_stq(a6, 7, 0, 8), 7, 8, 5),
        add_ri(6, 8),
        add_ri(7, 16),
        sub_ri(1, 1),
        jcc("ne", ".Lms_dg")
    )
    a8 = xa_asm(
        xa_modexp_sos_reduce(a7, ".Lms_"),
        mov_rm(12, 4, 0),
        mov_rm(0, 4, 16),
        sub_ri(0, 1),
        mov_mr(4, 16, 0),
        jcc("ne", ".Lms_cnt")
    )
    return xa_modexp_leaf_exit(a8, 40)

# Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
# Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
# local
def xa_rt_mont_gather_hw_onto(acc):
    a0 = xa_asm(
        xa_aead_vzeroall(xa_asm(acc, label("rt_mont_gather_hw"), push(3))),
        shl_ri(1, 3),
        mov_rr(8, 7),
        mov_rr(9, 1),
        xor_rr(0, 0),
        label(".Lmg_z")
    )
    a1 = xa_asm(
        xa_aead_stq(a0, 8, 0, 0),
        add_ri(8, 8),
        sub_ri(9, 8),
        jcc("ne", ".Lmg_z"),
        xor_rr(8, 8),
        label(".Lmg_out"),
        mov_rr(10, 8),
        xor_rr(10, 2),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    )
    a2 = xa_asm(
        xa_aead_vx(xa_ecc_vmovq(a1, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1),
        mov_rr(0, 7),
        mov_rr(9, 1),
        cmp_ri(9, 32),
        jcc("b", ".Lmg_1c"),
        label(".Lmg_4")
    )
    a3 = xa_aead_yst(xa_aead_vpor(xa_aead_vxm(xa_aead_yld(a2, 0, 0, 0), 1, 1, 1, 3, 219, 1, 6, 0, -1), 0, 0, 1), 0, 0, 0)
    a4 = xa_asm(
        a3,
        add_ri(0, 32),
        add_ri(6, 32),
        sub_ri(9, 32),
        cmp_ri(9, 32),
        jcc("ae", ".Lmg_4"),
        label(".Lmg_1c"),
        cmp_ri(9, 0),
        jcc("e", ".Lmg_nx"),
        label(".Lmg_1")
    )
    a5 = xa_aead_stq(xa_asm(xa_aead_ldq(xa_aead_ldq(a4, 11, 6, 0), 3, 0, 0), and_rr(11, 10), or_rr(3, 11)), 0, 0, 3)
    a6 = xa_asm(
        a5,
        add_ri(0, 8),
        add_ri(6, 8),
        sub_ri(9, 8),
        jcc("ne", ".Lmg_1"),
        label(".Lmg_nx"),
        add_ri(8, 1),
        cmp_ri(8, 16),
        jcc("b", ".Lmg_out")
    )
    return xa_asm(
        xa_aead_vzeroall(a6),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    )

# Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
# Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
# local
def xa_rt_mont_rmodn_hw_onto(acc):
    a0 = xa_asm(
        acc,
        label("rt_mont_rmodn_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        mov_rr(12, 7),
        mov_rr(13, 6),
        mov_rr(14, 2),
        mov_rr(15, 1),
        xor_rr(0, 0),
        mov_rr(7, 12),
        mov_rr(1, 15),
        label(".Lmr_z")
    )
    a1 = xa_asm(xa_aead_stq(a0, 7, 0, 0), add_ri(7, 8), sub_ri(1, 1), jcc("ne", ".Lmr_z"), mov_ri(0, 1))
    a2 = xa_asm(
        xa_aead_stq(a1, 12, 0, 0),
        mov_rr(5, 15),
        shl_ri(5, 6),
        label(".Lmr_bit"),
        mov_rr(7, 12),
        mov_rr(6, 13),
        mov_rr(3, 14),
        mov_rr(1, 15),
        xor_rr(8, 8),
        xor_rr(9, 9),
        label(".Lmr_p1")
    )
    a3 = xa_asm(
        xa_aead_ldq(a2, 0, 7, 0),
        mov_rr(10, 0),
        shl_ri(10, 1),
        or_rr(10, 8),
        shr_ri(0, 63),
        mov_rr(8, 0)
    )
    a4 = xa_aead_stq(xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_stq(a3, 7, 0, 10), add_rr(9, 9)), 10, 6, 0), sbb_rr(9, 9)), 3, 0, 10)
    a5 = xa_asm(
        a4,
        add_ri(7, 8),
        add_ri(6, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p1"),
        mov_rr(0, 8),
        add_rr(9, 9)
    )
    a6 = xa_asm(
        xa_ecc_grp1_i8(a5, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rr(7, 12),
        mov_rr(3, 14),
        mov_rr(1, 15),
        label(".Lmr_p2")
    )
    a7 = xa_asm(xa_aead_ldq(xa_aead_ldq(a6, 0, 3, 0), 2, 7, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2))
    a8 = xa_asm(
        xa_aead_stq(a7, 7, 0, 0),
        add_ri(7, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p2"),
        sub_ri(5, 1),
        jcc("ne", ".Lmr_bit")
    )
    return xa_asm(
        a8,
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        mov_ri(0, 1),
        ret()
    )

# Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
# and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
# local
def xa_rt_modexp_probe_onto(acc):
    return xa_rt_env_cpuid_probe_onto(acc, "rt_modexp_hw_probe", ".Lmep_", [1162431553, 1330536270, 1599555679, 1027886925], 524576, 1, 3, 0, 0)

# True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`.
def xa_rt_modexp_needed_p(rt_names):
    return al_bool((not (xa_sb_has_p("rt_w1d_modexp_hw_flags", rt_names) is None)))

# Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf.
def xa_rt_modexp_x64_ir():
    return reverse(xa_rt_mont_rmodn_hw_onto(xa_rt_mont_gather_hw_onto(xa_rt_mont_sqr_hw_onto(xa_rt_mont_mul_hw_onto(xa_rt_modexp_probe_onto(None))))))

