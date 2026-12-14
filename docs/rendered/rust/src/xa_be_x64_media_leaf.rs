// [Alien pure view (rust) | 90 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored

/// Pack a list of byte integers into a raw byte string.
// local
fn xa_r4x_bytes(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_r4x_bytes(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Emit raw x86-64 machine-code bytes onto an `xa-asm` accumulator.
// local
fn xa_r4x_raw(acc: Val, bs: Val) -> Val {
    xa_asm(acc, ascii(xa_r4x_bytes(bs, None)))
}

/// Store a list of 32-bit words to `[rsp + off]` using scratch GPR `tmp`.
// local
fn xa_r4x_st32s(acc: Val, tmp: Val, off: Val, ws: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_r4x_st32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))
    }
}

/// Materialize a 128-bit constant on `[rsp + off]` and load into `xmm` (legacy SSE movdqu).
// local
fn xa_r4x_ld128(acc: Val, xmm: Val, tmp: Val, off: Val, ws: Val) -> Val {
    xa_asm(xa_r4x_st32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))
}

/// Compute optional REX prefix (0 if unneeded) for (reg, rm).
// local
fn xa_r4x_rex(reg: Val, rm: Val) -> Val {
    let r = (if (reg >= 8) { 4 } else { 0 });
    let b = (if (rm >= 8) { 1 } else { 0 });
    if ((r == 0) && (b == 0)) {
        0
    } else {
        (64 + r + b)
    }
}

/// Compute reg-reg ModRM byte.
// local
fn xa_r4x_mrm(reg: Val, rm: Val) -> Val {
    (192 + (al_mod(reg, 8) * 8) + al_mod(rm, 8))
}

/// Emit legacy `66 [REX] 0F opc dst, src`.
// local
fn xa_r4x_sse2(acc: Val, opc: Val, dst: Val, src: Val) -> Val {
    let rex = xa_r4x_rex(dst, src);
    let m = xa_r4x_mrm(dst, src);
    xa_r4x_raw(acc, (if (rex == 0) { vec![102, 15, opc, m] } else { vec![102, rex, 15, opc, m] }))
}

/// Emit legacy `66 [REX] 0F 38 opc dst, src` (e.g. pshufb = 0).
// local
fn xa_r4x_sse38(acc: Val, opc: Val, dst: Val, src: Val) -> Val {
    let rex = xa_r4x_rex(dst, src);
    let m = xa_r4x_mrm(dst, src);
    xa_r4x_raw(acc, (if (rex == 0) { vec![102, 15, 56, opc, m] } else { vec![102, rex, 15, 56, opc, m] }))
}

/// Emit legacy `66 [REX.B] 0F opc /ext dst, imm8`.
// local
fn xa_r4x_sse_imm(acc: Val, opc: Val, ext: Val, dst: Val, imm: Val) -> Val {
    let rex = xa_r4x_rex(0, dst);
    let m = xa_r4x_mrm(ext, dst);
    xa_r4x_raw(acc, (if (rex == 0) { vec![102, 15, opc, m, imm] } else { vec![102, rex, 15, opc, m, imm] }))
}

/// Emit 3-byte VEX reg-reg instruction (`pp=66` by default; `imm < 0` omits imm8).
// local
fn xa_r4x_vex(acc: Val, mmmmm: Val, w: Val, l: Val, vvvv: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    let r_inv = (if (reg >= 8) { 0 } else { 128 });
    let b_inv = (if (rm >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + mmmmm);
    let b2 = ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1);
    let m = xa_r4x_mrm(reg, rm);
    xa_r4x_raw(acc, (if (imm < 0) { vec![196, b1, b2, opc, m] } else { vec![196, b1, b2, opc, m, imm] }))
}

/// Emit 3-byte VEX `vmovdqu` load/store for XMM (`L=0, pp=F3(2)`) at `[base + disp8]` (base != rsp/r12).
// local
fn xa_r4x_vxmm_mem(acc: Val, store_p: Val, xmm: Val, base: Val, disp: Val) -> Val {
    let r_inv = (if (xmm >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + 1);
    let b2 = (120 + 2);
    let opc = (if al_truthy(&(store_p)) { 127 } else { 111 });
    let d = al_mod((disp + 256), 256);
    if (al_mod(base, 8) == 4) {
        xa_r4x_raw(acc, vec![196, b1, b2, opc, (64 + (al_mod(xmm, 8) * 8) + 4), 36, d])
    } else {
        xa_r4x_raw(acc, vec![196, b1, b2, opc, (64 + (al_mod(xmm, 8) * 8) + al_mod(base, 8)), d])
    }
}

/// Emit VEX `vmovd xmm, [base]` (0F 6E, pp=66, L=0, W=0, base != rsp/rbp/r12/r13).
// local
fn xa_r4x_vmovd_xm(acc: Val, xmm: Val, base: Val) -> Val {
    let r_inv = (if (xmm >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + 1);
    xa_r4x_raw(acc, vec![196, b1, 121, 110, ((al_mod(xmm, 8) * 8) + al_mod(base, 8))])
}

/// Emit VEX `vmovq xmm, [base]` (F3 0F 7E, L=0, W=0, base != rsp/rbp/r12/r13).
// local
fn xa_r4x_vmovq_xm(acc: Val, xmm: Val, base: Val) -> Val {
    let r_inv = (if (xmm >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + 1);
    xa_r4x_raw(acc, vec![196, b1, 122, 126, ((al_mod(xmm, 8) * 8) + al_mod(base, 8))])
}

/// Emit VEX `vmovq xmm, r64` (`66 W=1 0F 6E`).
// local
fn xa_r4x_vmovq_xr(acc: Val, xmm: Val, r64: Val) -> Val {
    xa_r4x_vex(acc, 1, 1, 0, 0, 110, xmm, r64, -1)
}

/// Emit VEX `vmovq [base], xmm` (`66 0F D6`, L=0, base != rsp/rbp/r12/r13).
// local
fn xa_r4x_vmovq_mx(acc: Val, base: Val, xmm: Val) -> Val {
    let r_inv = (if (xmm >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + 1);
    xa_r4x_raw(acc, vec![196, b1, 121, 214, ((al_mod(xmm, 8) * 8) + al_mod(base, 8))])
}

/// Emit legacy `movq xmm, [base]` (`F3 [REX] 0F 7E`, base != rsp/rbp/r12/r13).
// local
fn xa_r4x_movq_xm(acc: Val, xmm: Val, base: Val) -> Val {
    let rex = xa_r4x_rex(xmm, base);
    let m = ((al_mod(xmm, 8) * 8) + al_mod(base, 8));
    xa_r4x_raw(acc, (if (rex == 0) { vec![243, 15, 126, m] } else { vec![243, rex, 15, 126, m] }))
}

/// Emit legacy `movq [base], xmm` (`66 [REX] 0F D6`, base != rsp/rbp/r12/r13).
// local
fn xa_r4x_movq_mx(acc: Val, base: Val, xmm: Val) -> Val {
    let rex = xa_r4x_rex(xmm, base);
    let m = ((al_mod(xmm, 8) * 8) + al_mod(base, 8));
    xa_r4x_raw(acc, (if (rex == 0) { vec![102, 15, 214, m] } else { vec![102, rex, 15, 214, m] }))
}

/// Emit one AVX2 byte-op loop (32B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt32 > 0.
// local
fn xa_r4x_byte_op_avx_arm(acc: Val, lbl: Val, op: Val) -> Val {
    let a0 = xa_asm(acc, label(lbl), vmovdqu_ym(0, 2, 0), vmovdqu_ym(1, 1, 0));
    let a1 = (if (op == 0) { xa_r4x_vex(a0, 1, 0, 1, 0, 252, 0, 1, -1) } else { (if (op == 1) { xa_r4x_vex(a0, 1, 0, 1, 0, 248, 0, 1, -1) } else { (if (op == 2) { {
        let b0 = xa_r4x_vex(a0, 1, 0, 1, 0, 224, 2, 1, -1);
        let b1 = xa_r4x_vex(b0, 1, 0, 1, 0, 239, 0, 1, -1);
        let b2 = xa_r4x_vex(b1, 1, 0, 1, 0, 219, 0, 3, -1);
        xa_r4x_vex(b2, 1, 0, 1, 2, 248, 0, 0, -1)
    } } else { (if (op == 3) { {
        let b0 = xa_r4x_vex(a0, 1, 0, 1, 0, 216, 2, 1, -1);
        let b1 = xa_r4x_vex(b0, 1, 0, 1, 1, 216, 1, 0, -1);
        xa_r4x_vex(b1, 1, 0, 1, 2, 235, 0, 1, -1)
    } } else { (if (op == 4) { xa_r4x_vex(a0, 1, 0, 1, 0, 218, 0, 1, -1) } else { xa_r4x_vex(a0, 1, 0, 1, 0, 222, 0, 1, -1) }) }) }) }) });
    xa_asm(
        a1,
        vmovdqu_my(6, 0, 0),
        add_ri(6, 32),
        add_ri(2, 32),
        add_ri(1, 32),
        sub_ri(8, 32),
        jcc("ne", lbl),
        vzeroupper(),
        jmp(29)
    )
}

/// Emit one SSE2 byte-op loop (16B/iter) for `op` at label `lbl`: r6=dst, r2=a, r1=b, r8=cnt16 > 0.
// local
fn xa_r4x_byte_op_sse_arm(acc: Val, lbl: Val, op: Val) -> Val {
    let a0 = xa_asm(acc, label(lbl), movdqu_xm(0, 2, 0), movdqu_xm(1, 1, 0));
    let a1 = (if (op == 0) { xa_r4x_sse2(a0, 252, 0, 1) } else { (if (op == 1) { xa_r4x_sse2(a0, 248, 0, 1) } else { (if (op == 2) { {
        let b0 = xa_asm(a0, movdqa_xx(2, 0));
        let b1 = xa_r4x_sse2(b0, 224, 2, 1);
        let b2 = xa_r4x_sse2(xa_r4x_sse2(b1, 239, 0, 1), 219, 0, 3);
        xa_asm(xa_r4x_sse2(b2, 248, 2, 0), movdqa_xx(0, 2))
    } } else { (if (op == 3) { {
        let b0 = xa_asm(a0, movdqa_xx(2, 0));
        let b1 = xa_r4x_sse2(b0, 216, 2, 1);
        let b2 = xa_r4x_sse2(b1, 216, 1, 0);
        xa_asm(xa_r4x_sse2(b2, 235, 2, 1), movdqa_xx(0, 2))
    } } else { (if (op == 4) { xa_r4x_sse2(a0, 218, 0, 1) } else { xa_r4x_sse2(a0, 222, 0, 1) }) }) }) }) });
    xa_asm(
        a1,
        movdqu_mx(6, 0, 0),
        add_ri(6, 16),
        add_ri(2, 16),
        add_ri(1, 16),
        sub_ri(8, 16),
        jcc("ne", lbl),
        jmp(29)
    )
}

/// Emit `rt_r4_byte_op_hw(rdi=op, rsi=dst, rdx=a, rcx=b, r8=cnt, r9=mode) -> rax=0`.
// local
fn xa_r4x_byte_op_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_byte_op_hw"),
        sub_ri(4, 24),
        cmp_ri(9, 2),
        jcc("ne", 10),
        mov_ri(0, 16843009)
    );
    let a1 = xa_r4x_vex(xa_r4x_vmovq_xr(a0, 3, 0), 2, 0, 1, 0, 88, 3, 3, -1);
    let a2 = xa_asm(
        a1,
        cmp_ri(7, 0),
        jcc("e", 1),
        cmp_ri(7, 1),
        jcc("e", 2),
        cmp_ri(7, 2),
        jcc("e", 3),
        cmp_ri(7, 3),
        jcc("e", 4),
        cmp_ri(7, 4),
        jcc("e", 5),
        jmp(6)
    );
    let a3 = xa_r4x_byte_op_avx_arm(xa_r4x_byte_op_avx_arm(xa_r4x_byte_op_avx_arm(xa_r4x_byte_op_avx_arm(xa_r4x_byte_op_avx_arm(xa_r4x_byte_op_avx_arm(a2, 1, 0), 2, 1), 3, 2), 4, 3), 5, 4), 6, 5);
    let a4 = xa_r4x_ld128(xa_asm(a3, label(10)), 3, 0, 0, vec![16843009, 16843009, 16843009, 16843009]);
    let a5 = xa_asm(
        a4,
        cmp_ri(7, 0),
        jcc("e", 11),
        cmp_ri(7, 1),
        jcc("e", 12),
        cmp_ri(7, 2),
        jcc("e", 13),
        cmp_ri(7, 3),
        jcc("e", 14),
        cmp_ri(7, 4),
        jcc("e", 15),
        jmp(16)
    );
    let a6 = xa_r4x_byte_op_sse_arm(xa_r4x_byte_op_sse_arm(xa_r4x_byte_op_sse_arm(xa_r4x_byte_op_sse_arm(xa_r4x_byte_op_sse_arm(xa_r4x_byte_op_sse_arm(a5, 11, 0), 12, 1), 13, 2), 14, 3), 15, 4), 16, 5);
    reverse(xa_asm(a6, label(29), xor_rr(0, 0), add_ri(4, 24), ret()))
}

/// Emit `rt_r4_swizzle4_hw(rdi=dst, rsi=src, rdx=perm, rcx=cnt_px, r8=mode) -> rax=0`.
/// Builds 16B shuffle + OR-0xff masks on `[rsp..rsp+31]`, then runs AVX2 8px/iter or SSSE3 4px/iter.
// local
fn xa_r4x_swizzle4_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_swizzle4_hw"),
        sub_ri(4, 56),
        xor_rr(9, 9),
        label(1),
        mov_rr(10, 9),
        and_ri(10, 3),
        mov_rr(11, 10),
        add_rr(11, 11),
        add_rr(11, 10),
        mov_rr(0, 2),
        mov_rr(1, 1),
        mov_mr(4, 32, 1),
        mov_rr(1, 11),
        shr_rcl(0),
        and_ri(0, 7),
        mov_rm(1, 4, 32),
        mov_rr(10, 9),
        and_ri(10, -4),
        cmp_ri(0, 4),
        jcc("ge", 2),
        add_rr(0, 10),
        mov_mr8(4, 0, 0),
        xor_rr(0, 0),
        mov_mr8(4, 16, 0),
        jmp(3),
        label(2),
        mov_ri(10, 128),
        mov_mr8(4, 0, 10),
        cmp_ri(0, 5),
        mov_ri(10, 0),
        mov_ri(11, 255),
        cmovcc("e", 10, 11),
        mov_mr8(4, 16, 10),
        label(3),
        add_ri(4, 1),
        add_ri(9, 1),
        cmp_ri(9, 16),
        jcc("b", 1),
        sub_ri(4, 16),
        cmp_ri(8, 2),
        jcc("ne", 5)
    );
    let a1 = xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(a0, None, 1, 4, 0), None, 2, 4, 16);
    let a2 = xa_r4x_vex(xa_r4x_vex(a1, 3, 0, 1, 1, 56, 1, 1, 1), 3, 0, 1, 2, 56, 2, 2, 1);
    let a3 = xa_asm(a2, label(4), vmovdqu_ym(0, 6, 0));
    let a4 = xa_r4x_vex(xa_r4x_vex(a3, 2, 0, 1, 0, 0, 0, 1, -1), 1, 0, 1, 0, 235, 0, 2, -1);
    let a5 = xa_asm(
        a4,
        vmovdqu_my(7, 0, 0),
        add_ri(7, 32),
        add_ri(6, 32),
        sub_ri(1, 8),
        jcc("ne", 4),
        vzeroupper(),
        jmp(9),
        label(5),
        movdqu_xm(1, 4, 0),
        movdqu_xm(2, 4, 16),
        label(6),
        movdqu_xm(0, 6, 0)
    );
    let a6 = xa_r4x_sse2(xa_r4x_sse38(a5, 0, 0, 1), 235, 0, 2);
    reverse(
        xa_asm(
            a6,
            movdqu_mx(7, 0, 0),
            add_ri(7, 16),
            add_ri(6, 16),
            sub_ri(1, 4),
            jcc("ne", 6),
            label(9),
            xor_rr(0, 0),
            add_ri(4, 56),
            ret()
        )
    )
}

/// Emit `rt_r4_deinterleave_hw(rdi=dst, rsi=dstr, rdx=src, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
/// SSSE3 16 pixels/iter for ch in {2, 3, 4} (dst planes at rdi + c*rsi).
// local
fn xa_r4x_deinterleave_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_deinterleave_hw"),
        sub_ri(4, 104),
        mov_rr(10, 7),
        add_rr(10, 6),
        mov_rr(11, 10),
        add_rr(11, 6),
        mov_rr(9, 11),
        add_rr(9, 6),
        cmp_ri(1, 2),
        jcc("e", 1),
        cmp_ri(1, 4),
        jcc("e", 4),
        jmp(7)
    );
    let a1 = xa_r4x_ld128(xa_asm(a0, label(1)), 5, 0, 0, vec![100925952, 235670024, 117768961, 252513033]);
    let a2 = xa_asm(a1, label(2), movdqu_xm(0, 2, 0), movdqu_xm(1, 2, 16));
    let a3 = xa_r4x_sse38(xa_r4x_sse38(a2, 0, 0, 5), 0, 1, 5);
    let a4 = xa_r4x_sse2(xa_r4x_sse2(xa_asm(a3, movdqa_xx(2, 0)), 108, 0, 1), 109, 2, 1);
    let a5 = xa_asm(
        a4,
        movdqu_mx(7, 0, 0),
        movdqu_mx(10, 0, 2),
        add_ri(7, 16),
        add_ri(10, 16),
        add_ri(2, 32),
        sub_ri(8, 16),
        jcc("ne", 2),
        jmp(9)
    );
    let a6 = xa_r4x_ld128(xa_asm(a5, label(4)), 5, 0, 0, vec![201851904, 218694913, 235537922, 252380931]);
    let a7 = xa_asm(
        a6,
        label(5),
        movdqu_xm(0, 2, 0),
        movdqu_xm(1, 2, 16),
        movdqu_xm(2, 2, 32),
        movdqu_xm(3, 2, 48)
    );
    let a8 = xa_r4x_sse38(xa_r4x_sse38(xa_r4x_sse38(xa_r4x_sse38(a7, 0, 0, 5), 0, 1, 5), 0, 2, 5), 0, 3, 5);
    let a9 = xa_r4x_sse2(xa_r4x_sse2(xa_asm(a8, movdqa_xx(4, 0), movdqa_xx(6, 2)), 98, 0, 1), 106, 4, 1);
    let aa = xa_r4x_sse2(xa_r4x_sse2(a9, 98, 2, 3), 106, 6, 3);
    let ab = xa_r4x_sse2(xa_r4x_sse2(xa_asm(aa, movdqa_xx(1, 0), movdqa_xx(3, 4)), 108, 0, 2), 109, 1, 2);
    let ac = xa_r4x_sse2(xa_r4x_sse2(ab, 108, 4, 6), 109, 3, 6);
    let ad = xa_asm(
        ac,
        movdqu_mx(7, 0, 0),
        movdqu_mx(10, 0, 1),
        movdqu_mx(11, 0, 4),
        movdqu_mx(9, 0, 3),
        add_ri(7, 16),
        add_ri(10, 16),
        add_ri(11, 16),
        add_ri(9, 16),
        add_ri(2, 64),
        sub_ri(8, 16),
        jcc("ne", 5),
        jmp(9)
    );
    let am = xa_asm(
        ad,
        label(7),
        label(8),
        xor_rr(0, 0),
        label(6),
        movzx_rm8(1, 2, 0),
        mov_mr8(7, 0, 1),
        movzx_rm8(1, 2, 1),
        mov_mr8(10, 0, 1),
        movzx_rm8(1, 2, 2),
        mov_mr8(11, 0, 1),
        add_ri(2, 3),
        add_ri(7, 1),
        add_ri(10, 1),
        add_ri(11, 1),
        add_ri(0, 1),
        cmp_ri(0, 16),
        jcc("b", 6),
        sub_ri(8, 16),
        jcc("ne", 8)
    );
    reverse(xa_asm(am, label(9), xor_rr(0, 0), add_ri(4, 104), ret()))
}

/// Emit `rt_r4_interleave_hw(rdi=dst, rsi=src, rdx=sstr, rcx=ch, r8=cnt16, r9=mode) -> rax=0`.
/// SSSE3 16 pixels/iter for ch in {2, 3, 4} (src planes at rsi + c*rdx).
// local
fn xa_r4x_interleave_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_interleave_hw"),
        mov_rr(10, 6),
        add_rr(10, 2),
        mov_rr(11, 10),
        add_rr(11, 2),
        mov_rr(9, 11),
        add_rr(9, 2),
        cmp_ri(1, 2),
        jcc("e", 1),
        cmp_ri(1, 4),
        jcc("e", 4),
        jmp(7)
    );
    let a1 = xa_asm(a0, label(1), movdqu_xm(0, 6, 0), movdqu_xm(1, 10, 0), movdqa_xx(2, 0));
    let a2 = xa_r4x_sse2(xa_r4x_sse2(a1, 96, 0, 1), 104, 2, 1);
    let a3 = xa_asm(
        a2,
        movdqu_mx(7, 0, 0),
        movdqu_mx(7, 16, 2),
        add_ri(7, 32),
        add_ri(6, 16),
        add_ri(10, 16),
        sub_ri(8, 16),
        jcc("ne", 1),
        jmp(9)
    );
    let a4 = xa_asm(
        a3,
        label(4),
        movdqu_xm(0, 6, 0),
        movdqu_xm(1, 10, 0),
        movdqu_xm(2, 11, 0),
        movdqu_xm(3, 9, 0),
        movdqa_xx(4, 0),
        movdqa_xx(5, 2)
    );
    let a5 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(a4, 96, 0, 1), 104, 4, 1), 96, 2, 3), 104, 5, 3);
    let a6 = xa_r4x_sse2(xa_r4x_sse2(xa_asm(a5, movdqa_xx(1, 0), movdqa_xx(3, 4)), 97, 0, 2), 105, 1, 2);
    let a7 = xa_r4x_sse2(xa_r4x_sse2(a6, 97, 4, 5), 105, 3, 5);
    let a8 = xa_asm(
        a7,
        movdqu_mx(7, 0, 0),
        movdqu_mx(7, 16, 1),
        movdqu_mx(7, 32, 4),
        movdqu_mx(7, 48, 3),
        add_ri(7, 64),
        add_ri(6, 16),
        add_ri(10, 16),
        add_ri(11, 16),
        add_ri(9, 16),
        sub_ri(8, 16),
        jcc("ne", 4),
        jmp(9)
    );
    let a9 = xa_asm(
        a8,
        label(7),
        xor_rr(0, 0),
        label(6),
        movzx_rm8(1, 6, 0),
        mov_mr8(7, 0, 1),
        movzx_rm8(1, 10, 0),
        mov_mr8(7, 1, 1),
        movzx_rm8(1, 11, 0),
        mov_mr8(7, 2, 1),
        add_ri(7, 3),
        add_ri(6, 1),
        add_ri(10, 1),
        add_ri(11, 1),
        add_ri(0, 1),
        cmp_ri(0, 16),
        jcc("b", 6),
        sub_ri(8, 16),
        jcc("ne", 7)
    );
    reverse(xa_asm(a9, label(9), xor_rr(0, 0), ret()))
}

/// Emit VEX lane-loader for `rt_r4_macc_u8_hw` AVX2 path: loads 16 u8s from `[r11]` with stride `r10` into `xmm2`,
/// using masks in `xmm6` (even), `xmm7` (dup-even), `xmm8` (stride-4) and clobbering `rax, xmm3, xmm4, xmm5`.
// local
fn xa_r4x_macc_load_avx(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        cmp_ri(10, 1),
        jcc("e", 11),
        cmp_ri(10, -4),
        jcc("e", 12),
        cmp_ri(10, -2),
        jcc("e", 13),
        cmp_ri(10, 0),
        jcc("e", 14),
        cmp_ri(10, 2),
        jcc("e", 15),
        cmp_ri(10, 4),
        jcc("e", 16),
        jmp(17)
    );
    let a1 = xa_asm(xa_r4x_vxmm_mem(xa_asm(a0, label(11)), None, 2, 11, 0), add_ri(11, 16), jmp(18));
    let a2 = xa_asm(
        xa_r4x_vex(xa_r4x_vxmm_mem(xa_asm(a1, label(12)), None, 2, 11, 0), 2, 0, 0, 2, 0, 2, 7, -1),
        add_ri(11, 16),
        jmp(18)
    );
    let a3 = xa_asm(
        xa_r4x_vex(xa_r4x_vmovq_xm(xa_asm(a2, label(13)), 2, 11), 1, 0, 0, 2, 96, 2, 2, -1),
        add_ri(11, 8),
        jmp(18)
    );
    let a4 = xa_asm(
        xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(a3, label(14), movzx_rm8(0, 11, 0)), 2, 0), 2, 0, 0, 0, 120, 2, 2, -1),
        jmp(18)
    );
    let a5 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(xa_asm(a4, label(15)), None, 2, 11, 0), None, 3, 11, 16), 2, 0, 0, 2, 0, 2, 6, -1), 2, 0, 0, 3, 0, 3, 6, -1);
    let a6 = xa_asm(xa_r4x_vex(a5, 1, 0, 0, 2, 108, 2, 3, -1), add_ri(11, 32), jmp(18));
    let a7 = xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(xa_asm(a6, label(16)), None, 2, 11, 0), None, 3, 11, 16), None, 4, 11, 32), None, 5, 11, 48);
    let a8 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a7, 2, 0, 0, 2, 0, 2, 8, -1), 2, 0, 0, 3, 0, 3, 8, -1), 2, 0, 0, 4, 0, 4, 8, -1), 2, 0, 0, 5, 0, 5, 8, -1);
    let a9 = xa_asm(
        xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a8, 1, 0, 0, 2, 98, 2, 3, -1), 1, 0, 0, 4, 98, 4, 5, -1), 1, 0, 0, 2, 108, 2, 4, -1),
        add_ri(11, 64),
        jmp(18)
    );
    let aa = xa_asm(
        a9,
        label(17),
        xor_rr(0, 0),
        label(19),
        movzx_rm8(3, 11, 0),
        mov_mr8(4, 64, 3),
        add_ri(4, 1),
        add_ri(11, 3),
        add_ri(0, 1),
        cmp_ri(0, 16),
        jcc("b", 19),
        sub_ri(4, 16)
    );
    xa_asm(xa_r4x_vxmm_mem(aa, None, 2, 4, 64), label(18))
}

/// Emit one contiguous stride-1 lane accumulation for `rt_r4_macc_u8_hw` AVX2 fast path (16 u8s from [preg] * cymm).
// local
fn xa_r4x_macc_st1_lane(acc: Val, preg: Val, cymm: Val) -> Val {
    let a0 = xa_asm(xa_r4x_vxmm_mem(acc, None, 2, preg, 0), add_ri(preg, 16));
    let a1 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a0, 2, 0, 1, 0, 49, 3, 2, -1), 2, 0, 1, 3, 64, 3, cymm, -1), 1, 0, 1, 0, 254, 0, 3, -1);
    xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a1, 1, 0, 0, 4, 115, 3, 2, 8), 2, 0, 1, 0, 49, 4, 4, -1), 2, 0, 1, 4, 64, 4, cymm, -1), 1, 0, 1, 1, 254, 1, 4, -1)
}

/// Emit register-resident all-stride-1 AVX2 fast path for `rt_r4_macc_u8_hw` (nl in 2..4, zero stack/branch loop).
/// Guards ptrs[2..3]/spec[32..40] loads behind nl>=3 and nl==4 so callers need only provide active lane slots.
// local
fn xa_r4x_macc_avx_st1(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        mov_rm(3, 2, 0),
        cmp_ri(3, 2),
        jcc("b", 34),
        cmp_ri(3, 4),
        jcc("a", 34),
        mov_rm(0, 2, 48),
        cmp_ri(0, 1),
        jcc("ne", 34),
        mov_rm(0, 2, 56),
        cmp_ri(0, 1),
        jcc("ne", 34),
        cmp_ri(3, 3),
        jcc("b", 35),
        mov_rm(0, 2, 64),
        cmp_ri(0, 1),
        jcc("ne", 34),
        cmp_ri(3, 4),
        jcc("b", 35),
        mov_rm(0, 2, 72),
        cmp_ri(0, 1),
        jcc("ne", 34),
        label(35),
        mov_rm(8, 6, 0),
        mov_rm(9, 6, 8)
    );
    let a1 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(a0, mov_rm(0, 2, 16)), 11, 0), 2, 0, 1, 0, 88, 11, 11, -1);
    let a2 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(a1, mov_rm(0, 2, 24)), 12, 0), 2, 0, 1, 0, 88, 12, 12, -1);
    let a3 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(a2, cmp_ri(3, 3), jcc("b", 31), mov_rm(10, 6, 16), mov_rm(0, 2, 32)), 13, 0), 2, 0, 1, 0, 88, 13, 13, -1);
    let a4 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(a3, cmp_ri(3, 4), jcc("b", 31), mov_rm(11, 6, 24), mov_rm(0, 2, 40)), 14, 0), 2, 0, 1, 0, 88, 14, 14, -1);
    let a5 = xa_r4x_vex(xa_r4x_vex(xa_asm(a4, label(31)), 1, 0, 1, 0, 111, 0, 9, -1), 1, 0, 1, 0, 111, 1, 9, -1);
    let a6 = xa_r4x_macc_st1_lane(xa_r4x_macc_st1_lane(a5, 8, 11), 9, 12);
    let a7 = xa_r4x_macc_st1_lane(xa_asm(a6, cmp_ri(3, 2), jcc("e", 33)), 10, 13);
    let a8 = xa_r4x_macc_st1_lane(xa_asm(a7, cmp_ri(3, 3), jcc("e", 33)), 11, 14);
    let a9 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_asm(a8, label(33)), 1, 0, 1, 0, 226, 0, 10, -1), 1, 0, 1, 1, 226, 1, 10, -1), 1, 0, 1, 0, 107, 0, 1, -1), 3, 1, 1, 0, 0, 0, 0, 216), 1, 0, 1, 0, 103, 0, 0, -1), 3, 1, 1, 0, 0, 0, 0, 216);
    xa_asm(
        xa_r4x_vxmm_mem(a9, true, 0, 7, 0),
        add_ri(7, 16),
        sub_ri(1, 16),
        jcc("ne", 31),
        vzeroupper(),
        jmp(29),
        label(34)
    )
}

/// Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`.
/// AVX2 (mode==2): unified 32-bit `vpmulld` handling all |c_k| <= 65535 at 16 B/iter (plus stride-1 fast path).
/// SSSE3 (mode==1): narrow |c_k| <= 32767 via 16-bit `pmaddwd` at 8 B/iter (looped 2x = 16 B/iter).
// local
fn xa_r4x_macc_avx_body(acc: Val) -> Val {
    let a3 = xa_r4x_vmovq_xr(xa_asm(
        xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(acc, mov_rm(0, 2, 80)), 9, 0), 2, 0, 1, 0, 88, 9, 9, -1),
        mov_rm(0, 2, 88)
    ), 10, 0);
    let as_ = xa_r4x_macc_avx_st1(a3);
    let a0 = xa_r4x_st32s(xa_r4x_st32s(xa_r4x_st32s(as_, 0, 0, vec![100925952, 235670024, -2139062144, -2139062144]), 0, 16, vec![33685504, 101057540, 168429576, 235801612]), 0, 32, vec![201851904, -2139062144, -2139062144, -2139062144]);
    let a1 = xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(xa_r4x_vxmm_mem(a0, None, 6, 4, 0), None, 7, 4, 16), None, 8, 4, 32);
    let a4 = xa_asm(
        xa_r4x_vex(xa_r4x_vex(xa_asm(
            a1,
            mov_rm(0, 6, 0),
            mov_mr(4, 80, 0),
            mov_rm(0, 6, 8),
            mov_mr(4, 88, 0),
            mov_rm(0, 6, 16),
            mov_mr(4, 96, 0),
            mov_rm(0, 6, 24),
            mov_mr(4, 104, 0),
            label(1)
        ), 1, 0, 1, 0, 111, 0, 9, -1), 1, 0, 1, 0, 111, 1, 9, -1),
        xor_rr(9, 9),
        label(2),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_rm(11, 0, 80),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 2),
        mov_rm(10, 0, 48)
    );
    let a5 = xa_r4x_macc_load_avx(a4);
    let a6 = xa_asm(
        a5,
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_mr(0, 80, 11),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 2),
        mov_rm(0, 0, 16)
    );
    let a7 = xa_r4x_vex(xa_r4x_vmovq_xr(a6, 5, 0), 2, 0, 1, 0, 88, 5, 5, -1);
    let a8 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a7, 2, 0, 1, 0, 49, 3, 2, -1), 2, 0, 1, 3, 64, 3, 5, -1), 1, 0, 1, 0, 254, 0, 3, -1);
    let a9 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(a8, 1, 0, 0, 4, 115, 3, 2, 8), 2, 0, 1, 0, 49, 4, 4, -1), 2, 0, 1, 4, 64, 4, 5, -1), 1, 0, 1, 1, 254, 1, 4, -1);
    let aa = xa_asm(a9, add_ri(9, 1), mov_rm(0, 2, 0), cmp_rr(9, 0), jcc("b", 2));
    let ab = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(aa, 1, 0, 1, 0, 226, 0, 10, -1), 1, 0, 1, 1, 226, 1, 10, -1), 1, 0, 1, 0, 107, 0, 1, -1), 3, 1, 1, 0, 0, 0, 0, 216), 1, 0, 1, 0, 103, 0, 0, -1), 3, 1, 1, 0, 0, 0, 0, 216);
    xa_asm(
        xa_r4x_vxmm_mem(ab, true, 0, 7, 0),
        add_ri(7, 16),
        sub_ri(1, 16),
        jcc("ne", 1),
        vzeroupper(),
        jmp(29)
    )
}

/// Emit SSSE3 narrow-coeff body for `rt_r4_macc_u8_hw` (mode==1, |c_k| <= 32767, 16 B/iter via 2x8B pmaddwd).
// local
fn xa_r4x_macc_sse_body(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(20),
        mov_rm(0, 6, 0),
        mov_mr(4, 80, 0),
        mov_rm(0, 6, 8),
        mov_mr(4, 88, 0),
        mov_rm(0, 6, 16),
        mov_mr(4, 96, 0),
        mov_rm(0, 6, 24),
        mov_mr(4, 104, 0),
        mov_rm(0, 2, 80),
        movq_xr(9, 0),
        pshufd_xxi(9, 9, 0),
        mov_rm(0, 2, 88),
        movq_xr(10, 0),
        pxor_xx(11, 11),
        label(21),
        movdqa_xx(0, 9),
        movdqa_xx(1, 9),
        xor_rr(9, 9),
        label(22),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_rm(11, 0, 80),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 2),
        mov_rm(10, 0, 48),
        xor_rr(0, 0),
        label(23),
        cmp_ri(10, 0),
        jcc("e", 24),
        cmp_ri(10, 0),
        jcc("g", 25),
        mov_rr(3, 0),
        shr_ri(3, 1),
        cmp_ri(10, -4),
        jcc("ne", 26),
        add_rr(3, 3),
        jmp(26),
        label(24),
        xor_rr(3, 3),
        jmp(26),
        label(25),
        mov_rr(3, 0),
        imul_rr(3, 10),
        label(26),
        add_rr(3, 11),
        movzx_rm8(3, 3, 0),
        mov_mr8(4, 64, 3),
        add_ri(4, 1),
        add_ri(0, 1),
        cmp_ri(0, 8),
        jcc("b", 23),
        sub_ri(4, 8),
        cmp_ri(10, 0),
        jcc("e", 27),
        cmp_ri(10, 0),
        jcc("g", 28),
        mov_ri(3, 4),
        cmp_ri(10, -4),
        jcc("ne", 30),
        mov_ri(3, 8),
        label(30),
        add_rr(11, 3),
        jmp(27),
        label(28),
        mov_rr(3, 10),
        shl_ri(3, 3),
        add_rr(11, 3),
        label(27),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_mr(0, 80, 11),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 2),
        mov_rm(0, 0, 16),
        and_ri(0, 65535),
        movq_xr(5, 0),
        pshufd_xxi(5, 5, 0)
    );
    let a2 = xa_r4x_sse2(xa_asm(a0, movdqu_xm(2, 4, 64)), 96, 2, 11);
    let a3 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(a2, movdqa_xx(3, 2)), 97, 3, 11), 245, 3, 5), 254, 0, 3);
    let a4 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(a3, 105, 2, 11), 245, 2, 5), 254, 1, 2);
    let a5 = xa_asm(a4, add_ri(9, 1), mov_rm(0, 2, 0), cmp_rr(9, 0), jcc("b", 22));
    let a6 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(a5, 226, 0, 10), 226, 1, 10), 107, 0, 1), 103, 0, 0);
    xa_asm(xa_r4x_movq_mx(a6, 7, 0), add_ri(7, 8), sub_ri(1, 8), jcc("ne", 21))
}

