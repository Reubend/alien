// [Alien pure view (rust) | 342 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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

// local
fn xa_simd_bytes_loop(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_simd_bytes_loop(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

// local
fn xa_simd_emit(acc: Val, bs: Val) -> Val {
    xa_asm(acc, ascii(xa_simd_bytes_loop(bs, None)))
}

// local
fn xa_simd_le_loop(v: Val, n: Val, acc: Val) -> Val {
    if (n == 0) {
        reverse(acc)
    } else {
        xa_simd_le_loop((v >> 8), (n - 1), cons((v & 255), acc))
    }
}

// local
fn xa_simd_le(v: Val, n: Val) -> Val {
    xa_simd_le_loop(v, n, None)
}

// local
fn xa_simd_modrm(reg: Val, rm: Val) -> Val {
    (192 + (al_mod(reg, 8) * 8) + al_mod(rm, 8))
}

// local
fn xa_simd_memopn(reg: Val, base: Val, disp: Val, sc: Val) -> Val {
    let r = al_mod(reg, 8);
    let b = al_mod(base, 8);
    let sib = (if (b == 4) { vec![36] } else { None });
    let sd = al_div(disp, sc);
    if ((disp == 0) && (!(b == 5))) {
        cons(((r * 8) + b), sib)
    } else if (((sd * sc) == disp) && (sd >= -128) && (sd <= 127)) {
        cons((64 + (r * 8) + b), append(sib, vec![(sd & 255)]))
    } else {
        cons((128 + (r * 8) + b), append(sib, xa_simd_le(disp, 4)))
    }
}

// local
fn xa_simd_memop(reg: Val, base: Val, disp: Val) -> Val {
    xa_simd_memopn(reg, base, disp, 1)
}

// local
fn xa_simd_rex(reg: Val, rm: Val) -> Val {
    (64 + (if (reg >= 8) { 4 } else { 0 }) + (if (rm >= 8) { 1 } else { 0 }))
}

// local
fn xa_simd_gm(acc: Val, opcs: Val, reg: Val, base: Val, disp: Val, tail_2: Val) -> Val {
    let rx = (72 + (if (reg >= 8) { 4 } else { 0 }) + (if (base >= 8) { 1 } else { 0 }));
    xa_simd_emit(acc, cons(rx, append(opcs, append(xa_simd_memop(reg, base, disp), tail_2))))
}

// local
fn xa_simd_ldq(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![139], r, base, disp, None)
}

// local
fn xa_simd_stq(acc: Val, base: Val, disp: Val, r: Val) -> Val {
    xa_simd_gm(acc, vec![137], r, base, disp, None)
}

// local
fn xa_simd_addq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![3], r, base, disp, None)
}

// local
fn xa_simd_adcq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![19], r, base, disp, None)
}

// local
fn xa_simd_xorq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![51], r, base, disp, None)
}

// local
fn xa_simd_imulq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![15, 175], r, base, disp, None)
}

// local
fn xa_simd_adc_ri8(acc: Val, r: Val, imm: Val) -> Val {
    xa_simd_emit(acc, vec![(72 + (if (r >= 8) { 1 } else { 0 })), 131, (208 + al_mod(r, 8)), (imm & 255)])
}

// local
fn xa_simd_store_u32s(acc: Val, tmp: Val, off: Val, ws: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_simd_store_u32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))
    }
}

/// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm).
// local
fn xa_simd_evp(ll: Val, pp: Val, mm: Val, w: Val, v: Val, reg: Val, rm: Val, mem: Val) -> Val {
    vec![
        98,
        ((if ((reg & 8) == 0) { 128 } else { 0 }) + (if (al_truthy(&(mem)) || (rm < 16)) { 64 } else { 0 }) + (if ((rm & 8) == 0) { 32 } else { 0 }) + (if (reg < 16) { 16 } else { 0 }) + mm),
        ((w * 128) + ((15 - (v & 15)) * 8) + 4 + pp),
        ((ll * 32) + (if (v < 16) { 8 } else { 0 }))
    ]
}

// local
fn xa_simd_ev(acc: Val, ll: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    xa_simd_emit(acc, append(
        xa_simd_evp(ll, pp, mm, w, v, reg, rm, None),
        cons(opc, cons(xa_simd_modrm(reg, rm), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

// local
fn xa_simd_evm(acc: Val, ll: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, base: Val, disp: Val, n: Val, imm: Val) -> Val {
    xa_simd_emit(acc, append(
        xa_simd_evp(ll, pp, mm, w, v, reg, base, true),
        cons(opc, append(xa_simd_memopn(reg, base, disp, n), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

/// ZMM (512-bit) EVEX helpers.
// local
fn xa_simd_z3(acc: Val, mm: Val, w: Val, opc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, mm, w, a, opc, dst, b, imm)
}

// local
fn xa_simd_zld(acc: Val, z: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 2, 1, 1, 0, 111, z, base, disp, 64, -1)
}

// local
fn xa_simd_zst(acc: Val, base: Val, disp: Val, z: Val) -> Val {
    xa_simd_evm(acc, 2, 2, 1, 1, 0, 127, z, base, disp, 64, -1)
}

// local
fn xa_simd_zxor(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_z3(acc, 1, 0, 239, dst, a, b, -1)
}

// local
fn xa_simd_zxorm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 1, 0, a, 239, dst, base, disp, 64, -1)
}

// local
fn xa_simd_zaddd(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_z3(acc, 1, 0, 254, dst, a, b, -1)
}

// local
fn xa_simd_zadddm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 1, 0, a, 254, dst, base, disp, 64, -1)
}

// local
fn xa_simd_zprold(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 0, dst, 114, 1, src, imm)
}

// local
fn xa_simd_zpshufd(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 0, 0, 112, dst, src, imm)
}

// local
fn xa_simd_zshuf64(acc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_z3(acc, 3, 1, 67, dst, a, b, imm)
}

// local
fn xa_simd_zpunpckldq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_z3(acc, 1, 0, 98, dst, a, b, -1)
}

// local
fn xa_simd_zpunpckhdq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_z3(acc, 1, 0, 106, dst, a, b, -1)
}

// local
fn xa_simd_zbcast(acc: Val, z: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 2, 0, 0, 90, z, base, disp, 16, -1)
}

// local
fn xa_simd_zbcastd(acc: Val, z: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 2, 0, 0, 88, z, base, disp, 4, -1)
}

// local
fn xa_simd_zbcastq(acc: Val, z: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 2, 1, 0, 89, z, base, disp, 8, -1)
}

// local
fn xa_simd_zbcastqr(acc: Val, z: Val, x: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 2, 1, 0, 89, z, x, -1)
}

// local
fn xa_simd_vmovq_rx(acc: Val, gpr: Val, x: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, 0, 126, x, gpr, -1)
}

// local
fn xa_simd_vmovq_xr(acc: Val, x: Val, gpr: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, 0, 110, x, gpr, -1)
}

// local
fn xa_simd_vmovq64(acc: Val, ll: Val, dst: Val, src: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, 0, 111, dst, src, -1)
}

// local
fn xa_simd_vpxorq(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, a, 239, dst, b, -1)
}

// local
fn xa_simd_pmadd52l(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 2, 1, a, 180, dst, b, -1)
}

// local
fn xa_simd_pmadd52h(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 2, 1, a, 181, dst, b, -1)
}

// local
fn xa_simd_zpmadd52lm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 2, 1, a, 180, dst, base, disp, 64, -1)
}

// local
fn xa_simd_zpmadd52hm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 2, 1, a, 181, dst, base, disp, 64, -1)
}

// local
fn xa_simd_zclmul(acc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_z3(acc, 3, 0, 68, dst, a, b, imm)
}

// local
fn xa_simd_ztern(acc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_z3(acc, 3, 1, 37, dst, a, b, imm)
}

// local
fn xa_simd_zslldq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 0, dst, 115, 7, src, imm)
}

// local
fn xa_simd_zsrldq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 0, dst, 115, 3, src, imm)
}

// local
fn xa_simd_xxor(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 0, a, 239, dst, b, -1)
}

// local
fn xa_simd_zaesenc(acc: Val, dst: Val, a: Val, b: Val, last: Val) -> Val {
    xa_simd_z3(acc, 2, 0, (if al_truthy(&(last)) { 221 } else { 220 }), dst, a, b, -1)
}

// local
fn xa_simd_p5_unpckl(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 1, a, 108, dst, b, -1)
}

// local
fn xa_simd_p5_unpckh(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 1, 1, a, 109, dst, b, -1)
}

// local
fn xa_simd_p5_mulq(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, a, 244, dst, b, -1)
}

// local
fn xa_simd_p5_addq(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, a, 212, dst, b, -1)
}

// local
fn xa_simd_p5_andq(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, a, 219, dst, b, -1)
}

// local
fn xa_simd_p5_orq(acc: Val, ll: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, a, 235, dst, b, -1)
}

// local
fn xa_simd_p5_srlq(acc: Val, ll: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, dst, 115, 2, src, imm)
}

// local
fn xa_simd_p5_sllq(acc: Val, ll: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, dst, 115, 6, src, imm)
}

// local
fn xa_simd_xld64(acc: Val, x: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 0, 2, 1, 1, 0, 111, x, base, disp, 16, -1)
}

// local
fn xa_simd_xst64(acc: Val, base: Val, disp: Val, x: Val) -> Val {
    xa_simd_evm(acc, 0, 2, 1, 1, 0, 127, x, base, disp, 16, -1)
}

/// YMM/XMM EVEX helpers (for 4-word AVX-512VL SHA-512 and 25-lane AVX-512VL Keccak-f[1600]).
// local
fn xa_simd_xldq(acc: Val, x: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 0, 2, 1, 1, 0, 126, x, base, disp, 8, -1)
}

// local
fn xa_simd_xstq(acc: Val, base: Val, disp: Val, x: Val) -> Val {
    xa_simd_evm(acc, 0, 1, 1, 1, 0, 214, x, base, disp, 8, -1)
}

// local
fn xa_simd_xmov64(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, 0, 111, dst, src, -1)
}

// local
fn xa_simd_xxorq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, a, 239, dst, b, -1)
}

// local
fn xa_simd_xprolq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, dst, 114, 1, src, imm)
}

// local
fn xa_simd_yld64(acc: Val, y: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 1, 2, 1, 1, 0, 111, y, base, disp, 32, -1)
}

// local
fn xa_simd_yst64(acc: Val, base: Val, disp: Val, y: Val) -> Val {
    xa_simd_evm(acc, 1, 2, 1, 1, 0, 127, y, base, disp, 32, -1)
}

// local
fn xa_simd_ypshufb(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 2, 0, a, 0, dst, b, -1)
}

// local
fn xa_simd_ypaddq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 1, 1, a, 212, dst, b, -1)
}

// local
fn xa_simd_ypaddqm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 1, 1, 1, 1, a, 212, dst, base, disp, 32, -1)
}

// local
fn xa_simd_xpaddq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_ev(acc, 0, 1, 1, 1, a, 212, dst, b, -1)
}

// local
fn xa_simd_yprorq(acc: Val, ll: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, dst, 114, 0, src, imm)
}

// local
fn xa_simd_ysrlq(acc: Val, ll: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 1, 1, dst, 115, 2, src, imm)
}

// local
fn xa_simd_ytern(acc: Val, ll: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_ev(acc, ll, 1, 3, 1, a, 37, dst, b, imm)
}

// local
fn xa_simd_yalignq(acc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 3, 1, a, 3, dst, b, imm)
}

// local
fn xa_simd_yext128(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 3, 1, 0, 57, src, dst, imm)
}

// local
fn xa_simd_yext32x4(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 3, 0, 0, 57, src, dst, imm)
}

// local
fn xa_simd_yins128(acc: Val, dst: Val, a: Val, b: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 1, 1, 3, 1, a, 56, dst, b, imm)
}

/// Legacy SSE AES-NI / PCLMULQDQ / BMI1 / BMI2 helpers.
// local
fn xa_simd_sse2(acc: Val, opc2: Val, dst: Val, src: Val) -> Val {
    let rx = xa_simd_rex(dst, src);
    xa_simd_emit(acc, append(
        (if (rx == 64) { vec![102, 15] } else { vec![102, rx, 15] }),
        vec![opc2, xa_simd_modrm(dst, src)]
    ))
}

// local
fn xa_simd_sse38(acc: Val, opc3: Val, dst: Val, src: Val) -> Val {
    let rx = xa_simd_rex(dst, src);
    xa_simd_emit(acc, append(
        (if (rx == 64) { vec![102, 15, 56] } else { vec![102, rx, 15, 56] }),
        vec![opc3, xa_simd_modrm(dst, src)]
    ))
}

// local
fn xa_simd_sse3a(acc: Val, opc3: Val, dst: Val, src: Val, imm: Val) -> Val {
    let rx = xa_simd_rex(dst, src);
    xa_simd_emit(acc, append(
        (if (rx == 64) { vec![102, 15, 58] } else { vec![102, rx, 15, 58] }),
        vec![opc3, xa_simd_modrm(dst, src), imm]
    ))
}

// local
fn xa_simd_aesenc(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse38(acc, 220, dst, src)
}

// local
fn xa_simd_aesenclast(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse38(acc, 221, dst, src)
}

// local
fn xa_simd_aesimc(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse38(acc, 219, dst, src)
}

// local
fn xa_simd_aesdec(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse38(acc, 222, dst, src)
}

// local
fn xa_simd_aesdeclast(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse38(acc, 223, dst, src)
}

// local
fn xa_simd_aeskeygen(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_sse3a(acc, 223, dst, src, imm)
}

// local
fn xa_simd_pclmul(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_sse3a(acc, 68, dst, src, imm)
}

// local
fn xa_simd_pslldq(acc: Val, dst: Val, imm: Val) -> Val {
    let rx = xa_simd_rex(0, dst);
    xa_simd_emit(acc, append(
        (if (rx == 64) { vec![102, 15] } else { vec![102, rx, 15] }),
        vec![115, xa_simd_modrm(7, dst), imm]
    ))
}

// local
fn xa_simd_pand(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse2(acc, 219, dst, src)
}

// local
fn xa_simd_por(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse2(acc, 235, dst, src)
}

// local
fn xa_simd_punpcklqdq(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse2(acc, 108, dst, src)
}

// local
fn xa_simd_paddd(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_sse2(acc, 254, dst, src)
}

// local
fn xa_simd_rorx(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_emit(acc, vec![
        196,
        ((if (dst >= 8) { 0 } else { 128 }) + 64 + (if (src >= 8) { 0 } else { 32 }) + 3),
        251,
        240,
        xa_simd_modrm(dst, src),
        imm
    ])
}

// local
fn xa_simd_andn(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_emit(acc, vec![
        196,
        ((if (dst >= 8) { 0 } else { 128 }) + 64 + (if (b >= 8) { 0 } else { 32 }) + 2),
        (128 + ((15 - a) * 8)),
        242,
        xa_simd_modrm(dst, b)
    ])
}

// local
fn xa_simd_mulx(acc: Val, hi: Val, lo: Val, src: Val) -> Val {
    xa_simd_emit(acc, vec![
        196,
        ((if (hi >= 8) { 0 } else { 128 }) + 64 + (if (src >= 8) { 0 } else { 32 }) + 2),
        (128 + ((15 - lo) * 8) + 3),
        246,
        xa_simd_modrm(hi, src)
    ])
}

// local
fn xa_simd_mulx_m(acc: Val, hi: Val, lo: Val, base: Val, disp: Val) -> Val {
    xa_simd_emit(acc, cons(
        196,
        cons(
            ((if (hi >= 8) { 0 } else { 128 }) + 64 + (if (base >= 8) { 0 } else { 32 }) + 2),
            cons((128 + ((15 - lo) * 8) + 3), cons(246, xa_simd_memop(hi, base, disp)))
        )
    ))
}

// local
fn xa_simd_vzeroall(acc: Val) -> Val {
    xa_simd_emit(acc, vec![197, 252, 119])
}

// local
fn xa_simd_vzeroupper(acc: Val) -> Val {
    xa_simd_emit(acc, vec![197, 248, 119])
}

// local
fn xa_simd_zero_hi_zmms(acc: Val, i: Val, end: Val) -> Val {
    if (i > end) {
        acc
    } else {
        xa_simd_zero_hi_zmms(xa_simd_zxor(acc, i, i, i), (i + 1), end)
    }
}

// local
fn xa_simd_wipe64(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_simd_wipe64(xa_simd_zst(acc, 4, off, 0), (off + 64), (n - 1))
    }
}

// local
fn xa_simd_wipe16(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_simd_wipe16(xa_asm(acc, movdqu_mx(4, off, 1)), (off + 16), (n - 1))
    }
}

// local
fn xa_simd_zero_xmms(acc: Val, i: Val) -> Val {
    if (i > 15) {
        acc
    } else {
        xa_simd_zero_xmms(xa_asm(acc, pxor_xx(i, i)), (i + 1))
    }
}

/// Accumulate 5-term Poly1305 dot product into `dst` (clobbers 29).
// local
fn xa_simd_p5_dot(acc: Val, ll: Val, dst: Val, b0: Val, b1: Val, b2: Val, b3: Val, b4: Val) -> Val {
    let a0 = xa_simd_p5_mulq(acc, ll, dst, 0, b0);
    let a1 = xa_simd_p5_addq(xa_simd_p5_mulq(a0, ll, 29, 1, b1), ll, dst, dst, 29);
    let a2 = xa_simd_p5_addq(xa_simd_p5_mulq(a1, ll, 29, 2, b2), ll, dst, dst, 29);
    let a3 = xa_simd_p5_addq(xa_simd_p5_mulq(a2, ll, 29, 3, b3), ll, dst, dst, 29);
    xa_simd_p5_addq(xa_simd_p5_mulq(a3, ll, 29, 4, b4), ll, dst, dst, 29)
}

/// Multiply 5-limb radix-2^26 H (regs 0..4) by R (regs 5..9) and S=5*R[1..4] (regs 10..13), mask 0x3FFFFFF in 14.
/// Works identically at ll=0 (scalar XMM r^k setup) and ll=2 (8-way ZMM bulk). Clobbers 24..29.
// local
fn xa_simd_p5_mul(acc: Val, ll: Val) -> Val {
    let a0 = xa_simd_p5_dot(acc, ll, 24, 5, 13, 12, 11, 10);
    let a1 = xa_simd_p5_dot(a0, ll, 25, 6, 5, 13, 12, 11);
    let a2 = xa_simd_p5_dot(a1, ll, 26, 7, 6, 5, 13, 12);
    let a3 = xa_simd_p5_dot(a2, ll, 27, 8, 7, 6, 5, 13);
    let a4 = xa_simd_p5_dot(a3, ll, 28, 9, 8, 7, 6, 5);
    let a5 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a4, ll, 29, 24, 26), ll, 0, 24, 14), ll, 25, 25, 29);
    let a6 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a5, ll, 29, 25, 26), ll, 1, 25, 14), ll, 26, 26, 29);
    let a7 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a6, ll, 29, 26, 26), ll, 2, 26, 14), ll, 27, 27, 29);
    let a8 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a7, ll, 29, 27, 26), ll, 3, 27, 14), ll, 28, 28, 29);
    let a9 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a8, ll, 29, 28, 26), ll, 4, 28, 14), ll, 0, 0, 29);
    let a10 = xa_simd_p5_addq(xa_simd_p5_sllq(a9, ll, 29, 29, 2), ll, 0, 0, 29);
    xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a10, ll, 29, 0, 26), ll, 0, 0, 14), ll, 1, 1, 29)
}

/// Unpack 8 x 16-byte ciphertext blocks at [rcx + 0..127] (advancing rcx += 128) in lane order (0,4,1,5,2,6,3,7)
/// and add them (+2^128 pad bit in zmm15) into ZMM limbs 0..4 (clobbers 24, 25, 29, 30).
// local
fn xa_simd_p5_addchunk(acc: Val) -> Val {
    let a0 = xa_simd_p5_unpckh(xa_simd_p5_unpckl(xa_simd_zld(xa_simd_zld(acc, 24, 1, 0), 25, 1, 64), 29, 24, 25), 30, 24, 25);
    let a1 = xa_simd_p5_addq(xa_simd_p5_andq(a0, 2, 24, 29, 14), 2, 0, 0, 24);
    let a2 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a1, 2, 24, 29, 26), 2, 24, 24, 14), 2, 1, 1, 24);
    let a3 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_orq(xa_simd_p5_sllq(xa_simd_p5_srlq(a2, 2, 24, 29, 52), 2, 25, 30, 12), 2, 24, 24, 25), 2, 24, 24, 14), 2, 2, 2, 24);
    let a4 = xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a3, 2, 24, 30, 14), 2, 24, 24, 14), 2, 3, 3, 24);
    let a5 = xa_simd_p5_addq(xa_simd_p5_orq(xa_simd_p5_srlq(a4, 2, 24, 30, 40), 2, 24, 24, 15), 2, 4, 4, 24);
    xa_asm(a5, add_ri(1, 128))
}

/// Store low 64 bits of xmm(li) (li=0..4) into lane `ln` of R_comb ([rsp+1536+64*li+8*ln]) and 5x into S_comb (li>=1).
// local
fn xa_simd_p5_stlane(acc: Val, li: Val, ln: Val) -> Val {
    if (li > 4) {
        acc
    } else {
        let a0 = xa_asm(
            xa_simd_xst64(acc, 4, 2720, li),
            mov_rm(0, 4, 2720),
            mov_mr(4, (1536 + (64 * li) + (8 * ln)), 0)
        );
        let a1 = if (li > 0) {
            xa_asm(
                a0,
                mov_rr(8, 0),
                shl_ri(8, 2),
                add_rr(8, 0),
                mov_mr(4, (1856 + (64 * (li - 1)) + (8 * ln)), 8)
            )
        } else {
            a0
        };
        xa_simd_p5_stlane(a1, (li + 1), ln)
    }
}

/// Precompute r^1..r^8 into R_comb/S_comb (lanes 7,5,3,1,6,4,2,0 for k=1..8) and broadcast r^8 into R8/S8.
// local
fn xa_simd_p5_pows(acc: Val, lanes: Val) -> Val {
    let ln = head(lanes);
    let a0 = xa_simd_p5_stlane(acc, 0, ln);
    if tail(lanes).is_none() {
        let b0 = xa_simd_p5_bcast_r8(a0, 0);
        let b1 = xa_simd_p5_bcast_s8(b0, 1);
        b1
    } else {
        xa_simd_p5_pows(xa_simd_p5_mul(a0, 0), tail(lanes))
    }
}

// local
fn xa_simd_p5_bcast_r8(acc: Val, li: Val) -> Val {
    if (li > 4) {
        acc
    } else {
        let a0 = xa_asm(xa_simd_xst64(acc, 4, 2720, li), mov_rm(0, 4, 2720), mov_mr(4, 2728, 0));
        let a1 = xa_simd_zst(xa_simd_zbcast(a0, 24, 4, 2720), 4, (2112 + (64 * li)), 24);
        xa_simd_p5_bcast_r8(a1, (li + 1))
    }
}

// local
fn xa_simd_p5_bcast_s8(acc: Val, li: Val) -> Val {
    if (li > 4) {
        acc
    } else {
        let a0 = xa_asm(
            xa_simd_xst64(acc, 4, 2720, li),
            mov_rm(0, 4, 2720),
            mov_rr(8, 0),
            shl_ri(8, 2),
            add_rr(8, 0),
            mov_mr(4, 2720, 8),
            mov_mr(4, 2728, 8)
        );
        let a1 = xa_simd_zst(xa_simd_zbcast(a0, 24, 4, 2720), 4, (2432 + (64 * (li - 1))), 24);
        xa_simd_p5_bcast_s8(a1, (li + 1))
    }
}

/// Initialize 8-way Poly1305 tables (R_comb, S_comb, R8, S8) + constants M26/PAD24, unpack scalar h_aad into H lane 0.
// local
fn xa_simd_p5_init(acc: Val) -> Val {
    let a0 = xa_simd_xld64(xa_asm(
        acc,
        mov_ri(10, 67108863),
        mov_rr(0, 11),
        and_rr(0, 10),
        mov_mr(4, 1168, 0),
        mov_rr(0, 11),
        shr_ri(0, 26),
        and_rr(0, 10),
        mov_mr(4, 1176, 0),
        mov_rm(8, 4, 1064),
        mov_rr(0, 11),
        shr_ri(0, 52),
        mov_rr(9, 8),
        shl_ri(9, 12),
        or_rr(0, 9),
        and_rr(0, 10),
        mov_mr(4, 1184, 0),
        mov_rr(0, 8),
        shr_ri(0, 14),
        and_rr(0, 10),
        mov_mr(4, 1192, 0),
        mov_rr(0, 8),
        shr_ri(0, 40),
        mov_mr(4, 1200, 0),
        mov_mr(4, 2688, 10),
        mov_mr(4, 2696, 10),
        mov_ri(0, 16777216),
        mov_mr(4, 2704, 0),
        mov_mr(4, 2712, 0)
    ), 14, 4, 2688);
    let a1 = xa_simd_p5_ld_r1(a0, 0);
    let a2 = xa_simd_p5_pows(a1, vec![7, 5, 3, 1, 6, 4, 2, 0]);
    let a3 = xa_simd_wipe64(xa_simd_zxor(a2, 0, 0, 0), 1216, 5);
    let a4 = xa_asm(
        a3,
        mov_ri(10, 67108863),
        mov_rr(0, 14),
        and_rr(0, 10),
        mov_mr(4, 1216, 0),
        mov_rr(0, 14),
        shr_ri(0, 26),
        and_rr(0, 10),
        mov_mr(4, 1280, 0),
        mov_rr(0, 14),
        shr_ri(0, 52),
        mov_rr(9, 3),
        shl_ri(9, 12),
        or_rr(0, 9),
        and_rr(0, 10),
        mov_mr(4, 1344, 0),
        mov_rr(0, 3),
        shr_ri(0, 14),
        and_rr(0, 10),
        mov_mr(4, 1408, 0),
        mov_rr(0, 3),
        shr_ri(0, 40),
        mov_rr(9, 5),
        shl_ri(9, 24),
        or_rr(0, 9),
        mov_mr(4, 1472, 0)
    );
    a4
}

// local
fn xa_simd_p5_ld_r1(acc: Val, li: Val) -> Val {
    if (li > 4) {
        acc
    } else {
        let a0 = xa_simd_xld64(xa_simd_xld64(xa_asm(acc, mov_rm(0, 4, (1168 + (8 * li))), mov_mr(4, 2720, 0), xor_rr(8, 8), mov_mr(4, 2728, 8)), li, 4, 2720), (li + 5), 4, 2720);
        let a1 = if (li > 0) {
            xa_simd_p5_addq(xa_simd_p5_sllq(a0, 0, (li + 9), li, 2), 0, (li + 9), (li + 9), li)
        } else {
            a0
        };
        xa_simd_p5_ld_r1(a1, (li + 1))
    }
}

/// Load ZMM Poly1305 state (H in 0..4, R in 5..9, S in 10..13, M26 in 14, PAD24 in 15) from stack offsets `roff`/`soff`.
// local
fn xa_simd_p5_load_state(acc: Val, roff: Val, soff: Val) -> Val {
    let a0 = xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zld(acc, 0, 4, 1216), 1, 4, 1280), 2, 4, 1344), 3, 4, 1408), 4, 4, 1472);
    let a1 = xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zld(a0, 5, 4, roff), 6, 4, (roff + 64)), 7, 4, (roff + 128)), 8, 4, (roff + 192)), 9, 4, (roff + 256));
    let a2 = xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zld(a1, 10, 4, soff), 11, 4, (soff + 64)), 12, 4, (soff + 128)), 13, 4, (soff + 192));
    xa_simd_zbcast(xa_simd_zbcast(a2, 14, 4, 2688), 15, 4, 2704)
}

// local
fn xa_simd_p5_store_h(acc: Val) -> Val {
    xa_simd_zst(xa_simd_zst(xa_simd_zst(xa_simd_zst(xa_simd_zst(acc, 4, 1216, 0), 4, 1280, 1), 4, 1344, 2), 4, 1408, 3), 4, 1472, 4)
}

/// Run `cnt` iterations of `H = mul5(H, R8) + chunk` (each chunk = 128 B).
// local
fn xa_simd_p5_steps(acc: Val, cnt: Val) -> Val {
    if (cnt == 0) {
        acc
    } else {
        xa_simd_p5_steps(xa_simd_p5_addchunk(xa_simd_p5_mul(acc, 2)), (cnt - 1))
    }
}

/// Horizontally sum all 8 qwords of zmm(li) (li=0..4) and store low 64 bits to [rsp + 1168 + 8*li] (uses 24).
// local
fn xa_simd_p5_hsum(acc: Val, li: Val) -> Val {
    if (li > 4) {
        acc
    } else {
        let a0 = xa_simd_p5_addq(xa_simd_zshuf64(acc, 24, li, li, 238), 2, li, li, 24);
        let a1 = xa_simd_p5_addq(xa_simd_zshuf64(a0, 24, li, li, 85), 2, li, li, 24);
        let a2 = xa_simd_p5_addq(xa_simd_zpshufd(a1, 24, li, 78), 2, li, li, 24);
        let a3 = xa_asm(xa_simd_xst64(a2, 4, 2720, li), mov_rm(0, 4, 2720), mov_mr(4, (1168 + (8 * li)), 0));
        xa_simd_p5_hsum(a3, (li + 1))
    }
}

/// Finalize 8-way ZMM Poly1305: multiply H by R_comb, horizontal sum, carry-propagate 5 limbs -> scalar (r14, rbx=3, rbp=5).
// local
fn xa_simd_p5_finish(acc: Val) -> Val {
    let a0 = xa_simd_p5_hsum(xa_simd_p5_mul(xa_simd_p5_load_state(acc, 1536, 1856), 2), 0);
    xa_asm(
        a0,
        mov_rm(8, 4, 1168),
        mov_rm(9, 4, 1176),
        mov_rm(10, 4, 1184),
        mov_rm(2, 4, 1192),
        mov_rm(0, 4, 1200),
        mov_ri(14, 67108863),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(3, 0),
        shr_ri(3, 26),
        and_rr(0, 14),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(14, 9),
        shl_ri(14, 26),
        or_rr(14, 8),
        mov_rr(3, 10),
        shl_ri(3, 52),
        or_rr(14, 3),
        mov_rr(3, 10),
        shr_ri(3, 12),
        shl_ri(2, 14),
        or_rr(3, 2),
        mov_rr(5, 0),
        shl_ri(5, 40),
        or_rr(3, 5),
        mov_rr(5, 0),
        shr_ri(5, 24)
    )
}

