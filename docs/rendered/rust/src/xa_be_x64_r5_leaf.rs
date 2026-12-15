// [Alien pure view (rust) | 111 fns, 0 structs | 0 effectful]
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

/// Emit raw x86-64 machine-code bytes onto an xa-asm accumulator.
// local
fn xa_r5x_raw(acc: Val, bs: Val) -> Val {
    xa_asm(acc, ascii(xa_md_bytes_loop(bs, None)))
}

/// Emit legacy `66 [REX] 0F opc dst, src` (reg-reg).
pub fn xa_r5x_sse2(acc: Val, opc: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_r5x_raw(acc, (if (rex == 0) { vec![102, 15, opc, m] } else { vec![102, rex, 15, opc, m] }))
}

/// Emit legacy `66 [REX] 0F 38 opc dst, src` (SSSE3 reg-reg, e.g. pshufb=0, pabsw=29).
// local
fn xa_r5x_sse38(acc: Val, opc: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_r5x_raw(acc, (if (rex == 0) { vec![102, 15, 56, opc, m] } else { vec![102, rex, 15, 56, opc, m] }))
}

/// Emit legacy `66 [REX.B] 0F opc /ext dst, imm8` (e.g. psrlw=113/2, psraw=113/4, psrad=114/4).
// local
fn xa_r5x_sse_imm(acc: Val, opc: Val, ext: Val, dst: Val, imm: Val) -> Val {
    let rex = xa_md_rex(0, dst);
    let m = xa_md_modrm(ext, dst);
    xa_r5x_raw(acc, (if (rex == 0) { vec![102, 15, opc, m, imm] } else { vec![102, rex, 15, opc, m, imm] }))
}

/// Emit legacy `pfx [REX] 0F opc xmm/[base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
fn xa_r5x_xmm_mem(acc: Val, pfx: Val, opc: Val, xmm: Val, base: Val, disp: Val) -> Val {
    let rex = xa_md_rex(xmm, base);
    let m0 = ((al_mod(xmm, 8) * 8) + al_mod(base, 8));
    let d = al_mod((disp + 256), 256);
    let m = (if (disp == 0) { m0 } else { (64 + m0) });
    let tail_2 = (if (disp == 0) { vec![m] } else { vec![m, d] });
    xa_r5x_raw(acc, if (rex == 0) {
        cons(pfx, cons(15, cons(opc, tail_2)))
    } else {
        cons(pfx, cons(rex, cons(15, cons(opc, tail_2))))
    })
}

/// Emit legacy `movd xmm, [base + disp8]` (base != rsp/rbp/r12/r13; disp=0 uses mod=0).
// local
fn xa_r5x_movd_xm(acc: Val, xmm: Val, base: Val, disp: Val) -> Val {
    xa_r5x_xmm_mem(acc, 102, 110, xmm, base, disp)
}

/// Emit legacy `movd [base + disp8], xmm` (base != rsp/rbp/r12/r13).
// local
fn xa_r5x_movd_mx(acc: Val, base: Val, disp: Val, xmm: Val) -> Val {
    xa_r5x_xmm_mem(acc, 102, 126, xmm, base, disp)
}

/// Emit legacy `movq xmm, [base + disp8]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13).
// local
fn xa_r5x_movq_xm(acc: Val, xmm: Val, base: Val, disp: Val) -> Val {
    xa_r5x_xmm_mem(acc, 243, 126, xmm, base, disp)
}

/// Emit legacy `movq [base + disp8], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13).
pub fn xa_r5x_movq_mx(acc: Val, base: Val, disp: Val, xmm: Val) -> Val {
    xa_r5x_xmm_mem(acc, 102, 214, xmm, base, disp)
}

/// Emit exact 16-bit store `mov [base + disp8], r16` (r < 8, base != rsp/rbp/r12/r13).
// local
fn xa_r5x_st16(acc: Val, base: Val, disp: Val, r: Val) -> Val {
    let rex = xa_md_rex(r, base);
    let m0 = ((al_mod(r, 8) * 8) + al_mod(base, 8));
    let d = al_mod((disp + 256), 256);
    if (disp == 0) {
        xa_r5x_raw(acc, (if (rex == 0) { vec![102, 137, m0] } else { vec![102, rex, 137, m0] }))
    } else {
        xa_r5x_raw(acc, (if (rex == 0) { vec![102, 137, (64 + m0), d] } else { vec![102, rex, 137, (64 + m0), d] }))
    }
}

/// Emit exact 3-byte store of low 24 bits of eax into [base + 0..2] (base != rsp/rbp/r12/r13).
// local
fn xa_r5x_st3_eax(acc: Val, base: Val) -> Val {
    xa_asm(xa_r5x_st16(acc, base, 0, 0), shr_ri(0, 16), mov_mr8(base, 2, 0))
}

/// Emit 3-byte VEX memory instruction (`[base + disp]`, handles all 16 GPRs including rsp/rbp/r12/r13).
// local
fn xa_r5x_vmem(acc: Val, mmmmm: Val, l: Val, pp: Val, opc: Val, reg: Val, base: Val, disp: Val) -> Val {
    let r_inv = (if (reg >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + mmmmm);
    let b2 = (120 + (l * 4) + pp);
    let b3 = al_mod(base, 8);
    let sib = (b3 == 4);
    let d0 = ((disp == 0) && (!(b3 == 5)));
    let d8 = ((!al_truthy(&(d0))) && ((disp >= -128) && (disp <= 127)));
    let modb = (if al_truthy(&(d0)) { 0 } else { (if al_truthy(&(d8)) { 64 } else { 128 }) });
    let mrm = (modb + (al_mod(reg, 8) * 8) + b3);
    let u32 = (if (disp < 0) { (disp + 4294967296) } else { disp });
    let tail_2 = (if al_truthy(&(d0)) { None } else { (if al_truthy(&(d8)) { vec![al_mod((disp + 256), 256)] } else { vec![
        al_mod(u32, 256),
        al_mod(al_div(u32, 256), 256),
        al_mod(al_div(u32, 65536), 256),
        al_mod(al_div(u32, 16777216), 256)
    ] }) });
    let ms = (if al_truthy(&(sib)) { cons(mrm, cons(36, tail_2)) } else { cons(mrm, tail_2) });
    xa_r5x_raw(acc, cons(196, cons(b1, cons(b2, cons(opc, ms)))))
}

/// Emit 8-pixel IJG YCbCr->RGB24/RGBA32 AVX2 body (ymm0=Y, ymm1=Cb, ymm2=Cr, r9=bpp, rsi=dp; advances rsi).
// local
fn xa_r5x_ijg_ycc_body(acc: Val, lbl_a: Val, lbl_d: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 1, 1, 250, 1, 8, -1), 1, 0, 1, 2, 250, 2, 8, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 2, 0, 1, 2, 64, 3, 10, -1), 1, 0, 1, 3, 254, 3, 9, -1), 1, 0, 1, 3, 114, 4, 3, 16), 1, 0, 1, 3, 254, 3, 0, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 2, 0, 1, 1, 64, 4, 11, -1), 2, 0, 1, 2, 64, 5, 12, -1), 1, 0, 1, 4, 254, 4, 5, -1), 1, 0, 1, 4, 254, 4, 9, -1), 1, 0, 1, 4, 114, 4, 4, 16), 1, 0, 1, 4, 254, 4, 0, -1);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 2, 0, 1, 1, 64, 5, 13, -1), 1, 0, 1, 5, 254, 5, 9, -1), 1, 0, 1, 5, 114, 4, 5, 16), 1, 0, 1, 5, 254, 5, 0, -1);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 1, 6, 239, 6, 6, -1), 2, 0, 1, 3, 61, 3, 6, -1), 2, 0, 1, 3, 57, 3, 14, -1), 2, 0, 1, 4, 61, 4, 6, -1), 2, 0, 1, 4, 57, 4, 14, -1), 2, 0, 1, 5, 61, 5, 6, -1), 2, 0, 1, 5, 57, 5, 14, -1);
    let a5 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 1, 4, 114, 6, 4, 8), 1, 0, 1, 5, 114, 6, 5, 16), 1, 0, 1, 3, 235, 3, 4, -1), 1, 0, 1, 3, 235, 3, 5, -1),
        cmp_ri(9, 4),
        jcc("e", lbl_a)
    );
    let a6 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a5, 2, 0, 1, 3, 0, 3, 15, -1), 1, 0, 2, 127, 3, 6, 0), 3, 0, 1, 0, 57, 3, 4, 1), 1, 0, 2, 127, 4, 6, 12);
    let a7 = xa_asm(a6, add_ri(6, 24), jmp(lbl_d), label(lbl_a));
    let a8 = xa_r5x_vex(a7, 1, 0, 1, 3, 235, 3, 15, -1);
    xa_asm(a8, vmovdqu_my(6, 0, 3), add_ri(6, 32), label(lbl_d))
}

/// Emit 8-pair (16-pixel) fancy h2v2 (9:3:3:1) chroma upsample from [b0-1..b0+8] & [b1-1..b1+8] into 16x i16 in `ymm dst`.
/// Uses 4 loads + vpslldq/vpalignr to derive s_cur from s_prev/s_next (0 mid loads!), only xmm3..xmm7 scratch.
// local
fn xa_r5x_up420_16(acc: Val, dst: Val, b0: Val, b1: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(acc, 2, 0, 1, 48, 3, b0, -1), 2, 0, 1, 48, 6, b1, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 1, 0, 0, 3, 253, 7, 3, -1), 1, 0, 0, 7, 253, 7, 3, -1), 1, 0, 0, 7, 253, 3, 6, -1);
    let a4 = xa_r5x_vmem(xa_r5x_vmem(a1, 2, 0, 1, 48, 5, b0, 1), 2, 0, 1, 48, 6, b1, 1);
    let a5 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 0, 5, 253, 7, 5, -1), 1, 0, 0, 7, 253, 7, 5, -1), 1, 0, 0, 7, 253, 5, 6, -1), 1, 0, 0, 4, 115, 7, 3, 12), 3, 0, 0, 5, 15, 4, 4, 14);
    let a6 = xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 0, 4, 253, 6, 4, -1), 1, 0, 0, 6, 253, 6, 4, -1);
    let a7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a6, 1, 0, 0, 6, 253, 7, 3, -1), 1, 0, 2, 111, 4, 4, 0), 1, 0, 0, 7, 253, 7, 4, -1), 1, 0, 0, 7, 113, 2, 7, 4);
    let a8 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a7, 1, 0, 0, 6, 253, 6, 5, -1), 1, 0, 2, 111, 4, 4, 16), 1, 0, 0, 6, 253, 6, 4, -1), 1, 0, 0, 6, 113, 2, 6, 4);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a8, 1, 0, 0, 7, 97, 3, 6, -1), 1, 0, 0, 7, 105, 4, 6, -1), 3, 0, 1, 3, 56, dst, 4, 1)
}

/// Emit 16-pixel 16-bit AVX2 IJG YCbCr->RGB24 body (ymm0=Y u16[16], ymm1=Cb u16[16], ymm2=Cr u16[16], rsi=dp; advances rsi+=48).
/// Constants: ymm8=128 (i16), ymm9=16384 (i32), ymm10=13173 (i16), ymm11=25297 (i16), ymm12=(-11277,-23401) (i16 pairs),
/// ymm13=rg0, ymm14=b0, [rsp+64]=rg1(32B), [rsp+96]=b1(32B). Exact bit-for-bit IJG parity!
// local
fn xa_r5x_ijg_ycc16_rgb24(acc: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 1, 1, 249, 1, 8, -1), 1, 0, 1, 2, 249, 2, 8, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 2, 0, 1, 2, 11, 3, 10, -1), 1, 0, 1, 3, 253, 3, 2, -1), 1, 0, 1, 3, 253, 3, 0, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 2, 0, 1, 1, 11, 5, 11, -1), 1, 0, 1, 5, 253, 5, 1, -1), 1, 0, 1, 5, 253, 5, 0, -1);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 1, 1, 97, 6, 2, -1), 1, 0, 1, 1, 105, 7, 2, -1), 1, 0, 1, 6, 245, 6, 12, -1), 1, 0, 1, 7, 245, 7, 12, -1);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 1, 6, 254, 6, 9, -1), 1, 0, 1, 7, 254, 7, 9, -1), 1, 0, 1, 6, 114, 4, 6, 15), 1, 0, 1, 7, 114, 4, 7, 15), 1, 0, 1, 6, 107, 4, 7, -1), 1, 0, 1, 4, 253, 4, 0, -1);
    let a5 = xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 1, 3, 103, 3, 4, -1), 1, 0, 1, 5, 103, 5, 5, -1);
    let a6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 2, 0, 1, 3, 0, 6, 13, -1), 2, 0, 1, 5, 0, 7, 14, -1), 1, 0, 1, 6, 235, 6, 7, -1);
    let a7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a6, vmovdqu_ym(4, 4, 64), vmovdqu_ym(7, 4, 96)), 2, 0, 1, 3, 0, 3, 4, -1), 2, 0, 1, 5, 0, 5, 7, -1), 1, 0, 1, 3, 235, 3, 5, -1);
    let a8 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a7, 1, 0, 2, 127, 6, 6, 0), 1, 0, 1, 214, 3, 6, 16), 3, 0, 1, 0, 57, 6, 4, 1), 1, 0, 2, 127, 4, 6, 24), 3, 0, 1, 0, 57, 3, 7, 1), 1, 0, 1, 214, 7, 6, 40);
    xa_asm(a8, add_ri(6, 48))
}

/// Emit 4-pair fancy h2v2 (9:3:3:1) chroma upsample from [b0-1] and [b1-1] into 8x i32 in `ymm dst`.
// local
fn xa_r5x_up420_8(acc: Val, dst: Val, b0: Val, b1: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(acc, 2, 0, 1, 48, 3, b0, -1), 2, 0, 1, 48, 4, b1, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 1, 0, 0, 3, 253, 5, 3, -1), 1, 0, 0, 5, 253, 5, 3, -1), 1, 0, 0, 5, 253, 3, 4, -1), 1, 0, 0, 4, 115, 3, 3, 2), 1, 0, 0, 5, 115, 3, 3, 4), 1, 0, 0, 4, 253, 6, 4, -1), 1, 0, 0, 6, 253, 6, 4, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a1, 1, 0, 0, 6, 253, 7, 3, -1), 1, 0, 2, 111, 4, 4, 0), 1, 0, 0, 7, 253, 7, 4, -1), 1, 0, 0, 7, 113, 2, 7, 4);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a2, 1, 0, 0, 6, 253, 6, 5, -1), 1, 0, 2, 111, 4, 4, 16), 1, 0, 0, 6, 253, 6, 4, -1), 1, 0, 0, 6, 113, 2, 6, 4);
    xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 0, 7, 97, 7, 6, -1), 2, 0, 1, 0, 51, dst, 7, -1)
}

/// Emit simultaneous 256-bit AVX2 fancy 4:2:0 upsample for BOTH U (r1,r10 -> ymm1) and V (r12,r13 -> ymm2) in 1 pass!
// local
fn xa_r5x_up420_uv16(acc: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(acc, 2, 0, 1, 48, 3, 1, -1), 2, 0, 1, 48, 6, 12, -1), 3, 0, 1, 3, 56, 3, 6, 1);
    let a1 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a0, 2, 0, 1, 48, 4, 10, -1), 2, 0, 1, 48, 6, 13, -1), 3, 0, 1, 4, 56, 4, 6, 1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 1, 3, 253, 7, 3, -1), 1, 0, 1, 7, 253, 7, 3, -1), 1, 0, 1, 7, 253, 3, 4, -1);
    let a3 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a2, 2, 0, 1, 48, 5, 1, 1), 2, 0, 1, 48, 6, 12, 1), 3, 0, 1, 5, 56, 5, 6, 1);
    let a4 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a3, 2, 0, 1, 48, 4, 10, 1), 2, 0, 1, 48, 6, 13, 1), 3, 0, 1, 4, 56, 4, 6, 1);
    let a5 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 1, 5, 253, 7, 5, -1), 1, 0, 1, 7, 253, 7, 5, -1), 1, 0, 1, 7, 253, 5, 4, -1), 1, 0, 1, 4, 115, 7, 3, 12), 3, 0, 1, 5, 15, 4, 4, 14);
    let a6 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 4, 253, 6, 4, -1), 1, 0, 1, 6, 253, 6, 4, -1),
        vmovdqu_ym(4, 4, 0)
    );
    let a7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a6, 1, 0, 1, 6, 253, 7, 3, -1), 1, 0, 1, 7, 253, 7, 4, -1), 1, 0, 1, 7, 113, 2, 7, 4);
    let a8 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a7, 1, 0, 1, 6, 253, 6, 5, -1), 1, 0, 1, 6, 253, 6, 4, -1), 1, 0, 1, 6, 113, 2, 6, 4);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a8, 1, 0, 1, 7, 97, 3, 6, -1), 1, 0, 1, 7, 105, 4, 6, -1), 3, 0, 1, 3, 70, 1, 4, 32), 3, 0, 1, 3, 70, 2, 4, 49)
}

/// Emit flt 10 bpp=5 (Fused 1-pass 16-pixel 16-bit AVX2 vpmulhuw VP8 Fancy 4:2:0 Upsampling + exact libwebp VP8YuvToRgb_C -> RGBA8!).
// local
fn xa_r5x_vp8_fancy_onto(acc: Val) -> Val {
    let vf0 = xa_asm(
        acc,
        label("Lr5c_vp8_fancy"),
        push(3),
        push(12),
        push(13),
        push(14),
        sub_ri(4, 136),
        mov_mr(4, 96, 11),
        mov_rr(3, 8),
        add_ri(3, 1),
        shr_ri(3, 1),
        mov_rr(11, 3),
        sub_ri(11, 2),
        cmp_ri(11, 8),
        jcc("l", "Lr5c_vf_z"),
        and_ri(11, -8),
        shl_ri(11, 1),
        mov_rr(0, 8),
        sub_ri(0, 2),
        cmp_ri(0, 16),
        jcc("l", "Lr5c_vf_z"),
        and_ri(0, -16),
        cmp_rr(0, 11),
        cmovcc("l", 11, 0),
        mov_rr(14, 11)
    );
    let vf1 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_asm(
        xa_r5x_vsplat32(xa_r5x_st32s(xa_r5x_st32s(vf0, 0, 0, vec![524296, 524296, 524296, 524296]), 0, 16, vec![524296, 524296, 524296, 524296]), 7, 0, xa_r5x_p16(17685, 17685)),
        vmovdqu_my(4, 64, 7)
    ), 8, 0, xa_r5x_p16(19077, 19077)), 9, 0, xa_r5x_p16(26149, 26149)), 10, 0, xa_r5x_p16(-14234, -14234)), 11, 0, xa_r5x_p16(6419, 6419)), 12, 0, xa_r5x_p16(13320, 13320)), 13, 0, xa_r5x_p16(8708, 8708)), 14, 0, xa_r5x_p16(255, 255)), 15, 0, xa_r5x_p16(33050, 33050));
    let vf2 = xa_asm(
        vf1,
        add_ri(2, 2),
        add_ri(6, 8),
        xor_rr(7, 7),
        cmp_ri(9, 14),
        jcc("ne", "Lr5c_vf_npl"),
        mov_rm(10, 1, 8),
        mov_rm(12, 1, 16),
        mov_rm(13, 1, 24),
        mov_rm(1, 1, 0),
        add_ri(1, 1),
        add_ri(10, 1),
        add_ri(12, 1),
        add_ri(13, 1),
        jmp("Lr5c_vf_lp"),
        label("Lr5c_vf_npl"),
        add_ri(1, 1),
        cmp_ri(9, 15),
        jcc("e", "Lr5c_vf_dir"),
        mov_rr(10, 1),
        add_rr(10, 3),
        mov_rr(12, 10),
        add_rr(12, 3),
        mov_rr(13, 12),
        add_rr(13, 3),
        jmp("Lr5c_vf_lp"),
        label("Lr5c_vf_dir"),
        mov_rm(0, 4, 96),
        mov_rr(7, 0),
        shr_ri(7, 4),
        and_ri(7, 3),
        shr_ri(0, 8),
        mov_rr(10, 1),
        cmp_ri(7, 1),
        jcc("ne", "Lr5c_vf_dm"),
        add_rr(10, 0),
        jmp("Lr5c_vf_dv"),
        label("Lr5c_vf_dm"),
        cmp_ri(7, 2),
        jcc("ne", "Lr5c_vf_dv"),
        sub_rr(10, 0),
        label("Lr5c_vf_dv"),
        mov_rr(3, 0),
        shl_ri(3, 3),
        shl_ri(0, 1),
        add_rr(3, 0),
        mov_rr(12, 1),
        add_rr(12, 3),
        mov_rr(13, 10),
        add_rr(13, 3),
        cmp_ri(7, 3),
        jcc("e", "Lr5c_vf_nr"),
        label("Lr5c_vf_lp")
    );
    let vf2b = xa_asm(xa_r5x_up420_uv16(vf2), jmp("Lr5c_vf_cv"), label("Lr5c_vf_nr"));
    let vf2n = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(vf2b, 2, 0, 1, 48, 3, 1, 0), 1, 0, 0, 3, 105, 4, 3, -1), 1, 0, 0, 3, 97, 3, 3, -1), 3, 0, 1, 3, 56, 1, 4, 1), 2, 0, 1, 48, 3, 12, 0), 1, 0, 0, 3, 105, 4, 3, -1), 1, 0, 0, 3, 97, 3, 3, -1), 3, 0, 1, 3, 56, 2, 4, 1);
    let vf3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_asm(vf2n, label("Lr5c_vf_cv")), 2, 1, 1, 48, 0, 2, 0), 1, 0, 1, 0, 113, 6, 0, 8), 1, 0, 1, 1, 113, 6, 1, 8), 1, 0, 1, 2, 113, 6, 2, 8);
    let vf4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(vf3, 1, 0, 1, 0, 228, 0, 8, -1), 1, 0, 1, 2, 228, 3, 9, -1), 1, 0, 1, 0, 253, 4, 10, -1), 1, 0, 1, 3, 253, 3, 4, -1), 1, 0, 1, 3, 113, 4, 3, 6);
    let vf5 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(vf4, 1, 0, 1, 1, 228, 4, 11, -1), 1, 0, 1, 2, 228, 5, 12, -1), 1, 0, 1, 0, 253, 6, 13, -1), 1, 0, 1, 6, 249, 6, 4, -1), 1, 0, 1, 6, 249, 4, 5, -1), 1, 0, 1, 4, 113, 4, 4, 6);
    let vf6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(vf5, vmovdqu_ym(7, 4, 64)), 1, 0, 1, 1, 228, 5, 15, -1), 1, 0, 1, 5, 249, 5, 7, -1), 1, 0, 1, 0, 237, 5, 5, -1), 1, 0, 1, 5, 113, 4, 5, 6);
    let vf7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(vf6, 1, 0, 1, 3, 103, 3, 5, -1), 1, 0, 1, 4, 103, 4, 14, -1), 1, 0, 1, 3, 96, 6, 4, -1), 1, 0, 1, 3, 104, 7, 4, -1), 1, 0, 1, 6, 97, 1, 7, -1), 1, 0, 1, 6, 105, 2, 7, -1), 3, 0, 1, 1, 70, 3, 2, 32), 3, 0, 1, 1, 70, 4, 2, 49);
    xa_asm(
        vf7,
        vmovdqu_my(6, 0, 3),
        vmovdqu_my(6, 32, 4),
        add_ri(2, 16),
        add_ri(1, 8),
        add_ri(10, 8),
        add_ri(12, 8),
        add_ri(13, 8),
        add_ri(6, 64),
        sub_ri(11, 16),
        jcc("e", "Lr5c_vf_ok"),
        cmp_ri(7, 3),
        jcc("ne", "Lr5c_vf_lp"),
        jmp("Lr5c_vf_nr"),
        label("Lr5c_vf_ok"),
        test_ri(8, 1),
        jcc("ne", "Lr5c_vf_ret"),
        cmp_ri(8, 20),
        jcc("b", "Lr5c_vf_ret"),
        mov_rr(0, 8),
        sub_ri(0, 4),
        cmp_rr(14, 0),
        jcc("ae", "Lr5c_vf_ret"),
        mov_rr(3, 14),
        add_ri(3, 20),
        sub_rr(3, 8),
        cmp_ri(3, 0),
        jcc("le", "Lr5c_vf_ret"),
        sub_rr(2, 3),
        mov_rr(11, 3),
        shl_ri(11, 2),
        sub_rr(6, 11),
        shr_ri(3, 1),
        sub_rr(1, 3),
        sub_rr(10, 3),
        sub_rr(12, 3),
        sub_rr(13, 3),
        mov_rr(14, 0),
        mov_ri(11, 16),
        cmp_ri(7, 3),
        jcc("ne", "Lr5c_vf_lp"),
        jmp("Lr5c_vf_nr"),
        label("Lr5c_vf_ret"),
        mov_rr(0, 14),
        jmp("Lr5c_vf_dn"),
        label("Lr5c_vf_z"),
        xor_rr(0, 0),
        label("Lr5c_vf_dn"),
        vzeroupper(),
        add_ri(4, 136),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        jmp(29)
    )
}

// local
fn xa_r5x_color_ycc_onto(acc: Val) -> Val {
    let v0 = xa_asm(
        acc,
        label("Lr5c_vp8_yuv"),
        cmp_ri(8, 8),
        jcc("b", 28),
        sub_ri(4, 72),
        mov_rr(11, 8),
        and_ri(11, -8),
        mov_mr(4, 64, 11),
        mov_rr(10, 1),
        add_rr(10, 8)
    );
    let v1 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(v0, 8, 0, 19077), 9, 0, 26149), 10, 0, -14234), 11, 0, 6419), 12, 0, 13320), 13, 0, 8708), 14, 0, 33050), 15, 0, -17685);
    let v2 = xa_asm(
        xa_r5x_vsplat32(xa_asm(xa_r5x_vsplat32(v1, 7, 0, 255), vmovdqu_my(4, 0, 7)), 7, 0, -16777216),
        vmovdqu_my(4, 32, 7),
        label("Lr5c_vp8_lp")
    );
    let v3 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(v2, 2, 1, 1, 49, 0, 2, 0), 2, 1, 1, 49, 1, 1, 0), 2, 1, 1, 49, 2, 10, 0);
    let v4 = xa_r5x_vex(xa_r5x_vex(v3, 2, 0, 1, 0, 64, 0, 8, -1), 1, 0, 1, 0, 114, 2, 0, 8);
    let v5 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v4, 2, 0, 1, 2, 64, 3, 9, -1), 1, 0, 1, 3, 114, 2, 3, 8), 1, 0, 1, 3, 254, 3, 0, -1), 1, 0, 1, 3, 254, 3, 10, -1), 1, 0, 1, 3, 114, 4, 3, 6);
    let v6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v5, 2, 0, 1, 1, 64, 4, 11, -1), 1, 0, 1, 4, 114, 2, 4, 8), 2, 0, 1, 2, 64, 5, 12, -1), 1, 0, 1, 5, 114, 2, 5, 8), 1, 0, 1, 0, 250, 4, 4, -1), 1, 0, 1, 4, 250, 4, 5, -1), 1, 0, 1, 4, 254, 4, 13, -1), 1, 0, 1, 4, 114, 4, 4, 6);
    let v7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v6, 2, 0, 1, 1, 64, 5, 14, -1), 1, 0, 1, 5, 114, 2, 5, 8), 1, 0, 1, 5, 254, 5, 0, -1), 1, 0, 1, 5, 254, 5, 15, -1), 1, 0, 1, 5, 114, 4, 5, 6);
    let v8 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(xa_r5x_vex(v7, 1, 0, 1, 6, 239, 6, 6, -1), vmovdqu_ym(7, 4, 0)), 2, 0, 1, 3, 61, 3, 6, -1), 2, 0, 1, 3, 57, 3, 7, -1), 2, 0, 1, 4, 61, 4, 6, -1), 2, 0, 1, 4, 57, 4, 7, -1), 2, 0, 1, 5, 61, 5, 6, -1), 2, 0, 1, 5, 57, 5, 7, -1);
    let v9 = xa_r5x_vex(xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v8, 1, 0, 1, 4, 114, 6, 4, 8), 1, 0, 1, 5, 114, 6, 5, 16), 1, 0, 1, 3, 235, 3, 4, -1), 1, 0, 1, 3, 235, 3, 5, -1),
        vmovdqu_ym(7, 4, 32)
    ), 1, 0, 1, 3, 235, 3, 7, -1);
    let v10 = xa_asm(
        v9,
        vmovdqu_my(6, 0, 3),
        add_ri(2, 8),
        add_ri(1, 8),
        add_ri(10, 8),
        add_ri(6, 32),
        sub_ri(11, 8),
        jcc("ne", "Lr5c_vp8_lp"),
        mov_rm(0, 4, 64),
        add_ri(4, 72),
        vzeroupper(),
        jmp(29)
    );
    let vf7 = xa_r5x_vp8_fancy_onto(v10);
    let c0 = xa_asm(
        vf7,
        label("Lr5c_ycc"),
        mov_rr(0, 11),
        and_ri(0, 15),
        cmp_ri(0, 2),
        jcc("ne", 28),
        cmp_ri(7, 9),
        jcc("ne", "Lr5c_ycc_chk"),
        cmp_ri(9, 5),
        jcc("e", "Lr5c_vp8_yuv"),
        label("Lr5c_ycc_chk"),
        cmp_ri(9, 5),
        jcc("e", "Lr5c_vp8_fancy"),
        cmp_ri(9, 14),
        jcc("e", "Lr5c_vp8_fancy"),
        cmp_ri(9, 15),
        jcc("e", "Lr5c_vp8_fancy"),
        cmp_ri(9, 3),
        jcc("e", "Lr5c_ycc_ok"),
        cmp_ri(9, 4),
        jcc("e", "Lr5c_ycc_ok"),
        cmp_ri(9, 11),
        jcc("e", "Lr5c_ycc_ok"),
        cmp_ri(9, 12),
        jcc("ne", 28),
        label("Lr5c_ycc_ok"),
        push(3),
        push(12),
        push(13),
        push(14),
        sub_ri(4, 136),
        mov_rr(0, 11),
        shl_ri(0, 8),
        mov_mr(4, 128, 0)
    );
    let c0b = xa_asm(
        c0,
        cmp_ri(7, 10),
        jcc("ne", "Lr5c_8px_init"),
        cmp_ri(9, 3),
        jcc("e", "Lr5c_16_ok"),
        cmp_ri(9, 11),
        jcc("e", "Lr5c_16_ok"),
        cmp_ri(9, 12),
        jcc("ne", "Lr5c_8px_init"),
        label("Lr5c_16_ok"),
        mov_rr(3, 8),
        add_ri(3, 1),
        shr_ri(3, 1),
        mov_rr(11, 3),
        sub_ri(11, 2),
        cmp_ri(11, 8),
        jcc("l", "Lr5c_8px_init"),
        and_ri(11, -8),
        shl_ri(11, 1),
        mov_rr(0, 8),
        sub_ri(0, 4),
        cmp_ri(0, 16),
        jcc("l", "Lr5c_8px_init"),
        and_ri(0, -16),
        cmp_rr(0, 11),
        cmovcc("l", 11, 0),
        mov_rr(14, 11)
    );
    let c0c = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_st32s(xa_r5x_st32s(c0b, 0, 0, vec![524296, 524296, 524296, 524296]), 0, 16, vec![458759, 458759, 458759, 458759]), 8, 0, xa_r5x_p16(128, 128)), 9, 0, 16384), 10, 0, xa_r5x_p16(13173, 13173)), 11, 0, xa_r5x_p16(25297, 25297)), 12, 0, xa_r5x_p16(-11277, -23401));
    let c0d = xa_r5x_vex(xa_r5x_vmem(xa_r5x_st32s(c0c, 0, 32, vec![25167872, 167936009, -2146761856, 92277764]), 1, 0, 2, 111, 13, 4, 32), 3, 0, 1, 13, 56, 13, 13, 1);
    let c0e = xa_r5x_vex(xa_r5x_vmem(xa_r5x_st32s(c0d, 0, 32, vec![-2147450752, -2139094656, 58753026, -2147188608]), 1, 0, 2, 111, 14, 4, 32), 3, 0, 1, 14, 56, 14, 14, 1);
    let c0f = xa_asm(
        xa_r5x_vex(xa_r5x_vmem(xa_r5x_st32s(c0e, 0, 64, vec![235307021, -2146498688, -2139062144, -2139062144]), 1, 0, 2, 111, 0, 4, 64), 3, 0, 1, 0, 56, 0, 0, 1),
        vmovdqu_my(4, 64, 0)
    );
    let c0g = xa_asm(
        xa_r5x_vex(xa_r5x_vmem(xa_r5x_st32s(c0f, 0, 96, vec![-2139093632, 125861894, -2139062144, -2139062144]), 1, 0, 2, 111, 0, 4, 96), 3, 0, 1, 0, 56, 0, 0, 1),
        vmovdqu_my(4, 96, 0),
        add_ri(2, 2),
        add_ri(6, 6),
        cmp_ri(9, 12),
        jcc("ne", "Lr5c_16_npl"),
        mov_rm(10, 1, 8),
        mov_rm(12, 1, 16),
        mov_rm(13, 1, 24),
        mov_rm(1, 1, 0),
        add_ri(1, 1),
        add_ri(10, 1),
        add_ri(12, 1),
        add_ri(13, 1),
        jmp("Lr5c_420_16lp"),
        label("Lr5c_16_npl"),
        add_ri(1, 1),
        cmp_ri(9, 11),
        jcc("e", "Lr5c_16_dir"),
        mov_rr(10, 1),
        add_rr(10, 3),
        mov_rr(12, 10),
        add_rr(12, 3),
        mov_rr(13, 12),
        add_rr(13, 3),
        jmp("Lr5c_420_16lp"),
        label("Lr5c_16_dir"),
        mov_rm(0, 4, 128),
        mov_rr(3, 0),
        shr_ri(3, 16),
        mov_rr(12, 3),
        shl_ri(12, 3),
        add_rr(12, 1),
        shr_ri(0, 12),
        and_ri(0, 3),
        mov_rr(10, 1),
        mov_rr(13, 12),
        cmp_ri(0, 1),
        jcc("ne", "Lr5c_16_dm2"),
        add_rr(10, 3),
        add_rr(13, 3),
        jmp("Lr5c_420_16lp"),
        label("Lr5c_16_dm2"),
        cmp_ri(0, 2),
        jcc("ne", "Lr5c_16_dm3"),
        sub_rr(10, 3),
        sub_rr(13, 3),
        jmp("Lr5c_420_16lp"),
        label("Lr5c_16_dm3"),
        cmp_ri(0, 3),
        jcc("ne", "Lr5c_420_16lp")
    );
    let c0g2 = xa_asm(
        xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(c0g, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16), 1, 0, 2, 127, 1, 4, 0), 1, 0, 2, 127, 0, 4, 16),
        label("Lr5c_420_16lp")
    );
    let c0h = xa_asm(
        xa_r5x_ijg_ycc16_rgb24(xa_r5x_vmem(xa_r5x_up420_16(xa_r5x_up420_16(c0g2, 1, 1, 10), 2, 12, 13), 2, 1, 1, 48, 0, 2, 0)),
        add_ri(2, 16),
        add_ri(1, 8),
        add_ri(10, 8),
        add_ri(12, 8),
        add_ri(13, 8),
        sub_ri(11, 16),
        jcc("ne", "Lr5c_420_16lp"),
        mov_rr(0, 14),
        jmp("Lr5c_done"),
        label("Lr5c_8px_init"),
        cmp_ri(9, 11),
        jcc("e", "Lr5c_zero"),
        cmp_ri(9, 12),
        jcc("e", "Lr5c_zero")
    );
    let c1 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(c0h, 8, 0, 128), 9, 0, 32768), 10, 0, 91881), 11, 0, -22554), 12, 0, -46802), 13, 0, 116130), 14, 0, 255);
    let c2 = xa_asm(c1, cmp_ri(9, 4), jcc("e", "Lr5c_mka"));
    let c3 = xa_asm(
        xa_r5x_vex(xa_r5x_vmem(xa_r5x_st32s(c2, 0, 32, vec![67240192, 151520773, 235736074, 2155905152]), 1, 0, 2, 111, 15, 4, 32), 3, 0, 1, 15, 56, 15, 15, 1),
        jmp("Lr5c_mkd"),
        label("Lr5c_mka")
    );
    let c4 = xa_asm(
        xa_r5x_vsplat32(c3, 15, 0, -16777216),
        label("Lr5c_mkd"),
        cmp_ri(7, 10),
        jcc("e", "Lr5c_420_init"),
        mov_rr(11, 8),
        cmp_ri(9, 3),
        jcc("ne", "Lr5c_444_c"),
        sub_ri(11, 2),
        label("Lr5c_444_c"),
        cmp_ri(11, 8),
        jcc("l", "Lr5c_zero"),
        and_ri(11, -8),
        mov_rr(14, 11),
        mov_rr(10, 1),
        add_rr(10, 8),
        label("Lr5c_444_lp")
    );
    let c5 = xa_r5x_ijg_ycc_body(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(c4, 2, 1, 1, 49, 0, 2, 0), 2, 1, 1, 49, 1, 1, 0), 2, 1, 1, 49, 2, 10, 0), "Lr5c_444_a", "Lr5c_444_d");
    let c6 = xa_asm(
        c5,
        add_ri(2, 8),
        add_ri(1, 8),
        add_ri(10, 8),
        sub_ri(11, 8),
        jcc("ne", "Lr5c_444_lp"),
        mov_rr(0, 14),
        jmp("Lr5c_done"),
        label("Lr5c_420_init"),
        mov_rr(3, 8),
        add_ri(3, 1),
        shr_ri(3, 1),
        mov_rr(11, 3),
        sub_ri(11, 4),
        cmp_ri(11, 4),
        jcc("l", "Lr5c_zero"),
        and_ri(11, -4),
        shl_ri(11, 1),
        mov_rr(0, 8),
        sub_ri(0, 2),
        cmp_ri(9, 3),
        jcc("ne", "Lr5c_420_m"),
        sub_ri(0, 2),
        label("Lr5c_420_m"),
        cmp_ri(0, 8),
        jcc("l", "Lr5c_zero"),
        and_ri(0, -8),
        cmp_rr(0, 11),
        cmovcc("l", 11, 0),
        mov_rr(14, 11)
    );
    let c7 = xa_asm(
        xa_r5x_st32s(xa_r5x_st32s(c6, 0, 0, vec![524296, 524296, 524296, 524296]), 0, 16, vec![458759, 458759, 458759, 458759]),
        add_ri(2, 2),
        add_rr(6, 9),
        add_rr(6, 9),
        add_ri(1, 1),
        mov_rr(10, 1),
        add_rr(10, 3),
        mov_rr(12, 10),
        add_rr(12, 3),
        mov_rr(13, 12),
        add_rr(13, 3),
        label("Lr5c_420_lp")
    );
    let c8 = xa_r5x_ijg_ycc_body(xa_r5x_vmem(xa_r5x_up420_8(xa_r5x_up420_8(c7, 1, 1, 10), 2, 12, 13), 2, 1, 1, 49, 0, 2, 0), "Lr5c_420_a", "Lr5c_420_d");
    let c9 = xa_asm(
        c8,
        add_ri(2, 8),
        add_ri(1, 4),
        add_ri(10, 4),
        add_ri(12, 4),
        add_ri(13, 4),
        sub_ri(11, 8),
        jcc("ne", "Lr5c_420_lp"),
        mov_rr(0, 14),
        jmp("Lr5c_done"),
        label("Lr5c_zero"),
        xor_rr(0, 0),
        label("Lr5c_done"),
        vzeroupper(),
        add_ri(4, 136),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        jmp(29)
    );
    c9
}

