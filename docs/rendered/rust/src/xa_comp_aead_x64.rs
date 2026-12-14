// [Alien pure view (rust) | 276 fns, 0 structs | 0 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored

/// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
fn xa_aead_emit_bytes(acc: Val, bs: Val) -> Val {
    xa_asm(acc, ascii(xa_md_bytes_loop(bs, None)))
}

/// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
fn xa_aead_store_u32s(acc: Val, tmp: Val, off: Val, ws: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_aead_store_u32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))
    }
}

/// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
fn xa_aead_load_xmm128(acc: Val, xmm: Val, tmp: Val, off: Val, ws: Val) -> Val {
    xa_asm(xa_aead_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))
}

/// Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB).
// local
fn xa_aead_sse2(acc: Val, opc2: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_aead_emit_bytes(acc, (if (rex == 0) { vec![102, 15, opc2, m] } else { vec![102, rex, 15, opc2, m] }))
}

/// Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD).
// local
fn xa_aead_sse38(acc: Val, opc3: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_aead_emit_bytes(acc, (if (rex == 0) { vec![102, 15, 56, opc3, m] } else { vec![102, rex, 15, 56, opc3, m] }))
}

/// Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44).
// local
fn xa_aead_sse3a_imm(acc: Val, opc3: Val, dst: Val, src: Val, imm: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_aead_emit_bytes(acc, if (rex == 0) {
        vec![102, 15, 58, opc3, m, imm]
    } else {
        vec![102, rex, 15, 58, opc3, m, imm]
    })
}

/// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad).
// local
fn xa_aead_sse_shift(acc: Val, opc: Val, ext: Val, dst: Val, imm: Val) -> Val {
    let rex = xa_md_rex(0, dst);
    let m = xa_md_modrm(ext, dst);
    xa_aead_emit_bytes(acc, (if (rex == 0) { vec![102, 15, opc, m, imm] } else { vec![102, rex, 15, opc, m, imm] }))
}

/// Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8).
// local
fn xa_aead_vex256(acc: Val, mmmmm: Val, vvvv: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    let r_inv = (if (reg >= 8) { 0 } else { 128 });
    let b_inv = (if (rm >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + mmmmm);
    let b2 = (((15 - vvvv) * 8) + 5);
    let m = xa_md_modrm(reg, rm);
    xa_aead_emit_bytes(acc, (if (imm < 0) { vec![196, b1, b2, opc, m] } else { vec![196, b1, b2, opc, m, imm] }))
}

/// Emit `aesenc dst, src`.
// local
fn xa_aead_aesenc(acc: Val, dst: Val, src: Val) -> Val {
    xa_aead_sse38(acc, 220, dst, src)
}

/// Emit `aesenclast dst, src`.
// local
fn xa_aead_aesenclast(acc: Val, dst: Val, src: Val) -> Val {
    xa_aead_sse38(acc, 221, dst, src)
}

/// Emit `aeskeygenassist dst, src, imm8`.
// local
fn xa_aead_aeskeygen(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_sse3a_imm(acc, 223, dst, src, imm)
}

/// Emit `pclmulqdq dst, src, imm8`.
// local
fn xa_aead_pclmul(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_sse3a_imm(acc, 68, dst, src, imm)
}

/// Emit `pslldq dst, imm8` (byte shift left).
// local
fn xa_aead_pslldq(acc: Val, dst: Val, imm: Val) -> Val {
    xa_aead_sse_shift(acc, 115, 7, dst, imm)
}

/// Emit `psrldq dst, imm8` (byte shift right).
// local
fn xa_aead_psrldq(acc: Val, dst: Val, imm: Val) -> Val {
    xa_aead_sse_shift(acc, 115, 3, dst, imm)
}

/// Emit `psllq dst, imm8` (64-bit lane shift left).
// local
fn xa_aead_psllq(acc: Val, dst: Val, imm: Val) -> Val {
    xa_aead_sse_shift(acc, 115, 6, dst, imm)
}

/// Emit `psrlq dst, imm8` (64-bit lane shift right).
// local
fn xa_aead_psrlq(acc: Val, dst: Val, imm: Val) -> Val {
    xa_aead_sse_shift(acc, 115, 2, dst, imm)
}

/// Emit `psrad dst, imm8` (32-bit lane arithmetic shift right).
// local
fn xa_aead_psrad(acc: Val, dst: Val, imm: Val) -> Val {
    xa_aead_sse_shift(acc, 114, 4, dst, imm)
}

/// Emit `pand dst, src`.
// local
fn xa_aead_pand(acc: Val, dst: Val, src: Val) -> Val {
    xa_aead_sse2(acc, 219, dst, src)
}

/// Emit `por dst, src`.
// local
fn xa_aead_por(acc: Val, dst: Val, src: Val) -> Val {
    xa_aead_sse2(acc, 235, dst, src)
}

/// Emit `vpshufd dst, src, imm8` (256-bit AVX2).
// local
fn xa_aead_vpshufd(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vex256(acc, 1, 0, 112, dst, src, imm)
}

/// Emit `vpslld dst, src, imm8` (256-bit AVX2).
// local
fn xa_aead_vpslld(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vex256(acc, 1, dst, 114, 6, src, imm)
}

/// Emit `vpsrld dst, src, imm8` (256-bit AVX2).
// local
fn xa_aead_vpsrld(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vex256(acc, 1, dst, 114, 2, src, imm)
}

/// Emit `vpor dst, src1, src2` (256-bit AVX2).
// local
fn xa_aead_vpor(acc: Val, dst: Val, src1: Val, src2: Val) -> Val {
    xa_aead_vex256(acc, 1, src1, 235, dst, src2, -1)
}

/// Emit `vinserti128 dst, src1, xmm_src2, imm8`.
// local
fn xa_aead_vinserti128(acc: Val, dst: Val, src1: Val, src2: Val, imm: Val) -> Val {
    xa_aead_vex256(acc, 3, src1, 56, dst, src2, imm)
}

/// Emit `vextracti128 xmm_dst, ymm_src, imm8`.
// local
fn xa_aead_vextracti128(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vex256(acc, 3, 0, 57, src, dst, imm)
}

/// Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4).
// local
fn xa_aead_le(v: Val, n: Val) -> Val {
    if (n == 1) {
        vec![(v & 255)]
    } else {
        vec![(v & 255), ((v >> 8) & 255), ((v >> 16) & 255), ((v >> 24) & 255)]
    }
}

/// ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
/// exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
/// and rbp/r13 never use the displacement-free mod 00 form).
// local
fn xa_aead_memopn(reg: Val, base: Val, disp: Val, sc: Val) -> Val {
    let rm = al_mod(base, 8);
    let q = al_div(disp, sc);
    let n = (if (((q * sc) == disp) && (q >= -128) && (q <= 127)) { 1 } else { 4 });
    let m = ((if (n == 1) { 64 } else { 128 }) + (al_mod(reg, 8) * 8) + rm);
    let d = (if (n == 1) { xa_aead_le(q, 1) } else { xa_aead_le(disp, 4) });
    cons(m, (if (rm == 4) { cons(36, d) } else { d }))
}

/// ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8).
// local
fn xa_aead_memop(reg: Val, base: Val, disp: Val) -> Val {
    xa_aead_memopn(reg, base, disp, 1)
}

/// Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
/// and trailing bytes `tail` (an imm8 or nil).
// local
fn xa_aead_gm(acc: Val, opcs: Val, reg: Val, base: Val, disp: Val, tail_2: Val) -> Val {
    xa_aead_emit_bytes(acc, cons(
        (72 + (if (reg >= 8) { 4 } else { 0 }) + (if (base >= 8) { 1 } else { 0 })),
        append(opcs, append(xa_aead_memop(reg, base, disp), tail_2))
    ))
}

/// Emit `mov r64, [base + disp]`.
// local
fn xa_aead_ldq(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![139], r, base, disp, None)
}

/// Emit `mov [base + disp], r64`.
// local
fn xa_aead_stq(acc: Val, base: Val, disp: Val, r: Val) -> Val {
    xa_aead_gm(acc, vec![137], r, base, disp, None)
}

/// Emit `add r64, [base + disp]`.
// local
fn xa_aead_addq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![3], r, base, disp, None)
}

/// Emit `adc r64, [base + disp]`.
// local
fn xa_aead_adcq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![19], r, base, disp, None)
}

/// Emit `xor r64, [base + disp]`.
// local
fn xa_aead_xorq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![51], r, base, disp, None)
}

/// Emit `imul r64, [base + disp]` (low 64 bits of the product).
// local
fn xa_aead_imulq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![15, 175], r, base, disp, None)
}

/// Emit `adc r64, imm8` (sign-extended imm8).
// local
fn xa_aead_adc_ri8(acc: Val, r: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![(72 + (if (r >= 8) { 1 } else { 0 })), 131, (208 + al_mod(r, 8)), (imm & 255)])
}

/// Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
/// 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
// local
fn xa_aead_vx(acc: Val, l: Val, pp: Val, mm: Val, v: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    let b1 = ((if (reg >= 8) { 0 } else { 128 }) + 64 + (if (rm >= 8) { 0 } else { 32 }) + mm);
    let b2 = (((15 - v) * 8) + (l * 4) + pp);
    let m = xa_md_modrm(reg, rm);
    xa_aead_emit_bytes(acc, (if (imm < 0) { vec![196, b1, b2, opc, m] } else { vec![196, b1, b2, opc, m, imm] }))
}

/// As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`.
// local
fn xa_aead_vxm(acc: Val, l: Val, pp: Val, mm: Val, v: Val, opc: Val, reg: Val, base: Val, disp: Val, imm: Val) -> Val {
    let b1 = ((if (reg >= 8) { 0 } else { 128 }) + 64 + (if (base >= 8) { 0 } else { 32 }) + mm);
    let b2 = (((15 - v) * 8) + (l * 4) + pp);
    xa_aead_emit_bytes(acc, cons(
        196,
        cons(
            b1,
            cons(
                b2,
                cons(opc, append(xa_aead_memop(reg, base, disp), (if (imm < 0) { None } else { vec![imm] })))
            )
        )
    ))
}

/// Emit `vmovdqu ymm, [base + disp]`.
// local
fn xa_aead_yld(acc: Val, y: Val, base: Val, disp: Val) -> Val {
    xa_aead_vxm(acc, 1, 2, 1, 0, 111, y, base, disp, -1)
}

/// Emit `vmovdqu [base + disp], ymm`.
// local
fn xa_aead_yst(acc: Val, base: Val, disp: Val, y: Val) -> Val {
    xa_aead_vxm(acc, 1, 2, 1, 0, 127, y, base, disp, -1)
}

/// Emit `vpaddd ymm_dst, ymm_src, [base + disp]`.
// local
fn xa_aead_ypaddd_m(acc: Val, dst: Val, src: Val, base: Val, disp: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 1, src, 254, dst, base, disp, -1)
}

/// Emit `vpxor ymm_dst, ymm_src, [base + disp]`.
// local
fn xa_aead_ypxor_m(acc: Val, dst: Val, src: Val, base: Val, disp: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 1, src, 239, dst, base, disp, -1)
}

/// Emit `vpshufb ymm_dst, ymm_src, [base + disp]`.
// local
fn xa_aead_ypshufb_m(acc: Val, dst: Val, src: Val, base: Val, disp: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 2, src, 0, dst, base, disp, -1)
}

/// Emit `vbroadcasti128 ymm, [base + disp]`.
// local
fn xa_aead_ybcast_m(acc: Val, y: Val, base: Val, disp: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 2, 0, 90, y, base, disp, -1)
}

/// Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`.
// local
fn xa_aead_vperm2i128(acc: Val, dst: Val, src1: Val, src2: Val, imm: Val) -> Val {
    xa_aead_vx(acc, 1, 1, 3, src1, 70, dst, src2, imm)
}

/// Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15).
// local
fn xa_aead_vprold(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        98,
        (209 + (if (src >= 8) { 0 } else { 32 })),
        (((15 - dst) * 8) + 5),
        40,
        114,
        (200 + al_mod(src, 8)),
        imm
    ])
}

/// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
/// `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
/// `mem` (EVEX.X stays set).
pub fn xa_aead_evp(ll: Val, pp: Val, mm: Val, w: Val, v: Val, reg: Val, rm: Val, mem: Val) -> Val {
    vec![
        98,
        ((if ((reg & 8) == 0) { 128 } else { 0 }) + (if (al_truthy(&(mem)) || (rm < 16)) { 64 } else { 0 }) + (if ((rm & 8) == 0) { 32 } else { 0 }) + (if (reg < 16) { 16 } else { 0 }) + mm),
        ((w * 128) + ((15 - (v & 15)) * 8) + 4 + pp),
        ((ll * 32) + (if (v < 16) { 8 } else { 0 }))
    ]
}

/// Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8.
// local
fn xa_aead_ev(acc: Val, ll: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, append(
        xa_aead_evp(ll, pp, mm, w, v, reg, rm, None),
        cons(opc, cons(xa_md_modrm(reg, rm), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

/// As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`.
// local
fn xa_aead_evm(acc: Val, ll: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, base: Val, disp: Val, n: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, append(
        xa_aead_evp(ll, pp, mm, w, v, reg, base, true),
        cons(opc, append(xa_aead_memopn(reg, base, disp, n), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

/// Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
/// vpclmulqdq, vpternlogq, vshufi64x2).
// local
fn xa_aead_z3(acc: Val, mm: Val, w: Val, opc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_aead_ev(acc, 2, 1, mm, w, a, opc, dst, b, imm)
}

/// Emit `vmovdqu64 zmm, [base + disp]`.
// local
fn xa_aead_zld(acc: Val, z: Val, base: Val, disp: Val) -> Val {
    xa_aead_evm(acc, 2, 2, 1, 1, 0, 111, z, base, disp, 64, -1)
}

/// Emit `vmovdqu64 [base + disp], zmm`.
// local
fn xa_aead_zst(acc: Val, base: Val, disp: Val, z: Val) -> Val {
    xa_aead_evm(acc, 2, 2, 1, 1, 0, 127, z, base, disp, 64, -1)
}

/// Emit `vpxord zmm_dst, zmm_a, zmm_b`.
// local
fn xa_aead_zxor(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_aead_z3(acc, 1, 0, 239, dst, a, b, -1)
}

/// Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes).
// local
fn xa_aead_zbcast(acc: Val, z: Val, off: Val) -> Val {
    xa_aead_evm(acc, 2, 1, 2, 0, 0, 90, z, 4, off, 16, -1)
}

/// Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched).
// local
fn xa_aead_mulx(acc: Val, hi: Val, lo: Val, src: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        196,
        ((if (hi >= 8) { 0 } else { 128 }) + 64 + (if (src >= 8) { 0 } else { 32 }) + 2),
        (128 + ((15 - lo) * 8) + 3),
        246,
        xa_md_modrm(hi, src)
    ])
}

/// Emit BMI2 `mulx hi, lo, [base + disp]`.
// local
fn xa_aead_mulx_m(acc: Val, hi: Val, lo: Val, base: Val, disp: Val) -> Val {
    xa_aead_emit_bytes(acc, cons(
        196,
        cons(
            ((if (hi >= 8) { 0 } else { 128 }) + 64 + (if (base >= 8) { 0 } else { 32 }) + 2),
            cons((128 + ((15 - lo) * 8) + 3), cons(246, xa_aead_memop(hi, base, disp)))
        )
    ))
}

/// Emit `vzeroall` (clears every ymm register, including key and keystream material).
// local
fn xa_aead_vzeroall(acc: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![197, 252, 119])
}

/// Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores.
// local
fn xa_aead_wipe16(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_aead_wipe16(xa_asm(acc, movdqu_mx(4, off, 1)), (off + 16), (n - 1))
    }
}

/// Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement).
// local
fn xa_aead_zero_xmms(acc: Val, i: Val) -> Val {
    if (i > 15) {
        acc
    } else {
        xa_aead_zero_xmms(xa_asm(acc, pxor_xx(i, i)), (i + 1))
    }
}

/// Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region.
// local
fn xa_aead_wipe_frame(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_aead_wipe_frame(xa_aead_yst(acc, 4, off, 0), (off + 32), (n - 1))
    }
}

/// Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
/// `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
/// 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
// local
fn xa_rt_aead_probe_onto(acc: Val) -> Val {
    xa_asm(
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
}

/// Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
/// `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
// local
fn xa_aead_rk_step(acc: Val, dst: Val, src: Val, rcon: Val, shuf: Val, off: Val) -> Val {
    let a1 = xa_aead_aeskeygen(acc, 1, src, rcon);
    let a2 = xa_asm(a1, pshufd_xxi(1, 1, shuf), movdqa_xx(2, dst));
    let a3 = xa_aead_pslldq(a2, 2, 4);
    let a4 = xa_asm(a3, pxor_xx(dst, 2));
    let a5 = xa_aead_pslldq(a4, 2, 4);
    let a6 = xa_asm(a5, pxor_xx(dst, 2));
    let a7 = xa_aead_pslldq(a6, 2, 4);
    xa_asm(a7, pxor_xx(dst, 2), pxor_xx(dst, 1), movdqu_mx(4, off, dst))
}

/// Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`.
// local
fn xa_aead_aes128_expand_loop(acc: Val, rcons: Val, off: Val) -> Val {
    if rcons.is_none() {
        acc
    } else {
        xa_aead_aes128_expand_loop(xa_aead_rk_step(acc, 0, 0, head(rcons), 255, off), tail(rcons), (off + 16))
    }
}

/// Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`.
// local
fn xa_aead_aes128_expand_onto(acc: Val) -> Val {
    xa_aead_aes128_expand_loop(xa_asm(acc, movdqu_xm(0, 7, 0), movdqu_mx(4, 0, 0)), vec![1, 2, 4, 8, 16, 32, 64, 128, 27, 54], 16)
}

/// Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
/// odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
// local
fn xa_aead_aes256_expand_loop(acc: Val, rcons: Val, off: Val) -> Val {
    let a1 = xa_aead_rk_step(acc, 0, 3, head(rcons), 255, off);
    if tail(rcons).is_none() {
        a1
    } else {
        xa_aead_aes256_expand_loop(xa_aead_rk_step(a1, 3, 0, 0, 170, (off + 16)), tail(rcons), (off + 32))
    }
}

/// Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`.
// local
fn xa_aead_aes256_expand_onto(acc: Val) -> Val {
    xa_aead_aes256_expand_loop(xa_asm(acc, movdqu_xm(0, 7, 0), movdqu_xm(3, 7, 16), movdqu_mx(4, 0, 0), movdqu_mx(4, 16, 3)), vec![1, 2, 4, 8, 16, 32, 64], 32)
}

/// Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`.
// local
fn xa_aead_expand_onto(acc: Val, nr: Val) -> Val {
    if (nr == 14) {
        xa_aead_aes256_expand_onto(acc)
    } else {
        xa_aead_aes128_expand_onto(acc)
    }
}

/// Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15).
// local
fn xa_aead_enc1_loop(acc: Val, blk: Val, rk_off: Val, last: Val) -> Val {
    if (rk_off == last) {
        xa_aead_aesenclast(xa_asm(acc, movdqu_xm(15, 4, last)), blk, 15)
    } else {
        xa_aead_enc1_loop(xa_aead_aesenc(xa_asm(acc, movdqu_xm(15, 4, rk_off)), blk, 15), blk, (rk_off + 16), last)
    }
}

/// Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
fn xa_aead_enc1(acc: Val, blk: Val, nr: Val) -> Val {
    xa_aead_enc1_loop(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(blk, 15)), blk, 16, (nr * 16))
}

/// Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15).
// local
fn xa_aead_enc4_loop(acc: Val, rk_off: Val, last: Val) -> Val {
    if (rk_off == last) {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, last));
        let a1 = xa_aead_aesenclast(a0, 0, 15);
        let a2 = xa_aead_aesenclast(a1, 1, 15);
        let a3 = xa_aead_aesenclast(a2, 2, 15);
        xa_aead_aesenclast(a3, 3, 15)
    } else {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, rk_off));
        let a1 = xa_aead_aesenc(a0, 0, 15);
        let a2 = xa_aead_aesenc(a1, 1, 15);
        let a3 = xa_aead_aesenc(a2, 2, 15);
        let a4 = xa_aead_aesenc(a3, 3, 15);
        xa_aead_enc4_loop(a4, (rk_off + 16), last)
    }
}

/// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
fn xa_aead_enc4(acc: Val, nr: Val) -> Val {
    xa_aead_enc4_loop(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)), 16, (nr * 16))
}

/// Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15).
// local
fn xa_aead_enc1_base_loop(acc: Val, base: Val, blk: Val, off: Val, last: Val) -> Val {
    let a0 = xa_asm(acc, movdqu_xm(15, base, off));
    let a1 = (if (off == last) { xa_aead_aesenclast(a0, blk, 15) } else { xa_aead_aesenc(a0, blk, 15) });
    if (off == last) {
        a1
    } else {
        xa_aead_enc1_base_loop(a1, base, blk, (off + 16), last)
    }
}

/// Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
/// On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
// local
fn xa_rt_aead_ecb_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_asm(
        xa_aead_enc1_base_loop(a0, 10, 3, 80, 224),
        movdqu_mx(2, 0, 3),
        pxor_xx(3, 3),
        pxor_xx(15, 15),
        xor_rr(0, 0),
        ret(),
        label(".Lecb_slow"),
        sub_ri(4, 184),
        mov_rm(7, 8, 0)
    );
    let a2 = xa_asm(
        xa_aead_aes128_expand_onto(a1),
        mov_rm(0, 8, 32),
        cmp_ri(0, 1),
        jcc("ne", ".Lecb_enc"),
        mov_rm(10, 8, 24)
    );
    let a3 = xa_asm(
        xa_aead_gcm_copy16(a2, 10, 64, 4, 0, 11),
        label(".Lecb_enc"),
        mov_rm(6, 8, 8),
        movdqu_xm(3, 6, 0)
    );
    let a4 = xa_aead_enc1(a3, 3, 10);
    xa_asm(
        xa_aead_zero_xmms(xa_aead_wipe16(xa_asm(a4, mov_rm(2, 8, 16), movdqu_mx(2, 0, 3), pxor_xx(1, 1)), 0, 11), 0),
        add_ri(4, 184),
        xor_rr(0, 0),
        ret()
    )
}

/// Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
/// with two PCLMULQDQ folds (clobbers xmm12, xmm14).
// local
fn xa_aead_ghash_reduce(acc: Val) -> Val {
    let a8 = xa_asm(acc, movdqa_xx(14, 12));
    let a9 = xa_aead_pclmul(a8, 14, 7, 0);
    let a10 = xa_asm(a9, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(14, 12));
    let a11 = xa_aead_pclmul(a10, 14, 7, 0);
    xa_asm(a11, pshufd_xxi(12, 12, 78), pxor_xx(12, 14), movdqa_xx(10, 13), pxor_xx(10, 12))
}

/// Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
/// into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
// local
fn xa_aead_ghash_fold(acc: Val) -> Val {
    let a4 = xa_asm(acc, pxor_xx(14, 12), pxor_xx(14, 13), movdqa_xx(15, 14));
    let a5 = xa_aead_pslldq(a4, 15, 8);
    let a6 = xa_aead_psrldq(a5, 14, 8);
    xa_aead_ghash_reduce(xa_asm(a6, pxor_xx(12, 15), pxor_xx(13, 14)))
}

/// Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
/// Clobbers xmm12, xmm13, xmm14, xmm15.
// local
fn xa_aead_ghash_mul(acc: Val) -> Val {
    let a0 = xa_asm(acc, movdqa_xx(12, 10), movdqa_xx(13, 10), pshufd_xxi(14, 10, 78), pxor_xx(14, 10));
    let a1 = xa_aead_pclmul(a0, 12, 8, 0);
    let a2 = xa_aead_pclmul(a1, 13, 8, 17);
    let a3 = xa_aead_pclmul(a2, 14, 9, 0);
    xa_aead_ghash_fold(a3)
}

/// Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
/// Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
// local
fn xa_aead_ghash_init_h(acc: Val) -> Val {
    let a0 = xa_asm(acc, pshufd_xxi(12, 8, 255));
    let a1 = xa_aead_psrad(a0, 12, 31);
    let a2 = xa_asm(a1, movdqa_xx(13, 8), movdqa_xx(14, 8));
    let a3 = xa_aead_psllq(a2, 13, 1);
    let a4 = xa_aead_psrlq(a3, 14, 63);
    let a5 = xa_aead_pslldq(a4, 14, 8);
    let a6 = xa_aead_por(a5, 13, 14);
    let a7 = xa_aead_load_xmm128(a6, 14, 0, 256, vec![1, 0, 0, 3254779904]);
    let a8 = xa_aead_pand(a7, 12, 14);
    xa_asm(a8, movdqa_xx(8, 13), pxor_xx(8, 12), pshufd_xxi(9, 8, 78), pxor_xx(9, 8))
}

/// Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12).
// local
fn xa_aead_store_hpow(acc: Val, hoff: Val) -> Val {
    xa_asm(
        acc,
        movdqu_mx(4, hoff, 10),
        pshufd_xxi(12, 10, 78),
        pxor_xx(12, 10),
        movdqu_mx(4, (hoff + 64), 12)
    )
}

/// Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`.
// local
fn xa_aead_gcm_hpowers_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, movdqu_mx(4, 320, 8), movdqu_mx(4, 384, 9), movdqa_xx(10, 8));
    let a1 = xa_aead_store_hpow(xa_aead_ghash_mul(a0), 336);
    let a2 = xa_aead_store_hpow(xa_aead_ghash_mul(a1), 352);
    xa_aead_store_hpow(xa_aead_ghash_mul(a2), 368)
}

/// Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15).
// local
fn xa_aead_ghash_block(acc: Val, blk: Val) -> Val {
    xa_aead_ghash_mul(xa_asm(acc, pshufb_xx(blk, 6), pxor_xx(10, blk)))
}

/// Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
/// `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
// local
fn xa_aead_ghash_acc(acc: Val, blk: Val, hoff: Val, moff: Val, first: Val) -> Val {
    let a0 = xa_asm(acc, movdqu_xm(15, 4, hoff), movdqa_xx(4, blk), movdqa_xx(5, blk));
    let a1 = xa_aead_pclmul(xa_aead_pclmul(a0, 4, 15, 0), 5, 15, 17);
    let a2 = xa_asm(a1, pshufd_xxi(15, blk, 78), pxor_xx(15, blk), movdqu_xm(blk, 4, moff));
    let a3 = xa_aead_pclmul(a2, 15, blk, 0);
    if al_truthy(&(first)) {
        xa_asm(a3, movdqa_xx(12, 4), movdqa_xx(13, 5), movdqa_xx(14, 15))
    } else {
        xa_asm(a3, pxor_xx(12, 4), pxor_xx(13, 5), pxor_xx(14, 15))
    }
}

/// Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
/// X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
// local
fn xa_aead_ghash4(acc: Val) -> Val {
    let a0 = xa_asm(acc, pshufb_xx(0, 6), pshufb_xx(1, 6), pshufb_xx(2, 6), pshufb_xx(3, 6), pxor_xx(0, 10));
    let a1 = xa_aead_ghash_acc(a0, 0, 368, 432, true);
    let a2 = xa_aead_ghash_acc(a1, 1, 352, 416, None);
    let a3 = xa_aead_ghash_acc(a2, 2, 336, 400, None);
    let a4 = xa_aead_ghash_acc(a3, 3, 320, 384, None);
    xa_aead_ghash_fold(a4)
}

/// GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
/// The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
// local
fn xa_aead_ghash_partial(acc: Val, lbl_pfx: Val, fast_aad_p: Val) -> Val {
    let a0 = if al_truthy(&(fast_aad_p)) {
        xa_asm(
            acc,
            cmp_ri(1, 12),
            jcc("e", concat(lbl_pfx, "_12")),
            cmp_ri(1, 5),
            jcc("ne", concat(lbl_pfx, "_cp")),
            mov_rm32(0, 6, 0),
            movzx_rm8(2, 6, 4),
            shl_ri(2, 32),
            or_rr(0, 2),
            movq_xr(0, 0),
            jmp(concat(lbl_pfx, "_gh")),
            label(concat(lbl_pfx, "_cp"))
        )
    } else {
        acc
    };
    let a1 = xa_asm(
        a0,
        pxor_xx(0, 0),
        movdqu_mx(4, 256, 0),
        xor_rr(2, 2),
        label(concat(lbl_pfx, "_cpl")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 256),
        add_rr(10, 2),
        mov_mr8(10, 0, 0),
        add_ri(6, 1),
        add_ri(2, 1),
        cmp_rr(2, 1),
        jcc("b", concat(lbl_pfx, "_cpl")),
        movdqu_xm(0, 4, 256)
    );
    let a2 = if al_truthy(&(fast_aad_p)) {
        xa_asm(
            xa_aead_sse2(xa_aead_emit_bytes(xa_asm(a1, jmp(concat(lbl_pfx, "_gh")), label(concat(lbl_pfx, "_12"))), vec![243, 15, 126, 6, 102, 15, 110, 78, 8]), 108, 0, 1),
            label(concat(lbl_pfx, "_gh"))
        )
    } else {
        a1
    };
    xa_aead_ghash_block(a2, 0)
}

/// Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast).
// local
fn xa_aead_yaes_m(acc: Val, y: Val, off: Val, last: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 2, y, (if al_truthy(&(last)) { 221 } else { 220 }), y, 4, off, -1)
}

/// Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`.
// local
fn xa_aead_yclmul_m(acc: Val, dst: Val, src: Val, off: Val, imm: Val) -> Val {
    xa_aead_vxm(acc, 1, 1, 3, src, 68, dst, 4, off, imm)
}

/// Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination).
// local
fn xa_aead_xvpxor(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_aead_vx(acc, 0, 1, 1, a, 239, dst, b, -1)
}

/// Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`.
// local
fn xa_aead_yenc4_loop(acc: Val, r: Val, nr: Val) -> Val {
    let off = (448 + (32 * r));
    let lst = (r == nr);
    let a0 = xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(acc, 0, off, lst), 1, off, lst), 2, off, lst), 3, off, lst);
    if al_truthy(&(lst)) {
        a0
    } else {
        xa_aead_yenc4_loop(a0, (r + 1), nr)
    }
}

/// Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR).
// local
fn xa_aead_yenc4(acc: Val, nr: Val) -> Val {
    xa_aead_yenc4_loop(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448), 3, 3, 4, 448), 1, nr)
}

/// Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
/// ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
// local
fn xa_aead_yghash_acc(acc: Val, c: Val, j: Val, first: Val) -> Val {
    let off = (928 + (32 * j));
    if al_truthy(&(first)) {
        xa_asm(
            xa_aead_yclmul_m(xa_aead_yclmul_m(xa_aead_yclmul_m(xa_aead_yclmul_m(acc, 12, c, off, 0), 13, c, off, 17), 14, c, off, 1), 15, c, off, 16),
            vpxor_yyy(14, 14, 15)
        )
    } else {
        let a0 = xa_asm(xa_aead_yclmul_m(acc, 15, c, off, 0), vpxor_yyy(12, 12, 15));
        let a1 = xa_asm(xa_aead_yclmul_m(a0, 15, c, off, 17), vpxor_yyy(13, 13, 15));
        let a2 = xa_asm(xa_aead_yclmul_m(a1, 15, c, off, 1), vpxor_yyy(14, 14, 15));
        xa_asm(xa_aead_yclmul_m(a2, c, c, off, 16), vpxor_yyy(14, 14, c))
    }
}

/// Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15).
// local
fn xa_aead_yfold_lanes(acc: Val, r: Val) -> Val {
    xa_aead_xvpxor(xa_aead_vextracti128(acc, 15, r, 1), r, r, 15)
}

/// Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
/// X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
/// lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
// local
fn xa_aead_yghash8(acc: Val, c0: Val, c1: Val, c2: Val, c3: Val) -> Val {
    let a0 = xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(acc, c0, c0, 4, 1216), c1, c1, 4, 1216), c2, c2, 4, 1216), c3, c3, 4, 1216);
    let a1 = xa_aead_yghash_acc(xa_aead_yghash_acc(a0, c0, 0, true), c1, 1, None);
    let a2 = xa_aead_yghash_acc(xa_aead_yghash_acc(a1, c2, 2, None), c3, 3, None);
    let a3 = xa_aead_yfold_lanes(xa_aead_yfold_lanes(xa_aead_yfold_lanes(a2, 12), 13), 14);
    let a4 = xa_aead_xvpxor(xa_aead_vxm(a3, 0, 1, 3, 10, 68, 15, 4, 928, 0), 12, 12, 15);
    let a5 = xa_aead_xvpxor(xa_aead_vxm(a4, 0, 1, 3, 10, 68, 15, 4, 928, 17), 13, 13, 15);
    let a6 = xa_aead_xvpxor(xa_aead_vxm(a5, 0, 1, 3, 10, 68, 15, 4, 928, 1), 14, 14, 15);
    let a7 = xa_aead_xvpxor(xa_aead_vxm(a6, 0, 1, 3, 10, 68, 15, 4, 928, 16), 14, 14, 15);
    let a8 = xa_aead_xvpxor(xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a7, 0, 1, 1, 15, 115, 7, 14, 8), 0, 1, 1, 14, 115, 3, 14, 8), 12, 12, 15), 13, 13, 14);
    let a9 = xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a8, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78), 12, 12, 14);
    let a10 = xa_aead_xvpxor(xa_aead_vx(xa_aead_vx(a9, 0, 1, 3, 12, 68, 14, 7, 0), 0, 1, 1, 0, 112, 12, 12, 78), 12, 12, 14);
    xa_aead_xvpxor(a10, 10, 13, 12)
}

/// Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest).
pub fn xa_aead_push_n(acc: Val, xs: Val, k: Val) -> Val {
    if ((k == 0) || xs.is_none()) {
        cons(acc, xs)
    } else {
        xa_aead_push_n(cons(head(xs), acc), tail(xs), (k - 1))
    }
}

/// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3.
// local
fn xa_aead_yround(acc: Val, r: Val, nr: Val) -> Val {
    if (r == 0) {
        xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(acc, 0, 0, 4, 448), 1, 1, 4, 448), 2, 2, 4, 448), 3, 3, 4, 448)
    } else {
        let off = (448 + (32 * r));
        let lst = (r == nr);
        xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(xa_aead_yaes_m(acc, 0, off, lst), 1, off, lst), 2, off, lst), 3, off, lst)
    }
}

/// Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
/// forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
/// follow the last round.
// local
fn xa_aead_ystitch(acc: Val, r: Val, nr: Val, g: Val, k: Val, z: Val) -> Val {
    let pr = xa_aead_push_n((if al_truthy(&(z)) { xa_aead_zround(acc, r, nr) } else { xa_aead_yround(acc, r, nr) }), g, k);
    if (r == nr) {
        head(xa_aead_push_n(head(pr), tail(pr), 1000000))
    } else {
        xa_aead_ystitch(head(pr), (r + 1), nr, tail(pr), k, z)
    }
}

/// Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9.
// local
fn xa_aead_yenc_ghash(acc: Val, nr: Val) -> Val {
    let g = reverse(xa_aead_yghash8(None, 4, 5, 8, 9));
    let k = al_div((g.len() + nr), (nr + 1));
    xa_aead_ystitch(acc, 0, nr, g, k, None)
}

/// Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8.
// local
fn xa_aead_yctr(acc: Val) -> Val {
    let a0 = xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(acc, 0, 11, 4, 1056), 1, 11, 4, 1088), 2, 11, 4, 1120), 3, 11, 4, 1152);
    xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypaddd_m(a0, 11, 11, 4, 1184), 0, 0, 4, 1216), 1, 1, 4, 1216), 2, 2, 4, 1216), 3, 3, 4, 1216)
}

/// Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`.
// local
fn xa_aead_yxor_out(acc: Val, ds: Val, i: Val) -> Val {
    if ds.is_none() {
        acc
    } else {
        xa_aead_yxor_out(xa_aead_yst(xa_aead_vxm(acc, 1, 1, 1, i, 239, head(ds), 6, (32 * i), -1), 2, (32 * i), head(ds)), tail(ds), (i + 1))
    }
}

/// Emit `rsi += 128; rdx += 128; rcx -= 128`.
// local
fn xa_aead_yadvance(acc: Val) -> Val {
    xa_asm(acc, add_ri(6, 128), add_ri(2, 128), sub_ri(1, 128))
}

/// Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15).
// local
fn xa_aead_dup_slot(acc: Val, src: Val, dst: Val) -> Val {
    xa_asm(acc, movdqu_xm(15, 4, src), movdqu_mx(4, dst, 15), movdqu_mx(4, (dst + 16), 15))
}

/// Copy round keys rk[r..nr] into their broadcast slots.
// local
fn xa_aead_yrk_loop(acc: Val, r: Val, nr: Val) -> Val {
    if (r > nr) {
        acc
    } else {
        xa_aead_yrk_loop(xa_aead_dup_slot(acc, (16 * r), (448 + (32 * r))), (r + 1), nr)
    }
}

/// Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`.
// local
fn xa_aead_hpair(acc: Val, lo_src: Val, hi_src: Val, dst: Val) -> Val {
    xa_asm(
        acc,
        movdqu_xm(15, 4, lo_src),
        movdqu_mx(4, dst, 15),
        movdqu_xm(15, 4, hi_src),
        movdqu_mx(4, (dst + 16), 15)
    )
}

/// Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`.
// local
fn xa_aead_vaes_frame_tail(acc: Val, nr: Val) -> Val {
    let a6 = xa_aead_store_u32s(xa_aead_store_u32s(xa_aead_yrk_loop(acc, 0, nr), 0, 1056, vec![1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0]), 0, 1120, vec![5, 0, 0, 0, 6, 0, 0, 0, 7, 0, 0, 0, 8, 0, 0, 0]);
    let a7 = xa_aead_store_u32s(a6, 0, 1184, vec![8, 0, 0, 0, 8, 0, 0, 0]);
    xa_aead_store_u32s(a7, 0, 1216, vec![202182159, 134810123, 67438087, 66051, 202182159, 134810123, 67438087, 66051])
}

/// With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
/// H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
// local
fn xa_aead_vaes_setup(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(acc, mov_rm(0, 8, 72), and_ri(0, 72), cmp_ri(0, 8), jcc("ne", concat(p, "_novaes")));
    let a1 = xa_asm(xa_aead_ghash_mul(a0), movdqu_mx(4, 1248, 10));
    let a2 = xa_asm(xa_aead_ghash_mul(a1), movdqu_mx(4, 1264, 10));
    let a3 = xa_asm(xa_aead_ghash_mul(a2), movdqu_mx(4, 1280, 10));
    let a4 = xa_asm(xa_aead_ghash_mul(a3), movdqu_mx(4, 1296, 10));
    let a5 = xa_aead_hpair(xa_aead_hpair(xa_aead_hpair(xa_aead_hpair(a4, 1296, 1280, 928), 1264, 1248, 960), 368, 352, 992), 336, 320, 1024);
    xa_asm(xa_aead_vaes_frame_tail(a5, nr), label(concat(p, "_novaes")))
}

/// Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
/// r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
/// previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
/// 8 ciphertext blocks it is decrypting.
// local
fn xa_aead_vaes_ctr(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(
        xa_aead_vinserti128(xa_asm(
            acc,
            mov_rm(0, 8, 72),
            and_ri(0, 72),
            cmp_ri(0, 8),
            jcc("ne", concat(p, "_bulk4")),
            cmp_ri(1, 128),
            jcc("b", concat(p, "_bulk4")),
            vzeroupper()
        ), 11, 11, 11, 1),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_v8o"))
    );
    let a1 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc4(xa_aead_yctr(a0), nr), vec![4, 5, 8, 9], 0));
    let a2 = xa_asm(a1, label(concat(p, "_v8s")), cmp_ri(1, 128), jcc("b", concat(p, "_v8s_end")));
    let a3 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(xa_aead_yctr(a2), nr), vec![4, 5, 8, 9], 0));
    let a4 = xa_aead_yghash8(xa_asm(a3, jmp(concat(p, "_v8s")), label(concat(p, "_v8s_end"))), 4, 5, 8, 9);
    let a5 = xa_asm(
        a4,
        jmp(concat(p, "_v8_end")),
        label(concat(p, "_v8o")),
        cmp_ri(1, 128),
        jcc("b", concat(p, "_v8_end"))
    );
    let a6 = xa_aead_yctr(xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a5, 4, 6, 0), 5, 6, 32), 8, 6, 64), 9, 6, 96));
    let a7 = xa_aead_yadvance(xa_aead_yxor_out(xa_aead_yenc_ghash(a6, nr), vec![0, 1, 2, 3], 0));
    xa_asm(
        a7,
        jmp(concat(p, "_v8o")),
        label(concat(p, "_v8_end")),
        vzeroupper(),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    )
}

/// Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
/// `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
// local
fn xa_aead_zreduce(acc: Val, lo: Val, hi: Val, mid: Val, t: Val) -> Val {
    let a0 = xa_aead_ev(xa_aead_ev(acc, 2, 1, 1, 0, t, 115, 7, mid, 8), 2, 1, 1, 0, mid, 115, 3, mid, 8);
    let a1 = xa_aead_evm(xa_aead_zxor(xa_aead_zxor(a0, lo, lo, t), hi, hi, mid), 2, 1, 3, 0, lo, 68, t, 4, 1472, 64, 0);
    let a2 = xa_aead_evm(xa_aead_zxor(xa_aead_ev(a1, 2, 1, 1, 0, 0, 112, lo, lo, 78), lo, lo, t), 2, 1, 3, 0, lo, 68, t, 4, 1472, 64, 0);
    xa_aead_z3(xa_aead_ev(a2, 2, 1, 1, 0, 0, 112, lo, lo, 78), 3, 1, 37, hi, lo, t, 150)
}

/// Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
/// and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
/// and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
// local
fn xa_aead_zghash_part(acc: Val, nr: Val, q: Val, qk: Val, xin: Val, init: Val, red: Val) -> Val {
    let a0 = xa_aead_gcm_zghash_k_pair(
        xa_aead_gcm_zghash_k_pair(acc, 0, init, nr, q, qk, xin),
        2,
        None,
        nr,
        q,
        qk,
        xin
    );
    if al_truthy(&(red)) {
        xa_aead_xvpxor(xa_aead_vextracti128(xa_aead_vx(xa_aead_ev(xa_aead_zreduce(xa_aead_z3(a0, 3, 1, 37, 14, 8, 9, 150), 8, 9, 14, 12), 2, 1, 3, 1, 0, 59, 9, 12, 1), 1, 1, 1, 9, 239, 9, 12, -1), 12, 9, 1), 10, 9, 12)
    } else {
        a0
    }
}

/// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r).
// local
fn xa_aead_zround(acc: Val, r: Val, nr: Val) -> Val {
    let k = (16 + r);
    let o = (if (r == 0) { 239 } else { (if (r == nr) { 221 } else { 220 }) });
    let m = (if (r == 0) { 1 } else { 2 });
    xa_aead_z3(xa_aead_z3(xa_aead_z3(xa_aead_z3(acc, m, 0, o, 0, 0, k, -1), m, 0, o, 1, 1, k, -1), m, 0, o, 2, 2, k, -1), m, 0, o, 3, 3, k, -1)
}

/// Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16.
// local
fn xa_aead_zctr(acc: Val) -> Val {
    let a0 = xa_aead_z3(xa_aead_z3(acc, 1, 0, 254, 1, 13, 15, -1), 2, 0, 0, 0, 13, 31, -1);
    let a1 = xa_aead_z3(xa_aead_z3(a0, 1, 0, 254, 2, 1, 15, -1), 2, 0, 0, 1, 1, 31, -1);
    let a2 = xa_aead_z3(xa_aead_z3(a1, 1, 0, 254, 3, 2, 15, -1), 2, 0, 0, 2, 2, 31, -1);
    xa_aead_z3(xa_aead_z3(a2, 1, 0, 254, 13, 3, 15, -1), 2, 0, 0, 3, 3, 31, -1)
}

/// Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
/// then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
// local
fn xa_aead_zxor_out(acc: Val, ds: Val, i: Val) -> Val {
    if ds.is_none() {
        xa_asm(acc, add_ri(6, 256), add_ri(2, 256), sub_ri(1, 256))
    } else {
        xa_aead_zxor_out(xa_aead_zst(xa_aead_evm(acc, 2, 1, 1, 0, i, 239, head(ds), 6, (64 * i), 64, -1), 2, (64 * i), head(ds)), tail(ds), (i + 1))
    }
}

/// Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
/// list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
// local
fn xa_aead_zstep(acc: Val, nr: Val, g: Val, ds: Val) -> Val {
    let gl = reverse(g);
    xa_aead_zxor_out(xa_aead_ystitch(xa_aead_zctr(acc), 0, nr, gl, al_div((gl.len() + nr), (nr + 1)), true), ds, 0)
}

/// Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7.
// local
fn xa_aead_zld4(acc: Val) -> Val {
    xa_aead_zld(xa_aead_zld(xa_aead_zld(xa_aead_zld(acc, 4, 6, 0), 5, 6, 64), 6, 6, 128), 7, 6, 192)
}

/// Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r).
// local
fn xa_aead_zrk_loop(acc: Val, base: Val, off0: Val, r: Val, nr: Val) -> Val {
    if (r > nr) {
        acc
    } else {
        xa_aead_zrk_loop(xa_aead_evm(acc, 2, 1, 2, 0, 0, 90, (16 + r), base, (off0 + (16 * r)), 16, -1), base, off0, (r + 1), nr)
    }
}

/// Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
/// round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
// local
fn xa_aead_zsetup(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_aead_vxm(xa_aead_vxm(xa_aead_vxm(xa_aead_vxm(acc, 0, 1, 1, 11, 254, 0, 4, 304, -1), 0, 1, 1, 0, 254, 1, 4, 304, -1), 0, 1, 1, 1, 254, 2, 4, 304, -1), 0, 1, 1, 2, 254, 3, 4, 304, -1);
    let a1 = xa_aead_ev(xa_aead_ev(xa_aead_ev(a0, 2, 1, 3, 0, 0, 56, 13, 1, 1), 2, 1, 3, 0, 13, 56, 13, 2, 2), 2, 1, 3, 0, 13, 56, 13, 3, 3);
    let a2 = xa_aead_zbcast(xa_asm(a1, movdqu_mx(4, 1536, 6)), 31, 1536);
    let a3 = xa_aead_zst(xa_aead_zbcast(xa_asm(a2, movdqu_mx(4, 256, 7)), 12, 256), 4, 1472, 12);
    let a4 = xa_asm(a3, mov_rm(0, 8, 96), cmp_ri(0, 0), jcc("ne", concat(p, "_z_ch")));
    let a5 = xa_aead_gcm_zhpow_to(xa_aead_zrk_loop(a4, 4, 0, 0, nr), 4);
    let a6 = if (nr == 10) {
        xa_aead_ev(xa_aead_ev(xa_aead_ev(xa_aead_ev(a5, 2, 1, 1, 1, 0, 111, 27, 8, -1), 2, 1, 1, 1, 0, 111, 28, 4, -1), 2, 1, 1, 1, 0, 111, 29, 2, -1), 2, 1, 1, 1, 0, 111, 30, 0, -1)
    } else {
        a5
    };
    let a7 = xa_aead_zrk_loop(xa_asm(a6, mov_rr(10, 4), jmp(concat(p, "_z_hd")), label(concat(p, "_z_ch")), mov_rm(10, 8, 88)), 10, 64, 0, nr);
    let a8 = if (nr == 10) {
        xa_aead_zld(xa_aead_zld(xa_aead_zld(xa_aead_zld(a7, 27, 10, 960), 28, 10, 1024), 29, 10, 1088), 30, 10, 1152)
    } else {
        a7
    };
    xa_aead_zbcast(xa_aead_store_u32s(xa_asm(a8, label(concat(p, "_z_hd"))), 0, 256, vec![4, 0, 0, 0]), 15, 256)
}

/// Zero zmm`i`..zmm31 (vzeroupper does not reach them).
// local
fn xa_aead_zwipe_regs(acc: Val, i: Val) -> Val {
    if (i > 31) {
        acc
    } else {
        xa_aead_zwipe_regs(xa_aead_zxor(acc, i, i, i), (i + 1))
    }
}

/// Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
/// (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
// local
fn xa_aead_zexit(acc: Val) -> Val {
    let a0 = xa_aead_vxm(xa_aead_ev(acc, 2, 1, 3, 0, 0, 57, 13, 11, 0), 0, 1, 1, 11, 250, 11, 4, 304, -1);
    let a1 = xa_asm(
        a0,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384)
    );
    xa_aead_zwipe_regs(xa_aead_zxor(a1, 16, 16, 16), 17)
}

/// Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
/// fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
/// (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
/// the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
// local
fn xa_aead_zaes_ctr(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(
        acc,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", concat(p, "_z_skip")),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_z_skip")),
        vzeroupper()
    );
    let a1 = xa_asm(
        xa_aead_zstep(xa_asm(xa_aead_zsetup(a0, nr, p), cmp_ri(9, 0), jcc("ne", concat(p, "_zo"))), nr, None, vec![4, 5, 6, 7]),
        label(concat(p, "_zs1")),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_zf1"))
    );
    let a2 = xa_asm(
        xa_aead_zstep(a1, nr, xa_aead_zghash_part(None, nr, 1216, 704, true, true, None), vec![4, 5, 6, 7]),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_zf2"))
    );
    let a3 = xa_asm(
        xa_aead_zstep(a2, nr, xa_aead_zghash_part(None, nr, 960, 448, None, None, true), vec![4, 5, 6, 7]),
        jmp(concat(p, "_zs1")),
        label(concat(p, "_zf1"))
    );
    let a4 = xa_asm(
        xa_aead_zghash_part(a3, nr, 960, 448, true, true, true),
        jmp(concat(p, "_zx")),
        label(concat(p, "_zf2")),
        cmp_ri(1, 176),
        jcc("b", concat(p, "_zf2p"))
    );
    let a4b = xa_asm(
        xa_aead_gcm_ztail11_stitched(a4, nr, p, xa_aead_zghash_part(None, nr, 960, 448, None, None, true)),
        label(concat(p, "_zf2p"))
    );
    let a5 = xa_asm(
        xa_aead_zghash_part(a4b, nr, 960, 448, None, None, true),
        jmp(concat(p, "_zx")),
        label(concat(p, "_zo")),
        cmp_ri(1, 512),
        jcc("b", concat(p, "_zo1"))
    );
    let a6 = xa_aead_zstep(xa_aead_zld4(a5), nr, xa_aead_zghash_part(None, nr, 1216, 704, true, true, None), vec![0, 1, 2, 3]);
    let a7 = xa_asm(
        xa_aead_zstep(xa_aead_zld4(a6), nr, xa_aead_zghash_part(None, nr, 960, 448, None, None, true), vec![0, 1, 2, 3]),
        jmp(concat(p, "_zo")),
        label(concat(p, "_zo1")),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_zx"))
    );
    let a8 = xa_aead_zstep(xa_aead_zld4(a7), nr, xa_aead_zghash_part(None, nr, 960, 448, true, true, true), vec![0, 1, 2, 3]);
    xa_asm(
        xa_aead_zexit(xa_aead_gcm_ztail(xa_asm(a8, label(concat(p, "_zx"))), nr, p)),
        label(concat(p, "_z_skip"))
    )
}

/// Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
/// On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
// local
fn xa_aead_gcm_bulk4_onto(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(concat(p, "_bulk4")),
        cmp_ri(1, 64),
        jcc("b", concat(p, "_bulk1")),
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
    );
    let a1 = xa_aead_enc4(a0, nr);
    let a2 = xa_asm(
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
        jcc("e", concat(p, "_bulk4_h")),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 12),
        movdqa_xx(3, 13),
        label(concat(p, "_bulk4_h"))
    );
    let a3 = xa_aead_ghash4(a2);
    xa_asm(a3, add_ri(6, 64), add_ri(2, 64), sub_ri(1, 64), jmp(concat(p, "_bulk4")))
}

/// Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
/// ciphertext it writes, open the ciphertext it reads).
// local
fn xa_aead_gcm_tail_onto(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(concat(p, "_bulk1")),
        cmp_ri(1, 16),
        jcc("b", concat(p, "_rem")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    );
    let a1 = xa_aead_enc1(a0, 0, nr);
    let a2 = xa_asm(
        a1,
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(2, 0, 0),
        cmp_ri(9, 0),
        jcc("e", concat(p, "_bulk1_h")),
        movdqa_xx(0, 4),
        label(concat(p, "_bulk1_h"))
    );
    let a3 = xa_aead_ghash_block(a2, 0);
    let a4 = xa_asm(
        a3,
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(1, 16),
        jmp(concat(p, "_bulk1")),
        label(concat(p, "_rem")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(1, 0),
        jcc("ne", concat(p, "_rem_go")),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_payload_done")),
        cmp_ri(0, 0),
        jcc("e", concat(p, "_payload_done")),
        label(concat(p, "_rem_go")),
        movdqu_xm(12, 4, 304),
        paddd_xx(11, 12),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    );
    let a5 = xa_aead_enc1(a4, 0, nr);
    let a6 = xa_asm(
        a5,
        movdqu_mx(4, 256, 0),
        pxor_xx(1, 1),
        movdqu_mx(4, 288, 1),
        xor_rr(10, 10),
        cmp_ri(1, 0),
        jcc("e", concat(p, "_rem_tail")),
        label(concat(p, "_rem_lp")),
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
        jcc("b", concat(p, "_rem_lp")),
        label(concat(p, "_rem_tail")),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_rem_gh")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 104),
        cmp_ri(0, 0),
        jcc("e", concat(p, "_rem_gh")),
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
        label(concat(p, "_rem_gh")),
        movdqu_xm(0, 4, 288)
    );
    xa_aead_ghash_block(a6, 0)
}

/// Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
/// Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
// local
fn xa_aead_gcm_j0_onto(acc: Val, p: Val) -> Val {
    let a0 = xa_asm(
        acc,
        mov_rm(6, 8, 8),
        mov_rm(1, 8, 80),
        cmp_ri(1, 12),
        jcc("ne", concat(p, "_j0_iv")),
        mov_rm(0, 6, 0),
        mov_mr(4, 256, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 264, 0),
        mov_ri(0, 16777216),
        mov_mr32(4, 268, 0),
        movdqu_xm(11, 4, 256),
        jmp(concat(p, "_j0_done")),
        label(concat(p, "_j0_iv")),
        pxor_xx(10, 10),
        label(concat(p, "_iv_lp")),
        cmp_ri(1, 16),
        jcc("b", concat(p, "_iv_rem")),
        movdqu_xm(0, 6, 0)
    );
    let a1 = xa_aead_ghash_block(a0, 0);
    let a2 = xa_asm(
        a1,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp(concat(p, "_iv_lp")),
        label(concat(p, "_iv_rem")),
        cmp_ri(1, 0),
        jcc("e", concat(p, "_iv_len"))
    );
    let a3 = xa_asm(
        xa_aead_ghash_partial(a2, concat(p, "_iv"), None),
        label(concat(p, "_iv_len")),
        mov_rm(0, 8, 80),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        xor_rr(0, 0),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    );
    let a4 = xa_aead_ghash_mul(a3);
    xa_asm(a4, movdqa_xx(11, 10), pshufb_xx(11, 6), label(concat(p, "_j0_done")))
}

/// Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
/// 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
// local
fn xa_aead_gcm_key_setup(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_aead_load_xmm128(xa_aead_load_xmm128(xa_aead_store_u32s(acc, 0, 304, vec![1, 0, 0, 0]), 6, 0, 256, vec![202182159, 134810123, 67438087, 66051]), 7, 0, 256, vec![0, 3254779904, 0, 0]);
    let a1 = xa_asm(
        a0,
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 96),
        cmp_ri(0, 2),
        jcc("e", concat(p, "_chit")),
        mov_rm(7, 8, 0)
    );
    let a2 = xa_aead_enc1(xa_asm(xa_aead_expand_onto(a1, nr), pxor_xx(8, 8)), 8, nr);
    let a3 = xa_aead_vaes_setup(xa_asm(
        xa_aead_gcm_hpowers_onto(xa_aead_ghash_init_h(xa_asm(a2, pshufb_xx(8, 6)))),
        mov_rm(8, 4, 272)
    ), nr, p);
    let a4 = xa_asm(a3, mov_rm(0, 8, 96), cmp_ri(0, 1), jcc("ne", concat(p, "_sj0")), mov_rm(10, 8, 88));
    let a5 = xa_aead_gcm_copy16(xa_aead_gcm_copy16(a4, 10, 64, 4, 0, (nr + 1)), 10, 320, 4, 320, 8);
    let a6 = xa_asm(
        a5,
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("ne", concat(p, "_cmz")),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", concat(p, "_sj0"))
    );
    let a7 = xa_asm(
        xa_aead_gcm_copy16(a6, 10, 1472, 4, 928, 8),
        jmp(concat(p, "_sj0")),
        label(concat(p, "_cmz")),
        vzeroupper(),
        movdqu_mx(4, 1536, 6),
        movdqu_mx(4, 256, 7)
    );
    let a8 = xa_aead_gcm_zhpow_to(xa_aead_zst(xa_aead_zbcast(a7, 12, 256), 4, 1472, 12), 10);
    let a9 = xa_asm(
        a8,
        vzeroupper(),
        movdqu_xm(6, 4, 1536),
        movdqu_xm(7, 4, 1472),
        movdqu_xm(8, 4, 320),
        movdqu_xm(9, 4, 384),
        jmp(concat(p, "_sj0")),
        label(concat(p, "_chit")),
        mov_rm(10, 8, 88)
    );
    let a10 = xa_asm(
        xa_aead_gcm_copy16(a9, 4, 0, 10, 64, (nr + 1)),
        movdqu_xm(8, 10, 320),
        movdqu_xm(9, 10, 384),
        mov_rm(0, 8, 72),
        test_ri(0, 64),
        jcc("e", concat(p, "_ch4")),
        mov_rm(0, 8, 40),
        cmp_ri(0, 256),
        jcc("b", concat(p, "_ch4")),
        movdqu_mx(4, 320, 8),
        movdqu_mx(4, 384, 9),
        jmp(concat(p, "_sj0")),
        label(concat(p, "_ch4"))
    );
    let a11 = xa_asm(
        xa_aead_gcm_copy16(a10, 4, 320, 10, 320, 8),
        mov_rm(0, 8, 72),
        and_ri(0, 72),
        cmp_ri(0, 8),
        jcc("ne", concat(p, "_sj0"))
    );
    xa_asm(
        xa_aead_vaes_frame_tail(xa_aead_gcm_copy16(a11, 4, 928, 10, 1472, 8), nr),
        label(concat(p, "_sj0"))
    )
}

/// Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
/// then GHASH AAD. Leaves r8 = ctx.
// local
fn xa_aead_gcm_setup_onto(acc: Val, nr: Val, p: Val) -> Val {
    let a5 = xa_asm(xa_aead_gcm_j0_onto(xa_aead_gcm_key_setup(acc, nr, p), p), movdqa_xx(0, 11));
    let a6 = xa_aead_enc1(a5, 0, nr);
    let a7 = xa_asm(
        a6,
        movdqu_mx(4, 240, 0),
        pshufb_xx(11, 6),
        pxor_xx(10, 10),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        label(concat(p, "_aad_lp")),
        cmp_ri(1, 16),
        jcc("b", concat(p, "_aad_rem")),
        movdqu_xm(0, 6, 0)
    );
    let a8 = xa_aead_ghash_block(a7, 0);
    let a9 = xa_asm(
        a8,
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp(concat(p, "_aad_lp")),
        label(concat(p, "_aad_rem")),
        cmp_ri(1, 0),
        jcc("e", concat(p, "_aad_done"))
    );
    xa_asm(
        xa_aead_ghash_partial(a9, concat(p, "_aad"), true),
        label(concat(p, "_aad_done")),
        mov_rm(8, 4, 272)
    )
}

/// Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
/// before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
/// zmm loop wiped zmm16..zmm31).
// local
fn xa_aead_gcm_wipe(acc: Val) -> Val {
    xa_aead_zero_xmms(xa_aead_wipe16(xa_asm(acc, pxor_xx(1, 1)), 0, 92), 0)
}

/// Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
/// (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
// local
fn xa_aead_gcm_wipe_any(acc: Val, p: Val) -> Val {
    let a0 = xa_asm(acc, mov_rm(9, 8, 72), test_ri(9, 64), jcc("e", concat(p, "_wsse")));
    xa_asm(
        xa_aead_gcm_wipe(xa_asm(
            xa_aead_vzeroall(xa_aead_zwipe_frame(xa_aead_zxor(a0, 0, 0, 0), 0, 23)),
            jmp(concat(p, "_wdone")),
            label(concat(p, "_wsse"))
        )),
        label(concat(p, "_wdone"))
    )
}

/// Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`.
// local
fn xa_aead_zwipe_frame(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_aead_zwipe_frame(xa_aead_zst(acc, 4, off, 0), (off + 64), (n - 1))
    }
}

/// Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
/// writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
/// on mismatch. Return 1 on success, 0 on tag mismatch.
// local
fn xa_rt_aead_gcm_onto(acc: Val, nr: Val, name: Val, p: Val) -> Val {
    let a0 = xa_asm(acc, label(name), sub_ri(4, 1600), mov_mr(4, 272, 7));
    let a11 = xa_asm(
        xa_aead_gcm_setup_onto(a0, nr, p),
        mov_rm(8, 4, 272),
        mov_rm(6, 8, 32),
        mov_rm(1, 8, 40),
        mov_rm(2, 8, 48),
        mov_rm(9, 8, 64)
    );
    let a13 = xa_aead_gcm_tail_onto(xa_aead_gcm_bulk4_onto(xa_aead_vaes_ctr(xa_aead_zaes_ctr(a11, nr, p), nr, p), nr, p), nr, p);
    let a14 = xa_asm(
        a13,
        label(concat(p, "_payload_done")),
        mov_rm(8, 4, 272),
        mov_rm(0, 8, 40),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_len_nt")),
        mov_rm(10, 8, 104),
        cmp_ri(10, 0),
        jcc("e", concat(p, "_len_nt")),
        add_ri(0, 1),
        label(concat(p, "_len_nt")),
        shl_ri(0, 3),
        mov_mr(4, 256, 0),
        mov_rm(0, 8, 24),
        shl_ri(0, 3),
        mov_mr(4, 264, 0),
        movdqu_xm(0, 4, 256),
        pxor_xx(10, 0)
    );
    let a15 = xa_aead_ghash_mul(a14);
    let a16 = xa_asm(
        a15,
        pshufb_xx(10, 6),
        movdqu_xm(0, 4, 240),
        pxor_xx(10, 0),
        mov_rm(2, 8, 56),
        cmp_ri(9, 0),
        jcc("e", concat(p, "_store_tag")),
        movdqu_xm(0, 2, 0),
        pxor_xx(10, 0),
        movdqu_mx(4, 256, 10),
        mov_rm(0, 4, 256),
        mov_rm(2, 4, 264),
        or_rr(0, 2),
        jcc("e", concat(p, "_success")),
        mov_rm(1, 8, 40),
        mov_rm(7, 8, 48),
        xor_rr(0, 0),
        ascii(xa_md_bytes_loop(vec![243, 170], None)),
        xor_rr(0, 0),
        jmp(concat(p, "_exit")),
        label(concat(p, "_store_tag")),
        movdqu_mx(2, 0, 10),
        label(concat(p, "_success")),
        mov_ri(0, 1),
        label(concat(p, "_exit")),
        mov_rm(8, 4, 272)
    );
    xa_asm(xa_aead_gcm_wipe_any(a16, p), add_ri(4, 1600), ret())
}

/// Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds).
// local
fn xa_rt_aead_gcm128_onto(acc: Val) -> Val {
    xa_rt_aead_gcm_onto(acc, 10, "rt_aead_aes128_gcm_hw", ".Lgcm")
}

/// Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds).
// local
fn xa_rt_aead_gcm256_onto(acc: Val) -> Val {
    xa_rt_aead_gcm_onto(acc, 14, "rt_aead_aes256_gcm_hw", ".Lg256")
}

/// Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
/// else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
// local
fn xa_aead_poly_head(acc: Val, base: Val, disp: Val, bmi2: Val) -> Val {
    let a0 = xa_aead_adc_ri8(xa_aead_adcq_m(xa_aead_addq_m(acc, 14, base, disp), 3, base, (disp + 8)), 5, 1);
    if al_truthy(&(bmi2)) {
        let a1 = xa_aead_mulx_m(xa_aead_mulx(xa_asm(a0, mov_rr(2, 14)), 8, 14, 11), 10, 9, 4, 920);
        let a2 = xa_aead_mulx_m(xa_asm(a1, mov_rr(2, 3)), 3, 0, 4, 928);
        xa_asm(xa_aead_mulx(xa_asm(a2, add_rr(14, 0), adc_rr(8, 3)), 3, 0, 11), add_rr(9, 0), adc_rr(10, 3))
    } else {
        let a1 = xa_asm(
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
        );
        xa_asm(xa_aead_ldq(a1, 0, 4, 928), mul_r(3), add_rr(14, 0), adc_rr(8, 2))
    }
}

/// Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
/// `[base + disp]` (clobbers rax, rdx, r8..r10).
// local
fn xa_aead_poly_blk(acc: Val, base: Val, disp: Val, bmi2: Val) -> Val {
    let a0 = xa_aead_adc_ri8(xa_asm(
        xa_aead_imulq_m(xa_asm(xa_aead_poly_head(acc, base, disp, bmi2), mov_rr(3, 5)), 3, 4, 928),
        add_rr(9, 3),
        mov_rr(3, 8)
    ), 10, 0);
    xa_aead_adc_ri8(xa_aead_adc_ri8(xa_asm(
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
}

/// Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
/// `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
/// label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
// local
fn xa_aead_poly_buf(acc: Val, p: Val) -> Val {
    let a0 = xa_asm(acc, label(concat(p, "_16")), cmp_ri(6, 16), jcc("b", concat(p, "_rem")));
    let a1 = xa_asm(
        xa_aead_poly_blk(a0, 1, 0, None),
        add_ri(1, 16),
        sub_ri(6, 16),
        jmp(concat(p, "_16")),
        label(concat(p, "_rem")),
        cmp_ri(6, 0),
        jcc("e", concat(p, "_done")),
        xor_rr(0, 0)
    );
    let a2 = xa_asm(
        xa_aead_stq(xa_aead_stq(a1, 4, 896, 0), 4, 904, 0),
        xor_rr(7, 7),
        label(concat(p, "_cp")),
        movzx_rm8(0, 1, 0),
        mov_rr(8, 4),
        add_ri(8, 896),
        add_rr(8, 7),
        mov_mr8(8, 0, 0),
        add_ri(1, 1),
        add_ri(7, 1),
        cmp_rr(7, 6),
        jcc("b", concat(p, "_cp"))
    );
    xa_asm(xa_aead_poly_blk(a2, 4, 896, None), label(concat(p, "_done")))
}

/// Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`.
// local
fn xa_aead_yrot(acc: Val, b: Val, tmp: Val, n: Val, v512: Val) -> Val {
    if al_truthy(&(v512)) {
        xa_aead_vprold(acc, b, b, n)
    } else {
        xa_aead_vpor(xa_aead_vpslld(xa_aead_vpsrld(acc, tmp, b, (32 - n)), b, b, n), b, b, tmp)
    }
}

/// Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
/// at `[rsp + moff]` (224 for 16, 256 for 8).
// local
fn xa_aead_cc8_ad(acc: Val, moff: Val, v512: Val) -> Val {
    let a0 = xa_asm(
        acc,
        vpaddd_yyy(0, 0, 1),
        vpaddd_yyy(4, 4, 5),
        vpaddd_yyy(8, 8, 9),
        vpaddd_yyy(12, 12, 13),
        vpxor_yyy(3, 3, 0),
        vpxor_yyy(7, 7, 4),
        vpxor_yyy(11, 11, 8),
        vpxor_yyy(15, 15, 12)
    );
    let n = (if (moff == 224) { 16 } else { 8 });
    if al_truthy(&(v512)) {
        xa_aead_vprold(xa_aead_vprold(xa_aead_vprold(xa_aead_vprold(a0, 3, 3, n), 7, 7, n), 11, 11, n), 15, 15, n)
    } else {
        xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(xa_aead_ypshufb_m(a0, 3, 3, 4, moff), 7, 7, 4, moff), 11, 11, 4, moff), 15, 15, 4, moff)
    }
}

/// Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
/// rotate temporaries.
// local
fn xa_aead_cc8_cb(acc: Val, n: Val, v512: Val) -> Val {
    let a0 = xa_asm(
        acc,
        vpaddd_yyy(2, 2, 3),
        vpaddd_yyy(6, 6, 7),
        vpaddd_yyy(10, 10, 11),
        vpaddd_yyy(14, 14, 15),
        vpxor_yyy(1, 1, 2),
        vpxor_yyy(5, 5, 6),
        vpxor_yyy(9, 9, 10),
        vpxor_yyy(13, 13, 14)
    );
    if al_truthy(&(v512)) {
        xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(a0, 1, 0, n, true), 5, 0, n, true), 9, 0, n, true), 13, 0, n, true)
    } else {
        let a1 = xa_aead_yst(xa_aead_yst(a0, 4, 320, 11), 4, 352, 15);
        let a2 = xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(xa_aead_yrot(a1, 1, 11, n, None), 5, 15, n, None), 9, 11, n, None), 13, 15, n, None);
        xa_aead_yld(xa_aead_yld(a2, 11, 4, 320), 15, 4, 352)
    }
}

/// Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize).
// local
fn xa_aead_cc8_shuf(acc: Val, ib: Val, ic: Val, id: Val) -> Val {
    let a0 = xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(acc, 1, 1, ib), 5, 5, ib), 9, 9, ib), 13, 13, ib);
    let a1 = xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(a0, 2, 2, ic), 6, 6, ic), 10, 10, ic), 14, 14, ic);
    xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(xa_aead_vpshufd(a1, 3, 3, id), 7, 7, id), 11, 11, id), 15, 15, id)
}

/// Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
/// `fast`).
// local
fn xa_aead_cc8_maybe_poly(acc: Val, poly: Val, disp: Val, fast: Val) -> Val {
    if al_truthy(&(poly)) {
        xa_aead_poly_blk(acc, 1, disp, fast)
    } else {
        acc
    }
}

/// Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
/// `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
// local
fn xa_aead_cc8_dround(acc: Val, poly: Val, fast: Val) -> Val {
    let a0 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(acc, 224, fast), 12, fast), poly, 0, fast);
    let a1 = xa_aead_cc8_maybe_poly(xa_aead_cc8_cb(xa_aead_cc8_ad(a0, 256, fast), 7, fast), poly, 16, fast);
    let a2 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_shuf(a1, 57, 78, 147), 224, fast), 12, fast);
    let a3 = xa_aead_cc8_cb(xa_aead_cc8_ad(xa_aead_cc8_maybe_poly(a2, poly, 32, fast), 256, fast), 7, fast);
    xa_aead_cc8_shuf(a3, 147, 78, 57)
}

/// Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
/// or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
// local
fn xa_aead_cc8_out(acc: Val, g: Val, t: Val, ks: Val) -> Val {
    let a = (4 * g);
    let b = (a + 1);
    let c = (a + 2);
    let d = (a + 3);
    let off = (128 * g);
    let a0 = xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(xa_aead_ypaddd_m(acc, a, a, 4, 0), b, b, 4, 32), c, c, 4, 64), d, d, 4, (96 + (32 * g)));
    let a1 = xa_aead_vperm2i128(xa_aead_vperm2i128(xa_aead_vperm2i128(xa_aead_vperm2i128(a0, t, a, b, 32), a, a, b, 49), b, c, d, 32), c, c, d, 49);
    if al_truthy(&(ks)) {
        xa_aead_yst(xa_aead_yst(xa_aead_yst(xa_aead_yst(a1, 4, (384 + off), t), 4, (416 + off), b), 4, (448 + off), a), 4, (480 + off), c)
    } else {
        let x0 = xa_aead_yst(xa_aead_ypxor_m(a1, t, t, 6, off), 7, off, t);
        let x1 = xa_aead_yst(xa_aead_ypxor_m(x0, b, b, 6, (off + 32)), 7, (off + 32), b);
        let x2 = xa_aead_yst(xa_aead_ypxor_m(x1, a, a, 6, (off + 64)), 7, (off + 64), a);
        xa_aead_yst(xa_aead_ypxor_m(x2, c, c, 6, (off + 96)), 7, (off + 96), c)
    }
}

/// Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0).
// local
fn xa_aead_cc8_step_ctrs(acc: Val, off: Val) -> Val {
    if (off > 192) {
        acc
    } else {
        xa_aead_cc8_step_ctrs(xa_aead_yst(xa_aead_ypaddd_m(xa_aead_yld(acc, 0, 4, off), 0, 0, 4, 288), 4, off, 0), (off + 32))
    }
}

/// Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
/// `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
// local
fn xa_aead_cc8_batch(acc: Val, p: Val, poly: Val, ks: Val, fast: Val) -> Val {
    let a4 = xa_aead_cc8_dround(xa_asm(xa_aead_stq(xa_asm(xa_aead_cc8_ld(acc), mov_ri(0, 10)), 4, 960, 0), label(concat(p, "_rnd"))), poly, fast);
    let a5 = xa_aead_stq(xa_asm(
        xa_aead_ldq((if al_truthy(&(poly)) { xa_asm(a4, add_ri(1, 48)) } else { a4 }), 0, 4, 960),
        sub_ri(0, 1)
    ), 4, 960, 0);
    let a6 = xa_asm(a5, jcc("ne", concat(p, "_rnd")));
    xa_aead_cc8_fin(if al_truthy(&(poly)) {
        xa_asm(xa_aead_poly_blk(xa_aead_poly_blk(a6, 1, 0, fast), 1, 16, fast), add_ri(1, 32))
    } else {
        a6
    }, ks)
}

/// Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15.
// local
fn xa_aead_cc8_ld(acc: Val) -> Val {
    let a0 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(acc, 0, 4, 0), 1, 4, 32), 2, 4, 64), 3, 4, 96);
    let a1 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a0, 4, 4, 0), 5, 4, 32), 6, 4, 64), 7, 4, 128);
    let a2 = xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a1, 8, 4, 0), 9, 4, 32), 10, 4, 64), 11, 4, 160);
    xa_aead_yld(xa_aead_yld(xa_aead_yld(xa_aead_yld(a2, 12, 4, 0), 13, 4, 32), 14, 4, 64), 15, 4, 192)
}

/// Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks.
// local
fn xa_aead_cc8_fin(acc: Val, ks: Val) -> Val {
    let a8 = xa_aead_cc8_out(xa_aead_cc8_out(xa_aead_cc8_out(xa_aead_yst(acc, 4, 320, 15), 0, 15, ks), 1, 15, ks), 2, 15, ks);
    xa_aead_cc8_step_ctrs(xa_aead_cc8_out(xa_aead_yld(a8, 15, 4, 320), 3, 0, ks), 96)
}

/// Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
/// pad s at `[rsp + 936..951]`, and h = 0.
// local
fn xa_aead_cc8_poly_key(acc: Val, off: Val) -> Val {
    let a0 = xa_aead_ldq(acc, 11, 4, off);
    let a1 = xa_aead_ldq(xa_asm(a0, mov_ri(8, 1152921487695413247), and_rr(11, 8)), 9, 4, (off + 8));
    let a2 = xa_aead_stq(xa_asm(a1, mov_ri(8, 1152921487695413244), and_rr(9, 8)), 4, 920, 9);
    let a3 = xa_aead_stq(xa_asm(a2, mov_rr(10, 9), shr_ri(10, 2), add_rr(10, 9)), 4, 928, 10);
    let a4 = xa_aead_stq(xa_aead_ldq(xa_aead_stq(xa_aead_ldq(a3, 8, 4, (off + 16)), 4, 936, 8), 8, 4, (off + 24)), 4, 944, 8);
    xa_asm(a4, xor_rr(14, 14), xor_rr(3, 3), xor_rr(5, 5))
}

/// Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
/// `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
/// falls through (`.Lcc_mb`).
// local
fn xa_aead_cc8_setup(acc: Val) -> Val {
    let a0 = xa_aead_stq(xa_asm(acc, label("rt_aead_chacha20_avx2"), push(3), push(5), push(14), sub_ri(4, 2272)), 4, 912, 7);
    let a1 = xa_aead_store_u32s(a0, 0, 0, vec![1634760805, 857760878, 2036477234, 1797285236, 1634760805, 857760878, 2036477234, 1797285236]);
    let a2 = xa_aead_ybcast_m(xa_aead_ldq(a1, 0, 7, 0), 0, 0, 0);
    let a3 = xa_aead_yst(xa_aead_ybcast_m(xa_aead_yst(a2, 4, 32, 0), 0, 0, 16), 4, 64, 0);
    let a4 = xa_asm(
        xa_aead_ldq(a3, 6, 7, 8),
        mov_ri(0, 1),
        mov_mr32(4, 896, 0),
        mov_rm32(0, 6, 0),
        mov_mr32(4, 900, 0),
        mov_rm32(0, 6, 4),
        mov_mr32(4, 904, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 908, 0)
    );
    let a5 = xa_aead_ypaddd_m(xa_aead_store_u32s(xa_aead_ybcast_m(a4, 0, 4, 896), 0, 320, vec![0, 0, 0, 0, 1, 0, 0, 0]), 0, 0, 4, 320);
    let a6 = xa_aead_store_u32s(xa_aead_yst(a5, 4, 96, 0), 0, 320, vec![2, 0, 0, 0, 2, 0, 0, 0]);
    let a7 = xa_aead_yst(xa_aead_ypaddd_m(xa_aead_yst(xa_aead_ypaddd_m(a6, 0, 0, 4, 320), 4, 128, 0), 0, 0, 4, 320), 4, 160, 0);
    let a8 = xa_aead_yst(xa_aead_ypaddd_m(a7, 0, 0, 4, 320), 4, 192, 0);
    let a9 = xa_aead_store_u32s(a8, 0, 224, vec![16777986, 84150022, 151522058, 218894094, 16777986, 84150022, 151522058, 218894094]);
    let a10 = xa_aead_store_u32s(a9, 0, 256, vec![33619971, 100992007, 168364043, 235736079, 33619971, 100992007, 168364043, 235736079]);
    xa_asm(
        xa_aead_ldq(xa_aead_store_u32s(a10, 0, 288, vec![8, 0, 0, 0, 8, 0, 0, 0]), 8, 7, 40),
        cmp_ri(8, 448),
        jcc("be", ".Lcc_small"),
        cmp_ri(8, 512),
        jcc("ae", ".Lcc_vg")
    )
}

/// in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
/// (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
// local
fn xa_aead_cc8_small(acc: Val) -> Val {
    let a0 = xa_aead_cc8_batch(xa_asm(acc, label(".Lcc_small"), mov_ri(0, 0), mov_mr32(4, 208, 0)), ".Lcc_bs", None, true, None);
    xa_asm(
        xa_aead_ldq(xa_aead_cc8_aad(xa_aead_cc8_poly_key(a0, 832), ".Lcc_saad"), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest"),
        jmp(".Lcc_tgo")
    )
}

/// Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
/// out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
// local
fn xa_aead_cc8_aad(acc: Val, p: Val) -> Val {
    xa_aead_cc8_io(xa_aead_poly_buf(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 7, 4, 912), 1, 7, 16), 6, 7, 24), p))
}

/// Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above).
// local
fn xa_aead_cc8_io(acc: Val) -> Val {
    let a2 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 0, 4, 912), 6, 0, 32), 7, 0, 48), 8, 0, 40);
    let a3 = xa_aead_ldq(xa_asm(xa_aead_stq(a2, 4, 952, 8), mov_rr(1, 7)), 8, 0, 64);
    xa_aead_stq(xa_asm(a3, test_rr(8, 8), cmovcc("ne", 1, 6)), 4, 968, 1)
}

/// Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`.
// local
fn xa_aead_cc8_advance(acc: Val) -> Val {
    xa_aead_stq(xa_asm(xa_aead_ldq(xa_asm(acc, add_ri(6, 512), add_ri(7, 512)), 0, 4, 952), sub_ri(0, 512)), 4, 952, 0)
}

/// Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
/// (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
// local
fn xa_aead_cc8_bulk(acc: Val, p: Val, fast: Val) -> Val {
    let a2 = xa_asm(
        xa_aead_ldq(xa_asm(acc, label(concat(p, "_loop"))), 0, 4, 952),
        cmp_ri(0, 512),
        jcc("b", ".Lcc_tail")
    );
    xa_asm(
        xa_aead_cc8_advance(xa_aead_cc8_batch(a2, concat(p, "_b1"), true, None, fast)),
        jmp(concat(p, "_loop"))
    )
}

/// Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
/// ciphertext hash from rcx to the end, and the length block.
// local
fn xa_aead_cc8_tail(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_aead_ldq(xa_asm(acc, label(".Lcc_tail")), 0, 4, 952),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_hrest")
    );
    let a2 = xa_simd_ks_tail(
        xa_aead_cc8_batch(a0, ".Lcc_bt", None, true, None),
        ".Lcc_txor",
        952,
        384,
        ".Lcc_hrest"
    );
    let a3 = xa_aead_ldq(xa_aead_addq_m(xa_aead_ldq(xa_aead_ldq(a2, 0, 4, 912), 6, 0, 40), 6, 4, 968), 0, 4, 912);
    let a4 = xa_aead_poly_buf(xa_asm(a3, sub_rr(6, 1)), ".Lcc_ct");
    let a5 = xa_aead_ldq(xa_aead_stq(xa_aead_ldq(xa_aead_ldq(a4, 0, 4, 912), 8, 0, 24), 4, 896, 8), 8, 0, 40);
    xa_aead_poly_blk(xa_aead_stq(a5, 4, 904, 8), 4, 896, None)
}

/// Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
/// back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
// local
fn xa_aead_cc8_final(acc: Val) -> Val {
    let a0 = xa_aead_adc_ri8(xa_asm(acc, mov_rr(8, 14), add_ri(8, 5), mov_rr(9, 3)), 9, 0);
    let a1 = xa_asm(xa_aead_adc_ri8(a0, 5, 0), shr_ri(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9));
    let a2 = xa_aead_adcq_m(xa_aead_addq_m(a1, 14, 4, 936), 3, 4, 944);
    let a3 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a2, 0, 4, 912), 2, 0, 56), 8, 0, 64);
    let a4 = xa_asm(
        xa_aead_stq(xa_aead_stq(xa_asm(a3, test_rr(8, 8), jcc("ne", ".Lcc_chk")), 2, 0, 14), 2, 8, 3),
        mov_ri(8, 1),
        jmp(".Lcc_exit"),
        label(".Lcc_chk")
    );
    let a5 = xa_asm(
        xa_aead_xorq_m(xa_aead_xorq_m(a4, 14, 2, 0), 3, 2, 8),
        xor_rr(8, 8),
        or_rr(14, 3),
        jcc("e", ".Lcc_dec")
    );
    let a7 = xa_aead_wipe_frame(xa_asm(a5, label(".Lcc_exit"), vpxor_yyy(0, 0, 0)), 0, 31);
    xa_asm(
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
}

/// Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
fn xa_rt_aead_chacha20_onto(acc: Val) -> Val {
    let a0 = xa_simd_cc8_mid(xa_aead_cc8_setup(acc));
    xa_simd_cc8_dec(xa_simd_cc8_vg(xa_aead_cc8_small(xa_aead_cc8_final(xa_aead_cc8_tail(xa_aead_cc8_bulk(xa_aead_cc8_bulk(a0, ".Lcz", true), ".Lcc", None))))))
}

/// Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags).
// local
fn xa_aead_rorx(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        196,
        ((if (dst >= 8) { 0 } else { 128 }) + 64 + (if (src >= 8) { 0 } else { 32 }) + 3),
        251,
        240,
        xa_md_modrm(dst, src),
        imm
    ])
}

/// Emit BMI1 `andn dst, a, b` (dst = ~a & b).
// local
fn xa_aead_andn(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        196,
        ((if (dst >= 8) { 0 } else { 128 }) + 64 + (if (b >= 8) { 0 } else { 32 }) + 2),
        (128 + ((15 - a) * 8)),
        242,
        xa_md_modrm(dst, b)
    ])
}

/// Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`.
// local
fn xa_aead_xshq(acc: Val, ext: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vx(acc, 0, 1, 1, dst, 115, ext, src, imm)
}

/// Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`.
// local
fn xa_aead_xpaddq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_aead_vx(acc, 0, 1, 1, a, 212, dst, b, -1)
}

/// Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`).
// local
fn xa_aead_xrotr_acc(acc: Val, t: Val, u: Val, x: Val, r: Val) -> Val {
    xa_aead_xvpxor(xa_aead_xvpxor(xa_aead_xshq(xa_aead_xshq(acc, 2, u, x, r), 6, 12, x, (64 - r)), t, t, u), t, t, 12)
}

/// Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1.
// local
fn xa_aead_xsigma(acc: Val, t: Val, u: Val, x: Val, r1: Val, r2: Val, s: Val) -> Val {
    xa_aead_xrotr_acc(xa_aead_xrotr_acc(xa_aead_xshq(acc, 2, t, x, s), t, u, x, r1), t, u, x, r2)
}

/// Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
/// W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
// local
fn xa_aead_sha512_xsched(acc: Val, s: Val) -> Val {
    let j = al_mod(s, 8);
    let x0 = j;
    let x1 = al_mod((j + 1), 8);
    let x4 = al_mod((j + 4), 8);
    let x5 = al_mod((j + 5), 8);
    let x7 = al_mod((j + 7), 8);
    let a0 = xa_aead_vx(xa_aead_vx(acc, 0, 1, 3, x1, 15, 8, x0, 8), 0, 1, 3, x5, 15, 9, x4, 8);
    let a1 = xa_aead_xsigma(xa_aead_xsigma(a0, 10, 11, 8, 1, 8, 7), 8, 11, x7, 19, 61, 6);
    let a2 = xa_aead_xpaddq(xa_aead_xpaddq(xa_aead_xpaddq(a1, x0, x0, 10), x0, x0, 9), x0, x0, 8);
    xa_aead_vxm(xa_aead_vxm(a2, 0, 1, 1, x0, 212, 9, 4, (832 + (16 * s)), -1), 0, 2, 1, 0, 127, 9, 4, (128 + (16 * s)), -1)
}

/// Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127].
// local
fn xa_aead_sha512_xload(acc: Val, i: Val) -> Val {
    if (i > 7) {
        acc
    } else {
        let a0 = xa_aead_vxm(xa_aead_vxm(acc, 0, 2, 1, 0, 111, i, 6, (16 * i), -1), 0, 1, 2, i, 0, i, 4, 640, -1);
        let a1 = xa_aead_vxm(xa_aead_vxm(a0, 0, 1, 1, i, 212, 9, 4, (704 + (16 * i)), -1), 0, 2, 1, 0, 127, 9, 4, (16 * i), -1);
        xa_aead_sha512_xload(a1, (i + 1))
    }
}

/// Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
/// in `ab` (the two alternate), temporaries r10, r11.
// local
fn xa_aead_sha512_round(acc: Val, t: Val, sv: Val, bc: Val, ab: Val) -> Val {
    let a = nth(0, sv);
    let b = nth(1, sv);
    let c = nth(2, sv);
    let d = nth(3, sv);
    let e = nth(4, sv);
    let f = nth(5, sv);
    let g = nth(6, sv);
    let h = nth(7, sv);
    let a0 = xa_aead_addq_m(xa_aead_rorx(xa_aead_rorx(acc, 10, e, 14), 11, e, 18), h, 4, (8 * t));
    let a1 = xa_aead_andn(xa_asm(xa_aead_rorx(xa_asm(a0, xor_rr(10, 11)), 11, e, 41), xor_rr(10, 11)), 11, e, g);
    let a2 = xa_asm(
        a1,
        add_rr(10, 11),
        mov_rr(11, e),
        and_rr(11, f),
        add_rr(10, 11),
        add_rr(h, 10),
        add_rr(d, h)
    );
    let a3 = xa_asm(
        xa_aead_rorx(xa_asm(xa_aead_rorx(xa_aead_rorx(a2, 10, a, 28), 11, a, 34), xor_rr(10, 11)), 11, a, 39),
        xor_rr(10, 11)
    );
    xa_asm(
        a3,
        add_rr(h, 10),
        mov_rr(ab, a),
        xor_rr(ab, b),
        and_rr(bc, ab),
        xor_rr(bc, b),
        add_rr(h, bc)
    )
}

/// Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
/// accumulator until both are empty.
// local
fn xa_aead_interleave(acc: Val, r: Val, v: Val) -> Val {
    if (r.is_none() && v.is_none()) {
        acc
    } else {
        let pr = xa_aead_push_n(acc, r, 2);
        let pv = xa_aead_push_n(head(pr), v, 1);
        xa_aead_interleave(head(pv), tail(pr), tail(pv))
    }
}

/// State register names after one round: (h a b c d e f g).
pub fn xa_aead_sha512_rot(sv: Val) -> Val {
    vec![nth(7, sv), nth(0, sv), nth(1, sv), nth(2, sv), nth(3, sv), nth(4, sv), nth(5, sv), nth(6, sv)]
}

/// Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2.
// local
fn xa_aead_sha512_rounds(acc: Val, t: Val, sv: Val, bc: Val, ab: Val) -> Val {
    if (t > 79) {
        acc
    } else {
        let r = reverse(xa_aead_sha512_round(xa_aead_sha512_round(None, t, sv, bc, ab), (t + 1), xa_aead_sha512_rot(sv), ab, bc));
        let v = (if (t < 64) { reverse(xa_aead_sha512_xsched(None, al_div(t, 2))) } else { None });
        xa_aead_sha512_rounds(xa_aead_interleave(acc, r, v), (t + 2), xa_aead_sha512_rot(xa_aead_sha512_rot(sv)), bc, ab)
    }
}

/// Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st).
// local
fn xa_aead_sha512_addback(acc: Val, regs: Val, i: Val) -> Val {
    if regs.is_none() {
        acc
    } else {
        xa_aead_sha512_addback(xa_aead_gm(acc, vec![1], head(regs), 14, (8 * i), None), tail(regs), (i + 1))
    }
}

/// Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i.
// local
fn xa_aead_sha512_loadst(acc: Val, regs: Val, i: Val) -> Val {
    if regs.is_none() {
        acc
    } else {
        xa_aead_sha512_loadst(xa_aead_ldq(acc, head(regs), 14, (8 * i)), tail(regs), (i + 1))
    }
}

/// Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
/// schedule addresses it from rsp while every other GPR holds round state.
// local
fn xa_aead_sha512_kcopy(acc: Val, i: Val) -> Val {
    if (i > 39) {
        acc
    } else {
        xa_aead_sha512_kcopy(xa_asm(acc, movdqu_xm(8, 1, (16 * i)), movdqu_mx(4, (704 + (16 * i)), 8)), (i + 1))
    }
}

/// Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15.
// local
fn xa_aead_sha512_wipe(acc: Val) -> Val {
    xa_aead_zero_xmms(xa_aead_wipe16(acc, 0, 84), 0)
}

/// Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
/// rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
// local
fn xa_rt_sha512_blocks_onto(acc: Val) -> Val {
    let sv = vec![0, 3, 1, 2, 6, 7, 8, 9];
    let a0 = xa_aead_sha512_kcopy(xa_asm(acc, label("rt_sha512_blocks_hw"), push(3), push(5), push(14), sub_ri(4, 1344)), 0);
    let a1 = xa_aead_stq(xa_aead_stq(xa_aead_stq(xa_aead_stq(a0, 4, 656, 7), 4, 664, 6), 4, 672, 2), 4, 680, 1);
    let a2 = xa_aead_store_u32s(a1, 0, 640, vec![67438087, 66051, 202182159, 134810123]);
    let a3 = xa_asm(a2, label(".Lsha512_blk"), mov_rm(6, 4, 664));
    let a4 = xa_aead_sha512_loadst(xa_asm(xa_aead_sha512_xload(a3, 0), mov_rm(14, 4, 656)), sv, 0);
    let a5 = xa_aead_sha512_rounds(xa_asm(a4, mov_rr(5, 3), xor_rr(5, 1)), 0, sv, 5, 14);
    let a6 = xa_aead_sha512_addback(xa_asm(a5, mov_rm(14, 4, 656)), sv, 0);
    xa_asm(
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
}

/// Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
/// the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
// local
fn xa_rt_sha512_probe_onto(acc: Val) -> Val {
    xa_asm(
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
}

/// Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2.
// local
fn xa_pq_v3(acc: Val, mm: Val, opc: Val, dst: Val, src1: Val, src2: Val, imm: Val) -> Val {
    xa_aead_vx(acc, 1, 1, mm, src1, opc, dst, src2, imm)
}

/// Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst.
// local
fn xa_pq_vsh(acc: Val, opc: Val, ext: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_aead_vx(acc, 1, 1, 1, dst, opc, ext, src, imm)
}

/// Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`).
// local
fn xa_pq_bcast(acc: Val, y: Val, k: Val) -> Val {
    xa_aead_vx(xa_aead_vx(xa_asm(acc, mov_ri(0, k)), 0, 1, 1, 0, 110, y, 0, -1), 1, 1, 2, 0, 88, y, y, -1)
}

/// Keccak rho rotation offset of lane i = x + 5y.
pub fn xa_pq_kk_rho(i: Val) -> Val {
    nth(
        i,
        vec![0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]
    )
}

/// Theta column parities C[x] into ymm x (x..4) from the state at base register s.
// local
fn xa_pq_kk_cols(acc: Val, s: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        xa_pq_kk_cols(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_ypxor_m(xa_aead_yld(acc, x, s, (32 * x)), x, x, s, (32 * (x + 5))), x, x, s, (32 * (x + 10))), x, x, s, (32 * (x + 15))), x, x, s, (32 * (x + 20))), s, (x + 1))
    }
}

/// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch).
// local
fn xa_pq_kk_ds(acc: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        let c1 = al_mod((x + 1), 5);
        let c4 = al_mod((x + 4), 5);
        xa_pq_kk_ds(xa_pq_v3(xa_pq_v3(xa_pq_v3(xa_pq_vsh(acc, 115, 2, 10, c1, 63), 1, 212, 11, c1, c1, -1), 1, 235, 10, 10, 11, -1), 1, 239, (5 + x), 10, c4, -1), (x + 1))
    }
}

/// B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
/// theta-applied from memory and rotated by rho[i] (ymm10 scratch).
// local
fn xa_pq_kk_bload(acc: Val, s: Val, yo: Val, xo: Val) -> Val {
    let xs = al_mod(((3 * yo) + xo), 5);
    let i = (xs + (5 * xo));
    let r = xa_pq_kk_rho(i);
    let a1 = xa_aead_ypxor_m(acc, xo, (5 + xs), s, (32 * i));
    if (r == 0) {
        a1
    } else {
        xa_pq_v3(xa_pq_vsh(xa_pq_vsh(a1, 115, 6, 10, xo, r), 115, 2, xo, xo, (64 - r)), 1, 235, xo, xo, 10, -1)
    }
}

/// Load B[xo..4] of output row yo.
// local
fn xa_pq_kk_bloads(acc: Val, s: Val, yo: Val, xo: Val) -> Val {
    if (xo > 4) {
        acc
    } else {
        xa_pq_kk_bloads(xa_pq_kk_bload(acc, s, yo, xo), s, yo, (xo + 1))
    }
}

/// Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0.
// local
fn xa_pq_kk_chi(acc: Val, d: Val, yo: Val, xo: Val) -> Val {
    if (xo > 4) {
        acc
    } else {
        let a1 = xa_pq_v3(xa_pq_v3(acc, 1, 223, 10, al_mod((xo + 1), 5), al_mod((xo + 2), 5), -1), 1, 239, 10, 10, xo, -1);
        let a2 = (if ((yo == 0) && (xo == 0)) { xa_pq_v3(a1, 1, 239, 10, 10, 12, -1) } else { a1 });
        xa_pq_kk_chi(xa_aead_yst(a2, d, (32 * (xo + (5 * yo))), 10), d, yo, (xo + 1))
    }
}

/// Rho, pi, chi and iota for output rows yo..4.
// local
fn xa_pq_kk_rows(acc: Val, s: Val, d: Val, yo: Val) -> Val {
    if (yo > 4) {
        acc
    } else {
        xa_pq_kk_rows(xa_pq_kk_chi(xa_pq_kk_bloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))
    }
}

/// One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant.
// local
fn xa_pq_kk_round(acc: Val, s: Val, d: Val) -> Val {
    let a1 = xa_pq_kk_ds(xa_pq_kk_cols(acc, s, 0), 0);
    xa_pq_kk_rows(xa_asm(xa_aead_vxm(a1, 1, 1, 2, 0, 89, 12, 6, 0, -1), add_ri(6, 8)), s, d, 0)
}

/// Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm.
// local
fn xa_rt_keccak4x_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_keccak4x_hw"), sub_ri(4, 800), mov_ri(1, 12), label(".Lk4_loop"));
    let a1 = xa_pq_kk_round(xa_pq_kk_round(a0, 7, 4), 4, 7);
    let a2 = xa_asm(a1, sub_ri(1, 1), jcc("ne", ".Lk4_loop"));
    let a3 = xa_aead_wipe_frame(xa_pq_v3(a2, 1, 239, 0, 0, 0, -1), 0, 25);
    xa_asm(xa_aead_vzeroall(a3), add_ri(4, 800), mov_ri(0, 1), ret())
}

/// Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12.
// local
fn xa_pq_sk_b(x: Val) -> Val {
    nth(x, vec![0, 3, 1, 2, 5])
}

/// Theta column parities C[x..4] into the B registers from the state at base register s.
// local
fn xa_pq_sk_cols(acc: Val, s: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        let c = xa_pq_sk_b(x);
        xa_pq_sk_cols(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_xorq_m(xa_aead_ldq(acc, c, s, (8 * x)), c, s, (8 * (x + 5))), c, s, (8 * (x + 10))), c, s, (8 * (x + 15))), c, s, (8 * (x + 20))), s, (x + 1))
    }
}

/// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4.
// local
fn xa_pq_sk_ds(acc: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        let d = (8 + x);
        xa_pq_sk_ds(xa_asm(
            acc,
            mov_rr(d, xa_pq_sk_b(al_mod((x + 1), 5))),
            ror_ri64(d, 63),
            xor_rr(d, xa_pq_sk_b(al_mod((x + 4), 5)))
        ), (x + 1))
    }
}

/// B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated.
// local
fn xa_pq_sk_bloads(acc: Val, s: Val, yo: Val, xo: Val) -> Val {
    if (xo > 4) {
        acc
    } else {
        let xs = al_mod(((3 * yo) + xo), 5);
        let i = (xs + (5 * xo));
        let r = xa_pq_kk_rho(i);
        let b = xa_pq_sk_b(xo);
        let a1 = xa_asm(xa_aead_ldq(acc, b, s, (8 * i)), xor_rr(b, (8 + xs)));
        xa_pq_sk_bloads((if (r == 0) { a1 } else { xa_asm(a1, ror_ri64(b, (64 - r))) }), s, yo, (xo + 1))
    }
}

/// Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0.
// local
fn xa_pq_sk_chi(acc: Val, d: Val, yo: Val, xo: Val) -> Val {
    if (xo > 4) {
        acc
    } else {
        let a1 = xa_asm(
            acc,
            mov_rr(13, xa_pq_sk_b(al_mod((xo + 1), 5))),
            not_r(13),
            and_rr(13, xa_pq_sk_b(al_mod((xo + 2), 5))),
            xor_rr(13, xa_pq_sk_b(xo))
        );
        let a2 = (if ((yo == 0) && (xo == 0)) { xa_aead_xorq_m(a1, 13, 6, 0) } else { a1 });
        xa_pq_sk_chi(xa_aead_stq(a2, d, (8 * (xo + (5 * yo))), 13), d, yo, (xo + 1))
    }
}

/// Rho, pi, chi and iota for output rows yo..4.
// local
fn xa_pq_sk_rows(acc: Val, s: Val, d: Val, yo: Val) -> Val {
    if (yo > 4) {
        acc
    } else {
        xa_pq_sk_rows(xa_pq_sk_chi(xa_pq_sk_bloads(acc, s, yo, 0), d, yo, 0), s, d, (yo + 1))
    }
}

/// One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant.
// local
fn xa_pq_sk_round(acc: Val, s: Val, d: Val) -> Val {
    xa_asm(xa_pq_sk_rows(xa_pq_sk_ds(xa_pq_sk_cols(acc, s, 0), 0), s, d, 0), add_ri(6, 8))
}

/// Store rax (zero) over the 25 frame lanes i..24.
// local
fn xa_pq_sk_wipe(acc: Val, i: Val) -> Val {
    if (i > 24) {
        acc
    } else {
        xa_pq_sk_wipe(xa_aead_stq(acc, 4, (8 * i), 0), (i + 1))
    }
}

/// Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
/// two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
// local
fn xa_rt_keccak1x_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_pq_sk_round(xa_pq_sk_round(a0, 7, 4), 4, 7);
    let a2 = xa_pq_sk_wipe(xa_asm(a1, sub_ri(15, 1), jcc("ne", ".Lk1_loop"), xor_rr(0, 0)), 0);
    xa_asm(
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
}

/// ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t).
// local
fn xa_pq_dmont(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_v3(acc, 2, 40, t, r, 14, -1), 2, 40, t, t, 15, -1), 1, 251, r, r, t, -1), 115, 2, r, r, 32)
}

/// ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t).
// local
fn xa_pq_dred(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_v3(acc, 1, 254, t, r, 13, -1), 114, 4, t, t, 23), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1)
}

/// ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t).
// local
fn xa_pq_kmont(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_vsh(xa_pq_v3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1), 114, 4, r, r, 16)
}

/// ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t).
// local
fn xa_pq_kbarrett(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_pq_v3(acc, 2, 64, t, r, 12, -1), 1, 254, t, t, 13, -1), 114, 4, t, t, 26), 2, 64, t, t, 15, -1), 1, 250, r, r, t, -1)
}

/// Sign-extend the low dword of every qword of ymm r (scratch t).
// local
fn xa_pq_fix(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_v3(xa_aead_vx(xa_pq_vsh(acc, 114, 4, t, r, 31), 1, 1, 1, 0, 112, t, t, 160), 3, 2, r, r, t, 170)
}

/// One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
/// bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
/// Barrett on the sum.
// local
fn xa_pq_bf(acc: Val, bf: Val) -> Val {
    if (bf == 0) {
        xa_pq_dred(xa_pq_dred(xa_pq_v3(xa_pq_v3(xa_pq_dmont(xa_pq_v3(acc, 2, 40, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1), 1, 250, 4, 0, 1, -1), 3, 2), 4, 5)
    } else if (bf == 1) {
        xa_pq_dmont(xa_pq_v3(xa_pq_v3(xa_pq_dred(xa_pq_v3(acc, 1, 254, 3, 0, 1, -1), 3, 2), 1, 250, 4, 0, 1, -1), 2, 40, 4, 11, 4, -1), 4, 5)
    } else if (bf == 2) {
        xa_pq_v3(xa_pq_v3(xa_pq_kmont(xa_pq_v3(acc, 2, 64, 1, 11, 1, -1), 1, 2), 1, 254, 3, 0, 1, -1), 1, 250, 4, 0, 1, -1)
    } else {
        let a1 = xa_pq_v3(acc, 1, 254, 3, 0, 1, -1);
        xa_pq_kmont(xa_pq_v3(xa_pq_v3((if (bf == 4) { xa_pq_kbarrett(a1, 3, 2) } else { a1 }), 1, 250, 4, 1, 0, -1), 2, 64, 4, 11, 4, -1), 4, 5)
    }
}

/// Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse).
// local
fn xa_pq_zstep(acc: Val, dz: Val) -> Val {
    if (dz < 0) {
        xa_asm(acc, sub_ri(9, (0 - dz)))
    } else {
        xa_asm(acc, add_ri(9, dz))
    }
}

/// One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
/// ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
// local
fn xa_pq_ntt_layer(acc: Val, lbl: Val, s: Val, dz: Val, neg: Val, bf: Val) -> Val {
    let a0 = xa_asm(acc, mov_rr(8, 7), mov_ri(10, al_div(128, s)), label(concat(lbl, "b")));
    let a1 = xa_aead_vxm(a0, 1, 1, 2, 0, 88, 11, 9, 0, -1);
    let a2 = xa_pq_zstep((if al_truthy(&(neg)) { xa_pq_v3(a1, 1, 250, 11, 10, 11, -1) } else { a1 }), dz);
    let a3 = xa_asm(a2, mov_rr(0, 8), mov_ri(11, al_div(s, 4)), label(concat(lbl, "i")));
    let a4 = xa_pq_bf(xa_aead_yld(xa_aead_yld(a3, 0, 0, 0), 1, 0, (8 * s)), bf);
    let a5 = xa_aead_yst(xa_aead_yst(a4, 0, 0, 3), 0, (8 * s), 4);
    xa_asm(
        a5,
        add_ri(0, 32),
        sub_ri(11, 1),
        jcc("ne", concat(lbl, "i")),
        add_ri(8, (16 * s)),
        sub_ri(10, 1),
        jcc("ne", concat(lbl, "b"))
    )
}

/// Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords).
// local
fn xa_pq_split(acc: Val, kind: Val) -> Val {
    if (kind == 2) {
        xa_aead_vperm2i128(xa_aead_vperm2i128(acc, 0, 5, 6, 32), 1, 5, 6, 49)
    } else {
        xa_pq_v3(xa_pq_v3(acc, 1, 108, 0, 5, 6, -1), 1, 109, 1, 5, 6, -1)
    }
}

/// Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6.
// local
fn xa_pq_join(acc: Val, kind: Val) -> Val {
    if (kind == 2) {
        xa_aead_vperm2i128(xa_aead_vperm2i128(acc, 5, 3, 4, 32), 6, 3, 4, 49)
    } else {
        xa_pq_v3(xa_pq_v3(acc, 1, 108, 5, 3, 4, -1), 1, 109, 6, 3, 4, -1)
    }
}

/// One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
/// (vpmovsxdq) from the small-step table at rcx + aoff.
// local
fn xa_pq_ntt_small(acc: Val, lbl: Val, kind: Val, aoff: Val, bf: Val) -> Val {
    let a0 = xa_asm(acc, mov_rr(0, 7), mov_rr(8, 1), add_ri(8, aoff), mov_ri(10, 32), label(lbl));
    let a1 = xa_pq_split(xa_aead_yld(xa_aead_yld(a0, 5, 0, 0), 6, 0, 32), kind);
    let a2 = xa_pq_join(xa_pq_bf(xa_aead_vxm(a1, 1, 1, 2, 0, 37, 11, 8, 0, -1), bf), kind);
    let a3 = xa_aead_yst(xa_aead_yst(a2, 0, 0, 5), 0, 32, 6);
    xa_asm(a3, add_ri(0, 64), add_ri(8, 16), sub_ri(10, 1), jcc("ne", lbl))
}

/// Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
/// inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
// local
fn xa_pq_ntt_final(acc: Val, lbl: Val, fin: Val) -> Val {
    let a0 = xa_aead_yld(xa_asm(acc, mov_rr(0, 7), mov_ri(10, 64), label(lbl)), 0, 0, 0);
    let a1 = (if (fin == 0) { a0 } else { (if (fin == 2) { xa_pq_kbarrett(a0, 0, 2) } else { xa_pq_dmont(xa_pq_v3(a0, 2, 40, 0, 0, 11, -1), 0, 2) }) });
    let a2 = xa_aead_yst(xa_pq_fix(a1, 0, 2), 0, 0, 0);
    xa_asm(a2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", lbl))
}

/// ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended.
// local
fn xa_pq_ntt_kem_last(acc: Val, lbl: Val) -> Val {
    let a0 = xa_asm(xa_pq_bcast(xa_pq_bcast(acc, 11, 1441), 10, 1397), mov_rr(0, 7), mov_ri(10, 32), label(lbl));
    let a1 = xa_pq_v3(xa_pq_v3(xa_aead_yld(xa_aead_yld(a0, 0, 0, 0), 1, 0, 1024), 1, 254, 3, 0, 1, -1), 2, 64, 3, 3, 11, -1);
    let a2 = xa_pq_v3(xa_pq_v3(xa_pq_kmont(a1, 3, 2), 1, 250, 4, 1, 0, -1), 2, 64, 4, 4, 10, -1);
    let a3 = xa_pq_fix(xa_pq_fix(xa_pq_kmont(a2, 4, 5), 3, 2), 4, 5);
    let a4 = xa_aead_yst(xa_aead_yst(a3, 0, 0, 3), 0, 1024, 4);
    xa_asm(a4, add_ri(0, 32), sub_ri(10, 1), jcc("ne", lbl))
}

/// Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15.
// local
fn xa_pq_ntt_consts(acc: Val, dsa: Val) -> Val {
    if al_truthy(&(dsa)) {
        xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(acc, 15, 8380417), 14, 58728449), 13, 4194304)
    } else {
        xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(acc, 15, 3329), 14, 62209), 13, 33554432), 12, 20159)
    }
}

/// Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards.
// local
fn xa_pq_ntt_fwd_layers(acc: Val, pfx: Val, s: Val, bf: Val) -> Val {
    if (s < 4) {
        acc
    } else {
        xa_pq_ntt_fwd_layers(xa_pq_ntt_layer(acc, concat(pfx, s.to_string()), s, 4, None, bf), pfx, al_div(s, 2), bf)
    }
}

/// Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
/// layers of step 8 and 32 add the Barrett reduction (bf 4).
// local
fn xa_pq_ntt_inv_layers(acc: Val, pfx: Val, s: Val, top: Val, neg: Val, bf: Val) -> Val {
    if (s > top) {
        acc
    } else {
        xa_pq_ntt_inv_layers(xa_pq_ntt_layer(xa_asm(acc, mov_rr(9, 2), add_ri(9, (4 * (al_div(256, s) - 1)))), concat(pfx, s.to_string()), s, -4, neg, (if ((bf == 3) && ((s == 8) || (s == 32))) { 4 } else { bf })), pfx, (s * 2), top, neg, bf)
    }
}

/// The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit.
// local
fn xa_pq_ntt_modes(acc: Val) -> Val {
    let m0 = xa_pq_ntt_final(xa_pq_ntt_small(xa_pq_ntt_small(xa_pq_ntt_fwd_layers(xa_asm(xa_pq_ntt_consts(xa_asm(acc, label(".Lntt_m0")), true), mov_rr(9, 2), add_ri(9, 4)), ".Lntt0_", 128, 0), ".Lntt0_s2", 2, 0, 0), ".Lntt0_s1", 1, 512, 0), ".Lntt0_f", 0);
    let m1a = xa_pq_ntt_small(xa_pq_ntt_small(xa_pq_v3(xa_pq_ntt_consts(xa_asm(m0, jmp(".Lntt_done"), label(".Lntt_m1")), true), 1, 239, 10, 10, 10, -1), ".Lntt1_s1", 1, 1024, 1), ".Lntt1_s2", 2, 1536, 1);
    let m1 = xa_pq_ntt_final(xa_pq_bcast(xa_pq_ntt_inv_layers(m1a, ".Lntt1_", 4, 128, true, 1), 11, 41978), ".Lntt1_f", 1);
    let m2 = xa_pq_ntt_final(xa_pq_ntt_small(xa_pq_ntt_fwd_layers(xa_asm(
        xa_pq_ntt_consts(xa_asm(m1, jmp(".Lntt_done"), label(".Lntt_m2")), None),
        mov_rr(9, 2),
        add_ri(9, 4)
    ), ".Lntt2_", 128, 2), ".Lntt2_s2", 2, 2048, 2), ".Lntt2_f", 2);
    let m3 = xa_pq_ntt_inv_layers(xa_pq_ntt_small(xa_pq_ntt_consts(xa_asm(m2, jmp(".Lntt_done"), label(".Lntt_m3")), None), ".Lntt3_s2", 2, 2560, 3), ".Lntt3_", 4, 64, None, 3);
    xa_pq_ntt_kem_last(m3, ".Lntt3_last")
}

/// Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7).
// local
fn xa_pq_vmovq_rax(acc: Val, x: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![196, 225, 249, 110, (192 + (8 * x))])
}

/// Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
/// (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
// local
fn xa_pq_ntt_gate(acc: Val, pfx: Val, b: Val) -> Val {
    let a0 = xa_aead_vx(xa_pq_vmovq_rax(xa_asm(acc, mov_ri(0, 1), shl_ri(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1);
    let a1 = xa_asm(xa_pq_v3(a0, 1, 239, 8, 8, 8, -1), mov_rr(0, 7), mov_ri(10, 64), label(concat(pfx, "g")));
    let a2 = xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_aead_yld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)), 1, 235, 8, 8, 0, -1);
    xa_asm(
        xa_aead_vx(xa_asm(a2, add_ri(0, 32), sub_ri(10, 1), jcc("ne", concat(pfx, "g"))), 1, 1, 2, 0, 23, 8, 8, -1),
        jcc("ne", ".Lntt_skip")
    )
}

/// Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
/// return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
// local
fn xa_rt_ntt_avx2_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let g0 = xa_asm(xa_pq_ntt_gate(xa_asm(a0, label(".Lntt_g0")), ".Lntt_g0", 30), jmp(".Lntt_m0"));
    let g1 = xa_asm(xa_pq_ntt_gate(xa_asm(g0, label(".Lntt_g1")), ".Lntt_g1", 29), jmp(".Lntt_m1"));
    let g2 = xa_asm(xa_pq_ntt_gate(xa_asm(g1, label(".Lntt_g2")), ".Lntt_g2", 15), jmp(".Lntt_m2"));
    let g3 = xa_asm(xa_pq_ntt_gate(xa_asm(g2, label(".Lntt_g3")), ".Lntt_g3", 13), jmp(".Lntt_m3"));
    let sk = xa_asm(xa_aead_vzeroall(xa_asm(g3, label(".Lntt_skip"))), xor_rr(0, 0), ret());
    xa_asm(xa_aead_vzeroall(xa_asm(xa_pq_ntt_modes(sk), label(".Lntt_done"))), mov_ri(0, 1), ret())
}

/// Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
/// per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
// local
fn xa_pq_gate_loop(acc: Val, pfx: Val, base: Val, n: Val, b: Val) -> Val {
    let a1 = xa_asm(acc, mov_rr(0, base), mov_ri(10, n), label(pfx));
    xa_asm(
        xa_pq_v3(xa_pq_vsh(xa_pq_v3(xa_aead_yld(a1, 0, 0, 0), 1, 212, 0, 0, 9, -1), 115, 2, 0, 0, (b + 1)), 1, 235, 8, 8, 0, -1),
        add_ri(0, 32),
        sub_ri(10, 1),
        jcc("ne", pfx)
    )
}

/// Set ymm9 = 2^b in every qword and clear the ymm8 accumulator.
// local
fn xa_pq_gate_init(acc: Val, b: Val) -> Val {
    xa_pq_v3(xa_aead_vx(xa_pq_vmovq_rax(xa_asm(acc, mov_ri(0, 1), shl_ri(0, b)), 1), 1, 1, 2, 0, 89, 9, 1, -1), 1, 239, 8, 8, 8, -1)
}

/// ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
/// 2^22, q^-1 and q), each sign-extended into its qword.
// local
fn xa_pq_mul_dsa(acc: Val, lbl: Val, accp: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(10, 64), label(lbl));
    let a1 = xa_pq_dmont(xa_pq_v3(xa_aead_yld(xa_aead_yld(a0, 0, 6, 0), 1, 2, 0), 2, 40, 0, 0, 1, -1), 0, 2);
    let a2 = if al_truthy(&(accp)) {
        xa_pq_dred(xa_pq_v3(xa_aead_yld(a1, 1, 7, 0), 1, 254, 0, 0, 1, -1), 0, 2)
    } else {
        a1
    };
    let a3 = xa_aead_yst(xa_pq_fix(a2, 0, 2), 7, 0, 0);
    xa_asm(a3, add_ri(6, 32), add_ri(2, 32), add_ri(7, 32), sub_ri(10, 1), jcc("ne", lbl))
}

/// One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
/// (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
// local
fn xa_pq_kem_term(acc: Val) -> Val {
    let a0 = xa_aead_yld(xa_aead_yld(acc, 0, 0, 0), 1, 10, 0);
    let a1 = xa_pq_v3(xa_pq_v3(a0, 2, 40, 2, 0, 1, -1), 1, 212, 3, 3, 2, -1);
    xa_pq_v3(xa_pq_v3(xa_aead_vx(a1, 1, 1, 1, 0, 112, 1, 1, 78), 2, 40, 2, 0, 1, -1), 1, 212, 4, 4, 2, -1)
}

/// ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
/// the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
// local
fn xa_pq_kmont64(acc: Val, r: Val, t: Val) -> Val {
    xa_pq_vsh(xa_pq_v3(xa_pq_v3(xa_pq_vsh(xa_pq_vsh(xa_pq_v3(acc, 2, 64, t, r, 14, -1), 114, 6, t, t, 16), 114, 4, t, t, 16), 2, 40, t, t, 15, -1), 1, 251, r, r, t, -1), 115, 2, r, r, 16)
}

/// ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
/// per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
/// and r1 = mont(S01) in the odd lanes.
// local
fn xa_pq_mul_kem(acc: Val, lbl: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(11, 64), label(lbl), mov_rr(0, 6), mov_rr(10, 2), mov_rr(1, 3));
    let a1 = xa_pq_v3(xa_pq_v3(a0, 1, 239, 3, 3, 3, -1), 1, 239, 4, 4, 4, -1);
    let a2 = xa_asm(
        xa_pq_kem_term(xa_asm(a1, label(concat(lbl, "t")))),
        add_rr(0, 8),
        add_ri(10, 2048),
        sub_ri(1, 1),
        jcc("ne", concat(lbl, "t"))
    );
    let a3 = xa_pq_v3(xa_aead_vx(a2, 1, 1, 1, 0, 112, 5, 4, 78), 1, 212, 4, 4, 5, -1);
    let a4 = xa_aead_vx(xa_pq_kmont64(xa_pq_v3(a3, 1, 235, 5, 3, 3, -1), 5, 2), 1, 1, 1, 0, 112, 5, 5, 78);
    let a5 = xa_pq_v3(xa_pq_v3(xa_aead_vxm(a4, 1, 1, 2, 0, 37, 6, 9, 0, -1), 2, 40, 5, 5, 6, -1), 1, 212, 5, 5, 3, -1);
    let a6 = xa_pq_kmont64(xa_pq_kmont64(a5, 5, 2), 4, 2);
    let a7 = xa_aead_yst(xa_pq_fix(xa_pq_v3(a6, 3, 2, 5, 5, 4, 204), 5, 2), 7, 0, 5);
    xa_asm(
        a7,
        add_ri(6, 32),
        add_ri(2, 32),
        add_ri(7, 32),
        add_ri(9, 16),
        sub_ri(11, 1),
        jcc("ne", lbl)
    )
}

/// ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
/// rax, rcx, r10 and r11 are scratch.
// local
fn xa_pq_kem_gate(acc: Val) -> Val {
    let a1 = xa_asm(acc, mov_rr(1, 6), mov_rr(11, 3), label(".Lpm_kga2"));
    let a2 = xa_asm(
        xa_pq_gate_loop(a1, ".Lpm_kga", 1, 64, 15),
        add_rr(1, 8),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kga2"),
        mov_rr(1, 2),
        mov_rr(11, 3),
        label(".Lpm_kgb2")
    );
    xa_asm(
        xa_pq_gate_loop(a2, ".Lpm_kgb", 1, 64, 15),
        add_ri(1, 2048),
        sub_ri(11, 1),
        jcc("ne", ".Lpm_kgb2")
    )
}

/// Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
/// r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
/// when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
/// every ML-KEM term); every ymm is cleared and rbx restored before return.
// local
fn xa_rt_pqmul_avx2_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_pqmul_avx2"),
        push(3),
        mov_rr(3, 1),
        shr_ri(3, 2),
        cmp_ri(1, 2),
        jcc("ae", ".Lpm_kem")
    );
    let g0 = xa_pq_gate_loop(xa_pq_gate_loop(xa_pq_gate_init(a0, 29), ".Lpm_ga", 6, 64, 29), ".Lpm_gb", 2, 64, 29);
    let g1 = xa_asm(g0, cmp_ri(1, 0), jcc("e", ".Lpm_gd"));
    let g2 = xa_asm(xa_pq_gate_loop(g1, ".Lpm_gc", 7, 64, 29), label(".Lpm_gd"));
    let g3 = xa_asm(xa_aead_vx(g2, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"));
    let d0 = xa_pq_bcast(xa_pq_bcast(xa_pq_bcast(g3, 15, 8380417), 14, 58728449), 13, 4194304);
    let d1 = xa_asm(d0, cmp_ri(1, 0), jcc("ne", ".Lpm_dacc"));
    let d2 = xa_asm(xa_pq_mul_dsa(d1, ".Lpm_d0", None), jmp(".Lpm_done"), label(".Lpm_dacc"));
    let d3 = xa_asm(xa_pq_mul_dsa(d2, ".Lpm_d1", true), jmp(".Lpm_done"), label(".Lpm_kem"));
    let k1 = xa_pq_kem_gate(xa_pq_gate_init(d3, 15));
    let k2 = xa_asm(xa_aead_vx(k1, 1, 1, 2, 0, 23, 8, 8, -1), jcc("ne", ".Lpm_skip"));
    let k3 = xa_pq_mul_kem(xa_pq_bcast(xa_pq_bcast(k2, 15, 3329), 14, 62209), ".Lpm_k");
    let sk = xa_asm(
        xa_aead_vzeroall(xa_asm(k3, jmp(".Lpm_done"), label(".Lpm_skip"))),
        pop(3),
        xor_rr(0, 0),
        ret()
    );
    xa_asm(xa_aead_vzeroall(xa_asm(sk, label(".Lpm_done"))), pop(3), mov_ri(0, 1), ret())
}

/// Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
/// the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
/// (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
/// and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
// local
fn xa_rt_env_cpuid_probe_onto(acc: Val, lbl: Val, pfx: Val, envw: Val, ebx_mask: Val, fail_val: Val, ok_val: Val, zmask: Val, zval: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(lbl),
        xor_rr(11, 11),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc("e", concat(pfx, "cpuid")),
        sub_ri(4, 24),
        mov_ri(0, nth(0, envw)),
        mov_mr32(4, 0, 0),
        mov_ri(0, nth(1, envw)),
        mov_mr32(4, 4, 0),
        mov_ri(0, nth(2, envw)),
        mov_mr32(4, 8, 0),
        mov_ri(0, nth(3, envw)),
        mov_mr32(4, 12, 0),
        label(concat(pfx, "env_lp")),
        mov_rm(9, 8, 0),
        cmp_ri(9, 0),
        jcc("e", concat(pfx, "env_none")),
        add_ri(8, 8),
        mov_rr(10, 4),
        mov_ri(11, 16),
        label(concat(pfx, "env_cmp")),
        cmp_ri(11, 0),
        jcc("e", concat(pfx, "env_hit")),
        movzx_rm8(0, 9, 0),
        movzx_rm8(2, 10, 0),
        cmp_rr(0, 2),
        jcc("ne", concat(pfx, "env_lp")),
        add_ri(9, 1),
        add_ri(10, 1),
        sub_ri(11, 1),
        jmp(concat(pfx, "env_cmp")),
        label(concat(pfx, "env_hit")),
        movzx_rm8(0, 9, 0),
        cmp_ri(0, 49),
        jcc("ne", (if (zmask > 0) { concat(pfx, "env_c2") } else { concat(pfx, "env_lp") })),
        movzx_rm8(0, 9, 1),
        cmp_ri(0, 0),
        jcc("ne", concat(pfx, "env_lp")),
        add_ri(4, 24),
        mov_ri(0, 1),
        ret()
    );
    let a1 = if (zmask > 0) {
        xa_asm(
            a0,
            label(concat(pfx, "env_c2")),
            cmp_ri(0, 50),
            jcc("ne", concat(pfx, "env_lp")),
            movzx_rm8(0, 9, 1),
            cmp_ri(0, 0),
            jcc("ne", concat(pfx, "env_lp")),
            mov_ri(11, 1),
            jmp(concat(pfx, "env_done")),
            label(concat(pfx, "env_none")),
            xor_rr(11, 11),
            label(concat(pfx, "env_done")),
            add_ri(4, 24)
        )
    } else {
        xa_asm(a0, label(concat(pfx, "env_none")), add_ri(4, 24))
    };
    let a2 = xa_asm(
        a1,
        label(concat(pfx, "cpuid")),
        push(3),
        mov_ri(8, fail_val),
        mov_ri(0, 1),
        xor_rr(1, 1),
        cpuid(),
        and_ri(1, 402653184),
        cmp_ri(1, 402653184),
        jcc("ne", concat(pfx, "done")),
        xor_rr(1, 1),
        xgetbv(),
        mov_rr(10, 0),
        and_ri(0, 6),
        cmp_ri(0, 6),
        jcc("ne", concat(pfx, "done")),
        xor_rr(0, 0),
        xor_rr(1, 1),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", concat(pfx, "done")),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        mov_rr(9, 3),
        and_ri(3, ebx_mask),
        cmp_ri(3, ebx_mask),
        jcc("ne", concat(pfx, "done")),
        mov_ri(8, ok_val)
    );
    let a3 = if (zmask > 0) {
        xa_asm(
            a2,
            test_rr(11, 11),
            jcc("ne", concat(pfx, "done")),
            and_ri(10, 230),
            cmp_ri(10, 230),
            jcc("ne", concat(pfx, "done")),
            mov_ri(0, zmask),
            and_rr(9, 0),
            cmp_rr(9, 0),
            jcc("ne", concat(pfx, "done")),
            mov_ri(8, zval)
        )
    } else {
        a2
    };
    xa_asm(a3, label(concat(pfx, "done")), pop(3), mov_rr(0, 8), ret())
}

/// Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
/// Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
/// (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
// local
fn xa_rt_pqc_probe_onto(acc: Val) -> Val {
    xa_rt_env_cpuid_probe_onto(acc, "rt_pqc_hw_probe", ".Lpqp_", vec![1162431553, 1330536270, 1599555679, 1027821904], 32, 5, 7, 2147549184, 15)
}