/// Emit `rt_r4_macc_u8_hw(rdi=dst, rsi=ptrs, rdx=spec, rcx=cnt16, r8=mode) -> rax=0`.
// local
fn xa_r4x_macc_u8_ir() -> Val {
    let a0 = xa_asm(None, label("rt_r4_macc_u8_hw"), push(3), sub_ri(4, 120), cmp_ri(8, 2), jcc("ne", 20));
    let a1 = xa_r4x_macc_sse_body(xa_r4x_macc_avx_body(a0));
    reverse(xa_asm(a1, label(29), xor_rr(0, 0), add_ri(4, 120), pop(3), ret()))
}

/// Emit `rt_r4_resample_h_hw(rdi=dst16, rsi=src, rdx=tidx, rcx=tw, r8=toff, r9=params) -> rax=0`.
/// AVX2 ch==4 horizontal resampler with exact 64-bit `vpmuldq`/`vpaddq` accumulators + deterministic clamp_i32.
// local
fn xa_r4x_resample_h_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_resample_h_hw"),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 40),
        mov_rr(12, 7),
        mov_rr(13, 6),
        mov_rr(14, 2),
        mov_rr(15, 1),
        mov_rr(3, 9),
        xor_rr(10, 10),
        label(1),
        mov_rm(0, 3, 0),
        cmp_rr(10, 0),
        jcc("ae", 9),
        mov_rr(0, 10),
        shl_ri(0, 3),
        add_rr(0, 8),
        mov_rm(11, 0, 0),
        mov_rm(9, 0, 8)
    );
    let a1 = xa_asm(
        xa_r4x_vex(a0, 1, 0, 1, 0, 239, 0, 0, -1),
        label(2),
        cmp_rr(11, 9),
        jcc("ae", 3),
        mov_rr(0, 11),
        shl_ri(0, 3),
        add_rr(0, 14),
        mov_rm(0, 0, 0),
        shl_ri(0, 2),
        add_rr(0, 13)
    );
    let a2 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vmovd_xm(a1, 1, 0), 2, 0, 0, 0, 49, 1, 1, -1), 2, 0, 1, 0, 37, 1, 1, -1);
    let a3 = xa_asm(a2, mov_rr(0, 11), shl_ri(0, 3), add_rr(0, 15), mov_rm(0, 0, 0));
    let a4 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vmovq_xr(a3, 2, 0), 2, 0, 1, 0, 89, 2, 2, -1), 2, 0, 1, 1, 40, 1, 2, -1), 1, 0, 1, 0, 212, 0, 1, -1);
    let a5 = xa_asm(
        a4,
        add_ri(11, 1),
        jmp(2),
        label(3),
        vmovdqu_my(4, 0, 0),
        xor_rr(11, 11),
        label(4),
        mov_rr(0, 11),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_rm(0, 0, 0),
        mov_rm(1, 3, 16),
        cmp_ri(1, 0),
        jcc("ne", 5),
        mov_rm(1, 3, 24),
        add_rr(0, 1),
        mov_rm(1, 3, 32),
        sar_rcl(0),
        jmp(6),
        label(5),
        shl_ri(0, 8),
        mov_rm(1, 3, 24),
        add_rr(0, 1),
        xor_rr(2, 2),
        mov_rm(1, 3, 32),
        div_r(1),
        label(6),
        mov_ri(1, -2147483648),
        cmp_rr(0, 1),
        cmovcc("l", 0, 1),
        mov_ri(1, 2147483647),
        cmp_rr(0, 1),
        cmovcc("g", 0, 1),
        mov_rr(1, 10),
        shl_ri(1, 2),
        add_rr(1, 11),
        shl_ri(1, 2),
        add_rr(1, 12),
        mov_mr32(1, 0, 0),
        add_ri(11, 1),
        cmp_ri(11, 4),
        jcc("b", 4),
        add_ri(10, 1),
        jmp(1)
    );
    reverse(
        xa_asm(
            a5,
            label(9),
            vzeroupper(),
            xor_rr(0, 0),
            add_ri(4, 40),
            pop(15),
            pop(14),
            pop(13),
            pop(12),
            pop(3),
            ret()
        )
    )
}

/// Emit `rt_r4_resample_v16_hw(rdi=dst, rsi=hbuf, rdx=hstr, rcx=tidx, r8=tw, r9=desc) -> rax=0`.
/// AVX2 vertical resampler with exact 64-bit `vpmovsxdq`+`vpmuldq`+`vpaddq` accumulators for all i32 hbuf values.
// local
fn xa_r4x_resample_v16_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_r4_resample_v16_hw"),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 40),
        mov_rr(12, 7),
        mov_rr(13, 6),
        mov_rr(14, 1),
        mov_rr(15, 8),
        mov_rr(3, 9),
        mov_mr(4, 32, 2),
        xor_rr(10, 10),
        label(1),
        mov_rm(0, 3, 8),
        cmp_rr(10, 0),
        jcc("ae", 9),
        mov_rm(11, 3, 16),
        mov_rm(9, 3, 24)
    );
    let a1 = xa_asm(
        xa_r4x_vex(a0, 1, 0, 1, 0, 239, 0, 0, -1),
        label(2),
        cmp_rr(11, 9),
        jcc("ae", 3),
        mov_rr(0, 11),
        shl_ri(0, 3),
        add_rr(0, 14),
        mov_rm(0, 0, 0),
        mov_rm(1, 3, 32),
        sub_rr(0, 1),
        mov_rm(1, 4, 32),
        imul_rr(0, 1),
        add_rr(0, 10),
        shl_ri(0, 2),
        add_rr(0, 13)
    );
    let a2 = xa_r4x_vex(xa_r4x_vxmm_mem(a1, None, 1, 0, 0), 2, 0, 1, 0, 37, 1, 1, -1);
    let a3 = xa_asm(a2, mov_rr(0, 11), shl_ri(0, 3), add_rr(0, 15), mov_rm(0, 0, 0));
    let a4 = xa_r4x_vex(xa_r4x_vex(xa_r4x_vex(xa_r4x_vmovq_xr(a3, 2, 0), 2, 0, 1, 0, 89, 2, 2, -1), 2, 0, 1, 1, 40, 1, 2, -1), 1, 0, 1, 0, 212, 0, 1, -1);
    let a5 = xa_asm(
        a4,
        add_ri(11, 1),
        jmp(2),
        label(3),
        vmovdqu_my(4, 0, 0),
        xor_rr(11, 11),
        label(4),
        mov_rr(0, 11),
        shl_ri(0, 3),
        add_rr(0, 4),
        mov_rm(0, 0, 0),
        mov_rm(1, 3, 48),
        add_rr(0, 1),
        mov_rm(1, 3, 40),
        cmp_ri(1, 0),
        jcc("ne", 5),
        mov_rm(1, 3, 56),
        sar_rcl(0),
        jmp(7),
        label(5),
        cmp_ri(0, 0),
        jcc("g", 6),
        xor_rr(0, 0),
        jmp(7),
        label(6),
        xor_rr(2, 2),
        mov_rm(1, 3, 56),
        div_r(1),
        label(7),
        xor_rr(1, 1),
        cmp_ri(0, 0),
        cmovcc("l", 0, 1),
        mov_ri(1, 255),
        cmp_ri(0, 255),
        cmovcc("g", 0, 1),
        mov_rr(1, 10),
        add_rr(1, 11),
        add_rr(1, 12),
        mov_mr8(1, 0, 0),
        add_ri(11, 1),
        cmp_ri(11, 4),
        jcc("b", 4),
        add_ri(10, 4),
        jmp(1)
    );
    reverse(
        xa_asm(
            a5,
            label(9),
            vzeroupper(),
            xor_rr(0, 0),
            add_ri(4, 40),
            pop(15),
            pop(14),
            pop(13),
            pop(12),
            pop(3),
            ret()
        )
    )
}

/// Dispatch R4 hand-assembled x86-64 SysV `x64-hw-leaf` routines by name (returns nil if not an R4 leaf).
pub fn xa_x64_r4_media_leaf_ir(fname: Val) -> Val {
    if (fname == "rt_r4_byte_op_hw") {
        xa_r4x_byte_op_ir()
    } else if (fname == "rt_r4_swizzle4_hw") {
        xa_r4x_swizzle4_ir()
    } else if (fname == "rt_r4_deinterleave_hw") {
        xa_r4x_deinterleave_ir()
    } else if (fname == "rt_r4_interleave_hw") {
        xa_r4x_interleave_ir()
    } else if (fname == "rt_r4_macc_u8_hw") {
        xa_r4x_macc_u8_ir()
    } else if (fname == "rt_r4_resample_h_hw") {
        xa_r4x_resample_h_ir()
    } else if (fname == "rt_r4_resample_v16_hw") {
        xa_r4x_resample_v16_ir()
    } else if (fname == "rt_w1x_eq_bytes_avx_val") {
        xa_r4x_eq_bytes_avx_val_ir()
    } else {
        xa_x64_r5_media_leaf_ir(fname)
    }
}

/// Emit legacy `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
// local
fn xa_crcx_pclmul(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    let rex = xa_r4x_rex(dst, src);
    let m = xa_r4x_mrm(dst, src);
    xa_r4x_raw(acc, (if (rex == 0) { vec![102, 15, 58, 68, m, imm] } else { vec![102, rex, 15, 58, 68, m, imm] }))
}

/// Emit 3-byte VEX `vpclmulqdq dst, src1, src2, imm8` (`l = 0` for XMM, `l = 1` for YMM).
// local
fn xa_crcx_vpclmul(acc: Val, l: Val, dst: Val, src1: Val, src2: Val, imm: Val) -> Val {
    xa_r4x_vex(acc, 3, 0, l, src1, 68, dst, src2, imm)
}

/// Emit 3-byte VEX `vpxor ymm_dst, ymm_src, [base + disp]` (`base` != rsp/rbp/r12/r13, `-128 <= disp <= 127`).
// local
fn xa_crcx_vpxor_ym(acc: Val, dst: Val, src: Val, base: Val, disp: Val) -> Val {
    let r_inv = (if (dst >= 8) { 0 } else { 128 });
    let b_inv = (if (base >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + 1);
    let b2 = (((15 - src) * 8) + 5);
    if (disp == 0) {
        xa_r4x_raw(acc, vec![196, b1, b2, 239, ((al_mod(dst, 8) * 8) + al_mod(base, 8))])
    } else {
        xa_r4x_raw(acc, vec![196, b1, b2, 239, (64 + (al_mod(dst, 8) * 8) + al_mod(base, 8)), al_mod((disp + 256), 256)])
    }
}

/// Emit 3-byte VEX `vptest ymm_a, ymm_b` (`ZF=1` iff `(ymm_a & ymm_b) == 0`; `mmmmm=0F38(2), W=0, L=1, pp=66(1)`).
// local
fn xa_r4x_vptest_yy(acc: Val, a: Val, b: Val) -> Val {
    xa_r4x_vex(acc, 2, 0, 1, 0, 23, a, b, -1)
}

/// Emit `rt_w1x_eq_bytes_avx_val(rdi=a, rsi=b, rdx=n >= 64) -> rax=rt_val_t/7` (SysV x86-64 `x64-hw-leaf`).
/// Zero-peel fast entry when `a` is 32B-aligned and `n >= 256` with exact-multiple early exit; otherwise checks head 32B,
/// aligns `a` to 32B, streams 256B/iter memory-fused 8x `vpxor` + `vptest`, then straight-line 128B/64B/32B + final 32B tail.
// local
fn xa_r4x_eq_bytes_avx_val_ir() -> Val {
    let a0 = xa_asm(
        None,
        align16(),
        label("rt_w1x_eq_bytes_avx_val"),
        test_ri(7, 31),
        jcc("ne", 9),
        cmp_ri(2, 256),
        jcc("b", 9),
        add_ri(7, 128),
        add_ri(6, 128)
    );
    let a1 = xa_asm(cons(vec![191], a0), label(1), vmovdqu_ym(1, 7, -128));
    let a2 = xa_asm(xa_crcx_vpxor_ym(a1, 1, 1, 6, -128), vmovdqu_ym(2, 7, -96));
    let a3 = xa_asm(xa_crcx_vpxor_ym(a2, 2, 2, 6, -96), vpor_yyy(1, 1, 2), vmovdqu_ym(2, 7, -64));
    let a4 = xa_asm(xa_crcx_vpxor_ym(a3, 2, 2, 6, -64), vmovdqu_ym(3, 7, -32));
    let a5 = xa_asm(
        xa_crcx_vpxor_ym(a4, 3, 3, 6, -32),
        vpor_yyy(2, 2, 3),
        vpor_yyy(1, 1, 2),
        vmovdqu_ym(2, 7, 0)
    );
    let a6 = xa_asm(xa_crcx_vpxor_ym(a5, 2, 2, 6, 0), vmovdqu_ym(3, 7, 32));
    let a7 = xa_asm(xa_crcx_vpxor_ym(a6, 3, 3, 6, 32), vpor_yyy(2, 2, 3), vmovdqu_ym(3, 7, 64));
    let a8 = xa_asm(xa_crcx_vpxor_ym(a7, 3, 3, 6, 64), vmovdqu_ym(4, 7, 96));
    let a9a = xa_asm(
        xa_r4x_vptest_yy(xa_asm(xa_crcx_vpxor_ym(a8, 4, 4, 6, 96), vpor_yyy(3, 3, 4), vpor_yyy(2, 2, 3), vpor_yyy(1, 1, 2)), 1, 1),
        jcc("ne", 5),
        add_ri(7, 256),
        add_ri(6, 256),
        sub_ri(2, 256),
        cmp_ri(2, 256),
        jcc("ae", 1),
        test_rr(2, 2),
        jcc("e", 6),
        sub_ri(7, 128),
        sub_ri(6, 128),
        jmp(3),
        label(9),
        vmovdqu_ym(1, 7, 0)
    );
    let a9 = xa_asm(
        xa_r4x_vptest_yy(xa_crcx_vpxor_ym(a9a, 1, 1, 6, 0), 1, 1),
        jcc("ne", 5),
        mov_rr(1, 7),
        and_ri(1, 31),
        mov_ri(10, 32),
        sub_rr(10, 1),
        add_rr(7, 10),
        add_rr(6, 10),
        sub_rr(2, 10),
        cmp_ri(2, 256),
        jcc("b", 3),
        add_ri(7, 128),
        add_ri(6, 128),
        jmp(1),
        label(3),
        mov_rr(8, 7),
        add_rr(8, 2),
        sub_ri(8, 32),
        mov_rr(9, 6),
        add_rr(9, 2),
        sub_ri(9, 32),
        cmp_ri(2, 128),
        jcc("b", 7),
        vmovdqu_ym(1, 7, 0)
    );
    let a10 = xa_asm(xa_crcx_vpxor_ym(a9, 1, 1, 6, 0), vmovdqu_ym(2, 7, 32));
    let a11 = xa_asm(xa_crcx_vpxor_ym(a10, 2, 2, 6, 32), vpor_yyy(1, 1, 2), vmovdqu_ym(2, 7, 64));
    let a12 = xa_asm(xa_crcx_vpxor_ym(a11, 2, 2, 6, 64), vmovdqu_ym(3, 7, 96));
    let a13 = xa_asm(
        xa_r4x_vptest_yy(xa_asm(xa_crcx_vpxor_ym(a12, 3, 3, 6, 96), vpor_yyy(2, 2, 3), vpor_yyy(1, 1, 2)), 1, 1),
        jcc("ne", 5),
        add_ri(7, 128),
        add_ri(6, 128),
        sub_ri(2, 128),
        label(7),
        cmp_ri(2, 64),
        jcc("b", 8),
        vmovdqu_ym(1, 7, 0)
    );
    let a14 = xa_asm(xa_crcx_vpxor_ym(a13, 1, 1, 6, 0), vmovdqu_ym(2, 7, 32));
    let a15 = xa_asm(
        xa_r4x_vptest_yy(xa_asm(xa_crcx_vpxor_ym(a14, 2, 2, 6, 32), vpor_yyy(1, 1, 2)), 1, 1),
        jcc("ne", 5),
        add_ri(7, 64),
        add_ri(6, 64),
        sub_ri(2, 64),
        label(8),
        cmp_ri(2, 32),
        jcc("b", 4),
        vmovdqu_ym(1, 7, 0)
    );
    let aa = xa_asm(
        xa_r4x_vptest_yy(xa_crcx_vpxor_ym(a15, 1, 1, 6, 0), 1, 1),
        jcc("ne", 5),
        sub_ri(2, 32),
        label(4),
        test_rr(2, 2),
        jcc("e", 6),
        vmovdqu_ym(1, 8, 0)
    );
    let ab = xa_asm(
        xa_r4x_vptest_yy(xa_crcx_vpxor_ym(aa, 1, 1, 9, 0), 1, 1),
        jcc("ne", 5),
        label(6),
        vzeroupper(),
        mov_rrip(0, "rt_val_t"),
        mov_gsi64(224, 0),
        ret(),
        label(5),
        vzeroupper(),
        mov_ri(0, 7),
        mov_gsi64(224, 0),
        ret()
    );
    reverse(ab)
}

/// Load 128-bit `{lo64, hi64}` into legacy `xmm` via pure GPR moves + `punpcklqdq` (zero STLF; clobbers r9, tmp).
// local
fn xa_crcx_load_xmm_q(acc: Val, xmm: Val, tmp: Val, lo64: Val, hi64: Val) -> Val {
    xa_asm(
        acc,
        mov_ri(9, lo64),
        movq_xr(xmm, 9),
        mov_ri(9, hi64),
        movq_xr(tmp, 9),
        punpcklqdq_xx(xmm, tmp)
    )
}

/// Broadcast 128-bit `{lo64, hi64}` into both lanes of `ymm` via VEX `vmovq` + `vpunpcklqdq` + `vinserti128` (clobbers r9, tmp).
// local
fn xa_crcx_load_ymm_bcast(acc: Val, ymm: Val, tmp: Val, lo64: Val, hi64: Val) -> Val {
    let a0 = xa_r4x_vmovq_xr(xa_asm(acc, mov_ri(9, lo64)), ymm, 9);
    let a1 = xa_r4x_vmovq_xr(xa_asm(a0, mov_ri(9, hi64)), tmp, 9);
    let a2 = xa_r4x_vex(a1, 1, 0, 0, ymm, 108, ymm, tmp, -1);
    xa_r4x_vex(a2, 3, 0, 1, ymm, 56, ymm, ymm, 1)
}

/// Fold legacy XMM `reg` by `key` (`[k_lo, k_hi]`) and XOR with `[rsi + off]` (clobbers xmm4, xmm7).
// local
fn xa_crcx_sse_fold_mem(acc: Val, reg: Val, key: Val, off: Val) -> Val {
    let a0 = xa_asm(acc, movdqa_xx(4, reg));
    let a1 = xa_crcx_pclmul(xa_crcx_pclmul(a0, reg, key, 0), 4, key, 17);
    xa_asm(a1, movdqu_xm(7, 6, off), pxor_xx(reg, 4), pxor_xx(reg, 7))
}

/// Fold two independent 256-bit YMM accumulators (`r0`, `r1`) by `key` (`ymm5`) and XOR with `[rsi + o0/o1]`.
// local
fn xa_crcx_vfold2_mem(acc: Val, r0: Val, r1: Val, o0: Val, o1: Val) -> Val {
    let a0 = xa_crcx_vpclmul(xa_crcx_vpclmul(acc, 1, 4, r0, 5, 0), 1, r0, r0, 5, 17);
    let a1 = xa_crcx_vpclmul(xa_crcx_vpclmul(a0, 1, 6, r1, 5, 0), 1, r1, r1, 5, 17);
    let a2 = xa_asm(a1, vpxor_yyy(r0, r0, 4), vpxor_yyy(r1, r1, 6));
    xa_crcx_vpxor_ym(xa_crcx_vpxor_ym(a2, r0, r0, 6, o0), r1, r1, 6, o1)
}

/// Emit the 256-bit AVX2 + VPCLMULQDQ path (`label 1` entry when `len >= 128`, gated on bit 4 of `rcx`).
/// Runs 128 B/iter 4-YMM fold, 64B->32B->16B tree-fold, 32 B/iter tail, `vzeroupper`, then jumps to `label 3`.
// local
fn xa_crcx_vpclmul_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(1),
        test_ri(1, 16),
        jcc("e", 6),
        vmovdqu_ym(0, 6, 0),
        vmovdqu_ym(1, 6, 32),
        vmovdqu_ym(2, 6, 64),
        vmovdqu_ym(3, 6, 96)
    );
    let a1 = xa_asm(
        xa_r4x_vmovq_xr(a0, 4, 0),
        vpxor_yyy(0, 0, 4),
        add_ri(6, 128),
        sub_ri(2, 128),
        cmp_ri(2, 128),
        jcc("b", 2)
    );
    let a2 = xa_asm(xa_crcx_load_ymm_bcast(a1, 5, 6, 8196649842, 5544863872), label(11));
    let a3 = xa_asm(
        xa_crcx_vfold2_mem(xa_crcx_vfold2_mem(a2, 0, 1, 0, 32), 2, 3, 64, 96),
        add_ri(6, 128),
        sub_ri(2, 128),
        cmp_ri(2, 128),
        jcc("ae", 11),
        label(2)
    );
    let a4 = xa_crcx_load_ymm_bcast(a3, 5, 6, 5708721108, 7631803798);
    let a5 = xa_crcx_vpclmul(xa_crcx_vpclmul(xa_crcx_vpclmul(xa_crcx_vpclmul(a4, 1, 4, 0, 5, 0), 1, 0, 0, 5, 17), 1, 6, 1, 5, 0), 1, 1, 1, 5, 17);
    let a6 = xa_asm(a5, vpxor_yyy(2, 2, 4), vpxor_yyy(2, 2, 0), vpxor_yyy(3, 3, 6), vpxor_yyy(3, 3, 1));
    let a7 = xa_crcx_load_ymm_bcast(a6, 5, 6, 4057597354, 5810447206);
    let a8 = xa_asm(
        xa_crcx_vpclmul(xa_crcx_vpclmul(a7, 1, 4, 2, 5, 0), 1, 2, 2, 5, 17),
        vpxor_yyy(3, 3, 4),
        vpxor_yyy(3, 3, 2),
        label(12),
        cmp_ri(2, 32),
        jcc("b", 13)
    );
    let a9 = xa_asm(
        xa_crcx_vpxor_ym(xa_asm(xa_crcx_vpclmul(xa_crcx_vpclmul(a8, 1, 4, 3, 5, 0), 1, 3, 3, 5, 17), vpxor_yyy(3, 3, 4)), 3, 3, 6, 0),
        add_ri(6, 32),
        sub_ri(2, 32),
        jmp(12),
        label(13)
    );
    let a10 = xa_r4x_vex(a9, 3, 0, 1, 0, 57, 3, 0, 1);
    let a11 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(xa_r4x_vmovq_xr(xa_asm(a10, mov_ri(9, 6259578832)), 6, 9), mov_ri(9, 3433693342)), 7, 9), 1, 0, 0, 6, 108, 6, 7, -1);
    let a12 = xa_crcx_vpclmul(xa_crcx_vpclmul(a11, 0, 4, 3, 6, 0), 0, 3, 3, 6, 17);
    xa_asm(
        xa_r4x_vex(xa_r4x_vex(a12, 1, 0, 0, 3, 239, 3, 4, -1), 1, 0, 0, 3, 239, 3, 0, -1),
        vzeroupper(),
        jmp(3)
    )
}

/// Emit the 4-way 64B SSE PCLMULQDQ path (`label 6` entry for 64..127 B or non-VPCLMULQDQ CPUs >= 128 B).
/// Uses a 2-step parallel tree-fold (xmm0->xmm2, xmm1->xmm3 by k256; xmm2->xmm3 by k128), then jumps to `label 3`.
// local
fn xa_crcx_sse64_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(6),
        movdqu_xm(0, 6, 0),
        movdqu_xm(1, 6, 16),
        movdqu_xm(2, 6, 32),
        movdqu_xm(3, 6, 48),
        movq_xr(4, 0),
        pxor_xx(0, 4),
        add_ri(6, 64),
        sub_ri(2, 64),
        cmp_ri(2, 64),
        jcc("b", 8)
    );
    let a1 = xa_asm(xa_crcx_load_xmm_q(a0, 5, 6, 5708721108, 7631803798), label(7));
    let a2 = xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(a1, 0, 5, 0), 1, 5, 16), 2, 5, 32), 3, 5, 48);
    let a3 = xa_crcx_load_xmm_q(xa_asm(a2, add_ri(6, 64), sub_ri(2, 64), cmp_ri(2, 64), jcc("ae", 7), label(8)), 5, 7, 4057597354, 5810447206);
    let a4 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a3, movdqa_xx(4, 0)), 0, 5, 0), 4, 5, 17);
    let a5 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a4, movdqa_xx(7, 1)), 1, 5, 0), 7, 5, 17);
    let a6 = xa_crcx_load_xmm_q(xa_asm(a5, pxor_xx(2, 0), pxor_xx(2, 4), pxor_xx(3, 1), pxor_xx(3, 7)), 6, 7, 6259578832, 3433693342);
    let a7 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a6, movdqa_xx(4, 2)), 2, 6, 0), 4, 6, 17);
    xa_asm(a7, pxor_xx(3, 2), pxor_xx(3, 4), jmp(3))
}

/// Emit shared 16B fold loop (`label 3`), zero-memory overlapping pshufb tail (`label 4`), and Barrett (`label 5`).
/// Expects `xmm3` = 128-bit folded state, `xmm6` = k128, `rsi` = remaining ptr, `rdx` = remaining len (`0..63`).
// local
fn xa_crcx_tail_barrett_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_crcx_sse_fold_mem(xa_asm(acc, label(3), cmp_ri(2, 16), jcc("b", 4)), 3, 6, 0),
        add_ri(6, 16),
        sub_ri(2, 16),
        jmp(3),
        label(4),
        cmp_ri(2, 0),
        jcc("e", 5),
        mov_rr(9, 6),
        add_rr(9, 2),
        sub_ri(9, 16),
        movdqu_xm(7, 9, 0)
    );
    let a1 = xa_crcx_load_xmm_q(a0, 5, 4, 506097522914230528, 1084818905618843912);
    let a2 = xa_asm(
        a1,
        mov_rr(9, 2),
        add_ri(9, 112),
        movq_xr(4, 9),
        pxor_xx(0, 0),
        pshufb_xx(4, 0),
        paddb_xx(5, 4),
        mov_ri(9, 2155905152),
        movq_xr(1, 9),
        pshufd_xxi(1, 1, 0),
        pxor_xx(1, 5),
        movdqa_xx(2, 3),
        pshufb_xx(2, 1),
        pshufb_xx(3, 5),
        pcmpgtb_xx(0, 1),
        pandn_xx(0, 7),
        pxor_xx(3, 0),
        movdqa_xx(4, 2)
    );
    let a3 = xa_asm(
        xa_crcx_pclmul(xa_crcx_pclmul(a2, 2, 6, 0), 4, 6, 17),
        pxor_xx(3, 2),
        pxor_xx(3, 4),
        label(5),
        movdqa_xx(4, 3)
    );
    let a4 = xa_asm(
        xa_crcx_pclmul(xa_r4x_sse_imm(a3, 115, 3, 4, 8), 3, 6, 16),
        pxor_xx(3, 4),
        movq_xr(7, 8),
        mov_ri(9, 5969371428),
        movq_xr(5, 9),
        movdqa_xx(4, 3)
    );
    let a5 = xa_asm(
        xa_crcx_pclmul(xa_r4x_sse2(xa_r4x_sse_imm(a4, 115, 3, 4, 4), 219, 3, 7), 3, 5, 0),
        pxor_xx(3, 4)
    );
    let a6 = xa_crcx_load_xmm_q(a5, 5, 4, 8439010881, 7976584769);
    let a7 = xa_crcx_pclmul(xa_r4x_sse2(xa_crcx_pclmul(xa_r4x_sse2(xa_asm(a6, movdqa_xx(4, 3)), 219, 3, 7), 3, 5, 0), 219, 3, 7), 3, 5, 16);
    xa_asm(a7, pxor_xx(3, 4), movq_rx(0, 3), shr_ri(0, 32), xor_rr(0, 8), ret())
}

/// Emit the parallel 48..63 B 2-way SSE PCLMULQDQ path (`label 9`): folds block0 by k256 and block1 by k128
/// into block2 in one latency step, then jumps straight to `label 4` (`0 <= rem <= 15`).
// local
fn xa_crcx_sse48_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label(9),
        movdqu_xm(0, 6, 0),
        movdqu_xm(1, 6, 16),
        movdqu_xm(3, 6, 32),
        movq_xr(4, 0),
        pxor_xx(0, 4),
        add_ri(6, 48),
        sub_ri(2, 48)
    );
    let a1 = xa_crcx_load_xmm_q(a0, 5, 7, 4057597354, 5810447206);
    let a2 = xa_crcx_load_xmm_q(a1, 6, 7, 6259578832, 3433693342);
    let a3 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a2, movdqa_xx(4, 0)), 0, 5, 0), 4, 5, 17);
    let a4 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a3, movdqa_xx(7, 1)), 1, 6, 0), 7, 6, 17);
    xa_asm(a4, pxor_xx(3, 0), pxor_xx(3, 4), pxor_xx(3, 1), pxor_xx(3, 7), jmp(4))
}

/// Emit 256-bit AVX2+VPCLMULQDQ (`len >= 128`, gated on bit 2 of `rt_has_sse42`) and 128-bit SSE4.2+PCLMULQDQ
/// (`len >= 64`, gated on bit 1 of `rt_has_sse42`) Castagnoli CRC32C folding paths for `rt_crc32c_hw`.
/// Expects `rax` = zero-extended `~seed`, `rsi` = ptr, `rdx` = len, `r10` = `rt_has_sse42`; folds into `xmm3` and
/// reduces those 16 bytes via two `crc32q` instructions before falling into `.Lrt_crc32c_hw_1w`.
pub fn xa_rt_crc32c_fast_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        cmp_ri(2, 64),
        jcc("b", ".Lrt_crc32c_hw_1w"),
        mov_rrip(10, "rt_has_sse42"),
        cmp_ri(2, 128),
        jcc("b", ".Lrt_crc32c_hw_chk_sse"),
        test_ri(10, 4),
        jcc("e", ".Lrt_crc32c_hw_chk_sse"),
        vmovdqu_ym(0, 6, 0),
        vmovdqu_ym(1, 6, 32),
        vmovdqu_ym(2, 6, 64),
        vmovdqu_ym(3, 6, 96)
    );
    let a1 = xa_asm(
        xa_r4x_vmovq_xr(a0, 4, 0),
        vpxor_yyy(0, 0, 4),
        add_ri(6, 128),
        sub_ri(2, 128),
        cmp_ri(2, 128),
        jcc("b", ".Lrt_crc32c_vp_f64")
    );
    let a2 = xa_asm(xa_crcx_load_ymm_bcast(a1, 5, 6, 1771228834, 221995154), label(".Lrt_crc32c_vp_lp"));
    let a3 = xa_asm(
        xa_crcx_vfold2_mem(xa_crcx_vfold2_mem(a2, 0, 1, 0, 32), 2, 3, 64, 96),
        add_ri(6, 128),
        sub_ri(2, 128),
        cmp_ri(2, 128),
        jcc("ae", ".Lrt_crc32c_vp_lp"),
        label(".Lrt_crc32c_vp_f64")
    );
    let a4 = xa_crcx_load_ymm_bcast(a3, 5, 6, 1947135746, 2655706616);
    let a5 = xa_crcx_vpclmul(xa_crcx_vpclmul(xa_crcx_vpclmul(xa_crcx_vpclmul(a4, 1, 4, 0, 5, 0), 1, 0, 0, 5, 17), 1, 6, 1, 5, 0), 1, 1, 1, 5, 17);
    let a6 = xa_asm(a5, vpxor_yyy(2, 2, 4), vpxor_yyy(2, 2, 0), vpxor_yyy(3, 3, 6), vpxor_yyy(3, 3, 1));
    let a7 = xa_crcx_load_ymm_bcast(a6, 5, 6, 5239383610, 3125789326);
    let a8 = xa_asm(
        xa_crcx_vpclmul(xa_crcx_vpclmul(a7, 1, 4, 2, 5, 0), 1, 2, 2, 5, 17),
        vpxor_yyy(3, 3, 4),
        vpxor_yyy(3, 3, 2),
        label(".Lrt_crc32c_vp_32"),
        cmp_ri(2, 32),
        jcc("b", ".Lrt_crc32c_vp_16")
    );
    let a9 = xa_asm(
        xa_crcx_vpxor_ym(xa_asm(xa_crcx_vpclmul(xa_crcx_vpclmul(a8, 1, 4, 3, 5, 0), 1, 3, 3, 5, 17), vpxor_yyy(3, 3, 4)), 3, 3, 6, 0),
        add_ri(6, 32),
        sub_ri(2, 32),
        jmp(".Lrt_crc32c_vp_32"),
        label(".Lrt_crc32c_vp_16")
    );
    let a10 = xa_r4x_vex(a9, 3, 0, 1, 0, 57, 3, 0, 1);
    let a11 = xa_r4x_vex(xa_r4x_vmovq_xr(xa_asm(xa_r4x_vmovq_xr(xa_asm(a10, mov_ri(9, 4060876286)), 6, 9), mov_ri(9, 5583670230)), 7, 9), 1, 0, 0, 6, 108, 6, 7, -1);
    let a12 = xa_crcx_vpclmul(xa_crcx_vpclmul(a11, 0, 4, 3, 6, 0), 0, 3, 3, 6, 17);
    let a13 = xa_asm(
        xa_r4x_vex(xa_r4x_vex(a12, 1, 0, 0, 3, 239, 3, 4, -1), 1, 0, 0, 3, 239, 3, 0, -1),
        vzeroupper(),
        jmp(".Lrt_crc32c_hw_fin16"),
        label(".Lrt_crc32c_hw_chk_sse"),
        test_ri(10, 2),
        jcc("e", ".Lrt_crc32c_hw_1w"),
        movdqu_xm(0, 6, 0),
        movdqu_xm(1, 6, 16),
        movdqu_xm(2, 6, 32),
        movdqu_xm(3, 6, 48),
        movq_xr(4, 0),
        pxor_xx(0, 4),
        add_ri(6, 64),
        sub_ri(2, 64),
        cmp_ri(2, 64),
        jcc("b", ".Lrt_crc32c_sse_f32")
    );
    let a14 = xa_asm(xa_crcx_load_xmm_q(a13, 5, 6, 1947135746, 2655706616), label(".Lrt_crc32c_sse_lp"));
    let a15 = xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(xa_crcx_sse_fold_mem(a14, 0, 5, 0), 1, 5, 16), 2, 5, 32), 3, 5, 48);
    let a16 = xa_crcx_load_xmm_q(xa_asm(
        a15,
        add_ri(6, 64),
        sub_ri(2, 64),
        cmp_ri(2, 64),
        jcc("ae", ".Lrt_crc32c_sse_lp"),
        label(".Lrt_crc32c_sse_f32")
    ), 5, 7, 5239383610, 3125789326);
    let a17 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a16, movdqa_xx(4, 0)), 0, 5, 0), 4, 5, 17);
    let a18 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a17, movdqa_xx(7, 1)), 1, 5, 0), 7, 5, 17);
    let a19 = xa_crcx_load_xmm_q(xa_asm(a18, pxor_xx(2, 0), pxor_xx(2, 4), pxor_xx(3, 1), pxor_xx(3, 7)), 6, 7, 4060876286, 5583670230);
    let a20 = xa_crcx_pclmul(xa_crcx_pclmul(xa_asm(a19, movdqa_xx(4, 2)), 2, 6, 0), 4, 6, 17);
    let a21 = xa_asm(a20, pxor_xx(3, 2), pxor_xx(3, 4), label(".Lrt_crc32c_hw_fin16"), movq_rx(10, 3));
    let a22 = xa_asm(xa_r4x_sse_imm(a21, 115, 3, 3, 8), movq_rx(11, 3), xor_rr(0, 0));
    xa_r4x_raw(a22, vec![242, 73, 15, 56, 241, 194, 242, 73, 15, 56, 241, 195])
}