/// Emit 8-pixel RGB24 -> (Y in [ydst], Cb in ymm6, Cr in ymm7) using 4x 16-bit AVX2 vpmaddwd (masks at [rsp+mbase..mbase+95]).
// local
fn xa_r5x_rgb8_to_ycc(acc: Val, src: Val, ydst: Val, mbase: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, src, 0), 1, 0, 2, 126, 1, src, 16);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a0, 1, 0, 2, 111, 2, 4, mbase), 2, 0, 0, 0, 0, 3, 2, -1), 1, 0, 2, 111, 2, 4, (mbase + 16)), 2, 0, 0, 1, 0, 4, 2, -1), 1, 0, 0, 3, 235, 3, 4, -1), 2, 0, 0, 0, 48, 3, 3, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a1, 1, 0, 2, 111, 2, 4, (mbase + 32)), 2, 0, 0, 0, 0, 4, 2, -1), 1, 0, 2, 111, 2, 4, (mbase + 48)), 2, 0, 0, 1, 0, 5, 2, -1), 1, 0, 0, 4, 235, 4, 5, -1), 2, 0, 0, 0, 48, 4, 4, -1);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a2, 1, 0, 2, 111, 2, 4, (mbase + 64)), 2, 0, 0, 0, 0, 5, 2, -1), 1, 0, 2, 111, 2, 4, (mbase + 80)), 2, 0, 0, 1, 0, 6, 2, -1), 1, 0, 0, 5, 235, 5, 6, -1), 2, 0, 0, 0, 48, 5, 5, -1);
    let ap = xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(a3, 14, 3, 4, 0), 6, 5, 4, 0), 2, 4, 5, 0);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ap, 1, 0, 1, 14, 245, 0, 8, -1), 1, 0, 1, 6, 245, 1, 9, -1), 1, 0, 1, 0, 254, 0, 1, -1), 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 0, 114, 2, 0, 16);
    let a5 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4, 2, 0, 1, 0, 43, 0, 0, -1), 3, 1, 1, 0, 0, 0, 0, 216), 1, 0, 0, 0, 103, 0, 0, -1), 1, 0, 1, 214, 0, ydst, 0);
    let a6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 14, 245, 6, 10, -1), 2, 0, 1, 0, 51, 1, 5, -1), 1, 0, 1, 1, 114, 6, 1, 15), 1, 0, 1, 6, 254, 6, 1, -1), 1, 0, 1, 6, 254, 6, 13, -1), 1, 0, 1, 6, 114, 2, 6, 16);
    let a7 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a6, 1, 0, 1, 2, 245, 7, 11, -1), 2, 0, 1, 0, 51, 1, 3, -1), 1, 0, 1, 1, 114, 6, 1, 15), 1, 0, 1, 7, 254, 7, 1, -1), 1, 0, 1, 7, 254, 7, 13, -1), 1, 0, 1, 7, 114, 2, 7, 16);
    a7
}

/// Emit fused AVX2 flt 11 (RGB24 pair -> Y0, Y1, h2v2 Cb, h2v2 Cr with IJG +1/+2 bias).
// local
fn xa_r5x_color_rgb420_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5c_rgb420"),
        mov_rr(0, 11),
        and_ri(0, 15),
        cmp_ri(0, 2),
        jcc("ne", 28),
        cmp_ri(9, 3),
        jcc("e", "Lr5c_rgb420_ok"),
        cmp_ri(9, 11),
        jcc("ne", 28),
        label("Lr5c_rgb420_ok"),
        cmp_ri(8, 8),
        jcc("b", 28),
        push(3),
        push(12),
        push(13),
        push(14),
        sub_ri(4, 216),
        mov_rr(14, 8),
        and_ri(14, -8),
        cmp_ri(9, 11),
        jcc("e", "Lr5c_rgb420_dir"),
        mov_rr(11, 14),
        mov_rr(10, 6),
        add_rr(10, 8),
        mov_rr(12, 10),
        add_rr(12, 8),
        mov_rr(0, 8),
        shr_ri(0, 1),
        mov_rr(13, 12),
        add_rr(13, 0),
        jmp("Lr5c_rgb420_c"),
        label("Lr5c_rgb420_dir"),
        mov_rr(3, 11),
        shr_ri(3, 8),
        mov_rr(0, 11),
        shr_ri(0, 4),
        and_ri(0, 7),
        mov_rr(10, 6),
        add_rr(10, 3),
        mov_ri(12, 16),
        sub_rr(12, 0),
        sub_rr(12, 0),
        imul_rr(12, 3),
        add_rr(12, 6),
        mov_rr(13, 3),
        shr_ri(13, 1),
        imul_rr(13, 0),
        add_rr(12, 13),
        mov_rr(13, 3),
        shl_ri(13, 2),
        add_rr(13, 12),
        mov_rr(11, 14),
        label("Lr5c_rgb420_c")
    );
    let a1 = xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(a0, 0, 0, vec![151388928, 2155876108, 2155905152, 2155905152]), 0, 16, vec![2155905152, 84050048, 2155905152, 2155905152]), 0, 32, vec![168231937, 2155905037, 2155905152, 2155905152]), 0, 48, vec![2155905152, 100860032, 2155905152, 2155905152]), 0, 64, vec![185074946, 2155905038, 2155905152, 2155905152]), 0, 80, vec![2155905152, 117703040, 2155905152, 2155905152]), 0, 96, vec![1, 2, 1, 2]);
    let a2 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(a1, 8, 0, xa_r5x_p16(19595, 5703)), 9, 0, xa_r5x_p16(7471, 32767)), 10, 0, xa_r5x_p16(-11059, -21709)), 11, 0, xa_r5x_p16(-27439, -5329)), 12, 0, 32768), 13, 0, 8421375);
    let a3 = xa_asm(a2, label("Lr5c_rgb420_lp"));
    let a4 = xa_asm(xa_r5x_rgb8_to_ycc(a3, 2, 6, 0), vmovdqu_my(4, 112, 6), vmovdqu_my(4, 144, 7));
    let a5 = xa_asm(xa_r5x_rgb8_to_ycc(a4, 1, 10, 0), vmovdqu_ym(0, 4, 112), vmovdqu_ym(1, 4, 144));
    let a6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 0, 254, 0, 6, -1), 1, 0, 1, 1, 254, 1, 7, -1), 2, 0, 1, 0, 2, 0, 0, -1), 2, 0, 1, 1, 2, 1, 1, -1), 3, 1, 1, 0, 0, 0, 0, 216), 3, 1, 1, 0, 0, 1, 1, 216);
    let a7 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(a6, 1, 0, 2, 111, 2, 4, 96), 1, 0, 0, 0, 254, 0, 2, -1), 1, 0, 0, 0, 114, 2, 0, 2), 2, 0, 0, 0, 43, 0, 0, -1), 1, 0, 0, 0, 103, 0, 0, -1), 1, 0, 1, 126, 0, 12, 0);
    let a8 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a7, 1, 0, 0, 1, 254, 1, 2, -1), 1, 0, 0, 1, 114, 2, 1, 2), 2, 0, 0, 1, 43, 1, 1, -1), 1, 0, 0, 1, 103, 1, 1, -1), 1, 0, 1, 126, 1, 13, 0);
    xa_asm(
        a8,
        add_ri(2, 24),
        add_ri(1, 24),
        add_ri(6, 8),
        add_ri(10, 8),
        add_ri(12, 4),
        add_ri(13, 4),
        sub_ri(11, 8),
        jcc("ne", "Lr5c_rgb420_lp"),
        mov_rr(0, 14),
        vzeroupper(),
        add_ri(4, 216),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        jmp(29)
    )
}

/// Emit 3-byte VEX reg-reg instruction (`pp=66`, `imm < 0` omits imm8).
// local
fn xa_r5x_vex(acc: Val, mmmmm: Val, w: Val, l: Val, vvvv: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    let r_inv = (if (reg >= 8) { 0 } else { 128 });
    let b_inv = (if (rm >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + mmmmm);
    let b2 = ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1);
    let m = xa_md_modrm(reg, rm);
    xa_r5x_raw(acc, (if (imm < 0) { vec![196, b1, b2, opc, m] } else { vec![196, b1, b2, opc, m, imm] }))
}

/// Store a list of 32-bit words to [rsp + off] using scratch GPR tmp and load into xmm.
// local
fn xa_r5x_st32s(acc: Val, tmp: Val, off: Val, ws: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_r5x_st32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))
    }
}

/// Materialize a 128-bit constant on [rsp + off] and load into xmm.
// local
fn xa_r5x_ld128(acc: Val, xmm: Val, tmp: Val, off: Val, ws: Val) -> Val {
    xa_asm(xa_r5x_st32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))
}

/// Emit 4x i32 splat of 32-bit immediate into xmm using scratch GPR tmp and [rsp + off].
// local
fn xa_r5x_splat32(acc: Val, xmm: Val, tmp: Val, imm: Val) -> Val {
    xa_asm(xa_r5x_sse2(xa_asm(acc, mov_ri(tmp, imm)), 110, xmm, tmp), pshufd_xxi(xmm, xmm, 0))
}

/// Emit fast 4-byte `movd [rsi], xmm` store + pointer advance by bpp (r9) when disjoint==1 or bpp==4.
// local
fn xa_r5x_png_store_d4(acc: Val, src: Val) -> Val {
    xa_asm(
        xa_r5x_movd_mx(acc, 6, 0, src),
        add_rr(6, 9),
        add_rr(2, 9),
        add_rr(1, 9),
        add_rr(10, 9),
        mov_rr(11, 10),
        add_ri(11, 4),
        cmp_rr(11, 8)
    )
}

/// Emit PNG Up filter (AVX2 32B/iter or SSE2 16B/iter) at label 1.
// local
fn xa_r5x_png_up_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(1),
        and_ri(11, 15),
        cmp_ri(11, 2),
        jcc("ne", 3),
        cmp_ri(8, 32),
        jcc("b", 3),
        mov_rr(10, 8),
        and_ri(10, -32),
        mov_rr(0, 10),
        label(2),
        vmovdqu_ym(0, 2, 0),
        vmovdqu_ym(1, 1, 0)
    );
    let a1 = xa_r5x_vex(a0, 1, 0, 1, 0, 252, 0, 1, -1);
    let a2 = xa_asm(
        a1,
        vmovdqu_my(6, 0, 0),
        add_ri(6, 32),
        add_ri(2, 32),
        add_ri(1, 32),
        sub_ri(10, 32),
        jcc("ne", 2),
        vzeroupper(),
        jmp(29),
        label(3),
        cmp_ri(8, 16),
        jcc("b", 28),
        mov_rr(10, 8),
        and_ri(10, -16),
        mov_rr(0, 10),
        label(4),
        movdqu_xm(0, 2, 0),
        movdqu_xm(1, 1, 0)
    );
    let a3 = xa_r5x_sse2(a2, 252, 0, 1);
    xa_asm(
        a3,
        movdqu_mx(6, 0, 0),
        add_ri(6, 16),
        add_ri(2, 16),
        add_ri(1, 16),
        sub_ri(10, 16),
        jcc("ne", 4),
        jmp(29)
    )
}

/// Emit PNG Sub (bpp=3 12B Hillis-Steele, bpp=4 16B Hillis-Steele, 1px fallback) and byte-domain Avg/FirstRowAvg.
// local
fn xa_r5x_png_sub_avg_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_r5x_ld128(xa_asm(acc, label(5), cmp_ri(8, 16), jcc("b", 11), sub_ri(4, 16)), 3, 11, 0, vec![151718409, 168364810, 185207051, 0]),
        add_ri(4, 16),
        pxor_xx(2, 2),
        xor_rr(10, 10),
        label(6),
        movdqu_xm(0, 2, 0),
        movdqa_xx(1, 0)
    );
    let a1 = xa_r5x_sse2(xa_r5x_sse_imm(a0, 115, 7, 1, 3), 252, 0, 1);
    let a2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a1, movdqa_xx(1, 0)), 115, 7, 1, 6), 252, 0, 1), 252, 0, 2);
    let a3 = xa_asm(
        xa_r5x_sse38(xa_asm(a2, movdqu_mx(6, 0, 0), movdqa_xx(2, 0)), 0, 2, 3),
        add_ri(6, 12),
        add_ri(2, 12),
        add_ri(10, 12),
        mov_rr(11, 10),
        add_ri(11, 16),
        cmp_rr(11, 8),
        jcc("be", 6),
        mov_rr(0, 10),
        jmp(29)
    );
    let a4 = xa_r5x_splat32(xa_asm(
        a3,
        label(7),
        cmp_ri(8, 16),
        jcc("b", 11),
        mov_rr(10, 8),
        and_ri(10, -16),
        mov_rr(0, 10),
        pxor_xx(2, 2)
    ), 3, 11, 252579084);
    let a5 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a4, label(8), movdqu_xm(0, 2, 0), movdqa_xx(1, 0)), 115, 7, 1, 4), 252, 0, 1);
    let a6 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a5, movdqa_xx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2);
    let a7 = xa_asm(
        xa_r5x_sse38(xa_asm(a6, movdqu_mx(6, 0, 0), movdqa_xx(2, 0)), 0, 2, 3),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(10, 16),
        jcc("ne", 8),
        jmp(29)
    );
    let a8 = xa_r5x_sse2(xa_r5x_movd_xm(xa_asm(a7, label(11), pxor_xx(0, 0), xor_rr(10, 10), label(12)), 1, 2, 0), 252, 0, 1);
    let a9 = xa_asm(xa_r5x_png_store_d4(a8, 0), jcc("be", 12), mov_rr(0, 10), jmp(29));
    let a10 = xa_asm(xa_r5x_sse2(xa_asm(a9, label(9)), 118, 6, 6), movdqa_xx(0, 6), xor_rr(10, 10), label(10));
    let a11 = xa_r5x_sse2(xa_asm(xa_r5x_movd_xm(a10, 2, 1, 0), pxor_xx(2, 6)), 224, 0, 2);
    let a12 = xa_r5x_sse2(xa_asm(xa_r5x_movd_xm(a11, 1, 2, 0), pxor_xx(0, 6)), 252, 0, 1);
    let a13 = xa_asm(xa_r5x_png_store_d4(a12, 0), pxor_xx(0, 6), jcc("be", 10), mov_rr(0, 10), jmp(29));
    let a14 = xa_r5x_splat32(xa_asm(a13, label(13), pxor_xx(0, 0), xor_rr(10, 10)), 6, 0, 2139062143);
    let a15 = xa_r5x_sse2(xa_r5x_movd_xm(xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a14, label(14)), 113, 2, 0, 1), 219, 0, 6), 1, 2, 0), 252, 0, 1);
    xa_asm(xa_r5x_png_store_d4(a15, 0), jcc("be", 14), mov_rr(0, 10), jmp(29))
}

/// Emit PNG Paeth (flt=4): VEX AVX2 18-op vpblendvb loop (6-cycle critical path) + SSSE3 fallback at label 17.
// local
fn xa_r5x_png_paeth_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(17),
        mov_rr(0, 11),
        and_ri(0, 15),
        cmp_ri(0, 2),
        jcc("e", "Lr5p_paeth_avx"),
        pxor_xx(0, 0),
        pxor_xx(1, 1),
        pxor_xx(7, 7),
        xor_rr(10, 10)
    );
    let a1 = xa_r5x_sse2(xa_r5x_movd_xm(xa_r5x_sse2(xa_r5x_movd_xm(xa_asm(a0, label(18)), 2, 2, 0), 96, 2, 7), 3, 1, 0), 96, 3, 7);
    let a2 = xa_r5x_sse2(xa_asm(xa_r5x_sse2(xa_asm(a1, movdqa_xx(4, 3)), 249, 4, 1), movdqa_xx(5, 0)), 249, 5, 1);
    let a3 = xa_r5x_sse38(xa_r5x_sse38(xa_r5x_sse38(xa_r5x_sse2(xa_asm(a2, movdqa_xx(6, 4)), 253, 6, 5), 29, 4, 4), 29, 5, 5), 29, 6, 6);
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a3, movdqa_xx(8, 4)), 234, 8, 5), 101, 4, 5), 101, 8, 6);
    let a5 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a4, movdqa_xx(9, 3)), 219, 9, 4), 223, 4, 0), 235, 9, 4);
    let a6 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a5, movdqa_xx(6, 1)), 219, 6, 8), 223, 8, 9), 235, 6, 8);
    let a7 = xa_r5x_sse2(xa_asm(xa_r5x_sse2(a6, 252, 2, 6), movdqa_xx(0, 2), movdqa_xx(1, 3)), 103, 2, 2);
    let a8 = xa_asm(xa_r5x_png_store_d4(a7, 2), jcc("be", 18), mov_rr(0, 10), jmp(29));
    let v0 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a8, label("Lr5p_paeth_avx")), 1, 0, 0, 0, 239, 0, 0, -1), 1, 0, 0, 1, 239, 1, 1, -1), 1, 0, 0, 7, 239, 7, 7, -1),
        xor_rr(10, 10),
        label("Lr5p_paeth_avx_lp")
    );
    let v1 = xa_r5x_vex(xa_r5x_raw(xa_r5x_vex(xa_r5x_raw(v0, vec![197, 249, 110, 18]), 1, 0, 0, 2, 96, 2, 7, -1), vec![197, 249, 110, 25]), 1, 0, 0, 3, 96, 3, 7, -1);
    let v2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v1, 1, 0, 0, 3, 249, 4, 1, -1), 1, 0, 0, 0, 249, 5, 1, -1), 1, 0, 0, 4, 253, 6, 5, -1), 2, 0, 0, 0, 29, 4, 4, -1), 2, 0, 0, 0, 29, 5, 5, -1), 2, 0, 0, 0, 29, 6, 6, -1);
    let v3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v2, 1, 0, 0, 4, 234, 8, 5, -1), 1, 0, 0, 4, 101, 4, 5, -1), 1, 0, 0, 8, 101, 8, 6, -1);
    let v4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(v3, 3, 0, 0, 0, 76, 9, 3, 64), 3, 0, 0, 9, 76, 6, 1, 128), 1, 0, 0, 2, 252, 0, 6, -1), 1, 0, 0, 0, 111, 1, 3, -1);
    let v5 = xa_r5x_raw(xa_r5x_vex(v4, 1, 0, 0, 0, 103, 2, 0, -1), vec![197, 249, 126, 22]);
    xa_asm(
        v5,
        add_rr(6, 9),
        add_rr(2, 9),
        add_rr(1, 9),
        add_rr(10, 9),
        mov_rr(11, 10),
        add_ri(11, 4),
        cmp_rr(11, 8),
        jcc("be", "Lr5p_paeth_avx_lp"),
        mov_rr(0, 10),
        jmp(29)
    )
}

/// Emit extended media-pack kernels on rt_r5_png_unfilter_hw:
///   flt 7: pal8 RGB24 expand (returns -1 if any LUT entry < 0, else rb);
///   flt 8: pal8 RGBA32 expand (returns rb);
///   flt 12: i32-vec -> u8-vec (bpp 0=raw copy, 1=BGRA->RGBA, 2=SubtractGreen+BGRA->RGBA; returns rb).
/// Emit 8 pal8 RGB24 pixels (24B): 7 overlapping 32b stores + 1 exact 3B store, dual r10/r0 OOB OR-chains (4-cyc latency!).
// local
fn xa_r5x_pal8_rgb_8px(acc: Val, k: Val) -> Val {
    let a0 = xa_r5x_raw(xa_asm(acc, movzx_rm8(11, 2, k)), vec![66, 139, 60, 153]);
    let a1 = (if (k == 1) { xa_asm(a0, mov_rr(0, 7)) } else { (if (al_mod(k, 2) == 1) { xa_asm(a0, or_rr(0, 7)) } else { xa_asm(a0, or_rr(10, 7)) }) });
    if (k == 7) {
        xa_asm(xa_r5x_st16(a1, 6, 21, 7), shr_ri(7, 16), mov_mr8(6, 23, 7), or_rr(10, 0))
    } else {
        xa_r5x_pal8_rgb_8px(xa_asm(a1, mov_mr32(6, (k * 3), 7)), (k + 1))
    }
}

/// Emit flt 7/8 (1-pass pal8 RGB24/RGBA32 LUT expand) and flt 12 (i32-vec -> u8-vec copy/BGRA->RGBA/Green+BGRA->RGBA).
// local
fn xa_r5x_png_ext_onto(acc: Val) -> Val {
    let p00 = xa_asm(
        acc,
        label("Lr5p_pal8_rgb"),
        xor_rr(10, 10),
        shr_ri(11, 4),
        push(3),
        mov_rr(3, 11),
        label("Lr5p_pal8_row"),
        cmp_ri(3, 0),
        jcc("e", "Lr5p_pal8_go"),
        movzx_rm8(0, 2, 0),
        cmp_ri(0, 0),
        jcc("ne", "Lr5p_pal8_oob"),
        add_ri(2, 1),
        label("Lr5p_pal8_go"),
        mov_rr(9, 8),
        label("Lr5p_pal8_rgb_lp"),
        cmp_ri(9, 8),
        jcc("b", "Lr5p_pal8_rgb_t"),
        mov_rm(0, 2, 0),
        mov_rr(11, 0)
    );
    let p0r = xa_asm(
        xa_r5x_raw(p00, vec![73, 193, 203, 8]),
        cmp_rr(0, 11),
        jcc("ne", "Lr5p_pal8_mix"),
        label("Lr5p_pal8_rep_ld"),
        mov_rr(11, 0),
        and_ri(11, 255)
    );
    let p0r2 = xa_asm(
        xa_r5x_raw(p0r, vec![66, 139, 60, 153]),
        or_rr(10, 7),
        and_ri(7, 16777215),
        mov_rr(11, 7),
        shl_ri(11, 24),
        or_rr(11, 7),
        shl_ri(7, 48),
        or_rr(11, 7),
        movq_xr(0, 11),
        movdqa_xx(3, 0),
        mov_rr(7, 11),
        shl_ri(7, 8),
        and_ri(11, 16777215),
        shr_ri(11, 16),
        or_rr(7, 11),
        movq_xr(2, 7),
        movq_rx(11, 0),
        mov_rr(7, 11),
        shl_ri(7, 16),
        and_ri(11, 16777215),
        shr_ri(11, 8),
        or_rr(7, 11),
        movq_xr(1, 7)
    );
    let p0r2b = xa_r5x_movq_mx(xa_asm(
        xa_r5x_raw(p0r2, vec![102, 15, 108, 194, 102, 15, 108, 209, 102, 15, 108, 203]),
        label("Lr5p_pal8_rep"),
        cmp_ri(9, 16),
        jcc("b", "Lr5p_pal8_rep8"),
        mov_rm(11, 2, 8),
        cmp_rr(0, 11),
        jcc("ne", "Lr5p_pal8_rep8"),
        label("Lr5p_pal8_rep16"),
        movdqu_mx(6, 0, 0),
        movdqu_mx(6, 16, 1),
        movdqu_mx(6, 32, 2),
        add_ri(2, 16),
        add_ri(6, 48),
        sub_ri(9, 16),
        cmp_ri(9, 16),
        jcc("b", "Lr5p_pal8_r8c"),
        mov_rm(11, 2, 0),
        cmp_rr(0, 11),
        jcc("ne", "Lr5p_pal8_rnw"),
        mov_rm(11, 2, 8),
        cmp_rr(0, 11),
        jcc("e", "Lr5p_pal8_rep16"),
        label("Lr5p_pal8_rep8"),
        movdqu_mx(6, 0, 0)
    ), 6, 16, 1);
    let p0r3 = xa_asm(
        xa_r5x_raw(xa_asm(
            p0r2b,
            add_ri(2, 8),
            add_ri(6, 24),
            sub_ri(9, 8),
            label("Lr5p_pal8_r8c"),
            cmp_ri(9, 8),
            jcc("b", "Lr5p_pal8_rgb_t"),
            mov_rm(11, 2, 0),
            cmp_rr(0, 11),
            jcc("e", "Lr5p_pal8_rep"),
            label("Lr5p_pal8_rnw"),
            mov_rr(0, 11),
            mov_rr(11, 0)
        ), vec![73, 193, 203, 8]),
        cmp_rr(0, 11),
        jcc("e", "Lr5p_pal8_rep_ld"),
        label("Lr5p_pal8_mix")
    );
    let p02 = xa_r5x_pal8_rgb_8px(p0r3, 0);
    let p0 = xa_asm(
        p02,
        add_ri(2, 8),
        add_ri(6, 24),
        sub_ri(9, 8),
        jmp("Lr5p_pal8_rgb_lp"),
        label("Lr5p_pal8_rgb_t"),
        cmp_ri(9, 0),
        jcc("e", "Lr5p_pal8_row_dn"),
        movzx_rm8(11, 2, 0),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        or_rr(10, 0)
    );
    let p1 = xa_asm(
        xa_r5x_st3_eax(p0, 6),
        add_ri(2, 1),
        add_ri(6, 3),
        sub_ri(9, 1),
        jmp("Lr5p_pal8_rgb_t"),
        label("Lr5p_pal8_row_dn"),
        cmp_ri(3, 1),
        jcc("le", "Lr5p_pal8_rgb_end"),
        sub_ri(3, 1),
        jmp("Lr5p_pal8_row"),
        label("Lr5p_pal8_rgb_end"),
        pop(3),
        movsx_rr(32, 10, 10),
        cmp_ri(10, 0),
        jcc("l", "Lr5p_pal8_oob_p"),
        mov_rr(0, 8),
        jmp(29),
        label("Lr5p_pal8_oob"),
        pop(3),
        label("Lr5p_pal8_oob_p"),
        mov_ri(0, -1),
        jmp(29),
        label("Lr5p_pal8_rgba"),
        mov_rr(9, 8),
        label("Lr5p_pal8_rgba_q"),
        cmp_ri(9, 4),
        jcc("b", "Lr5p_pal8_rgba_t"),
        movzx_rm8(11, 2, 0),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        mov_mr32(6, 0, 0),
        movzx_rm8(11, 2, 1),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        mov_mr32(6, 4, 0),
        movzx_rm8(11, 2, 2),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        mov_mr32(6, 8, 0),
        movzx_rm8(11, 2, 3),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        mov_mr32(6, 12, 0),
        add_ri(2, 4),
        add_ri(6, 16),
        sub_ri(9, 4),
        jmp("Lr5p_pal8_rgba_q"),
        label("Lr5p_pal8_rgba_t"),
        cmp_ri(9, 0),
        jcc("e", "Lr5p_pal8_rgba_end"),
        movzx_rm8(11, 2, 0),
        shl_ri(11, 2),
        add_rr(11, 1),
        mov_rm32(0, 11, 0),
        mov_mr32(6, 0, 0),
        add_ri(2, 1),
        add_ri(6, 4),
        sub_ri(9, 1),
        jmp("Lr5p_pal8_rgba_t"),
        label("Lr5p_pal8_rgba_end"),
        mov_rr(0, 8),
        jmp(29)
    );
    let u0 = xa_asm(
        p1,
        label("Lr5p_i32u8"),
        cmp_ri(9, 0),
        jcc("e", "Lr5p_i32c_go"),
        cmp_ri(9, 3),
        jcc("ne", "Lr5p_i32u8_swz"),
        label("Lr5p_i32c_go"),
        mov_rr(7, 6),
        mov_rr(10, 8),
        and_ri(11, 15),
        cmp_ri(11, 2),
        jcc("ne", "Lr5p_i32c_sse"),
        label("Lr5p_i32c_avx"),
        cmp_ri(10, 8),
        jcc("b", "Lr5p_i32c_avxd"),
        vmovdqu_ym(0, 2, 0),
        vmovdqu_my(6, 0, 0),
        add_ri(2, 32),
        add_ri(6, 32),
        sub_ri(10, 8),
        jmp("Lr5p_i32c_avx"),
        label("Lr5p_i32c_avxd"),
        vzeroupper(),
        label("Lr5p_i32c_sse"),
        cmp_ri(10, 4),
        jcc("b", "Lr5p_i32c_s"),
        movdqu_xm(0, 2, 0),
        movdqu_mx(6, 0, 0),
        add_ri(2, 16),
        add_ri(6, 16),
        sub_ri(10, 4),
        jmp("Lr5p_i32c_sse"),
        label("Lr5p_i32c_s"),
        cmp_ri(10, 0),
        jcc("e", "Lr5p_i32c_p2"),
        mov_rm32(0, 2, 0),
        mov_mr32(6, 0, 0),
        add_ri(2, 4),
        add_ri(6, 4),
        sub_ri(10, 1),
        jmp("Lr5p_i32c_s"),
        label("Lr5p_i32c_p2"),
        cmp_ri(9, 3),
        jcc("ne", "Lr5p_i32c_end"),
        mov_ri(10, 2047),
        label("Lr5p_p2_lp"),
        mov_rr(2, 10),
        shl_ri(2, 2),
        add_rr(2, 7),
        mov_rm32(0, 2, 0),
        mov_rr(6, 0),
        sub_ri(6, 16777216),
        cmp_ri(6, 16777216),
        jcc("ae", "Lr5p_p2_nx"),
        mov_rr(1, 0),
        and_ri(1, 15),
        cmp_ri(1, 10),
        jcc("a", "Lr5p_p2_nx"),
        mov_rr(11, 10),
        shr_rcl(11),
        shl_ri(11, 2),
        add_rr(11, 7),
        mov_rm32(11, 11, 0),
        mov_rr(6, 11),
        sub_ri(6, 16777216),
        cmp_ri(6, 16777216),
        jcc("ae", "Lr5p_p2_nx"),
        mov_rr(6, 11),
        and_ri(6, 15),
        add_rr(6, 1),
        cmp_ri(6, 11),
        jcc("a", "Lr5p_p2_nx"),
        and_ri(0, 65280),
        and_ri(11, 65280),
        shl_ri(11, 8),
        or_rr(0, 11),
        or_rr(0, 6),
        or_ri(0, 33554432),
        mov_mr32(2, 0, 0),
        label("Lr5p_p2_nx"),
        sub_ri(10, 1),
        jcc("ge", "Lr5p_p2_lp"),
        label("Lr5p_i32c_end"),
        mov_rr(0, 8),
        jmp(29)
    );
    let u1 = xa_r5x_ld128(xa_r5x_ld128(xa_asm(u0, label("Lr5p_i32u8_swz"), sub_ri(4, 32)), 2, 0, 0, vec![50331906, 117703942, 185075978, 252448014]), 3, 0, 16, vec![2147581953, 2147844101, 2148106249, 2148368397]);
    let u2 = xa_asm(u1, add_ri(4, 32), mov_rr(10, 8), and_ri(11, 15), cmp_ri(11, 2), jcc("ne", "Lr5p_i32s_sse"));
    let u3 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(u2, 3, 0, 1, 2, 56, 2, 2, 1), 3, 0, 1, 3, 56, 3, 3, 1),
        cmp_ri(9, 2),
        jcc("e", "Lr5p_i32g_avx"),
        label("Lr5p_i32s_avx"),
        cmp_ri(10, 8),
        jcc("b", "Lr5p_i32s_avxd"),
        vmovdqu_ym(0, 2, 0)
    );
    let u4 = xa_asm(
        xa_r5x_vex(u3, 2, 0, 1, 0, 0, 0, 2, -1),
        vmovdqu_my(6, 0, 0),
        add_ri(2, 32),
        add_ri(6, 32),
        sub_ri(10, 8),
        jmp("Lr5p_i32s_avx"),
        label("Lr5p_i32g_avx"),
        cmp_ri(10, 8),
        jcc("b", "Lr5p_i32s_avxd"),
        vmovdqu_ym(0, 2, 0)
    );
    let u5 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(u4, 2, 0, 1, 0, 0, 1, 3, -1), 1, 0, 1, 0, 252, 0, 1, -1), 2, 0, 1, 0, 0, 0, 2, -1),
        vmovdqu_my(6, 0, 0),
        add_ri(2, 32),
        add_ri(6, 32),
        sub_ri(10, 8),
        jmp("Lr5p_i32g_avx"),
        label("Lr5p_i32s_avxd"),
        vzeroupper(),
        label("Lr5p_i32s_sse"),
        cmp_ri(10, 4),
        jcc("b", "Lr5p_i32s_tail"),
        movdqu_xm(0, 2, 0),
        cmp_ri(9, 2),
        jcc("ne", "Lr5p_i32s_sse1"),
        movdqa_xx(1, 0)
    );
    let u6 = xa_asm(xa_r5x_sse2(xa_r5x_sse38(u5, 0, 1, 3), 252, 0, 1), label("Lr5p_i32s_sse1"));
    let u7 = xa_asm(
        xa_r5x_sse38(u6, 0, 0, 2),
        movdqu_mx(6, 0, 0),
        add_ri(2, 16),
        add_ri(6, 16),
        sub_ri(10, 4),
        jmp("Lr5p_i32s_sse"),
        label("Lr5p_i32s_tail"),
        cmp_ri(10, 0),
        jcc("e", "Lr5p_i32c_end")
    );
    let u8 = xa_asm(xa_r5x_movd_xm(u7, 0, 2, 0), cmp_ri(9, 2), jcc("ne", "Lr5p_i32s_t1"), movdqa_xx(1, 0));
    let u9 = xa_r5x_movd_mx(xa_r5x_sse38(xa_asm(xa_r5x_sse2(xa_r5x_sse38(u8, 0, 1, 3), 252, 0, 1), label("Lr5p_i32s_t1")), 0, 0, 2), 6, 0, 0);
    xa_asm(u9, add_ri(2, 4), add_ri(6, 4), sub_ri(10, 1), jmp("Lr5p_i32s_tail"))
}