// local
fn xa_simd_poly_blk(acc: Val, base: Val, disp: Val) -> Val {
    let a0 = xa_simd_adc_ri8(xa_simd_adcq_m(xa_simd_addq_m(acc, 14, base, disp), 3, base, (disp + 8)), 5, 1);
    let a1 = xa_simd_mulx_m(xa_simd_mulx(xa_asm(a0, mov_rr(2, 14)), 8, 14, 11), 10, 9, 4, 1064);
    let a2 = xa_simd_mulx_m(xa_asm(a1, mov_rr(2, 3)), 3, 0, 4, 1072);
    let a3 = xa_asm(xa_simd_mulx(xa_asm(a2, add_rr(14, 0), adc_rr(8, 3)), 3, 0, 11), add_rr(9, 0), adc_rr(10, 3));
    let a4 = xa_simd_adc_ri8(xa_asm(xa_simd_imulq_m(xa_asm(a3, mov_rr(3, 5)), 3, 4, 1072), add_rr(9, 3), mov_rr(3, 8)), 10, 0);
    xa_simd_adc_ri8(xa_simd_adc_ri8(xa_asm(
        a4,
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

// local
fn xa_simd_poly_buf(acc: Val, p: Val) -> Val {
    let a0 = xa_asm(acc, label(concat(p, "_16")), cmp_ri(6, 16), jcc("b", concat(p, "_rem")));
    let a1 = xa_asm(
        xa_simd_poly_blk(a0, 1, 0),
        add_ri(1, 16),
        sub_ri(6, 16),
        jmp(concat(p, "_16")),
        label(concat(p, "_rem")),
        cmp_ri(6, 0),
        jcc("e", concat(p, "_done")),
        xor_rr(0, 0)
    );
    let a2 = xa_asm(
        xa_simd_stq(xa_simd_stq(a1, 4, 1024, 0), 4, 1032, 0),
        xor_rr(7, 7),
        label(concat(p, "_cp")),
        movzx_rm8(0, 1, 0),
        mov_rr(8, 4),
        add_ri(8, 1024),
        add_rr(8, 7),
        mov_mr8(8, 0, 0),
        add_ri(1, 1),
        add_ri(7, 1),
        cmp_rr(7, 6),
        jcc("b", concat(p, "_cp"))
    );
    xa_asm(xa_simd_poly_blk(a2, 4, 1024), label(concat(p, "_done")))
}

// local
fn xa_simd_cc16_ad(acc: Val, rot: Val) -> Val {
    let a0 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(acc, 0, 0, 1), 4, 4, 5), 8, 8, 9), 12, 12, 13);
    let a1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(a0, 3, 3, 0), 7, 7, 4), 11, 11, 8), 15, 15, 12);
    xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(a1, 3, 3, rot), 7, 7, rot), 11, 11, rot), 15, 15, rot)
}

// local
fn xa_simd_cc16_cb(acc: Val, rot: Val) -> Val {
    let a0 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(acc, 2, 2, 3), 6, 6, 7), 10, 10, 11), 14, 14, 15);
    let a1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(a0, 1, 1, 2), 5, 5, 6), 9, 9, 10), 13, 13, 14);
    xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(xa_simd_zprold(a1, 1, 1, rot), 5, 5, rot), 9, 9, rot), 13, 13, rot)
}

// local
fn xa_simd_cc16_shuf(acc: Val, ib: Val, ic: Val, id: Val) -> Val {
    let a0 = xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(acc, 1, 1, ib), 5, 5, ib), 9, 9, ib), 13, 13, ib);
    let a1 = xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(a0, 2, 2, ic), 6, 6, ic), 10, 10, ic), 14, 14, ic);
    xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(xa_simd_zpshufd(a1, 3, 3, id), 7, 7, id), 11, 11, id), 15, 15, id)
}

/// Pure 16-block ZMM ChaCha20 double round (full 4-IPC vector speed, zero scalar stalls).
// local
fn xa_simd_cc16_dround(acc: Val) -> Val {
    let a0 = xa_simd_cc16_cb(xa_simd_cc16_ad(acc, 16), 12);
    let a1 = xa_simd_cc16_cb(xa_simd_cc16_ad(a0, 8), 7);
    let a2 = xa_simd_cc16_cb(xa_simd_cc16_ad(xa_simd_cc16_shuf(a1, 57, 78, 147), 16), 12);
    let a3 = xa_simd_cc16_cb(xa_simd_cc16_ad(a2, 8), 7);
    xa_simd_cc16_shuf(a3, 147, 78, 57)
}

/// Feed-forward + 4x4 128-bit transpose of group `g` (4 blocks = 256 B) using zmm24..27; XOR into [rdi] or store tail.
// local
fn xa_simd_cc16_out(acc: Val, g: Val, ks: Val) -> Val {
    let a = (4 * g);
    let b = (a + 1);
    let c = (a + 2);
    let d = (a + 3);
    let off = (256 * g);
    let a0 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(acc, a, a, 16), b, b, 17), c, c, 18), d, d, (19 + g));
    let a1 = xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(a0, 24, a, b, 68), 25, a, b, 238), 26, c, d, 68), 27, c, d, 238);
    let a2 = xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(a1, a, 24, 26, 136), b, 24, 26, 221), c, 25, 27, 136), d, 25, 27, 221);
    if al_truthy(&(ks)) {
        xa_simd_zst(xa_simd_zst(xa_simd_zst(xa_simd_zst(a2, 4, off, a), 4, (off + 64), b), 4, (off + 128), c), 4, (off + 192), d)
    } else {
        let x0 = xa_simd_zst(xa_simd_zxorm(a2, a, a, 6, off), 7, off, a);
        let x1 = xa_simd_zst(xa_simd_zxorm(x0, b, b, 6, (off + 64)), 7, (off + 64), b);
        let x2 = xa_simd_zst(xa_simd_zxorm(x1, c, c, 6, (off + 128)), 7, (off + 128), c);
        xa_simd_zst(xa_simd_zxorm(x2, d, d, 6, (off + 192)), 7, (off + 192), d)
    }
}

/// Load 16 blocks from zmm16..22, run 10 double rounds, output, step zmm19..22 += zmm23.
// local
fn xa_simd_cc16_batch(acc: Val, p: Val, ks: Val) -> Val {
    let a4 = xa_simd_cc16_dround(xa_asm(xa_simd_stq(xa_asm(xa_simd_cc16_ld(acc), mov_ri(0, 10)), 4, 1088, 0), label(concat(p, "_r"))));
    let a5 = xa_simd_stq(xa_asm(xa_simd_ldq(a4, 0, 4, 1088), sub_ri(0, 1)), 4, 1088, 0);
    xa_simd_cc16_fin(xa_asm(a5, jcc("ne", concat(p, "_r"))), ks)
}

/// Load the 16 horizontal blocks zmm0..15 from rows zmm16..22 (zmm27 = 0).
// local
fn xa_simd_cc16_ld(acc: Val) -> Val {
    let a0 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(acc, 27, 27, 27), 0, 16, 27), 1, 17, 27), 2, 18, 27), 3, 19, 27);
    let a1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(a0, 4, 16, 27), 5, 17, 27), 6, 18, 27), 7, 20, 27);
    let a2 = xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(a1, 8, 16, 27), 9, 17, 27), 10, 18, 27), 11, 21, 27);
    xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(a2, 12, 16, 27), 13, 17, 27), 14, 18, 27), 15, 22, 27)
}

/// Output the 16 blocks (per `ks`) and step the row-3 counters zmm19..22 by 16.
// local
fn xa_simd_cc16_fin(acc: Val, ks: Val) -> Val {
    let a8 = xa_simd_cc16_out(xa_simd_cc16_out(xa_simd_cc16_out(xa_simd_cc16_out(acc, 0, ks), 1, ks), 2, ks), 3, ks);
    xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(a8, 19, 19, 23), 20, 20, 23), 21, 21, 23), 22, 22, 23)
}

/// Horizontal 16-block batch (label prefix `p`) stitched 1:1 with the GPR block-0 double rounds (block 0 at
/// [rsp + 1104..1135]), then the output per `ks` (XOR [rsi] -> [rdi] from the reloaded ctx pointers when nil).
// local
fn xa_simd_cc16_batch_g1(acc: Val, p: Val, ks: Val) -> Val {
    let a0 = xa_asm(xa_simd_g1_init(xa_simd_cc16_ld(acc), 1056, 1104), label(concat(p, "_r")));
    let a1 = xa_simd_merge2(a0, reverse(xa_simd_g1_dround(None, 1104)), reverse(xa_simd_cc16_dround(None)));
    let a2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(a1, vec![131], 5, 4, 1152, vec![1]), jcc("ne", concat(p, "_r"))), 1056, 1104);
    xa_simd_cc16_fin((if al_truthy(&(ks)) { a2 } else { xa_asm(a2, mov_rm(6, 7, 32), mov_rm(7, 7, 48)) }), ks)
}

/// Poly1305 key from block 0 at [rsp + 1104], then the AAD pass (label prefix `p`) with rsi/rdi saved around it and
/// rcx back at the ciphertext base (H_aad left in r14/rbx/rbp).
// local
fn xa_simd_cc16_otk_aad(acc: Val, p: Val) -> Val {
    let a1 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_simd_cc16_otk(acc, 4, 1104), 4, 1104, 6), 4, 1112, 7),
        mov_rm(0, 4, 1056),
        mov_rm(1, 0, 16),
        mov_rm(6, 0, 24)
    );
    xa_asm(xa_simd_poly_buf(a1, p), mov_rm(6, 4, 1104), mov_rm(7, 4, 1112), mov_rm(1, 4, 1096))
}

/// One ChaCha20 step `x += y; z ^= x; z <<<= n` for each quarter round (a b c d GPRs) in `qs`, with x, y, z the words at
/// positions i, j, k (64-bit add/xor; the 32-bit rotate zero-extends, so only the low 32 bits of a word matter).
// local
fn xa_simd_g1_step(acc: Val, qs: Val, i: Val, j: Val, k: Val, n: Val) -> Val {
    if qs.is_none() {
        acc
    } else {
        let x = nth(i, head(qs));
        let y = nth(j, head(qs));
        let z = nth(k, head(qs));
        xa_simd_g1_step(xa_asm(acc, add_rr(x, y), xor_rr(z, x), ror_ri32(z, (32 - n))), tail(qs), i, j, k, n)
    }
}

/// The 4 steps of the quarter rounds `qs`, interleaved step by step.
// local
fn xa_simd_g1_qr(acc: Val, qs: Val) -> Val {
    xa_simd_g1_step(xa_simd_g1_step(xa_simd_g1_step(xa_simd_g1_step(acc, qs, 0, 1, 3, 16), qs, 2, 3, 1, 12), qs, 0, 1, 3, 8), qs, 2, 3, 1, 7)
}

/// GPR ChaCha20 block 0 of (key = [[ctx]] 32 B, nonce = [[ctx + 8]] 12 B), ctx at [rsp + cslot]: x0..x9 and x12..x15
/// are pinned to the 14 GPRs below and x10/x11 share r11, swapping through [rsp + off + 32/40], so 4 independent
/// quarter-round chains run with 1-cycle rotates (a 1-block SIMD layout is latency-bound behind its row shuffles).
/// Prologue: saves r12, r13, r15 at [rsp + off + 56..79], round counter 10 at [rsp + off + 48], loads the state.
// local
fn xa_simd_g1_init(acc: Val, cslot: Val, off: Val) -> Val {
    xa_asm(
        acc,
        mov_mr(4, (off + 56), 12),
        mov_mr(4, (off + 64), 13),
        mov_mr(4, (off + 72), 15),
        mov_ri(0, 10),
        mov_mr(4, (off + 48), 0),
        mov_rm(12, 4, cslot),
        mov_rm(13, 12, 8),
        mov_rm(12, 12, 0),
        mov_rm32(5, 12, 0),
        mov_rm32(6, 12, 4),
        mov_rm32(7, 12, 8),
        mov_rm32(8, 12, 12),
        mov_rm32(9, 12, 16),
        mov_rm32(10, 12, 20),
        mov_rm32(11, 12, 24),
        mov_rm32(0, 12, 28),
        mov_mr(4, (off + 40), 0),
        mov_rm32(15, 13, 8),
        mov_rm32(14, 13, 4),
        mov_rm32(13, 13, 0),
        xor_rr32(12, 12),
        mov_ri(0, 1634760805),
        mov_ri(1, 857760878),
        mov_ri(2, 2036477234),
        mov_ri(3, 1797285236)
    )
}

/// One GPR double round (column quarter rounds, x10 -> x11 swap, diagonal quarter rounds, x11 -> x10 swap).
// local
fn xa_simd_g1_dround(acc: Val, off: Val) -> Val {
    let a1 = xa_asm(
        xa_simd_g1_qr(acc, vec![vec![0, 5, 9, 12], vec![1, 6, 10, 13], vec![2, 7, 11, 14]]),
        mov_mr(4, (off + 32), 11),
        mov_rm(11, 4, (off + 40))
    );
    let a2 = xa_simd_g1_qr(xa_simd_g1_qr(a1, vec![vec![3, 8, 11, 15]]), vec![vec![1, 7, 11, 12], vec![2, 8, 9, 13], vec![3, 5, 10, 14]]);
    xa_simd_g1_qr(xa_asm(a2, mov_mr(4, (off + 40), 11), mov_rm(11, 4, (off + 32))), vec![vec![0, 6, 11, 15]])
}

/// Epilogue: feed-forward words 0..7 and store them (the Poly1305 one-time key r || s) at [rsp + off .. off + 31],
/// scrub the other GPRs, restore r12, r13, r15 and reload rdi = ctx.
// local
fn xa_simd_g1_fin(acc: Val, cslot: Val, off: Val) -> Val {
    xa_asm(
        acc,
        add_ri(0, 1634760805),
        add_ri(1, 857760878),
        add_ri(2, 2036477234),
        add_ri(3, 1797285236),
        mov_rm(9, 4, cslot),
        mov_rm(9, 9, 0),
        mov_rm32(10, 9, 0),
        add_rr(5, 10),
        mov_rm32(10, 9, 4),
        add_rr(6, 10),
        mov_rm32(10, 9, 8),
        add_rr(7, 10),
        mov_rm32(10, 9, 12),
        add_rr(8, 10),
        mov_mr32(4, off, 0),
        mov_mr32(4, (off + 4), 1),
        mov_mr32(4, (off + 8), 2),
        mov_mr32(4, (off + 12), 3),
        mov_mr32(4, (off + 16), 5),
        mov_mr32(4, (off + 20), 6),
        mov_mr32(4, (off + 24), 7),
        mov_mr32(4, (off + 28), 8),
        xor_rr(0, 0),
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(3, 3),
        xor_rr(5, 5),
        xor_rr(6, 6),
        xor_rr(8, 8),
        xor_rr(9, 9),
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(14, 14),
        mov_rm(12, 4, (off + 56)),
        mov_rm(13, 4, (off + 64)),
        mov_rm(15, 4, (off + 72)),
        mov_rm(7, 4, cslot)
    )
}

/// Alternate the instruction lists `r` and `v` one by one onto `acc` (stitching independent GPR and ZMM chains).
// local
fn xa_simd_merge2(acc: Val, r: Val, v: Val) -> Val {
    if (r.is_none() && v.is_none()) {
        acc
    } else if r.is_none() {
        xa_simd_merge2(cons(head(v), acc), r, tail(v))
    } else if v.is_none() {
        xa_simd_merge2(cons(head(r), acc), tail(r), v)
    } else {
        xa_simd_merge2(cons(head(v), cons(head(r), acc)), tail(r), tail(v))
    }
}

/// AVX2 leaf, 449..511 bytes or any open above 448 bytes (.Lcc_mb): the keystream batch (blocks 1..8 at
/// [rsp + 384..895]) stitched with the GPR block 0, whose key is taken before the keystream store overwrites
/// [rsp + 384], then the AAD and the payload (.Lcc_tgo).
// local
fn xa_simd_cc8_mid(acc: Val) -> Val {
    let a0 = xa_asm(xa_simd_g1_init(xa_aead_cc8_ld(xa_asm(acc, label(".Lcc_mb"))), 912, 384), label(".Lcc_mb_r"));
    let a1 = xa_simd_merge2(a0, reverse(xa_simd_g1_dround(None, 384)), reverse(xa_aead_cc8_dround(None, None, None)));
    let a2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(a1, vec![131], 5, 4, 432, vec![1]), jcc("ne", ".Lcc_mb_r")), 912, 384);
    xa_asm(
        xa_aead_cc8_aad(xa_aead_cc8_fin(xa_aead_cc8_poly_key(a2, 384), true), ".Lcc_maad"),
        jmp(".Lcc_tgo")
    )
}

/// XOR 16 x 32 bytes at [rsi] with the keystream at [rsp + 384..895] into [rdi] through ymm0 (in == out safe).
// local
fn xa_simd_ks_yxor(acc: Val, i: Val) -> Val {
    if (i > 15) {
        acc
    } else {
        let o = (32 * i);
        xa_simd_ks_yxor(xa_aead_yst(xa_aead_ypxor_m(xa_aead_yld(acc, 0, 6, o), 0, 0, 4, (384 + o)), 7, o, 0), (i + 1))
    }
}

/// VEX ymm ops for the 4-way Poly1305 below (VEX only: the AVX2 leaf also runs on hosts without AVX-512).
// local
fn xa_simd_vy_mulqm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 1, 0, a, 244, dst, base, disp, -1)
}

// local
fn xa_simd_vy_and(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, 219, dst, b, -1)
}

// local
fn xa_simd_vy_or(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, 235, dst, b, -1)
}

// local
fn xa_simd_vy_orm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 1, 0, a, 235, dst, base, disp, -1)
}

// local
fn xa_simd_vy_sllq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, dst, 115, 6, src, imm)
}

// local
fn xa_simd_vy_unpck(acc: Val, dst: Val, a: Val, b: Val, hi: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, (if al_truthy(&(hi)) { 109 } else { 108 }), dst, b, -1)
}

// local
fn xa_simd_vy_blendm(acc: Val, dst: Val, a: Val, base: Val, disp: Val, imm: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 3, 0, a, 2, dst, base, disp, imm)
}

// local
fn xa_simd_vy_bcastq(acc: Val, y: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 2, 0, 0, 89, y, base, disp, -1)
}

// local
fn xa_simd_vx_addq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 0, 1, 1, 0, a, 212, dst, b, -1)
}

// local
fn xa_simd_vx_movq_xr(acc: Val, x: Val, gpr: Val) -> Val {
    xa_simd_vx(acc, 0, 1, 1, 1, 0, 110, x, gpr, -1)
}

// local
fn xa_simd_vx_movq_rx(acc: Val, gpr: Val, x: Val) -> Val {
    xa_simd_vx(acc, 0, 1, 1, 1, 0, 126, x, gpr, -1)
}

/// d[k] = sum over i of H[i] * (R[k - i] or 5 R[k - i + 5]) from [rsp + roff] / [rsp + soff].
// local
fn xa_simd_p4_dot(acc: Val, k: Val, roff: Val, soff: Val, i: Val) -> Val {
    if (i > 4) {
        acc
    } else {
        let j = (k - i);
        let m = (if (j < 0) { (soff + (32 * (j + 4))) } else { (roff + (32 * j)) });
        xa_simd_p4_dot(if (i == 0) {
            xa_simd_vy_mulqm(acc, (5 + k), 0, 4, m)
        } else {
            xa_simd_vy_addq(xa_simd_vy_mulqm(acc, 10, i, 4, m), (5 + k), (5 + k), 10)
        }, k, roff, soff, (i + 1))
    }
}

/// Two independent carries: limb[o1] = d[s1] & mask, d[n1] += d[s1] >> 26, and the same for (s2, o2, n2); one when
/// s1 = s2.
// local
fn xa_simd_p4_carry2(acc: Val, s1: Val, o1: Val, n1: Val, s2: Val, o2: Val, n2: Val) -> Val {
    if (s1 == s2) {
        xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_srlq(acc, 10, s1, 26), o1, s1, 15), n1, n1, 10)
    } else {
        let a0 = xa_simd_vy_and(xa_simd_vy_and(xa_simd_vy_srlq(xa_simd_vy_srlq(acc, 10, s1, 26), 11, s2, 26), o1, s1, 15), o2, s2, 15);
        xa_simd_vy_addq(xa_simd_vy_addq(a0, n1, n1, 10), n2, n2, 11)
    }
}

/// H = H * (R at [rsp + roff], 5 R[1..4] at [rsp + soff]) mod 2^130 - 5, lazily carried into 26-bit limbs through two
/// interleaved chains (d0 -> d1 -> d2 -> h3 and d3 -> d4 -> 5 h0 -> h1), then h3 -> h4.
// local
fn xa_simd_p4_mul(acc: Val, roff: Val, soff: Val) -> Val {
    let a0 = xa_simd_p4_dot(xa_simd_p4_dot(xa_simd_p4_dot(xa_simd_p4_dot(xa_simd_p4_dot(acc, 0, roff, soff, 0), 1, roff, soff, 0), 2, roff, soff, 0), 3, roff, soff, 0), 4, roff, soff, 0);
    let a1 = xa_simd_p4_carry2(a0, 5, 0, 6, 8, 3, 9);
    let a2 = xa_simd_vy_and(xa_simd_vy_and(xa_simd_vy_srlq(xa_simd_vy_srlq(a1, 10, 6, 26), 11, 9, 26), 1, 6, 15), 4, 9, 15);
    let a3 = xa_simd_vy_addq(xa_simd_vy_addq(xa_simd_vy_sllq(xa_simd_vy_addq(a2, 7, 7, 10), 12, 11, 2), 0, 0, 11), 0, 0, 12);
    xa_simd_p4_carry2(xa_simd_p4_carry2(a3, 7, 2, 3, 0, 0, 1), 3, 3, 4, 3, 3, 4)
}

/// H += the 4 blocks at [rcx] (each with its 2^128 pad bit), rcx += 64.
// local
fn xa_simd_p4_add(acc: Val) -> Val {
    let a0 = xa_simd_vy_unpck(xa_simd_vy_ld(xa_simd_vy_ld(acc, 10, 1, 0), 11, 1, 32), 12, 10, 11, None);
    let a1 = xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_unpck(a0, 13, 10, 11, true), 10, 12, 15), 0, 0, 10);
    let a2 = xa_simd_vy_addq(xa_simd_vy_and(xa_simd_vy_srlq(a1, 10, 12, 26), 10, 10, 15), 1, 1, 10);
    let a3 = xa_simd_vy_or(xa_simd_vy_sllq(xa_simd_vy_srlq(a2, 10, 12, 52), 11, 13, 12), 10, 10, 11);
    let a4 = xa_simd_vy_srlq(xa_simd_vy_addq(xa_simd_vy_and(a3, 10, 10, 15), 2, 2, 10), 10, 13, 14);
    let a5 = xa_simd_vy_srlq(xa_simd_vy_addq(xa_simd_vy_and(a4, 10, 10, 15), 3, 3, 10), 10, 13, 40);
    xa_asm(xa_simd_vy_addq(xa_simd_vy_orm(a5, 10, 10, 4, 1600), 4, 4, 10), add_ri(1, 64))
}

/// Store ymm0..4 to [rsp + roff] and, when `s`, 5 * ymm1..4 to [rsp + soff].
// local
fn xa_simd_p4_st(acc: Val, roff: Val, soff: Val, s: Val, i: Val) -> Val {
    if (i > 4) {
        acc
    } else {
        let a0 = xa_simd_vy_st(acc, 4, (roff + (32 * i)), i);
        xa_simd_p4_st(if ((i == 0) || (!al_truthy(&(s)))) {
            a0
        } else {
            xa_simd_vy_st(xa_simd_vy_addq(xa_simd_vy_sllq(a0, 10, i, 2), 10, 10, i), 4, (soff + (32 * i) + -32), 10)
        }, roff, soff, s, (i + 1))
    }
}

/// Split the 130-bit value r14 (low), rbx (mid), rbp (top) into 26-bit limbs rax, r8, r9, r10, rdx (clobbers rbp).
// local
fn xa_simd_p4_split(acc: Val) -> Val {
    xa_asm(
        acc,
        mov_ri(2, 67108863),
        mov_rr(0, 14),
        and_rr(0, 2),
        mov_rr(8, 14),
        shr_ri(8, 26),
        and_rr(8, 2),
        mov_rr(9, 14),
        shr_ri(9, 52),
        mov_rr(10, 3),
        shl_ri(10, 12),
        or_rr(9, 10),
        and_rr(9, 2),
        mov_rr(10, 3),
        shr_ri(10, 14),
        and_rr(10, 2),
        mov_rr(2, 3),
        shr_ri(2, 40),
        shl_ri(5, 24),
        or_rr(2, 5)
    )
}

/// Horizontal sum of the 4 lanes of ymm i into GPR g (vextracti128, vpaddq, vpshufd, vpaddq, vmovq through xmm10).
// local
fn xa_simd_p4_hsum(acc: Val, i: Val, g: Val) -> Val {
    let a0 = xa_simd_vx(xa_simd_vx_addq(xa_simd_vx(acc, 1, 1, 3, 0, 0, 57, i, 10, 1), i, i, 10), 0, 1, 1, 0, 0, 112, 10, i, 78);
    xa_simd_vx_movq_rx(xa_simd_vx_addq(a0, i, i, 10), g, i)
}

/// RC limb i: r^4 (in ymm i) with lanes 1, 2, 3 blended from r^2, r^3 and r.
// local
fn xa_simd_p4_rc(acc: Val, i: Val) -> Val {
    if (i > 4) {
        acc
    } else {
        let o = (32 * i);
        let a0 = xa_simd_vy_blendm(xa_simd_vy_blendm(acc, i, i, 4, (1920 + o), 12), i, i, 4, (2080 + o), 48);
        xa_simd_p4_rc(xa_simd_vy_blendm(a0, i, i, 4, (1632 + o), 192), (i + 1))
    }
}

/// Carry the summed limbs r8, r9, r10, rax (limb 3), rdx (limb 4) and pack them into r14 (low), rbx (mid), rbp (top).
// local
fn xa_simd_p4_pack(acc: Val) -> Val {
    xa_asm(
        acc,
        mov_rr(3, 2),
        mov_rr(2, 0),
        mov_rr(0, 3),
        mov_ri(14, 67108863),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(3, 0),
        shr_ri(3, 26),
        and_rr(0, 14),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 26),
        and_rr(8, 14),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 26),
        and_rr(9, 14),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 26),
        and_rr(10, 14),
        add_rr(2, 3),
        mov_rr(3, 2),
        shr_ri(3, 26),
        and_rr(2, 14),
        add_rr(0, 3),
        mov_rr(14, 9),
        shl_ri(14, 26),
        or_rr(14, 8),
        mov_rr(3, 10),
        shl_ri(3, 52),
        or_rr(14, 3),
        mov_rr(3, 10),
        shr_ri(3, 12),
        shl_ri(2, 14),
        or_rr(3, 2),
        mov_rr(5, 0),
        shl_ri(5, 40),
        or_rr(3, 5),
        mov_rr(5, 0),
        shr_ri(5, 24)
    )
}

/// Open hash pass of the AVX2 leaf for in_len >= 1024 (.Lcc_vp; shorter inputs go straight to .Lcc_hrest): H_aad from
/// r14/rbx/rbp enters lane 0, every whole 64-byte chunk at rcx goes through the 4 lanes (H = H * r^4 + chunk), RC folds
/// the lanes, the sum is packed back into r14/rbx/rbp, the tables are wiped, and .Lcc_hrest hashes the tail.
// local
fn xa_simd_cc8_vpoly(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(".Lcc_vp"),
        mov_rm(0, 4, 952),
        cmp_ri(0, 1024),
        jcc("b", ".Lcc_hrest"),
        mov_ri(0, 67108863),
        mov_mr(4, 1568, 0),
        mov_ri(0, 16777216),
        mov_mr(4, 1600, 0),
        mov_mr(4, 2240, 14),
        mov_mr(4, 2248, 3),
        mov_mr(4, 2256, 5),
        mov_rr(14, 11),
        mov_rm(3, 4, 920),
        xor_rr(5, 5)
    );
    let a1 = xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_p4_split(a0), 15, 4, 1568), 14, 4, 1600);
    let a2 = xa_asm(
        xa_simd_vy_st(xa_simd_vy_st(a1, 4, 1568, 15), 4, 1600, 14),
        mov_mr(4, 1632, 0),
        mov_mr(4, 1664, 8),
        mov_mr(4, 1696, 9),
        mov_mr(4, 1728, 10),
        mov_mr(4, 1760, 2)
    );
    let a3 = xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_vy_bcastq(xa_simd_vy_bcastq(a2, 0, 4, 1632), 1, 4, 1664), 2, 4, 1696), 3, 4, 1728), 4, 4, 1760);
    let a4 = xa_simd_p4_mul(xa_simd_p4_st(a3, 1632, 1792, true, 0), 1632, 1792);
    let a5 = xa_simd_p4_mul(xa_simd_p4_st(a4, 1920, 0, None, 0), 1632, 1792);
    let a6 = xa_simd_p4_mul(xa_simd_p4_st(a5, 2080, 0, None, 0), 1632, 1792);
    let a9 = xa_asm(
        xa_simd_p4_st(xa_simd_p4_rc(xa_simd_p4_st(a6, 992, 1152, true, 0), 0), 1280, 1440, true, 0),
        mov_rm(14, 4, 2240),
        mov_rm(3, 4, 2248),
        mov_rm(5, 4, 2256)
    );
    let a10 = xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_vx_movq_xr(xa_simd_p4_split(a9), 0, 0), 1, 8), 2, 9), 3, 10), 4, 2);
    let a11 = xa_asm(xa_simd_p4_add(a10), jmp(".Lcc_vpc"), label(".Lcc_vpl"));
    let a12 = xa_asm(
        xa_simd_addq_m(xa_asm(
            xa_simd_p4_add(xa_simd_p4_mul(a11, 992, 1152)),
            label(".Lcc_vpc"),
            mov_rm(0, 4, 952),
            and_ri(0, -64)
        ), 0, 4, 968),
        cmp_rr(1, 0),
        jcc("b", ".Lcc_vpl")
    );
    let a13 = xa_simd_p4_hsum(xa_simd_p4_hsum(xa_simd_p4_hsum(xa_simd_p4_mul(a12, 1280, 1440), 0, 8), 1, 9), 2, 10);
    let a14 = xa_simd_p4_pack(xa_simd_p4_hsum(xa_simd_p4_hsum(a13, 3, 0), 4, 2));
    xa_asm(xa_simd_vy_wipe(xa_simd_vy_xor(a14, 0, 0, 0), 992, 40), jmp(".Lcc_hrest"))
}