/// Emit frameless `rt_crc32_ieee_hw(rdi=seed_u32, rsi=ptr, rdx=len, rcx=flags) -> rax=crc_u32` (`len >= 16`).
/// 16..47 B uses 16B PCLMULQDQ + pshufb tail; 48..63 B uses parallel 2-way fold; >= 64 B uses 4-way SSE64;
/// >= 128 B uses 256-bit AVX2 VPCLMULQDQ (128 B/iter + tree-fold + vzeroupper) when bit 4 of `flags` is set.
pub fn xa_x64_crc32_ieee_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_crc32_ieee_hw"),
        mov_rr32(0, 7),
        mov_ri(8, 4294967295),
        xor_rr(0, 8),
        cmp_ri(2, 128),
        jcc("ae", 1),
        cmp_ri(2, 64),
        jcc("ae", 6),
        cmp_ri(2, 48),
        jcc("ae", 9),
        movdqu_xm(3, 6, 0),
        movq_xr(4, 0),
        pxor_xx(3, 4),
        add_ri(6, 16),
        sub_ri(2, 16)
    );
    let __th_1 = xa_crcx_load_xmm_q(a0, 6, 7, 6259578832, 3433693342);
    let __th_2 = xa_crcx_tail_barrett_onto(__th_1);
    let __th_3 = xa_crcx_sse48_onto(__th_2);
    let __th_4 = xa_crcx_sse64_onto(__th_3);
    let __th_5 = xa_crcx_vpclmul_onto(__th_4);
    reverse(__th_5)
}

/// Inline VP8L color-cache insert for pixel in rdi(7): if cc_size([rsp+56]) != 0, cc[hash(v, cb)] = v.
/// Clobbers rax(0), rcx(1), r11(11). `imul eax, edi, 0x1e35a7bd` = `(105 199 189 167 53 30)`.
// local
fn xa_r5w_cc_upd(acc: Val, lbl_skip: Val) -> Val {
    xa_asm(
        xa_r4x_raw(xa_asm(acc, mov_rm(0, 4, 56), cmp_ri(0, 0), jcc("e", lbl_skip)), vec![105, 199, 189, 167, 53, 30]),
        mov_rm(1, 4, 48),
        shr_rcl(0),
        shl_ri(0, 2),
        mov_rm(11, 4, 40),
        add_rr(11, 0),
        mov_mr32(11, 0, 7),
        label(lbl_skip)
    )
}

/// Inline loop header: exit to Lr5w_next_tile if r14 >= tile_end; refill r12/r13 to 56..63b if r13 < 49.
// local
fn xa_r5w_lp_hdr(acc: Val, lbl_lp: Val, lbl_go: Val) -> Val {
    xa_asm(
        acc,
        label(lbl_lp),
        mov_rm(0, 4, 24),
        cmp_rr(14, 0),
        jcc("ae", "Lr5w_next_tile"),
        cmp_ri(13, 49),
        jcc("ae", lbl_go),
        mov_rm(0, 4, 16),
        cmp_rr(3, 0),
        jcc("a", "Lr5w_plain"),
        mov_rm(6, 3, 0),
        mov_rr(1, 13),
        shl_rcl(6),
        or_rr(12, 6),
        mov_ri(1, 63),
        sub_rr(1, 13),
        shr_ri(1, 3),
        add_rr(3, 1),
        or_ri(13, 56),
        label(lbl_go)
    )
}

/// Inline secondary lookup when primary entry in `reg` has len==15 (`is-b=t` for B/BA with len in bits 8..11).
/// Reads bit-word from `wreg`, resolves `reg = sec_pool[idx + ((wreg >> 10) & ((1<<sb)-1))]`, or jumps to Lr5w_sec if OOB/0.
/// Clobbers rax(0), rcx(1), r11(11).
// local
fn xa_r5w_sec_resolve(acc: Val, reg: Val, wreg: Val, is_b: Val, lbl_ok: Val) -> Val {
    if al_truthy(&(is_b)) {
        xa_asm(
            acc,
            mov_rr(1, reg),
            shr_ri(1, 8),
            and_ri(1, 15),
            cmp_ri(1, 15),
            jcc("ne", lbl_ok),
            mov_rr(1, reg),
            and_ri(1, 7),
            cmp_ri(1, 1),
            jcc("b", "Lr5w_sec"),
            cmp_ri(1, 5),
            jcc("a", "Lr5w_sec"),
            mov_ri(11, 1),
            shl_rcl(11),
            sub_ri(11, 1),
            mov_rr(0, wreg),
            shr_ri(0, 10),
            and_rr(0, 11),
            shr_ri(reg, 12),
            and_ri(reg, 65535),
            add_rr(reg, 0),
            mov_rm(11, 4, 168),
            cmp_rr(reg, 11),
            jcc("ae", "Lr5w_sec"),
            shl_ri(reg, 2),
            mov_rm(11, 4, 160),
            add_rr(reg, 11),
            mov_rm32(reg, reg, 0),
            cmp_ri(reg, 0),
            jcc("e", "Lr5w_sec"),
            label(lbl_ok)
        )
    } else {
        xa_asm(
            acc,
            mov_rr(1, reg),
            and_ri(1, 15),
            cmp_ri(1, 15),
            jcc("ne", lbl_ok),
            mov_rr(1, reg),
            shr_ri(1, 4),
            and_ri(1, 7),
            cmp_ri(1, 1),
            jcc("b", "Lr5w_sec"),
            cmp_ri(1, 5),
            jcc("a", "Lr5w_sec"),
            mov_ri(11, 1),
            shl_rcl(11),
            sub_ri(11, 1),
            mov_rr(0, wreg),
            shr_ri(0, 10),
            and_rr(0, 11),
            shr_ri(reg, 8),
            and_ri(reg, 65535),
            add_rr(reg, 0),
            mov_rm(11, 4, 168),
            cmp_rr(reg, 11),
            jcc("ae", "Lr5w_sec"),
            shl_ri(reg, 2),
            mov_rm(11, 4, 160),
            add_rr(reg, 11),
            mov_rm32(reg, reg, 0),
            cmp_ri(reg, 0),
            jcc("e", "Lr5w_sec"),
            label(lbl_ok)
        )
    }
}

/// Emit specialized mode 0 (grb), mode 1 (g-only), and mode 2 (rgba) tight tile loops with inline 2-level secondary.
// local
fn xa_r5w_modes_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        xa_r4x_raw(xa_asm(xa_r5w_lp_hdr(acc, "Lr5w_m0", "Lr5w_m0_g"), mov_rr(0, 12), and_ri(0, 1023)), vec![73, 99, 20, 135]),
        cmp_ri(2, 16777216),
        jcc("l", "Lr5w_m0_sl"),
        mov_rr(8, 12),
        mov_rr(10, 13),
        mov_rr(1, 2),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(7, 0, 8192),
        cmp_ri(7, 0),
        jcc("e", "Lr5w_sec")
    );
    let a0b = xa_asm(
        xa_r5w_sec_resolve(a0, 7, 8, true, "Lr5w_m0_b0"),
        mov_rr(1, 7),
        shr_ri(1, 8),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        mov_rr(12, 8),
        mov_rr(13, 10),
        and_ri(7, -16776961),
        and_ri(2, 16776960),
        or_rr(7, 2),
        mov_mr32(14, 0, 7),
        add_ri(14, 4)
    );
    let a1 = xa_asm(
        xa_r5w_cc_upd(a0b, "Lr5w_m0_c0"),
        jmp("Lr5w_m0"),
        label("Lr5w_m0_sl"),
        cmp_ri(2, 0),
        jcc("e", "Lr5w_sec"),
        cmp_ri(2, 0),
        jcc("l", "Lr5w_m0_neg")
    );
    let a1b = xa_asm(
        xa_r5w_sec_resolve(a1, 2, 12, None, "Lr5w_m0_g1"),
        movsx_rr(32, 2, 2),
        cmp_ri(2, 0),
        jcc("l", "Lr5w_m0_neg"),
        mov_rr(8, 12),
        mov_rr(10, 13),
        mov_rr(1, 2),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(6, 0, 4096),
        cmp_ri(6, 0),
        jcc("le", "Lr5w_sec")
    );
    let a1c = xa_asm(
        xa_r5w_sec_resolve(a1b, 6, 8, None, "Lr5w_m0_r1"),
        mov_rr(1, 6),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(7, 0, 8192),
        cmp_ri(7, 0),
        jcc("e", "Lr5w_sec")
    );
    let a1d = xa_asm(
        xa_r5w_sec_resolve(a1c, 7, 8, true, "Lr5w_m0_b1"),
        mov_rr(1, 7),
        shr_ri(1, 8),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        mov_rr(12, 8),
        mov_rr(13, 10),
        and_ri(7, -16776961),
        and_ri(6, 16711680),
        and_ri(2, 65280),
        or_rr(7, 6),
        or_rr(7, 2),
        mov_mr32(14, 0, 7),
        add_ri(14, 4)
    );
    let a2 = xa_asm(
        xa_r5w_cc_upd(a1d, "Lr5w_m0_c1"),
        jmp("Lr5w_m0"),
        label("Lr5w_m0_neg"),
        mov_rr(1, 2),
        and_ri(1, 15),
        mov_rr(0, 2),
        shr_ri(0, 4),
        and_ri(0, 4095),
        cmp_ri(0, 280),
        jcc("b", "Lr5w_match"),
        jmp("Lr5w_cchit")
    );
    let a2a = xa_asm(
        xa_r5w_lp_hdr(a2, "Lr5w_m1", "Lr5w_m1_g"),
        mov_rr(0, 12),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(2, 0, 0),
        cmp_ri(2, 0),
        jcc("e", "Lr5w_sec")
    );
    let a2b = xa_asm(
        xa_r5w_sec_resolve(a2a, 2, 12, None, "Lr5w_m1_g1"),
        mov_rr(1, 2),
        and_ri(1, 15),
        mov_rr(0, 2),
        shr_ri(0, 4),
        and_ri(0, 4095),
        cmp_ri(0, 256),
        jcc("ae", "Lr5w_g_hi"),
        cmp_rr(1, 13),
        jcc("a", "Lr5w_sec"),
        shr_rcl(12),
        sub_rr(13, 1),
        mov_rm(7, 4, 72),
        shl_ri(0, 8),
        or_rr(7, 0),
        mov_mr32(14, 0, 7),
        add_ri(14, 4)
    );
    let a3 = xa_asm(
        xa_r5w_cc_upd(a2b, "Lr5w_m1_c0"),
        jmp("Lr5w_m1"),
        label("Lr5w_g_hi"),
        cmp_ri(0, 280),
        jcc("b", "Lr5w_match"),
        jmp("Lr5w_cchit")
    );
    let a3a = xa_asm(
        xa_r5w_lp_hdr(a3, "Lr5w_m2", "Lr5w_m2_g"),
        mov_rr(0, 12),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(2, 0, 0),
        cmp_ri(2, 0),
        jcc("e", "Lr5w_sec")
    );
    let a3b = xa_asm(
        xa_r5w_sec_resolve(a3a, 2, 12, None, "Lr5w_m2_g1"),
        mov_rr(1, 2),
        and_ri(1, 15),
        mov_rr(0, 2),
        shr_ri(0, 4),
        and_ri(0, 4095),
        cmp_ri(0, 256),
        jcc("ae", "Lr5w_g_hi"),
        mov_rr(8, 12),
        mov_rr(10, 13),
        shr_rcl(8),
        sub_rr(10, 1),
        shl_ri(0, 8),
        mov_rr(7, 0),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(6, 0, 4096),
        cmp_ri(6, 0),
        jcc("e", "Lr5w_sec")
    );
    let a3c = xa_asm(
        xa_r5w_sec_resolve(a3b, 6, 8, None, "Lr5w_m2_r1"),
        mov_rr(1, 6),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        and_ri(6, 16711680),
        or_rr(7, 6),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(6, 0, 8192),
        cmp_ri(6, 0),
        jcc("e", "Lr5w_sec")
    );
    let a3d = xa_asm(
        xa_r5w_sec_resolve(a3c, 6, 8, true, "Lr5w_m2_b1"),
        mov_rr(1, 6),
        shr_ri(1, 8),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        and_ri(6, 255),
        or_rr(7, 6),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(6, 0, 12288),
        cmp_ri(6, 0),
        jcc("e", "Lr5w_sec")
    );
    let a3e = xa_asm(
        xa_r5w_sec_resolve(a3d, 6, 8, None, "Lr5w_m2_a1"),
        mov_rr(1, 6),
        and_ri(1, 15),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        and_ri(6, -16777216),
        or_rr(7, 6),
        mov_rr(12, 8),
        mov_rr(13, 10),
        mov_mr32(14, 0, 7),
        add_ri(14, 4)
    );
    let a4 = xa_asm(
        xa_r5w_cc_upd(a3e, "Lr5w_m2_c0"),
        jmp("Lr5w_m2"),
        label("Lr5w_cchit"),
        sub_ri(0, 280),
        mov_rm(6, 4, 56),
        cmp_rr(0, 6),
        jcc("ae", "Lr5w_sec"),
        cmp_rr(1, 13),
        jcc("a", "Lr5w_sec"),
        shr_rcl(12),
        sub_rr(13, 1),
        shl_ri(0, 2),
        mov_rm(6, 4, 40),
        add_rr(6, 0),
        mov_rm32(7, 6, 0),
        mov_mr32(14, 0, 7),
        add_ri(14, 4)
    );
    let a5 = xa_asm(xa_r5w_cc_upd(a4, "Lr5w_cc_c0"), jmp("Lr5w_reenter"));
    a5
}

/// Emit VP8L inline LZ77 match decode (length prefix + 10-bit D at +16384 with inline secondary + 2D dmap) and SIMD/RLE copy.
// local
fn xa_r5w_match_onto(acc: Val) -> Val {
    let a0a = xa_asm(
        acc,
        label("Lr5w_match"),
        mov_rr(8, 12),
        mov_rr(10, 13),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        sub_ri(0, 256),
        cmp_ri(0, 4),
        jcc("ae", "Lr5w_ml_ex"),
        add_ri(0, 1),
        mov_rr(9, 0),
        jmp("Lr5w_ml_dn"),
        label("Lr5w_ml_ex"),
        mov_rr(1, 0),
        sub_ri(1, 2),
        shr_ri(1, 1),
        mov_rr(9, 0),
        and_ri(9, 1),
        add_ri(9, 2),
        shl_rcl(9),
        mov_ri(6, 1),
        shl_rcl(6),
        sub_ri(6, 1),
        and_rr(6, 8),
        add_rr(9, 6),
        add_ri(9, 1),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        label("Lr5w_ml_dn"),
        cmp_ri(10, 33),
        jcc("l", "Lr5w_sec"),
        mov_rr(0, 8),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(2, 0, 16384),
        cmp_ri(2, 0),
        jcc("e", "Lr5w_sec")
    );
    let a0 = xa_asm(
        xa_r5w_sec_resolve(a0a, 2, 8, None, "Lr5w_md_s1"),
        mov_rr(1, 2),
        and_ri(1, 15),
        mov_rr(0, 2),
        shr_ri(0, 4),
        and_ri(0, 63),
        cmp_ri(0, 40),
        jcc("ae", "Lr5w_sec"),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        cmp_ri(0, 4),
        jcc("ae", "Lr5w_md_ex"),
        add_ri(0, 1),
        mov_rr(2, 0),
        jmp("Lr5w_md_dn"),
        label("Lr5w_md_ex"),
        mov_rr(1, 0),
        sub_ri(1, 2),
        shr_ri(1, 1),
        mov_rr(2, 0),
        and_ri(2, 1),
        add_ri(2, 2),
        shl_rcl(2),
        mov_ri(6, 1),
        shl_rcl(6),
        sub_ri(6, 1),
        and_rr(6, 8),
        add_rr(2, 6),
        add_ri(2, 1),
        shr_rcl(8),
        sub_rr(10, 1),
        jcc("l", "Lr5w_sec"),
        label("Lr5w_md_dn"),
        cmp_ri(2, 120),
        jcc("a", "Lr5w_md_lin"),
        sub_ri(2, 1),
        mov_rm(11, 4, 88),
        add_rr(2, 11),
        movzx_rm8(6, 2, 0),
        mov_rr(0, 6),
        shr_ri(0, 4),
        mov_rm(11, 4, 64),
        imul_rr(0, 11),
        mov_ri(2, 8),
        and_ri(6, 15),
        sub_rr(2, 6),
        add_rr(2, 0),
        cmp_ri(2, 1),
        jcc("ge", "Lr5w_md_chk"),
        mov_ri(2, 1),
        jmp("Lr5w_md_chk"),
        label("Lr5w_md_lin"),
        sub_ri(2, 120),
        label("Lr5w_md_chk"),
        mov_rr(6, 2),
        shl_ri(6, 2),
        mov_rr(0, 14),
        sub_rr(0, 5),
        cmp_rr(6, 0),
        jcc("a", "Lr5w_badref"),
        mov_rr(11, 9),
        shl_ri(11, 2),
        mov_rm(0, 4, 32),
        sub_rr(0, 14),
        cmp_rr(11, 0),
        jcc("a", "Lr5w_badref"),
        mov_rr(12, 8),
        mov_rr(13, 10),
        mov_rr(8, 14),
        sub_rr(8, 6),
        cmp_ri(2, 1),
        jcc("ne", "Lr5w_mc_gen"),
        mov_rm32(7, 8, 0),
        mov_rr(0, 7),
        shl_ri(0, 32),
        or_rr(0, 7),
        movq_xr(0, 0)
    );
    let a0b = xa_asm(
        xa_r4x_raw(a0, vec![102, 15, 108, 192]),
        label("Lr5w_mrle4"),
        cmp_ri(9, 4),
        jcc("b", "Lr5w_mrle1"),
        movdqu_mx(14, 0, 0),
        add_ri(14, 16),
        sub_ri(9, 4),
        jmp("Lr5w_mrle4"),
        label("Lr5w_mrle1"),
        cmp_ri(9, 0),
        jcc("e", "Lr5w_mrle_cc"),
        mov_mr32(14, 0, 7),
        add_ri(14, 4),
        sub_ri(9, 1),
        jmp("Lr5w_mrle1"),
        label("Lr5w_mrle_cc")
    );
    let a1 = xa_asm(
        xa_r5w_cc_upd(a0b, "Lr5w_mrle_dn"),
        jmp("Lr5w_reenter"),
        label("Lr5w_mc_gen"),
        mov_rm(0, 4, 56),
        cmp_ri(0, 0),
        jcc("ne", "Lr5w_mc_cc"),
        cmp_ri(2, 4),
        jcc("b", "Lr5w_mc_nc1"),
        label("Lr5w_mc_nc4"),
        cmp_ri(9, 4),
        jcc("b", "Lr5w_mc_nc1"),
        movdqu_xm(0, 8, 0),
        movdqu_mx(14, 0, 0),
        add_ri(8, 16),
        add_ri(14, 16),
        sub_ri(9, 4),
        jmp("Lr5w_mc_nc4"),
        label("Lr5w_mc_nc1"),
        cmp_ri(9, 0),
        jcc("e", "Lr5w_reenter"),
        mov_rm32(7, 8, 0),
        mov_mr32(14, 0, 7),
        add_ri(8, 4),
        add_ri(14, 4),
        sub_ri(9, 1),
        jmp("Lr5w_mc_nc1"),
        label("Lr5w_mc_cc"),
        cmp_ri(9, 0),
        jcc("e", "Lr5w_reenter"),
        mov_rm32(7, 8, 0),
        mov_mr32(14, 0, 7),
        add_ri(8, 4),
        add_ri(14, 4),
        sub_ri(9, 1)
    );
    let a2 = xa_asm(
        xa_r4x_raw(a1, vec![105, 199, 189, 167, 53, 30]),
        mov_rm(1, 4, 48),
        shr_rcl(0),
        shl_ri(0, 2),
        mov_rm(11, 4, 40),
        add_rr(11, 0),
        mov_mr32(11, 0, 7),
        jmp("Lr5w_mc_cc")
    );
    a2
}

/// Emit `Lr5w_vp8l_dec` whole-image outer tile driver (flt=15, bpp=3; r11 = send).
/// Frame (192B): [rsp+160]=sec_ptr, [rsp+168]=sec_len (u32 slots), vtabs stride = 20480B (5*4096).
pub fn xa_r5x_vp8l_dec_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5w_vp8l_dec"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 192),
        mov_rr(5, 6),
        mov_mr(4, 88, 1),
        mov_mr(4, 8, 2),
        mov_rr(0, 11),
        add_rr(0, 2),
        sub_ri(0, 16),
        mov_mr(4, 16, 0),
        add_rr(8, 5),
        mov_mr(4, 0, 8),
        mov_rm32(0, 1, 120),
        mov_mr(4, 128, 0),
        mov_rm32(6, 1, 124),
        add_rr(6, 1),
        mov_mr(4, 104, 6),
        mov_rm(7, 8, 72),
        mov_rr(6, 7),
        shl_ri(6, 32),
        shr_ri(6, 32),
        add_rr(6, 1),
        mov_mr(4, 96, 6),
        shr_ri(7, 32),
        mov_mr(4, 168, 7),
        mov_rr(7, 0),
        shl_ri(7, 2),
        add_rr(7, 0),
        shl_ri(7, 12),
        add_rr(7, 6),
        mov_mr(4, 160, 7),
        mov_rm(10, 8, 0),
        mov_rm(14, 8, 8),
        shl_ri(14, 2),
        add_rr(14, 5),
        mov_rm(0, 8, 16),
        mov_mr(4, 136, 0),
        mov_rm(0, 8, 24),
        mov_mr(4, 144, 0),
        mov_rm(0, 8, 32),
        shl_ri(0, 2),
        add_rr(0, 5),
        mov_mr(4, 32, 0),
        mov_mr(4, 40, 0),
        mov_rm(1, 8, 40),
        cmp_ri(1, 0),
        jcc("e", "Lr5w_nocc"),
        mov_ri(0, 32),
        sub_rr(0, 1),
        mov_mr(4, 48, 0),
        mov_ri(0, 1),
        shl_rcl(0),
        mov_mr(4, 56, 0),
        jmp("Lr5w_ccok"),
        label("Lr5w_nocc"),
        xor_rr(0, 0),
        mov_mr(4, 48, 0),
        mov_mr(4, 56, 0),
        label("Lr5w_ccok"),
        mov_rm(0, 8, 48),
        mov_mr(4, 64, 0),
        mov_rm(0, 8, 56),
        mov_mr(4, 112, 0),
        mov_rm(0, 8, 64),
        mov_mr(4, 120, 0),
        mov_rr(3, 10),
        shr_ri(3, 3),
        add_rr(3, 2),
        xor_rr(12, 12),
        xor_rr(13, 13),
        mov_rr(1, 10),
        and_ri(1, 7),
        cmp_ri(1, 0),
        jcc("e", "Lr5w_tile_sel"),
        movzx_rm8(12, 3, 0),
        shr_rcl(12),
        mov_ri(13, 8),
        sub_rr(13, 1),
        add_ri(3, 1),
        jmp("Lr5w_tile_sel"),
        label("Lr5w_next_tile"),
        mov_rm(0, 4, 32),
        cmp_rr(14, 0),
        jcc("ae", "Lr5w_plain"),
        mov_rr(0, 14),
        mov_rm(6, 4, 152),
        sub_rr(0, 6),
        shr_ri(0, 2),
        mov_rm(6, 4, 136),
        add_rr(0, 6),
        mov_rm(7, 4, 64),
        cmp_rr(0, 7),
        jcc("b", "Lr5w_xy_s"),
        xor_rr(2, 2),
        div_r(7),
        mov_rm(6, 4, 144),
        add_rr(6, 0),
        mov_mr(4, 144, 6),
        mov_mr(4, 136, 2),
        jmp("Lr5w_tile_sel"),
        label("Lr5w_xy_s"),
        mov_mr(4, 136, 0),
        label("Lr5w_tile_sel"),
        mov_rm(0, 4, 32),
        cmp_rr(14, 0),
        jcc("ae", "Lr5w_plain"),
        mov_mr(4, 152, 14),
        mov_rm(1, 4, 112),
        cmp_ri(1, 0),
        jcc("ne", "Lr5w_ts_meta"),
        mov_mr(4, 24, 0),
        xor_rr(0, 0),
        jmp("Lr5w_ts_gid"),
        label("Lr5w_ts_meta"),
        mov_rm(6, 4, 144),
        shr_rcl(6),
        mov_rm(7, 4, 120),
        imul_rr(6, 7),
        mov_rm(7, 4, 136),
        shr_rcl(7),
        mov_rr(8, 6),
        add_rr(8, 7),
        shl_ri(8, 2),
        mov_rm(9, 4, 104),
        add_rr(8, 9),
        mov_rm32(0, 8, 0),
        mov_rm(10, 4, 64),
        mov_rr(11, 7),
        add_ri(11, 1),
        label("Lr5w_ts_coal"),
        mov_rr(2, 11),
        shl_rcl(2),
        cmp_rr(2, 10),
        jcc("ae", "Lr5w_ts_cap"),
        add_ri(8, 4),
        mov_rm32(6, 8, 0),
        cmp_rr(6, 0),
        jcc("ne", "Lr5w_ts_end"),
        add_ri(11, 1),
        jmp("Lr5w_ts_coal"),
        label("Lr5w_ts_cap"),
        mov_rr(2, 10),
        label("Lr5w_ts_end"),
        mov_rm(6, 4, 136),
        sub_rr(2, 6),
        shl_ri(2, 2),
        add_rr(2, 14),
        mov_rm(6, 4, 32),
        cmp_rr(2, 6),
        jcc("be", "Lr5w_ts_te"),
        mov_rr(2, 6),
        label("Lr5w_ts_te"),
        mov_mr(4, 24, 2),
        label("Lr5w_ts_gid"),
        mov_rm(6, 4, 128),
        cmp_rr(0, 6),
        jcc("ae", "Lr5w_sec"),
        mov_rr(15, 0),
        shl_ri(15, 2),
        add_rr(15, 0),
        shl_ri(15, 12),
        mov_rm(6, 4, 96),
        add_rr(15, 6),
        shl_ri(0, 3),
        mov_rm(6, 4, 88),
        add_rr(0, 6),
        mov_rm32(6, 0, 128),
        mov_mr(4, 80, 6),
        mov_rm32(7, 0, 132),
        mov_mr(4, 72, 7),
        label("Lr5w_reenter"),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", "Lr5w_m0"),
        cmp_ri(0, 1),
        jcc("e", "Lr5w_m1"),
        jmp("Lr5w_m2")
    );
    let a1 = xa_r5w_match_onto(xa_r5w_modes_onto(a0));
    let a2 = xa_asm(
        a1,
        label("Lr5w_plain"),
        mov_ri(7, 1),
        jmp("Lr5w_fin"),
        label("Lr5w_sec"),
        mov_ri(7, 2),
        jmp("Lr5w_fin"),
        label("Lr5w_badref"),
        mov_ri(7, -10),
        label("Lr5w_fin"),
        mov_rr(0, 14),
        mov_rm(6, 4, 152),
        sub_rr(0, 6),
        shr_ri(0, 2),
        mov_rm(6, 4, 136),
        add_rr(0, 6),
        mov_rm(11, 4, 64),
        cmp_rr(0, 11),
        jcc("b", "Lr5w_fxy"),
        xor_rr(2, 2),
        div_r(11),
        mov_rm(6, 4, 144),
        add_rr(6, 0),
        mov_mr(4, 144, 6),
        mov_rr(0, 2),
        label("Lr5w_fxy"),
        mov_mr(4, 136, 0),
        mov_rm(8, 4, 0),
        mov_rm(2, 4, 8),
        sub_rr(3, 2),
        shl_ri(3, 3),
        sub_rr(3, 13),
        mov_mr(8, 0, 3),
        sub_rr(14, 5),
        shr_ri(14, 2),
        mov_mr(8, 8, 14),
        mov_rm(0, 4, 136),
        mov_mr(8, 16, 0),
        mov_rm(0, 4, 144),
        mov_mr(8, 24, 0),
        mov_mr(8, 72, 7),
        add_ri(4, 192),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a2
}

/// Inline 32-bit SWAR big-endian refill for progressive AC scans (r12=bb, r13=bc, rbx=src, rbp=src_safe_end).
// local
fn xa_r5p_ac_refill(acc: Val, lbl_ok: Val, lbl_sl: Val, lbl_lp: Val, lbl_ff: Val, lbl_dn: Val) -> Val {
    xa_asm(
        acc,
        cmp_ri(13, 31),
        jcc("ae", lbl_ok),
        cmp_rr(3, 5),
        jcc("a", lbl_sl),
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
        jcc("ne", lbl_sl),
        shl_ri(12, 32),
        or_rr(12, 0),
        add_ri(13, 32),
        add_ri(3, 4),
        jmp(lbl_ok),
        label(lbl_sl),
        mov_rm(2, 4, 40),
        label(lbl_lp),
        cmp_ri(13, 56),
        jcc("a", lbl_dn),
        cmp_rr(3, 2),
        jcc("ae", lbl_dn),
        movzx_rm8(0, 3, 0),
        add_ri(3, 1),
        cmp_ri(0, 255),
        jcc("ne", lbl_ff),
        cmp_rr(3, 2),
        jcc("ae", concat(lbl_dn, "_b")),
        movzx_rm8(6, 3, 0),
        cmp_ri(6, 0),
        jcc("ne", concat(lbl_dn, "_b")),
        add_ri(3, 1),
        label(lbl_ff),
        shl_ri(12, 8),
        or_rr(12, 0),
        add_ri(13, 8),
        jmp(lbl_lp),
        label(concat(lbl_dn, "_b")),
        sub_ri(3, 1),
        label(lbl_dn),
        label(lbl_ok)
    )
}

/// Inline 10-bit fast + 1..16-bit canonical slow AC Huffman decode from r15 ([0..4095]=10b fast, [4096..]=slow).
/// Returns sym (0..255) in rax(0), consumes bits from (r12, r13); jumps to Lr5jp_rb on error/EOF.
// local
fn xa_r5p_ac_huff(acc: Val, pfx: Val) -> Val {
    let a0 = xa_r5p_ac_refill(acc, concat(pfx, "_ok"), concat(pfx, "_sl"), concat(pfx, "_lp"), concat(pfx, "_ff"), concat(pfx, "_dn"));
    let a1 = xa_asm(
        a0,
        cmp_ri(13, 10),
        jcc("b", concat(pfx, "_sw")),
        mov_rr(1, 13),
        sub_ri(1, 10),
        mov_rr(0, 12),
        shr_rcl(0),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 15),
        mov_rm32(0, 0, 0),
        cmp_ri(0, 0),
        jcc("e", concat(pfx, "_sw")),
        mov_rr(1, 0),
        and_ri(1, 31),
        cmp_rr(1, 13),
        jcc("a", "Lr5jp_rb"),
        sub_rr(13, 1),
        shr_ri(0, 6),
        jmp(concat(pfx, "_gt")),
        label(concat(pfx, "_sw")),
        mov_ri(6, 1),
        label(concat(pfx, "_sp")),
        cmp_ri(6, 16),
        jcc("a", "Lr5jp_rb"),
        cmp_rr(6, 13),
        jcc("a", "Lr5jp_rb"),
        mov_rr(1, 13),
        sub_rr(1, 6),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(1, 6),
        mov_ri(2, 1),
        shl_rcl(2),
        sub_ri(2, 1),
        and_rr(0, 2),
        mov_rr(2, 6),
        sub_ri(2, 1),
        shl_ri(2, 2),
        add_rr(2, 15),
        mov_rm32(11, 2, 4096),
        movsx_rr(32, 11, 11),
        cmp_rr(0, 11),
        jcc("ge", concat(pfx, "_sn")),
        sub_rr(13, 6),
        mov_rm32(11, 2, 4160),
        movsx_rr(32, 11, 11),
        add_rr(0, 11),
        cmp_ri(0, 0),
        jcc("l", "Lr5jp_rb"),
        cmp_ri(0, 255),
        jcc("a", "Lr5jp_rb"),
        add_rr(0, 15),
        movzx_rm8(0, 0, 4224),
        jmp(concat(pfx, "_gt")),
        label(concat(pfx, "_sn")),
        add_ri(6, 1),
        jmp(concat(pfx, "_sp")),
        label(concat(pfx, "_gt"))
    );
    a1
}

/// Emit Progressive AC First (ah==0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+64]=al.
// local
fn xa_r5p_ac_first_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5jp_f0"),
        cmp_ri(14, 0),
        jcc("le", "Lr5jp_f0_go"),
        sub_ri(14, 1),
        jmp("Lr5jp_next"),
        label("Lr5jp_f0_go"),
        mov_rm(8, 4, 48),
        label("Lr5jp_f0_lp"),
        mov_rm(0, 4, 56),
        cmp_rr(8, 0),
        jcc("g", "Lr5jp_next")
    );
    let a1 = xa_r5p_ac_huff(a0, "Lr5jpf");
    let a2 = xa_asm(
        a1,
        mov_rr(9, 0),
        and_ri(9, 15),
        shr_ri(0, 4),
        cmp_ri(9, 0),
        jcc("ne", "Lr5jp_f0_nz"),
        cmp_ri(0, 15),
        jcc("ne", "Lr5jp_f0_eb"),
        add_ri(8, 16),
        mov_rm(6, 4, 56),
        cmp_rr(8, 6),
        jcc("g", "Lr5jp_rb"),
        jmp("Lr5jp_f0_lp"),
        label("Lr5jp_f0_eb"),
        cmp_ri(0, 0),
        jcc("e", "Lr5jp_next"),
        cmp_rr(0, 13),
        jcc("a", "Lr5jp_rb"),
        sub_rr(13, 0),
        mov_rr(1, 13),
        mov_rr(6, 12),
        shr_rcl(6),
        mov_rr(1, 0),
        mov_ri(11, 1),
        shl_rcl(11),
        mov_rr(14, 11),
        sub_ri(11, 1),
        and_rr(6, 11),
        add_rr(14, 6),
        sub_ri(14, 1),
        jmp("Lr5jp_next"),
        label("Lr5jp_f0_nz"),
        cmp_ri(9, 10),
        jcc("a", "Lr5jp_rb"),
        add_rr(8, 0),
        mov_rm(6, 4, 56),
        cmp_rr(8, 6),
        jcc("g", "Lr5jp_rb"),
        cmp_rr(9, 13),
        jcc("a", "Lr5jp_rb"),
        sub_rr(13, 9),
        mov_rr(1, 13),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(1, 9),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(0, 11),
        mov_rr(1, 9),
        sub_ri(1, 1),
        mov_ri(6, 1),
        shl_rcl(6),
        mov_rr(2, 0),
        sub_rr(2, 11),
        cmp_rr(0, 6),
        cmovcc("b", 0, 2),
        mov_rm(1, 4, 64),
        shl_rcl(0),
        mov_rr(11, 8),
        shl_ri(11, 1),
        add_rr(11, 7),
        mov_mr16(11, 0, 0),
        add_ri(8, 1),
        jmp("Lr5jp_f0_lp")
    );
    a2
}

/// Fast 1-bit refill for AC Refine loops: skips refill completely whenever r13 >= 1 (97% of all refine bits!).
// local
fn xa_r5p_ac_refill1(acc: Val, lbl_ok: Val, lbl_sl: Val, lbl_lp: Val, lbl_ff: Val, lbl_dn: Val) -> Val {
    xa_asm(
        acc,
        cmp_ri(13, 1),
        jcc("ae", lbl_ok),
        cmp_rr(3, 5),
        jcc("a", lbl_sl),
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
        jcc("ne", lbl_sl),
        shl_ri(12, 32),
        or_rr(12, 0),
        add_ri(13, 32),
        add_ri(3, 4),
        jmp(lbl_ok),
        label(lbl_sl),
        mov_rm(2, 4, 40),
        label(lbl_lp),
        cmp_ri(13, 56),
        jcc("a", lbl_dn),
        cmp_rr(3, 2),
        jcc("ae", lbl_dn),
        movzx_rm8(0, 3, 0),
        add_ri(3, 1),
        cmp_ri(0, 255),
        jcc("ne", lbl_ff),
        cmp_rr(3, 2),
        jcc("ae", concat(lbl_dn, "_b")),
        movzx_rm8(6, 3, 0),
        cmp_ri(6, 0),
        jcc("ne", concat(lbl_dn, "_b")),
        add_ri(3, 1),
        label(lbl_ff),
        shl_ri(12, 8),
        or_rr(12, 0),
        add_ri(13, 8),
        jmp(lbl_lp),
        label(concat(lbl_dn, "_b")),
        sub_ri(3, 1),
        label(lbl_dn),
        label(lbl_ok)
    )
}