/// Emit PNG bpp=1 (Sub 16B Hillis-Steele, Avg, FirstRowAvg, branchless Paeth) and bpp=2 Sub 16B Hillis-Steele.
// local
fn xa_r5x_png_bpp12_onto(acc: Val) -> Val {
    let a0 = xa_r5x_splat32(xa_asm(
        acc,
        label(23),
        cmp_ri(8, 16),
        jcc("b", 28),
        mov_rr(10, 8),
        and_ri(10, -16),
        mov_rr(0, 10),
        pxor_xx(2, 2)
    ), 3, 11, 252645135);
    let a1 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a0, label(24), movdqu_xm(0, 2, 0), movdqa_xx(1, 0)), 115, 7, 1, 1), 252, 0, 1);
    let a2 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a1, movdqa_xx(1, 0)), 115, 7, 1, 2), 252, 0, 1);
    let a3 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a2, movdqa_xx(1, 0)), 115, 7, 1, 4), 252, 0, 1);
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a3, movdqa_xx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2);
    let a5 = xa_asm(
        xa_r5x_sse38(xa_asm(a4, movdqu_mx(6, 0, 0), movdqa_xx(2, 0)), 0, 2, 3),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(10, 16),
        jcc("ne", 24),
        jmp(29)
    );
    let a6 = xa_r5x_splat32(xa_asm(
        a5,
        label(25),
        cmp_ri(8, 16),
        jcc("b", 15),
        mov_rr(10, 8),
        and_ri(10, -16),
        mov_rr(0, 10),
        pxor_xx(2, 2)
    ), 3, 11, 252579598);
    let a7 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a6, label(26), movdqu_xm(0, 2, 0), movdqa_xx(1, 0)), 115, 7, 1, 2), 252, 0, 1);
    let a8 = xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a7, movdqa_xx(1, 0)), 115, 7, 1, 4), 252, 0, 1);
    let a9 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_asm(a8, movdqa_xx(1, 0)), 115, 7, 1, 8), 252, 0, 1), 252, 0, 2);
    let a10 = xa_asm(
        xa_r5x_sse38(xa_asm(a9, movdqu_mx(6, 0, 0), movdqa_xx(2, 0)), 0, 2, 3),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(10, 16),
        jcc("ne", 26),
        jmp(29),
        label(15),
        and_ri(11, 16),
        cmp_ri(11, 0),
        jcc("e", 28),
        jmp(11)
    );
    let a11 = xa_asm(
        a10,
        label(27),
        movzx_rm8(0, 2, 0),
        movzx_rm8(7, 1, 0),
        add_rr(9, 7),
        shr_ri(9, 1),
        add_rr(9, 0),
        and_ri(9, 255),
        mov_mr8(6, 0, 9),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(1, 1),
        sub_ri(10, 1),
        jcc("ne", 27),
        mov_rr(0, 8),
        jmp(29),
        label(30),
        movzx_rm8(0, 2, 0),
        shr_ri(9, 1),
        add_rr(9, 0),
        and_ri(9, 255),
        mov_mr8(6, 0, 9),
        add_ri(6, 1),
        add_ri(2, 1),
        sub_ri(10, 1),
        jcc("ne", 30),
        mov_rr(0, 8),
        jmp(29),
        label(22),
        cmp_ri(8, 0),
        jcc("e", 28),
        cmp_ri(7, 1),
        jcc("e", 23),
        cmp_ri(7, 6),
        jcc("e", 23),
        xor_rr(9, 9),
        mov_rr(10, 8),
        cmp_ri(7, 3),
        jcc("e", 27),
        cmp_ri(7, 5),
        jcc("e", 30),
        cmp_ri(7, 4),
        jcc("ne", 28),
        push(3),
        push(12),
        push(13),
        push(14),
        xor_rr(9, 9),
        xor_rr(10, 10),
        mov_rr(14, 8),
        label(31),
        movzx_rm8(11, 1, 0),
        mov_rr(0, 11),
        sub_rr(0, 10),
        mov_rr(7, 9),
        sub_rr(7, 10),
        mov_rr(3, 0),
        add_rr(3, 7),
        mov_rr(13, 0),
        neg_r(13),
        cmovcc("g", 0, 13),
        mov_rr(13, 7),
        neg_r(13),
        cmovcc("g", 7, 13),
        mov_rr(13, 3),
        neg_r(13),
        cmovcc("g", 3, 13),
        mov_rr(12, 9),
        cmp_rr(7, 0),
        cmovcc("l", 0, 7),
        cmovcc("l", 12, 11),
        cmp_rr(3, 0),
        cmovcc("l", 12, 10),
        movzx_rm8(0, 2, 0),
        add_rr(12, 0),
        and_ri(12, 255),
        mov_mr8(6, 0, 12),
        mov_rr(9, 12),
        mov_rr(10, 11),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(1, 1),
        sub_ri(14, 1),
        jcc("ne", 31),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        mov_rr(0, 8),
        jmp(29)
    );
    a11
}

/// Emit one unrolled branchless 1-lit/2-lit lookup+store step for flt 13 (single branch, zero 1-vs-2 mispredict).
/// Entry encoding (u32): [0x01000000..0x02FFFFFF] = valid 1-lit/2-lit ((cnt<<24)|(sym1<<16)|(sym0<<8)|len);
/// >= 0x04000000 = empty/EOB/match/secondary. Zero-extended 32-bit SIB load: mov edx, [r15 + rdx*4].
// local
fn xa_r5x_inflate_lit_step(acc: Val, mlbl: Val) -> Val {
    xa_asm(
        xa_r5x_raw(xa_asm(acc, mov_rr(2, 0), and_ri(2, 2047)), vec![65, 139, 20, 151]),
        mov_rr(6, 2),
        sub_ri(6, 16777216),
        cmp_ri(6, 33554432),
        jcc("ae", mlbl),
        mov_rr(1, 2),
        and_ri(1, 15),
        shr_rcl(0),
        sub_rr(9, 1),
        shr_ri(2, 8),
        mov_mr16(14, 0, 2),
        shr_ri(2, 16),
        add_rr(14, 2)
    )
}

/// Emit flt 13 (R5 DEFLATE fast inflate): branchless 64-bit refill, branchless 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, dist=1/2/3/4 RLE.
/// Table layout (16384B): [0..2047]=11-bit primary lt, [2048..3071]=secondary lt, [3072..4095]=10-bit primary dt (+12288B).
// local
fn xa_r5x_inflate_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_r5x_st32s(xa_asm(
            acc,
            label("Lr5p_inf"),
            push(5),
            push(3),
            push(12),
            push(13),
            push(14),
            push(15),
            sub_ri(4, 56),
            mov_mr(4, 0, 6),
            mov_rr(5, 2),
            mov_rr(15, 1),
            add_rr(8, 6),
            mov_mr(4, 8, 8)
        ), 0, 16, vec![65536, 458755, 2031631, 8323135, 33489151, 134153215, 536809471, 2147450879]),
        mov_rm(10, 8, 0),
        mov_rm(14, 8, 8),
        mov_rm(12, 8, 16),
        mov_rm(13, 8, 24),
        add_rr(14, 6),
        add_rr(13, 6),
        shr_ri(12, 3),
        add_rr(12, 5),
        mov_rr(3, 10),
        shr_ri(3, 3),
        add_rr(3, 5),
        xor_rr(0, 0),
        xor_rr(9, 9),
        mov_rr(1, 10),
        and_ri(1, 7),
        cmp_ri(1, 0),
        jcc("e", "Lr5p_inf_lp"),
        movzx_rm8(0, 3, 0),
        shr_rcl(0),
        mov_ri(9, 8),
        sub_rr(9, 1),
        add_ri(3, 1),
        label("Lr5p_inf_lp"),
        cmp_rr(3, 12),
        jcc("a", "Lr5p_inf_done"),
        cmp_rr(14, 13),
        jcc("a", "Lr5p_inf_done"),
        mov_rm(6, 3, 0),
        mov_rr(1, 9),
        shl_rcl(6),
        or_rr(0, 6),
        mov_ri(1, 63),
        sub_rr(1, 9),
        shr_ri(1, 3),
        add_rr(3, 1),
        or_ri(9, 56)
    );
    let a1 = xa_r5x_inflate_lit_step(xa_r5x_inflate_lit_step(xa_r5x_inflate_lit_step(xa_r5x_inflate_lit_step(a0, "Lr5p_inf_m0"), "Lr5p_inf_m0"), "Lr5p_inf_m"), "Lr5p_inf_m");
    let a5a = xa_asm(
        a1,
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_m"),
        cmp_ri(2, 134217728),
        jcc("b", "Lr5p_inf_done"),
        cmp_ri(9, 44),
        jcc("ae", "Lr5p_inf_mr"),
        cmp_rr(3, 12),
        jcc("a", "Lr5p_inf_done"),
        mov_rm(6, 3, 0),
        mov_rr(1, 9),
        shl_rcl(6),
        or_rr(0, 6),
        mov_ri(1, 63),
        sub_rr(1, 9),
        shr_ri(1, 3),
        add_rr(3, 1),
        or_ri(9, 56),
        jmp("Lr5p_inf_mr"),
        label("Lr5p_inf_m0"),
        cmp_ri(2, 134217728),
        jcc("b", "Lr5p_inf_done"),
        label("Lr5p_inf_mr"),
        cmp_ri(2, 536870912),
        jcc("b", "Lr5p_inf_mgo"),
        mov_rr(1, 2),
        and_ri(1, 15),
        cmp_ri(1, 1),
        jcc("b", "Lr5p_inf_done"),
        cmp_ri(1, 4),
        jcc("a", "Lr5p_inf_done"),
        mov_rr(6, 2),
        shr_ri(6, 4),
        and_ri(6, 4095),
        mov_ri(7, 1),
        shl_rcl(7),
        sub_ri(7, 1),
        mov_rr(11, 0),
        shr_ri(11, 11),
        and_rr(11, 7),
        add_rr(6, 11),
        cmp_ri(6, 3072),
        jcc("ae", "Lr5p_inf_done"),
        shl_ri(6, 2),
        add_rr(6, 15),
        mov_rm32(2, 6, 0),
        cmp_ri(2, 134217728),
        jcc("ae", "Lr5p_inf_mgo"),
        mov_rr(6, 2),
        sub_ri(6, 16777216),
        cmp_ri(6, 16777216),
        jcc("ae", "Lr5p_inf_done"),
        mov_rr(1, 2),
        and_ri(1, 15),
        cmp_ri(1, 12),
        jcc("b", "Lr5p_inf_done"),
        mov_rr(6, 2),
        shr_ri(6, 8),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        shr_rcl(0),
        sub_rr(9, 1),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_mgo"),
        cmp_ri(2, 268435456),
        jcc("ae", "Lr5p_inf_done"),
        mov_rr(1, 2),
        and_ri(1, 15),
        jcc("e", "Lr5p_inf_done"),
        mov_rr(6, 2),
        shr_ri(6, 22),
        and_ri(6, 7),
        mov_rr(11, 0),
        shr_rcl(11),
        mov_rr(7, 1),
        add_rr(7, 6)
    );
    let a5b = xa_asm(
        xa_r5x_raw(a5a, vec![15, 183, 116, 116, 16]),
        and_rr(11, 6),
        shr_ri(2, 13),
        and_ri(2, 511),
        add_rr(2, 11),
        mov_rr(6, 2),
        sub_ri(6, 1),
        cmp_ri(6, 257),
        jcc("a", "Lr5p_inf_done"),
        mov_rr(10, 0),
        mov_rr(1, 7),
        shr_rcl(10),
        mov_rr(6, 10),
        and_ri(6, 1023)
    );
    let a5c = xa_asm(
        xa_r5x_raw(a5b, vec![65, 139, 180, 183, 0, 48, 0, 0]),
        cmp_ri(6, 268435456),
        jcc("ae", "Lr5p_inf_done"),
        mov_rr(1, 6),
        and_ri(1, 15),
        jcc("e", "Lr5p_inf_done"),
        mov_rr(11, 10),
        shr_rcl(11),
        mov_rr(10, 6),
        shr_ri(10, 24),
        and_ri(10, 15),
        add_rr(7, 1),
        add_rr(7, 10),
        cmp_rr(7, 9),
        jcc("a", "Lr5p_inf_done")
    );
    let a5d = xa_asm(
        xa_r5x_raw(a5c, vec![70, 15, 183, 84, 84, 16]),
        and_rr(11, 10),
        shr_ri(6, 9),
        and_ri(6, 32767),
        add_rr(6, 11),
        mov_rm(10, 4, 0),
        mov_rr(11, 14),
        sub_rr(11, 10),
        sub_ri(6, 1),
        cmp_rr(6, 11),
        jcc("ae", "Lr5p_inf_done"),
        add_ri(6, 1),
        mov_rr(1, 7),
        shr_rcl(0),
        sub_rr(9, 7),
        mov_rr(7, 14),
        add_rr(14, 2),
        mov_rr(10, 7),
        sub_rr(10, 6),
        cmp_ri(6, 16),
        jcc("b", "Lr5p_inf_csmall"),
        movdqu_xm(0, 10, 0),
        movdqu_mx(7, 0, 0),
        movdqu_xm(0, 10, 16),
        movdqu_mx(7, 16, 0),
        cmp_ri(2, 32),
        jcc("le", "Lr5p_inf_lp"),
        add_ri(10, 32),
        add_ri(7, 32),
        sub_ri(2, 32),
        label("Lr5p_inf_csixteen"),
        movdqu_xm(0, 10, 0),
        movdqu_mx(7, 0, 0),
        add_ri(10, 16),
        add_ri(7, 16),
        sub_ri(2, 16),
        cmp_ri(2, 0),
        jcc("g", "Lr5p_inf_csixteen"),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_csmall"),
        cmp_ri(6, 1),
        jcc("ne", "Lr5p_inf_cd2"),
        movzx_rm8(11, 10, 0),
        mov_ri(1, 72340172838076673),
        imul_rr(11, 1),
        label("Lr5p_inf_rle"),
        movq_xr(0, 11)
    );
    let a5e = xa_asm(
        xa_r5x_raw(a5d, vec![102, 15, 108, 192]),
        movdqu_mx(7, 0, 0),
        movdqu_mx(7, 16, 0),
        cmp_ri(2, 32),
        jcc("le", "Lr5p_inf_lp"),
        add_ri(7, 32),
        sub_ri(2, 32),
        label("Lr5p_inf_rle16_lp"),
        movdqu_mx(7, 0, 0),
        add_ri(7, 16),
        sub_ri(2, 16),
        cmp_ri(2, 0),
        jcc("g", "Lr5p_inf_rle16_lp"),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_cd2"),
        cmp_ri(6, 2),
        jcc("ne", "Lr5p_inf_cd34"),
        movzx_rm16(11, 10, 0),
        mov_rr(1, 11),
        shl_ri(1, 16),
        or_rr(11, 1),
        mov_rr(1, 11),
        shl_ri(1, 32),
        or_rr(11, 1),
        jmp("Lr5p_inf_rle"),
        label("Lr5p_inf_cd34"),
        cmp_ri(6, 4),
        jcc("ne", "Lr5p_inf_cd3"),
        mov_rm32(11, 10, 0),
        mov_rr(1, 11),
        shl_ri(1, 32),
        or_rr(11, 1),
        jmp("Lr5p_inf_rle"),
        label("Lr5p_inf_cd3"),
        cmp_ri(6, 3),
        jcc("ne", "Lr5p_inf_ceight"),
        mov_rm32(11, 10, 0),
        and_ri(11, 16777215),
        mov_rr(1, 11),
        shl_ri(1, 24),
        or_rr(11, 1),
        label("Lr5p_inf_rle3"),
        mov_mr(7, 0, 11),
        add_ri(7, 6),
        sub_ri(2, 6),
        jcc("g", "Lr5p_inf_rle3"),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_ceight"),
        cmp_ri(6, 8),
        jcc("b", "Lr5p_inf_cone"),
        label("Lr5p_inf_ceight_lp"),
        mov_rm(11, 10, 0),
        mov_mr(7, 0, 11),
        add_ri(10, 8),
        add_ri(7, 8),
        sub_ri(2, 8),
        jcc("g", "Lr5p_inf_ceight_lp"),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_cone"),
        movzx_rm8(11, 10, 0),
        mov_mr8(7, 0, 11),
        add_ri(10, 1),
        add_ri(7, 1),
        sub_ri(2, 1),
        jcc("g", "Lr5p_inf_cone"),
        jmp("Lr5p_inf_lp"),
        label("Lr5p_inf_done"),
        mov_rm(8, 4, 8),
        mov_rm(10, 4, 0),
        sub_rr(3, 5),
        shl_ri(3, 3),
        sub_rr(3, 9),
        mov_mr(8, 0, 3),
        sub_rr(14, 10),
        mov_mr(8, 8, 14),
        add_ri(4, 56),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a5e
}

/// Emit 15-diagonal pure-VEX in-register 8x8 i16 Zigzag from xmm0..xmm7 (rows 0..7) -> [rsp+0..127]
/// AND builds the exact 64-bit zigzag nonzero bitmask directly into r5(rbp) IN REGISTERS (ZERO [rsp] readback = ZERO store-forwarding stall!).
/// Expects rev16 vpshufb mask [14,15,12,13,...,0,1] at [rsp+rev-off] (16B). Clobbers xmm0..xmm15, rax(0), rcx(1), rdx(2), r5(rbp).
// local
fn xa_r5x_zz16_store(acc: Val, rev_off: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 3, 0, 0, 1, 15, 1, 1, 14), 3, 0, 0, 2, 15, 2, 2, 12), 3, 0, 0, 3, 15, 3, 3, 10), 3, 0, 0, 4, 15, 4, 4, 8), 3, 0, 0, 5, 15, 5, 5, 6), 3, 0, 0, 6, 15, 6, 6, 4), 3, 0, 0, 7, 15, 7, 7, 2);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_tr8x8_reg(a0), 1, 0, 2, 111, 15, 4, rev_off), 2, 0, 0, 0, 0, 0, 15, -1), 2, 0, 0, 4, 0, 4, 15, -1), 2, 0, 0, 8, 0, 8, 15, -1), 2, 0, 0, 10, 0, 10, 15, -1);
    let m0 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 15, 239, 15, 15, -1), 1, 0, 0, 0, 117, 12, 15, -1), 1, 0, 0, 2, 117, 13, 15, -1), 1, 0, 0, 12, 99, 12, 13, -1), 1, 0, 0, 0, 215, 0, 12, -1),
        xor_ri(0, 65535),
        mov_rr(5, 0),
        shr_ri(5, 7),
        and_ri(5, 7),
        mov_rr(2, 0),
        and_ri(2, 127),
        shl_ri(2, 36),
        or_rr(5, 2),
        shr_ri(0, 10),
        shl_ri(0, 43),
        or_rr(5, 0)
    );
    let m1 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(m0, 1, 0, 0, 4, 117, 12, 15, -1), 1, 0, 0, 6, 117, 13, 15, -1), 1, 0, 0, 12, 99, 12, 13, -1), 1, 0, 0, 0, 215, 0, 12, -1),
        xor_ri(0, 65535),
        mov_rr(2, 0),
        shr_ri(2, 5),
        and_ri(2, 127),
        shl_ri(2, 3),
        or_rr(5, 2),
        mov_rr(2, 0),
        and_ri(2, 31),
        shl_ri(2, 49),
        or_rr(5, 2),
        shr_ri(0, 12),
        shl_ri(0, 54),
        or_rr(5, 0)
    );
    let m2 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(m1, 1, 0, 0, 8, 117, 12, 15, -1), 1, 0, 0, 9, 117, 13, 15, -1), 1, 0, 0, 12, 99, 12, 13, -1), 1, 0, 0, 0, 215, 0, 12, -1),
        xor_ri(0, 65535),
        mov_rr(2, 0),
        shr_ri(2, 3),
        and_ri(2, 2047),
        shl_ri(2, 10),
        or_rr(5, 2),
        mov_rr(2, 0),
        and_ri(2, 7),
        shl_ri(2, 58),
        or_rr(5, 2),
        shr_ri(0, 14),
        shl_ri(0, 61),
        or_rr(5, 0)
    );
    let m3 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(m2, 1, 0, 0, 10, 117, 12, 15, -1), 1, 0, 0, 11, 117, 13, 15, -1), 1, 0, 0, 12, 99, 12, 13, -1), 1, 0, 0, 0, 215, 0, 12, -1),
        xor_ri(0, 65535),
        mov_rr(2, 0),
        shr_ri(2, 1),
        shl_ri(2, 21),
        or_rr(5, 2),
        and_ri(0, 1),
        shl_ri(0, 63),
        or_rr(5, 0)
    );
    let a2 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(m3, 1, 0, 0, 12, 115, 3, 0, 14), 1, 0, 0, 0, 126, 12, 0, -1),
        mov_mr16(4, 0, 0)
    );
    let a3 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a2, 1, 0, 1, 126, 2, 4, 2), 1, 0, 0, 12, 115, 3, 4, 10), 1, 0, 1, 214, 12, 4, 6), 1, 0, 1, 214, 6, 4, 12);
    let a4 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(a3, 1, 0, 0, 12, 115, 3, 8, 6), 1, 0, 2, 127, 12, 4, 20), 1, 0, 2, 127, 9, 4, 30), 1, 0, 0, 12, 115, 3, 10, 2), 1, 0, 2, 127, 12, 4, 42), 1, 0, 2, 127, 11, 4, 56);
    let a5 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a4, 1, 0, 2, 127, 0, 4, 72), 1, 0, 0, 12, 115, 3, 2, 4), 1, 0, 2, 127, 12, 4, 86), 1, 0, 2, 127, 4, 4, 98), 1, 0, 0, 12, 115, 3, 6, 8), 1, 0, 1, 214, 12, 4, 108), 1, 0, 1, 214, 8, 4, 116);
    xa_asm(
        xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(a5, 1, 0, 0, 12, 115, 3, 9, 12), 1, 0, 1, 126, 12, 4, 122), 1, 0, 0, 0, 126, 10, 0, -1),
        mov_mr16(4, 126, 0)
    )
}

/// Emit inline 64-bit bit-buffer append (`rax=bits, rcx=nb, r12=bb, r13=bc-64 in [-64..-1], r14=out`).
/// Calls Lr5j_fl64_sub when bc+nb >= 64 (r13 >= 0, SF=0). Fast path is 4 instructions (zero r11/cmp-64!).
// local
fn xa_r5x_jpeg_put64(acc: Val, lbl_ok: Val, lbl_fl: Val) -> Val {
    xa_asm(
        acc,
        add_rr(13, 1),
        jcc("ns", lbl_fl),
        shl_rcl(12),
        or_rr(12, 0),
        jmp(lbl_ok),
        label(lbl_fl),
        call("Lr5j_fl64_sub"),
        label(lbl_ok)
    )
}

/// Shared callable 64-bit flush + 8-byte SWAR 0xFF check subroutine (`rax=bits, rcx=nb, r12=bb, r13=rem>=0, r14=out`).
/// On entry: r13 = old_bc + nb - 64 = rem in [0..26], so 64 - old_bc = rcx - r13! On exit: r13 = rem - 64 in [-64..-38].
/// Note: `call` pushes 8B, so caller's [rsp+624]/[rsp+632] sit at [rsp+632]/[rsp+640]!
// local
fn xa_r5x_jpeg_fl64_sub_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5j_fl64_sub"),
        sub_rr(1, 13),
        shl_rcl(12),
        mov_rr(2, 0),
        mov_rr(1, 13),
        shr_rcl(2),
        or_rr(12, 2),
        mov_rr(6, 12),
        xor_ri(6, -1),
        mov_rm(2, 4, 632),
        sub_rr(6, 2),
        and_rr(6, 12),
        mov_rm(2, 4, 640),
        and_rr(6, 2),
        cmp_ri(6, 0),
        jcc("ne", "Lr5j_fl64_ff")
    );
    let a1 = xa_asm(
        xa_r5x_raw(a0, vec![73, 15, 204]),
        mov_mr(14, 0, 12),
        add_ri(14, 8),
        mov_rr(12, 0),
        sub_ri(13, 64),
        ret(),
        label("Lr5j_fl64_ff"),
        mov_ri(1, 56),
        label("Lr5j_fl64_lp"),
        mov_rr(6, 12),
        shr_rcl(6),
        and_ri(6, 255),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        cmp_ri(6, 255),
        jcc("ne", "Lr5j_fl64_nz"),
        xor_rr(6, 6),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        label("Lr5j_fl64_nz"),
        sub_ri(1, 8),
        jcc("ge", "Lr5j_fl64_lp"),
        mov_rr(12, 0),
        sub_ri(13, 64),
        ret()
    );
    a1
}

/// Emit ONE full 16-pixel row of RGB24 -> 16B Y at [ydst] + 8 horizontal Cb pairs in `cdst` (14 or 6) + 8 Cr pairs in `rdst` (15 or 7).
/// Shared AVX2 RGB24 -> 16x i16 (R=ymm3, G=ymm4, B=ymm5) deinterleaver over loaded (ymm0=lo16B, ymm1=hi8B).
// local
fn xa_r5x_rgb_deint(acc: Val) -> Val {
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(acc, 2, 1, 1, 90, 2, 4, 1024), 2, 0, 1, 0, 0, 3, 2, -1), 2, 1, 1, 90, 2, 4, 1040), 2, 0, 1, 1, 0, 4, 2, -1), 1, 0, 1, 3, 235, 3, 4, -1), 1, 0, 1, 3, 96, 3, 7, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a1, 2, 1, 1, 90, 2, 4, 1056), 2, 0, 1, 0, 0, 4, 2, -1), 2, 1, 1, 90, 2, 4, 1072), 2, 0, 1, 1, 0, 5, 2, -1), 1, 0, 1, 4, 235, 4, 5, -1), 1, 0, 1, 4, 96, 4, 7, -1);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(a2, 2, 1, 1, 90, 2, 4, 1088), 2, 0, 1, 0, 0, 5, 2, -1), 2, 1, 1, 90, 2, 4, 1104), 2, 0, 1, 1, 0, 6, 2, -1), 1, 0, 1, 5, 235, 5, 6, -1), 1, 0, 1, 5, 96, 5, 7, -1)
}

/// Shared AVX2 YCbCr 16-pixel dot helper: computes Cb_lo->ymm1, Y_lo->ymm0, Y_hi->ymm2 from (R=3,G=4,B=5,zero=7).
// local
fn xa_r5x_rgb_ycb_lo(acc: Val) -> Val {
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 1, 3, 97, 0, 4, -1), 1, 0, 1, 0, 245, 1, 10, -1), 1, 0, 1, 5, 97, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 1, 254, 1, 2, -1), 1, 0, 1, 1, 254, 1, 13, -1), 1, 0, 1, 1, 114, 2, 1, 16), 1, 0, 1, 5, 97, 2, 4, -1), 1, 0, 1, 0, 245, 0, 8, -1), 1, 0, 1, 2, 245, 2, 9, -1), 1, 0, 1, 0, 254, 0, 2, -1), 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 0, 114, 2, 0, 16), 1, 0, 1, 3, 105, 2, 4, -1), 1, 0, 1, 5, 105, 6, 4, -1), 1, 0, 1, 2, 245, 2, 8, -1), 1, 0, 1, 6, 245, 6, 9, -1), 1, 0, 1, 2, 254, 2, 6, -1), 1, 0, 1, 2, 254, 2, 12, -1), 1, 0, 1, 2, 114, 2, 2, 16)
}

/// Reuses RG_lo & RG_hi across Y and Cb (-64 VEX ops/MCU!). When add-cb!=0, accumulates Cb directly into ymm14 (freeing ymm6!).
// local
fn xa_r5x_rgb16_row(acc: Val, src: Val, ydst: Val, cdst: Val, rdst: Val) -> Val {
    let a3 = xa_r5x_rgb_deint(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, src, 0), 1, 0, 2, 111, 2, src, 24), 3, 0, 1, 0, 56, 0, 2, 1), 1, 0, 2, 126, 1, src, 16), 1, 0, 2, 126, 2, src, 40), 3, 0, 1, 1, 56, 1, 2, 1), 1, 0, 1, 7, 239, 7, 7, -1));
    let ay2 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_rgb_ycb_lo(a3), 2, 0, 1, 0, 43, 0, 2, -1), 1, 0, 1, 0, 103, 0, 0, -1), 3, 1, 1, 0, 0, 0, 0, 216), 1, 0, 2, 127, 0, ydst, 0);
    let ac1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ay2, 1, 0, 1, 3, 105, 0, 4, -1), 1, 0, 1, 0, 245, 0, 10, -1), 1, 0, 1, 5, 105, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 0, 254, 0, 2, -1), 1, 0, 1, 0, 254, 0, 13, -1), 1, 0, 1, 0, 114, 2, 0, 16), 2, 0, 1, 1, 2, cdst, 0, -1);
    let ar0 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ac1, 1, 0, 1, 4, 97, 0, 5, -1), 1, 0, 1, 0, 245, 0, 11, -1), 1, 0, 1, 3, 97, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 0, 254, 0, 2, -1), 1, 0, 1, 0, 254, 0, 13, -1), 1, 0, 1, 0, 114, 2, 0, 16);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ar0, 1, 0, 1, 4, 105, 1, 5, -1), 1, 0, 1, 1, 245, 1, 11, -1), 1, 0, 1, 3, 105, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 1, 254, 1, 2, -1), 1, 0, 1, 1, 254, 1, 13, -1), 1, 0, 1, 1, 114, 2, 1, 16), 2, 0, 1, 0, 2, rdst, 1, -1)
}

/// Helper: pack (ymm_lo, ymm_hi) 32-bit values -> 16B [row 2r (8B) | row 2r+1 (8B)] and store to [dst+0].
// local
fn xa_r5x_rgb8_st16(acc: Val, lo: Val, hi: Val, dst: Val) -> Val {
    xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 2, 0, 1, lo, 43, lo, hi, -1), 1, 0, 1, lo, 103, lo, lo, -1), 3, 1, 1, 0, 0, lo, lo, 216), 1, 0, 2, 127, lo, dst, 0)
}

/// Inline 8x8 RGB24 -> 192B L1-hot stack [rsp+640..831] (Y[64]|Cb[64]|Cr[64]) via 256-bit AVX2 (2 rows/iter, 4 iters).
// local
fn xa_r5x_rgb8_l1_onto(acc: Val) -> Val {
    let a0 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_asm(
        acc,
        label("Lr5j_rgb8_l1"),
        mov_rm(0, 4, 432),
        mov_rr(2, 0),
        shl_ri(2, 4),
        shl_ri(0, 3),
        add_rr(2, 0),
        mov_rm(0, 4, 392),
        add_rr(2, 0),
        mov_rm(11, 4, 400),
        mov_rr(1, 2),
        add_rr(1, 11),
        mov_rr(6, 4),
        add_ri(6, 640),
        mov_rr(7, 4),
        add_ri(7, 704),
        mov_rr(9, 4),
        add_ri(9, 768),
        mov_ri(3, 4)
    ), 8, 0, xa_r5x_p16(19595, 5703)), 9, 0, xa_r5x_p16(7471, 32767)), 10, 0, xa_r5x_p16(-11059, -21709)), 11, 0, xa_r5x_p16(-27439, -5329)), 12, 0, 32768), 13, 0, 8421375);
    let a4 = xa_r5x_rgb_deint(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(xa_asm(a0, label("Lr5j_r8_lp")), 1, 0, 2, 111, 0, 2, 0), 1, 0, 2, 111, 2, 1, 0), 3, 0, 1, 0, 56, 0, 2, 1), 1, 0, 2, 126, 1, 2, 16), 1, 0, 2, 126, 2, 1, 16), 3, 0, 1, 1, 56, 1, 2, 1), 1, 0, 1, 7, 239, 7, 7, -1));
    let ay = xa_r5x_rgb8_st16(xa_r5x_rgb_ycb_lo(a4), 0, 2, 6);
    let ac = xa_r5x_rgb8_st16(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ay, 1, 0, 1, 3, 105, 0, 4, -1), 1, 0, 1, 0, 245, 0, 10, -1), 1, 0, 1, 5, 105, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 0, 254, 0, 2, -1), 1, 0, 1, 0, 254, 0, 13, -1), 1, 0, 1, 0, 114, 2, 0, 16), 1, 0, 7);
    let ar = xa_r5x_rgb8_st16(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(ac, 1, 0, 1, 4, 97, 0, 5, -1), 1, 0, 1, 0, 245, 0, 11, -1), 1, 0, 1, 3, 97, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 0, 254, 0, 2, -1), 1, 0, 1, 0, 254, 0, 13, -1), 1, 0, 1, 0, 114, 2, 0, 16), 1, 0, 1, 4, 105, 1, 5, -1), 1, 0, 1, 1, 245, 1, 11, -1), 1, 0, 1, 3, 105, 2, 7, -1), 1, 0, 1, 2, 114, 6, 2, 15), 1, 0, 1, 1, 254, 1, 2, -1), 1, 0, 1, 1, 254, 1, 13, -1), 1, 0, 1, 1, 114, 2, 1, 16), 0, 1, 9);
    xa_asm(
        ar,
        mov_rm(11, 4, 400),
        shl_ri(11, 1),
        add_rr(2, 11),
        add_rr(1, 11),
        add_ri(6, 16),
        add_ri(7, 16),
        add_ri(9, 16),
        sub_ri(3, 1),
        jcc("ne", "Lr5j_r8_lp"),
        jmp("Lr5j_r16_dn")
    )
}