/// AVX2 payload after the key and AAD (.Lcc_tgo): seal XORs the keystream at [rsp + 384] (.Lcc_txor); open only
/// hashes the input ciphertext (.Lcc_vp, then .Lcc_hrest) and, after its tag verified (.Lcc_dec), XORs the first 512
/// bytes (or a whole input below 512 bytes) with that kept keystream and the rest with batches from counter 9. Returns
/// 1 through .Lcc_exit.
// local
fn xa_simd_cc8_dec(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_cc8_vpoly(xa_asm(
            acc,
            label(".Lcc_tgo"),
            mov_rm(0, 4, 912),
            mov_rm(0, 0, 64),
            test_rr(0, 0),
            jcc("ne", ".Lcc_vp"),
            jmp(".Lcc_txor")
        )),
        label(".Lcc_dec")
    );
    let a1 = xa_asm(xa_aead_ldq(xa_aead_cc8_io(a0), 0, 4, 952), cmp_ri(0, 512), jcc("b", ".Lcc_dt"));
    let a2 = xa_asm(
        xa_aead_ldq(xa_asm(xa_aead_cc8_advance(xa_simd_ks_yxor(a1, 0)), label(".Lcc_dl")), 0, 4, 952),
        cmp_ri(0, 512),
        jcc("b", ".Lcc_dlt")
    );
    let a3 = xa_asm(
        xa_aead_cc8_advance(xa_aead_cc8_batch(a2, ".Lcc_db", None, None, None)),
        jmp(".Lcc_dl"),
        label(".Lcc_dlt"),
        cmp_ri(0, 0),
        jcc("e", ".Lcc_dok")
    );
    xa_asm(
        xa_simd_ks_tail(xa_aead_cc8_batch(a3, ".Lcc_dk", None, true, None), ".Lcc_dt", 952, 384, ".Lcc_dok"),
        mov_ri(8, 1),
        jmp(".Lcc_exit")
    )
}

/// AVX2 leaf, seal of in_len >= 512 (an open goes to .Lcc_mb): batch 0 (8 blocks) stitched 1:1 with the GPR block-0
/// double rounds, XOR and advance, then the Poly1305 key from [rsp + 384], the AAD (rsi/rdi saved at [rsp + 384/392]),
/// and the hashing batch loop.
// local
fn xa_simd_cc8_vg(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_g1_init(xa_aead_cc8_ld(xa_aead_cc8_io(xa_asm(acc, label(".Lcc_vg"), mov_rm(0, 7, 64), test_rr(0, 0), jcc("ne", ".Lcc_mb")))), 912, 384),
        label(".Lcc_vg_r")
    );
    let a1 = xa_simd_merge2(a0, reverse(xa_simd_g1_dround(None, 384)), reverse(xa_aead_cc8_dround(None, None, None)));
    let a2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(a1, vec![131], 5, 4, 432, vec![1]), jcc("ne", ".Lcc_vg_r")), 912, 384);
    let a3 = xa_aead_cc8_advance(xa_aead_cc8_fin(xa_asm(a2, mov_rm(6, 7, 32), mov_rm(7, 7, 48)), None));
    let a4 = xa_asm(
        xa_aead_stq(xa_aead_stq(xa_aead_cc8_poly_key(a3, 384), 4, 384, 6), 4, 392, 7),
        mov_rm(0, 4, 912),
        mov_rm(1, 0, 16),
        mov_rm(6, 0, 24)
    );
    xa_asm(
        xa_aead_poly_buf(a4, ".Lcc_vaad"),
        mov_rm(6, 4, 384),
        mov_rm(7, 4, 392),
        mov_rm(1, 4, 968),
        mov_rm(0, 4, 912),
        mov_rm(0, 0, 80),
        test_ri(0, 16),
        jcc("e", ".Lcc_loop"),
        jmp(".Lcz_loop")
    )
}

/// Carry-reduce radix-2^44 6-reg accumulator (19..24) into canonical (16..18) using 25..26 and M44=27, M42=28.
// local
fn xa_simd_ifma_carry(acc: Val, ll: Val) -> Val {
    let a0 = xa_simd_p5_andq(xa_simd_p5_sllq(xa_simd_p5_srlq(acc, ll, 25, 19, 44), ll, 20, 20, 8), ll, 16, 19, 27);
    let a1 = xa_simd_p5_addq(xa_simd_p5_addq(a0, ll, 21, 21, 25), ll, 21, 21, 20);
    let a2 = xa_simd_p5_andq(xa_simd_p5_sllq(xa_simd_p5_srlq(a1, ll, 25, 21, 44), ll, 22, 22, 8), ll, 17, 21, 27);
    let a3 = xa_simd_p5_addq(xa_simd_p5_addq(a2, ll, 23, 23, 25), ll, 23, 23, 22);
    let a4 = xa_simd_p5_andq(xa_simd_p5_sllq(xa_simd_p5_srlq(a3, ll, 25, 23, 42), ll, 24, 24, 10), ll, 18, 23, 28);
    let a5 = xa_simd_p5_sllq(xa_simd_p5_addq(a4, ll, 25, 25, 24), ll, 26, 25, 2);
    let a6 = xa_simd_p5_addq(xa_simd_p5_addq(a5, ll, 16, 16, 25), ll, 16, 16, 26);
    xa_simd_p5_addq(xa_simd_p5_andq(xa_simd_p5_srlq(a6, ll, 25, 16, 44), ll, 16, 16, 27), ll, 17, 17, 25)
}

/// Multiply scalar XMM radix-2^44 H (xmm16..18) by P (xmm3..5) and 20*P[1..2] (xmm6..7) into xmm16..18.
// local
fn xa_simd_ifma_xmul(acc: Val) -> Val {
    let a0 = xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(acc, 0, 19, 19, 19), 0, 20, 20, 20), 0, 21, 21, 21), 0, 22, 22, 22), 0, 23, 23, 23), 0, 24, 24, 24);
    let a1 = xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(a0, 0, 19, 16, 3), 0, 20, 16, 3), 0, 21, 16, 4), 0, 22, 16, 4), 0, 23, 16, 5), 0, 24, 16, 5);
    let a2 = xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(a1, 0, 19, 17, 7), 0, 20, 17, 7), 0, 21, 17, 3), 0, 22, 17, 3), 0, 23, 17, 4), 0, 24, 17, 4);
    let a3 = xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(a2, 0, 19, 18, 6), 0, 20, 18, 6), 0, 21, 18, 7), 0, 22, 18, 7), 0, 23, 18, 3), 0, 24, 18, 3);
    xa_simd_ifma_carry(a3, 0)
}

/// Accumulate 8-way ZMM H (zmm16..18) * [rsp + roff + {0,64,128,192,256}] into d0..d2 lo/hi (zmm19..24).
/// Preloads p0 (used 6x) into zmm25 and s2 (used 4x) into zmm26, keeping zmm30/31 free for counter/step16.
// local
fn xa_simd_ifma_macc(acc: Val, roff: Val) -> Val {
    let a0 = xa_simd_zld(xa_simd_zld(acc, 25, 4, roff), 26, 4, (roff + 256));
    let a1 = xa_simd_zpmadd52hm(xa_simd_zpmadd52lm(xa_simd_zpmadd52hm(xa_simd_zpmadd52lm(xa_simd_pmadd52h(xa_simd_pmadd52l(a0, 2, 19, 16, 25), 2, 20, 16, 25), 21, 16, 4, (roff + 64)), 22, 16, 4, (roff + 64)), 23, 16, 4, (roff + 128)), 24, 16, 4, (roff + 128));
    let a2 = xa_simd_zpmadd52hm(xa_simd_zpmadd52lm(xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(a1, 2, 19, 17, 26), 2, 20, 17, 26), 2, 21, 17, 25), 2, 22, 17, 25), 23, 17, 4, (roff + 64)), 24, 17, 4, (roff + 64));
    xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_pmadd52h(xa_simd_pmadd52l(xa_simd_zpmadd52hm(xa_simd_zpmadd52lm(a2, 19, 18, 4, (roff + 192)), 20, 18, 4, (roff + 192)), 2, 21, 18, 26), 2, 22, 18, 26), 2, 23, 18, 25), 2, 24, 18, 25)
}

/// Unpack 8 x 16-byte ciphertext blocks at [rcx + off] into radix-2^44 (o0, o1, o2) with +2^128 pad bit.
// local
fn xa_simd_ifma_unpack(acc: Val, o0: Val, o1: Val, o2: Val, off: Val) -> Val {
    let a0 = xa_simd_p5_unpckh(xa_simd_p5_unpckl(xa_simd_zld(xa_simd_zld(acc, 25, 1, off), 26, 1, (off + 64)), o0, 25, 26), o2, 25, 26);
    let a1 = xa_simd_ztern(xa_simd_p5_sllq(xa_simd_p5_srlq(a0, 2, o1, o0, 44), 2, 25, o2, 20), o1, 25, 27, 168);
    let a2 = xa_simd_p5_andq(a1, 2, o0, o0, 27);
    xa_simd_p5_orq(xa_simd_p5_srlq(a2, 2, o2, o2, 24), 2, o2, o2, 29)
}

/// Compute XMM `dst = 20 * src` via `((src << 2) + src) << 2` using xmm25 as scratch.
// local
fn xa_simd_ifma_mul20(acc: Val, dst: Val, src: Val) -> Val {
    xa_simd_p5_sllq(xa_simd_p5_addq(xa_simd_p5_sllq(acc, 0, 25, src, 2), 0, 25, 25, src), 0, dst, 25, 2)
}

/// Store xmm(16+li) lane 0 into R_comb lane `ln` and 20x into S_comb (li=1,2) via register vmovq (zero STLF).
// local
fn xa_simd_ifma_stlane(acc: Val, li: Val, ln: Val) -> Val {
    if (li > 2) {
        acc
    } else {
        let a0 = xa_asm(xa_simd_vmovq_rx(acc, 0, (16 + li)), mov_mr(4, (2176 + (64 * li) + (8 * ln)), 0));
        let a1 = if (li > 0) {
            xa_asm(
                a0,
                mov_rr(8, 0),
                shl_ri(8, 2),
                add_rr(8, 0),
                shl_ri(8, 2),
                mov_mr(4, (2368 + (64 * (li - 1)) + (8 * ln)), 8)
            )
        } else {
            a0
        };
        xa_simd_ifma_stlane(a1, (li + 1), ln)
    }
}

/// Broadcast xmm16..18 into [rsp + base + {0,64,128}] and 20*xmm17..18 into [rsp + base + {192,256}].
// local
fn xa_simd_ifma_bcast_pow(acc: Val, base: Val) -> Val {
    xa_simd_ifma_bcast_lp(acc, base, 0)
}

/// Recursive limb helper for `xa-simd-ifma-bcast-pow` (reg-to-reg vpbroadcastq, zero STLF).
// local
fn xa_simd_ifma_bcast_lp(acc: Val, base: Val, li: Val) -> Val {
    if (li > 2) {
        acc
    } else {
        let a0 = xa_simd_zst(xa_simd_zbcastqr(acc, 25, (16 + li)), 4, (base + (64 * li)), 25);
        let a1 = if (li > 0) {
            xa_simd_zst(xa_simd_zbcastqr(xa_simd_ifma_mul20(a0, 26, (16 + li)), 25, 26), 4, (base + 192 + (64 * (li - 1))), 25)
        } else {
            a0
        };
        xa_simd_ifma_bcast_lp(a1, base, (li + 1))
    }
}

/// Populate R_comb/S_comb with r^1..r^8 in lane order (7,5,3,1,6,4,2,0), leaving r^8 in xmm16..18.
// local
fn xa_simd_ifma_pows(acc: Val, lanes: Val) -> Val {
    let a0 = xa_simd_ifma_stlane(acc, 0, head(lanes));
    if tail(lanes).is_none() {
        a0
    } else {
        xa_simd_ifma_pows(xa_simd_ifma_xmul(a0), tail(lanes))
    }
}

/// Copy xmm16..18 into multiplier xmm3..5 and set xmm6..7 = 20 * xmm4..5.
// local
fn xa_simd_ifma_set_mul(acc: Val) -> Val {
    xa_simd_ifma_mul20(xa_simd_ifma_mul20(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(acc, 0, 3, 16), 0, 4, 17), 0, 5, 18), 6, 4), 7, 5)
}

/// Initialize IFMA constants (zmm27..29), R_comb/S_comb, R8/S8, R16/S16, R24/S24, R32/S32, and zero H (zmm16..18).
// local
fn xa_simd_ifma_poly_init(acc: Val) -> Val {
    let a0 = xa_asm(acc, mov_ri(10, 17592186044415), mov_ri(8, 4398046511103), mov_ri(9, 1099511627776));
    let a1 = xa_simd_zbcastqr(xa_simd_zbcastqr(xa_simd_zbcastqr(xa_simd_vmovq_xr(xa_simd_vmovq_xr(xa_simd_vmovq_xr(a0, 27, 10), 28, 8), 29, 9), 27, 27), 28, 28), 29, 29);
    let a2 = xa_simd_vmovq_xr(xa_asm(a1, mov_rr(0, 11), and_rr(0, 10)), 16, 0);
    let a3 = xa_simd_vmovq_xr(xa_asm(
        a2,
        mov_rm(8, 4, 1064),
        mov_rr(0, 11),
        shr_ri(0, 44),
        mov_rr(9, 8),
        shl_ri(9, 20),
        or_rr(0, 9),
        and_rr(0, 10)
    ), 17, 0);
    let a4 = xa_simd_vmovq_xr(xa_asm(a3, mov_rr(0, 8), shr_ri(0, 24)), 18, 0);
    let a5 = xa_simd_ifma_set_mul(xa_simd_ifma_bcast_pow(xa_simd_ifma_pows(xa_simd_ifma_set_mul(a4), vec![7, 5, 3, 1, 6, 4, 2, 0]), 2496));
    let a6 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a5), 2816);
    let a7 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a6), 3136);
    let a8 = xa_simd_ifma_bcast_pow(xa_simd_ifma_xmul(a7), 3456);
    xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(a8, 2, 16, 16, 16), 2, 17, 17, 17), 2, 18, 18, 18)
}

/// Broadcast `n` sequential dwords from `[base + srcoff]` into `[rsp + dstoff + 64*i]` using zmm0.
// local
fn xa_simd_vcc_bcast_dws(acc: Val, base: Val, srcoff: Val, dstoff: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_simd_vcc_bcast_dws(xa_simd_zst(xa_simd_zbcastd(acc, 0, base, srcoff), 4, dstoff, 0), base, (srcoff + 4), (dstoff + 64), (n - 1))
    }
}

/// Initialize vertical ChaCha20 S_INIT[0..11, 13..15] at [rsp+1216..2175], counter zmm30, and step-16 zmm31.
// local
fn xa_simd_vcc_init(acc: Val) -> Val {
    let a0 = xa_simd_vcc_bcast_dws(xa_simd_store_u32s(acc, 0, 3800, vec![1634760805, 857760878, 2036477234, 1797285236]), 4, 3800, 1216, 4);
    let a1 = xa_simd_vcc_bcast_dws(xa_simd_ldq(xa_simd_ldq(a0, 9, 4, 1056), 0, 9, 0), 0, 0, 1472, 8);
    let a2 = xa_simd_vcc_bcast_dws(xa_simd_ldq(a1, 0, 9, 8), 0, 0, 1984, 3);
    let a3 = xa_simd_zld(xa_simd_store_u32s(a2, 0, 3840, vec![1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16]), 30, 4, 3840);
    xa_simd_zbcastd(xa_simd_store_u32s(a3, 0, 3800, vec![16]), 31, 4, 3800)
}

/// Emit 2-lane staggered quarter-round half: x += y, z ^= x, z = rol(z, rot) with optional Poly ops after ALU.
// local
fn xa_simd_vcc_qr2(acc: Val, x0: Val, x1: Val, y0: Val, y1: Val, z0: Val, z1: Val, rot: Val) -> Val {
    xa_simd_zprold(xa_simd_zprold(xa_simd_zxor(xa_simd_zxor(xa_simd_zaddd(xa_simd_zaddd(acc, x0, x0, y0), x1, x1, y1), z0, z0, x0), z1, z1, x1), z0, z0, rot), z1, z1, rot)
}

// local
fn xa_simd_vcc_qr2_st(acc: Val, x0: Val, x1: Val, y0: Val, y1: Val, z0: Val, z1: Val, rot: Val, pv: Val) -> Val {
    let p1 = xa_simd_push_n(xa_simd_zaddd(xa_simd_zaddd(acc, x0, x0, y0), x1, x1, y1), pv, 1);
    let p2 = xa_simd_push_n(xa_simd_zxor(xa_simd_zxor(head(p1), z0, z0, x0), z1, z1, x1), tail(p1), 1);
    cons(xa_simd_zprold(xa_simd_zprold(head(p2), z0, z0, rot), z1, z1, rot), tail(p2))
}

/// Emit one full staggered 16-block vertical ChaCha20 double round (96 ZMM ops, hides vprold latency).
// local
fn xa_simd_vcc_dround(acc: Val) -> Val {
    let a0 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(acc, 0, 1, 4, 5, 12, 13, 16), 8, 9, 12, 13, 4, 5, 12);
    let a1 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a0, 2, 3, 6, 7, 14, 15, 16), 0, 1, 4, 5, 12, 13, 8);
    let a2 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a1, 10, 11, 14, 15, 6, 7, 12), 8, 9, 12, 13, 4, 5, 7);
    let a3 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a2, 2, 3, 6, 7, 14, 15, 8), 10, 11, 14, 15, 6, 7, 7);
    let a4 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a3, 0, 1, 5, 6, 15, 12, 16), 10, 11, 15, 12, 5, 6, 12);
    let a5 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a4, 2, 3, 7, 4, 13, 14, 16), 0, 1, 5, 6, 15, 12, 8);
    let a6 = xa_simd_vcc_qr2(xa_simd_vcc_qr2(a5, 8, 9, 13, 14, 7, 4, 12), 10, 11, 15, 12, 5, 6, 7);
    xa_simd_vcc_qr2(xa_simd_vcc_qr2(a6, 2, 3, 7, 4, 13, 14, 8), 8, 9, 13, 14, 7, 4, 7)
}

/// Emit one staggered vertical ChaCha20 double round smart-stitched with Poly1305 list `pv`.
// local
fn xa_simd_vcc_dround_st(acc: Val, pv: Val) -> Val {
    let p0 = xa_simd_vcc_qr2_st(acc, 0, 1, 4, 5, 12, 13, 16, pv);
    let p1 = xa_simd_vcc_qr2_st(head(p0), 8, 9, 12, 13, 4, 5, 12, tail(p0));
    let p2 = xa_simd_vcc_qr2_st(head(p1), 2, 3, 6, 7, 14, 15, 16, tail(p1));
    let p3 = xa_simd_vcc_qr2_st(head(p2), 0, 1, 4, 5, 12, 13, 8, tail(p2));
    let p4 = xa_simd_vcc_qr2_st(head(p3), 10, 11, 14, 15, 6, 7, 12, tail(p3));
    let p5 = xa_simd_vcc_qr2_st(head(p4), 8, 9, 12, 13, 4, 5, 7, tail(p4));
    let p6 = xa_simd_vcc_qr2_st(head(p5), 2, 3, 6, 7, 14, 15, 8, tail(p5));
    let p7 = xa_simd_vcc_qr2_st(head(p6), 10, 11, 14, 15, 6, 7, 7, tail(p6));
    let p8 = xa_simd_vcc_qr2_st(head(p7), 0, 1, 5, 6, 15, 12, 16, tail(p7));
    let p9 = xa_simd_vcc_qr2_st(head(p8), 10, 11, 15, 12, 5, 6, 12, tail(p8));
    let p10 = xa_simd_vcc_qr2_st(head(p9), 2, 3, 7, 4, 13, 14, 16, tail(p9));
    let p11 = xa_simd_vcc_qr2_st(head(p10), 0, 1, 5, 6, 15, 12, 8, tail(p10));
    let p12 = xa_simd_vcc_qr2_st(head(p11), 8, 9, 13, 14, 7, 4, 12, tail(p11));
    let p13 = xa_simd_vcc_qr2_st(head(p12), 10, 11, 15, 12, 5, 6, 7, tail(p12));
    let p14 = xa_simd_vcc_qr2_st(head(p13), 2, 3, 7, 4, 13, 14, 8, tail(p13));
    let p15 = xa_simd_vcc_qr2_st(head(p14), 8, 9, 13, 14, 7, 4, 7, tail(p14));
    head(xa_simd_push_n(head(p15), tail(p15), 64))
}

/// Load initial vertical ChaCha20 state zmm0..15 from S_INIT + counter zmm30.
// local
fn xa_simd_vcc_load_lp(acc: Val, w: Val) -> Val {
    if (w > 15) {
        acc
    } else if (w == 12) {
        xa_simd_vcc_load_lp(xa_simd_vmovq64(acc, 2, 12, 30), 13)
    } else {
        xa_simd_vcc_load_lp(xa_simd_zld(acc, w, 4, (1216 + (64 * (if (w > 12) { (w - 1) } else { w })))), (w + 1))
    }
}

/// Feed-forward zmm0..15 += S_INIT + zmm30 and advance zmm30 += zmm31.
// local
fn xa_simd_vcc_ff_lp(acc: Val, w: Val) -> Val {
    if (w > 15) {
        xa_simd_zaddd(acc, 30, 30, 31)
    } else if (w == 12) {
        xa_simd_vcc_ff_lp(xa_simd_zaddd(acc, 12, 12, 30), 13)
    } else {
        xa_simd_vcc_ff_lp(xa_simd_zadddm(acc, w, w, 4, (1216 + (64 * (if (w > 12) { (w - 1) } else { w })))), (w + 1))
    }
}

/// Stage 1+2 of 16x16 vertical ChaCha20 dword transpose for word group g=0..3 (uses zmm19..22).
// local
fn xa_simd_vcc_tr12(acc: Val, g: Val) -> Val {
    if (g > 3) {
        acc
    } else {
        let a = (4 * g);
        let b = (a + 1);
        let c = (a + 2);
        let d = (a + 3);
        let a0 = xa_simd_zpunpckhdq(xa_simd_zpunpckldq(xa_simd_zpunpckhdq(xa_simd_zpunpckldq(acc, 19, a, b), 20, a, b), 21, c, d), 22, c, d);
        let a1 = xa_simd_p5_unpckh(xa_simd_p5_unpckl(xa_simd_p5_unpckh(xa_simd_p5_unpckl(a0, a, 19, 21), b, 19, 21), c, 20, 22), d, 20, 22);
        xa_simd_vcc_tr12(a1, (g + 1))
    }
}

/// Stage 3+4 of 16x16 transpose + XOR/store for residue r=0..3 (uses zmm19..22).
// local
fn xa_simd_vcc_tr34(acc: Val, r: Val, ks: Val) -> Val {
    if (r > 3) {
        acc
    } else {
        let a = r;
        let b = (r + 4);
        let c = (r + 8);
        let d = (r + 12);
        let off = (256 * r);
        let a0 = xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(acc, 19, a, b, 68), 20, a, b, 238), 21, c, d, 68), 22, c, d, 238);
        let a1 = xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(xa_simd_zshuf64(a0, a, 19, 21, 136), b, 19, 21, 221), c, 20, 22, 136), d, 20, 22, 221);
        let a2 = if al_truthy(&(ks)) {
            xa_simd_zst(xa_simd_zst(xa_simd_zst(xa_simd_zst(a1, 4, off, a), 4, (off + 64), b), 4, (off + 128), c), 4, (off + 192), d)
        } else {
            {
                let x0 = xa_simd_zst(xa_simd_zxorm(a1, a, a, 6, off), 7, off, a);
                let x1 = xa_simd_zst(xa_simd_zxorm(x0, b, b, 6, (off + 64)), 7, (off + 64), b);
                let x2 = xa_simd_zst(xa_simd_zxorm(x1, c, c, 6, (off + 128)), 7, (off + 128), c);
                xa_simd_zst(xa_simd_zxorm(x2, d, d, 6, (off + 192)), 7, (off + 192), d)
            }
        };
        xa_simd_vcc_tr34(a2, (r + 1), ks)
    }
}

/// Feed-forward, transpose 16 blocks, and XOR to [rdi] (or store keystream to [rsp+0..1023] when ks=t).
// local
fn xa_simd_vcc_out(acc: Val, ks: Val) -> Val {
    xa_simd_vcc_tr34(xa_simd_vcc_tr12(xa_simd_vcc_ff_lp(acc, 0), 0), 0, ks)
}

/// Unstitched 16-block vertical ChaCha20 batch using r8 as the 10-round counter.
// local
fn xa_simd_vcc_batch(acc: Val, p: Val, ks: Val) -> Val {
    let a0 = xa_asm(xa_simd_vcc_load_lp(acc, 0), mov_ri(8, 10), label(concat(p, "_r")));
    let a1 = xa_asm(xa_simd_vcc_dround(a0), sub_ri(8, 1), jcc("ne", concat(p, "_r")));
    xa_simd_vcc_out(a1, ks)
}

/// Emit IFMA Poly1305 slice `s` (0..9) of one 1,024 B (2 x 512 B) 4-chunk delayed-carry step.
// local
fn xa_simd_ifma_slice(acc: Val, s: Val) -> Val {
    let k = al_mod(s, 5);
    if (k == 0) {
        xa_simd_ifma_macc(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_ifma_unpack(acc, 19, 21, 23, 384), 2, 20, 20, 20), 2, 22, 22, 22), 2, 24, 24, 24), 3456)
    } else if (k == 1) {
        xa_simd_ifma_macc(xa_simd_ifma_unpack(acc, 16, 17, 18, 0), 3136)
    } else if (k == 2) {
        xa_simd_ifma_macc(xa_simd_ifma_unpack(acc, 16, 17, 18, 128), 2816)
    } else if (k == 3) {
        xa_simd_ifma_macc(xa_simd_ifma_unpack(acc, 16, 17, 18, 256), 2496)
    } else {
        xa_asm(xa_simd_ifma_carry(acc, 2), add_ri(1, 512))
    }
}

/// Emit 10 vertical ChaCha20 double rounds smart-stitched with the 10 slices of 1,024 B IFMA Poly1305.
// local
fn xa_simd_ifma_stitched_rnds(acc: Val, r: Val) -> Val {
    if (r == 10) {
        acc
    } else {
        xa_simd_ifma_stitched_rnds(xa_simd_vcc_dround_st(acc, reverse(xa_simd_ifma_slice(None, r))), (r + 1))
    }
}

/// Emit unstitched 1,024 B IFMA Poly1305 (slices 0..9, used for the final pending SEAL batch).
// local
fn xa_simd_ifma_poly1024_lp(acc: Val, s: Val) -> Val {
    if (s == 10) {
        acc
    } else {
        xa_simd_ifma_poly1024_lp(xa_simd_ifma_slice(acc, s), (s + 1))
    }
}

/// Horizontally sum all 8 qwords of zmm(16+li) (li=0..2) into [rsp + 1168 + 8*li] via vmovq (zero STLF).
// local
fn xa_simd_ifma_hsum(acc: Val, li: Val) -> Val {
    if (li > 2) {
        acc
    } else {
        let z = (16 + li);
        let a0 = xa_simd_p5_addq(xa_simd_zshuf64(acc, 25, z, z, 238), 2, z, z, 25);
        let a1 = xa_simd_p5_addq(xa_simd_zshuf64(a0, 25, z, z, 85), 2, z, z, 25);
        let a2 = xa_simd_p5_addq(xa_simd_zpshufd(a1, 25, z, 78), 2, z, z, 25);
        let a3 = xa_asm(xa_simd_vmovq_rx(a2, 0, z), mov_mr(4, (1168 + (8 * li)), 0));
        xa_simd_ifma_hsum(a3, (li + 1))
    }
}

/// Scale scalar H_aad (r14, rbx=3, rbp=5) by (r^64)^M (M = [ctx+40]>>10, public) and add into [rsp+1168..1184].
/// Uses xmm0..2 to save/restore acc_aad across base squarings (zero stack spills, zero STLF).
// local
fn xa_simd_ifma_fold_aad(acc: Val) -> Val {
    let a0 = xa_asm(acc, mov_rm(0, 4, 1056), mov_rm(8, 0, 24), cmp_ri(8, 0), jcc("e", ".Lifma_fin_pack"));
    let a1 = xa_simd_ifma_set_mul(xa_simd_ifma_xmul(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(xa_simd_xld64(a0, 16, 4, 3456), 17, 4, 3520), 18, 4, 3584), 3, 4, 3456), 4, 4, 3520), 5, 4, 3584), 6, 4, 3648), 7, 4, 3712)));
    let a2 = xa_simd_vmovq_xr(xa_asm(a1, mov_ri(10, 17592186044415), mov_rr(0, 14), and_rr(0, 10)), 16, 0);
    let a3 = xa_simd_vmovq_xr(xa_asm(a2, mov_rr(0, 14), shr_ri(0, 44), mov_rr(9, 3), shl_ri(9, 20), or_rr(0, 9), and_rr(0, 10)), 17, 0);
    let a4 = xa_simd_vmovq_xr(xa_asm(a3, mov_rr(0, 3), shr_ri(0, 24), mov_rr(9, 5), shl_ri(9, 40), or_rr(0, 9)), 18, 0);
    let a5 = xa_asm(
        a4,
        xor_rr(0, 0),
        mov_rm(8, 4, 1056),
        mov_rm(9, 8, 40),
        shr_ri(9, 10),
        label(".Lifma_aad_lp"),
        test_ri(9, 1),
        jcc("e", ".Lifma_aad_sq")
    );
    let a6 = xa_asm(
        xa_simd_ifma_xmul(a5),
        label(".Lifma_aad_sq"),
        xor_rr(0, 0),
        shr_ri(9, 1),
        jcc("e", ".Lifma_aad_dn")
    );
    let a7 = xa_simd_ifma_set_mul(xa_simd_ifma_xmul(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(a6, 0, 0, 16), 0, 1, 17), 0, 2, 18), 0, 16, 3), 0, 17, 4), 0, 18, 5)));
    let a8 = xa_asm(
        xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(a7, 0, 16, 0), 0, 17, 1), 0, 18, 2),
        jmp(".Lifma_aad_lp"),
        label(".Lifma_aad_dn")
    );
    let a9 = xa_asm(xa_simd_vmovq_rx(a8, 0, 16), mov_rm(8, 4, 1168), add_rr(8, 0), mov_mr(4, 1168, 8));
    let a10 = xa_asm(xa_simd_vmovq_rx(a9, 0, 17), mov_rm(8, 4, 1176), add_rr(8, 0), mov_mr(4, 1176, 8));
    xa_asm(xa_simd_vmovq_rx(a10, 0, 18), mov_rm(8, 4, 1184), add_rr(8, 0), mov_mr(4, 1184, 8))
}