/// Emit Progressive AC Refine (ah>0) block body: r7(rdi)=bptr, r14=eb, [rsp+48]=ss, [rsp+56]=se, [rsp+72]=p1v, [rsp+80]=m1v.
/// Preserves snapshot of block coeffs in [rsp+192..319] lazily (skipped on all-zero EOBRUN blocks for +15ms win!).
// local
fn xa_r5p_ac_ref_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5jp_r0"),
        mov_rm(8, 4, 48),
        cmp_ri(14, 0),
        jcc("g", "Lr5jp_r_tail_nosnap"),
        movdqu_xm(0, 7, 0),
        movdqu_xm(1, 7, 16),
        movdqu_xm(2, 7, 32),
        movdqu_xm(3, 7, 48),
        movdqu_mx(4, 192, 0),
        movdqu_mx(4, 208, 1),
        movdqu_mx(4, 224, 2),
        movdqu_mx(4, 240, 3),
        movdqu_xm(0, 7, 64),
        movdqu_xm(1, 7, 80),
        movdqu_xm(2, 7, 96),
        movdqu_xm(3, 7, 112),
        movdqu_mx(4, 256, 0),
        movdqu_mx(4, 272, 1),
        movdqu_mx(4, 288, 2),
        movdqu_mx(4, 304, 3),
        label("Lr5jp_r_lp"),
        mov_rm(0, 4, 56),
        cmp_rr(8, 0),
        jcc("g", "Lr5jp_next")
    );
    let a1 = xa_r5p_ac_huff(a0, "Lr5jpr");
    let a2 = xa_asm(
        a1,
        mov_rr(9, 0),
        and_ri(9, 15),
        shr_ri(0, 4),
        cmp_ri(9, 1),
        jcc("a", "Lr5jp_rb_r"),
        cmp_ri(9, 0),
        jcc("e", "Lr5jp_r_sz0"),
        cmp_ri(13, 1),
        jcc("b", "Lr5jp_rb_r"),
        sub_ri(13, 1),
        mov_rr(1, 13),
        mov_rr(6, 12),
        shr_rcl(6),
        and_ri(6, 1),
        mov_rm(11, 4, 72),
        mov_rm(2, 4, 80),
        cmp_ri(6, 0),
        cmovcc("e", 11, 2),
        mov_mr(4, 88, 11),
        mov_rr(9, 0),
        mov_ri(10, 1),
        jmp("Lr5jp_r_sc"),
        label("Lr5jp_r_sz0"),
        cmp_ri(0, 15),
        jcc("ne", "Lr5jp_r_eb"),
        mov_ri(9, 15),
        xor_rr(10, 10),
        jmp("Lr5jp_r_sc"),
        label("Lr5jp_r_eb"),
        cmp_ri(0, 0),
        jcc("ne", "Lr5jp_r_ebr"),
        mov_ri(14, 1),
        jmp("Lr5jp_r_tail"),
        label("Lr5jp_r_ebr"),
        cmp_rr(0, 13),
        jcc("a", "Lr5jp_rb_r"),
        sub_rr(13, 0),
        mov_rr(1, 13),
        mov_rr(6, 12),
        shr_rcl(6),
        mov_rr(1, 0),
        mov_ri(11, 1),
        shl_rcl(11),
        mov_rr(14, 11),
        sub_ri(11, 1),
        and_rr(6, 11),
        add_rr(14, 6),
        jmp("Lr5jp_r_tail"),
        label("Lr5jp_r_sc"),
        mov_rm(0, 4, 56),
        cmp_rr(8, 0),
        jcc("g", "Lr5jp_rb_r"),
        mov_rr(11, 8),
        shl_ri(11, 1),
        add_rr(11, 7)
    );
    let a3 = xa_asm(xa_r4x_raw(a2, vec![73, 15, 191, 3]), cmp_ri(0, 0), jcc("e", "Lr5jp_r_z"));
    let a4 = xa_r5p_ac_refill1(a3, "Lr5jrs_ok", "Lr5jrs_sl", "Lr5jrs_lp", "Lr5jrs_ff", "Lr5jrs_dn");
    let a5 = xa_asm(
        a4,
        cmp_ri(13, 1),
        jcc("b", "Lr5jp_rb_r"),
        sub_ri(13, 1),
        mov_rr(1, 13),
        mov_rr(6, 12),
        shr_rcl(6),
        and_ri(6, 1),
        mov_rr(11, 8),
        shl_ri(11, 1),
        add_rr(11, 7)
    );
    let a6 = xa_asm(
        xa_r4x_raw(a5, vec![73, 15, 191, 3]),
        mov_rm(2, 4, 72),
        mov_rm(1, 4, 80),
        cmp_ri(0, 0),
        cmovcc("l", 2, 1),
        xor_rr(1, 1),
        cmp_ri(6, 0),
        cmovcc("e", 2, 1),
        add_rr(0, 2),
        mov_mr16(11, 0, 0),
        add_ri(8, 1),
        jmp("Lr5jp_r_sc"),
        label("Lr5jp_r_z"),
        cmp_ri(9, 0),
        jcc("e", "Lr5jp_r_zd"),
        sub_ri(9, 1),
        add_ri(8, 1),
        jmp("Lr5jp_r_sc"),
        label("Lr5jp_r_zd"),
        cmp_ri(10, 0),
        jcc("e", "Lr5jp_r_zrl"),
        mov_rm(0, 4, 88),
        mov_mr16(11, 0, 0),
        label("Lr5jp_r_zrl"),
        add_ri(8, 1),
        jmp("Lr5jp_r_lp"),
        label("Lr5jp_r_tail_nosnap"),
        mov_ri(10, 1),
        jmp("Lr5jp_r_tgo"),
        label("Lr5jp_r_tail"),
        xor_rr(10, 10),
        label("Lr5jp_r_tgo"),
        mov_rm(6, 4, 56),
        cmp_rr(8, 6),
        jcc("g", "Lr5jp_r_tdn"),
        pxor_xx(7, 7),
        movdqu_xm(0, 7, 0),
        movdqu_xm(1, 7, 16),
        movdqu_xm(2, 7, 32),
        movdqu_xm(3, 7, 48)
    );
    let a6b = xa_asm(
        xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(a6, 117, 0, 7), 117, 1, 7), 117, 2, 7), 117, 3, 7), 99, 0, 1), 99, 2, 3), 215, 0, 0),
        xor_ri(0, 65535),
        and_ri(0, 65535),
        mov_rr(9, 0)
    );
    let a6c = xa_asm(
        xa_r4x_sse2(a6b, 215, 2, 2),
        xor_ri(2, 65535),
        and_ri(2, 65535),
        shl_ri(2, 16),
        or_rr(9, 2),
        movdqu_xm(0, 7, 64),
        movdqu_xm(1, 7, 80),
        movdqu_xm(2, 7, 96),
        movdqu_xm(3, 7, 112)
    );
    let a6d = xa_asm(
        xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(a6c, 117, 0, 7), 117, 1, 7), 117, 2, 7), 117, 3, 7), 99, 0, 1), 99, 2, 3), 215, 0, 0),
        xor_ri(0, 65535),
        and_ri(0, 65535),
        shl_ri(0, 32),
        or_rr(9, 0)
    );
    let a7 = xa_asm(
        xa_r4x_sse2(a6d, 215, 2, 2),
        xor_ri(2, 65535),
        and_ri(2, 65535),
        shl_ri(2, 48),
        or_rr(9, 2),
        mov_ri(1, 63),
        sub_rr(1, 6),
        shl_rcl(9),
        shr_rcl(9),
        mov_rr(1, 8),
        shr_rcl(9),
        shl_rcl(9),
        cmp_ri(9, 0),
        jcc("e", "Lr5jp_r_tdn"),
        cmp_ri(10, 0),
        jcc("e", "Lr5jp_rt_lp"),
        movdqu_xm(0, 7, 0),
        movdqu_xm(1, 7, 16),
        movdqu_xm(2, 7, 32),
        movdqu_xm(3, 7, 48),
        movdqu_mx(4, 192, 0),
        movdqu_mx(4, 208, 1),
        movdqu_mx(4, 224, 2),
        movdqu_mx(4, 240, 3),
        movdqu_xm(0, 7, 64),
        movdqu_xm(1, 7, 80),
        movdqu_xm(2, 7, 96),
        movdqu_xm(3, 7, 112),
        movdqu_mx(4, 256, 0),
        movdqu_mx(4, 272, 1),
        movdqu_mx(4, 288, 2),
        movdqu_mx(4, 304, 3),
        label("Lr5jp_rt_lp"),
        cmp_ri(9, 0),
        jcc("e", "Lr5jp_r_tdn")
    );
    let a7b = xa_asm(xa_r4x_raw(a7, vec![77, 15, 188, 193]), mov_rr(11, 9), sub_ri(11, 1), and_rr(9, 11));
    let a8 = xa_r5p_ac_refill1(a7b, "Lr5jrt_ok", "Lr5jrt_sl", "Lr5jrt_lp", "Lr5jrt_ff", "Lr5jrt_dn");
    let a9 = xa_asm(
        a8,
        cmp_ri(13, 1),
        jcc("b", "Lr5jp_rb_r"),
        sub_ri(13, 1),
        mov_rr(1, 13),
        mov_rr(6, 12),
        shr_rcl(6),
        and_ri(6, 1),
        mov_rr(11, 8),
        shl_ri(11, 1),
        add_rr(11, 7)
    );
    let a10 = xa_asm(
        xa_r4x_raw(a9, vec![73, 15, 191, 3]),
        mov_rm(2, 4, 72),
        mov_rm(1, 4, 80),
        cmp_ri(0, 0),
        cmovcc("l", 2, 1),
        xor_rr(1, 1),
        cmp_ri(6, 0),
        cmovcc("e", 2, 1),
        add_rr(0, 2),
        mov_mr16(11, 0, 0),
        jmp("Lr5jp_rt_lp"),
        label("Lr5jp_r_tdn"),
        sub_ri(14, 1),
        jmp("Lr5jp_next"),
        label("Lr5jp_rb_r"),
        movdqu_xm(0, 4, 192),
        movdqu_xm(1, 4, 208),
        movdqu_xm(2, 4, 224),
        movdqu_xm(3, 4, 240),
        movdqu_mx(7, 0, 0),
        movdqu_mx(7, 16, 1),
        movdqu_mx(7, 32, 2),
        movdqu_mx(7, 48, 3),
        movdqu_xm(0, 4, 256),
        movdqu_xm(1, 4, 272),
        movdqu_xm(2, 4, 288),
        movdqu_xm(3, 4, 304),
        movdqu_mx(7, 64, 0),
        movdqu_mx(7, 80, 1),
        movdqu_mx(7, 96, 2),
        movdqu_mx(7, 112, 3),
        jmp("Lr5jp_rb")
    );
    a10
}

/// Emit `Lr5j_prog_ac` (dispatched via flt=15, bpp=6 mode0=AC-first / bpp=7 mode1=AC-refine; r11 = send).
/// Frame (336B): [0]=dp, [8]=s_base, [16]=st_ptr, [24]=mode, [32]=nblks, [40]=s_end, [48]=ss, [56]=se, [64]=al,
/// [72]=p1v, [80]=m1v, [88]=nv, [96]=bw, [104]=cbw, [112]=blk, [120]=bx, [128]=by, [136..167]=snap(src,bb,bc,eb).
pub fn xa_r5x_jpeg_prog_ac_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5j_prog_ac"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 336),
        mov_mr(4, 0, 6),
        mov_mr(4, 8, 2),
        mov_rr(15, 1),
        sub_ri(9, 6),
        mov_mr(4, 24, 9),
        mov_rr(0, 11),
        add_rr(0, 2),
        mov_mr(4, 40, 0),
        mov_rr(5, 0),
        sub_ri(5, 4),
        add_rr(8, 6),
        mov_mr(4, 16, 8),
        mov_rm(3, 8, 0),
        add_rr(3, 2),
        mov_rm(12, 8, 8),
        mov_rm(13, 8, 16),
        mov_rm(0, 8, 24),
        mov_mr(4, 112, 0),
        mov_rm(1, 8, 32),
        mov_mr(4, 32, 1),
        mov_rm(14, 8, 40),
        mov_rm(6, 8, 48),
        mov_rr(7, 6),
        and_ri(7, 63),
        mov_mr(4, 48, 7),
        mov_rr(7, 6),
        shr_ri(7, 8),
        and_ri(7, 63),
        mov_mr(4, 56, 7),
        mov_rr(1, 6),
        shr_ri(1, 16),
        and_ri(1, 15),
        mov_mr(4, 64, 1),
        mov_ri(7, 1),
        shl_rcl(7),
        mov_mr(4, 72, 7),
        neg_r(7),
        mov_mr(4, 80, 7),
        mov_rr(7, 6),
        shr_ri(7, 24),
        and_ri(7, 65535),
        mov_mr(4, 96, 7),
        mov_rr(7, 6),
        shr_ri(7, 40),
        and_ri(7, 65535),
        mov_mr(4, 104, 7),
        xor_rr(2, 2),
        div_r(7),
        mov_mr(4, 128, 0),
        mov_mr(4, 120, 2),
        label("Lr5jp_blp"),
        mov_rm(0, 4, 112),
        mov_rm(1, 4, 32),
        cmp_rr(0, 1),
        jcc("ae", "Lr5jp_ok"),
        mov_mr(4, 136, 3),
        mov_mr(4, 144, 12),
        mov_mr(4, 152, 13),
        mov_mr(4, 160, 14),
        mov_rm(7, 4, 128),
        mov_rm(6, 4, 96),
        imul_rr(7, 6),
        mov_rm(6, 4, 120),
        add_rr(7, 6),
        shl_ri(7, 7),
        mov_rm(6, 4, 0),
        add_rr(7, 6),
        mov_rm(0, 4, 24),
        cmp_ri(0, 0),
        jcc("e", "Lr5jp_f0"),
        jmp("Lr5jp_r0")
    );
    let a1 = xa_r5p_ac_ref_onto(xa_r5p_ac_first_onto(a0));
    let a2 = xa_asm(
        a1,
        label("Lr5jp_next"),
        mov_rm(0, 4, 112),
        add_ri(0, 1),
        mov_mr(4, 112, 0),
        mov_rm(0, 4, 120),
        add_ri(0, 1),
        mov_rm(1, 4, 104),
        cmp_rr(0, 1),
        jcc("b", "Lr5jp_bxok"),
        xor_rr(0, 0),
        mov_rm(1, 4, 128),
        add_ri(1, 1),
        mov_mr(4, 128, 1),
        label("Lr5jp_bxok"),
        mov_mr(4, 120, 0),
        jmp("Lr5jp_blp"),
        label("Lr5jp_rb"),
        mov_rm(3, 4, 136),
        mov_rm(12, 4, 144),
        mov_rm(13, 4, 152),
        mov_rm(14, 4, 160),
        mov_ri(7, 2),
        jmp("Lr5jp_fin"),
        label("Lr5jp_ok"),
        mov_ri(7, 1),
        label("Lr5jp_fin"),
        mov_rm(8, 4, 16),
        mov_rm(2, 4, 8),
        sub_rr(3, 2),
        mov_mr(8, 0, 3),
        mov_mr(8, 8, 12),
        mov_mr(8, 16, 13),
        mov_rm(0, 4, 112),
        mov_mr(8, 24, 0),
        mov_mr(8, 40, 14),
        mov_mr(8, 56, 7),
        add_ri(4, 336),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a2
}

/// Zero-loop, zero-branch, zero-scratch exact 32-bit SSE2 WHT4x4 on [rsp+128..159] (s16[16]) for Lr5v_vp8_res.
// local
fn xa_r5f_wht_onto(acc: Val) -> Val {
    let bf = (|a| {
        xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(
            xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(a, movdqa_xx(4, 0), movdqa_xx(5, 1)), 254, 4, 3), 250, 0, 3), 254, 5, 2), 250, 1, 2),
            movdqa_xx(2, 4),
            movdqa_xx(3, 0)
        ), 250, 2, 5), 254, 4, 5), 250, 3, 1), 254, 0, 1)
    });
    let tr4d = (|a| {
        xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(
            xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(a, movdqa_xx(5, 4), movdqa_xx(6, 2), movdqa_xx(7, 2)), 98, 5, 0), 106, 4, 0), 98, 6, 3), 106, 7, 3),
            movdqa_xx(0, 5),
            movdqa_xx(1, 5),
            movdqa_xx(2, 4),
            movdqa_xx(3, 4)
        ), 108, 0, 6), 109, 1, 6), 108, 2, 7), 109, 3, 7)
    });
    let a0 = xa_r4x_raw(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(acc, movdqu_xm(0, 4, 128), movdqu_xm(2, 4, 144), movdqa_xx(1, 0), movdqa_xx(3, 2)), 97, 0, 0), 105, 1, 1), 97, 2, 2), 105, 3, 3), vec![102, 15, 114, 224, 16, 102, 15, 114, 225, 16, 102, 15, 114, 226, 16, 102, 15, 114, 227, 16]);
    let a1 = tr4d(bf(a0));
    let a2 = xa_r4x_raw(bf(xa_r4x_sse2(xa_asm(a1, mov_ri(0, 3), movq_xr(5, 0), pshufd_xxi(5, 5, 0)), 254, 0, 5)), vec![102, 15, 114, 228, 3, 102, 15, 114, 224, 3, 102, 15, 114, 226, 3, 102, 15, 114, 227, 3]);
    let a3 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_raw(tr4d(a2), vec![
        102,
        15,
        114,
        240,
        16,
        102,
        15,
        114,
        241,
        16,
        102,
        15,
        114,
        242,
        16,
        102,
        15,
        114,
        243,
        16,
        102,
        15,
        114,
        224,
        16,
        102,
        15,
        114,
        225,
        16,
        102,
        15,
        114,
        226,
        16,
        102,
        15,
        114,
        227,
        16
    ]), 107, 0, 1), 107, 2, 3);
    let a4 = xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_asm(a3, movdqu_mx(4, 128, 0), movdqu_mx(4, 144, 2)), 235, 0, 2), 116, 0, 11), 215, 0, 0);
    xa_asm(
        a4,
        mov_rm(2, 4, 312),
        mov_rr(6, 2),
        or_ri(6, 2),
        cmp_ri(0, 65535),
        cmovcc("ne", 2, 6),
        mov_mr(4, 312, 2),
        jmp("Lr5vf_ystart")
    )
}

/// Emit Y/U/V per-MB fused recon+token-decode loop body for Lr5v_vp8_res (32B L1D-hot coeffs at [rsp+928..1695]).
/// r6 packs (bidx | (nzb << 8) | (first_k << 16)) & r5 advances +32/block (0 [rsp+56]/[rsp+72]/[rsp+288] traffic!).
// local
fn xa_r5f_mb_body_onto(acc: Val) -> Val {
    xa_asm(
        xa_r4x_raw(xa_asm(
            xa_r4x_raw(xa_asm(
                xa_r5v_norm_b0(xa_asm(
                    xa_r4x_raw(xa_asm(
                        acc,
                        label("Lr5vf_ystart"),
                        mov_rm(7, 4, 280),
                        mov_rm(0, 4, 304),
                        mov_ri(6, 65536),
                        mov_rr(10, 15),
                        cmp_ri(0, 0),
                        jcc("e", "Lr5vf_ysa"),
                        xor_rr(6, 6),
                        add_ri(10, 792),
                        label("Lr5vf_ysa"),
                        movzx_rm16(1, 7, 0),
                        mov_mr(4, 88, 1),
                        movzx_rm16(1, 7, 2),
                        mov_mr(4, 96, 1),
                        mov_rr(5, 4),
                        add_ri(5, 928),
                        label("Lr5vf_blp"),
                        mov_rr(0, 6),
                        and_ri(0, 31),
                        cmp_ri(0, 24),
                        jcc("ae", "Lr5vf_recon"),
                        cmp_ri(0, 16),
                        jcc("ne", "Lr5vf_bctx"),
                        mov_rm(7, 4, 280),
                        mov_ri(6, 16),
                        mov_rr(10, 15),
                        add_ri(10, 528),
                        movzx_rm16(1, 7, 8),
                        mov_mr(4, 88, 1),
                        movzx_rm16(1, 7, 10),
                        mov_mr(4, 96, 1),
                        label("Lr5vf_bctx"),
                        mov_rr(2, 0),
                        add_rr(2, 15),
                        movzx_rm8(2, 2, 1344),
                        and_ri(6, 65567),
                        mov_rr(7, 2),
                        shl_ri(7, 8),
                        or_rr(6, 7),
                        mov_rr(1, 2),
                        and_ri(1, 15),
                        shr_ri(2, 4)
                    ), vec![68, 15, 182, 140, 12, 192, 6, 0, 0, 15, 182, 188, 20, 208, 6, 0, 0]),
                    add_rr(9, 7),
                    mov_rr(8, 6),
                    shr_ri(8, 16),
                    jmp("Lr5vf_dec_blk"),
                    label("Lr5vf_blk_emp_n")
                ), 6),
                label("Lr5vf_blk_emp"),
                mov_rr(0, 6),
                and_ri(0, 31),
                cmp_ri(0, 24),
                jcc("e", "Lr5vf_y2_emp"),
                xor_rr(11, 11),
                mov_rr(2, 6),
                shr_ri(2, 8),
                mov_rr(1, 2),
                and_ri(1, 15),
                shr_ri(2, 4),
                and_ri(2, 15)
            ), vec![68, 136, 132, 4, 160, 0, 0, 0, 68, 136, 156, 12, 192, 6, 0, 0, 68, 136, 156, 20, 208, 6, 0, 0]),
            add_ri(6, 1),
            add_ri(5, 32),
            jmp("Lr5vf_blp"),
            label("Lr5vf_y2_emp"),
            xor_rr(2, 2),
            mov_mr8(4, 1736, 2),
            mov_mr8(4, 1752, 2),
            jmp("Lr5vf_ystart"),
            label("Lr5vf_fin_yuv"),
            mov_rr(7, 6),
            shr_ri(7, 16),
            xor_rr(11, 11),
            mov_ri(1, 11),
            cmp_rr(8, 7),
            cmovcc("g", 11, 1),
            mov_rr(2, 6),
            shr_ri(2, 8),
            mov_rr(1, 2),
            and_ri(1, 15),
            shr_ri(2, 4),
            and_ri(2, 15)
        ), vec![68, 136, 132, 4, 160, 0, 0, 0, 68, 136, 156, 12, 192, 6, 0, 0, 68, 136, 156, 20, 208, 6, 0, 0]),
        movzx_rm16(7, 5, 0),
        mov_rr(2, 8),
        sub_ri(2, 1),
        cmp_ri(8, 1),
        cmovcc("e", 2, 7),
        cmp_ri(11, 0),
        cmovcc("e", 2, 11),
        mov_rm(7, 4, 312),
        mov_rr(1, 7),
        or_ri(1, 2),
        cmp_ri(2, 0),
        cmovcc("ne", 7, 1),
        mov_mr(4, 312, 7),
        add_ri(6, 1),
        add_ri(5, 32),
        jmp("Lr5vf_blp")
    )
}

/// Phase B of Lr5v_vp8_res: register-promoted (r5=cur_meta, r12=cptr, r13=dst, r14=bidx) Y/U/V pred + IDCT on 768B L1D-hot coeffs!
// local
fn xa_r5f_mb_recon_onto(acc: Val) -> Val {
    xa_asm(
        acc,
        label("Lr5vf_recon"),
        mov_rm(5, 4, 80),
        mov_mr(4, 192, 3),
        mov_mr(4, 1696, 12),
        mov_mr(4, 1704, 13),
        mov_mr(4, 1712, 14),
        mov_rm(15, 4, 216),
        mov_rm(13, 4, 64),
        mov_rm(0, 4, 304),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vf_rif"),
        mov_rr(7, 13),
        movzx_rm8(0, 5, 4),
        mov_rm(8, 4, 40),
        xor_rr(10, 10),
        mov_rm(1, 4, 256),
        cmp_ri(1, 0),
        jcc("e", "Lr5vf_ryh"),
        mov_ri(10, 1),
        label("Lr5vf_ryh"),
        mov_ri(9, 16),
        call("Lr5v_pred_sq"),
        mov_rm(0, 4, 312),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5vf_ruv"),
        xor_rr(14, 14),
        mov_rr(12, 4),
        add_ri(12, 928),
        label("Lr5vf_rysl"),
        mov_rr(6, 14),
        add_rr(6, 4),
        movzx_rm8(8, 6, 160),
        mov_rm(2, 4, 312),
        and_ri(2, 1),
        cmp_ri(2, 0),
        jcc("e", "Lr5vf_rys_ny"),
        mov_rr(6, 14),
        shl_ri(6, 1),
        add_rr(6, 4),
        movzx_rm16(2, 6, 128),
        mov_mr16(12, 0, 2),
        cmp_ri(8, 1),
        jcc("g", "Lr5vf_rys_go"),
        cmp_ri(2, 0),
        jcc("e", "Lr5vf_rysn"),
        jmp("Lr5vf_rys_go"),
        label("Lr5vf_rys_ny"),
        cmp_ri(8, 1),
        jcc("le", "Lr5vf_rysn"),
        xor_rr(2, 2),
        mov_mr16(12, 0, 2),
        label("Lr5vf_rys_go"),
        mov_rr(10, 12),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vf_rysn"),
        add_ri(14, 1),
        add_ri(12, 32),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 3),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vf_rysl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 16),
        add_rr(13, 1),
        cmp_ri(14, 16),
        jcc("b", "Lr5vf_rysl"),
        jmp("Lr5vf_ruv"),
        label("Lr5vf_rif"),
        xor_rr(1, 1),
        mov_rm(2, 4, 40),
        cmp_ri(2, 0),
        jcc("e", "Lr5vf_ria"),
        or_ri(1, 9),
        label("Lr5vf_ria"),
        mov_rm(2, 4, 256),
        cmp_ri(2, 0),
        jcc("e", "Lr5vf_rib"),
        or_ri(1, 2),
        label("Lr5vf_rib"),
        add_ri(2, 1),
        mov_rm(6, 4, 248),
        cmp_rr(2, 6),
        jcc("ae", "Lr5vf_ric"),
        or_ri(1, 16),
        label("Lr5vf_ric"),
        mov_mr(4, 208, 1),
        xor_rr(14, 14),
        mov_rr(12, 4),
        add_ri(12, 928),
        label("Lr5vf_rifl"),
        mov_rr(7, 13),
        lea_rip(6, "Lr5vf_fl16"),
        add_rr(6, 14),
        movzx_rm8(8, 6, 0),
        mov_rm(1, 4, 208),
        or_rr(8, 1),
        mov_rr(6, 5),
        add_rr(6, 14),
        movzx_rm8(0, 6, 4),
        call("Lr5v_pred_four"),
        mov_rr(6, 14),
        add_rr(6, 4),
        movzx_rm8(8, 6, 160),
        cmp_ri(8, 0),
        jcc("e", "Lr5vf_rifn"),
        mov_rr(10, 12),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vf_rifn"),
        add_ri(14, 1),
        add_ri(12, 32),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 3),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vf_rifl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 16),
        add_rr(13, 1),
        cmp_ri(14, 16),
        jcc("b", "Lr5vf_rifl"),
        label("Lr5vf_ruv"),
        shr_ri(15, 1),
        mov_rm(13, 4, 272),
        mov_rr(7, 13),
        movzx_rm8(0, 5, 3),
        mov_rm(8, 4, 40),
        xor_rr(10, 10),
        mov_rm(1, 4, 256),
        cmp_ri(1, 0),
        jcc("e", "Lr5vf_ruh"),
        mov_ri(10, 1),
        label("Lr5vf_ruh"),
        mov_ri(9, 8),
        call("Lr5v_pred_sq"),
        mov_rm(0, 4, 312),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5vf_rvp"),
        mov_ri(14, 16),
        mov_rr(12, 4),
        add_ri(12, 1440),
        label("Lr5vf_rul"),
        mov_rr(6, 14),
        add_rr(6, 4),
        movzx_rm8(8, 6, 160),
        cmp_ri(8, 0),
        jcc("e", "Lr5vf_run"),
        mov_rr(10, 12),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vf_run"),
        add_ri(14, 1),
        add_ri(12, 32),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 1),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vf_rul"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 8),
        add_rr(13, 1),
        cmp_ri(14, 20),
        jcc("b", "Lr5vf_rul"),
        label("Lr5vf_rvp"),
        mov_rm(13, 4, 216),
        mov_rr(1, 13),
        shl_ri(13, 3),
        shl_ri(1, 2),
        add_rr(13, 1),
        mov_rm(1, 4, 272),
        add_rr(13, 1),
        mov_rr(7, 13),
        movzx_rm8(0, 5, 3),
        mov_rm(8, 4, 40),
        xor_rr(10, 10),
        mov_rm(1, 4, 256),
        cmp_ri(1, 0),
        jcc("e", "Lr5vf_rvh"),
        mov_ri(10, 1),
        label("Lr5vf_rvh"),
        mov_ri(9, 8),
        call("Lr5v_pred_sq"),
        mov_rm(0, 4, 312),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5vf_rdn"),
        mov_ri(14, 20),
        mov_rr(12, 4),
        add_ri(12, 1568),
        label("Lr5vf_rvl"),
        mov_rr(6, 14),
        add_rr(6, 4),
        movzx_rm8(8, 6, 160),
        cmp_ri(8, 0),
        jcc("e", "Lr5vf_rvn"),
        mov_rr(10, 12),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vf_rvn"),
        add_ri(14, 1),
        add_ri(12, 32),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 1),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vf_rvl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 8),
        add_rr(13, 1),
        cmp_ri(14, 24),
        jcc("b", "Lr5vf_rvl"),
        label("Lr5vf_rdn"),
        mov_rm(3, 4, 192),
        mov_rm(15, 4, 200),
        mov_rm(12, 4, 1696),
        mov_rm(13, 4, 1704),
        mov_rm(14, 4, 1712),
        jmp("Lr5vf_mbdone")
    )
}

/// Emit `Lr5v_vp8_res` (flt=20 mode=0 -> rt_r5_vp8_lpf_hw bit16=1, bit17=0, bit18=0, bit19=0):
/// Fused whole-row VP8 per-MB 768B L1D-hot decode-then-recon + LF-meta (0 STLF stalls, 0 107 KiB row_res, 0 per-blk swaps!).
/// Entry: r11=has_top|(mb_w<<1)|(send<<12), rsi=yuv_b, rdx=s_base, rcx=v8tab.
pub fn xa_r5x_vp8_res_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_vp8_res"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 1760),
        mov_mr(4, 240, 6),
        mov_mr(4, 0, 2),
        mov_mr(4, 200, 1),
        mov_rr(15, 1),
        pxor_xx(11, 11),
        mov_ri(0, 134154239),
        movq_xr(12, 0),
        pshufd_xxi(12, 12, 0),
        mov_ri(0, -134088703),
        movq_xr(13, 0),
        pshufd_xxi(13, 13, 0),
        mov_ri(0, 1316703867),
        movq_xr(14, 0),
        pshufd_xxi(14, 14, 0),
        mov_ri(0, -1970500980),
        movq_xr(15, 0),
        pshufd_xxi(15, 15, 0),
        mov_rr(0, 11),
        and_ri(0, 1),
        mov_mr(4, 40, 0),
        mov_rr(1, 11),
        shr_ri(1, 1),
        and_ri(1, 2047),
        mov_mr(4, 248, 1),
        shr_ri(11, 12),
        add_rr(11, 2),
        sub_ri(11, 4),
        mov_mr(4, 48, 11),
        mov_rr(7, 1),
        shl_ri(7, 4),
        mov_mr(4, 216, 7),
        mov_rr(8, 7),
        shl_ri(8, 6),
        mov_rr(9, 7),
        shl_ri(9, 3),
        add_rr(8, 9),
        add_rr(8, 6),
        mov_mr(4, 264, 8),
        mov_rr(9, 1),
        shl_ri(9, 1),
        add_ri(9, 103),
        and_ri(9, -8),
        add_rr(9, 8),
        mov_mr(4, 904, 9),
        mov_rm(3, 8, 0),
        add_rr(3, 2),
        mov_rm(12, 8, 8),
        mov_rm(13, 8, 16),
        sub_ri(13, 1),
        mov_rm(14, 8, 24),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vf_shi"),
        xor_rr(12, 12),
        jmp("Lr5vf_shd"),
        label("Lr5vf_shi"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shl_rcl(12),
        label("Lr5vf_shd"),
        xor_rr(0, 0),
        mov_mr(4, 256, 0),
        mov_mr(4, 1744, 0),
        mov_mr8(4, 1752, 0),
        label("Lr5vf_mloop"),
        mov_rm(0, 4, 256),
        mov_rm(1, 4, 248),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vf_allok"),
        mov_mr(4, 8, 3),
        mov_mr(4, 16, 12),
        mov_mr(4, 24, 13),
        mov_mr(4, 32, 14),
        mov_rm(6, 4, 1744),
        mov_mr(4, 232, 6),
        movzx_rm8(6, 4, 1752),
        mov_mr(4, 224, 6),
        mov_rr(5, 0),
        shl_ri(5, 2),
        add_rr(5, 0),
        shl_ri(5, 2),
        add_rr(5, 15),
        add_ri(5, 1456),
        mov_mr(4, 80, 5),
        mov_rm(7, 4, 216),
        mov_rr(8, 7),
        shl_ri(8, 5),
        mov_rr(9, 0),
        shl_ri(9, 4),
        add_rr(8, 9),
        mov_rm(6, 4, 240),
        add_rr(8, 6),
        mov_mr(4, 64, 8),
        mov_rr(8, 7),
        shl_ri(8, 6),
        mov_rr(9, 7),
        shl_ri(9, 3),
        sub_rr(8, 9),
        mov_rr(9, 0),
        shl_ri(9, 3),
        add_rr(8, 9),
        add_rr(8, 6),
        mov_mr(4, 272, 8),
        mov_rr(7, 0),
        shl_ri(7, 1),
        mov_rm(11, 4, 264),
        add_rr(7, 11),
        movzx_rm16(7, 7, 96),
        movq_xr(0, 7),
        lea_rip(1, "Lr5v_ntu_tab"),
        movdqu_xm(1, 1, 0),
        movdqu_xm(2, 1, 16),
        movdqu_xm(3, 1, 32)
    );
    let a0n = xa_asm(
        xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse2(xa_r4x_sse38(a0, 0, 0, 1), 219, 0, 2), 116, 0, 11), 223, 0, 3),
        movdqu_mx(4, 1728, 0),
        movzx_rm8(0, 5, 2),
        mov_mr(4, 304, 0),
        xor_rr(2, 2),
        mov_mr(4, 312, 2),
        movdqu_mx(4, 160, 11),
        movdqu_mx(4, 176, 11),
        movzx_rm8(1, 5, 1),
        cmp_ri(1, 0),
        jcc("e", "Lr5vf_noskip"),
        mov_mr(4, 1728, 2),
        mov_mr(4, 1744, 2),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vf_recon"),
        mov_mr8(4, 1736, 2),
        mov_mr8(4, 1752, 2),
        jmp("Lr5vf_recon"),
        label("Lr5vf_noskip"),
        movzx_rm8(0, 5, 0),
        and_ri(0, 3),
        mov_rr(1, 0),
        shl_ri(1, 1),
        add_rr(1, 0),
        shl_ri(1, 2),
        add_rr(1, 15),
        add_ri(1, 1408),
        mov_mr(4, 280, 1),
        mov_rm(0, 4, 304),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vf_ystart"),
        mov_ri(6, 24),
        xor_rr(8, 8),
        mov_rr(10, 15),
        add_ri(10, 264),
        mov_rr(5, 4),
        add_ri(5, 128),
        mov_rm(7, 4, 280),
        movzx_rm16(0, 7, 4),
        mov_mr(4, 88, 0),
        movzx_rm16(0, 7, 6),
        mov_mr(4, 96, 0),
        movzx_rm8(9, 4, 1736),
        movzx_rm8(1, 4, 1752),
        add_rr(9, 1),
        jmp("Lr5vf_dec_blk"),
        label("Lr5vf_blk_ret_n")
    );
    let a0b = xa_asm(
        xa_r5v_norm_b0(a0n, 6),
        label("Lr5vf_blk_ret"),
        mov_rr(0, 6),
        and_ri(0, 31),
        cmp_ri(0, 24),
        jcc("ne", "Lr5vf_fin_yuv"),
        xor_rr(2, 2),
        mov_ri(1, 11),
        cmp_ri(8, 0),
        cmovcc("ne", 2, 1),
        mov_mr8(4, 1736, 2),
        mov_mr8(4, 1752, 2),
        cmp_ri(8, 0),
        jcc("e", "Lr5vf_ystart"),
        mov_ri(0, 1),
        mov_mr(4, 312, 0)
    );
    let a1 = xa_asm(
        xa_r5v_dec_blk_param(xa_r5f_mb_recon_onto(xa_r5f_mb_body_onto(xa_r5f_wht_onto(a0b))), "Lr5vf_", true),
        label("Lr5vf_mbdone"),
        pxor_xx(11, 11),
        movdqu_xm(1, 4, 1728)
    );
    let a2 = xa_asm(
        xa_r5x_sse2(xa_r5x_sse2(a1, 116, 1, 11), 215, 7, 1),
        xor_ri(7, 511),
        and_ri(7, 511),
        mov_rm(0, 4, 256),
        mov_rr(1, 0),
        shl_ri(1, 1),
        mov_rm(11, 4, 264),
        add_rr(1, 11),
        mov_mr16(1, 96, 7),
        movzx_rm8(2, 5, 0),
        and_ri(2, 3),
        shl_ri(2, 1),
        mov_rm(6, 4, 304),
        or_rr(2, 6),
        shl_ri(2, 2),
        add_rr(2, 11),
        mov_rm32(2, 2, 64),
        cmp_ri(6, 0),
        jcc("ne", "Lr5vf_lfst"),
        movzx_rm8(7, 5, 1),
        cmp_ri(7, 0),
        jcc("ne", "Lr5vf_lfsk"),
        mov_rm(7, 4, 312),
        and_ri(7, 2),
        cmp_ri(7, 0),
        jcc("ne", "Lr5vf_lfst"),
        label("Lr5vf_lfsk"),
        or_ri(2, 16777216),
        label("Lr5vf_lfst"),
        mov_rr(1, 0),
        shl_ri(1, 2),
        mov_rm(11, 4, 904),
        add_rr(1, 11),
        mov_mr32(1, 0, 2),
        add_ri(0, 1),
        mov_mr(4, 256, 0),
        jmp("Lr5vf_mloop"),
        label("Lr5vf_eof"),
        mov_rm(3, 4, 8),
        mov_rm(12, 4, 16),
        mov_rm(13, 4, 24),
        mov_rm(14, 4, 32),
        mov_rm(0, 4, 232),
        mov_mr(4, 1744, 0),
        mov_rm(0, 4, 224),
        mov_mr8(4, 1752, 0),
        mov_ri(7, 2),
        jmp("Lr5vf_fin"),
        label("Lr5vf_allok"),
        mov_ri(7, 1),
        label("Lr5vf_fin"),
        cmp_ri(14, 52),
        jcc("le", "Lr5vf_fok"),
        mov_rm(2, 4, 0),
        cmp_rr(3, 2),
        jcc("be", "Lr5vf_fok"),
        sub_ri(14, 8),
        sub_ri(3, 1),
        label("Lr5vf_fok"),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vf_sho"),
        xor_rr(12, 12),
        jmp("Lr5vf_shod"),
        label("Lr5vf_sho"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shr_rcl(12),
        label("Lr5vf_shod"),
        pxor_xx(0, 0),
        movdqu_xm(1, 4, 1744)
    );
    let a3 = xa_asm(
        xa_r5x_sse2(xa_r5x_sse2(a2, 116, 1, 0), 215, 6, 1),
        xor_ri(6, 511),
        and_ri(6, 511),
        mov_rm(5, 4, 264),
        mov_rm(2, 4, 0),
        sub_rr(3, 2),
        add_ri(13, 1),
        mov_mr(5, 0, 3),
        mov_mr(5, 8, 12),
        mov_mr(5, 16, 13),
        mov_mr(5, 24, 14),
        mov_rm(0, 4, 256),
        mov_mr(5, 40, 0),
        mov_mr(5, 48, 6),
        mov_mr(5, 56, 7),
        add_ri(4, 1760),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    );
    a3
}