/// Inline 16x16 RGB24 -> 384B L1-hot stack [rsp+640..1023] converter via true 16-px 256-bit AVX2!
/// 8 iterations (32 px/iter), 0 stack spills, 16B Y stores, 8B Cb/Cr stores!
// local
fn xa_r5x_rgb16_l1_onto(acc: Val) -> Val {
    let a0 = xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_r5x_vsplat32(xa_asm(
        acc,
        label("Lr5j_rgb16_l1"),
        mov_rm(0, 4, 432),
        mov_rr(2, 0),
        shl_ri(2, 5),
        shl_ri(0, 4),
        add_rr(2, 0),
        mov_rm(0, 4, 392),
        add_rr(2, 0),
        mov_rm(11, 4, 400),
        mov_rr(1, 2),
        add_rr(1, 11),
        mov_rr(6, 4),
        add_ri(6, 640),
        mov_rr(10, 6),
        add_ri(10, 16),
        mov_rr(7, 4),
        add_ri(7, 896),
        mov_rr(9, 4),
        add_ri(9, 960),
        mov_ri(3, 8)
    ), 8, 0, xa_r5x_p16(19595, 5703)), 9, 0, xa_r5x_p16(7471, 32767)), 10, 0, xa_r5x_p16(-11059, -21709)), 11, 0, xa_r5x_p16(-27439, -5329)), 12, 0, 32768), 13, 0, 8421375);
    let a1 = xa_r5x_rgb16_row(xa_r5x_rgb16_row(xa_asm(a0, label("Lr5j_r16_lp")), 2, 6, 14, 15), 1, 10, 6, 7);
    let a2 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(a1, 2, 1, 1, 90, 2, 4, 1120), 1, 0, 1, 6, 254, 6, 14, -1), 1, 0, 1, 6, 254, 6, 2, -1), 1, 0, 1, 6, 114, 2, 6, 2), 2, 0, 1, 6, 43, 6, 6, -1), 3, 1, 1, 0, 0, 6, 6, 216), 1, 0, 0, 6, 103, 6, 6, -1), 1, 0, 1, 214, 6, 7, 0);
    let a3 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 1, 7, 254, 7, 15, -1), 1, 0, 1, 7, 254, 7, 2, -1), 1, 0, 1, 7, 114, 2, 7, 2), 2, 0, 1, 7, 43, 7, 7, -1), 3, 1, 1, 0, 0, 7, 7, 216), 1, 0, 0, 7, 103, 7, 7, -1), 1, 0, 1, 214, 7, 9, 0);
    xa_asm(
        a3,
        mov_rm(11, 4, 400),
        shl_ri(11, 1),
        add_rr(2, 11),
        add_rr(1, 11),
        add_ri(6, 32),
        add_ri(10, 32),
        add_ri(7, 8),
        add_ri(9, 8),
        sub_ri(3, 1),
        jcc("ne", "Lr5j_r16_lp"),
        jmp("Lr5j_r16_dn")
    )
}

/// Emit inline 32-bit JPEG SWAR flush (used by flt 14 Lr5j_emit).
/// Zero r12 masking needed: bits above bc in r12 are shifted past bit 31 by `shr cl` + ignored by 32-bit bswap32/mov-mr32!
// local
fn xa_r5x_jpeg_flush32(acc: Val, lbl_skip: Val, lbl_ff: Val, lbl_fflp: Val, lbl_ffnz: Val) -> Val {
    xa_asm(
        acc,
        cmp_ri(13, 32),
        jcc("b", lbl_skip),
        sub_ri(13, 32),
        mov_rr(0, 12),
        mov_rr(1, 13),
        shr_rcl(0),
        shl_ri(0, 32),
        shr_ri(0, 32),
        mov_rr(6, 0),
        xor_ri(6, -1),
        sub_ri(6, 16843009),
        and_rr(6, 0),
        and_ri(6, -2139062144),
        cmp_ri(6, 0),
        jcc("ne", lbl_ff),
        bswap32(0),
        mov_mr32(14, 0, 0),
        add_ri(14, 4),
        jmp(lbl_skip),
        label(lbl_ff),
        mov_ri(1, 24),
        label(lbl_fflp),
        mov_rr(6, 0),
        shr_rcl(6),
        and_ri(6, 255),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        cmp_ri(6, 255),
        jcc("ne", lbl_ffnz),
        xor_rr(6, 6),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        label(lbl_ffnz),
        sub_ri(1, 8),
        jcc("ge", lbl_fflp),
        label(lbl_skip)
    )
}

/// Emit flt 14 (R5 JPEG SWAR token bitstream emitter): rdi=14, rsi=dp(out), rdx=rp(toks), rcx=pp(htab), r8=cnt.
// local
fn xa_r5x_jpeg_emit_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5j_emit"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        mov_rr(5, 6),
        mov_rr(3, 2),
        mov_rr(15, 1),
        mov_rr(7, 8),
        mov_rm32(14, 5, 0),
        add_rr(14, 5),
        mov_rm32(8, 5, 4),
        sub_ri(8, 16),
        add_rr(8, 5),
        mov_rm(12, 5, 12),
        mov_rm32(13, 5, 20),
        xor_rr(9, 9),
        label("Lr5j_emit_lp"),
        cmp_rr(9, 7),
        jcc("ae", "Lr5j_emit_done"),
        cmp_rr(14, 8),
        jcc("a", "Lr5j_emit_done"),
        mov_rr(11, 9),
        shl_ri(11, 2),
        add_rr(11, 3),
        mov_rm32(2, 11, 0),
        movsx_rr(32, 2, 2),
        cmp_ri(2, 0),
        jcc("l", "Lr5j_emit_done"),
        cmp_ri(2, 67108864),
        jcc("ge", "Lr5j_emit_done"),
        mov_rr(11, 2),
        shr_ri(11, 16),
        and_ri(11, 1023),
        shl_ri(11, 2),
        add_rr(11, 15),
        mov_rm32(0, 11, 0),
        mov_rr(6, 0),
        shr_ri(6, 16),
        and_ri(0, 65535),
        mov_rr(1, 2),
        shr_ri(1, 12),
        and_ri(1, 15),
        mov_rr(10, 6),
        add_rr(10, 1),
        cmp_ri(10, 32),
        jcc("a", "Lr5j_emit_done"),
        shl_rcl(0),
        and_ri(2, 4095),
        or_rr(0, 2),
        mov_rr(1, 10),
        shl_rcl(12),
        or_rr(12, 0),
        add_rr(13, 10)
    );
    let a1 = xa_r5x_jpeg_flush32(a0, "Lr5j_emit_nf", "Lr5j_emit_ff", "Lr5j_emit_fl", "Lr5j_emit_fn");
    xa_asm(
        a1,
        add_ri(9, 1),
        jmp("Lr5j_emit_lp"),
        label("Lr5j_emit_done"),
        label("Lr5j_emit_dr"),
        cmp_ri(13, 8),
        jcc("b", "Lr5j_emit_st"),
        sub_ri(13, 8),
        mov_rr(6, 12),
        mov_rr(1, 13),
        shr_rcl(6),
        and_ri(6, 255),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        cmp_ri(6, 255),
        jcc("ne", "Lr5j_emit_dnz"),
        xor_rr(6, 6),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        label("Lr5j_emit_dnz"),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(12, 11),
        jmp("Lr5j_emit_dr"),
        label("Lr5j_emit_st"),
        sub_rr(14, 5),
        mov_mr32(5, 0, 14),
        mov_mr(5, 12, 12),
        mov_mr32(5, 20, 13),
        mov_mr32(5, 56, 9),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    )
}

/// Pure-VEX 128-bit AVX2 8x8 i16 transpose IN REGISTERS: xmm0..7 -> transposed rows in xmm0,2,4,6,8,9,10,11 (zero stack!).
// local
fn xa_r5x_tr8x8_reg(acc: Val) -> Val {
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 0, 0, 105, 8, 1, -1), 1, 0, 0, 0, 97, 0, 1, -1), 1, 0, 0, 2, 105, 9, 3, -1), 1, 0, 0, 2, 97, 2, 3, -1), 1, 0, 0, 4, 105, 10, 5, -1), 1, 0, 0, 4, 97, 4, 5, -1), 1, 0, 0, 6, 105, 11, 7, -1), 1, 0, 0, 6, 97, 6, 7, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 0, 98, 1, 2, -1), 1, 0, 0, 0, 106, 3, 2, -1), 1, 0, 0, 8, 98, 5, 9, -1), 1, 0, 0, 8, 106, 7, 9, -1), 1, 0, 0, 4, 98, 12, 6, -1), 1, 0, 0, 4, 106, 13, 6, -1), 1, 0, 0, 10, 98, 14, 11, -1), 1, 0, 0, 10, 106, 15, 11, -1);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 0, 1, 108, 0, 12, -1), 1, 0, 0, 1, 109, 2, 12, -1), 1, 0, 0, 3, 108, 4, 13, -1), 1, 0, 0, 3, 109, 6, 13, -1), 1, 0, 0, 5, 108, 8, 14, -1), 1, 0, 0, 5, 109, 9, 14, -1), 1, 0, 0, 7, 108, 10, 15, -1), 1, 0, 0, 7, 109, 11, 15, -1)
}

/// Pack 8x i32 in ymm `src` into 8x i16 in low 128b of ymm `dst` (`vpackssdw` + `vpermq 0xD8`, zero stack!).
// local
fn xa_r5x_pack1_i16(acc: Val, dst: Val, src: Val) -> Val {
    xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 1, src, 107, dst, src, -1), 3, 1, 1, 0, 0, dst, dst, 216)
}

/// Pure-VEX 128-bit AVX2 8x8 i16 transpose [rsp + src-off] -> [rsp + dst-off] (zero legacy SSE2 transitions).
// local
fn xa_r5x_tr8x8_i16_vex(acc: Val, src_off: Val, dst_off: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, src_off), 1, 0, 2, 111, 1, 4, (src_off + 16)), 1, 0, 2, 111, 2, 4, (src_off + 32)), 1, 0, 2, 111, 3, 4, (src_off + 48)), 1, 0, 2, 111, 4, 4, (src_off + 64)), 1, 0, 2, 111, 5, 4, (src_off + 80)), 1, 0, 2, 111, 6, 4, (src_off + 96)), 1, 0, 2, 111, 7, 4, (src_off + 112));
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 1, 0, 0, 0, 105, 8, 1, -1), 1, 0, 0, 0, 97, 0, 1, -1), 1, 0, 0, 2, 105, 9, 3, -1), 1, 0, 0, 2, 97, 2, 3, -1), 1, 0, 0, 4, 105, 10, 5, -1), 1, 0, 0, 4, 97, 4, 5, -1), 1, 0, 0, 6, 105, 11, 7, -1), 1, 0, 0, 6, 97, 6, 7, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 0, 98, 1, 2, -1), 1, 0, 0, 0, 106, 3, 2, -1), 1, 0, 0, 8, 98, 5, 9, -1), 1, 0, 0, 8, 106, 7, 9, -1), 1, 0, 0, 4, 98, 12, 6, -1), 1, 0, 0, 4, 106, 13, 6, -1), 1, 0, 0, 10, 98, 14, 11, -1), 1, 0, 0, 10, 106, 15, 11, -1);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 0, 1, 108, 0, 12, -1), 1, 0, 0, 1, 109, 2, 12, -1), 1, 0, 0, 3, 108, 4, 13, -1), 1, 0, 0, 3, 109, 6, 13, -1), 1, 0, 0, 5, 108, 8, 14, -1), 1, 0, 0, 5, 109, 9, 14, -1), 1, 0, 0, 7, 108, 10, 15, -1), 1, 0, 0, 7, 109, 11, 15, -1);
    xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(a3, 1, 0, 2, 127, 0, 4, dst_off), 1, 0, 2, 127, 2, 4, (dst_off + 16)), 1, 0, 2, 127, 4, 4, (dst_off + 32)), 1, 0, 2, 127, 6, 4, (dst_off + 48)), 1, 0, 2, 127, 8, 4, (dst_off + 64)), 1, 0, 2, 127, 9, 4, (dst_off + 80)), 1, 0, 2, 127, 10, 4, (dst_off + 96)), 1, 0, 2, 127, 11, 4, (dst_off + 112))
}

/// Pure-VEX 128-bit AVX2 pack of 8x8 i32 at [rsp + src-off] into 8x8 i16 at [rsp + dst-off] (zero legacy SSE2).
// local
fn xa_r5x_pack_i32_i16_vex(acc: Val, src_off: Val, dst_off: Val, r: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        let so = (src_off + (r * 32));
        let do_ = (dst_off + (r * 16));
        let a0 = xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, so), 1, 0, 2, 111, 1, 4, (so + 16));
        let a1 = xa_r5x_vmem(xa_r5x_vex(a0, 1, 0, 0, 0, 107, 0, 1, -1), 1, 0, 2, 127, 0, 4, do_);
        xa_r5x_pack_i32_i16_vex(a1, src_off, dst_off, (r + 1))
    }
}

/// Emit 1-instruction `vpbroadcastd disp32(%rsp), %ymmN` (zero GPR clobber, zero GPR->XMM cross-domain stall).
// local
fn xa_r5x_vbcast_rsp(acc: Val, ymm: Val, disp: Val) -> Val {
    let b1 = ((if (ymm >= 8) { 0 } else { 128 }) + 64 + 32 + 2);
    let mrm = (128 + ((ymm & 7) * 8) + 4);
    let d0 = (disp & 255);
    let d1 = ((disp >> 8) & 255);
    let d2 = ((disp >> 16) & 255);
    let d3 = ((disp >> 24) & 255);
    xa_r5x_raw(acc, vec![196, b1, 125, 88, mrm, 36, d0, d1, d2, d3])
}

/// Emit `vpmaddwd` 2-pair dot using pre-stored 32-bit constants at [rsp+off1] and [rsp+off2] (zero cross-domain stalls!).
// local
fn xa_r5x_vdot8_rsp(acc: Val, dst: Val, p1: Val, off1: Val, p2: Val, off2: Val) -> Val {
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(xa_r5x_vex(xa_r5x_vbcast_rsp(acc, 14, off1), 1, 0, 1, p1, 245, 14, 14, -1), 15, off2), 1, 0, 1, p2, 245, 15, 15, -1), 1, 0, 1, 14, 254, dst, 15, -1)
}

/// Emit IN-REGISTER 1D AVX2 FDCT core from transposed xmm0,2,4,6,8,9,10,11 (zero stack loads/stores!).
/// Outputs 8x i32 rows in ymm0(r0), ymm7(r1), ymm2(r2), ymm6(r3), ymm1(r4), ymm5(r5), ymm3(r6), ymm4(r7).
// local
fn xa_r5x_fdct_1d_reg(acc: Val, p2: Val, cbase: Val) -> Val {
    let sh = (if al_truthy(&(p2)) { 15 } else { 11 });
    let boff = (cbase + (if al_truthy(&(p2)) { 52 } else { 48 }));
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 0, 0, 253, 12, 11, -1), 1, 0, 0, 2, 253, 13, 10, -1), 1, 0, 0, 4, 253, 14, 9, -1), 1, 0, 0, 6, 253, 15, 8, -1), 1, 0, 0, 0, 249, 0, 11, -1), 1, 0, 0, 2, 249, 2, 10, -1), 1, 0, 0, 4, 249, 4, 9, -1), 1, 0, 0, 6, 249, 6, 8, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 12, 253, 8, 15, -1), 1, 0, 0, 12, 249, 9, 15, -1), 1, 0, 0, 13, 253, 10, 14, -1), 1, 0, 0, 13, 249, 11, 14, -1);
    let a2b = xa_r5x_vpair8(xa_r5x_vpair8(a2, 9, 11, 9, 15), 11, 2, 0, 15);
    let a5 = xa_r5x_vpair8(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2b, 2, 0, 1, 0, 35, 12, 8, -1), 2, 0, 1, 0, 35, 13, 10, -1), 1, 0, 1, 12, 254, 0, 13, -1), 1, 0, 1, 12, 250, 1, 13, -1), 10, 6, 4, 15);
    let a6 = if al_truthy(&(p2)) {
        {
            let b0 = xa_r5x_vbcast_rsp(a5, 12, (cbase + 56));
            xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(b0, 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 1, 254, 1, 12, -1), 1, 0, 1, 0, 114, 4, 0, 2), 1, 0, 1, 1, 114, 4, 1, 2)
        }
    } else {
        xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 0, 114, 6, 0, 2), 1, 0, 1, 1, 114, 6, 1, 2)
    };
    let a7 = xa_r5x_vbcast_rsp(a6, 12, boff);
    let a8 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(a7, 2, (cbase + 8)), 1, 0, 1, 9, 245, 2, 2, -1), 1, 0, 1, 2, 254, 2, 12, -1), 1, 0, 1, 2, 114, 4, 2, sh);
    let a9 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(a8, 3, (cbase + 12)), 1, 0, 1, 9, 245, 3, 3, -1), 1, 0, 1, 3, 254, 3, 12, -1), 1, 0, 1, 3, 114, 4, 3, sh);
    let a11 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8_rsp(a9, 4, 10, (cbase + 16), 11, (cbase + 20)), 1, 0, 1, 4, 254, 4, 12, -1), 1, 0, 1, 4, 114, 4, 4, sh);
    let a12 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8_rsp(a11, 5, 10, (cbase + 24), 11, (cbase + 28)), 1, 0, 1, 5, 254, 5, 12, -1), 1, 0, 1, 5, 114, 4, 5, sh);
    let a13 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8_rsp(a12, 6, 10, (cbase + 32), 11, (cbase + 36)), 1, 0, 1, 6, 254, 6, 12, -1), 1, 0, 1, 6, 114, 4, 6, sh);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8_rsp(a13, 7, 10, (cbase + 40), 11, (cbase + 44)), 1, 0, 1, 7, 254, 7, 12, -1), 1, 0, 1, 7, 114, 4, 7, sh)
}

/// Quantize 2 i32 rows (ra, rb) directly in registers via 2-op vpmulhuw -> packed signed i16[16] in ymm `dreg` (ZERO stack!).
// local
fn xa_r5x_q16_reg(acc: Val, ra: Val, rb: Val, c: Val, dreg: Val) -> Val {
    let qo = (c * 32);
    let a0 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 1, ra, 107, 12, rb, -1), 3, 1, 1, 0, 0, 12, 12, 216), 2, 0, 1, 0, 29, 13, 12, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a0, vmovdqu_ym(14, 8, qo)), 1, 0, 1, 13, 253, 13, 14, -1), 1, 0, 1, 13, 113, 2, 13, 3), 1, 0, 1, 13, 113, 6, 13, 2);
    let a2 = xa_r5x_vex(xa_asm(
        xa_r5x_vex(xa_asm(a1, vmovdqu_ym(14, 8, (qo + 128))), 1, 0, 1, 13, 228, 13, 14, -1),
        vmovdqu_ym(14, 8, (qo + 256))
    ), 1, 0, 1, 13, 228, 13, 14, -1);
    xa_r5x_vex(a2, 2, 0, 1, 13, 9, dreg, 12, -1)
}

/// Load 1 row of 8 u8 from [r2] -> i16 - 128 (in xmm14) into xmm `dst` via 1-op vpmovzxbw (`0F 38 30`), advance r2 += r1.
// local
fn xa_r5x_ld_u8_row(acc: Val, dst: Val) -> Val {
    xa_asm(
        xa_r5x_vex(xa_r5x_vmem(acc, 2, 0, 1, 48, dst, 2, 0), 1, 0, 0, dst, 249, dst, 14, -1),
        add_rr(2, 1)
    )
}

/// Emit ZERO-LOOP IN-REGISTER 8x8 load + 2D FDCT + 4x16-wide vpmulhuw quantize + 15-diag AVX2 Zigzag + 64-bit rbp mask!
// local
fn xa_r5x_jpeg_enc_fdct_q(acc: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vex(xa_asm(acc, mov_ri(0, 8388736)), 1, 0, 0, 0, 110, 14, 0, -1), 1, 0, 0, 0, 112, 14, 14, 0);
    let a1 = xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(xa_r5x_ld_u8_row(a0, 0), 1), 2), 3), 4), 5), 6), 7);
    let a2 = xa_r5x_fdct_1d_reg(xa_r5x_tr8x8_reg(a1), None, 512);
    let a2p = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 1, 0, 107, 12, 7, -1), 3, 1, 1, 0, 0, 12, 12, 216), 1, 0, 1, 2, 107, 13, 6, -1), 3, 1, 1, 0, 0, 13, 13, 216), 1, 0, 1, 1, 107, 14, 5, -1), 3, 1, 1, 0, 0, 14, 14, 216), 1, 0, 1, 3, 107, 15, 4, -1), 3, 1, 1, 0, 0, 15, 15, 216);
    let a2q = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2p, 1, 0, 0, 0, 111, 0, 12, -1), 3, 0, 1, 0, 57, 12, 1, 1), 1, 0, 0, 0, 111, 2, 13, -1), 3, 0, 1, 0, 57, 13, 3, 1), 1, 0, 0, 0, 111, 4, 14, -1), 3, 0, 1, 0, 57, 14, 5, 1), 1, 0, 0, 0, 111, 6, 15, -1), 3, 0, 1, 0, 57, 15, 7, 1);
    let a3 = xa_r5x_fdct_1d_reg(xa_r5x_tr8x8_reg(a2q), true, 512);
    let a3q = xa_r5x_q16_reg(xa_r5x_q16_reg(xa_r5x_q16_reg(xa_r5x_q16_reg(a3, 0, 7, 0, 8), 2, 6, 1, 9), 1, 5, 2, 10), 3, 4, 3, 11);
    let a3d = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3q, 2, 0, 1, 0, 29, 0, 8, -1), 2, 0, 1, 0, 29, 2, 9, -1), 2, 0, 1, 0, 29, 1, 10, -1), 1, 0, 1, 2, 238, 2, 1, -1), 2, 0, 1, 0, 29, 1, 11, -1), 1, 0, 1, 2, 238, 2, 1, -1), 1, 0, 1, 0, 238, 3, 2, -1);
    let a4 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(a3d, 1, 596), 1, 0, 1, 3, 101, 4, 1, -1), 1, 0, 1, 0, 215, 0, 4, -1),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_rng_ok")
    );
    let a4b = xa_asm(
        xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 1, 2, 101, 2, 1, -1), 1, 0, 1, 0, 215, 0, 2, -1),
        cmp_ri(0, 0),
        jcc("ne", "Lr5j_enc_err")
    );
    let a4c = xa_asm(
        xa_r5x_vex(xa_r5x_vex(a4b, 1, 0, 1, 0, 101, 0, 1, -1), 1, 0, 1, 0, 215, 0, 0, -1),
        and_ri(0, -4),
        cmp_ri(0, 0),
        jcc("ne", "Lr5j_enc_err")
    );
    let a4d = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(a4c, 1, 592), 1, 0, 1, 3, 101, 3, 1, -1), 1, 0, 1, 0, 215, 0, 3, -1),
        cmp_ri(0, 0),
        jcc("ne", "Lr5j_enc_err"),
        label("Lr5j_rng_ok")
    );
    let a5 = xa_asm(
        xa_r5x_zz16_store(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4d, 1, 0, 0, 0, 111, 0, 8, -1), 3, 0, 1, 0, 57, 8, 1, 1), 1, 0, 0, 0, 111, 2, 9, -1), 3, 0, 1, 0, 57, 9, 3, 1), 1, 0, 0, 0, 111, 4, 10, -1), 3, 0, 1, 0, 57, 10, 5, 1), 1, 0, 0, 0, 111, 6, 11, -1), 3, 0, 1, 0, 57, 11, 7, 1), 576),
        label("Lr5j_zz_dn")
    );
    a5
}

/// Emit Pass-1 Opt-Huffman u32 tokens + histogram increments (mode 4=Gray8, 5=Y420) with branchless sign-magnitude.
// local
fn xa_r5x_jpeg_enc_tok_blk(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5j_tok_blk"),
        xor_rr(0, 0),
        mov_rr(11, 5),
        and_ri(11, 1),
        cmp_ri(11, 0),
        jcc("e", "Lr5j_tdc_z"),
        mov_rr(11, 4)
    );
    let a0b = xa_asm(
        xa_r5x_raw(a0, vec![73, 15, 191, 3]),
        label("Lr5j_tdc_z"),
        mov_rm(7, 4, 448),
        mov_rr(11, 7),
        shl_ri(11, 3),
        add_rr(11, 4),
        mov_rm(2, 11, 464),
        mov_mr(11, 464, 0),
        sub_rr(0, 2),
        mov_rr(6, 0),
        add_ri(6, 2047),
        cmp_ri(6, 4094),
        jcc("a", "Lr5j_enc_err"),
        xor_rr(1, 1),
        xor_rr(2, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_tdc_em"),
        mov_rr(6, 0),
        sar_ri(6, 63),
        mov_rr(2, 0),
        xor_rr(2, 6),
        sub_rr(2, 6),
        bsr_rr(1, 2),
        add_ri(1, 1),
        mov_rr(2, 0),
        add_rr(2, 6),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(2, 11),
        label("Lr5j_tdc_em"),
        xor_rr(11, 11),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_tdc_b0"),
        mov_ri(11, 256),
        label("Lr5j_tdc_b0"),
        add_rr(11, 1),
        mov_rm(6, 4, 384),
        mov_rr(0, 11),
        shl_ri(0, 2),
        add_rr(6, 0),
        mov_rm32(0, 6, 64),
        add_ri(0, 1),
        mov_mr32(6, 64, 0),
        shl_ri(11, 16),
        shl_ri(1, 12),
        or_rr(11, 1),
        or_rr(11, 2),
        mov_mr32(14, 0, 11),
        add_ri(14, 4),
        mov_ri(10, 512),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_tac_b0"),
        mov_ri(10, 768),
        label("Lr5j_tac_b0"),
        shr_ri(5, 1),
        mov_ri(3, -1),
        label("Lr5j_tac_lp"),
        cmp_ri(5, 0),
        jcc("e", "Lr5j_tac_end")
    );
    let a1 = xa_asm(
        xa_r5x_raw(a0b, vec![76, 15, 188, 197]),
        mov_rr(11, 5),
        sub_ri(11, 1),
        and_rr(5, 11),
        mov_rr(9, 8),
        sub_rr(9, 3),
        sub_ri(9, 1),
        mov_rr(3, 8),
        mov_rr(11, 8),
        shl_ri(11, 1),
        add_ri(11, 2),
        add_rr(11, 4)
    );
    let a2 = xa_asm(
        xa_r5x_raw(a1, vec![73, 15, 191, 3]),
        mov_rr(6, 0),
        add_ri(6, 1023),
        cmp_ri(6, 2046),
        jcc("a", "Lr5j_enc_err"),
        label("Lr5j_tzrl_lp"),
        cmp_ri(9, 16),
        jcc("b", "Lr5j_tac_sym"),
        sub_ri(9, 16),
        mov_rr(11, 10),
        add_ri(11, 240),
        mov_rm(6, 4, 384),
        mov_rr(2, 11),
        shl_ri(2, 2),
        add_rr(6, 2),
        mov_rm32(2, 6, 64),
        add_ri(2, 1),
        mov_mr32(6, 64, 2),
        shl_ri(11, 16),
        mov_mr32(14, 0, 11),
        add_ri(14, 4),
        jmp("Lr5j_tzrl_lp"),
        label("Lr5j_tac_sym"),
        mov_rr(6, 0),
        sar_ri(6, 63),
        mov_rr(2, 0),
        xor_rr(2, 6),
        sub_rr(2, 6),
        bsr_rr(1, 2),
        add_ri(1, 1),
        mov_rr(2, 0),
        add_rr(2, 6),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(2, 11),
        mov_rr(11, 9),
        shl_ri(11, 4),
        or_rr(11, 1),
        add_rr(11, 10),
        mov_rm(6, 4, 384),
        mov_rr(0, 11),
        shl_ri(0, 2),
        add_rr(6, 0),
        mov_rm32(0, 6, 64),
        add_ri(0, 1),
        mov_mr32(6, 64, 0),
        shl_ri(11, 16),
        shl_ri(1, 12),
        or_rr(11, 1),
        or_rr(11, 2),
        mov_mr32(14, 0, 11),
        add_ri(14, 4),
        jmp("Lr5j_tac_lp"),
        label("Lr5j_tac_end"),
        cmp_ri(3, 62),
        jcc("ge", "Lr5j_blk_done"),
        mov_rr(11, 10),
        mov_rm(6, 4, 384),
        mov_rr(0, 11),
        shl_ri(0, 2),
        add_rr(6, 0),
        mov_rm32(0, 6, 64),
        add_ri(0, 1),
        mov_mr32(6, 64, 0),
        shl_ri(11, 16),
        mov_mr32(14, 0, 11),
        add_ri(14, 4),
        jmp("Lr5j_blk_done")
    );
    a2
}

/// Emit direct DC+AC Huffman encoding from zigzag i16[64] at [rsp+0..127] + 64-bit nz_mask in rbp(5) (zero-skip bsf!).
// local
fn xa_r5x_jpeg_enc_huff_blk(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        xor_rr(0, 0),
        mov_rr(11, 5),
        and_ri(11, 1),
        cmp_ri(11, 0),
        jcc("e", "Lr5j_dc_z"),
        mov_rr(11, 4)
    );
    let a0b = xa_asm(
        xa_r5x_raw(a0, vec![73, 15, 191, 3]),
        label("Lr5j_dc_z"),
        mov_rm(7, 4, 448),
        mov_rr(11, 7),
        shl_ri(11, 3),
        add_rr(11, 4),
        mov_rm(2, 11, 464),
        mov_mr(11, 464, 0),
        sub_rr(0, 2),
        mov_rr(6, 0),
        add_ri(6, 1023),
        cmp_ri(6, 2046),
        jcc("a", "Lr5j_dc_big"),
        shl_ri(6, 2),
        add_rr(6, 15),
        mov_rm32(2, 6, 6148),
        mov_rr(1, 2),
        shr_ri(1, 16),
        and_ri(2, 65535),
        jmp("Lr5j_dc_emit"),
        label("Lr5j_dc_big"),
        cmp_ri(0, -2047),
        jcc("l", "Lr5j_enc_err"),
        cmp_ri(0, 2047),
        jcc("g", "Lr5j_enc_err"),
        mov_ri(1, 11),
        mov_rr(6, 0),
        sar_ri(6, 63),
        mov_rr(2, 0),
        add_rr(2, 6),
        and_ri(2, 2047),
        label("Lr5j_dc_emit"),
        xor_rr(11, 11),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_dc_b0"),
        mov_ri(11, 16),
        label("Lr5j_dc_b0"),
        add_rr(11, 1),
        shl_ri(11, 3),
        add_rr(11, 15),
        mov_rm32(0, 11, 1792),
        mov_rm32(1, 11, 1796),
        or_rr(0, 2)
    );
    let a1 = xa_r5x_jpeg_put64(a0b, "Lr5j_dc_nf", "Lr5j_dc_fl");
    let a2 = xa_asm(
        a1,
        mov_rr(10, 15),
        add_ri(10, 14336),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_ac_b0"),
        add_ri(10, 2048),
        label("Lr5j_ac_b0"),
        mov_rr(7, 15),
        add_ri(7, 10240),
        shr_ri(5, 1),
        xor_rr(3, 3),
        cmp_ri(5, 0),
        jcc("e", "Lr5j_ac_end"),
        label("Lr5j_ac_lp")
    );
    let a2b = xa_asm(
        xa_r5x_raw(a2, vec![76, 15, 188, 197]),
        mov_rr(11, 5),
        sub_ri(11, 1),
        and_rr(5, 11),
        mov_rr(9, 8),
        sub_rr(9, 3),
        mov_rr(3, 8),
        add_ri(3, 1)
    );
    let a2c = xa_asm(
        xa_r5x_raw(a2b, vec![74, 15, 191, 68, 68, 2]),
        cmp_ri(9, 16),
        jcc("ae", "Lr5j_zrl_lp"),
        label("Lr5j_ac_sym")
    );
    let a4b = xa_asm(xa_r5x_raw(a2c, vec![15, 183, 20, 135, 15, 183, 76, 135, 2]), shl_ri(9, 4), or_rr(9, 1));
    let a5 = xa_asm(
        xa_r5x_raw(a4b, vec![67, 139, 4, 202, 67, 139, 76, 202, 4]),
        or_rr(0, 2),
        add_rr(13, 1),
        jcc("ns", "Lr5j_ac_fl"),
        shl_rcl(12),
        or_rr(12, 0),
        label("Lr5j_ac_nf"),
        cmp_ri(5, 0),
        jcc("ne", "Lr5j_ac_lp"),
        label("Lr5j_ac_end"),
        cmp_ri(3, 63),
        jcc("ge", "Lr5j_blk_done"),
        mov_rm32(0, 10, 0),
        mov_rm32(1, 10, 4)
    );
    let a6 = xa_r5x_jpeg_put64(a5, "Lr5j_eb_nf", "Lr5j_eb_fl");
    let a7 = xa_asm(
        xa_r5x_jpeg_put64(xa_asm(
            a6,
            jmp("Lr5j_blk_done"),
            label("Lr5j_ac_fl"),
            call("Lr5j_fl64_sub"),
            jmp("Lr5j_ac_nf"),
            label("Lr5j_zrl_lp"),
            sub_ri(9, 16),
            mov_mr(4, 504, 0),
            mov_rm32(0, 10, 1920),
            mov_rm32(1, 10, 1924)
        ), "Lr5j_zr_nf", "Lr5j_zr_fl"),
        mov_rm(0, 4, 504),
        cmp_ri(9, 16),
        jcc("ae", "Lr5j_zrl_lp"),
        jmp("Lr5j_ac_sym")
    );
    a7
}