/// Finalize 8-way ZMM IFMA Poly1305: multiply by R_comb, hsum, fold H_aad, carry-propagate -> scalar (r14, rbx=3, rbp=5).
// local
fn xa_simd_ifma_finish(acc: Val) -> Val {
    let a0 = xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(xa_simd_vpxorq(acc, 2, 19, 19, 19), 2, 20, 20, 20), 2, 21, 21, 21), 2, 22, 22, 22), 2, 23, 23, 23), 2, 24, 24, 24);
    let a1 = xa_simd_ifma_fold_aad(xa_simd_ifma_hsum(xa_simd_ifma_carry(xa_simd_ifma_macc(a0, 2176), 2), 0));
    xa_asm(
        a1,
        label(".Lifma_fin_pack"),
        mov_rm(8, 4, 1168),
        mov_rm(9, 4, 1176),
        mov_rm(10, 4, 1184),
        mov_ri(2, 17592186044415),
        mov_ri(0, 4398046511103),
        mov_rr(3, 8),
        shr_ri(3, 44),
        and_rr(8, 2),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 44),
        and_rr(9, 2),
        add_rr(10, 3),
        mov_rr(3, 10),
        shr_ri(3, 42),
        and_rr(10, 0),
        add_rr(8, 3),
        shl_ri(3, 2),
        add_rr(8, 3),
        mov_rr(3, 8),
        shr_ri(3, 44),
        and_rr(8, 2),
        add_rr(9, 3),
        mov_rr(3, 9),
        shr_ri(3, 44),
        and_rr(9, 2),
        add_rr(10, 3),
        mov_rr(14, 9),
        shl_ri(14, 44),
        or_rr(14, 8),
        mov_rr(3, 9),
        shr_ri(3, 20),
        mov_rr(5, 10),
        shl_ri(5, 24),
        or_rr(3, 5),
        mov_rr(5, 10),
        shr_ri(5, 40)
    )
}

/// Initialize horizontal 16-block ChaCha20 ZMM state (zmm16..23, zmm27=0) for the non-IFMA path (preserves r1,r6,r7,r11).
// local
fn xa_simd_cc16_hsetup(acc: Val) -> Val {
    let a0 = xa_simd_ldq(acc, 9, 4, 1056);
    let a1 = xa_simd_zbcast(xa_simd_store_u32s(a0, 0, 1104, vec![1634760805, 857760878, 2036477234, 1797285236]), 16, 4, 1104);
    let a2 = xa_simd_zbcast(xa_simd_zbcast(xa_simd_ldq(a1, 0, 9, 0), 17, 0, 0), 18, 0, 16);
    let a3 = xa_asm(
        xa_simd_ldq(a2, 8, 9, 8),
        mov_ri(0, 1),
        mov_mr32(4, 1024, 0),
        mov_rm32(0, 8, 0),
        mov_mr32(4, 1028, 0),
        mov_rm32(0, 8, 4),
        mov_mr32(4, 1032, 0),
        mov_rm32(0, 8, 8),
        mov_mr32(4, 1036, 0)
    );
    let a4 = xa_simd_zld(xa_simd_store_u32s(xa_simd_zbcast(a3, 19, 4, 1024), 0, 1104, vec![0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0]), 24, 4, 1104);
    let a5 = xa_simd_zbcast(xa_simd_store_u32s(xa_simd_zaddd(a4, 19, 19, 24), 0, 1104, vec![4, 0, 0, 0]), 24, 4, 1104);
    let a6 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(a5, 20, 19, 24), 21, 20, 24), 22, 21, 24);
    xa_simd_zxor(xa_simd_zbcast(xa_simd_store_u32s(a6, 0, 1104, vec![16, 0, 0, 0]), 23, 4, 1104), 27, 27, 27)
}

/// Prologue + in-leaf block-0 Poly1305 OTK for rt_aead_chacha20_avx512 (3904 B = 61 x 64 B frame, preserves r7 = ctx).
// local
fn xa_simd_cc16_setup(acc: Val) -> Val {
    let a0 = xa_simd_stq(xa_asm(acc, label("rt_aead_chacha20_avx512"), push(3), push(5), push(14), sub_ri(4, 3904)), 4, 1056, 7);
    xa_simd_cc16_mid(xa_asm(
        xa_simd_ldq(a0, 8, 7, 40),
        cmp_ri(8, 960),
        jcc("be", ".Lcz16_small"),
        mov_rm(2, 7, 64),
        test_rr(2, 2),
        jcc("e", ".Lcz16_se"),
        cmp_ri(8, 1024),
        jcc("ae", ".Lcz16_open"),
        label(".Lcz16_se"),
        mov_rm(2, 7, 80),
        test_ri(2, 128),
        jcc("e", ".Lcz16_g1"),
        cmp_ri(8, 1024),
        jcc("ae", ".Lifma_go"),
        label(".Lcz16_g1"),
        cmp_ri(8, 1024),
        jcc("ae", ".Lcz16_vg")
    ))
}

/// 961..1023 bytes: the keystream batch (blocks 1..16 at [rsp + 0..1023]) stitched with the GPR block 0, the key and AAD,
/// then the shared tail.
// local
fn xa_simd_cc16_mid(acc: Val) -> Val {
    let a0 = xa_simd_cc16_otk(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(acc), ".Lcz16_mb", true), 4, 1104);
    xa_asm(xa_simd_cc16_aadio(a0, ".Lcz16_maad"), jmp(".Lcz16_t8_go"))
}

/// Load the Poly1305 one-time key r || s from [base + disp]: clamped r0 in r11, r1 and s1 at [rsp + 1064/1072], pad s
/// at [rsp + 1040..1055], and h = 0.
// local
fn xa_simd_cc16_otk(acc: Val, base: Val, disp: Val) -> Val {
    let a1 = xa_simd_ldq(acc, 11, base, disp);
    let a2 = xa_simd_ldq(xa_asm(a1, mov_ri(8, 1152921487695413247), and_rr(11, 8)), 9, base, (disp + 8));
    let a3 = xa_simd_stq(xa_asm(a2, mov_ri(8, 1152921487695413244), and_rr(9, 8)), 4, 1064, 9);
    let a4 = xa_simd_stq(xa_asm(a3, mov_rr(10, 9), shr_ri(10, 2), add_rr(10, 9)), 4, 1072, 10);
    let a5 = xa_simd_stq(xa_simd_ldq(xa_simd_stq(xa_simd_ldq(a4, 8, base, (disp + 16)), 4, 1040, 8), 8, base, (disp + 24)), 4, 1048, 8);
    xa_asm(a5, xor_rr(14, 14), xor_rr(3, 3), xor_rr(5, 5))
}

/// AAD pass (label prefix `p`) and payload state: rsi = in, rdi = out, rcx = ciphertext base (in for open, out for
/// seal), remaining length at [rsp + 1080], ciphertext base at [rsp + 1096]; leaves rax = ctx.
// local
fn xa_simd_cc16_aadio(acc: Val, p: Val) -> Val {
    xa_simd_cc16_io(xa_simd_poly_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 1056), 1, 0, 16), 6, 0, 24), p))
}

/// Payload state only (rsi, rdi, rcx, [rsp + 1080], [rsp + 1096] as above); leaves rax = ctx.
// local
fn xa_simd_cc16_io(acc: Val) -> Val {
    let a2 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48), 8, 0, 40);
    xa_simd_stq(xa_asm(
        xa_simd_ldq(xa_asm(xa_simd_stq(a2, 4, 1080, 8), mov_rr(1, 7)), 8, 0, 64),
        test_rr(8, 8),
        cmovcc("ne", 1, 6)
    ), 4, 1096, 1)
}

/// in_len <= 960: one keystream batch with lane 15 counter 16 -> 0, so blocks 1..15 land at [rsp + 0..959] and
/// block 0 (the OTK) at [rsp + 960..1023]; then the AAD pass and the shared tail (zero scalar block-0 call).
// local
fn xa_simd_cc16_small(acc: Val) -> Val {
    let a0 = xa_simd_zst(xa_simd_cc16_hsetup(xa_asm(acc, label(".Lcz16_small"))), 4, 1104, 27);
    let a1 = xa_simd_zxor(xa_simd_zld(xa_asm(a0, mov_ri(0, 16), mov_mr32(4, 1152, 0)), 24, 4, 1104), 22, 22, 24);
    let a2 = xa_simd_cc16_aadio(xa_simd_cc16_otk(xa_simd_cc16_batch(a1, ".Lcz16_bs", true), 4, 960), ".Lcz16_saad");
    xa_asm(xa_simd_ldq(a2, 0, 4, 1080), cmp_ri(0, 0), jcc("e", ".Lcz16_hr"), jmp(".Lcz16_t8_go"))
}

// local
fn xa_simd_cc16_adv(acc: Val) -> Val {
    xa_simd_stq(xa_asm(xa_simd_ldq(xa_asm(acc, add_ri(6, 1024), add_ri(7, 1024)), 0, 4, 1080), sub_ri(0, 1024)), 4, 1080, 0)
}

/// Stitched IFMA bulk seal path (invoked when flags&128 and in_len >= 1024; the open hashing loop is shared).
// local
fn xa_simd_cc16_ifma_path(acc: Val) -> Val {
    let a0 = xa_simd_cc16_ifma_b0(xa_simd_vcc_init(xa_simd_cc16_io(xa_asm(acc, label(".Lifma_go")))), ".Lifma_k", None);
    let a2 = xa_simd_ifma_poly_init(xa_simd_cc16_otk_aad(a0, ".Lifma_aad"));
    let a3 = xa_asm(
        xa_simd_ldq(xa_asm(xa_simd_zaddd(xa_simd_zld(a2, 30, 4, 3840), 30, 30, 31), label(".Lifma_lp")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lifma_lpend")
    );
    let a4 = xa_asm(
        xa_simd_cc16_adv(xa_simd_vcc_out(xa_simd_ifma_stitched_rnds(xa_simd_vcc_load_lp(a3, 0), 0), None)),
        jmp(".Lifma_lp"),
        label(".Lifma_lpend")
    );
    let a5 = xa_simd_ifma_poly1024_lp(xa_asm(a4, label(".Lifma_ohash")), 0);
    let a6 = xa_simd_ifma_finish(xa_simd_cc16_more(a5, ".Lifma_ohash"));
    let a7 = xa_asm(xa_simd_ldq(a6, 0, 4, 1080), cmp_ri(0, 0), jcc("e", ".Lcz16_hr"));
    xa_asm(xa_simd_vcc_batch(a7, ".Lifma_bt", true), jmp(".Lcz16_t8_go"))
}

/// IFMA batch 0 (in_len >= 1024, label prefix `p`): vertical 16-block ChaCha20 rounds stitched 1:1 with the GPR block-0
/// double rounds (independent integer and vector pipes), so the Poly1305 key costs no extra latency. Seal (`ks` nil)
/// XORs [rsi] -> [rdi] and advances (its ciphertext hashing lags one batch); open (`ks` t) keeps the keystream at
/// [rsp + 0..1023]. Block 0 lands at [rsp + 1104..1135].
// local
fn xa_simd_cc16_ifma_b0(acc: Val, p: Val, ks: Val) -> Val {
    let a0 = xa_asm(xa_simd_g1_init(xa_simd_vcc_load_lp(acc, 0), 1056, 1104), label(concat(p, "_r")));
    let a1 = xa_simd_merge2(a0, reverse(xa_simd_g1_dround(None, 1104)), reverse(xa_simd_vcc_dround(None)));
    let a2 = xa_simd_g1_fin(xa_asm(xa_simd_gm(a1, vec![131], 5, 4, 1152, vec![1]), jcc("ne", concat(p, "_r"))), 1056, 1104);
    if al_truthy(&(ks)) {
        xa_simd_vcc_out(a2, true)
    } else {
        xa_simd_cc16_adv(xa_simd_vcc_out(xa_asm(a2, mov_rm(6, 7, 32), mov_rm(7, 7, 48)), None))
    }
}

/// rsi = in, rdi = out (rax = ctx).
// local
fn xa_simd_cc16_inout(acc: Val) -> Val {
    xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 1056), 6, 0, 32), 7, 0, 48)
}

/// Jump to `lbl` while rcx is below the ciphertext base + (in_len & -1024), the end of the whole 1024-byte batches.
// local
fn xa_simd_cc16_more(acc: Val, lbl: Val) -> Val {
    xa_asm(
        xa_simd_addq_m(xa_asm(xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 1056), 0, 0, 40), and_ri(0, -1024)), 0, 4, 1096),
        cmp_rr(1, 0),
        jcc("b", lbl)
    )
}

/// Open, in_len >= 1024: block 0 stitched into a keystream batch kept at [rsp + 0..1023] (blocks 1..16), the key and the
/// AAD, then every whole ciphertext batch is hashed from the input (IFMA at .Lifma_ohash, else 8-way vpmuludq) and the
/// tail at .Lcz16_hr. [rsp + 1080] = 0 routes both finishes to .Lcz16_hr; nothing is written before .Lcz16_dec (rsi and
/// rdi are still reloaded with in and out, so even the statically reachable seal-tail XOR only names the output).
// local
fn xa_simd_cc16_open(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_cc16_io(xa_asm(acc, label(".Lcz16_open"))),
        mov_rm(2, 0, 80),
        test_ri(2, 128),
        jcc("e", ".Lcz16_ovp")
    );
    let a1 = xa_simd_cc16_otk_aad(xa_simd_cc16_ifma_b0(xa_simd_vcc_init(a0), ".Lifma_ok", true), ".Lifma_oaad");
    let a2 = xa_asm(
        xa_simd_stq(xa_asm(xa_simd_cc16_inout(xa_simd_ifma_poly_init(a1)), xor_rr(0, 0)), 4, 1080, 0),
        jmp(".Lifma_ohash"),
        label(".Lcz16_ovp")
    );
    let a3 = xa_simd_cc16_otk_aad(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(a2), ".Lcz16_og", true), ".Lcz16_oaad");
    let a4 = xa_simd_p5_steps(xa_simd_p5_addchunk(xa_simd_p5_load_state(xa_simd_p5_init(xa_simd_cc16_inout(a3)), 2112, 2432)), 7);
    let a5 = xa_asm(
        xa_simd_stq(xa_asm(xa_simd_p5_store_h(a4), xor_rr(0, 0)), 4, 1080, 0),
        jmp(".Lcz16_ohc"),
        label(".Lcz16_ohb")
    );
    let a6 = xa_asm(
        xa_simd_p5_store_h(xa_simd_p5_steps(xa_simd_p5_load_state(a5, 2112, 2432), 8)),
        label(".Lcz16_ohc")
    );
    xa_asm(xa_simd_cc16_more(a6, ".Lcz16_ohb"), jmp(".Lcz16_pfin"))
}

/// XOR n x 64 bytes at [rsi] with the keystream at [rsp + 0..] into [rdi] through zmm24 (each load precedes its store,
/// so in == out is safe).
// local
fn xa_simd_ks_xor(acc: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let o = (64 * i);
        xa_simd_ks_xor(xa_simd_zst(xa_simd_zxorm(xa_simd_zld(acc, 24, 6, o), 24, 24, 4, o), 7, o, 24), (i + 1), n)
    }
}

/// Entry label `p`: XOR the [rsp + rem] remaining bytes at [rsi] with the keystream at [rsp + ks] into [rdi], 8 then 1
/// bytes at a time, then fall through to label `done` (clobbers rax, rdx, r9, r10; in == out safe).
// local
fn xa_simd_ks_tail(acc: Val, p: Val, rem: Val, ks: Val, done: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_ldq(xa_asm(acc, label(p)), 0, 4, rem),
        mov_rr(9, 4),
        add_ri(9, ks),
        label(concat(p, "8")),
        cmp_ri(0, 8),
        jcc("b", concat(p, "1")),
        mov_rm(10, 6, 0)
    );
    xa_asm(
        xa_simd_xorq_m(a0, 10, 9, 0),
        mov_mr(7, 0, 10),
        add_ri(6, 8),
        add_ri(7, 8),
        add_ri(9, 8),
        sub_ri(0, 8),
        jmp(concat(p, "8")),
        label(concat(p, "1")),
        cmp_ri(0, 0),
        jcc("e", done),
        label(concat(p, "1l")),
        movzx_rm8(10, 6, 0),
        movzx_rm8(2, 9, 0),
        xor_rr(10, 2),
        mov_mr8(7, 0, 10),
        add_ri(6, 1),
        add_ri(7, 1),
        add_ri(9, 1),
        sub_ri(0, 1),
        jcc("ne", concat(p, "1l")),
        label(done)
    )
}

/// Open after its tag verified: XOR the input into the output. The first 1024 bytes (or a whole input below 1024 bytes)
/// use the keystream kept at [rsp + 0..1023]; later batches continue at counter 17 (vertical when IFMA set up the open,
/// else horizontal) and the tail goes through [rsp + 0..1023] again. Returns 1 through .Lcz16_ex.
// local
fn xa_simd_cc16_dec(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_ldq(xa_simd_cc16_io(xa_asm(acc, label(".Lcz16_dec"))), 8, 4, 1080),
        cmp_ri(8, 1024),
        jcc("b", ".Lcz16_dt")
    );
    let a1 = xa_asm(
        xa_simd_cc16_adv(xa_simd_ks_xor(a0, 0, 16)),
        mov_rm(0, 4, 1056),
        mov_rm(0, 0, 80),
        test_ri(0, 128),
        jcc("ne", ".Lcz16_dv")
    );
    let a2 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_cc16_hsetup(a1), 19, 19, 23), 20, 20, 23), 21, 21, 23), 22, 22, 23);
    let a3 = xa_asm(
        xa_simd_ldq(xa_asm(a2, label(".Lcz16_dhl")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_dht")
    );
    let a4 = xa_asm(
        xa_simd_cc16_adv(xa_simd_cc16_batch(a3, ".Lcz16_dhb", None)),
        jmp(".Lcz16_dhl"),
        label(".Lcz16_dht"),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_dok")
    );
    let a5 = xa_asm(xa_simd_cc16_batch(a4, ".Lcz16_dhk", true), jmp(".Lcz16_dt"), label(".Lcz16_dv"));
    let a6 = xa_simd_zaddd(xa_simd_zld(xa_simd_zbcastd(xa_simd_store_u32s(a5, 0, 3800, vec![16]), 31, 4, 3800), 30, 4, 3840), 30, 30, 31);
    let a7 = xa_asm(
        xa_simd_ldq(xa_asm(a6, label(".Lcz16_dvl")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_dvt")
    );
    let a8 = xa_asm(
        xa_simd_cc16_adv(xa_simd_vcc_batch(a7, ".Lcz16_dvb", None)),
        jmp(".Lcz16_dvl"),
        label(".Lcz16_dvt"),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_dok")
    );
    let a9 = xa_simd_ks_tail(xa_simd_vcc_batch(a8, ".Lcz16_dvk", true), ".Lcz16_dt", 1080, 0, ".Lcz16_dok");
    xa_asm(a9, mov_ri(8, 1), jmp(".Lcz16_ex"))
}

// local
fn xa_simd_cc16_body(acc: Val) -> Val {
    let a4 = xa_asm(acc, label(".Lcz16_vg"));
    let a5 = xa_simd_p5_store_h(xa_simd_p5_steps(xa_simd_p5_addchunk(xa_simd_p5_load_state(xa_simd_p5_init(xa_simd_cc16_otk_aad(xa_simd_cc16_adv(xa_simd_cc16_batch_g1(xa_simd_cc16_hsetup(xa_simd_cc16_io(a4)), ".Lcz16_g1b", None)), ".Lcz16_vaad")), 2112, 2432)), 7));
    let a6 = xa_asm(
        xa_simd_ldq(xa_asm(a5, label(".Lcz16_lp")), 0, 4, 1080),
        cmp_ri(0, 1024),
        jcc("b", ".Lcz16_pfin")
    );
    let a7 = xa_asm(
        xa_simd_p5_store_h(xa_simd_p5_steps(xa_simd_p5_load_state(xa_simd_cc16_adv(xa_simd_cc16_batch(a6, ".Lcz16_b1", None)), 2112, 2432), 8)),
        jmp(".Lcz16_lp")
    );
    let a7b = xa_asm(xa_simd_p5_finish(xa_asm(a7, label(".Lcz16_pfin"))), jmp(".Lcz16_tail"));
    let a7c = xa_simd_cc16_small(xa_simd_cc16_ifma_path(a7b));
    let a8 = xa_asm(
        xa_simd_ldq(xa_asm(xa_simd_cc16_open(a7c), label(".Lcz16_tail")), 0, 4, 1080),
        cmp_ri(0, 0),
        jcc("e", ".Lcz16_hr")
    );
    let a8b = xa_asm(
        xa_simd_cc16_batch(a8, ".Lcz16_bt", true),
        label(".Lcz16_t8_go"),
        mov_rm(0, 4, 1056),
        mov_rm(8, 0, 64),
        test_rr(8, 8),
        jcc("ne", ".Lcz16_hr")
    );
    let a10 = xa_simd_ks_tail(a8b, ".Lcz16_txor", 1080, 0, ".Lcz16_hr");
    let a11 = xa_simd_ldq(xa_simd_addq_m(xa_simd_ldq(xa_simd_ldq(a10, 0, 4, 1056), 6, 0, 40), 6, 4, 1096), 0, 4, 1056);
    let a12 = xa_simd_poly_buf(xa_asm(a11, sub_rr(6, 1)), ".Lcz16_ct");
    let a13 = xa_simd_ldq(xa_simd_stq(xa_simd_ldq(xa_simd_ldq(a12, 0, 4, 1056), 8, 0, 24), 4, 1024, 8), 8, 0, 40);
    xa_simd_poly_blk(xa_simd_stq(a13, 4, 1032, 8), 4, 1024)
}

// local
fn xa_rt_aead_chacha20_avx512_onto(acc: Val) -> Val {
    let a0 = xa_simd_cc16_body(xa_simd_cc16_setup(acc));
    let a1 = xa_simd_adc_ri8(xa_asm(a0, mov_rr(8, 14), add_ri(8, 5), mov_rr(9, 3)), 9, 0);
    let a2 = xa_asm(xa_simd_adc_ri8(a1, 5, 0), shr_ri(5, 2), cmovcc("ne", 14, 8), cmovcc("ne", 3, 9));
    let a3 = xa_simd_adcq_m(xa_simd_addq_m(a2, 14, 4, 1040), 3, 4, 1048);
    let a4 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a3, 0, 4, 1056), 2, 0, 56), 8, 0, 64);
    let a5 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_asm(a4, test_rr(8, 8), jcc("ne", ".Lcz16_chk")), 2, 0, 14), 2, 8, 3),
        mov_ri(8, 1),
        jmp(".Lcz16_ex"),
        label(".Lcz16_chk")
    );
    let a6 = xa_asm(
        xa_simd_xorq_m(xa_simd_xorq_m(a5, 14, 2, 0), 3, 2, 8),
        xor_rr(8, 8),
        or_rr(14, 3),
        jcc("e", ".Lcz16_dec")
    );
    let a8 = xa_simd_wipe64(xa_simd_zxor(xa_asm(a6, label(".Lcz16_ex")), 0, 0, 0), 0, 61);
    let a9 = xa_simd_zero_hi_zmms(xa_simd_vzeroall(a8), 16, 31);
    xa_simd_cc16_dec(xa_asm(
        a9,
        mov_rr(0, 8),
        xor_rr(11, 11),
        xor_rr(10, 10),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(2, 2),
        xor_rr(1, 1),
        xor_rr(6, 6),
        xor_rr(7, 7),
        add_ri(4, 3904),
        pop(14),
        pop(5),
        pop(3),
        ret()
    ))
}

/// Load and bswap 4x4 message qwords from [r14] into ymm0..3 and store W[0..15]+K[0..15] to [rsp+0..127].
// local
fn xa_simd_sha512_load(acc: Val, i: Val) -> Val {
    if (i > 3) {
        acc
    } else {
        let off = (32 * i);
        let a0 = xa_simd_ypshufb(xa_simd_yld64(acc, i, 14, off), i, i, 15);
        let a1 = xa_simd_yst64(xa_simd_ypaddqm(a0, 4, i, 15, off), 4, off, 4);
        xa_simd_sha512_load(a1, (i + 1))
    }
}

/// Compute 4-word schedule step `s` (0..3) into ring ymm(s) and W+K into ymm4 (caller stores ymm4 after round 4s+3).
// local
fn xa_simd_sha512_sched4(acc: Val, s: Val) -> Val {
    let y0 = al_mod(s, 4);
    let y1 = al_mod((s + 1), 4);
    let y2 = al_mod((s + 2), 4);
    let y3 = al_mod((s + 3), 4);
    let off = (32 * s);
    let a0 = xa_simd_yalignq(xa_simd_yalignq(acc, 4, y1, y0, 1), 5, y3, y2, 1);
    let a1 = xa_simd_ytern(xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(a0, 1, 6, 4, 1), 1, 7, 4, 8), 1, 8, 4, 7), 1, 6, 7, 8, 150);
    let a2 = xa_simd_ypaddq(xa_simd_ypaddq(a1, y0, y0, 5), y0, y0, 6);
    let a3 = xa_simd_yext128(a2, 4, y3, 1);
    let a4 = xa_simd_xpaddq(xa_simd_ytern(xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(a3, 0, 6, 4, 19), 0, 7, 4, 61), 0, 8, 4, 6), 0, 6, 7, 8, 150), 6, 6, y0);
    let a5 = xa_simd_yext128(xa_simd_ytern(xa_simd_ysrlq(xa_simd_yprorq(xa_simd_yprorq(a4, 0, 7, 6, 19), 0, 8, 6, 61), 0, 9, 6, 6), 0, 7, 8, 9, 150), 5, y0, 1);
    let a6 = xa_simd_yins128(xa_simd_xpaddq(a5, 7, 7, 5), y0, 6, 7, 1);
    xa_simd_ypaddqm(a6, 4, y0, 15, off)
}

/// 22-ALU zero-interference SHA-512 round: Ch(e,f,g) in r12, Sigma1(e) in r10, Sigma0(a) in r13, and carried
/// Maj(a,b,c) = ((a^b)&(b^c))^b in (ab, bc) run in parallel with zero register reuse between the e and a paths.
// local
fn xa_simd_sha512_rnd(acc: Val, t: Val, sv: Val, bc: Val, ab: Val) -> Val {
    let a = nth(0, sv);
    let b = nth(1, sv);
    let c = nth(2, sv);
    let d = nth(3, sv);
    let e = nth(4, sv);
    let f = nth(5, sv);
    let g = nth(6, sv);
    let h = nth(7, sv);
    let a0 = xa_asm(xa_simd_addq_m(acc, h, 4, (8 * t)), mov_rr(12, f), xor_rr(12, g));
    let a1 = xa_simd_rorx(xa_simd_rorx(a0, 10, e, 14), 11, e, 18);
    let a2 = xa_asm(a1, and_rr(12, e), xor_rr(10, 11));
    let a3 = xa_asm(
        xa_simd_rorx(a2, 11, e, 41),
        xor_rr(12, g),
        xor_rr(10, 11),
        add_rr(h, 12),
        add_rr(h, 10),
        add_rr(d, h)
    );
    let a4 = xa_simd_rorx(xa_simd_rorx(a3, 13, a, 28), 11, a, 34);
    let a5 = xa_asm(a4, mov_rr(ab, a), xor_rr(ab, b), xor_rr(13, 11));
    let a6 = xa_asm(
        xa_simd_rorx(a5, 11, a, 39),
        and_rr(bc, ab),
        xor_rr(13, 11),
        xor_rr(bc, b),
        add_rr(13, bc),
        add_rr(h, 13)
    );
    a6
}

// local
fn xa_simd_sha512_rot(sv: Val) -> Val {
    vec![nth(7, sv), nth(0, sv), nth(1, sv), nth(2, sv), nth(3, sv), nth(4, sv), nth(5, sv), nth(6, sv)]
}

// local
fn xa_simd_push_n(acc: Val, xs: Val, n: Val) -> Val {
    if ((n == 0) || xs.is_none()) {
        cons(acc, xs)
    } else {
        xa_simd_push_n(cons(head(xs), acc), tail(xs), (n - 1))
    }
}

// local
fn xa_simd_interleave(acc: Val, r: Val, v: Val) -> Val {
    if (r.is_none() && v.is_none()) {
        acc
    } else {
        let pr = xa_simd_push_n(acc, r, 4);
        let pv = xa_simd_push_n(head(pr), v, 1);
        xa_simd_interleave(head(pv), tail(pr), tail(pv))
    }
}

/// Emit 16 SHA-512 rounds (4 groups of 4); when `sched` is true, interleave `sched4(s)` and store W+K to [rsp+32s].
// local
fn xa_simd_sha512_16(acc: Val, s: Val, sv: Val, bc: Val, ab: Val, sched: Val) -> Val {
    if (s > 3) {
        acc
    } else {
        let t0 = (4 * s);
        let sv1 = xa_simd_sha512_rot(sv);
        let sv2 = xa_simd_sha512_rot(sv1);
        let sv3 = xa_simd_sha512_rot(sv2);
        let sv4 = xa_simd_sha512_rot(sv3);
        let r = reverse(xa_simd_sha512_rnd(xa_simd_sha512_rnd(xa_simd_sha512_rnd(xa_simd_sha512_rnd(None, t0, sv, bc, ab), (t0 + 1), sv1, ab, bc), (t0 + 2), sv2, bc, ab), (t0 + 3), sv3, ab, bc));
        let v = (if al_truthy(&(sched)) { reverse(xa_simd_sha512_sched4(None, s)) } else { None });
        let a1 = xa_simd_interleave(acc, r, v);
        let a2 = (if al_truthy(&(sched)) { xa_simd_yst64(a1, 4, (32 * s), 4) } else { a1 });
        xa_simd_sha512_16(a2, (s + 1), sv4, bc, ab, sched)
    }
}

// local
fn xa_simd_sha512_loadst(acc: Val, regs: Val, i: Val) -> Val {
    if regs.is_none() {
        acc
    } else {
        xa_simd_sha512_loadst(xa_simd_ldq(acc, head(regs), 14, (8 * i)), tail(regs), (i + 1))
    }
}

