// [Alien pure view (rust) | 66 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
// local
fn xa_r4a_r3(base: Val, rd: Val, rn: Val, rm: Val) -> Val {
    vec![sym("raw-u32"), (base | (al_wrap((rm << 16)) | (al_wrap((rn << 5)) | rd)))]
}

/// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
fn xa_r4a_r2(base: Val, rd: Val, rn: Val) -> Val {
    vec![sym("raw-u32"), (base | (al_wrap((rn << 5)) | rd))]
}

/// Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16).
// local
fn xa_r4a_byte_op_arm(acc: Val, lhead: Val, ins: Val, ldone: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), lhead], __th_1);
    let __th_3 = cons(xa_r4a_r2(1019282432, 0, 2), __th_2);
    let __th_4 = cons(xa_r4a_r2(1019282432, 1, 3), __th_3);
    let __th_5 = cons(ins, __th_4);
    let __th_6 = cons(xa_r4a_r2(1015088128, 0, 1), __th_5);
    let __th_7 = cons(vec![sym("sub-i"), 4, 4, 16], __th_6);
    let __th_8 = cons(vec![sym("cbnz"), 4, lhead], __th_7);
    cons(vec![sym("b"), ldone], __th_8)
}

/// Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`.
// local
fn xa_r4a_byte_op_ir(lbl: Val) -> Val {
    let a0 = {
        let __th_1 = vec![vec![sym("lbl"), lbl]];
        let __th_2 = cons(vec![sym("cmp-i"), 0, 0], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "eq", ".Lr4b_0"], __th_2);
        let __th_4 = cons(vec![sym("cmp-i"), 0, 1], __th_3);
        let __th_5 = cons(vec![sym("bcond"), "eq", ".Lr4b_1"], __th_4);
        let __th_6 = cons(vec![sym("cmp-i"), 0, 2], __th_5);
        let __th_7 = cons(vec![sym("bcond"), "eq", ".Lr4b_2"], __th_6);
        let __th_8 = cons(vec![sym("cmp-i"), 0, 3], __th_7);
        let __th_9 = cons(vec![sym("bcond"), "eq", ".Lr4b_3"], __th_8);
        let __th_10 = cons(vec![sym("cmp-i"), 0, 4], __th_9);
        let __th_11 = cons(vec![sym("bcond"), "eq", ".Lr4b_4"], __th_10);
        cons(vec![sym("b"), ".Lr4b_5"], __th_11)
    };
    let a1 = xa_r4a_byte_op_arm(a0, ".Lr4b_0", vec![sym("v-add"), sym("b16"), 0, 0, 1], ".Lr4b_done");
    let a2 = xa_r4a_byte_op_arm(a1, ".Lr4b_1", vec![sym("v-sub"), sym("b16"), 0, 0, 1], ".Lr4b_done");
    let a3 = xa_r4a_byte_op_arm(a2, ".Lr4b_2", xa_r4a_r3(1847591936, 0, 0, 1), ".Lr4b_done");
    let a4 = xa_r4a_byte_op_arm(a3, ".Lr4b_3", xa_r4a_r3(1847620608, 0, 0, 1), ".Lr4b_done");
    let a5 = xa_r4a_byte_op_arm(a4, ".Lr4b_4", xa_r4a_r3(1847618560, 0, 0, 1), ".Lr4b_done");
    let a6 = xa_r4a_byte_op_arm(a5, ".Lr4b_5", xa_r4a_r3(1847616512, 0, 0, 1), ".Lr4b_done");
    reverse(
        {
            let __th_1 = a6;
            let __th_2 = cons(vec![sym("lbl"), ".Lr4b_done"], __th_1);
            let __th_3 = cons(vec![sym("movz"), 0, 0, 0], __th_2);
            let __th_4 = cons(vec![sym("str-x"), 31, 28, 224], __th_3);
            cons(vec![sym("ret")], __th_4)
        }
    )
}

/// Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
/// Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
// local
fn xa_r4a_swizzle4_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("sub-i"), 31, 31, 32], __th_1);
            let __th_3 = cons(vec![sym("add-i"), 17, 31, 0], __th_2);
            let __th_4 = cons(vec![sym("movz"), 5, 0, 0], __th_3);
            let __th_5 = cons(vec![sym("lbl"), ".Lr4sw_m"], __th_4);
            let __th_6 = cons(vec![sym("ubfm"), 6, 5, 0, 1], __th_5);
            let __th_7 = cons(vec![sym("add-r"), 7, 6, 6], __th_6);
            let __th_8 = cons(vec![sym("add-r"), 7, 7, 6], __th_7);
            let __th_9 = cons(vec![sym("lsrv"), 8, 2, 7], __th_8);
            let __th_10 = cons(vec![sym("ubfm"), 8, 8, 0, 2], __th_9);
            let __th_11 = cons(vec![sym("ubfm"), 9, 5, 2, 63], __th_10);
            let __th_12 = cons(vec![sym("ubfm"), 9, 9, 62, 61], __th_11);
            let __th_13 = cons(vec![sym("cmp-i"), 8, 4], __th_12);
            let __th_14 = cons(vec![sym("bcond"), "ge", ".Lr4sw_c"], __th_13);
            let __th_15 = cons(vec![sym("add-r"), 8, 8, 9], __th_14);
            let __th_16 = cons(vec![sym("add-r"), 10, 17, 5], __th_15);
            let __th_17 = cons(vec![sym("str-b"), 8, 10, 0], __th_16);
            let __th_18 = cons(vec![sym("str-b"), 31, 10, 16], __th_17);
            let __th_19 = cons(vec![sym("b"), ".Lr4sw_n"], __th_18);
            let __th_20 = cons(vec![sym("lbl"), ".Lr4sw_c"], __th_19);
            let __th_21 = cons(vec![sym("movz"), 11, 255, 0], __th_20);
            let __th_22 = cons(vec![sym("add-r"), 10, 17, 5], __th_21);
            let __th_23 = cons(vec![sym("str-b"), 11, 10, 0], __th_22);
            let __th_24 = cons(vec![sym("cmp-i"), 8, 5], __th_23);
            let __th_25 = cons(vec![sym("bcond"), "eq", ".Lr4sw_ff"], __th_24);
            let __th_26 = cons(vec![sym("str-b"), 31, 10, 16], __th_25);
            let __th_27 = cons(vec![sym("b"), ".Lr4sw_n"], __th_26);
            let __th_28 = cons(vec![sym("lbl"), ".Lr4sw_ff"], __th_27);
            let __th_29 = cons(vec![sym("str-b"), 11, 10, 16], __th_28);
            let __th_30 = cons(vec![sym("lbl"), ".Lr4sw_n"], __th_29);
            let __th_31 = cons(vec![sym("add-i"), 5, 5, 1], __th_30);
            let __th_32 = cons(vec![sym("cmp-i"), 5, 16], __th_31);
            let __th_33 = cons(vec![sym("bcond"), "lo", ".Lr4sw_m"], __th_32);
            let __th_34 = cons(vec![sym("ldr-q"), 1, 31, 0], __th_33);
            let __th_35 = cons(vec![sym("ldr-q"), 2, 31, 16], __th_34);
            let __th_36 = cons(vec![sym("lbl"), ".Lr4sw_lp"], __th_35);
            let __th_37 = cons(xa_r4a_r2(1019282432, 0, 1), __th_36);
            let __th_38 = cons(xa_r4a_r3(1308622848, 0, 0, 1), __th_37);
            let __th_39 = cons(vec![sym("v-orr"), sym("b16"), 0, 0, 2], __th_38);
            let __th_40 = cons(xa_r4a_r2(1015088128, 0, 0), __th_39);
            let __th_41 = cons(vec![sym("sub-i"), 3, 3, 4], __th_40);
            let __th_42 = cons(vec![sym("cbnz"), 3, ".Lr4sw_lp"], __th_41);
            let __th_43 = cons(vec![sym("add-i"), 31, 31, 32], __th_42);
            let __th_44 = cons(vec![sym("movz"), 0, 0, 0], __th_43);
            let __th_45 = cons(vec![sym("str-x"), 31, 28, 224], __th_44);
            cons(vec![sym("ret")], __th_45)
        }
    )
}

/// Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
/// Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
// local
fn xa_r4a_deinterleave_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("add-r"), 6, 0, 1], __th_1);
            let __th_3 = cons(vec![sym("add-r"), 7, 6, 1], __th_2);
            let __th_4 = cons(vec![sym("add-r"), 8, 7, 1], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 3, 2], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr4d_2"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 3, 3], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr4d_3"], __th_7);
            let __th_9 = cons(vec![sym("lbl"), ".Lr4d_4"], __th_8);
            let __th_10 = cons(xa_r4a_r2(1289682944, 0, 2), __th_9);
            let __th_11 = cons(xa_r4a_r2(1015088128, 0, 0), __th_10);
            let __th_12 = cons(xa_r4a_r2(1015088128, 1, 6), __th_11);
            let __th_13 = cons(xa_r4a_r2(1015088128, 2, 7), __th_12);
            let __th_14 = cons(xa_r4a_r2(1015088128, 3, 8), __th_13);
            let __th_15 = cons(vec![sym("sub-i"), 4, 4, 16], __th_14);
            let __th_16 = cons(vec![sym("cbnz"), 4, ".Lr4d_4"], __th_15);
            let __th_17 = cons(vec![sym("b"), ".Lr4d_ok"], __th_16);
            let __th_18 = cons(vec![sym("lbl"), ".Lr4d_2"], __th_17);
            let __th_19 = cons(xa_r4a_r2(1289715712, 0, 2), __th_18);
            let __th_20 = cons(xa_r4a_r2(1015088128, 0, 0), __th_19);
            let __th_21 = cons(xa_r4a_r2(1015088128, 1, 6), __th_20);
            let __th_22 = cons(vec![sym("sub-i"), 4, 4, 16], __th_21);
            let __th_23 = cons(vec![sym("cbnz"), 4, ".Lr4d_2"], __th_22);
            let __th_24 = cons(vec![sym("b"), ".Lr4d_ok"], __th_23);
            let __th_25 = cons(vec![sym("lbl"), ".Lr4d_3"], __th_24);
            let __th_26 = cons(xa_r4a_r2(1289699328, 0, 2), __th_25);
            let __th_27 = cons(xa_r4a_r2(1015088128, 0, 0), __th_26);
            let __th_28 = cons(xa_r4a_r2(1015088128, 1, 6), __th_27);
            let __th_29 = cons(xa_r4a_r2(1015088128, 2, 7), __th_28);
            let __th_30 = cons(vec![sym("sub-i"), 4, 4, 16], __th_29);
            let __th_31 = cons(vec![sym("cbnz"), 4, ".Lr4d_3"], __th_30);
            let __th_32 = cons(vec![sym("lbl"), ".Lr4d_ok"], __th_31);
            let __th_33 = cons(vec![sym("movz"), 0, 0, 0], __th_32);
            let __th_34 = cons(vec![sym("str-x"), 31, 28, 224], __th_33);
            cons(vec![sym("ret")], __th_34)
        }
    )
}

/// Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
/// Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
// local
fn xa_r4a_interleave_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("add-r"), 6, 1, 2], __th_1);
            let __th_3 = cons(vec![sym("add-r"), 7, 6, 2], __th_2);
            let __th_4 = cons(vec![sym("add-r"), 8, 7, 2], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 3, 2], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr4i_2"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 3, 3], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr4i_3"], __th_7);
            let __th_9 = cons(vec![sym("lbl"), ".Lr4i_4"], __th_8);
            let __th_10 = cons(xa_r4a_r2(1019282432, 0, 1), __th_9);
            let __th_11 = cons(xa_r4a_r2(1019282432, 1, 6), __th_10);
            let __th_12 = cons(xa_r4a_r2(1019282432, 2, 7), __th_11);
            let __th_13 = cons(xa_r4a_r2(1019282432, 3, 8), __th_12);
            let __th_14 = cons(xa_r4a_r2(1285488640, 0, 0), __th_13);
            let __th_15 = cons(vec![sym("sub-i"), 4, 4, 16], __th_14);
            let __th_16 = cons(vec![sym("cbnz"), 4, ".Lr4i_4"], __th_15);
            let __th_17 = cons(vec![sym("b"), ".Lr4i_ok"], __th_16);
            let __th_18 = cons(vec![sym("lbl"), ".Lr4i_2"], __th_17);
            let __th_19 = cons(xa_r4a_r2(1019282432, 0, 1), __th_18);
            let __th_20 = cons(xa_r4a_r2(1019282432, 1, 6), __th_19);
            let __th_21 = cons(xa_r4a_r2(1285521408, 0, 0), __th_20);
            let __th_22 = cons(vec![sym("sub-i"), 4, 4, 16], __th_21);
            let __th_23 = cons(vec![sym("cbnz"), 4, ".Lr4i_2"], __th_22);
            let __th_24 = cons(vec![sym("b"), ".Lr4i_ok"], __th_23);
            let __th_25 = cons(vec![sym("lbl"), ".Lr4i_3"], __th_24);
            let __th_26 = cons(xa_r4a_r2(1019282432, 0, 1), __th_25);
            let __th_27 = cons(xa_r4a_r2(1019282432, 1, 6), __th_26);
            let __th_28 = cons(xa_r4a_r2(1019282432, 2, 7), __th_27);
            let __th_29 = cons(xa_r4a_r2(1285505024, 0, 0), __th_28);
            let __th_30 = cons(vec![sym("sub-i"), 4, 4, 16], __th_29);
            let __th_31 = cons(vec![sym("cbnz"), 4, ".Lr4i_3"], __th_30);
            let __th_32 = cons(vec![sym("lbl"), ".Lr4i_ok"], __th_31);
            let __th_33 = cons(vec![sym("movz"), 0, 0, 0], __th_32);
            let __th_34 = cons(vec![sym("str-x"), 31, 28, 224], __th_33);
            cons(vec![sym("ret")], __th_34)
        }
    )
}

/// Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`.
// local
fn xa_r4a_macc_load(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("cmp-i"), 10, 1], __th_1);
    let __th_3 = cons(vec![sym("bcond"), "eq", ".Lr4m_s1"], __th_2);
    let __th_4 = cons(vec![sym("add-i"), 11, 10, 4], __th_3);
    let __th_5 = cons(vec![sym("cbz"), 11, ".Lr4m_sm4"], __th_4);
    let __th_6 = cons(vec![sym("add-i"), 11, 10, 2], __th_5);
    let __th_7 = cons(vec![sym("cbz"), 11, ".Lr4m_sm2"], __th_6);
    let __th_8 = cons(vec![sym("cmp-i"), 10, 0], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "eq", ".Lr4m_s0"], __th_8);
    let __th_10 = cons(vec![sym("cmp-i"), 10, 2], __th_9);
    let __th_11 = cons(vec![sym("bcond"), "eq", ".Lr4m_s2"], __th_10);
    let __th_12 = cons(vec![sym("cmp-i"), 10, 3], __th_11);
    let __th_13 = cons(vec![sym("bcond"), "eq", ".Lr4m_s3"], __th_12);
    let __th_14 = cons(xa_r4a_r2(1289682944, 16, 9), __th_13);
    let __th_15 = cons(vec![sym("b"), ".Lr4m_ld"], __th_14);
    let __th_16 = cons(vec![sym("lbl"), ".Lr4m_s1"], __th_15);
    let __th_17 = cons(xa_r4a_r2(1019282432, 16, 9), __th_16);
    let __th_18 = cons(vec![sym("b"), ".Lr4m_ld"], __th_17);
    let __th_19 = cons(vec![sym("lbl"), ".Lr4m_sm4"], __th_18);
    let __th_20 = cons(xa_r4a_r2(1019282432, 16, 9), __th_19);
    let __th_21 = cons(xa_r4a_r3(1308622848, 16, 16, 7), __th_20);
    let __th_22 = cons(vec![sym("b"), ".Lr4m_ld"], __th_21);
    let __th_23 = cons(vec![sym("lbl"), ".Lr4m_sm2"], __th_22);
    let __th_24 = cons(xa_r4a_r2(4232086528, 16, 9), __th_23);
    let __th_25 = cons(xa_r4a_r3(1308637184, 16, 16, 16), __th_24);
    let __th_26 = cons(vec![sym("b"), ".Lr4m_ld"], __th_25);
    let __th_27 = cons(vec![sym("lbl"), ".Lr4m_s0"], __th_26);
    let __th_28 = cons(vec![sym("ldr-b"), 11, 9, 0], __th_27);
    let __th_29 = cons(xa_r4a_r2(1308691456, 16, 11), __th_28);
    let __th_30 = cons(vec![sym("b"), ".Lr4m_ld"], __th_29);
    let __th_31 = cons(vec![sym("lbl"), ".Lr4m_s2"], __th_30);
    let __th_32 = cons(xa_r4a_r2(1289715712, 16, 9), __th_31);
    let __th_33 = cons(vec![sym("b"), ".Lr4m_ld"], __th_32);
    let __th_34 = cons(vec![sym("lbl"), ".Lr4m_s3"], __th_33);
    let __th_35 = cons(xa_r4a_r2(1289699328, 16, 9), __th_34);
    cons(vec![sym("lbl"), ".Lr4m_ld"], __th_35)
}

/// Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
/// Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
// local
fn xa_r4a_macc_u8_ir(lbl: Val) -> Val {
    let a0 = xa_be_a64_emit_imm64_onto(
        6,
        1012760212052510728,
        xa_be_a64_emit_imm64_onto(
            5,
            434038829347897344,
            cons(vec![sym("sub-i"), 31, 31, 48], vec![vec![sym("lbl"), lbl]])
        )
    );
    let a1 = {
        let __th_1 = a0;
        let __th_2 = cons(vec![sym("add-i"), 17, 31, 0], __th_1);
        let __th_3 = cons(vec![sym("str-x"), 5, 31, 32], __th_2);
        let __th_4 = cons(vec![sym("str-x"), 6, 31, 40], __th_3);
        let __th_5 = cons(vec![sym("ldr-q"), 7, 31, 32], __th_4);
        let __th_6 = cons(vec![sym("ldr-x"), 5, 1, 0], __th_5);
        let __th_7 = cons(vec![sym("str-x"), 5, 31, 0], __th_6);
        let __th_8 = cons(vec![sym("ldr-x"), 5, 1, 8], __th_7);
        let __th_9 = cons(vec![sym("str-x"), 5, 31, 8], __th_8);
        let __th_10 = cons(vec![sym("ldr-x"), 5, 1, 16], __th_9);
        let __th_11 = cons(vec![sym("str-x"), 5, 31, 16], __th_10);
        let __th_12 = cons(vec![sym("ldr-x"), 5, 1, 24], __th_11);
        let __th_13 = cons(vec![sym("str-x"), 5, 31, 24], __th_12);
        let __th_14 = cons(vec![sym("ldr-x"), 5, 2, 80], __th_13);
        let __th_15 = cons(xa_r4a_r2(1308888064, 5, 5), __th_14);
        let __th_16 = cons(vec![sym("ldr-x"), 6, 2, 88], __th_15);
        let __th_17 = cons(vec![sym("sub-r"), 6, 31, 6], __th_16);
        let __th_18 = cons(xa_r4a_r2(1308888064, 6, 6), __th_17);
        let __th_19 = cons(vec![sym("ldr-x"), 12, 2, 0], __th_18);
        let __th_20 = cons(vec![sym("lbl"), ".Lr4m_out"], __th_19);
        let __th_21 = cons(vec![sym("v-mov"), 0, 5], __th_20);
        let __th_22 = cons(vec![sym("v-mov"), 1, 5], __th_21);
        let __th_23 = cons(vec![sym("v-mov"), 2, 5], __th_22);
        let __th_24 = cons(vec![sym("v-mov"), 3, 5], __th_23);
        let __th_25 = cons(vec![sym("movz"), 8, 0, 0], __th_24);
        let __th_26 = cons(vec![sym("lbl"), ".Lr4m_in"], __th_25);
        let __th_27 = cons(vec![sym("ubfm"), 13, 8, 61, 60], __th_26);
        let __th_28 = cons(vec![sym("add-r"), 14, 17, 13], __th_27);
        let __th_29 = cons(vec![sym("ldr-x"), 9, 14, 0], __th_28);
        let __th_30 = cons(vec![sym("add-r"), 15, 2, 13], __th_29);
        cons(vec![sym("ldr-x"), 10, 15, 48], __th_30)
    };
    let a2 = xa_r4a_macc_load(a1);
    reverse(
        {
            let __th_1 = a2;
            let __th_2 = cons(vec![sym("str-x"), 9, 14, 0], __th_1);
            let __th_3 = cons(vec![sym("ldr-x"), 11, 15, 16], __th_2);
            let __th_4 = cons(xa_r4a_r2(1308888064, 4, 11), __th_3);
            let __th_5 = cons(xa_r4a_r2(789095424, 21, 16), __th_4);
            let __th_6 = cons(xa_r4a_r2(1862837248, 22, 16), __th_5);
            let __th_7 = cons(xa_r4a_r2(789619712, 17, 21), __th_6);
            let __th_8 = cons(vec![sym("v-mla"), sym("s4"), 0, 17, 4], __th_7);
            let __th_9 = cons(xa_r4a_r2(1863361536, 18, 21), __th_8);
            let __th_10 = cons(vec![sym("v-mla"), sym("s4"), 1, 18, 4], __th_9);
            let __th_11 = cons(xa_r4a_r2(789619712, 19, 22), __th_10);
            let __th_12 = cons(vec![sym("v-mla"), sym("s4"), 2, 19, 4], __th_11);
            let __th_13 = cons(xa_r4a_r2(1863361536, 20, 22), __th_12);
            let __th_14 = cons(vec![sym("v-mla"), sym("s4"), 3, 20, 4], __th_13);
            let __th_15 = cons(vec![sym("add-i"), 8, 8, 1], __th_14);
            let __th_16 = cons(vec![sym("cmp-r"), 8, 12], __th_15);
            let __th_17 = cons(vec![sym("bcond"), "lo", ".Lr4m_in"], __th_16);
            let __th_18 = cons(xa_r4a_r3(1319126016, 0, 0, 6), __th_17);
            let __th_19 = cons(xa_r4a_r3(1319126016, 1, 1, 6), __th_18);
            let __th_20 = cons(xa_r4a_r3(1319126016, 2, 2, 6), __th_19);
            let __th_21 = cons(xa_r4a_r3(1319126016, 3, 3, 6), __th_20);
            let __th_22 = cons(xa_r4a_r2(241256448, 0, 0), __th_21);
            let __th_23 = cons(xa_r4a_r2(1314998272, 0, 1), __th_22);
            let __th_24 = cons(xa_r4a_r2(241256448, 2, 2), __th_23);
            let __th_25 = cons(xa_r4a_r2(1314998272, 2, 3), __th_24);
            let __th_26 = cons(xa_r4a_r2(773924864, 0, 0), __th_25);
            let __th_27 = cons(xa_r4a_r2(1847666688, 0, 2), __th_26);
            let __th_28 = cons(xa_r4a_r2(1015088128, 0, 0), __th_27);
            let __th_29 = cons(vec![sym("sub-i"), 3, 3, 16], __th_28);
            let __th_30 = cons(vec![sym("cbnz"), 3, ".Lr4m_out"], __th_29);
            let __th_31 = cons(vec![sym("add-i"), 31, 31, 48], __th_30);
            let __th_32 = cons(vec![sym("movz"), 0, 0, 0], __th_31);
            let __th_33 = cons(vec![sym("str-x"), 31, 28, 224], __th_32);
            cons(vec![sym("ret")], __th_33)
        }
    )
}

/// Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
/// NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
// local
fn xa_r4a_resample_h_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("sub-i"), 31, 31, 32], __th_1);
            let __th_3 = cons(vec![sym("add-i"), 17, 31, 0], __th_2);
            let __th_4 = cons(vec![sym("ldr-x"), 6, 5, 0], __th_3);
            let __th_5 = cons(vec![sym("ldr-x"), 7, 5, 16], __th_4);
            let __th_6 = cons(vec![sym("ldr-x"), 8, 5, 24], __th_5);
            let __th_7 = cons(vec![sym("ldr-x"), 9, 5, 32], __th_6);
            let __th_8 = cons(vec![sym("movz"), 10, 0, 0], __th_7);
            let __th_9 = cons(vec![sym("lbl"), ".Lr4rh_d"], __th_8);
            let __th_10 = cons(vec![sym("cmp-r"), 10, 6], __th_9);
            let __th_11 = cons(vec![sym("bcond"), "hs", ".Lr4rh_ok"], __th_10);
            let __th_12 = cons(vec![sym("ubfm"), 11, 10, 61, 60], __th_11);
            let __th_13 = cons(vec![sym("add-r"), 11, 4, 11], __th_12);
            let __th_14 = cons(vec![sym("ldr-x"), 12, 11, 0], __th_13);
            let __th_15 = cons(vec![sym("ldr-x"), 13, 11, 8], __th_14);
            let __th_16 = cons(vec![sym("v-movi0"), 0], __th_15);
            let __th_17 = cons(vec![sym("v-movi0"), 1], __th_16);
            let __th_18 = cons(vec![sym("lbl"), ".Lr4rh_t"], __th_17);
            let __th_19 = cons(vec![sym("cmp-r"), 12, 13], __th_18);
            let __th_20 = cons(vec![sym("bcond"), "hs", ".Lr4rh_fin"], __th_19);
            let __th_21 = cons(vec![sym("ubfm"), 14, 12, 61, 60], __th_20);
            let __th_22 = cons(vec![sym("add-r"), 15, 2, 14], __th_21);
            let __th_23 = cons(vec![sym("ldr-x"), 15, 15, 0], __th_22);
            let __th_24 = cons(vec![sym("ubfm"), 15, 15, 62, 61], __th_23);
            let __th_25 = cons(vec![sym("add-r"), 15, 1, 15], __th_24);
            let __th_26 = cons(xa_r4a_r2(3175088128, 2, 15), __th_25);
            let __th_27 = cons(xa_r4a_r2(789095424, 2, 2), __th_26);
            let __th_28 = cons(xa_r4a_r2(789619712, 2, 2), __th_27);
            let __th_29 = cons(vec![sym("add-r"), 15, 3, 14], __th_28);
            let __th_30 = cons(vec![sym("ldr-x"), 15, 15, 0], __th_29);
            let __th_31 = cons(xa_r4a_r2(1308888064, 3, 15), __th_30);
            let __th_32 = cons(xa_r4a_r3(245399552, 0, 2, 3), __th_31);
            let __th_33 = cons(xa_r4a_r3(1319141376, 1, 2, 3), __th_32);
            let __th_34 = cons(vec![sym("add-i"), 12, 12, 1], __th_33);
            let __th_35 = cons(vec![sym("b"), ".Lr4rh_t"], __th_34);
            let __th_36 = cons(vec![sym("lbl"), ".Lr4rh_fin"], __th_35);
            let __th_37 = cons(vec![sym("str-q"), 0, 31, 0], __th_36);
            let __th_38 = cons(vec![sym("str-q"), 1, 31, 16], __th_37);
            let __th_39 = cons(vec![sym("movz"), 12, 0, 0], __th_38);
            let __th_40 = cons(vec![sym("lbl"), ".Lr4rh_c"], __th_39);
            let __th_41 = cons(vec![sym("ubfm"), 14, 12, 61, 60], __th_40);
            let __th_42 = cons(vec![sym("add-r"), 14, 17, 14], __th_41);
            let __th_43 = cons(vec![sym("ldr-x"), 15, 14, 0], __th_42);
            let __th_44 = cons(vec![sym("cbnz"), 7, ".Lr4rh_div"], __th_43);
            let __th_45 = cons(vec![sym("add-r"), 15, 15, 8], __th_44);
            let __th_46 = cons(vec![sym("asrv"), 15, 15, 9], __th_45);
            let __th_47 = cons(vec![sym("b"), ".Lr4rh_cl"], __th_46);
            let __th_48 = cons(vec![sym("lbl"), ".Lr4rh_div"], __th_47);
            let __th_49 = cons(vec![sym("ubfm"), 15, 15, 56, 55], __th_48);
            let __th_50 = cons(vec![sym("add-r"), 15, 15, 8], __th_49);
            let __th_51 = cons(vec![sym("udiv"), 15, 15, 9], __th_50);
            let __th_52 = cons(vec![sym("lbl"), ".Lr4rh_cl"], __th_51);
            let __th_53 = cons(vec![sym("movn"), 16, 0, 0], __th_52);
            let __th_54 = cons(vec![sym("ubfm"), 16, 16, 33, 32], __th_53);
            let __th_55 = cons(vec![sym("cmp-r"), 15, 16], __th_54);
            let __th_56 = cons(vec![sym("bcond"), "ge", ".Lr4rh_hi"], __th_55);
            let __th_57 = cons(vec![sym("mov-rr"), 15, 16], __th_56);
            let __th_58 = cons(vec![sym("lbl"), ".Lr4rh_hi"], __th_57);
            let __th_59 = cons(vec![sym("movz"), 16, 32767, 1], __th_58);
            let __th_60 = cons(vec![sym("movk"), 16, 65535, 0], __th_59);
            let __th_61 = cons(vec![sym("cmp-r"), 15, 16], __th_60);
            let __th_62 = cons(vec![sym("bcond"), "le", ".Lr4rh_st"], __th_61);
            let __th_63 = cons(vec![sym("mov-rr"), 15, 16], __th_62);
            let __th_64 = cons(vec![sym("lbl"), ".Lr4rh_st"], __th_63);
            let __th_65 = cons(vec![sym("ubfm"), 14, 10, 62, 61], __th_64);
            let __th_66 = cons(vec![sym("add-r"), 14, 14, 12], __th_65);
            let __th_67 = cons(vec![sym("ubfm"), 14, 14, 62, 61], __th_66);
            let __th_68 = cons(vec![sym("add-r"), 14, 0, 14], __th_67);
            let __th_69 = cons(vec![sym("str-w"), 15, 14, 0], __th_68);
            let __th_70 = cons(vec![sym("add-i"), 12, 12, 1], __th_69);
            let __th_71 = cons(vec![sym("cmp-i"), 12, 4], __th_70);
            let __th_72 = cons(vec![sym("bcond"), "lo", ".Lr4rh_c"], __th_71);
            let __th_73 = cons(vec![sym("add-i"), 10, 10, 1], __th_72);
            let __th_74 = cons(vec![sym("b"), ".Lr4rh_d"], __th_73);
            let __th_75 = cons(vec![sym("lbl"), ".Lr4rh_ok"], __th_74);
            let __th_76 = cons(vec![sym("add-i"), 31, 31, 32], __th_75);
            let __th_77 = cons(vec![sym("movz"), 0, 0, 0], __th_76);
            let __th_78 = cons(vec![sym("str-x"), 31, 28, 224], __th_77);
            cons(vec![sym("ret")], __th_78)
        }
    )
}

/// Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
/// NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
// local
fn xa_r4a_resample_v16_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("sub-i"), 31, 31, 32], __th_1);
            let __th_3 = cons(vec![sym("add-i"), 17, 31, 0], __th_2);
            let __th_4 = cons(vec![sym("ldr-x"), 6, 5, 8], __th_3);
            let __th_5 = cons(vec![sym("ldr-x"), 7, 5, 32], __th_4);
            let __th_6 = cons(vec![sym("ldr-x"), 8, 5, 40], __th_5);
            let __th_7 = cons(vec![sym("ldr-x"), 9, 5, 48], __th_6);
            let __th_8 = cons(vec![sym("ldr-x"), 10, 5, 56], __th_7);
            let __th_9 = cons(vec![sym("movz"), 11, 0, 0], __th_8);
            let __th_10 = cons(vec![sym("lbl"), ".Lr4rv_k"], __th_9);
            let __th_11 = cons(vec![sym("cmp-r"), 11, 6], __th_10);
            let __th_12 = cons(vec![sym("bcond"), "hs", ".Lr4rv_ok"], __th_11);
            let __th_13 = cons(vec![sym("ldr-x"), 12, 5, 16], __th_12);
            let __th_14 = cons(vec![sym("ldr-x"), 13, 5, 24], __th_13);
            let __th_15 = cons(vec![sym("v-movi0"), 0], __th_14);
            let __th_16 = cons(vec![sym("v-movi0"), 1], __th_15);
            let __th_17 = cons(vec![sym("lbl"), ".Lr4rv_t"], __th_16);
            let __th_18 = cons(vec![sym("cmp-r"), 12, 13], __th_17);
            let __th_19 = cons(vec![sym("bcond"), "hs", ".Lr4rv_fin"], __th_18);
            let __th_20 = cons(vec![sym("ubfm"), 14, 12, 61, 60], __th_19);
            let __th_21 = cons(vec![sym("add-r"), 15, 3, 14], __th_20);
            let __th_22 = cons(vec![sym("ldr-x"), 15, 15, 0], __th_21);
            let __th_23 = cons(vec![sym("sub-r"), 15, 15, 7], __th_22);
            let __th_24 = cons(vec![sym("mul"), 15, 15, 2], __th_23);
            let __th_25 = cons(vec![sym("add-r"), 15, 15, 11], __th_24);
            let __th_26 = cons(vec![sym("ubfm"), 15, 15, 62, 61], __th_25);
            let __th_27 = cons(vec![sym("add-r"), 15, 1, 15], __th_26);
            let __th_28 = cons(vec![sym("ldr-q"), 2, 15, 0], __th_27);
            let __th_29 = cons(vec![sym("add-r"), 15, 4, 14], __th_28);
            let __th_30 = cons(vec![sym("ldr-x"), 15, 15, 0], __th_29);
            let __th_31 = cons(xa_r4a_r2(1308888064, 3, 15), __th_30);
            let __th_32 = cons(xa_r4a_r3(245399552, 0, 2, 3), __th_31);
            let __th_33 = cons(xa_r4a_r3(1319141376, 1, 2, 3), __th_32);
            let __th_34 = cons(vec![sym("add-i"), 12, 12, 1], __th_33);
            let __th_35 = cons(vec![sym("b"), ".Lr4rv_t"], __th_34);
            let __th_36 = cons(vec![sym("lbl"), ".Lr4rv_fin"], __th_35);
            let __th_37 = cons(vec![sym("str-q"), 0, 31, 0], __th_36);
            let __th_38 = cons(vec![sym("str-q"), 1, 31, 16], __th_37);
            let __th_39 = cons(vec![sym("movz"), 12, 0, 0], __th_38);
            let __th_40 = cons(vec![sym("lbl"), ".Lr4rv_c"], __th_39);
            let __th_41 = cons(vec![sym("ubfm"), 14, 12, 61, 60], __th_40);
            let __th_42 = cons(vec![sym("add-r"), 14, 17, 14], __th_41);
            let __th_43 = cons(vec![sym("ldr-x"), 15, 14, 0], __th_42);
            let __th_44 = cons(vec![sym("add-r"), 15, 15, 9], __th_43);
            let __th_45 = cons(vec![sym("cbnz"), 8, ".Lr4rv_div"], __th_44);
            let __th_46 = cons(vec![sym("asrv"), 15, 15, 10], __th_45);
            let __th_47 = cons(vec![sym("b"), ".Lr4rv_cl"], __th_46);
            let __th_48 = cons(vec![sym("lbl"), ".Lr4rv_div"], __th_47);
            let __th_49 = cons(vec![sym("cmp-i"), 15, 0], __th_48);
            let __th_50 = cons(vec![sym("bcond"), "gt", ".Lr4rv_dp"], __th_49);
            let __th_51 = cons(vec![sym("movz"), 15, 0, 0], __th_50);
            let __th_52 = cons(vec![sym("b"), ".Lr4rv_cl"], __th_51);
            let __th_53 = cons(vec![sym("lbl"), ".Lr4rv_dp"], __th_52);
            let __th_54 = cons(vec![sym("udiv"), 15, 15, 10], __th_53);
            let __th_55 = cons(vec![sym("lbl"), ".Lr4rv_cl"], __th_54);
            let __th_56 = cons(vec![sym("cmp-i"), 15, 0], __th_55);
            let __th_57 = cons(vec![sym("bcond"), "ge", ".Lr4rv_hi"], __th_56);
            let __th_58 = cons(vec![sym("movz"), 15, 0, 0], __th_57);
            let __th_59 = cons(vec![sym("lbl"), ".Lr4rv_hi"], __th_58);
            let __th_60 = cons(vec![sym("cmp-i"), 15, 255], __th_59);
            let __th_61 = cons(vec![sym("bcond"), "le", ".Lr4rv_st"], __th_60);
            let __th_62 = cons(vec![sym("movz"), 15, 255, 0], __th_61);
            let __th_63 = cons(vec![sym("lbl"), ".Lr4rv_st"], __th_62);
            let __th_64 = cons(vec![sym("add-r"), 14, 11, 12], __th_63);
            let __th_65 = cons(vec![sym("add-r"), 14, 0, 14], __th_64);
            let __th_66 = cons(vec![sym("str-b"), 15, 14, 0], __th_65);
            let __th_67 = cons(vec![sym("add-i"), 12, 12, 1], __th_66);
            let __th_68 = cons(vec![sym("cmp-i"), 12, 4], __th_67);
            let __th_69 = cons(vec![sym("bcond"), "lo", ".Lr4rv_c"], __th_68);
            let __th_70 = cons(vec![sym("add-i"), 11, 11, 4], __th_69);
            let __th_71 = cons(vec![sym("b"), ".Lr4rv_k"], __th_70);
            let __th_72 = cons(vec![sym("lbl"), ".Lr4rv_ok"], __th_71);
            let __th_73 = cons(vec![sym("add-i"), 31, 31, 32], __th_72);
            let __th_74 = cons(vec![sym("movz"), 0, 0, 0], __th_73);
            let __th_75 = cons(vec![sym("str-x"), 31, 28, 224], __th_74);
            cons(vec![sym("ret")], __th_75)
        }
    )
}

/// Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf).
pub fn xa_a64_r4_media_leaf_ir(fname: Val, lbl: Val) -> Val {
    if (fname == "rt_r4_byte_op_hw") {
        xa_r4a_byte_op_ir(lbl)
    } else if (fname == "rt_r4_swizzle4_hw") {
        xa_r4a_swizzle4_ir(lbl)
    } else if (fname == "rt_r4_deinterleave_hw") {
        xa_r4a_deinterleave_ir(lbl)
    } else if (fname == "rt_r4_interleave_hw") {
        xa_r4a_interleave_ir(lbl)
    } else if (fname == "rt_r4_macc_u8_hw") {
        xa_r4a_macc_u8_ir(lbl)
    } else if (fname == "rt_r4_resample_h_hw") {
        xa_r4a_resample_h_ir(lbl)
    } else if (fname == "rt_r4_resample_v16_hw") {
        xa_r4a_resample_v16_ir(lbl)
    } else {
        xa_a64_r5_media_leaf_ir(fname, lbl)
    }
}

/// Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`).
pub fn xa_be_a64_swap_rel_cc(cc: Val) -> Val {
    if ((cc == "eq") || (cc == "e")) {
        "eq"
    } else if (cc == "ne") {
        "ne"
    } else if ((cc == "lt") || (cc == "l")) {
        "gt"
    } else if ((cc == "gt") || (cc == "g")) {
        "lt"
    } else if (cc == "le") {
        "ge"
    } else if (cc == "ge") {
        "le"
    } else if ((cc == "lo") || (cc == "cc") || (cc == "b")) {
        "hi"
    } else if ((cc == "hi") || (cc == "a")) {
        "lo"
    } else if ((cc == "ls") || (cc == "be")) {
        "hs"
    } else if ((cc == "hs") || (cc == "cs") || (cc == "ae")) {
        "ls"
    } else {
        None
    }
}

/// Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`.
pub fn xa_be_a64_pp_fold_shift_cmp_l(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (tail_2.is_none() || flag_m.is_none() || (!(al_eq(head(i1), sym("cmp-r"))))) {
        None
    } else {
        let d = nth(1, ins);
        let rn = nth(2, ins);
        let sk = xa_be_a64_peep_shift_kind(ins);
        if (sk.is_none() ||
            (!(d < 31)) ||
            (!(rn < 31)) ||
            (!(nth(1, i1) == d)) ||
            (nth(2, i1) == d) ||
            (!(nth(2, i1) < 31))) {
            None
        } else {
            let other = nth(2, i1);
            let i2 = head(tail_2);
            let tail2 = tail(tail_2);
            let op2 = head(i2);
            let cop = {
                let __xar_case_k = head(sk);
                if __xar_case_k == sym("lsl") {
                    sym("cmp-r-lsl")
                } else if __xar_case_k == sym("lsr") {
                    sym("cmp-r-lsr")
                } else {
                    sym("cmp-r-asr")
                }
            };
            let ncmp = vec![cop, other, rn, tail(sk)];
            if al_eq(op2, sym("bcond")) {
                let scc = xa_be_a64_swap_rel_cc(nth(1, i2));
                let tgt = nth(2, i2);
                if ((!scc.is_none()) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail2, tgt, flag_m))) &&
                    al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(d, tgt, lbl_m, lin_m))) &&
                    al_truthy(&(xa_be_a64_pp_dead_after_p(
                        d,
                        tail2,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    )))) {
                    cons(vec![ncmp, vec![sym("bcond"), scc, tgt]], tail2)
                } else {
                    None
                }
            } else if al_eq(op2, sym("cset")) {
                let scc = xa_be_a64_swap_rel_cc(nth(2, i2));
                if ((!scc.is_none()) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, 16))) &&
                    ((nth(1, i2) == d) ||
                        al_truthy(&(xa_be_a64_pp_dead_after_p(
                            d,
                            tail2,
                            lbl_m,
                            lin_m,
                            call_use_m,
                            single_ret_p,
                            single_ret_p,
                            raw_mv_p,
                            32
                        ))))) {
                    cons(vec![ncmp, vec![sym("cset"), nth(1, i2), scc]], tail2)
                } else {
                    None
                }
            } else if (al_eq(op2, sym("csel")) ||
                al_eq(op2, sym("csinc")) ||
                al_eq(op2, sym("csinv")) ||
                al_eq(op2, sym("csneg")) ||
                al_eq(op2, sym("fcsel-d"))) {
                let scc = xa_be_a64_swap_rel_cc(nth(4, i2));
                let is_fp = al_eq(op2, sym("fcsel-d"));
                let reads_d = ((!al_truthy(&(is_fp))) && ((nth(2, i2) == d) || (nth(3, i2) == d)));
                if ((!scc.is_none()) &&
                    (!al_truthy(&(reads_d))) &&
                    al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail2, flag_m, 16))) &&
                    (((!al_truthy(&(is_fp))) && (nth(1, i2) == d)) ||
                        al_truthy(&(xa_be_a64_pp_dead_after_p(
                            d,
                            tail2,
                            lbl_m,
                            lin_m,
                            call_use_m,
                            single_ret_p,
                            single_ret_p,
                            raw_mv_p,
                            32
                        ))))) {
                    cons(vec![ncmp, vec![op2, nth(1, i2), nth(2, i2), nth(3, i2), scc]], tail2)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`.
// local
fn xa_be_a64_pp_g1_sink_mid_p(mid: Val, d: Val, r1: Val, r2: Val) -> Val {
    let op = head(mid);
    if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
                true
            } else {
                None
            }
        })) {
        {
            let ud = xa_be_a64_peep_live_ud(mid, 0, 0, None);
            if (ud == 536870911) {
                None
            } else {
                let u = (ud & 536870911);
                let df = (ud >> 29);
                (
                    ((u & al_wrap((1 << (d & 63)))) == 0) &&
                    (
                        ((df & al_wrap((1 << (d & 63)))) == 0) &&
                        (
                            ((df & al_wrap((1 << (r1 & 63)))) == 0) &&
                            ((r2 < 0) || ((df & al_wrap((1 << (r2 & 63)))) == 0))
                        )
                    )
                )
            }
        }
    } else {
        None
    }
}

/// Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead.
pub fn xa_be_a64_pp_fold_mul_one(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (!(al_eq(head(ins), sym("mul")) &&
        (al_eq(head(i1), sym("add-r")) || al_eq(head(i1), sym("sub-r"))) &&
        (nth(1, ins) < 31) &&
        (nth(2, ins) < 31) &&
        (nth(3, ins) < 31) &&
        (nth(1, i1) < 31) &&
        (nth(2, i1) < 31) &&
        (nth(3, i1) < 31) &&
        ((nth(1, i1) == nth(1, ins)) ||
            al_truthy(&(xa_be_a64_pp_dead_after_p(
                nth(1, ins),
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            )))))) {
        None
    } else {
        let d = nth(1, ins);
        let ma = nth(2, ins);
        let mb = nth(3, ins);
        let dst = nth(1, i1);
        let x = nth(2, i1);
        let y = nth(3, i1);
        if (al_eq(head(i1), sym("add-r")) && (x == d) && (!(y == d))) {
            cons(vec![sym("madd"), dst, ma, mb, y], tail_2)
        } else if (al_eq(head(i1), sym("add-r")) && (y == d) && (!(x == d))) {
            cons(vec![sym("madd"), dst, ma, mb, x], tail_2)
        } else if (al_eq(head(i1), sym("sub-r")) && (y == d) && (!(x == d))) {
            cons(vec![sym("msub"), dst, ma, mb, x], tail_2)
        } else {
            None
        }
    }
}

/// Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead.
pub fn xa_be_a64_pp_fold_mov_memrx(r: Val, s: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let op1 = head(i1);
    if al_truthy(&({
        let __xar_case_k = op1;
        if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
            true
        } else {
            None
        }
    })) {
        let rt = nth(1, i1);
        let rn = nth(2, i1);
        let rm = nth(3, i1);
        let sb = nth(4, i1);
        if (((rn == r) || (rm == r)) &&
            ((rt == r) ||
                al_truthy(&(xa_be_a64_pp_dead_after_p(
                    r,
                    tail_2,
                    lbl_m,
                    lin_m,
                    call_use_m,
                    single_ret_p,
                    single_ret_p,
                    raw_mv_p,
                    32
                ))))) {
            cons(vec![op1, rt, (if (rn == r) { s } else { rn }), (if (rm == r) { s } else { rm }), sb], tail_2)
        } else {
            None
        }
    } else if al_truthy(&({
        let __xar_case_k = op1;
        if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
            true
        } else {
            None
        }
    })) {
        let rt = nth(1, i1);
        let rn = nth(2, i1);
        let rm = nth(3, i1);
        let sb = nth(4, i1);
        if (((rt == r) || (rn == r) || (rm == r)) &&
            al_truthy(&(xa_be_a64_pp_dead_after_p(
                r,
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            )))) {
            cons(
                vec![
                    op1,
                    (if (rt == r) { s } else { rt }),
                    (if (rn == r) { s } else { rn }),
                    (if (rm == r) { s } else { rm }),
                    sb
                ],
                tail_2
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
/// all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
pub fn xa_be_a64_pp_ext_rule_w2(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let op = head(ins);
    let op1 = head(i1);
    if (al_eq(op, sym("and-bm")) &&
        (nth(4, ins) == 0) &&
        (nth(1, ins) < 31) &&
        (nth(2, ins) < 31) &&
        (al_eq(op1, sym("cbz")) || al_eq(op1, sym("cbnz"))) &&
        (nth(1, i1) == nth(1, ins)) &&
        al_truthy(&(xa_be_a64_pp_dead_at_lbl_p(nth(1, ins), nth(2, i1), lbl_m, lin_m))) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        let bit = (al_wrap((64 - nth(3, ins))) & 63);
        cons(
            vec![(if al_eq(op1, sym("cbnz")) { sym("tbnz") } else { sym("tbz") }), nth(2, ins), bit, nth(2, i1)],
            tail_2
        )
    } else if (al_eq(op, sym("movz")) &&
        (nth(2, ins) == 0) &&
        (nth(3, ins) == 0) &&
        (nth(1, ins) < 29) &&
        al_truthy(&({
            let __xar_case_k = op1;
            if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
                true
            } else {
                None
            }
        })) &&
        (nth(1, i1) == nth(1, ins)) &&
        (!(nth(2, i1) == nth(1, ins))) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        cons(vec![op1, 31, nth(2, i1), nth(3, i1)], tail_2)
    } else if (al_eq(op, sym("movz")) &&
        (nth(2, ins) == 0) &&
        (nth(3, ins) == 0) &&
        (nth(1, ins) < 29) &&
        al_truthy(&({
            let __xar_case_k = op1;
            if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") {
                true
            } else {
                None
            }
        })) &&
        (nth(1, i1) == nth(1, ins)) &&
        (!(nth(2, i1) == nth(1, ins))) &&
        (!(nth(3, i1) == nth(1, ins))) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        cons(vec![op1, 31, nth(2, i1), nth(3, i1), nth(4, i1)], tail_2)
    } else if (al_eq(op, sym("movz")) &&
        (nth(2, ins) == 0) &&
        (nth(3, ins) == 0) &&
        (nth(1, ins) < 29) &&
        al_eq(op1, sym("cmp-r")) &&
        (nth(2, i1) == nth(1, ins)) &&
        (!(nth(1, i1) == nth(1, ins))) &&
        (nth(1, i1) < 31) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            nth(1, ins),
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        cons(vec![sym("cmp-i"), nth(1, i1), 0], tail_2)
    } else if (al_eq(op, sym("movz")) &&
        (nth(2, ins) == 0) &&
        (nth(3, ins) == 0) &&
        (nth(1, ins) < 29) &&
        (al_eq(op1, sym("eor-bm")) || al_eq(op1, sym("eor-bm0"))) &&
        (nth(2, i1) == nth(1, ins)) &&
        (nth(1, i1) < 29) &&
        ((nth(1, i1) == nth(1, ins)) ||
            al_truthy(&(xa_be_a64_pp_dead_after_p(
                nth(1, ins),
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            ))))) {
        cons(
            vec![
                (if al_eq(op1, sym("eor-bm")) { sym("orr-bm") } else { sym("orr-bm0") }),
                nth(1, i1),
                31,
                nth(3, i1),
                nth(4, i1)
            ],
            tail_2
        )
    } else {
        None
    }
}

/// Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`.
// local
fn xa_be_a64_pp_fold_cset_add(c: Val, cc: Val, xs: Val, mids: Val, rem: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let i0 = head(xs);
        let tail_2 = tail(xs);
        if (al_eq(head(i0), sym("add-r")) &&
            (nth(1, i0) < 31) &&
            (nth(2, i0) < 31) &&
            (nth(3, i0) < 31) &&
            ((nth(2, i0) == c) || (nth(3, i0) == c))) {
            let dst = nth(1, i0);
            let a = nth(2, i0);
            let b = nth(3, i0);
            let other = (if ((b == c) && (!(a == c))) { a } else { (if ((a == c) && (!(b == c))) { b } else { -1 }) });
            if ((other >= 0) &&
                ((dst == c) ||
                    al_truthy(&(xa_be_a64_pp_dead_after_p(
                        c,
                        tail_2,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    ))))) {
                cons(
                    xa_append_fast(reverse(mids), vec![vec![sym("csinc"), dst, other, other, xa_be_a64_invert_cc(cc)]]),
                    tail_2
                )
            } else {
                None
            }
        } else if ((rem > 0) && al_truthy(&(xa_be_a64_pp_g1_sink_mid_p(i0, c, c, -1)))) {
            xa_be_a64_pp_fold_cset_add(c, cc, tail_2, cons(i0, mids), al_wrap((rem - 1)), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        } else {
            None
        }
    }
}

/// Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
/// Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
pub fn xa_be_a64_pp_ext_multi(ins: Val, r1: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if r1.is_none() {
        None
    } else {
        let op = head(ins);
        let i1 = head(r1);
        let tail_2 = tail(r1);
        if (al_eq(op, sym("cset")) && (nth(1, ins) < 29) && (xa_be_a64_cc_code(nth(2, ins)) < 14)) {
            xa_be_a64_pp_fold_cset_add(nth(1, ins), nth(2, ins), r1, None, 2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        } else if (al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) {
            let cl = xa_be_a64_pp_fold_shift_cmp_l(ins, i1, tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
            if (!cl.is_none()) {
                cl
            } else if (pairp(tail_2) &&
                (nth(1, ins) < 29) &&
                (nth(2, ins) < 29) &&
                (!xa_be_a64_peep_shift_kind(ins).is_none()) &&
                al_truthy(&(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), -1)))) {
                let f1 = xa_be_a64_pp_fold_shift_pub(
                    ins,
                    head(tail_2),
                    tail(tail_2),
                    lbl_m,
                    lin_m,
                    call_use_m,
                    single_ret_p,
                    raw_mv_p
                );
                if (!f1.is_none()) {
                    cons(vec![i1, head(f1)], tail(f1))
                } else {
                    let f2 = xa_be_a64_pp_fold_shift_cmp_l(ins, head(tail_2), tail(tail_2), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p);
                    if (!f2.is_none()) {
                        cons(cons(i1, head(f2)), tail(f2))
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else if (al_eq(op, sym("mul")) &&
            pairp(tail_2) &&
            (nth(1, ins) < 29) &&
            (nth(2, ins) < 29) &&
            (nth(3, ins) < 29) &&
            al_truthy(&(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), nth(3, ins))))) {
            let fm = xa_be_a64_pp_fold_mul_one(ins, head(tail_2), tail(tail_2), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
            if (!fm.is_none()) {
                cons(vec![i1, head(fm)], tail(fm))
            } else {
                None
            }
        } else if (al_eq(op, sym("mov-rr")) &&
            pairp(tail_2) &&
            (nth(1, ins) < 29) &&
            (nth(2, ins) < 29) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            al_truthy(&(xa_be_a64_pp_g1_sink_mid_p(i1, nth(1, ins), nth(2, ins), -1)))) {
            let fm = xa_be_a64_pp_fold_mov_memrx(nth(1, ins), nth(2, ins), head(tail_2), tail(tail_2), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
            if (!fm.is_none()) {
                cons(vec![i1, head(fm)], tail(fm))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop).
// local
fn xa_be_a64_pp_clean_rev_mov_loop(xs: Val, prev_d: Val, prev_s: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let ins = head(xs);
        if (al_eq(head(ins), sym("mov-rr")) && (nth(1, ins) < 31) && (nth(2, ins) < 31)) {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (d == s) {
                xa_be_a64_pp_clean_rev_mov_loop(tail(xs), prev_d, prev_s, acc, true)
            } else if ((prev_d >= 0) && (((d == prev_s) && (s == prev_d)) || ((d == prev_d) && (s == prev_s)))) {
                xa_be_a64_pp_clean_rev_mov_loop(tail(xs), prev_d, prev_s, acc, true)
            } else {
                xa_be_a64_pp_clean_rev_mov_loop(tail(xs), d, s, cons(ins, acc), chg)
            }
        } else {
            xa_be_a64_pp_clean_rev_mov_loop(tail(xs), -1, -1, cons(ins, acc), chg)
        }
    }
}

/// Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged).
pub fn xa_be_a64_pp_clean_rev_mov(xs: Val) -> Val {
    let r = xa_be_a64_pp_clean_rev_mov_loop(xs, -1, -1, None, None);
    if r.is_none() {
        xs
    } else {
        r
    }
}

/// Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil.
pub fn xa_be_a64_pp_gap1_load(xs: Val, fp_only: Val, safe_min: Val) -> Val {
    if (!(pairp(xs) && pairp(tail(xs)) && pairp(tail(tail(xs))))) {
        None
    } else {
        let i0 = nth(0, xs);
        let i1 = nth(1, xs);
        let i2 = nth(2, xs);
        let tail_2 = tail(tail(tail(xs)));
        let m0 = xa_be_a64_peep_mem_info(i0);
        let m2 = xa_be_a64_peep_mem_info(i2);
        if (!((!m0.is_none()) &&
            (!m2.is_none()) &&
            al_eq(nth(0, m0), sym("x")) &&
            al_eq(nth(0, m2), sym("x")) &&
            al_truthy(&(nth(1, m0))) &&
            al_truthy(&(nth(1, m2))) &&
            (nth(3, m0) == nth(3, m2)))) {
            None
        } else {
            let r0 = nth(2, m0);
            let r2 = nth(2, m2);
            let b = nth(3, m0);
            let o0 = nth(4, m0);
            let o2 = nth(4, m2);
            let fwd = (o2 == al_wrap((o0 + 8)));
            let rev = ((!al_truthy(&(fwd))) && (o0 == al_wrap((o2 + 8))));
            let lo = (if al_truthy(&(fwd)) { o0 } else { o2 });
            let ok_al = (if al_truthy(&((if al_truthy(&(fwd)) { fwd } else { rev }))) { ((lo & 7) == 0) } else { None });
            let q = (if al_truthy(&(ok_al)) { al_div(lo, 8) } else { 999 });
            let mid_ok = if al_truthy(&(ok_al)) {
                if (q >= -64) {
                    if (q <= 63) {
                        if ((!al_truthy(&(fp_only))) || (b == 29)) {
                            if (!(r0 == r2)) {
                                if (r0 < 29) {
                                    if (r2 < 29) {
                                        if (b < 30) {
                                            if (!(b == 16)) {
                                                if (!(b == 17)) {
                                                    if (!(r0 == b)) {
                                                        if (!(r2 == b)) {
                                                            al_or(
                                                                xa_be_a64_peep_pure_reg_mid_p(i1),
                                                                || if (b == 29) {
                                                                    if (lo >= safe_min) {
                                                                        if (lo < -16) {
                                                                            if al_truthy(&({
                                                                                    let __xar_case_k = head(i1);
                                                                                    if __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-b") {
                                                                                        true
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                })) {
                                                                                ((nth(2, i1) < 29) && ((!(nth(2, i1) == 16)) && (!(nth(2, i1) == 17))))
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            )
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            if (!al_truthy(&(mid_ok))) {
                None
            } else {
                let ud = xa_be_a64_peep_live_ud(i1, 0, 0, None);
                if (ud == 536870911) {
                    None
                } else {
                    let u = (ud & 536870911);
                    let df0 = (ud >> 29);
                    let df = if (al_eq(head(i1), sym("movk")) && (nth(1, i1) < 29)) {
                        (df0 | al_wrap((1 << (nth(1, i1) & 63))))
                    } else {
                        df0
                    };
                    if (((u & al_wrap((1 << (r2 & 63)))) == 0) &&
                        ((df & al_wrap((1 << (r2 & 63)))) == 0) &&
                        ((df & al_wrap((1 << (b & 63)))) == 0)) {
                        let rlo = (if al_truthy(&(fwd)) { r0 } else { r2 });
                        let rhi = (if al_truthy(&(fwd)) { r2 } else { r0 });
                        cons(tail_2, vec![vec![sym("ldp-off"), rlo, rhi, b, q], i1])
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`.
// local
fn xa_be_a64_dfp_scan(xs: Val, o1: Val, o2: Val, wmask: Val, seen: Val, rem: Val, prev: Val) -> Val {
    if (xs.is_none() || (rem <= 0)) {
        None
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) && (nth(2, ins) == 29)) {
            let rv = nth(1, ins);
            let off = nth(3, ins);
            if (!((off & 7) == 0)) {
                None
            } else if (((off == o1) || (off == o2)) &&
                seen.get(off).is_none() &&
                (rv < 29) &&
                (!(rv == 16)) &&
                (!(rv == 17)) &&
                ((wmask & al_wrap((1 << (rv & 63)))) == 0)) {
                vec![off, rv, xa_rev_prepend(prev, tail(xs))]
            } else {
                xa_be_a64_dfp_scan(tail(xs), o1, o2, wmask, map_put(seen, off, true), al_wrap((rem - 1)), cons(ins, prev))
            }
        } else if (al_eq(op, sym("stp-off")) && (nth(3, ins) == 29)) {
            let s1 = al_wrap((nth(4, ins) * 8));
            xa_be_a64_dfp_scan(tail(xs), o1, o2, wmask, map_put(map_put(seen, s1, true), al_wrap((s1 + 8)), true), al_wrap((rem - 1)), cons(ins, prev))
        } else if (al_eq(op, sym("mov-rr")) && (nth(1, ins) < 29) && (nth(2, ins) < 31)) {
            xa_be_a64_dfp_scan(tail(xs), o1, o2, (wmask | al_wrap((1 << (nth(1, ins) & 63)))), seen, al_wrap((rem - 1)), cons(ins, prev))
        } else {
            None
        }
    }
}

/// Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
/// stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
// local
fn xa_be_a64_dfp_loop(xs: Val, safe_min: Val, mode: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (mode == 2) {
        xa_rev_prepend(acc, xs)
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (mode == 0) {
            if (al_eq(op, sym("stp-pre")) &&
                (nth(1, ins) == 29) &&
                (nth(2, ins) == 30) &&
                (nth(3, ins) == 31) &&
                pairp(tail(xs)) &&
                (head(tail(xs)) == vec![sym("mov-rr"), 29, 31])) {
                xa_be_a64_dfp_loop(tail(tail(xs)), safe_min, 1, cons(head(tail(xs)), cons(ins, acc)))
            } else {
                xa_be_a64_dfp_loop(tail(xs), safe_min, 0, cons(ins, acc))
            }
        } else if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("svc") || __xar_case_k == sym("lbl") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") {
                true
            } else {
                None
            }
        })) {
            xa_rev_prepend(acc, xs)
        } else if (al_eq(op, sym("stp-off")) && (nth(3, ins) == 29)) {
            let ra = nth(1, ins);
            let rb = nth(2, ins);
            let q = nth(4, ins);
            let o1 = al_wrap((q * 8));
            let o2 = al_wrap((o1 + 8));
            let c1 = ((ra == 16) && ((o1 >= safe_min) && (o1 < -16)));
            let c2 = ((rb == 16) && ((o2 >= safe_min) && (o2 < -16)));
            if (!(al_truthy(&(c1)) || al_truthy(&(c2)))) {
                xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))
            } else {
                let m = xa_be_a64_dfp_scan(tail(xs), (if al_truthy(&(c1)) { o1 } else { 999999 }), (if al_truthy(&(c2)) { o2 } else { 999999 }), 0, HashMap::new(), 10, None);
                if m.is_none() {
                    xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))
                } else {
                    let mo = nth(0, m);
                    let rv = nth(1, m);
                    let nins = vec![sym("stp-off"), (if (mo == o1) { rv } else { ra }), (if (mo == o2) { rv } else { rb }), 29, q];
                    xa_be_a64_dfp_loop(cons(nins, nth(2, m)), safe_min, 1, acc)
                }
            }
        } else {
            xa_be_a64_dfp_loop(tail(xs), safe_min, 1, cons(ins, acc))
        }
    }
}

/// Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs).
pub fn xa_be_a64_pp_fold_dead_fp_st(xs: Val, safe_min: Val) -> Val {
    if (safe_min >= -16) {
        xs
    } else {
        xa_be_a64_dfp_loop(xs, safe_min, 0, None)
    }
}

/// Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`.
pub fn xa_be_a64_cd_jsrc(v: Val, i: Val, n: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
        xa_be_a64_cd_jsrc(v, al_wrap((i + 1)), n, if tgt.is_none() {
            m
        } else {
            map_put(m, tgt, cons(i, (if m.contains_key(tgt) { m.get(tgt) } else { None })))
        })
    }
}

/// True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block.
// local
fn xa_be_a64_cd_op_ok_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("cmp-r") || __xar_case_k == sym("cmp-i") || __xar_case_k == sym("cmn-i") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
        true
    } else {
        None
    }
}

/// True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label.
// local
fn xa_be_a64_cd_uncond_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
        true
    } else {
        None
    }
}

/// Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`.
// local
fn xa_be_a64_cd_scan_back(v: Val, k: Val, rem: Val, u_m: Val, d_m: Val) -> Val {
    if ((k < 0) || (rem <= 0)) {
        None
    } else if al_eq(head(al_vec_ref(v, k)), sym("lbl")) {
        if ((k > 0) && al_truthy(&(xa_be_a64_cd_uncond_p(al_vec_ref(v, al_wrap((k - 1))))))) {
            vec![head(tail(al_vec_ref(v, k))), u_m, d_m]
        } else {
            None
        }
    } else if al_truthy(&(xa_be_a64_cd_op_ok_p(al_vec_ref(v, k)))) {
        let ud = xa_be_a64_peep_live_ud(al_vec_ref(v, k), 0, 0, None);
        if (ud == 536870911) {
            None
        } else {
            xa_be_a64_cd_scan_back(v, al_wrap((k - 1)), al_wrap((rem - 1)), (u_m | (ud & 536870911)), (d_m | (ud >> 29)))
        }
    } else {
        None
    }
}

/// Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
/// from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
pub fn xa_be_a64_cold_diam_info(v: Val, j: Val, n: Val, in_s: Val, src_hi: Val, jcnt: Val, jsrc: Val) -> Val {
    let jins = al_vec_ref(v, j);
    let jud = xa_be_a64_peep_live_ud(jins, 0, 0, None);
    let sb = if (jud == 536870911) {
        None
    } else {
        xa_be_a64_cd_scan_back(v, al_wrap((j - 1)), 8, (jud & 536870911), (jud >> 29))
    };
    if sb.is_none() {
        None
    } else {
        let clbl = nth(0, sb);
        let srcs = (if jsrc.contains_key(clbl) { jsrc.get(clbl) } else { None });
        if (!(jcnt.contains_key(clbl) &&
            (jcnt.get(clbl) == 1) &&
            pairp(srcs) &&
            tail(srcs).is_none() &&
            (head(srcs) >= in_s) &&
            (head(srcs) <= src_hi))) {
            None
        } else {
            let jop = head(jins);
            if al_eq(jop, sym("b")) {
                vec![nth(1, sb), nth(2, sb), None]
            } else if ((al_wrap((j + 1)) < n) && al_eq(head(al_vec_ref(v, al_wrap((j + 1)))), sym("b"))) {
                vec![nth(1, sb), nth(2, sb), head(tail(al_vec_ref(v, al_wrap((j + 1)))))]
            } else if ((al_wrap((j + 2)) < n) &&
                al_eq(head(al_vec_ref(v, al_wrap((j + 1)))), sym("bl")) &&
                al_truthy(&(xa_be_a64_ab_trap_p(head(tail(al_vec_ref(v, al_wrap((j + 1)))))))) &&
                al_eq(head(al_vec_ref(v, al_wrap((j + 2)))), sym("brk"))) {
                vec![nth(1, sb), nth(2, sb), None]
            } else {
                None
            }
        }
    }
}

/// Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
/// Returns `(list extra-use extra-def extra-ex-m)` or nil.
pub fn xa_be_a64_cd_check_jumps(v: Val, js: Val, n: Val, in_s: Val, in_e: Val, src_hi: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, eu: Val, ed: Val, ex: Val) -> Val {
    if js.is_none() {
        vec![eu, ed, ex]
    } else {
        let j = head(js);
        if ((j >= in_s) && (j <= in_e)) {
            xa_be_a64_cd_check_jumps(v, tail(js), n, in_s, in_e, src_hi, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex)
        } else {
            let ci = xa_be_a64_cold_diam_info(v, j, n, in_s, src_hi, jcnt, jsrc);
            if ci.is_none() {
                None
            } else {
                let et = nth(2, ci);
                xa_be_a64_cd_check_jumps(v, tail(js), n, in_s, in_e, src_hi, jcnt, jsrc, lbl_m, lin_m, (eu | nth(0, ci)), (ed | nth(1, ci)), (if et.is_none() { ex } else { (ex | xa_be_a64_lh_live_at(et, lbl_m, lin_m)) }))
            }
        }
    }
}

/// Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds.
pub fn xa_be_a64_lh_check_entries(v: Val, llist: Val, n: Val, h: Val, be: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, eu: Val, ed: Val, ex: Val) -> Val {
    if llist.is_none() {
        vec![eu, ed, ex]
    } else {
        let l = head(llist);
        let js = (if jsrc.contains_key(l) { jsrc.get(l) } else { None });
        let r = xa_be_a64_cd_check_jumps(v, js, n, h, be, be, jcnt, jsrc, lbl_m, lin_m, eu, ed, ex);
        if r.is_none() {
            None
        } else {
            xa_be_a64_lh_check_entries(v, tail(llist), n, h, be, jcnt, jsrc, lbl_m, lin_m, nth(0, r), nth(1, r), nth(2, r))
        }
    }
}

/// True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond).
// local
fn xa_be_a64_sb_barrier_p(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("svc") || __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("brk") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") {
        true
    } else {
        None
    }
}

/// Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
/// including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
// local
fn xa_be_a64_sb_busy(v: Val, i: Val, end: Val, n: Val, seg_s: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, mask: Val) -> Val {
    if (i > end) {
        mask
    } else {
        let ins = al_vec_ref(v, i);
        if al_eq(head(ins), sym("lbl")) {
            let l = head(tail(ins));
            let js = (if jsrc.contains_key(l) { jsrc.get(l) } else { None });
            let ci = xa_be_a64_cd_check_jumps(v, js, n, seg_s, end, al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0);
            if ci.is_none() {
                536870911
            } else {
                xa_be_a64_sb_busy(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, (mask | (nth(0, ci) | (nth(1, ci) | nth(2, ci)))))
            }
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            if (ud == 536870911) {
                536870911
            } else {
                let u = (ud & 536870911);
                let d0 = (ud >> 29);
                let d = if (al_eq(head(ins), sym("movk")) && (nth(1, ins) < 29)) {
                    (d0 | al_wrap((1 << (nth(1, ins) & 63))))
                } else {
                    d0
                };
                let tgt = xa_be_a64_lh_jmp_tgt(ins);
                let tm = (if tgt.is_none() { 0 } else { xa_be_a64_lh_live_at(tgt, lbl_m, lin_m) });
                xa_be_a64_sb_busy(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, (mask | (u | (d | tm))))
            }
        }
    }
}

/// True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`.
// local
fn xa_be_a64_sb_base_inv_p(v: Val, i: Val, end: Val, n: Val, seg_s: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, base: Val) -> Val {
    if (i > end) {
        true
    } else {
        let ins = al_vec_ref(v, i);
        if al_eq(head(ins), sym("lbl")) {
            let l = head(tail(ins));
            let js = (if jsrc.contains_key(l) { jsrc.get(l) } else { None });
            let ci = xa_be_a64_cd_check_jumps(v, js, n, seg_s, end, al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0);
            if (ci.is_none() || (!((nth(1, ci) & al_wrap((1 << (base & 63)))) == 0))) {
                None
            } else {
                xa_be_a64_sb_base_inv_p(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, base)
            }
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            if (ud == 536870911) {
                None
            } else {
                let d0 = (ud >> 29);
                let d = if (al_eq(head(ins), sym("movk")) && (nth(1, ins) < 29)) {
                    (d0 | al_wrap((1 << (nth(1, ins) & 63))))
                } else {
                    d0
                };
                if (!((d & al_wrap((1 << (base & 63)))) == 0)) {
                    None
                } else {
                    xa_be_a64_sb_base_inv_p(v, al_wrap((i + 1)), end, n, seg_s, jcnt, jsrc, lbl_m, lin_m, base)
                }
            }
        }
    }
}

/// Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions.
// local
fn xa_be_a64_sb_flush(ks: Val, def_m: Val, active: Val, done: Val) -> Val {
    if ks.is_none() {
        cons(active, done)
    } else {
        let k = head(ks);
        let ent = active.get(k);
        let base = head(ent);
        let ps = tail(ent);
        let hit = ((def_m < 0) || (!((def_m & al_wrap((1 << (base & 63)))) == 0)));
        if (!al_truthy(&(hit))) {
            xa_be_a64_sb_flush(tail(ks), def_m, active, done)
        } else {
            let done1 = (if (pairp(ps) && pairp(tail(ps))) { cons(cons(base, reverse(ps)), done) } else { done });
            xa_be_a64_sb_flush(tail(ks), def_m, map_del(active, k), done1)
        }
    }
}

/// Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes.
// local
fn xa_be_a64_sb_collect(v: Val, i: Val, end: Val, n: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, active: Val, done: Val) -> Val {
    if (i > end) {
        tail(xa_be_a64_sb_flush(map_keys(active), -1, active, done))
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
        let d0 = (if (ud == 536870911) { 536870911 } else { (ud >> 29) });
        let d = if ((!(ud == 536870911)) && al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
            (d0 | al_wrap((1 << (nth(1, ins) & 63))))
        } else {
            d0
        };
        let hit = if (al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) {
            if (nth(1, ins) == 16) {
                if (nth(2, ins) < 29) {
                    if (!(nth(2, ins) == 16)) {
                        if (!(nth(2, ins) == 17)) {
                            if (i < end) {
                                {
                                    let nx = al_vec_ref(v, al_wrap((i + 1)));
                                    if al_truthy(&(xa_be_a64_lh_regoff_op_p(head(nx)))) {
                                        if (nth(2, nx) == 16) {
                                            if (!(nth(3, nx) == 16)) {
                                                if ((!al_truthy(&(xa_be_a64_lh_regoff_st_p(head(nx))))) || (!(nth(1, nx) == 16))) {
                                                    al_or(
                                                        if al_truthy(&({
                                                                let __xar_case_k = head(nx);
                                                                if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
                                                                    true
                                                                } else {
                                                                    None
                                                                }
                                                            })) {
                                                            (nth(1, nx) == 16)
                                                        } else {
                                                            None
                                                        },
                                                        || {
                                                            let p2 = al_wrap((i + 2));
                                                            let e2 = (if (al_wrap((p2 + 130)) < n) { al_wrap((p2 + 130)) } else { n });
                                                            xa_be_a64_pp_dead_after_p(
                                                                16,
                                                                xa_be_a64_lh_vec_tail(v, p2, e2, None),
                                                                lbl_m,
                                                                lin_m,
                                                                call_use_m,
                                                                single_ret_p,
                                                                single_ret_p,
                                                                raw_mv_p,
                                                                128
                                                            )
                                                        }
                                                    )
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(hit)) {
            let base = nth(2, ins);
            let disp = nth(3, ins);
            let k = concat((if al_eq(op, sym("add-i")) { "+" } else { "-" }), concat(base.to_string(), concat(":", disp.to_string())));
            let prev = active.get(k);
            let ps1 = cons(i, (if prev.is_none() { None } else { tail(prev) }));
            let nx = al_vec_ref(v, al_wrap((i + 1)));
            let nx_ud = xa_be_a64_peep_live_ud(nx, 0, 0, None);
            let nx_d = (if (nx_ud == 536870911) { 536870911 } else { (nx_ud >> 29) });
            let a1 = map_put(active, k, cons(base, ps1));
            let fl = xa_be_a64_sb_flush(map_keys(a1), nx_d, a1, done);
            xa_be_a64_sb_collect(v, al_wrap((i + 2)), end, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, head(fl), tail(fl))
        } else {
            let fl = if (d == 0) {
                cons(active, done)
            } else {
                xa_be_a64_sb_flush(map_keys(active), d, active, done)
            };
            xa_be_a64_sb_collect(v, al_wrap((i + 1)), end, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, head(fl), tail(fl))
        }
    }
}

/// Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`.
// local
fn xa_be_a64_sb_find_free(r: Val, busy_m: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if ((r >= 16) || tail_2.is_none()) {
        -1
    } else if (((busy_m & al_wrap((1 << (r & 63)))) == 0) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            r,
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        r
    } else {
        xa_be_a64_sb_find_free(al_wrap((r + 1)), busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
    }
}

/// Last element of a non-empty list `xs`.
// local
fn xa_be_a64_sb_last(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_be_a64_sb_last(tail(xs))
    }
}

/// Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`.
// local
fn xa_be_a64_sb_mark_drops(ps: Val, xt: Val, drop_m: Val) -> Val {
    if ps.is_none() {
        drop_m
    } else {
        xa_be_a64_sb_mark_drops(tail(ps), xt, map_put(drop_m, head(ps), xt))
    }
}

/// Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`.
// local
fn xa_be_a64_sb_assign(runs: Val, v: Val, n: Val, seg_s: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, seg_used: Val, first_m: Val, drop_m: Val) -> Val {
    if runs.is_none() {
        vec![first_m, drop_m, seg_used]
    } else {
        let run = head(runs);
        let base = head(run);
        let ps = tail(run);
        let p0 = head(ps);
        let pl = xa_be_a64_sb_last(ps);
        if (!(al_truthy(&(xa_be_a64_sb_base_inv_p(v, p0, pl, n, p0, jcnt, jsrc, lbl_m, lin_m, base))))) {
            xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, seg_used, first_m, drop_m)
        } else {
            let busy = (seg_used | xa_be_a64_sb_busy(v, p0, al_wrap((pl + 1)), n, p0, jcnt, jsrc, lbl_m, lin_m, 0));
            let p2 = al_wrap((pl + 2));
            let e2 = (if (al_wrap((p2 + 36)) < n) { al_wrap((p2 + 36)) } else { n });
            let tail_2 = (if (p2 < n) { xa_be_a64_lh_vec_tail(v, p2, e2, None) } else { None });
            let xt = xa_be_a64_sb_find_free(0, busy, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
            if (xt < 0) {
                xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, seg_used, first_m, drop_m)
            } else {
                xa_be_a64_sb_assign(tail(runs), v, n, seg_s, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, (seg_used | al_wrap((1 << (xt & 63)))), map_put(first_m, p0, xt), xa_be_a64_sb_mark_drops(tail(ps), xt, drop_m))
            }
        }
    }
}

/// Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels.
// local
fn xa_be_a64_sb_seg_end(v: Val, i: Val, seg_s: Val, n: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val) -> Val {
    if (i >= n) {
        al_wrap((i - 1))
    } else if al_truthy(&(xa_be_a64_sb_barrier_p(al_vec_ref(v, i)))) {
        al_wrap((i - 1))
    } else if ((i > seg_s) && al_eq(head(al_vec_ref(v, i)), sym("lbl"))) {
        let l = head(tail(al_vec_ref(v, i)));
        let js = (if jsrc.contains_key(l) { jsrc.get(l) } else { None });
        if (js.is_none() ||
            (!((xa_be_a64_cd_check_jumps(v, js, n, seg_s, al_wrap((i - 1)), al_wrap((i - 1)), jcnt, jsrc, lbl_m, lin_m, 0, 0, 0)).is_none()))) {
            xa_be_a64_sb_seg_end(v, al_wrap((i + 1)), seg_s, n, jcnt, jsrc, lbl_m, lin_m)
        } else {
            al_wrap((i - 1))
        }
    } else {
        xa_be_a64_sb_seg_end(v, al_wrap((i + 1)), seg_s, n, jcnt, jsrc, lbl_m, lin_m)
    }
}

/// Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`.
// local
fn xa_be_a64_sb_walk(v: Val, i: Val, n: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, first_m: Val, drop_m: Val) -> Val {
    if (i >= n) {
        cons(first_m, drop_m)
    } else if al_truthy(&(xa_be_a64_sb_barrier_p(al_vec_ref(v, i)))) {
        xa_be_a64_sb_walk(v, al_wrap((i + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
    } else {
        let e = xa_be_a64_sb_seg_end(v, i, i, n, jcnt, jsrc, lbl_m, lin_m);
        if (al_wrap((e - i)) < 3) {
            xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
        } else {
            let runs = xa_be_a64_sb_collect(v, i, e, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, HashMap::new(), None);
            if runs.is_none() {
                xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, first_m, drop_m)
            } else {
                let as_ = xa_be_a64_sb_assign(runs, v, n, i, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, 0, first_m, drop_m);
                xa_be_a64_sb_walk(v, al_wrap((e + 1)), n, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, nth(0, as_), nth(1, as_))
            }
        }
    }
}

/// Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`.
// local
fn xa_be_a64_sb_emit(v: Val, i: Val, n: Val, first_m: Val, drop_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(v, i);
        if (first_m.contains_key(i) && (al_wrap((i + 1)) < n)) {
            let xt = first_m.get(i);
            let nx = al_vec_ref(v, al_wrap((i + 1)));
            xa_be_a64_sb_emit(v, al_wrap((i + 2)), n, first_m, drop_m, cons(
                vec![head(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)],
                cons(vec![head(ins), xt, nth(2, ins), nth(3, ins)], acc)
            ))
        } else if (drop_m.contains_key(i) && (al_wrap((i + 1)) < n)) {
            let xt = drop_m.get(i);
            let nx = al_vec_ref(v, al_wrap((i + 1)));
            xa_be_a64_sb_emit(v, al_wrap((i + 2)), n, first_m, drop_m, cons(vec![head(nx), nth(1, nx), xt, nth(3, nx), nth(4, nx)], acc))
        } else {
            xa_be_a64_sb_emit(v, al_wrap((i + 1)), n, first_m, drop_m, cons(ins, acc))
        }
    }
}

/// Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe).
pub fn xa_be_a64_pp_hoist_seg_base(ir: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let v = xa_air_list_to_vec(ir);
    let n = v.len();
    if (n < 6) {
        ir
    } else {
        let ix = xa_be_a64_lh_index_pub(v, 0, n, HashMap::new(), HashMap::new());
        let jsrc = xa_be_a64_cd_jsrc(v, 0, n, HashMap::new());
        let rw = xa_be_a64_sb_walk(v, 0, n, tail(ix), jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, HashMap::new(), HashMap::new());
        if (head(rw).len() == 0) {
            ir
        } else {
            xa_be_a64_sb_emit(v, 0, n, head(rw), tail(rw), None)
        }
    }
}

/// Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`.
// local
fn xa_be_a64_w2_pp(ir: Val) -> Val {
    xa_be_a64_post_peep_ex(ir, None, true, None, -128, None)
}

/// Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold.
// local
fn xa_be_a64_wave2_selftest_a() -> Val {
    let sc_ok = xa_be_a64_w2_pp(vec![
        vec![sym("ubfm"), 3, 1, 60, 59],
        vec![sym("cmp-r"), 3, 2],
        vec![sym("bcond"), "lt", 10],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("movz"), 0, 2, 0],
        vec![sym("ret")]
    ]);
    let sc_mi = xa_be_a64_w2_pp(vec![
        vec![sym("ubfm"), 3, 1, 60, 59],
        vec![sym("cmp-r"), 3, 2],
        vec![sym("bcond"), "mi", 10],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("movz"), 0, 2, 0],
        vec![sym("ret")]
    ]);
    let sc_lv = xa_be_a64_w2_pp(vec![
        vec![sym("ubfm"), 3, 1, 60, 59],
        vec![sym("cmp-r"), 3, 2],
        vec![sym("bcond"), "lt", 10],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("mov-rr"), 0, 3],
        vec![sym("ret")]
    ]);
    let sc_cs = xa_be_a64_w2_pp(vec![
        vec![sym("ubfm"), 3, 1, 60, 59],
        vec![sym("cmp-r"), 3, 2],
        vec![sym("csel"), 0, 3, 2, "lt"],
        vec![sym("ret")]
    ]);
    let mg_ok = xa_be_a64_w2_pp(vec![
        vec![sym("mul"), 3, 1, 2],
        vec![sym("ldr-x"), 6, 7, 8],
        vec![sym("sub-r"), 0, 6, 3],
        vec![sym("ret")]
    ]);
    let mg_hz = xa_be_a64_w2_pp(vec![
        vec![sym("mul"), 3, 1, 2],
        vec![sym("ldr-x"), 1, 7, 8],
        vec![sym("sub-r"), 0, 6, 3],
        vec![sym("ret")]
    ]);
    let mv_ok = xa_be_a64_w2_pp(vec![
        vec![sym("mov-rr"), 3, 4],
        vec![sym("movz"), 9, 5, 0],
        vec![sym("str-rx"), 9, 3, 5, 0],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]);
    let ca_ok = xa_be_a64_w2_pp(vec![
        vec![sym("adds-r"), 0, 0, 9],
        vec![sym("cset"), 9, "cs"],
        vec![sym("add-r"), 8, 8, 10],
        vec![sym("add-r"), 8, 8, 9],
        vec![sym("add-r"), 0, 0, 8],
        vec![sym("ret")]
    ]);
    let tb_ok = xa_be_a64_w2_pp(vec![
        vec![sym("and-bm"), 3, 1, 63, 0],
        vec![sym("cbz"), 3, 10],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("movz"), 0, 2, 0],
        vec![sym("ret")]
    ]);
    let tb_lv = xa_be_a64_w2_pp(vec![
        vec![sym("and-bm"), 3, 1, 63, 0],
        vec![sym("cbz"), 3, 10],
        vec![sym("movz"), 0, 1, 0],
        vec![sym("ret")],
        vec![sym("lbl"), 10],
        vec![sym("mov-rr"), 0, 3],
        vec![sym("ret")]
    ]);
    let zs_ok = xa_be_a64_w2_pp(vec![
        vec![sym("movz"), 3, 0, 0],
        vec![sym("str-w"), 3, 1, 4],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]);
    let zs_hz = xa_be_a64_w2_pp(vec![
        vec![sym("movz"), 3, 0, 0],
        vec![sym("str-x"), 3, 3, 8],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]);
    let gl_ok = xa_be_a64_pp_re_pair(
        vec![
            vec![sym("ldr-x"), 1, 3, 0],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("ldr-x"), 2, 3, 8],
            vec![sym("ret")]
        ],
        None,
        -128
    );
    let gl_mk = xa_be_a64_pp_re_pair(
        vec![
            vec![sym("ldr-x"), 1, 3, 0],
            vec![sym("movk"), 3, 1, 16],
            vec![sym("ldr-x"), 2, 3, 8],
            vec![sym("ret")]
        ],
        None,
        -128
    );
    let gl_eq = xa_be_a64_pp_re_pair(
        vec![
            vec![sym("ldr-x"), 1, 3, 0],
            vec![sym("movz"), 5, 7, 0],
            vec![sym("ldr-x"), 1, 3, 8],
            vec![sym("ret")]
        ],
        None,
        -128
    );
    let gl_lr = xa_be_a64_pp_re_pair(
        vec![
            vec![sym("ldr-x"), 1, 30, 0],
            vec![sym("add-i"), 30, 30, 8],
            vec![sym("ldr-x"), 2, 30, 8],
            vec![sym("ret")]
        ],
        None,
        -128
    );
    let gs_sp = xa_be_a64_pp_re_pair(
        vec![
            vec![sym("str-x"), 1, 31, 0],
            vec![sym("ldur-x"), 2, 29, -32],
            vec![sym("str-x"), 2, 31, 8],
            vec![sym("ret")]
        ],
        None,
        -128
    );
    let rm_ok = xa_be_a64_pp_clean_rev_mov(vec![
        vec![sym("mov-rr"), 1, 2],
        vec![sym("mov-rr"), 2, 1],
        vec![sym("mov-rr"), 3, 3],
        vec![sym("ret")]
    ]);
    let df_ok = xa_be_a64_pp_fold_dead_fp_st(vec![
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("stp-off"), 16, 19, 29, -6],
        vec![sym("stur-x"), 0, 29, -48],
        vec![sym("ret")]
    ], -128);
    let df_ac = xa_be_a64_pp_fold_dead_fp_st(vec![
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("bl"), "rt_b_vec_ref"],
        vec![sym("stp-off"), 16, 2, 29, -4],
        vec![sym("stur-x"), 3, 29, -32],
        vec![sym("ret")]
    ], -128);
    let df_ua = xa_be_a64_pp_fold_dead_fp_st(vec![
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("stp-off"), 16, 19, 29, -6],
        vec![sym("stur-x"), 5, 29, -44],
        vec![sym("stur-x"), 0, 29, -48],
        vec![sym("ret")]
    ], -128);
    let fp_sp = xa_be_a64_pp_fwd_fp_reloads(
        vec![
            vec![sym("lbl"), "f"],
            vec![sym("stur-x"), 1, 29, -32],
            vec![sym("str-x"), 2, 31, 0],
            vec![sym("ldur-x"), 3, 29, -32],
            vec![sym("ret")]
        ],
        -128
    );
    let fp_sp2 = xa_be_a64_pp_fwd_fp_reloads(
        vec![
            vec![sym("lbl"), "f"],
            vec![sym("stur-x"), 1, 29, -32],
            vec![sym("stp-off"), 2, 4, 31, 0],
            vec![sym("ldur-x"), 3, 29, -32],
            vec![sym("ret")]
        ],
        -128
    );
    let fp_ua = xa_be_a64_pp_fwd_fp_reloads(
        vec![
            vec![sym("lbl"), "f"],
            vec![sym("stur-x"), 1, 29, -32],
            vec![sym("stur-x"), 2, 29, -28],
            vec![sym("ldur-x"), 3, 29, -32],
            vec![sym("ret")]
        ],
        -128
    );
    if al_truthy(&(xa_be_a64_ir_has_op_p(sc_ok, sym("cmp-r-lsl")))) {
        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(sc_mi, sym("cmp-r-lsl")))))) {
            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(sc_lv, sym("cmp-r-lsl")))))) {
                if (!(al_truthy(&(xa_be_a64_ir_has_op_p(sc_cs, sym("cmp-r-lsl")))))) {
                    if al_truthy(&(xa_be_a64_ir_has_op_p(mg_ok, sym("msub")))) {
                        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(mg_hz, sym("msub")))))) {
                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(mv_ok, vec![sym("str-rx"), 9, 4, 5, 0]))) {
                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(ca_ok, vec![sym("csinc"), 8, 8, 8, "cc"]))) {
                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(tb_ok, vec![sym("tbz"), 1, 1, 10]))) {
                                        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(tb_lv, sym("tbz")))))) {
                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(zs_ok, vec![sym("str-w"), 31, 1, 4]))) {
                                                if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(zs_hz, vec![sym("str-x"), 31, 3, 8]))))) {
                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(gl_ok, vec![sym("ldp-off"), 1, 2, 3, 0]))) {
                                                        if (!(al_truthy(&(xa_be_a64_ir_has_op_p(gl_mk, sym("ldp-off")))))) {
                                                            if (!(al_truthy(&(xa_be_a64_ir_has_op_p(gl_eq, sym("ldp-off")))))) {
                                                                if (!(al_truthy(&(xa_be_a64_ir_has_op_p(gl_lr, sym("ldp-off")))))) {
                                                                    if (!(al_truthy(&(xa_be_a64_ir_has_op_p(gs_sp, sym("stp-off")))))) {
                                                                        if (rm_ok == vec![vec![sym("mov-rr"), 1, 2], vec![sym("ret")]]) {
                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(df_ok, vec![sym("stp-off"), 0, 19, 29, -6]))) {
                                                                                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(df_ac, vec![sym("stp-off"), 16, 2, 29, -4]))) {
                                                                                    if al_truthy(&(xa_be_a64_ir_has_exact_op_p(df_ua, vec![sym("stp-off"), 16, 19, 29, -6]))) {
                                                                                        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(fp_sp, vec![sym("ldur-x"), 3, 29, -32]))) {
                                                                                            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(fp_sp2, vec![sym("ldur-x"), 3, 29, -32]))) {
                                                                                                xa_be_a64_ir_has_exact_op_p(fp_ua, vec![sym("ldur-x"), 3, 29, -32])
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative).
// local
fn xa_be_a64_wave2_selftest_b() -> Val {
    let sb_ok = xa_be_a64_w2_pp(vec![
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 2, 16, 3, 0],
        vec![sym("cbz"), 2, 20],
        vec![sym("lbl"), 10],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 4, 16, 5, 0],
        vec![sym("add-r"), 0, 2, 4],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("add-r"), 2, 2, 6],
        vec![sym("cbnz"), 2, 10],
        vec![sym("b"), 30],
        vec![sym("lbl"), 30],
        vec![sym("movz"), 0, 0, 0],
        vec![sym("ret")]
    ]);
    let sb_sk = xa_be_a64_w2_pp(vec![
        vec![sym("cbz"), 1, 10],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 2, 16, 3, 0],
        vec![sym("lbl"), 10],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 4, 16, 5, 0],
        vec![sym("add-r"), 0, 2, 4],
        vec![sym("ret")]
    ]);
    let sb_wb = xa_be_a64_w2_pp(vec![
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 2, 16, 3, 0],
        vec![sym("cbz"), 2, 20],
        vec![sym("lbl"), 10],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 4, 16, 5, 0],
        vec![sym("add-r"), 0, 2, 4],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("add-i"), 0, 0, 8],
        vec![sym("b"), 10]
    ]);
    let sb_fp = xa_be_a64_w2_pp(vec![
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rd"), 16, 16, 3, 0],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rd"), 17, 16, 5, 0],
        vec![sym("mov-rr"), 0, 16],
        vec![sym("ret")]
    ]);
    let lh_cd = xa_be_a64_w2_pp(vec![
        vec![sym("movz"), 9, 0, 0],
        vec![sym("lbl"), 1],
        vec![sym("cmp-r"), 9, 3],
        vec![sym("bcond"), "cs", 20],
        vec![sym("lbl"), 11],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 2, 16, 9, 0],
        vec![sym("add-r"), 4, 4, 2],
        vec![sym("add-i"), 9, 9, 1],
        vec![sym("cmp-i"), 9, 100],
        vec![sym("bcond"), "lt", 1],
        vec![sym("mov-rr"), 0, 4],
        vec![sym("ret")],
        vec![sym("lbl"), 20],
        vec![sym("add-r"), 9, 9, 3],
        vec![sym("cmp-r"), 9, 3],
        vec![sym("bcond"), "lo", 11],
        vec![sym("bl"), "rt_prim_oob"],
        vec![sym("brk"), 0]
    ]);
    if (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(sb_ok, vec![sym("add-i"), 16, 0, 11]))))) {
        if al_truthy(&(xa_be_a64_ir_has_exact_op_p(sb_sk, vec![sym("add-i"), 16, 0, 11]))) {
            if al_truthy(&(xa_be_a64_ir_has_exact_op_p(sb_wb, vec![sym("add-i"), 16, 0, 11]))) {
                if al_truthy(&(xa_be_a64_ir_has_exact_op_p(sb_fp, vec![sym("add-i"), 16, 0, 11]))) {
                    (!(al_truthy(&(xa_be_a64_ir_has_exact_op_p(lh_cd, vec![sym("add-i"), 16, 0, 11])))))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Run both parts of the Wave-2 Track B AArch64 unit selftest.
pub fn xa_be_a64_wave2_selftest() -> Val {
    (if al_truthy(&(xa_be_a64_wave2_selftest_a())) { xa_be_a64_wave2_selftest_b() } else { None })
}

/// Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim).
// local
fn xa_r5a_vp8_refill(minb: Val, leof: Val, lbl: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("cmp-i"), 26, minb], __th_1);
    let __th_3 = cons(vec![sym("bcond"), "ge", lbl], __th_2);
    let __th_4 = cons(vec![sym("cmp-r"), 23, 22], __th_3);
    let __th_5 = cons(vec![sym("bcond"), "hi", leof], __th_4);
    let __th_6 = cons(vec![sym("ldr-w"), 0, 23, 0], __th_5);
    let __th_7 = cons(vec![sym("raw-u32"), 1522534400], __th_6);
    let __th_8 = cons(vec![sym("movz"), 1, 24, 0], __th_7);
    let __th_9 = cons(vec![sym("sub-r"), 1, 1, 26], __th_8);
    let __th_10 = cons(vec![sym("lslv"), 0, 0, 1], __th_9);
    let __th_11 = cons(vec![sym("orr-r"), 24, 24, 0], __th_10);
    let __th_12 = cons(vec![sym("add-i"), 26, 26, 32], __th_11);
    let __th_13 = cons(vec![sym("add-i"), 23, 23, 4], __th_12);
    cons(vec![sym("lbl"), lbl], __th_13)
}

/// Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
/// Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
// local
fn xa_r5a_vp8_bit_j0(lzero: Val, lone: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("mul"), 0, 0, 25], __th_1);
    let __th_3 = cons(vec![sym("ubfm"), 0, 0, 8, 63], __th_2);
    let __th_4 = cons(vec![sym("ubfm"), 1, 24, 56, 63], __th_3);
    let __th_5 = cons(vec![sym("cmp-r"), 1, 0], __th_4);
    let __th_6 = cons(vec![sym("bcond"), "hi", lone], __th_5);
    let __th_7 = cons(vec![sym("add-i"), 25, 0, 1], __th_6);
    let __th_8 = cons(vec![sym("raw-u32"), 1522537249], __th_7);
    let __th_9 = cons(vec![sym("sub-i"), 1, 1, 24], __th_8);
    let __th_10 = cons(vec![sym("lslv"), 25, 25, 1], __th_9);
    let __th_11 = cons(vec![sym("sub-i"), 25, 25, 1], __th_10);
    let __th_12 = cons(vec![sym("lslv"), 24, 24, 1], __th_11);
    let __th_13 = cons(vec![sym("sub-r"), 26, 26, 1], __th_12);
    let __th_14 = cons(vec![sym("b"), lzero], __th_13);
    let __th_15 = cons(vec![sym("lbl"), lone], __th_14);
    let __th_16 = cons(vec![sym("sub-r"), 25, 25, 0], __th_15);
    let __th_17 = cons(vec![sym("add-i"), 0, 0, 1], __th_16);
    let __th_18 = cons(vec![sym("ubfm"), 0, 0, 8, 7], __th_17);
    let __th_19 = cons(vec![sym("sub-r"), 24, 24, 0], __th_18);
    let __th_20 = cons(vec![sym("raw-u32"), 1522537249], __th_19);
    let __th_21 = cons(vec![sym("sub-i"), 1, 1, 24], __th_20);
    let __th_22 = cons(vec![sym("lslv"), 25, 25, 1], __th_21);
    let __th_23 = cons(vec![sym("sub-i"), 25, 25, 1], __th_22);
    let __th_24 = cons(vec![sym("lslv"), 24, 24, 1], __th_23);
    cons(vec![sym("sub-r"), 26, 26, 1], __th_24)
}

/// Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
/// Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
pub fn xa_r5a_vp8_p0_row_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vp8_p0"], __th_1);
    let __th_3 = cons(vec![sym("sub-i"), 31, 31, 144], __th_2);
    let __th_4 = cons(vec![sym("str-x"), 19, 31, 64], __th_3);
    let __th_5 = cons(vec![sym("str-x"), 20, 31, 72], __th_4);
    let __th_6 = cons(vec![sym("str-x"), 21, 31, 80], __th_5);
    let __th_7 = cons(vec![sym("str-x"), 22, 31, 88], __th_6);
    let __th_8 = cons(vec![sym("str-x"), 23, 31, 96], __th_7);
    let __th_9 = cons(vec![sym("str-x"), 24, 31, 104], __th_8);
    let __th_10 = cons(vec![sym("str-x"), 25, 31, 112], __th_9);
    let __th_11 = cons(vec![sym("str-x"), 26, 31, 120], __th_10);
    let __th_12 = cons(vec![sym("str-x"), 27, 31, 128], __th_11);
    let __th_13 = cons(vec![sym("mov-rr"), 19, 1], __th_12);
    let __th_14 = cons(vec![sym("add-r"), 20, 1, 3], __th_13);
    let __th_15 = cons(vec![sym("str-x"), 2, 31, 0], __th_14);
    let __th_16 = cons(vec![sym("ubfm"), 0, 0, 20, 63], __th_15);
    let __th_17 = cons(vec![sym("add-r"), 22, 2, 0], __th_16);
    let __th_18 = cons(vec![sym("sub-i"), 22, 22, 4], __th_17);
    let __th_19 = cons(vec![sym("ldr-x"), 23, 20, 0], __th_18);
    let __th_20 = cons(vec![sym("add-r"), 23, 23, 2], __th_19);
    let __th_21 = cons(vec![sym("ldr-x"), 24, 20, 8], __th_20);
    let __th_22 = cons(vec![sym("ldr-x"), 25, 20, 16], __th_21);
    let __th_23 = cons(vec![sym("sub-i"), 25, 25, 1], __th_22);
    let __th_24 = cons(vec![sym("ldr-x"), 26, 20, 24], __th_23);
    let __th_25 = cons(vec![sym("movn"), 1, 6, 0], __th_24);
    let __th_26 = cons(vec![sym("cmp-r"), 26, 1], __th_25);
    let __th_27 = cons(vec![sym("bcond"), "ge", ".Lr5ap_shi"], __th_26);
    let __th_28 = cons(vec![sym("movz"), 24, 0, 0], __th_27);
    let __th_29 = cons(vec![sym("b"), ".Lr5ap_shd"], __th_28);
    let __th_30 = cons(vec![sym("lbl"), ".Lr5ap_shi"], __th_29);
    let __th_31 = cons(vec![sym("movz"), 1, 56, 0], __th_30);
    let __th_32 = cons(vec![sym("sub-r"), 1, 1, 26], __th_31);
    let __th_33 = cons(vec![sym("lslv"), 24, 24, 1], __th_32);
    let __th_34 = cons(vec![sym("lbl"), ".Lr5ap_shd"], __th_33);
    let __th_35 = cons(vec![sym("str-x"), 23, 31, 24], __th_34);
    let __th_36 = cons(vec![sym("str-x"), 24, 31, 32], __th_35);
    let __th_37 = cons(vec![sym("str-x"), 25, 31, 40], __th_36);
    let __th_38 = cons(vec![sym("str-x"), 26, 31, 48], __th_37);
    let __th_39 = cons(vec![sym("ldr-x"), 27, 20, 32], __th_38);
    let __th_40 = cons(vec![sym("ldr-x"), 0, 20, 40], __th_39);
    let __th_41 = cons(vec![sym("str-x"), 0, 31, 8], __th_40);
    let __th_42 = cons(vec![sym("str-w"), 31, 31, 60], __th_41);
    let __th_43 = cons(vec![sym("str-x"), 31, 31, 16], __th_42);
    let __th_44 = cons(vec![sym("add-i"), 21, 19, 1456], __th_43);
    let __th_45 = cons(vec![sym("lbl"), ".Lr5ap_mlp"], __th_44);
    let __th_46 = cons(vec![sym("ldr-x"), 0, 31, 16], __th_45);
    let __th_47 = cons(vec![sym("ldr-x"), 1, 31, 8], __th_46);
    let __th_48 = cons(vec![sym("cmp-r"), 0, 1], __th_47);
    let __th_49 = cons(vec![sym("bcond"), "hs", ".Lr5ap_ok"], __th_48);
    let __th_50 = cons(vec![sym("add-i"), 6, 20, 984], __th_49);
    let __th_51 = cons(vec![sym("ldr-rw"), 7, 6, 0, 1], __th_50);
    let __th_52 = cons(vec![sym("str-w"), 7, 31, 56], __th_51);
    let __th_53 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfa", __th_52);
    let __th_54 = cons(vec![sym("movz"), 2, 0, 0], __th_53);
    let __th_55 = cons(vec![sym("ubfm"), 0, 27, 0, 0], __th_54);
    let __th_56 = cons(vec![sym("cbz"), 0, ".Lr5ap_segd"], __th_55);
    let __th_57 = cons(vec![sym("ubfm"), 0, 27, 16, 23], __th_56);
    let __th_58 = xa_r5a_vp8_bit_j0(".Lr5ap_sega", ".Lr5ap_psg", __th_57);
    let __th_59 = cons(vec![sym("ubfm"), 0, 27, 32, 39], __th_58);
    let __th_60 = cons(vec![sym("b"), ".Lr5ap_segb"], __th_59);
    let __th_61 = cons(vec![sym("lbl"), ".Lr5ap_sega"], __th_60);
    let __th_62 = cons(vec![sym("ubfm"), 0, 27, 24, 31], __th_61);
    let __th_63 = xa_r5a_vp8_bit_j0(".Lr5ap_sga", ".Lr5ap_psa", __th_62);
    let __th_64 = cons(vec![sym("movz"), 2, 1, 0], __th_63);
    let __th_65 = cons(vec![sym("b"), ".Lr5ap_segd"], __th_64);
    let __th_66 = cons(vec![sym("lbl"), ".Lr5ap_sga"], __th_65);
    let __th_67 = cons(vec![sym("movz"), 2, 0, 0], __th_66);
    let __th_68 = cons(vec![sym("b"), ".Lr5ap_segd"], __th_67);
    let __th_69 = cons(vec![sym("lbl"), ".Lr5ap_segb"], __th_68);
    let __th_70 = xa_r5a_vp8_bit_j0(".Lr5ap_sgb", ".Lr5ap_psb", __th_69);
    let __th_71 = cons(vec![sym("movz"), 2, 3, 0], __th_70);
    let __th_72 = cons(vec![sym("b"), ".Lr5ap_segd"], __th_71);
    let __th_73 = cons(vec![sym("lbl"), ".Lr5ap_sgb"], __th_72);
    let __th_74 = cons(vec![sym("movz"), 2, 2, 0], __th_73);
    let __th_75 = cons(vec![sym("lbl"), ".Lr5ap_segd"], __th_74);
    let __th_76 = cons(vec![sym("str-b"), 2, 21, 0], __th_75);
    let __th_77 = cons(vec![sym("movz"), 2, 0, 0], __th_76);
    let __th_78 = cons(vec![sym("ubfm"), 0, 27, 1, 1], __th_77);
    let __th_79 = cons(vec![sym("cbz"), 0, ".Lr5ap_skd"], __th_78);
    let __th_80 = cons(vec![sym("ubfm"), 0, 27, 8, 15], __th_79);
    let __th_81 = xa_r5a_vp8_bit_j0(".Lr5ap_skz", ".Lr5ap_psk", __th_80);
    let __th_82 = cons(vec![sym("movz"), 2, 1, 0], __th_81);
    let __th_83 = cons(vec![sym("b"), ".Lr5ap_skd"], __th_82);
    let __th_84 = cons(vec![sym("lbl"), ".Lr5ap_skz"], __th_83);
    let __th_85 = cons(vec![sym("movz"), 2, 0, 0], __th_84);
    let __th_86 = cons(vec![sym("lbl"), ".Lr5ap_skd"], __th_85);
    let __th_87 = cons(vec![sym("str-b"), 2, 21, 1], __th_86);
    let __th_88 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfy", __th_87);
    let __th_89 = cons(vec![sym("movz"), 0, 145, 0], __th_88);
    let __th_90 = xa_r5a_vp8_bit_j0(".Lr5ap_i4", ".Lr5ap_pym", __th_89);
    let __th_91 = cons(vec![sym("str-b"), 31, 21, 2], __th_90);
    let __th_92 = cons(vec![sym("movz"), 0, 156, 0], __th_91);
    let __th_93 = xa_r5a_vp8_bit_j0(".Lr5ap_yma", ".Lr5ap_pya", __th_92);
    let __th_94 = cons(vec![sym("movz"), 0, 128, 0], __th_93);
    let __th_95 = cons(vec![sym("b"), ".Lr5ap_ymb"], __th_94);
    let __th_96 = cons(vec![sym("lbl"), ".Lr5ap_yma"], __th_95);
    let __th_97 = cons(vec![sym("movz"), 0, 163, 0], __th_96);
    let __th_98 = xa_r5a_vp8_bit_j0(".Lr5ap_ymz", ".Lr5ap_pyb", __th_97);
    let __th_99 = cons(vec![sym("movz"), 2, 2, 0], __th_98);
    let __th_100 = cons(vec![sym("b"), ".Lr5ap_ymst"], __th_99);
    let __th_101 = cons(vec![sym("lbl"), ".Lr5ap_ymz"], __th_100);
    let __th_102 = cons(vec![sym("movz"), 2, 0, 0], __th_101);
    let __th_103 = cons(vec![sym("b"), ".Lr5ap_ymst"], __th_102);
    let __th_104 = cons(vec![sym("lbl"), ".Lr5ap_ymb"], __th_103);
    let __th_105 = xa_r5a_vp8_bit_j0(".Lr5ap_ymc", ".Lr5ap_pyc", __th_104);
    let __th_106 = cons(vec![sym("movz"), 2, 1, 0], __th_105);
    let __th_107 = cons(vec![sym("b"), ".Lr5ap_ymst"], __th_106);
    let __th_108 = cons(vec![sym("lbl"), ".Lr5ap_ymc"], __th_107);
    let __th_109 = cons(vec![sym("movz"), 2, 3, 0], __th_108);
    let __th_110 = cons(vec![sym("lbl"), ".Lr5ap_ymst"], __th_109);
    let __th_111 = cons(vec![sym("str-b"), 2, 21, 4], __th_110);
    let __th_112 = cons(vec![sym("orr-r-lsl"), 2, 2, 2, 8], __th_111);
    let __th_113 = cons(vec![sym("orr-r-lsl"), 2, 2, 2, 16], __th_112);
    let __th_114 = cons(vec![sym("str-w"), 2, 31, 60], __th_113);
    let __th_115 = cons(vec![sym("b"), ".Lr5ap_uv"], __th_114);
    let __th_116 = cons(vec![sym("lbl"), ".Lr5ap_i4"], __th_115);
    let __th_117 = cons(vec![sym("movz"), 0, 1, 0], __th_116);
    let __th_118 = cons(vec![sym("str-b"), 0, 21, 2], __th_117);
    let __th_119 = cons(vec![sym("movz"), 8, 0, 0], __th_118);
    let __th_120 = cons(vec![sym("lbl"), ".Lr5ap_blp"], __th_119);
    let __th_121 = cons(vec![sym("cmp-i"), 8, 16], __th_120);
    let __th_122 = cons(vec![sym("bcond"), "hs", ".Lr5ap_uv"], __th_121);
    let __th_123 = cons(vec![sym("ubfm"), 0, 8, 0, 1], __th_122);
    let __th_124 = cons(vec![sym("add-i"), 6, 31, 56], __th_123);
    let __th_125 = cons(vec![sym("ldr-rb"), 7, 6, 0, 0], __th_124);
    let __th_126 = cons(vec![sym("cbnz"), 0, ".Lr5ap_lmok"], __th_125);
    let __th_127 = cons(vec![sym("ubfm"), 1, 8, 2, 3], __th_126);
    let __th_128 = cons(vec![sym("add-i"), 6, 31, 60], __th_127);
    let __th_129 = cons(vec![sym("ldr-rb"), 9, 6, 1, 0], __th_128);
    let __th_130 = cons(vec![sym("lbl"), ".Lr5ap_lmok"], __th_129);
    let __th_131 = cons(vec![sym("add-r-lsl"), 0, 7, 7, 2], __th_130);
    let __th_132 = cons(vec![sym("add-r"), 0, 0, 0], __th_131);
    let __th_133 = cons(vec![sym("add-r"), 0, 0, 9], __th_132);
    let __th_134 = cons(vec![sym("add-r-lsl"), 7, 0, 0, 3], __th_133);
    let __th_135 = cons(vec![sym("add-r"), 7, 7, 20], __th_134);
    let __th_136 = cons(vec![sym("add-i"), 7, 7, 64], __th_135);
    let __th_137 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rf0", __th_136);
    let __th_138 = cons(vec![sym("ldr-b"), 0, 7, 0], __th_137);
    let __th_139 = xa_r5a_vp8_bit_j0(".Lr5ap_bmdc", ".Lr5ap_pb0", __th_138);
    let __th_140 = cons(vec![sym("movz"), 10, 1, 0], __th_139);
    let __th_141 = cons(vec![sym("lbl"), ".Lr5ap_tlp"], __th_140);
    let __th_142 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rfb", __th_141);
    let __th_143 = cons(vec![sym("ldr-rb"), 0, 7, 10, 0], __th_142);
    let __th_144 = xa_r5a_vp8_bit_j0(".Lr5ap_bmz", ".Lr5ap_bmo", __th_143);
    let __th_145 = cons(vec![sym("add-i"), 6, 20, 965], __th_144);
    let __th_146 = cons(vec![sym("add-r-lsl"), 6, 6, 10, 1], __th_145);
    let __th_147 = cons(vec![sym("ldr-b"), 10, 6, 0], __th_146);
    let __th_148 = cons(vec![sym("b"), ".Lr5ap_bmg"], __th_147);
    let __th_149 = cons(vec![sym("lbl"), ".Lr5ap_bmz"], __th_148);
    let __th_150 = cons(vec![sym("add-i"), 6, 20, 964], __th_149);
    let __th_151 = cons(vec![sym("add-r-lsl"), 6, 6, 10, 1], __th_150);
    let __th_152 = cons(vec![sym("ldr-b"), 10, 6, 0], __th_151);
    let __th_153 = cons(vec![sym("lbl"), ".Lr5ap_bmg"], __th_152);
    let __th_154 = cons(vec![sym("sbfm"), 10, 10, 0, 7], __th_153);
    let __th_155 = cons(vec![sym("cmp-i"), 10, 0], __th_154);
    let __th_156 = cons(vec![sym("bcond"), "gt", ".Lr5ap_tlp"], __th_155);
    let __th_157 = cons(vec![sym("sub-r"), 9, 31, 10], __th_156);
    let __th_158 = cons(vec![sym("b"), ".Lr5ap_bmst"], __th_157);
    let __th_159 = cons(vec![sym("lbl"), ".Lr5ap_bmdc"], __th_158);
    let __th_160 = cons(vec![sym("movz"), 9, 0, 0], __th_159);
    let __th_161 = cons(vec![sym("lbl"), ".Lr5ap_bmst"], __th_160);
    let __th_162 = cons(vec![sym("add-i"), 6, 21, 4], __th_161);
    let __th_163 = cons(vec![sym("str-rb"), 9, 6, 8, 0], __th_162);
    let __th_164 = cons(vec![sym("ubfm"), 0, 8, 0, 1], __th_163);
    let __th_165 = cons(vec![sym("add-i"), 6, 31, 56], __th_164);
    let __th_166 = cons(vec![sym("str-rb"), 9, 6, 0, 0], __th_165);
    let __th_167 = cons(vec![sym("cmp-i"), 0, 3], __th_166);
    let __th_168 = cons(vec![sym("bcond"), "ne", ".Lr5ap_bnx"], __th_167);
    let __th_169 = cons(vec![sym("ubfm"), 1, 8, 2, 3], __th_168);
    let __th_170 = cons(vec![sym("add-i"), 6, 31, 60], __th_169);
    let __th_171 = cons(vec![sym("str-rb"), 9, 6, 1, 0], __th_170);
    let __th_172 = cons(vec![sym("lbl"), ".Lr5ap_bnx"], __th_171);
    let __th_173 = cons(vec![sym("add-i"), 8, 8, 1], __th_172);
    let __th_174 = cons(vec![sym("b"), ".Lr5ap_blp"], __th_173);
    let __th_175 = cons(vec![sym("lbl"), ".Lr5ap_uv"], __th_174);
    let __th_176 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfc", __th_175);
    let __th_177 = cons(vec![sym("movz"), 0, 142, 0], __th_176);
    let __th_178 = xa_r5a_vp8_bit_j0(".Lr5ap_uvz", ".Lr5ap_pua", __th_177);
    let __th_179 = cons(vec![sym("movz"), 0, 114, 0], __th_178);
    let __th_180 = xa_r5a_vp8_bit_j0(".Lr5ap_uvv", ".Lr5ap_pub", __th_179);
    let __th_181 = cons(vec![sym("movz"), 0, 183, 0], __th_180);
    let __th_182 = xa_r5a_vp8_bit_j0(".Lr5ap_uvh", ".Lr5ap_puc", __th_181);
    let __th_183 = cons(vec![sym("movz"), 2, 1, 0], __th_182);
    let __th_184 = cons(vec![sym("b"), ".Lr5ap_uvst"], __th_183);
    let __th_185 = cons(vec![sym("lbl"), ".Lr5ap_uvz"], __th_184);
    let __th_186 = cons(vec![sym("movz"), 2, 0, 0], __th_185);
    let __th_187 = cons(vec![sym("b"), ".Lr5ap_uvst"], __th_186);
    let __th_188 = cons(vec![sym("lbl"), ".Lr5ap_uvv"], __th_187);
    let __th_189 = cons(vec![sym("movz"), 2, 2, 0], __th_188);
    let __th_190 = cons(vec![sym("b"), ".Lr5ap_uvst"], __th_189);
    let __th_191 = cons(vec![sym("lbl"), ".Lr5ap_uvh"], __th_190);
    let __th_192 = cons(vec![sym("movz"), 2, 3, 0], __th_191);
    let __th_193 = cons(vec![sym("lbl"), ".Lr5ap_uvst"], __th_192);
    let __th_194 = cons(vec![sym("str-b"), 2, 21, 3], __th_193);
    let __th_195 = cons(vec![sym("add-i"), 21, 21, 20], __th_194);
    let __th_196 = cons(vec![sym("ldr-x"), 0, 31, 16], __th_195);
    let __th_197 = cons(vec![sym("add-i"), 0, 0, 1], __th_196);
    let __th_198 = cons(vec![sym("str-x"), 0, 31, 16], __th_197);
    let __th_199 = cons(vec![sym("b"), ".Lr5ap_mlp"], __th_198);
    let __th_200 = cons(vec![sym("lbl"), ".Lr5ap_eof"], __th_199);
    let __th_201 = cons(vec![sym("ldr-x"), 23, 31, 24], __th_200);
    let __th_202 = cons(vec![sym("ldr-x"), 24, 31, 32], __th_201);
    let __th_203 = cons(vec![sym("ldr-x"), 25, 31, 40], __th_202);
    let __th_204 = cons(vec![sym("ldr-x"), 26, 31, 48], __th_203);
    let __th_205 = cons(vec![sym("movz"), 7, 2, 0], __th_204);
    let __th_206 = cons(vec![sym("b"), ".Lr5ap_fin"], __th_205);
    let __th_207 = cons(vec![sym("lbl"), ".Lr5ap_ok"], __th_206);
    let __th_208 = cons(vec![sym("movz"), 0, 0, 0], __th_207);
    let __th_209 = cons(vec![sym("ldr-x"), 1, 31, 8], __th_208);
    let __th_210 = cons(vec![sym("add-i"), 6, 19, 1456], __th_209);
    let __th_211 = cons(vec![sym("add-i"), 8, 20, 984], __th_210);
    let __th_212 = cons(vec![sym("lbl"), ".Lr5ap_cmtlp"], __th_211);
    let __th_213 = cons(vec![sym("cmp-r"), 0, 1], __th_212);
    let __th_214 = cons(vec![sym("bcond"), "hs", ".Lr5ap_cmtdn"], __th_213);
    let __th_215 = cons(vec![sym("ldr-b"), 2, 6, 2], __th_214);
    let __th_216 = cons(vec![sym("cbnz"), 2, ".Lr5ap_cmti"], __th_215);
    let __th_217 = cons(vec![sym("ldr-b"), 2, 6, 4], __th_216);
    let __th_218 = cons(vec![sym("orr-r-lsl"), 2, 2, 2, 8], __th_217);
    let __th_219 = cons(vec![sym("orr-r-lsl"), 2, 2, 2, 16], __th_218);
    let __th_220 = cons(vec![sym("b"), ".Lr5ap_cmtst"], __th_219);
    let __th_221 = cons(vec![sym("lbl"), ".Lr5ap_cmti"], __th_220);
    let __th_222 = cons(vec![sym("ldr-w"), 2, 6, 16], __th_221);
    let __th_223 = cons(vec![sym("lbl"), ".Lr5ap_cmtst"], __th_222);
    let __th_224 = cons(vec![sym("str-w"), 2, 8, 0], __th_223);
    let __th_225 = cons(vec![sym("add-i"), 6, 6, 20], __th_224);
    let __th_226 = cons(vec![sym("add-i"), 8, 8, 4], __th_225);
    let __th_227 = cons(vec![sym("add-i"), 0, 0, 1], __th_226);
    let __th_228 = cons(vec![sym("b"), ".Lr5ap_cmtlp"], __th_227);
    let __th_229 = cons(vec![sym("lbl"), ".Lr5ap_cmtdn"], __th_228);
    let __th_230 = cons(vec![sym("movz"), 7, 1, 0], __th_229);
    let __th_231 = cons(vec![sym("lbl"), ".Lr5ap_fin"], __th_230);
    let __th_232 = cons(vec![sym("movn"), 1, 6, 0], __th_231);
    let __th_233 = cons(vec![sym("cmp-r"), 26, 1], __th_232);
    let __th_234 = cons(vec![sym("bcond"), "ge", ".Lr5ap_sho"], __th_233);
    let __th_235 = cons(vec![sym("movz"), 24, 0, 0], __th_234);
    let __th_236 = cons(vec![sym("b"), ".Lr5ap_shod"], __th_235);
    let __th_237 = cons(vec![sym("lbl"), ".Lr5ap_sho"], __th_236);
    let __th_238 = cons(vec![sym("movz"), 1, 56, 0], __th_237);
    let __th_239 = cons(vec![sym("sub-r"), 1, 1, 26], __th_238);
    let __th_240 = cons(vec![sym("lsrv"), 24, 24, 1], __th_239);
    let __th_241 = cons(vec![sym("lbl"), ".Lr5ap_shod"], __th_240);
    let __th_242 = cons(vec![sym("ldr-x"), 2, 31, 0], __th_241);
    let __th_243 = cons(vec![sym("sub-r"), 23, 23, 2], __th_242);
    let __th_244 = cons(vec![sym("add-i"), 25, 25, 1], __th_243);
    let __th_245 = cons(vec![sym("str-x"), 23, 20, 0], __th_244);
    let __th_246 = cons(vec![sym("str-x"), 24, 20, 8], __th_245);
    let __th_247 = cons(vec![sym("str-x"), 25, 20, 16], __th_246);
    let __th_248 = cons(vec![sym("str-x"), 26, 20, 24], __th_247);
    let __th_249 = cons(vec![sym("str-x"), 7, 20, 56], __th_248);
    let __th_250 = cons(vec![sym("ldr-x"), 19, 31, 64], __th_249);
    let __th_251 = cons(vec![sym("ldr-x"), 20, 31, 72], __th_250);
    let __th_252 = cons(vec![sym("ldr-x"), 21, 31, 80], __th_251);
    let __th_253 = cons(vec![sym("ldr-x"), 22, 31, 88], __th_252);
    let __th_254 = cons(vec![sym("ldr-x"), 23, 31, 96], __th_253);
    let __th_255 = cons(vec![sym("ldr-x"), 24, 31, 104], __th_254);
    let __th_256 = cons(vec![sym("ldr-x"), 25, 31, 112], __th_255);
    let __th_257 = cons(vec![sym("ldr-x"), 26, 31, 120], __th_256);
    let __th_258 = cons(vec![sym("ldr-x"), 27, 31, 128], __th_257);
    let __th_259 = cons(vec![sym("add-i"), 31, 31, 144], __th_258);
    let __th_260 = cons(vec![sym("movz"), 0, 1, 0], __th_259);
    cons(vec![sym("b"), ".Lr5l_exit"], __th_260)
}

/// Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
/// Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
/// Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
pub fn xa_r5a_vp8_lpf_plane_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vp8_lpfp"], __th_1);
    let __th_3 = cons(vec![sym("sub-i"), 31, 31, 128], __th_2);
    let __th_4 = cons(vec![sym("str-x"), 19, 31, 32], __th_3);
    let __th_5 = cons(vec![sym("str-x"), 20, 31, 40], __th_4);
    let __th_6 = cons(vec![sym("str-x"), 21, 31, 48], __th_5);
    let __th_7 = cons(vec![sym("str-x"), 22, 31, 56], __th_6);
    let __th_8 = cons(vec![sym("str-x"), 23, 31, 64], __th_7);
    let __th_9 = cons(vec![sym("str-x"), 24, 31, 72], __th_8);
    let __th_10 = cons(vec![sym("str-x"), 25, 31, 80], __th_9);
    let __th_11 = cons(vec![sym("str-x"), 26, 31, 88], __th_10);
    let __th_12 = cons(vec![sym("str-x"), 27, 31, 96], __th_11);
    let __th_13 = cons(vec![sym("str-x"), 30, 31, 104], __th_12);
    let __th_14 = cons(vec![sym("mov-rr"), 19, 1], __th_13);
    let __th_15 = cons(vec![sym("mov-rr"), 20, 2], __th_14);
    let __th_16 = cons(vec![sym("mov-rr"), 21, 3], __th_15);
    let __th_17 = cons(vec![sym("ubfm"), 22, 0, 20, 20], __th_16);
    let __th_18 = cons(vec![sym("add-i"), 22, 22, 1], __th_17);
    let __th_19 = cons(vec![sym("ubfm"), 22, 22, 61, 60], __th_18);
    let __th_20 = cons(vec![sym("ubfm"), 23, 0, 21, 31], __th_19);
    let __th_21 = cons(vec![sym("ubfm"), 24, 0, 32, 42], __th_20);
    let __th_22 = cons(vec![sym("ubfm"), 25, 0, 43, 43], __th_21);
    let __th_23 = cons(vec![sym("ubfm"), 26, 0, 44, 44], __th_22);
    let __th_24 = cons(vec![sym("add-i"), 26, 26, 1], __th_23);
    let __th_25 = cons(vec![sym("movz"), 27, 0, 0], __th_24);
    let __th_26 = cons(vec![sym("lbl"), ".Lr5alp_pl"], __th_25);
    let __th_27 = cons(vec![sym("cmp-r"), 27, 26], __th_26);
    let __th_28 = cons(vec![sym("bcond"), "hs", ".Lr5alp_dn"], __th_27);
    let __th_29 = cons(vec![sym("mul"), 6, 22, 20], __th_28);
    let __th_30 = cons(vec![sym("add-r-lsl"), 7, 6, 6, 1], __th_29);
    let __th_31 = cons(vec![sym("mul"), 7, 7, 27], __th_30);
    let __th_32 = cons(vec![sym("add-r"), 7, 19, 7], __th_31);
    let __th_33 = cons(vec![sym("str-x"), 7, 31, 0], __th_32);
    let __th_34 = cons(vec![sym("str-x"), 31, 31, 8], __th_33);
    let __th_35 = cons(vec![sym("lbl"), ".Lr5alp_ylp"], __th_34);
    let __th_36 = cons(vec![sym("ldr-x"), 6, 31, 8], __th_35);
    let __th_37 = cons(vec![sym("cmp-r"), 6, 24], __th_36);
    let __th_38 = cons(vec![sym("bcond"), "hs", ".Lr5alp_pnx"], __th_37);
    let __th_39 = cons(vec![sym("mul"), 7, 22, 20], __th_38);
    let __th_40 = cons(vec![sym("mul"), 7, 7, 6], __th_39);
    let __th_41 = cons(vec![sym("ldr-x"), 8, 31, 0], __th_40);
    let __th_42 = cons(vec![sym("add-r"), 8, 8, 7], __th_41);
    let __th_43 = cons(vec![sym("str-x"), 8, 31, 16], __th_42);
    let __th_44 = cons(vec![sym("str-x"), 31, 31, 24], __th_43);
    let __th_45 = cons(vec![sym("lbl"), ".Lr5alp_xlp"], __th_44);
    let __th_46 = cons(vec![sym("ldr-x"), 6, 31, 24], __th_45);
    let __th_47 = cons(vec![sym("cmp-r"), 6, 23], __th_46);
    let __th_48 = cons(vec![sym("bcond"), "hs", ".Lr5alp_ynx"], __th_47);
    let __th_49 = cons(vec![sym("ldr-x"), 7, 31, 8], __th_48);
    let __th_50 = cons(vec![sym("mul"), 7, 7, 23], __th_49);
    let __th_51 = cons(vec![sym("add-r"), 7, 7, 6], __th_50);
    let __th_52 = cons(vec![sym("ubfm"), 7, 7, 62, 61], __th_51);
    let __th_53 = cons(vec![sym("add-r"), 7, 21, 7], __th_52);
    let __th_54 = cons(vec![sym("ldr-b"), 8, 7, 0], __th_53);
    let __th_55 = cons(vec![sym("cbz"), 8, ".Lr5alp_xnx"], __th_54);
    let __th_56 = cons(vec![sym("ldr-b"), 9, 7, 1], __th_55);
    let __th_57 = cons(vec![sym("ldr-b"), 10, 7, 2], __th_56);
    let __th_58 = cons(vec![sym("ldr-b"), 11, 7, 3], __th_57);
    let __th_59 = cons(vec![sym("add-r-lsl"), 12, 9, 8, 1], __th_58);
    let __th_60 = cons(vec![sym("ubfm"), 13, 12, 48, 47], __th_59);
    let __th_61 = cons(vec![sym("orr-r-lsl"), 13, 13, 9, 8], __th_60);
    let __th_62 = cons(vec![sym("orr-r"), 13, 13, 10], __th_61);
    let __th_63 = cons(vec![sym("add-i"), 12, 12, 4], __th_62);
    let __th_64 = cons(vec![sym("ubfm"), 14, 12, 48, 47], __th_63);
    let __th_65 = cons(vec![sym("orr-r-lsl"), 14, 14, 9, 8], __th_64);
    let __th_66 = cons(vec![sym("orr-r"), 14, 14, 10], __th_65);
    let __th_67 = cons(vec![sym("ldr-x"), 15, 31, 16], __th_66);
    let __th_68 = cons(vec![sym("mul"), 6, 6, 22], __th_67);
    let __th_69 = cons(vec![sym("add-r"), 15, 15, 6], __th_68);
    let __th_70 = cons(vec![sym("str-x"), 15, 31, 112], __th_69);
    let __th_71 = cons(vec![sym("orr-r-lsl"), 13, 13, 14, 24], __th_70);
    let __th_72 = cons(vec![sym("orr-r-lsl"), 13, 13, 11, 48], __th_71);
    let __th_73 = cons(vec![sym("str-x"), 13, 31, 120], __th_72);
    let __th_74 = cons(vec![sym("ldr-x"), 6, 31, 24], __th_73);
    let __th_75 = cons(vec![sym("cbz"), 6, ".Lr5alp_vi"], __th_74);
    let __th_76 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_75);
    let __th_77 = cons(vec![sym("add-i"), 0, 0, 1], __th_76);
    let __th_78 = cons(vec![sym("mov-rr"), 1, 15], __th_77);
    let __th_79 = cons(vec![sym("mov-rr"), 2, 20], __th_78);
    let __th_80 = cons(vec![sym("mov-rr"), 3, 14], __th_79);
    let __th_81 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_80);
    let __th_82 = cons(vec![sym("lbl"), ".Lr5alp_vi"], __th_81);
    let __th_83 = cons(vec![sym("ldr-x"), 13, 31, 120], __th_82);
    let __th_84 = cons(vec![sym("ubfm"), 11, 13, 48, 55], __th_83);
    let __th_85 = cons(vec![sym("cbnz"), 11, ".Lr5alp_hm"], __th_84);
    let __th_86 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_85);
    let __th_87 = cons(vec![sym("add-i"), 0, 0, 3], __th_86);
    let __th_88 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_87);
    let __th_89 = cons(vec![sym("add-i"), 1, 1, 4], __th_88);
    let __th_90 = cons(vec![sym("mov-rr"), 2, 20], __th_89);
    let __th_91 = cons(vec![sym("ubfm"), 3, 13, 0, 23], __th_90);
    let __th_92 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_91);
    let __th_93 = cons(vec![sym("cmp-i"), 22, 16], __th_92);
    let __th_94 = cons(vec![sym("bcond"), "ne", ".Lr5alp_hm"], __th_93);
    let __th_95 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_94);
    let __th_96 = cons(vec![sym("add-i"), 0, 0, 3], __th_95);
    let __th_97 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_96);
    let __th_98 = cons(vec![sym("add-i"), 1, 1, 8], __th_97);
    let __th_99 = cons(vec![sym("mov-rr"), 2, 20], __th_98);
    let __th_100 = cons(vec![sym("ldr-x"), 3, 31, 120], __th_99);
    let __th_101 = cons(vec![sym("ubfm"), 3, 3, 0, 23], __th_100);
    let __th_102 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_101);
    let __th_103 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_102);
    let __th_104 = cons(vec![sym("add-i"), 0, 0, 3], __th_103);
    let __th_105 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_104);
    let __th_106 = cons(vec![sym("add-i"), 1, 1, 12], __th_105);
    let __th_107 = cons(vec![sym("mov-rr"), 2, 20], __th_106);
    let __th_108 = cons(vec![sym("ldr-x"), 3, 31, 120], __th_107);
    let __th_109 = cons(vec![sym("ubfm"), 3, 3, 0, 23], __th_108);
    let __th_110 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_109);
    let __th_111 = cons(vec![sym("lbl"), ".Lr5alp_hm"], __th_110);
    let __th_112 = cons(vec![sym("ldr-x"), 6, 31, 8], __th_111);
    let __th_113 = cons(vec![sym("orr-r"), 6, 6, 25], __th_112);
    let __th_114 = cons(vec![sym("cbz"), 6, ".Lr5alp_hi"], __th_113);
    let __th_115 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_114);
    let __th_116 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_115);
    let __th_117 = cons(vec![sym("mov-rr"), 2, 20], __th_116);
    let __th_118 = cons(vec![sym("ldr-x"), 3, 31, 120], __th_117);
    let __th_119 = cons(vec![sym("ubfm"), 3, 3, 24, 47], __th_118);
    let __th_120 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_119);
    let __th_121 = cons(vec![sym("lbl"), ".Lr5alp_hi"], __th_120);
    let __th_122 = cons(vec![sym("ldr-x"), 13, 31, 120], __th_121);
    let __th_123 = cons(vec![sym("ubfm"), 11, 13, 48, 55], __th_122);
    let __th_124 = cons(vec![sym("cbnz"), 11, ".Lr5alp_xnx"], __th_123);
    let __th_125 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_124);
    let __th_126 = cons(vec![sym("add-i"), 0, 0, 2], __th_125);
    let __th_127 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_126);
    let __th_128 = cons(vec![sym("add-r-lsl"), 1, 1, 20, 2], __th_127);
    let __th_129 = cons(vec![sym("mov-rr"), 2, 20], __th_128);
    let __th_130 = cons(vec![sym("ubfm"), 3, 13, 0, 23], __th_129);
    let __th_131 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_130);
    let __th_132 = cons(vec![sym("cmp-i"), 22, 16], __th_131);
    let __th_133 = cons(vec![sym("bcond"), "ne", ".Lr5alp_xnx"], __th_132);
    let __th_134 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_133);
    let __th_135 = cons(vec![sym("add-i"), 0, 0, 2], __th_134);
    let __th_136 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_135);
    let __th_137 = cons(vec![sym("add-r-lsl"), 1, 1, 20, 3], __th_136);
    let __th_138 = cons(vec![sym("mov-rr"), 2, 20], __th_137);
    let __th_139 = cons(vec![sym("ldr-x"), 3, 31, 120], __th_138);
    let __th_140 = cons(vec![sym("ubfm"), 3, 3, 0, 23], __th_139);
    let __th_141 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_140);
    let __th_142 = cons(vec![sym("ubfm"), 0, 22, 60, 59], __th_141);
    let __th_143 = cons(vec![sym("add-i"), 0, 0, 2], __th_142);
    let __th_144 = cons(vec![sym("ldr-x"), 1, 31, 112], __th_143);
    let __th_145 = cons(vec![sym("add-r-lsl"), 1, 1, 20, 3], __th_144);
    let __th_146 = cons(vec![sym("add-r-lsl"), 1, 1, 20, 2], __th_145);
    let __th_147 = cons(vec![sym("mov-rr"), 2, 20], __th_146);
    let __th_148 = cons(vec![sym("ldr-x"), 3, 31, 120], __th_147);
    let __th_149 = cons(vec![sym("ubfm"), 3, 3, 0, 23], __th_148);
    let __th_150 = cons(vec![sym("bl"), ".Lr5l_sub"], __th_149);
    let __th_151 = cons(vec![sym("lbl"), ".Lr5alp_xnx"], __th_150);
    let __th_152 = cons(vec![sym("ldr-x"), 6, 31, 24], __th_151);
    let __th_153 = cons(vec![sym("add-i"), 6, 6, 1], __th_152);
    let __th_154 = cons(vec![sym("str-x"), 6, 31, 24], __th_153);
    let __th_155 = cons(vec![sym("b"), ".Lr5alp_xlp"], __th_154);
    let __th_156 = cons(vec![sym("lbl"), ".Lr5alp_ynx"], __th_155);
    let __th_157 = cons(vec![sym("ldr-x"), 6, 31, 8], __th_156);
    let __th_158 = cons(vec![sym("add-i"), 6, 6, 1], __th_157);
    let __th_159 = cons(vec![sym("str-x"), 6, 31, 8], __th_158);
    let __th_160 = cons(vec![sym("b"), ".Lr5alp_ylp"], __th_159);
    let __th_161 = cons(vec![sym("lbl"), ".Lr5alp_pnx"], __th_160);
    let __th_162 = cons(vec![sym("add-i"), 27, 27, 1], __th_161);
    let __th_163 = cons(vec![sym("b"), ".Lr5alp_pl"], __th_162);
    let __th_164 = cons(vec![sym("lbl"), ".Lr5alp_dn"], __th_163);
    let __th_165 = cons(vec![sym("ldr-x"), 19, 31, 32], __th_164);
    let __th_166 = cons(vec![sym("ldr-x"), 20, 31, 40], __th_165);
    let __th_167 = cons(vec![sym("ldr-x"), 21, 31, 48], __th_166);
    let __th_168 = cons(vec![sym("ldr-x"), 22, 31, 56], __th_167);
    let __th_169 = cons(vec![sym("ldr-x"), 23, 31, 64], __th_168);
    let __th_170 = cons(vec![sym("ldr-x"), 24, 31, 72], __th_169);
    let __th_171 = cons(vec![sym("ldr-x"), 25, 31, 80], __th_170);
    let __th_172 = cons(vec![sym("ldr-x"), 26, 31, 88], __th_171);
    let __th_173 = cons(vec![sym("ldr-x"), 27, 31, 96], __th_172);
    let __th_174 = cons(vec![sym("ldr-x"), 30, 31, 104], __th_173);
    let __th_175 = cons(vec![sym("add-i"), 31, 31, 128], __th_174);
    let __th_176 = cons(vec![sym("movz"), 0, 1, 0], __th_175);
    cons(vec![sym("b"), ".Lr5l_exit"], __th_176)
}

/// Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6.
// local
fn xa_r5a_vp8_bool_val(pfx: Val, acc: Val) -> Val {
    let lo = concat(pfx, "_o");
    let ld = concat(pfx, "_d");
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("mul"), 0, 0, 25], __th_1);
    let __th_3 = cons(vec![sym("ubfm"), 0, 0, 8, 63], __th_2);
    let __th_4 = cons(vec![sym("ubfm"), 1, 24, 56, 63], __th_3);
    let __th_5 = cons(vec![sym("cmp-r"), 1, 0], __th_4);
    let __th_6 = cons(vec![sym("bcond"), "hi", lo], __th_5);
    let __th_7 = cons(vec![sym("add-i"), 25, 0, 1], __th_6);
    let __th_8 = cons(vec![sym("movz"), 2, 0, 0], __th_7);
    let __th_9 = cons(vec![sym("b"), ld], __th_8);
    let __th_10 = cons(vec![sym("lbl"), lo], __th_9);
    let __th_11 = cons(vec![sym("sub-r"), 25, 25, 0], __th_10);
    let __th_12 = cons(vec![sym("add-i"), 0, 0, 1], __th_11);
    let __th_13 = cons(vec![sym("ubfm"), 0, 0, 8, 7], __th_12);
    let __th_14 = cons(vec![sym("sub-r"), 24, 24, 0], __th_13);
    let __th_15 = cons(vec![sym("movz"), 2, 1, 0], __th_14);
    let __th_16 = cons(vec![sym("lbl"), ld], __th_15);
    let __th_17 = cons(vec![sym("raw-u32"), 1522537249], __th_16);
    let __th_18 = cons(vec![sym("sub-i"), 1, 1, 24], __th_17);
    let __th_19 = cons(vec![sym("lslv"), 25, 25, 1], __th_18);
    let __th_20 = cons(vec![sym("sub-i"), 25, 25, 1], __th_19);
    let __th_21 = cons(vec![sym("lslv"), 24, 24, 1], __th_20);
    cons(vec![sym("sub-r"), 26, 26, 1], __th_21)
}

/// Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
/// Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
/// Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
// local
fn xa_r5a_vp8_dec_blk(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vf_dec"], __th_1);
    let __th_3 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rff", __th_2);
    let __th_4 = cons(vec![sym("add-i"), 7, 20, 1328], __th_3);
    let __th_5 = cons(vec![sym("ldr-rb"), 7, 7, 8, 0], __th_4);
    let __th_6 = cons(vec![sym("add-r"), 7, 7, 9], __th_5);
    let __th_7 = cons(vec![sym("add-r"), 7, 7, 10], __th_6);
    let __th_8 = cons(vec![sym("ldr-b"), 0, 7, 0], __th_7);
    let __th_9 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", __th_8);
    let __th_10 = cons(vec![sym("ldr-x"), 1, 31, 120], __th_9);
    let __th_11 = cons(vec![sym("str-x"), 31, 1, 0], __th_10);
    let __th_12 = cons(vec![sym("str-x"), 31, 1, 8], __th_11);
    let __th_13 = cons(vec![sym("str-x"), 31, 1, 16], __th_12);
    let __th_14 = cons(vec![sym("str-x"), 31, 1, 24], __th_13);
    let __th_15 = cons(vec![sym("b"), ".Lr5a_vd_cbpa"], __th_14);
    let __th_16 = cons(vec![sym("lbl"), ".Lr5a_vd_cblp"], __th_15);
    let __th_17 = cons(vec![sym("cmp-i"), 8, 16], __th_16);
    let __th_18 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_17);
    let __th_19 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", __th_18);
    let __th_20 = cons(vec![sym("add-i"), 7, 20, 1328], __th_19);
    let __th_21 = cons(vec![sym("ldr-rb"), 7, 7, 8, 0], __th_20);
    let __th_22 = cons(vec![sym("add-r"), 7, 7, 9], __th_21);
    let __th_23 = cons(vec![sym("add-r"), 7, 7, 10], __th_22);
    let __th_24 = cons(vec![sym("ldr-b"), 0, 7, 0], __th_23);
    let __th_25 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pza", __th_24);
    let __th_26 = cons(vec![sym("lbl"), ".Lr5a_vd_cbpa"], __th_25);
    let __th_27 = cons(vec![sym("ldr-b"), 0, 7, 1], __th_26);
    let __th_28 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", __th_27);
    let __th_29 = cons(vec![sym("ldr-b"), 0, 7, 2], __th_28);
    let __th_30 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", __th_29);
    let __th_31 = cons(vec![sym("movz"), 9, 22, 0], __th_30);
    let __th_32 = cons(vec![sym("b"), ".Lr5a_vd_cbgea"], __th_31);
    let __th_33 = cons(vec![sym("lbl"), ".Lr5a_vd_cbz"], __th_32);
    let __th_34 = cons(vec![sym("add-i"), 8, 8, 1], __th_33);
    let __th_35 = cons(vec![sym("cmp-i"), 8, 16], __th_34);
    let __th_36 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_bret"], __th_35);
    let __th_37 = xa_r5a_vp8_refill(15, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", __th_36);
    let __th_38 = cons(vec![sym("add-i"), 7, 20, 1328], __th_37);
    let __th_39 = cons(vec![sym("ldr-rb"), 7, 7, 8, 0], __th_38);
    let __th_40 = cons(vec![sym("add-r"), 7, 7, 10], __th_39);
    let __th_41 = cons(vec![sym("b"), ".Lr5a_vd_cbpa"], __th_40);
    let __th_42 = cons(vec![sym("lbl"), ".Lr5a_vd_cbone"], __th_41);
    let __th_43 = cons(vec![sym("movz"), 9, 11, 0], __th_42);
    let __th_44 = cons(vec![sym("ldr-x"), 11, 31, 136], __th_43);
    let __th_45 = cons(vec![sym("cbnz"), 8, ".Lr5a_vd_rfo"], __th_44);
    let __th_46 = cons(vec![sym("ldr-x"), 11, 31, 128], __th_45);
    let __th_47 = cons(vec![sym("b"), ".Lr5a_vd_rfo"], __th_46);
    let __th_48 = cons(vec![sym("lbl"), ".Lr5a_vd_cbgea"], __th_47);
    let __th_49 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", __th_48);
    let __th_50 = cons(vec![sym("ldr-b"), 0, 7, 3], __th_49);
    let __th_51 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", __th_50);
    let __th_52 = cons(vec![sym("b"), ".Lr5a_vd_cbgeb"], __th_51);
    let __th_53 = cons(vec![sym("lbl"), ".Lr5a_vd_cbtfa"], __th_52);
    let __th_54 = cons(vec![sym("ldr-b"), 0, 7, 4], __th_53);
    let __th_55 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", __th_54);
    let __th_56 = cons(vec![sym("ldr-b"), 0, 7, 5], __th_55);
    let __th_57 = cons(vec![sym("b"), ".Lr5a_vd_cbtf"], __th_56);
    let __th_58 = cons(vec![sym("lbl"), ".Lr5a_vd_cbtw"], __th_57);
    let __th_59 = cons(vec![sym("movz"), 11, 2, 0], __th_58);
    let __th_60 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_59);
    let __th_61 = cons(vec![sym("lbl"), ".Lr5a_vd_cbtf"], __th_60);
    let __th_62 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", __th_61);
    let __th_63 = cons(vec![sym("movz"), 11, 4, 0], __th_62);
    let __th_64 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_63);
    let __th_65 = cons(vec![sym("lbl"), ".Lr5a_vd_cbth"], __th_64);
    let __th_66 = cons(vec![sym("movz"), 11, 3, 0], __th_65);
    let __th_67 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_66);
    let __th_68 = cons(vec![sym("lbl"), ".Lr5a_vd_cbgeb"], __th_67);
    let __th_69 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", __th_68);
    let __th_70 = cons(vec![sym("ldr-b"), 0, 7, 6], __th_69);
    let __th_71 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", __th_70);
    let __th_72 = cons(vec![sym("b"), ".Lr5a_vd_cbcat"], __th_71);
    let __th_73 = cons(vec![sym("lbl"), ".Lr5a_vd_cbfx"], __th_72);
    let __th_74 = cons(vec![sym("ldr-b"), 0, 7, 7], __th_73);
    let __th_75 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", __th_74);
    let __th_76 = cons(vec![sym("b"), ".Lr5a_vd_cbst"], __th_75);
    let __th_77 = cons(vec![sym("lbl"), ".Lr5a_vd_cbfs"], __th_76);
    let __th_78 = cons(vec![sym("movz"), 0, 159, 0], __th_77);
    let __th_79 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", __th_78);
    let __th_80 = cons(vec![sym("movz"), 11, 6, 0], __th_79);
    let __th_81 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_80);
    let __th_82 = cons(vec![sym("lbl"), ".Lr5a_vd_cbfv"], __th_81);
    let __th_83 = cons(vec![sym("movz"), 11, 5, 0], __th_82);
    let __th_84 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_83);
    let __th_85 = cons(vec![sym("lbl"), ".Lr5a_vd_cbst"], __th_84);
    let __th_86 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", __th_85);
    let __th_87 = cons(vec![sym("movz"), 0, 165, 0], __th_86);
    let __th_88 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2a", __th_87);
    let __th_89 = cons(vec![sym("add-r"), 11, 2, 2], __th_88);
    let __th_90 = cons(vec![sym("add-i"), 11, 11, 7], __th_89);
    let __th_91 = cons(vec![sym("movz"), 0, 145, 0], __th_90);
    let __th_92 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2b", __th_91);
    let __th_93 = cons(vec![sym("add-r"), 11, 11, 2], __th_92);
    let __th_94 = cons(vec![sym("b"), ".Lr5a_vd_sign"], __th_93);
    let __th_95 = cons(vec![sym("lbl"), ".Lr5a_vd_cbcat"], __th_94);
    let __th_96 = cons(vec![sym("ldr-b"), 0, 7, 8], __th_95);
    let __th_97 = xa_r5a_vp8_bool_val(".Lr5a_vd_cca", __th_96);
    let __th_98 = cons(vec![sym("mov-rr"), 12, 2], __th_97);
    let __th_99 = cons(vec![sym("add-r"), 7, 7, 2], __th_98);
    let __th_100 = cons(vec![sym("ldr-b"), 0, 7, 9], __th_99);
    let __th_101 = xa_r5a_vp8_bool_val(".Lr5a_vd_ccb", __th_100);
    let __th_102 = cons(vec![sym("add-r-lsl"), 12, 2, 12, 1], __th_101);
    let __th_103 = cons(vec![sym("cbnz"), 12, ".Lr5a_vd_ctb"], __th_102);
    let __th_104 = cons(vec![sym("movz"), 7, 1376, 0], __th_103);
    let __th_105 = cons(vec![sym("movz"), 13, 3, 0], __th_104);
    let __th_106 = cons(vec![sym("movz"), 14, 11, 0], __th_105);
    let __th_107 = cons(vec![sym("b"), ".Lr5a_vd_ctgo"], __th_106);
    let __th_108 = cons(vec![sym("lbl"), ".Lr5a_vd_ctb"], __th_107);
    let __th_109 = cons(vec![sym("cmp-i"), 12, 1], __th_108);
    let __th_110 = cons(vec![sym("bcond"), "ne", ".Lr5a_vd_ctc"], __th_109);
    let __th_111 = cons(vec![sym("movz"), 7, 1380, 0], __th_110);
    let __th_112 = cons(vec![sym("movz"), 13, 4, 0], __th_111);
    let __th_113 = cons(vec![sym("movz"), 14, 19, 0], __th_112);
    let __th_114 = cons(vec![sym("b"), ".Lr5a_vd_ctgo"], __th_113);
    let __th_115 = cons(vec![sym("lbl"), ".Lr5a_vd_ctc"], __th_114);
    let __th_116 = cons(vec![sym("cmp-i"), 12, 2], __th_115);
    let __th_117 = cons(vec![sym("bcond"), "ne", ".Lr5a_vd_ctd"], __th_116);
    let __th_118 = cons(vec![sym("movz"), 7, 1384, 0], __th_117);
    let __th_119 = cons(vec![sym("movz"), 13, 5, 0], __th_118);
    let __th_120 = cons(vec![sym("movz"), 14, 35, 0], __th_119);
    let __th_121 = cons(vec![sym("b"), ".Lr5a_vd_ctgo"], __th_120);
    let __th_122 = cons(vec![sym("lbl"), ".Lr5a_vd_ctd"], __th_121);
    let __th_123 = cons(vec![sym("movz"), 7, 1392, 0], __th_122);
    let __th_124 = cons(vec![sym("movz"), 13, 11, 0], __th_123);
    let __th_125 = cons(vec![sym("movz"), 14, 67, 0], __th_124);
    let __th_126 = cons(vec![sym("lbl"), ".Lr5a_vd_ctgo"], __th_125);
    let __th_127 = cons(vec![sym("add-r"), 7, 7, 20], __th_126);
    let __th_128 = cons(vec![sym("movz"), 11, 0, 0], __th_127);
    let __th_129 = cons(vec![sym("lbl"), ".Lr5a_vd_ctlp"], __th_128);
    let __th_130 = cons(vec![sym("cbz"), 13, ".Lr5a_vd_ctdn"], __th_129);
    let __th_131 = cons(vec![sym("sub-i"), 13, 13, 1], __th_130);
    let __th_132 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", __th_131);
    let __th_133 = cons(vec![sym("ldr-b"), 0, 7, 0], __th_132);
    let __th_134 = cons(vec![sym("add-i"), 7, 7, 1], __th_133);
    let __th_135 = xa_r5a_vp8_bool_val(".Lr5a_vd_ctb1", __th_134);
    let __th_136 = cons(vec![sym("add-r-lsl"), 11, 2, 11, 1], __th_135);
    let __th_137 = cons(vec![sym("b"), ".Lr5a_vd_ctlp"], __th_136);
    let __th_138 = cons(vec![sym("lbl"), ".Lr5a_vd_ctdn"], __th_137);
    let __th_139 = cons(vec![sym("add-r"), 11, 11, 14], __th_138);
    let __th_140 = cons(vec![sym("lbl"), ".Lr5a_vd_sign"], __th_139);
    let __th_141 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", __th_140);
    let __th_142 = cons(vec![sym("ldr-x"), 0, 31, 136], __th_141);
    let __th_143 = cons(vec![sym("cbnz"), 8, ".Lr5a_vd_dq"], __th_142);
    let __th_144 = cons(vec![sym("ldr-x"), 0, 31, 128], __th_143);
    let __th_145 = cons(vec![sym("lbl"), ".Lr5a_vd_dq"], __th_144);
    let __th_146 = cons(vec![sym("mul"), 11, 11, 0], __th_145);
    let __th_147 = cons(vec![sym("lbl"), ".Lr5a_vd_rfo"], __th_146);
    let __th_148 = cons(vec![sym("ubfm"), 6, 25, 1, 63], __th_147);
    let __th_149 = cons(vec![sym("sub-r"), 0, 25, 6], __th_148);
    let __th_150 = cons(vec![sym("sub-i"), 0, 0, 1], __th_149);
    let __th_151 = cons(vec![sym("add-i"), 1, 6, 1], __th_150);
    let __th_152 = cons(vec![sym("ubfm"), 1, 1, 8, 7], __th_151);
    let __th_153 = cons(vec![sym("cmp-r"), 24, 1], __th_152);
    let __th_154 = cons(vec![sym("bcond"), "lo", ".Lr5a_vd_sp"], __th_153);
    let __th_155 = cons(vec![sym("sub-r"), 24, 24, 1], __th_154);
    let __th_156 = cons(vec![sym("mov-rr"), 25, 0], __th_155);
    let __th_157 = cons(vec![sym("sub-r"), 11, 31, 11], __th_156);
    let __th_158 = cons(vec![sym("b"), ".Lr5a_vd_sn"], __th_157);
    let __th_159 = cons(vec![sym("lbl"), ".Lr5a_vd_sp"], __th_158);
    let __th_160 = cons(vec![sym("mov-rr"), 25, 6], __th_159);
    let __th_161 = cons(vec![sym("lbl"), ".Lr5a_vd_sn"], __th_160);
    let __th_162 = cons(vec![sym("add-r"), 25, 25, 25], __th_161);
    let __th_163 = cons(vec![sym("add-i"), 25, 25, 1], __th_162);
    let __th_164 = cons(vec![sym("add-r"), 24, 24, 24], __th_163);
    let __th_165 = cons(vec![sym("sub-i"), 26, 26, 1], __th_164);
    let __th_166 = cons(vec![sym("add-i"), 6, 20, 1312], __th_165);
    let __th_167 = cons(vec![sym("ldr-rb"), 6, 6, 8, 0], __th_166);
    let __th_168 = cons(vec![sym("ldr-x"), 2, 31, 120], __th_167);
    let __th_169 = cons(vec![sym("add-r-lsl"), 2, 2, 6, 1], __th_168);
    let __th_170 = cons(vec![sym("str-h"), 11, 2, 0], __th_169);
    let __th_171 = cons(vec![sym("add-i"), 8, 8, 1], __th_170);
    cons(vec![sym("b"), ".Lr5a_vd_cblp"], __th_171)
}

/// Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
/// Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
// local
fn xa_r5a_vp8_idct_one(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vi_sub"], __th_1);
    let __th_3 = cons(vec![sym("ldr-h"), 4, 0, 0], __th_2);
    let __th_4 = cons(vec![sym("sbfm"), 4, 4, 0, 15], __th_3);
    let __th_5 = cons(vec![sym("cmp-i"), 3, 1], __th_4);
    let __th_6 = cons(vec![sym("bcond"), "gt", ".Lr5a_vi_full"], __th_5);
    let __th_7 = cons(vec![sym("add-i"), 4, 4, 4], __th_6);
    let __th_8 = cons(vec![sym("sbfm"), 4, 4, 3, 63], __th_7);
    let __th_9 = cons(vec![sym("cbz"), 4, ".Lr5a_vi_zret"], __th_8);
    let __th_10 = cons(vec![sym("movz"), 5, 4, 0], __th_9);
    let __th_11 = cons(vec![sym("lbl"), ".Lr5a_vi_dcr"], __th_10);
    let __th_12 = cons(vec![sym("movz"), 6, 0, 0], __th_11);
    let __th_13 = cons(vec![sym("lbl"), ".Lr5a_vi_dcc"], __th_12);
    let __th_14 = cons(vec![sym("ldr-rb"), 7, 1, 6, 0], __th_13);
    let __th_15 = cons(vec![sym("add-r"), 7, 7, 4], __th_14);
    let __th_16 = cons(vec![sym("cmp-i"), 7, 0], __th_15);
    let __th_17 = cons(vec![sym("bcond"), "ge", ".Lr5a_vi_d0"], __th_16);
    let __th_18 = cons(vec![sym("movz"), 7, 0, 0], __th_17);
    let __th_19 = cons(vec![sym("lbl"), ".Lr5a_vi_d0"], __th_18);
    let __th_20 = cons(vec![sym("cmp-i"), 7, 255], __th_19);
    let __th_21 = cons(vec![sym("bcond"), "le", ".Lr5a_vi_d1"], __th_20);
    let __th_22 = cons(vec![sym("movz"), 7, 255, 0], __th_21);
    let __th_23 = cons(vec![sym("lbl"), ".Lr5a_vi_d1"], __th_22);
    let __th_24 = cons(vec![sym("str-rb"), 7, 1, 6, 0], __th_23);
    let __th_25 = cons(vec![sym("add-i"), 6, 6, 1], __th_24);
    let __th_26 = cons(vec![sym("cmp-i"), 6, 4], __th_25);
    let __th_27 = cons(vec![sym("bcond"), "lo", ".Lr5a_vi_dcc"], __th_26);
    let __th_28 = cons(vec![sym("add-r"), 1, 1, 2], __th_27);
    let __th_29 = cons(vec![sym("sub-i"), 5, 5, 1], __th_28);
    let __th_30 = cons(vec![sym("cbnz"), 5, ".Lr5a_vi_dcr"], __th_29);
    let __th_31 = cons(vec![sym("lbl"), ".Lr5a_vi_zret"], __th_30);
    let __th_32 = cons(vec![sym("ret")], __th_31);
    let __th_33 = cons(vec![sym("lbl"), ".Lr5a_vi_full"], __th_32);
    let __th_34 = cons(vec![sym("sub-i"), 31, 31, 64], __th_33);
    let __th_35 = cons(vec![sym("movz"), 14, 20091, 0], __th_34);
    let __th_36 = cons(vec![sym("movz"), 15, 35468, 0], __th_35);
    let __th_37 = cons(vec![sym("movz"), 5, 0, 0], __th_36);
    let __th_38 = cons(vec![sym("lbl"), ".Lr5a_vi_v"], __th_37);
    let __th_39 = cons(vec![sym("add-r-lsl"), 6, 0, 5, 1], __th_38);
    let __th_40 = cons(vec![sym("ldr-h"), 7, 6, 0], __th_39);
    let __th_41 = cons(vec![sym("sbfm"), 7, 7, 0, 15], __th_40);
    let __th_42 = cons(vec![sym("ldr-h"), 8, 6, 8], __th_41);
    let __th_43 = cons(vec![sym("sbfm"), 8, 8, 0, 15], __th_42);
    let __th_44 = cons(vec![sym("ldr-h"), 9, 6, 16], __th_43);
    let __th_45 = cons(vec![sym("sbfm"), 9, 9, 0, 15], __th_44);
    let __th_46 = cons(vec![sym("ldr-h"), 10, 6, 24], __th_45);
    let __th_47 = cons(vec![sym("sbfm"), 10, 10, 0, 15], __th_46);
    let __th_48 = cons(vec![sym("add-r"), 11, 7, 9], __th_47);
    let __th_49 = cons(vec![sym("sub-r"), 12, 7, 9], __th_48);
    let __th_50 = cons(vec![sym("mul"), 13, 8, 15], __th_49);
    let __th_51 = cons(vec![sym("sbfm"), 13, 13, 16, 63], __th_50);
    let __th_52 = cons(vec![sym("mul"), 4, 10, 14], __th_51);
    let __th_53 = cons(vec![sym("sbfm"), 4, 4, 16, 63], __th_52);
    let __th_54 = cons(vec![sym("add-r"), 4, 4, 10], __th_53);
    let __th_55 = cons(vec![sym("sub-r"), 13, 13, 4], __th_54);
    let __th_56 = cons(vec![sym("mul"), 7, 8, 14], __th_55);
    let __th_57 = cons(vec![sym("sbfm"), 7, 7, 16, 63], __th_56);
    let __th_58 = cons(vec![sym("add-r"), 7, 7, 8], __th_57);
    let __th_59 = cons(vec![sym("mul"), 4, 10, 15], __th_58);
    let __th_60 = cons(vec![sym("sbfm"), 4, 4, 16, 63], __th_59);
    let __th_61 = cons(vec![sym("add-r"), 7, 7, 4], __th_60);
    let __th_62 = cons(vec![sym("add-i"), 6, 31, 0], __th_61);
    let __th_63 = cons(vec![sym("add-r-lsl"), 6, 6, 5, 2], __th_62);
    let __th_64 = cons(vec![sym("add-r"), 4, 11, 7], __th_63);
    let __th_65 = cons(vec![sym("str-w"), 4, 6, 0], __th_64);
    let __th_66 = cons(vec![sym("add-r"), 4, 12, 13], __th_65);
    let __th_67 = cons(vec![sym("str-w"), 4, 6, 16], __th_66);
    let __th_68 = cons(vec![sym("sub-r"), 4, 12, 13], __th_67);
    let __th_69 = cons(vec![sym("str-w"), 4, 6, 32], __th_68);
    let __th_70 = cons(vec![sym("sub-r"), 4, 11, 7], __th_69);
    let __th_71 = cons(vec![sym("str-w"), 4, 6, 48], __th_70);
    let __th_72 = cons(vec![sym("add-i"), 5, 5, 1], __th_71);
    let __th_73 = cons(vec![sym("cmp-i"), 5, 4], __th_72);
    let __th_74 = cons(vec![sym("bcond"), "lo", ".Lr5a_vi_v"], __th_73);
    let __th_75 = cons(vec![sym("movz"), 5, 0, 0], __th_74);
    let __th_76 = cons(vec![sym("lbl"), ".Lr5a_vi_h"], __th_75);
    let __th_77 = cons(vec![sym("add-i"), 6, 31, 0], __th_76);
    let __th_78 = cons(vec![sym("add-r-lsl"), 6, 6, 5, 4], __th_77);
    let __th_79 = cons(vec![sym("ldr-w"), 7, 6, 0], __th_78);
    let __th_80 = cons(vec![sym("sbfm"), 7, 7, 0, 31], __th_79);
    let __th_81 = cons(vec![sym("add-i"), 7, 7, 4], __th_80);
    let __th_82 = cons(vec![sym("ldr-w"), 8, 6, 4], __th_81);
    let __th_83 = cons(vec![sym("sbfm"), 8, 8, 0, 31], __th_82);
    let __th_84 = cons(vec![sym("ldr-w"), 9, 6, 8], __th_83);
    let __th_85 = cons(vec![sym("sbfm"), 9, 9, 0, 31], __th_84);
    let __th_86 = cons(vec![sym("ldr-w"), 10, 6, 12], __th_85);
    let __th_87 = cons(vec![sym("sbfm"), 10, 10, 0, 31], __th_86);
    let __th_88 = cons(vec![sym("add-r"), 11, 7, 9], __th_87);
    let __th_89 = cons(vec![sym("sub-r"), 12, 7, 9], __th_88);
    let __th_90 = cons(vec![sym("mul"), 13, 8, 15], __th_89);
    let __th_91 = cons(vec![sym("sbfm"), 13, 13, 16, 63], __th_90);
    let __th_92 = cons(vec![sym("mul"), 4, 10, 14], __th_91);
    let __th_93 = cons(vec![sym("sbfm"), 4, 4, 16, 63], __th_92);
    let __th_94 = cons(vec![sym("add-r"), 4, 4, 10], __th_93);
    let __th_95 = cons(vec![sym("sub-r"), 13, 13, 4], __th_94);
    let __th_96 = cons(vec![sym("mul"), 7, 8, 14], __th_95);
    let __th_97 = cons(vec![sym("sbfm"), 7, 7, 16, 63], __th_96);
    let __th_98 = cons(vec![sym("add-r"), 7, 7, 8], __th_97);
    let __th_99 = cons(vec![sym("mul"), 4, 10, 15], __th_98);
    let __th_100 = cons(vec![sym("sbfm"), 4, 4, 16, 63], __th_99);
    let __th_101 = cons(vec![sym("add-r"), 7, 7, 4], __th_100);
    let __th_102 = cons(vec![sym("add-r"), 8, 11, 7], __th_101);
    let __th_103 = cons(vec![sym("sbfm"), 8, 8, 3, 63], __th_102);
    let __th_104 = cons(vec![sym("add-r"), 9, 12, 13], __th_103);
    let __th_105 = cons(vec![sym("sbfm"), 9, 9, 3, 63], __th_104);
    let __th_106 = cons(vec![sym("sub-r"), 10, 12, 13], __th_105);
    let __th_107 = cons(vec![sym("sbfm"), 10, 10, 3, 63], __th_106);
    let __th_108 = cons(vec![sym("sub-r"), 11, 11, 7], __th_107);
    let __th_109 = cons(vec![sym("sbfm"), 11, 11, 3, 63], __th_108);
    let __th_110 = cons(vec![sym("ldr-b"), 4, 1, 0], __th_109);
    let __th_111 = cons(vec![sym("add-r"), 4, 4, 8], __th_110);
    let __th_112 = cons(vec![sym("cmp-i"), 4, 0], __th_111);
    let __th_113 = cons(vec![sym("bcond"), "ge", ".Lr5a_vh0a"], __th_112);
    let __th_114 = cons(vec![sym("movz"), 4, 0, 0], __th_113);
    let __th_115 = cons(vec![sym("lbl"), ".Lr5a_vh0a"], __th_114);
    let __th_116 = cons(vec![sym("cmp-i"), 4, 255], __th_115);
    let __th_117 = cons(vec![sym("bcond"), "le", ".Lr5a_vh0b"], __th_116);
    let __th_118 = cons(vec![sym("movz"), 4, 255, 0], __th_117);
    let __th_119 = cons(vec![sym("lbl"), ".Lr5a_vh0b"], __th_118);
    let __th_120 = cons(vec![sym("str-b"), 4, 1, 0], __th_119);
    let __th_121 = cons(vec![sym("ldr-b"), 4, 1, 1], __th_120);
    let __th_122 = cons(vec![sym("add-r"), 4, 4, 9], __th_121);
    let __th_123 = cons(vec![sym("cmp-i"), 4, 0], __th_122);
    let __th_124 = cons(vec![sym("bcond"), "ge", ".Lr5a_vh1a"], __th_123);
    let __th_125 = cons(vec![sym("movz"), 4, 0, 0], __th_124);
    let __th_126 = cons(vec![sym("lbl"), ".Lr5a_vh1a"], __th_125);
    let __th_127 = cons(vec![sym("cmp-i"), 4, 255], __th_126);
    let __th_128 = cons(vec![sym("bcond"), "le", ".Lr5a_vh1b"], __th_127);
    let __th_129 = cons(vec![sym("movz"), 4, 255, 0], __th_128);
    let __th_130 = cons(vec![sym("lbl"), ".Lr5a_vh1b"], __th_129);
    let __th_131 = cons(vec![sym("str-b"), 4, 1, 1], __th_130);
    let __th_132 = cons(vec![sym("ldr-b"), 4, 1, 2], __th_131);
    let __th_133 = cons(vec![sym("add-r"), 4, 4, 10], __th_132);
    let __th_134 = cons(vec![sym("cmp-i"), 4, 0], __th_133);
    let __th_135 = cons(vec![sym("bcond"), "ge", ".Lr5a_vh2a"], __th_134);
    let __th_136 = cons(vec![sym("movz"), 4, 0, 0], __th_135);
    let __th_137 = cons(vec![sym("lbl"), ".Lr5a_vh2a"], __th_136);
    let __th_138 = cons(vec![sym("cmp-i"), 4, 255], __th_137);
    let __th_139 = cons(vec![sym("bcond"), "le", ".Lr5a_vh2b"], __th_138);
    let __th_140 = cons(vec![sym("movz"), 4, 255, 0], __th_139);
    let __th_141 = cons(vec![sym("lbl"), ".Lr5a_vh2b"], __th_140);
    let __th_142 = cons(vec![sym("str-b"), 4, 1, 2], __th_141);
    let __th_143 = cons(vec![sym("ldr-b"), 4, 1, 3], __th_142);
    let __th_144 = cons(vec![sym("add-r"), 4, 4, 11], __th_143);
    let __th_145 = cons(vec![sym("cmp-i"), 4, 0], __th_144);
    let __th_146 = cons(vec![sym("bcond"), "ge", ".Lr5a_vh3a"], __th_145);
    let __th_147 = cons(vec![sym("movz"), 4, 0, 0], __th_146);
    let __th_148 = cons(vec![sym("lbl"), ".Lr5a_vh3a"], __th_147);
    let __th_149 = cons(vec![sym("cmp-i"), 4, 255], __th_148);
    let __th_150 = cons(vec![sym("bcond"), "le", ".Lr5a_vh3b"], __th_149);
    let __th_151 = cons(vec![sym("movz"), 4, 255, 0], __th_150);
    let __th_152 = cons(vec![sym("lbl"), ".Lr5a_vh3b"], __th_151);
    let __th_153 = cons(vec![sym("str-b"), 4, 1, 3], __th_152);
    let __th_154 = cons(vec![sym("add-r"), 1, 1, 2], __th_153);
    let __th_155 = cons(vec![sym("add-i"), 5, 5, 1], __th_154);
    let __th_156 = cons(vec![sym("cmp-i"), 5, 4], __th_155);
    let __th_157 = cons(vec![sym("bcond"), "lo", ".Lr5a_vi_h"], __th_156);
    let __th_158 = cons(vec![sym("add-i"), 31, 31, 64], __th_157);
    cons(vec![sym("ret")], __th_158)
}

/// Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`.
// local
fn xa_r5a_vp8_pred_sq(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_psq"], __th_1);
    let __th_3 = cons(vec![sym("cbnz"), 0, ".Lr5a_ps_nv"], __th_2);
    let __th_4 = cons(vec![sym("orr-r"), 6, 4, 5], __th_3);
    let __th_5 = cons(vec![sym("cbnz"), 6, ".Lr5a_ps_dcs"], __th_4);
    let __th_6 = cons(vec![sym("movz"), 0, 128, 0], __th_5);
    let __th_7 = cons(vec![sym("b"), ".Lr5a_ps_fill"], __th_6);
    let __th_8 = cons(vec![sym("lbl"), ".Lr5a_ps_dcs"], __th_7);
    let __th_9 = cons(vec![sym("movz"), 0, 0, 0], __th_8);
    let __th_10 = cons(vec![sym("cbz"), 4, ".Lr5a_ps_dcl"], __th_9);
    let __th_11 = cons(vec![sym("sub-r"), 6, 1, 2], __th_10);
    let __th_12 = cons(vec![sym("movz"), 7, 0, 0], __th_11);
    let __th_13 = cons(vec![sym("lbl"), ".Lr5a_ps_dct"], __th_12);
    let __th_14 = cons(vec![sym("ldr-rb"), 8, 6, 7, 0], __th_13);
    let __th_15 = cons(vec![sym("add-r"), 0, 0, 8], __th_14);
    let __th_16 = cons(vec![sym("add-i"), 7, 7, 1], __th_15);
    let __th_17 = cons(vec![sym("cmp-r"), 7, 3], __th_16);
    let __th_18 = cons(vec![sym("bcond"), "lo", ".Lr5a_ps_dct"], __th_17);
    let __th_19 = cons(vec![sym("lbl"), ".Lr5a_ps_dcl"], __th_18);
    let __th_20 = cons(vec![sym("cbz"), 5, ".Lr5a_ps_dcd"], __th_19);
    let __th_21 = cons(vec![sym("sub-i"), 6, 1, 1], __th_20);
    let __th_22 = cons(vec![sym("movz"), 7, 0, 0], __th_21);
    let __th_23 = cons(vec![sym("lbl"), ".Lr5a_ps_dclp"], __th_22);
    let __th_24 = cons(vec![sym("ldr-b"), 8, 6, 0], __th_23);
    let __th_25 = cons(vec![sym("add-r"), 0, 0, 8], __th_24);
    let __th_26 = cons(vec![sym("add-r"), 6, 6, 2], __th_25);
    let __th_27 = cons(vec![sym("add-i"), 7, 7, 1], __th_26);
    let __th_28 = cons(vec![sym("cmp-r"), 7, 3], __th_27);
    let __th_29 = cons(vec![sym("bcond"), "lo", ".Lr5a_ps_dclp"], __th_28);
    let __th_30 = cons(vec![sym("lbl"), ".Lr5a_ps_dcd"], __th_29);
    let __th_31 = cons(vec![sym("and-r"), 6, 4, 5], __th_30);
    let __th_32 = cons(vec![sym("cbz"), 6, ".Lr5a_ps_dco"], __th_31);
    let __th_33 = cons(vec![sym("add-r"), 0, 0, 3], __th_32);
    let __th_34 = cons(vec![sym("movz"), 6, 4, 0], __th_33);
    let __th_35 = cons(vec![sym("cmp-i"), 3, 16], __th_34);
    let __th_36 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_35);
    let __th_37 = cons(vec![sym("movz"), 6, 5, 0], __th_36);
    let __th_38 = cons(vec![sym("b"), ".Lr5a_ps_sh"], __th_37);
    let __th_39 = cons(vec![sym("lbl"), ".Lr5a_ps_dco"], __th_38);
    let __th_40 = cons(vec![sym("ubfm"), 7, 3, 1, 63], __th_39);
    let __th_41 = cons(vec![sym("add-r"), 0, 0, 7], __th_40);
    let __th_42 = cons(vec![sym("movz"), 6, 3, 0], __th_41);
    let __th_43 = cons(vec![sym("cmp-i"), 3, 16], __th_42);
    let __th_44 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_sh"], __th_43);
    let __th_45 = cons(vec![sym("movz"), 6, 4, 0], __th_44);
    let __th_46 = cons(vec![sym("lbl"), ".Lr5a_ps_sh"], __th_45);
    let __th_47 = cons(vec![sym("lsrv"), 0, 0, 6], __th_46);
    let __th_48 = cons(vec![sym("lbl"), ".Lr5a_ps_fill"], __th_47);
    let __th_49 = cons(vec![sym("ubfm"), 0, 0, 0, 7], __th_48);
    let __th_50 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 8], __th_49);
    let __th_51 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 16], __th_50);
    let __th_52 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 32], __th_51);
    let __th_53 = cons(vec![sym("mov-rr"), 6, 1], __th_52);
    let __th_54 = cons(vec![sym("mov-rr"), 7, 3], __th_53);
    let __th_55 = cons(vec![sym("cmp-i"), 3, 16], __th_54);
    let __th_56 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_f8"], __th_55);
    let __th_57 = cons(vec![sym("lbl"), ".Lr5a_ps_f16"], __th_56);
    let __th_58 = cons(vec![sym("str-x"), 0, 6, 0], __th_57);
    let __th_59 = cons(vec![sym("str-x"), 0, 6, 8], __th_58);
    let __th_60 = cons(vec![sym("add-r"), 6, 6, 2], __th_59);
    let __th_61 = cons(vec![sym("sub-i"), 7, 7, 1], __th_60);
    let __th_62 = cons(vec![sym("cbnz"), 7, ".Lr5a_ps_f16"], __th_61);
    let __th_63 = cons(vec![sym("ret")], __th_62);
    let __th_64 = cons(vec![sym("lbl"), ".Lr5a_ps_f8"], __th_63);
    let __th_65 = cons(vec![sym("str-x"), 0, 6, 0], __th_64);
    let __th_66 = cons(vec![sym("add-r"), 6, 6, 2], __th_65);
    let __th_67 = cons(vec![sym("sub-i"), 7, 7, 1], __th_66);
    let __th_68 = cons(vec![sym("cbnz"), 7, ".Lr5a_ps_f8"], __th_67);
    let __th_69 = cons(vec![sym("ret")], __th_68);
    let __th_70 = cons(vec![sym("lbl"), ".Lr5a_ps_nv"], __th_69);
    let __th_71 = cons(vec![sym("cmp-i"), 0, 2], __th_70);
    let __th_72 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_nh"], __th_71);
    let __th_73 = cons(vec![sym("cbnz"), 4, ".Lr5a_ps_vt"], __th_72);
    let __th_74 = cons(vec![sym("movz"), 0, 127, 0], __th_73);
    let __th_75 = cons(vec![sym("b"), ".Lr5a_ps_fill"], __th_74);
    let __th_76 = cons(vec![sym("lbl"), ".Lr5a_ps_vt"], __th_75);
    let __th_77 = cons(vec![sym("sub-r"), 8, 1, 2], __th_76);
    let __th_78 = cons(vec![sym("mov-rr"), 6, 1], __th_77);
    let __th_79 = cons(vec![sym("mov-rr"), 7, 3], __th_78);
    let __th_80 = cons(vec![sym("cmp-i"), 3, 16], __th_79);
    let __th_81 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_v8"], __th_80);
    let __th_82 = cons(vec![sym("ldr-q"), 0, 8, 0], __th_81);
    let __th_83 = cons(vec![sym("lbl"), ".Lr5a_ps_v16"], __th_82);
    let __th_84 = cons(vec![sym("str-q"), 0, 6, 0], __th_83);
    let __th_85 = cons(vec![sym("add-r"), 6, 6, 2], __th_84);
    let __th_86 = cons(vec![sym("sub-i"), 7, 7, 1], __th_85);
    let __th_87 = cons(vec![sym("cbnz"), 7, ".Lr5a_ps_v16"], __th_86);
    let __th_88 = cons(vec![sym("ret")], __th_87);
    let __th_89 = cons(vec![sym("lbl"), ".Lr5a_ps_v8"], __th_88);
    let __th_90 = cons(vec![sym("ldr-x"), 0, 8, 0], __th_89);
    let __th_91 = cons(vec![sym("lbl"), ".Lr5a_ps_v8l"], __th_90);
    let __th_92 = cons(vec![sym("str-x"), 0, 6, 0], __th_91);
    let __th_93 = cons(vec![sym("add-r"), 6, 6, 2], __th_92);
    let __th_94 = cons(vec![sym("sub-i"), 7, 7, 1], __th_93);
    let __th_95 = cons(vec![sym("cbnz"), 7, ".Lr5a_ps_v8l"], __th_94);
    let __th_96 = cons(vec![sym("ret")], __th_95);
    let __th_97 = cons(vec![sym("lbl"), ".Lr5a_ps_nh"], __th_96);
    let __th_98 = cons(vec![sym("cmp-i"), 0, 3], __th_97);
    let __th_99 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_tm"], __th_98);
    let __th_100 = cons(vec![sym("cbnz"), 5, ".Lr5a_ps_hl"], __th_99);
    let __th_101 = cons(vec![sym("movz"), 0, 129, 0], __th_100);
    let __th_102 = cons(vec![sym("b"), ".Lr5a_ps_fill"], __th_101);
    let __th_103 = cons(vec![sym("lbl"), ".Lr5a_ps_hl"], __th_102);
    let __th_104 = cons(vec![sym("mov-rr"), 6, 1], __th_103);
    let __th_105 = cons(vec![sym("mov-rr"), 7, 3], __th_104);
    let __th_106 = cons(vec![sym("lbl"), ".Lr5a_ps_hlp"], __th_105);
    let __th_107 = cons(vec![sym("sub-i"), 8, 6, 1], __th_106);
    let __th_108 = cons(vec![sym("ldr-b"), 0, 8, 0], __th_107);
    let __th_109 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 8], __th_108);
    let __th_110 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 16], __th_109);
    let __th_111 = cons(vec![sym("orr-r-lsl"), 0, 0, 0, 32], __th_110);
    let __th_112 = cons(vec![sym("str-x"), 0, 6, 0], __th_111);
    let __th_113 = cons(vec![sym("cmp-i"), 3, 16], __th_112);
    let __th_114 = cons(vec![sym("bcond"), "ne", ".Lr5a_ps_hn"], __th_113);
    let __th_115 = cons(vec![sym("str-x"), 0, 6, 8], __th_114);
    let __th_116 = cons(vec![sym("lbl"), ".Lr5a_ps_hn"], __th_115);
    let __th_117 = cons(vec![sym("add-r"), 6, 6, 2], __th_116);
    let __th_118 = cons(vec![sym("sub-i"), 7, 7, 1], __th_117);
    let __th_119 = cons(vec![sym("cbnz"), 7, ".Lr5a_ps_hlp"], __th_118);
    let __th_120 = cons(vec![sym("ret")], __th_119);
    let __th_121 = cons(vec![sym("lbl"), ".Lr5a_ps_tm"], __th_120);
    let __th_122 = cons(vec![sym("movz"), 9, 127, 0], __th_121);
    let __th_123 = cons(vec![sym("cbz"), 4, ".Lr5a_ps_tlok"], __th_122);
    let __th_124 = cons(vec![sym("movz"), 9, 129, 0], __th_123);
    let __th_125 = cons(vec![sym("cbz"), 5, ".Lr5a_ps_tlok"], __th_124);
    let __th_126 = cons(vec![sym("sub-r"), 8, 1, 2], __th_125);
    let __th_127 = cons(vec![sym("sub-i"), 8, 8, 1], __th_126);
    let __th_128 = cons(vec![sym("ldr-b"), 9, 8, 0], __th_127);
    let __th_129 = cons(vec![sym("lbl"), ".Lr5a_ps_tlok"], __th_128);
    let __th_130 = cons(vec![sym("sub-r"), 10, 1, 2], __th_129);
    let __th_131 = cons(vec![sym("mov-rr"), 6, 1], __th_130);
    let __th_132 = cons(vec![sym("movz"), 7, 0, 0], __th_131);
    let __th_133 = cons(vec![sym("lbl"), ".Lr5a_ps_tmr"], __th_132);
    let __th_134 = cons(vec![sym("movz"), 11, 129, 0], __th_133);
    let __th_135 = cons(vec![sym("cbz"), 5, ".Lr5a_ps_tml"], __th_134);
    let __th_136 = cons(vec![sym("sub-i"), 8, 6, 1], __th_135);
    let __th_137 = cons(vec![sym("ldr-b"), 11, 8, 0], __th_136);
    let __th_138 = cons(vec![sym("lbl"), ".Lr5a_ps_tml"], __th_137);
    let __th_139 = cons(vec![sym("sub-r"), 11, 11, 9], __th_138);
    let __th_140 = cons(vec![sym("movz"), 12, 0, 0], __th_139);
    let __th_141 = cons(vec![sym("lbl"), ".Lr5a_ps_tmc"], __th_140);
    let __th_142 = cons(vec![sym("movz"), 13, 127, 0], __th_141);
    let __th_143 = cons(vec![sym("cbz"), 4, ".Lr5a_ps_tmt"], __th_142);
    let __th_144 = cons(vec![sym("ldr-rb"), 13, 10, 12, 0], __th_143);
    let __th_145 = cons(vec![sym("lbl"), ".Lr5a_ps_tmt"], __th_144);
    let __th_146 = cons(vec![sym("add-r"), 13, 13, 11], __th_145);
    let __th_147 = cons(vec![sym("cmp-i"), 13, 0], __th_146);
    let __th_148 = cons(vec![sym("bcond"), "ge", ".Lr5a_ps_tc0"], __th_147);
    let __th_149 = cons(vec![sym("movz"), 13, 0, 0], __th_148);
    let __th_150 = cons(vec![sym("lbl"), ".Lr5a_ps_tc0"], __th_149);
    let __th_151 = cons(vec![sym("cmp-i"), 13, 255], __th_150);
    let __th_152 = cons(vec![sym("bcond"), "le", ".Lr5a_ps_tc1"], __th_151);
    let __th_153 = cons(vec![sym("movz"), 13, 255, 0], __th_152);
    let __th_154 = cons(vec![sym("lbl"), ".Lr5a_ps_tc1"], __th_153);
    let __th_155 = cons(vec![sym("str-rb"), 13, 6, 12, 0], __th_154);
    let __th_156 = cons(vec![sym("add-i"), 12, 12, 1], __th_155);
    let __th_157 = cons(vec![sym("cmp-r"), 12, 3], __th_156);
    let __th_158 = cons(vec![sym("bcond"), "lo", ".Lr5a_ps_tmc"], __th_157);
    let __th_159 = cons(vec![sym("add-r"), 6, 6, 2], __th_158);
    let __th_160 = cons(vec![sym("add-i"), 7, 7, 1], __th_159);
    let __th_161 = cons(vec![sym("cmp-r"), 7, 3], __th_160);
    let __th_162 = cons(vec![sym("bcond"), "lo", ".Lr5a_ps_tmr"], __th_161);
    cons(vec![sym("ret")], __th_162)
}

/// Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred.
// local
fn xa_r5a_p4_strow(r0: Val, r1: Val, r2: Val, r3: Val, row: Val, acc: Val) -> Val {
    let a1 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("orr-r-lsl"), 15, r0, r1, 8], __th_1);
        let __th_3 = cons(vec![sym("orr-r-lsl"), 15, 15, r2, 16], __th_2);
        cons(vec![sym("orr-r-lsl"), 15, 15, r3, 24], __th_3)
    };
    if (row == 0) {
        cons(vec![sym("str-w"), 15, 1, 0], a1)
    } else {
        cons(vec![sym("str-w"), 15, 1, 0], cons(vec![sym("add-r"), 1, 1, 2], a1))
    }
}

/// Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
fn xa_r5a_p4_a2(rd: Val, i: Val, j: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("ldr-b"), rd, 31, i], __th_1);
    let __th_3 = cons(vec![sym("ldr-b"), 14, 31, j], __th_2);
    let __th_4 = cons(vec![sym("add-r"), rd, rd, 14], __th_3);
    let __th_5 = cons(vec![sym("add-i"), rd, rd, 1], __th_4);
    cons(vec![sym("ubfm"), rd, rd, 1, 63], __th_5)
}

/// Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
// local
fn xa_r5a_p4_a3(rd: Val, i: Val, j: Val, k: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("ldr-b"), rd, 31, i], __th_1);
    let __th_3 = cons(vec![sym("ldr-b"), 14, 31, j], __th_2);
    let __th_4 = cons(vec![sym("ldr-b"), 15, 31, k], __th_3);
    let __th_5 = cons(vec![sym("add-r-lsl"), rd, rd, 14, 1], __th_4);
    let __th_6 = cons(vec![sym("add-r"), rd, rd, 15], __th_5);
    let __th_7 = cons(vec![sym("add-i"), rd, rd, 2], __th_6);
    cons(vec![sym("ubfm"), rd, rd, 2, 63], __th_7)
}

/// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4!
// local
fn xa_r5a_vp8_pred4x4_a(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_p4"], __th_1);
    let __th_3 = cons(vec![sym("sub-i"), 31, 31, 32], __th_2);
    let __th_4 = cons(vec![sym("ubfm"), 4, 3, 1, 1], __th_3);
    let __th_5 = cons(vec![sym("cbnz"), 4, ".Lr5a_p4_hl"], __th_4);
    let __th_6 = cons(vec![sym("movz"), 4, 33153, 0], __th_5);
    let __th_7 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_6);
    let __th_8 = cons(vec![sym("str-w"), 4, 31, 0], __th_7);
    let __th_9 = cons(vec![sym("b"), ".Lr5a_p4_td"], __th_8);
    let __th_10 = cons(vec![sym("lbl"), ".Lr5a_p4_hl"], __th_9);
    let __th_11 = cons(vec![sym("sub-i"), 5, 1, 1], __th_10);
    let __th_12 = cons(vec![sym("ldr-b"), 6, 5, 0], __th_11);
    let __th_13 = cons(vec![sym("str-b"), 6, 31, 3], __th_12);
    let __th_14 = cons(vec![sym("add-r"), 5, 5, 2], __th_13);
    let __th_15 = cons(vec![sym("ldr-b"), 6, 5, 0], __th_14);
    let __th_16 = cons(vec![sym("str-b"), 6, 31, 2], __th_15);
    let __th_17 = cons(vec![sym("add-r"), 5, 5, 2], __th_16);
    let __th_18 = cons(vec![sym("ldr-b"), 6, 5, 0], __th_17);
    let __th_19 = cons(vec![sym("str-b"), 6, 31, 1], __th_18);
    let __th_20 = cons(vec![sym("add-r"), 5, 5, 2], __th_19);
    let __th_21 = cons(vec![sym("ldr-b"), 6, 5, 0], __th_20);
    let __th_22 = cons(vec![sym("str-b"), 6, 31, 0], __th_21);
    let __th_23 = cons(vec![sym("lbl"), ".Lr5a_p4_td"], __th_22);
    let __th_24 = cons(vec![sym("ubfm"), 4, 3, 0, 0], __th_23);
    let __th_25 = cons(vec![sym("cbnz"), 4, ".Lr5a_p4_ht"], __th_24);
    let __th_26 = cons(vec![sym("movz"), 4, 127, 0], __th_25);
    let __th_27 = cons(vec![sym("str-b"), 4, 31, 4], __th_26);
    let __th_28 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_27);
    let __th_29 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_28);
    let __th_30 = cons(vec![sym("stur-w"), 4, 31, 5], __th_29);
    let __th_31 = cons(vec![sym("stur-w"), 4, 31, 9], __th_30);
    let __th_32 = cons(vec![sym("b"), ".Lr5a_p4_go"], __th_31);
    let __th_33 = cons(vec![sym("lbl"), ".Lr5a_p4_ht"], __th_32);
    let __th_34 = cons(vec![sym("sub-r"), 5, 1, 2], __th_33);
    let __th_35 = cons(vec![sym("ldr-w"), 6, 5, 0], __th_34);
    let __th_36 = cons(vec![sym("stur-w"), 6, 31, 5], __th_35);
    let __th_37 = cons(vec![sym("movz"), 6, 129, 0], __th_36);
    let __th_38 = cons(vec![sym("ubfm"), 4, 3, 1, 1], __th_37);
    let __th_39 = cons(vec![sym("cbz"), 4, ".Lr5a_p4_ast"], __th_38);
    let __th_40 = cons(vec![sym("sub-i"), 7, 5, 1], __th_39);
    let __th_41 = cons(vec![sym("ldr-b"), 6, 7, 0], __th_40);
    let __th_42 = cons(vec![sym("lbl"), ".Lr5a_p4_ast"], __th_41);
    let __th_43 = cons(vec![sym("str-b"), 6, 31, 4], __th_42);
    let __th_44 = cons(vec![sym("ubfm"), 4, 3, 2, 2], __th_43);
    let __th_45 = cons(vec![sym("cbnz"), 4, ".Lr5a_p4_tr0"], __th_44);
    let __th_46 = cons(vec![sym("ubfm"), 4, 3, 3, 3], __th_45);
    let __th_47 = cons(vec![sym("cbnz"), 4, ".Lr5a_p4_tr1"], __th_46);
    let __th_48 = cons(vec![sym("movz"), 6, 127, 0], __th_47);
    let __th_49 = cons(vec![sym("orr-r-lsl"), 6, 6, 6, 8], __th_48);
    let __th_50 = cons(vec![sym("orr-r-lsl"), 6, 6, 6, 16], __th_49);
    let __th_51 = cons(vec![sym("stur-w"), 6, 31, 9], __th_50);
    let __th_52 = cons(vec![sym("b"), ".Lr5a_p4_go"], __th_51);
    let __th_53 = cons(vec![sym("lbl"), ".Lr5a_p4_tr1"], __th_52);
    let __th_54 = cons(vec![sym("ubfm"), 6, 3, 5, 6], __th_53);
    let __th_55 = cons(vec![sym("ubfm"), 6, 6, 62, 61], __th_54);
    let __th_56 = cons(vec![sym("mul"), 6, 6, 2], __th_55);
    let __th_57 = cons(vec![sym("sub-r"), 5, 5, 6], __th_56);
    let __th_58 = cons(vec![sym("ubfm"), 4, 3, 4, 4], __th_57);
    let __th_59 = cons(vec![sym("cbnz"), 4, ".Lr5a_p4_tr0"], __th_58);
    let __th_60 = cons(vec![sym("ldr-b"), 6, 5, 3], __th_59);
    let __th_61 = cons(vec![sym("orr-r-lsl"), 6, 6, 6, 8], __th_60);
    let __th_62 = cons(vec![sym("orr-r-lsl"), 6, 6, 6, 16], __th_61);
    let __th_63 = cons(vec![sym("stur-w"), 6, 31, 9], __th_62);
    let __th_64 = cons(vec![sym("b"), ".Lr5a_p4_go"], __th_63);
    let __th_65 = cons(vec![sym("lbl"), ".Lr5a_p4_tr0"], __th_64);
    let __th_66 = cons(vec![sym("ldr-w"), 6, 5, 4], __th_65);
    let __th_67 = cons(vec![sym("stur-w"), 6, 31, 9], __th_66);
    let __th_68 = cons(vec![sym("lbl"), ".Lr5a_p4_go"], __th_67);
    let __th_69 = cons(vec![sym("cbnz"), 0, ".Lr5a_p4_m1"], __th_68);
    let __th_70 = cons(vec![sym("ldr-b"), 4, 31, 0], __th_69);
    let __th_71 = cons(vec![sym("ldr-b"), 5, 31, 1], __th_70);
    let __th_72 = cons(vec![sym("add-r"), 4, 4, 5], __th_71);
    let __th_73 = cons(vec![sym("ldr-b"), 5, 31, 2], __th_72);
    let __th_74 = cons(vec![sym("add-r"), 4, 4, 5], __th_73);
    let __th_75 = cons(vec![sym("ldr-b"), 5, 31, 3], __th_74);
    let __th_76 = cons(vec![sym("add-r"), 4, 4, 5], __th_75);
    let __th_77 = cons(vec![sym("ldr-b"), 5, 31, 5], __th_76);
    let __th_78 = cons(vec![sym("add-r"), 4, 4, 5], __th_77);
    let __th_79 = cons(vec![sym("ldr-b"), 5, 31, 6], __th_78);
    let __th_80 = cons(vec![sym("add-r"), 4, 4, 5], __th_79);
    let __th_81 = cons(vec![sym("ldr-b"), 5, 31, 7], __th_80);
    let __th_82 = cons(vec![sym("add-r"), 4, 4, 5], __th_81);
    let __th_83 = cons(vec![sym("ldr-b"), 5, 31, 8], __th_82);
    let __th_84 = cons(vec![sym("add-r"), 4, 4, 5], __th_83);
    let __th_85 = cons(vec![sym("add-i"), 4, 4, 4], __th_84);
    let __th_86 = cons(vec![sym("ubfm"), 4, 4, 3, 63], __th_85);
    let __th_87 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_86);
    let __th_88 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_87);
    let __th_89 = cons(vec![sym("str-w"), 4, 1, 0], __th_88);
    let __th_90 = cons(vec![sym("add-r"), 1, 1, 2], __th_89);
    let __th_91 = cons(vec![sym("str-w"), 4, 1, 0], __th_90);
    let __th_92 = cons(vec![sym("add-r"), 1, 1, 2], __th_91);
    let __th_93 = cons(vec![sym("str-w"), 4, 1, 0], __th_92);
    let __th_94 = cons(vec![sym("add-r"), 1, 1, 2], __th_93);
    let __th_95 = cons(vec![sym("str-w"), 4, 1, 0], __th_94);
    let __th_96 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_95);
    let __th_97 = cons(vec![sym("lbl"), ".Lr5a_p4_m1"], __th_96);
    let __th_98 = cons(vec![sym("cmp-i"), 0, 1], __th_97);
    let __th_99 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m2"], __th_98);
    let __th_100 = cons(vec![sym("ldr-b"), 4, 31, 4], __th_99);
    let __th_101 = cons(vec![sym("movz"), 5, 0, 0], __th_100);
    let __th_102 = cons(vec![sym("lbl"), ".Lr5a_p4_tmr"], __th_101);
    let __th_103 = cons(vec![sym("movz"), 6, 3, 0], __th_102);
    let __th_104 = cons(vec![sym("sub-r"), 6, 6, 5], __th_103);
    let __th_105 = cons(vec![sym("add-i"), 7, 31, 0], __th_104);
    let __th_106 = cons(vec![sym("ldr-rb"), 6, 7, 6, 0], __th_105);
    let __th_107 = cons(vec![sym("sub-r"), 6, 6, 4], __th_106);
    let __th_108 = cons(vec![sym("movz"), 8, 0, 0], __th_107);
    let __th_109 = cons(vec![sym("lbl"), ".Lr5a_p4_tmc"], __th_108);
    let __th_110 = cons(vec![sym("add-i"), 7, 31, 5], __th_109);
    let __th_111 = cons(vec![sym("ldr-rb"), 9, 7, 8, 0], __th_110);
    let __th_112 = cons(vec![sym("add-r"), 9, 9, 6], __th_111);
    let __th_113 = cons(vec![sym("cmp-i"), 9, 0], __th_112);
    let __th_114 = cons(vec![sym("bcond"), "ge", ".Lr5a_p4_t0"], __th_113);
    let __th_115 = cons(vec![sym("movz"), 9, 0, 0], __th_114);
    let __th_116 = cons(vec![sym("lbl"), ".Lr5a_p4_t0"], __th_115);
    let __th_117 = cons(vec![sym("cmp-i"), 9, 255], __th_116);
    let __th_118 = cons(vec![sym("bcond"), "le", ".Lr5a_p4_t1"], __th_117);
    let __th_119 = cons(vec![sym("movz"), 9, 255, 0], __th_118);
    let __th_120 = cons(vec![sym("lbl"), ".Lr5a_p4_t1"], __th_119);
    let __th_121 = cons(vec![sym("str-rb"), 9, 1, 8, 0], __th_120);
    let __th_122 = cons(vec![sym("add-i"), 8, 8, 1], __th_121);
    let __th_123 = cons(vec![sym("cmp-i"), 8, 4], __th_122);
    let __th_124 = cons(vec![sym("bcond"), "lo", ".Lr5a_p4_tmc"], __th_123);
    let __th_125 = cons(vec![sym("add-r"), 1, 1, 2], __th_124);
    let __th_126 = cons(vec![sym("add-i"), 5, 5, 1], __th_125);
    let __th_127 = cons(vec![sym("cmp-i"), 5, 4], __th_126);
    let __th_128 = cons(vec![sym("bcond"), "lo", ".Lr5a_p4_tmr"], __th_127);
    let __th_129 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_128);
    let __th_130 = cons(vec![sym("lbl"), ".Lr5a_p4_m2"], __th_129);
    let __th_131 = cons(vec![sym("cmp-i"), 0, 2], __th_130);
    let __th_132 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m3"], __th_131);
    let __th_133 = xa_r5a_p4_a3(4, 4, 5, 6, __th_132);
    let __th_134 = xa_r5a_p4_a3(5, 5, 6, 7, __th_133);
    let __th_135 = xa_r5a_p4_a3(6, 6, 7, 8, __th_134);
    let __th_136 = xa_r5a_p4_a3(7, 7, 8, 9, __th_135);
    let __th_137 = cons(vec![sym("orr-r-lsl"), 4, 4, 5, 8], __th_136);
    let __th_138 = cons(vec![sym("orr-r-lsl"), 4, 4, 6, 16], __th_137);
    let __th_139 = cons(vec![sym("orr-r-lsl"), 4, 4, 7, 24], __th_138);
    let __th_140 = cons(vec![sym("str-w"), 4, 1, 0], __th_139);
    let __th_141 = cons(vec![sym("add-r"), 1, 1, 2], __th_140);
    let __th_142 = cons(vec![sym("str-w"), 4, 1, 0], __th_141);
    let __th_143 = cons(vec![sym("add-r"), 1, 1, 2], __th_142);
    let __th_144 = cons(vec![sym("str-w"), 4, 1, 0], __th_143);
    let __th_145 = cons(vec![sym("add-r"), 1, 1, 2], __th_144);
    let __th_146 = cons(vec![sym("str-w"), 4, 1, 0], __th_145);
    let __th_147 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_146);
    let __th_148 = cons(vec![sym("lbl"), ".Lr5a_p4_m3"], __th_147);
    let __th_149 = cons(vec![sym("cmp-i"), 0, 3], __th_148);
    let __th_150 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m4"], __th_149);
    let __th_151 = xa_r5a_p4_a3(4, 4, 3, 2, __th_150);
    let __th_152 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_151);
    let __th_153 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_152);
    let __th_154 = cons(vec![sym("str-w"), 4, 1, 0], __th_153);
    let __th_155 = xa_r5a_p4_a3(4, 3, 2, 1, __th_154);
    let __th_156 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_155);
    let __th_157 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_156);
    let __th_158 = cons(vec![sym("add-r"), 1, 1, 2], __th_157);
    let __th_159 = cons(vec![sym("str-w"), 4, 1, 0], __th_158);
    let __th_160 = xa_r5a_p4_a3(4, 2, 1, 0, __th_159);
    let __th_161 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_160);
    let __th_162 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_161);
    let __th_163 = cons(vec![sym("add-r"), 1, 1, 2], __th_162);
    let __th_164 = cons(vec![sym("str-w"), 4, 1, 0], __th_163);
    let __th_165 = xa_r5a_p4_a3(4, 1, 0, 0, __th_164);
    let __th_166 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 8], __th_165);
    let __th_167 = cons(vec![sym("orr-r-lsl"), 4, 4, 4, 16], __th_166);
    let __th_168 = cons(vec![sym("add-r"), 1, 1, 2], __th_167);
    let __th_169 = cons(vec![sym("str-w"), 4, 1, 0], __th_168);
    let __th_170 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_169);
    let __th_171 = cons(vec![sym("lbl"), ".Lr5a_p4_m4"], __th_170);
    let __th_172 = cons(vec![sym("cmp-i"), 0, 4], __th_171);
    let __th_173 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m5"], __th_172);
    let __th_174 = xa_r5a_p4_a3(4, 0, 1, 2, __th_173);
    let __th_175 = xa_r5a_p4_a3(5, 1, 2, 3, __th_174);
    let __th_176 = xa_r5a_p4_a3(6, 2, 3, 4, __th_175);
    let __th_177 = xa_r5a_p4_a3(7, 3, 4, 5, __th_176);
    let __th_178 = xa_r5a_p4_a3(8, 4, 5, 6, __th_177);
    let __th_179 = xa_r5a_p4_a3(9, 5, 6, 7, __th_178);
    let __th_180 = xa_r5a_p4_a3(10, 6, 7, 8, __th_179);
    let __th_181 = xa_r5a_p4_strow(7, 8, 9, 10, 0, __th_180);
    let __th_182 = xa_r5a_p4_strow(6, 7, 8, 9, 1, __th_181);
    let __th_183 = xa_r5a_p4_strow(5, 6, 7, 8, 2, __th_182);
    let __th_184 = xa_r5a_p4_strow(4, 5, 6, 7, 3, __th_183);
    cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_184)
}

/// Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit!
// local
fn xa_r5a_vp8_pred4x4_b(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_p4_m5"], __th_1);
    let __th_3 = cons(vec![sym("cmp-i"), 0, 5], __th_2);
    let __th_4 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m6"], __th_3);
    let __th_5 = xa_r5a_p4_a2(4, 4, 5, __th_4);
    let __th_6 = xa_r5a_p4_a2(5, 5, 6, __th_5);
    let __th_7 = xa_r5a_p4_a2(6, 6, 7, __th_6);
    let __th_8 = xa_r5a_p4_a2(7, 7, 8, __th_7);
    let __th_9 = xa_r5a_p4_a3(8, 1, 2, 3, __th_8);
    let __th_10 = xa_r5a_p4_a3(9, 2, 3, 4, __th_9);
    let __th_11 = xa_r5a_p4_a3(10, 3, 4, 5, __th_10);
    let __th_12 = xa_r5a_p4_a3(11, 4, 5, 6, __th_11);
    let __th_13 = xa_r5a_p4_a3(12, 5, 6, 7, __th_12);
    let __th_14 = xa_r5a_p4_a3(13, 6, 7, 8, __th_13);
    let __th_15 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_14);
    let __th_16 = xa_r5a_p4_strow(10, 11, 12, 13, 1, __th_15);
    let __th_17 = xa_r5a_p4_strow(9, 4, 5, 6, 2, __th_16);
    let __th_18 = xa_r5a_p4_strow(8, 10, 11, 12, 3, __th_17);
    let __th_19 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_18);
    let __th_20 = cons(vec![sym("lbl"), ".Lr5a_p4_m6"], __th_19);
    let __th_21 = cons(vec![sym("cmp-i"), 0, 6], __th_20);
    let __th_22 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m7"], __th_21);
    let __th_23 = xa_r5a_p4_a3(4, 5, 6, 7, __th_22);
    let __th_24 = xa_r5a_p4_a3(5, 6, 7, 8, __th_23);
    let __th_25 = xa_r5a_p4_a3(6, 7, 8, 9, __th_24);
    let __th_26 = xa_r5a_p4_a3(7, 8, 9, 10, __th_25);
    let __th_27 = xa_r5a_p4_a3(8, 9, 10, 11, __th_26);
    let __th_28 = xa_r5a_p4_a3(9, 10, 11, 12, __th_27);
    let __th_29 = xa_r5a_p4_a3(10, 11, 12, 12, __th_28);
    let __th_30 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_29);
    let __th_31 = xa_r5a_p4_strow(5, 6, 7, 8, 1, __th_30);
    let __th_32 = xa_r5a_p4_strow(6, 7, 8, 9, 2, __th_31);
    let __th_33 = xa_r5a_p4_strow(7, 8, 9, 10, 3, __th_32);
    let __th_34 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_33);
    let __th_35 = cons(vec![sym("lbl"), ".Lr5a_p4_m7"], __th_34);
    let __th_36 = cons(vec![sym("cmp-i"), 0, 7], __th_35);
    let __th_37 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m8"], __th_36);
    let __th_38 = xa_r5a_p4_a2(4, 5, 6, __th_37);
    let __th_39 = xa_r5a_p4_a2(5, 6, 7, __th_38);
    let __th_40 = xa_r5a_p4_a2(6, 7, 8, __th_39);
    let __th_41 = xa_r5a_p4_a2(7, 8, 9, __th_40);
    let __th_42 = xa_r5a_p4_a3(8, 5, 6, 7, __th_41);
    let __th_43 = xa_r5a_p4_a3(9, 6, 7, 8, __th_42);
    let __th_44 = xa_r5a_p4_a3(10, 7, 8, 9, __th_43);
    let __th_45 = xa_r5a_p4_a3(11, 8, 9, 10, __th_44);
    let __th_46 = xa_r5a_p4_a3(12, 9, 10, 11, __th_45);
    let __th_47 = xa_r5a_p4_a3(13, 10, 11, 12, __th_46);
    let __th_48 = xa_r5a_p4_strow(4, 5, 6, 7, 0, __th_47);
    let __th_49 = xa_r5a_p4_strow(8, 9, 10, 11, 1, __th_48);
    let __th_50 = xa_r5a_p4_strow(5, 6, 7, 12, 2, __th_49);
    let __th_51 = xa_r5a_p4_strow(9, 10, 11, 13, 3, __th_50);
    let __th_52 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_51);
    let __th_53 = cons(vec![sym("lbl"), ".Lr5a_p4_m8"], __th_52);
    let __th_54 = cons(vec![sym("cmp-i"), 0, 8], __th_53);
    let __th_55 = cons(vec![sym("bcond"), "ne", ".Lr5a_p4_m9"], __th_54);
    let __th_56 = xa_r5a_p4_a2(4, 3, 4, __th_55);
    let __th_57 = xa_r5a_p4_a2(5, 2, 3, __th_56);
    let __th_58 = xa_r5a_p4_a2(6, 1, 2, __th_57);
    let __th_59 = xa_r5a_p4_a2(7, 0, 1, __th_58);
    let __th_60 = xa_r5a_p4_a3(8, 2, 3, 4, __th_59);
    let __th_61 = xa_r5a_p4_a3(9, 3, 4, 5, __th_60);
    let __th_62 = xa_r5a_p4_a3(10, 4, 5, 6, __th_61);
    let __th_63 = xa_r5a_p4_a3(11, 5, 6, 7, __th_62);
    let __th_64 = xa_r5a_p4_a3(12, 1, 2, 3, __th_63);
    let __th_65 = xa_r5a_p4_a3(13, 0, 1, 2, __th_64);
    let __th_66 = xa_r5a_p4_strow(4, 9, 10, 11, 0, __th_65);
    let __th_67 = xa_r5a_p4_strow(5, 8, 4, 9, 1, __th_66);
    let __th_68 = xa_r5a_p4_strow(6, 12, 5, 8, 2, __th_67);
    let __th_69 = xa_r5a_p4_strow(7, 13, 6, 12, 3, __th_68);
    let __th_70 = cons(vec![sym("b"), ".Lr5a_p4_dn"], __th_69);
    let __th_71 = cons(vec![sym("lbl"), ".Lr5a_p4_m9"], __th_70);
    let __th_72 = xa_r5a_p4_a2(4, 3, 2, __th_71);
    let __th_73 = xa_r5a_p4_a2(5, 2, 1, __th_72);
    let __th_74 = xa_r5a_p4_a2(6, 1, 0, __th_73);
    let __th_75 = xa_r5a_p4_a3(7, 3, 2, 1, __th_74);
    let __th_76 = xa_r5a_p4_a3(8, 2, 1, 0, __th_75);
    let __th_77 = xa_r5a_p4_a3(9, 1, 0, 0, __th_76);
    let __th_78 = cons(vec![sym("ldr-b"), 10, 31, 0], __th_77);
    let __th_79 = xa_r5a_p4_strow(4, 7, 5, 8, 0, __th_78);
    let __th_80 = xa_r5a_p4_strow(5, 8, 6, 9, 1, __th_79);
    let __th_81 = xa_r5a_p4_strow(6, 9, 10, 10, 2, __th_80);
    let __th_82 = xa_r5a_p4_strow(10, 10, 10, 10, 3, __th_81);
    let __th_83 = cons(vec![sym("lbl"), ".Lr5a_p4_dn"], __th_82);
    let __th_84 = cons(vec![sym("add-i"), 31, 31, 32], __th_83);
    cons(vec![sym("ret")], __th_84)
}

/// Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check!
// local
fn xa_r5a_vp8_wht(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("movz"), 9, 0, 0], __th_1);
    let __th_3 = cons(vec![sym("lbl"), ".Lr5a_vf_wv"], __th_2);
    let __th_4 = cons(vec![sym("add-i"), 6, 31, 160], __th_3);
    let __th_5 = cons(vec![sym("add-r-lsl"), 6, 6, 9, 1], __th_4);
    let __th_6 = cons(vec![sym("ldr-h"), 0, 6, 0], __th_5);
    let __th_7 = cons(vec![sym("sbfm"), 0, 0, 0, 15], __th_6);
    let __th_8 = cons(vec![sym("ldr-h"), 1, 6, 8], __th_7);
    let __th_9 = cons(vec![sym("sbfm"), 1, 1, 0, 15], __th_8);
    let __th_10 = cons(vec![sym("ldr-h"), 2, 6, 16], __th_9);
    let __th_11 = cons(vec![sym("sbfm"), 2, 2, 0, 15], __th_10);
    let __th_12 = cons(vec![sym("ldr-h"), 6, 6, 24], __th_11);
    let __th_13 = cons(vec![sym("sbfm"), 6, 6, 0, 15], __th_12);
    let __th_14 = cons(vec![sym("add-r"), 7, 0, 6], __th_13);
    let __th_15 = cons(vec![sym("sub-r"), 0, 0, 6], __th_14);
    let __th_16 = cons(vec![sym("add-r"), 8, 1, 2], __th_15);
    let __th_17 = cons(vec![sym("sub-r"), 10, 1, 2], __th_16);
    let __th_18 = cons(vec![sym("add-i"), 11, 31, 1024], __th_17);
    let __th_19 = cons(vec![sym("add-r-lsl"), 11, 11, 9, 2], __th_18);
    let __th_20 = cons(vec![sym("add-r"), 1, 7, 8], __th_19);
    let __th_21 = cons(vec![sym("str-w"), 1, 11, 0], __th_20);
    let __th_22 = cons(vec![sym("add-r"), 1, 0, 10], __th_21);
    let __th_23 = cons(vec![sym("str-w"), 1, 11, 16], __th_22);
    let __th_24 = cons(vec![sym("sub-r"), 1, 7, 8], __th_23);
    let __th_25 = cons(vec![sym("str-w"), 1, 11, 32], __th_24);
    let __th_26 = cons(vec![sym("sub-r"), 1, 0, 10], __th_25);
    let __th_27 = cons(vec![sym("str-w"), 1, 11, 48], __th_26);
    let __th_28 = cons(vec![sym("add-i"), 9, 9, 1], __th_27);
    let __th_29 = cons(vec![sym("cmp-i"), 9, 4], __th_28);
    let __th_30 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_wv"], __th_29);
    let __th_31 = cons(vec![sym("movz"), 9, 0, 0], __th_30);
    let __th_32 = cons(vec![sym("lbl"), ".Lr5a_vf_wh"], __th_31);
    let __th_33 = cons(vec![sym("add-i"), 11, 31, 1024], __th_32);
    let __th_34 = cons(vec![sym("add-r-lsl"), 11, 11, 9, 4], __th_33);
    let __th_35 = cons(vec![sym("ldr-w"), 0, 11, 0], __th_34);
    let __th_36 = cons(vec![sym("sbfm"), 0, 0, 0, 31], __th_35);
    let __th_37 = cons(vec![sym("add-i"), 0, 0, 3], __th_36);
    let __th_38 = cons(vec![sym("ldr-w"), 1, 11, 4], __th_37);
    let __th_39 = cons(vec![sym("sbfm"), 1, 1, 0, 31], __th_38);
    let __th_40 = cons(vec![sym("ldr-w"), 2, 11, 8], __th_39);
    let __th_41 = cons(vec![sym("sbfm"), 2, 2, 0, 31], __th_40);
    let __th_42 = cons(vec![sym("ldr-w"), 6, 11, 12], __th_41);
    let __th_43 = cons(vec![sym("sbfm"), 6, 6, 0, 31], __th_42);
    let __th_44 = cons(vec![sym("add-r"), 7, 0, 6], __th_43);
    let __th_45 = cons(vec![sym("sub-r"), 0, 0, 6], __th_44);
    let __th_46 = cons(vec![sym("add-r"), 8, 1, 2], __th_45);
    let __th_47 = cons(vec![sym("sub-r"), 10, 1, 2], __th_46);
    let __th_48 = cons(vec![sym("add-i"), 11, 31, 160], __th_47);
    let __th_49 = cons(vec![sym("add-r-lsl"), 11, 11, 9, 3], __th_48);
    let __th_50 = cons(vec![sym("add-r"), 1, 7, 8], __th_49);
    let __th_51 = cons(vec![sym("sbfm"), 1, 1, 3, 63], __th_50);
    let __th_52 = cons(vec![sym("str-h"), 1, 11, 0], __th_51);
    let __th_53 = cons(vec![sym("add-r"), 1, 0, 10], __th_52);
    let __th_54 = cons(vec![sym("sbfm"), 1, 1, 3, 63], __th_53);
    let __th_55 = cons(vec![sym("str-h"), 1, 11, 2], __th_54);
    let __th_56 = cons(vec![sym("sub-r"), 1, 7, 8], __th_55);
    let __th_57 = cons(vec![sym("sbfm"), 1, 1, 3, 63], __th_56);
    let __th_58 = cons(vec![sym("str-h"), 1, 11, 4], __th_57);
    let __th_59 = cons(vec![sym("sub-r"), 1, 0, 10], __th_58);
    let __th_60 = cons(vec![sym("sbfm"), 1, 1, 3, 63], __th_59);
    let __th_61 = cons(vec![sym("str-h"), 1, 11, 6], __th_60);
    let __th_62 = cons(vec![sym("add-i"), 9, 9, 1], __th_61);
    let __th_63 = cons(vec![sym("cmp-i"), 9, 4], __th_62);
    let __th_64 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_wh"], __th_63);
    let __th_65 = cons(vec![sym("ldr-x"), 0, 31, 160], __th_64);
    let __th_66 = cons(vec![sym("ldr-x"), 1, 31, 168], __th_65);
    let __th_67 = cons(vec![sym("orr-r"), 0, 0, 1], __th_66);
    let __th_68 = cons(vec![sym("ldr-x"), 1, 31, 176], __th_67);
    let __th_69 = cons(vec![sym("orr-r"), 0, 0, 1], __th_68);
    let __th_70 = cons(vec![sym("ldr-x"), 1, 31, 184], __th_69);
    let __th_71 = cons(vec![sym("orr-r"), 0, 0, 1], __th_70);
    let __th_72 = cons(vec![sym("cbz"), 0, ".Lr5a_vf_ystart"], __th_71);
    let __th_73 = cons(vec![sym("ldr-x"), 1, 31, 104], __th_72);
    let __th_74 = cons(vec![sym("movz"), 2, 2, 0], __th_73);
    let __th_75 = cons(vec![sym("orr-r"), 1, 1, 2], __th_74);
    cons(vec![sym("str-x"), 1, 31, 104], __th_75)
}

/// Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!).
// local
fn xa_r5a_vp8_recon(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vf_recon"], __th_1);
    let __th_3 = cons(vec![sym("ldr-x"), 0, 31, 96], __th_2);
    let __th_4 = cons(vec![sym("cbnz"), 0, ".Lr5a_vf_rif"], __th_3);
    let __th_5 = cons(vec![sym("ldr-b"), 0, 21, 4], __th_4);
    let __th_6 = cons(vec![sym("ldr-x"), 1, 31, 64], __th_5);
    let __th_7 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_6);
    let __th_8 = cons(vec![sym("movz"), 3, 16, 0], __th_7);
    let __th_9 = cons(vec![sym("ldr-x"), 4, 31, 32], __th_8);
    let __th_10 = cons(vec![sym("ldr-x"), 5, 31, 56], __th_9);
    let __th_11 = cons(vec![sym("cmp-i"), 5, 0], __th_10);
    let __th_12 = cons(vec![sym("cset"), 5, "ne"], __th_11);
    let __th_13 = cons(vec![sym("bl"), ".Lr5a_psq"], __th_12);
    let __th_14 = cons(vec![sym("ldr-x"), 0, 31, 104], __th_13);
    let __th_15 = cons(vec![sym("ubfm"), 0, 0, 1, 1], __th_14);
    let __th_16 = cons(vec![sym("cbz"), 0, ".Lr5a_vf_ruv"], __th_15);
    let __th_17 = cons(vec![sym("movz"), 27, 0, 0], __th_16);
    let __th_18 = cons(vec![sym("lbl"), ".Lr5a_vf_ryl"], __th_17);
    let __th_19 = cons(vec![sym("add-i"), 6, 31, 192], __th_18);
    let __th_20 = cons(vec![sym("ldr-rb"), 3, 6, 27, 0], __th_19);
    let __th_21 = cons(vec![sym("add-i"), 0, 31, 256], __th_20);
    let __th_22 = cons(vec![sym("add-r-lsl"), 0, 0, 27, 5], __th_21);
    let __th_23 = cons(vec![sym("ldr-x"), 6, 31, 104], __th_22);
    let __th_24 = cons(vec![sym("ubfm"), 6, 6, 0, 0], __th_23);
    let __th_25 = cons(vec![sym("cbz"), 6, ".Lr5a_vf_ryny"], __th_24);
    let __th_26 = cons(vec![sym("add-i"), 7, 31, 160], __th_25);
    let __th_27 = cons(vec![sym("add-r-lsl"), 7, 7, 27, 1], __th_26);
    let __th_28 = cons(vec![sym("ldr-h"), 8, 7, 0], __th_27);
    let __th_29 = cons(vec![sym("str-h"), 8, 0, 0], __th_28);
    let __th_30 = cons(vec![sym("cmp-i"), 3, 1], __th_29);
    let __th_31 = cons(vec![sym("bcond"), "gt", ".Lr5a_vf_rygo"], __th_30);
    let __th_32 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_ryn"], __th_31);
    let __th_33 = cons(vec![sym("b"), ".Lr5a_vf_rygo"], __th_32);
    let __th_34 = cons(vec![sym("lbl"), ".Lr5a_vf_ryny"], __th_33);
    let __th_35 = cons(vec![sym("cmp-i"), 3, 1], __th_34);
    let __th_36 = cons(vec![sym("bcond"), "le", ".Lr5a_vf_ryn"], __th_35);
    let __th_37 = cons(vec![sym("str-h"), 31, 0, 0], __th_36);
    let __th_38 = cons(vec![sym("lbl"), ".Lr5a_vf_rygo"], __th_37);
    let __th_39 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_38);
    let __th_40 = cons(vec![sym("ldr-x"), 1, 31, 64], __th_39);
    let __th_41 = cons(vec![sym("ubfm"), 6, 27, 2, 3], __th_40);
    let __th_42 = cons(vec![sym("ubfm"), 7, 27, 0, 1], __th_41);
    let __th_43 = cons(vec![sym("mul"), 6, 6, 2], __th_42);
    let __th_44 = cons(vec![sym("add-r-lsl"), 1, 1, 6, 2], __th_43);
    let __th_45 = cons(vec![sym("add-r-lsl"), 1, 1, 7, 2], __th_44);
    let __th_46 = cons(vec![sym("bl"), ".Lr5a_vi_sub"], __th_45);
    let __th_47 = cons(vec![sym("lbl"), ".Lr5a_vf_ryn"], __th_46);
    let __th_48 = cons(vec![sym("add-i"), 27, 27, 1], __th_47);
    let __th_49 = cons(vec![sym("cmp-i"), 27, 16], __th_48);
    let __th_50 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_ryl"], __th_49);
    let __th_51 = cons(vec![sym("b"), ".Lr5a_vf_ruv"], __th_50);
    let __th_52 = cons(vec![sym("lbl"), ".Lr5a_vf_rif"], __th_51);
    let __th_53 = cons(vec![sym("movz"), 27, 0, 0], __th_52);
    let __th_54 = cons(vec![sym("lbl"), ".Lr5a_vf_ril"], __th_53);
    let __th_55 = cons(vec![sym("ubfm"), 6, 27, 2, 3], __th_54);
    let __th_56 = cons(vec![sym("ubfm"), 7, 27, 0, 1], __th_55);
    let __th_57 = cons(vec![sym("ldr-x"), 3, 31, 32], __th_56);
    let __th_58 = cons(vec![sym("ubfm"), 8, 3, 61, 60], __th_57);
    let __th_59 = cons(vec![sym("orr-r"), 3, 3, 8], __th_58);
    let __th_60 = cons(vec![sym("ldr-x"), 8, 31, 56], __th_59);
    let __th_61 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_rfl"], __th_60);
    let __th_62 = cons(vec![sym("movz"), 9, 2, 0], __th_61);
    let __th_63 = cons(vec![sym("orr-r"), 3, 3, 9], __th_62);
    let __th_64 = cons(vec![sym("lbl"), ".Lr5a_vf_rfl"], __th_63);
    let __th_65 = cons(vec![sym("add-i"), 8, 8, 1], __th_64);
    let __th_66 = cons(vec![sym("ldr-x"), 9, 31, 40], __th_65);
    let __th_67 = cons(vec![sym("cmp-r"), 8, 9], __th_66);
    let __th_68 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_rfr"], __th_67);
    let __th_69 = cons(vec![sym("movz"), 9, 16, 0], __th_68);
    let __th_70 = cons(vec![sym("orr-r"), 3, 3, 9], __th_69);
    let __th_71 = cons(vec![sym("lbl"), ".Lr5a_vf_rfr"], __th_70);
    let __th_72 = cons(vec![sym("orr-r-lsl"), 3, 3, 6, 5], __th_71);
    let __th_73 = cons(vec![sym("cbz"), 6, ".Lr5a_vf_rsy"], __th_72);
    let __th_74 = cons(vec![sym("movz"), 9, 1, 0], __th_73);
    let __th_75 = cons(vec![sym("orr-r"), 3, 3, 9], __th_74);
    let __th_76 = cons(vec![sym("lbl"), ".Lr5a_vf_rsy"], __th_75);
    let __th_77 = cons(vec![sym("cbz"), 7, ".Lr5a_vf_rsx"], __th_76);
    let __th_78 = cons(vec![sym("movz"), 9, 2, 0], __th_77);
    let __th_79 = cons(vec![sym("orr-r"), 3, 3, 9], __th_78);
    let __th_80 = cons(vec![sym("lbl"), ".Lr5a_vf_rsx"], __th_79);
    let __th_81 = cons(vec![sym("cmp-i"), 7, 3], __th_80);
    let __th_82 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_rst"], __th_81);
    let __th_83 = cons(vec![sym("movz"), 9, 4, 0], __th_82);
    let __th_84 = cons(vec![sym("orr-r"), 3, 3, 9], __th_83);
    let __th_85 = cons(vec![sym("lbl"), ".Lr5a_vf_rst"], __th_84);
    let __th_86 = cons(vec![sym("add-i"), 8, 21, 4], __th_85);
    let __th_87 = cons(vec![sym("ldr-rb"), 0, 8, 27, 0], __th_86);
    let __th_88 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_87);
    let __th_89 = cons(vec![sym("ldr-x"), 1, 31, 64], __th_88);
    let __th_90 = cons(vec![sym("mul"), 8, 6, 2], __th_89);
    let __th_91 = cons(vec![sym("add-r-lsl"), 1, 1, 8, 2], __th_90);
    let __th_92 = cons(vec![sym("add-r-lsl"), 1, 1, 7, 2], __th_91);
    let __th_93 = cons(vec![sym("bl"), ".Lr5a_p4"], __th_92);
    let __th_94 = cons(vec![sym("ldr-x"), 8, 31, 104], __th_93);
    let __th_95 = cons(vec![sym("ubfm"), 8, 8, 1, 1], __th_94);
    let __th_96 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_rin"], __th_95);
    let __th_97 = cons(vec![sym("add-i"), 8, 31, 192], __th_96);
    let __th_98 = cons(vec![sym("ldr-rb"), 3, 8, 27, 0], __th_97);
    let __th_99 = cons(vec![sym("cbz"), 3, ".Lr5a_vf_rin"], __th_98);
    let __th_100 = cons(vec![sym("add-i"), 0, 31, 256], __th_99);
    let __th_101 = cons(vec![sym("add-r-lsl"), 0, 0, 27, 5], __th_100);
    let __th_102 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_101);
    let __th_103 = cons(vec![sym("ldr-x"), 1, 31, 64], __th_102);
    let __th_104 = cons(vec![sym("ubfm"), 6, 27, 2, 3], __th_103);
    let __th_105 = cons(vec![sym("ubfm"), 7, 27, 0, 1], __th_104);
    let __th_106 = cons(vec![sym("mul"), 8, 6, 2], __th_105);
    let __th_107 = cons(vec![sym("add-r-lsl"), 1, 1, 8, 2], __th_106);
    let __th_108 = cons(vec![sym("add-r-lsl"), 1, 1, 7, 2], __th_107);
    let __th_109 = cons(vec![sym("bl"), ".Lr5a_vi_sub"], __th_108);
    let __th_110 = cons(vec![sym("lbl"), ".Lr5a_vf_rin"], __th_109);
    let __th_111 = cons(vec![sym("add-i"), 27, 27, 1], __th_110);
    let __th_112 = cons(vec![sym("cmp-i"), 27, 16], __th_111);
    let __th_113 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_ril"], __th_112);
    let __th_114 = cons(vec![sym("lbl"), ".Lr5a_vf_ruv"], __th_113);
    let __th_115 = cons(vec![sym("ldr-b"), 0, 21, 3], __th_114);
    let __th_116 = cons(vec![sym("ldr-x"), 1, 31, 72], __th_115);
    let __th_117 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_116);
    let __th_118 = cons(vec![sym("ubfm"), 2, 2, 1, 63], __th_117);
    let __th_119 = cons(vec![sym("movz"), 3, 8, 0], __th_118);
    let __th_120 = cons(vec![sym("ldr-x"), 4, 31, 32], __th_119);
    let __th_121 = cons(vec![sym("ldr-x"), 5, 31, 56], __th_120);
    let __th_122 = cons(vec![sym("cmp-i"), 5, 0], __th_121);
    let __th_123 = cons(vec![sym("cset"), 5, "ne"], __th_122);
    let __th_124 = cons(vec![sym("bl"), ".Lr5a_psq"], __th_123);
    let __th_125 = cons(vec![sym("ldr-b"), 0, 21, 3], __th_124);
    let __th_126 = cons(vec![sym("ldr-x"), 1, 31, 80], __th_125);
    let __th_127 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_126);
    let __th_128 = cons(vec![sym("ubfm"), 2, 2, 1, 63], __th_127);
    let __th_129 = cons(vec![sym("movz"), 3, 8, 0], __th_128);
    let __th_130 = cons(vec![sym("ldr-x"), 4, 31, 32], __th_129);
    let __th_131 = cons(vec![sym("ldr-x"), 5, 31, 56], __th_130);
    let __th_132 = cons(vec![sym("cmp-i"), 5, 0], __th_131);
    let __th_133 = cons(vec![sym("cset"), 5, "ne"], __th_132);
    let __th_134 = cons(vec![sym("bl"), ".Lr5a_psq"], __th_133);
    let __th_135 = cons(vec![sym("ldr-x"), 0, 31, 104], __th_134);
    let __th_136 = cons(vec![sym("ubfm"), 0, 0, 1, 1], __th_135);
    let __th_137 = cons(vec![sym("cbz"), 0, ".Lr5a_vf_mbdn"], __th_136);
    let __th_138 = cons(vec![sym("movz"), 27, 16, 0], __th_137);
    let __th_139 = cons(vec![sym("lbl"), ".Lr5a_vf_ruvl"], __th_138);
    let __th_140 = cons(vec![sym("add-i"), 6, 31, 192], __th_139);
    let __th_141 = cons(vec![sym("ldr-rb"), 3, 6, 27, 0], __th_140);
    let __th_142 = cons(vec![sym("cbz"), 3, ".Lr5a_vf_ruvn"], __th_141);
    let __th_143 = cons(vec![sym("add-i"), 0, 31, 256], __th_142);
    let __th_144 = cons(vec![sym("add-r-lsl"), 0, 0, 27, 5], __th_143);
    let __th_145 = cons(vec![sym("ldr-x"), 2, 31, 48], __th_144);
    let __th_146 = cons(vec![sym("ubfm"), 2, 2, 1, 63], __th_145);
    let __th_147 = cons(vec![sym("ldr-x"), 1, 31, 72], __th_146);
    let __th_148 = cons(vec![sym("cmp-i"), 27, 20], __th_147);
    let __th_149 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_ruvp"], __th_148);
    let __th_150 = cons(vec![sym("ldr-x"), 1, 31, 80], __th_149);
    let __th_151 = cons(vec![sym("lbl"), ".Lr5a_vf_ruvp"], __th_150);
    let __th_152 = cons(vec![sym("ubfm"), 6, 27, 1, 1], __th_151);
    let __th_153 = cons(vec![sym("ubfm"), 7, 27, 0, 0], __th_152);
    let __th_154 = cons(vec![sym("mul"), 6, 6, 2], __th_153);
    let __th_155 = cons(vec![sym("add-r-lsl"), 1, 1, 6, 2], __th_154);
    let __th_156 = cons(vec![sym("add-r-lsl"), 1, 1, 7, 2], __th_155);
    let __th_157 = cons(vec![sym("bl"), ".Lr5a_vi_sub"], __th_156);
    let __th_158 = cons(vec![sym("lbl"), ".Lr5a_vf_ruvn"], __th_157);
    let __th_159 = cons(vec![sym("add-i"), 27, 27, 1], __th_158);
    let __th_160 = cons(vec![sym("cmp-i"), 27, 24], __th_159);
    let __th_161 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_ruvl"], __th_160);
    cons(vec![sym("b"), ".Lr5a_vf_mbdn"], __th_161)
}

/// Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
/// Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
pub fn xa_r5a_vp8_res_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_vp8_res"], __th_1);
    let __th_3 = cons(vec![sym("sub-i"), 31, 31, 1216], __th_2);
    let __th_4 = cons(vec![sym("str-x"), 19, 31, 1136], __th_3);
    let __th_5 = cons(vec![sym("str-x"), 20, 31, 1144], __th_4);
    let __th_6 = cons(vec![sym("str-x"), 21, 31, 1152], __th_5);
    let __th_7 = cons(vec![sym("str-x"), 22, 31, 1160], __th_6);
    let __th_8 = cons(vec![sym("str-x"), 23, 31, 1168], __th_7);
    let __th_9 = cons(vec![sym("str-x"), 24, 31, 1176], __th_8);
    let __th_10 = cons(vec![sym("str-x"), 25, 31, 1184], __th_9);
    let __th_11 = cons(vec![sym("str-x"), 26, 31, 1192], __th_10);
    let __th_12 = cons(vec![sym("str-x"), 27, 31, 1200], __th_11);
    let __th_13 = cons(vec![sym("str-x"), 30, 31, 1208], __th_12);
    let __th_14 = cons(vec![sym("mov-rr"), 19, 1], __th_13);
    let __th_15 = cons(vec![sym("mov-rr"), 20, 3], __th_14);
    let __th_16 = cons(vec![sym("str-x"), 2, 31, 0], __th_15);
    let __th_17 = cons(vec![sym("str-x"), 1, 31, 8], __th_16);
    let __th_18 = cons(vec![sym("ubfm"), 6, 0, 20, 20], __th_17);
    let __th_19 = cons(vec![sym("str-x"), 6, 31, 32], __th_18);
    let __th_20 = cons(vec![sym("ubfm"), 7, 0, 21, 31], __th_19);
    let __th_21 = cons(vec![sym("str-x"), 7, 31, 40], __th_20);
    let __th_22 = cons(vec![sym("ubfm"), 0, 0, 32, 63], __th_21);
    let __th_23 = cons(vec![sym("add-r"), 22, 2, 0], __th_22);
    let __th_24 = cons(vec![sym("sub-i"), 22, 22, 4], __th_23);
    let __th_25 = cons(vec![sym("ubfm"), 8, 7, 60, 59], __th_24);
    let __th_26 = cons(vec![sym("str-x"), 8, 31, 48], __th_25);
    let __th_27 = cons(vec![sym("add-r-lsl"), 9, 8, 8, 3], __th_26);
    let __th_28 = cons(vec![sym("ubfm"), 9, 9, 61, 60], __th_27);
    let __th_29 = cons(vec![sym("add-r"), 9, 19, 9], __th_28);
    let __th_30 = cons(vec![sym("str-x"), 9, 31, 16], __th_29);
    let __th_31 = cons(vec![sym("ubfm"), 10, 7, 63, 62], __th_30);
    let __th_32 = cons(vec![sym("add-i"), 10, 10, 103], __th_31);
    let __th_33 = cons(vec![sym("ubfm"), 10, 10, 3, 63], __th_32);
    let __th_34 = cons(vec![sym("ubfm"), 10, 10, 61, 60], __th_33);
    let __th_35 = cons(vec![sym("add-r"), 10, 9, 10], __th_34);
    let __th_36 = cons(vec![sym("str-x"), 10, 31, 24], __th_35);
    let __th_37 = cons(vec![sym("ldr-x"), 23, 9, 0], __th_36);
    let __th_38 = cons(vec![sym("add-r"), 23, 23, 2], __th_37);
    let __th_39 = cons(vec![sym("ldr-x"), 24, 9, 8], __th_38);
    let __th_40 = cons(vec![sym("ldr-x"), 25, 9, 16], __th_39);
    let __th_41 = cons(vec![sym("sub-i"), 25, 25, 1], __th_40);
    let __th_42 = cons(vec![sym("ldr-x"), 26, 9, 24], __th_41);
    let __th_43 = cons(vec![sym("movn"), 1, 6, 0], __th_42);
    let __th_44 = cons(vec![sym("cmp-r"), 26, 1], __th_43);
    let __th_45 = cons(vec![sym("bcond"), "ge", ".Lr5a_vf_shi"], __th_44);
    let __th_46 = cons(vec![sym("movz"), 24, 0, 0], __th_45);
    let __th_47 = cons(vec![sym("b"), ".Lr5a_vf_shd"], __th_46);
    let __th_48 = cons(vec![sym("lbl"), ".Lr5a_vf_shi"], __th_47);
    let __th_49 = cons(vec![sym("movz"), 1, 56, 0], __th_48);
    let __th_50 = cons(vec![sym("sub-r"), 1, 1, 26], __th_49);
    let __th_51 = cons(vec![sym("lslv"), 24, 24, 1], __th_50);
    let __th_52 = cons(vec![sym("lbl"), ".Lr5a_vf_shd"], __th_51);
    let __th_53 = cons(vec![sym("str-x"), 31, 31, 56], __th_52);
    let __th_54 = cons(vec![sym("str-x"), 31, 31, 232], __th_53);
    let __th_55 = cons(vec![sym("str-x"), 31, 31, 240], __th_54);
    let __th_56 = cons(vec![sym("lbl"), ".Lr5a_vf_mlp"], __th_55);
    let __th_57 = cons(vec![sym("ldr-x"), 0, 31, 56], __th_56);
    let __th_58 = cons(vec![sym("ldr-x"), 1, 31, 40], __th_57);
    let __th_59 = cons(vec![sym("cmp-r"), 0, 1], __th_58);
    let __th_60 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_ok"], __th_59);
    let __th_61 = cons(vec![sym("str-x"), 23, 31, 1088], __th_60);
    let __th_62 = cons(vec![sym("str-x"), 24, 31, 1096], __th_61);
    let __th_63 = cons(vec![sym("str-x"), 25, 31, 1104], __th_62);
    let __th_64 = cons(vec![sym("str-x"), 26, 31, 1112], __th_63);
    let __th_65 = cons(vec![sym("ldr-x"), 6, 31, 232], __th_64);
    let __th_66 = cons(vec![sym("str-x"), 6, 31, 1120], __th_65);
    let __th_67 = cons(vec![sym("ldr-b"), 6, 31, 240], __th_66);
    let __th_68 = cons(vec![sym("str-x"), 6, 31, 1128], __th_67);
    let __th_69 = cons(vec![sym("add-r-lsl"), 21, 0, 0, 2], __th_68);
    let __th_70 = cons(vec![sym("add-r-lsl"), 21, 20, 21, 2], __th_69);
    let __th_71 = cons(vec![sym("add-i"), 21, 21, 1456], __th_70);
    let __th_72 = cons(vec![sym("ldr-x"), 7, 31, 48], __th_71);
    let __th_73 = cons(vec![sym("ubfm"), 8, 7, 59, 58], __th_72);
    let __th_74 = cons(vec![sym("add-r-lsl"), 8, 8, 0, 4], __th_73);
    let __th_75 = cons(vec![sym("add-r"), 8, 8, 19], __th_74);
    let __th_76 = cons(vec![sym("str-x"), 8, 31, 64], __th_75);
    let __th_77 = cons(vec![sym("ubfm"), 8, 7, 58, 57], __th_76);
    let __th_78 = cons(vec![sym("ubfm"), 9, 7, 61, 60], __th_77);
    let __th_79 = cons(vec![sym("sub-r"), 8, 8, 9], __th_78);
    let __th_80 = cons(vec![sym("add-r-lsl"), 8, 8, 0, 3], __th_79);
    let __th_81 = cons(vec![sym("add-r"), 8, 8, 19], __th_80);
    let __th_82 = cons(vec![sym("str-x"), 8, 31, 72], __th_81);
    let __th_83 = cons(vec![sym("ubfm"), 8, 7, 58, 57], __th_82);
    let __th_84 = cons(vec![sym("ubfm"), 9, 7, 62, 61], __th_83);
    let __th_85 = cons(vec![sym("add-r"), 8, 8, 9], __th_84);
    let __th_86 = cons(vec![sym("add-r-lsl"), 8, 8, 0, 3], __th_85);
    let __th_87 = cons(vec![sym("add-r"), 8, 8, 19], __th_86);
    let __th_88 = cons(vec![sym("str-x"), 8, 31, 80], __th_87);
    let __th_89 = cons(vec![sym("ldr-x"), 11, 31, 16], __th_88);
    let __th_90 = cons(vec![sym("add-i"), 11, 11, 96], __th_89);
    let __th_91 = cons(vec![sym("add-r-lsl"), 11, 11, 0, 1], __th_90);
    let __th_92 = cons(vec![sym("ldr-h"), 7, 11, 0], __th_91);
    let __th_93 = cons(vec![sym("str-x"), 31, 31, 216], __th_92);
    let __th_94 = cons(vec![sym("str-x"), 31, 31, 224], __th_93);
    let __th_95 = cons(vec![sym("cbz"), 7, ".Lr5a_vf_ntdn"], __th_94);
    let __th_96 = cons(vec![sym("movz"), 1, 0, 0], __th_95);
    let __th_97 = cons(vec![sym("movz"), 6, 11, 0], __th_96);
    let __th_98 = cons(vec![sym("lbl"), ".Lr5a_vf_ntu"], __th_97);
    let __th_99 = cons(vec![sym("ubfm"), 8, 7, 0, 0], __th_98);
    let __th_100 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_nt0"], __th_99);
    let __th_101 = cons(vec![sym("add-i"), 9, 31, 216], __th_100);
    let __th_102 = cons(vec![sym("str-rb"), 6, 9, 1, 0], __th_101);
    let __th_103 = cons(vec![sym("lbl"), ".Lr5a_vf_nt0"], __th_102);
    let __th_104 = cons(vec![sym("ubfm"), 7, 7, 1, 63], __th_103);
    let __th_105 = cons(vec![sym("add-i"), 1, 1, 1], __th_104);
    let __th_106 = cons(vec![sym("cbnz"), 7, ".Lr5a_vf_ntu"], __th_105);
    let __th_107 = cons(vec![sym("lbl"), ".Lr5a_vf_ntdn"], __th_106);
    let __th_108 = cons(vec![sym("ldr-b"), 0, 21, 2], __th_107);
    let __th_109 = cons(vec![sym("str-x"), 0, 31, 96], __th_108);
    let __th_110 = cons(vec![sym("str-x"), 31, 31, 104], __th_109);
    let __th_111 = cons(vec![sym("str-x"), 31, 31, 192], __th_110);
    let __th_112 = cons(vec![sym("str-x"), 31, 31, 200], __th_111);
    let __th_113 = cons(vec![sym("str-x"), 31, 31, 208], __th_112);
    let __th_114 = cons(vec![sym("ldr-b"), 1, 21, 1], __th_113);
    let __th_115 = cons(vec![sym("cbz"), 1, ".Lr5a_vf_nosk"], __th_114);
    let __th_116 = cons(vec![sym("str-x"), 31, 31, 216], __th_115);
    let __th_117 = cons(vec![sym("str-x"), 31, 31, 232], __th_116);
    let __th_118 = cons(vec![sym("cbnz"), 0, ".Lr5a_vf_recon"], __th_117);
    let __th_119 = cons(vec![sym("str-b"), 31, 31, 224], __th_118);
    let __th_120 = cons(vec![sym("str-b"), 31, 31, 240], __th_119);
    let __th_121 = cons(vec![sym("b"), ".Lr5a_vf_recon"], __th_120);
    let __th_122 = cons(vec![sym("lbl"), ".Lr5a_vf_nosk"], __th_121);
    let __th_123 = cons(vec![sym("ldr-b"), 0, 21, 0], __th_122);
    let __th_124 = cons(vec![sym("ubfm"), 0, 0, 0, 1], __th_123);
    let __th_125 = cons(vec![sym("add-r-lsl"), 1, 0, 0, 1], __th_124);
    let __th_126 = cons(vec![sym("ubfm"), 1, 1, 62, 61], __th_125);
    let __th_127 = cons(vec![sym("add-r"), 1, 20, 1], __th_126);
    let __th_128 = cons(vec![sym("add-i"), 1, 1, 1408], __th_127);
    let __th_129 = cons(vec![sym("str-x"), 1, 31, 88], __th_128);
    let __th_130 = cons(vec![sym("ldr-x"), 0, 31, 96], __th_129);
    let __th_131 = cons(vec![sym("cbnz"), 0, ".Lr5a_vf_ystart"], __th_130);
    let __th_132 = cons(vec![sym("movz"), 0, 24, 0], __th_131);
    let __th_133 = cons(vec![sym("str-x"), 0, 31, 144], __th_132);
    let __th_134 = cons(vec![sym("movz"), 8, 0, 0], __th_133);
    let __th_135 = cons(vec![sym("str-x"), 8, 31, 112], __th_134);
    let __th_136 = cons(vec![sym("add-i"), 10, 20, 264], __th_135);
    let __th_137 = cons(vec![sym("add-i"), 0, 31, 160], __th_136);
    let __th_138 = cons(vec![sym("str-x"), 0, 31, 120], __th_137);
    let __th_139 = cons(vec![sym("ldr-h"), 0, 1, 4], __th_138);
    let __th_140 = cons(vec![sym("str-x"), 0, 31, 128], __th_139);
    let __th_141 = cons(vec![sym("ldr-h"), 0, 1, 6], __th_140);
    let __th_142 = cons(vec![sym("str-x"), 0, 31, 136], __th_141);
    let __th_143 = cons(vec![sym("ldr-b"), 9, 31, 224], __th_142);
    let __th_144 = cons(vec![sym("ldr-b"), 2, 31, 240], __th_143);
    let __th_145 = cons(vec![sym("add-r"), 9, 9, 2], __th_144);
    let __th_146 = cons(vec![sym("b"), ".Lr5a_vf_dec"], __th_145);
    let __th_147 = cons(vec![sym("lbl"), ".Lr5a_vf_bret"], __th_146);
    let __th_148 = cons(vec![sym("ldr-x"), 0, 31, 144], __th_147);
    let __th_149 = cons(vec![sym("cmp-i"), 0, 24], __th_148);
    let __th_150 = cons(vec![sym("bcond"), "ne", ".Lr5a_vf_fyuv"], __th_149);
    let __th_151 = cons(vec![sym("movz"), 6, 0, 0], __th_150);
    let __th_152 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_y20"], __th_151);
    let __th_153 = cons(vec![sym("movz"), 6, 11, 0], __th_152);
    let __th_154 = cons(vec![sym("lbl"), ".Lr5a_vf_y20"], __th_153);
    let __th_155 = cons(vec![sym("str-b"), 6, 31, 224], __th_154);
    let __th_156 = cons(vec![sym("str-b"), 6, 31, 240], __th_155);
    let __th_157 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_ystart"], __th_156);
    let __th_158 = cons(vec![sym("movz"), 0, 1, 0], __th_157);
    let __th_159 = cons(vec![sym("str-x"), 0, 31, 104], __th_158);
    let __th_160 = xa_r5a_vp8_wht(__th_159);
    let __th_161 = cons(vec![sym("lbl"), ".Lr5a_vf_ystart"], __th_160);
    let __th_162 = cons(vec![sym("ldr-x"), 6, 31, 88], __th_161);
    let __th_163 = cons(vec![sym("ldr-x"), 7, 31, 96], __th_162);
    let __th_164 = cons(vec![sym("movz"), 1, 1, 0], __th_163);
    let __th_165 = cons(vec![sym("mov-rr"), 10, 20], __th_164);
    let __th_166 = cons(vec![sym("cbz"), 7, ".Lr5a_vf_ysa"], __th_165);
    let __th_167 = cons(vec![sym("movz"), 1, 0, 0], __th_166);
    let __th_168 = cons(vec![sym("add-i"), 10, 20, 792], __th_167);
    let __th_169 = cons(vec![sym("lbl"), ".Lr5a_vf_ysa"], __th_168);
    let __th_170 = cons(vec![sym("str-x"), 1, 31, 112], __th_169);
    let __th_171 = cons(vec![sym("ldr-h"), 1, 6, 0], __th_170);
    let __th_172 = cons(vec![sym("str-x"), 1, 31, 128], __th_171);
    let __th_173 = cons(vec![sym("ldr-h"), 1, 6, 2], __th_172);
    let __th_174 = cons(vec![sym("str-x"), 1, 31, 136], __th_173);
    let __th_175 = cons(vec![sym("str-x"), 31, 31, 144], __th_174);
    let __th_176 = cons(vec![sym("lbl"), ".Lr5a_vf_blp"], __th_175);
    let __th_177 = cons(vec![sym("ldr-x"), 0, 31, 144], __th_176);
    let __th_178 = cons(vec![sym("cmp-i"), 0, 24], __th_177);
    let __th_179 = cons(vec![sym("bcond"), "hs", ".Lr5a_vf_recon"], __th_178);
    let __th_180 = cons(vec![sym("cmp-i"), 0, 16], __th_179);
    let __th_181 = cons(vec![sym("bcond"), "ne", ".Lr5a_vf_bctx"], __th_180);
    let __th_182 = cons(vec![sym("ldr-x"), 6, 31, 88], __th_181);
    let __th_183 = cons(vec![sym("str-x"), 31, 31, 112], __th_182);
    let __th_184 = cons(vec![sym("add-i"), 10, 20, 528], __th_183);
    let __th_185 = cons(vec![sym("ldr-h"), 1, 6, 8], __th_184);
    let __th_186 = cons(vec![sym("str-x"), 1, 31, 128], __th_185);
    let __th_187 = cons(vec![sym("ldr-h"), 1, 6, 10], __th_186);
    let __th_188 = cons(vec![sym("str-x"), 1, 31, 136], __th_187);
    let __th_189 = cons(vec![sym("lbl"), ".Lr5a_vf_bctx"], __th_188);
    let __th_190 = cons(vec![sym("add-i"), 6, 31, 256], __th_189);
    let __th_191 = cons(vec![sym("add-r-lsl"), 6, 6, 0, 5], __th_190);
    let __th_192 = cons(vec![sym("str-x"), 6, 31, 120], __th_191);
    let __th_193 = cons(vec![sym("add-i"), 6, 20, 1344], __th_192);
    let __th_194 = cons(vec![sym("ldr-rb"), 6, 6, 0, 0], __th_193);
    let __th_195 = cons(vec![sym("str-x"), 6, 31, 152], __th_194);
    let __th_196 = cons(vec![sym("ubfm"), 1, 6, 0, 3], __th_195);
    let __th_197 = cons(vec![sym("add-i"), 7, 31, 216], __th_196);
    let __th_198 = cons(vec![sym("ldr-rb"), 9, 7, 1, 0], __th_197);
    let __th_199 = cons(vec![sym("ubfm"), 1, 6, 4, 7], __th_198);
    let __th_200 = cons(vec![sym("add-i"), 7, 31, 232], __th_199);
    let __th_201 = cons(vec![sym("ldr-rb"), 7, 7, 1, 0], __th_200);
    let __th_202 = cons(vec![sym("add-r"), 9, 9, 7], __th_201);
    let __th_203 = cons(vec![sym("ldr-x"), 8, 31, 112], __th_202);
    let __th_204 = cons(vec![sym("b"), ".Lr5a_vf_dec"], __th_203);
    let __th_205 = cons(vec![sym("lbl"), ".Lr5a_vf_fyuv"], __th_204);
    let __th_206 = cons(vec![sym("add-i"), 6, 31, 192], __th_205);
    let __th_207 = cons(vec![sym("str-rb"), 8, 6, 0, 0], __th_206);
    let __th_208 = cons(vec![sym("ldr-x"), 7, 31, 112], __th_207);
    let __th_209 = cons(vec![sym("movz"), 11, 0, 0], __th_208);
    let __th_210 = cons(vec![sym("cmp-r"), 8, 7], __th_209);
    let __th_211 = cons(vec![sym("bcond"), "le", ".Lr5a_vf_fn0"], __th_210);
    let __th_212 = cons(vec![sym("movz"), 11, 11, 0], __th_211);
    let __th_213 = cons(vec![sym("cmp-i"), 8, 1], __th_212);
    let __th_214 = cons(vec![sym("bcond"), "gt", ".Lr5a_vf_fshz"], __th_213);
    let __th_215 = cons(vec![sym("ldr-x"), 6, 31, 120], __th_214);
    let __th_216 = cons(vec![sym("ldr-h"), 6, 6, 0], __th_215);
    let __th_217 = cons(vec![sym("cbz"), 6, ".Lr5a_vf_fn0"], __th_216);
    let __th_218 = cons(vec![sym("lbl"), ".Lr5a_vf_fshz"], __th_217);
    let __th_219 = cons(vec![sym("ldr-x"), 2, 31, 104], __th_218);
    let __th_220 = cons(vec![sym("movz"), 6, 2, 0], __th_219);
    let __th_221 = cons(vec![sym("orr-r"), 2, 2, 6], __th_220);
    let __th_222 = cons(vec![sym("str-x"), 2, 31, 104], __th_221);
    let __th_223 = cons(vec![sym("lbl"), ".Lr5a_vf_fn0"], __th_222);
    let __th_224 = cons(vec![sym("ldr-x"), 6, 31, 152], __th_223);
    let __th_225 = cons(vec![sym("ubfm"), 1, 6, 0, 3], __th_224);
    let __th_226 = cons(vec![sym("add-i"), 7, 31, 216], __th_225);
    let __th_227 = cons(vec![sym("str-rb"), 11, 7, 1, 0], __th_226);
    let __th_228 = cons(vec![sym("ubfm"), 1, 6, 4, 7], __th_227);
    let __th_229 = cons(vec![sym("add-i"), 7, 31, 232], __th_228);
    let __th_230 = cons(vec![sym("str-rb"), 11, 7, 1, 0], __th_229);
    let __th_231 = cons(vec![sym("add-i"), 0, 0, 1], __th_230);
    let __th_232 = cons(vec![sym("str-x"), 0, 31, 144], __th_231);
    let __th_233 = cons(vec![sym("b"), ".Lr5a_vf_blp"], __th_232);
    let __th_234 = cons(vec![sym("lbl"), ".Lr5a_vf_mbdn"], __th_233);
    let __th_235 = cons(vec![sym("movz"), 7, 0, 0], __th_234);
    let __th_236 = cons(vec![sym("movz"), 1, 0, 0], __th_235);
    let __th_237 = cons(vec![sym("add-i"), 6, 31, 216], __th_236);
    let __th_238 = cons(vec![sym("lbl"), ".Lr5a_vf_pkt"], __th_237);
    let __th_239 = cons(vec![sym("ldr-rb"), 8, 6, 1, 0], __th_238);
    let __th_240 = cons(vec![sym("cbz"), 8, ".Lr5a_vf_pkt0"], __th_239);
    let __th_241 = cons(vec![sym("movz"), 9, 1, 0], __th_240);
    let __th_242 = cons(vec![sym("lslv"), 9, 9, 1], __th_241);
    let __th_243 = cons(vec![sym("orr-r"), 7, 7, 9], __th_242);
    let __th_244 = cons(vec![sym("lbl"), ".Lr5a_vf_pkt0"], __th_243);
    let __th_245 = cons(vec![sym("add-i"), 1, 1, 1], __th_244);
    let __th_246 = cons(vec![sym("cmp-i"), 1, 9], __th_245);
    let __th_247 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_pkt"], __th_246);
    let __th_248 = cons(vec![sym("ldr-x"), 0, 31, 56], __th_247);
    let __th_249 = cons(vec![sym("ldr-x"), 11, 31, 16], __th_248);
    let __th_250 = cons(vec![sym("add-i"), 11, 11, 96], __th_249);
    let __th_251 = cons(vec![sym("add-r-lsl"), 11, 11, 0, 1], __th_250);
    let __th_252 = cons(vec![sym("str-h"), 7, 11, 0], __th_251);
    let __th_253 = cons(vec![sym("ldr-b"), 2, 21, 0], __th_252);
    let __th_254 = cons(vec![sym("ubfm"), 2, 2, 0, 1], __th_253);
    let __th_255 = cons(vec![sym("ldr-x"), 6, 31, 96], __th_254);
    let __th_256 = cons(vec![sym("add-r-lsl"), 2, 6, 2, 1], __th_255);
    let __th_257 = cons(vec![sym("ldr-x"), 11, 31, 16], __th_256);
    let __th_258 = cons(vec![sym("add-i"), 11, 11, 64], __th_257);
    let __th_259 = cons(vec![sym("ldr-rw"), 2, 11, 2, 1], __th_258);
    let __th_260 = cons(vec![sym("cbnz"), 6, ".Lr5a_vf_lfst"], __th_259);
    let __th_261 = cons(vec![sym("ldr-b"), 7, 21, 1], __th_260);
    let __th_262 = cons(vec![sym("cbnz"), 7, ".Lr5a_vf_lfsk"], __th_261);
    let __th_263 = cons(vec![sym("ldr-x"), 7, 31, 104], __th_262);
    let __th_264 = cons(vec![sym("ubfm"), 7, 7, 1, 1], __th_263);
    let __th_265 = cons(vec![sym("cbnz"), 7, ".Lr5a_vf_lfst"], __th_264);
    let __th_266 = cons(vec![sym("lbl"), ".Lr5a_vf_lfsk"], __th_265);
    let __th_267 = cons(vec![sym("movz"), 7, 256, 1], __th_266);
    let __th_268 = cons(vec![sym("orr-r"), 2, 2, 7], __th_267);
    let __th_269 = cons(vec![sym("lbl"), ".Lr5a_vf_lfst"], __th_268);
    let __th_270 = cons(vec![sym("ldr-x"), 11, 31, 24], __th_269);
    let __th_271 = cons(vec![sym("str-rw"), 2, 11, 0, 1], __th_270);
    let __th_272 = cons(vec![sym("add-i"), 0, 0, 1], __th_271);
    let __th_273 = cons(vec![sym("str-x"), 0, 31, 56], __th_272);
    let __th_274 = cons(vec![sym("b"), ".Lr5a_vf_mlp"], __th_273);
    let __th_275 = cons(vec![sym("lbl"), ".Lr5a_vf_eof"], __th_274);
    let __th_276 = cons(vec![sym("ldr-x"), 23, 31, 1088], __th_275);
    let __th_277 = cons(vec![sym("ldr-x"), 24, 31, 1096], __th_276);
    let __th_278 = cons(vec![sym("ldr-x"), 25, 31, 1104], __th_277);
    let __th_279 = cons(vec![sym("ldr-x"), 26, 31, 1112], __th_278);
    let __th_280 = cons(vec![sym("ldr-x"), 6, 31, 1120], __th_279);
    let __th_281 = cons(vec![sym("str-x"), 6, 31, 232], __th_280);
    let __th_282 = cons(vec![sym("ldr-x"), 6, 31, 1128], __th_281);
    let __th_283 = cons(vec![sym("str-b"), 6, 31, 240], __th_282);
    let __th_284 = cons(vec![sym("movz"), 7, 2, 0], __th_283);
    let __th_285 = cons(vec![sym("b"), ".Lr5a_vf_fin"], __th_284);
    let __th_286 = cons(vec![sym("lbl"), ".Lr5a_vf_ok"], __th_285);
    let __th_287 = cons(vec![sym("movz"), 7, 1, 0], __th_286);
    let __th_288 = cons(vec![sym("lbl"), ".Lr5a_vf_fin"], __th_287);
    let __th_289 = cons(vec![sym("movn"), 1, 6, 0], __th_288);
    let __th_290 = cons(vec![sym("cmp-r"), 26, 1], __th_289);
    let __th_291 = cons(vec![sym("bcond"), "ge", ".Lr5a_vf_sho"], __th_290);
    let __th_292 = cons(vec![sym("movz"), 24, 0, 0], __th_291);
    let __th_293 = cons(vec![sym("b"), ".Lr5a_vf_shod"], __th_292);
    let __th_294 = cons(vec![sym("lbl"), ".Lr5a_vf_sho"], __th_293);
    let __th_295 = cons(vec![sym("movz"), 1, 56, 0], __th_294);
    let __th_296 = cons(vec![sym("sub-r"), 1, 1, 26], __th_295);
    let __th_297 = cons(vec![sym("lsrv"), 24, 24, 1], __th_296);
    let __th_298 = cons(vec![sym("lbl"), ".Lr5a_vf_shod"], __th_297);
    let __th_299 = cons(vec![sym("movz"), 6, 0, 0], __th_298);
    let __th_300 = cons(vec![sym("movz"), 1, 0, 0], __th_299);
    let __th_301 = cons(vec![sym("add-i"), 8, 31, 232], __th_300);
    let __th_302 = cons(vec![sym("lbl"), ".Lr5a_vf_pkl"], __th_301);
    let __th_303 = cons(vec![sym("ldr-rb"), 9, 8, 1, 0], __th_302);
    let __th_304 = cons(vec![sym("cbz"), 9, ".Lr5a_vf_pkl0"], __th_303);
    let __th_305 = cons(vec![sym("movz"), 10, 1, 0], __th_304);
    let __th_306 = cons(vec![sym("lslv"), 10, 10, 1], __th_305);
    let __th_307 = cons(vec![sym("orr-r"), 6, 6, 10], __th_306);
    let __th_308 = cons(vec![sym("lbl"), ".Lr5a_vf_pkl0"], __th_307);
    let __th_309 = cons(vec![sym("add-i"), 1, 1, 1], __th_308);
    let __th_310 = cons(vec![sym("cmp-i"), 1, 9], __th_309);
    let __th_311 = cons(vec![sym("bcond"), "lo", ".Lr5a_vf_pkl"], __th_310);
    let __th_312 = cons(vec![sym("ldr-x"), 11, 31, 16], __th_311);
    let __th_313 = cons(vec![sym("ldr-x"), 2, 31, 0], __th_312);
    let __th_314 = cons(vec![sym("sub-r"), 23, 23, 2], __th_313);
    let __th_315 = cons(vec![sym("add-i"), 25, 25, 1], __th_314);
    let __th_316 = cons(vec![sym("str-x"), 23, 11, 0], __th_315);
    let __th_317 = cons(vec![sym("str-x"), 24, 11, 8], __th_316);
    let __th_318 = cons(vec![sym("str-x"), 25, 11, 16], __th_317);
    let __th_319 = cons(vec![sym("str-x"), 26, 11, 24], __th_318);
    let __th_320 = cons(vec![sym("ldr-x"), 0, 31, 56], __th_319);
    let __th_321 = cons(vec![sym("str-x"), 0, 11, 40], __th_320);
    let __th_322 = cons(vec![sym("str-x"), 6, 11, 48], __th_321);
    let __th_323 = cons(vec![sym("str-x"), 7, 11, 56], __th_322);
    let __th_324 = cons(vec![sym("ldr-x"), 19, 31, 1136], __th_323);
    let __th_325 = cons(vec![sym("ldr-x"), 20, 31, 1144], __th_324);
    let __th_326 = cons(vec![sym("ldr-x"), 21, 31, 1152], __th_325);
    let __th_327 = cons(vec![sym("ldr-x"), 22, 31, 1160], __th_326);
    let __th_328 = cons(vec![sym("ldr-x"), 23, 31, 1168], __th_327);
    let __th_329 = cons(vec![sym("ldr-x"), 24, 31, 1176], __th_328);
    let __th_330 = cons(vec![sym("ldr-x"), 25, 31, 1184], __th_329);
    let __th_331 = cons(vec![sym("ldr-x"), 26, 31, 1192], __th_330);
    let __th_332 = cons(vec![sym("ldr-x"), 27, 31, 1200], __th_331);
    let __th_333 = cons(vec![sym("ldr-x"), 30, 31, 1208], __th_332);
    let __th_334 = cons(vec![sym("add-i"), 31, 31, 1216], __th_333);
    let __th_335 = cons(vec![sym("movz"), 0, 1, 0], __th_334);
    let __th_336 = cons(vec![sym("b"), ".Lr5l_exit"], __th_335);
    let __th_337 = xa_r5a_vp8_dec_blk(__th_336);
    let __th_338 = xa_r5a_vp8_recon(__th_337);
    let __th_339 = xa_r5a_vp8_idct_one(__th_338);
    let __th_340 = xa_r5a_vp8_pred_sq(__th_339);
    let __th_341 = xa_r5a_vp8_pred4x4_a(__th_340);
    xa_r5a_vp8_pred4x4_b(__th_341)
}