/// Emit flt 15 (fused MCU-row pure-VEX AVX2 FDCT + 16-bit vpmulhuw quant + 64-bit Huffman/Token encoder).
/// Modes: 0=Gray8 fast, 1=Y420 fast, 4=Gray8 opt, 5=Y420 opt, 11=Fused RGB24->Y420 fast, 12=Y444 strip, 13=Fused RGB24->Y444, 15=Fused RGB24->Y420 opt!
// local
fn xa_r5x_jpeg_enc_row_onto(acc: Val) -> Val {
    let a0 = xa_r5x_st32s(xa_asm(
        acc,
        label("Lr5j_enc_row"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 1216),
        mov_mr(4, 384, 6),
        mov_mr(4, 392, 2),
        shr_ri(11, 8),
        mov_mr(4, 400, 11),
        mov_mr(4, 408, 8),
        mov_mr(4, 416, 9),
        mov_rr(15, 1)
    ), 0, 512, vec![
        xa_r5x_p16(1, 1),
        xa_r5x_p16(1, -1),
        xa_r5x_p16(4433, 10703),
        xa_r5x_p16(-10704, 4433),
        xa_r5x_p16(-11363, 9633),
        xa_r5x_p16(-6436, 2260),
        xa_r5x_p16(9633, 2261),
        xa_r5x_p16(-11362, 6437),
        xa_r5x_p16(-6436, -11362),
        xa_r5x_p16(-2259, 9633),
        xa_r5x_p16(2260, 6437),
        xa_r5x_p16(9633, 11363),
        1024,
        16384,
        2,
        0,
        218894094,
        151522058,
        84150022,
        16777986,
        134154239,
        67044351,
        65536,
        458755,
        2031631,
        8323135,
        33489151,
        134153215,
        16843009,
        16843009,
        -2139062144,
        -2139062144
    ]);
    let a0m = xa_asm(
        xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_r5x_st32s(xa_asm(a0, mov_rr(0, 9), and_ri(0, 8), cmp_ri(0, 0), jcc("e", "Lr5j_nomsk")), 0, 1024, vec![151388928, 2155876108, 2155905152, 2155905152]), 0, 1040, vec![2155905152, 84050048, 2155905152, 2155905152]), 0, 1056, vec![168231937, 2155905037, 2155905152, 2155905152]), 0, 1072, vec![2155905152, 100860032, 2155905152, 2155905152]), 0, 1088, vec![185074946, 2155905038, 2155905152, 2155905152]), 0, 1104, vec![2155905152, 117703040, 2155905152, 2155905152]), 0, 1120, vec![1, 2, 1, 2]),
        label("Lr5j_nomsk")
    );
    let a0b = xa_asm(
        a0m,
        mov_rm32(14, 6, 0),
        add_rr(14, 6),
        mov_rm32(0, 6, 4),
        sub_ri(0, 3072),
        cmp_ri(9, 12),
        jcc("e", "Lr5j_rsv"),
        cmp_ri(9, 13),
        jcc("e", "Lr5j_rsv"),
        mov_rr(1, 9),
        and_ri(1, 4),
        cmp_ri(1, 0),
        jcc("e", "Lr5j_rsv"),
        add_ri(0, 1472),
        label("Lr5j_rsv"),
        add_rr(0, 6),
        mov_mr(4, 424, 0),
        mov_rm(12, 6, 12),
        mov_rm32(13, 6, 20),
        sub_ri(13, 64),
        mov_rm32(0, 6, 28),
        sub_ri(0, 2048),
        mov_mr(4, 464, 0),
        mov_rm32(0, 6, 32),
        sub_ri(0, 2048),
        mov_mr(4, 472, 0),
        mov_rm32(0, 6, 36),
        sub_ri(0, 2048),
        mov_mr(4, 480, 0),
        xor_rr(0, 0),
        mov_mr(4, 432, 0),
        label("Lr5j_mcu_lp"),
        mov_rm(0, 4, 432),
        mov_rm(1, 4, 408),
        cmp_rr(0, 1),
        jcc("ae", "Lr5j_enc_done"),
        mov_rm(1, 4, 424),
        cmp_rr(14, 1),
        jcc("a", "Lr5j_enc_done"),
        mov_rm(0, 4, 416),
        cmp_ri(0, 13),
        jcc("e", "Lr5j_rgb8_l1"),
        cmp_ri(0, 12),
        jcc("e", "Lr5j_r16_dn"),
        and_ri(0, 8),
        cmp_ri(0, 0),
        jcc("ne", "Lr5j_rgb16_l1"),
        label("Lr5j_r16_dn"),
        xor_rr(1, 1),
        mov_mr(4, 440, 1),
        label("Lr5j_blk_lp"),
        mov_rm(0, 4, 432),
        mov_rm(1, 4, 400),
        mov_rm(2, 4, 392),
        mov_rm(6, 4, 416),
        cmp_ri(6, 12),
        jcc("e", "Lr5j_y444_blk"),
        cmp_ri(6, 13),
        jcc("e", "Lr5j_y444_blk"),
        and_ri(6, 1),
        cmp_ri(6, 0),
        jcc("ne", "Lr5j_y420_blk"),
        shl_ri(0, 3),
        add_rr(2, 0),
        xor_rr(6, 6),
        mov_mr(4, 448, 6),
        mov_rr(8, 15),
        jmp("Lr5j_blk_go"),
        label("Lr5j_y444_blk"),
        mov_rm(7, 4, 440),
        mov_rm(6, 4, 416),
        cmp_ri(6, 12),
        jcc("e", "Lr5j_y444_s"),
        mov_rr(2, 7),
        shl_ri(2, 6),
        add_rr(2, 4),
        add_ri(2, 640),
        mov_ri(1, 8),
        jmp("Lr5j_y444_q"),
        label("Lr5j_y444_s"),
        shl_ri(0, 3),
        add_rr(2, 0),
        mov_rr(6, 1),
        shl_ri(6, 3),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_y444_q"),
        add_rr(2, 6),
        cmp_ri(7, 1),
        jcc("e", "Lr5j_y444_q"),
        add_rr(2, 6),
        label("Lr5j_y444_q"),
        mov_mr(4, 448, 7),
        mov_rr(8, 15),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_blk_go"),
        add_ri(8, 384),
        jmp("Lr5j_blk_go"),
        label("Lr5j_y420_blk"),
        mov_rm(6, 4, 416),
        and_ri(6, 8),
        cmp_ri(6, 0),
        jcc("e", "Lr5j_y420_s"),
        xor_rr(0, 0),
        mov_ri(1, 16),
        mov_rr(2, 4),
        add_ri(2, 640),
        label("Lr5j_y420_s"),
        mov_rm(7, 4, 440),
        cmp_ri(7, 4),
        jcc("ae", "Lr5j_y420_c"),
        shl_ri(0, 4),
        add_rr(2, 0),
        mov_rr(6, 7),
        and_ri(6, 1),
        shl_ri(6, 3),
        add_rr(2, 6),
        cmp_ri(7, 2),
        jcc("b", "Lr5j_y420_y0"),
        mov_rr(6, 1),
        shl_ri(6, 3),
        add_rr(2, 6),
        label("Lr5j_y420_y0"),
        xor_rr(6, 6),
        mov_mr(4, 448, 6),
        mov_rr(8, 15),
        jmp("Lr5j_blk_go"),
        label("Lr5j_y420_c"),
        shl_ri(0, 3),
        add_rr(2, 0),
        mov_rr(6, 1),
        shl_ri(6, 4),
        add_rr(2, 6),
        cmp_ri(7, 4),
        jcc("e", "Lr5j_y420_cb"),
        mov_rr(6, 1),
        shl_ri(6, 2),
        add_rr(2, 6),
        label("Lr5j_y420_cb"),
        shr_ri(1, 1),
        sub_ri(7, 3),
        mov_mr(4, 448, 7),
        mov_rr(8, 15),
        add_ri(8, 384),
        label("Lr5j_blk_go")
    );
    let a0q = xa_asm(
        xa_r5x_jpeg_enc_fdct_q(a0b),
        mov_rm(6, 4, 416),
        cmp_ri(6, 12),
        jcc("e", "Lr5j_q_fast"),
        cmp_ri(6, 13),
        jcc("e", "Lr5j_q_fast"),
        and_ri(6, 4),
        cmp_ri(6, 0),
        jcc("ne", "Lr5j_tok_blk"),
        label("Lr5j_q_fast")
    );
    let a1 = xa_r5x_jpeg_enc_tok_blk(xa_asm(xa_r5x_jpeg_enc_huff_blk(a0q), jmp("Lr5j_blk_done")));
    xa_r5x_rgb8_l1_onto(xa_r5x_rgb16_l1_onto(xa_r5x_jpeg_fl64_sub_onto(xa_asm(
        a1,
        label("Lr5j_blk_done"),
        mov_rm(6, 4, 416),
        mov_ri(0, 3),
        cmp_ri(6, 12),
        jcc("e", "Lr5j_bd_c"),
        cmp_ri(6, 13),
        jcc("e", "Lr5j_bd_c"),
        and_ri(6, 1),
        cmp_ri(6, 0),
        jcc("e", "Lr5j_mcu_next"),
        mov_ri(0, 6),
        label("Lr5j_bd_c"),
        mov_rm(7, 4, 440),
        add_ri(7, 1),
        mov_mr(4, 440, 7),
        cmp_rr(7, 0),
        jcc("b", "Lr5j_blk_lp"),
        label("Lr5j_mcu_next"),
        mov_rm(0, 4, 432),
        add_ri(0, 1),
        mov_mr(4, 432, 0),
        jmp("Lr5j_mcu_lp"),
        label("Lr5j_enc_err"),
        mov_rm(6, 4, 384),
        mov_ri(0, 2),
        mov_mr32(6, 24, 0),
        label("Lr5j_enc_done"),
        add_ri(13, 64),
        mov_rm(6, 4, 416),
        cmp_ri(6, 12),
        jcc("e", "Lr5j_enc_dr"),
        cmp_ri(6, 13),
        jcc("e", "Lr5j_enc_dr"),
        and_ri(6, 4),
        cmp_ri(6, 0),
        jcc("ne", "Lr5j_enc_st"),
        label("Lr5j_enc_dr"),
        cmp_ri(13, 8),
        jcc("b", "Lr5j_enc_st"),
        sub_ri(13, 8),
        mov_rr(6, 12),
        mov_rr(1, 13),
        shr_rcl(6),
        and_ri(6, 255),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        cmp_ri(6, 255),
        jcc("ne", "Lr5j_enc_dnz"),
        xor_rr(6, 6),
        mov_mr8(14, 0, 6),
        add_ri(14, 1),
        label("Lr5j_enc_dnz"),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(12, 11),
        jmp("Lr5j_enc_dr"),
        label("Lr5j_enc_st"),
        mov_rm(6, 4, 384),
        sub_rr(14, 6),
        mov_mr32(6, 0, 14),
        mov_mr(6, 12, 12),
        mov_mr32(6, 20, 13),
        mov_rm(0, 4, 464),
        add_ri(0, 2048),
        mov_mr32(6, 28, 0),
        mov_rm(0, 4, 472),
        add_ri(0, 2048),
        mov_mr32(6, 32, 0),
        mov_rm(0, 4, 480),
        add_ri(0, 2048),
        mov_mr32(6, 36, 0),
        mov_rm(0, 4, 432),
        mov_mr32(6, 56, 0),
        vzeroupper(),
        add_ri(4, 1216),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    ))))
}

/// Emit IN-REGISTER 1D AVX2 IDCT core from 8 xmm inputs (i0..i7) -> packed i16 output rows in xmm0..xmm7 (zero stack!).
// local
fn xa_r5x_idct_1d_i16(acc: Val, p2: Val, cbase: Val, i0: Val, i1: Val, i2: Val, i3: Val, i4: Val, i5: Val, i6: Val, i7: Val) -> Val {
    let shift = (if al_truthy(&(p2)) { 18 } else { 11 });
    let boff = (cbase + (if al_truthy(&(p2)) { 52 } else { 48 }));
    let a1 = if (i1 == 1) {
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(acc, 12, i3, i1, 15), 13, i7, i5, 15), 14, i2, i6, 15), 0, i0, i4, 15), 1, 0, 1, 0, 111, 1, 14, -1), 1, 0, 1, 0, 111, 2, 13, -1), 1, 0, 1, 0, 111, 3, 12, -1)
    } else {
        xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(acc, 3, i3, i1, 15), 2, i7, i5, 15), 1, i2, i6, 15), 0, i0, i4, 15)
    };
    let a2 = xa_r5x_vex(xa_r5x_vbcast_rsp(a1, 4, cbase), 1, 0, 1, 0, 245, 4, 4, -1);
    let a3 = xa_r5x_vex(xa_r5x_vbcast_rsp(a2, 5, (cbase + 4)), 1, 0, 1, 0, 245, 5, 5, -1);
    let a4 = xa_r5x_vex(xa_r5x_vbcast_rsp(a3, 6, (cbase + 8)), 1, 0, 1, 1, 245, 6, 6, -1);
    let a5 = xa_r5x_vex(xa_r5x_vbcast_rsp(a4, 7, (cbase + 12)), 1, 0, 1, 1, 245, 7, 7, -1);
    let a6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 4, 254, 8, 7, -1), 1, 0, 1, 4, 250, 9, 7, -1), 1, 0, 1, 5, 254, 10, 6, -1), 1, 0, 1, 5, 250, 11, 6, -1);
    let a7 = xa_r5x_vdot8_rsp(a6, 4, 2, (cbase + 16), 3, (cbase + 20));
    let a8 = xa_r5x_vdot8_rsp(a7, 5, 2, (cbase + 24), 3, (cbase + 28));
    let a9 = xa_r5x_vdot8_rsp(a8, 6, 2, (cbase + 32), 3, (cbase + 36));
    let a10 = xa_r5x_vdot8_rsp(a9, 7, 2, (cbase + 40), 3, (cbase + 44));
    let a11 = xa_r5x_vbcast_rsp(a10, 12, boff);
    let a12 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a11, 1, 0, 1, 8, 254, 8, 12, -1), 1, 0, 1, 9, 254, 9, 12, -1), 1, 0, 1, 10, 254, 10, 12, -1), 1, 0, 1, 11, 254, 11, 12, -1);
    let a13 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a12, 1, 0, 1, 8, 254, 0, 7, -1), 1, 0, 1, 8, 250, 1, 7, -1), 1, 0, 1, 10, 254, 2, 6, -1), 1, 0, 1, 10, 250, 3, 6, -1), 1, 0, 1, 0, 114, 4, 0, shift), 1, 0, 1, 1, 114, 4, 1, shift), 1, 0, 1, 2, 114, 4, 2, shift), 1, 0, 1, 3, 114, 4, 3, shift);
    let c0 = xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(a13, 12, 0), 13, 2), 14, 3), 15, 1);
    let c1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(c0, 1, 0, 1, 11, 254, 0, 5, -1), 1, 0, 1, 11, 250, 1, 5, -1), 1, 0, 1, 9, 254, 2, 4, -1), 1, 0, 1, 9, 250, 3, 4, -1), 1, 0, 1, 0, 114, 4, 0, shift), 1, 0, 1, 1, 114, 4, 1, shift), 1, 0, 1, 2, 114, 4, 2, shift), 1, 0, 1, 3, 114, 4, 3, shift);
    let c2 = xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(c1, 5, 1), 4, 3), 3, 2), 2, 0);
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(c2, 1, 0, 0, 0, 111, 0, 12, -1), 1, 0, 0, 0, 111, 1, 13, -1), 1, 0, 0, 0, 111, 6, 14, -1), 1, 0, 0, 0, 111, 7, 15, -1)
}

/// Emit +128, vpackuswb, vmovq [base], xmm_src and advance base += st_reg.
// local
fn xa_r5x_idct_st_u8(acc: Val, src: Val, c128: Val, base: Val, st_reg: Val, advance: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vex(acc, 1, 0, 0, src, 253, src, c128, -1), 1, 0, 0, src, 103, src, src, -1), 1, 0, 1, 214, src, base, 0);
    if al_truthy(&(advance)) {
        xa_asm(a0, add_rr(base, st_reg))
    } else {
        a0
    }
}

/// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT directly from xmm0..xmm7!
// local
fn xa_r5x_idct_2d_inreg_regs(acc: Val, cbase: Val, dst_reg: Val, st_reg: Val) -> Val {
    let a1 = xa_r5x_tr8x8_reg(xa_r5x_idct_1d_i16(xa_r5x_tr8x8_reg(xa_r5x_idct_1d_i16(acc, None, cbase, 0, 1, 2, 3, 4, 5, 6, 7)), true, cbase, 0, 2, 4, 6, 8, 9, 10, 11));
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_asm(a1, mov_ri(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1), 1, 0, 0, 0, 112, 12, 12, 0);
    xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(xa_r5x_idct_st_u8(a2, 0, 12, dst_reg, st_reg, true), 2, 12, dst_reg, st_reg, true), 4, 12, dst_reg, st_reg, true), 6, 12, dst_reg, st_reg, true), 8, 12, dst_reg, st_reg, true), 9, 12, dst_reg, st_reg, true), 10, 12, dst_reg, st_reg, true), 11, 12, dst_reg, st_reg, None)
}

/// Emit IN-REGISTER 1D AVX2 4x4 scaled IDCT core (exact IJG jidctred): 7 xmm inputs -> 4 packed i16 xmm0..3.
// local
fn xa_r5x_idct4_1d(acc: Val, p2: Val, cbase: Val, i0: Val, i1: Val, i2: Val, i3: Val, i5: Val, i6: Val, i7: Val) -> Val {
    let sh = (if al_truthy(&(p2)) { 19 } else { 12 });
    let boff = (cbase + (if al_truthy(&(p2)) { 24 } else { 20 }));
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(acc, 13, i2, i6, 15), 10, i7, i5, 15), 11, i3, i1, 15), 2, 0, 1, 0, 35, 12, i0, -1), 1, 0, 1, 12, 114, 6, 12, 14);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(xa_r5x_vex(xa_r5x_vbcast_rsp(a1, 14, cbase), 1, 0, 1, 13, 245, 13, 14, -1), 14, boff), 1, 0, 1, 12, 254, 8, 13, -1), 1, 0, 1, 12, 250, 9, 13, -1), 1, 0, 1, 8, 254, 8, 14, -1), 1, 0, 1, 9, 254, 9, 14, -1);
    let a3 = xa_r5x_vdot8_rsp(xa_r5x_vdot8_rsp(a2, 12, 10, (cbase + 4), 11, (cbase + 8)), 13, 10, (cbase + 12), 11, (cbase + 16));
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 1, 8, 254, 0, 13, -1), 1, 0, 1, 9, 254, 1, 12, -1), 1, 0, 1, 9, 250, 2, 12, -1), 1, 0, 1, 8, 250, 3, 13, -1), 1, 0, 1, 0, 114, 4, 0, sh), 1, 0, 1, 1, 114, 4, 1, sh), 1, 0, 1, 2, 114, 4, 2, sh), 1, 0, 1, 3, 114, 4, 3, sh);
    xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(xa_r5x_pack1_i16(a4, 3, 3), 2, 2), 1, 1), 0, 0)
}

/// Emit complete IN-REGISTER 2D AVX2 4x4 scaled IDCT: [rsp+0..127] -> 4x4 u8 at [dst + r*stride].
// local
fn xa_r5x_idct4x4_inreg(acc: Val, cbase: Val, dst: Val, st: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16), 1, 0, 2, 111, 2, 4, 32), 1, 0, 2, 111, 3, 4, 48), 1, 0, 2, 111, 5, 4, 80), 1, 0, 2, 111, 6, 4, 96), 1, 0, 2, 111, 7, 4, 112);
    let a1 = xa_r5x_tr8x8_reg(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_idct4_1d(a0, None, cbase, 0, 1, 2, 3, 5, 6, 7), 1, 0, 0, 4, 239, 4, 4, -1), 1, 0, 0, 5, 239, 5, 5, -1), 1, 0, 0, 6, 239, 6, 6, -1), 1, 0, 0, 7, 239, 7, 7, -1));
    let a2 = xa_r5x_idct4_1d(a1, true, cbase, 0, 2, 4, 6, 9, 10, 11);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a2, mov_ri(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1), 1, 0, 0, 0, 112, 12, 12, 0), 1, 0, 0, 0, 97, 4, 1, -1), 1, 0, 0, 2, 97, 5, 3, -1), 1, 0, 0, 4, 98, 0, 5, -1), 1, 0, 0, 4, 106, 1, 5, -1);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 0, 0, 253, 0, 12, -1), 1, 0, 0, 1, 253, 1, 12, -1), 1, 0, 0, 0, 103, 0, 1, -1);
    xa_r5x_vmem(xa_r5x_vex(xa_asm(
        xa_r5x_vmem(xa_r5x_vex(xa_asm(
            xa_r5x_vmem(xa_r5x_vex(xa_asm(xa_r5x_vmem(a4, 1, 0, 1, 126, 0, dst, 0), add_rr(dst, st)), 1, 0, 0, 0, 115, 3, 0, 4), 1, 0, 1, 126, 0, dst, 0),
            add_rr(dst, st)
        ), 1, 0, 0, 0, 115, 3, 0, 4), 1, 0, 1, 126, 0, dst, 0),
        add_rr(dst, st)
    ), 1, 0, 0, 0, 115, 3, 0, 4), 1, 0, 1, 126, 0, dst, 0)
}

/// Emit IN-REGISTER 1D AVX2 2x2 scaled IDCT core (exact IJG jidctred): 5 xmm inputs -> 2 packed i16 xmm0..1.
// local
fn xa_r5x_idct2_1d(acc: Val, p2: Val, cbase: Val, i0: Val, i1: Val, i3: Val, i5: Val, i7: Val) -> Val {
    let sh = (if al_truthy(&(p2)) { 20 } else { 13 });
    let boff = (cbase + (if al_truthy(&(p2)) { 40 } else { 36 }));
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vbcast_rsp(xa_r5x_vpair8(xa_r5x_vpair8(acc, 10, i7, i5, 15), 11, i3, i1, 15), 14, boff), 2, 0, 1, 0, 35, 8, i0, -1), 1, 0, 1, 8, 114, 6, 8, 15), 1, 0, 1, 8, 254, 8, 14, -1);
    let a2 = xa_r5x_vdot8_rsp(a1, 12, 10, (cbase + 28), 11, (cbase + 32));
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 1, 8, 254, 0, 12, -1), 1, 0, 1, 8, 250, 1, 12, -1), 1, 0, 1, 0, 114, 4, 0, sh), 1, 0, 1, 1, 114, 4, 1, sh);
    xa_r5x_pack1_i16(xa_r5x_pack1_i16(a3, 1, 1), 0, 0)
}

/// Emit complete IN-REGISTER 2D AVX2 2x2 scaled IDCT: [rsp+0,16,48,80,112] -> 2x2 u8 at [dst + r*stride].
// local
fn xa_r5x_idct2x2_inreg(acc: Val, cbase: Val, dst: Val, st: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16), 1, 0, 2, 111, 3, 4, 48), 1, 0, 2, 111, 5, 4, 80), 1, 0, 2, 111, 7, 4, 112);
    let a1 = xa_r5x_idct2_1d(a0, None, cbase, 0, 1, 3, 5, 7);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 0, 97, 2, 1, -1), 1, 0, 0, 0, 105, 4, 1, -1), 1, 0, 0, 0, 111, 0, 2, -1), 1, 0, 0, 1, 115, 3, 2, 4), 1, 0, 0, 3, 115, 3, 2, 12), 1, 0, 0, 5, 115, 3, 4, 4), 1, 0, 0, 7, 115, 3, 4, 12);
    let a3 = xa_r5x_idct2_1d(a2, true, cbase, 0, 1, 3, 5, 7);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a3, mov_ri(0, 8388736)), 1, 0, 0, 0, 110, 12, 0, -1), 1, 0, 0, 0, 112, 12, 12, 0), 1, 0, 0, 0, 97, 0, 1, -1), 1, 0, 0, 0, 253, 0, 12, -1), 1, 0, 0, 0, 103, 0, 0, -1), 1, 0, 0, 0, 126, 0, 0, -1);
    xa_r5x_st16(xa_asm(xa_r5x_st16(a4, dst, 0, 0), add_rr(dst, st), shr_ri(0, 16)), dst, 0, 0)
}

/// Emit complete ZERO-INTERMEDIATE-STACK BIT-EXACT IJG 2D AVX2 IDCT loading [rsp+0..127] -> xmm0..xmm7!
// local
fn xa_r5x_idct_2d_inreg(acc: Val, cbase: Val, dst_reg: Val, st_reg: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, 0), 1, 0, 2, 111, 1, 4, 16), 1, 0, 2, 111, 2, 4, 32), 1, 0, 2, 111, 3, 4, 48), 1, 0, 2, 111, 4, 4, 64), 1, 0, 2, 111, 5, 4, 80), 1, 0, 2, 111, 6, 4, 96), 1, 0, 2, 111, 7, 4, 112);
    xa_r5x_idct_2d_inreg_regs(a0, cbase, dst_reg, st_reg)
}

/// Emit pure-VEX 8-column AVX2 IDCT 1D core (NO vzeroupper; caller executes vzeroupper once at end of block/row).
// local
fn xa_r5x_idct_8col_avx_novzu(acc: Val, in_off: Val, out_off: Val, bias: Val, shift: Val) -> Val {
    let a0 = xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, in_off), 1, 0, 2, 111, 4, 4, (in_off + 64)), 1, 0, 2, 111, 1, 4, (in_off + 32)), 1, 0, 2, 111, 5, 4, (in_off + 96)), 1, 0, 2, 111, 2, 4, (in_off + 112)), 1, 0, 2, 111, 6, 4, (in_off + 80)), 1, 0, 2, 111, 3, 4, (in_off + 48)), 1, 0, 2, 111, 7, 4, (in_off + 16));
    let a1 = xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(a0, 0, 0, 4, 15), 1, 1, 5, 15), 2, 2, 6, 15), 3, 3, 7, 15);
    let a2 = xa_r5x_vex(xa_r5x_vsplat32(a1, 4, 0, xa_r5x_p16(8192, 8192)), 1, 0, 1, 0, 245, 4, 4, -1);
    let a3 = xa_r5x_vex(xa_r5x_vsplat32(a2, 5, 0, xa_r5x_p16(8192, -8192)), 1, 0, 1, 0, 245, 5, 5, -1);
    let a4 = xa_r5x_vex(xa_r5x_vsplat32(a3, 6, 0, xa_r5x_p16(4433, -10704)), 1, 0, 1, 1, 245, 6, 6, -1);
    let a5 = xa_r5x_vex(xa_r5x_vsplat32(a4, 7, 0, xa_r5x_p16(10703, 4433)), 1, 0, 1, 1, 245, 7, 7, -1);
    let a6 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 4, 254, 8, 7, -1), 1, 0, 1, 4, 250, 9, 7, -1), 1, 0, 1, 5, 254, 10, 6, -1), 1, 0, 1, 5, 250, 11, 6, -1);
    let a7 = xa_r5x_vdot8(a6, 4, 2, xa_r5x_p16(-11363, 9633), 3, xa_r5x_p16(-6436, 2260));
    let a8 = xa_r5x_vdot8(a7, 5, 2, xa_r5x_p16(9633, 2261), 3, xa_r5x_p16(-11362, 6437));
    let a9 = xa_r5x_vdot8(a8, 6, 2, xa_r5x_p16(-6436, -11362), 3, xa_r5x_p16(-2259, 9633));
    let a10 = xa_r5x_vdot8(a9, 7, 2, xa_r5x_p16(2260, 6437), 3, xa_r5x_p16(9633, 11363));
    let a11 = xa_r5x_vsplat32(a10, 12, 0, bias);
    let a12 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a11, 1, 0, 1, 8, 254, 8, 12, -1), 1, 0, 1, 9, 254, 9, 12, -1), 1, 0, 1, 10, 254, 10, 12, -1), 1, 0, 1, 11, 254, 11, 12, -1);
    let a13 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a12, 1, 0, 1, 8, 254, 0, 7, -1), 1, 0, 1, 8, 250, 1, 7, -1), 1, 0, 1, 10, 254, 2, 6, -1), 1, 0, 1, 10, 250, 3, 6, -1), 1, 0, 1, 0, 114, 4, 0, shift), 1, 0, 1, 1, 114, 4, 1, shift), 1, 0, 1, 2, 114, 4, 2, shift), 1, 0, 1, 3, 114, 4, 3, shift);
    let a14 = xa_asm(
        a13,
        vmovdqu_my(4, out_off, 0),
        vmovdqu_my(4, (out_off + 224), 1),
        vmovdqu_my(4, (out_off + 32), 2),
        vmovdqu_my(4, (out_off + 192), 3)
    );
    let a15 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a14, 1, 0, 1, 11, 254, 0, 5, -1), 1, 0, 1, 11, 250, 1, 5, -1), 1, 0, 1, 9, 254, 2, 4, -1), 1, 0, 1, 9, 250, 3, 4, -1), 1, 0, 1, 0, 114, 4, 0, shift), 1, 0, 1, 1, 114, 4, 1, shift), 1, 0, 1, 2, 114, 4, 2, shift), 1, 0, 1, 3, 114, 4, 3, shift);
    xa_asm(
        a15,
        vmovdqu_my(4, (out_off + 64), 0),
        vmovdqu_my(4, (out_off + 160), 1),
        vmovdqu_my(4, (out_off + 96), 2),
        vmovdqu_my(4, (out_off + 128), 3)
    )
}

/// Emit inline MSB-aligned SWAR big-endian 32-bit JPEG refill into (r12=bb_msb, r13=bc) from rbx=src_ptr (rbp=src_safe_end).
/// Invariant: valid r13 bits occupy bits [64-r13 .. 63] of r12; bits [0 .. 63-r13] are ALWAYS 0!
// local
fn xa_r5x_jdec_refill(acc: Val, lbl_ok: Val, lbl_slow: Val, lbl_slp: Val, lbl_sff: Val, lbl_sdone: Val) -> Val {
    xa_asm(
        acc,
        cmp_ri(13, 29),
        jcc("ae", lbl_ok),
        cmp_rr(3, 5),
        jcc("a", lbl_slow),
        mov_rm32(0, 3, 0),
        bswap32(0),
        mov_rr(6, 0),
        mov_ri(11, -1),
        shl_ri(11, 32),
        shr_ri(11, 32),
        xor_rr(6, 11),
        sub_ri(6, 16843009),
        and_rr(6, 0),
        and_ri(6, -2139062144),
        cmp_ri(6, 0),
        jcc("ne", lbl_slow),
        mov_ri(1, 32),
        sub_rr(1, 13),
        shl_rcl(0),
        or_rr(12, 0),
        add_ri(13, 32),
        add_ri(3, 4),
        jmp(lbl_ok),
        label(lbl_slow),
        mov_rm(2, 4, 424),
        label(lbl_slp),
        cmp_ri(13, 52),
        jcc("a", lbl_sdone),
        cmp_rr(3, 2),
        jcc("ae", lbl_sdone),
        movzx_rm8(0, 3, 0),
        add_ri(3, 1),
        cmp_ri(0, 255),
        jcc("ne", lbl_sff),
        cmp_rr(3, 2),
        jcc("ae", concat(lbl_sdone, "_b")),
        movzx_rm8(6, 3, 0),
        cmp_ri(6, 0),
        jcc("ne", concat(lbl_sdone, "_b")),
        add_ri(3, 1),
        label(lbl_sff),
        mov_ri(1, 56),
        sub_rr(1, 13),
        shl_rcl(0),
        or_rr(12, 0),
        add_ri(13, 8),
        jmp(lbl_slp),
        label(concat(lbl_sdone, "_b")),
        sub_ri(3, 1),
        label(lbl_sdone),
        label(lbl_ok)
    )
}

/// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned r12 (zero mask shift!).
// local
fn xa_r5x_jdec_slow(acc: Val, tbl_off: Val, lbl_lp: Val, lbl_nxt: Val, lbl_got: Val) -> Val {
    let a0 = xa_r5x_jdec_refill(acc, concat(lbl_lp, "_rok"), concat(lbl_lp, "_rsl"), concat(lbl_lp, "_rlp"), concat(lbl_lp, "_rff"), concat(lbl_lp, "_rdn"));
    xa_asm(
        a0,
        mov_rm(11, 4, 560),
        add_ri(11, tbl_off),
        mov_ri(6, 1),
        label(lbl_lp),
        cmp_ri(6, 16),
        jcc("a", "Lr5j_dec_rb"),
        cmp_rr(6, 13),
        jcc("a", "Lr5j_dec_rb"),
        mov_rr(2, 6),
        sub_ri(2, 1),
        shl_ri(2, 2),
        add_rr(2, 11),
        mov_rm32(9, 2, 0),
        movsx_rr(32, 9, 9),
        mov_ri(1, 64),
        sub_rr(1, 6),
        mov_rr(0, 12),
        shr_rcl(0),
        cmp_rr(0, 9),
        jcc("ge", lbl_nxt),
        mov_rr(1, 6),
        shl_rcl(12),
        sub_rr(13, 6),
        mov_rm32(9, 2, 64),
        movsx_rr(32, 9, 9),
        add_rr(0, 9),
        cmp_ri(0, 0),
        jcc("l", "Lr5j_dec_rb"),
        cmp_ri(0, 255),
        jcc("a", "Lr5j_dec_rb"),
        add_rr(0, 11),
        movzx_rm8(0, 0, 128),
        jmp(lbl_got),
        label(lbl_nxt),
        add_ri(6, 1),
        jmp(lbl_lp)
    )
}