/// Davies-Meyer feed-forward keeping updated H[0..7] live in sv registers (zero reload / store-forwarding stall).
// local
fn xa_simd_sha512_addkeep(acc: Val, regs: Val, i: Val) -> Val {
    if regs.is_none() {
        acc
    } else {
        let r = head(regs);
        let off = (8 * i);
        xa_simd_sha512_addkeep(xa_simd_stq(xa_simd_addq_m(acc, r, 14, off), 14, off, r), tail(regs), (i + 1))
    }
}

// local
fn xa_simd_wipe32(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_simd_wipe32(xa_simd_yst64(acc, 4, off, 0), (off + 32), (n - 1))
    }
}

/// Emit `rt_sha512_blocks_avx512(rdi = st, rsi = blk, rdx = nblocks, rcx = kp) -> rax = 1`.
// local
fn xa_rt_sha512_avx512_onto(acc: Val) -> Val {
    let sv = vec![0, 3, 1, 2, 6, 7, 8, 9];
    let a0 = xa_asm(
        acc,
        label("rt_sha512_blocks_avx512"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 232),
        mov_rr(15, 1)
    );
    let a1 = xa_asm(
        xa_simd_stq(xa_simd_stq(xa_simd_stq(a0, 4, 160, 7), 4, 168, 6), 4, 176, 2),
        mov_rr(10, 15),
        add_ri(10, 640),
        mov_mr(4, 184, 10)
    );
    let a2 = xa_simd_yld64(xa_simd_store_u32s(a1, 0, 128, vec![67438087, 66051, 202182159, 134810123, 67438087, 66051, 202182159, 134810123]), 15, 4, 128);
    let a3 = xa_simd_sha512_loadst(xa_asm(a2, mov_rm(14, 4, 160)), sv, 0);
    let a4 = xa_asm(a3, label(".Lsha512z_blk"), mov_rm(14, 4, 168));
    let a5 = xa_asm(
        xa_simd_sha512_load(a4, 0),
        add_ri(14, 128),
        mov_mr(4, 168, 14),
        mov_rr(5, 3),
        xor_rr(5, 1),
        add_ri(15, 128),
        label(".Lsha512z_r16")
    );
    let a6 = xa_asm(
        xa_simd_sha512_16(a5, 0, sv, 5, 14, true),
        add_ri(15, 128),
        mov_rm(10, 4, 184),
        cmp_rr(15, 10),
        jcc("b", ".Lsha512z_r16")
    );
    let a7 = xa_simd_sha512_addkeep(xa_asm(xa_simd_sha512_16(a6, 0, sv, 5, 14, None), sub_ri(15, 640), mov_rm(14, 4, 160)), sv, 0);
    let a8 = xa_asm(
        a7,
        mov_rm(10, 4, 176),
        sub_ri(10, 1),
        mov_mr(4, 176, 10),
        jcc("ne", ".Lsha512z_blk"),
        vpxor_yyy(0, 0, 0)
    );
    xa_asm(
        xa_simd_vzeroall(xa_simd_wipe32(a8, 0, 7)),
        xor_rr(10, 10),
        xor_rr(11, 11),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(7, 7),
        xor_rr(6, 6),
        xor_rr(2, 2),
        xor_rr(1, 1),
        mov_ri(0, 1),
        add_ri(4, 232),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(5),
        pop(3),
        ret()
    )
}

// local
fn xa_simd_rk_step(acc: Val, dst: Val, src: Val, rcon: Val, shuf: Val, off: Val) -> Val {
    let a1 = xa_simd_aeskeygen(acc, 1, src, rcon);
    let a2 = xa_asm(a1, pshufd_xxi(1, 1, shuf), movdqa_xx(2, dst));
    let a3 = xa_asm(xa_simd_pslldq(a2, 2, 4), pxor_xx(dst, 2));
    let a4 = xa_asm(xa_simd_pslldq(a3, 2, 4), pxor_xx(dst, 2));
    xa_asm(xa_simd_pslldq(a4, 2, 4), pxor_xx(dst, 2), pxor_xx(dst, 1), movdqu_mx(4, off, dst))
}

// local
fn xa_simd_aes256_exp_lp(acc: Val, rcons: Val, off: Val) -> Val {
    let a1 = xa_simd_rk_step(acc, 0, 3, head(rcons), 255, off);
    if tail(rcons).is_none() {
        a1
    } else {
        xa_simd_aes256_exp_lp(xa_simd_rk_step(a1, 3, 0, 0, 170, (off + 16)), tail(rcons), (off + 32))
    }
}

/// Expand AES-256 key at `[base + disp]` into `[rsp + 0..239]`.
// local
fn xa_simd_aes256_expand(acc: Val, base: Val, disp: Val) -> Val {
    xa_simd_aes256_exp_lp(xa_asm(
        acc,
        movdqu_xm(0, base, disp),
        movdqu_xm(3, base, (disp + 16)),
        movdqu_mx(4, 0, 0),
        movdqu_mx(4, 16, 3)
    ), vec![1, 2, 4, 8, 16, 32, 64], 32)
}

// local
fn xa_simd_enc1_lp(acc: Val, blk: Val, off: Val) -> Val {
    if (off == 224) {
        xa_simd_aesenclast(xa_asm(acc, movdqu_xm(15, 4, 224)), blk, 15)
    } else {
        xa_simd_enc1_lp(xa_simd_aesenc(xa_asm(acc, movdqu_xm(15, 4, off)), blk, 15), blk, (off + 16))
    }
}

// local
fn xa_simd_enc1(acc: Val, blk: Val) -> Val {
    xa_simd_enc1_lp(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(blk, 15)), blk, 16)
}

// local
fn xa_simd_enc4_lp(acc: Val, off: Val) -> Val {
    if (off == 224) {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, 224));
        let a1 = xa_simd_aesenclast(xa_simd_aesenclast(a0, 0, 15), 1, 15);
        xa_simd_aesenclast(xa_simd_aesenclast(a1, 2, 15), 3, 15)
    } else {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, off));
        let a1 = xa_simd_aesenc(xa_simd_aesenc(a0, 0, 15), 1, 15);
        xa_simd_enc4_lp(xa_simd_aesenc(xa_simd_aesenc(a1, 2, 15), 3, 15), (off + 16))
    }
}

// local
fn xa_simd_enc4(acc: Val) -> Val {
    xa_simd_enc4_lp(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)), 16)
}

/// Two-step Montgomery POLYVAL reduction: dst = mont_red(lo, hi) with POLY at xmm7 (`low64 = 0xC200000000000000`).
/// Clobbers lo, hi, t.
// local
fn xa_simd_pv_red(acc: Val, dst: Val, lo: Val, hi: Val, t: Val) -> Val {
    let a0 = xa_simd_pclmul(xa_asm(acc, movdqa_xx(t, lo)), t, 7, 0);
    let a1 = xa_asm(a0, pshufd_xxi(lo, lo, 78), pxor_xx(lo, t));
    let a2 = xa_simd_pclmul(xa_asm(a1, movdqa_xx(t, lo)), t, 7, 0);
    xa_asm(a2, pshufd_xxi(lo, lo, 78), pxor_xx(hi, lo), pxor_xx(hi, t), movdqa_xx(dst, hi))
}

/// Single-block POLYVAL multiply: dst = polyval_mul(a, b) (xmm7 = POLY, clobbers xmm0..xmm4).
// local
fn xa_simd_pv_mul(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    let a0 = xa_simd_pclmul(xa_asm(acc, movdqa_xx(0, a)), 0, b, 0);
    let a1 = xa_simd_pclmul(xa_asm(a0, movdqa_xx(1, a)), 1, b, 17);
    let a2 = xa_simd_pclmul(xa_asm(a1, pshufd_xxi(2, a, 78), pxor_xx(2, a), pshufd_xxi(3, b, 78), pxor_xx(3, b)), 2, 3, 0);
    let a3 = xa_asm(a2, pxor_xx(2, 0), pxor_xx(2, 1), movdqa_xx(3, 2));
    let a4 = xa_asm(xa_simd_pslldq(a3, 3, 8), pxor_xx(0, 3));
    let a5 = xa_asm(xa_simd_emit(a4, vec![102, 15, 115, 218, 8]), pxor_xx(1, 2));
    xa_simd_pv_red(a5, dst, 0, 1, 4)
}

/// Accumulate one Karatsuba term `(blk * [rsp+hoff])` into lo=xmm12, hi=xmm13, mid=xmm14 (`first` initializes).
// local
fn xa_simd_pv_acc(acc: Val, blk: Val, hoff: Val, moff: Val, first: Val) -> Val {
    let a0 = xa_simd_pclmul(xa_asm(acc, movdqu_xm(4, 4, hoff), movdqa_xx(5, blk)), 5, 4, 0);
    let a1 = xa_simd_pclmul(xa_asm(a0, movdqa_xx(6, blk)), 6, 4, 17);
    let a2 = xa_simd_pclmul(xa_asm(a1, movdqu_xm(4, 4, moff), pshufd_xxi(15, blk, 78), pxor_xx(15, blk)), 15, 4, 0);
    if al_truthy(&(first)) {
        xa_asm(a2, movdqa_xx(12, 5), movdqa_xx(13, 6), movdqa_xx(14, 15))
    } else {
        xa_asm(a2, pxor_xx(12, 5), pxor_xx(13, 6), pxor_xx(14, 15))
    }
}

/// Finish Karatsuba fold of xmm12/13/14 and 2-step Montgomery reduction into xmm10.
// local
fn xa_simd_pv_fold4(acc: Val) -> Val {
    let a0 = xa_asm(acc, pxor_xx(14, 12), pxor_xx(14, 13), movdqa_xx(4, 14));
    let a1 = xa_asm(xa_simd_pslldq(a0, 4, 8), pxor_xx(12, 4));
    let a2 = xa_asm(xa_simd_emit(a1, vec![102, 65, 15, 115, 222, 8]), pxor_xx(13, 14));
    xa_simd_pv_red(a2, 10, 12, 13, 4)
}

/// 4-lane ZMM POLYVAL multiply-accumulate of `src` by H-quad `qreg` into lo=zmm8, hi=zmm9, mid=zmm14 (`first` initializes).
// local
fn xa_simd_zpv_acc(acc: Val, src: Val, qreg: Val, first: Val) -> Val {
    if al_truthy(&(first)) {
        let a0 = xa_simd_zclmul(xa_simd_zclmul(acc, 8, src, qreg, 0), 9, src, qreg, 17);
        let a1 = xa_simd_zclmul(xa_simd_zclmul(a0, 14, src, qreg, 1), 12, src, qreg, 16);
        xa_simd_zxor(a1, 14, 14, 12)
    } else {
        let a0 = xa_simd_zclmul(xa_simd_zclmul(acc, 11, src, qreg, 0), 12, src, qreg, 17);
        let a1 = xa_simd_zxor(xa_simd_zxor(a0, 8, 8, 11), 9, 9, 12);
        let a2 = xa_simd_zclmul(xa_simd_zclmul(a1, 11, src, qreg, 1), 12, src, qreg, 16);
        xa_simd_ztern(a2, 14, 11, 12, 150)
    }
}

/// Fold zmm14 into zmm8/zmm9, 2-step ZMM Montgomery reduce by zmm26 (POLY), horizontal XOR 4 lanes into xmm10.
// local
fn xa_simd_zpv_fold(acc: Val) -> Val {
    let a0 = xa_simd_zsrldq(xa_simd_zslldq(acc, 12, 14, 8), 14, 14, 8);
    let a1 = xa_simd_zxor(xa_simd_zxor(a0, 8, 8, 12), 9, 9, 14);
    let a2 = xa_simd_zxor(xa_simd_zpshufd(xa_simd_zclmul(a1, 12, 8, 26, 0), 8, 8, 78), 8, 8, 12);
    let a3 = xa_simd_ztern(xa_simd_zpshufd(xa_simd_zclmul(a2, 12, 8, 26, 0), 8, 8, 78), 9, 8, 12, 150);
    let a4 = xa_simd_zxor(xa_simd_zshuf64(a3, 12, 9, 9, 238), 9, 9, 12);
    let a5 = xa_simd_zxor(xa_simd_zshuf64(a4, 12, 9, 9, 85), 9, 9, 12);
    let a6 = xa_simd_zxor(a5, 14, 14, 14);
    xa_simd_xxor(a6, 10, 9, 14)
}

/// ZMM lane-wise `dst = a * h` (dst != a, h; h in all lanes, POLY in zmm26; clobbers zmm11, zmm12, zmm14).
// local
fn xa_simd_zpv_mul(acc: Val, dst: Val, a: Val, h: Val) -> Val {
    let a0 = xa_simd_zclmul(xa_simd_zclmul(acc, 11, a, h, 0), dst, a, h, 17);
    let a1 = xa_simd_zxor(xa_simd_zclmul(xa_simd_zclmul(a0, 14, a, h, 1), 12, a, h, 16), 14, 14, 12);
    let a2 = xa_simd_zxor(xa_simd_zxor(xa_simd_zsrldq(xa_simd_zslldq(a1, 12, 14, 8), 14, 14, 8), 11, 11, 12), dst, dst, 14);
    let a3 = xa_simd_zxor(xa_simd_zpshufd(xa_simd_zclmul(a2, 12, 11, 26, 0), 11, 11, 78), 11, 11, 12);
    xa_simd_ztern(xa_simd_zpshufd(xa_simd_zclmul(a3, 12, 11, 26, 0), 11, 11, 78), dst, 11, 12, 150)
}

/// Emit POLYVAL pass over `rcx` bytes at `rsi` into `xmm10`: 16-block ZMM VPCLMULQDQ when flags&64 and len>=256,
/// then 4-block XMM PCLMULQDQ, 1-block XMM, and 1..15 zero-padded tail.
// local
fn xa_simd_pv_buf(acc: Val, p: Val) -> Val {
    let z0 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 464), 0, 0, 72),
        test_ri(0, 64),
        jcc("e", concat(p, "_64")),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_64")),
        movdqu_xm(0, 4, 368),
        movdqu_mx(4, 736, 0),
        movdqu_xm(0, 4, 352),
        movdqu_mx(4, 752, 0),
        movdqu_xm(0, 4, 336),
        movdqu_mx(4, 768, 0),
        movdqu_xm(0, 4, 320),
        movdqu_mx(4, 784, 0)
    );
    let z1 = xa_simd_zld(xa_simd_zbcast(xa_simd_zbcast(z0, 26, 4, 304), 25, 4, 368), 30, 4, 736);
    let z2 = xa_simd_zpv_mul(xa_simd_zpv_mul(xa_simd_zpv_mul(z1, 29, 30, 25), 28, 29, 25), 27, 28, 25);
    let z3 = xa_simd_xxor(xa_simd_zxor(z2, 14, 14, 14), 10, 10, 14);
    let z4 = xa_asm(z3, label(concat(p, "_z256")), cmp_ri(1, 256), jcc("b", concat(p, "_zdn")));
    let z5 = xa_simd_zld(xa_simd_zld(xa_simd_zld(xa_simd_zxor(xa_simd_zld(z4, 0, 6, 0), 0, 0, 10), 1, 6, 64), 2, 6, 128), 3, 6, 192);
    let z6 = xa_simd_zpv_fold(xa_simd_zpv_acc(xa_simd_zpv_acc(xa_simd_zpv_acc(xa_simd_zpv_acc(z5, 0, 27, true), 1, 28, None), 2, 29, None), 3, 30, None));
    let z7 = xa_asm(
        xa_simd_vzeroupper(xa_simd_zero_hi_zmms(xa_asm(z6, add_ri(6, 256), sub_ri(1, 256), jmp(concat(p, "_z256")), label(concat(p, "_zdn"))), 25, 30)),
        movdqu_xm(7, 4, 304),
        movdqu_xm(8, 4, 240)
    );
    let a0 = xa_asm(
        z7,
        label(concat(p, "_64")),
        cmp_ri(1, 64),
        jcc("b", concat(p, "_16")),
        movdqu_xm(0, 6, 0),
        pxor_xx(0, 10),
        movdqu_xm(1, 6, 16),
        movdqu_xm(2, 6, 32),
        movdqu_xm(3, 6, 48)
    );
    let a1 = xa_simd_pv_acc(xa_simd_pv_acc(xa_simd_pv_acc(xa_simd_pv_acc(a0, 0, 368, 432, true), 1, 352, 416, None), 2, 336, 400, None), 3, 320, 384, None);
    let a2 = xa_asm(
        xa_simd_pv_fold4(a1),
        add_ri(6, 64),
        sub_ri(1, 64),
        jmp(concat(p, "_64")),
        label(concat(p, "_16")),
        cmp_ri(1, 16),
        jcc("b", concat(p, "_rem")),
        movdqu_xm(0, 6, 0),
        pxor_xx(10, 0)
    );
    let a3 = xa_asm(
        xa_simd_pv_mul(a2, 10, 10, 8),
        add_ri(6, 16),
        sub_ri(1, 16),
        jmp(concat(p, "_16")),
        label(concat(p, "_rem")),
        cmp_ri(1, 0),
        jcc("e", concat(p, "_done")),
        xor_rr(0, 0)
    );
    let a4 = xa_asm(
        xa_simd_stq(xa_simd_stq(a3, 4, 288, 0), 4, 296, 0),
        xor_rr(9, 9),
        label(concat(p, "_cp")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 288),
        add_rr(10, 9),
        mov_mr8(10, 0, 0),
        add_ri(6, 1),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", concat(p, "_cp")),
        movdqu_xm(0, 4, 288),
        pxor_xx(10, 0)
    );
    xa_asm(xa_simd_pv_mul(a4, 10, 10, 8), label(concat(p, "_done")))
}

/// Broadcast AES-256 round keys [rsp + 0..239] into zmm16..zmm30 (15 round keys).
// local
fn xa_simd_z_load_rks(acc: Val, r: Val) -> Val {
    if (r > 14) {
        acc
    } else {
        xa_simd_z_load_rks(xa_simd_zbcast(acc, (16 + r), 4, (16 * r)), (r + 1))
    }
}

/// Emit 14 AES-256 rounds on zmm0..zmm3 using zmm16..zmm30.
// local
fn xa_simd_z_enc16_lp(acc: Val, r: Val) -> Val {
    if (r == 14) {
        xa_simd_zaesenc(xa_simd_zaesenc(xa_simd_zaesenc(xa_simd_zaesenc(acc, 0, 0, 30, true), 1, 1, 30, true), 2, 2, 30, true), 3, 3, 30, true)
    } else {
        xa_simd_z_enc16_lp(xa_simd_zaesenc(xa_simd_zaesenc(xa_simd_zaesenc(xa_simd_zaesenc(acc, 0, 0, (16 + r), None), 1, 1, (16 + r), None), 2, 2, (16 + r), None), 3, 3, (16 + r), None), (r + 1))
    }
}

// local
fn xa_simd_z_enc16(acc: Val) -> Val {
    xa_simd_z_enc16_lp(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(xa_simd_zxor(acc, 0, 0, 16), 1, 1, 16), 2, 2, 16), 3, 3, 16), 1)
}

/// Emit CTR-LE pass over `rcx` bytes from `rsi` -> `rdi` using counter in `xmm11` (ZMM 16-block when flags&64, else 4-block AES-NI).
// local
fn xa_simd_siv_ctr(acc: Val, p: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 464), 0, 0, 72),
        test_ri(0, 64),
        jcc("e", concat(p, "_a4")),
        cmp_ri(1, 256),
        jcc("b", concat(p, "_a4")),
        movdqu_mx(4, 288, 11)
    );
    let a1 = xa_simd_z_load_rks(a0, 0);
    let a2 = xa_simd_zld(xa_simd_store_u32s(xa_simd_zbcast(a1, 13, 4, 288), 0, 480, vec![0, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0]), 14, 4, 480);
    let a3 = xa_simd_zbcast(xa_simd_store_u32s(xa_simd_zaddd(a2, 13, 13, 14), 0, 480, vec![4, 0, 0, 0]), 15, 4, 480);
    let a4 = xa_asm(a3, label(concat(p, "_z16")), cmp_ri(1, 256), jcc("b", concat(p, "_zdn")));
    let a5 = xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zaddd(xa_simd_zxor(xa_simd_zxor(a4, 14, 14, 14), 0, 13, 14), 1, 0, 15), 2, 1, 15), 3, 2, 15), 13, 3, 15);
    let a6 = xa_simd_z_enc16(a5);
    let a7 = xa_simd_zst(xa_simd_zxorm(xa_simd_zst(xa_simd_zxorm(xa_simd_zst(xa_simd_zxorm(xa_simd_zst(xa_simd_zxorm(a6, 0, 0, 6, 0), 7, 0, 0), 1, 1, 6, 64), 7, 64, 1), 2, 2, 6, 128), 7, 128, 2), 3, 3, 6, 192), 7, 192, 3);
    let a8 = xa_asm(
        xa_simd_vzeroupper(xa_simd_zero_hi_zmms(xa_asm(
            a7,
            add_ri(6, 256),
            add_ri(7, 256),
            sub_ri(1, 256),
            jmp(concat(p, "_z16")),
            label(concat(p, "_zdn"))
        ), 16, 30)),
        movdqa_xx(11, 13)
    );
    let a9 = xa_asm(
        a8,
        label(concat(p, "_a4")),
        movdqu_xm(5, 4, 448),
        label(concat(p, "_64")),
        cmp_ri(1, 64),
        jcc("b", concat(p, "_16")),
        movdqa_xx(0, 11)
    );
    let a10 = xa_simd_paddd(xa_asm(
        xa_simd_paddd(xa_asm(xa_simd_paddd(xa_asm(xa_simd_paddd(a9, 11, 5), movdqa_xx(1, 11)), 11, 5), movdqa_xx(2, 11)), 11, 5),
        movdqa_xx(3, 11)
    ), 11, 5);
    let a11 = xa_asm(
        xa_simd_enc4(a10),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(7, 0, 0),
        movdqu_xm(4, 6, 16),
        pxor_xx(1, 4),
        movdqu_mx(7, 16, 1),
        movdqu_xm(4, 6, 32),
        pxor_xx(2, 4),
        movdqu_mx(7, 32, 2),
        movdqu_xm(4, 6, 48),
        pxor_xx(3, 4),
        movdqu_mx(7, 48, 3),
        add_ri(6, 64),
        add_ri(7, 64),
        sub_ri(1, 64),
        jmp(concat(p, "_64")),
        label(concat(p, "_16")),
        cmp_ri(1, 16),
        jcc("b", concat(p, "_rem")),
        movdqa_xx(0, 11)
    );
    let a12 = xa_asm(
        xa_simd_enc1(xa_simd_paddd(a11, 11, 5), 0),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(7, 0, 0),
        add_ri(6, 16),
        add_ri(7, 16),
        sub_ri(1, 16),
        jmp(concat(p, "_16")),
        label(concat(p, "_rem")),
        cmp_ri(1, 0),
        jcc("e", concat(p, "_done")),
        movdqa_xx(0, 11)
    );
    let a13 = xa_asm(
        xa_simd_enc1(a12, 0),
        movdqu_mx(4, 288, 0),
        xor_rr(9, 9),
        label(concat(p, "_cp")),
        movzx_rm8(0, 6, 0),
        mov_rr(10, 4),
        add_ri(10, 288),
        add_rr(10, 9),
        movzx_rm8(2, 10, 0),
        xor_rr(0, 2),
        mov_mr8(7, 0, 0),
        add_ri(6, 1),
        add_ri(7, 1),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", concat(p, "_cp")),
        label(concat(p, "_done"))
    );
    a13
}

/// Derive auth_key ([rsp+240], xmm8) and enc_key ([rsp+256..287]) from key_gen_key + nonce, then expand enc_key and H^1..H^4.
// local
fn xa_simd_siv_setup(acc: Val) -> Val {
    let a0 = xa_simd_stq(xa_asm(acc, label("rt_aead_aes256_gcm_siv_hw"), push(3), push(5), push(14), sub_ri(4, 1120)), 4, 464, 7);
    let a1 = xa_simd_aes256_expand(xa_simd_ldq(a0, 7, 7, 0), 7, 0);
    let a2 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(a1, 0, 4, 464), 6, 0, 8),
        xor_rr(0, 0),
        mov_mr32(4, 288, 0),
        mov_rm32(0, 6, 0),
        mov_mr32(4, 292, 0),
        mov_rm32(0, 6, 4),
        mov_mr32(4, 296, 0),
        mov_rm32(0, 6, 8),
        mov_mr32(4, 300, 0)
    );
    let a3 = xa_asm(
        xa_simd_store_u32s(a2, 0, 448, vec![1, 0, 0, 0]),
        movdqu_xm(5, 4, 448),
        movdqu_xm(0, 4, 288),
        movdqa_xx(1, 0)
    );
    let a4 = xa_simd_paddd(xa_asm(xa_simd_paddd(xa_asm(xa_simd_paddd(a3, 1, 5), movdqa_xx(2, 1)), 2, 5), movdqa_xx(3, 2)), 3, 5);
    let a5 = xa_simd_paddd(xa_asm(xa_simd_paddd(xa_asm(a4, movdqa_xx(8, 3)), 8, 5), movdqa_xx(9, 8)), 9, 5);
    let a6 = xa_simd_enc1(xa_simd_enc1(xa_simd_enc4(a5), 8), 9);
    let a7 = xa_asm(
        xa_simd_punpcklqdq(xa_simd_punpcklqdq(xa_simd_punpcklqdq(a6, 0, 1), 2, 3), 8, 9),
        movdqu_mx(4, 240, 0),
        movdqu_mx(4, 256, 2),
        movdqu_mx(4, 272, 8)
    );
    let a8 = xa_simd_aes256_expand(a7, 4, 256);
    let a9 = xa_asm(
        xa_simd_store_u32s(a8, 0, 304, vec![0, -1040187392, 0, 0]),
        movdqu_xm(7, 4, 304),
        movdqu_xm(8, 4, 240),
        movdqu_mx(4, 320, 8),
        pshufd_xxi(0, 8, 78),
        pxor_xx(0, 8),
        movdqu_mx(4, 384, 0)
    );
    let a10 = xa_asm(
        xa_simd_pv_mul(a9, 9, 8, 8),
        movdqu_mx(4, 336, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 400, 0)
    );
    let a11 = xa_asm(
        xa_simd_pv_mul(a10, 9, 9, 8),
        movdqu_mx(4, 352, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 416, 0)
    );
    let a12 = xa_asm(
        xa_simd_pv_mul(a11, 9, 9, 8),
        movdqu_mx(4, 368, 9),
        pshufd_xxi(0, 9, 78),
        pxor_xx(0, 9),
        movdqu_mx(4, 432, 0)
    );
    xa_asm(a12, pxor_xx(10, 10))
}

/// Finalize POLYVAL length block, XOR nonce, mask bit 127, and encrypt under rk_enc into xmm10.
// local
fn xa_simd_siv_tag(acc: Val) -> Val {
    let a0 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(acc, 0, 4, 464), 8, 0, 24), 9, 0, 40);
    let a1 = xa_asm(a0, shl_ri(8, 3), shl_ri(9, 3));
    let a2 = xa_asm(xa_simd_stq(xa_simd_stq(a1, 4, 288, 8), 4, 296, 9), movdqu_xm(0, 4, 288), pxor_xx(10, 0));
    let a3 = xa_simd_pv_mul(a2, 10, 10, 8);
    let a4 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(a3, 0, 4, 464), 6, 0, 8),
        mov_rm(8, 6, 0),
        mov_mr(4, 288, 8),
        mov_rm32(8, 6, 8),
        mov_mr(4, 296, 8),
        movdqu_xm(0, 4, 288),
        pxor_xx(10, 0)
    );
    let a5 = xa_simd_pand(xa_asm(xa_simd_store_u32s(a4, 0, 288, vec![-1, -1, -1, 2147483647]), movdqu_xm(0, 4, 288)), 10, 0);
    xa_simd_enc1(a5, 10)
}

/// Emit `rt_aead_aes256_gcm_siv_hw(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
fn xa_rt_aead_siv_onto(acc: Val) -> Val {
    let a0 = xa_simd_siv_setup(acc);
    let a1 = xa_asm(xa_simd_ldq(xa_simd_ldq(a0, 0, 4, 464), 8, 0, 64), test_rr(8, 8), jcc("ne", ".Lsiv_open"));
    let a2 = xa_simd_pv_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a1, 0, 4, 464), 6, 0, 16), 1, 0, 24), ".Lsiv_sa");
    let a3 = xa_simd_pv_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a2, 0, 4, 464), 6, 0, 32), 1, 0, 40), ".Lsiv_sp");
    let a4 = xa_asm(xa_simd_siv_tag(a3), mov_rm(0, 4, 464), mov_rm(2, 0, 56), movdqu_mx(2, 0, 10));
    let a5 = xa_simd_por(xa_asm(
        xa_simd_store_u32s(a4, 0, 288, vec![0, 0, 0, -2147483648]),
        movdqa_xx(11, 10),
        movdqu_xm(0, 4, 288)
    ), 11, 0);
    let a6 = xa_simd_siv_ctr(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a5, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48), ".Lsiv_sc");
    let a7 = xa_asm(a6, mov_ri(8, 1), jmp(".Lsiv_exit"));
    let a8 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(xa_asm(a7, label(".Lsiv_open")), 0, 4, 464), 2, 0, 56),
        movdqu_xm(11, 2, 0)
    );
    let a9 = xa_simd_por(xa_asm(xa_simd_store_u32s(a8, 0, 288, vec![0, 0, 0, -2147483648]), movdqu_xm(0, 4, 288)), 11, 0);
    let a10 = xa_simd_siv_ctr(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a9, 0, 4, 464), 6, 0, 32), 1, 0, 40), 7, 0, 48), ".Lsiv_oc");
    let a11 = xa_simd_pv_buf(xa_asm(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a10, 0, 4, 464), 6, 0, 16), 1, 0, 24), pxor_xx(10, 10)), ".Lsiv_oa");
    let a12 = xa_simd_pv_buf(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a11, 0, 4, 464), 6, 0, 48), 1, 0, 40), ".Lsiv_op");
    let a13 = xa_asm(
        xa_simd_siv_tag(a12),
        movdqu_mx(4, 288, 10),
        mov_rm(0, 4, 464),
        mov_rm(2, 0, 56),
        mov_rm(14, 4, 288),
        mov_rm(3, 4, 296)
    );
    let a14 = xa_asm(
        xa_simd_xorq_m(xa_simd_xorq_m(a13, 14, 2, 0), 3, 2, 8),
        mov_ri(8, 1),
        or_rr(14, 3),
        jcc("e", ".Lsiv_exit")
    );
    let a15 = xa_asm(xa_simd_ldq(xa_simd_ldq(a14, 1, 0, 40), 7, 0, 48), xor_rr(0, 0));
    let a16 = xa_asm(xa_simd_emit(a15, vec![243, 170]), xor_rr(8, 8), label(".Lsiv_exit"));
    let a17 = xa_simd_zero_xmms(xa_simd_wipe16(xa_asm(a16, pxor_xx(1, 1)), 0, 70), 0);
    xa_asm(
        a17,
        mov_rr(0, 8),
        xor_rr(11, 11),
        xor_rr(10, 10),
        xor_rr(9, 9),
        xor_rr(8, 8),
        xor_rr(2, 2),
        xor_rr(1, 1),
        xor_rr(6, 6),
        xor_rr(7, 7),
        add_ri(4, 1120),
        pop(14),
        pop(5),
        pop(3),
        ret()
    )
}