/// Emit exact RFC 6386 VP8 4x4 IDCT add for one block at r10=cptr (s16[16]), r7=dst_ptr, r15=stride, r8=eob.
/// Clobbers rax,rbx,rcx,rdx,rsi,r9,r11,xmm0..11 (preserves r12..r14 & xmm12..15 on all paths incl. Lr5vi_fulla).
// local
fn xa_r5v_idct_one_onto(acc: Val) -> Val {
    let a0 = xa_asm(acc, label("Lr5vi_sub"), mov_rr(11, 10));
    let a1 = xa_r4x_sse2(xa_r4x_raw(xa_asm(
        xa_r4x_raw(xa_asm(
            xa_r4x_sse2(xa_r4x_raw(xa_asm(
                xa_r4x_raw(xa_asm(
                    xa_r4x_raw(a0, vec![73, 15, 191, 3]),
                    cmp_ri(8, 1),
                    jcc("g", "Lr5vi_full"),
                    add_ri(0, 4),
                    sar_ri(0, 3),
                    movq_xr(1, 0),
                    pxor_xx(2, 2),
                    mov_rr(6, 7)
                ), vec![102, 15, 110, 6]),
                add_rr(6, 15)
            ), vec![102, 15, 110, 30]), 98, 0, 3),
            add_rr(6, 15)
        ), vec![102, 15, 110, 38]),
        add_rr(6, 15)
    ), vec![102, 15, 110, 30]), 98, 4, 3);
    let a2s = xa_asm(
        xa_r4x_raw(a1, vec![
            242,
            15,
            112,
            201,
            0,
            102,
            15,
            108,
            201,
            102,
            15,
            96,
            194,
            102,
            15,
            96,
            226,
            102,
            15,
            237,
            193,
            102,
            15,
            237,
            225,
            102,
            15,
            103,
            196
        ]),
        movq_rx(0, 0),
        pshufd_xxi(0, 0, 78),
        movq_rx(2, 0),
        mov_rr(6, 7),
        mov_mr32(6, 0, 0),
        shr_ri(0, 32),
        add_rr(6, 15),
        mov_mr32(6, 0, 0),
        add_rr(6, 15),
        mov_mr32(6, 0, 2),
        shr_ri(2, 32),
        add_rr(6, 15),
        mov_mr32(6, 0, 2),
        ret(),
        label("Lr5vi_full"),
        movdqu_xm(0, 10, 0),
        movdqu_xm(2, 10, 16),
        movdqa_xx(4, 0),
        movdqa_xx(5, 0),
        movdqa_xx(6, 13)
    );
    let a2t = xa_asm(
        xa_r4x_raw(a2s, vec![
            102,
            15,
            238,
            226,
            102,
            15,
            234,
            234,
            102,
            65,
            15,
            101,
            228,
            102,
            15,
            101,
            245,
            102,
            15,
            235,
            230,
            102,
            15,
            215,
            196
        ]),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vi_fulla"),
        pshufd_xxi(1, 0, 78),
        pshufd_xxi(3, 2, 78),
        movdqa_xx(6, 14),
        movdqa_xx(7, 15),
        movdqa_xx(4, 0),
        movdqa_xx(5, 0),
        movdqa_xx(8, 1),
        movdqa_xx(9, 1),
        movdqa_xx(10, 3),
        movdqa_xx(11, 3)
    );
    let a2u = xa_asm(
        xa_r4x_raw(a2t, vec![
            102,
            15,
            253,
            226,
            102,
            15,
            249,
            234,
            102,
            68,
            15,
            229,
            199,
            102,
            68,
            15,
            253,
            193,
            102,
            68,
            15,
            229,
            214,
            102,
            68,
            15,
            253,
            211,
            102,
            69,
            15,
            249,
            194,
            102,
            68,
            15,
            229,
            206,
            102,
            68,
            15,
            253,
            201,
            102,
            68,
            15,
            229,
            223,
            102,
            68,
            15,
            253,
            219,
            102,
            69,
            15,
            253,
            203
        ]),
        movdqa_xx(0, 4),
        movdqa_xx(3, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 5)
    );
    let a2v = xa_asm(
        xa_r4x_raw(a2u, vec![
            102,
            65,
            15,
            253,
            193,
            102,
            65,
            15,
            249,
            217,
            102,
            65,
            15,
            253,
            200,
            102,
            65,
            15,
            249,
            208,
            102,
            15,
            97,
            193,
            102,
            15,
            97,
            211
        ]),
        movdqa_xx(4, 0)
    );
    let a2w = xa_asm(
        xa_r4x_raw(a2v, vec![102, 15, 98, 194, 102, 15, 106, 226]),
        pshufd_xxi(1, 0, 78),
        movdqa_xx(2, 4),
        pshufd_xxi(3, 4, 78),
        lea_rip(0, "Lr5v_ntu_tab"),
        movdqu_xm(5, 0, 48)
    );
    let a2x = xa_asm(
        xa_r4x_raw(a2w, vec![102, 15, 253, 197]),
        movdqa_xx(4, 0),
        movdqa_xx(5, 0),
        movdqa_xx(8, 1),
        movdqa_xx(9, 1),
        movdqa_xx(10, 3),
        movdqa_xx(11, 3)
    );
    let a2y = xa_asm(
        xa_r4x_raw(a2x, vec![
            102,
            15,
            253,
            226,
            102,
            15,
            249,
            234,
            102,
            68,
            15,
            229,
            199,
            102,
            68,
            15,
            253,
            193,
            102,
            68,
            15,
            229,
            214,
            102,
            68,
            15,
            253,
            211,
            102,
            69,
            15,
            249,
            194,
            102,
            68,
            15,
            229,
            206,
            102,
            68,
            15,
            253,
            201,
            102,
            68,
            15,
            229,
            223,
            102,
            68,
            15,
            253,
            219,
            102,
            69,
            15,
            253,
            203
        ]),
        movdqa_xx(0, 4),
        movdqa_xx(3, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 5)
    );
    let a2z = xa_asm(
        xa_r4x_raw(a2y, vec![
            102,
            65,
            15,
            253,
            193,
            102,
            65,
            15,
            249,
            217,
            102,
            65,
            15,
            253,
            200,
            102,
            65,
            15,
            249,
            208,
            102,
            15,
            113,
            224,
            3,
            102,
            15,
            113,
            225,
            3,
            102,
            15,
            113,
            226,
            3,
            102,
            15,
            113,
            227,
            3,
            102,
            15,
            97,
            193,
            102,
            15,
            97,
            211
        ]),
        movdqa_xx(4, 0)
    );
    let a2z1 = xa_r4x_sse2(xa_r4x_raw(xa_asm(
        xa_r4x_raw(xa_asm(
            xa_r4x_sse2(xa_r4x_raw(xa_asm(
                xa_r4x_raw(xa_asm(
                    xa_r4x_raw(a2z, vec![102, 15, 98, 194, 102, 15, 106, 226]),
                    label("Lr5vi_add16"),
                    pxor_xx(2, 2),
                    mov_rr(3, 7)
                ), vec![102, 15, 110, 51]),
                add_rr(3, 15)
            ), vec![102, 15, 110, 43]), 98, 6, 5),
            add_rr(3, 15)
        ), vec![102, 15, 110, 59]),
        add_rr(3, 15)
    ), vec![102, 15, 110, 43]), 98, 7, 5);
    let a2 = xa_asm(
        xa_r4x_raw(a2z1, vec![102, 15, 96, 242, 102, 15, 96, 250, 102, 15, 237, 240, 102, 15, 237, 252, 102, 15, 103, 247]),
        movq_rx(0, 6),
        pshufd_xxi(6, 6, 78),
        movq_rx(2, 6),
        mov_rr(3, 7),
        mov_mr32(3, 0, 0),
        shr_ri(0, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        shr_ri(2, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        ret(),
        label("Lr5vi_fulla"),
        push(12),
        push(13),
        push(14),
        sub_ri(4, 64),
        xor_rr(9, 9),
        label("Lr5vi_v"),
        cmp_ri(9, 4),
        jcc("ae", "Lr5vi_h_init"),
        mov_rr(11, 9),
        shl_ri(11, 1),
        add_rr(11, 10)
    );
    let a3 = xa_asm(xa_r4x_raw(a2, vec![73, 15, 191, 3]), add_ri(11, 8));
    let a4 = xa_asm(xa_r4x_raw(a3, vec![73, 15, 191, 11]), add_ri(11, 8));
    let a5 = xa_asm(xa_r4x_raw(a4, vec![73, 15, 191, 19]), add_ri(11, 8));
    let a6 = xa_asm(
        xa_r4x_raw(a5, vec![73, 15, 191, 51]),
        mov_rr(12, 0),
        add_rr(12, 2),
        mov_rr(13, 0),
        sub_rr(13, 2),
        mov_rr(14, 1),
        mov_ri(11, 35468),
        imul_rr(14, 11),
        sar_ri(14, 16),
        mov_rr(2, 6),
        mov_ri(11, 20091),
        imul_rr(2, 11),
        sar_ri(2, 16),
        add_rr(2, 6),
        sub_rr(14, 2),
        mov_rr(0, 1),
        imul_rr(0, 11),
        sar_ri(0, 16),
        add_rr(0, 1),
        mov_rr(2, 6),
        mov_ri(11, 35468),
        imul_rr(2, 11),
        sar_ri(2, 16),
        add_rr(0, 2),
        mov_rr(11, 9),
        shl_ri(11, 2),
        add_rr(11, 4),
        mov_rr(1, 12),
        add_rr(1, 0),
        mov_mr32(11, 0, 1),
        mov_rr(1, 13),
        add_rr(1, 14),
        mov_mr32(11, 16, 1),
        mov_rr(1, 13),
        sub_rr(1, 14),
        mov_mr32(11, 32, 1),
        mov_rr(1, 12),
        sub_rr(1, 0),
        mov_mr32(11, 48, 1),
        add_ri(9, 1),
        jmp("Lr5vi_v"),
        label("Lr5vi_h_init"),
        xor_rr(9, 9),
        mov_rr(3, 7),
        pxor_xx(2, 2),
        label("Lr5vi_h"),
        cmp_ri(9, 4),
        jcc("ae", "Lr5vi_sret"),
        mov_rr(11, 9),
        shl_ri(11, 4),
        add_rr(11, 4),
        mov_rm32(0, 11, 0),
        movsx_rr(32, 0, 0),
        add_ri(0, 4),
        mov_rm32(1, 11, 4),
        movsx_rr(32, 1, 1),
        mov_rm32(2, 11, 8),
        movsx_rr(32, 2, 2),
        mov_rm32(6, 11, 12),
        movsx_rr(32, 6, 6),
        mov_rr(12, 0),
        add_rr(12, 2),
        mov_rr(13, 0),
        sub_rr(13, 2),
        mov_rr(14, 1),
        mov_ri(11, 35468),
        imul_rr(14, 11),
        sar_ri(14, 16),
        mov_rr(2, 6),
        mov_ri(11, 20091),
        imul_rr(2, 11),
        sar_ri(2, 16),
        add_rr(2, 6),
        sub_rr(14, 2),
        mov_rr(0, 1),
        imul_rr(0, 11),
        sar_ri(0, 16),
        add_rr(0, 1),
        mov_rr(2, 6),
        mov_ri(11, 35468),
        imul_rr(2, 11),
        sar_ri(2, 16),
        add_rr(0, 2),
        mov_rr(1, 12),
        add_rr(1, 0),
        sar_ri(1, 3),
        mov_mr32(4, 0, 1),
        mov_rr(1, 13),
        add_rr(1, 14),
        sar_ri(1, 3),
        mov_mr32(4, 4, 1),
        mov_rr(1, 13),
        sub_rr(1, 14),
        sar_ri(1, 3),
        mov_mr32(4, 8, 1),
        mov_rr(1, 12),
        sub_rr(1, 0),
        sar_ri(1, 3),
        mov_mr32(4, 12, 1),
        movdqu_xm(1, 4, 0),
        mov_rm32(0, 3, 0),
        movq_xr(0, 0)
    );
    let a7 = xa_asm(
        xa_r4x_raw(a6, vec![102, 15, 107, 201, 102, 15, 96, 194, 102, 15, 237, 193, 102, 15, 103, 192]),
        movq_rx(0, 0),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        add_ri(9, 1),
        jmp("Lr5vi_h"),
        label("Lr5vi_sret"),
        add_ri(4, 64),
        pop(14),
        pop(13),
        pop(12),
        ret()
    );
    a7
}

/// Emit `Lr5v_vp8_idct` (dispatched via rt_r5_vp8_lpf_hw bit16=1,bit17=1): batched 4x4 IDCT add.
/// Entry: r11 = mode(1..3) | (blk_arg << 3), rsi=dp(pl + pl_off), rdx=rp(mb_u8), rcx=stride.
pub fn xa_r5x_vp8_idct_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_vp8_idct"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 128),
        mov_mr(4, 64, 6),
        mov_mr(4, 72, 2),
        mov_rr(15, 1),
        mov_ri(0, 134154239),
        movq_xr(12, 0),
        pshufd_xxi(12, 12, 0),
        mov_ri(0, -134088703),
        movq_xr(13, 0),
        pshufd_xxi(13, 13, 0),
        mov_ri(0, 1316703867),
        movq_xr(14, 0),
        pshufd_xxi(14, 14, 0),
        mov_ri(0, -1970500980),
        movq_xr(15, 0),
        pshufd_xxi(15, 15, 0),
        mov_rr(0, 11),
        and_ri(0, 7),
        mov_mr(4, 80, 0),
        mov_rr(1, 11),
        shr_ri(1, 3),
        mov_mr(4, 88, 1),
        cmp_ri(0, 1),
        jcc("ne", "Lr5vi_mbc"),
        xor_rr(1, 1),
        mov_ri(2, 16),
        jmp("Lr5vi_go"),
        label("Lr5vi_mbc"),
        mov_rr(2, 1),
        add_ri(2, 4),
        cmp_ri(0, 2),
        jcc("e", "Lr5vi_go"),
        sub_ri(2, 3),
        label("Lr5vi_go"),
        mov_mr(4, 96, 1),
        mov_mr(4, 104, 2),
        label("Lr5vi_lp"),
        mov_rm(0, 4, 96),
        mov_rm(1, 4, 104),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vi_done"),
        mov_rm(2, 4, 72),
        mov_rr(8, 0),
        add_rr(8, 2),
        movzx_rm8(8, 8, 80),
        mov_rr(10, 0),
        shl_ri(10, 5),
        add_rr(10, 2),
        add_ri(10, 128),
        cmp_ri(8, 0),
        jcc("ne", "Lr5vi_run"),
        movzx_rm16(6, 10, 0),
        cmp_ri(6, 0),
        jcc("e", "Lr5vi_next"),
        label("Lr5vi_run"),
        mov_rm(7, 4, 64),
        mov_rm(6, 4, 80),
        cmp_ri(6, 3),
        jcc("e", "Lr5vi_one"),
        cmp_ri(6, 2),
        jcc("e", "Lr5vi_uv_off"),
        mov_rr(1, 0),
        shr_ri(1, 2),
        shl_ri(1, 2),
        imul_rr(1, 15),
        add_rr(7, 1),
        mov_rr(1, 0),
        and_ri(1, 3),
        shl_ri(1, 2),
        add_rr(7, 1),
        jmp("Lr5vi_one"),
        label("Lr5vi_uv_off"),
        mov_rm(1, 4, 88),
        sub_rr(0, 1),
        mov_rr(1, 0),
        shr_ri(1, 1),
        shl_ri(1, 2),
        imul_rr(1, 15),
        add_rr(7, 1),
        mov_rr(1, 0),
        and_ri(1, 1),
        shl_ri(1, 2),
        add_rr(7, 1),
        label("Lr5vi_one"),
        call("Lr5vi_sub"),
        label("Lr5vi_next"),
        mov_rm(0, 4, 96),
        add_ri(0, 1),
        mov_mr(4, 96, 0),
        jmp("Lr5vi_lp"),
        label("Lr5vi_done"),
        add_ri(4, 128),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    );
    let a1 = xa_r5v_idct_one_onto(a0);
    a1
}

/// Restore zero-load 3-cycle bsr normalization (faster than 5c indexed SIB load on Zen 4!).
// local
fn xa_r5v_norm_b0(acc: Val, _base_r: Val) -> Val {
    xa_asm(
        xa_r4x_raw(acc, vec![76, 141, 104, 1]),
        bsr_rr(1, 13),
        xor_ri(1, 7),
        shl_rcl(13),
        sub_ri(13, 1),
        shl_rcl(12),
        sub_rr(14, 1)
    )
}

// local
fn xa_r5v_norm_b1(acc: Val, _base_r: Val) -> Val {
    xa_asm(acc, bsr_rr(1, 13), xor_ri(1, 7), shl_rcl(13), sub_ri(13, 1), shl_rcl(12), sub_rr(14, 1))
}

/// Single-branch VP8 bit decode (bsr path for cold GE2/row-res): jumps to lbl-zero on bit=0, falls through on bit=1.
// local
fn xa_r5v_bit_rm1_j0(acc: Val, lbl_zero: Val, lbl_one: Val) -> Val {
    xa_asm(
        xa_r4x_raw(xa_asm(
            acc,
            imul_rr(0, 13),
            shr_ri(0, 8),
            mov_rr(2, 12),
            shr_ri(2, 56),
            cmp_rr(2, 0),
            jcc("a", lbl_one)
        ), vec![76, 141, 104, 1]),
        bsr_rr(1, 13),
        xor_ri(1, 7),
        shl_rcl(13),
        sub_ri(13, 1),
        shl_rcl(12),
        sub_rr(14, 1),
        jmp(lbl_zero),
        label(lbl_one),
        sub_rr(13, 0),
        add_ri(0, 1),
        shl_ri(0, 56),
        sub_rr(12, 0),
        bsr_rr(1, 13),
        xor_ri(1, 7),
        shl_rcl(13),
        sub_ri(13, 1),
        shl_rcl(12),
        sub_rr(14, 1)
    )
}

/// Out-of-line bit=0 norm variant (SIB LUT base-r): jbe -> lbl-z, falls through on bit=1 with ZERO jmp!
// local
fn xa_r5v_bit_jbe(acc: Val, lbl_z: Val, base_r: Val) -> Val {
    xa_r5v_norm_b1(xa_asm(
        acc,
        imul_rr(0, 13),
        shr_ri(0, 8),
        mov_rr(2, 12),
        shr_ri(2, 56),
        cmp_rr(2, 0),
        jcc("be", lbl_z),
        sub_rr(13, 0),
        add_ri(0, 1),
        shl_ri(0, 56),
        sub_rr(12, 0)
    ), base_r)
}

/// Out-of-line bit=1 norm variant (SIB LUT base-r): ja -> lbl-o, falls through on bit=0 with ZERO jmp!
// local
fn xa_r5v_bit_ja(acc: Val, lbl_o: Val, base_r: Val) -> Val {
    xa_r5v_norm_b0(xa_asm(
        acc,
        imul_rr(0, 13),
        shr_ri(0, 8),
        mov_rr(2, 12),
        shr_ri(2, 56),
        cmp_rr(2, 0),
        jcc("a", lbl_o)
    ), base_r)
}

/// Branchless range-m1 VP8 bit decode returning bit (0/1) in rdx(2); sub sets CF directly (mov preserves CF!).
// local
fn xa_r5v_bool_val_rm1(acc: Val, _base_r: Val) -> Val {
    xa_asm(
        xa_r4x_raw(xa_asm(acc, imul_rr(0, 13), shr_ri(0, 8), mov_rr(6, 13), sub_rr(6, 0)), vec![76, 141, 104, 1]),
        mov_rr(0, 13),
        shl_ri(0, 56),
        xor_rr(2, 2),
        mov_rr(1, 12),
        sub_rr(1, 0),
        mov_ri(0, 1),
        cmovcc("ae", 13, 6),
        cmovcc("ae", 12, 1),
        cmovcc("ae", 2, 0),
        bsr_rr(1, 13),
        xor_ri(1, 7),
        shl_rcl(13),
        sub_ri(13, 1),
        shl_rcl(12),
        sub_rr(14, 1)
    )
}

/// Emit inline WHT4x4 from [rsp+128..159] -> [r5 + 128 + k*32] (16 Y DCs) for Lr5v_vp8_row_res.
// local
fn xa_r5v_row_wht_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        xor_rr(9, 9),
        label("Lr5vr_wv"),
        cmp_ri(9, 4),
        jcc("ae", "Lr5vr_whi"),
        mov_rr(11, 9),
        shl_ri(11, 1),
        add_rr(11, 4),
        add_ri(11, 128)
    );
    let a1 = xa_asm(xa_r4x_raw(a0, vec![73, 15, 191, 3]), add_ri(11, 8));
    let a2 = xa_asm(xa_r4x_raw(a1, vec![73, 15, 191, 11]), add_ri(11, 8));
    let a3 = xa_asm(xa_r4x_raw(a2, vec![73, 15, 191, 19]), add_ri(11, 8));
    xa_asm(
        xa_r4x_raw(a3, vec![73, 15, 191, 51]),
        mov_rr(7, 0),
        add_rr(7, 6),
        sub_rr(0, 6),
        mov_rr(8, 1),
        add_rr(8, 2),
        mov_rr(10, 1),
        sub_rr(10, 2),
        mov_rr(11, 9),
        shl_ri(11, 2),
        add_rr(11, 4),
        add_ri(11, 160),
        mov_rr(1, 7),
        add_rr(1, 8),
        mov_mr32(11, 0, 1),
        mov_rr(1, 0),
        add_rr(1, 10),
        mov_mr32(11, 16, 1),
        mov_rr(1, 7),
        sub_rr(1, 8),
        mov_mr32(11, 32, 1),
        mov_rr(1, 0),
        sub_rr(1, 10),
        mov_mr32(11, 48, 1),
        add_ri(9, 1),
        jmp("Lr5vr_wv"),
        label("Lr5vr_whi"),
        xor_rr(9, 9),
        label("Lr5vr_wh"),
        cmp_ri(9, 4),
        jcc("ae", "Lr5vr_ystart"),
        mov_rr(11, 9),
        shl_ri(11, 4),
        add_rr(11, 4),
        add_ri(11, 160),
        mov_rm32(0, 11, 0),
        movsx_rr(32, 0, 0),
        add_ri(0, 3),
        mov_rm32(1, 11, 4),
        movsx_rr(32, 1, 1),
        mov_rm32(2, 11, 8),
        movsx_rr(32, 2, 2),
        mov_rm32(6, 11, 12),
        movsx_rr(32, 6, 6),
        mov_rr(7, 0),
        add_rr(7, 6),
        sub_rr(0, 6),
        mov_rr(8, 1),
        add_rr(8, 2),
        mov_rr(10, 1),
        sub_rr(10, 2),
        mov_rr(11, 9),
        shl_ri(11, 7),
        add_rr(11, 5),
        add_ri(11, 128),
        mov_rr(1, 7),
        add_rr(1, 8),
        sar_ri(1, 3),
        mov_mr16(11, 0, 1),
        mov_rr(1, 0),
        add_rr(1, 10),
        sar_ri(1, 3),
        mov_mr16(11, 32, 1),
        mov_rr(1, 7),
        sub_rr(1, 8),
        sar_ri(1, 3),
        mov_mr16(11, 64, 1),
        mov_rr(1, 0),
        sub_rr(1, 10),
        sar_ri(1, 3),
        mov_mr16(11, 96, 1),
        add_ri(9, 1),
        jmp("Lr5vr_wh")
    )
}