/// Emit Baseline JPEG DC + AC Huffman decode from MSB-aligned r12 (2-instr shr-54 peek, ~r12 sign-extend, 1-load qzz!).
// local
fn xa_r5x_jdec_blk_huff(acc: Val) -> Val {
    let a0 = xa_asm(acc, xor_rr(14, 14), mov_rm(6, 4, 368), cmp_ri(6, 1), jcc("e", "Lr5j_hz_sk"));
    let a0z = xa_asm(
        xa_r5x_vex(a0, 1, 0, 1, 0, 239, 0, 0, -1),
        vmovdqu_my(4, 0, 0),
        vmovdqu_my(4, 32, 0),
        vmovdqu_my(4, 64, 0),
        vmovdqu_my(4, 96, 0),
        label("Lr5j_hz_sk")
    );
    let a1 = xa_r5x_jdec_refill(a0z, "Lr5j_dr_ok", "Lr5j_dr_sl", "Lr5j_dr_lp", "Lr5j_dr_ff", "Lr5j_dr_dn");
    let a2 = xa_asm(
        a1,
        cmp_ri(13, 10),
        jcc("b", "Lr5j_dc_slow"),
        mov_rr(0, 12),
        shr_ri(0, 54),
        mov_rm(11, 4, 552),
        shl_ri(0, 2),
        add_rr(11, 0),
        mov_rm32(0, 11, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_dc_slow"),
        mov_rr(1, 0),
        and_ri(1, 31),
        cmp_rr(1, 13),
        jcc("a", "Lr5j_dec_rb"),
        shl_rcl(12),
        sub_rr(13, 1),
        mov_rr(6, 0),
        and_ri(6, 32),
        cmp_ri(6, 0),
        jcc("e", "Lr5j_dc_unf"),
        shr_ri(0, 10),
        sub_ri(0, 2048),
        jmp("Lr5j_dc_have"),
        label("Lr5j_dc_slow")
    );
    let a2s = xa_r5x_jdec_slow(a2, 0, "Lr5j_dcs_lp", "Lr5j_dcs_nx", "Lr5j_dc_sym");
    let a2u = xa_asm(
        a2s,
        label("Lr5j_dc_unf"),
        shr_ri(0, 6),
        label("Lr5j_dc_sym"),
        cmp_ri(0, 11),
        jcc("a", "Lr5j_dec_rb"),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_dc_have"),
        mov_rr(9, 0)
    );
    let a3 = xa_r5x_jdec_refill(a2u, "Lr5j_d2_ok", "Lr5j_d2_sl", "Lr5j_d2_lp", "Lr5j_d2_ff", "Lr5j_d2_dn");
    let a4 = xa_asm(
        a3,
        cmp_rr(9, 13),
        jcc("a", "Lr5j_dec_rb"),
        mov_ri(1, 64),
        sub_rr(1, 9),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(2, 12),
        xor_ri(2, -1),
        shr_rcl(2),
        neg_r(2),
        cmp_ri(12, 0),
        cmovcc("ge", 0, 2),
        mov_rr(1, 9),
        shl_rcl(12),
        sub_rr(13, 9),
        label("Lr5j_dc_have"),
        mov_rm(7, 4, 520),
        mov_rr(11, 7),
        shl_ri(11, 3),
        add_rr(11, 4),
        mov_rm(2, 11, 496),
        add_rr(0, 2),
        mov_mr(11, 496, 0),
        mov_rm(11, 4, 544)
    );
    let a5 = xa_asm(
        xa_r5x_raw(a4, vec![73, 15, 191, 83, 2]),
        imul_rr(0, 2),
        mov_mr(4, 568, 0),
        mov_mr16(4, 0, 0),
        mov_rr(7, 11),
        mov_ri(8, 1),
        mov_rm(10, 4, 552),
        add_ri(10, 4096),
        label("Lr5j_da_lp"),
        cmp_ri(8, 64),
        jcc("ae", "Lr5j_da_end")
    );
    let a6 = xa_r5x_jdec_refill(a5, "Lr5j_a1_ok", "Lr5j_a1_sl", "Lr5j_a1_lp", "Lr5j_a1_ff", "Lr5j_a1_dn");
    let a7 = xa_asm(
        a6,
        cmp_ri(13, 10),
        jcc("b", "Lr5j_da_slow"),
        mov_rr(0, 12),
        shr_ri(0, 54),
        shl_ri(0, 2),
        add_rr(0, 10),
        mov_rm32(0, 0, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_da_slow"),
        mov_rr(1, 0),
        and_ri(1, 31),
        cmp_rr(1, 13),
        jcc("a", "Lr5j_dec_rb"),
        shl_rcl(12),
        sub_rr(13, 1),
        mov_rr(6, 0),
        and_ri(6, 32),
        cmp_ri(6, 0),
        jcc("e", "Lr5j_da_unf"),
        mov_rr(6, 0),
        shr_ri(6, 6),
        and_ri(6, 15),
        add_rr(8, 6),
        cmp_ri(8, 64),
        jcc("ae", "Lr5j_dec_rb"),
        shr_ri(0, 10),
        sub_ri(0, 2048),
        jmp("Lr5j_da_st"),
        label("Lr5j_da_slow")
    );
    let a7s = xa_r5x_jdec_slow(a7, 512, "Lr5j_acs_lp", "Lr5j_acs_nx", "Lr5j_da_sym");
    let a7u = xa_asm(
        a7s,
        label("Lr5j_da_unf"),
        shr_ri(0, 6),
        label("Lr5j_da_sym"),
        cmp_ri(0, 0),
        jcc("e", "Lr5j_da_end"),
        cmp_ri(0, 240),
        jcc("ne", "Lr5j_da_rs"),
        add_ri(8, 16),
        cmp_ri(8, 64),
        jcc("a", "Lr5j_dec_rb"),
        jcc("e", "Lr5j_da_end"),
        jmp("Lr5j_da_lp"),
        label("Lr5j_da_rs"),
        mov_rr(9, 0),
        and_ri(9, 15),
        cmp_ri(9, 0),
        jcc("e", "Lr5j_dec_rb"),
        cmp_ri(9, 11),
        jcc("a", "Lr5j_dec_rb"),
        shr_ri(0, 4),
        add_rr(8, 0),
        cmp_ri(8, 64),
        jcc("ae", "Lr5j_dec_rb")
    );
    let a8 = xa_r5x_jdec_refill(a7u, "Lr5j_a2_ok", "Lr5j_a2_sl", "Lr5j_a2_lp", "Lr5j_a2_ff", "Lr5j_a2_dn");
    let a9 = xa_asm(
        a8,
        cmp_rr(9, 13),
        jcc("a", "Lr5j_dec_rb"),
        mov_ri(1, 64),
        sub_rr(1, 9),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(2, 12),
        xor_ri(2, -1),
        shr_rcl(2),
        neg_r(2),
        cmp_ri(12, 0),
        cmovcc("ge", 0, 2),
        mov_rr(1, 9),
        shl_rcl(12),
        sub_rr(13, 9),
        label("Lr5j_da_st"),
        mov_rm(6, 4, 368),
        cmp_ri(6, 1),
        jcc("e", "Lr5j_da_sk1"),
        mov_rr(11, 8),
        shl_ri(11, 2),
        add_rr(11, 7),
        mov_rm32(2, 11, 0),
        mov_rr(6, 2),
        and_ri(6, 65535),
        movsx_rr(32, 2, 2),
        sar_ri(2, 16),
        imul_rr(0, 2),
        mov_rr(11, 0),
        add_ri(11, 1024),
        cmp_ri(11, 2047),
        jcc("a", "Lr5j_dec_rb"),
        add_rr(6, 4),
        mov_mr16(6, 0, 0),
        mov_ri(14, 1),
        label("Lr5j_da_sk1"),
        add_ri(8, 1),
        jmp("Lr5j_da_lp"),
        label("Lr5j_da_end")
    );
    a9
}

/// Helper: emit block address & table selection for flt=16 modes 0..3 (4:2:0 1/1..1/8), 4 (4:4:4), 5 (4:2:2), 6 (Gray).
// local
fn xa_r5x_jdec_blk_addr(acc: Val) -> Val {
    xa_asm(
        acc,
        label("Lr5j_db_lp"),
        mov_rm(0, 4, 432),
        mov_rm(11, 4, 400),
        mov_rm(6, 4, 384),
        mov_rm(7, 4, 440),
        mov_rm(9, 4, 376),
        cmp_ri(9, 4),
        jcc("ae", "Lr5j_db_ext"),
        cmp_ri(7, 4),
        jcc("ae", "Lr5j_db_c"),
        mov_ri(1, 4),
        sub_rr(1, 9),
        shl_rcl(0),
        add_rr(6, 0),
        sub_ri(1, 1),
        mov_ri(2, 1),
        shl_rcl(2),
        mov_mr(4, 368, 2),
        mov_rr(2, 7),
        and_ri(2, 1),
        shl_rcl(2),
        add_rr(6, 2),
        cmp_ri(7, 2),
        jcc("b", "Lr5j_db_y0"),
        mov_rr(2, 11),
        shl_rcl(2),
        add_rr(6, 2),
        label("Lr5j_db_y0"),
        mov_mr(4, 528, 6),
        mov_mr(4, 536, 11),
        xor_rr(2, 2),
        mov_mr(4, 520, 2),
        mov_rr(2, 15),
        add_ri(2, 16384),
        mov_mr(4, 544, 2),
        mov_mr(4, 552, 15),
        mov_rr(2, 15),
        add_ri(2, 16896),
        mov_mr(4, 560, 2),
        jmp("Lr5j_db_go"),
        label("Lr5j_db_ext"),
        mov_ri(2, 8),
        mov_mr(4, 368, 2),
        cmp_ri(9, 5),
        jcc("e", "Lr5j_db_m5"),
        shl_ri(0, 3),
        add_rr(6, 0),
        cmp_ri(7, 0),
        jcc("e", "Lr5j_db_y0"),
        mov_rr(2, 11),
        shl_ri(2, 3),
        add_rr(6, 2),
        cmp_ri(7, 1),
        jcc("e", "Lr5j_db_m41"),
        add_rr(6, 11),
        label("Lr5j_db_m41"),
        shl_ri(11, 1),
        add_ri(7, 3),
        jmp("Lr5j_db_c2"),
        label("Lr5j_db_m5"),
        cmp_ri(7, 2),
        jcc("ae", "Lr5j_db_m5c"),
        shl_ri(0, 4),
        add_rr(6, 0),
        mov_rr(2, 7),
        shl_ri(2, 3),
        add_rr(6, 2),
        jmp("Lr5j_db_y0"),
        label("Lr5j_db_m5c"),
        shl_ri(0, 3),
        add_rr(6, 0),
        mov_rr(2, 11),
        shl_ri(2, 3),
        add_rr(6, 2),
        cmp_ri(7, 2),
        jcc("e", "Lr5j_db_m51"),
        mov_rr(2, 11),
        shl_ri(2, 2),
        add_rr(6, 2),
        label("Lr5j_db_m51"),
        shr_ri(11, 1),
        add_ri(7, 2),
        jmp("Lr5j_db_c2"),
        label("Lr5j_db_c"),
        cmp_ri(9, 0),
        jcc("ne", "Lr5j_db_cs"),
        shl_ri(0, 3),
        add_rr(6, 0),
        mov_rr(2, 11),
        shl_ri(2, 4),
        add_rr(6, 2),
        cmp_ri(7, 4),
        jcc("e", "Lr5j_db_cb"),
        mov_rr(2, 11),
        shl_ri(2, 2),
        add_rr(6, 2),
        label("Lr5j_db_cb"),
        shr_ri(11, 1),
        mov_ri(2, 8),
        mov_mr(4, 368, 2),
        jmp("Lr5j_db_c2"),
        label("Lr5j_db_cs"),
        mov_ri(1, 4),
        sub_rr(1, 9),
        shl_rcl(0),
        add_rr(6, 0),
        mov_rr(2, 11),
        shl_rcl(2),
        add_rr(6, 2),
        cmp_ri(7, 4),
        jcc("e", "Lr5j_db_cs1"),
        add_rr(6, 11),
        label("Lr5j_db_cs1"),
        mov_ri(2, 1),
        shl_rcl(2),
        mov_mr(4, 368, 2),
        shl_ri(11, 1),
        label("Lr5j_db_c2"),
        mov_mr(4, 528, 6),
        mov_mr(4, 536, 11),
        sub_ri(7, 3),
        mov_mr(4, 520, 7),
        mov_rr(2, 15),
        add_ri(2, 16640),
        mov_mr(4, 544, 2),
        mov_rr(2, 15),
        add_ri(2, 8192),
        mov_mr(4, 552, 2),
        mov_rr(2, 15),
        add_ri(2, 17920),
        mov_mr(4, 560, 2),
        label("Lr5j_db_go")
    )
}

/// Emit flt 15 mode=2 (Baseline JPEG MCU-row decoder: modes 0..3=4:2:0, 4=4:4:4, 5=4:2:2, 6=Gray).
// local
fn xa_r5x_jpeg_dec_row_onto(acc: Val) -> Val {
    let a0 = xa_r5x_st32s(xa_r5x_st32s(xa_asm(
        acc,
        label("Lr5j_dec_row"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 640),
        mov_mr(4, 384, 6),
        mov_mr(4, 392, 2),
        mov_rr(15, 1)
    ), 0, 576, vec![
        xa_r5x_p16(8192, 8192),
        xa_r5x_p16(8192, -8192),
        xa_r5x_p16(4433, -10704),
        xa_r5x_p16(10703, 4433),
        xa_r5x_p16(-11363, 9633),
        xa_r5x_p16(-6436, 2260),
        xa_r5x_p16(9633, 2261),
        xa_r5x_p16(-11362, 6437),
        xa_r5x_p16(-6436, -11362),
        xa_r5x_p16(-2259, 9633),
        xa_r5x_p16(2260, 6437),
        xa_r5x_p16(9633, 11363),
        1024,
        131072
    ]), 0, 256, vec![
        xa_r5x_p16(15137, -6270),
        xa_r5x_p16(-1730, 11893),
        xa_r5x_p16(-17799, 8697),
        xa_r5x_p16(-4176, -4926),
        xa_r5x_p16(7373, 20995),
        2048,
        262144,
        xa_r5x_p16(-5906, 6967),
        xa_r5x_p16(-10426, 29692),
        4096,
        524288
    ]);
    let a0b = xa_r5x_jdec_blk_addr(xa_asm(
        a0,
        mov_rr(0, 11),
        shr_ri(0, 4),
        and_ri(0, 15),
        mov_mr(4, 376, 0),
        mov_rr(0, 11),
        shr_ri(0, 8),
        and_ri(0, 16777215),
        mov_mr(4, 400, 0),
        mov_rr(0, 11),
        shr_ri(0, 32),
        mov_mr(4, 408, 0),
        add_rr(8, 6),
        mov_mr(4, 416, 8),
        mov_rm(3, 8, 0),
        add_rr(3, 2),
        mov_rm(12, 8, 8),
        mov_rm(13, 8, 16),
        cmp_ri(13, 0),
        jcc("ne", "Lr5j_in_sh"),
        xor_rr(12, 12),
        jmp("Lr5j_in_dn"),
        label("Lr5j_in_sh"),
        mov_ri(1, 64),
        sub_rr(1, 13),
        shl_rcl(12),
        label("Lr5j_in_dn"),
        mov_rm(0, 8, 24),
        mov_mr(4, 496, 0),
        mov_rm(0, 8, 32),
        mov_mr(4, 504, 0),
        mov_rm(0, 8, 40),
        mov_mr(4, 512, 0),
        mov_rm(0, 8, 56),
        add_rr(0, 2),
        mov_mr(4, 424, 0),
        mov_rr(5, 0),
        sub_ri(5, 4),
        xor_rr(0, 0),
        mov_mr(4, 432, 0),
        label("Lr5j_dm_lp"),
        mov_rm(0, 4, 432),
        mov_rm(1, 4, 408),
        cmp_rr(0, 1),
        jcc("ae", "Lr5j_dec_ok"),
        mov_mr(4, 448, 3),
        mov_mr(4, 456, 12),
        mov_mr(4, 464, 13),
        mov_rm(0, 4, 496),
        mov_mr(4, 472, 0),
        mov_rm(0, 4, 504),
        mov_mr(4, 480, 0),
        mov_rm(0, 4, 512),
        mov_mr(4, 488, 0),
        xor_rr(0, 0),
        mov_mr(4, 440, 0)
    ));
    let a1 = xa_r5x_jdec_blk_huff(a0b);
    let a2 = xa_asm(
        a1,
        cmp_ri(14, 0),
        jcc("ne", "Lr5j_di_full"),
        mov_rm(0, 4, 568),
        add_ri(0, 4),
        sar_ri(0, 3),
        add_ri(0, 128),
        xor_rr(2, 2),
        cmp_ri(0, 0),
        cmovcc("l", 0, 2),
        mov_ri(2, 255),
        cmp_ri(0, 255),
        cmovcc("g", 0, 2),
        mov_rm(7, 4, 528),
        mov_rm(6, 4, 536),
        mov_rm(9, 4, 368),
        cmp_ri(9, 1),
        jcc("ne", "Lr5j_di_dc2"),
        mov_mr8(7, 0, 0),
        jmp("Lr5j_db_next"),
        label("Lr5j_di_dc2"),
        mov_rr(1, 0),
        shl_ri(1, 8),
        or_rr(0, 1),
        cmp_ri(9, 2),
        jcc("ne", "Lr5j_di_dc4"),
        mov_mr16(7, 0, 0),
        add_rr(7, 6),
        mov_mr16(7, 0, 0),
        jmp("Lr5j_db_next"),
        label("Lr5j_di_dc4"),
        mov_rr(1, 0),
        shl_ri(1, 16),
        or_rr(0, 1),
        cmp_ri(9, 4),
        jcc("ne", "Lr5j_di_dc8"),
        mov_mr32(7, 0, 0),
        add_rr(7, 6),
        mov_mr32(7, 0, 0),
        add_rr(7, 6),
        mov_mr32(7, 0, 0),
        add_rr(7, 6),
        mov_mr32(7, 0, 0),
        jmp("Lr5j_db_next"),
        label("Lr5j_di_dc8"),
        mov_rr(1, 0),
        shl_ri(1, 32),
        or_rr(0, 1),
        label("Lr5j_di_dclp"),
        mov_mr(7, 0, 0),
        add_rr(7, 6),
        sub_ri(9, 1),
        jcc("ne", "Lr5j_di_dclp"),
        jmp("Lr5j_db_next"),
        label("Lr5j_di_full"),
        mov_rm(0, 4, 568),
        cmp_ri(0, -1024),
        jcc("l", "Lr5j_dec_rb"),
        cmp_ri(0, 1023),
        jcc("g", "Lr5j_dec_rb"),
        mov_rm(7, 4, 528),
        mov_rm(6, 4, 536),
        mov_rm(9, 4, 368),
        cmp_ri(9, 4),
        jcc("e", "Lr5j_di_4x4"),
        cmp_ri(9, 2),
        jcc("e", "Lr5j_di_2x2")
    );
    let a3 = xa_r5x_idct2x2_inreg(xa_asm(
        xa_r5x_idct4x4_inreg(xa_asm(xa_r5x_idct_2d_inreg(a2, 576, 7, 6), jmp("Lr5j_db_next"), label("Lr5j_di_4x4")), 256, 7, 6),
        jmp("Lr5j_db_next"),
        label("Lr5j_di_2x2")
    ), 256, 7, 6);
    let a5 = xa_asm(
        a3,
        label("Lr5j_db_next"),
        mov_rm(9, 4, 376),
        mov_ri(0, 6),
        cmp_ri(9, 4),
        jcc("b", "Lr5j_db_n2"),
        mov_ri(0, 3),
        cmp_ri(9, 5),
        jcc("ne", "Lr5j_db_n1"),
        mov_ri(0, 4),
        jmp("Lr5j_db_n2"),
        label("Lr5j_db_n1"),
        cmp_ri(9, 6),
        jcc("ne", "Lr5j_db_n2"),
        mov_ri(0, 1),
        label("Lr5j_db_n2"),
        mov_rm(7, 4, 440),
        add_ri(7, 1),
        mov_mr(4, 440, 7),
        cmp_rr(7, 0),
        jcc("b", "Lr5j_db_lp"),
        mov_rm(0, 4, 432),
        add_ri(0, 1),
        mov_mr(4, 432, 0),
        jmp("Lr5j_dm_lp"),
        label("Lr5j_dec_rb"),
        mov_rm(3, 4, 448),
        mov_rm(12, 4, 456),
        mov_rm(13, 4, 464),
        mov_rm(0, 4, 472),
        mov_mr(4, 496, 0),
        mov_rm(0, 4, 480),
        mov_mr(4, 504, 0),
        mov_rm(0, 4, 488),
        mov_mr(4, 512, 0),
        mov_ri(7, 1),
        jmp("Lr5j_dec_fin"),
        label("Lr5j_dec_ok"),
        xor_rr(7, 7),
        label("Lr5j_dec_fin"),
        cmp_ri(13, 0),
        jcc("ne", "Lr5j_ou_sh"),
        xor_rr(12, 12),
        jmp("Lr5j_ou_dn"),
        label("Lr5j_ou_sh"),
        mov_ri(1, 64),
        sub_rr(1, 13),
        shr_rcl(12),
        label("Lr5j_ou_dn"),
        mov_rm(8, 4, 416),
        mov_rm(2, 4, 392),
        sub_rr(3, 2),
        mov_mr(8, 0, 3),
        mov_mr(8, 8, 12),
        mov_mr(8, 16, 13),
        mov_rm(0, 4, 496),
        mov_mr(8, 24, 0),
        mov_rm(0, 4, 504),
        mov_mr(8, 32, 0),
        mov_rm(0, 4, 512),
        mov_mr(8, 40, 0),
        mov_rm(0, 4, 432),
        mov_mr(8, 48, 0),
        mov_mr(8, 56, 7),
        vzeroupper(),
        add_ri(4, 640),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a5
}

/// Emit 15-diagonal pure-VEX in-register 8x8 i16 INVERSE Zigzag: loads dq_zz[0..63] from [rsp+base .. base+127]
/// (requires 16B readable padding before base and after base+127) -> natural 8x8 rows in xmm0..xmm7!
/// Zero scalar scatter loop, zero [rsp+0..127] writes, zero store-forwarding stall!
// local
fn xa_r5x_izz16_load(acc: Val, base: Val, rev_off: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(acc, 1, 0, 2, 111, 0, 4, base), 1, 0, 2, 111, 8, 4, (base + 70)), 3, 0, 0, 0, 15, 0, 8, 2);
    let a1 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a0, 1, 0, 2, 111, 1, 4, (base + 86)), 1, 0, 2, 111, 8, 4, (base - 10)), 3, 0, 0, 1, 15, 1, 8, 12);
    let a2 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a1, 1, 0, 2, 111, 2, 4, (base + 6)), 1, 0, 2, 111, 8, 4, (base + 92)), 3, 0, 0, 2, 15, 2, 8, 6);
    let a3 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a2, 1, 0, 2, 111, 3, 4, (base + 108)), 1, 0, 2, 111, 8, 4, (base + 4)), 3, 0, 0, 3, 15, 3, 8, 8);
    let a4 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a3, 1, 0, 2, 111, 4, 4, (base + 20)), 1, 0, 2, 111, 8, 4, (base + 106)), 3, 0, 0, 4, 15, 4, 8, 10);
    let a5 = xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a4, 1, 0, 2, 111, 5, 4, (base + 122)), 1, 0, 2, 111, 8, 4, (base + 26)), 3, 0, 0, 5, 15, 5, 8, 4);
    let a6 = xa_r5x_vmem(xa_r5x_vex(xa_r5x_vmem(xa_r5x_vmem(a5, 1, 0, 2, 111, 6, 4, (base + 42)), 1, 0, 2, 111, 8, 4, (base + 112)), 3, 0, 0, 6, 15, 6, 8, 14), 1, 0, 2, 111, 7, 4, (base + 56));
    let a7 = xa_r5x_tr8x8_reg(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vmem(a6, 1, 0, 2, 111, 15, 4, rev_off), 2, 0, 0, 0, 0, 0, 15, -1), 2, 0, 0, 2, 0, 2, 15, -1), 2, 0, 0, 4, 0, 4, 15, -1), 2, 0, 0, 6, 0, 6, 15, -1));
    xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a7, 3, 0, 0, 2, 15, 1, 2, 2), 3, 0, 0, 4, 15, 2, 4, 4), 3, 0, 0, 6, 15, 3, 6, 6), 3, 0, 0, 8, 15, 4, 8, 8), 3, 0, 0, 9, 15, 5, 9, 10), 3, 0, 0, 10, 15, 6, 10, 12), 3, 0, 0, 11, 15, 7, 11, 14)
}

/// Emit flt 15 bpp=8 (Batched Progressive Strip Dequant + 15-diag In-Reg Inverse Zigzag + Pure-VEX AVX2 IDCT).
/// Entry: r11=bw, rsi=dp(strip u8), rdx=rp(coef u8 at by0), rcx=pp(qzz: [0..127]=s16 q[64], [128..191]=u8 zz[64]), r8=nblk_rows.
// local
fn xa_r5x_jpeg_prog_idct_onto(acc: Val) -> Val {
    let a0 = xa_r5x_st32s(xa_asm(
        acc,
        label("Lr5j_prog_idct"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 640),
        mov_mr(4, 384, 6),
        mov_mr(4, 392, 2),
        mov_rr(15, 1),
        mov_mr(4, 400, 11),
        mov_mr(4, 408, 8),
        shl_ri(11, 3),
        mov_mr(4, 416, 11)
    ), 0, 544, vec![
        218894094,
        151522058,
        84150022,
        16777986,
        0,
        0,
        0,
        0,
        xa_r5x_p16(8192, 8192),
        xa_r5x_p16(8192, -8192),
        xa_r5x_p16(4433, -10704),
        xa_r5x_p16(10703, 4433),
        xa_r5x_p16(-11363, 9633),
        xa_r5x_p16(-6436, 2260),
        xa_r5x_p16(9633, 2261),
        xa_r5x_p16(-11362, 6437),
        xa_r5x_p16(-6436, -11362),
        xa_r5x_p16(-2259, 9633),
        xa_r5x_p16(2260, 6437),
        xa_r5x_p16(9633, 11363),
        1024,
        131072
    ]);
    let a1 = xa_asm(
        a0,
        xor_rr(12, 12),
        label("Lr5jpi_by"),
        mov_rm(0, 4, 408),
        cmp_rr(12, 0),
        jcc("ae", "Lr5jpi_done"),
        xor_rr(13, 13),
        label("Lr5jpi_bx"),
        mov_rm(0, 4, 400),
        cmp_rr(13, 0),
        jcc("ae", "Lr5jpi_by_nx"),
        mov_rr(3, 12),
        imul_rr(3, 0),
        add_rr(3, 13),
        shl_ri(3, 7),
        mov_rm(6, 4, 392),
        add_rr(3, 6),
        mov_rr(14, 12),
        shl_ri(14, 3),
        mov_rm(6, 4, 416),
        imul_rr(14, 6),
        mov_rr(6, 13),
        shl_ri(6, 3),
        add_rr(14, 6),
        mov_rm(6, 4, 384),
        add_rr(14, 6),
        vmovdqu_ym(0, 3, 0),
        vmovdqu_ym(1, 3, 32),
        vmovdqu_ym(2, 3, 64),
        vmovdqu_ym(3, 3, 96)
    );
    let a2 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 1, 1, 235, 4, 2, -1), 1, 0, 1, 4, 235, 4, 3, -1), 1, 0, 1, 5, 239, 5, 5, -1), 1, 0, 1, 4, 117, 4, 5, -1), 1, 0, 1, 0, 215, 0, 4, -1), 1, 0, 1, 0, 117, 6, 5, -1),
        movsx_rr(32, 0, 0),
        cmp_ri(0, -1),
        jcc("ne", "Lr5jpi_full")
    );
    let a3 = xa_asm(
        xa_r5x_vex(a2, 1, 0, 1, 0, 215, 0, 6, -1),
        or_ri(0, 3),
        movsx_rr(32, 0, 0),
        cmp_ri(0, -1),
        jcc("ne", "Lr5jpi_full"),
        mov_rr(11, 3)
    );
    let a4 = xa_asm(xa_r5x_raw(a3, vec![73, 15, 191, 3]), mov_rr(11, 15));
    let a5 = xa_asm(
        xa_r5x_raw(a4, vec![73, 15, 191, 19]),
        imul_rr(0, 2),
        add_ri(0, 4),
        sar_ri(0, 3),
        add_ri(0, 128),
        xor_rr(2, 2),
        cmp_ri(0, 0),
        cmovcc("l", 0, 2),
        mov_ri(2, 255),
        cmp_ri(0, 255),
        cmovcc("g", 0, 2),
        mov_rr(1, 0),
        shl_ri(1, 8),
        or_rr(0, 1),
        mov_rr(1, 0),
        shl_ri(1, 16),
        or_rr(0, 1),
        mov_rr(1, 0),
        shl_ri(1, 32),
        or_rr(0, 1),
        mov_rm(6, 4, 416),
        mov_ri(9, 8),
        label("Lr5jpi_dclp"),
        mov_mr(14, 0, 0),
        add_rr(14, 6),
        sub_ri(9, 1),
        jcc("ne", "Lr5jpi_dclp"),
        jmp("Lr5jpi_bx_nx"),
        label("Lr5jpi_full"),
        vmovdqu_ym(4, 15, 0),
        vmovdqu_ym(5, 15, 32),
        vmovdqu_ym(6, 15, 64),
        vmovdqu_ym(7, 15, 96)
    );
    let a6 = xa_asm(
        xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 0, 213, 0, 4, -1), 1, 0, 1, 1, 213, 1, 5, -1), 1, 0, 1, 2, 213, 2, 6, -1), 1, 0, 1, 3, 213, 3, 7, -1),
        vmovdqu_my(4, 128, 0),
        vmovdqu_my(4, 160, 1),
        vmovdqu_my(4, 192, 2),
        vmovdqu_my(4, 224, 3)
    );
    let a14 = xa_asm(
        xa_r5x_idct_2d_inreg_regs(xa_asm(xa_r5x_izz16_load(a6, 128, 544), mov_rm(6, 4, 416)), 576, 14, 6),
        label("Lr5jpi_bx_nx"),
        add_ri(13, 1),
        jmp("Lr5jpi_bx"),
        label("Lr5jpi_by_nx"),
        add_ri(12, 1),
        jmp("Lr5jpi_by"),
        label("Lr5jpi_done"),
        vzeroupper(),
        add_ri(4, 640),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a14
}

/// Emit `rt_r5_png_unfilter_hw(rdi=fbm, rsi=dp, rdx=rp, rcx=pp, r8=rb) -> rax=done`.
// local
fn xa_r5x_png_unfilter_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r5_png_unfilter_hw"),
        mov_rr(11, 7),
        shr_ri(11, 8),
        mov_rr(9, 7),
        shr_ri(9, 4),
        and_ri(9, 15),
        and_ri(7, 15),
        cmp_ri(7, 13),
        jcc("e", "Lr5p_inf"),
        cmp_ri(7, 14),
        jcc("e", "Lr5j_emit"),
        cmp_ri(7, 15),
        jcc("ne", "Lr5p_nf15"),
        cmp_ri(9, 3),
        jcc("e", "Lr5w_vp8l_dec"),
        cmp_ri(9, 6),
        jcc("e", "Lr5j_prog_ac"),
        cmp_ri(9, 7),
        jcc("e", "Lr5j_prog_ac"),
        cmp_ri(9, 8),
        jcc("e", "Lr5j_prog_idct"),
        cmp_ri(9, 9),
        jcc("e", "Lr5j_prog_dc"),
        cmp_ri(9, 10),
        jcc("e", "Lr5j_prog_safe"),
        cmp_ri(9, 2),
        jcc("e", "Lr5j_dec_row"),
        jmp("Lr5j_enc_row"),
        label("Lr5p_nf15"),
        cmp_ri(7, 7),
        jcc("e", "Lr5p_pal8_rgb"),
        cmp_ri(7, 8),
        jcc("e", "Lr5p_pal8_rgba"),
        cmp_ri(7, 9),
        jcc("e", "Lr5c_ycc"),
        cmp_ri(7, 10),
        jcc("e", "Lr5c_ycc"),
        cmp_ri(7, 11),
        jcc("e", "Lr5c_rgb420"),
        cmp_ri(7, 12),
        jcc("e", "Lr5p_i32u8"),
        cmp_ri(7, 2),
        jcc("e", 1),
        cmp_ri(9, 1),
        jcc("e", 22),
        cmp_ri(8, 4),
        jcc("b", 28),
        cmp_ri(9, 2),
        jcc("e", 21),
        cmp_ri(9, 3),
        jcc("e", 21),
        cmp_ri(9, 4),
        jcc("ne", 28),
        label(21),
        cmp_ri(7, 1),
        jcc("e", 16),
        cmp_ri(7, 6),
        jcc("e", 16),
        cmp_ri(9, 4),
        jcc("e", 19),
        mov_rr(0, 11),
        and_ri(0, 16),
        cmp_ri(0, 0),
        jcc("e", 28),
        label(19),
        cmp_ri(7, 4),
        jcc("e", 17),
        cmp_ri(7, 3),
        jcc("e", 9),
        cmp_ri(7, 5),
        jcc("e", 13),
        jmp(28),
        label(16),
        cmp_ri(9, 2),
        jcc("e", 25),
        cmp_ri(9, 4),
        jcc("e", 7),
        mov_rr(0, 11),
        and_ri(0, 16),
        cmp_ri(0, 0),
        jcc("e", 28),
        jmp(5)
    );
    let a1 = xa_r5x_jpeg_prog_safe_onto(xa_r5x_jpeg_prog_idct_onto(xa_r5x_jpeg_prog_dc_onto(xa_r5x_jpeg_prog_ac_onto(xa_r5x_vp8l_dec_onto(xa_r5x_jpeg_dec_row_onto(xa_r5x_jpeg_enc_row_onto(xa_r5x_jpeg_emit_onto(xa_r5x_inflate_onto(xa_r5x_color_rgb420_onto(xa_r5x_color_ycc_onto(xa_r5x_png_ext_onto(xa_r5x_png_bpp12_onto(xa_r5x_png_paeth_onto(xa_r5x_png_sub_avg_onto(xa_r5x_png_up_onto(a0))))))))))))))));
    reverse(xa_asm(a1, label(28), xor_rr(0, 0), label(29), ret()))
}

/// Emit VP8L op 0 (SubtractGreen): AVX2 8px/iter (label 2) or SSSE3 4px/iter (label 3).
// local
fn xa_r5x_vp8l_green_onto(acc: Val) -> Val {
    let a0 = xa_r5x_ld128(xa_asm(acc, label(1)), 2, 0, 0, vec![2147581953, 2147844101, 2148106249, 2148368397]);
    let a1 = xa_asm(
        a0,
        cmp_ri(8, 2),
        jcc("ne", 3),
        cmp_ri(1, 8),
        jcc("b", 3),
        mov_rr(9, 1),
        and_ri(9, -8),
        mov_rr(0, 9)
    );
    let a2 = xa_asm(xa_r5x_vex(a1, 3, 0, 1, 2, 56, 2, 2, 1), label(2), vmovdqu_ym(0, 6, 0));
    let a3 = xa_r5x_vex(xa_r5x_vex(a2, 2, 0, 1, 0, 0, 1, 2, -1), 1, 0, 1, 0, 252, 0, 1, -1);
    let a4 = xa_asm(
        a3,
        vmovdqu_my(6, 0, 0),
        add_ri(6, 32),
        sub_ri(9, 8),
        jcc("ne", 2),
        vzeroupper(),
        jmp(29),
        label(3),
        cmp_ri(1, 4),
        jcc("b", 28),
        mov_rr(9, 1),
        and_ri(9, -4),
        mov_rr(0, 9),
        label(4),
        movdqu_xm(0, 6, 0),
        movdqa_xx(1, 0)
    );
    let a5 = xa_r5x_sse2(xa_r5x_sse38(a4, 0, 1, 2), 252, 0, 1);
    xa_asm(a5, movdqu_mx(6, 0, 0), add_ri(6, 16), sub_ri(9, 4), jcc("ne", 4), jmp(29))
}

/// Emit VP8L parallel vector ops {2, 3, 4} (direct paddb) and {8, 9} (floor avg + paddb) at 4px/iter SSE2.
// local
fn xa_r5x_vp8l_vec_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(5),
        cmp_ri(1, 4),
        jcc("b", 28),
        mov_rr(9, 1),
        and_ri(9, -4),
        mov_rr(0, 9),
        label(6),
        movdqu_xm(0, 6, 0),
        movdqu_xm(1, 2, 0)
    );
    let a1 = xa_asm(
        xa_r5x_sse2(a0, 252, 0, 1),
        movdqu_mx(6, 0, 0),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(9, 4),
        jcc("ne", 6),
        jmp(29)
    );
    let a2 = xa_r5x_splat32(xa_asm(a1, label(7), cmp_ri(1, 4), jcc("b", 28), mov_rr(9, 1), and_ri(9, -4), mov_rr(0, 9)), 3, 10, 16843009);
    let a3 = xa_asm(a2, label(8), movdqu_xm(0, 2, 0), movdqu_xm(1, 2, 4), movdqa_xx(2, 0));
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a3, 224, 2, 1), 239, 0, 1), 219, 0, 3), 248, 2, 0);
    let a5 = xa_r5x_sse2(xa_asm(a4, movdqu_xm(4, 6, 0)), 252, 4, 2);
    xa_asm(a5, movdqu_mx(6, 0, 4), add_ri(6, 16), add_ri(2, 16), sub_ri(9, 4), jcc("ne", 8), jmp(29))
}

/// Emit VP8L serial Mode 11 (Select, psadbw + cmovge, ties -> T), Mode 1 (L), and Mode 7 (avg(L, T)).
// local
fn xa_r5x_vp8l_serial_onto(acc: Val) -> Val {
    let a0 = xa_r5x_movd_xm(xa_asm(acc, label(11), mov_rr(0, 1)), 0, 6, -4);
    let a1 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a0, label(12)), 1, 2, 0), 2, 2, 4), 3, 6, 0);
    let a2 = xa_r5x_sse2(xa_asm(xa_r5x_sse2(xa_asm(a1, movdqa_xx(4, 2)), 246, 4, 1), movdqa_xx(5, 0)), 246, 5, 1);
    let a3 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a2, 126, 4, 9), 126, 5, 10), 126, 0, 11), 126, 2, 8);
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_asm(a3, cmp_rr(9, 10), cmovcc("ge", 11, 8)), 110, 0, 11), 252, 0, 3);
    let a5 = xa_asm(
        xa_r5x_movd_mx(a4, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 12),
        jmp(29)
    );
    let a6 = xa_r5x_movd_xm(xa_asm(a5, label(13), mov_rr(0, 1)), 0, 6, -4);
    let a7 = xa_r5x_movd_mx(xa_r5x_sse2(xa_r5x_movd_xm(xa_asm(a6, label(14)), 1, 6, 0), 252, 0, 1), 6, 0, 0);
    let a8 = xa_asm(a7, add_ri(6, 4), sub_ri(1, 1), jcc("ne", 14), jmp(29));
    let a9 = xa_r5x_movd_xm(xa_r5x_splat32(xa_asm(a8, label(15), mov_rr(0, 1)), 3, 9, 16843009), 0, 6, -4);
    let a10 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a9, label(16)), 1, 2, 4), 4, 6, 0);
    let a11 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a10, movdqa_xx(2, 0)), 224, 2, 1), 239, 0, 1), 219, 0, 3), 248, 2, 0);
    let a12 = xa_r5x_movd_mx(xa_r5x_sse2(xa_asm(a11, movdqa_xx(0, 2)), 252, 0, 4), 6, 0, 0);
    xa_asm(a12, add_ri(6, 4), add_ri(2, 4), sub_ri(1, 1), jcc("ne", 16), jmp(29))
}