/// Copy `n` 16-byte blocks from `[src-base + src-off]` to `[dst-base + dst-off]` via xmm15 (legacy SSE only).
pub fn xa_aead_gcm_copy16(acc: Val, dst_base: Val, dst_off: Val, src_base: Val, src_off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_aead_gcm_copy16(xa_asm(acc, movdqu_xm(15, src_base, src_off), movdqu_mx(dst_base, dst_off, 15)), dst_base, (dst_off + 16), src_base, (src_off + 16), (n - 1))
    }
}

/// Emit `vpclmulqdq zmm_dst, zmm_a, [base + disp], imm8` (512-bit EVEX, disp8*64 compressed).
// local
fn xa_simd_zclmul_m(acc: Val, dst: Val, a: Val, base: Val, disp: Val, imm: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 3, 0, a, 68, dst, base, disp, 64, imm)
}

/// Emit `vinserti32x4 zmm_dst, zmm_src, [rsp + off], imm8`.
// local
fn xa_simd_zins_m(acc: Val, dst: Val, src: Val, off: Val, imm: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 3, 0, src, 56, dst, 4, off, 16, imm)
}

/// Store Q quad `reg` to `[base + qoff]` and its Karatsuba middle `vpshufd(reg, 0x4E) ^ reg` to `[base + qkoff]`
/// (temporary zmm12).
// local
fn xa_simd_zst_q_qk(acc: Val, base: Val, qoff: Val, qkoff: Val, reg: Val) -> Val {
    xa_simd_zst(xa_simd_zxor(xa_simd_zpshufd(xa_simd_zst(acc, base, qoff, reg), 12, reg, 78), 12, 12, reg), base, qkoff, 12)
}

/// Reduce `[lo, hi, mid]` lane-wise with the reduction constant at `[rsp + 1472]` into `hi` (temporary `t`).
// local
fn xa_simd_gcm_zreduce(acc: Val, lo: Val, hi: Val, mid: Val, t: Val) -> Val {
    let a0 = xa_simd_zsrldq(xa_simd_zslldq(acc, t, mid, 8), mid, mid, 8);
    let a1 = xa_simd_zclmul_m(xa_simd_zxor(xa_simd_zxor(a0, lo, lo, t), hi, hi, mid), t, lo, 4, 1472, 0);
    let a2 = xa_simd_zclmul_m(xa_simd_zxor(xa_simd_zpshufd(a1, lo, lo, 78), lo, lo, t), t, lo, 4, 1472, 0);
    xa_simd_ztern(xa_simd_zpshufd(a2, lo, lo, 78), hi, lo, t, 150)
}

/// Lane-wise GF(2^128) product `dst = a * h` reduced mod GCM polynomial at `[rsp + 1472]` (`a`, `h` preserved).
// local
fn xa_simd_gcm_zmulr(acc: Val, dst: Val, a: Val, h: Val, lo: Val, mid: Val, t: Val) -> Val {
    let a0 = xa_simd_zclmul(xa_simd_zclmul(xa_simd_zclmul(xa_simd_zclmul(acc, lo, a, h, 0), dst, a, h, 17), mid, a, h, 1), t, a, h, 16);
    xa_simd_gcm_zreduce(xa_simd_zxor(a0, mid, mid, t), lo, dst, mid, t)
}

/// Compute H power quads Q0..Q7 (H^16'..H^1', H^32'..H^17') and their Karatsuba middles Qk0..Qk7 into `[base + 448..1471]`,
/// reading H^1'..H^4' from `[rsp + 320..383]` and the broadcast reduction poly from `[rsp + 1472]`. Leaves Q0..Q3 in
/// zmm8, zmm4, zmm2, zmm0.
pub fn xa_aead_gcm_zhpow_to(acc: Val, base: Val) -> Val {
    let a0 = xa_simd_zins_m(xa_simd_zins_m(xa_simd_zins_m(xa_simd_zbcast(acc, 0, 4, 368), 0, 0, 352, 1), 0, 0, 336, 2), 0, 0, 320, 3);
    let a1 = xa_simd_gcm_zmulr(xa_simd_zbcast(a0, 1, 4, 368), 2, 0, 1, 3, 5, 6);
    let a2 = xa_simd_gcm_zmulr(xa_simd_gcm_zmulr(xa_simd_zshuf64(a1, 3, 2, 2, 0), 4, 0, 3, 5, 6, 7), 8, 2, 3, 9, 12, 14);
    let a3 = xa_simd_gcm_zmulr(xa_simd_gcm_zmulr(xa_simd_zshuf64(a2, 15, 8, 8, 0), 1, 8, 15, 3, 5, 6), 7, 4, 15, 9, 12, 14);
    let a4 = xa_simd_gcm_zmulr(xa_simd_gcm_zmulr(a3, 3, 2, 15, 5, 6, 9), 5, 0, 15, 6, 12, 14);
    let a5 = xa_simd_zst_q_qk(xa_simd_zst_q_qk(xa_simd_zst_q_qk(xa_simd_zst_q_qk(a4, base, 960, 448, 8), base, 1024, 512, 4), base, 1088, 576, 2), base, 1152, 640, 0);
    xa_simd_zst_q_qk(xa_simd_zst_q_qk(xa_simd_zst_q_qk(xa_simd_zst_q_qk(a5, base, 1216, 704, 1), base, 1280, 768, 7), base, 1344, 832, 3), base, 1408, 896, 5)
}

/// Emit `vpclmulqdq zmm_dst, zmm_src, h, imm` where `h` is either a zmm register (`reg >= 0`) or `[r10 + off]` (`reg < 0`).
// local
fn xa_simd_zclmul_q(acc: Val, dst: Val, src: Val, hreg: Val, qoff: Val, imm: Val) -> Val {
    if (hreg >= 0) {
        xa_simd_zclmul(acc, dst, src, hreg, imm)
    } else {
        xa_simd_zclmul_m(acc, dst, src, 10, qoff, imm)
    }
}

/// Paired 2-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for quads `(j, j + 1)`: folds both products into
/// lo zmm8, hi zmm9, and Karatsuba middle zmm14 using 3-input `vpternlogq` (0x96) and direct memory operands for
/// Q / Qk (AES-128 Q0..Q3 stay in zmm27..zmm30; `first` initializes zmm8/zmm9/zmm14; `cA`/`cB` consumed).
pub fn xa_aead_gcm_zghash_k_pair(acc: Val, j: Val, first: Val, nr: Val, q: Val, qk: Val, xin: Val) -> Val {
    let ca = (4 + j);
    let cb = (5 + j);
    let reg_p = ((nr == 10) && (q == 960));
    let ha = (if al_truthy(&(reg_p)) { (27 + j) } else { -1 });
    let hb = (if al_truthy(&(reg_p)) { (28 + j) } else { -1 });
    let qa = (q + (64 * j));
    let qb = (qa + 64);
    let qka = (qk + (64 * j));
    let qkb = (qka + 64);
    let a0 = xa_simd_z3(xa_simd_z3(acc, 2, 0, 0, ca, ca, 31, -1), 2, 0, 0, cb, cb, 31, -1);
    let a1 = (if (al_truthy(&(xin)) && (j == 0)) { xa_simd_zxor(a0, ca, ca, 10) } else { a0 });
    let a2 = if al_truthy(&(first)) {
        xa_simd_zxor(xa_simd_zclmul_q(xa_simd_zclmul_q(a1, 8, ca, ha, qa, 0), 12, cb, hb, qb, 0), 8, 8, 12)
    } else {
        xa_simd_ztern(xa_simd_zclmul_q(xa_simd_zclmul_q(a1, 11, ca, ha, qa, 0), 12, cb, hb, qb, 0), 8, 11, 12, 150)
    };
    let a3 = if al_truthy(&(first)) {
        xa_simd_zxor(xa_simd_zclmul_q(xa_simd_zclmul_q(a2, 9, ca, ha, qa, 17), 12, cb, hb, qb, 17), 9, 9, 12)
    } else {
        xa_simd_ztern(xa_simd_zclmul_q(xa_simd_zclmul_q(a2, 11, ca, ha, qa, 17), 12, cb, hb, qb, 17), 9, 11, 12, 150)
    };
    let a4 = xa_simd_zxor(xa_simd_zxor(xa_simd_zpshufd(xa_simd_zpshufd(a3, 11, ca, 78), 12, cb, 78), ca, ca, 11), cb, cb, 12);
    if al_truthy(&(first)) {
        xa_simd_zxor(xa_simd_zclmul_m(xa_simd_zclmul_m(a4, 14, ca, 10, qka, 0), 12, cb, 10, qkb, 0), 14, 14, 12)
    } else {
        xa_simd_ztern(xa_simd_zclmul_m(xa_simd_zclmul_m(a4, 11, ca, 10, qka, 0), 12, cb, 10, qkb, 0), 14, 11, 12, 150)
    }
}

/// Emit AES rounds `r..nr` in parallel across `n` quads (`zmm0 .. zmm(n-1)`) using `zmm(16 + r)`.
// local
fn xa_simd_zrnd_n(acc: Val, n: Val, r: Val, nr: Val) -> Val {
    let k = (16 + r);
    let m = (if (r == 0) { 1 } else { 2 });
    let o = (if (r == 0) { 239 } else { (if (r == nr) { 221 } else { 220 }) });
    let a0 = xa_simd_z3(acc, m, 0, o, 0, 0, k, -1);
    let a1 = (if (n >= 2) { xa_simd_z3(a0, m, 0, o, 1, 1, k, -1) } else { a0 });
    let a2 = (if (n >= 3) { xa_simd_z3(a1, m, 0, o, 2, 2, k, -1) } else { a1 });
    if (r == nr) {
        a2
    } else {
        xa_simd_zrnd_n(a2, n, (r + 1), nr)
    }
}

/// Single-quad 3-vpclmulqdq Karatsuba ZMM GHASH accumulator for `reg` against Q(qidx) (qidx=1..3 -> Q1..Q3);
/// `xin`: 0=none, 1=fold xmm10 into lane 0, 2=fold xmm10 into lane 1. `first`: init or XOR-add into zmm8/9/14.
// local
fn xa_simd_zghash_q(acc: Val, reg: Val, qidx: Val, first: Val, nr: Val, xin: Val) -> Val {
    let h = (if (nr == 10) { (27 + qidx) } else { -1 });
    let qo = (960 + (64 * qidx));
    let qko = (448 + (64 * qidx));
    let a0 = xa_simd_z3(acc, 2, 0, 0, reg, reg, 31, -1);
    let a1 = (if (xin == 1) { xa_simd_zxor(a0, reg, reg, 10) } else { (if (xin == 2) { xa_simd_zxor(xa_simd_ev(xa_simd_zxor(a0, 11, 11, 11), 2, 1, 3, 0, 11, 56, 11, 10, 1), reg, reg, 11) } else { a0 }) });
    let a2 = if al_truthy(&(first)) {
        xa_simd_zclmul_q(a1, 8, reg, h, qo, 0)
    } else {
        xa_simd_zxor(xa_simd_zclmul_q(a1, 11, reg, h, qo, 0), 8, 8, 11)
    };
    let a3 = if al_truthy(&(first)) {
        xa_simd_zclmul_q(a2, 9, reg, h, qo, 17)
    } else {
        xa_simd_zxor(xa_simd_zclmul_q(a2, 11, reg, h, qo, 17), 9, 9, 11)
    };
    let a4 = xa_simd_zxor(xa_simd_zpshufd(a3, 11, reg, 78), reg, reg, 11);
    if al_truthy(&(first)) {
        xa_simd_zclmul_m(a4, 14, reg, 10, qko, 0)
    } else {
        xa_simd_zxor(xa_simd_zclmul_m(a4, 11, reg, 10, qko, 0), 14, 14, 11)
    }
}

/// Finish Karatsuba `zmm14 ^= zmm8 ^ zmm9`, reduce 4 lanes with `[rsp + 1472]`, and fold into xmm10 (zeroing upper 384 bits).
// local
fn xa_simd_zghash_fin(acc: Val) -> Val {
    let a0 = xa_simd_ztern(acc, 14, 8, 9, 150);
    let a1 = xa_simd_zxor(xa_simd_zxor(xa_simd_zsrldq(xa_simd_zslldq(a0, 12, 14, 8), 14, 14, 8), 8, 8, 12), 9, 9, 14);
    let a2 = xa_simd_zxor(xa_simd_zpshufd(xa_simd_evm(a1, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78), 8, 8, 12);
    let a3 = xa_simd_ztern(xa_simd_zpshufd(xa_simd_evm(a2, 2, 1, 3, 0, 8, 68, 12, 4, 1472, 64, 0), 8, 8, 78), 9, 8, 12, 150);
    let a4 = xa_simd_vpxorq(xa_simd_ev(a3, 2, 1, 3, 1, 0, 59, 9, 12, 1), 1, 9, 9, 12);
    xa_simd_vpxorq(xa_simd_yext32x4(a4, 12, 9, 1), 0, 10, 9, 12)
}

/// Emit AES rounds `r..nr` on `zmm0..zmm2` stitched with forward GHASH instruction list `g` (`k` insns/round).
// local
fn xa_simd_zrnd3_stitch(acc: Val, r: Val, nr: Val, g: Val, k: Val) -> Val {
    let m = (if (r == 0) { 1 } else { 2 });
    let o = (if (r == 0) { 239 } else { (if (r == nr) { 221 } else { 220 }) });
    let rk = (16 + r);
    let a0 = xa_simd_z3(xa_simd_z3(xa_simd_z3(acc, m, 0, o, 0, 0, rk, -1), m, 0, o, 1, 1, rk, -1), m, 0, o, 2, 2, rk, -1);
    let pr = xa_simd_push_n(a0, g, k);
    if (r == nr) {
        head(xa_simd_push_n(head(pr), tail(pr), 1000000))
    } else {
        xa_simd_zrnd3_stitch(head(pr), (r + 1), nr, tail(pr), k)
    }
}

/// Drain 176 B (11 blocks = 48+64+64 B, e.g. 1,200 B QUIC/TLS MTU) in one 3-quad VAES pass + single GHASH reduction.
/// When `pre-g` is non-nil (stitched from `_zf2` seal flush), overlaps `pre-g` with the 3-quad VAES rounds!
// local
fn xa_simd_ztail11_core(acc: Val, nr: Val, lp: Val, jp: Val, pre_g: Val) -> Val {
    let a1 = xa_simd_z3(acc, 2, 0, 0, 0, 13, 31, -1);
    let a2 = xa_simd_zaddd(xa_simd_zbcast(xa_simd_store_u32s(a1, 0, 256, vec![3, 0, 0, 0]), 11, 4, 256), 13, 13, 11);
    let a3 = xa_simd_zaddd(xa_simd_z3(xa_simd_zaddd(xa_simd_z3(a2, 2, 0, 0, 1, 13, 31, -1), 13, 13, 15), 2, 0, 0, 2, 13, 31, -1), 13, 13, 15);
    let a4 = if pre_g.is_none() {
        xa_simd_zrnd_n(a3, 3, 0, nr)
    } else {
        {
            let gl = reverse(pre_g);
            xa_simd_zrnd3_stitch(a3, 0, nr, gl, al_div((gl.len() + nr), (nr + 1)))
        }
    };
    let a5 = xa_simd_yst64(xa_simd_vpxorq(xa_simd_yld64(a4, 4, 6, 0), 1, 12, 0, 4), 2, 0, 12);
    let a6 = xa_simd_xst64(xa_simd_vpxorq(xa_simd_xld64(xa_simd_ev(a5, 2, 1, 3, 0, 0, 57, 0, 11, 2), 5, 6, 32), 0, 14, 11, 5), 2, 32, 14);
    let a7 = xa_simd_zst(xa_simd_zxor(xa_simd_zld(a6, 6, 6, 48), 1, 1, 6), 2, 48, 1);
    let a8 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(a7, 7, 6, 112), 2, 2, 7), 2, 112, 2),
        cmp_ri(9, 0),
        jcc("ne", concat(lp, "_zt11h"))
    );
    let a9 = xa_asm(
        xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(xa_simd_vmovq64(a8, 1, 4, 12), 0, 5, 14), 2, 6, 1), 2, 7, 2),
        label(concat(lp, "_zt11h"))
    );
    let a10 = xa_simd_ev(xa_simd_ev(xa_simd_yext32x4(xa_simd_ev(xa_simd_zxor(a9, 12, 12, 12), 2, 1, 3, 0, 12, 56, 12, 4, 1), 11, 4, 1), 2, 1, 3, 0, 12, 56, 12, 11, 2), 2, 1, 3, 0, 12, 56, 5, 5, 3);
    let a11 = xa_simd_zghash_fin(xa_simd_zghash_q(xa_simd_zghash_q(xa_simd_zghash_q(a10, 5, 1, true, nr, 2), 6, 2, None, nr, 0), 7, 3, None, nr, 0));
    xa_asm(a11, add_ri(6, 176), add_ri(2, 176), sub_ri(1, 176), jmp(concat(jp, "_zt4")))
}

/// Exported stitched 11-block tail for `_zf2` seal flush (overlaps pending Q0..Q3 GHASH with the 176 B VAES rounds).
pub fn xa_aead_gcm_ztail11_stitched(acc: Val, nr: Val, p: Val, pre_g: Val) -> Val {
    xa_simd_ztail11_core(acc, nr, concat(p, "_sf"), p, pre_g)
}

/// Drain 176 B (11 blocks) when `rcx >= 176`, else branch to `_zt8`.
// local
fn xa_simd_ztail11(acc: Val, nr: Val, p: Val) -> Val {
    xa_simd_ztail11_core(xa_asm(acc, cmp_ri(1, 176), jcc("b", concat(p, "_zt8"))), nr, p, p, None)
}

/// Drain 64..255 B remainders inside AVX-512 GCM (`176 B` 11-block, `128 B` 8-block, `64 B` 4-block) before `zexit`.
pub fn xa_aead_gcm_ztail(acc: Val, nr: Val, p: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_ztail11(acc, nr, p),
        label(concat(p, "_zt8")),
        cmp_ri(1, 128),
        jcc("b", concat(p, "_zt4"))
    );
    let a1 = xa_simd_zaddd(xa_simd_z3(xa_simd_zaddd(xa_simd_z3(a0, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15), 2, 0, 0, 1, 13, 31, -1), 13, 13, 15);
    let a2 = xa_simd_zrnd_n(a1, 2, 0, nr);
    let a3 = xa_simd_zst(xa_simd_zxor(xa_simd_zld(a2, 6, 6, 0), 0, 0, 6), 2, 0, 0);
    let a4 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(a3, 7, 6, 64), 1, 1, 7), 2, 64, 1),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_zt8h"))
    );
    let a5 = xa_asm(xa_simd_vmovq64(xa_simd_vmovq64(a4, 2, 6, 0), 2, 7, 1), label(concat(p, "_zt8h")));
    let a6 = xa_asm(
        xa_simd_zghash_fin(xa_simd_zghash_q(xa_simd_zghash_q(a5, 6, 2, true, nr, 1), 7, 3, None, nr, 0)),
        add_ri(6, 128),
        add_ri(2, 128),
        sub_ri(1, 128),
        label(concat(p, "_zt4")),
        cmp_ri(1, 64),
        jcc("b", concat(p, "_zt_done"))
    );
    let a7 = xa_simd_zrnd_n(xa_simd_zaddd(xa_simd_z3(a6, 2, 0, 0, 0, 13, 31, -1), 13, 13, 15), 1, 0, nr);
    let a8 = xa_asm(
        xa_simd_zst(xa_simd_zxor(xa_simd_zld(a7, 4, 6, 0), 0, 0, 4), 2, 0, 0),
        cmp_ri(9, 0),
        jcc("ne", concat(p, "_zt4h"))
    );
    let a9 = xa_asm(xa_simd_vmovq64(a8, 2, 4, 0), label(concat(p, "_zt4h")));
    xa_asm(
        xa_simd_zghash_fin(xa_simd_zghash_q(a9, 4, 3, true, nr, 1)),
        add_ri(6, 64),
        add_ri(2, 64),
        sub_ri(1, 64),
        label(concat(p, "_zt_done"))
    )
}

/// Keccak rho rotation count of lane i = x + 5y.
// local
fn xa_simd_kk_rho(i: Val) -> Val {
    nth(
        i,
        vec![0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]
    )
}

/// Load lanes i..24 into xmm(i..24) from [base + 8*i] via EVEX vmovq.
// local
fn xa_simd_kk_load(acc: Val, base: Val, i: Val) -> Val {
    if (i > 24) {
        acc
    } else {
        xa_simd_kk_load(xa_simd_xldq(acc, i, base, (8 * i)), base, (i + 1))
    }
}

/// Store lanes i..24 from xmm(i..24) to [base + 8*i] via EVEX vmovq.
// local
fn xa_simd_kk_store(acc: Val, base: Val, i: Val) -> Val {
    if (i > 24) {
        acc
    } else {
        xa_simd_kk_store(xa_simd_xstq(acc, base, (8 * i), i), base, (i + 1))
    }
}

/// Zero xmm(i..31) via 128-bit EVEX vpxorq (zeroes full 512-bit zmm registers without 512-bit transitions).
// local
fn xa_simd_kk_wipe(acc: Val, i: Val) -> Val {
    if (i > 31) {
        acc
    } else {
        xa_simd_kk_wipe(xa_simd_xxorq(acc, i, i, i), (i + 1))
    }
}

/// Theta step 1: compute column parities C[x] in xmm(25+x) via 0-cycle vmovdqa64 + two vpternlogq(0x96).
// local
fn xa_simd_kk_theta_c(acc: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        let c = (25 + x);
        let a0 = xa_simd_xmov64(acc, c, x);
        let a1 = xa_simd_ytern(a0, 0, c, (x + 5), (x + 10), 150);
        let a2 = xa_simd_ytern(a1, 0, c, (x + 15), (x + 20), 150);
        xa_simd_kk_theta_c(a2, (x + 1))
    }
}

/// Theta step 2: compute D[0..4] in place into xmm29(D0), xmm25(D1), xmm26(D2), xmm27(D3), xmm28(D4) from C[0..4]
/// in xmm25..xmm29 using xmm30/xmm31 (5 independent vprolq+vpxorq pairs, 1 0c move).
// local
fn xa_simd_kk_theta_d(acc: Val) -> Val {
    let a0 = xa_simd_xxorq(xa_simd_xprolq(acc, 30, 26, 1), 30, 30, 29);
    let a1 = xa_simd_xxorq(xa_simd_xprolq(a0, 31, 28, 1), 26, 26, 31);
    let a2 = xa_simd_xxorq(xa_simd_xprolq(a1, 31, 25, 1), 28, 28, 31);
    let a3 = xa_simd_xxorq(xa_simd_xprolq(a2, 31, 27, 1), 25, 25, 31);
    let a4 = xa_simd_xxorq(xa_simd_xprolq(a3, 31, 29, 1), 27, 27, 31);
    xa_simd_xmov64(a4, 29, 30)
}

/// Register holding D[col] after xa-simd-kk-theta-d: D[0]=29, D[1]=25, D[2]=26, D[3]=27, D[4]=28.
// local
fn xa_simd_kk_dreg(lane: Val) -> Val {
    nth(al_mod(lane, 5), vec![29, 25, 26, 27, 28])
}

/// Fused Theta-XOR + Rho + Pi: walk the 24-cycle in reverse, interleaving vpxorq(FP0/3) and vprolq(FP1/2).
// local
fn xa_simd_kk_rhopi_lp(acc: Val, cyc: Val) -> Val {
    if tail(cyc).is_none() {
        xa_simd_xprolq(acc, head(cyc), 30, 1)
    } else {
        let dst = head(cyc);
        let src = head(tail(cyc));
        let a0 = xa_simd_xxorq(acc, 31, src, xa_simd_kk_dreg(src));
        xa_simd_kk_rhopi_lp(xa_simd_xprolq(a0, dst, 31, xa_simd_kk_rho(src)), tail(cyc))
    }
}

/// Apply D[0] to lane 0, save A[1]^D[1] in xmm30, then run fused Theta-XOR + Rho + Pi across lanes 1..24.
// local
fn xa_simd_kk_rhopi(acc: Val) -> Val {
    xa_simd_kk_rhopi_lp(xa_simd_xxorq(xa_simd_xxorq(acc, 0, 0, 29), 30, 1, 25), vec![1, 6, 9, 22, 14, 20, 2, 12, 13, 19, 23, 15, 4, 24, 21, 8, 16, 5, 3, 18, 17, 11, 7, 10])
}

/// Chi across rows y..4 using xmm30/31 scratch while overlapping next-round Theta C[0..4] (xmm25..29) on the fly:
/// row 0 + Iota seeds C[0..4], row 2 folds rows 1+2 via vpternlogq(0x96), row 4 folds rows 3+4.
// local
fn xa_simd_kk_chi_fold(acc: Val, x: Val, r1: Val, r2: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        xa_simd_kk_chi_fold(xa_simd_ytern(acc, 0, (25 + x), (r1 + x), (r2 + x), 150), (x + 1), r1, r2)
    }
}

// local
fn xa_simd_kk_chi_seed(acc: Val, x: Val) -> Val {
    if (x > 4) {
        acc
    } else {
        xa_simd_kk_chi_seed(xa_simd_xmov64(acc, (25 + x), x), (x + 1))
    }
}

// local
fn xa_simd_kk_chi(acc: Val, y: Val, rc_reg: Val) -> Val {
    if (y > 4) {
        acc
    } else {
        let r0 = (5 * y);
        let r1 = (r0 + 1);
        let r2 = (r0 + 2);
        let r3 = (r0 + 3);
        let r4 = (r0 + 4);
        let a0 = xa_simd_xmov64(xa_simd_xmov64(acc, 30, r0), 31, r1);
        let a1 = xa_simd_ytern(xa_simd_ytern(xa_simd_ytern(a0, 0, r0, r1, r2, 210), 0, r1, r2, r3, 210), 0, r2, r3, r4, 210);
        let a2 = xa_simd_ytern(xa_simd_ytern(a1, 0, r3, r4, 30, 210), 0, r4, 30, 31, 210);
        let a3 = (if (y == 0) { xa_simd_kk_chi_seed(xa_asm(xa_simd_xxorq(xa_simd_xldq(a2, 30, rc_reg, 0), 0, 0, 30), add_ri(rc_reg, 8)), 0) } else { (if (y == 2) { xa_simd_kk_chi_fold(a2, 0, 5, 10) } else { (if (y == 4) { xa_simd_kk_chi_fold(a2, 0, 15, 20) } else { a2 }) }) });
        xa_simd_kk_chi(a3, (y + 1), rc_reg)
    }
}

/// Emit one AVX-512VL Keccak-f[1600] round assuming C[0..4] are already in xmm25..29; leaves next C[0..4] in xmm25..29.
// local
fn xa_simd_kk_round(acc: Val, rc_reg: Val) -> Val {
    xa_simd_kk_chi(xa_simd_kk_rhopi(xa_simd_kk_theta_d(acc)), 0, rc_reg)
}

/// Emit `rt_keccak1x_avx512(rdi = stp, rsi = rcp) -> rax = 1`: 24-round in-register AVX-512VL Keccak-f[1600].
// local
fn xa_rt_keccak1x_avx512_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_kk_theta_c(xa_simd_kk_load(xa_asm(acc, label("rt_keccak1x_avx512")), 7, 0), 0),
        mov_ri(1, 24),
        label(".Lkk1z_rnd")
    );
    let a1 = xa_asm(xa_simd_kk_round(a0, 6), sub_ri(1, 1), jcc("ne", ".Lkk1z_rnd"));
    let a2 = xa_simd_kk_wipe(xa_simd_kk_store(a1, 7, 0), 0);
    xa_asm(a2, mov_ri(0, 1), ret())
}

/// XOR message lanes hi down to lo from [rsi + 8*k] into xmm(k) using scratch xmm30/xmm31 (strictly 8-byte loads).
// local
fn xa_simd_kk_xor_lanes(acc: Val, hi: Val, lo: Val) -> Val {
    if (hi < lo) {
        acc
    } else {
        let tmp = (if ((hi & 1) == 0) { 30 } else { 31 });
        xa_simd_kk_xor_lanes(xa_simd_xxorq(xa_simd_xldq(acc, tmp, 6, (8 * hi)), hi, hi, tmp), (hi - 1), lo)
    }
}

/// Emit `rt_keccak1x_absorb_avx512(rdi = stp, rsi = mp, rdx = nblocks, rcx = rate, r8 = rcp) -> rax = 1/0`:
/// absorbs all nblocks full blocks of rate bytes (72/104/136/144/168) keeping xmm0..xmm24 live across blocks.
// local
fn xa_rt_keccak1x_absorb_avx512_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_keccak1x_absorb_avx512"),
        cmp_ri(2, 0),
        jcc("e", ".Lkkab_z"),
        cmp_ri(1, 136),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 168),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 144),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 104),
        jcc("e", ".Lkkab_ok"),
        cmp_ri(1, 72),
        jcc("e", ".Lkkab_ok"),
        xor_rr(0, 0),
        ret(),
        label(".Lkkab_ok")
    );
    let a1 = xa_asm(
        xa_simd_kk_load(a0, 7, 0),
        label(".Lkkab_blk"),
        cmp_ri(1, 136),
        jcc("e", ".Lkkab_x17"),
        cmp_ri(1, 168),
        jcc("e", ".Lkkab_x21"),
        cmp_ri(1, 144),
        jcc("e", ".Lkkab_x18"),
        cmp_ri(1, 104),
        jcc("e", ".Lkkab_x13"),
        jmp(".Lkkab_x9"),
        label(".Lkkab_x21")
    );
    let a2 = xa_asm(xa_simd_kk_xor_lanes(a1, 20, 18), label(".Lkkab_x18"));
    let a3 = xa_asm(xa_simd_kk_xor_lanes(a2, 17, 17), label(".Lkkab_x17"));
    let a4 = xa_asm(xa_simd_kk_xor_lanes(a3, 16, 13), label(".Lkkab_x13"));
    let a5 = xa_asm(xa_simd_kk_xor_lanes(a4, 12, 9), label(".Lkkab_x9"));
    let a6 = xa_asm(
        xa_simd_kk_theta_c(xa_simd_kk_xor_lanes(a5, 8, 0), 0),
        add_rr(6, 1),
        mov_rr(9, 8),
        mov_ri(10, 12),
        label(".Lkkab_rnd")
    );
    let a7 = xa_asm(
        xa_simd_kk_round(xa_simd_kk_round(a6, 9), 9),
        sub_ri(10, 1),
        jcc("ne", ".Lkkab_rnd"),
        sub_ri(2, 1),
        jcc("ne", ".Lkkab_blk")
    );
    let a8 = xa_simd_kk_wipe(xa_simd_kk_store(a7, 7, 0), 0);
    xa_asm(a8, xor_rr(9, 9), xor_rr(10, 10), label(".Lkkab_z"), mov_ri(0, 1), ret())
}