/// True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`.
pub fn xa_rt_aead_needed_p(rt_names: Val) -> Val {
    if (!((xa_sb_has_p("rt_b_bytes_aes128_ecb_block", rt_names)).is_none())) {
        true
    } else {
        if (!((xa_sb_has_p("rt_b_bytes_aes128_gcm_seal", rt_names)).is_none())) {
            true
        } else {
            if (!((xa_sb_has_p("rt_b_bytes_aes128_gcm_open", rt_names)).is_none())) {
                true
            } else {
                if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_seal", rt_names)).is_none())) {
                    true
                } else {
                    if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_open", rt_names)).is_none())) {
                        true
                    } else {
                        if (!((xa_sb_has_p("rt_b_bytes_aes128_gcm_seal_iv", rt_names)).is_none())) {
                            true
                        } else {
                            if (!((xa_sb_has_p("rt_b_bytes_aes128_gcm_open_iv", rt_names)).is_none())) {
                                true
                            } else {
                                if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_seal_iv", rt_names)).is_none())) {
                                    true
                                } else {
                                    if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_open_iv", rt_names)).is_none())) {
                                        true
                                    } else {
                                        if (!((xa_sb_has_p("rt_b_bytes_chacha20_poly1305_seal", rt_names)).is_none())) {
                                            true
                                        } else {
                                            if (!((xa_sb_has_p("rt_b_bytes_chacha20_poly1305_open", rt_names)).is_none())) {
                                                true
                                            } else {
                                                if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_seal", rt_names)).is_none())) {
                                                    true
                                                } else {
                                                    if (!((xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_open", rt_names)).is_none())) {
                                                        true
                                                    } else {
                                                        if (!((xa_sb_has_p("rt_b_secret_slot_aead_seal", rt_names)).is_none())) {
                                                            true
                                                        } else {
                                                            if (!((xa_sb_has_p("rt_b_secret_slot_aead_open", rt_names)).is_none())) {
                                                                true
                                                            } else {
                                                                if (!((xa_sb_has_p("rt_b_secret_slot_aead_seal_into", rt_names)).is_none())) {
                                                                    true
                                                                } else {
                                                                    if (!((xa_sb_has_p("rt_fbip_secret_slot_aead_seal_into", rt_names)).is_none())) {
                                                                        true
                                                                    } else {
                                                                        if (!((xa_sb_has_p("rt_b_secret_slot_aead_open_into", rt_names)).is_none())) {
                                                                            true
                                                                        } else {
                                                                            if (!((xa_sb_has_p("rt_fbip_secret_slot_aead_open_into", rt_names)).is_none())) {
                                                                                true
                                                                            } else {
                                                                                if (!((xa_sb_has_p("rt_b_secret_slot_tls13_seal", rt_names)).is_none())) {
                                                                                    true
                                                                                } else {
                                                                                    if (!((xa_sb_has_p("rt_b_secret_slot_tls13_open", rt_names)).is_none())) {
                                                                                        true
                                                                                    } else {
                                                                                        if (!((xa_sb_has_p("rt_b_secret_slot_quic_1rtt_seal_into", rt_names)).is_none())) {
                                                                                            true
                                                                                        } else {
                                                                                            if (!((xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_seal_into", rt_names)).is_none())) {
                                                                                                true
                                                                                            } else {
                                                                                                if (!((xa_sb_has_p("rt_b_secret_slot_quic_1rtt_open_into", rt_names)).is_none())) {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (!((xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_open_into", rt_names)).is_none())) {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (!((xa_sb_has_p("rt_b_secret_slot_aes128_ecb", rt_names)).is_none())) {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (!((xa_sb_has_p("rt_b_secret_slot_hmac_into", rt_names)).is_none())) {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (!((xa_sb_has_p("rt_b_secret_slot_hkdf_expand", rt_names)).is_none())) {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (!((xa_sb_has_p("rt_b_bytes_sha512", rt_names)).is_none())) {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (!((xa_sb_has_p("rt_b_bytes_sha384", rt_names)).is_none())) {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (!((xa_sb_has_p("rt_b_i32_vec_argon2_fill_block", rt_names)).is_none())) {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (!((xa_sb_has_p("rt_fbip_i32_vec_argon2_fill_block", rt_names)).is_none())) {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (!((xa_sb_has_p("rt_w1d_aead_hw_flags", rt_names)).is_none())) {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (!((xa_sb_has_p("rt_w1d_pqc_hw_flags", rt_names)).is_none())) {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            xa_rt_aead_simd_needed_p(rt_names)
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions).
pub fn xa_rt_aead_x64_ir() -> Val {
    xa_append_fast(
        reverse(
            {
                let __th_1 = None;
                let __th_2 = xa_rt_aead_probe_onto(__th_1);
                let __th_3 = xa_rt_aead_ecb_onto(__th_2);
                let __th_4 = xa_rt_aead_gcm128_onto(__th_3);
                let __th_5 = xa_rt_aead_gcm256_onto(__th_4);
                let __th_6 = xa_rt_aead_chacha20_onto(__th_5);
                let __th_7 = xa_rt_sha512_probe_onto(__th_6);
                let __th_8 = xa_rt_sha512_blocks_onto(__th_7);
                let __th_9 = xa_rt_pqc_probe_onto(__th_8);
                let __th_10 = xa_rt_keccak1x_onto(__th_9);
                let __th_11 = xa_rt_keccak4x_onto(__th_10);
                let __th_12 = xa_rt_ntt_avx2_onto(__th_11);
                xa_rt_pqmul_avx2_onto(__th_12)
            }
        ),
        xa_rt_aead_simd_x64_ir()
    )
}

/// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`.
// local
fn xa_ecc_adx(acc: Val, pfx: Val, dst: Val, src: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        pfx,
        (72 + (if (dst >= 8) { 4 } else { 0 }) + (if (src >= 8) { 1 } else { 0 })),
        15,
        56,
        246,
        xa_md_modrm(dst, src)
    ])
}

/// Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended).
// local
fn xa_ecc_grp1_i8(acc: Val, ext: Val, r: Val, imm: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![(72 + (if (r >= 8) { 1 } else { 0 })), 131, (192 + (ext * 8) + al_mod(r, 8)), (imm & 255)])
}

/// Emit `cmovc r64 dst, r64 src`.
// local
fn xa_ecc_cmovc(acc: Val, dst: Val, src: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        (72 + (if (dst >= 8) { 4 } else { 0 }) + (if (src >= 8) { 1 } else { 0 })),
        15,
        66,
        xa_md_modrm(dst, src)
    ])
}

/// One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags).
// local
fn xa_ecc_row(acc: Val, i: Val, bb: Val) -> Val {
    let t = (8 + i);
    let a0 = xa_asm(xa_aead_ldq(acc, 2, bb, (8 * i)), xor_rr(0, 0));
    let a1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a0, 5, 1, 6, 0), 102, t, 1), 243, (t + 1), 5);
    let a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a1, 5, 1, 6, 8), 102, (t + 1), 1), 243, (t + 2), 5);
    let a3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a2, 5, 1, 6, 16), 102, (t + 2), 1), 243, (t + 3), 5);
    xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(a3, (t + 4), 1, 6, 24), 102, (t + 3), 1), 243, (t + 4), 0), 102, (t + 4), 0)
}

/// t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square).
// local
fn xa_ecc_prod(acc: Val, bb: Val) -> Val {
    let a0 = xa_aead_mulx_m(xa_aead_ldq(acc, 2, bb, 0), 9, 8, 6, 0);
    let a1 = xa_asm(xa_aead_mulx_m(a0, 10, 1, 6, 8), add_rr(9, 1));
    let a2 = xa_asm(xa_aead_mulx_m(a1, 11, 1, 6, 16), adc_rr(10, 1));
    let a3 = xa_aead_adc_ri8(xa_asm(xa_aead_mulx_m(a2, 12, 1, 6, 24), adc_rr(11, 1)), 12, 0);
    xa_ecc_row(xa_ecc_row(xa_ecc_row(a3, 1, bb), 2, bb), 3, bb)
}

/// t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
/// (rcx, rbp, rbx scratch).
// local
fn xa_ecc_sqr(acc: Val) -> Val {
    let a0 = xa_aead_mulx_m(xa_aead_mulx_m(xa_aead_ldq(acc, 2, 6, 0), 10, 9, 6, 8), 11, 1, 6, 16);
    let a1 = xa_asm(
        xa_aead_mulx_m(xa_asm(a0, xor_rr(0, 0), adc_rr(10, 1)), 12, 5, 6, 24),
        mov_rm(2, 6, 8),
        adc_rr(11, 5)
    );
    let a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx_m(xa_asm(xa_aead_adc_ri8(a1, 12, 0), xor_rr(13, 13)), 5, 1, 6, 16), 102, 11, 1), 243, 12, 5);
    let a3 = xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx_m(a2, 5, 1, 6, 24), mov_rm(2, 6, 16)), 102, 12, 1), 243, 13, 5);
    let a4 = xa_asm(xa_aead_mulx_m(xa_aead_adc_ri8(a3, 13, 0), 14, 1, 6, 24), mov_rm(2, 6, 0), xor_rr(15, 15));
    let a5 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(a4, 102, 9, 9), 243, 13, 1), 102, 10, 10), 243, 14, 15);
    let a6 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a5, 5, 8, 2), mov_rm(2, 6, 8)), 102, 11, 11), 243, 9, 5), 102, 12, 12);
    let a7 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a6, 3, 1, 2), mov_rm(2, 6, 16)), 102, 13, 13), 243, 10, 1), 102, 14, 14);
    let a8 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_asm(xa_aead_mulx(a7, 5, 1, 2), mov_rm(2, 6, 24)), 243, 11, 3), 102, 15, 15), 243, 12, 1), 243, 13, 5);
    xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a8, 3, 1, 2), 243, 14, 1), 243, 15, 3)
}

/// Store r(base)..r(base + 3) to [rdi].
// local
fn xa_ecc_store4(acc: Val, base: Val) -> Val {
    xa_aead_stq(xa_aead_stq(xa_aead_stq(xa_aead_stq(acc, 7, 0, base), 7, 8, (base + 1)), 7, 16, (base + 2)), 7, 24, (base + 3))
}

/// [rdi] = r8..r11 + 38 r12..r15, folded below 2^256.
// local
fn xa_ecc_red25519(acc: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(2, 38), xor_rr(0, 0));
    let a1 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a0, 5, 1, 12), 102, 8, 1), 243, 9, 5);
    let a2 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a1, 5, 1, 13), 102, 9, 1), 243, 10, 5);
    let a3 = xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a2, 5, 1, 14), 102, 10, 1), 243, 11, 5);
    let a4 = xa_ecc_adx(xa_ecc_adx(xa_ecc_adx(xa_aead_mulx(a3, 12, 1, 15), 102, 11, 1), 243, 12, 0), 102, 12, 0);
    let a5 = xa_asm(
        xa_aead_mulx(a4, 5, 1, 12),
        add_rr(8, 1),
        adc_rr(9, 0),
        adc_rr(10, 0),
        adc_rr(11, 0),
        sbb_rr(1, 1),
        and_ri(1, 38),
        add_rr(8, 1)
    );
    xa_ecc_store4(a5, 8)
}

/// One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
/// deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
// local
fn xa_ecc_pstep(acc: Val, i: Val) -> Val {
    let t = (8 + i);
    let c = (if (i == 3) { 3 } else { t });
    let a0 = xa_asm(xa_aead_mulx(xa_asm(acc, mov_rr(2, t)), 5, 1, 6), mov_rr(0, t), shl_ri(0, 32), shr_ri(2, 32));
    let a1 = (if (i == 3) { a0 } else { xa_asm(a0, xor_rr(t, t)) });
    xa_aead_adc_ri8(xa_asm(a1, add_rr((t + 1), 0), adc_rr((t + 2), 2), adc_rr((t + 3), 1), adc_rr((t + 4), 5)), c, 0)
}

/// Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p).
// local
fn xa_ecc_redp256_reg(acc: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(6, -4294967295), xor_rr(3, 3));
    let a1 = xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(a0, 0), 1), 2), 3);
    let a2 = xa_asm(
        xa_aead_adc_ri8(xa_asm(a1, add_rr(13, 8), adc_rr(14, 9), adc_rr(15, 10)), 3, 0),
        mov_rr(8, 12),
        mov_rr(9, 13),
        mov_rr(10, 14),
        mov_rr(11, 15),
        mov_ri(0, 4294967295)
    );
    let a3 = xa_ecc_grp1_i8(xa_asm(xa_ecc_grp1_i8(a2, 5, 12, -1), sbb_rr(13, 0)), 3, 14, 0);
    let a4 = xa_ecc_grp1_i8(xa_asm(a3, sbb_rr(15, 6)), 3, 3, 0);
    xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(a4, 12, 8), 13, 9), 14, 10), 15, 11)
}

/// [rdi] = r8..r15 * 2^-256 mod p, canonical.
// local
fn xa_ecc_redp256(acc: Val) -> Val {
    xa_ecc_store4(xa_ecc_redp256_reg(acc), 12)
}

/// Reduction for field f (0 = 2^255 - 19, 1 = P-256).
// local
fn xa_ecc_red(acc: Val, f: Val) -> Val {
    if (f == 0) {
        xa_ecc_red25519(acc)
    } else {
        xa_ecc_redp256(acc)
    }
}

/// Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1.
// local
fn xa_ecc_exit(acc: Val) -> Val {
    xa_asm(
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
}

/// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f.
// local
fn xa_rt_ecc_mul_onto(acc: Val, lbl: Val, f: Val) -> Val {
    let a0 = xa_asm(acc, label(lbl), push(3), push(5), push(12), push(13), push(14), push(15), mov_rr(3, 2));
    xa_ecc_exit(xa_ecc_red(xa_ecc_prod(a0, 3), f))
}

/// Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]).
// local
fn xa_rt_ecc_sq_onto(acc: Val, lbl: Val, f: Val) -> Val {
    let lp = concat(".L", lbl, "_lp");
    let a0 = xa_asm(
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
    );
    let a1 = xa_ecc_red(xa_ecc_sqr(a0), f);
    xa_ecc_exit(xa_asm(
        a1,
        mov_rr(6, 7),
        mov_rm(0, 4, 0),
        sub_ri(0, 1),
        mov_mr(4, 0, 0),
        jcc("ne", lp),
        pop(0),
        xor_rr(0, 0)
    ))
}

/// Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain.
// local
fn xa_ecc_load_op(acc: Val, sub_p: Val) -> Val {
    let a0 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(acc, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24);
    xa_aead_gm(xa_aead_gm(xa_aead_gm(xa_aead_gm(a0, (if al_truthy(&(sub_p)) { vec![43] } else { vec![3] }), 8, 2, 0, None), (if al_truthy(&(sub_p)) { vec![27] } else { vec![19] }), 9, 2, 8, None), (if al_truthy(&(sub_p)) { vec![27] } else { vec![19] }), 10, 2, 16, None), (if al_truthy(&(sub_p)) { vec![27] } else { vec![19] }), 11, 2, 24, None)
}

/// Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256).
// local
fn xa_ecc_fold38(acc: Val, sub_p: Val) -> Val {
    let e = (if al_truthy(&(sub_p)) { 3 } else { 2 });
    let a0 = xa_asm(acc, sbb_rr(0, 0), and_ri(0, 38));
    let a1 = (if al_truthy(&(sub_p)) { xa_asm(a0, sub_rr(8, 0)) } else { xa_asm(a0, add_rr(8, 0)) });
    let a2 = xa_ecc_grp1_i8(xa_ecc_grp1_i8(xa_ecc_grp1_i8(a1, e, 9, 0), e, 10, 0), e, 11, 0);
    let a3 = xa_asm(a2, sbb_rr(0, 0), and_ri(0, 38));
    if al_truthy(&(sub_p)) {
        xa_asm(a3, sub_rr(8, 0))
    } else {
        xa_asm(a3, add_rr(8, 0))
    }
}

/// With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered).
// local
fn xa_ecc_addp_mask(acc: Val) -> Val {
    xa_asm(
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
}

/// Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11).
// local
fn xa_ecc_addsub_body(acc: Val, f: Val, sub_p: Val) -> Val {
    let a0 = xa_asm(acc, xor_rr(0, 0));
    let a1 = xa_ecc_load_op(a0, sub_p);
    let a2 = (if (f == 0) { xa_ecc_fold38(a1, sub_p) } else { (if al_truthy(&(sub_p)) { xa_ecc_addp_mask(xa_asm(a1, sbb_rr(0, 0), xor_rr(6, 6))) } else { xa_ecc_addp_mask(xa_ecc_grp1_i8(xa_asm(
        xa_ecc_grp1_i8(xa_asm(a1, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)), 5, 8, -1),
        sbb_rr(9, 1),
        sbb_rr(10, 6),
        sbb_rr(11, 2)
    ), 3, 0, 0)) }) });
    xa_ecc_store4(a2, 8)
}

/// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only.
// local
fn xa_rt_ecc_addsub_onto(acc: Val, lbl: Val, f: Val, sub_p: Val) -> Val {
    xa_asm(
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
}

/// Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r).
// local
fn xa_ecc_vmovq(acc: Val, xmm: Val, gpr: Val) -> Val {
    xa_aead_emit_bytes(acc, vec![
        196,
        ((if (xmm >= 8) { 0 } else { 128 }) + 64 + (if (gpr >= 8) { 0 } else { 32 }) + 1),
        249,
        110,
        xa_md_modrm(xmm, gpr)
    ])
}

/// Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`.
// local
fn xa_ecc_addr(acc: Val, reg: Val, op: Val, po: Val, qo: Val) -> Val {
    if (!pairp(op)) {
        xa_asm(acc, lea_rm(reg, 4, op))
    } else {
        let so = (if al_eq(head(op), sym("p")) { po } else { qo });
        let d = tail(op);
        let a0 = xa_asm(acc, mov_rm(reg, 4, so));
        if (d == 0) {
            a0
        } else {
            xa_asm(a0, add_ri(reg, d))
        }
    }
}

/// Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi).
// local
fn xa_ecc_p256_csub(acc: Val) -> Val {
    xa_ecc_addp_mask(xa_ecc_grp1_i8(xa_asm(
        xa_ecc_grp1_i8(xa_asm(acc, adc_rr(0, 0), mov_ri(1, 4294967295), mov_ri(2, -4294967295), xor_rr(6, 6)), 5, 8, -1),
        sbb_rr(9, 1),
        sbb_rr(10, 6),
        sbb_rr(11, 2)
    ), 3, 0, 0))
}

/// Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15).
// local
fn xa_ecc_p256_dbl_reg(acc: Val) -> Val {
    xa_ecc_p256_csub(xa_asm(acc, xor_rr(0, 0), add_rr(8, 8), adc_rr(9, 9), adc_rr(10, 10), adc_rr(11, 11)))
}

/// Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4).
// local
fn xa_ecc_mv12_8(acc: Val) -> Val {
    xa_asm(acc, mov_rr(8, 12), mov_rr(9, 13), mov_rr(10, 14), mov_rr(11, 15))
}

/// Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3).
// local
fn xa_ecc_emit_op(acc: Val, f: Val, po: Val, qo: Val, ins: Val) -> Val {
    let k = head(ins);
    let d = nth(1, ins);
    let a = nth(2, ins);
    if al_eq(k, sym("mul")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo);
        xa_ecc_red(xa_ecc_prod(a0, 3), f)
    } else if al_eq(k, sym("sqr")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo);
        xa_ecc_red(xa_ecc_sqr(a0), f)
    } else if al_eq(k, sym("copy")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo);
        xa_ecc_store4(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24), 8)
    } else if al_eq(k, sym("dbl")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo);
        let a1 = xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(xa_aead_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24);
        xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), 8)
    } else if al_eq(k, sym("mul-dbl")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo);
        let a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3)));
        xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), 8)
    } else if al_eq(k, sym("sqr-dbl3")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo);
        let a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_sqr(a0)));
        xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1))), 8)
    } else if al_eq(k, sym("mul-dbl48")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo);
        let a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3)));
        let a2 = xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1)), 8);
        xa_ecc_store4(xa_ecc_addr(xa_ecc_p256_dbl_reg(a2), 7, nth(4, ins), po, qo), 8)
    } else if al_eq(k, sym("mul-mul3")) {
        let a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 3, nth(3, ins), po, qo);
        let a1 = xa_ecc_p256_dbl_reg(xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, 3))));
        let a2 = xa_ecc_p256_csub(xa_asm(a1, xor_rr(0, 0), add_rr(8, 12), adc_rr(9, 13), adc_rr(10, 14), adc_rr(11, 15)));
        xa_ecc_store4(a2, 8)
    } else {
        let a0 = xa_ecc_addr(xa_ecc_addr(xa_ecc_addr(acc, 7, d, po, qo), 6, a, po, qo), 2, nth(3, ins), po, qo);
        xa_ecc_addsub_body(a0, f, al_eq(k, sym("sub")))
    }
}

/// Emit a sequence of fused field operations in field `f`.
// local
fn xa_ecc_run_seq(acc: Val, f: Val, po: Val, qo: Val, ops: Val) -> Val {
    if ops.is_none() {
        acc
    } else {
        xa_ecc_run_seq(xa_ecc_emit_op(acc, f, po, qo, head(ops)), f, po, qo, tail(ops))
    }
}

/// Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`.
// local
fn xa_ecc_cswap4(acc: Val, oa: Val, ob: Val, k: Val) -> Val {
    if (k == 32) {
        acc
    } else {
        xa_ecc_cswap4(xa_aead_stq(xa_aead_stq(xa_asm(
            xa_aead_ldq(xa_aead_ldq(acc, 8, 4, (oa + k)), 9, 4, (ob + k)),
            mov_rr(10, 8),
            xor_rr(10, 9),
            and_rr(10, 0),
            xor_rr(8, 10),
            xor_rr(9, 10)
        ), 4, (oa + k), 8), 4, (ob + k), 9), oa, ob, (k + 8))
    }
}

/// Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1.
// local
fn xa_ecc_cswap_stk(acc: Val, oa: Val, ob: Val, bit_off: Val) -> Val {
    xa_ecc_cswap4(xa_asm(acc, mov_rm(0, 4, bit_off), and_ri(0, 1), neg_r(0)), oa, ob, 0)
}

/// Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
/// bytes, zero scratch GPRs and return 1.
// local
fn xa_ecc_fused_exit(acc: Val, fsz: Val, ny: Val) -> Val {
    xa_ecc_exit(xa_asm(xa_aead_wipe16(xa_asm(acc, pxor_xx(1, 1)), 0, (ny * 2)), add_ri(4, fsz)))
}

/// Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z).
// local
fn xa_rt_p256_dbl_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let ops = vec![
        vec![sym("sqr"), 0, cons(sym("p"), 64)],
        vec![sym("sqr"), 32, cons(sym("p"), 32)],
        vec![sym("mul-dbl48"), 128, cons(sym("p"), 0), 32, 160],
        vec![sym("sub"), 96, cons(sym("p"), 0), 0],
        vec![sym("add"), 64, cons(sym("p"), 0), 0],
        vec![sym("mul-mul3"), 96, 96, 64],
        vec![sym("sqr"), 192, 96],
        vec![sym("sub"), cons(sym("p"), 0), 192, 160],
        vec![sym("mul-dbl"), cons(sym("p"), 64), cons(sym("p"), 32), cons(sym("p"), 64)],
        vec![sym("sub"), 160, 128, cons(sym("p"), 0)],
        vec![sym("mul"), 160, 96, 160],
        vec![sym("sqr-dbl3"), 192, 32],
        vec![sym("sub"), cons(sym("p"), 32), 160, 192]
    ];
    let a1 = xa_ecc_run_seq(a0, 1, 224, 224, ops);
    xa_ecc_fused_exit(xa_asm(a1, mov_rm(0, 4, 232), sub_ri(0, 1), mov_mr(4, 232, 0), jcc("ne", ".Lpdbl_lp")), 256, 8)
}

/// Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
/// storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
// local
fn xa_rt_p256_madd_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_ecc_addp_mask(xa_asm(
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
    ));
    let a2 = xa_ecc_store4(xa_asm(
        xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_ecc_cmovc(xa_asm(a1, shr_ri(5, 1)), 12, 8), 13, 9), 14, 10), 15, 11),
        lea_rm(7, 4, 224)
    ), 12);
    let a3 = xa_asm(
        xa_ecc_run_seq(a2, 1, 256, 264, vec![
            vec![sym("sqr"), 0, cons(sym("p"), 64)],
            vec![sym("mul"), 32, cons(sym("q"), 0), 0],
            vec![sym("mul"), 64, cons(sym("p"), 64), 0],
            vec![sym("sub"), 0, 32, cons(sym("p"), 0)],
            vec![sym("mul"), 64, 224, 64],
            vec![sym("sqr"), 128, 0],
            vec![sym("sub"), 32, 64, cons(sym("p"), 32)]
        ]),
        or_rr(8, 9),
        or_rr(10, 11),
        or_rr(8, 10),
        mov_mr(4, 288, 8)
    );
    let a4 = xa_asm(
        xa_ecc_run_seq(a3, 1, 256, 264, vec![
            vec![sym("mul"), 96, 0, 128],
            vec![sym("sqr"), 160, 32],
            vec![sym("mul"), 64, cons(sym("p"), 0), 128],
            vec![sym("sub"), 160, 160, 96],
            vec![sym("dbl"), 192, 64],
            vec![sym("mul"), 128, cons(sym("p"), 32), 96],
            vec![sym("sub"), cons(sym("p"), 0), 160, 192],
            vec![sym("sub"), 160, 64, cons(sym("p"), 0)],
            vec![sym("mul"), cons(sym("p"), 64), cons(sym("p"), 64), 0]
        ]),
        or_rr(12, 13),
        or_rr(14, 15),
        or_rr(12, 14),
        mov_mr(4, 280, 12)
    );
    let a5 = xa_asm(
        xa_ecc_run_seq(a4, 1, 256, 264, vec![vec![sym("mul"), 160, 32, 160], vec![sym("sub"), cons(sym("p"), 32), 160, 128]]),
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
    );
    xa_ecc_fused_exit(a5, 320, 10)
}

/// Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
/// computing T = E * H after the final iteration when public `want_t != 0`.
// local
fn xa_rt_ed_dbl_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let ops = vec![
        vec![sym("sqr"), 0, cons(sym("p"), 0)],
        vec![sym("sqr"), 32, cons(sym("p"), 32)],
        vec![sym("sqr"), 64, cons(sym("p"), 64)],
        vec![sym("add"), 64, 64, 64],
        vec![sym("add"), 192, 0, 32],
        vec![sym("add"), 96, cons(sym("p"), 0), cons(sym("p"), 32)],
        vec![sym("sqr"), 96, 96],
        vec![sym("sub"), 96, 192, 96],
        vec![sym("sub"), 160, 0, 32],
        vec![sym("add"), 128, 64, 160],
        vec![sym("mul"), cons(sym("p"), 0), 96, 128],
        vec![sym("mul"), cons(sym("p"), 32), 160, 192],
        vec![sym("mul"), cons(sym("p"), 64), 128, 160]
    ];
    let a1 = xa_asm(
        xa_ecc_run_seq(a0, 0, 224, 224, ops),
        mov_rm(0, 4, 232),
        sub_ri(0, 1),
        mov_mr(4, 232, 0),
        jcc("ne", ".Ledbl_lp"),
        mov_rm(0, 4, 240),
        cmp_ri(0, 0),
        jcc("e", ".Ledbl_dn")
    );
    let a2 = xa_ecc_run_seq(a1, 0, 224, 224, vec![vec![sym("mul"), cons(sym("p"), 96), 96, 192]]);
    xa_ecc_fused_exit(xa_asm(a2, label(".Ledbl_dn")), 256, 8)
}

/// Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
/// (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
// local
fn xa_rt_ed_add_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_ecc_cswap_stk(xa_ecc_run_seq(a0, 0, 320, 328, vec![vec![sym("copy"), 256, cons(sym("q"), 0)], vec![sym("copy"), 288, cons(sym("q"), 32)]]), 256, 288, 336);
    let a2 = xa_asm(
        xa_ecc_run_seq(a1, 0, 320, 328, vec![
            vec![sym("sub"), 0, cons(sym("p"), 32), cons(sym("p"), 0)],
            vec![sym("add"), 32, cons(sym("p"), 32), cons(sym("p"), 0)],
            vec![sym("mul"), 0, 0, 288],
            vec![sym("mul"), 32, 32, 256]
        ]),
        mov_rm(0, 4, 344),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("ne", ".Leda_c")
    );
    let a3 = xa_asm(
        xa_ecc_run_seq(a2, 0, 320, 328, vec![
            vec![sym("mul"), 64, cons(sym("p"), 96), cons(sym("q"), 64)],
            vec![sym("add"), 96, cons(sym("p"), 64), cons(sym("p"), 64)]
        ]),
        jmp(".Leda_t"),
        label(".Leda_c")
    );
    let a4 = xa_ecc_run_seq(a3, 0, 320, 328, vec![
        vec![sym("mul"), 64, cons(sym("p"), 96), cons(sym("q"), 96)],
        vec![sym("mul"), 96, cons(sym("p"), 64), cons(sym("q"), 64)]
    ]);
    let a5 = xa_ecc_cswap_stk(xa_ecc_run_seq(xa_asm(a4, label(".Leda_t")), 0, 320, 328, vec![
        vec![sym("sub"), 128, 32, 0],
        vec![sym("add"), 224, 32, 0],
        vec![sym("sub"), 160, 96, 64],
        vec![sym("add"), 192, 96, 64]
    ]), 160, 192, 336);
    let a6 = xa_asm(
        xa_ecc_run_seq(a5, 0, 320, 328, vec![
            vec![sym("mul"), cons(sym("p"), 0), 128, 160],
            vec![sym("mul"), cons(sym("p"), 32), 192, 224],
            vec![sym("mul"), cons(sym("p"), 64), 160, 192]
        ]),
        mov_rm(0, 4, 344),
        and_ri(0, 1),
        cmp_ri(0, 0),
        jcc("e", ".Leda_d")
    );
    let a7 = xa_ecc_run_seq(a6, 0, 320, 328, vec![vec![sym("mul"), cons(sym("p"), 96), 128, 224]]);
    xa_ecc_fused_exit(xa_asm(a7, label(".Leda_d")), 352, 11)
}

/// One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`.
// local
fn xa_ecc_lkp_body(acc: Val, c: Val, lp: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(lp),
        mov_rr(10, 9),
        xor_rr(10, 8),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    );
    let a1 = xa_aead_vx(xa_ecc_vmovq(a0, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1);
    let a2 = xa_aead_vpor(xa_aead_vxm(a1, 1, 1, 1, 3, 219, 4, 6, 0, -1), 0, 0, 4);
    let a3 = xa_aead_vpor(xa_aead_vxm(a2, 1, 1, 1, 3, 219, 4, 6, 32, -1), 1, 1, 4);
    let a4 = if (c == 3) {
        xa_aead_vpor(xa_aead_vxm(a3, 1, 1, 1, 3, 219, 4, 6, 64, -1), 2, 2, 4)
    } else {
        a3
    };
    xa_asm(a4, add_ri(6, (c * 32)), add_ri(9, 1), cmp_rr(9, 1), jcc("b", lp))
}

/// Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1.
// local
fn xa_ecc_lkp_exit(acc: Val) -> Val {
    xa_asm(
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
}

/// Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
/// for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
// local
fn xa_rt_ecc_lookup_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_ecc_lookup_hw"),
        cmp_ri(2, 3),
        jcc("e", ".Llkp_c3"),
        cmp_ri(1, 8),
        jcc("ne", ".Llkp_c2"),
        mov_ri(10, 8),
        cmp_ri(8, 8),
        cmovcc("b", 10, 8)
    );
    let a1 = xa_aead_vx(xa_aead_vpsrld(xa_aead_vx(xa_aead_vx(xa_aead_vx(xa_ecc_vmovq(a0, 7, 10), 1, 1, 2, 0, 88, 7, 7, -1), 1, 1, 1, 8, 239, 8, 8, -1), 1, 1, 1, 8, 118, 9, 8, -1), 9, 9, 31), 1, 1, 1, 9, 254, 6, 9, -1);
    let a2 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_exit(xa_ecc_lkp_c2e8(a1, 0)), label(".Llkp_c2"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    );
    let a3 = xa_asm(
        xa_aead_vzeroall(xa_asm(xa_ecc_lkp_body(a2, 2, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Llkp_st")
    );
    let a4 = xa_asm(xa_ecc_lkp_body(a3, 3, ".Llkp_3"), label(".Llkp_st"));
    let a5 = xa_asm(xa_aead_yst(xa_aead_yst(a4, 7, 0, 0), 7, 32, 1), cmp_ri(2, 3), jcc("ne", ".Llkp_dn"));
    xa_ecc_lkp_exit(xa_asm(xa_aead_yst(a5, 7, 64, 2), label(".Llkp_dn")))
}

/// Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
/// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
fn xa_rt_ecc_probe_onto(acc: Val) -> Val {
    xa_rt_env_cpuid_probe_onto(acc, "rt_ecc_hw_probe", ".Lecp_", vec![1162431553, 1330536270, 1599555679, 1027818309], 524576, 1, 3, 0, 0)
}

/// True when the field VM is present in the shaken runtime routine set `rt-names`.
pub fn xa_rt_ecc_needed_p(rt_names: Val) -> Val {
    (!((xa_sb_has_p("rt_w1d_ecc_hw_flags", rt_names)).is_none()))
}

/// Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves.
pub fn xa_rt_ecc_x64_ir() -> Val {
    xa_append_fast(
        reverse(xa_rt_ecc_lookup_onto(xa_rt_ed_add_onto(xa_rt_ed_dbl_onto(xa_rt_p256_madd_onto(xa_rt_p256_dbl_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_addsub_onto(xa_rt_ecc_sq_onto(xa_rt_ecc_mul_onto(xa_rt_ecc_sq_onto(xa_rt_ecc_mul_onto(xa_rt_ecc_probe_onto(None), "rt_fe25519_mul_hw", 0), "rt_fe25519_sq_hw", 0), "rt_p256_mont_mul_hw", 1), "rt_p256_mont_sq_hw", 1), "rt_fe25519_add_hw", 0, None), "rt_fe25519_sub_hw", 0, true), "rt_p256_add_hw", 1, None), "rt_p256_sub_hw", 1, true))))))),
        xa_rt_p384_x64_ir()
    )
}

/// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`.
// local
fn xa_modexp_adx_m(acc: Val, pfx: Val, dst: Val, base: Val, disp: Val) -> Val {
    xa_aead_emit_bytes(acc, cons(
        pfx,
        cons(
            (72 + (if (dst >= 8) { 4 } else { 0 }) + (if (base >= 8) { 1 } else { 0 })),
            cons(15, cons(56, cons(246, xa_aead_memop(dst, base, disp))))
        )
    ))
}

/// Emit `sbb r64, [base + disp]`.
// local
fn xa_modexp_sbbq_m(acc: Val, dst: Val, base: Val, disp: Val) -> Val {
    xa_aead_gm(acc, vec![27], dst, base, disp, None)
}

/// Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`.
// local
fn xa_modexp_limb(acc: Val, k: Val, lo: Val, hi_dst: Val, hi_prev: Val) -> Val {
    let o = (k * 8);
    let a0 = xa_aead_mulx_m(acc, hi_dst, lo, 6, o);
    let a1 = xa_modexp_adx_m(a0, 102, lo, 7, o);
    let a2 = xa_ecc_adx(a1, 243, lo, hi_prev);
    xa_aead_stq(a2, 7, o, lo)
}

/// Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`).
// local
fn xa_modexp_limb4(acc: Val, k0: Val) -> Val {
    xa_modexp_limb(xa_modexp_limb(xa_modexp_limb(xa_modexp_limb(acc, k0, 0, 11, 10), (k0 + 1), 9, 10, 11), (k0 + 2), 0, 11, 10), (k0 + 3), 9, 10, 11)
}

/// Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`).
// local
fn xa_modexp_madd_loop(acc: Val, lp8: Val, lp4: Val, lp1c: Val, lp1: Val, lpd: Val) -> Val {
    let lp16 = concat(lp8, "x");
    let a0 = xa_asm(acc, cmp_ri(1, 16), jcc("b", concat(lp8, "c")), label(lp16), xor_rr(0, 0));
    let a1 = xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(xa_modexp_limb4(a0, 0), 4), 8), 12);
    let a2 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a1, 102, 10, 8), 243, 10, 8),
        add_ri(6, 128),
        add_ri(7, 128),
        sub_ri(1, 16),
        cmp_ri(1, 16),
        jcc("ae", lp16),
        label(concat(lp8, "c")),
        cmp_ri(1, 8),
        jcc("b", concat(lp4, "c")),
        label(lp8),
        xor_rr(0, 0)
    );
    let a3 = xa_modexp_limb4(xa_modexp_limb4(a2, 0), 4);
    let a4 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a3, 102, 10, 8), 243, 10, 8),
        add_ri(6, 64),
        add_ri(7, 64),
        sub_ri(1, 8),
        label(concat(lp4, "c")),
        cmp_ri(1, 4),
        jcc("b", lp1c),
        label(lp4),
        xor_rr(0, 0)
    );
    let a5 = xa_modexp_limb4(a4, 0);
    let a6 = xa_asm(
        xa_ecc_adx(xa_ecc_adx(a5, 102, 10, 8), 243, 10, 8),
        add_ri(6, 32),
        add_ri(7, 32),
        sub_ri(1, 4),
        label(lp1c),
        cmp_ri(1, 0),
        jcc("e", lpd),
        label(lp1),
        xor_rr(0, 0)
    );
    let a7 = xa_modexp_limb(a6, 0, 0, 11, 10);
    xa_asm(
        xa_ecc_adx(xa_ecc_adx(xa_asm(a7, mov_rr(10, 11)), 102, 10, 8), 243, 10, 8),
        add_ri(6, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", lp1),
        label(lpd)
    )
}

/// Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
/// `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
// local
fn xa_modexp_sos_reduce(acc: Val, pfx: Val) -> Val {
    let a0 = xa_asm(
        acc,
        xor_rr(8, 8),
        xor_rr(12, 12),
        mov_rr(5, 15),
        mov_mr(4, 8, 14),
        label(concat(pfx, "ro")),
        mov_rm(7, 4, 8)
    );
    let a1 = xa_aead_imulq_m(xa_aead_ldq(a0, 2, 7, 0), 2, 14, 1040);
    let a2 = xa_asm(a1, mov_rr(6, 13), mov_rr(1, 15), xor_rr(10, 10));
    let a3 = xa_modexp_madd_loop(a2, concat(pfx, "r8"), concat(pfx, "r4"), concat(pfx, "r1c"), concat(pfx, "r1"), concat(pfx, "rd"));
    let a4 = xa_aead_stq(xa_asm(
        xa_aead_ldq(a3, 0, 7, 0),
        add_rr(0, 10),
        mov_rr(9, 8),
        adc_rr(9, 8),
        add_rr(0, 12),
        adc_rr(9, 8)
    ), 7, 0, 0);
    let a5 = xa_asm(
        a4,
        mov_rr(12, 9),
        mov_rm(0, 4, 8),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        sub_ri(5, 1),
        jcc("ne", concat(pfx, "ro")),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(8, 13),
        mov_rr(1, 15),
        xor_rr(9, 9),
        label(concat(pfx, "sb"))
    );
    let a6 = xa_aead_stq(xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_ldq(a5, 0, 6, 0), add_rr(9, 9)), 0, 8, 0), sbb_rr(9, 9)), 7, 0, 0);
    let a7 = xa_asm(
        a6,
        add_ri(6, 8),
        add_ri(8, 8),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", concat(pfx, "sb")),
        mov_rr(0, 12),
        add_rr(9, 9)
    );
    let a8 = xa_asm(
        xa_ecc_grp1_i8(a7, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rm(7, 4, 0),
        mov_rr(6, 14),
        add_rr(6, 3),
        mov_rr(1, 15),
        label(concat(pfx, "sl"))
    );
    let a9 = xa_asm(xa_aead_ldq(xa_aead_ldq(a8, 0, 7, 0), 2, 6, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2));
    xa_asm(
        xa_aead_stq(a9, 7, 0, 0),
        add_ri(7, 8),
        add_ri(6, 8),
        sub_ri(1, 1),
        jcc("ne", concat(pfx, "sl"))
    )
}

/// Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub.
// local
fn xa_modexp_leaf_exit(acc: Val, fsz: Val) -> Val {
    xa_asm(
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
}

/// Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
/// 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
// local
fn xa_rt_mont_mul_hw_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_asm(
        xa_aead_stq(a0, 7, 0, 0),
        add_ri(7, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmm_z"),
        mov_rr(5, 15),
        xor_rr(8, 8),
        mov_mr(4, 16, 14),
        label(".Lmm_out"),
        mov_rm(0, 4, 8)
    );
    let a2 = xa_asm(
        xa_aead_ldq(a1, 2, 0, 0),
        add_ri(0, 8),
        mov_mr(4, 8, 0),
        mov_rr(6, 12),
        mov_rm(7, 4, 16),
        mov_rr(1, 15),
        xor_rr(10, 10)
    );
    let a3 = xa_modexp_madd_loop(a2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md");
    let a4 = xa_asm(
        xa_aead_stq(a3, 7, 0, 10),
        mov_rm(0, 4, 16),
        add_ri(0, 8),
        mov_mr(4, 16, 0),
        sub_ri(5, 1),
        jcc("ne", ".Lmm_out")
    );
    xa_modexp_leaf_exit(xa_modexp_sos_reduce(a4, ".Lmm_"), 24)
}

/// Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
/// Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
// local
fn xa_rt_mont_sqr_hw_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_asm(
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
    );
    let a2 = xa_asm(
        xa_aead_ldq(a1, 2, 6, 0),
        add_ri(6, 8),
        mov_mr(4, 24, 6),
        mov_rm(7, 4, 32),
        mov_rr(1, 5),
        xor_rr(10, 10)
    );
    let a3 = xa_modexp_madd_loop(a2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td");
    let a4 = xa_asm(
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
    );
    let a5 = xa_aead_ldq(xa_aead_ldq(xa_aead_mulx(xa_aead_ldq(a4, 2, 6, 0), 9, 0, 2), 8, 7, 0), 5, 7, 8);
    let a6 = xa_asm(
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
    );
    let a7 = xa_asm(
        xa_aead_stq(xa_aead_stq(a6, 7, 0, 8), 7, 8, 5),
        add_ri(6, 8),
        add_ri(7, 16),
        sub_ri(1, 1),
        jcc("ne", ".Lms_dg")
    );
    let a8 = xa_asm(
        xa_modexp_sos_reduce(a7, ".Lms_"),
        mov_rm(12, 4, 0),
        mov_rm(0, 4, 16),
        sub_ri(0, 1),
        mov_mr(4, 16, 0),
        jcc("ne", ".Lms_cnt")
    );
    xa_modexp_leaf_exit(a8, 40)
}

/// Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
/// Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
// local
fn xa_rt_mont_gather_hw_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_aead_vzeroall(xa_asm(acc, label("rt_mont_gather_hw"), push(3))),
        shl_ri(1, 3),
        mov_rr(8, 7),
        mov_rr(9, 1),
        xor_rr(0, 0),
        label(".Lmg_z")
    );
    let a1 = xa_asm(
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
    );
    let a2 = xa_asm(
        xa_aead_vx(xa_ecc_vmovq(a1, 3, 10), 1, 1, 2, 0, 89, 3, 3, -1),
        mov_rr(0, 7),
        mov_rr(9, 1),
        cmp_ri(9, 32),
        jcc("b", ".Lmg_1c"),
        label(".Lmg_4")
    );
    let a3 = xa_aead_yst(xa_aead_vpor(xa_aead_vxm(xa_aead_yld(a2, 0, 0, 0), 1, 1, 1, 3, 219, 1, 6, 0, -1), 0, 0, 1), 0, 0, 0);
    let a4 = xa_asm(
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
    );
    let a5 = xa_aead_stq(xa_asm(xa_aead_ldq(xa_aead_ldq(a4, 11, 6, 0), 3, 0, 0), and_rr(11, 10), or_rr(3, 11)), 0, 0, 3);
    let a6 = xa_asm(
        a5,
        add_ri(0, 8),
        add_ri(6, 8),
        sub_ri(9, 8),
        jcc("ne", ".Lmg_1"),
        label(".Lmg_nx"),
        add_ri(8, 1),
        cmp_ri(8, 16),
        jcc("b", ".Lmg_out")
    );
    xa_asm(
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
}

/// Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
/// Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
// local
fn xa_rt_mont_rmodn_hw_onto(acc: Val) -> Val {
    let a0 = xa_asm(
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
    );
    let a1 = xa_asm(xa_aead_stq(a0, 7, 0, 0), add_ri(7, 8), sub_ri(1, 1), jcc("ne", ".Lmr_z"), mov_ri(0, 1));
    let a2 = xa_asm(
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
    );
    let a3 = xa_asm(
        xa_aead_ldq(a2, 0, 7, 0),
        mov_rr(10, 0),
        shl_ri(10, 1),
        or_rr(10, 8),
        shr_ri(0, 63),
        mov_rr(8, 0)
    );
    let a4 = xa_aead_stq(xa_asm(xa_modexp_sbbq_m(xa_asm(xa_aead_stq(a3, 7, 0, 10), add_rr(9, 9)), 10, 6, 0), sbb_rr(9, 9)), 3, 0, 10);
    let a5 = xa_asm(
        a4,
        add_ri(7, 8),
        add_ri(6, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p1"),
        mov_rr(0, 8),
        add_rr(9, 9)
    );
    let a6 = xa_asm(
        xa_ecc_grp1_i8(a5, 3, 0, 0),
        sbb_rr(9, 9),
        mov_rr(7, 12),
        mov_rr(3, 14),
        mov_rr(1, 15),
        label(".Lmr_p2")
    );
    let a7 = xa_asm(xa_aead_ldq(xa_aead_ldq(a6, 0, 3, 0), 2, 7, 0), xor_rr(2, 0), and_rr(2, 9), xor_rr(0, 2));
    let a8 = xa_asm(
        xa_aead_stq(a7, 7, 0, 0),
        add_ri(7, 8),
        add_ri(3, 8),
        sub_ri(1, 1),
        jcc("ne", ".Lmr_p2"),
        sub_ri(5, 1),
        jcc("ne", ".Lmr_bit")
    );
    xa_asm(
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
}

/// Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
/// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
fn xa_rt_modexp_probe_onto(acc: Val) -> Val {
    xa_rt_env_cpuid_probe_onto(acc, "rt_modexp_hw_probe", ".Lmep_", vec![1162431553, 1330536270, 1599555679, 1027886925], 524576, 1, 3, 0, 0)
}

/// True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`.
pub fn xa_rt_modexp_needed_p(rt_names: Val) -> Val {
    (!((xa_sb_has_p("rt_w1d_modexp_hw_flags", rt_names)).is_none()))
}

/// Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf.
pub fn xa_rt_modexp_x64_ir() -> Val {
    reverse(xa_rt_mont_rmodn_hw_onto(xa_rt_mont_gather_hw_onto(xa_rt_mont_sqr_hw_onto(xa_rt_mont_mul_hw_onto(xa_rt_modexp_probe_onto(None))))))
}