/// Emit VP8L remaining serial modes 5, 6, 10 (exact floor ~pavgb(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
// local
fn xa_r5x_vp8l_ext_onto(acc: Val) -> Val {
    let a0 = xa_r5x_movd_xm(xa_r5x_sse2(xa_asm(acc, label(9), mov_rr(0, 1)), 116, 7, 7), 0, 6, -4);
    let a1 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a0, label(10)), 1, 2, 8), 2, 2, 4), 3, 6, 0);
    let a2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a1, 239, 0, 7), 239, 1, 7), 239, 2, 7), 224, 0, 1), 224, 0, 2), 239, 0, 7), 252, 0, 3);
    let a3 = xa_asm(
        xa_r5x_movd_mx(a2, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 10),
        jmp(29)
    );
    let a4 = xa_r5x_movd_xm(xa_r5x_sse2(xa_asm(a3, label(17), mov_rr(0, 1)), 116, 7, 7), 0, 6, -4);
    let a5 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a4, label(18)), 1, 2, 0), 3, 6, 0);
    let a6 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a5, 239, 0, 7), 239, 1, 7), 224, 0, 1), 239, 0, 7), 252, 0, 3);
    let a7 = xa_asm(
        xa_r5x_movd_mx(a6, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 18),
        jmp(29)
    );
    let a8 = xa_r5x_movd_xm(xa_r5x_sse2(xa_asm(a7, label(19), mov_rr(0, 1)), 116, 7, 7), 0, 6, -4);
    let a9 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a8, label(23)), 1, 2, 0), 2, 2, 4), 4, 2, 8), 3, 6, 0);
    let a10 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a9, 239, 0, 7), 239, 1, 7), 239, 2, 7), 239, 4, 7), 224, 0, 1), 224, 2, 4), 224, 0, 2), 239, 0, 7), 252, 0, 3);
    let a11 = xa_asm(
        xa_r5x_movd_mx(a10, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 23),
        jmp(29)
    );
    let a12 = xa_r5x_movd_xm(xa_asm(a11, label(24), mov_rr(0, 1), pxor_xx(7, 7)), 0, 6, -4);
    let a13 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a12, label(25)), 1, 2, 0), 2, 2, 4), 3, 6, 0);
    let a14 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a13, 96, 0, 7), 96, 1, 7), 96, 2, 7), 253, 0, 2), 249, 0, 1), 103, 0, 0), 252, 0, 3);
    let a15 = xa_asm(
        xa_r5x_movd_mx(a14, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 25),
        jmp(29)
    );
    let a16 = xa_r5x_movd_xm(xa_asm(a15, label(26), mov_rr(0, 1), pxor_xx(7, 7)), 0, 6, -4);
    let a17 = xa_r5x_movd_xm(xa_r5x_movd_xm(xa_r5x_movd_xm(xa_asm(a16, label(27)), 1, 2, 0), 2, 2, 4), 3, 6, 0);
    let a18 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a17, 96, 0, 7), 96, 1, 7), 96, 2, 7), 253, 0, 2), 113, 2, 0, 1);
    let a19 = xa_r5x_sse_imm(xa_asm(xa_r5x_sse2(xa_asm(a18, movdqa_xx(4, 0)), 249, 4, 1), movdqa_xx(5, 4)), 113, 2, 5, 15);
    let a20 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse2(a19, 253, 4, 5), 113, 4, 4, 1), 253, 0, 4), 103, 0, 0), 252, 0, 3);
    xa_asm(
        xa_r5x_movd_mx(a20, 6, 0, 0),
        add_ri(6, 4),
        add_ri(2, 4),
        sub_ri(1, 1),
        jcc("ne", 27),
        jmp(29)
    )
}

/// Splat signed byte [rdx + disp] into even 16-bit lanes of xmm (odd 16-bit lanes = 0).
// local
fn xa_r5x_splat_s8e(acc: Val, xmm: Val, disp: Val) -> Val {
    xa_asm(
        xa_r5x_sse2(xa_asm(acc, movzx_rm8(0, 2, disp), shl_ri(0, 56), sar_ri(0, 56), and_ri(0, 65535)), 110, xmm, 0),
        pshufd_xxi(xmm, xmm, 0)
    )
}

/// Emit VP8L op 14 (Cross-Color Transform): AVX2 8px/iter or SSE2 4px/iter on LE 0xAARRGGBB i32-vec.
// local
fn xa_r5x_vp8l_cc_onto(acc: Val) -> Val {
    let a0 = xa_r5x_splat32(xa_r5x_splat32(xa_r5x_splat_s8e(xa_r5x_splat_s8e(xa_r5x_splat_s8e(xa_asm(acc, label("Lr5v_cc"), cmp_ri(1, 4), jcc("b", 28)), 3, 0), 4, 1), 5, 2), 6, 0, 16711680), 7, 0, 255);
    let a1 = xa_asm(
        a0,
        cmp_ri(8, 2),
        jcc("ne", "Lr5v_cc_sse"),
        cmp_ri(1, 8),
        jcc("b", "Lr5v_cc_sse"),
        mov_rr(9, 1),
        and_ri(9, -8),
        mov_rr(0, 9)
    );
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 3, 0, 1, 3, 56, 3, 3, 1), 3, 0, 1, 4, 56, 4, 4, 1), 3, 0, 1, 5, 56, 5, 5, 1), 3, 0, 1, 6, 56, 6, 6, 1), 3, 0, 1, 7, 56, 7, 7, 1);
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(a2, label("Lr5v_cc_avx"), vmovdqu_ym(0, 6, 0)), 1, 0, 1, 1, 113, 4, 0, 8), 1, 0, 1, 1, 213, 2, 3, -1), 1, 0, 1, 2, 113, 4, 2, 5), 1, 0, 1, 2, 114, 6, 2, 16), 1, 0, 1, 2, 219, 2, 6, -1), 1, 0, 1, 0, 252, 0, 2, -1);
    let a4 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 1, 1, 213, 1, 4, -1), 1, 0, 1, 1, 113, 4, 1, 5), 1, 0, 1, 2, 113, 6, 0, 8), 1, 0, 1, 2, 113, 4, 2, 8), 1, 0, 1, 2, 114, 2, 2, 16), 1, 0, 1, 2, 213, 2, 5, -1), 1, 0, 1, 2, 113, 4, 2, 5), 1, 0, 1, 1, 253, 1, 2, -1), 1, 0, 1, 1, 219, 1, 7, -1), 1, 0, 1, 0, 252, 0, 1, -1);
    let a5 = xa_asm(
        a4,
        vmovdqu_my(6, 0, 0),
        add_ri(6, 32),
        sub_ri(9, 8),
        jcc("ne", "Lr5v_cc_avx"),
        vzeroupper(),
        jmp(29),
        label("Lr5v_cc_sse"),
        mov_rr(9, 1),
        and_ri(9, -4),
        mov_rr(0, 9),
        label("Lr5v_cc_slp"),
        movdqu_xm(0, 6, 0),
        movdqa_xx(1, 0)
    );
    let a6 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_asm(xa_r5x_sse_imm(a5, 113, 4, 1, 8), movdqa_xx(2, 1)), 213, 2, 3), 113, 4, 2, 5), 114, 6, 2, 16), 219, 2, 6), 252, 0, 2);
    let a7 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_asm(xa_r5x_sse_imm(xa_r5x_sse2(a6, 213, 1, 4), 113, 4, 1, 5), movdqa_xx(2, 0)), 113, 6, 2, 8), 113, 4, 2, 8), 114, 2, 2, 16), 213, 2, 5), 113, 4, 2, 5), 253, 1, 2), 219, 1, 7), 252, 0, 1);
    xa_asm(a7, movdqu_mx(6, 0, 0), add_ri(6, 16), sub_ri(9, 4), jcc("ne", "Lr5v_cc_slp"), jmp(29))
}

/// Emit `rt_r5_vp8l_xform_hw(rdi=opm, rsi=dp, rdx=pp, rcx=px) -> rax=done`.
// local
fn xa_r5x_vp8l_xform_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r5_vp8l_xform_hw"),
        sub_ri(4, 24),
        mov_rr(8, 7),
        shr_ri(8, 8),
        and_ri(7, 255),
        cmp_ri(7, 0),
        jcc("e", 1),
        cmp_ri(7, 14),
        jcc("e", "Lr5v_cc"),
        cmp_ri(7, 11),
        jcc("e", 11),
        cmp_ri(7, 1),
        jcc("e", 13),
        cmp_ri(7, 7),
        jcc("e", 15),
        cmp_ri(7, 5),
        jcc("e", 9),
        cmp_ri(7, 6),
        jcc("e", 17),
        cmp_ri(7, 10),
        jcc("e", 19),
        cmp_ri(7, 12),
        jcc("e", 24),
        cmp_ri(7, 13),
        jcc("e", 26),
        cmp_ri(7, 2),
        jcc("e", 20),
        cmp_ri(7, 3),
        jcc("e", 21),
        cmp_ri(7, 4),
        jcc("e", 5),
        cmp_ri(7, 8),
        jcc("e", 7),
        cmp_ri(7, 9),
        jcc("e", 22),
        jmp(28),
        label(20),
        add_ri(2, 4),
        jmp(5),
        label(21),
        add_ri(2, 8),
        jmp(5),
        label(22),
        add_ri(2, 4),
        jmp(7)
    );
    let a1 = xa_r5x_vp8l_cc_onto(xa_r5x_vp8l_ext_onto(xa_r5x_vp8l_serial_onto(xa_r5x_vp8l_vec_onto(xa_r5x_vp8l_green_onto(a0)))));
    reverse(xa_asm(a1, label(28), xor_rr(0, 0), label(29), add_ri(4, 24), ret()))
}

/// Transpose 8x8 i16 in memory [rsp + src_off .. +127] into [rsp + dst_off .. +127] (clobbers xmm0..xmm15).
/// Loads rows 0..7 -> xmm0..7, runs 3-stage punpck{l,h}{wd,dq,qdq}, stores cols 0..7.
// local
fn xa_r5x_tr8x8_i16(acc: Val, src_off: Val, dst_off: Val) -> Val {
    let a0 = xa_asm(
        acc,
        movdqu_xm(0, 4, src_off),
        movdqu_xm(1, 4, (src_off + 16)),
        movdqu_xm(2, 4, (src_off + 32)),
        movdqu_xm(3, 4, (src_off + 48)),
        movdqu_xm(4, 4, (src_off + 64)),
        movdqu_xm(5, 4, (src_off + 80)),
        movdqu_xm(6, 4, (src_off + 96)),
        movdqu_xm(7, 4, (src_off + 112)),
        movdqa_xx(8, 0),
        movdqa_xx(9, 2),
        movdqa_xx(10, 4),
        movdqa_xx(11, 6)
    );
    let a1 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a0, 97, 0, 1), 105, 8, 1), 97, 2, 3), 105, 9, 3), 97, 4, 5), 105, 10, 5), 97, 6, 7), 105, 11, 7);
    let a2 = xa_asm(
        a1,
        movdqa_xx(1, 0),
        movdqa_xx(3, 0),
        movdqa_xx(5, 8),
        movdqa_xx(7, 8),
        movdqa_xx(12, 4),
        movdqa_xx(13, 4),
        movdqa_xx(14, 10),
        movdqa_xx(15, 10)
    );
    let a3 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a2, 98, 1, 2), 106, 3, 2), 98, 5, 9), 106, 7, 9), 98, 12, 6), 106, 13, 6), 98, 14, 11), 106, 15, 11);
    let a4 = xa_asm(
        a3,
        movdqa_xx(0, 1),
        movdqa_xx(2, 1),
        movdqa_xx(4, 3),
        movdqa_xx(6, 3),
        movdqa_xx(8, 5),
        movdqa_xx(9, 5),
        movdqa_xx(10, 7),
        movdqa_xx(11, 7)
    );
    let a5 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a4, 108, 0, 12), 109, 2, 12), 108, 4, 13), 109, 6, 13), 108, 8, 14), 109, 9, 14), 108, 10, 15), 109, 11, 15);
    xa_asm(
        a5,
        movdqu_mx(4, dst_off, 0),
        movdqu_mx(4, (dst_off + 16), 2),
        movdqu_mx(4, (dst_off + 32), 4),
        movdqu_mx(4, (dst_off + 48), 6),
        movdqu_mx(4, (dst_off + 64), 8),
        movdqu_mx(4, (dst_off + 80), 9),
        movdqu_mx(4, (dst_off + 96), 10),
        movdqu_mx(4, (dst_off + 112), 11)
    )
}

/// Pack two signed 16-bit constants (a, b) into one 32-bit word for pmaddwd splat.
pub fn xa_r5x_p16(a: Val, b: Val) -> Val {
    (al_mod((a + 65536), 65536) + (al_mod((b + 65536), 65536) * 65536))
}

/// Compute one 4-col pmaddwd pair: dst = pmaddwd(pA, splat(cA)) + pmaddwd(pB, splat(cB)) (uses xmm14, xmm15).
// local
fn xa_r5x_dot4(acc: Val, dst: Val, pa: Val, ca: Val, pb: Val, cb: Val) -> Val {
    let a0 = xa_r5x_splat32(acc, 14, 0, ca);
    let a1 = xa_r5x_sse2(a0, 245, 14, pa);
    let a2 = xa_r5x_splat32(a1, 15, 0, cb);
    let a3 = xa_r5x_sse2(a2, 245, 15, pb);
    xa_r5x_sse2(xa_asm(a3, movdqa_xx(dst, 14)), 254, dst, 15)
}

/// Emit one 4-column IDCT 1D core (Pass 1 when pass2-p=nil, Pass 2 when pass2-p=t) on 4 cols (lo or hi).
/// Reads 8 rows from [rsp + in-off + r*16]; writes 8 rows of 4 i32s to [rsp + out-off + r*32 + half*16].
/// ZERO 16-bit pre-adds: every pmaddwd uses raw i16 inputs (provably overflow-free for |c|<=1024 and |w_r|<=30607).
// local
fn xa_r5x_idct_4col(acc: Val, in_off: Val, out_off: Val, hi_p: Val, bias: Val, shift: Val) -> Val {
    let upk = (if al_truthy(&(hi_p)) { 105 } else { 97 });
    let hoff = (if al_truthy(&(hi_p)) { 16 } else { 0 });
    let a0 = xa_asm(
        acc,
        movdqu_xm(0, 4, in_off),
        movdqu_xm(4, 4, (in_off + 64)),
        movdqu_xm(1, 4, (in_off + 32)),
        movdqu_xm(5, 4, (in_off + 96)),
        movdqu_xm(2, 4, (in_off + 112)),
        movdqu_xm(6, 4, (in_off + 80)),
        movdqu_xm(3, 4, (in_off + 48)),
        movdqu_xm(7, 4, (in_off + 16))
    );
    let a1 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a0, upk, 0, 4), upk, 1, 5), upk, 2, 6), upk, 3, 7);
    let a2 = xa_r5x_sse2(xa_r5x_splat32(a1, 4, 0, xa_r5x_p16(8192, 8192)), 245, 4, 0);
    let a3 = xa_r5x_sse2(xa_r5x_splat32(a2, 5, 0, xa_r5x_p16(8192, -8192)), 245, 5, 0);
    let a4 = xa_r5x_sse2(xa_r5x_splat32(a3, 6, 0, xa_r5x_p16(4433, -10704)), 245, 6, 1);
    let a5 = xa_r5x_sse2(xa_r5x_splat32(a4, 7, 0, xa_r5x_p16(10703, 4433)), 245, 7, 1);
    let a6 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a5, movdqa_xx(8, 4), movdqa_xx(9, 4), movdqa_xx(10, 5), movdqa_xx(11, 5)), 254, 8, 7), 250, 9, 7), 254, 10, 6), 250, 11, 6);
    let a7 = xa_r5x_dot4(a6, 4, 2, xa_r5x_p16(-11363, 9633), 3, xa_r5x_p16(-6436, 2260));
    let a8 = xa_r5x_dot4(a7, 5, 2, xa_r5x_p16(9633, 2261), 3, xa_r5x_p16(-11362, 6437));
    let a9 = xa_r5x_dot4(a8, 6, 2, xa_r5x_p16(-6436, -11362), 3, xa_r5x_p16(-2259, 9633));
    let a10 = xa_r5x_dot4(a9, 7, 2, xa_r5x_p16(2260, 6437), 3, xa_r5x_p16(9633, 11363));
    let a11 = xa_r5x_splat32(a10, 12, 0, bias);
    let a12 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a11, 254, 8, 12), 254, 9, 12), 254, 10, 12), 254, 11, 12);
    let a13 = xa_asm(a12, movdqa_xx(0, 8), movdqa_xx(1, 8), movdqa_xx(2, 10), movdqa_xx(3, 10));
    let a14 = xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a13, 254, 0, 7), 250, 1, 7), 254, 2, 6), 250, 3, 6), 114, 4, 0, shift), 114, 4, 1, shift), 114, 4, 2, shift), 114, 4, 3, shift);
    let a15 = xa_asm(
        a14,
        movdqu_mx(4, (out_off + hoff), 0),
        movdqu_mx(4, (out_off + 224 + hoff), 1),
        movdqu_mx(4, (out_off + 32 + hoff), 2),
        movdqu_mx(4, (out_off + 192 + hoff), 3),
        movdqa_xx(0, 11),
        movdqa_xx(1, 11),
        movdqa_xx(2, 9),
        movdqa_xx(3, 9)
    );
    let a16 = xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a15, 254, 0, 5), 250, 1, 5), 254, 2, 4), 250, 3, 4), 114, 4, 0, shift), 114, 4, 1, shift), 114, 4, 2, shift), 114, 4, 3, shift);
    xa_asm(
        a16,
        movdqu_mx(4, (out_off + 64 + hoff), 0),
        movdqu_mx(4, (out_off + 160 + hoff), 1),
        movdqu_mx(4, (out_off + 96 + hoff), 2),
        movdqu_mx(4, (out_off + 128 + hoff), 3)
    )
}

/// Pack 8 rows of 8 i32s at [rsp + src-off] into 8 rows of 8 i16s at [rsp + dst-off] via packssdw.
// local
fn xa_r5x_pack_i32_i16(acc: Val, src_off: Val, dst_off: Val, r: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        let so = (src_off + (r * 32));
        let do_ = (dst_off + (r * 16));
        let a0 = xa_asm(acc, movdqu_xm(0, 4, so), movdqu_xm(1, 4, (so + 16)));
        xa_r5x_pack_i32_i16(xa_asm(xa_r5x_sse2(a0, 107, 0, 1), movdqu_mx(4, do_, 0)), src_off, dst_off, (r + 1))
    }
}

/// Broadcast 32-bit immediate into all 8 i32 lanes of `ymm` using scratch GPR `tmp`.
// local
fn xa_r5x_vsplat32(acc: Val, ymm: Val, tmp: Val, imm: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(tmp, imm));
    let a1 = xa_r5x_vex(a0, 1, 0, 0, 0, 110, ymm, tmp, -1);
    xa_r5x_vex(a1, 2, 0, 1, 0, 88, ymm, ymm, -1)
}

/// Pack two 8x i16 rows (xmm `a`, xmm `b`) into 8 interleaved (a_k, b_k) pairs in `ymm dst` (clobbers xmm `tmp`).
// local
fn xa_r5x_vpair8(acc: Val, dst: Val, a: Val, b: Val, tmp: Val) -> Val {
    let a0 = xa_r5x_vex(acc, 1, 0, 0, a, 97, tmp, b, -1);
    let a1 = xa_r5x_vex(a0, 1, 0, 0, a, 105, dst, b, -1);
    xa_r5x_vex(a1, 3, 0, 1, tmp, 56, dst, dst, 1)
}

/// Compute 8-column AVX2 pmaddwd pair: ymm `dst` = vpmaddwd(pA, cA) + vpmaddwd(pB, cB) (clobbers ymm14, ymm15, rax).
// local
fn xa_r5x_vdot8(acc: Val, dst: Val, pa: Val, ca: Val, pb: Val, cb: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vsplat32(acc, 14, 0, ca), 1, 0, 1, pa, 245, 14, 14, -1);
    let a1 = xa_r5x_vex(xa_r5x_vsplat32(a0, 15, 0, cb), 1, 0, 1, pb, 245, 15, 15, -1);
    xa_r5x_vex(a1, 1, 0, 1, 14, 254, dst, 15, -1)
}

/// Emit `rt_r5_idct8x8_hw(rdi=dp, rsi=stride4, rdx=cp, rcx=mode) -> rax=1` (or `rax=0` if any |c| > 1023).
/// Stack layout (408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
fn xa_r5x_idct8x8_ir() -> Val {
    let a0 = xa_r5x_sse2(xa_asm(
        xa_r5x_sse2(xa_asm(None, label("rt_r5_idct8x8_hw"), sub_ri(4, 408), mov_ri(0, 1024), movq_xr(6, 0)), 108, 6, 6),
        mov_ri(0, -2048),
        movq_xr(5, 0)
    ), 108, 5, 5);
    let a1 = xa_asm(
        a0,
        pxor_xx(7, 7),
        pxor_xx(4, 4),
        xor_rr(8, 8),
        mov_rr(9, 4),
        mov_rr(10, 2),
        label(1),
        movdqu_xm(0, 10, 0),
        movdqu_xm(1, 10, 16),
        movdqu_xm(2, 10, 32),
        movdqu_xm(3, 10, 48),
        movdqa_xx(8, 0),
        movdqa_xx(9, 1),
        movdqa_xx(10, 2),
        movdqa_xx(11, 3)
    );
    let a2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a1, 212, 8, 6), 235, 7, 8), 212, 9, 6), 235, 7, 9), 212, 10, 6), 235, 7, 10), 212, 11, 6), 235, 7, 11);
    let a3 = xa_asm(
        xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a2, pshufd_xxi(0, 0, 8), pshufd_xxi(1, 1, 8), pshufd_xxi(2, 2, 8), pshufd_xxi(3, 3, 8)), 108, 0, 1), 108, 2, 3), 107, 0, 2),
        movdqu_mx(9, 0, 0)
    );
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a3, add_ri(10, 64), add_ri(9, 16), add_ri(8, 1), cmp_ri(8, 8), jcc("b", 1)), 219, 7, 5), 118, 7, 4), 215, 0, 7);
    let a5 = xa_asm(a4, cmp_ri(0, 65535), jcc("ne", 3), cmp_ri(1, 2), jcc("e", 4));
    let a6 = xa_r5x_idct_4col(xa_r5x_idct_4col(a5, 0, 128, None, 1024, 11), 0, 128, true, 1024, 11);
    let a7 = xa_r5x_tr8x8_i16(xa_r5x_pack_i32_i16(a6, 128, 0, 0), 0, 0);
    let a8 = xa_asm(
        xa_r5x_idct_4col(xa_r5x_idct_4col(a7, 0, 128, None, 131072, 18), 0, 128, true, 131072, 18),
        jmp(5)
    );
    let av1 = xa_r5x_idct_8col_avx_novzu(xa_asm(a8, label(4)), 0, 128, 1024, 11);
    let av2 = xa_r5x_tr8x8_i16_vex(xa_r5x_pack_i32_i16_vex(av1, 128, 0, 0), 0, 0);
    let av3 = xa_r5x_idct_8col_avx_novzu(av2, 0, 128, 131072, 18);
    let av4 = xa_asm(xa_r5x_tr8x8_i16_vex(xa_r5x_pack_i32_i16_vex(av3, 128, 0, 0), 0, 0), vzeroupper(), jmp(6));
    let a9 = xa_asm(xa_r5x_tr8x8_i16(xa_r5x_pack_i32_i16(xa_asm(av4, label(5)), 128, 0, 0), 0, 0), label(6));
    let a10 = xa_r5x_splat32(xa_asm(a9, shl_ri(6, 2), xor_rr(8, 8), mov_rr(9, 4)), 5, 0, 8388736);
    let a11 = xa_asm(a10, label(2), movdqu_xm(0, 9, 0));
    let a12 = xa_r5x_movq_mx(xa_r5x_sse2(xa_r5x_sse2(a11, 253, 0, 5), 103, 0, 0), 7, 0, 0);
    reverse(
        xa_asm(
            a12,
            add_rr(7, 6),
            add_ri(9, 16),
            add_ri(8, 1),
            cmp_ri(8, 8),
            jcc("b", 2),
            mov_ri(0, 1),
            add_ri(4, 408),
            ret(),
            label(3),
            xor_rr(0, 0),
            add_ri(4, 408),
            ret()
        )
    )
}

/// Emit one 4-column FDCT 1D core (Pass 1 when p2=nil, Pass 2 when p2=t) on 4 cols (lo or hi).
/// Reads 8 rows from [rsp+in-off]; writes 8 rows of 4 i32s to [rsp+out-off+r*32+half*16].
// local
fn xa_r5x_fdct_4col(acc: Val, in_off: Val, out_off: Val, hi_p: Val, p2: Val) -> Val {
    let upk = (if al_truthy(&(hi_p)) { 105 } else { 97 });
    let hoff = (if al_truthy(&(hi_p)) { 16 } else { 0 });
    let bias = (if al_truthy(&(p2)) { 16384 } else { 1024 });
    let sh = (if al_truthy(&(p2)) { 15 } else { 11 });
    let a0 = xa_asm(
        acc,
        movdqu_xm(0, 4, in_off),
        movdqu_xm(1, 4, (in_off + 16)),
        movdqu_xm(2, 4, (in_off + 32)),
        movdqu_xm(3, 4, (in_off + 48)),
        movdqu_xm(4, 4, (in_off + 64)),
        movdqu_xm(5, 4, (in_off + 80)),
        movdqu_xm(6, 4, (in_off + 96)),
        movdqu_xm(7, 4, (in_off + 112)),
        movdqa_xx(8, 0),
        movdqa_xx(9, 1),
        movdqa_xx(10, 2),
        movdqa_xx(11, 3)
    );
    let a1 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a0, 253, 8, 7), 253, 9, 6), 253, 10, 5), 253, 11, 4), 249, 0, 7), 249, 1, 6), 249, 2, 5), 249, 3, 4);
    let a2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a1, movdqa_xx(4, 8), movdqa_xx(5, 8), movdqa_xx(6, 9), movdqa_xx(7, 9)), 253, 4, 11), 249, 5, 11), 253, 6, 10), 249, 7, 10);
    let a3 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a2, movdqa_xx(8, 4), movdqa_xx(9, 7), movdqa_xx(10, 3), movdqa_xx(11, 1)), upk, 8, 6), upk, 9, 5), upk, 10, 2), upk, 11, 0);
    let a4 = xa_r5x_sse2(xa_r5x_splat32(a3, 0, 0, xa_r5x_p16(1, 1)), 245, 0, 8);
    let a5 = xa_r5x_sse2(xa_r5x_splat32(a4, 1, 0, xa_r5x_p16(1, -1)), 245, 1, 8);
    let a6 = if al_truthy(&(p2)) {
        {
            let b0 = xa_r5x_splat32(a5, 12, 0, 2);
            xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(b0, 254, 0, 12), 254, 1, 12), 114, 4, 0, 2), 114, 4, 1, 2)
        }
    } else {
        xa_r5x_sse_imm(xa_r5x_sse_imm(a5, 114, 6, 0, 2), 114, 6, 1, 2)
    };
    let a7 = xa_r5x_splat32(xa_asm(a6, movdqu_mx(4, (out_off + hoff), 0), movdqu_mx(4, (out_off + 128 + hoff), 1)), 12, 0, bias);
    let a8 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_splat32(a7, 2, 0, xa_r5x_p16(4433, 10703)), 245, 2, 9), 254, 2, 12), 114, 4, 2, sh);
    let a9 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_splat32(a8, 3, 0, xa_r5x_p16(-10704, 4433)), 245, 3, 9), 254, 3, 12), 114, 4, 3, sh);
    let a10 = xa_asm(a9, movdqu_mx(4, (out_off + 64 + hoff), 2), movdqu_mx(4, (out_off + 192 + hoff), 3));
    let a11 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_dot4(a10, 4, 10, xa_r5x_p16(-11363, 9633), 11, xa_r5x_p16(-6436, 2260)), 254, 4, 12), 114, 4, 4, sh);
    let a12 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_dot4(a11, 5, 10, xa_r5x_p16(9633, 2261), 11, xa_r5x_p16(-11362, 6437)), 254, 5, 12), 114, 4, 5, sh);
    let a13 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_dot4(a12, 6, 10, xa_r5x_p16(-6436, -11362), 11, xa_r5x_p16(-2259, 9633)), 254, 6, 12), 114, 4, 6, sh);
    let a14 = xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_dot4(a13, 7, 10, xa_r5x_p16(2260, 6437), 11, xa_r5x_p16(9633, 11363)), 254, 7, 12), 114, 4, 7, sh);
    xa_asm(
        a14,
        movdqu_mx(4, (out_off + 224 + hoff), 4),
        movdqu_mx(4, (out_off + 160 + hoff), 5),
        movdqu_mx(4, (out_off + 96 + hoff), 6),
        movdqu_mx(4, (out_off + 32 + hoff), 7)
    )
}

/// Emit 8-column AVX2 FDCT 1D core (butterflies computed once across all 8 cols, executes vzeroupper before returning).
// local
fn xa_r5x_fdct_8col_avx(acc: Val, in_off: Val, out_off: Val, p2: Val) -> Val {
    let bias = (if al_truthy(&(p2)) { 16384 } else { 1024 });
    let sh = (if al_truthy(&(p2)) { 15 } else { 11 });
    let a0 = xa_asm(
        acc,
        movdqu_xm(0, 4, in_off),
        movdqu_xm(1, 4, (in_off + 16)),
        movdqu_xm(2, 4, (in_off + 32)),
        movdqu_xm(3, 4, (in_off + 48)),
        movdqu_xm(4, 4, (in_off + 64)),
        movdqu_xm(5, 4, (in_off + 80)),
        movdqu_xm(6, 4, (in_off + 96)),
        movdqu_xm(7, 4, (in_off + 112))
    );
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a0, 1, 0, 0, 0, 253, 8, 7, -1), 1, 0, 0, 1, 253, 9, 6, -1), 1, 0, 0, 2, 253, 10, 5, -1), 1, 0, 0, 3, 253, 11, 4, -1), 1, 0, 0, 0, 249, 0, 7, -1), 1, 0, 0, 1, 249, 1, 6, -1), 1, 0, 0, 2, 249, 2, 5, -1), 1, 0, 0, 3, 249, 3, 4, -1);
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 0, 8, 253, 4, 11, -1), 1, 0, 0, 8, 249, 5, 11, -1), 1, 0, 0, 9, 253, 6, 10, -1), 1, 0, 0, 9, 249, 7, 10, -1);
    let a3 = xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(xa_r5x_vpair8(a2, 8, 4, 6, 15), 9, 7, 5, 15), 10, 3, 2, 15), 11, 1, 0, 15);
    let a4 = xa_r5x_vex(xa_r5x_vsplat32(a3, 0, 0, xa_r5x_p16(1, 1)), 1, 0, 1, 8, 245, 0, 0, -1);
    let a5 = xa_r5x_vex(xa_r5x_vsplat32(a4, 1, 0, xa_r5x_p16(1, -1)), 1, 0, 1, 8, 245, 1, 1, -1);
    let a6 = if al_truthy(&(p2)) {
        {
            let b0 = xa_r5x_vsplat32(a5, 12, 0, 2);
            xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(b0, 1, 0, 1, 0, 254, 0, 12, -1), 1, 0, 1, 1, 254, 1, 12, -1), 1, 0, 1, 0, 114, 4, 0, 2), 1, 0, 1, 1, 114, 4, 1, 2)
        }
    } else {
        xa_r5x_vex(xa_r5x_vex(a5, 1, 0, 1, 0, 114, 6, 0, 2), 1, 0, 1, 1, 114, 6, 1, 2)
    };
    let a7 = xa_r5x_vsplat32(xa_asm(a6, vmovdqu_my(4, out_off, 0), vmovdqu_my(4, (out_off + 128), 1)), 12, 0, bias);
    let a8 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vsplat32(a7, 2, 0, xa_r5x_p16(4433, 10703)), 1, 0, 1, 9, 245, 2, 2, -1), 1, 0, 1, 2, 254, 2, 12, -1), 1, 0, 1, 2, 114, 4, 2, sh);
    let a9 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vsplat32(a8, 3, 0, xa_r5x_p16(-10704, 4433)), 1, 0, 1, 9, 245, 3, 3, -1), 1, 0, 1, 3, 254, 3, 12, -1), 1, 0, 1, 3, 114, 4, 3, sh);
    let a10 = xa_asm(a9, vmovdqu_my(4, (out_off + 64), 2), vmovdqu_my(4, (out_off + 192), 3));
    let a11 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8(a10, 4, 10, xa_r5x_p16(-11363, 9633), 11, xa_r5x_p16(-6436, 2260)), 1, 0, 1, 4, 254, 4, 12, -1), 1, 0, 1, 4, 114, 4, 4, sh);
    let a12 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8(a11, 5, 10, xa_r5x_p16(9633, 2261), 11, xa_r5x_p16(-11362, 6437)), 1, 0, 1, 5, 254, 5, 12, -1), 1, 0, 1, 5, 114, 4, 5, sh);
    let a13 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8(a12, 6, 10, xa_r5x_p16(-6436, -11362), 11, xa_r5x_p16(-2259, 9633)), 1, 0, 1, 6, 254, 6, 12, -1), 1, 0, 1, 6, 114, 4, 6, sh);
    let a14 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vdot8(a13, 7, 10, xa_r5x_p16(2260, 6437), 11, xa_r5x_p16(9633, 11363)), 1, 0, 1, 7, 254, 7, 12, -1), 1, 0, 1, 7, 114, 4, 7, sh);
    xa_asm(
        a14,
        vmovdqu_my(4, (out_off + 224), 4),
        vmovdqu_my(4, (out_off + 160), 5),
        vmovdqu_my(4, (out_off + 96), 6),
        vmovdqu_my(4, (out_off + 32), 7),
        vzeroupper()
    )
}

/// Emit exact 100%-branchless, divide-free quantize+zigzag loop onto acc (rbx=rtab, [rbx+1024]=n2z, r12=buf32).
// local
fn xa_r5x_fdct_quant_exact(acc: Val) -> Val {
    xa_asm(
        acc,
        shl_ri(6, 3),
        add_rr(6, 7),
        mov_rr(12, 4),
        add_ri(12, 128),
        xor_rr(9, 9),
        xor_rr(10, 10),
        label(2),
        mov_rm32(0, 12, 0),
        movsx_rr(32, 0, 0),
        mov_rm(1, 8, 0),
        mov_rr(2, 0),
        sar_ri(2, 63),
        xor_rr(0, 2),
        sub_rr(0, 2),
        mov_rr(11, 1),
        shl_ri(11, 2),
        add_rr(0, 11),
        shr_ri(0, 3),
        add_rr(11, 3),
        mov_rm32(1, 11, 0),
        imul_rr(0, 1),
        shr_ri(0, 24),
        xor_rr(0, 2),
        sub_rr(0, 2),
        mov_rr(11, 3),
        add_rr(11, 9),
        movzx_rm8(2, 11, 1024),
        mov_rr(11, 2),
        shl_ri(11, 3),
        add_rr(11, 6),
        mov_mr(11, 0, 0),
        mov_rr(11, 10),
        cmp_rr(2, 10),
        cmovcc("g", 11, 2),
        cmp_ri(0, 0),
        cmovcc("ne", 10, 11),
        add_ri(12, 4),
        add_ri(8, 8),
        add_ri(9, 1),
        cmp_ri(9, 64),
        jcc("b", 2),
        mov_mr(7, 0, 10)
    )
}

/// Emit 16-store zeroing of 64 i64s at [r6 + 0..511] using zeroed ymm0.
// local
fn xa_r5x_zero_64q_avx(acc: Val, k: Val) -> Val {
    if (k >= 16) {
        acc
    } else {
        xa_r5x_zero_64q_avx(xa_asm(acc, vmovdqu_my(6, (k * 32), 0)), (k + 1))
    }
}