/// EVEX.512 `vpermq zmm_dst, zmm_src, imm8` (per-256-bit-lane u64 permutation) and memory-folded `vpxorq`.
// local
fn xa_simd_zpermq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_ev(acc, 2, 1, 3, 1, 0, 0, dst, src, imm)
}

// local
fn xa_simd_zxormq(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_evm(acc, 2, 1, 1, 1, a, 239, dst, base, disp, 64, -1)
}

/// Half-step of interleaved 2-pair ZMM Argon2 GB: a += b + 2*lo32(a)*lo32(b); d = rotr(d ^ a, rot).
// local
fn xa_simd_a2z_half(acc: Val, a0: Val, b0: Val, d0: Val, a1: Val, b1: Val, d1: Val, rot: Val) -> Val {
    let a = xa_simd_p5_mulq(xa_simd_p5_mulq(acc, 2, 16, a0, b0), 2, 17, a1, b1);
    let a_2 = xa_simd_p5_addq(xa_simd_p5_addq(a, 2, a0, a0, b0), 2, a1, a1, b1);
    let a_3 = xa_simd_p5_addq(xa_simd_p5_addq(a_2, 2, 16, 16, 16), 2, 17, 17, 17);
    let a_4 = xa_simd_p5_addq(xa_simd_p5_addq(a_3, 2, a0, a0, 16), 2, a1, a1, 17);
    let a_5 = xa_simd_vpxorq(xa_simd_vpxorq(a_4, 2, d0, d0, a0), 2, d1, d1, a1);
    xa_simd_yprorq(xa_simd_yprorq(a_5, 2, d0, d0, rot), 2, d1, d1, rot)
}

/// One full interleaved 4-way ZMM GB over two 2-row/2-col pairs (a0..d0) and (a1..d1).
// local
fn xa_simd_a2z_gb2(acc: Val, a0: Val, b0: Val, c0: Val, d0: Val, a1: Val, b1: Val, c1: Val, d1: Val) -> Val {
    let a = xa_simd_a2z_half(acc, a0, b0, d0, a1, b1, d1, 32);
    let a_2 = xa_simd_a2z_half(a, c0, d0, b0, c1, d1, b1, 24);
    let a_3 = xa_simd_a2z_half(a_2, a0, b0, d0, a1, b1, d1, 16);
    xa_simd_a2z_half(a_3, c0, d0, b0, c1, d1, b1, 63)
}

/// One full interleaved RFC 9106 P permutation over two 2-row/2-col ZMM quads (4 full rows or 4 full columns).
// local
fn xa_simd_a2z_p2(acc: Val, a0: Val, b0: Val, c0: Val, d0: Val, a1: Val, b1: Val, c1: Val, d1: Val) -> Val {
    let a = xa_simd_a2z_gb2(acc, a0, b0, c0, d0, a1, b1, c1, d1);
    let a_2 = xa_simd_zpermq(xa_simd_zpermq(a, b0, b0, 57), b1, b1, 57);
    let a_3 = xa_simd_zpermq(xa_simd_zpermq(a_2, c0, c0, 78), c1, c1, 78);
    let a_4 = xa_simd_zpermq(xa_simd_zpermq(a_3, d0, d0, 147), d1, d1, 147);
    let a_5 = xa_simd_a2z_gb2(a_4, a0, b0, c0, d0, a1, b1, c1, d1);
    let a_6 = xa_simd_zpermq(xa_simd_zpermq(a_5, b0, b0, 147), b1, b1, 147);
    let a_7 = xa_simd_zpermq(xa_simd_zpermq(a_6, c0, c0, 78), c1, c1, 78);
    xa_simd_zpermq(xa_simd_zpermq(a_7, d0, d0, 57), d1, d1, 57)
}

/// Load R = prev ^ ref for row-pairs k..3 into [rsp + 256k] and pack into zmm(4k..4k+3).
// local
fn xa_simd_a2z_load(acc: Val, k: Val) -> Val {
    if (k == 4) {
        acc
    } else {
        let off = (k * 256);
        let z = (k * 4);
        let a = xa_simd_zst(xa_simd_zxormq(xa_simd_zld(acc, 16, 6, off), 16, 16, 2, off), 4, off, 16);
        let a_2 = xa_simd_zst(xa_simd_zxormq(xa_simd_zld(a, 17, 6, (off + 64)), 17, 17, 2, (off + 64)), 4, (off + 64), 17);
        let a_3 = xa_simd_zst(xa_simd_zxormq(xa_simd_zld(a_2, 18, 6, (off + 128)), 18, 18, 2, (off + 128)), 4, (off + 128), 18);
        let a_4 = xa_simd_zst(xa_simd_zxormq(xa_simd_zld(a_3, 19, 6, (off + 192)), 19, 19, 2, (off + 192)), 4, (off + 192), 19);
        let a_5 = xa_simd_zshuf64(xa_simd_zshuf64(a_4, z, 16, 18, 68), (z + 1), 16, 18, 238);
        let a_6 = xa_simd_zshuf64(xa_simd_zshuf64(a_5, (z + 2), 17, 19, 68), (z + 3), 17, 19, 238);
        xa_simd_a2z_load(a_6, (k + 1))
    }
}

/// In-register 128-bit lane transpose (0xD8 = 216, self-inverse) over zmm(i..15).
// local
fn xa_simd_a2z_xpose(acc: Val, i: Val) -> Val {
    if (i == 16) {
        acc
    } else {
        xa_simd_a2z_xpose(xa_simd_zshuf64(acc, i, i, i, 216), (i + 1))
    }
}

/// Unpack zmm(4k..4k+3), XOR with saved R in [rsp + 256k] (and [rdi + 256k] when xorp), and store to [rdi + 256k].
// local
fn xa_simd_a2z_store(acc: Val, k: Val, xorp: Val) -> Val {
    if (k == 4) {
        acc
    } else {
        let off = (k * 256);
        let z = (k * 4);
        let a = xa_simd_zxormq(xa_simd_zshuf64(acc, 16, z, (z + 1), 68), 16, 16, 4, off);
        let a_2 = xa_simd_zxormq(xa_simd_zshuf64(a, 17, (z + 2), (z + 3), 68), 17, 17, 4, (off + 64));
        let a_3 = xa_simd_zxormq(xa_simd_zshuf64(a_2, 18, z, (z + 1), 238), 18, 18, 4, (off + 128));
        let a_4 = xa_simd_zxormq(xa_simd_zshuf64(a_3, 19, (z + 2), (z + 3), 238), 19, 19, 4, (off + 192));
        let a_5 = if al_truthy(&(xorp)) {
            xa_simd_zxormq(xa_simd_zxormq(xa_simd_zxormq(xa_simd_zxormq(a_4, 16, 16, 7, off), 17, 17, 7, (off + 64)), 18, 18, 7, (off + 128)), 19, 19, 7, (off + 192))
        } else {
            a_4
        };
        let a_6 = xa_simd_zst(xa_simd_zst(xa_simd_zst(xa_simd_zst(a_5, 7, off, 16), 7, (off + 64), 17), 7, (off + 128), 18), 7, (off + 192), 19);
        xa_simd_a2z_store(a_6, (k + 1), xorp)
    }
}

/// Emit `rt_argon2_fill_block_avx512(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
/// Keeps the entire 1024-byte Argon2 state resident in zmm0..zmm15 across both passes with zero stack spills.
// local
fn xa_rt_argon2_avx512_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_argon2_fill_block_avx512"),
        cmp_ri(6, 0),
        jcc("e", ".La2z_zero"),
        cmp_ri(2, 0),
        jcc("e", ".La2z_zero"),
        sub_ri(4, 1032)
    );
    let a1 = xa_simd_a2z_load(a0, 0);
    let a2 = xa_simd_a2z_p2(xa_simd_a2z_p2(a1, 0, 1, 2, 3, 4, 5, 6, 7), 8, 9, 10, 11, 12, 13, 14, 15);
    let a3 = xa_simd_a2z_xpose(a2, 0);
    let a4 = xa_simd_a2z_p2(xa_simd_a2z_p2(a3, 0, 4, 8, 12, 1, 5, 9, 13), 2, 6, 10, 14, 3, 7, 11, 15);
    let a5 = xa_asm(xa_simd_a2z_xpose(a4, 0), cmp_ri(1, 0), jcc("ne", ".La2z_xor"));
    let a6 = xa_asm(xa_simd_a2z_store(a5, 0, None), jmp(".La2z_wipe"), label(".La2z_xor"));
    let a7 = xa_asm(xa_simd_a2z_store(a6, 0, true), label(".La2z_wipe"));
    let a8 = xa_simd_zero_hi_zmms(xa_simd_vzeroall(xa_simd_wipe64(xa_simd_xxorq(a7, 0, 0, 0), 0, 16)), 16, 19);
    xa_asm(a8, add_ri(4, 1032), mov_ri(0, 1), ret(), label(".La2z_zero"), xor_rr(0, 0), ret())
}

/// Compact 3-byte VEX.128/256 helpers for the non-AVX-512 AVX2 Argon2 fallback leaf (zero EVEX bytes).
// local
fn xa_simd_vxp(l: Val, pp: Val, mm: Val, w: Val, v: Val, reg: Val, rm: Val) -> Val {
    vec![
        196,
        ((if (reg < 8) { 128 } else { 0 }) + 64 + (if (rm < 8) { 32 } else { 0 }) + mm),
        ((w * 128) + ((15 - v) * 8) + (l * 4) + pp)
    ]
}

// local
fn xa_simd_vx(acc: Val, l: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    xa_simd_emit(acc, append(
        xa_simd_vxp(l, pp, mm, w, v, reg, rm),
        cons(opc, cons(xa_simd_modrm(reg, rm), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

// local
fn xa_simd_vxm(acc: Val, l: Val, pp: Val, mm: Val, w: Val, v: Val, opc: Val, reg: Val, base: Val, disp: Val, imm: Val) -> Val {
    xa_simd_emit(acc, append(
        xa_simd_vxp(l, pp, mm, w, v, reg, base),
        cons(opc, append(xa_simd_memop(reg, base, disp), (if (imm < 0) { None } else { vec![imm] })))
    ))
}

// local
fn xa_simd_vy_ld(acc: Val, y: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 2, 1, 0, 0, 111, y, base, disp, -1)
}

// local
fn xa_simd_vy_st(acc: Val, base: Val, disp: Val, y: Val) -> Val {
    xa_simd_vxm(acc, 1, 2, 1, 0, 0, 127, y, base, disp, -1)
}

// local
fn xa_simd_vy_xor(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, 239, dst, b, -1)
}

// local
fn xa_simd_vy_xorm(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 1, 0, a, 239, dst, base, disp, -1)
}

// local
fn xa_simd_vy_mulq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, 244, dst, b, -1)
}

// local
fn xa_simd_vy_addq(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, a, 212, dst, b, -1)
}

// local
fn xa_simd_vy_shufd(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, 0, 112, dst, src, imm)
}

// local
fn xa_simd_vy_shufb(acc: Val, dst: Val, a: Val, b: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 2, 0, a, 0, dst, b, -1)
}

// local
fn xa_simd_vy_srlq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 1, 0, dst, 115, 2, src, imm)
}

// local
fn xa_simd_vy_permq(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    xa_simd_vx(acc, 1, 1, 3, 1, 0, 0, dst, src, imm)
}

// local
fn xa_simd_vy_xld(acc: Val, x: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 0, 2, 1, 0, 0, 111, x, base, disp, -1)
}

// local
fn xa_simd_vy_xst(acc: Val, base: Val, disp: Val, x: Val) -> Val {
    xa_simd_vxm(acc, 0, 2, 1, 0, 0, 127, x, base, disp, -1)
}

// local
fn xa_simd_vy_ins128m(acc: Val, dst: Val, a: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 3, 0, a, 56, dst, base, disp, 1)
}

// local
fn xa_simd_vy_ext128m(acc: Val, base: Val, disp: Val, src: Val) -> Val {
    xa_simd_vxm(acc, 1, 1, 3, 0, 0, 57, src, base, disp, 1)
}

/// Interleaved 2-row/2-col AVX2 GB over (a0..d0) and (a1..d1), temps ymm8/ymm9, masks ymm14 (ROR24) & ymm15 (ROR16).
// local
fn xa_simd_a2y_add2(acc: Val, a0: Val, b0: Val, a1: Val, b1: Val) -> Val {
    let a = xa_simd_vy_mulq(xa_simd_vy_mulq(acc, 8, a0, b0), 9, a1, b1);
    let a_2 = xa_simd_vy_addq(xa_simd_vy_addq(a, a0, a0, b0), a1, a1, b1);
    let a_3 = xa_simd_vy_addq(xa_simd_vy_addq(a_2, 8, 8, 8), 9, 9, 9);
    xa_simd_vy_addq(xa_simd_vy_addq(a_3, a0, a0, 8), a1, a1, 9)
}

// local
fn xa_simd_a2y_gb2(acc: Val, a0: Val, b0: Val, c0: Val, d0: Val, a1: Val, b1: Val, c1: Val, d1: Val) -> Val {
    let a = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(acc, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1);
    let a_2 = xa_simd_vy_shufd(xa_simd_vy_shufd(a, d0, d0, 177), d1, d1, 177);
    let a_3 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(a_2, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1);
    let a_4 = xa_simd_vy_shufb(xa_simd_vy_shufb(a_3, b0, b0, 14), b1, b1, 14);
    let a_5 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(a_4, a0, b0, a1, b1), d0, d0, a0), d1, d1, a1);
    let a_6 = xa_simd_vy_shufb(xa_simd_vy_shufb(a_5, d0, d0, 15), d1, d1, 15);
    let a_7 = xa_simd_vy_xor(xa_simd_vy_xor(xa_simd_a2y_add2(a_6, c0, d0, c1, d1), b0, b0, c0), b1, b1, c1);
    let a_8 = xa_simd_vy_srlq(xa_simd_vy_srlq(a_7, 8, b0, 63), 9, b1, 63);
    let a_9 = xa_simd_vy_addq(xa_simd_vy_addq(a_8, b0, b0, b0), b1, b1, b1);
    xa_simd_vy_xor(xa_simd_vy_xor(a_9, b0, b0, 8), b1, b1, 9)
}

// local
fn xa_simd_a2y_p2(acc: Val) -> Val {
    let a = xa_simd_a2y_gb2(acc, 0, 1, 2, 3, 4, 5, 6, 7);
    let a_2 = xa_simd_vy_permq(xa_simd_vy_permq(a, 1, 1, 57), 5, 5, 57);
    let a_3 = xa_simd_vy_permq(xa_simd_vy_permq(a_2, 2, 2, 78), 6, 6, 78);
    let a_4 = xa_simd_vy_permq(xa_simd_vy_permq(a_3, 3, 3, 147), 7, 7, 147);
    let a_5 = xa_simd_a2y_gb2(a_4, 0, 1, 2, 3, 4, 5, 6, 7);
    let a_6 = xa_simd_vy_permq(xa_simd_vy_permq(a_5, 1, 1, 147), 5, 5, 147);
    let a_7 = xa_simd_vy_permq(xa_simd_vy_permq(a_6, 2, 2, 78), 6, 6, 78);
    xa_simd_vy_permq(xa_simd_vy_permq(a_7, 3, 3, 57), 7, 7, 57)
}

/// Constant-rsp unrolled helpers for rt_argon2_fill_block_avx2 (statically verified by alien-ir-verify --ct-leaf).
// local
fn xa_simd_a2y_load_lp(acc: Val, k: Val) -> Val {
    if (k == 8) {
        acc
    } else {
        let off = (k * 128);
        let a = xa_simd_vy_xorm(xa_simd_vy_ld(acc, 0, 6, off), 0, 0, 2, off);
        let a_2 = xa_simd_vy_xorm(xa_simd_vy_ld(a, 1, 6, (off + 32)), 1, 1, 2, (off + 32));
        let a_3 = xa_simd_vy_xorm(xa_simd_vy_ld(a_2, 2, 6, (off + 64)), 2, 2, 2, (off + 64));
        let a_4 = xa_simd_vy_xorm(xa_simd_vy_ld(a_3, 3, 6, (off + 96)), 3, 3, 2, (off + 96));
        let a_5 = xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(a_4, 4, off, 0), 4, (off + 32), 1), 4, (off + 64), 2), 4, (off + 96), 3);
        let a_6 = xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(a_5, 4, (off + 1024), 0), 4, (off + 1056), 1), 4, (off + 1088), 2), 4, (off + 1120), 3);
        xa_simd_a2y_load_lp(a_6, (k + 1))
    }
}

// local
fn xa_simd_a2y_rows_lp(acc: Val, k: Val) -> Val {
    if (k == 4) {
        acc
    } else {
        let b = (1024 + (k * 256));
        let a = xa_simd_a2y_p2(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_vy_ld(acc, 0, 4, b), 1, 4, (b + 32)), 2, 4, (b + 64)), 3, 4, (b + 96)), 4, 4, (b + 128)), 5, 4, (b + 160)), 6, 4, (b + 192)), 7, 4, (b + 224)));
        let a_2 = xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(a, 4, b, 0), 4, (b + 32), 1), 4, (b + 64), 2), 4, (b + 96), 3), 4, (b + 128), 4), 4, (b + 160), 5), 4, (b + 192), 6), 4, (b + 224), 7);
        xa_simd_a2y_rows_lp(a_2, (k + 1))
    }
}

// local
fn xa_simd_a2y_cols_lp(acc: Val, k: Val) -> Val {
    if (k == 4) {
        acc
    } else {
        let b = (1024 + (k * 32));
        let a = xa_simd_a2y_p2(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(xa_simd_vy_ins128m(xa_simd_vy_xld(acc, 0, 4, b), 0, 0, 4, (b + 128)), 1, 4, (b + 256)), 1, 1, 4, (b + 384)), 2, 4, (b + 512)), 2, 2, 4, (b + 640)), 3, 4, (b + 768)), 3, 3, 4, (b + 896)), 4, 4, (b + 16)), 4, 4, 4, (b + 144)), 5, 4, (b + 272)), 5, 5, 4, (b + 400)), 6, 4, (b + 528)), 6, 6, 4, (b + 656)), 7, 4, (b + 784)), 7, 7, 4, (b + 912)));
        let a_2 = xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(xa_simd_vy_ext128m(xa_simd_vy_xst(a, 4, b, 0), 4, (b + 128), 0), 4, (b + 256), 1), 4, (b + 384), 1), 4, (b + 512), 2), 4, (b + 640), 2), 4, (b + 768), 3), 4, (b + 896), 3), 4, (b + 16), 4), 4, (b + 144), 4), 4, (b + 272), 5), 4, (b + 400), 5), 4, (b + 528), 6), 4, (b + 656), 6), 4, (b + 784), 7), 4, (b + 912), 7);
        xa_simd_a2y_cols_lp(a_2, (k + 1))
    }
}

// local
fn xa_simd_a2y_store_lp(acc: Val, k: Val, xorp: Val) -> Val {
    if (k == 8) {
        acc
    } else {
        let off = (k * 128);
        let a = xa_simd_vy_xorm(xa_simd_vy_ld(acc, 0, 4, off), 0, 0, 4, (off + 1024));
        let a_2 = xa_simd_vy_xorm(xa_simd_vy_ld(a, 1, 4, (off + 32)), 1, 1, 4, (off + 1056));
        let a_3 = xa_simd_vy_xorm(xa_simd_vy_ld(a_2, 2, 4, (off + 64)), 2, 2, 4, (off + 1088));
        let a_4 = xa_simd_vy_xorm(xa_simd_vy_ld(a_3, 3, 4, (off + 96)), 3, 3, 4, (off + 1120));
        let a_5 = if al_truthy(&(xorp)) {
            xa_simd_vy_xorm(xa_simd_vy_xorm(xa_simd_vy_xorm(xa_simd_vy_xorm(a_4, 0, 0, 7, off), 1, 1, 7, (off + 32)), 2, 2, 7, (off + 64)), 3, 3, 7, (off + 96))
        } else {
            a_4
        };
        let a_6 = xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(a_5, 7, off, 0), 7, (off + 32), 1), 7, (off + 64), 2), 7, (off + 96), 3);
        xa_simd_a2y_store_lp(a_6, (k + 1), xorp)
    }
}

// local
fn xa_simd_vy_wipe(acc: Val, off: Val, n: Val) -> Val {
    if (n == 0) {
        acc
    } else {
        xa_simd_vy_wipe(xa_simd_vy_st(acc, 4, off, 0), (off + 32), (n - 1))
    }
}

/// Emit `rt_argon2_fill_block_avx2(rdi = dstp, rsi = prevp, rdx = refp, rcx = xorp) -> rax = 1/0`.
/// Frame 2120 B: [0..1023] R, [1024..2047] Z, [2048..2079] ROR24 mask, [2080..2111] ROR16 mask (wiped on exit).
// local
fn xa_rt_argon2_avx2_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_argon2_fill_block_avx2"),
        cmp_ri(6, 0),
        jcc("e", ".La2y_zero"),
        cmp_ri(2, 0),
        jcc("e", ".La2y_zero"),
        sub_ri(4, 2120)
    );
    let a1 = xa_simd_vy_ld(xa_simd_vy_ld(xa_simd_store_u32s(xa_simd_store_u32s(a0, 0, 2048, vec![100992003, 33619975, 235736075, 168364047, 100992003, 33619975, 235736075, 168364047]), 0, 2080, vec![84148994, 16779014, 218893066, 151523086, 84148994, 16779014, 218893066, 151523086]), 14, 4, 2048), 15, 4, 2080);
    let a2 = xa_simd_a2y_cols_lp(xa_simd_a2y_rows_lp(xa_simd_a2y_load_lp(a1, 0), 0), 0);
    let a3 = xa_asm(a2, cmp_ri(1, 0), jcc("ne", ".La2y_stx"));
    let a4 = xa_asm(xa_simd_a2y_store_lp(a3, 0, None), jmp(".La2y_wipe"), label(".La2y_stx"));
    let a5 = xa_asm(xa_simd_a2y_store_lp(a4, 0, true), label(".La2y_wipe"), vpxor_yyy(0, 0, 0));
    xa_asm(
        xa_simd_vzeroall(xa_simd_vy_wipe(a5, 0, 66)),
        add_ri(4, 2120),
        mov_ri(0, 1),
        ret(),
        label(".La2y_zero"),
        xor_rr(0, 0),
        ret()
    )
}

/// Emit one two-slot entry's compare, masked loads and optional merge into the accumulators.
// local
fn xa_ecc_lkp_e2(acc: Val, idx: Val, m: Val, tmp: Val, a0: Val, a1: Val, off: Val, init: Val) -> Val {
    let l0 = xa_aead_vxm(
        xa_aead_vx(acc, 1, 1, 1, idx, 118, m, 7, -1),
        1,
        1,
        1,
        m,
        219,
        (if al_truthy(&(init)) { a0 } else { tmp }),
        6,
        off,
        -1
    );
    let l1 = xa_aead_vxm(
        (if al_truthy(&(init)) { l0 } else { xa_aead_vpor(l0, a0, a0, tmp) }),
        1,
        1,
        1,
        m,
        219,
        (if al_truthy(&(init)) { a1 } else { tmp }),
        6,
        (off + 32),
        -1
    );
    if al_truthy(&(init)) {
        l1
    } else {
        xa_aead_vpor(l1, a1, a1, tmp)
    }
}

/// Unroll the full eight-entry scan with independent even and odd accumulators, then merge and store.
// local
fn xa_ecc_lkp_c2e8(acc: Val, j: Val) -> Val {
    if (j == 4) {
        xa_aead_yst(xa_aead_yst(xa_aead_vpor(xa_aead_vpor(acc, 0, 0, 10), 1, 1, 11), 7, 0, 0), 7, 32, 1)
    } else {
        let a0 = if (j == 0) {
            acc
        } else {
            xa_aead_vx(xa_aead_vx(acc, 1, 1, 1, 8, 254, 8, 6, -1), 1, 1, 1, 9, 254, 9, 6, -1)
        };
        xa_ecc_lkp_c2e8(xa_ecc_lkp_e2(xa_ecc_lkp_e2(a0, 8, 3, 5, 0, 1, (j * 128), (j == 0)), 9, 4, 2, 10, 11, ((j * 128) + 64), (j == 0)), (j + 1))
    }
}

/// Expand AES-128 round keys 1..10 from xmm0 into `[rsp + 16..175]`.
// local
fn xa_simd_aes128_exp_lp(acc: Val, rcons: Val, off: Val) -> Val {
    if rcons.is_none() {
        acc
    } else {
        xa_simd_aes128_exp_lp(xa_simd_rk_step(acc, 0, 0, head(rcons), 255, off), tail(rcons), (off + 16))
    }
}

/// Expand 16-byte AES-128 key at `[base + disp]` into `[rsp + 0..175]`.
// local
fn xa_simd_aes128_expand(acc: Val, base: Val, disp: Val) -> Val {
    xa_simd_aes128_exp_lp(xa_asm(acc, movdqu_xm(0, base, disp), movdqu_mx(4, 0, 0)), vec![1, 2, 4, 8, 16, 32, 64, 128, 27, 54], 16)
}

/// Apply `nr` AES encryption rounds to `blk` with round keys at `[rsp + 0..16*nr]`.
// local
fn xa_simd_enc1_nr_lp(acc: Val, blk: Val, off: Val, last: Val) -> Val {
    if (off == last) {
        xa_simd_aesenclast(xa_asm(acc, movdqu_xm(15, 4, last)), blk, 15)
    } else {
        xa_simd_enc1_nr_lp(xa_simd_aesenc(xa_asm(acc, movdqu_xm(15, 4, off)), blk, 15), blk, (off + 16), last)
    }
}

/// Encrypt 1 block in `blk` with `nr` rounds (10 or 14) using round keys at `[rsp + 0..]`.
// local
fn xa_simd_enc1_nr(acc: Val, blk: Val, nr: Val) -> Val {
    xa_simd_enc1_nr_lp(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(blk, 15)), blk, 16, (nr * 16))
}

/// Apply `nr` AES decryption rounds to `blk` using forward round keys at `[rsp + 0..16*nr]` via on-the-fly `aesimc`.
// local
fn xa_simd_dec1_nr_lp(acc: Val, blk: Val, off: Val) -> Val {
    if (off == 0) {
        xa_simd_aesdeclast(xa_asm(acc, movdqu_xm(15, 4, 0)), blk, 15)
    } else {
        xa_simd_dec1_nr_lp(xa_simd_aesdec(xa_simd_aesimc(xa_asm(acc, movdqu_xm(15, 4, off)), 15, 15), blk, 15), blk, (off - 16))
    }
}

/// Decrypt 1 block in `blk` with `nr` rounds (10 or 14) using forward round keys at `[rsp + 0..]`.
// local
fn xa_simd_dec1_nr(acc: Val, blk: Val, nr: Val) -> Val {
    let top = (nr * 16);
    xa_simd_dec1_nr_lp(xa_asm(acc, movdqu_xm(15, 4, top), pxor_xx(blk, 15)), blk, (top - 16))
}

/// Apply `nr` AES encryption rounds to 4 blocks in `xmm0..xmm3` with round keys at `[rsp + 0..16*nr]`.
// local
fn xa_simd_enc4_nr_lp(acc: Val, off: Val, last: Val) -> Val {
    if (off == last) {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, last));
        let a1 = xa_simd_aesenclast(xa_simd_aesenclast(a0, 0, 15), 1, 15);
        xa_simd_aesenclast(xa_simd_aesenclast(a1, 2, 15), 3, 15)
    } else {
        let a0 = xa_asm(acc, movdqu_xm(15, 4, off));
        let a1 = xa_simd_aesenc(xa_simd_aesenc(a0, 0, 15), 1, 15);
        xa_simd_enc4_nr_lp(xa_simd_aesenc(xa_simd_aesenc(a1, 2, 15), 3, 15), (off + 16), last)
    }
}

/// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
fn xa_simd_enc4_nr(acc: Val, nr: Val) -> Val {
    xa_simd_enc4_nr_lp(xa_asm(acc, movdqu_xm(15, 4, 0), pxor_xx(0, 15), pxor_xx(1, 15), pxor_xx(2, 15), pxor_xx(3, 15)), 16, (nr * 16))
}

/// Emit `rt_aead_aes_ecb_hw(rdi = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
// local
fn xa_rt_aead_aes_ecb_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_aead_aes_ecb_hw"),
        sub_ri(4, 248),
        mov_rr(8, 7),
        mov_rm(6, 8, 0),
        mov_rm(0, 8, 24),
        mov_rm(1, 8, 32),
        cmp_ri(0, 14),
        jcc("e", ".Laecb_256")
    );
    let a1 = xa_asm(
        xa_simd_aes128_expand(a0, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        cmp_ri(1, 0),
        jcc("ne", ".Laecb_128d")
    );
    let a2 = xa_asm(xa_simd_enc1_nr(a1, 3, 10), jmp(".Laecb_st"), label(".Laecb_128d"));
    let a3 = xa_asm(xa_simd_dec1_nr(a2, 3, 10), jmp(".Laecb_st"), label(".Laecb_256"));
    let a4 = xa_asm(
        xa_simd_aes256_expand(a3, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        cmp_ri(1, 0),
        jcc("ne", ".Laecb_256d")
    );
    let a5 = xa_asm(xa_simd_enc1_nr(a4, 3, 14), jmp(".Laecb_st"), label(".Laecb_256d"));
    let a6 = xa_asm(
        xa_simd_dec1_nr(a5, 3, 14),
        label(".Laecb_st"),
        mov_rm(2, 8, 16),
        movdqu_mx(2, 0, 3),
        pxor_xx(1, 1)
    );
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(a6, 0, 15), 0), add_ri(4, 248), xor_rr(0, 0), ret())
}