pub fn xa_r5x_vp8_row_res_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_vp8_row_res"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 832),
        mov_mr(4, 240, 6),
        mov_mr(4, 0, 2),
        mov_rr(15, 1),
        mov_rr(0, 11),
        add_rr(0, 2),
        sub_ri(0, 4),
        mov_mr(4, 48, 0),
        mov_rm(3, 6, 0),
        add_rr(3, 2),
        mov_rm(12, 6, 8),
        mov_rm(13, 6, 16),
        sub_ri(13, 1),
        mov_rm(14, 6, 24),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vr_shi"),
        xor_rr(12, 12),
        jmp("Lr5vr_shd"),
        label("Lr5vr_shi"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shl_rcl(12),
        label("Lr5vr_shd"),
        mov_rm(0, 6, 32),
        mov_mr(4, 248, 0),
        shl_ri(0, 1),
        add_ri(0, 71),
        and_ri(0, -8),
        add_rr(0, 6),
        mov_mr(4, 264, 0),
        xor_rr(0, 0),
        mov_mr(4, 256, 0),
        mov_mr(4, 296, 0),
        label("Lr5vr_mloop"),
        mov_rm(0, 4, 256),
        mov_rm(1, 4, 248),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vr_allok"),
        mov_mr(4, 8, 3),
        mov_mr(4, 16, 12),
        mov_mr(4, 24, 13),
        mov_mr(4, 32, 14),
        mov_rm(6, 4, 296),
        mov_mr(4, 232, 6),
        mov_rr(6, 0),
        shl_ri(6, 2),
        add_rr(6, 0),
        shl_ri(6, 2),
        add_rr(6, 15),
        add_ri(6, 1456),
        mov_mr(4, 272, 6),
        mov_rr(5, 0),
        shl_ri(5, 3),
        sub_rr(5, 0),
        shl_ri(5, 7),
        mov_rm(7, 4, 264),
        add_rr(5, 7),
        mov_rr(7, 0),
        shl_ri(7, 1),
        mov_rm(11, 4, 240),
        add_rr(7, 11),
        movzx_rm16(7, 7, 64),
        mov_mr(4, 288, 7),
        mov_mr(4, 224, 7),
        movzx_rm8(0, 6, 2),
        mov_mr(4, 304, 0),
        movzx_rm8(1, 6, 1),
        cmp_ri(1, 0),
        jcc("e", "Lr5vr_noskip"),
        xor_rr(2, 2),
        mov_mr8(5, 0, 2),
        xor_rr(2, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5vr_skk"),
        mov_ri(2, 256),
        label("Lr5vr_skk"),
        and_rr(7, 2),
        mov_rm(11, 4, 296),
        and_rr(11, 2),
        mov_mr(4, 296, 11),
        mov_rm(0, 4, 256),
        shl_ri(0, 1),
        mov_rm(11, 4, 240),
        add_rr(0, 11),
        mov_mr16(0, 64, 7),
        jmp("Lr5vr_mnext"),
        label("Lr5vr_noskip"),
        movzx_rm8(0, 6, 0),
        and_ri(0, 3),
        mov_rr(1, 0),
        shl_ri(1, 1),
        add_rr(1, 0),
        shl_ri(1, 2),
        add_rr(1, 15),
        add_ri(1, 1408),
        mov_mr(4, 280, 1),
        pxor_xx(0, 0),
        movdqu_mx(4, 128, 0),
        movdqu_mx(4, 144, 0),
        movdqu_mx(5, 0, 0),
        movdqu_mx(5, 80, 0),
        movdqu_mx(5, 96, 0),
        xor_rr(0, 0),
        mov_mr(4, 312, 0),
        mov_rm(0, 4, 304),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vr_ystart"),
        mov_ri(0, 24),
        mov_mr(4, 56, 0),
        xor_rr(8, 8),
        mov_mr(4, 72, 8),
        mov_rr(10, 15),
        add_ri(10, 264),
        mov_rr(0, 4),
        add_ri(0, 128),
        mov_mr(4, 80, 0),
        mov_rm(6, 4, 280),
        movzx_rm16(0, 6, 4),
        mov_mr(4, 88, 0),
        movzx_rm16(0, 6, 6),
        mov_mr(4, 96, 0),
        mov_rm(9, 4, 288),
        shr_ri(9, 8),
        and_ri(9, 1),
        mov_rm(1, 4, 296),
        shr_ri(1, 8),
        and_ri(1, 1),
        add_rr(9, 1),
        mov_rr(0, 9),
        shl_ri(0, 3),
        add_rr(0, 9),
        add_rr(0, 9),
        add_rr(9, 0),
        jmp("Lr5vr_dec_blk"),
        label("Lr5vr_blk_ret"),
        mov_rm(0, 4, 56),
        cmp_ri(0, 24),
        jcc("ne", "Lr5vr_fin_yuv"),
        xor_rr(6, 6),
        cmp_ri(8, 0),
        jcc("e", "Lr5vr_yza"),
        mov_ri(6, 256),
        label("Lr5vr_yza"),
        mov_rm(0, 4, 288),
        and_ri(0, -257),
        or_rr(0, 6),
        mov_mr(4, 288, 0),
        mov_rm(0, 4, 296),
        and_ri(0, -257),
        or_rr(0, 6),
        mov_mr(4, 296, 0),
        cmp_ri(8, 0),
        jcc("e", "Lr5vr_ystart"),
        mov_ri(0, 1),
        mov_mr(4, 312, 0)
    );
    let a4 = xa_asm(
        xa_r5v_row_wht_onto(a0),
        label("Lr5vr_ystart"),
        mov_rm(6, 4, 280),
        mov_rm(7, 4, 304),
        mov_ri(1, 1),
        mov_rr(10, 15),
        cmp_ri(7, 0),
        jcc("e", "Lr5vr_ysa"),
        xor_rr(1, 1),
        add_ri(10, 792),
        label("Lr5vr_ysa"),
        mov_mr(4, 72, 1),
        movzx_rm16(1, 6, 0),
        mov_mr(4, 88, 1),
        movzx_rm16(1, 6, 2),
        mov_mr(4, 96, 1),
        xor_rr(0, 0),
        mov_mr(4, 56, 0),
        label("Lr5vr_blp"),
        mov_rm(0, 4, 56),
        cmp_ri(0, 24),
        jcc("ae", "Lr5vr_mbdone"),
        cmp_ri(0, 16),
        jcc("ne", "Lr5vr_bctx"),
        mov_rm(6, 4, 280),
        xor_rr(1, 1),
        mov_mr(4, 72, 1),
        mov_rr(10, 15),
        add_ri(10, 528),
        movzx_rm16(1, 6, 8),
        mov_mr(4, 88, 1),
        movzx_rm16(1, 6, 10),
        mov_mr(4, 96, 1),
        label("Lr5vr_bctx"),
        mov_rr(6, 0),
        shl_ri(6, 5),
        add_rr(6, 5),
        add_ri(6, 128),
        mov_mr(4, 80, 6),
        mov_rr(6, 0),
        add_rr(6, 15),
        movzx_rm8(6, 6, 1344),
        mov_rr(1, 6),
        and_ri(1, 15),
        mov_rm(9, 4, 288),
        shr_rcl(9),
        and_ri(9, 1),
        mov_rr(1, 6),
        shr_ri(1, 4),
        mov_rm(7, 4, 296),
        shr_rcl(7),
        and_ri(7, 1),
        add_rr(9, 7),
        mov_rr(1, 9),
        shl_ri(1, 3),
        add_rr(1, 9),
        add_rr(1, 9),
        add_rr(9, 1),
        mov_rm(8, 4, 72),
        jmp("Lr5vr_dec_blk"),
        label("Lr5vr_fin_yuv"),
        cmp_ri(8, 0),
        jcc("ne", "Lr5vr_fynz"),
        cmp_ri(9, 0),
        jcc("e", "Lr5vr_bnx"),
        label("Lr5vr_fynz"),
        mov_rr(6, 0),
        add_rr(6, 5),
        mov_mr8(6, 80, 8),
        mov_rm(7, 4, 72),
        xor_rr(11, 11),
        cmp_rr(8, 7),
        jcc("le", "Lr5vr_fnz"),
        mov_ri(11, 1),
        label("Lr5vr_fnz"),
        cmp_ri(11, 0),
        jcc("ne", "Lr5vr_updnt"),
        cmp_ri(9, 0),
        jcc("e", "Lr5vr_chdc_chk"),
        label("Lr5vr_updnt"),
        mov_rr(6, 0),
        add_rr(6, 15),
        movzx_rm8(6, 6, 1344),
        mov_rr(1, 6),
        and_ri(1, 15),
        mov_ri(2, 1),
        shl_rcl(2),
        mov_rr(9, 2),
        xor_ri(9, -1),
        mov_rm(1, 4, 288),
        and_rr(1, 9),
        cmp_ri(11, 0),
        jcc("e", "Lr5vr_nta"),
        or_rr(1, 2),
        label("Lr5vr_nta"),
        mov_mr(4, 288, 1),
        mov_rr(1, 6),
        shr_ri(1, 4),
        mov_ri(2, 1),
        shl_rcl(2),
        mov_rr(9, 2),
        xor_ri(9, -1),
        mov_rm(1, 4, 296),
        and_rr(1, 9),
        cmp_ri(11, 0),
        jcc("e", "Lr5vr_nla"),
        or_rr(1, 2),
        label("Lr5vr_nla"),
        mov_mr(4, 296, 1),
        label("Lr5vr_chdc_chk"),
        cmp_ri(8, 1),
        jcc("g", "Lr5vr_shz"),
        cmp_ri(7, 1),
        jcc("e", "Lr5vr_chdc"),
        cmp_ri(8, 1),
        jcc("ne", "Lr5vr_bnx"),
        label("Lr5vr_chdc"),
        mov_rm(11, 4, 80),
        cmp_ri(7, 1),
        jcc("ne", "Lr5vr_chdcr"),
        mov_rm(2, 4, 312),
        cmp_ri(2, 0),
        jcc("ne", "Lr5vr_chdcr"),
        xor_rr(2, 2),
        mov_mr16(11, 0, 2),
        jmp("Lr5vr_bnx"),
        label("Lr5vr_chdcr")
    );
    let a5 = xa_asm(
        xa_r4x_raw(a4, vec![73, 15, 191, 19]),
        cmp_ri(2, 0),
        jcc("e", "Lr5vr_bnx"),
        label("Lr5vr_shz"),
        mov_ri(2, 1),
        mov_mr8(5, 0, 2),
        label("Lr5vr_bnx"),
        add_ri(0, 1),
        mov_mr(4, 56, 0),
        jmp("Lr5vr_blp"),
        label("Lr5vr_mbdone"),
        mov_rm(0, 4, 256),
        shl_ri(0, 1),
        mov_rm(11, 4, 240),
        add_rr(0, 11),
        mov_rm(7, 4, 288),
        mov_mr16(0, 64, 7),
        label("Lr5vr_mnext"),
        mov_rm(0, 4, 256),
        add_ri(0, 1),
        mov_mr(4, 256, 0),
        jmp("Lr5vr_mloop")
    );
    let a6 = xa_r5v_dec_blk_param(a5, "Lr5vr_", None);
    let a7 = xa_asm(
        a6,
        label("Lr5vr_eof"),
        mov_rm(3, 4, 8),
        mov_rm(12, 4, 16),
        mov_rm(13, 4, 24),
        mov_rm(14, 4, 32),
        mov_rm(0, 4, 232),
        mov_mr(4, 296, 0),
        mov_ri(7, 2),
        jmp("Lr5vr_fin"),
        label("Lr5vr_allok"),
        mov_ri(7, 1),
        label("Lr5vr_fin"),
        cmp_ri(14, 52),
        jcc("le", "Lr5vr_fok"),
        mov_rm(2, 4, 0),
        cmp_rr(3, 2),
        jcc("be", "Lr5vr_fok"),
        sub_ri(14, 8),
        sub_ri(3, 1),
        label("Lr5vr_fok"),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vr_sho"),
        xor_rr(12, 12),
        jmp("Lr5vr_shod"),
        label("Lr5vr_sho"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shr_rcl(12),
        label("Lr5vr_shod"),
        mov_rm(5, 4, 240),
        mov_rm(2, 4, 0),
        sub_rr(3, 2),
        add_ri(13, 1),
        mov_mr(5, 0, 3),
        mov_mr(5, 8, 12),
        mov_mr(5, 16, 13),
        mov_mr(5, 24, 14),
        mov_rm(0, 4, 256),
        mov_mr(5, 40, 0),
        mov_rm(0, 4, 296),
        mov_mr(5, 48, 0),
        mov_mr(5, 56, 7),
        add_ri(4, 832),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    );
    a7
}

/// Emit `Lr5j_prog_dc` (flt 15 bpp=9, invoked via flt 19 mode 3):
/// Progressive 4:2:0 interleaved DC First (Ah==0) and DC Refine (Ah>0) across all mrows*mc MCUs in ONE call!
/// Entry: r11=0, rsi=dp(dc_buf), rdx=rp(data), rcx=pp(dc_htab: [t0_f(4096)|t1_f(4096)|t0_s(512)|t1_s(512)]), r8=st_off.
/// State at [dp+st_off]: +0=pos, +8=ah, +16=al, +24=mc|(mrows<<16)|(bw0<<32)|(bw1<<48), +32=off1, +40=off2, +48=tds, +56=send/status.
pub fn xa_r5x_jpeg_prog_dc_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5j_prog_dc"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 160),
        mov_mr(4, 0, 6),
        mov_mr(4, 8, 2),
        mov_rr(15, 1),
        add_rr(8, 6),
        mov_mr(4, 16, 8),
        mov_rm(3, 8, 0),
        add_rr(3, 2),
        mov_rm(0, 8, 8),
        mov_mr(4, 32, 0),
        mov_rm(0, 8, 16),
        mov_mr(4, 24, 0),
        mov_rm(0, 8, 24),
        mov_rr(1, 0),
        and_ri(1, 65535),
        mov_mr(4, 48, 1),
        mov_rr(1, 0),
        shr_ri(1, 16),
        and_ri(1, 65535),
        mov_mr(4, 56, 1),
        mov_rr(1, 0),
        shr_ri(1, 32),
        and_ri(1, 65535),
        mov_mr(4, 64, 1),
        shr_ri(0, 48),
        and_ri(0, 65535),
        mov_mr(4, 72, 0),
        mov_rm(0, 8, 32),
        mov_mr(4, 80, 0),
        mov_rm(0, 8, 40),
        mov_mr(4, 88, 0),
        mov_rm(0, 8, 48),
        mov_rr(1, 0),
        and_ri(1, 1),
        mov_mr(4, 96, 1),
        mov_rr(1, 0),
        shr_ri(1, 8),
        and_ri(1, 1),
        mov_mr(4, 104, 1),
        shr_ri(0, 16),
        and_ri(0, 1),
        mov_mr(4, 112, 0),
        mov_rm(0, 8, 56),
        add_rr(0, 2),
        mov_mr(4, 40, 0),
        mov_rr(5, 0),
        sub_ri(5, 4),
        xor_rr(12, 12),
        xor_rr(13, 13),
        mov_mr(4, 120, 12),
        mov_mr(4, 136, 12),
        mov_mr(4, 144, 12),
        mov_mr(4, 152, 12),
        label("Lr5jpd_mylp"),
        mov_rm(0, 4, 120),
        mov_rm(1, 4, 56),
        cmp_rr(0, 1),
        jcc("ae", "Lr5jpd_ok"),
        xor_rr(0, 0),
        mov_mr(4, 128, 0),
        label("Lr5jpd_mxlp"),
        mov_rm(0, 4, 128),
        mov_rm(1, 4, 48),
        cmp_rr(0, 1),
        jcc("ae", "Lr5jpd_mynx"),
        mov_rm(0, 4, 32),
        cmp_ri(0, 0),
        jcc("ne", "Lr5jpd_ref"),
        xor_rr(14, 14),
        label("Lr5jpd_blp"),
        cmp_ri(14, 6),
        jcc("ae", "Lr5jpd_mxnx")
    );
    let a1 = xa_r5p_ac_refill(a0, "Lr5jpd_rok", "Lr5jpd_rsl", "Lr5jpd_rlp", "Lr5jpd_rff", "Lr5jpd_rdn");
    let a2 = xa_asm(
        a1,
        xor_rr(7, 7),
        cmp_ri(14, 4),
        jcc("b", "Lr5jpd_c0"),
        mov_rr(7, 14),
        sub_ri(7, 3),
        label("Lr5jpd_c0"),
        mov_rr(11, 7),
        shl_ri(11, 3),
        add_rr(11, 4),
        mov_rm(6, 11, 96),
        mov_rr(10, 6),
        shl_ri(10, 12),
        add_rr(10, 15),
        mov_rr(9, 6),
        shl_ri(9, 9),
        add_ri(9, 8192),
        cmp_ri(13, 10),
        jcc("b", "Lr5jpd_sl"),
        mov_rr(1, 13),
        sub_ri(1, 10),
        mov_rr(0, 12),
        shr_rcl(0),
        and_ri(0, 1023),
        shl_ri(0, 2),
        add_rr(0, 10),
        mov_rm32(0, 0, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5jpd_sl"),
        mov_rr(1, 0),
        and_ri(1, 31),
        cmp_rr(1, 13),
        jcc("a", "Lr5jpd_rb"),
        mov_rr(6, 0),
        and_ri(6, 32),
        cmp_ri(6, 0),
        jcc("e", "Lr5jpd_unf"),
        sub_rr(13, 1),
        shr_ri(0, 10),
        sub_ri(0, 2048),
        jmp("Lr5jpd_have"),
        label("Lr5jpd_sl"),
        mov_ri(8, 1),
        label("Lr5jpd_sllp"),
        cmp_ri(8, 16),
        jcc("a", "Lr5jpd_rb"),
        cmp_rr(8, 13),
        jcc("a", "Lr5jpd_rb"),
        mov_rr(1, 13),
        sub_rr(1, 8),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(1, 8),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(0, 11),
        mov_rr(11, 8),
        sub_ri(11, 1),
        shl_ri(11, 2),
        add_rr(11, 9),
        add_rr(11, 15),
        mov_rm32(6, 11, 0),
        movsx_rr(32, 6, 6),
        cmp_rr(0, 6),
        jcc("ge", "Lr5jpd_slnx"),
        mov_rm32(2, 11, 64),
        movsx_rr(32, 2, 2),
        add_rr(0, 2),
        cmp_ri(0, 0),
        jcc("l", "Lr5jpd_rb"),
        cmp_ri(0, 255),
        jcc("a", "Lr5jpd_rb"),
        sub_rr(13, 8),
        add_rr(0, 15),
        add_rr(0, 9),
        movzx_rm8(0, 0, 128),
        jmp("Lr5jpd_sym"),
        label("Lr5jpd_slnx"),
        add_ri(8, 1),
        jmp("Lr5jpd_sllp"),
        label("Lr5jpd_unf"),
        sub_rr(13, 1),
        shr_ri(0, 6),
        label("Lr5jpd_sym"),
        cmp_ri(0, 11),
        jcc("a", "Lr5jpd_rb"),
        cmp_ri(0, 0),
        jcc("e", "Lr5jpd_have"),
        mov_rr(9, 0)
    );
    let a3 = xa_r5p_ac_refill(a2, "Lr5jpd_raok", "Lr5jpd_rasl", "Lr5jpd_ralp", "Lr5jpd_raff", "Lr5jpd_radn");
    let a4 = xa_asm(
        a3,
        cmp_rr(9, 13),
        jcc("a", "Lr5jpd_rb"),
        sub_rr(13, 9),
        mov_rr(1, 13),
        mov_rr(0, 12),
        shr_rcl(0),
        mov_rr(1, 9),
        mov_ri(11, 1),
        shl_rcl(11),
        sub_ri(11, 1),
        and_rr(0, 11),
        mov_rr(1, 9),
        sub_ri(1, 1),
        mov_ri(6, 1),
        shl_rcl(6),
        mov_rr(2, 0),
        sub_rr(2, 11),
        cmp_rr(0, 6),
        cmovcc("b", 0, 2),
        label("Lr5jpd_have"),
        mov_rr(11, 7),
        shl_ri(11, 3),
        add_rr(11, 4),
        mov_rm(2, 11, 136),
        add_rr(0, 2),
        mov_mr(11, 136, 0),
        mov_rm(1, 4, 24),
        shl_rcl(0),
        mov_rm(6, 4, 120),
        mov_rm(2, 4, 128),
        cmp_ri(14, 4),
        jcc("ae", "Lr5jpd_stuv"),
        shl_ri(6, 1),
        cmp_ri(14, 2),
        jcc("b", "Lr5jpd_sty0"),
        add_ri(6, 1),
        label("Lr5jpd_sty0"),
        shl_ri(2, 1),
        mov_rr(1, 14),
        and_ri(1, 1),
        add_rr(2, 1),
        mov_rm(11, 4, 64),
        imul_rr(6, 11),
        add_rr(6, 2),
        shl_ri(6, 1),
        mov_rm(11, 4, 0),
        add_rr(6, 11),
        mov_mr16(6, 0, 0),
        jmp("Lr5jpd_bnx"),
        label("Lr5jpd_stuv"),
        mov_rm(11, 4, 72),
        imul_rr(6, 11),
        add_rr(6, 2),
        shl_ri(6, 1),
        mov_rm(11, 4, 80),
        cmp_ri(14, 4),
        jcc("e", "Lr5jpd_stcb"),
        mov_rm(11, 4, 88),
        label("Lr5jpd_stcb"),
        add_rr(6, 11),
        mov_rm(11, 4, 0),
        add_rr(6, 11),
        mov_mr16(6, 0, 0),
        label("Lr5jpd_bnx"),
        add_ri(14, 1),
        jmp("Lr5jpd_blp"),
        label("Lr5jpd_ref")
    );
    let a5 = xa_r5p_ac_refill(a4, "Lr5jpd_rfok", "Lr5jpd_rfsl", "Lr5jpd_rflp", "Lr5jpd_rfff", "Lr5jpd_rfdn");
    let a6 = xa_asm(
        a5,
        cmp_ri(13, 6),
        jcc("b", "Lr5jpd_rb"),
        sub_ri(13, 6),
        mov_rr(1, 13),
        mov_rr(8, 12),
        shr_rcl(8),
        mov_rm(1, 4, 24),
        mov_ri(9, 1),
        shl_rcl(9),
        mov_rm(6, 4, 120),
        shl_ri(6, 1),
        mov_rm(11, 4, 64),
        imul_rr(6, 11),
        mov_rm(2, 4, 128),
        shl_ri(2, 1),
        add_rr(6, 2),
        shl_ri(6, 1),
        mov_rm(10, 4, 0),
        add_rr(6, 10),
        shl_ri(11, 1),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 32),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(6, 0, 0),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 16),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(6, 2, 0),
        add_rr(6, 11),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 8),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(6, 0, 0),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 4),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(6, 2, 0),
        mov_rm(6, 4, 120),
        mov_rm(11, 4, 72),
        imul_rr(6, 11),
        mov_rm(2, 4, 128),
        add_rr(6, 2),
        shl_ri(6, 1),
        mov_rm(7, 4, 80),
        add_rr(7, 6),
        add_rr(7, 10),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 2),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(7, 0, 0),
        mov_rm(7, 4, 88),
        add_rr(7, 6),
        add_rr(7, 10),
        xor_rr(0, 0),
        mov_rr(2, 8),
        and_ri(2, 1),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 9),
        mov_mr16(7, 0, 0),
        label("Lr5jpd_mxnx"),
        mov_rm(0, 4, 128),
        add_ri(0, 1),
        mov_mr(4, 128, 0),
        jmp("Lr5jpd_mxlp"),
        label("Lr5jpd_mynx"),
        mov_rm(0, 4, 120),
        add_ri(0, 1),
        mov_mr(4, 120, 0),
        jmp("Lr5jpd_mylp"),
        label("Lr5jpd_rb"),
        mov_ri(7, 2),
        jmp("Lr5jpd_fin"),
        label("Lr5jpd_ok"),
        mov_ri(7, 1),
        label("Lr5jpd_fin"),
        mov_rm(8, 4, 16),
        mov_rm(2, 4, 8),
        sub_rr(3, 2),
        mov_rr(0, 13),
        shr_ri(0, 3),
        sub_rr(3, 0),
        mov_mr(8, 0, 3),
        mov_mr(8, 56, 7),
        add_ri(4, 160),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        jmp(29)
    );
    a6
}