/// Emit AVX2 64-entry i64 range check (1 <= qp[0..63] <= 255) before mutating wsp; jumps to label 11 on OOB.
// local
fn xa_r5x_fdct_chkq_avx(acc: Val) -> Val {
    let a0 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_asm(acc, mov_ri(0, 1)), 1, 0, 0, 0, 110, 1, 0, -1), 2, 0, 1, 0, 89, 1, 1, -1), 1, 0, 1, 0, 239, 0, 0, -1);
    let a1 = xa_r5x_vex(xa_r5x_vex(xa_asm(a0, mov_ri(0, 255)), 1, 0, 0, 0, 110, 2, 0, -1), 2, 0, 1, 0, 89, 2, 2, -1);
    let a2 = xa_asm(a1, mov_rr(10, 8), mov_ri(9, 16), label("Lr5f_chkq_lp"), vmovdqu_ym(3, 10, 0));
    let a3 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a2, 1, 0, 1, 3, 251, 4, 1, -1), 1, 0, 1, 2, 251, 5, 3, -1), 1, 0, 1, 4, 235, 4, 5, -1), 1, 0, 1, 0, 235, 0, 4, -1);
    let a4 = xa_asm(a3, add_ri(10, 32), sub_ri(9, 1), jcc("ne", "Lr5f_chkq_lp"));
    xa_asm(xa_r5x_raw(a4, vec![197, 253, 80, 192]), cmp_ri(0, 0), jcc("ne", 11))
}

/// Emit AVX2 8-wide zero-skip + vectorized vpgatherdd/vpmuludq exact quantize+zigzag.
/// Expects rdi=wsp, rsi=coff, r8=qp, rbx=rtab, [rsp+128..383]=buf32; executes vzeroupper.
// local
fn xa_r5x_fdct_quant_avx(acc: Val) -> Val {
    let a0 = xa_r5x_vex(xa_asm(
        acc,
        shl_ri(6, 3),
        add_rr(6, 7),
        mov_rr(12, 4),
        add_ri(12, 128),
        xor_rr(9, 9),
        xor_rr(10, 10)
    ), 1, 0, 1, 0, 239, 0, 0, -1);
    let a1 = xa_asm(
        xa_r5x_zero_64q_avx(a0, 0),
        label(8),
        vmovdqu_ym(1, 12, 0),
        vmovdqu_ym(3, 8, 0),
        vmovdqu_ym(4, 8, 32)
    );
    let a2 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a1, 2, 0, 1, 0, 30, 2, 1, -1), 1, 0, 1, 0, 112, 3, 3, 8), 1, 0, 1, 0, 112, 4, 4, 8), 3, 1, 1, 0, 0, 3, 3, 216), 3, 1, 1, 0, 0, 4, 4, 216), 3, 0, 1, 3, 56, 3, 4, 1), 1, 0, 1, 5, 114, 6, 3, 2), 1, 0, 1, 5, 102, 4, 2, -1);
    let a3 = xa_asm(xa_r5x_raw(a2, vec![197, 252, 80, 196]), xor_ri(0, 255), cmp_ri(0, 0), jcc("e", 10));
    let a4 = xa_r5x_raw(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a3, 1, 0, 1, 2, 254, 2, 5, -1), 1, 0, 1, 2, 114, 2, 2, 3), 1, 0, 1, 7, 118, 7, 7, -1), vec![196, 226, 69, 144, 52, 155]);
    let a5 = xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(xa_r5x_vex(a4, 1, 0, 1, 2, 244, 5, 6, -1), 1, 0, 1, 5, 115, 2, 5, 24), 1, 0, 1, 2, 115, 3, 2, 4), 1, 0, 1, 6, 115, 3, 6, 4), 1, 0, 1, 2, 244, 2, 6, -1), 1, 0, 1, 2, 115, 2, 2, 24), 1, 0, 1, 2, 115, 7, 2, 4), 1, 0, 1, 5, 235, 2, 2, -1), 2, 0, 1, 2, 10, 2, 1, -1);
    let a6 = xa_asm(a5, vmovdqu_my(4, 16, 2), label(9));
    let a7 = xa_asm(
        xa_r5x_raw(a6, vec![72, 15, 188, 208]),
        mov_rr(11, 0),
        sub_ri(11, 1),
        and_rr(0, 11),
        mov_rr(11, 2),
        shl_ri(11, 2),
        add_rr(11, 4),
        mov_rm32(1, 11, 16),
        movsx_rr(32, 1, 1),
        mov_rr(11, 2),
        add_rr(11, 9),
        add_rr(11, 3),
        movzx_rm8(2, 11, 1024),
        mov_rr(11, 2),
        shl_ri(11, 3),
        add_rr(11, 6),
        mov_mr(11, 0, 1),
        mov_rr(11, 10),
        cmp_rr(2, 10),
        cmovcc("g", 11, 2),
        cmp_ri(1, 0),
        cmovcc("ne", 10, 11),
        cmp_ri(0, 0),
        jcc("ne", 9),
        label(10),
        add_ri(12, 32),
        add_ri(8, 64),
        add_ri(9, 8),
        cmp_ri(9, 64),
        jcc("b", 8),
        mov_mr(7, 0, 10),
        vzeroupper()
    );
    a7
}

/// Emit `rt_r5_fdct8x8_hw(rdi=wsp, rsi=coff|(avx2<<32), rdx=sp, rcx=stride, r8=qp, r9=rtab) -> rax=1/-1`.
/// Stack layout (2 pushes + 392B = 408B = 8 mod 16): [rsp+0..127]=bufA (8x8 i16), [rsp+128..383]=buf32 (8x8 i32).
// local
fn xa_r5x_fdct8x8_ir() -> Val {
    let a00 = xa_asm(
        None,
        label("rt_r5_fdct8x8_hw"),
        push(3),
        push(12),
        sub_ri(4, 392),
        mov_rr(3, 9),
        mov_rr(12, 6),
        shr_ri(12, 32),
        mov_ri(0, 4294967295),
        and_rr(6, 0),
        cmp_ri(12, 0),
        jcc("e", "Lr5f_load")
    );
    let a0 = xa_r5x_splat32(xa_asm(
        xa_r5x_fdct_chkq_avx(a00),
        vzeroupper(),
        label("Lr5f_load"),
        pxor_xx(7, 7),
        xor_rr(9, 9),
        mov_rr(10, 4)
    ), 6, 0, 8388736);
    let a1 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_movq_xm(xa_asm(a0, label(1)), 0, 2, 0), 96, 0, 7), 249, 0, 6);
    let a2 = xa_asm(
        a1,
        movdqu_mx(10, 0, 0),
        add_rr(2, 1),
        add_ri(10, 16),
        add_ri(9, 1),
        cmp_ri(9, 8),
        jcc("b", 1)
    );
    let a3 = xa_asm(xa_r5x_tr8x8_i16(a2, 0, 0), cmp_ri(12, 0), jcc("ne", 6));
    let a4 = xa_r5x_fdct_4col(xa_r5x_fdct_4col(a3, 0, 128, None, None), 0, 128, true, None);
    let a5 = xa_r5x_tr8x8_i16(xa_r5x_pack_i32_i16(a4, 128, 0, 0), 0, 0);
    let a6 = xa_r5x_fdct_4col(xa_r5x_fdct_4col(a5, 0, 128, None, true), 0, 128, true, true);
    let a7 = xa_asm(xa_r5x_fdct_quant_exact(a6), jmp(7));
    let av1 = xa_r5x_fdct_8col_avx(xa_asm(a7, label(6)), 0, 128, None);
    let av2 = xa_r5x_tr8x8_i16(xa_r5x_pack_i32_i16(av1, 128, 0, 0), 0, 0);
    let av3 = xa_r5x_fdct_8col_avx(av2, 0, 128, true);
    let av4 = xa_r5x_fdct_quant_avx(av3);
    reverse(
        xa_asm(
            av4,
            label(7),
            mov_ri(0, 1),
            add_ri(4, 392),
            pop(12),
            pop(3),
            ret(),
            label(11),
            vzeroupper(),
            mov_ri(0, -1),
            add_ri(4, 392),
            pop(12),
            pop(3),
            ret()
        )
    )
}

/// Compute unsigned byte |a - b| into `dst` using scratch `tmp` (clobbers dst, tmp).
// local
fn xa_r5x_lpf_adiff(acc: Val, dst: Val, a: Val, b: Val, tmp: Val) -> Val {
    xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(acc, movdqa_xx(dst, a), movdqa_xx(tmp, b)), 216, dst, b), 216, tmp, a), 235, dst, tmp)
}

/// Compute `s8_to_u8` / `u8_to_s8` XOR 0x80 on xmm `r` with `xmm15 = 0x80..80`.
// local
fn xa_r5x_lpf_xor80(acc: Val, r: Val) -> Val {
    xa_r5x_sse2(acc, 239, r, 15)
}

/// Emit core VP8 normal filter on 16 (or 8) parallel lanes in xmm0..xmm7 (p3,p2,p1,p0,q0,q1,q2,q3).
/// Expects r10=is_mb, r8=thresh2, r9=lim, r11=hev; writes nonhev_mask_bits to [rsp+80]; jumps to lskip if mask==0.
/// Clobbers xmm8..xmm15, rax.
pub fn xa_r5x_lpf_core(acc: Val, lskip: Val, linner: Val, eight_only: Val) -> Val {
    let a0 = xa_asm(acc, pxor_xx(14, 14), lea_rip(0, "Lr5v_lpf_consts"), movdqu_xm(15, 0, 0));
    let a1 = xa_r5x_lpf_adiff(xa_r5x_lpf_adiff(a0, 8, 2, 3, 13), 9, 4, 5, 13);
    let a2 = xa_r5x_sse2(xa_asm(a1, movdqa_xx(10, 8)), 222, 10, 9);
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse38(xa_r5x_sse2(xa_asm(a2, movdqa_xx(11, 10)), 110, 12, 11), 0, 12, 14), 216, 11, 12), 116, 11, 14);
    let a5 = xa_asm(xa_r5x_sse2(xa_r5x_sse2(a4, 116, 12, 12), 239, 11, 12), movdqu_mx(4, 0, 11));
    let a6 = xa_r5x_sse2(xa_r5x_lpf_adiff(a5, 8, 1, 2, 13), 222, 10, 8);
    let a7 = xa_r5x_sse2(xa_r5x_lpf_adiff(a6, 8, 5, 6, 13), 222, 10, 8);
    let a8 = xa_r5x_sse2(xa_r5x_lpf_adiff(a7, 8, 0, 1, 13), 222, 10, 8);
    let a9 = xa_r5x_sse2(xa_r5x_lpf_adiff(a8, 8, 6, 7, 13), 222, 10, 8);
    let a10 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse38(xa_r5x_sse2(a9, 110, 12, 9), 0, 12, 14), 216, 10, 12), 116, 10, 14);
    let a11 = xa_r5x_lpf_adiff(xa_r5x_lpf_adiff(a10, 8, 3, 4, 13), 9, 2, 5, 13);
    let a16 = {
        let f0 = xa_asm(a11, cmp_ri(8, 509), jcc("a", (linner + 10)), movdqu_xm(13, 0, 16));
        let f1 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(f0, 113, 2, 9, 1), 219, 9, 13), 220, 8, 8), 220, 8, 9);
        let f2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse38(xa_r5x_sse2(xa_asm(f1, mov_rr(0, 8), shr_ri(0, 1)), 110, 12, 0), 0, 12, 14), 216, 8, 12), 116, 8, 14);
        let f3 = xa_asm(
            f2,
            movdqa_xx(11, 8),
            jmp((linner + 11)),
            label((linner + 10)),
            mov_rr(0, 8),
            add_ri(0, 1),
            imul_rri(0, 0, 65537)
        );
        let s1 = xa_asm(xa_r5x_sse2(f3, 110, 12, 0), pshufd_xxi(12, 12, 0), movdqa_xx(11, 8), movdqa_xx(13, 9));
        let s2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(s1, 96, 11, 14), 96, 13, 14), 113, 6, 11, 2), 253, 11, 13), 101, 12, 11);
        let s3 = xa_r5x_sse2(xa_asm(s2, movdqa_xx(11, 12), mov_rr(0, 8), add_ri(0, 1), imul_rri(0, 0, 65537)), 110, 13, 0);
        let s4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_asm(s3, pshufd_xxi(13, 13, 0)), 104, 8, 14), 104, 9, 14), 113, 6, 8, 2), 253, 8, 9), 101, 13, 8);
        xa_asm(xa_r5x_sse2(s4, 99, 11, 13), label((linner + 11)))
    };
    let a17a = xa_r5x_sse2(a16, 219, 10, 11);
    let a17b = if al_truthy(&(eight_only)) {
        xa_r5x_raw(a17a, vec![243, 69, 15, 126, 210])
    } else {
        xa_asm(
            xa_r5x_raw(xa_asm(a17a, mov_rm(0, 4, 64), cmp_ri(0, 8), jcc("ne", (linner + 2))), vec![243, 69, 15, 126, 210]),
            label((linner + 2))
        )
    };
    let a17 = xa_r5x_sse2(xa_asm(
        xa_r5x_sse2(xa_r5x_sse2(xa_asm(a17b, movdqu_xm(12, 4, 0)), 223, 12, 10), 215, 0, 12),
        mov_mr(4, 80, 0)
    ), 215, 0, 10);
    let a18 = xa_asm(a17, movdqu_mx(4, 16, 10), cmp_ri(0, 0), jcc("e", lskip));
    let a19a = xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_asm(a18, movdqa_xx(8, 2), movdqa_xx(9, 5)), 8), 9), 232, 8, 9);
    let a19 = xa_asm(
        xa_r5x_sse2(xa_asm(a19a, cmp_ri(10, 0), jcc("ne", (linner + 20)), movdqu_xm(12, 4, 0)), 219, 8, 12),
        label((linner + 20))
    );
    let a21b = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_asm(a19, movdqa_xx(11, 4), movdqa_xx(13, 3)), 11), 13), 232, 11, 13), 236, 8, 11), 236, 8, 11), 236, 8, 11), 219, 8, 10);
    let a23 = xa_r5x_sse2(xa_r5x_sse2(xa_asm(
        a21b,
        lea_rip(0, "Lr5v_lpf_consts"),
        movdqu_xm(12, 0, 32),
        movdqu_xm(13, 0, 48),
        movdqa_xx(11, 8),
        movdqa_xx(10, 8)
    ), 236, 11, 12), 236, 10, 13);
    let a25 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_asm(a23, movdqu_xm(12, 0, 64), movdqu_xm(13, 0, 80)), 11), 10), 113, 2, 11, 3), 113, 2, 10, 3), 219, 11, 12), 219, 10, 12), 248, 11, 13), 248, 10, 13);
    let a26 = xa_asm(a25, cmp_ri(10, 0), jcc("e", linner), movdqu_mx(4, 32, 11), movdqu_mx(4, 48, 10));
    let a28 = xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_asm(
        xa_r5x_sse2(xa_asm(a26, movdqu_xm(12, 4, 0)), 223, 12, 8),
        movdqa_xx(10, 12),
        movdqa_xx(11, 12)
    ), 96, 10, 10), 104, 11, 11), 113, 4, 10, 8), 113, 4, 11, 8);
    let a29 = xa_r5x_splat32(xa_r5x_splat32(a28, 14, 0, 4128831), 13, 0, 1769499);
    let a30 = xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a29, movdqa_xx(8, 10), movdqa_xx(9, 11)), 213, 8, 13), 213, 9, 13), 253, 8, 14), 253, 9, 14), 113, 4, 8, 7), 113, 4, 9, 7), 99, 8, 9);
    let a31 = xa_r5x_sse2(xa_r5x_sse2(xa_asm(a30, movdqu_xm(12, 4, 0), movdqu_xm(13, 4, 48)), 219, 13, 12), 235, 13, 8);
    let a32 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a31, 3), 236, 3, 13), 3);
    let a33 = xa_r5x_sse2(xa_r5x_sse2(xa_asm(a32, movdqu_xm(13, 4, 32)), 219, 13, 12), 235, 13, 8);
    let a34 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a33, 4), 232, 4, 13), 4);
    let a35 = xa_r5x_splat32(a34, 13, 0, 1179666);
    let a36 = xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a35, movdqa_xx(8, 10), movdqa_xx(9, 11)), 213, 8, 13), 213, 9, 13), 253, 8, 14), 253, 9, 14), 113, 4, 8, 7), 113, 4, 9, 7), 99, 8, 9);
    let a37 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a36, 2), 236, 2, 8), 2), 5), 232, 5, 8), 5);
    let a38 = xa_r5x_splat32(a37, 13, 0, 589833);
    let a39 = xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(a38, movdqa_xx(8, 10), movdqa_xx(9, 11)), 213, 8, 13), 213, 9, 13), 253, 8, 14), 253, 9, 14), 113, 4, 8, 7), 113, 4, 9, 7), 99, 8, 9);
    let a40 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a39, 1), 236, 1, 8), 1), 6), 232, 6, 8), 6);
    let a41 = xa_asm(a40, jmp((linner + 1)), label(linner));
    let a42 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a41, 3), 236, 3, 10), 3), 4), 232, 4, 11), 4);
    let a49 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse_imm(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_asm(
        xa_r5x_sse2(xa_asm(a42, movdqu_xm(10, 4, 0)), 223, 10, 11),
        movdqu_xm(12, 0, 96),
        movdqu_xm(13, 0, 16),
        movdqu_xm(14, 0, 112)
    ), 10), 252, 10, 12), 113, 2, 10, 1), 219, 10, 13), 248, 10, 14);
    let a54 = xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(xa_r5x_lpf_xor80(xa_r5x_sse2(xa_r5x_lpf_xor80(a49, 2), 236, 2, 10), 2), 5), 232, 5, 10), 5);
    xa_asm(a54, label((linner + 1)))
}

/// Transpose 8x8 u8 in xmm0..xmm7 in-place (clobbers xmm8..xmm15).
pub fn xa_r5x_tr8x8_u8(acc: Val) -> Val {
    let a0 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(acc, 96, 0, 1), 96, 2, 3), 96, 4, 5), 96, 6, 7);
    let a1 = xa_asm(a0, movdqa_xx(8, 0), movdqa_xx(9, 4));
    let a2 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a1, 97, 0, 2), 105, 8, 2), 97, 4, 6), 105, 9, 6);
    let a3 = xa_asm(a2, movdqa_xx(1, 0), movdqa_xx(2, 8), movdqa_xx(3, 8));
    let a4 = xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a3, 98, 0, 4), 106, 1, 4), 98, 2, 9), 106, 3, 9);
    xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(xa_asm(
        a4,
        movdqa_xx(4, 2),
        movdqa_xx(6, 3),
        movdqa_xx(2, 1),
        movdqa_xx(1, 0),
        movdqa_xx(3, 2),
        movdqa_xx(5, 4),
        movdqa_xx(7, 6)
    ), 109, 1, 0), 109, 3, 2), 109, 5, 4), 109, 7, 6)
}

/// Load 8 qwords from [rcx + r*rdx] into lo64 (`hi=nil`) or hi64 (`hi=t`, movhpd `66 0F 16 /r`) of xmm0..xmm7.
pub fn xa_r5x_lpf_ld8(acc: Val, r: Val, hi: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        let a0 = if al_truthy(&(hi)) {
            xa_r5x_raw(acc, vec![102, 15, 22, ((r * 8) + 1)])
        } else {
            xa_r5x_movq_xm(acc, r, 1, 0)
        };
        xa_r5x_lpf_ld8(xa_asm(a0, add_rr(1, 2)), (r + 1), hi)
    }
}

/// Emit `movhpd [rcx], xmm_r` (`66 0F 17 /r`, stores hi64 of xmm0..7 directly to [rcx]).
pub fn xa_r5x_movhpd_mx(acc: Val, r: Val) -> Val {
    xa_r5x_raw(acc, vec![102, 15, 23, ((r * 8) + 1)])
}

/// Save/load/merge 8 qwords between xmm0..xmm7 and [rcx+0..56] (rcx = rsp+104, disp8 <= 56, base!=rsp!) for 1-pass V-16 LPF.
pub fn xa_r5x_lpf_q8(acc: Val, op: Val, r: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        let off = (r * 8);
        xa_r5x_lpf_q8((if (op == 0) { xa_r5x_movq_mx(acc, 1, off, r) } else { (if (op == 1) { xa_asm(xa_r5x_sse2(xa_r5x_movq_xm(acc, 8, 1, off), 108, 8, r), movdqa_xx(r, 8)) } else { (if (op == 2) { xa_r5x_movq_mx(xa_asm(acc, pshufd_xxi(8, r, 78)), 1, off, 8) } else { xa_r5x_movq_xm(acc, r, 1, off) }) }) }), op, (r + 1))
    }
}

/// Emit `rt_r5_vp8_lpf_hw(rdi=mcm, rsi=dp, rdx=stride, rcx=blh) -> rax=cnt`.
/// Unified 1-pass 16-lane SSE2 lpf-core shared by H-16, H-8, V-16 (all 16 rows in 1 core pass!), and V-8!
/// Stack (168B = 8 mod 16): [0]=hev, [16]=fmask, [32]=a1_h, [48]=a2_h, [64]=cnt, [72]=v_rem, [80]=nonhev, [104..167]=v16_q8.
// local
fn xa_r5x_vp8_lpf_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r5_vp8_lpf_hw"),
        mov_rr(0, 7),
        and_ri(0, 65536),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_lpf_go"),
        mov_rr(0, 7),
        and_ri(0, 131072),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_dis_res"),
        mov_rr(0, 7),
        and_ri(0, 262144),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_dis_idct"),
        mov_rr(11, 7),
        shr_ri(11, 19),
        jmp("Lr5v_vp8_row_recon"),
        label("Lr5v_dis_idct"),
        mov_rr(0, 7),
        and_ri(0, 524288),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_dis_idct_go"),
        mov_rr(11, 7),
        shr_ri(11, 20),
        jmp("Lr5v_lpf_plane"),
        label("Lr5v_dis_idct_go"),
        mov_rr(11, 7),
        shr_ri(11, 20),
        jmp("Lr5v_vp8_idct"),
        label("Lr5v_dis_res"),
        mov_rr(0, 7),
        and_ri(0, 262144),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_dis_one"),
        mov_rr(11, 7),
        shr_ri(11, 19),
        jmp("Lr5v_vp8_row_res"),
        label("Lr5v_dis_one"),
        mov_rr(0, 7),
        and_ri(0, 524288),
        cmp_ri(0, 0),
        jcc("e", "Lr5v_dis_mb"),
        mov_rr(11, 7),
        shr_ri(11, 20),
        jmp("Lr5v_vp8_p0_row"),
        label("Lr5v_dis_mb"),
        mov_rr(11, 7),
        shr_ri(11, 20),
        jmp("Lr5v_vp8_res"),
        label("Lr5v_lpf_go"),
        sub_ri(4, 168),
        mov_rr(10, 7),
        shr_ri(10, 4),
        and_ri(10, 255),
        mov_mr(4, 64, 10),
        mov_rr(8, 1),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 1),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 1),
        and_ri(11, 255),
        and_ri(7, 15),
        mov_rr(10, 7),
        cmp_ri(10, 2),
        mov_ri(0, 0),
        mov_ri(1, 1),
        cmovcc("b", 0, 1),
        mov_rr(10, 0),
        test_ri(7, 1),
        jcc("ne", 10),
        mov_rr(1, 6),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
        mov_rm(0, 4, 64),
        cmp_ri(0, 16),
        jcc("ne", 2),
        movdqu_xm(0, 1, 0),
        add_rr(1, 2),
        movdqu_xm(1, 1, 0),
        add_rr(1, 2),
        movdqu_xm(2, 1, 0),
        add_rr(1, 2),
        movdqu_xm(3, 1, 0),
        add_rr(1, 2),
        movdqu_xm(4, 1, 0),
        add_rr(1, 2),
        movdqu_xm(5, 1, 0),
        add_rr(1, 2),
        movdqu_xm(6, 1, 0),
        add_rr(1, 2),
        movdqu_xm(7, 1, 0),
        jmp(3),
        label(2)
    );
    let a0h = xa_r5x_lpf_ld8(xa_asm(
        xa_r5x_lpf_ld8(a0, 0, None),
        mov_rm(0, 4, 64),
        cmp_ri(0, 17),
        jcc("ne", 3),
        mov_rr(1, 2),
        shl_ri(1, 4),
        mov_rr(0, 2),
        shl_ri(0, 2),
        add_rr(1, 0),
        add_rr(1, 6)
    ), 0, true);
    let a2 = xa_r5x_lpf_core(xa_asm(a0h, label(3)), 29, 4, None);
    let a3 = xa_asm(
        a2,
        test_ri(7, 1),
        jcc("ne", 22),
        mov_rr(1, 6),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
        mov_rm(0, 4, 64),
        cmp_ri(0, 16),
        jcc("ne", 19),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", 20),
        cmp_ri(10, 0),
        jcc("e", 7),
        movdqu_mx(1, 0, 1),
        label(7),
        add_rr(1, 2),
        movdqu_mx(1, 0, 2),
        add_rr(1, 2),
        movdqu_mx(1, 0, 3),
        add_rr(1, 2),
        movdqu_mx(1, 0, 4),
        add_rr(1, 2),
        movdqu_mx(1, 0, 5),
        add_rr(1, 2),
        cmp_ri(10, 0),
        jcc("e", 29),
        movdqu_mx(1, 0, 6),
        jmp(29),
        label(20),
        add_rr(1, 2),
        add_rr(1, 2),
        movdqu_mx(1, 0, 3),
        add_rr(1, 2),
        movdqu_mx(1, 0, 4),
        jmp(29),
        label(19),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", 21),
        cmp_ri(10, 0),
        jcc("e", 8)
    );
    let a4a = xa_r5x_movq_mx(xa_asm(
        xa_r5x_movq_mx(xa_asm(
            xa_r5x_movq_mx(xa_asm(
                xa_r5x_movq_mx(xa_asm(
                    xa_r5x_movq_mx(xa_asm(xa_r5x_movq_mx(a3, 1, 0, 1), label(8), add_rr(1, 2)), 1, 0, 2),
                    add_rr(1, 2)
                ), 1, 0, 3),
                add_rr(1, 2)
            ), 1, 0, 4),
            add_rr(1, 2)
        ), 1, 0, 5),
        add_rr(1, 2),
        cmp_ri(10, 0),
        jcc("e", 11)
    ), 1, 0, 6);
    let a4b = xa_r5x_movq_mx(xa_asm(
        xa_r5x_movq_mx(xa_asm(a4a, jmp(11), label(21), add_rr(1, 2), add_rr(1, 2)), 1, 0, 3),
        add_rr(1, 2)
    ), 1, 0, 4);
    let a4c = xa_r5x_movhpd_mx(xa_asm(
        xa_r5x_movhpd_mx(xa_asm(
            xa_r5x_movhpd_mx(xa_asm(
                xa_r5x_movhpd_mx(xa_asm(
                    xa_r5x_movhpd_mx(xa_asm(
                        xa_r5x_movhpd_mx(xa_asm(
                            a4b,
                            label(11),
                            mov_rm(0, 4, 64),
                            cmp_ri(0, 17),
                            jcc("ne", 29),
                            mov_rr(1, 2),
                            shl_ri(1, 4),
                            mov_rr(0, 2),
                            shl_ri(0, 2),
                            add_rr(1, 0),
                            add_rr(1, 2),
                            add_rr(1, 6),
                            mov_rm(0, 4, 80),
                            cmp_ri(0, 0),
                            jcc("e", 13),
                            cmp_ri(10, 0),
                            jcc("e", 12)
                        ), 1),
                        label(12),
                        add_rr(1, 2)
                    ), 2),
                    add_rr(1, 2)
                ), 3),
                add_rr(1, 2)
            ), 4),
            add_rr(1, 2)
        ), 5),
        add_rr(1, 2),
        cmp_ri(10, 0),
        jcc("e", 29)
    ), 6);
    let a4 = xa_r5x_movhpd_mx(xa_asm(
        xa_r5x_movhpd_mx(xa_asm(a4c, jmp(29), label(13), add_rr(1, 2), add_rr(1, 2)), 3),
        add_rr(1, 2)
    ), 4);
    let a5 = xa_asm(
        xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(xa_asm(a4, jmp(29), label(10), mov_rr(1, 6), sub_ri(1, 4)), 0, None)),
        mov_rm(0, 4, 64),
        cmp_ri(0, 8),
        jcc("e", 3),
        mov_rr(1, 4),
        add_ri(1, 104)
    );
    let a6 = xa_asm(
        xa_r5x_lpf_q8(xa_asm(
            xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(xa_asm(
                xa_r5x_lpf_q8(a5, 0, 0),
                mov_rr(1, 2),
                shl_ri(1, 3),
                mov_rm(0, 4, 64),
                cmp_ri(0, 17),
                jcc("ne", 16),
                mov_rr(0, 1),
                add_rr(1, 0),
                add_rr(1, 0),
                label(16),
                add_rr(1, 6),
                sub_ri(1, 4)
            ), 0, None)),
            mov_rr(1, 4),
            add_ri(1, 104)
        ), 1, 0),
        jmp(3)
    );
    let a7mb = xa_asm(
        xa_r5x_lpf_q8(xa_asm(a6, label(22), mov_rm(0, 4, 64), cmp_ri(0, 8), jcc("e", 23), mov_rr(1, 4), add_ri(1, 104)), 2, 0),
        mov_ri(0, 2),
        mov_mr(4, 72, 0),
        jmp(25),
        label(23),
        mov_ri(0, 1),
        mov_mr(4, 72, 0),
        label(25)
    );
    let a8 = xa_r5x_lpf_vstore_mb(xa_asm(xa_r5x_tr8x8_u8(a7mb), mov_rr(1, 6), sub_ri(1, 4)), 0);
    let a9 = xa_asm(
        xa_r5x_lpf_q8(xa_asm(
            a8,
            mov_rm(0, 4, 72),
            sub_ri(0, 1),
            mov_mr(4, 72, 0),
            jcc("e", 29),
            mov_rr(0, 2),
            shl_ri(0, 3),
            mov_rm(1, 4, 64),
            cmp_ri(1, 17),
            jcc("ne", 28),
            mov_rr(1, 0),
            add_rr(0, 1),
            add_rr(0, 1),
            label(28),
            add_rr(6, 0),
            mov_rr(1, 4),
            add_ri(1, 104)
        ), 3, 0),
        jmp(25)
    );
    reverse(xa_r5x_vp8_lpf_plane_onto(xa_r5x_vp8_p0_row_onto(xa_r5x_vp8_row_recon_onto(xa_r5x_vp8_row_res_onto(xa_r5x_vp8_idct_onto(xa_r5x_vp8_res_onto(xa_asm(a9, label(29), mov_rm(0, 4, 64), add_ri(4, 168), ret()))))))))
}

/// Store 8 transposed V-chunk rows from xmm0..xmm7 as 8-byte movq at [rcx] (rcx = edge - 4; p3/q3 untouched -> 0 STLF!).
pub fn xa_r5x_lpf_vstore_mb(acc: Val, r: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5x_lpf_vstore_mb(xa_asm(xa_r5x_movq_mx(acc, 1, 0, r), add_rr(1, 2)), (r + 1))
    }
}

/// Repeat byte `b` 16 times onto `acc` for static 128-bit SIMD constant tables.
// local
fn xa_r5v_rep16(b: Val, k: Val, acc: Val) -> Val {
    if (k >= 16) {
        acc
    } else {
        xa_r5v_rep16(b, (k + 1), cons(b, acc))
    }
}

/// Build packed 128-bit-per-entry constant block from byte list `bs`.
// local
fn xa_r5v_lpf_consts_str(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        xa_md_bytes_loop(reverse(acc), None)
    } else {
        xa_r5v_lpf_consts_str(tail(bs), xa_r5v_rep16(head(bs), 0, acc))
    }
}

/// Emit 256-byte SSSE3 `pshufb` mask table `Lr5pf_shuf`, 128-byte `Lr5v_lpf_consts`, and 16-byte `Lr5vf_fl16` into static data.
pub fn xa_r5x_vp8_p4_shuf_data(cmod: Val) -> Val {
    let __th_1 = cmod;
    let __th_2 = xa_cmod_emit_data(vec![50], __th_1);
    let __th_3 = xa_cmod_emit_data(vec![0, "Lr5pf_shuf"], __th_2);
    let __th_4 = xa_cmod_emit_data(
        vec![
            48,
            xa_md_bytes_loop(
                vec![
                    5,
                    6,
                    7,
                    8,
                    5,
                    6,
                    7,
                    8,
                    5,
                    6,
                    7,
                    8,
                    5,
                    6,
                    7,
                    8,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    3,
                    3,
                    3,
                    3,
                    2,
                    2,
                    2,
                    2,
                    1,
                    1,
                    1,
                    1,
                    0,
                    0,
                    0,
                    0,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    4,
                    5,
                    6,
                    7,
                    3,
                    4,
                    5,
                    6,
                    2,
                    3,
                    4,
                    5,
                    1,
                    2,
                    3,
                    4,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    4,
                    5,
                    6,
                    7,
                    3,
                    128,
                    128,
                    128,
                    2,
                    4,
                    5,
                    6,
                    5,
                    6,
                    7,
                    8,
                    128,
                    128,
                    128,
                    128,
                    128,
                    5,
                    6,
                    7,
                    128,
                    128,
                    128,
                    128,
                    6,
                    7,
                    8,
                    9,
                    7,
                    8,
                    9,
                    10,
                    8,
                    9,
                    10,
                    11,
                    9,
                    10,
                    11,
                    12,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    6,
                    7,
                    8,
                    9,
                    128,
                    128,
                    128,
                    10,
                    7,
                    8,
                    9,
                    11,
                    6,
                    7,
                    8,
                    9,
                    128,
                    128,
                    128,
                    128,
                    7,
                    8,
                    9,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    4,
                    5,
                    6,
                    128,
                    3,
                    128,
                    4,
                    128,
                    2,
                    128,
                    3,
                    128,
                    1,
                    128,
                    2,
                    4,
                    128,
                    128,
                    128,
                    3,
                    128,
                    4,
                    128,
                    2,
                    128,
                    3,
                    128,
                    1,
                    128,
                    2,
                    128,
                    128,
                    2,
                    128,
                    1,
                    128,
                    1,
                    128,
                    0,
                    128,
                    0,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    3,
                    128,
                    2,
                    128,
                    2,
                    128,
                    1,
                    128,
                    1,
                    128,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0
                ],
                None
            )
        ],
        __th_3
    );
    let __th_5 = xa_cmod_emit_data(vec![0, "Lr5v_lpf_consts"], __th_4);
    let __th_6 = xa_cmod_emit_data(
        vec![48, xa_r5v_lpf_consts_str(vec![128, 127, 4, 3, 31, 16, 1, 64], None)],
        __th_5
    );
    let __th_7 = xa_cmod_emit_data(vec![0, "Lr5vf_fl16"], __th_6);
    let __th_8 = xa_cmod_emit_data(
        vec![
            48,
            xa_md_bytes_loop(vec![4, 6, 6, 2, 37, 39, 39, 35, 69, 71, 71, 67, 101, 103, 103, 99], None)
        ],
        __th_7
    );
    let __th_9 = xa_cmod_emit_data(vec![0, "Lr5v_ntu_tab"], __th_8);
    xa_cmod_emit_data(
        vec![
            48,
            xa_md_bytes_loop(
                vec![
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    1,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    128,
                    1,
                    2,
                    4,
                    8,
                    16,
                    32,
                    64,
                    128,
                    1,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    11,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0,
                    4,
                    0
                ],
                None
            )
        ],
        __th_9
    )
}

/// Dispatch R5 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R5 leaf).
pub fn xa_x64_r5_media_leaf_ir(fname: Val) -> Val {
    if (fname == "rt_r5_png_unfilter_hw") {
        xa_r5x_png_unfilter_ir()
    } else if (fname == "rt_r5_vp8l_xform_hw") {
        xa_r5x_vp8l_xform_ir()
    } else if (fname == "rt_r5_idct8x8_hw") {
        xa_r5x_idct8x8_ir()
    } else if (fname == "rt_r5_fdct8x8_hw") {
        xa_r5x_fdct8x8_ir()
    } else if (fname == "rt_r5_vp8_lpf_hw") {
        xa_r5x_vp8_lpf_ir()
    } else {
        None
    }
}