/// Emit `rt_aead_aes128_cbcmac_hw(rdi = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
// local
fn xa_rt_aead_aes128_cbcmac_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_aead_aes128_cbcmac_hw"), sub_ri(4, 184), mov_rr(8, 7), mov_rm(6, 8, 0));
    let a1 = xa_asm(
        xa_simd_aes128_expand(a0, 6, 0),
        mov_rm(2, 8, 8),
        movdqu_xm(3, 2, 0),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        label(".Lacm_lp"),
        cmp_ri(1, 0),
        jcc("e", ".Lacm_dn"),
        movdqu_xm(4, 6, 0),
        pxor_xx(3, 4)
    );
    let a2 = xa_asm(
        xa_simd_enc1_nr(a1, 3, 10),
        add_ri(6, 16),
        sub_ri(1, 1),
        jmp(".Lacm_lp"),
        label(".Lacm_dn"),
        mov_rm(2, 8, 32),
        movdqu_mx(2, 0, 3),
        pxor_xx(1, 1)
    );
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(a2, 0, 11), 0), add_ri(4, 184), xor_rr(0, 0), ret())
}

/// Emit `rt_aead_aes128_ctr_hw(rdi = ctx {key, iv, in, in_len, out}) -> 0` (4-block pipelined CTR32BE, full wipe).
// local
fn xa_rt_aead_aes128_ctr_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_aead_aes128_ctr_hw"), sub_ri(4, 248), mov_rr(8, 7), mov_rm(6, 8, 0));
    let a1 = xa_simd_store_u32s(xa_simd_store_u32s(xa_simd_aes128_expand(a0, 6, 0), 0, 192, vec![202182159, 134810123, 67438087, 66051]), 0, 208, vec![1, 0, 0, 0]);
    let a2 = xa_asm(
        a1,
        movdqu_xm(6, 4, 192),
        movdqu_xm(7, 4, 208),
        mov_rm(2, 8, 8),
        movdqu_xm(11, 2, 0),
        pshufb_xx(11, 6),
        mov_rm(6, 8, 16),
        mov_rm(1, 8, 24),
        mov_rm(2, 8, 32),
        label(".Lactr_b4"),
        cmp_ri(1, 64),
        jcc("b", ".Lactr_b1"),
        movdqa_xx(0, 11),
        movdqa_xx(1, 11)
    );
    let a3 = xa_simd_paddd(a2, 1, 7);
    let a4 = xa_simd_paddd(xa_asm(a3, movdqa_xx(2, 1)), 2, 7);
    let a5 = xa_simd_paddd(xa_asm(a4, movdqa_xx(3, 2)), 3, 7);
    let a6 = xa_simd_paddd(xa_asm(a5, movdqa_xx(11, 3)), 11, 7);
    let a7 = xa_asm(
        xa_simd_enc4_nr(xa_asm(a6, pshufb_xx(0, 6), pshufb_xx(1, 6), pshufb_xx(2, 6), pshufb_xx(3, 6)), 10),
        movdqu_xm(4, 6, 0),
        movdqu_xm(5, 6, 16),
        movdqu_xm(12, 6, 32),
        movdqu_xm(13, 6, 48),
        pxor_xx(0, 4),
        pxor_xx(1, 5),
        pxor_xx(2, 12),
        pxor_xx(3, 13),
        movdqu_mx(2, 0, 0),
        movdqu_mx(2, 16, 1),
        movdqu_mx(2, 32, 2),
        movdqu_mx(2, 48, 3),
        add_ri(6, 64),
        add_ri(2, 64),
        sub_ri(1, 64),
        jmp(".Lactr_b4"),
        label(".Lactr_b1"),
        cmp_ri(1, 16),
        jcc("b", ".Lactr_rem"),
        movdqa_xx(0, 11)
    );
    let a8 = xa_asm(
        xa_simd_enc1_nr(xa_asm(xa_simd_paddd(a7, 11, 7), pshufb_xx(0, 6)), 0, 10),
        movdqu_xm(4, 6, 0),
        pxor_xx(0, 4),
        movdqu_mx(2, 0, 0),
        add_ri(6, 16),
        add_ri(2, 16),
        sub_ri(1, 16),
        jmp(".Lactr_b1"),
        label(".Lactr_rem"),
        cmp_ri(1, 0),
        jcc("e", ".Lactr_dn"),
        movdqa_xx(0, 11),
        pshufb_xx(0, 6)
    );
    let a9 = xa_asm(
        xa_simd_enc1_nr(a8, 0, 10),
        movdqu_mx(4, 176, 0),
        xor_rr(10, 10),
        label(".Lactr_rlp"),
        movzx_rm8(0, 6, 0),
        mov_rr(11, 4),
        add_ri(11, 176),
        add_rr(11, 10),
        movzx_rm8(9, 11, 0),
        xor_rr(9, 0),
        mov_mr8(2, 0, 9),
        add_ri(6, 1),
        add_ri(2, 1),
        add_ri(10, 1),
        cmp_rr(10, 1),
        jcc("b", ".Lactr_rlp"),
        label(".Lactr_dn"),
        xor_rr(9, 9),
        pxor_xx(1, 1)
    );
    xa_asm(xa_simd_zero_xmms(xa_simd_wipe16(a9, 0, 15), 0), add_ri(4, 248), xor_rr(0, 0), ret())
}

/// True when any AES block-mode builtin in `xa_air_rt_w1_data_sha1.aln` is present in `rt-names`.
pub fn xa_rt_aead_simd_needed_p(rt_names: Val) -> Val {
    (
        (!((xa_sb_has_p("rt_b_bytes_aes256_ecb_block", rt_names)).is_none())) ||
        (
            (!((xa_sb_has_p("rt_b_bytes_aes128_ecb_decrypt_block", rt_names)).is_none())) ||
            (
                (!((xa_sb_has_p("rt_b_bytes_aes256_ecb_decrypt_block", rt_names)).is_none())) ||
                (
                    (!((xa_sb_has_p("rt_b_bytes_aes128_cbc_mac", rt_names)).is_none())) ||
                    (!((xa_sb_has_p("rt_b_bytes_aes128_ctr32be", rt_names)).is_none()))
                )
            )
        )
    )
}

/// Collect the SIMD entrypoints so the linker can retain each leaf only when reachable.
pub fn xa_rt_aead_simd_x64_ir() -> Val {
    reverse(
        {
            let __th_1 = None;
            let __th_2 = xa_rt_aead_chacha20_avx512_onto(__th_1);
            let __th_3 = xa_rt_sha512_avx512_onto(__th_2);
            let __th_4 = xa_rt_aead_siv_onto(__th_3);
            let __th_5 = xa_rt_keccak1x_avx512_onto(__th_4);
            let __th_6 = xa_rt_keccak1x_absorb_avx512_onto(__th_5);
            let __th_7 = xa_rt_argon2_avx512_onto(__th_6);
            let __th_8 = xa_rt_argon2_avx2_onto(__th_7);
            let __th_9 = xa_rt_aead_aes_ecb_onto(__th_8);
            let __th_10 = xa_rt_aead_aes128_cbcmac_onto(__th_9);
            xa_rt_aead_aes128_ctr_onto(__th_10)
        }
    )
}

/// Emit `adcx` (`pfx` = 102) or `adox` (`pfx` = 243) `r64 dst, r64 src`.
// local
fn xa_p384_adx(acc: Val, pfx: Val, dst: Val, src: Val) -> Val {
    xa_simd_emit(acc, vec![
        pfx,
        (72 + (if (dst >= 8) { 4 } else { 0 }) + (if (src >= 8) { 1 } else { 0 })),
        15,
        56,
        246,
        xa_simd_modrm(dst, src)
    ])
}

/// Emit REX.W group-1 `op r64, imm8` (`ext`: 0 add, 2 adc, 3 sbb, 5 sub; sign-extended imm8).
// local
fn xa_p384_grp1_i8(acc: Val, ext: Val, r: Val, imm: Val) -> Val {
    xa_simd_emit(acc, vec![(72 + (if (r >= 8) { 1 } else { 0 })), 131, (192 + (ext * 8) + al_mod(r, 8)), (imm & 255)])
}

/// Emit BMI2 `mulx hi, lo, src` (`hi:lo = rdx * src`, flags untouched).
// local
fn xa_p384_mulx(acc: Val, hi: Val, lo: Val, src: Val) -> Val {
    xa_simd_vx(acc, 0, 3, 2, 1, lo, 246, hi, src, -1)
}

/// Emit BMI2 `mulx hi, lo, [base + disp]` (`hi:lo = rdx * m64`, flags untouched).
// local
fn xa_p384_mulx_m(acc: Val, hi: Val, lo: Val, base: Val, disp: Val) -> Val {
    xa_simd_vxm(acc, 0, 3, 2, 1, lo, 246, hi, base, disp, -1)
}

/// Emit `sub r64, [base + disp]` or `sbb r64, [base + disp]`.
// local
fn xa_p384_subq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![43], r, base, disp, None)
}

// local
fn xa_p384_sbbq_m(acc: Val, r: Val, base: Val, disp: Val) -> Val {
    xa_simd_gm(acc, vec![27], r, base, disp, None)
}

/// Store six 64-bit registers `r0..r5` into `[base + 0..40]`.
// local
fn xa_p384_store6(acc: Val, base: Val, r0: Val, r1: Val, r2: Val, r3: Val, r4: Val, r5: Val) -> Val {
    xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(acc, base, 0, r0), base, 8, r1), base, 16, r2), base, 24, r3), base, 32, r4), base, 40, r5)
}

/// Zero all caller-saved GPRs and flags, restore `r15..r12, rbp, rbx`, and return `rax = 1`.
// local
fn xa_p384_leaf_exit(acc: Val) -> Val {
    xa_asm(
        acc,
        xor_rr(1, 1),
        xor_rr(2, 2),
        xor_rr(6, 6),
        xor_rr(7, 7),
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

/// Emit one multiply-free sparse P-384 Montgomery reduction step on `(t7:t6:t5:t4:t3:t2:t1:t0)`.
/// Eliminates `t0` using `-p384^-1 = 2^32 + 1 mod 2^64` and `p384 = 2^384 - 2^128 - 2^96 + 2^32 - 1`.
/// When `next-off >= 0`, folds `[rsp + next-off]` into `t7` with carry into freshly zeroed `t0`.
// local
fn xa_p384_red_step(acc: Val, t0: Val, t1: Val, t2: Val, t3: Val, t4: Val, t5: Val, t6: Val, t7: Val, next_off: Val) -> Val {
    let a0 = xa_asm(acc, mov_rr(0, t0), shl_ri(0, 32), mov_rr(3, t0), xor_rr(5, 5), add_rr(3, 0));
    let a1 = xa_asm(xa_p384_grp1_i8(a0, 2, 5, 0), mov_rr(1, 3), shr_ri(1, 32), add_rr(5, 1), add_rr(t1, 5));
    let a2 = xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(a1, 2, t2, 0), 2, t3, 0), 2, t4, 0), 2, t5, 0);
    let a3 = xa_asm(xa_p384_grp1_i8(xa_asm(a2, adc_rr(t6, 3)), 2, t7, 0), xor_rr(5, 5), add_rr(1, 3));
    let a4 = xa_asm(xa_p384_grp1_i8(a3, 2, 5, 0), sub_rr(t1, 0), sbb_rr(t2, 1), sbb_rr(t3, 5));
    let a5 = xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(xa_p384_grp1_i8(a4, 3, t4, 0), 3, t5, 0), 3, t6, 0), 3, t7, 0);
    if (next_off < 0) {
        a5
    } else {
        xa_p384_grp1_i8(xa_simd_addq_m(xa_asm(a5, xor_rr(t0, t0)), t7, 4, next_off), 2, t0, 0)
    }
}

/// Branch-free canonical conditional subtraction of `P384` from `(rtop : r5 : r4 : r3 : r2 : r1 : r0) < 2*P384`.
/// Clobbers `rax, rcx, rdx, rbx, rbp, rsi` and `rtop`; preserves `rdi` and `rsp`.
// local
fn xa_p384_csub(acc: Val, r0: Val, r1: Val, r2: Val, r3: Val, r4: Val, r5: Val, rtop: Val) -> Val {
    let a0 = xa_asm(
        acc,
        mov_ri(0, 4294967295),
        mov_ri(1, -4294967296),
        mov_rr(3, r0),
        sub_rr(3, 0),
        mov_rr(5, r1),
        sbb_rr(5, 1),
        mov_rr(2, r2)
    );
    let a1 = xa_p384_grp1_i8(xa_asm(xa_p384_grp1_i8(a0, 3, 2, -2), mov_rr(6, r3)), 3, 6, -1);
    let a2 = xa_p384_grp1_i8(xa_asm(a1, mov_rr(0, r4)), 3, 0, -1);
    let a3 = xa_p384_grp1_i8(xa_asm(a2, mov_rr(1, r5)), 3, 1, -1);
    let a4 = xa_p384_grp1_i8(a3, 3, rtop, 0);
    xa_asm(
        a4,
        cmovcc("ae", r0, 3),
        cmovcc("ae", r1, 5),
        cmovcc("ae", r2, 2),
        cmovcc("ae", r3, 6),
        cmovcc("ae", r4, 0),
        cmovcc("ae", r5, 1)
    )
}

/// Emit one CIOS multiply-accumulate row `t0..t7 += [rsi+0..40] * [[rsp+0]+off]` (`t7` zeroed on entry).
// local
fn xa_p384_mul_row(acc: Val, off: Val, t0: Val, t1: Val, t2: Val, t3: Val, t4: Val, t5: Val, t6: Val, t7: Val) -> Val {
    let a0 = xa_asm(xa_simd_ldq(xa_simd_ldq(acc, 2, 4, 0), 2, 2, off), xor_rr(t7, t7));
    let a1 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a0, 1, 0, 6, 0), 102, t0, 0), 243, t1, 1);
    let a2 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a1, 1, 0, 6, 8), 102, t1, 0), 243, t2, 1);
    let a3 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a2, 1, 0, 6, 16), 102, t2, 0), 243, t3, 1);
    let a4 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a3, 1, 0, 6, 24), 102, t3, 0), 243, t4, 1);
    let a5 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a4, 1, 0, 6, 32), 102, t4, 0), 243, t5, 1);
    let a6 = xa_asm(
        xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a5, 1, 0, 6, 40), 102, t5, 0), 243, t6, 1),
        mov_ri(0, 0)
    );
    xa_p384_adx(xa_p384_adx(xa_p384_adx(a6, 102, t6, 0), 243, t7, 0), 102, t7, 0)
}

/// Emit `rt_p384_mont_mul_hw(rdi = d, rsi = a, rdx = b) -> 1`: register-only CIOS 6x64 P-384 Montgomery product.
/// Zero stack secrets (only public pointers `d` and `b` are saved); full caller-saved GPR and flag scrub on exit.
// local
fn xa_rt_p384_mul_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_p384_mont_mul_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        push(7),
        push(2)
    );
    let a1 = xa_p384_mulx_m(xa_simd_ldq(a0, 2, 2, 0), 9, 8, 6, 0);
    let a2 = xa_asm(xa_p384_mulx_m(a1, 10, 0, 6, 8), add_rr(9, 0));
    let a3 = xa_asm(xa_p384_mulx_m(a2, 11, 0, 6, 16), adc_rr(10, 0));
    let a4 = xa_asm(xa_p384_mulx_m(a3, 12, 0, 6, 24), adc_rr(11, 0));
    let a5 = xa_asm(xa_p384_mulx_m(a4, 13, 0, 6, 32), adc_rr(12, 0));
    let a6 = xa_asm(
        xa_p384_grp1_i8(xa_asm(xa_p384_mulx_m(a5, 14, 0, 6, 40), adc_rr(13, 0)), 2, 14, 0),
        xor_rr(15, 15)
    );
    let a7 = xa_p384_red_step(xa_p384_mul_row(xa_p384_red_step(a6, 8, 9, 10, 11, 12, 13, 14, 15, -1), 8, 9, 10, 11, 12, 13, 14, 15, 8), 9, 10, 11, 12, 13, 14, 15, 8, -1);
    let a8 = xa_p384_red_step(xa_p384_mul_row(a7, 16, 10, 11, 12, 13, 14, 15, 8, 9), 10, 11, 12, 13, 14, 15, 8, 9, -1);
    let a9 = xa_p384_red_step(xa_p384_mul_row(a8, 24, 11, 12, 13, 14, 15, 8, 9, 10), 11, 12, 13, 14, 15, 8, 9, 10, -1);
    let a10 = xa_p384_red_step(xa_p384_mul_row(a9, 32, 12, 13, 14, 15, 8, 9, 10, 11), 12, 13, 14, 15, 8, 9, 10, 11, -1);
    let a11 = xa_p384_red_step(xa_p384_mul_row(a10, 40, 13, 14, 15, 8, 9, 10, 11, 12), 13, 14, 15, 8, 9, 10, 11, 12, -1);
    let a12 = xa_asm(xa_p384_csub(a11, 14, 15, 8, 9, 10, 11, 12), pop(2), pop(7));
    xa_p384_leaf_exit(xa_p384_store6(a12, 7, 14, 15, 8, 9, 10, 11))
}

/// Emit the 15 triangular cross products of `[rsi]^2` into `[rsp+8..80]` (words `t[1..10]`).
// local
fn xa_p384_sq_cross(acc: Val) -> Val {
    let a0 = xa_simd_stq(xa_p384_mulx_m(xa_simd_ldq(acc, 2, 6, 0), 9, 8, 6, 8), 4, 8, 8);
    let a1 = xa_asm(xa_p384_mulx_m(a0, 10, 0, 6, 16), add_rr(9, 0));
    let a2 = xa_asm(xa_p384_mulx_m(a1, 11, 0, 6, 24), adc_rr(10, 0));
    let a3 = xa_asm(xa_p384_mulx_m(a2, 12, 0, 6, 32), adc_rr(11, 0));
    let a4 = xa_p384_grp1_i8(xa_asm(xa_p384_mulx_m(a3, 13, 0, 6, 40), adc_rr(12, 0)), 2, 13, 0);
    let a5 = xa_asm(xa_simd_ldq(a4, 2, 6, 8), xor_rr(14, 14));
    let a6 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a5, 1, 0, 6, 16), 102, 10, 0), 243, 11, 1);
    let a7 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a6, 1, 0, 6, 24), 102, 11, 0), 243, 12, 1);
    let a8 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a7, 1, 0, 6, 32), 102, 12, 0), 243, 13, 1);
    let a9 = xa_p384_adx(xa_asm(
        xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a8, 1, 0, 6, 40), 102, 13, 0), 243, 14, 1),
        mov_ri(0, 0)
    ), 102, 14, 0);
    let a10 = xa_asm(xa_simd_ldq(xa_simd_stq(xa_simd_stq(a9, 4, 16, 9), 4, 24, 10), 2, 6, 16), xor_rr(15, 15));
    let a11 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a10, 1, 0, 6, 24), 102, 12, 0), 243, 13, 1);
    let a12 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a11, 1, 0, 6, 32), 102, 13, 0), 243, 14, 1);
    let a13 = xa_p384_adx(xa_asm(
        xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a12, 1, 0, 6, 40), 102, 14, 0), 243, 15, 1),
        mov_ri(0, 0)
    ), 102, 15, 0);
    let a14 = xa_asm(xa_simd_ldq(xa_simd_stq(xa_simd_stq(a13, 4, 32, 11), 4, 40, 12), 2, 6, 24), xor_rr(8, 8));
    let a15 = xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a14, 1, 0, 6, 32), 102, 14, 0), 243, 15, 1);
    let a16 = xa_p384_adx(xa_asm(
        xa_p384_adx(xa_p384_adx(xa_p384_mulx_m(a15, 1, 0, 6, 40), 102, 15, 0), 243, 8, 1),
        mov_ri(0, 0)
    ), 102, 8, 0);
    let a17 = xa_p384_grp1_i8(xa_asm(xa_p384_mulx_m(xa_simd_ldq(a16, 2, 6, 32), 9, 0, 6, 40), add_rr(8, 0)), 2, 9, 0);
    xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(a17, 4, 48, 13), 4, 56, 14), 4, 64, 15), 4, 72, 8), 4, 80, 9)
}

/// Double the 10 cross-product words `[rsp+8..80]` and add the 6 diagonal squares `a[0..5]^2` into `[rsp+0..88]`.
// local
fn xa_p384_sq_diag(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(acc, 9, 4, 8), 10, 4, 16), 11, 4, 24), 12, 4, 32), 13, 4, 40),
        xor_rr(5, 5)
    );
    let a1 = xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(a0, 2, 6, 0), 1, 8, 2), 102, 9, 9), 243, 9, 1);
    let a2 = xa_p384_adx(xa_p384_adx(xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(a1, 2, 6, 8), 1, 0, 2), 102, 10, 10), 243, 10, 0), 102, 11, 11), 243, 11, 1);
    let a3 = xa_p384_adx(xa_p384_adx(xa_p384_adx(xa_p384_adx(xa_p384_mulx(xa_simd_ldq(a2, 2, 6, 16), 1, 0, 2), 102, 12, 12), 243, 12, 0), 102, 13, 13), 243, 13, 1);
    let a4 = xa_p384_adx(xa_p384_adx(xa_asm(a3, mov_ri(3, 0)), 102, 3, 3), 243, 5, 5);
    let a5 = xa_p384_store6(a4, 4, 8, 9, 10, 11, 12, 13);
    let a6 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a5, 8, 4, 48), 9, 4, 56), 10, 4, 64), 11, 4, 72), 12, 4, 80),
        xor_rr(13, 13)
    );
    let a7 = xa_asm(
        xa_p384_mulx(xa_simd_ldq(a6, 2, 6, 24), 1, 0, 2),
        add_rr(8, 8),
        adc_rr(9, 9),
        adc_rr(10, 10),
        adc_rr(11, 11),
        adc_rr(12, 12)
    );
    let a8 = xa_asm(xa_p384_grp1_i8(a7, 2, 13, 0), or_rr(8, 3));
    let a9 = xa_asm(xa_p384_grp1_i8(a8, 0, 5, -1), adc_rr(8, 0), adc_rr(9, 1));
    let a10 = xa_asm(xa_p384_mulx(xa_simd_ldq(a9, 2, 6, 32), 1, 0, 2), adc_rr(10, 0), adc_rr(11, 1));
    let a11 = xa_asm(xa_p384_mulx(xa_simd_ldq(a10, 2, 6, 40), 1, 0, 2), adc_rr(12, 0), adc_rr(13, 1));
    xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(xa_simd_stq(a11, 4, 48, 8), 4, 56, 9), 4, 64, 10), 4, 72, 11), 4, 80, 12), 4, 88, 13)
}

/// Emit `rt_p384_mont_sq_hw(rdi = d, rsi = a, rdx = n) -> 1`: `n >= 1` chained 21-mulx P-384 Montgomery squarings.
/// Wipes all 128 stack bytes via SSE2 `movdqu`, scrubs all caller-saved GPRs and flags, and returns `rax = 1`.
// local
fn xa_rt_p384_sq_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("rt_p384_mont_sq_hw"),
        push(3),
        push(5),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 128),
        mov_mr(4, 96, 7),
        mov_mr(4, 104, 2),
        label(".Lp384sq_lp")
    );
    let a1 = xa_p384_sq_diag(xa_p384_sq_cross(a0));
    let a2 = xa_asm(
        xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a1, 8, 4, 0), 9, 4, 8), 10, 4, 16), 11, 4, 24), 12, 4, 32), 13, 4, 40), 14, 4, 48),
        xor_rr(15, 15)
    );
    let a3 = xa_p384_red_step(xa_p384_red_step(xa_p384_red_step(xa_p384_red_step(xa_p384_red_step(xa_p384_red_step(a2, 8, 9, 10, 11, 12, 13, 14, 15, 56), 9, 10, 11, 12, 13, 14, 15, 8, 64), 10, 11, 12, 13, 14, 15, 8, 9, 72), 11, 12, 13, 14, 15, 8, 9, 10, 80), 12, 13, 14, 15, 8, 9, 10, 11, 88), 13, 14, 15, 8, 9, 10, 11, 12, -1);
    let a4 = xa_asm(xa_p384_csub(a3, 14, 15, 8, 9, 10, 11, 12), mov_rm(7, 4, 96));
    let a5 = xa_asm(
        xa_p384_store6(a4, 7, 14, 15, 8, 9, 10, 11),
        mov_rr(6, 7),
        mov_rm(0, 4, 104),
        sub_ri(0, 1),
        mov_mr(4, 104, 0),
        jcc("ne", ".Lp384sq_lp"),
        pxor_xx(1, 1),
        movdqu_mx(4, 0, 1),
        movdqu_mx(4, 16, 1),
        movdqu_mx(4, 32, 1),
        movdqu_mx(4, 48, 1),
        movdqu_mx(4, 64, 1),
        movdqu_mx(4, 80, 1),
        movdqu_mx(4, 96, 1),
        movdqu_mx(4, 112, 1),
        add_ri(4, 128)
    );
    xa_p384_leaf_exit(a5)
}

/// Emit `rt_p384_add_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular addition.
// local
fn xa_rt_p384_add_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_p384_add_hw"), push(3), push(5), push(12), push(13), push(14), push(15));
    let a1 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24), 12, 6, 32), 13, 6, 40);
    let a2 = xa_p384_grp1_i8(xa_simd_adcq_m(xa_simd_adcq_m(xa_simd_adcq_m(xa_simd_adcq_m(xa_simd_adcq_m(xa_simd_addq_m(xa_asm(a1, xor_rr(14, 14)), 8, 2, 0), 9, 2, 8), 10, 2, 16), 11, 2, 24), 12, 2, 32), 13, 2, 40), 2, 14, 0);
    let a3 = xa_p384_csub(a2, 8, 9, 10, 11, 12, 13, 14);
    xa_p384_leaf_exit(xa_p384_store6(a3, 7, 8, 9, 10, 11, 12, 13))
}

/// Emit `rt_p384_sub_hw(rdi = d, rsi = a, rdx = b) -> 1`: canonical 6x64 P-384 modular subtraction.
// local
fn xa_rt_p384_sub_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("rt_p384_sub_hw"), push(3), push(5), push(12), push(13), push(14), push(15));
    let a1 = xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(xa_simd_ldq(a0, 8, 6, 0), 9, 6, 8), 10, 6, 16), 11, 6, 24), 12, 6, 32), 13, 6, 40);
    let a2 = xa_asm(
        xa_p384_sbbq_m(xa_p384_sbbq_m(xa_p384_sbbq_m(xa_p384_sbbq_m(xa_p384_sbbq_m(xa_p384_subq_m(a1, 8, 2, 0), 9, 2, 8), 10, 2, 16), 11, 2, 24), 12, 2, 32), 13, 2, 40),
        sbb_rr(0, 0),
        mov_ri(3, 4294967295),
        and_rr(3, 0),
        mov_ri(5, -4294967296),
        and_rr(5, 0),
        mov_ri(1, -2),
        and_rr(1, 0),
        add_rr(8, 3),
        adc_rr(9, 5),
        adc_rr(10, 1),
        adc_rr(11, 0),
        adc_rr(12, 0),
        adc_rr(13, 0)
    );
    xa_p384_leaf_exit(xa_p384_store6(a2, 7, 8, 9, 10, 11, 12, 13))
}

/// Emit `rt_p384_lookup_hw(rdi = dp, rsi = tp, rdx = k, rcx = e) -> 1`: constant-time AVX2 masked table scan
/// selecting a 144-byte Jacobian P-384 point (`k` secret, `-1` selects all zeros); caller-saved regs only.
// local
fn xa_rt_p384_lookup_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_simd_vzeroall(xa_asm(acc, label("rt_p384_lookup_hw"))),
        xor_rr(9, 9),
        cmp_ri(1, 0),
        jcc("e", ".Lp384lkp_st"),
        label(".Lp384lkp_lp"),
        mov_rr(10, 9),
        xor_rr(10, 2),
        mov_rr(11, 10),
        neg_r(11),
        or_rr(10, 11),
        sar_ri(10, 63),
        not_r(10)
    );
    let a1 = xa_simd_vx(xa_simd_vx(a0, 0, 1, 1, 1, 0, 110, 5, 10, -1), 1, 1, 2, 0, 0, 89, 5, 5, -1);
    let a2 = xa_simd_vx(xa_simd_vxm(a1, 1, 1, 1, 0, 5, 219, 6, 6, 0, -1), 1, 1, 1, 0, 0, 235, 0, 6, -1);
    let a3 = xa_simd_vx(xa_simd_vxm(a2, 1, 1, 1, 0, 5, 219, 6, 6, 32, -1), 1, 1, 1, 0, 1, 235, 1, 6, -1);
    let a4 = xa_simd_vx(xa_simd_vxm(a3, 1, 1, 1, 0, 5, 219, 6, 6, 64, -1), 1, 1, 1, 0, 2, 235, 2, 6, -1);
    let a5 = xa_simd_vx(xa_simd_vxm(a4, 1, 1, 1, 0, 5, 219, 6, 6, 96, -1), 1, 1, 1, 0, 3, 235, 3, 6, -1);
    let a6 = xa_asm(
        xa_simd_vx(xa_simd_vxm(a5, 0, 1, 1, 0, 5, 219, 6, 6, 128, -1), 0, 1, 1, 0, 4, 235, 4, 6, -1),
        add_ri(6, 144),
        add_ri(9, 1),
        cmp_rr(9, 1),
        jcc("b", ".Lp384lkp_lp"),
        label(".Lp384lkp_st")
    );
    let a7 = xa_simd_vxm(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(xa_simd_vy_st(a6, 7, 0, 0), 7, 32, 1), 7, 64, 2), 7, 96, 3), 0, 2, 1, 0, 0, 127, 4, 7, 128, -1);
    xa_asm(
        xa_simd_vzeroall(a7),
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

/// Emit the five P-384 BMI2+ADX+AVX2 leaves appended to `xa-rt-ecc-x64-ir`.
pub fn xa_rt_p384_x64_ir() -> Val {
    reverse(xa_rt_p384_lookup_onto(xa_rt_p384_sub_onto(xa_rt_p384_add_onto(xa_rt_p384_sq_onto(xa_rt_p384_mul_onto(None))))))
}