/// Callable SSE2 sz x sz (16x16 or 8x8) VP8 intra predictor `Lr5v_pred_sq` (0=DC, 1=TM, 2=V, 3=H, exact RFC 6386!).
// local
fn xa_r5v_pred_sq_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_pred_sq"),
        cmp_ri(0, 0),
        jcc("ne", "Lr5ps_nv"),
        mov_rr(1, 8),
        or_rr(1, 10),
        cmp_ri(1, 0),
        jcc("ne", "Lr5ps_dcs"),
        mov_ri(0, 128),
        jmp("Lr5ps_fill"),
        label("Lr5ps_dcs"),
        xor_rr(0, 0),
        cmp_ri(8, 0),
        jcc("e", "Lr5ps_dcl"),
        mov_rr(2, 7),
        sub_rr(2, 15),
        pxor_xx(0, 0),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_dct8"),
        movdqu_xm(1, 2, 0)
    );
    let a0s = xa_asm(xa_r4x_raw(a0, vec![102, 15, 246, 200]), pshufd_xxi(2, 1, 78));
    let a0s2 = xa_asm(
        xa_r4x_raw(a0s, vec![102, 15, 212, 202]),
        movq_rx(0, 1),
        jmp("Lr5ps_dcl"),
        label("Lr5ps_dct8"),
        mov_rm(6, 2, 0),
        movq_xr(1, 6)
    );
    let a0s3 = xa_asm(
        xa_r4x_raw(a0s2, vec![102, 15, 246, 200]),
        movq_rx(0, 1),
        label("Lr5ps_dcl"),
        cmp_ri(10, 0),
        jcc("e", "Lr5ps_dcd"),
        mov_rr(2, 7),
        sub_ri(2, 1),
        xor_rr(1, 1),
        label("Lr5ps_dclp"),
        cmp_rr(1, 9),
        jcc("ae", "Lr5ps_dcd"),
        movzx_rm8(6, 2, 0),
        add_rr(0, 6),
        add_rr(2, 15),
        add_ri(1, 1),
        jmp("Lr5ps_dclp"),
        label("Lr5ps_dcd"),
        mov_rr(1, 8),
        and_rr(1, 10),
        cmp_ri(1, 0),
        jcc("e", "Lr5ps_dco"),
        add_rr(0, 9),
        mov_ri(1, 4),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_dcsh"),
        mov_ri(1, 5),
        jmp("Lr5ps_dcsh"),
        label("Lr5ps_dco"),
        mov_rr(6, 9),
        shr_ri(6, 1),
        add_rr(0, 6),
        mov_ri(1, 3),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_dcsh"),
        mov_ri(1, 4),
        label("Lr5ps_dcsh"),
        shr_rcl(0),
        label("Lr5ps_fill"),
        and_ri(0, 255),
        mov_ri(1, 72340172838076673),
        imul_rr(0, 1),
        movq_xr(0, 0),
        pshufd_xxi(0, 0, 68),
        mov_rr(2, 7),
        mov_rr(1, 9),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_fe"),
        label("Lr5ps_fs"),
        movdqu_mx(2, 0, 0),
        add_rr(2, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_fs"),
        ret(),
        label("Lr5ps_fe"),
        mov_mr(2, 0, 0),
        add_rr(2, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_fe"),
        ret(),
        label("Lr5ps_nv"),
        cmp_ri(0, 2),
        jcc("ne", "Lr5ps_nh"),
        cmp_ri(8, 0),
        jcc("ne", "Lr5ps_vt"),
        mov_ri(0, 127),
        jmp("Lr5ps_fill"),
        label("Lr5ps_vt"),
        mov_rr(2, 7),
        sub_rr(2, 15),
        mov_rr(3, 7),
        mov_rr(1, 9),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_ve"),
        movdqu_xm(0, 2, 0),
        label("Lr5ps_vs"),
        movdqu_mx(3, 0, 0),
        add_rr(3, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_vs"),
        ret(),
        label("Lr5ps_ve"),
        mov_rm(0, 2, 0),
        label("Lr5ps_vel"),
        mov_mr(3, 0, 0),
        add_rr(3, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_vel"),
        ret(),
        label("Lr5ps_nh"),
        cmp_ri(0, 3),
        jcc("ne", "Lr5ps_tm"),
        cmp_ri(10, 0),
        jcc("ne", "Lr5ps_hl"),
        mov_ri(0, 129),
        jmp("Lr5ps_fill"),
        label("Lr5ps_hl"),
        mov_rr(3, 7),
        mov_rr(1, 9),
        mov_ri(6, 72340172838076673),
        label("Lr5ps_hlp"),
        movzx_rm8(0, 3, -1),
        imul_rr(0, 6),
        mov_mr(3, 0, 0),
        cmp_ri(9, 16),
        jcc("ne", "Lr5ps_hen"),
        mov_mr(3, 8, 0),
        label("Lr5ps_hen"),
        add_rr(3, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_hlp"),
        ret(),
        label("Lr5ps_tm"),
        mov_ri(11, 127),
        cmp_ri(8, 0),
        jcc("e", "Lr5ps_tlt"),
        mov_ri(11, 129),
        cmp_ri(10, 0),
        jcc("e", "Lr5ps_tlt"),
        mov_rr(2, 7),
        sub_rr(2, 15),
        movzx_rm8(11, 2, -1),
        label("Lr5ps_tlt"),
        pxor_xx(4, 4),
        cmp_ri(8, 0),
        jcc("ne", "Lr5ps_tmt"),
        mov_ri(0, 8323199),
        movq_xr(1, 0),
        pshufd_xxi(1, 1, 0),
        movdqa_xx(2, 1),
        jmp("Lr5ps_tml"),
        label("Lr5ps_tmt"),
        mov_rr(2, 7),
        sub_rr(2, 15),
        movdqu_xm(1, 2, 0),
        movdqa_xx(2, 1)
    );
    let a1 = xa_asm(
        xa_r4x_raw(a0s3, vec![102, 15, 96, 204, 102, 15, 104, 212]),
        label("Lr5ps_tml"),
        mov_rr(3, 7),
        mov_rr(1, 9),
        label("Lr5ps_tmlp"),
        mov_ri(0, 129),
        cmp_ri(10, 0),
        jcc("e", "Lr5ps_tmlv"),
        movzx_rm8(0, 3, -1),
        label("Lr5ps_tmlv"),
        sub_rr(0, 11),
        movq_xr(3, 0)
    );
    let a2 = xa_asm(
        xa_r4x_raw(xa_asm(xa_r4x_raw(a1, vec![242, 15, 112, 219, 0, 102, 15, 108, 219]), movdqa_xx(0, 1)), vec![102, 15, 237, 195]),
        cmp_ri(9, 16),
        jcc("e", "Lr5ps_tms")
    );
    let a3 = xa_asm(
        xa_r4x_raw(a2, vec![102, 15, 103, 192]),
        movq_rx(0, 0),
        mov_mr(3, 0, 0),
        jmp("Lr5ps_tmnx"),
        label("Lr5ps_tms"),
        movdqa_xx(4, 2)
    );
    let a4 = xa_asm(
        xa_r4x_raw(a3, vec![102, 15, 237, 227, 102, 15, 103, 196]),
        movdqu_mx(3, 0, 0),
        label("Lr5ps_tmnx"),
        add_rr(3, 15),
        sub_ri(1, 1),
        jcc("ne", "Lr5ps_tmlp"),
        ret()
    );
    a4
}

/// Frameless direct-branch fast paths for 4x4 modes 0 (DC), 1 (TM), 2 (VE), and 3..9 (0-branch pshufb).
// local
fn xa_r5v_pred4x4_fast(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_pred_four"),
        mov_rr(2, 7),
        sub_rr(2, 15),
        cmp_ri(0, 2),
        jcc("ae", "Lr5pf_ge2"),
        mov_rr(6, 8),
        and_ri(6, 3),
        cmp_ri(6, 3),
        jcc("ne", "Lr5pf_gslow"),
        cmp_ri(0, 0),
        jcc("ne", "Lr5pf_ftm"),
        movzx_rm8(0, 2, 0),
        movzx_rm8(1, 2, 1),
        add_rr(0, 1),
        movzx_rm8(1, 2, 2),
        add_rr(0, 1),
        movzx_rm8(1, 2, 3),
        add_rr(0, 1),
        mov_rr(3, 7),
        movzx_rm8(1, 3, -1),
        add_rr(0, 1),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        add_rr(0, 1),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        add_rr(0, 1),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        add_rr(0, 1),
        add_ri(0, 4),
        shr_ri(0, 3),
        mov_ri(1, 16843009),
        imul_rr(0, 1),
        mov_rr(3, 7),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        ret(),
        label("Lr5pf_ftm"),
        pxor_xx(4, 4),
        mov_rm32(0, 2, 0),
        movq_xr(1, 0)
    );
    let a0t = xa_asm(
        xa_r4x_raw(a0, vec![102, 15, 96, 204]),
        movzx_rm8(0, 2, -1),
        movq_xr(2, 0),
        mov_rr(3, 7),
        movzx_rm8(0, 3, -1),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        shl_ri(1, 16),
        or_rr(0, 1),
        movq_xr(0, 0),
        add_rr(3, 15),
        movzx_rm8(6, 3, -1),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        shl_ri(1, 16),
        or_rr(6, 1),
        movq_xr(3, 6)
    );
    xa_asm(
        xa_r4x_raw(a0t, vec![
            242,
            15,
            112,
            210,
            0,
            102,
            15,
            108,
            210,
            102,
            15,
            108,
            201,
            102,
            15,
            249,
            202,
            102,
            15,
            97,
            192,
            102,
            15,
            98,
            192,
            102,
            15,
            97,
            219,
            102,
            15,
            98,
            219,
            102,
            15,
            237,
            193,
            102,
            15,
            237,
            217,
            102,
            15,
            103,
            195
        ]),
        movq_rx(0, 0),
        pshufd_xxi(0, 0, 78),
        movq_rx(2, 0),
        mov_rr(3, 7),
        mov_mr32(3, 0, 0),
        shr_ri(0, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        shr_ri(2, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        ret()
    )
}

/// Callable exact RFC 6386 4x4 VP8 intra predictor `Lr5v_pred_four` (ALL 10 modes 0..9!).
/// Zero-STLF register border build (r10=lo8 [L3,L3,L2,L1,L0,A,T0,T1], r11=hi8 [T2,T3,R0..R3,R3,0]) -> direct movq+punpcklqdq!
// local
fn xa_r5v_pred4x4_onto(acc: Val) -> Val {
    let a0v = xa_asm(
        xa_r5v_pred4x4_fast(acc),
        label("Lr5pf_ge2"),
        mov_rr(6, 8),
        and_ri(6, 7),
        cmp_ri(6, 7),
        jcc("ne", "Lr5pf_gslow"),
        cmp_ri(0, 2),
        jcc("ne", "Lr5pf_g39"),
        lea_rip(1, "Lr5v_lpf_consts")
    );
    let a0ve = xa_asm(
        xa_r4x_raw(xa_asm(
            xa_r4x_raw(xa_asm(
                xa_r4x_raw(a0v, vec![243, 15, 126, 66, 255]),
                movdqa_xx(1, 0),
                movdqa_xx(2, 0),
                movdqu_xm(4, 1, 96)
            ), vec![102, 15, 115, 217, 1, 102, 15, 115, 218, 2]),
            movdqa_xx(5, 0)
        ), vec![
            102,
            15,
            239,
            234,
            102,
            15,
            219,
            236,
            102,
            15,
            224,
            194,
            102,
            15,
            248,
            197,
            102,
            15,
            224,
            193,
            102,
            15,
            126,
            192
        ]),
        mov_rr(3, 7),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        ret(),
        label("Lr5pf_g39"),
        mov_rr(3, 7),
        movzx_rm8(10, 3, -1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        or_rr(10, 1),
        mov_rm(1, 2, -1),
        mov_rr(6, 1),
        shl_ri(6, 40),
        or_rr(10, 6),
        mov_rr(11, 1),
        shr_ri(11, 24),
        movzx_rm8(1, 2, 7),
        mov_rr(6, 1),
        shl_ri(6, 40),
        or_rr(11, 6),
        shl_ri(1, 48),
        or_rr(11, 1),
        jmp("Lr5pf_avgs"),
        label("Lr5pf_gslow"),
        mov_ri(10, 129),
        mov_rr(1, 10),
        shl_ri(1, 8),
        or_rr(10, 1),
        mov_rr(1, 10),
        shl_ri(1, 16),
        or_rr(10, 1),
        shl_ri(10, 8),
        or_ri(10, 129),
        mov_rr(6, 8),
        and_ri(6, 2),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_la"),
        mov_rr(3, 7),
        movzx_rm8(10, 3, -1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        add_rr(3, 15),
        movzx_rm8(1, 3, -1),
        or_rr(10, 1),
        shl_ri(10, 8),
        or_rr(10, 1),
        label("Lr5pf_la"),
        mov_ri(1, 127),
        mov_rr(6, 8),
        and_ri(6, 3),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_xa"),
        cmp_ri(6, 2),
        jcc("e", "Lr5pf_xa"),
        mov_ri(1, 129),
        cmp_ri(6, 3),
        jcc("ne", "Lr5pf_xa"),
        movzx_rm8(1, 2, -1),
        label("Lr5pf_xa"),
        shl_ri(1, 40),
        or_rr(10, 1),
        mov_ri(1, 2139062143),
        mov_rr(6, 8),
        and_ri(6, 1),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_ta"),
        mov_rm32(1, 2, 0),
        label("Lr5pf_ta"),
        mov_rr(11, 1),
        shr_ri(11, 16),
        shl_ri(1, 48),
        or_rr(10, 1),
        mov_ri(1, 2139062143),
        mov_rr(6, 8),
        and_ri(6, 4),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_arb"),
        mov_rr(6, 8),
        and_ri(6, 1),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_ard"),
        mov_rm32(1, 2, 4),
        jmp("Lr5pf_ard"),
        label("Lr5pf_arb"),
        mov_rr(6, 8),
        and_ri(6, 8),
        cmp_ri(6, 0),
        jcc("e", "Lr5pf_ard"),
        mov_rr(3, 8),
        shr_ri(3, 5),
        shl_ri(3, 2),
        imul_rr(3, 15),
        mov_rr(6, 2),
        sub_rr(6, 3),
        mov_rr(3, 8),
        and_ri(3, 16),
        cmp_ri(3, 0),
        jcc("e", "Lr5pf_arc"),
        mov_rm32(1, 6, 4),
        jmp("Lr5pf_ard"),
        label("Lr5pf_arc"),
        movzx_rm8(1, 6, 3),
        mov_rr(3, 1),
        shl_ri(3, 8),
        or_rr(1, 3),
        mov_rr(3, 1),
        shl_ri(3, 16),
        or_rr(1, 3),
        label("Lr5pf_ard"),
        mov_rr(6, 1),
        shl_ri(6, 16),
        or_rr(11, 6),
        shr_ri(1, 24),
        shl_ri(1, 48),
        or_rr(11, 1),
        cmp_ri(0, 0),
        jcc("ne", "Lr5pf_ma"),
        sub_ri(4, 16),
        mov_mr(4, 0, 10),
        mov_mr(4, 8, 11),
        movzx_rm8(0, 4, 1),
        movzx_rm8(1, 4, 2),
        add_rr(0, 1),
        movzx_rm8(1, 4, 3),
        add_rr(0, 1),
        movzx_rm8(1, 4, 4),
        add_rr(0, 1),
        movzx_rm8(1, 4, 6),
        add_rr(0, 1),
        movzx_rm8(1, 4, 7),
        add_rr(0, 1),
        movzx_rm8(1, 4, 8),
        add_rr(0, 1),
        movzx_rm8(1, 4, 9),
        add_rr(0, 1),
        add_ri(0, 4),
        shr_ri(0, 3),
        mov_ri(1, 16843009),
        imul_rr(0, 1),
        mov_rr(3, 7),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        mov_mr32(3, 0, 0),
        add_ri(4, 16),
        ret(),
        label("Lr5pf_ma"),
        cmp_ri(0, 1),
        jcc("ne", "Lr5pf_avgs"),
        sub_ri(4, 16),
        mov_mr(4, 0, 10),
        mov_mr(4, 8, 11),
        pxor_xx(4, 4),
        mov_rm32(0, 4, 6),
        movq_xr(1, 0)
    );
    let a1 = xa_asm(
        xa_r4x_raw(a0ve, vec![102, 15, 96, 204]),
        movzx_rm8(0, 4, 5),
        mov_rr(1, 0),
        shl_ri(1, 16),
        or_rr(0, 1),
        movq_xr(2, 0),
        pshufd_xxi(2, 2, 0)
    );
    let a2 = xa_asm(
        xa_r4x_raw(a1, vec![102, 15, 249, 202]),
        mov_rr(3, 7),
        mov_ri(6, 4),
        label("Lr5pf_tml"),
        mov_rr(11, 4),
        add_rr(11, 6),
        movzx_rm8(0, 11, 0),
        mov_rr(1, 0),
        shl_ri(1, 16),
        or_rr(0, 1),
        movq_xr(0, 0),
        pshufd_xxi(0, 0, 0)
    );
    let a3 = xa_asm(
        xa_r4x_raw(a2, vec![102, 15, 237, 193, 102, 15, 103, 192]),
        movq_rx(0, 0),
        mov_mr32(3, 0, 0),
        add_rr(3, 15),
        sub_ri(6, 1),
        jcc("ne", "Lr5pf_tml"),
        add_ri(4, 16),
        ret(),
        label("Lr5pf_avgs"),
        movq_xr(0, 10),
        movq_xr(1, 11)
    );
    let a4 = xa_asm(xa_r4x_raw(a3, vec![102, 15, 108, 193]), movdqa_xx(1, 0), movdqa_xx(2, 0), movdqa_xx(3, 0));
    let a4b = xa_asm(
        xa_r4x_raw(a4, vec![102, 15, 115, 217, 1, 102, 15, 115, 218, 2, 102, 15, 224, 217]),
        lea_rip(1, "Lr5v_lpf_consts"),
        movdqu_xm(4, 1, 96),
        movdqa_xx(5, 0)
    );
    let a5 = xa_asm(
        xa_r4x_raw(a4b, vec![102, 15, 239, 234, 102, 15, 219, 236, 102, 15, 224, 194, 102, 15, 248, 197, 102, 15, 224, 193]),
        mov_ri(1, 9),
        cmp_ri(0, 9),
        cmovcc("a", 0, 1),
        sub_ri(0, 2),
        shl_ri(0, 5),
        lea_rip(1, "Lr5pf_shuf"),
        add_rr(1, 0),
        movdqu_xm(4, 1, 0),
        movdqu_xm(5, 1, 16)
    );
    xa_asm(
        xa_r4x_raw(a5, vec![102, 15, 56, 0, 196, 102, 15, 56, 0, 221, 102, 15, 235, 195]),
        movq_rx(1, 0),
        pshufd_xxi(0, 0, 78),
        movq_rx(2, 0),
        mov_rr(3, 7),
        mov_mr32(3, 0, 1),
        shr_ri(1, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 1),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        shr_ri(2, 32),
        add_rr(3, 15),
        mov_mr32(3, 0, 2),
        ret()
    )
}

/// Emit `Lr5v_vp8_row_recon` (bit16=1,bit17=1,bit18=1 in rt_r5_vp8_lpf_hw):
/// Reconstructs an ENTIRE macroblock row (mb_x = 0..r5_done-1) of Y (kind=0), U (kind=1), or V (kind=2) in ONE call!
pub fn xa_r5x_vp8_row_recon_onto(acc: Val) -> Val {
    let a0 = xa_asm(
        acc,
        label("Lr5v_vp8_row_recon"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 128),
        mov_mr(4, 0, 6),
        mov_ri(0, 134154239),
        movq_xr(12, 0),
        pshufd_xxi(12, 12, 0),
        mov_ri(0, -134088703),
        movq_xr(13, 0),
        pshufd_xxi(13, 13, 0),
        mov_ri(0, 1316703867),
        movq_xr(14, 0),
        pshufd_xxi(14, 14, 0),
        mov_ri(0, -1970500980),
        movq_xr(15, 0),
        pshufd_xxi(15, 15, 0),
        mov_rr(0, 11),
        and_ri(0, 3),
        mov_mr(4, 24, 0),
        mov_rr(0, 11),
        shr_ri(0, 2),
        and_ri(0, 1),
        mov_mr(4, 32, 0),
        mov_rr(0, 11),
        shr_ri(0, 4),
        and_ri(0, 4095),
        mov_mr(4, 40, 0),
        shl_ri(0, 1),
        add_ri(0, 71),
        and_ri(0, -8),
        add_rr(0, 2),
        mov_mr(4, 8, 0),
        mov_rr(0, 11),
        shr_ri(0, 16),
        and_ri(0, 4095),
        mov_mr(4, 48, 0),
        mov_rr(15, 11),
        shr_ri(15, 28),
        and_ri(15, 32767),
        add_ri(1, 1456),
        mov_mr(4, 16, 1),
        xor_rr(0, 0),
        mov_mr(4, 56, 0),
        label("Lr5vrr_mlp"),
        mov_rm(0, 4, 56),
        mov_rm(1, 4, 48),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vrr_done"),
        mov_rr(12, 0),
        shl_ri(12, 3),
        sub_rr(12, 0),
        shl_ri(12, 7),
        mov_rm(6, 4, 8),
        add_rr(12, 6),
        mov_rr(5, 0),
        shl_ri(5, 2),
        add_rr(5, 0),
        shl_ri(5, 2),
        mov_rm(2, 4, 16),
        add_rr(5, 2),
        movzx_rm8(1, 5, 1),
        mov_mr(4, 88, 1),
        mov_rm(2, 4, 24),
        cmp_ri(2, 0),
        jcc("ne", "Lr5vrr_uv"),
        mov_rr(13, 0),
        shl_ri(13, 4),
        mov_rm(2, 4, 0),
        add_rr(13, 2),
        movzx_rm8(1, 5, 2),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vrr_if"),
        mov_rr(7, 13),
        movzx_rm8(0, 5, 4),
        mov_rm(8, 4, 32),
        xor_rr(10, 10),
        mov_rm(1, 4, 56),
        cmp_ri(1, 0),
        jcc("e", "Lr5vrr_hla"),
        mov_ri(10, 1),
        label("Lr5vrr_hla"),
        mov_ri(9, 16),
        call("Lr5v_pred_sq"),
        mov_rm(0, 4, 88),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vrr_mnx"),
        movzx_rm8(0, 12, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5vrr_mnx"),
        xor_rr(14, 14),
        label("Lr5vrr_ysl"),
        mov_rr(8, 14),
        add_rr(8, 12),
        movzx_rm8(8, 8, 80),
        mov_rr(10, 14),
        shl_ri(10, 5),
        add_rr(10, 12),
        add_ri(10, 128),
        cmp_ri(8, 0),
        jcc("ne", "Lr5vrr_ysg"),
        movzx_rm16(1, 10, 0),
        cmp_ri(1, 0),
        jcc("e", "Lr5vrr_ysn"),
        label("Lr5vrr_ysg"),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vrr_ysn"),
        add_ri(14, 1),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 3),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vrr_ysl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 16),
        add_rr(13, 1),
        cmp_ri(14, 16),
        jcc("b", "Lr5vrr_ysl"),
        jmp("Lr5vrr_mnx"),
        label("Lr5vrr_if"),
        xor_rr(1, 1),
        mov_rm(2, 4, 32),
        cmp_ri(2, 0),
        jcc("e", "Lr5vrr_fht"),
        or_ri(1, 9),
        label("Lr5vrr_fht"),
        mov_rm(2, 4, 56),
        cmp_ri(2, 0),
        jcc("e", "Lr5vrr_fhl"),
        or_ri(1, 2),
        label("Lr5vrr_fhl"),
        add_ri(2, 1),
        mov_rm(6, 4, 40),
        cmp_rr(2, 6),
        jcc("ae", "Lr5vrr_far"),
        or_ri(1, 16),
        label("Lr5vrr_far"),
        mov_mr(4, 96, 1),
        xor_rr(14, 14),
        label("Lr5vrr_ifl"),
        mov_rr(1, 14),
        shr_ri(1, 2),
        mov_rr(2, 14),
        and_ri(2, 3),
        mov_rr(7, 13),
        mov_rm(8, 4, 96),
        mov_rr(6, 1),
        shl_ri(6, 5),
        or_rr(8, 6),
        cmp_ri(1, 0),
        jcc("e", "Lr5vrr_sya"),
        or_ri(8, 1),
        label("Lr5vrr_sya"),
        cmp_ri(2, 0),
        jcc("e", "Lr5vrr_sxa"),
        or_ri(8, 2),
        label("Lr5vrr_sxa"),
        cmp_ri(2, 3),
        jcc("ae", "Lr5vrr_sxc"),
        or_ri(8, 4),
        label("Lr5vrr_sxc"),
        mov_rr(6, 5),
        add_rr(6, 14),
        movzx_rm8(0, 6, 4),
        call("Lr5v_pred_four"),
        mov_rm(1, 4, 88),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vrr_ifn"),
        mov_rr(8, 14),
        add_rr(8, 12),
        movzx_rm8(8, 8, 80),
        cmp_ri(8, 0),
        jcc("e", "Lr5vrr_ifn"),
        mov_rr(10, 14),
        shl_ri(10, 5),
        add_rr(10, 12),
        add_ri(10, 128),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vrr_ifn"),
        add_ri(14, 1),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 3),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vrr_ifl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 16),
        add_rr(13, 1),
        cmp_ri(14, 16),
        jcc("b", "Lr5vrr_ifl"),
        jmp("Lr5vrr_mnx"),
        label("Lr5vrr_uv"),
        mov_rr(13, 0),
        shl_ri(13, 3),
        mov_rm(1, 4, 0),
        add_rr(13, 1),
        mov_rr(7, 13),
        movzx_rm8(0, 5, 3),
        mov_rm(8, 4, 32),
        xor_rr(10, 10),
        mov_rm(1, 4, 56),
        cmp_ri(1, 0),
        jcc("e", "Lr5vrr_uhl"),
        mov_ri(10, 1),
        label("Lr5vrr_uhl"),
        mov_ri(9, 8),
        call("Lr5v_pred_sq"),
        mov_rm(0, 4, 88),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vrr_mnx"),
        movzx_rm8(0, 12, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5vrr_mnx"),
        mov_ri(14, 16),
        mov_rm(1, 4, 24),
        cmp_ri(1, 1),
        jcc("e", "Lr5vrr_uvb"),
        mov_ri(14, 20),
        label("Lr5vrr_uvb"),
        mov_rr(0, 14),
        add_ri(0, 4),
        mov_mr(4, 96, 0),
        label("Lr5vrr_uvl"),
        mov_rr(8, 14),
        add_rr(8, 12),
        movzx_rm8(8, 8, 80),
        cmp_ri(8, 0),
        jcc("e", "Lr5vrr_uvn"),
        mov_rr(10, 14),
        shl_ri(10, 5),
        add_rr(10, 12),
        add_ri(10, 128),
        mov_rr(7, 13),
        call("Lr5vi_sub"),
        label("Lr5vrr_uvn"),
        add_ri(14, 1),
        add_ri(13, 4),
        mov_rr(1, 14),
        and_ri(1, 1),
        cmp_ri(1, 0),
        jcc("ne", "Lr5vrr_uvl"),
        mov_rr(1, 15),
        shl_ri(1, 2),
        sub_ri(1, 8),
        add_rr(13, 1),
        mov_rm(0, 4, 96),
        cmp_rr(14, 0),
        jcc("b", "Lr5vrr_uvl"),
        label("Lr5vrr_mnx"),
        mov_rm(0, 4, 56),
        add_ri(0, 1),
        mov_mr(4, 56, 0),
        jmp("Lr5vrr_mlp"),
        label("Lr5vrr_done"),
        add_ri(4, 128),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    );
    xa_r5v_pred4x4_onto(xa_r5v_pred_sq_onto(a0))
}

/// Emit `Lr5j_prog_safe` (flt 15 bpp=10, invoked via flt 19 mode 5): exact wrap-free AVX2 prog-plane-safe? check.
pub fn xa_r5x_jpeg_prog_safe_onto(acc: Val) -> Val {
    let chk16_clean = (|a, rc, rq| {
        xa_r5x_vex(
            xa_r5x_vex(
                xa_r5x_vex(
                    xa_r5x_vex(
                        xa_r5x_vex(
                            xa_r5x_vex(
                                xa_r5x_vex(xa_r5x_vex(a, 1, 0, 1, rc, 229, 8, rq, -1), 1, 0, 1, rc, 213, 9, rq, -1),
                                1,
                                0,
                                1,
                                10,
                                113,
                                4,
                                9,
                                15
                            ),
                            1,
                            0,
                            1,
                            8,
                            239,
                            8,
                            10,
                            -1
                        ),
                        1,
                        0,
                        1,
                        9,
                        253,
                        9,
                        13,
                        -1
                    ),
                    1,
                    0,
                    1,
                    9,
                    219,
                    9,
                    14,
                    -1
                ),
                1,
                0,
                1,
                12,
                235,
                12,
                8,
                -1
            ),
            1,
            0,
            1,
            12,
            235,
            12,
            9,
            -1
        )
    });
    let a0 = xa_r5x_vex(
        xa_r5x_vex(
            xa_asm(
                acc,
                label("Lr5j_prog_safe"),
                vmovdqu_ym(4, 1, 0),
                vmovdqu_ym(5, 1, 32),
                vmovdqu_ym(6, 1, 64),
                vmovdqu_ym(7, 1, 96),
                vpxor_yyy(15, 15, 15),
                vpxor_yyy(12, 12, 12),
                mov_ri(0, 67109888)
            ),
            1,
            0,
            0,
            0,
            110,
            13,
            0,
            -1
        ),
        2,
        0,
        1,
        0,
        88,
        13,
        13,
        -1
    );
    let a1 = xa_asm(
        xa_r5x_vex(
            xa_r5x_vex(xa_asm(a0, mov_ri(0, -134154240)), 1, 0, 0, 0, 110, 14, 0, -1),
            2,
            0,
            1,
            0,
            88,
            14,
            14,
            -1
        ),
        label("Lr5jps_lp"),
        cmp_ri(8, 0),
        jcc("e", "Lr5jps_end"),
        vmovdqu_ym(0, 2, 0),
        vmovdqu_ym(1, 2, 32),
        vmovdqu_ym(2, 2, 64),
        vmovdqu_ym(3, 2, 96)
    );
    let a2 = xa_asm(
        xa_r5x_vex(
            xa_r5x_vex(
                xa_r5x_vex(
                    xa_r5x_vex(xa_r5x_vex(a1, 1, 0, 1, 1, 235, 8, 2, -1), 1, 0, 1, 8, 235, 8, 3, -1),
                    1,
                    0,
                    1,
                    8,
                    117,
                    8,
                    15,
                    -1
                ),
                1,
                0,
                1,
                0,
                215,
                0,
                8,
                -1
            ),
            1,
            0,
            1,
            0,
            117,
            9,
            15,
            -1
        ),
        movsx_rr(32, 0, 0),
        cmp_ri(0, -1),
        jcc("ne", "Lr5jps_chk")
    );
    let a3 = xa_asm(
        xa_r5x_vex(a2, 1, 0, 1, 0, 215, 0, 9, -1),
        or_ri(0, 3),
        movsx_rr(32, 0, 0),
        cmp_ri(0, -1),
        jcc("e", "Lr5jps_nx"),
        label("Lr5jps_chk")
    );
    let a4 = chk16_clean(chk16_clean(chk16_clean(chk16_clean(a3, 0, 4), 1, 5), 2, 6), 3, 7);
    xa_asm(
        xa_r5x_vex(
            xa_r5x_vex(
                xa_asm(a4, label("Lr5jps_nx"), add_ri(2, 128), sub_ri(8, 1), jmp("Lr5jps_lp"), label("Lr5jps_end")),
                1,
                0,
                1,
                12,
                117,
                12,
                15,
                -1
            ),
            1,
            0,
            1,
            0,
            215,
            0,
            12,
            -1
        ),
        movsx_rr(32, 0, 0),
        mov_ri(1, 1),
        cmp_ri(0, -1),
        jcc("e", "Lr5jps_ok"),
        mov_ri(1, 2),
        label("Lr5jps_ok"),
        mov_mr8(6, 0, 1),
        vzeroupper(),
        mov_ri(0, 1),
        jmp(29)
    )
}

/// Shared parameterized single-block VP8 token decoder for both Lr5v_vp8_row_res ("Lr5vr_") and fused Lr5v_vp8_res ("Lr5vf_").
/// Straight-line fallthrough pipeline: cblp -> EOB=1 -> cbpa -> ZERO=1 -> ONE=0 -> cbone -> rfo -> cblp (zero redundant jmps!).
// local
fn xa_r5v_dec_blk_param(acc: Val, pfx: Val, fused_p: Val) -> Val {
    let l = (|nm| {
        concat(pfx, nm)
    });
    let refill = (|a, lbl, minb| {
        xa_asm(
            a,
            cmp_ri(14, minb),
            jcc("ge", lbl),
            mov_rm(0, 4, 48),
            cmp_rr(3, 0),
            jcc("a", l("eof")),
            mov_rm32(0, 3, 0),
            bswap32(0),
            mov_ri(1, 24),
            sub_rr(1, 14),
            shl_rcl(0),
            or_rr(12, 0),
            add_ri(14, 32),
            add_ri(3, 4),
            label(lbl)
        )
    });
    let a0 = xa_asm(acc, label(l("dec_blk")));
    let a0r = refill(a0, l("rff"), 22);
    let a0p = xa_asm(
        xa_r4x_raw(a0r, vec![67, 15, 182, 188, 7, 48, 5, 0, 0]),
        add_rr(7, 9),
        add_rr(7, 10),
        movzx_rm8(0, 7, 0)
    );
    let a0z = if al_truthy(&(fused_p)) {
        xa_asm(xa_r5v_bit_jbe(a0p, "Lr5vf_blk_emp_n", 6), movdqu_mx(5, 0, 11), movdqu_mx(5, 16, 11))
    } else {
        xa_asm(
            xa_r5v_bit_rm1_j0(a0p, l("blk_ret"), l("pzf")),
            mov_rm(1, 4, 80),
            pxor_xx(0, 0),
            cmp_ri(8, 0),
            jcc("e", l("lza")),
            mov_rm(2, 4, 312),
            cmp_ri(2, 0),
            jcc("e", l("lza")),
            movzx_rm16(0, 1, 0),
            movdqu_mx(1, 0, 0),
            movdqu_mx(1, 16, 0),
            mov_mr16(1, 0, 0),
            jmp(l("cbpa")),
            label(l("lza")),
            movdqu_mx(1, 0, 0),
            movdqu_mx(1, 16, 0)
        )
    };
    let a4 = xa_asm(
        xa_r5v_bit_jbe(xa_asm(a0z, label(l("cbpa")), movzx_rm8(0, 7, 1)), l("cbz_n"), 6),
        movzx_rm8(0, 7, 2)
    );
    let a5 = xa_asm(
        xa_r4x_raw(xa_asm(
            xa_r5v_bit_ja(a4, l("cbgea_n"), 6),
            mov_ri(9, 11),
            mov_rm(11, 4, 96),
            mov_rm(0, 4, 88),
            cmp_ri(8, 0),
            cmovcc("e", 11, 0),
            label(l("rfo"))
        ), vec![73, 141, 85, 2]),
        shr_ri(2, 1),
        shl_ri(2, 56),
        lea_rm(0, 13, -1),
        mov_rr(7, 11),
        neg_r(7),
        mov_rr(1, 12),
        sub_rr(1, 2),
        cmovcc("ae", 13, 0),
        cmovcc("ae", 12, 1),
        cmovcc("ae", 11, 7),
        or_ri(13, 1),
        add_rr(12, 12),
        sub_ri(14, 1)
    );
    let a5a = xa_asm(
        xa_r4x_raw((if al_truthy(&(fused_p)) { a5 } else { xa_asm(a5, mov_rm(2, 4, 80)) }), if al_truthy(&(fused_p)) {
            vec![67, 15, 182, 148, 7, 32, 5, 0, 0, 102, 68, 137, 92, 85, 0]
        } else {
            vec![67, 15, 182, 132, 7, 32, 5, 0, 0, 102, 68, 137, 28, 66]
        }),
        add_ri(8, 1),
        label(l("cblp")),
        cmp_ri(8, 16),
        jcc("ae", l("blk_ret"))
    );
    let a1 = refill(a5a, l("rfa"), 22);
    let a2 = xa_asm(
        xa_r4x_raw(a1, vec![67, 15, 182, 188, 7, 48, 5, 0, 0]),
        add_rr(7, 9),
        add_rr(7, 10),
        movzx_rm8(0, 7, 0)
    );
    let a5b = xa_asm(
        xa_r5v_norm_b0(xa_asm(
            if al_truthy(&(fused_p)) {
                xa_r5v_bit_jbe(a2, "Lr5vf_blk_ret_n", 6)
            } else {
                xa_r5v_bit_rm1_j0(a2, l("blk_ret"), l("pza"))
            },
            jmp(l("cbpa")),
            label(l("cbz_n"))
        ), 6),
        label(l("cbz")),
        add_ri(8, 1),
        cmp_ri(8, 16),
        jcc("ae", l("blk_ret"))
    );
    let a5d = xa_asm(
        xa_r5v_norm_b1(xa_asm(
            xa_r4x_raw(refill(a5b, l("rfe"), 15), vec![67, 15, 182, 188, 7, 48, 5, 0, 0]),
            add_rr(7, 10),
            jmp(l("cbpa")),
            label(l("cbgea_n")),
            sub_rr(13, 0),
            add_ri(0, 1),
            shl_ri(0, 56),
            sub_rr(12, 0)
        ), 6),
        label(l("cbgea")),
        mov_ri(9, 22)
    );
    let a5s = (if al_truthy(&(fused_p)) { xa_asm(a5d, mov_mr(4, 288, 6)) } else { a5d });
    let a5r = xa_asm(refill(a5s, l("rfg"), 22), movzx_rm8(0, 7, 3));
    let a6 = xa_asm(
        xa_r5v_bit_rm1_j0(a5r, l("cbtfa"), l("pda")),
        jmp(l("cbgeb")),
        label(l("cbtfa")),
        movzx_rm8(0, 7, 4)
    );
    let a7 = xa_asm(
        xa_r5v_bit_rm1_j0(a6, l("cbtw"), l("pdb")),
        movzx_rm8(0, 7, 5),
        jmp(l("cbtf")),
        label(l("cbtw")),
        mov_ri(11, 2),
        jmp(l("cbsign")),
        label(l("cbtf"))
    );
    let a8 = xa_asm(
        xa_r5v_bool_val_rm1(a7, 0),
        mov_rr(11, 2),
        add_ri(11, 3),
        jmp(l("cbsign")),
        label(l("cbgeb"))
    );
    let a9 = refill(a8, l("rfb"), 22);
    let a10 = xa_asm(
        xa_r5v_bit_rm1_j0(xa_asm(a9, movzx_rm8(0, 7, 6)), l("cbfx"), l("pdd")),
        jmp(l("cbcat")),
        label(l("cbfx")),
        movzx_rm8(0, 7, 7)
    );
    let a11 = xa_asm(
        xa_r5v_bit_rm1_j0(a10, l("cbfs"), l("pde")),
        jmp(l("cbst")),
        label(l("cbfs")),
        mov_ri(0, 159)
    );
    let a12 = xa_asm(
        xa_r5v_bool_val_rm1(a11, 0),
        mov_rr(11, 2),
        add_ri(11, 5),
        jmp(l("cbsign")),
        label(l("cbst"))
    );
    let a12r = xa_asm(refill(a12, l("rfh"), 22), mov_ri(0, 165));
    let a13 = xa_asm(xa_r5v_bool_val_rm1(a12r, 0), mov_rr(11, 2), shl_ri(11, 1), add_ri(11, 7), mov_ri(0, 145));
    let a14 = xa_asm(
        xa_r5v_bool_val_rm1(a13, 0),
        add_rr(11, 2),
        jmp(l("cbsign")),
        label(l("cbcat")),
        movzx_rm8(0, 7, 8)
    );
    let a15 = xa_asm(xa_r5v_bool_val_rm1(a14, 0), mov_mr(4, 112, 2), add_rr(7, 2), movzx_rm8(0, 7, 9));
    let a16 = xa_asm(
        xa_r5v_bool_val_rm1(a15, 0),
        mov_rm(11, 4, 112),
        shl_ri(11, 1),
        add_rr(11, 2),
        cmp_ri(11, 0),
        jcc("ne", l("ctb")),
        mov_ri(7, 1376),
        mov_ri(0, 3),
        mov_ri(6, 11),
        jmp(l("ctgo")),
        label(l("ctb")),
        cmp_ri(11, 1),
        jcc("ne", l("ctc")),
        mov_ri(7, 1380),
        mov_ri(0, 4),
        mov_ri(6, 19),
        jmp(l("ctgo")),
        label(l("ctc")),
        cmp_ri(11, 2),
        jcc("ne", l("ctd")),
        mov_ri(7, 1384),
        mov_ri(0, 5),
        mov_ri(6, 35),
        jmp(l("ctgo")),
        label(l("ctd")),
        mov_ri(7, 1392),
        mov_ri(0, 11),
        mov_ri(6, 67),
        label(l("ctgo")),
        add_rr(7, 15),
        mov_mr(4, 112, 0),
        mov_mr(4, 120, 6),
        xor_rr(11, 11),
        label(l("ctlp")),
        mov_rm(0, 4, 112),
        cmp_ri(0, 0),
        jcc("e", l("ctdn")),
        sub_ri(0, 1),
        mov_mr(4, 112, 0)
    );
    let a17 = refill(a16, l("rfc"), 22);
    let a18 = xa_asm(
        xa_r5v_bool_val_rm1(xa_asm(a17, movzx_rm8(0, 7, 0), add_ri(7, 1)), 0),
        shl_ri(11, 1),
        or_rr(11, 2),
        jmp(l("ctlp")),
        label(l("ctdn")),
        mov_rm(6, 4, 120),
        add_rr(11, 6),
        label(l("cbsign"))
    );
    let a19 = refill(a18, l("rfd"), 22);
    xa_asm(
        (if al_truthy(&(fused_p)) { xa_asm(a19, mov_rm(6, 4, 288)) } else { a19 }),
        mov_rm(0, 4, 96),
        mov_rm(2, 4, 88),
        cmp_ri(8, 0),
        cmovcc("e", 0, 2),
        imul_rr(11, 0),
        jmp(l("rfo"))
    )
}

/// Emit `Lr5v_vp8_p0_row` (bit16=1, bit17=0, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
/// Whole-row Partition 0 intra-mode bool-decoder writing [seg,skip,is_i4,uv_m,ym/bmode[0..15]] DIRECTLY into v8tab[1456..]!
/// Eliminates vp8-parse-intra-row-step! AND pack-v8-row-meta! (-3.0 ms!). All labels end in [a-z]!
/// Entry: r11=send, rsi=dp(v8tab), rdx=rp(s base), rcx=p0_off (inside v8tab: [0..63]=state, [64..963]=bm_probs(900), [964..981]=bm_tree(18 s8), [984..]=top_bmode[mb_w*4]).
/// State at [v8tab+p0_off]: +0=pos, +8=val, +16=rng, +24=bits, +32=flags(b0=seg_upd,b1=skip_on,b8..15=skip_p,b16..23=sp0,b24..31=sp1,b32..39=sp2), +40=mb_w, +48=b_left(4B), +56=status.
pub fn xa_r5x_vp8_p0_row_onto(acc: Val) -> Val {
    let refill = (|a, lbl| {
        xa_asm(
            a,
            cmp_ri(14, 21),
            jcc("ge", lbl),
            mov_rm(0, 4, 48),
            cmp_rr(3, 0),
            jcc("a", "Lr5vp_eof"),
            mov_rm32(0, 3, 0),
            bswap32(0),
            mov_ri(1, 24),
            sub_rr(1, 14),
            shl_rcl(0),
            or_rr(12, 0),
            add_ri(14, 32),
            add_ri(3, 4),
            label(lbl)
        )
    });
    let refill1 = (|a, lbl| {
        xa_asm(
            a,
            cmp_ri(14, 8),
            jcc("ge", lbl),
            mov_rm(0, 4, 48),
            cmp_rr(3, 0),
            jcc("a", "Lr5vp_eof"),
            mov_rm32(0, 3, 0),
            bswap32(0),
            mov_ri(1, 24),
            sub_rr(1, 14),
            shl_rcl(0),
            or_rr(12, 0),
            add_ri(14, 32),
            add_ri(3, 4),
            label(lbl)
        )
    });
    let a0 = xa_asm(
        acc,
        label("Lr5v_vp8_p0_row"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 128),
        mov_mr(4, 0, 2),
        mov_mr(4, 8, 6),
        add_rr(1, 6),
        mov_mr(4, 16, 1),
        mov_rr(15, 1),
        mov_rr(0, 11),
        add_rr(0, 2),
        sub_ri(0, 4),
        mov_mr(4, 48, 0),
        mov_rm(3, 15, 0),
        add_rr(3, 2),
        mov_rm(12, 15, 8),
        mov_rm(13, 15, 16),
        sub_ri(13, 1),
        mov_rm(14, 15, 24),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vp_shi"),
        xor_rr(12, 12),
        jmp("Lr5vp_shd"),
        label("Lr5vp_shi"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shl_rcl(12),
        label("Lr5vp_shd"),
        mov_mr(4, 56, 3),
        mov_mr(4, 64, 12),
        mov_mr(4, 72, 13),
        mov_mr(4, 80, 14),
        mov_rm(0, 15, 32),
        mov_mr(4, 24, 0),
        mov_rm(0, 15, 40),
        mov_mr(4, 32, 0),
        xor_rr(0, 0),
        mov_mr(4, 104, 0),
        mov_mr(4, 40, 0),
        label("Lr5vp_mlp"),
        mov_rm(0, 4, 40),
        mov_rm(1, 4, 32),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vp_ok"),
        mov_rr(5, 0),
        shl_ri(5, 2),
        add_rr(5, 0),
        shl_ri(5, 2),
        mov_rm(6, 4, 8),
        add_rr(5, 6),
        add_ri(5, 1456),
        mov_mr(4, 88, 5),
        mov_rr(6, 0),
        shl_ri(6, 2),
        add_rr(6, 15),
        mov_rm32(6, 6, 984),
        mov_mr32(4, 96, 6)
    );
    let a1 = refill(a0, "Lr5vp_rfa");
    let a2 = xa_asm(
        a1,
        xor_rr(2, 2),
        mov_rm(7, 4, 24),
        mov_rr(0, 7),
        and_ri(0, 1),
        cmp_ri(0, 0),
        jcc("e", "Lr5vp_segd"),
        mov_rr(0, 7),
        shr_ri(0, 16),
        and_ri(0, 255)
    );
    let a3 = xa_asm(
        xa_r5v_bool_val_rm1(a2, 10),
        mov_rr(9, 2),
        shl_ri(9, 1),
        mov_rm(7, 4, 24),
        mov_rr(0, 7),
        shr_ri(0, 24),
        and_ri(0, 255),
        mov_rr(6, 7),
        shr_ri(6, 32),
        and_ri(6, 255),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 6)
    );
    let a5 = xa_asm(
        xa_r5v_bool_val_rm1(a3, 10),
        or_rr(2, 9),
        label("Lr5vp_segd"),
        mov_mr8(5, 0, 2),
        xor_rr(2, 2),
        mov_rm(7, 4, 24),
        mov_rr(0, 7),
        and_ri(0, 2),
        cmp_ri(0, 0),
        jcc("e", "Lr5vp_skd"),
        mov_rr(0, 7),
        shr_ri(0, 8),
        and_ri(0, 255)
    );
    let a6 = xa_asm(xa_r5v_bool_val_rm1(a5, 10), label("Lr5vp_skd"), mov_mr8(5, 1, 2));
    let a6r = xa_asm(refill(a6, "Lr5vp_rfy"), mov_ri(0, 145));
    let a7 = xa_asm(
        xa_r5v_bit_rm1_j0(a6r, "Lr5vp_i4", "Lr5vp_pym"),
        xor_rr(0, 0),
        mov_mr8(5, 2, 0),
        mov_ri(0, 156)
    );
    let a8 = xa_asm(
        xa_r5v_bool_val_rm1(a7, 10),
        mov_rr(9, 2),
        mov_ri(0, 163),
        mov_ri(6, 128),
        cmp_ri(2, 0),
        cmovcc("ne", 0, 6)
    );
    let a9b = xa_asm(
        xa_r5v_bool_val_rm1(a8, 10),
        shl_ri(9, 1),
        or_rr(9, 2),
        mov_rr(1, 9),
        shl_ri(1, 2),
        mov_ri(2, 4896),
        shr_rcl(2),
        and_ri(2, 3),
        mov_mr8(5, 4, 2),
        mov_rr(0, 2),
        shl_ri(0, 8),
        or_rr(2, 0),
        mov_rr(0, 2),
        shl_ri(0, 16),
        or_rr(2, 0),
        mov_mr32(4, 104, 2),
        jmp("Lr5vp_uv"),
        label("Lr5vp_i4"),
        mov_ri(0, 1),
        mov_mr8(5, 2, 0),
        xor_rr(8, 8),
        label("Lr5vp_blp"),
        cmp_ri(8, 16),
        jcc("ae", "Lr5vp_uv"),
        mov_rr(0, 8),
        and_ri(0, 3),
        mov_rr(6, 4),
        add_rr(6, 0),
        movzx_rm8(7, 6, 96),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vp_lmok"),
        mov_rr(1, 8),
        shr_ri(1, 2),
        add_rr(1, 4),
        movzx_rm8(9, 1, 104),
        label("Lr5vp_lmok"),
        imul_rri(7, 7, 90),
        imul_rri(0, 9, 9),
        add_rr(7, 0),
        add_rr(7, 15),
        add_ri(7, 64)
    );
    let a10a = refill(a9b, "Lr5vp_rfb");
    let a10b = xa_asm(xa_r5v_bit_jbe(xa_asm(a10a, movzx_rm8(0, 7, 0)), "Lr5vp_mdc", 10), movzx_rm8(0, 7, 1));
    let a10c = xa_asm(xa_r5v_bit_jbe(a10b, "Lr5vp_mtm", 10), movzx_rm8(0, 7, 2));
    let a10d = refill(xa_r5v_bit_jbe(a10c, "Lr5vp_mve", 10), "Lr5vp_rfd");
    let a11a = xa_asm(xa_r5v_bit_jbe(xa_asm(a10d, movzx_rm8(0, 7, 3)), "Lr5vp_bml", 10), movzx_rm8(0, 7, 6));
    let a11b = xa_asm(xa_r5v_bit_jbe(a11a, "Lr5vp_mld", 10), movzx_rm8(0, 7, 7));
    let a11c = xa_asm(refill1(xa_r5v_bit_jbe(a11b, "Lr5vp_mvl", 10), "Lr5vp_rfh"), movzx_rm8(0, 7, 8));
    let a11d = xa_asm(
        xa_r5v_norm_b0(xa_asm(
            xa_r5v_bool_val_rm1(a11c, 10),
            mov_rr(9, 2),
            add_ri(9, 8),
            jmp("Lr5vp_bmst"),
            label("Lr5vp_bml")
        ), 10),
        movzx_rm8(0, 7, 4)
    );
    let a11e = xa_asm(xa_r5v_bit_jbe(a11d, "Lr5vp_mhe", 10), movzx_rm8(0, 7, 5));
    let a12 = xa_asm(
        xa_r5v_norm_b0(xa_asm(
            xa_r5v_bool_val_rm1(a11e, 10),
            mov_rr(9, 2),
            add_ri(9, 4),
            jmp("Lr5vp_bmst"),
            label("Lr5vp_mdc"),
            xor_rr(9, 9),
            jmp("Lr5vp_bmzn"),
            label("Lr5vp_mtm"),
            mov_ri(9, 1),
            jmp("Lr5vp_bmzn"),
            label("Lr5vp_mve"),
            mov_ri(9, 2),
            jmp("Lr5vp_bmzn"),
            label("Lr5vp_mhe"),
            mov_ri(9, 3),
            jmp("Lr5vp_bmzn"),
            label("Lr5vp_mld"),
            mov_ri(9, 6),
            jmp("Lr5vp_bmzn"),
            label("Lr5vp_mvl"),
            mov_ri(9, 7),
            label("Lr5vp_bmzn")
        ), 10),
        label("Lr5vp_bmst"),
        mov_rr(6, 5),
        add_rr(6, 8),
        mov_mr8(6, 4, 9),
        mov_rr(0, 8),
        and_ri(0, 3),
        mov_rr(6, 4),
        add_rr(6, 0),
        mov_mr8(6, 96, 9),
        cmp_ri(0, 3),
        jcc("ne", "Lr5vp_bnx"),
        mov_rr(1, 8),
        shr_ri(1, 2),
        add_rr(1, 4),
        mov_mr8(1, 104, 9),
        label("Lr5vp_bnx"),
        add_ri(8, 1),
        jmp("Lr5vp_blp"),
        label("Lr5vp_uv")
    );
    let a13 = refill(a12, "Lr5vp_rfc");
    let a14 = xa_asm(xa_r5v_bit_rm1_j0(xa_asm(a13, mov_ri(0, 142)), "Lr5vp_uvz", "Lr5vp_pua"), mov_ri(0, 114));
    let a15 = xa_asm(xa_r5v_bit_rm1_j0(a14, "Lr5vp_uvv", "Lr5vp_pub"), mov_ri(0, 183));
    let a16 = xa_asm(
        xa_r5v_bool_val_rm1(a15, 10),
        shl_ri(2, 1),
        mov_ri(0, 3),
        sub_rr(0, 2),
        mov_rr(2, 0),
        jmp("Lr5vp_uvst"),
        label("Lr5vp_uvz"),
        xor_rr(2, 2),
        jmp("Lr5vp_uvst"),
        label("Lr5vp_uvv"),
        mov_ri(2, 2),
        label("Lr5vp_uvst"),
        mov_mr8(5, 3, 2),
        mov_rm(0, 4, 40),
        add_ri(0, 1),
        mov_mr(4, 40, 0),
        jmp("Lr5vp_mlp"),
        label("Lr5vp_eof"),
        mov_rm(3, 4, 56),
        mov_rm(12, 4, 64),
        mov_rm(13, 4, 72),
        mov_rm(14, 4, 80),
        mov_ri(7, 2),
        jmp("Lr5vp_fin"),
        label("Lr5vp_ok"),
        xor_rr(0, 0),
        mov_rm(1, 4, 32),
        mov_rm(5, 4, 8),
        add_ri(5, 1456),
        mov_rr(6, 15),
        add_ri(6, 984),
        label("Lr5vp_cmtlp"),
        cmp_rr(0, 1),
        jcc("ae", "Lr5vp_cmtdn"),
        movzx_rm8(2, 5, 2),
        cmp_ri(2, 0),
        jcc("ne", "Lr5vp_cmti"),
        movzx_rm8(2, 5, 4),
        mov_rr(7, 2),
        shl_ri(7, 8),
        or_rr(2, 7),
        mov_rr(7, 2),
        shl_ri(7, 16),
        or_rr(2, 7),
        jmp("Lr5vp_cmtst"),
        label("Lr5vp_cmti"),
        mov_rm32(2, 5, 16),
        label("Lr5vp_cmtst"),
        mov_mr32(6, 0, 2),
        add_ri(5, 20),
        add_ri(6, 4),
        add_ri(0, 1),
        jmp("Lr5vp_cmtlp"),
        label("Lr5vp_cmtdn"),
        mov_ri(7, 1),
        label("Lr5vp_fin"),
        cmp_ri(14, -7),
        jcc("ge", "Lr5vp_sho"),
        xor_rr(12, 12),
        jmp("Lr5vp_shod"),
        label("Lr5vp_sho"),
        mov_ri(1, 56),
        sub_rr(1, 14),
        shr_rcl(12),
        label("Lr5vp_shod"),
        mov_rm(15, 4, 16),
        mov_rm(2, 4, 0),
        sub_rr(3, 2),
        add_ri(13, 1),
        mov_mr(15, 0, 3),
        mov_mr(15, 8, 12),
        mov_mr(15, 16, 13),
        mov_mr(15, 24, 14),
        mov_mr(15, 56, 7),
        add_ri(4, 128),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    );
    a16
}

/// Pair lo64 (xmm0..7 = cols 0..7) with hi64 ([rcx + r*8] = cols 8..15) and store 8x 16-byte aligned rows to [rdi]!
// local
fn xa_r5v_pair_st16(acc: Val, r: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5v_pair_st16(xa_asm(
            xa_r5x_sse2(
                xa_r5x_raw(
                    acc,
                    (if (r == 0) { vec![243, 68, 15, 126, 1] } else { vec![243, 68, 15, 126, 65, (r * 8)] })
                ),
                108,
                r,
                8
            ),
            movdqu_mx(7, 0, r),
            add_rr(7, 2)
        ), (r + 1))
    }
}

/// Store 4 rows (4B each) packed in 16B `xmm xr` to [rcx] advancing rcx += 4*rdx (preserves xmm4..7).
// local
fn xa_r5v_st4r(acc: Val, xr: Val) -> Val {
    xa_asm(
        acc,
        movq_rx(0, xr),
        mov_mr32(1, 0, 0),
        add_rr(1, 2),
        shr_ri(0, 32),
        mov_mr32(1, 0, 0),
        add_rr(1, 2),
        pshufd_xxi(8, xr, 78),
        movq_rx(0, 8),
        mov_mr32(1, 0, 0),
        add_rr(1, 2),
        shr_ri(0, 32),
        mov_mr32(1, 0, 0),
        add_rr(1, 2)
    )
}

/// Load 4 rows x 4 bytes from [rcx] (advancing rcx += 4*rdx) and pack into rA=[c0|c1|c2|c3] (4x i32; clobbers rB..rD).
// local
fn xa_r5v_ld4r(acc: Val, ra: Val, rb: Val, rc: Val, rd: Val) -> Val {
    let ld1 = (|a, r| {
        xa_asm(
            xa_r4x_raw(a, if (r < 8) {
                vec![102, 15, 110, ((r * 8) + 1)]
            } else {
                vec![102, 68, 15, 110, (((r - 8) * 8) + 1)]
            }),
            add_rr(1, 2)
        )
    });
    let a0 = ld1(ld1(ld1(ld1(acc, ra), rb), rc), rd);
    xa_r5x_sse2(xa_r5x_sse2(xa_r5x_sse2(a0, 96, ra, rb), 96, rc, rd), 97, ra, rc)
}

/// Load 16 rows x 4 bytes from [rcx] (stride rdx) -> xmm4..7 = cols 0..3 (16B each, 0 stack spills!).
// local
fn xa_r5v_ld4c16(acc: Val) -> Val {
    let a0 = xa_r5v_ld4r(xa_r5v_ld4r(xa_r5v_ld4r(xa_r5v_ld4r(acc, 4, 5, 6, 7), 5, 6, 7, 8), 6, 7, 8, 9), 7, 8, 9, 10);
    let a1 = xa_r5x_sse2(
        xa_r5x_sse2(
            xa_r5x_sse2(
                xa_r5x_sse2(
                    xa_asm(a0, movdqa_xx(0, 4), movdqa_xx(1, 4), movdqa_xx(2, 6), movdqa_xx(3, 6)),
                    98,
                    0,
                    5
                ),
                106,
                1,
                5
            ),
            98,
            2,
            7
        ),
        106,
        3,
        7
    );
    xa_r5x_sse2(
        xa_r5x_sse2(
            xa_r5x_sse2(
                xa_r5x_sse2(
                    xa_asm(a1, movdqa_xx(4, 0), movdqa_xx(5, 0), movdqa_xx(6, 1), movdqa_xx(7, 1)),
                    108,
                    4,
                    2
                ),
                109,
                5,
                2
            ),
            108,
            6,
            3
        ),
        109,
        7,
        3
    )
}

/// Emit fused ZERO-STLF 4-edge Vertical Y LPF `Lr5v_lpf_v16i` (optional V-MB when r7=mb_blh!=0 + +4/+8/+12 -> 16B movdqu writeback!).
/// Eliminates 100% of V-MB -> V-inner STLF stalls (cols 0..3 stay in regs, cols -4..-1 written as disjoint 4B stores!).
// local
fn xa_r5v_lpf_16i_onto(acc: Val) -> Val {
    let v0 = xa_asm(
        acc,
        label("Lr5v_lpf_v16i"),
        sub_ri(4, 376),
        mov_ri(0, 16),
        mov_mr(4, 64, 0),
        mov_mr(4, 96, 1),
        xor_rr(10, 10),
        mov_mr(4, 88, 10),
        cmp_ri(7, 0),
        jcc("e", 860),
        mov_ri(10, 1),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        mov_rr(1, 6),
        sub_ri(1, 4)
    );
    let vm1 = xa_r5x_lpf_q8(
        xa_asm(
            xa_r5x_tr8x8_u8(
                xa_r5x_lpf_ld8(
                    xa_asm(
                        xa_r5x_lpf_q8(
                            xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v0, 0, None)), mov_rr(1, 4), add_ri(1, 104)),
                            0,
                            0
                        ),
                        mov_rr(1, 2),
                        shl_ri(1, 3),
                        add_rr(1, 6),
                        sub_ri(1, 4)
                    ),
                    0,
                    None
                )
            ),
            mov_rr(1, 4),
            add_ri(1, 104)
        ),
        1,
        0
    );
    let vm2 = xa_r5v_st4r(xa_r5v_st4r(xa_r5v_st4r(xa_r5v_st4r(xa_asm(
        xa_r5x_sse2(
            xa_r5x_sse2(
                xa_r5x_sse2(
                    xa_r5x_sse2(
                        xa_asm(
                            xa_r5x_sse2(
                                xa_r5x_sse2(
                                    xa_r5x_sse2(
                                        xa_r5x_sse2(
                                            xa_asm(
                                                xa_r5x_lpf_core(vm1, 850, 800, None),
                                                mov_ri(0, 1),
                                                mov_mr(4, 88, 0),
                                                movdqa_xx(8, 0),
                                                movdqa_xx(9, 0),
                                                movdqa_xx(10, 2),
                                                movdqa_xx(11, 2)
                                            ),
                                            96,
                                            8,
                                            1
                                        ),
                                        104,
                                        9,
                                        1
                                    ),
                                    96,
                                    10,
                                    3
                                ),
                                104,
                                11,
                                3
                            ),
                            movdqa_xx(0, 8),
                            movdqa_xx(1, 8),
                            movdqa_xx(2, 9),
                            movdqa_xx(3, 9)
                        ),
                        97,
                        0,
                        10
                    ),
                    105,
                    1,
                    10
                ),
                97,
                2,
                11
            ),
            105,
            3,
            11
        ),
        mov_rr(1, 6),
        sub_ri(1, 4)
    ), 0), 1), 2), 3);
    let vm3 = xa_asm(
        vm2,
        label(850),
        movdqu_mx(4, 168, 4),
        movdqu_mx(4, 184, 5),
        movdqu_mx(4, 200, 6),
        movdqu_mx(4, 216, 7),
        mov_rr(1, 6),
        add_ri(1, 4)
    );
    let vm4 = xa_asm(
        xa_r5x_lpf_q8(
            xa_asm(
                xa_r5x_tr8x8_u8(
                    xa_r5x_lpf_ld8(
                        xa_asm(
                            xa_r5x_lpf_q8(
                                xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(vm3, 0, None)), mov_rr(1, 4), add_ri(1, 104)),
                                0,
                                0
                            ),
                            mov_rr(1, 2),
                            shl_ri(1, 3),
                            add_rr(1, 6),
                            add_ri(1, 4)
                        ),
                        0,
                        None
                    )
                ),
                mov_rr(1, 4),
                add_ri(1, 104)
            ),
            1,
            0
        ),
        movdqu_mx(4, 296, 4),
        movdqu_mx(4, 312, 5),
        movdqu_mx(4, 328, 6),
        movdqu_mx(4, 344, 7),
        movdqa_xx(4, 0),
        movdqa_xx(5, 1),
        movdqa_xx(6, 2),
        movdqa_xx(7, 3),
        movdqu_xm(0, 4, 168),
        movdqu_xm(1, 4, 184),
        movdqu_xm(2, 4, 200),
        movdqu_xm(3, 4, 216),
        mov_rm(7, 4, 96),
        xor_rr(10, 10),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        jmp(861),
        label(860),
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
        mov_rr(1, 6)
    );
    let v1 = xa_asm(
        xa_r5x_lpf_q8(
            xa_asm(
                xa_r5x_tr8x8_u8(
                    xa_r5x_lpf_ld8(
                        xa_asm(
                            xa_r5x_lpf_q8(
                                xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(vm4, 0, None)), mov_rr(1, 4), add_ri(1, 104)),
                                0,
                                0
                            ),
                            mov_rr(1, 2),
                            shl_ri(1, 3),
                            add_rr(1, 6)
                        ),
                        0,
                        None
                    )
                ),
                mov_rr(1, 4),
                add_ri(1, 104)
            ),
            1,
            0
        ),
        mov_rr(1, 6),
        add_ri(1, 8)
    );
    let v1b = xa_asm(
        xa_r5v_ld4c16(xa_asm(
            v1,
            movdqu_mx(4, 168, 0),
            movdqu_mx(4, 184, 1),
            movdqu_mx(4, 200, 2),
            movdqu_mx(4, 216, 3),
            movdqu_mx(4, 232, 4),
            movdqu_mx(4, 248, 5),
            movdqu_mx(4, 264, 6),
            movdqu_mx(4, 280, 7)
        )),
        movdqu_mx(4, 296, 4),
        movdqu_mx(4, 312, 5),
        movdqu_mx(4, 328, 6),
        movdqu_mx(4, 344, 7),
        movdqu_xm(0, 4, 168),
        movdqu_xm(1, 4, 184),
        movdqu_xm(2, 4, 200),
        movdqu_xm(3, 4, 216),
        movdqu_xm(4, 4, 232),
        movdqu_xm(5, 4, 248),
        movdqu_xm(6, 4, 264),
        movdqu_xm(7, 4, 280),
        label(861)
    );
    let v2 = xa_asm(
        xa_r5x_lpf_core(v1b, 150, 100, None),
        mov_ri(0, 1),
        mov_mr(4, 88, 0),
        label(150),
        movdqu_mx(4, 168, 0),
        movdqu_mx(4, 184, 1),
        movdqu_mx(4, 200, 2),
        movdqu_mx(4, 216, 3),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 6),
        movdqa_xx(3, 7),
        movdqu_xm(4, 4, 296),
        movdqu_xm(5, 4, 312),
        movdqu_xm(6, 4, 328),
        movdqu_xm(7, 4, 344)
    );
    let v4 = xa_asm(
        xa_r5v_ld4c16(xa_asm(
            xa_r5x_lpf_core(v2, 250, 200, None),
            mov_ri(0, 1),
            mov_mr(4, 88, 0),
            label(250),
            movdqu_mx(4, 232, 0),
            movdqu_mx(4, 248, 1),
            movdqu_mx(4, 264, 2),
            movdqu_mx(4, 280, 3),
            movdqu_mx(4, 296, 4),
            movdqu_mx(4, 312, 5),
            movdqu_mx(4, 328, 6),
            movdqu_mx(4, 344, 7),
            mov_rr(1, 6),
            add_ri(1, 12)
        )),
        movdqu_xm(0, 4, 296),
        movdqu_xm(1, 4, 312),
        movdqu_xm(2, 4, 328),
        movdqu_xm(3, 4, 344)
    );
    let v4b = xa_asm(
        xa_r5x_lpf_core(v4, 350, 300, None),
        mov_ri(0, 1),
        mov_mr(4, 88, 0),
        label(350),
        mov_rm(0, 4, 88),
        cmp_ri(0, 0),
        jcc("e", 359),
        mov_rr(1, 4),
        add_ri(1, 296)
    );
    let v4c = xa_r5x_lpf_q8(
        xa_asm(
            xa_r5x_tr8x8_u8(
                xa_r5x_lpf_q8(
                    xa_asm(
                        xa_r5x_lpf_q8(xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_q8(v4b, 2, 0)), mov_rr(1, 4), add_ri(1, 104)), 0, 0),
                        mov_rr(1, 4),
                        add_ri(1, 296)
                    ),
                    3,
                    0
                )
            ),
            mov_rr(1, 4),
            add_ri(1, 296)
        ),
        0,
        0
    );
    let v4d = xa_asm(
        v4c,
        movdqu_xm(0, 4, 168),
        movdqu_xm(1, 4, 184),
        movdqu_xm(2, 4, 200),
        movdqu_xm(3, 4, 216),
        movdqu_xm(4, 4, 232),
        movdqu_xm(5, 4, 248),
        movdqu_xm(6, 4, 264),
        movdqu_xm(7, 4, 280),
        mov_rr(1, 4),
        add_ri(1, 168)
    );
    let v4e = xa_r5v_pair_st16(xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_q8(v4d, 2, 0)), mov_rr(1, 4), add_ri(1, 104), mov_rr(7, 6)), 0);
    let v5 = xa_asm(
        xa_r5v_pair_st16(xa_asm(
            xa_r5x_tr8x8_u8(xa_r5x_lpf_q8(xa_asm(v4e, mov_rr(1, 4), add_ri(1, 168)), 3, 0)),
            mov_rr(1, 4),
            add_ri(1, 296)
        ), 0),
        label(359),
        add_ri(4, 376),
        ret()
    );
    v5
}

/// Emit fused 4-edge Horizontal Y LPF `Lr5v_lpf_h16i` (optional H-MB when r7=mb_blh!=0 + +4/+8/+12 inner; 0 row0..3 reload!).
// local
fn xa_r5v_lpf_h16_onto(acc: Val) -> Val {
    let hstore = (|a, lskip, lhev| {
        xa_asm(
            a,
            mov_rm(0, 4, 80),
            cmp_ri(0, 0),
            jcc("e", lhev),
            movdqu_mx(7, 0, 2),
            add_rr(7, 2),
            movdqu_mx(7, 0, 3),
            add_rr(7, 2),
            movdqu_mx(7, 0, 4),
            add_rr(7, 2),
            movdqu_mx(7, 0, 5),
            jmp(lskip),
            label(lhev),
            add_rr(7, 2),
            movdqu_mx(7, 0, 3),
            add_rr(7, 2),
            movdqu_mx(7, 0, 4),
            label(lskip)
        )
    });
    let h00 = xa_asm(
        acc,
        label("Lr5v_lpf_h16i"),
        sub_ri(4, 104),
        mov_ri(0, 16),
        mov_mr(4, 64, 0),
        mov_mr(4, 88, 1),
        xor_rr(0, 0),
        mov_mr(4, 96, 0),
        cmp_ri(7, 0),
        jcc("e", 760),
        mov_ri(10, 1),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        mov_rr(1, 6),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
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
        add_rr(1, 2)
    );
    let h01 = xa_asm(
        xa_r5x_lpf_core(h00, 750, 700, None),
        mov_ri(0, 1),
        mov_mr(4, 96, 0),
        mov_rr(7, 6),
        sub_rr(7, 2),
        sub_rr(7, 2),
        sub_rr(7, 2),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", 749),
        movdqu_mx(7, 0, 1),
        add_rr(7, 2),
        movdqu_mx(7, 0, 2),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        jmp(750),
        label(749),
        add_rr(7, 2),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        label(750),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 6),
        movdqa_xx(3, 7),
        mov_rm(7, 4, 88),
        xor_rr(10, 10),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        movdqu_xm(4, 1, 0),
        add_rr(1, 2),
        movdqu_xm(5, 1, 0),
        add_rr(1, 2),
        movdqu_xm(6, 1, 0),
        add_rr(1, 2),
        movdqu_xm(7, 1, 0),
        add_rr(1, 2),
        jmp(761),
        label(760),
        xor_rr(10, 10),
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
        mov_rr(1, 6),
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
        add_rr(1, 2),
        label(761)
    );
    let h1 = xa_asm(
        xa_r5x_lpf_core(h01, 452, 400, None),
        mov_rr(7, 6),
        mov_rm(0, 4, 96),
        cmp_ri(0, 0),
        jcc("e", 453),
        movdqu_mx(7, 0, 0),
        add_rr(7, 2),
        movdqu_mx(7, 0, 1),
        add_rr(7, 2),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", 454),
        movdqu_mx(7, 0, 2),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        add_rr(7, 2),
        movdqu_mx(7, 0, 4),
        add_rr(7, 2),
        movdqu_mx(7, 0, 5),
        jmp(450),
        label(454),
        movdqu_mx(7, 0, 2),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        add_rr(7, 2),
        movdqu_mx(7, 0, 4),
        jmp(450),
        label(453),
        add_rr(7, 2),
        add_rr(7, 2),
        mov_rm(0, 4, 80),
        cmp_ri(0, 0),
        jcc("e", 451),
        movdqu_mx(7, 0, 2),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        add_rr(7, 2),
        movdqu_mx(7, 0, 4),
        add_rr(7, 2),
        movdqu_mx(7, 0, 5),
        jmp(450),
        label(451),
        add_rr(7, 2),
        movdqu_mx(7, 0, 3),
        add_rr(7, 2),
        movdqu_mx(7, 0, 4),
        jmp(450),
        label(452),
        mov_rm(0, 4, 96),
        cmp_ri(0, 0),
        jcc("e", 450),
        mov_rr(7, 6),
        movdqu_mx(7, 0, 0),
        add_rr(7, 2),
        movdqu_mx(7, 0, 1),
        add_rr(7, 2),
        movdqu_mx(7, 0, 2),
        label(450)
    );
    let h2 = xa_asm(
        h1,
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 6),
        movdqa_xx(3, 7),
        movdqu_xm(4, 1, 0),
        add_rr(1, 2),
        movdqu_xm(5, 1, 0),
        add_rr(1, 2),
        movdqu_xm(6, 1, 0),
        add_rr(1, 2),
        movdqu_xm(7, 1, 0),
        add_rr(1, 2)
    );
    let h3 = hstore(xa_asm(
        xa_r5x_lpf_core(h2, 550, 500, None),
        mov_rr(7, 2),
        shl_ri(7, 2),
        add_rr(7, 2),
        add_rr(7, 2),
        add_rr(7, 6)
    ), 550, 551);
    let h4 = xa_asm(
        h3,
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 6),
        movdqa_xx(3, 7),
        movdqu_xm(4, 1, 0),
        add_rr(1, 2),
        movdqu_xm(5, 1, 0),
        add_rr(1, 2),
        movdqu_xm(6, 1, 0),
        add_rr(1, 2),
        movdqu_xm(7, 1, 0)
    );
    let h5 = hstore(xa_asm(
        xa_r5x_lpf_core(h4, 650, 600, None),
        mov_rr(7, 2),
        shl_ri(7, 3),
        add_rr(7, 2),
        add_rr(7, 2),
        add_rr(7, 6)
    ), 650, 651);
    xa_asm(h5, add_ri(4, 104), ret())
}

/// Store list of xmm row regs `rs` via movq (`hi-p=nil`, U) or movhpd (`hi-p=t`, V) to [rcx], advancing rcx += rdx.
// local
fn xa_r5v_uv_st(acc: Val, hi_p: Val, rs: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_r5v_uv_st(xa_asm(
            if al_truthy(&(hi_p)) {
                xa_r5x_movhpd_mx(acc, head(rs))
            } else {
                xa_r5x_movq_mx(acc, 1, 0, head(rs))
            },
            add_rr(1, 2)
        ), hi_p, tail(rs))
    }
}

/// Emit fused ZERO-STLF paired U+V Chroma LPF: `Lr5v_lpf_v8uv` (V-MB + V+4) and `Lr5v_lpf_h8uv` (H-MB + H+4).
// local
fn xa_r5v_lpf_uv8_onto(acc: Val) -> Val {
    let st_h4 = (|a, hi_p, ldn, lnm, lnh, lnh2| {
        xa_asm(
            xa_r5v_uv_st(xa_asm(
                xa_r5v_uv_st(xa_asm(
                    xa_r5v_uv_st(xa_asm(
                        xa_r5v_uv_st(xa_asm(
                            xa_r5v_uv_st(xa_asm(a, mov_rm(0, 4, 96), cmp_ri(0, 0), jcc("e", lnm)), hi_p, vec![0, 1, 2, 3]),
                            mov_rm(0, 4, 80),
                            cmp_ri(0, 0),
                            jcc("e", lnh)
                        ), hi_p, vec![4, 5]),
                        jmp(ldn),
                        label(lnh)
                    ), hi_p, vec![4]),
                    jmp(ldn),
                    label(lnm),
                    add_rr(1, 2),
                    add_rr(1, 2),
                    mov_rm(0, 4, 80),
                    cmp_ri(0, 0),
                    jcc("e", lnh2)
                ), hi_p, vec![2, 3, 4, 5]),
                jmp(ldn),
                label(lnh2),
                add_rr(1, 2)
            ), hi_p, vec![3, 4]),
            label(ldn)
        )
    });
    let v0 = xa_asm(
        acc,
        label("Lr5v_lpf_v8uv"),
        sub_ri(4, 248),
        mov_ri(0, 17),
        mov_mr(4, 64, 0),
        mov_mr(4, 96, 1),
        xor_rr(10, 10),
        mov_mr(4, 88, 10),
        cmp_ri(7, 0),
        jcc("e", 960),
        mov_ri(10, 1),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        mov_rr(1, 6),
        sub_ri(1, 4)
    );
    let v1 = xa_r5x_lpf_q8(
        xa_asm(
            xa_r5x_tr8x8_u8(
                xa_r5x_lpf_ld8(
                    xa_asm(
                        xa_r5x_lpf_q8(
                            xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v0, 0, None)), mov_rr(1, 4), add_ri(1, 104)),
                            0,
                            0
                        ),
                        mov_rr(1, 2),
                        shl_ri(1, 4),
                        mov_rr(0, 2),
                        shl_ri(0, 3),
                        add_rr(1, 0),
                        add_rr(1, 6),
                        sub_ri(1, 4)
                    ),
                    0,
                    None
                )
            ),
            mov_rr(1, 4),
            add_ri(1, 104)
        ),
        1,
        0
    );
    let v2 = xa_r5v_st4r(xa_r5v_st4r(xa_asm(
        xa_r5v_st4r(xa_r5v_st4r(xa_asm(
            xa_r5x_sse2(
                xa_r5x_sse2(
                    xa_r5x_sse2(
                        xa_r5x_sse2(
                            xa_asm(
                                xa_r5x_sse2(
                                    xa_r5x_sse2(
                                        xa_r5x_sse2(
                                            xa_r5x_sse2(
                                                xa_asm(
                                                    xa_r5x_lpf_core(v1, 950, 900, None),
                                                    mov_ri(0, 1),
                                                    mov_mr(4, 88, 0),
                                                    movdqa_xx(8, 0),
                                                    movdqa_xx(9, 0),
                                                    movdqa_xx(10, 2),
                                                    movdqa_xx(11, 2)
                                                ),
                                                96,
                                                8,
                                                1
                                            ),
                                            104,
                                            9,
                                            1
                                        ),
                                        96,
                                        10,
                                        3
                                    ),
                                    104,
                                    11,
                                    3
                                ),
                                movdqa_xx(0, 8),
                                movdqa_xx(1, 8),
                                movdqa_xx(2, 9),
                                movdqa_xx(3, 9)
                            ),
                            97,
                            0,
                            10
                        ),
                        105,
                        1,
                        10
                    ),
                    97,
                    2,
                    11
                ),
                105,
                3,
                11
            ),
            mov_rr(1, 6),
            sub_ri(1, 4)
        ), 0), 1),
        mov_rr(0, 2),
        shl_ri(0, 4),
        add_rr(1, 0)
    ), 2), 3);
    let v3 = xa_asm(
        xa_r5x_sse2(
            xa_r5x_sse2(
                xa_r5x_sse2(
                    xa_r5x_sse2(
                        xa_asm(
                            xa_r5x_sse2(
                                xa_r5x_sse2(
                                    xa_r5x_sse2(
                                        xa_r5x_sse2(
                                            xa_asm(
                                                xa_r5v_ld4r(xa_r5v_ld4r(xa_asm(
                                                    xa_r5v_ld4r(xa_r5v_ld4r(xa_asm(
                                                        v2,
                                                        label(950),
                                                        movdqu_mx(4, 168, 4),
                                                        movdqu_mx(4, 184, 5),
                                                        movdqu_mx(4, 200, 6),
                                                        movdqu_mx(4, 216, 7),
                                                        mov_rr(1, 6),
                                                        add_ri(1, 4)
                                                    ), 4, 5, 6, 7), 5, 6, 7, 8),
                                                    mov_rr(0, 2),
                                                    shl_ri(0, 4),
                                                    add_rr(1, 0)
                                                ), 6, 7, 8, 9), 7, 8, 9, 10),
                                                movdqa_xx(0, 4),
                                                movdqa_xx(1, 4),
                                                movdqa_xx(2, 6),
                                                movdqa_xx(3, 6)
                                            ),
                                            98,
                                            0,
                                            5
                                        ),
                                        106,
                                        1,
                                        5
                                    ),
                                    98,
                                    2,
                                    7
                                ),
                                106,
                                3,
                                7
                            ),
                            movdqa_xx(4, 0),
                            movdqa_xx(5, 0),
                            movdqa_xx(6, 1),
                            movdqa_xx(7, 1)
                        ),
                        108,
                        4,
                        2
                    ),
                    109,
                    5,
                    2
                ),
                108,
                6,
                3
            ),
            109,
            7,
            3
        ),
        movdqu_xm(0, 4, 168),
        movdqu_xm(1, 4, 184),
        movdqu_xm(2, 4, 200),
        movdqu_xm(3, 4, 216),
        mov_rm(7, 4, 96),
        xor_rr(10, 10),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        jmp(961),
        label(960),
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
        mov_rr(1, 6)
    );
    let v4 = xa_asm(
        xa_r5x_lpf_q8(
            xa_asm(
                xa_r5x_tr8x8_u8(
                    xa_r5x_lpf_ld8(
                        xa_asm(
                            xa_r5x_lpf_q8(
                                xa_asm(xa_r5x_tr8x8_u8(xa_r5x_lpf_ld8(v3, 0, None)), mov_rr(1, 4), add_ri(1, 104)),
                                0,
                                0
                            ),
                            mov_rr(1, 2),
                            shl_ri(1, 4),
                            mov_rr(0, 2),
                            shl_ri(0, 3),
                            add_rr(1, 0),
                            add_rr(1, 6)
                        ),
                        0,
                        None
                    )
                ),
                mov_rr(1, 4),
                add_ri(1, 104)
            ),
            1,
            0
        ),
        label(961)
    );
    let v5 = xa_asm(
        xa_r5x_lpf_vstore_mb(
            xa_asm(
                xa_r5x_tr8x8_u8(
                    xa_r5x_lpf_q8(
                        xa_asm(
                            xa_r5x_lpf_vstore_mb(
                                xa_asm(
                                    xa_r5x_tr8x8_u8(
                                        xa_r5x_lpf_q8(
                                            xa_asm(
                                                xa_r5x_lpf_core(v4, 1050, 1000, None),
                                                mov_ri(0, 1),
                                                mov_mr(4, 88, 0),
                                                label(1050),
                                                mov_rm(0, 4, 88),
                                                cmp_ri(0, 0),
                                                jcc("e", 1059),
                                                mov_rr(1, 4),
                                                add_ri(1, 104)
                                            ),
                                            2,
                                            0
                                        )
                                    ),
                                    mov_rr(1, 6)
                                ),
                                0
                            ),
                            mov_rr(1, 4),
                            add_ri(1, 104)
                        ),
                        3,
                        0
                    )
                ),
                mov_rr(1, 2),
                shl_ri(1, 4),
                mov_rr(0, 2),
                shl_ri(0, 3),
                add_rr(1, 0),
                add_rr(1, 6)
            ),
            0
        ),
        label(1059),
        add_ri(4, 248),
        ret()
    );
    let h0 = xa_asm(
        v5,
        label("Lr5v_lpf_h8uv"),
        sub_ri(4, 104),
        mov_ri(0, 17),
        mov_mr(4, 64, 0),
        mov_mr(4, 88, 1),
        xor_rr(0, 0),
        mov_mr(4, 96, 0),
        cmp_ri(7, 0),
        jcc("e", 1160),
        mov_ri(10, 1),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        mov_rr(1, 6),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2),
        sub_rr(1, 2)
    );
    let h1 = xa_r5x_lpf_ld8(
        xa_asm(
            xa_r5x_lpf_ld8(h0, 0, None),
            mov_rr(1, 2),
            shl_ri(1, 4),
            mov_rr(0, 2),
            shl_ri(0, 2),
            add_rr(1, 0),
            add_rr(1, 6)
        ),
        0,
        true
    );
    let h2 = xa_asm(
        xa_r5v_uv_st(xa_asm(
            xa_r5v_uv_st(xa_asm(
                xa_r5v_uv_st(xa_asm(
                    xa_r5v_uv_st(xa_asm(
                        xa_r5x_lpf_core(h1, 1150, 1100, None),
                        mov_ri(0, 1),
                        mov_mr(4, 96, 0),
                        mov_rr(1, 6),
                        sub_rr(1, 2),
                        sub_rr(1, 2),
                        sub_rr(1, 2),
                        mov_rm(0, 4, 80),
                        cmp_ri(0, 0),
                        jcc("e", 1148)
                    ), None, vec![1, 2, 3]),
                    jmp(1149),
                    label(1148),
                    add_rr(1, 2),
                    add_rr(1, 2)
                ), None, vec![3]),
                label(1149),
                mov_rr(1, 2),
                shl_ri(1, 4),
                mov_rr(0, 2),
                shl_ri(0, 2),
                add_rr(1, 0),
                add_rr(1, 2),
                add_rr(1, 6),
                mov_rm(0, 4, 80),
                cmp_ri(0, 0),
                jcc("e", 1147)
            ), true, vec![1, 2, 3]),
            jmp(1150),
            label(1147),
            add_rr(1, 2),
            add_rr(1, 2)
        ), true, vec![3]),
        label(1150),
        movdqa_xx(0, 4),
        movdqa_xx(1, 5),
        movdqa_xx(2, 6),
        movdqa_xx(3, 7),
        mov_rm(7, 4, 88),
        xor_rr(10, 10),
        mov_rr(8, 7),
        shr_ri(8, 16),
        and_ri(8, 255),
        shl_ri(8, 1),
        add_ri(8, 1),
        mov_rr(9, 7),
        shr_ri(9, 8),
        and_ri(9, 255),
        mov_rr(11, 7),
        and_ri(11, 255),
        mov_rr(1, 2),
        shl_ri(1, 2),
        add_rr(1, 6)
    );
    let h3 = xa_asm(
        xa_r5x_lpf_ld8(
            xa_asm(
                xa_r5x_lpf_ld8(
                    xa_asm(
                        xa_r5x_lpf_ld8(
                            xa_asm(
                                xa_r5x_lpf_ld8(h2, 4, None),
                                mov_rr(1, 2),
                                shl_ri(1, 4),
                                mov_rr(0, 2),
                                shl_ri(0, 3),
                                add_rr(1, 0),
                                mov_rr(0, 2),
                                shl_ri(0, 2),
                                add_rr(1, 0),
                                add_rr(1, 6)
                            ),
                            4,
                            true
                        ),
                        jmp(1161),
                        label(1160),
                        xor_rr(10, 10),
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
                        mov_rr(1, 6)
                    ),
                    0,
                    None
                ),
                mov_rr(1, 2),
                shl_ri(1, 4),
                mov_rr(0, 2),
                shl_ri(0, 3),
                add_rr(1, 0),
                add_rr(1, 6)
            ),
            0,
            true
        ),
        label(1161)
    );
    let h4a = st_h4(xa_asm(xa_r5x_lpf_core(h3, 1252, 1200, None), mov_rr(1, 6)), None, 1255, 1253, 1254, 1251);
    let h4b = st_h4(xa_asm(h4a, mov_rr(1, 2), shl_ri(1, 4), mov_rr(0, 2), shl_ri(0, 3), add_rr(1, 0), add_rr(1, 6)), true, 1259, 1256, 1257, 1258);
    let h4 = xa_asm(
        xa_r5v_uv_st(xa_asm(
            xa_r5v_uv_st(xa_asm(h4b, jmp(1250), label(1252), mov_rm(0, 4, 96), cmp_ri(0, 0), jcc("e", 1250), mov_rr(1, 6)), None, vec![0, 1, 2]),
            mov_rr(1, 2),
            shl_ri(1, 4),
            mov_rr(0, 2),
            shl_ri(0, 3),
            add_rr(1, 0),
            add_rr(1, 6)
        ), true, vec![0, 1, 2]),
        label(1250),
        add_ri(4, 104),
        ret()
    );
    h4
}

/// Emit `Lr5v_lpf_plane` (bit16=1, bit17=1, bit18=0, bit19=1 in rt_r5_vp8_lpf_hw):
/// Whole-plane normal VP8 loop filter in ONE x86-64 leaf call (3 calls vs 130,560 AIR calls/frame!).
pub fn xa_r5x_vp8_lpf_plane_onto(acc: Val) -> Val {
    xa_asm(
        xa_r5v_lpf_uv8_onto(xa_r5v_lpf_h16_onto(xa_r5v_lpf_16i_onto(acc))),
        label("Lr5v_lpf_plane"),
        push(5),
        push(3),
        push(12),
        push(13),
        push(14),
        push(15),
        sub_ri(4, 40),
        mov_rr(12, 6),
        mov_rr(13, 2),
        mov_rr(14, 1),
        mov_ri(15, 8),
        mov_rr(0, 11),
        and_ri(0, 1),
        cmp_ri(0, 0),
        jcc("e", "Lr5vlp_sz"),
        mov_ri(15, 16),
        label("Lr5vlp_sz"),
        mov_rr(0, 11),
        shr_ri(0, 1),
        and_ri(0, 2047),
        mov_mr(4, 0, 0),
        mov_rr(0, 11),
        shr_ri(0, 12),
        and_ri(0, 2047),
        mov_mr(4, 8, 0),
        mov_rr(1, 11),
        shr_ri(1, 24),
        and_ri(1, 1),
        shr_ri(11, 23),
        and_ri(11, 1),
        mov_rr(0, 15),
        cmp_ri(1, 0),
        jcc("e", "Lr5vlp_cn"),
        mov_ri(0, 17),
        label("Lr5vlp_cn"),
        shl_ri(0, 12),
        shl_ri(11, 24),
        or_rr(0, 11),
        mov_mr(4, 32, 0),
        xor_rr(3, 3),
        label("Lr5vlp_ylp"),
        mov_rm(0, 4, 8),
        cmp_rr(3, 0),
        jcc("ae", "Lr5vlp_done"),
        xor_rr(5, 5),
        label("Lr5vlp_xlp"),
        mov_rm(0, 4, 0),
        cmp_rr(5, 0),
        jcc("ae", "Lr5vlp_ynx"),
        movzx_rm8(0, 14, 0),
        cmp_ri(0, 0),
        jcc("e", "Lr5vlp_xnx"),
        movzx_rm8(1, 14, 1),
        movzx_rm8(2, 14, 2),
        movzx_rm8(6, 14, 3),
        shl_ri(0, 1),
        add_rr(0, 1),
        mov_rr(7, 1),
        shl_ri(7, 8),
        or_rr(7, 2),
        mov_rr(8, 0),
        shl_ri(8, 16),
        or_rr(8, 7),
        mov_mr(4, 24, 8),
        add_ri(0, 4),
        shl_ri(0, 16),
        or_rr(0, 7),
        mov_mr(4, 16, 0),
        mov_rm(0, 4, 32),
        and_ri(0, -256),
        or_rr(0, 6),
        mov_mr(4, 32, 0),
        mov_rm(0, 4, 32),
        and_ri(0, 255),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vlp_vc"),
        cmp_ri(15, 16),
        jcc("e", "Lr5vlp_vy"),
        mov_rm(0, 4, 32),
        shr_ri(0, 12),
        and_ri(0, 255),
        cmp_ri(0, 17),
        jcc("ne", "Lr5vlp_vc"),
        xor_rr(7, 7),
        cmp_ri(5, 0),
        jcc("e", "Lr5vlp_vug"),
        mov_rm(7, 4, 16),
        label("Lr5vlp_vug"),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_v8uv"),
        jmp("Lr5vlp_hm"),
        label("Lr5vlp_vy"),
        xor_rr(7, 7),
        cmp_ri(5, 0),
        jcc("e", "Lr5vlp_vfg"),
        mov_rm(7, 4, 16),
        label("Lr5vlp_vfg"),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_v16i"),
        jmp("Lr5vlp_hm"),
        label("Lr5vlp_vc"),
        cmp_ri(5, 0),
        jcc("e", "Lr5vlp_vi"),
        mov_rm(7, 4, 32),
        shr_ri(7, 8),
        and_ri(7, 65535),
        or_ri(7, 1),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 16),
        call("Lr5v_lpf_go"),
        label("Lr5vlp_vi"),
        mov_rm(0, 4, 32),
        and_ri(0, 255),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vlp_hm"),
        mov_rm(7, 4, 32),
        shr_ri(7, 8),
        and_ri(7, 65535),
        or_ri(7, 3),
        mov_rr(6, 12),
        add_ri(6, 4),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_go"),
        label("Lr5vlp_hm"),
        mov_rm(0, 4, 32),
        and_ri(0, 255),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vlp_hmc"),
        cmp_ri(15, 16),
        jcc("e", "Lr5vlp_hy"),
        mov_rm(0, 4, 32),
        shr_ri(0, 12),
        and_ri(0, 255),
        cmp_ri(0, 17),
        jcc("ne", "Lr5vlp_hmc"),
        xor_rr(7, 7),
        cmp_ri(3, 0),
        jcc("ne", "Lr5vlp_huf"),
        mov_rm(0, 4, 32),
        shr_ri(0, 24),
        cmp_ri(0, 0),
        jcc("e", "Lr5vlp_hug"),
        label("Lr5vlp_huf"),
        mov_rm(7, 4, 16),
        label("Lr5vlp_hug"),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_h8uv"),
        jmp("Lr5vlp_xnx"),
        label("Lr5vlp_hy"),
        xor_rr(7, 7),
        cmp_ri(3, 0),
        jcc("ne", "Lr5vlp_hmf"),
        mov_rm(0, 4, 32),
        shr_ri(0, 24),
        cmp_ri(0, 0),
        jcc("e", "Lr5vlp_hmfg"),
        label("Lr5vlp_hmf"),
        mov_rm(7, 4, 16),
        label("Lr5vlp_hmfg"),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_h16i"),
        jmp("Lr5vlp_xnx"),
        label("Lr5vlp_hmc"),
        cmp_ri(3, 0),
        jcc("ne", "Lr5vlp_hmg"),
        mov_rm(0, 4, 32),
        shr_ri(0, 24),
        cmp_ri(0, 0),
        jcc("e", "Lr5vlp_hi"),
        label("Lr5vlp_hmg"),
        mov_rm(7, 4, 32),
        shr_ri(7, 8),
        and_ri(7, 65535),
        mov_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 16),
        call("Lr5v_lpf_go"),
        label("Lr5vlp_hi"),
        mov_rm(0, 4, 32),
        and_ri(0, 255),
        cmp_ri(0, 0),
        jcc("ne", "Lr5vlp_xnx"),
        mov_rm(7, 4, 32),
        shr_ri(7, 8),
        and_ri(7, 65535),
        or_ri(7, 2),
        mov_rr(6, 13),
        shl_ri(6, 2),
        add_rr(6, 12),
        mov_rr(2, 13),
        mov_rm(1, 4, 24),
        call("Lr5v_lpf_go"),
        label("Lr5vlp_xnx"),
        add_rr(12, 15),
        add_ri(14, 4),
        add_ri(5, 1),
        jmp("Lr5vlp_xlp"),
        label("Lr5vlp_ynx"),
        mov_rr(0, 15),
        sub_ri(0, 1),
        imul_rr(0, 13),
        add_rr(12, 0),
        add_ri(3, 1),
        jmp("Lr5vlp_ylp"),
        label("Lr5vlp_done"),
        add_ri(4, 40),
        pop(15),
        pop(14),
        pop(13),
        pop(12),
        pop(3),
        pop(5),
        mov_ri(0, 1),
        ret()
    )
}

