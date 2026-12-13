// [Alien pure view (rust) | 105 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
// local
fn xa_r5a_r3(base: Val, rd: Val, rn: Val, rm: Val) -> Val {
    vec![sym("raw-u32"), (base | (al_wrap((rm << 16)) | (al_wrap((rn << 5)) | rd)))]
}

/// Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
// local
fn xa_r5a_r2(base: Val, rd: Val, rn: Val) -> Val {
    vec![sym("raw-u32"), (base | (al_wrap((rn << 5)) | rd))]
}

/// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of w12 to [x1], advance by x5 (bpp).
// local
fn xa_r5a_png_st_px(l23: Val, lnext: Val, lloop: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("cmp-i"), 5, 4], __th_1);
    let __th_3 = cons(vec![sym("bcond"), "ne", l23], __th_2);
    let __th_4 = cons(vec![sym("str-w"), 12, 1, 0], __th_3);
    let __th_5 = cons(vec![sym("b"), lnext], __th_4);
    let __th_6 = cons(vec![sym("lbl"), l23], __th_5);
    let __th_7 = cons(vec![sym("str-h"), 12, 1, 0], __th_6);
    let __th_8 = cons(vec![sym("cmp-i"), 5, 2], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "eq", lnext], __th_8);
    let __th_10 = cons(vec![sym("ubfm"), 13, 12, 16, 23], __th_9);
    let __th_11 = cons(vec![sym("str-b"), 13, 1, 2], __th_10);
    let __th_12 = cons(vec![sym("lbl"), lnext], __th_11);
    let __th_13 = cons(vec![sym("add-r"), 1, 1, 5], __th_12);
    let __th_14 = cons(vec![sym("add-r"), 2, 2, 5], __th_13);
    let __th_15 = cons(vec![sym("add-r"), 3, 3, 5], __th_14);
    let __th_16 = cons(vec![sym("add-r"), 6, 6, 5], __th_15);
    let __th_17 = cons(vec![sym("add-i"), 7, 6, 4], __th_16);
    let __th_18 = cons(vec![sym("cmp-r"), 7, 4], __th_17);
    cons(vec![sym("bcond"), "ls", lloop], __th_18)
}

/// Emit PNG bpp=1 tight register loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, never loads pp), Paeth (4).
// local
fn xa_r5a_png_bpp1_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5p_b1"], __th_1);
    let __th_3 = cons(vec![sym("cbz"), 4, ".Lr5p_zero"], __th_2);
    let __th_4 = cons(vec![sym("cmp-i"), 0, 1], __th_3);
    let __th_5 = cons(vec![sym("bcond"), "eq", ".Lr5p_b1sub"], __th_4);
    let __th_6 = cons(vec![sym("cmp-i"), 0, 6], __th_5);
    let __th_7 = cons(vec![sym("bcond"), "eq", ".Lr5p_b1sub"], __th_6);
    let __th_8 = cons(vec![sym("cmp-i"), 0, 3], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "eq", ".Lr5p_b1avg"], __th_8);
    let __th_10 = cons(vec![sym("cmp-i"), 0, 5], __th_9);
    let __th_11 = cons(vec![sym("bcond"), "eq", ".Lr5p_b1favg"], __th_10);
    let __th_12 = cons(vec![sym("cmp-i"), 0, 4], __th_11);
    let __th_13 = cons(vec![sym("bcond"), "ne", ".Lr5p_zero"], __th_12);
    let __th_14 = cons(vec![sym("movz"), 6, 0, 0], __th_13);
    let __th_15 = cons(vec![sym("movz"), 7, 0, 0], __th_14);
    let __th_16 = cons(vec![sym("mov-rr"), 8, 4], __th_15);
    let __th_17 = cons(vec![sym("lbl"), ".Lr5p_b1plp"], __th_16);
    let __th_18 = cons(vec![sym("ldr-b"), 9, 3, 0], __th_17);
    let __th_19 = cons(vec![sym("sub-r"), 10, 9, 7], __th_18);
    let __th_20 = cons(vec![sym("sub-r"), 11, 6, 7], __th_19);
    let __th_21 = cons(vec![sym("add-r"), 12, 10, 11], __th_20);
    let __th_22 = cons(vec![sym("cmp-i"), 10, 0], __th_21);
    let __th_23 = cons(vec![sym("bcond"), "ge", ".Lr5p_b1pa"], __th_22);
    let __th_24 = cons(vec![sym("sub-r"), 10, 31, 10], __th_23);
    let __th_25 = cons(vec![sym("lbl"), ".Lr5p_b1pa"], __th_24);
    let __th_26 = cons(vec![sym("cmp-i"), 11, 0], __th_25);
    let __th_27 = cons(vec![sym("bcond"), "ge", ".Lr5p_b1pb"], __th_26);
    let __th_28 = cons(vec![sym("sub-r"), 11, 31, 11], __th_27);
    let __th_29 = cons(vec![sym("lbl"), ".Lr5p_b1pb"], __th_28);
    let __th_30 = cons(vec![sym("cmp-i"), 12, 0], __th_29);
    let __th_31 = cons(vec![sym("bcond"), "ge", ".Lr5p_b1pc"], __th_30);
    let __th_32 = cons(vec![sym("sub-r"), 12, 31, 12], __th_31);
    let __th_33 = cons(vec![sym("lbl"), ".Lr5p_b1pc"], __th_32);
    let __th_34 = cons(vec![sym("mov-rr"), 13, 6], __th_33);
    let __th_35 = cons(vec![sym("cmp-r"), 11, 10], __th_34);
    let __th_36 = cons(vec![sym("bcond"), "ge", ".Lr5p_b1nb"], __th_35);
    let __th_37 = cons(vec![sym("mov-rr"), 10, 11], __th_36);
    let __th_38 = cons(vec![sym("mov-rr"), 13, 9], __th_37);
    let __th_39 = cons(vec![sym("lbl"), ".Lr5p_b1nb"], __th_38);
    let __th_40 = cons(vec![sym("cmp-r"), 12, 10], __th_39);
    let __th_41 = cons(vec![sym("bcond"), "ge", ".Lr5p_b1nc"], __th_40);
    let __th_42 = cons(vec![sym("mov-rr"), 13, 7], __th_41);
    let __th_43 = cons(vec![sym("lbl"), ".Lr5p_b1nc"], __th_42);
    let __th_44 = cons(vec![sym("ldr-b"), 14, 2, 0], __th_43);
    let __th_45 = cons(vec![sym("add-r"), 13, 13, 14], __th_44);
    let __th_46 = cons(vec![sym("ubfm"), 6, 13, 0, 7], __th_45);
    let __th_47 = cons(vec![sym("str-b"), 6, 1, 0], __th_46);
    let __th_48 = cons(vec![sym("mov-rr"), 7, 9], __th_47);
    let __th_49 = cons(vec![sym("add-i"), 1, 1, 1], __th_48);
    let __th_50 = cons(vec![sym("add-i"), 2, 2, 1], __th_49);
    let __th_51 = cons(vec![sym("add-i"), 3, 3, 1], __th_50);
    let __th_52 = cons(vec![sym("sub-i"), 8, 8, 1], __th_51);
    let __th_53 = cons(vec![sym("cbnz"), 8, ".Lr5p_b1plp"], __th_52);
    let __th_54 = cons(vec![sym("mov-rr"), 0, 4], __th_53);
    let __th_55 = cons(vec![sym("b"), ".Lr5p_ret"], __th_54);
    let __th_56 = cons(vec![sym("lbl"), ".Lr5p_b1sub"], __th_55);
    let __th_57 = cons(vec![sym("movz"), 6, 0, 0], __th_56);
    let __th_58 = cons(vec![sym("mov-rr"), 7, 4], __th_57);
    let __th_59 = cons(vec![sym("lbl"), ".Lr5p_b1slp"], __th_58);
    let __th_60 = cons(vec![sym("ldr-b"), 8, 2, 0], __th_59);
    let __th_61 = cons(vec![sym("add-r"), 6, 6, 8], __th_60);
    let __th_62 = cons(vec![sym("ubfm"), 6, 6, 0, 7], __th_61);
    let __th_63 = cons(vec![sym("str-b"), 6, 1, 0], __th_62);
    let __th_64 = cons(vec![sym("add-i"), 1, 1, 1], __th_63);
    let __th_65 = cons(vec![sym("add-i"), 2, 2, 1], __th_64);
    let __th_66 = cons(vec![sym("sub-i"), 7, 7, 1], __th_65);
    let __th_67 = cons(vec![sym("cbnz"), 7, ".Lr5p_b1slp"], __th_66);
    let __th_68 = cons(vec![sym("mov-rr"), 0, 4], __th_67);
    let __th_69 = cons(vec![sym("b"), ".Lr5p_ret"], __th_68);
    let __th_70 = cons(vec![sym("lbl"), ".Lr5p_b1avg"], __th_69);
    let __th_71 = cons(vec![sym("movz"), 6, 0, 0], __th_70);
    let __th_72 = cons(vec![sym("mov-rr"), 7, 4], __th_71);
    let __th_73 = cons(vec![sym("lbl"), ".Lr5p_b1alp"], __th_72);
    let __th_74 = cons(vec![sym("ldr-b"), 8, 2, 0], __th_73);
    let __th_75 = cons(vec![sym("ldr-b"), 9, 3, 0], __th_74);
    let __th_76 = cons(vec![sym("add-r"), 6, 6, 9], __th_75);
    let __th_77 = cons(vec![sym("ubfm"), 6, 6, 1, 63], __th_76);
    let __th_78 = cons(vec![sym("add-r"), 6, 6, 8], __th_77);
    let __th_79 = cons(vec![sym("ubfm"), 6, 6, 0, 7], __th_78);
    let __th_80 = cons(vec![sym("str-b"), 6, 1, 0], __th_79);
    let __th_81 = cons(vec![sym("add-i"), 1, 1, 1], __th_80);
    let __th_82 = cons(vec![sym("add-i"), 2, 2, 1], __th_81);
    let __th_83 = cons(vec![sym("add-i"), 3, 3, 1], __th_82);
    let __th_84 = cons(vec![sym("sub-i"), 7, 7, 1], __th_83);
    let __th_85 = cons(vec![sym("cbnz"), 7, ".Lr5p_b1alp"], __th_84);
    let __th_86 = cons(vec![sym("mov-rr"), 0, 4], __th_85);
    let __th_87 = cons(vec![sym("b"), ".Lr5p_ret"], __th_86);
    let __th_88 = cons(vec![sym("lbl"), ".Lr5p_b1favg"], __th_87);
    let __th_89 = cons(vec![sym("movz"), 6, 0, 0], __th_88);
    let __th_90 = cons(vec![sym("mov-rr"), 7, 4], __th_89);
    let __th_91 = cons(vec![sym("lbl"), ".Lr5p_b1flp"], __th_90);
    let __th_92 = cons(vec![sym("ldr-b"), 8, 2, 0], __th_91);
    let __th_93 = cons(vec![sym("ubfm"), 6, 6, 1, 63], __th_92);
    let __th_94 = cons(vec![sym("add-r"), 6, 6, 8], __th_93);
    let __th_95 = cons(vec![sym("ubfm"), 6, 6, 0, 7], __th_94);
    let __th_96 = cons(vec![sym("str-b"), 6, 1, 0], __th_95);
    let __th_97 = cons(vec![sym("add-i"), 1, 1, 1], __th_96);
    let __th_98 = cons(vec![sym("add-i"), 2, 2, 1], __th_97);
    let __th_99 = cons(vec![sym("sub-i"), 7, 7, 1], __th_98);
    let __th_100 = cons(vec![sym("cbnz"), 7, ".Lr5p_b1flp"], __th_99);
    let __th_101 = cons(vec![sym("mov-rr"), 0, 4], __th_100);
    cons(vec![sym("b"), ".Lr5p_ret"], __th_101)
}

/// Emit AArch64 `flt 7` (pal8 RGB24 single/multi-row, nrows=x15), `flt 8` (pal8 RGBA32), `flt 12` (i32->u8 + bpp=3 2-lit pack).
/// Entry: x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=nrows (for flt 7). Uses only caller-saved x0..x17 + v0..v1!
// local
fn xa_r5a_png_ext_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_pal8_rgb"], __th_1);
    let __th_3 = cons(vec![sym("movz"), 10, 0, 0], __th_2);
    let __th_4 = cons(vec![sym("lbl"), ".Lr5a_p8_row"], __th_3);
    let __th_5 = cons(vec![sym("cbz"), 15, ".Lr5a_p8_go"], __th_4);
    let __th_6 = cons(vec![sym("ldr-b"), 6, 2, 0], __th_5);
    let __th_7 = cons(vec![sym("cbnz"), 6, ".Lr5a_p8_oob"], __th_6);
    let __th_8 = cons(vec![sym("add-i"), 2, 2, 1], __th_7);
    let __th_9 = cons(vec![sym("lbl"), ".Lr5a_p8_go"], __th_8);
    let __th_10 = cons(vec![sym("mov-rr"), 9, 4], __th_9);
    let __th_11 = cons(vec![sym("lbl"), ".Lr5a_p8_q"], __th_10);
    let __th_12 = cons(vec![sym("cmp-i"), 9, 5], __th_11);
    let __th_13 = cons(vec![sym("bcond"), "lo", ".Lr5a_p8_t"], __th_12);
    let __th_14 = cons(vec![sym("ldr-b"), 11, 2, 0], __th_13);
    let __th_15 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_14);
    let __th_16 = cons(vec![sym("orr-r"), 10, 10, 12], __th_15);
    let __th_17 = cons(vec![sym("str-w"), 12, 1, 0], __th_16);
    let __th_18 = cons(vec![sym("ldr-b"), 11, 2, 1], __th_17);
    let __th_19 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_18);
    let __th_20 = cons(vec![sym("orr-r"), 10, 10, 12], __th_19);
    let __th_21 = cons(vec![sym("add-i"), 6, 1, 3], __th_20);
    let __th_22 = cons(vec![sym("str-w"), 12, 6, 0], __th_21);
    let __th_23 = cons(vec![sym("ldr-b"), 11, 2, 2], __th_22);
    let __th_24 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_23);
    let __th_25 = cons(vec![sym("orr-r"), 10, 10, 12], __th_24);
    let __th_26 = cons(vec![sym("add-i"), 6, 1, 6], __th_25);
    let __th_27 = cons(vec![sym("str-w"), 12, 6, 0], __th_26);
    let __th_28 = cons(vec![sym("ldr-b"), 11, 2, 3], __th_27);
    let __th_29 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_28);
    let __th_30 = cons(vec![sym("orr-r"), 10, 10, 12], __th_29);
    let __th_31 = cons(vec![sym("add-i"), 6, 1, 9], __th_30);
    let __th_32 = cons(vec![sym("str-w"), 12, 6, 0], __th_31);
    let __th_33 = cons(vec![sym("add-i"), 2, 2, 4], __th_32);
    let __th_34 = cons(vec![sym("add-i"), 1, 1, 12], __th_33);
    let __th_35 = cons(vec![sym("sub-i"), 9, 9, 4], __th_34);
    let __th_36 = cons(vec![sym("b"), ".Lr5a_p8_q"], __th_35);
    let __th_37 = cons(vec![sym("lbl"), ".Lr5a_p8_t"], __th_36);
    let __th_38 = cons(vec![sym("cbz"), 9, ".Lr5a_p8_rdn"], __th_37);
    let __th_39 = cons(vec![sym("ldr-b"), 11, 2, 0], __th_38);
    let __th_40 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_39);
    let __th_41 = cons(vec![sym("orr-r"), 10, 10, 12], __th_40);
    let __th_42 = cons(vec![sym("str-h"), 12, 1, 0], __th_41);
    let __th_43 = cons(vec![sym("ubfm"), 13, 12, 16, 23], __th_42);
    let __th_44 = cons(vec![sym("str-b"), 13, 1, 2], __th_43);
    let __th_45 = cons(vec![sym("add-i"), 2, 2, 1], __th_44);
    let __th_46 = cons(vec![sym("add-i"), 1, 1, 3], __th_45);
    let __th_47 = cons(vec![sym("sub-i"), 9, 9, 1], __th_46);
    let __th_48 = cons(vec![sym("b"), ".Lr5a_p8_t"], __th_47);
    let __th_49 = cons(vec![sym("lbl"), ".Lr5a_p8_rdn"], __th_48);
    let __th_50 = cons(vec![sym("cmp-i"), 15, 1], __th_49);
    let __th_51 = cons(vec![sym("bcond"), "le", ".Lr5a_p8_end"], __th_50);
    let __th_52 = cons(vec![sym("sub-i"), 15, 15, 1], __th_51);
    let __th_53 = cons(vec![sym("b"), ".Lr5a_p8_row"], __th_52);
    let __th_54 = cons(vec![sym("lbl"), ".Lr5a_p8_end"], __th_53);
    let __th_55 = cons(vec![sym("sbfm"), 10, 10, 0, 31], __th_54);
    let __th_56 = cons(vec![sym("cmp-i"), 10, 0], __th_55);
    let __th_57 = cons(vec![sym("bcond"), "lt", ".Lr5a_p8_oob"], __th_56);
    let __th_58 = cons(vec![sym("mov-rr"), 0, 4], __th_57);
    let __th_59 = cons(vec![sym("b"), ".Lr5a_ext_r"], __th_58);
    let __th_60 = cons(vec![sym("lbl"), ".Lr5a_p8_oob"], __th_59);
    let __th_61 = cons(vec![sym("movz"), 0, 1, 0], __th_60);
    let __th_62 = cons(vec![sym("sub-r"), 0, 31, 0], __th_61);
    let __th_63 = cons(vec![sym("b"), ".Lr5a_ext_r"], __th_62);
    let __th_64 = cons(vec![sym("lbl"), ".Lr5a_pal8_rgba"], __th_63);
    let __th_65 = cons(vec![sym("mov-rr"), 9, 4], __th_64);
    let __th_66 = cons(vec![sym("lbl"), ".Lr5a_p8a_q"], __th_65);
    let __th_67 = cons(vec![sym("cmp-i"), 9, 4], __th_66);
    let __th_68 = cons(vec![sym("bcond"), "lo", ".Lr5a_p8a_t"], __th_67);
    let __th_69 = cons(vec![sym("ldr-b"), 11, 2, 0], __th_68);
    let __th_70 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_69);
    let __th_71 = cons(vec![sym("str-w"), 12, 1, 0], __th_70);
    let __th_72 = cons(vec![sym("ldr-b"), 11, 2, 1], __th_71);
    let __th_73 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_72);
    let __th_74 = cons(vec![sym("str-w"), 12, 1, 4], __th_73);
    let __th_75 = cons(vec![sym("ldr-b"), 11, 2, 2], __th_74);
    let __th_76 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_75);
    let __th_77 = cons(vec![sym("str-w"), 12, 1, 8], __th_76);
    let __th_78 = cons(vec![sym("ldr-b"), 11, 2, 3], __th_77);
    let __th_79 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_78);
    let __th_80 = cons(vec![sym("str-w"), 12, 1, 12], __th_79);
    let __th_81 = cons(vec![sym("add-i"), 2, 2, 4], __th_80);
    let __th_82 = cons(vec![sym("add-i"), 1, 1, 16], __th_81);
    let __th_83 = cons(vec![sym("sub-i"), 9, 9, 4], __th_82);
    let __th_84 = cons(vec![sym("b"), ".Lr5a_p8a_q"], __th_83);
    let __th_85 = cons(vec![sym("lbl"), ".Lr5a_p8a_t"], __th_84);
    let __th_86 = cons(vec![sym("cbz"), 9, ".Lr5a_p8a_end"], __th_85);
    let __th_87 = cons(vec![sym("ldr-b"), 11, 2, 0], __th_86);
    let __th_88 = cons(vec![sym("ldr-rw"), 12, 3, 11, 1], __th_87);
    let __th_89 = cons(vec![sym("str-w"), 12, 1, 0], __th_88);
    let __th_90 = cons(vec![sym("add-i"), 2, 2, 1], __th_89);
    let __th_91 = cons(vec![sym("add-i"), 1, 1, 4], __th_90);
    let __th_92 = cons(vec![sym("sub-i"), 9, 9, 1], __th_91);
    let __th_93 = cons(vec![sym("b"), ".Lr5a_p8a_t"], __th_92);
    let __th_94 = cons(vec![sym("lbl"), ".Lr5a_p8a_end"], __th_93);
    let __th_95 = cons(vec![sym("mov-rr"), 0, 4], __th_94);
    let __th_96 = cons(vec![sym("b"), ".Lr5a_ext_r"], __th_95);
    let __th_97 = cons(vec![sym("lbl"), ".Lr5a_i32u8"], __th_96);
    let __th_98 = cons(vec![sym("cmp-i"), 5, 0], __th_97);
    let __th_99 = cons(vec![sym("bcond"), "eq", ".Lr5a_i32c"], __th_98);
    let __th_100 = cons(vec![sym("cmp-i"), 5, 3], __th_99);
    let __th_101 = cons(vec![sym("bcond"), "ne", ".Lr5a_i32sw"], __th_100);
    let __th_102 = cons(vec![sym("lbl"), ".Lr5a_i32c"], __th_101);
    let __th_103 = cons(vec![sym("mov-rr"), 7, 1], __th_102);
    let __th_104 = cons(vec![sym("mov-rr"), 9, 4], __th_103);
    let __th_105 = cons(vec![sym("lbl"), ".Lr5a_i32q"], __th_104);
    let __th_106 = cons(vec![sym("cmp-i"), 9, 4], __th_105);
    let __th_107 = cons(vec![sym("bcond"), "lo", ".Lr5a_i32s"], __th_106);
    let __th_108 = cons(xa_r5a_r2(1019282432, 0, 2), __th_107);
    let __th_109 = cons(xa_r5a_r2(1015088128, 0, 1), __th_108);
    let __th_110 = cons(vec![sym("sub-i"), 9, 9, 4], __th_109);
    let __th_111 = cons(vec![sym("b"), ".Lr5a_i32q"], __th_110);
    let __th_112 = cons(vec![sym("lbl"), ".Lr5a_i32s"], __th_111);
    let __th_113 = cons(vec![sym("cbz"), 9, ".Lr5a_i32p2"], __th_112);
    let __th_114 = cons(vec![sym("ldr-w"), 11, 2, 0], __th_113);
    let __th_115 = cons(vec![sym("str-w"), 11, 1, 0], __th_114);
    let __th_116 = cons(vec![sym("add-i"), 2, 2, 4], __th_115);
    let __th_117 = cons(vec![sym("add-i"), 1, 1, 4], __th_116);
    let __th_118 = cons(vec![sym("sub-i"), 9, 9, 1], __th_117);
    let __th_119 = cons(vec![sym("b"), ".Lr5a_i32s"], __th_118);
    let __th_120 = cons(vec![sym("lbl"), ".Lr5a_i32p2"], __th_119);
    let __th_121 = cons(vec![sym("cmp-i"), 5, 3], __th_120);
    let __th_122 = cons(vec![sym("bcond"), "ne", ".Lr5a_i32dn"], __th_121);
    let __th_123 = cons(vec![sym("movz"), 9, 2047, 0], __th_122);
    let __th_124 = cons(vec![sym("movz"), 14, 256, 1], __th_123);
    let __th_125 = cons(vec![sym("movz"), 15, 512, 1], __th_124);
    let __th_126 = cons(vec![sym("lbl"), ".Lr5a_p2lp"], __th_125);
    let __th_127 = cons(vec![sym("ldr-rw"), 11, 7, 9, 1], __th_126);
    let __th_128 = cons(vec![sym("sub-r"), 12, 11, 14], __th_127);
    let __th_129 = cons(vec![sym("cmp-r"), 12, 14], __th_128);
    let __th_130 = cons(vec![sym("bcond"), "hs", ".Lr5a_p2nx"], __th_129);
    let __th_131 = cons(vec![sym("ubfm"), 12, 11, 0, 3], __th_130);
    let __th_132 = cons(vec![sym("cmp-i"), 12, 10], __th_131);
    let __th_133 = cons(vec![sym("bcond"), "hi", ".Lr5a_p2nx"], __th_132);
    let __th_134 = cons(vec![sym("lsrv"), 13, 9, 12], __th_133);
    let __th_135 = cons(vec![sym("ldr-rw"), 13, 7, 13, 1], __th_134);
    let __th_136 = cons(vec![sym("sub-r"), 16, 13, 14], __th_135);
    let __th_137 = cons(vec![sym("cmp-r"), 16, 14], __th_136);
    let __th_138 = cons(vec![sym("bcond"), "hs", ".Lr5a_p2nx"], __th_137);
    let __th_139 = cons(vec![sym("ubfm"), 16, 13, 0, 3], __th_138);
    let __th_140 = cons(vec![sym("add-r"), 12, 12, 16], __th_139);
    let __th_141 = cons(vec![sym("cmp-i"), 12, 11], __th_140);
    let __th_142 = cons(vec![sym("bcond"), "hi", ".Lr5a_p2nx"], __th_141);
    let __th_143 = cons(vec![sym("ubfm"), 11, 11, 8, 15], __th_142);
    let __th_144 = cons(vec![sym("orr-r-lsl"), 12, 12, 11, 8], __th_143);
    let __th_145 = cons(vec![sym("ubfm"), 13, 13, 8, 15], __th_144);
    let __th_146 = cons(vec![sym("orr-r-lsl"), 12, 12, 13, 16], __th_145);
    let __th_147 = cons(vec![sym("orr-r"), 12, 12, 15], __th_146);
    let __th_148 = cons(vec![sym("str-rw"), 12, 7, 9, 1], __th_147);
    let __th_149 = cons(vec![sym("lbl"), ".Lr5a_p2nx"], __th_148);
    let __th_150 = cons(vec![sym("sub-i"), 9, 9, 1], __th_149);
    let __th_151 = cons(vec![sym("cmp-i"), 9, 0], __th_150);
    let __th_152 = cons(vec![sym("bcond"), "ge", ".Lr5a_p2lp"], __th_151);
    let __th_153 = cons(vec![sym("lbl"), ".Lr5a_i32dn"], __th_152);
    let __th_154 = cons(vec![sym("mov-rr"), 0, 4], __th_153);
    let __th_155 = cons(vec![sym("b"), ".Lr5a_ext_r"], __th_154);
    let __th_156 = cons(vec![sym("lbl"), ".Lr5a_i32sw"], __th_155);
    let __th_157 = cons(vec![sym("mov-rr"), 9, 4], __th_156);
    let __th_158 = cons(vec![sym("lbl"), ".Lr5a_swlp"], __th_157);
    let __th_159 = cons(vec![sym("cbz"), 9, ".Lr5a_i32dn"], __th_158);
    let __th_160 = cons(vec![sym("ldr-w"), 11, 2, 0], __th_159);
    let __th_161 = cons(vec![sym("ubfm"), 12, 11, 0, 7], __th_160);
    let __th_162 = cons(vec![sym("ubfm"), 13, 11, 8, 15], __th_161);
    let __th_163 = cons(vec![sym("ubfm"), 14, 11, 16, 23], __th_162);
    let __th_164 = cons(vec![sym("ubfm"), 15, 11, 24, 31], __th_163);
    let __th_165 = cons(vec![sym("cmp-i"), 5, 2], __th_164);
    let __th_166 = cons(vec![sym("bcond"), "ne", ".Lr5a_swnog"], __th_165);
    let __th_167 = cons(vec![sym("add-r"), 12, 12, 13], __th_166);
    let __th_168 = cons(vec![sym("ubfm"), 12, 12, 0, 7], __th_167);
    let __th_169 = cons(vec![sym("add-r"), 14, 14, 13], __th_168);
    let __th_170 = cons(vec![sym("ubfm"), 14, 14, 0, 7], __th_169);
    let __th_171 = cons(vec![sym("lbl"), ".Lr5a_swnog"], __th_170);
    let __th_172 = cons(vec![sym("orr-r-lsl"), 14, 14, 13, 8], __th_171);
    let __th_173 = cons(vec![sym("orr-r-lsl"), 14, 14, 12, 16], __th_172);
    let __th_174 = cons(vec![sym("orr-r-lsl"), 14, 14, 15, 24], __th_173);
    let __th_175 = cons(vec![sym("str-w"), 14, 1, 0], __th_174);
    let __th_176 = cons(vec![sym("add-i"), 2, 2, 4], __th_175);
    let __th_177 = cons(vec![sym("add-i"), 1, 1, 4], __th_176);
    let __th_178 = cons(vec![sym("sub-i"), 9, 9, 1], __th_177);
    cons(vec![sym("b"), ".Lr5a_swlp"], __th_178)
}

/// Emit one unrolled branchless 1-lit/2-lit 11-bit lookup step for AArch64 flt 13 (x9=bb, x10=bc, x3=lt, x7=out).
/// Uses x11=entry, x12/x13 scratch, x17=0x01000000, x16=0x02000000 (hoisted once per call!).
// local
fn xa_r5a_inf_lit_step(mlbl: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("ubfm"), 11, 9, 0, 10], __th_1);
    let __th_3 = cons(vec![sym("ldr-rw"), 11, 3, 11, 1], __th_2);
    let __th_4 = cons(vec![sym("sub-r"), 12, 11, 17], __th_3);
    let __th_5 = cons(vec![sym("cmp-r"), 12, 16], __th_4);
    let __th_6 = cons(vec![sym("bcond"), "hs", mlbl], __th_5);
    let __th_7 = cons(vec![sym("ubfm"), 12, 11, 0, 3], __th_6);
    let __th_8 = cons(vec![sym("lsrv"), 9, 9, 12], __th_7);
    let __th_9 = cons(vec![sym("sub-r"), 10, 10, 12], __th_8);
    let __th_10 = cons(vec![sym("ubfm"), 12, 11, 8, 23], __th_9);
    let __th_11 = cons(vec![sym("str-h"), 12, 7, 0], __th_10);
    let __th_12 = cons(vec![sym("ubfm"), 12, 11, 24, 31], __th_11);
    cons(vec![sym("add-r"), 7, 7, 12], __th_12)
}

/// Emit AArch64 `flt 13` (R5 DEFLATE fast inflate): zero stack frame (uses x0..x17 + v0), branchless 64b refill,
/// 3x unrolled 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, 16B NEON match copy + dup.16b/8h/4s dist=1/2/3/4 RLE!
/// Entry: x1=dp, x2=rp(s_base), x3=pp(lt 16384B), x4=ocap. State at [x1+x4]: bp, olen, lb, ol.
// local
fn xa_r5a_inflate_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_inf"], __th_1);
    let __th_3 = cons(vec![sym("add-r"), 4, 1, 4], __th_2);
    let __th_4 = cons(vec![sym("ldr-x"), 11, 4, 0], __th_3);
    let __th_5 = cons(vec![sym("ldr-x"), 7, 4, 8], __th_4);
    let __th_6 = cons(vec![sym("ldr-x"), 6, 4, 16], __th_5);
    let __th_7 = cons(vec![sym("ldr-x"), 8, 4, 24], __th_6);
    let __th_8 = cons(vec![sym("add-r"), 7, 1, 7], __th_7);
    let __th_9 = cons(vec![sym("add-r"), 8, 1, 8], __th_8);
    let __th_10 = cons(vec![sym("ubfm"), 6, 6, 3, 63], __th_9);
    let __th_11 = cons(vec![sym("add-r"), 6, 2, 6], __th_10);
    let __th_12 = cons(vec![sym("ubfm"), 5, 11, 3, 63], __th_11);
    let __th_13 = cons(vec![sym("add-r"), 5, 2, 5], __th_12);
    let __th_14 = cons(vec![sym("movz"), 9, 0, 0], __th_13);
    let __th_15 = cons(vec![sym("movz"), 10, 0, 0], __th_14);
    let __th_16 = cons(vec![sym("ubfm"), 12, 11, 0, 2], __th_15);
    let __th_17 = cons(vec![sym("cbz"), 12, ".Lr5a_inf_go"], __th_16);
    let __th_18 = cons(vec![sym("ldr-b"), 9, 5, 0], __th_17);
    let __th_19 = cons(vec![sym("lsrv"), 9, 9, 12], __th_18);
    let __th_20 = cons(vec![sym("movz"), 10, 8, 0], __th_19);
    let __th_21 = cons(vec![sym("sub-r"), 10, 10, 12], __th_20);
    let __th_22 = cons(vec![sym("add-i"), 5, 5, 1], __th_21);
    let __th_23 = cons(vec![sym("lbl"), ".Lr5a_inf_go"], __th_22);
    let __th_24 = cons(vec![sym("movz"), 17, 256, 1], __th_23);
    let __th_25 = cons(vec![sym("movz"), 16, 512, 1], __th_24);
    let __th_26 = cons(vec![sym("lbl"), ".Lr5a_inf_lp"], __th_25);
    let __th_27 = cons(vec![sym("cmp-r"), 5, 6], __th_26);
    let __th_28 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_27);
    let __th_29 = cons(vec![sym("cmp-r"), 7, 8], __th_28);
    let __th_30 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_29);
    let __th_31 = cons(vec![sym("ldr-x"), 12, 5, 0], __th_30);
    let __th_32 = cons(vec![sym("lslv"), 12, 12, 10], __th_31);
    let __th_33 = cons(vec![sym("orr-r"), 9, 9, 12], __th_32);
    let __th_34 = cons(vec![sym("movz"), 12, 63, 0], __th_33);
    let __th_35 = cons(vec![sym("sub-r"), 12, 12, 10], __th_34);
    let __th_36 = cons(vec![sym("ubfm"), 12, 12, 3, 63], __th_35);
    let __th_37 = cons(vec![sym("add-r"), 5, 5, 12], __th_36);
    let __th_38 = cons(vec![sym("movz"), 12, 56, 0], __th_37);
    let __th_39 = cons(vec![sym("orr-r"), 10, 10, 12], __th_38);
    let __th_40 = xa_r5a_inf_lit_step(".Lr5a_inf_m0", __th_39);
    let __th_41 = xa_r5a_inf_lit_step(".Lr5a_inf_m", __th_40);
    let __th_42 = xa_r5a_inf_lit_step(".Lr5a_inf_m", __th_41);
    let __th_43 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_42);
    let __th_44 = cons(vec![sym("lbl"), ".Lr5a_inf_m"], __th_43);
    let __th_45 = cons(vec![sym("movz"), 12, 2048, 1], __th_44);
    let __th_46 = cons(vec![sym("cmp-r"), 11, 12], __th_45);
    let __th_47 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_46);
    let __th_48 = cons(vec![sym("cmp-i"), 10, 44], __th_47);
    let __th_49 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_mr"], __th_48);
    let __th_50 = cons(vec![sym("cmp-r"), 5, 6], __th_49);
    let __th_51 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_50);
    let __th_52 = cons(vec![sym("ldr-x"), 12, 5, 0], __th_51);
    let __th_53 = cons(vec![sym("lslv"), 12, 12, 10], __th_52);
    let __th_54 = cons(vec![sym("orr-r"), 9, 9, 12], __th_53);
    let __th_55 = cons(vec![sym("movz"), 12, 63, 0], __th_54);
    let __th_56 = cons(vec![sym("sub-r"), 12, 12, 10], __th_55);
    let __th_57 = cons(vec![sym("ubfm"), 12, 12, 3, 63], __th_56);
    let __th_58 = cons(vec![sym("add-r"), 5, 5, 12], __th_57);
    let __th_59 = cons(vec![sym("movz"), 12, 56, 0], __th_58);
    let __th_60 = cons(vec![sym("orr-r"), 10, 10, 12], __th_59);
    let __th_61 = cons(vec![sym("b"), ".Lr5a_inf_mr"], __th_60);
    let __th_62 = cons(vec![sym("lbl"), ".Lr5a_inf_m0"], __th_61);
    let __th_63 = cons(vec![sym("movz"), 12, 2048, 1], __th_62);
    let __th_64 = cons(vec![sym("cmp-r"), 11, 12], __th_63);
    let __th_65 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_64);
    let __th_66 = cons(vec![sym("lbl"), ".Lr5a_inf_mr"], __th_65);
    let __th_67 = cons(vec![sym("movz"), 12, 8192, 1], __th_66);
    let __th_68 = cons(vec![sym("cmp-r"), 11, 12], __th_67);
    let __th_69 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_mgo"], __th_68);
    let __th_70 = cons(vec![sym("ubfm"), 12, 11, 0, 3], __th_69);
    let __th_71 = cons(vec![sym("cmp-i"), 12, 1], __th_70);
    let __th_72 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_71);
    let __th_73 = cons(vec![sym("cmp-i"), 12, 4], __th_72);
    let __th_74 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_73);
    let __th_75 = cons(vec![sym("ubfm"), 13, 11, 4, 15], __th_74);
    let __th_76 = cons(vec![sym("movz"), 14, 1, 0], __th_75);
    let __th_77 = cons(vec![sym("lslv"), 14, 14, 12], __th_76);
    let __th_78 = cons(vec![sym("sub-i"), 14, 14, 1], __th_77);
    let __th_79 = cons(vec![sym("ubfm"), 15, 9, 11, 63], __th_78);
    let __th_80 = cons(vec![sym("and-r"), 15, 15, 14], __th_79);
    let __th_81 = cons(vec![sym("add-r"), 13, 13, 15], __th_80);
    let __th_82 = cons(vec![sym("cmp-i"), 13, 3072], __th_81);
    let __th_83 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_82);
    let __th_84 = cons(vec![sym("ldr-rw"), 11, 3, 13, 1], __th_83);
    let __th_85 = cons(vec![sym("movz"), 12, 2048, 1], __th_84);
    let __th_86 = cons(vec![sym("cmp-r"), 11, 12], __th_85);
    let __th_87 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_mgo"], __th_86);
    let __th_88 = cons(vec![sym("sub-r"), 12, 11, 17], __th_87);
    let __th_89 = cons(vec![sym("cmp-r"), 12, 17], __th_88);
    let __th_90 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_89);
    let __th_91 = cons(vec![sym("ubfm"), 12, 11, 0, 3], __th_90);
    let __th_92 = cons(vec![sym("cmp-i"), 12, 12], __th_91);
    let __th_93 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_dn"], __th_92);
    let __th_94 = cons(vec![sym("ubfm"), 13, 11, 8, 15], __th_93);
    let __th_95 = cons(vec![sym("str-b"), 13, 7, 0], __th_94);
    let __th_96 = cons(vec![sym("add-i"), 7, 7, 1], __th_95);
    let __th_97 = cons(vec![sym("lsrv"), 9, 9, 12], __th_96);
    let __th_98 = cons(vec![sym("sub-r"), 10, 10, 12], __th_97);
    let __th_99 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_98);
    let __th_100 = cons(vec![sym("lbl"), ".Lr5a_inf_mgo"], __th_99);
    let __th_101 = cons(vec![sym("movz"), 12, 4096, 1], __th_100);
    let __th_102 = cons(vec![sym("cmp-r"), 11, 12], __th_101);
    let __th_103 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_102);
    let __th_104 = cons(vec![sym("ubfm"), 12, 11, 0, 3], __th_103);
    let __th_105 = cons(vec![sym("cbz"), 12, ".Lr5a_inf_dn"], __th_104);
    let __th_106 = cons(vec![sym("ubfm"), 13, 11, 22, 24], __th_105);
    let __th_107 = cons(vec![sym("lsrv"), 14, 9, 12], __th_106);
    let __th_108 = cons(vec![sym("add-r"), 15, 12, 13], __th_107);
    let __th_109 = cons(vec![sym("movz"), 0, 1, 0], __th_108);
    let __th_110 = cons(vec![sym("lslv"), 0, 0, 13], __th_109);
    let __th_111 = cons(vec![sym("sub-i"), 0, 0, 1], __th_110);
    let __th_112 = cons(vec![sym("and-r"), 14, 14, 0], __th_111);
    let __th_113 = cons(vec![sym("ubfm"), 11, 11, 13, 21], __th_112);
    let __th_114 = cons(vec![sym("add-r"), 11, 11, 14], __th_113);
    let __th_115 = cons(vec![sym("sub-i"), 12, 11, 1], __th_114);
    let __th_116 = cons(vec![sym("cmp-i"), 12, 257], __th_115);
    let __th_117 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_116);
    let __th_118 = cons(vec![sym("lsrv"), 14, 9, 15], __th_117);
    let __th_119 = cons(vec![sym("ubfm"), 12, 14, 0, 9], __th_118);
    let __th_120 = cons(vec![sym("add-i12"), 13, 3, 3], __th_119);
    let __th_121 = cons(vec![sym("ldr-rw"), 12, 13, 12, 1], __th_120);
    let __th_122 = cons(vec![sym("sub-i"), 13, 12, 1], __th_121);
    let __th_123 = cons(vec![sym("movz"), 0, 4096, 1], __th_122);
    let __th_124 = cons(vec![sym("sub-i"), 0, 0, 1], __th_123);
    let __th_125 = cons(vec![sym("cmp-r"), 13, 0], __th_124);
    let __th_126 = cons(vec![sym("bcond"), "hs", ".Lr5a_inf_dn"], __th_125);
    let __th_127 = cons(vec![sym("ubfm"), 13, 12, 0, 3], __th_126);
    let __th_128 = cons(vec![sym("cbz"), 13, ".Lr5a_inf_dn"], __th_127);
    let __th_129 = cons(vec![sym("lsrv"), 14, 14, 13], __th_128);
    let __th_130 = cons(vec![sym("ubfm"), 0, 12, 24, 27], __th_129);
    let __th_131 = cons(vec![sym("add-r"), 15, 15, 13], __th_130);
    let __th_132 = cons(vec![sym("add-r"), 15, 15, 0], __th_131);
    let __th_133 = cons(vec![sym("cmp-r"), 15, 10], __th_132);
    let __th_134 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_133);
    let __th_135 = cons(vec![sym("movz"), 13, 1, 0], __th_134);
    let __th_136 = cons(vec![sym("lslv"), 13, 13, 0], __th_135);
    let __th_137 = cons(vec![sym("sub-i"), 13, 13, 1], __th_136);
    let __th_138 = cons(vec![sym("and-r"), 14, 14, 13], __th_137);
    let __th_139 = cons(vec![sym("ubfm"), 12, 12, 9, 23], __th_138);
    let __th_140 = cons(vec![sym("add-r"), 12, 12, 14], __th_139);
    let __th_141 = cons(vec![sym("cbz"), 12, ".Lr5a_inf_dn"], __th_140);
    let __th_142 = cons(vec![sym("sub-r"), 13, 7, 1], __th_141);
    let __th_143 = cons(vec![sym("cmp-r"), 12, 13], __th_142);
    let __th_144 = cons(vec![sym("bcond"), "hi", ".Lr5a_inf_dn"], __th_143);
    let __th_145 = cons(vec![sym("lsrv"), 9, 9, 15], __th_144);
    let __th_146 = cons(vec![sym("sub-r"), 10, 10, 15], __th_145);
    let __th_147 = cons(vec![sym("mov-rr"), 14, 7], __th_146);
    let __th_148 = cons(vec![sym("add-r"), 7, 7, 11], __th_147);
    let __th_149 = cons(vec![sym("sub-r"), 13, 14, 12], __th_148);
    let __th_150 = cons(vec![sym("cmp-i"), 12, 16], __th_149);
    let __th_151 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_csm"], __th_150);
    let __th_152 = cons(xa_r5a_r2(1019282432, 0, 13), __th_151);
    let __th_153 = cons(xa_r5a_r2(1015088128, 0, 14), __th_152);
    let __th_154 = cons(vec![sym("cmp-i"), 11, 16], __th_153);
    let __th_155 = cons(vec![sym("bcond"), "le", ".Lr5a_inf_lp"], __th_154);
    let __th_156 = cons(vec![sym("lbl"), ".Lr5a_inf_c16"], __th_155);
    let __th_157 = cons(vec![sym("sub-i"), 11, 11, 16], __th_156);
    let __th_158 = cons(xa_r5a_r2(1019282432, 0, 13), __th_157);
    let __th_159 = cons(xa_r5a_r2(1015088128, 0, 14), __th_158);
    let __th_160 = cons(vec![sym("cmp-i"), 11, 16], __th_159);
    let __th_161 = cons(vec![sym("bcond"), "gt", ".Lr5a_inf_c16"], __th_160);
    let __th_162 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_161);
    let __th_163 = cons(vec![sym("lbl"), ".Lr5a_inf_csm"], __th_162);
    let __th_164 = cons(vec![sym("cmp-i"), 12, 1], __th_163);
    let __th_165 = cons(vec![sym("bcond"), "ne", ".Lr5a_inf_d2"], __th_164);
    let __th_166 = cons(vec![sym("ldr-b"), 15, 13, 0], __th_165);
    let __th_167 = cons(xa_r5a_r2(1308691456, 0, 15), __th_166);
    let __th_168 = cons(vec![sym("b"), ".Lr5a_inf_rle"], __th_167);
    let __th_169 = cons(vec![sym("lbl"), ".Lr5a_inf_d2"], __th_168);
    let __th_170 = cons(vec![sym("cmp-i"), 12, 2], __th_169);
    let __th_171 = cons(vec![sym("bcond"), "ne", ".Lr5a_inf_d4"], __th_170);
    let __th_172 = cons(vec![sym("ldr-h"), 15, 13, 0], __th_171);
    let __th_173 = cons(xa_r5a_r2(1308756992, 0, 15), __th_172);
    let __th_174 = cons(vec![sym("b"), ".Lr5a_inf_rle"], __th_173);
    let __th_175 = cons(vec![sym("lbl"), ".Lr5a_inf_d4"], __th_174);
    let __th_176 = cons(vec![sym("cmp-i"), 12, 4], __th_175);
    let __th_177 = cons(vec![sym("bcond"), "ne", ".Lr5a_inf_d3"], __th_176);
    let __th_178 = cons(vec![sym("ldr-w"), 15, 13, 0], __th_177);
    let __th_179 = cons(xa_r5a_r2(1308888064, 0, 15), __th_178);
    let __th_180 = cons(vec![sym("lbl"), ".Lr5a_inf_rle"], __th_179);
    let __th_181 = cons(xa_r5a_r2(1015088128, 0, 14), __th_180);
    let __th_182 = cons(vec![sym("cmp-i"), 11, 16], __th_181);
    let __th_183 = cons(vec![sym("bcond"), "le", ".Lr5a_inf_lp"], __th_182);
    let __th_184 = cons(vec![sym("lbl"), ".Lr5a_inf_rlp"], __th_183);
    let __th_185 = cons(vec![sym("sub-i"), 11, 11, 16], __th_184);
    let __th_186 = cons(xa_r5a_r2(1015088128, 0, 14), __th_185);
    let __th_187 = cons(vec![sym("cmp-i"), 11, 16], __th_186);
    let __th_188 = cons(vec![sym("bcond"), "gt", ".Lr5a_inf_rlp"], __th_187);
    let __th_189 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_188);
    let __th_190 = cons(vec![sym("lbl"), ".Lr5a_inf_d3"], __th_189);
    let __th_191 = cons(vec![sym("cmp-i"), 12, 3], __th_190);
    let __th_192 = cons(vec![sym("bcond"), "ne", ".Lr5a_inf_d8"], __th_191);
    let __th_193 = cons(vec![sym("ldr-w"), 15, 13, 0], __th_192);
    let __th_194 = cons(vec![sym("ubfm"), 15, 15, 0, 23], __th_193);
    let __th_195 = cons(vec![sym("orr-r-lsl"), 15, 15, 15, 24], __th_194);
    let __th_196 = cons(vec![sym("lbl"), ".Lr5a_inf_r3"], __th_195);
    let __th_197 = cons(vec![sym("str-x"), 15, 14, 0], __th_196);
    let __th_198 = cons(vec![sym("add-i"), 14, 14, 6], __th_197);
    let __th_199 = cons(vec![sym("sub-i"), 11, 11, 6], __th_198);
    let __th_200 = cons(vec![sym("cmp-i"), 11, 0], __th_199);
    let __th_201 = cons(vec![sym("bcond"), "gt", ".Lr5a_inf_r3"], __th_200);
    let __th_202 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_201);
    let __th_203 = cons(vec![sym("lbl"), ".Lr5a_inf_d8"], __th_202);
    let __th_204 = cons(vec![sym("cmp-i"), 12, 8], __th_203);
    let __th_205 = cons(vec![sym("bcond"), "lo", ".Lr5a_inf_d1"], __th_204);
    let __th_206 = cons(vec![sym("lbl"), ".Lr5a_inf_c8"], __th_205);
    let __th_207 = cons(vec![sym("ldr-x"), 15, 13, 0], __th_206);
    let __th_208 = cons(vec![sym("str-x"), 15, 14, 0], __th_207);
    let __th_209 = cons(vec![sym("add-i"), 13, 13, 8], __th_208);
    let __th_210 = cons(vec![sym("add-i"), 14, 14, 8], __th_209);
    let __th_211 = cons(vec![sym("sub-i"), 11, 11, 8], __th_210);
    let __th_212 = cons(vec![sym("cmp-i"), 11, 0], __th_211);
    let __th_213 = cons(vec![sym("bcond"), "gt", ".Lr5a_inf_c8"], __th_212);
    let __th_214 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_213);
    let __th_215 = cons(vec![sym("lbl"), ".Lr5a_inf_d1"], __th_214);
    let __th_216 = cons(vec![sym("ldr-b"), 15, 13, 0], __th_215);
    let __th_217 = cons(vec![sym("str-b"), 15, 14, 0], __th_216);
    let __th_218 = cons(vec![sym("add-i"), 13, 13, 1], __th_217);
    let __th_219 = cons(vec![sym("add-i"), 14, 14, 1], __th_218);
    let __th_220 = cons(vec![sym("sub-i"), 11, 11, 1], __th_219);
    let __th_221 = cons(vec![sym("cmp-i"), 11, 0], __th_220);
    let __th_222 = cons(vec![sym("bcond"), "gt", ".Lr5a_inf_d1"], __th_221);
    let __th_223 = cons(vec![sym("b"), ".Lr5a_inf_lp"], __th_222);
    let __th_224 = cons(vec![sym("lbl"), ".Lr5a_inf_dn"], __th_223);
    let __th_225 = cons(vec![sym("sub-r"), 5, 5, 2], __th_224);
    let __th_226 = cons(vec![sym("ubfm"), 5, 5, 61, 60], __th_225);
    let __th_227 = cons(vec![sym("sub-r"), 5, 5, 10], __th_226);
    let __th_228 = cons(vec![sym("str-x"), 5, 4, 0], __th_227);
    let __th_229 = cons(vec![sym("sub-r"), 7, 7, 1], __th_228);
    let __th_230 = cons(vec![sym("str-x"), 7, 4, 8], __th_229);
    let __th_231 = cons(vec![sym("movz"), 0, 1, 0], __th_230);
    cons(vec![sym("b"), ".Lr5a_inf_r"], __th_231)
}

/// Broadcast 32-bit signed constant `c` into NEON `vd.4s` using x14 (`movz`/`movk` + `dup.4s`).
// local
fn xa_r5a_dup_s4_full(vd: Val, c: Val, acc: Val) -> Val {
    let u = (c & 4294967295);
    let lo = (u & 65535);
    let hi = (u >> 16);
    let a0 = if (hi == 0) {
        cons(vec![sym("movz"), 14, lo, 0], acc)
    } else {
        cons(vec![sym("movk"), 14, hi, 1], cons(vec![sym("movz"), 14, lo, 0], acc))
    };
    cons(xa_r5a_r2(1308888064, vd, 14), a0)
}

/// Fancy 4:2:0 chroma upsample (8+2 bytes at [r0] & [r1] -> 16 u16 pixels in v_lo.8h & v_hi.8h; optional -128 if sub128).
/// Clobbers v0, v1, v2, v3, v28, v29, v30, v31; uses hoisted v27 = 8 (8h), v26 = 128 (8h).
// local
fn xa_r5a_fancy_ch(r0: Val, r1: Val, v_lo: Val, v_hi: Val, sub128: Val, acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("ldr-d"), 0, r0, 0], __th_1);
        let __th_3 = cons(vec![sym("ldr-d"), 1, r1, 0], __th_2);
        let __th_4 = cons(xa_r5a_r2(789095424, 0, 0), __th_3);
        let __th_5 = cons(xa_r5a_r2(789095424, 1, 1), __th_4);
        let __th_6 = cons(vec![sym("v-add"), sym("h8"), 28, 0, 0], __th_5);
        let __th_7 = cons(vec![sym("v-add"), sym("h8"), 28, 28, 0], __th_6);
        let __th_8 = cons(vec![sym("v-add"), sym("h8"), 28, 28, 1], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 14, r0, 1], __th_8);
        let __th_10 = cons(vec![sym("add-i"), 15, r1, 1], __th_9);
        let __th_11 = cons(vec![sym("ldr-d"), 0, 14, 0], __th_10);
        let __th_12 = cons(vec![sym("ldr-d"), 1, 15, 0], __th_11);
        let __th_13 = cons(xa_r5a_r2(789095424, 0, 0), __th_12);
        let __th_14 = cons(xa_r5a_r2(789095424, 1, 1), __th_13);
        let __th_15 = cons(vec![sym("v-add"), sym("h8"), 29, 0, 0], __th_14);
        let __th_16 = cons(vec![sym("v-add"), sym("h8"), 29, 29, 0], __th_15);
        let __th_17 = cons(vec![sym("v-add"), sym("h8"), 29, 29, 1], __th_16);
        let __th_18 = cons(vec![sym("add-i"), 14, r0, 2], __th_17);
        let __th_19 = cons(vec![sym("add-i"), 15, r1, 2], __th_18);
        let __th_20 = cons(vec![sym("ldr-d"), 0, 14, 0], __th_19);
        let __th_21 = cons(vec![sym("ldr-d"), 1, 15, 0], __th_20);
        let __th_22 = cons(xa_r5a_r2(789095424, 0, 0), __th_21);
        let __th_23 = cons(xa_r5a_r2(789095424, 1, 1), __th_22);
        let __th_24 = cons(vec![sym("v-add"), sym("h8"), 30, 0, 0], __th_23);
        let __th_25 = cons(vec![sym("v-add"), sym("h8"), 30, 30, 0], __th_24);
        let __th_26 = cons(vec![sym("v-add"), sym("h8"), 30, 30, 1], __th_25);
        let __th_27 = cons(vec![sym("v-add"), sym("h8"), 31, 29, 29], __th_26);
        let __th_28 = cons(vec![sym("v-add"), sym("h8"), 31, 31, 29], __th_27);
        let __th_29 = cons(vec![sym("v-add"), sym("h8"), 31, 31, 27], __th_28);
        let __th_30 = cons(vec![sym("v-add"), sym("h8"), 28, 31, 28], __th_29);
        let __th_31 = cons(xa_r5a_r2(1864107008, 28, 28), __th_30);
        cons(vec![sym("v-add"), sym("h8"), 30, 31, 30], __th_31)
    };
    let a1 = if al_truthy(&(sub128)) {
        {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("movz"), 14, 1, 0], __th_1);
            let __th_3 = cons(xa_r5a_r2(1308756992, 31, 14), __th_2);
            let __th_4 = cons(vec![sym("v-sub"), sym("h8"), 30, 30, 31], __th_3);
            cons(xa_r5a_r2(1864107008, 30, 30), __th_4)
        }
    } else {
        cons(xa_r5a_r2(1864107008, 30, 30), a0)
    };
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(xa_r5a_r3(1312831488, v_lo, 28, 30), __th_1);
        cons(xa_r5a_r3(1312847872, v_hi, 28, 30), __th_2)
    };
    if al_truthy(&(sub128)) {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("v-sub"), sym("h8"), v_lo, v_lo, 26], __th_1);
        cons(vec![sym("v-sub"), sym("h8"), v_hi, v_hi, 26], __th_2)
    } else {
        a2
    }
}

/// Convert 8 pixels (vy.8h, vcb.8h signed, vcr.8h signed) -> R/G/B in v28/v29/v30 (8h) using exact 32b JPEG BT.601!
/// Hoisted constants: v20=91881, v21=-22554, v22=-46802, v23=116130, v24=32768.
// local
fn xa_r5a_jpeg_ycc8(vy: Val, vcb: Val, vcr: Val, acc: Val) -> Val {
    let half = (|a, is_hi| {
        let wop = (if al_truthy(&(is_hi)) { 1326490624 } else { 252748800 });
        let uop = (if al_truthy(&(is_hi)) { 1863361536 } else { 789619712 });
        let nop = (if al_truthy(&(is_hi)) { 1314998272 } else { 241256448 });
        let __th_1 = a;
        let __th_2 = cons(xa_r5a_r2(uop, 2, vy), __th_1);
        let __th_3 = cons(xa_r5a_r2(wop, 3, vcb), __th_2);
        let __th_4 = cons(xa_r5a_r2(wop, 31, vcr), __th_3);
        let __th_5 = cons(vec![sym("v-mov"), 25, 24], __th_4);
        let __th_6 = cons(xa_r5a_r3(1319146496, 25, 31, 20), __th_5);
        let __th_7 = cons(xa_r5a_r2(1328546816, 25, 25), __th_6);
        let __th_8 = cons(vec![sym("v-add"), sym("s4"), 25, 25, 2], __th_7);
        let __th_9 = cons(xa_r5a_r2(nop, 28, 25), __th_8);
        let __th_10 = cons(vec![sym("v-mov"), 25, 24], __th_9);
        let __th_11 = cons(xa_r5a_r3(1319146496, 25, 3, 21), __th_10);
        let __th_12 = cons(xa_r5a_r3(1319146496, 25, 31, 22), __th_11);
        let __th_13 = cons(xa_r5a_r2(1328546816, 25, 25), __th_12);
        let __th_14 = cons(vec![sym("v-add"), sym("s4"), 25, 25, 2], __th_13);
        let __th_15 = cons(xa_r5a_r2(nop, 29, 25), __th_14);
        let __th_16 = cons(vec![sym("v-mov"), 25, 24], __th_15);
        let __th_17 = cons(xa_r5a_r3(1319146496, 25, 3, 23), __th_16);
        let __th_18 = cons(xa_r5a_r2(1328546816, 25, 25), __th_17);
        let __th_19 = cons(vec![sym("v-add"), sym("s4"), 25, 25, 2], __th_18);
        cons(xa_r5a_r2(nop, 30, 25), __th_19)
    });
    half(half(acc, None), true)
}

/// Convert 8 pixels (vy.8h, vu.8h, vv.8h unsigned) -> R/G/B in v28/v29/v30 (8h) using exact 32b VP8 ITU-R BT.601!
/// Hoisted constants: v20=19077, v21=26149, v22=6419, v23=13320, v24=33050, v25=-14234, v26=8708, v19=255(16b).
// local
fn xa_r5a_vp8_yuv8(vy: Val, vu: Val, vv: Val, acc: Val) -> Val {
    let half = (|a, is_hi| {
        let uop = (if al_truthy(&(is_hi)) { 1863361536 } else { 789619712 });
        let nop = (if al_truthy(&(is_hi)) { 1314998272 } else { 241256448 });
        let __th_1 = a;
        let __th_2 = cons(xa_r5a_r2(uop, 2, vy), __th_1);
        let __th_3 = cons(xa_r5a_r3(1319148544, 2, 2, 20), __th_2);
        let __th_4 = cons(xa_r5a_r2(1329071104, 2, 2), __th_3);
        let __th_5 = cons(xa_r5a_r2(uop, 3, vu), __th_4);
        let __th_6 = cons(xa_r5a_r2(uop, 31, vv), __th_5);
        let __th_7 = cons(xa_r5a_r3(1319148544, 16, 31, 21), __th_6);
        let __th_8 = cons(xa_r5a_r2(1329071104, 16, 16), __th_7);
        let __th_9 = cons(vec![sym("v-add"), sym("s4"), 16, 16, 2], __th_8);
        let __th_10 = cons(vec![sym("v-add"), sym("s4"), 16, 16, 25], __th_9);
        let __th_11 = cons(xa_r5a_r2(1329202176, 16, 16), __th_10);
        let __th_12 = cons(xa_r5a_r2(nop, 28, 16), __th_11);
        let __th_13 = cons(xa_r5a_r3(1319148544, 16, 3, 22), __th_12);
        let __th_14 = cons(xa_r5a_r2(1329071104, 16, 16), __th_13);
        let __th_15 = cons(xa_r5a_r3(1319148544, 17, 31, 23), __th_14);
        let __th_16 = cons(xa_r5a_r2(1329071104, 17, 17), __th_15);
        let __th_17 = cons(vec![sym("v-sub"), sym("s4"), 16, 2, 16], __th_16);
        let __th_18 = cons(vec![sym("v-sub"), sym("s4"), 16, 16, 17], __th_17);
        let __th_19 = cons(vec![sym("v-add"), sym("s4"), 16, 16, 26], __th_18);
        let __th_20 = cons(xa_r5a_r2(1329202176, 16, 16), __th_19);
        let __th_21 = cons(xa_r5a_r2(nop, 29, 16), __th_20);
        let __th_22 = cons(xa_r5a_r3(1319148544, 16, 3, 24), __th_21);
        let __th_23 = cons(xa_r5a_r2(1329071104, 16, 16), __th_22);
        let __th_24 = cons(vec![sym("v-add"), sym("s4"), 16, 16, 2], __th_23);
        let __th_25 = cons(vec![sym("v-add"), sym("s4"), 16, 16, 18], __th_24);
        let __th_26 = cons(xa_r5a_r2(1329202176, 16, 16), __th_25);
        cons(xa_r5a_r2(nop, 30, 16), __th_26)
    });
    half(half(acc, None), true)
}

/// Emit AArch64 NEON `flt 10` color kernels: bpp=11/12 (JPEG 4:2:0 RGB24 st3.16b) & bpp=14/15 (VP8 fancy RGBA32 st4.16b)!
/// bpp=12/14 accept a 32B pointer descriptor pp={u0p, u1p, v0p, v1p} for direct zero-copy planar I420 conversion!
/// Entry: x1=dp, x2=yp, x3=c0p/pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
// local
fn xa_r5a_color_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_color"], __th_1);
    let __th_3 = cons(vec![sym("cmp-i"), 4, 20], __th_2);
    let __th_4 = cons(vec![sym("bcond"), "lo", ".Lr5a_col_z"], __th_3);
    let __th_5 = cons(vec![sym("sub-i"), 6, 4, 4], __th_4);
    let __th_6 = cons(vec![sym("ubfm"), 6, 6, 4, 63], __th_5);
    let __th_7 = cons(vec![sym("ubfm"), 6, 6, 60, 59], __th_6);
    let __th_8 = cons(vec![sym("cbz"), 6, ".Lr5a_col_z"], __th_7);
    let __th_9 = cons(vec![sym("ubfm"), 7, 15, 0, 3], __th_8);
    let __th_10 = cons(vec![sym("ubfm"), 8, 15, 4, 27], __th_9);
    let __th_11 = cons(vec![sym("cmp-i"), 5, 11], __th_10);
    let __th_12 = cons(vec![sym("bcond"), "eq", ".Lr5a_c420"], __th_11);
    let __th_13 = cons(vec![sym("cmp-i"), 5, 12], __th_12);
    let __th_14 = cons(vec![sym("bcond"), "eq", ".Lr5a_c4pl"], __th_13);
    let __th_15 = cons(vec![sym("cmp-i"), 5, 15], __th_14);
    let __th_16 = cons(vec![sym("bcond"), "eq", ".Lr5a_vp8f"], __th_15);
    let __th_17 = cons(vec![sym("cmp-i"), 5, 14], __th_16);
    let __th_18 = cons(vec![sym("bcond"), "eq", ".Lr5a_vfpl"], __th_17);
    let __th_19 = cons(vec![sym("b"), ".Lr5a_col_z"], __th_18);
    let __th_20 = cons(vec![sym("lbl"), ".Lr5a_c4pl"], __th_19);
    let __th_21 = cons(vec![sym("ldr-x"), 9, 3, 8], __th_20);
    let __th_22 = cons(vec![sym("ldr-x"), 10, 3, 16], __th_21);
    let __th_23 = cons(vec![sym("ldr-x"), 11, 3, 24], __th_22);
    let __th_24 = cons(vec![sym("ldr-x"), 3, 3, 0], __th_23);
    let __th_25 = cons(vec![sym("b"), ".Lr5a_c4pgo"], __th_24);
    let __th_26 = cons(vec![sym("lbl"), ".Lr5a_c420"], __th_25);
    let __th_27 = cons(vec![sym("mov-rr"), 9, 3], __th_26);
    let __th_28 = cons(vec![sym("cmp-i"), 7, 1], __th_27);
    let __th_29 = cons(vec![sym("bcond"), "ne", ".Lr5a_c4m2"], __th_28);
    let __th_30 = cons(vec![sym("add-r"), 9, 3, 8], __th_29);
    let __th_31 = cons(vec![sym("b"), ".Lr5a_c4go"], __th_30);
    let __th_32 = cons(vec![sym("lbl"), ".Lr5a_c4m2"], __th_31);
    let __th_33 = cons(vec![sym("cmp-i"), 7, 2], __th_32);
    let __th_34 = cons(vec![sym("bcond"), "ne", ".Lr5a_c4go"], __th_33);
    let __th_35 = cons(vec![sym("sub-r"), 9, 3, 8], __th_34);
    let __th_36 = cons(vec![sym("lbl"), ".Lr5a_c4go"], __th_35);
    let __th_37 = cons(vec![sym("add-r-lsl"), 10, 3, 8, 3], __th_36);
    let __th_38 = cons(vec![sym("add-r-lsl"), 11, 9, 8, 3], __th_37);
    let __th_39 = cons(vec![sym("lbl"), ".Lr5a_c4pgo"], __th_38);
    let __th_40 = cons(vec![sym("add-i"), 1, 1, 6], __th_39);
    let __th_41 = cons(vec![sym("add-i"), 2, 2, 2], __th_40);
    let __th_42 = cons(vec![sym("mov-rr"), 12, 6], __th_41);
    let __th_43 = xa_r5a_dup_s4_full(20, 91881, __th_42);
    let __th_44 = xa_r5a_dup_s4_full(21, -22554, __th_43);
    let __th_45 = xa_r5a_dup_s4_full(22, -46802, __th_44);
    let __th_46 = xa_r5a_dup_s4_full(23, 116130, __th_45);
    let __th_47 = xa_r5a_dup_s4_full(24, 32768, __th_46);
    let __th_48 = cons(vec![sym("movz"), 14, 128, 0], __th_47);
    let __th_49 = cons(xa_r5a_r2(1308756992, 26, 14), __th_48);
    let __th_50 = cons(vec![sym("movz"), 14, 8, 0], __th_49);
    let __th_51 = cons(xa_r5a_r2(1308756992, 27, 14), __th_50);
    let __th_52 = cons(vec![sym("lbl"), ".Lr5a_c4lp"], __th_51);
    let __th_53 = xa_r5a_fancy_ch(3, 9, 4, 5, true, __th_52);
    let __th_54 = xa_r5a_fancy_ch(10, 11, 6, 7, true, __th_53);
    let __th_55 = cons(xa_r5a_r2(1019282432, 0, 2), __th_54);
    let __th_56 = cons(xa_r5a_r2(1862837248, 1, 0), __th_55);
    let __th_57 = cons(xa_r5a_r2(789095424, 0, 0), __th_56);
    let __th_58 = xa_r5a_jpeg_ycc8(0, 4, 6, __th_57);
    let __th_59 = cons(xa_r5a_r2(773924864, 16, 28), __th_58);
    let __th_60 = cons(xa_r5a_r2(773924864, 17, 29), __th_59);
    let __th_61 = cons(xa_r5a_r2(773924864, 18, 30), __th_60);
    let __th_62 = xa_r5a_jpeg_ycc8(1, 5, 7, __th_61);
    let __th_63 = cons(xa_r5a_r2(1847666688, 16, 28), __th_62);
    let __th_64 = cons(xa_r5a_r2(1847666688, 17, 29), __th_63);
    let __th_65 = cons(xa_r5a_r2(1847666688, 18, 30), __th_64);
    let __th_66 = cons(vec![sym("raw-u32"), 1285505072], __th_65);
    let __th_67 = cons(vec![sym("add-i"), 3, 3, 8], __th_66);
    let __th_68 = cons(vec![sym("add-i"), 9, 9, 8], __th_67);
    let __th_69 = cons(vec![sym("add-i"), 10, 10, 8], __th_68);
    let __th_70 = cons(vec![sym("add-i"), 11, 11, 8], __th_69);
    let __th_71 = cons(vec![sym("sub-i"), 12, 12, 16], __th_70);
    let __th_72 = cons(vec![sym("cbnz"), 12, ".Lr5a_c4lp"], __th_71);
    let __th_73 = cons(vec![sym("mov-rr"), 0, 6], __th_72);
    let __th_74 = cons(vec![sym("b"), ".Lr5a_col_r"], __th_73);
    let __th_75 = cons(vec![sym("lbl"), ".Lr5a_vfpl"], __th_74);
    let __th_76 = cons(vec![sym("ldr-x"), 9, 3, 8], __th_75);
    let __th_77 = cons(vec![sym("ldr-x"), 10, 3, 16], __th_76);
    let __th_78 = cons(vec![sym("ldr-x"), 11, 3, 24], __th_77);
    let __th_79 = cons(vec![sym("ldr-x"), 3, 3, 0], __th_78);
    let __th_80 = cons(vec![sym("b"), ".Lr5a_vfpgo"], __th_79);
    let __th_81 = cons(vec![sym("lbl"), ".Lr5a_vp8f"], __th_80);
    let __th_82 = cons(vec![sym("mov-rr"), 9, 3], __th_81);
    let __th_83 = cons(vec![sym("cmp-i"), 7, 1], __th_82);
    let __th_84 = cons(vec![sym("bcond"), "ne", ".Lr5a_vfm2"], __th_83);
    let __th_85 = cons(vec![sym("add-r"), 9, 3, 8], __th_84);
    let __th_86 = cons(vec![sym("b"), ".Lr5a_vfgo"], __th_85);
    let __th_87 = cons(vec![sym("lbl"), ".Lr5a_vfm2"], __th_86);
    let __th_88 = cons(vec![sym("cmp-i"), 7, 2], __th_87);
    let __th_89 = cons(vec![sym("bcond"), "ne", ".Lr5a_vfgo"], __th_88);
    let __th_90 = cons(vec![sym("sub-r"), 9, 3, 8], __th_89);
    let __th_91 = cons(vec![sym("lbl"), ".Lr5a_vfgo"], __th_90);
    let __th_92 = cons(vec![sym("add-r-lsl"), 14, 8, 8, 2], __th_91);
    let __th_93 = cons(vec![sym("add-r"), 14, 14, 14], __th_92);
    let __th_94 = cons(vec![sym("add-r"), 10, 3, 14], __th_93);
    let __th_95 = cons(vec![sym("add-r"), 11, 9, 14], __th_94);
    let __th_96 = cons(vec![sym("lbl"), ".Lr5a_vfpgo"], __th_95);
    let __th_97 = cons(vec![sym("add-i"), 1, 1, 8], __th_96);
    let __th_98 = cons(vec![sym("add-i"), 2, 2, 2], __th_97);
    let __th_99 = cons(vec![sym("mov-rr"), 12, 6], __th_98);
    let __th_100 = xa_r5a_dup_s4_full(20, 19077, __th_99);
    let __th_101 = xa_r5a_dup_s4_full(21, 26149, __th_100);
    let __th_102 = xa_r5a_dup_s4_full(22, 6419, __th_101);
    let __th_103 = xa_r5a_dup_s4_full(23, 13320, __th_102);
    let __th_104 = xa_r5a_dup_s4_full(24, 33050, __th_103);
    let __th_105 = xa_r5a_dup_s4_full(25, -14234, __th_104);
    let __th_106 = xa_r5a_dup_s4_full(26, 8708, __th_105);
    let __th_107 = cons(vec![sym("movz"), 14, 8, 0], __th_106);
    let __th_108 = cons(xa_r5a_r2(1308756992, 27, 14), __th_107);
    let __th_109 = cons(vec![sym("raw-u32"), 1325918195], __th_108);
    let __th_110 = cons(vec![sym("lbl"), ".Lr5a_vflp"], __th_109);
    let __th_111 = cons(vec![sym("cmp-i"), 7, 3], __th_110);
    let __th_112 = cons(vec![sym("bcond"), "eq", ".Lr5a_vfnr"], __th_111);
    let __th_113 = xa_r5a_fancy_ch(3, 9, 4, 5, None, __th_112);
    let __th_114 = xa_r5a_fancy_ch(10, 11, 6, 7, None, __th_113);
    let __th_115 = cons(vec![sym("b"), ".Lr5a_vfcv"], __th_114);
    let __th_116 = cons(vec![sym("lbl"), ".Lr5a_vfnr"], __th_115);
    let __th_117 = cons(vec![sym("add-i"), 14, 3, 1], __th_116);
    let __th_118 = cons(vec![sym("ldr-d"), 4, 14, 0], __th_117);
    let __th_119 = cons(vec![sym("add-i"), 15, 10, 1], __th_118);
    let __th_120 = cons(vec![sym("ldr-d"), 6, 15, 0], __th_119);
    let __th_121 = cons(vec![sym("raw-u32"), 1308899460], __th_120);
    let __th_122 = cons(vec![sym("raw-u32"), 1309030598], __th_121);
    let __th_123 = cons(xa_r5a_r2(1862837248, 5, 4), __th_122);
    let __th_124 = cons(xa_r5a_r2(789095424, 4, 4), __th_123);
    let __th_125 = cons(xa_r5a_r2(1862837248, 7, 6), __th_124);
    let __th_126 = cons(xa_r5a_r2(789095424, 6, 6), __th_125);
    let __th_127 = cons(vec![sym("lbl"), ".Lr5a_vfcv"], __th_126);
    let __th_128 = cons(xa_r5a_r2(1019282432, 0, 2), __th_127);
    let __th_129 = cons(xa_r5a_r2(1862837248, 1, 0), __th_128);
    let __th_130 = cons(xa_r5a_r2(789095424, 0, 0), __th_129);
    let __th_131 = xa_r5a_dup_s4_full(18, -17685, __th_130);
    let __th_132 = xa_r5a_vp8_yuv8(0, 4, 6, __th_131);
    let __th_133 = cons(vec![sym("v-mov"), 0, 28], __th_132);
    let __th_134 = cons(vec![sym("v-mov"), 4, 29], __th_133);
    let __th_135 = cons(vec![sym("v-mov"), 6, 30], __th_134);
    let __th_136 = xa_r5a_vp8_yuv8(1, 5, 7, __th_135);
    let __th_137 = cons(xa_r5a_r2(773924864, 16, 0), __th_136);
    let __th_138 = cons(xa_r5a_r2(773924864, 17, 4), __th_137);
    let __th_139 = cons(xa_r5a_r2(773924864, 18, 6), __th_138);
    let __th_140 = cons(xa_r5a_r2(1847666688, 16, 28), __th_139);
    let __th_141 = cons(xa_r5a_r2(1847666688, 17, 29), __th_140);
    let __th_142 = cons(xa_r5a_r2(1847666688, 18, 30), __th_141);
    let __th_143 = cons(vec![sym("raw-u32"), 1285488688], __th_142);
    let __th_144 = cons(vec![sym("add-i"), 3, 3, 8], __th_143);
    let __th_145 = cons(vec![sym("add-i"), 9, 9, 8], __th_144);
    let __th_146 = cons(vec![sym("add-i"), 10, 10, 8], __th_145);
    let __th_147 = cons(vec![sym("add-i"), 11, 11, 8], __th_146);
    let __th_148 = cons(vec![sym("sub-i"), 12, 12, 16], __th_147);
    let __th_149 = cons(vec![sym("cbnz"), 12, ".Lr5a_vflp"], __th_148);
    let __th_150 = cons(vec![sym("mov-rr"), 0, 6], __th_149);
    cons(vec![sym("b"), ".Lr5a_col_r"], __th_150)
}

/// Emit inline AArch64 MSB-aligned SWAR big-endian 32-bit JPEG refill into (x24=bb_msb, x25=bc) from x22=src (x23=safe_end).
/// Uses x0, x1, x2, x6 scratch; reads send_ptr from [sp+536].
// local
fn xa_r5a_jdec_refill(pfx: Val, acc: Val) -> Val {
    let lok = concat(pfx, "_ok");
    let lsl = concat(pfx, "_sl");
    let llp = concat(pfx, "_lp");
    let lff = concat(pfx, "_ff");
    let ldb = concat(pfx, "_db");
    let ldn = concat(pfx, "_dn");
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("cmp-i"), 25, 29], __th_1);
    let __th_3 = cons(vec![sym("bcond"), "hs", lok], __th_2);
    let __th_4 = cons(vec![sym("cmp-r"), 22, 23], __th_3);
    let __th_5 = cons(vec![sym("bcond"), "hi", lsl], __th_4);
    let __th_6 = cons(vec![sym("ldr-w"), 0, 22, 0], __th_5);
    let __th_7 = cons(vec![sym("raw-u32"), 1522534400], __th_6);
    let __th_8 = cons(vec![sym("movz"), 6, 65535, 0], __th_7);
    let __th_9 = cons(vec![sym("movk"), 6, 65535, 1], __th_8);
    let __th_10 = cons(vec![sym("eor-r"), 6, 0, 6], __th_9);
    let __th_11 = cons(vec![sym("movz"), 1, 257, 0], __th_10);
    let __th_12 = cons(vec![sym("movk"), 1, 257, 1], __th_11);
    let __th_13 = cons(vec![sym("sub-r"), 6, 6, 1], __th_12);
    let __th_14 = cons(vec![sym("and-r"), 6, 6, 0], __th_13);
    let __th_15 = cons(vec![sym("movz"), 1, 32896, 0], __th_14);
    let __th_16 = cons(vec![sym("movk"), 1, 32896, 1], __th_15);
    let __th_17 = cons(vec![sym("and-r"), 6, 6, 1], __th_16);
    let __th_18 = cons(vec![sym("cbnz"), 6, lsl], __th_17);
    let __th_19 = cons(vec![sym("movz"), 1, 32, 0], __th_18);
    let __th_20 = cons(vec![sym("sub-r"), 1, 1, 25], __th_19);
    let __th_21 = cons(vec![sym("lslv"), 0, 0, 1], __th_20);
    let __th_22 = cons(vec![sym("orr-r"), 24, 24, 0], __th_21);
    let __th_23 = cons(vec![sym("add-i"), 25, 25, 32], __th_22);
    let __th_24 = cons(vec![sym("add-i"), 22, 22, 4], __th_23);
    let __th_25 = cons(vec![sym("b"), lok], __th_24);
    let __th_26 = cons(vec![sym("lbl"), lsl], __th_25);
    let __th_27 = cons(vec![sym("ldr-x"), 2, 31, 536], __th_26);
    let __th_28 = cons(vec![sym("lbl"), llp], __th_27);
    let __th_29 = cons(vec![sym("cmp-i"), 25, 52], __th_28);
    let __th_30 = cons(vec![sym("bcond"), "hi", ldn], __th_29);
    let __th_31 = cons(vec![sym("cmp-r"), 22, 2], __th_30);
    let __th_32 = cons(vec![sym("bcond"), "hs", ldn], __th_31);
    let __th_33 = cons(vec![sym("ldr-b"), 0, 22, 0], __th_32);
    let __th_34 = cons(vec![sym("add-i"), 22, 22, 1], __th_33);
    let __th_35 = cons(vec![sym("cmp-i"), 0, 255], __th_34);
    let __th_36 = cons(vec![sym("bcond"), "ne", lff], __th_35);
    let __th_37 = cons(vec![sym("cmp-r"), 22, 2], __th_36);
    let __th_38 = cons(vec![sym("bcond"), "hs", ldb], __th_37);
    let __th_39 = cons(vec![sym("ldr-b"), 6, 22, 0], __th_38);
    let __th_40 = cons(vec![sym("cbnz"), 6, ldb], __th_39);
    let __th_41 = cons(vec![sym("add-i"), 22, 22, 1], __th_40);
    let __th_42 = cons(vec![sym("lbl"), lff], __th_41);
    let __th_43 = cons(vec![sym("movz"), 1, 56, 0], __th_42);
    let __th_44 = cons(vec![sym("sub-r"), 1, 1, 25], __th_43);
    let __th_45 = cons(vec![sym("lslv"), 0, 0, 1], __th_44);
    let __th_46 = cons(vec![sym("orr-r"), 24, 24, 0], __th_45);
    let __th_47 = cons(vec![sym("add-i"), 25, 25, 8], __th_46);
    let __th_48 = cons(vec![sym("b"), llp], __th_47);
    let __th_49 = cons(vec![sym("lbl"), ldb], __th_48);
    let __th_50 = cons(vec![sym("sub-i"), 22, 22, 1], __th_49);
    let __th_51 = cons(vec![sym("lbl"), ldn], __th_50);
    cons(vec![sym("lbl"), lok], __th_51)
}

/// Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned x24 (tbl-off=0 for DC, 512 for AC).
// local
fn xa_r5a_jdec_slow(tbl_off: Val, pfx: Val, lgot: Val, acc: Val) -> Val {
    let llp = concat(pfx, "_lp");
    let lnx = concat(pfx, "_nx");
    let __th_1 = xa_r5a_jdec_refill(concat(pfx, "_r"), acc);
    let __th_2 = cons(vec![sym("ldr-x"), 11, 31, 664], __th_1);
    let __th_3 = cons(vec![sym("add-i"), 11, 11, tbl_off], __th_2);
    let __th_4 = cons(vec![sym("movz"), 6, 1, 0], __th_3);
    let __th_5 = cons(vec![sym("lbl"), llp], __th_4);
    let __th_6 = cons(vec![sym("cmp-i"), 6, 16], __th_5);
    let __th_7 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_6);
    let __th_8 = cons(vec![sym("cmp-r"), 6, 25], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_8);
    let __th_10 = cons(vec![sym("sub-i"), 2, 6, 1], __th_9);
    let __th_11 = cons(vec![sym("add-r-lsl"), 2, 11, 2, 2], __th_10);
    let __th_12 = cons(vec![sym("ldr-w"), 9, 2, 0], __th_11);
    let __th_13 = cons(vec![sym("sbfm"), 9, 9, 0, 31], __th_12);
    let __th_14 = cons(vec![sym("movz"), 1, 64, 0], __th_13);
    let __th_15 = cons(vec![sym("sub-r"), 1, 1, 6], __th_14);
    let __th_16 = cons(vec![sym("lsrv"), 0, 24, 1], __th_15);
    let __th_17 = cons(vec![sym("cmp-r"), 0, 9], __th_16);
    let __th_18 = cons(vec![sym("bcond"), "ge", lnx], __th_17);
    let __th_19 = cons(vec![sym("lslv"), 24, 24, 6], __th_18);
    let __th_20 = cons(vec![sym("sub-r"), 25, 25, 6], __th_19);
    let __th_21 = cons(vec![sym("ldr-w"), 9, 2, 64], __th_20);
    let __th_22 = cons(vec![sym("sbfm"), 9, 9, 0, 31], __th_21);
    let __th_23 = cons(vec![sym("add-r"), 0, 0, 9], __th_22);
    let __th_24 = cons(vec![sym("cmp-i"), 0, 0], __th_23);
    let __th_25 = cons(vec![sym("bcond"), "lt", ".Lr5a_jd_rb"], __th_24);
    let __th_26 = cons(vec![sym("cmp-i"), 0, 255], __th_25);
    let __th_27 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_26);
    let __th_28 = cons(vec![sym("add-r"), 0, 11, 0], __th_27);
    let __th_29 = cons(vec![sym("ldr-b"), 0, 0, 128], __th_28);
    let __th_30 = cons(vec![sym("b"), lgot], __th_29);
    let __th_31 = cons(vec![sym("lbl"), lnx], __th_30);
    let __th_32 = cons(vec![sym("add-i"), 6, 6, 1], __th_31);
    cons(vec![sym("b"), llp], __th_32)
}

/// Emit AArch64 Baseline JPEG DC + AC Huffman decode into s32[64] at [sp+256..511] (sets x17=has_ac, [sp+672]=dc0).
// local
fn xa_r5a_jdec_huff(acc: Val) -> Val {
    let z0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("v-movi0"), 0], __th_1);
        let __th_3 = cons(vec![sym("add-i"), 6, 31, 256], __th_2);
        let __th_4 = cons(vec![sym("movz"), 7, 16, 0], __th_3);
        let __th_5 = cons(vec![sym("lbl"), ".Lr5a_jd_zlp"], __th_4);
        let __th_6 = cons(xa_r5a_r2(1015088128, 0, 6), __th_5);
        let __th_7 = cons(vec![sym("sub-i"), 7, 7, 1], __th_6);
        let __th_8 = cons(vec![sym("cbnz"), 7, ".Lr5a_jd_zlp"], __th_7);
        cons(vec![sym("movz"), 17, 0, 0], __th_8)
    };
    let a1 = xa_r5a_jdec_refill(".Lr5a_jdr", z0);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("cmp-i"), 25, 10], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "lo", ".Lr5a_jdc_sl"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 0, 24, 54, 63], __th_3);
        let __th_5 = cons(vec![sym("ldr-x"), 11, 31, 656], __th_4);
        let __th_6 = cons(vec![sym("ldr-rw"), 0, 11, 0, 1], __th_5);
        let __th_7 = cons(vec![sym("cbz"), 0, ".Lr5a_jdc_sl"], __th_6);
        let __th_8 = cons(vec![sym("ubfm"), 1, 0, 0, 4], __th_7);
        let __th_9 = cons(vec![sym("cmp-r"), 1, 25], __th_8);
        let __th_10 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_9);
        let __th_11 = cons(vec![sym("lslv"), 24, 24, 1], __th_10);
        let __th_12 = cons(vec![sym("sub-r"), 25, 25, 1], __th_11);
        let __th_13 = cons(vec![sym("ubfm"), 6, 0, 5, 5], __th_12);
        let __th_14 = cons(vec![sym("cbz"), 6, ".Lr5a_jdc_unf"], __th_13);
        let __th_15 = cons(vec![sym("ubfm"), 0, 0, 10, 31], __th_14);
        let __th_16 = cons(vec![sym("sub-i"), 0, 0, 2048], __th_15);
        let __th_17 = cons(vec![sym("b"), ".Lr5a_jdc_hv"], __th_16);
        cons(vec![sym("lbl"), ".Lr5a_jdc_sl"], __th_17)
    };
    let a2s = xa_r5a_jdec_slow(0, ".Lr5a_jdcs", ".Lr5a_jdc_sym", a2);
    let a2u = {
        let __th_1 = a2s;
        let __th_2 = cons(vec![sym("lbl"), ".Lr5a_jdc_unf"], __th_1);
        let __th_3 = cons(vec![sym("ubfm"), 0, 0, 6, 31], __th_2);
        let __th_4 = cons(vec![sym("lbl"), ".Lr5a_jdc_sym"], __th_3);
        let __th_5 = cons(vec![sym("cmp-i"), 0, 11], __th_4);
        let __th_6 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_5);
        let __th_7 = cons(vec![sym("cbz"), 0, ".Lr5a_jdc_hv"], __th_6);
        cons(vec![sym("mov-rr"), 9, 0], __th_7)
    };
    let a3 = xa_r5a_jdec_refill(".Lr5a_jd2", a2u);
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![sym("cmp-r"), 9, 25], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_2);
        let __th_4 = cons(vec![sym("movz"), 1, 64, 0], __th_3);
        let __th_5 = cons(vec![sym("sub-r"), 1, 1, 9], __th_4);
        let __th_6 = cons(vec![sym("lsrv"), 0, 24, 1], __th_5);
        let __th_7 = cons(vec![sym("cmp-i"), 24, 0], __th_6);
        let __th_8 = cons(vec![sym("bcond"), "lt", ".Lr5a_jdc_p"], __th_7);
        let __th_9 = cons(xa_r5a_r3(2854223872, 2, 31, 24), __th_8);
        let __th_10 = cons(vec![sym("lsrv"), 2, 2, 1], __th_9);
        let __th_11 = cons(vec![sym("sub-r"), 0, 31, 2], __th_10);
        let __th_12 = cons(vec![sym("lbl"), ".Lr5a_jdc_p"], __th_11);
        let __th_13 = cons(vec![sym("lslv"), 24, 24, 9], __th_12);
        let __th_14 = cons(vec![sym("sub-r"), 25, 25, 9], __th_13);
        let __th_15 = cons(vec![sym("lbl"), ".Lr5a_jdc_hv"], __th_14);
        let __th_16 = cons(vec![sym("ldr-x"), 7, 31, 624], __th_15);
        let __th_17 = cons(vec![sym("add-i"), 11, 31, 592], __th_16);
        let __th_18 = cons(vec![sym("add-r-lsl"), 11, 11, 7, 3], __th_17);
        let __th_19 = cons(vec![sym("ldr-x"), 2, 11, 0], __th_18);
        let __th_20 = cons(vec![sym("add-r"), 0, 0, 2], __th_19);
        let __th_21 = cons(vec![sym("str-x"), 0, 11, 0], __th_20);
        let __th_22 = cons(vec![sym("ldr-x"), 15, 31, 648], __th_21);
        let __th_23 = cons(vec![sym("ldr-h"), 2, 15, 2], __th_22);
        let __th_24 = cons(vec![sym("sbfm"), 2, 2, 0, 15], __th_23);
        let __th_25 = cons(vec![sym("mul"), 0, 0, 2], __th_24);
        let __th_26 = cons(vec![sym("add-i"), 11, 0, 1024], __th_25);
        let __th_27 = cons(vec![sym("cmp-i"), 11, 2047], __th_26);
        let __th_28 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_27);
        let __th_29 = cons(vec![sym("str-x"), 0, 31, 672], __th_28);
        let __th_30 = cons(vec![sym("str-w"), 0, 31, 256], __th_29);
        let __th_31 = cons(vec![sym("movz"), 16, 1, 0], __th_30);
        let __th_32 = cons(vec![sym("ldr-x"), 10, 31, 656], __th_31);
        let __th_33 = cons(vec![sym("add-i12"), 10, 10, 1], __th_32);
        let __th_34 = cons(vec![sym("lbl"), ".Lr5a_jda_lp"], __th_33);
        let __th_35 = cons(vec![sym("cmp-i"), 16, 64], __th_34);
        cons(vec![sym("bcond"), "hs", ".Lr5a_jda_end"], __th_35)
    };
    let a5 = xa_r5a_jdec_refill(".Lr5a_ja1", a4);
    let a6 = {
        let __th_1 = a5;
        let __th_2 = cons(vec![sym("cmp-i"), 25, 10], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "lo", ".Lr5a_jda_sl"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 0, 24, 54, 63], __th_3);
        let __th_5 = cons(vec![sym("ldr-rw"), 0, 10, 0, 1], __th_4);
        let __th_6 = cons(vec![sym("cbz"), 0, ".Lr5a_jda_sl"], __th_5);
        let __th_7 = cons(vec![sym("ubfm"), 1, 0, 0, 4], __th_6);
        let __th_8 = cons(vec![sym("cmp-r"), 1, 25], __th_7);
        let __th_9 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_8);
        let __th_10 = cons(vec![sym("lslv"), 24, 24, 1], __th_9);
        let __th_11 = cons(vec![sym("sub-r"), 25, 25, 1], __th_10);
        let __th_12 = cons(vec![sym("ubfm"), 6, 0, 5, 5], __th_11);
        let __th_13 = cons(vec![sym("cbz"), 6, ".Lr5a_jda_unf"], __th_12);
        let __th_14 = cons(vec![sym("ubfm"), 6, 0, 6, 9], __th_13);
        let __th_15 = cons(vec![sym("add-r"), 16, 16, 6], __th_14);
        let __th_16 = cons(vec![sym("cmp-i"), 16, 64], __th_15);
        let __th_17 = cons(vec![sym("bcond"), "hs", ".Lr5a_jd_rb"], __th_16);
        let __th_18 = cons(vec![sym("ubfm"), 0, 0, 10, 31], __th_17);
        let __th_19 = cons(vec![sym("sub-i"), 0, 0, 2048], __th_18);
        let __th_20 = cons(vec![sym("b"), ".Lr5a_jda_st"], __th_19);
        cons(vec![sym("lbl"), ".Lr5a_jda_sl"], __th_20)
    };
    let a6s = xa_r5a_jdec_slow(512, ".Lr5a_jacs", ".Lr5a_jda_sym", a6);
    let a6u = {
        let __th_1 = a6s;
        let __th_2 = cons(vec![sym("lbl"), ".Lr5a_jda_unf"], __th_1);
        let __th_3 = cons(vec![sym("ubfm"), 0, 0, 6, 31], __th_2);
        let __th_4 = cons(vec![sym("lbl"), ".Lr5a_jda_sym"], __th_3);
        let __th_5 = cons(vec![sym("cbz"), 0, ".Lr5a_jda_end"], __th_4);
        let __th_6 = cons(vec![sym("cmp-i"), 0, 240], __th_5);
        let __th_7 = cons(vec![sym("bcond"), "ne", ".Lr5a_jda_rs"], __th_6);
        let __th_8 = cons(vec![sym("add-i"), 16, 16, 16], __th_7);
        let __th_9 = cons(vec![sym("cmp-i"), 16, 64], __th_8);
        let __th_10 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_9);
        let __th_11 = cons(vec![sym("bcond"), "eq", ".Lr5a_jda_end"], __th_10);
        let __th_12 = cons(vec![sym("b"), ".Lr5a_jda_lp"], __th_11);
        let __th_13 = cons(vec![sym("lbl"), ".Lr5a_jda_rs"], __th_12);
        let __th_14 = cons(vec![sym("ubfm"), 9, 0, 0, 3], __th_13);
        let __th_15 = cons(vec![sym("cbz"), 9, ".Lr5a_jd_rb"], __th_14);
        let __th_16 = cons(vec![sym("cmp-i"), 9, 11], __th_15);
        let __th_17 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_16);
        let __th_18 = cons(vec![sym("ubfm"), 6, 0, 4, 7], __th_17);
        let __th_19 = cons(vec![sym("add-r"), 16, 16, 6], __th_18);
        let __th_20 = cons(vec![sym("cmp-i"), 16, 64], __th_19);
        cons(vec![sym("bcond"), "hs", ".Lr5a_jd_rb"], __th_20)
    };
    let a7 = xa_r5a_jdec_refill(".Lr5a_ja2", a6u);
    let __th_1 = a7;
    let __th_2 = cons(vec![sym("cmp-r"), 9, 25], __th_1);
    let __th_3 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_2);
    let __th_4 = cons(vec![sym("movz"), 1, 64, 0], __th_3);
    let __th_5 = cons(vec![sym("sub-r"), 1, 1, 9], __th_4);
    let __th_6 = cons(vec![sym("lsrv"), 0, 24, 1], __th_5);
    let __th_7 = cons(vec![sym("cmp-i"), 24, 0], __th_6);
    let __th_8 = cons(vec![sym("bcond"), "lt", ".Lr5a_jda_p"], __th_7);
    let __th_9 = cons(xa_r5a_r3(2854223872, 2, 31, 24), __th_8);
    let __th_10 = cons(vec![sym("lsrv"), 2, 2, 1], __th_9);
    let __th_11 = cons(vec![sym("sub-r"), 0, 31, 2], __th_10);
    let __th_12 = cons(vec![sym("lbl"), ".Lr5a_jda_p"], __th_11);
    let __th_13 = cons(vec![sym("lslv"), 24, 24, 9], __th_12);
    let __th_14 = cons(vec![sym("sub-r"), 25, 25, 9], __th_13);
    let __th_15 = cons(vec![sym("lbl"), ".Lr5a_jda_st"], __th_14);
    let __th_16 = cons(vec![sym("ldr-rw"), 2, 15, 16, 1], __th_15);
    let __th_17 = cons(vec![sym("ubfm"), 6, 2, 0, 15], __th_16);
    let __th_18 = cons(vec![sym("sbfm"), 2, 2, 16, 31], __th_17);
    let __th_19 = cons(vec![sym("mul"), 0, 0, 2], __th_18);
    let __th_20 = cons(vec![sym("add-i"), 11, 0, 1024], __th_19);
    let __th_21 = cons(vec![sym("cmp-i"), 11, 2047], __th_20);
    let __th_22 = cons(vec![sym("bcond"), "hi", ".Lr5a_jd_rb"], __th_21);
    let __th_23 = cons(vec![sym("add-i"), 11, 31, 256], __th_22);
    let __th_24 = cons(vec![sym("add-r-lsl"), 11, 11, 6, 1], __th_23);
    let __th_25 = cons(vec![sym("str-w"), 0, 11, 0], __th_24);
    let __th_26 = cons(vec![sym("movz"), 17, 1, 0], __th_25);
    let __th_27 = cons(vec![sym("add-i"), 16, 16, 1], __th_26);
    let __th_28 = cons(vec![sym("b"), ".Lr5a_jda_lp"], __th_27);
    cons(vec![sym("lbl"), ".Lr5a_jda_end"], __th_28)
}

/// Emit AArch64 NEON `flt 15 bpp=2` (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only + NEON 8x8 IDCT!).
/// Entry: x1=dp, x2=rp, x3=pp(tab 19456B), x4=st_off, x15=fbm>>12 (bits 4..27=pw, bits 28..51=nmcu).
// local
fn xa_r5a_jdec_row_onto(acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("lbl"), ".Lr5a_jdec_row"], __th_1);
        let __th_3 = cons(vec![sym("sub-i"), 31, 31, 768], __th_2);
        let __th_4 = cons(vec![sym("str-x"), 19, 31, 680], __th_3);
        let __th_5 = cons(vec![sym("str-x"), 20, 31, 688], __th_4);
        let __th_6 = cons(vec![sym("str-x"), 21, 31, 696], __th_5);
        let __th_7 = cons(vec![sym("str-x"), 22, 31, 704], __th_6);
        let __th_8 = cons(vec![sym("str-x"), 23, 31, 712], __th_7);
        let __th_9 = cons(vec![sym("str-x"), 24, 31, 720], __th_8);
        let __th_10 = cons(vec![sym("str-x"), 25, 31, 728], __th_9);
        let __th_11 = cons(vec![sym("str-x"), 26, 31, 736], __th_10);
        let __th_12 = cons(vec![sym("mov-rr"), 19, 1], __th_11);
        let __th_13 = cons(vec![sym("mov-rr"), 20, 2], __th_12);
        let __th_14 = cons(vec![sym("mov-rr"), 21, 3], __th_13);
        let __th_15 = cons(vec![sym("ubfm"), 0, 15, 4, 27], __th_14);
        let __th_16 = cons(vec![sym("str-x"), 0, 31, 512], __th_15);
        let __th_17 = cons(vec![sym("ubfm"), 0, 15, 28, 51], __th_16);
        let __th_18 = cons(vec![sym("str-x"), 0, 31, 520], __th_17);
        let __th_19 = cons(vec![sym("add-r"), 8, 19, 4], __th_18);
        let __th_20 = cons(vec![sym("str-x"), 8, 31, 528], __th_19);
        let __th_21 = cons(vec![sym("ldr-x"), 22, 8, 0], __th_20);
        let __th_22 = cons(vec![sym("add-r"), 22, 20, 22], __th_21);
        let __th_23 = cons(vec![sym("ldr-x"), 24, 8, 8], __th_22);
        let __th_24 = cons(vec![sym("ldr-x"), 25, 8, 16], __th_23);
        let __th_25 = cons(vec![sym("cbnz"), 25, ".Lr5a_jdi_sh"], __th_24);
        let __th_26 = cons(vec![sym("movz"), 24, 0, 0], __th_25);
        let __th_27 = cons(vec![sym("b"), ".Lr5a_jdi_dn"], __th_26);
        let __th_28 = cons(vec![sym("lbl"), ".Lr5a_jdi_sh"], __th_27);
        let __th_29 = cons(vec![sym("movz"), 1, 64, 0], __th_28);
        let __th_30 = cons(vec![sym("sub-r"), 1, 1, 25], __th_29);
        let __th_31 = cons(vec![sym("lslv"), 24, 24, 1], __th_30);
        let __th_32 = cons(vec![sym("lbl"), ".Lr5a_jdi_dn"], __th_31);
        let __th_33 = cons(vec![sym("ldr-x"), 0, 8, 24], __th_32);
        let __th_34 = cons(vec![sym("str-x"), 0, 31, 592], __th_33);
        let __th_35 = cons(vec![sym("ldr-x"), 0, 8, 32], __th_34);
        let __th_36 = cons(vec![sym("str-x"), 0, 31, 600], __th_35);
        let __th_37 = cons(vec![sym("ldr-x"), 0, 8, 40], __th_36);
        let __th_38 = cons(vec![sym("str-x"), 0, 31, 608], __th_37);
        let __th_39 = cons(vec![sym("ldr-x"), 0, 8, 56], __th_38);
        let __th_40 = cons(vec![sym("add-r"), 0, 20, 0], __th_39);
        let __th_41 = cons(vec![sym("str-x"), 0, 31, 536], __th_40);
        let __th_42 = cons(vec![sym("sub-i"), 23, 0, 4], __th_41);
        let __th_43 = cons(vec![sym("movz"), 26, 0, 0], __th_42);
        let __th_44 = cons(vec![sym("lbl"), ".Lr5a_jdm_lp"], __th_43);
        let __th_45 = cons(vec![sym("ldr-x"), 1, 31, 520], __th_44);
        let __th_46 = cons(vec![sym("cmp-r"), 26, 1], __th_45);
        let __th_47 = cons(vec![sym("bcond"), "hs", ".Lr5a_jd_ok"], __th_46);
        let __th_48 = cons(vec![sym("str-x"), 22, 31, 544], __th_47);
        let __th_49 = cons(vec![sym("str-x"), 24, 31, 552], __th_48);
        let __th_50 = cons(vec![sym("str-x"), 25, 31, 560], __th_49);
        let __th_51 = cons(vec![sym("ldr-x"), 0, 31, 592], __th_50);
        let __th_52 = cons(vec![sym("str-x"), 0, 31, 568], __th_51);
        let __th_53 = cons(vec![sym("ldr-x"), 0, 31, 600], __th_52);
        let __th_54 = cons(vec![sym("str-x"), 0, 31, 576], __th_53);
        let __th_55 = cons(vec![sym("ldr-x"), 0, 31, 608], __th_54);
        let __th_56 = cons(vec![sym("str-x"), 0, 31, 584], __th_55);
        let __th_57 = cons(vec![sym("movz"), 0, 0, 0], __th_56);
        let __th_58 = cons(vec![sym("str-x"), 0, 31, 616], __th_57);
        let __th_59 = cons(vec![sym("lbl"), ".Lr5a_jdb_lp"], __th_58);
        let __th_60 = cons(vec![sym("ldr-x"), 1, 31, 512], __th_59);
        let __th_61 = cons(vec![sym("ldr-x"), 7, 31, 616], __th_60);
        let __th_62 = cons(vec![sym("cmp-i"), 7, 4], __th_61);
        let __th_63 = cons(vec![sym("bcond"), "hs", ".Lr5a_jdb_c"], __th_62);
        let __th_64 = cons(vec![sym("add-r-lsl"), 6, 19, 26, 4], __th_63);
        let __th_65 = cons(vec![sym("ubfm"), 2, 7, 0, 0], __th_64);
        let __th_66 = cons(vec![sym("add-r-lsl"), 6, 6, 2, 3], __th_65);
        let __th_67 = cons(vec![sym("cmp-i"), 7, 2], __th_66);
        let __th_68 = cons(vec![sym("bcond"), "lo", ".Lr5a_jdb_y0"], __th_67);
        let __th_69 = cons(vec![sym("add-r-lsl"), 6, 6, 1, 3], __th_68);
        let __th_70 = cons(vec![sym("lbl"), ".Lr5a_jdb_y0"], __th_69);
        let __th_71 = cons(vec![sym("str-x"), 6, 31, 632], __th_70);
        let __th_72 = cons(vec![sym("str-x"), 1, 31, 640], __th_71);
        let __th_73 = cons(vec![sym("movz"), 2, 0, 0], __th_72);
        let __th_74 = cons(vec![sym("str-x"), 2, 31, 624], __th_73);
        let __th_75 = cons(vec![sym("add-i12"), 2, 21, 4], __th_74);
        let __th_76 = cons(vec![sym("str-x"), 2, 31, 648], __th_75);
        let __th_77 = cons(vec![sym("str-x"), 21, 31, 656], __th_76);
        let __th_78 = cons(vec![sym("add-i12"), 2, 21, 4], __th_77);
        let __th_79 = cons(vec![sym("add-i"), 2, 2, 512], __th_78);
        let __th_80 = cons(vec![sym("str-x"), 2, 31, 664], __th_79);
        let __th_81 = cons(vec![sym("b"), ".Lr5a_jdb_go"], __th_80);
        let __th_82 = cons(vec![sym("lbl"), ".Lr5a_jdb_c"], __th_81);
        let __th_83 = cons(vec![sym("add-r-lsl"), 6, 19, 26, 3], __th_82);
        let __th_84 = cons(vec![sym("add-r-lsl"), 6, 6, 1, 4], __th_83);
        let __th_85 = cons(vec![sym("cmp-i"), 7, 4], __th_84);
        let __th_86 = cons(vec![sym("bcond"), "eq", ".Lr5a_jdb_cb"], __th_85);
        let __th_87 = cons(vec![sym("add-r-lsl"), 6, 6, 1, 2], __th_86);
        let __th_88 = cons(vec![sym("lbl"), ".Lr5a_jdb_cb"], __th_87);
        let __th_89 = cons(vec![sym("ubfm"), 1, 1, 1, 63], __th_88);
        let __th_90 = cons(vec![sym("str-x"), 6, 31, 632], __th_89);
        let __th_91 = cons(vec![sym("str-x"), 1, 31, 640], __th_90);
        let __th_92 = cons(vec![sym("sub-i"), 7, 7, 3], __th_91);
        let __th_93 = cons(vec![sym("str-x"), 7, 31, 624], __th_92);
        let __th_94 = cons(vec![sym("add-i12"), 2, 21, 4], __th_93);
        let __th_95 = cons(vec![sym("add-i"), 2, 2, 256], __th_94);
        let __th_96 = cons(vec![sym("str-x"), 2, 31, 648], __th_95);
        let __th_97 = cons(vec![sym("add-i12"), 2, 21, 2], __th_96);
        let __th_98 = cons(vec![sym("str-x"), 2, 31, 656], __th_97);
        let __th_99 = cons(vec![sym("add-i12"), 2, 21, 4], __th_98);
        let __th_100 = cons(vec![sym("add-i"), 2, 2, 1536], __th_99);
        let __th_101 = cons(vec![sym("str-x"), 2, 31, 664], __th_100);
        cons(vec![sym("lbl"), ".Lr5a_jdb_go"], __th_101)
    };
    let a1 = xa_r5a_jdec_huff(a0);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("cbnz"), 17, ".Lr5a_jdi_fl"], __th_1);
        let __th_3 = cons(vec![sym("ldr-x"), 0, 31, 672], __th_2);
        let __th_4 = cons(vec![sym("add-i"), 0, 0, 4], __th_3);
        let __th_5 = cons(vec![sym("sbfm"), 0, 0, 3, 63], __th_4);
        let __th_6 = cons(vec![sym("add-i"), 0, 0, 128], __th_5);
        let __th_7 = cons(vec![sym("cmp-i"), 0, 0], __th_6);
        let __th_8 = cons(vec![sym("bcond"), "ge", ".Lr5a_jdc_lo"], __th_7);
        let __th_9 = cons(vec![sym("movz"), 0, 0, 0], __th_8);
        let __th_10 = cons(vec![sym("lbl"), ".Lr5a_jdc_lo"], __th_9);
        let __th_11 = cons(vec![sym("cmp-i"), 0, 255], __th_10);
        let __th_12 = cons(vec![sym("bcond"), "le", ".Lr5a_jdc_hi"], __th_11);
        let __th_13 = cons(vec![sym("movz"), 0, 255, 0], __th_12);
        let __th_14 = cons(vec![sym("lbl"), ".Lr5a_jdc_hi"], __th_13);
        let __th_15 = cons(xa_r5a_r2(1308691456, 0, 0), __th_14);
        let __th_16 = cons(vec![sym("ldr-x"), 6, 31, 632], __th_15);
        let __th_17 = cons(vec![sym("ldr-x"), 1, 31, 640], __th_16);
        let __th_18 = cons(vec![sym("movz"), 7, 8, 0], __th_17);
        let __th_19 = cons(vec![sym("lbl"), ".Lr5a_jdc_st"], __th_18);
        let __th_20 = cons(vec![sym("str-d"), 0, 6, 0], __th_19);
        let __th_21 = cons(vec![sym("add-r"), 6, 6, 1], __th_20);
        let __th_22 = cons(vec![sym("sub-i"), 7, 7, 1], __th_21);
        let __th_23 = cons(vec![sym("cbnz"), 7, ".Lr5a_jdc_st"], __th_22);
        let __th_24 = cons(vec![sym("b"), ".Lr5a_jdb_nx"], __th_23);
        cons(vec![sym("lbl"), ".Lr5a_jdi_fl"], __th_24)
    };
    let a3 = xa_r5a_idct_pass_onto(a2, ".Lr5a_jip1", 256, 0, 1024, 11);
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5a_jitr"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 7, 6, 3, 5], __th_3);
        let __th_5 = cons(vec![sym("ubfm"), 8, 6, 0, 2], __th_4);
        let __th_6 = cons(vec![sym("add-i"), 10, 31, 0], __th_5);
        let __th_7 = cons(vec![sym("add-r-lsl"), 10, 10, 6, 2], __th_6);
        let __th_8 = cons(vec![sym("ldr-w"), 11, 10, 0], __th_7);
        let __th_9 = cons(vec![sym("add-r-lsl"), 12, 7, 8, 3], __th_8);
        let __th_10 = cons(vec![sym("add-i"), 10, 31, 256], __th_9);
        let __th_11 = cons(vec![sym("add-r-lsl"), 10, 10, 12, 2], __th_10);
        let __th_12 = cons(vec![sym("str-w"), 11, 10, 0], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 6, 6, 1], __th_12);
        let __th_14 = cons(vec![sym("cmp-i"), 6, 64], __th_13);
        cons(vec![sym("bcond"), "lo", ".Lr5a_jitr"], __th_14)
    };
    let a5 = xa_r5a_idct_pass_onto(a4, ".Lr5a_jip2", 256, 0, 131072, 18);
    let __th_1 = a5;
    let __th_2 = cons(vec![sym("ldr-x"), 0, 31, 632], __th_1);
    let __th_3 = cons(vec![sym("ldr-x"), 1, 31, 640], __th_2);
    let __th_4 = cons(vec![sym("movz"), 6, 0, 0], __th_3);
    let __th_5 = cons(vec![sym("lbl"), ".Lr5a_jist"], __th_4);
    let __th_6 = cons(vec![sym("movz"), 7, 0, 0], __th_5);
    let __th_7 = cons(vec![sym("lbl"), ".Lr5a_jisc"], __th_6);
    let __th_8 = cons(vec![sym("add-r-lsl"), 8, 6, 7, 3], __th_7);
    let __th_9 = cons(vec![sym("add-i"), 9, 31, 0], __th_8);
    let __th_10 = cons(vec![sym("add-r-lsl"), 9, 9, 8, 2], __th_9);
    let __th_11 = cons(vec![sym("ldr-w"), 10, 9, 0], __th_10);
    let __th_12 = cons(vec![sym("sbfm"), 10, 10, 0, 31], __th_11);
    let __th_13 = cons(vec![sym("add-i"), 10, 10, 128], __th_12);
    let __th_14 = cons(vec![sym("cmp-i"), 10, 0], __th_13);
    let __th_15 = cons(vec![sym("bcond"), "ge", ".Lr5a_jihi"], __th_14);
    let __th_16 = cons(vec![sym("movz"), 10, 0, 0], __th_15);
    let __th_17 = cons(vec![sym("lbl"), ".Lr5a_jihi"], __th_16);
    let __th_18 = cons(vec![sym("cmp-i"), 10, 255], __th_17);
    let __th_19 = cons(vec![sym("bcond"), "le", ".Lr5a_jiok"], __th_18);
    let __th_20 = cons(vec![sym("movz"), 10, 255, 0], __th_19);
    let __th_21 = cons(vec![sym("lbl"), ".Lr5a_jiok"], __th_20);
    let __th_22 = cons(vec![sym("str-rb"), 10, 0, 7, 0], __th_21);
    let __th_23 = cons(vec![sym("add-i"), 7, 7, 1], __th_22);
    let __th_24 = cons(vec![sym("cmp-i"), 7, 8], __th_23);
    let __th_25 = cons(vec![sym("bcond"), "lo", ".Lr5a_jisc"], __th_24);
    let __th_26 = cons(vec![sym("add-r"), 0, 0, 1], __th_25);
    let __th_27 = cons(vec![sym("add-i"), 6, 6, 1], __th_26);
    let __th_28 = cons(vec![sym("cmp-i"), 6, 8], __th_27);
    let __th_29 = cons(vec![sym("bcond"), "lo", ".Lr5a_jist"], __th_28);
    let __th_30 = cons(vec![sym("lbl"), ".Lr5a_jdb_nx"], __th_29);
    let __th_31 = cons(vec![sym("ldr-x"), 7, 31, 616], __th_30);
    let __th_32 = cons(vec![sym("add-i"), 7, 7, 1], __th_31);
    let __th_33 = cons(vec![sym("str-x"), 7, 31, 616], __th_32);
    let __th_34 = cons(vec![sym("cmp-i"), 7, 6], __th_33);
    let __th_35 = cons(vec![sym("bcond"), "lo", ".Lr5a_jdb_lp"], __th_34);
    let __th_36 = cons(vec![sym("add-i"), 26, 26, 1], __th_35);
    let __th_37 = cons(vec![sym("b"), ".Lr5a_jdm_lp"], __th_36);
    let __th_38 = cons(vec![sym("lbl"), ".Lr5a_jd_rb"], __th_37);
    let __th_39 = cons(vec![sym("ldr-x"), 22, 31, 544], __th_38);
    let __th_40 = cons(vec![sym("ldr-x"), 24, 31, 552], __th_39);
    let __th_41 = cons(vec![sym("ldr-x"), 25, 31, 560], __th_40);
    let __th_42 = cons(vec![sym("ldr-x"), 0, 31, 568], __th_41);
    let __th_43 = cons(vec![sym("str-x"), 0, 31, 592], __th_42);
    let __th_44 = cons(vec![sym("ldr-x"), 0, 31, 576], __th_43);
    let __th_45 = cons(vec![sym("str-x"), 0, 31, 600], __th_44);
    let __th_46 = cons(vec![sym("ldr-x"), 0, 31, 584], __th_45);
    let __th_47 = cons(vec![sym("str-x"), 0, 31, 608], __th_46);
    let __th_48 = cons(vec![sym("movz"), 7, 1, 0], __th_47);
    let __th_49 = cons(vec![sym("b"), ".Lr5a_jd_fn"], __th_48);
    let __th_50 = cons(vec![sym("lbl"), ".Lr5a_jd_ok"], __th_49);
    let __th_51 = cons(vec![sym("movz"), 7, 0, 0], __th_50);
    let __th_52 = cons(vec![sym("lbl"), ".Lr5a_jd_fn"], __th_51);
    let __th_53 = cons(vec![sym("cbnz"), 25, ".Lr5a_jdo_sh"], __th_52);
    let __th_54 = cons(vec![sym("movz"), 24, 0, 0], __th_53);
    let __th_55 = cons(vec![sym("b"), ".Lr5a_jdo_dn"], __th_54);
    let __th_56 = cons(vec![sym("lbl"), ".Lr5a_jdo_sh"], __th_55);
    let __th_57 = cons(vec![sym("movz"), 1, 64, 0], __th_56);
    let __th_58 = cons(vec![sym("sub-r"), 1, 1, 25], __th_57);
    let __th_59 = cons(vec![sym("lsrv"), 24, 24, 1], __th_58);
    let __th_60 = cons(vec![sym("lbl"), ".Lr5a_jdo_dn"], __th_59);
    let __th_61 = cons(vec![sym("ldr-x"), 8, 31, 528], __th_60);
    let __th_62 = cons(vec![sym("sub-r"), 22, 22, 20], __th_61);
    let __th_63 = cons(vec![sym("str-x"), 22, 8, 0], __th_62);
    let __th_64 = cons(vec![sym("str-x"), 24, 8, 8], __th_63);
    let __th_65 = cons(vec![sym("str-x"), 25, 8, 16], __th_64);
    let __th_66 = cons(vec![sym("ldr-x"), 0, 31, 592], __th_65);
    let __th_67 = cons(vec![sym("str-x"), 0, 8, 24], __th_66);
    let __th_68 = cons(vec![sym("ldr-x"), 0, 31, 600], __th_67);
    let __th_69 = cons(vec![sym("str-x"), 0, 8, 32], __th_68);
    let __th_70 = cons(vec![sym("ldr-x"), 0, 31, 608], __th_69);
    let __th_71 = cons(vec![sym("str-x"), 0, 8, 40], __th_70);
    let __th_72 = cons(vec![sym("str-x"), 26, 8, 48], __th_71);
    let __th_73 = cons(vec![sym("str-x"), 7, 8, 56], __th_72);
    let __th_74 = cons(vec![sym("ldr-x"), 19, 31, 680], __th_73);
    let __th_75 = cons(vec![sym("ldr-x"), 20, 31, 688], __th_74);
    let __th_76 = cons(vec![sym("ldr-x"), 21, 31, 696], __th_75);
    let __th_77 = cons(vec![sym("ldr-x"), 22, 31, 704], __th_76);
    let __th_78 = cons(vec![sym("ldr-x"), 23, 31, 712], __th_77);
    let __th_79 = cons(vec![sym("ldr-x"), 24, 31, 720], __th_78);
    let __th_80 = cons(vec![sym("ldr-x"), 25, 31, 728], __th_79);
    let __th_81 = cons(vec![sym("ldr-x"), 26, 31, 736], __th_80);
    let __th_82 = cons(vec![sym("add-i"), 31, 31, 768], __th_81);
    let __th_83 = cons(vec![sym("movz"), 0, 1, 0], __th_82);
    cons(vec![sym("b"), ".Lr5a_jd_r"], __th_83)
}

/// Emit AArch64 64-bit JPEG Huffman bit-packer `put64` (x0=bits, x1=nbits 1..27 -> x24=bb, x25=bc, x22=out_ptr).
/// Uses SWAR 8-byte zero-0xFF fast path (`rev x0, x24` + 1x `str-x`), falling back to byte-stuffing on any 0xFF!
// local
fn xa_r5a_jenc_put64(pfx: Val, acc: Val) -> Val {
    let lfl = concat(pfx, "_fl");
    let lnf = concat(pfx, "_nf");
    let lsl = concat(pfx, "_sl");
    let llp = concat(pfx, "_lp");
    let lff = concat(pfx, "_ff");
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("add-r"), 2, 25, 1], __th_1);
    let __th_3 = cons(vec![sym("cmp-i"), 2, 64], __th_2);
    let __th_4 = cons(vec![sym("bcond"), "hs", lfl], __th_3);
    let __th_5 = cons(vec![sym("lslv"), 24, 24, 1], __th_4);
    let __th_6 = cons(vec![sym("orr-r"), 24, 24, 0], __th_5);
    let __th_7 = cons(vec![sym("mov-rr"), 25, 2], __th_6);
    let __th_8 = cons(vec![sym("b"), lnf], __th_7);
    let __th_9 = cons(vec![sym("lbl"), lfl], __th_8);
    let __th_10 = cons(vec![sym("sub-i"), 2, 2, 64], __th_9);
    let __th_11 = cons(vec![sym("movz"), 6, 64, 0], __th_10);
    let __th_12 = cons(vec![sym("sub-r"), 6, 6, 25], __th_11);
    let __th_13 = cons(vec![sym("lslv"), 24, 24, 6], __th_12);
    let __th_14 = cons(vec![sym("lsrv"), 6, 0, 2], __th_13);
    let __th_15 = cons(vec![sym("orr-r"), 24, 24, 6], __th_14);
    let __th_16 = cons(vec![sym("raw-u32"), 3670019840], __th_15);
    let __th_17 = cons(vec![sym("movz"), 6, 65535, 0], __th_16);
    let __th_18 = cons(vec![sym("movk"), 6, 65535, 1], __th_17);
    let __th_19 = cons(vec![sym("movk"), 6, 65535, 2], __th_18);
    let __th_20 = cons(vec![sym("movk"), 6, 65535, 3], __th_19);
    let __th_21 = cons(vec![sym("eor-r"), 6, 0, 6], __th_20);
    let __th_22 = cons(vec![sym("movz"), 7, 257, 0], __th_21);
    let __th_23 = cons(vec![sym("movk"), 7, 257, 1], __th_22);
    let __th_24 = cons(vec![sym("movk"), 7, 257, 2], __th_23);
    let __th_25 = cons(vec![sym("movk"), 7, 257, 3], __th_24);
    let __th_26 = cons(vec![sym("sub-r"), 6, 6, 7], __th_25);
    let __th_27 = cons(vec![sym("and-r"), 6, 6, 0], __th_26);
    let __th_28 = cons(vec![sym("movz"), 7, 32896, 0], __th_27);
    let __th_29 = cons(vec![sym("movk"), 7, 32896, 1], __th_28);
    let __th_30 = cons(vec![sym("movk"), 7, 32896, 2], __th_29);
    let __th_31 = cons(vec![sym("movk"), 7, 32896, 3], __th_30);
    let __th_32 = cons(vec![sym("and-r"), 6, 6, 7], __th_31);
    let __th_33 = cons(vec![sym("cbnz"), 6, lsl], __th_32);
    let __th_34 = cons(vec![sym("str-x"), 0, 22, 0], __th_33);
    let __th_35 = cons(vec![sym("add-i"), 22, 22, 8], __th_34);
    let __th_36 = cons(vec![sym("b"), lff], __th_35);
    let __th_37 = cons(vec![sym("lbl"), lsl], __th_36);
    let __th_38 = cons(vec![sym("movz"), 6, 8, 0], __th_37);
    let __th_39 = cons(vec![sym("lbl"), llp], __th_38);
    let __th_40 = cons(vec![sym("ubfm"), 7, 0, 0, 7], __th_39);
    let __th_41 = cons(vec![sym("str-b"), 7, 22, 0], __th_40);
    let __th_42 = cons(vec![sym("add-i"), 22, 22, 1], __th_41);
    let __th_43 = cons(vec![sym("cmp-i"), 7, 255], __th_42);
    let __th_44 = cons(vec![sym("bcond"), "ne", concat(pfx, "_n0")], __th_43);
    let __th_45 = cons(vec![sym("str-b"), 31, 22, 0], __th_44);
    let __th_46 = cons(vec![sym("add-i"), 22, 22, 1], __th_45);
    let __th_47 = cons(vec![sym("lbl"), concat(pfx, "_n0")], __th_46);
    let __th_48 = cons(vec![sym("ubfm"), 0, 0, 8, 63], __th_47);
    let __th_49 = cons(vec![sym("sub-i"), 6, 6, 1], __th_48);
    let __th_50 = cons(vec![sym("cbnz"), 6, llp], __th_49);
    let __th_51 = cons(vec![sym("lbl"), lff], __th_50);
    let __th_52 = cons(vec![sym("mov-rr"), 25, 2], __th_51);
    let __th_53 = cons(vec![sym("cbz"), 2, concat(pfx, "_zr")], __th_52);
    let __th_54 = cons(vec![sym("movz"), 6, 64, 0], __th_53);
    let __th_55 = cons(vec![sym("sub-r"), 6, 6, 2], __th_54);
    let __th_56 = cons(vec![sym("lslv"), 24, 15, 6], __th_55);
    let __th_57 = cons(vec![sym("lsrv"), 24, 24, 6], __th_56);
    let __th_58 = cons(vec![sym("b"), lnf], __th_57);
    let __th_59 = cons(vec![sym("lbl"), concat(pfx, "_zr")], __th_58);
    let __th_60 = cons(vec![sym("movz"), 24, 0, 0], __th_59);
    cons(vec![sym("lbl"), lnf], __th_60)
}

/// Emit AArch64 NEON 16x16 RGB24 -> Y420 into [sp+640..1023] (Y 256B + Cb 64B + Cr 64B) using ld3.16b!
/// Reads from [x20 + x26*48], row stride [sp+1032]. Exact BT.601 + alternating +1/+2 2x2 chroma bias!
// local
fn xa_r5a_jenc_rgb16(acc: Val) -> Val {
    let ycc4 = (|a, is_hi| {
        let uop = (if al_truthy(&(is_hi)) { 1863361536 } else { 789619712 });
        let nop = (if al_truthy(&(is_hi)) { 1314998272 } else { 241256448 });
        let __th_1 = a;
        let __th_2 = cons(xa_r5a_r2(uop, 16, 3), __th_1);
        let __th_3 = cons(xa_r5a_r2(uop, 17, 4), __th_2);
        let __th_4 = cons(xa_r5a_r2(uop, 18, 5), __th_3);
        let __th_5 = cons(vec![sym("v-mov"), 19, 24], __th_4);
        let __th_6 = cons(xa_r5a_r3(1319146496, 19, 16, 20), __th_5);
        let __th_7 = cons(xa_r5a_r3(1319146496, 19, 17, 21), __th_6);
        let __th_8 = cons(xa_r5a_r3(1319146496, 19, 18, 22), __th_7);
        let __th_9 = cons(xa_r5a_r2(1328546816, 19, 19), __th_8);
        let __th_10 = cons(xa_r5a_r2(nop, 28, 19), __th_9);
        let __th_11 = cons(vec![sym("v-mov"), 19, 25], __th_10);
        let __th_12 = cons(xa_r5a_r3(1319146496, 19, 16, 26), __th_11);
        let __th_13 = cons(xa_r5a_r3(1319146496, 19, 17, 27), __th_12);
        let __th_14 = cons(xa_r5a_r3(1319146496, 19, 18, 24), __th_13);
        let __th_15 = cons(xa_r5a_r2(1328546816, 19, 19), __th_14);
        let __th_16 = cons(xa_r5a_r2(nop, 29, 19), __th_15);
        let __th_17 = cons(vec![sym("v-mov"), 19, 25], __th_16);
        let __th_18 = cons(xa_r5a_r3(1319146496, 19, 16, 24), __th_17);
        let __th_19 = cons(xa_r5a_r3(1319146496, 19, 17, 23), __th_18);
        let __th_20 = cons(xa_r5a_r3(1319146496, 19, 18, 31), __th_19);
        let __th_21 = cons(xa_r5a_r2(1328546816, 19, 19), __th_20);
        cons(xa_r5a_r2(nop, 30, 19), __th_21)
    });
    let row8 = (|is_hi, cr_off, a| {
        let uop = (if al_truthy(&(is_hi)) { 1862837248 } else { 789095424 });
        let qop = (if al_truthy(&(is_hi)) { 1847666688 } else { 773924864 });
        let __th_1 = ycc4(ycc4({
            let __th_1 = a;
            let __th_2 = cons(xa_r5a_r2(uop, 3, 0), __th_1);
            let __th_3 = cons(xa_r5a_r2(uop, 4, 1), __th_2);
            cons(xa_r5a_r2(uop, 5, 2), __th_3)
        }, None), true);
        let __th_2 = cons(xa_r5a_r2(qop, 6, 28), __th_1);
        let __th_3 = cons(xa_r5a_r2(qop, 7, 29), __th_2);
        let __th_4 = cons(xa_r5a_r2(773924864, 3, 30), __th_3);
        cons(vec![sym("str-d"), 3, 31, (if al_truthy(&(is_hi)) { (cr_off + 8) } else { cr_off })], __th_4)
    });
    let __th_1 = acc;
    let __th_2 = xa_r5a_dup_s4_full(20, 19595, __th_1);
    let __th_3 = xa_r5a_dup_s4_full(21, 38470, __th_2);
    let __th_4 = xa_r5a_dup_s4_full(22, 7471, __th_3);
    let __th_5 = xa_r5a_dup_s4_full(23, -27439, __th_4);
    let __th_6 = xa_r5a_dup_s4_full(24, 32768, __th_5);
    let __th_7 = xa_r5a_dup_s4_full(25, 8421375, __th_6);
    let __th_8 = xa_r5a_dup_s4_full(26, -11059, __th_7);
    let __th_9 = xa_r5a_dup_s4_full(27, -21709, __th_8);
    let __th_10 = xa_r5a_dup_s4_full(31, -5329, __th_9);
    let __th_11 = cons(vec![sym("add-r-lsl"), 6, 26, 26, 1], __th_10);
    let __th_12 = cons(vec![sym("add-r-lsl"), 6, 20, 6, 4], __th_11);
    let __th_13 = cons(vec![sym("ldr-x"), 8, 31, 1032], __th_12);
    let __th_14 = cons(vec![sym("add-i"), 9, 31, 640], __th_13);
    let __th_15 = cons(vec![sym("add-i"), 10, 31, 896], __th_14);
    let __th_16 = cons(vec![sym("add-i"), 11, 31, 960], __th_15);
    let __th_17 = cons(vec![sym("movz"), 12, 8, 0], __th_16);
    let __th_18 = cons(vec![sym("lbl"), ".Lr5a_r16lp"], __th_17);
    let __th_19 = cons(vec![sym("raw-u32"), 1279279296], __th_18);
    let __th_20 = row8(None, 16, __th_19);
    let __th_21 = row8(true, 16, __th_20);
    let __th_22 = cons(vec![sym("str-q"), 6, 9, 0], __th_21);
    let __th_23 = cons(vec![sym("str-q"), 7, 31, 0], __th_22);
    let __th_24 = cons(vec![sym("add-r"), 6, 6, 8], __th_23);
    let __th_25 = cons(vec![sym("raw-u32"), 1279279296], __th_24);
    let __th_26 = row8(None, 48, __th_25);
    let __th_27 = row8(true, 48, __th_26);
    let __th_28 = cons(vec![sym("str-q"), 6, 9, 16], __th_27);
    let __th_29 = cons(vec![sym("str-q"), 7, 31, 32], __th_28);
    let __th_30 = cons(vec![sym("add-r"), 6, 6, 8], __th_29);
    let __th_31 = cons(vec![sym("add-i"), 9, 9, 32], __th_30);
    let __th_32 = cons(vec![sym("movz"), 13, 0, 0], __th_31);
    let __th_33 = cons(vec![sym("lbl"), ".Lr5a_r16c"], __th_32);
    let __th_34 = cons(vec![sym("add-i"), 14, 31, 0], __th_33);
    let __th_35 = cons(vec![sym("add-r-lsl"), 14, 14, 13, 1], __th_34);
    let __th_36 = cons(vec![sym("ldr-b"), 0, 14, 0], __th_35);
    let __th_37 = cons(vec![sym("ldr-b"), 1, 14, 1], __th_36);
    let __th_38 = cons(vec![sym("add-r"), 0, 0, 1], __th_37);
    let __th_39 = cons(vec![sym("ldr-b"), 1, 14, 32], __th_38);
    let __th_40 = cons(vec![sym("add-r"), 0, 0, 1], __th_39);
    let __th_41 = cons(vec![sym("ldr-b"), 1, 14, 33], __th_40);
    let __th_42 = cons(vec![sym("add-r"), 0, 0, 1], __th_41);
    let __th_43 = cons(vec![sym("ubfm"), 1, 13, 0, 0], __th_42);
    let __th_44 = cons(vec![sym("add-i"), 1, 1, 1], __th_43);
    let __th_45 = cons(vec![sym("add-r"), 0, 0, 1], __th_44);
    let __th_46 = cons(vec![sym("ubfm"), 0, 0, 2, 63], __th_45);
    let __th_47 = cons(vec![sym("str-rb"), 0, 10, 13, 0], __th_46);
    let __th_48 = cons(vec![sym("ldr-b"), 0, 14, 16], __th_47);
    let __th_49 = cons(vec![sym("ldr-b"), 1, 14, 17], __th_48);
    let __th_50 = cons(vec![sym("add-r"), 0, 0, 1], __th_49);
    let __th_51 = cons(vec![sym("ldr-b"), 1, 14, 48], __th_50);
    let __th_52 = cons(vec![sym("add-r"), 0, 0, 1], __th_51);
    let __th_53 = cons(vec![sym("ldr-b"), 1, 14, 49], __th_52);
    let __th_54 = cons(vec![sym("add-r"), 0, 0, 1], __th_53);
    let __th_55 = cons(vec![sym("ubfm"), 1, 13, 0, 0], __th_54);
    let __th_56 = cons(vec![sym("add-i"), 1, 1, 1], __th_55);
    let __th_57 = cons(vec![sym("add-r"), 0, 0, 1], __th_56);
    let __th_58 = cons(vec![sym("ubfm"), 0, 0, 2, 63], __th_57);
    let __th_59 = cons(vec![sym("str-rb"), 0, 11, 13, 0], __th_58);
    let __th_60 = cons(vec![sym("add-i"), 13, 13, 1], __th_59);
    let __th_61 = cons(vec![sym("cmp-i"), 13, 8], __th_60);
    let __th_62 = cons(vec![sym("bcond"), "lo", ".Lr5a_r16c"], __th_61);
    let __th_63 = cons(vec![sym("add-i"), 10, 10, 8], __th_62);
    let __th_64 = cons(vec![sym("add-i"), 11, 11, 8], __th_63);
    let __th_65 = cons(vec![sym("sub-i"), 12, 12, 1], __th_64);
    cons(vec![sym("cbnz"), 12, ".Lr5a_r16lp"], __th_65)
}

/// Emit direct DC+AC Huffman encoding from zigzag s16[64] at [sp+512..639] + 64-bit nz_mask in x27.
// local
fn xa_r5a_jenc_huff(acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("movz"), 0, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("ubfm"), 11, 27, 0, 0], __th_2);
        let __th_4 = cons(vec![sym("cbz"), 11, ".Lr5a_je_dcz"], __th_3);
        let __th_5 = cons(vec![sym("ldr-h"), 0, 31, 512], __th_4);
        let __th_6 = cons(vec![sym("sbfm"), 0, 0, 0, 15], __th_5);
        let __th_7 = cons(vec![sym("lbl"), ".Lr5a_je_dcz"], __th_6);
        let __th_8 = cons(vec![sym("ldr-x"), 7, 31, 1064], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 11, 31, 1072], __th_8);
        let __th_10 = cons(vec![sym("add-r-lsl"), 11, 11, 7, 3], __th_9);
        let __th_11 = cons(vec![sym("ldr-x"), 2, 11, 0], __th_10);
        let __th_12 = cons(vec![sym("str-x"), 0, 11, 0], __th_11);
        let __th_13 = cons(vec![sym("sub-r"), 0, 0, 2], __th_12);
        let __th_14 = cons(vec![sym("add-i"), 6, 0, 1023], __th_13);
        let __th_15 = cons(vec![sym("cmp-i"), 6, 2046], __th_14);
        let __th_16 = cons(vec![sym("bcond"), "hi", ".Lr5a_je_dbig"], __th_15);
        let __th_17 = cons(vec![sym("add-i12"), 11, 21, 1], __th_16);
        let __th_18 = cons(vec![sym("add-i"), 11, 11, 2052], __th_17);
        let __th_19 = cons(vec![sym("ldr-rw"), 2, 11, 6, 1], __th_18);
        let __th_20 = cons(vec![sym("ubfm"), 1, 2, 16, 31], __th_19);
        let __th_21 = cons(vec![sym("ubfm"), 2, 2, 0, 15], __th_20);
        let __th_22 = cons(vec![sym("b"), ".Lr5a_je_dem"], __th_21);
        let __th_23 = cons(vec![sym("lbl"), ".Lr5a_je_dbig"], __th_22);
        let __th_24 = cons(vec![sym("add-i"), 6, 0, 2047], __th_23);
        let __th_25 = cons(vec![sym("cmp-i"), 6, 4094], __th_24);
        let __th_26 = cons(vec![sym("bcond"), "hi", ".Lr5a_je_err"], __th_25);
        let __th_27 = cons(vec![sym("movz"), 1, 11, 0], __th_26);
        let __th_28 = cons(vec![sym("sbfm"), 6, 0, 63, 63], __th_27);
        let __th_29 = cons(vec![sym("add-r"), 2, 0, 6], __th_28);
        let __th_30 = cons(vec![sym("ubfm"), 2, 2, 0, 10], __th_29);
        let __th_31 = cons(vec![sym("lbl"), ".Lr5a_je_dem"], __th_30);
        let __th_32 = cons(vec![sym("movz"), 11, 0, 0], __th_31);
        let __th_33 = cons(vec![sym("cbz"), 7, ".Lr5a_je_db0"], __th_32);
        let __th_34 = cons(vec![sym("movz"), 11, 16, 0], __th_33);
        let __th_35 = cons(vec![sym("lbl"), ".Lr5a_je_db0"], __th_34);
        let __th_36 = cons(vec![sym("add-r"), 11, 11, 1], __th_35);
        let __th_37 = cons(vec![sym("add-i"), 6, 21, 1792], __th_36);
        let __th_38 = cons(vec![sym("add-r-lsl"), 6, 6, 11, 3], __th_37);
        let __th_39 = cons(vec![sym("ldr-w"), 0, 6, 0], __th_38);
        let __th_40 = cons(vec![sym("ldr-w"), 1, 6, 4], __th_39);
        let __th_41 = cons(vec![sym("orr-r"), 0, 0, 2], __th_40);
        cons(vec![sym("mov-rr"), 15, 0], __th_41)
    };
    let a1 = xa_r5a_jenc_put64(".Lr5a_jedc", a0);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("ldr-x"), 7, 31, 1064], __th_1);
        let __th_3 = cons(vec![sym("add-i12"), 10, 21, 3], __th_2);
        let __th_4 = cons(vec![sym("add-i"), 10, 10, 2048], __th_3);
        let __th_5 = cons(vec![sym("cbz"), 7, ".Lr5a_je_ab0"], __th_4);
        let __th_6 = cons(vec![sym("add-i"), 10, 10, 2048], __th_5);
        let __th_7 = cons(vec![sym("lbl"), ".Lr5a_je_ab0"], __th_6);
        let __th_8 = cons(vec![sym("add-i12"), 12, 21, 2], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 12, 12, 2048], __th_8);
        let __th_10 = cons(vec![sym("ubfm"), 27, 27, 1, 63], __th_9);
        let __th_11 = cons(vec![sym("movz"), 13, 0, 0], __th_10);
        let __th_12 = cons(vec![sym("cbz"), 27, ".Lr5a_je_aend"], __th_11);
        let __th_13 = cons(vec![sym("lbl"), ".Lr5a_je_alp"], __th_12);
        let __th_14 = cons(vec![sym("raw-u32"), 3670016872], __th_13);
        let __th_15 = cons(vec![sym("raw-u32"), 3670020360], __th_14);
        let __th_16 = cons(vec![sym("sub-i"), 11, 27, 1], __th_15);
        let __th_17 = cons(vec![sym("and-r"), 27, 27, 11], __th_16);
        let __th_18 = cons(vec![sym("sub-r"), 9, 8, 13], __th_17);
        let __th_19 = cons(vec![sym("add-i"), 13, 8, 1], __th_18);
        let __th_20 = cons(vec![sym("add-i"), 11, 31, 514], __th_19);
        let __th_21 = cons(vec![sym("add-r-lsl"), 11, 11, 8, 1], __th_20);
        let __th_22 = cons(vec![sym("ldr-h"), 14, 11, 0], __th_21);
        let __th_23 = cons(vec![sym("sbfm"), 14, 14, 0, 15], __th_22);
        let __th_24 = cons(vec![sym("lbl"), ".Lr5a_je_zrl"], __th_23);
        let __th_25 = cons(vec![sym("cmp-i"), 9, 16], __th_24);
        let __th_26 = cons(vec![sym("bcond"), "lo", ".Lr5a_je_asym"], __th_25);
        let __th_27 = cons(vec![sym("sub-i"), 9, 9, 16], __th_26);
        let __th_28 = cons(vec![sym("ldr-w"), 0, 10, 1920], __th_27);
        let __th_29 = cons(vec![sym("ldr-w"), 1, 10, 1924], __th_28);
        cons(vec![sym("mov-rr"), 15, 0], __th_29)
    };
    let a3 = xa_r5a_jenc_put64(".Lr5a_jezr", a2);
    let a4 = {
        let __th_1 = a3;
        let __th_2 = cons(vec![sym("b"), ".Lr5a_je_zrl"], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5a_je_asym"], __th_2);
        let __th_4 = cons(vec![sym("add-i"), 6, 14, 1023], __th_3);
        let __th_5 = cons(vec![sym("cmp-i"), 6, 2046], __th_4);
        let __th_6 = cons(vec![sym("bcond"), "hi", ".Lr5a_je_err"], __th_5);
        let __th_7 = cons(vec![sym("add-r-lsl"), 11, 12, 14, 2], __th_6);
        let __th_8 = cons(vec![sym("ldr-w"), 2, 11, 0], __th_7);
        let __th_9 = cons(vec![sym("ubfm"), 1, 2, 16, 31], __th_8);
        let __th_10 = cons(vec![sym("ubfm"), 2, 2, 0, 15], __th_9);
        let __th_11 = cons(vec![sym("orr-r-lsl"), 11, 1, 9, 4], __th_10);
        let __th_12 = cons(vec![sym("add-r-lsl"), 11, 10, 11, 3], __th_11);
        let __th_13 = cons(vec![sym("ldr-w"), 0, 11, 0], __th_12);
        let __th_14 = cons(vec![sym("ldr-w"), 1, 11, 4], __th_13);
        let __th_15 = cons(vec![sym("orr-r"), 0, 0, 2], __th_14);
        cons(vec![sym("mov-rr"), 15, 0], __th_15)
    };
    let a5 = xa_r5a_jenc_put64(".Lr5a_jeac", a4);
    let a6 = {
        let __th_1 = a5;
        let __th_2 = cons(vec![sym("cbnz"), 27, ".Lr5a_je_alp"], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5a_je_aend"], __th_2);
        let __th_4 = cons(vec![sym("cmp-i"), 13, 63], __th_3);
        let __th_5 = cons(vec![sym("bcond"), "ge", ".Lr5a_je_bdn"], __th_4);
        let __th_6 = cons(vec![sym("ldr-w"), 0, 10, 0], __th_5);
        let __th_7 = cons(vec![sym("ldr-w"), 1, 10, 4], __th_6);
        cons(vec![sym("mov-rr"), 15, 0], __th_7)
    };
    xa_r5a_jenc_put64(".Lr5a_jeeb", a6)
}

/// Emit AArch64 NEON `flt 15 mode=0/1/11` fused JPEG fast encoder (RGB24->Y420 + NEON FDCT + Quant + Direct Huffman!).
/// Entry: x1=dp(out), x2=rp(raw), x3=pp(etab 18432B), x4=nmcu, x5=mode(0/1/11), x15=fbm>>12 (bits 4..27=stride).
// local
fn xa_r5a_jenc_row_onto(acc: Val) -> Val {
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("lbl"), ".Lr5a_jenc_row"], __th_1);
        let __th_3 = cons(vec![sym("sub-i"), 31, 31, 1216], __th_2);
        let __th_4 = cons(vec![sym("str-x"), 19, 31, 1120], __th_3);
        let __th_5 = cons(vec![sym("str-x"), 20, 31, 1128], __th_4);
        let __th_6 = cons(vec![sym("str-x"), 21, 31, 1136], __th_5);
        let __th_7 = cons(vec![sym("str-x"), 22, 31, 1144], __th_6);
        let __th_8 = cons(vec![sym("str-x"), 23, 31, 1152], __th_7);
        let __th_9 = cons(vec![sym("str-x"), 24, 31, 1160], __th_8);
        let __th_10 = cons(vec![sym("str-x"), 25, 31, 1168], __th_9);
        let __th_11 = cons(vec![sym("str-x"), 26, 31, 1176], __th_10);
        let __th_12 = cons(vec![sym("str-x"), 27, 31, 1184], __th_11);
        let __th_13 = cons(vec![sym("mov-rr"), 19, 1], __th_12);
        let __th_14 = cons(vec![sym("mov-rr"), 20, 2], __th_13);
        let __th_15 = cons(vec![sym("mov-rr"), 21, 3], __th_14);
        let __th_16 = cons(vec![sym("str-x"), 5, 31, 1024], __th_15);
        let __th_17 = cons(vec![sym("ubfm"), 0, 15, 4, 27], __th_16);
        let __th_18 = cons(vec![sym("str-x"), 0, 31, 1032], __th_17);
        let __th_19 = cons(vec![sym("str-x"), 4, 31, 1040], __th_18);
        let __th_20 = cons(vec![sym("ldr-w"), 22, 19, 0], __th_19);
        let __th_21 = cons(vec![sym("add-r"), 22, 19, 22], __th_20);
        let __th_22 = cons(vec![sym("ldr-w"), 23, 19, 4], __th_21);
        let __th_23 = cons(vec![sym("add-r"), 23, 19, 23], __th_22);
        let __th_24 = cons(vec![sym("sub-i"), 23, 23, 3072], __th_23);
        let __th_25 = cons(vec![sym("ldur-x"), 24, 19, 12], __th_24);
        let __th_26 = cons(vec![sym("ldr-w"), 25, 19, 20], __th_25);
        let __th_27 = cons(vec![sym("ldr-w"), 0, 19, 28], __th_26);
        let __th_28 = cons(vec![sym("sub-i"), 0, 0, 2048], __th_27);
        let __th_29 = cons(vec![sym("str-x"), 0, 31, 1072], __th_28);
        let __th_30 = cons(vec![sym("ldr-w"), 0, 19, 32], __th_29);
        let __th_31 = cons(vec![sym("sub-i"), 0, 0, 2048], __th_30);
        let __th_32 = cons(vec![sym("str-x"), 0, 31, 1080], __th_31);
        let __th_33 = cons(vec![sym("ldr-w"), 0, 19, 36], __th_32);
        let __th_34 = cons(vec![sym("sub-i"), 0, 0, 2048], __th_33);
        let __th_35 = cons(vec![sym("str-x"), 0, 31, 1088], __th_34);
        let __th_36 = cons(vec![sym("movz"), 26, 0, 0], __th_35);
        let __th_37 = cons(vec![sym("lbl"), ".Lr5a_jem_lp"], __th_36);
        let __th_38 = cons(vec![sym("ldr-x"), 0, 31, 1040], __th_37);
        let __th_39 = cons(vec![sym("cmp-r"), 26, 0], __th_38);
        let __th_40 = cons(vec![sym("bcond"), "hs", ".Lr5a_je_dn"], __th_39);
        let __th_41 = cons(vec![sym("cmp-r"), 22, 23], __th_40);
        let __th_42 = cons(vec![sym("bcond"), "hi", ".Lr5a_je_dn"], __th_41);
        let __th_43 = cons(vec![sym("ldr-x"), 0, 31, 1024], __th_42);
        let __th_44 = cons(vec![sym("cmp-i"), 0, 11], __th_43);
        cons(vec![sym("bcond"), "ne", ".Lr5a_je_nrgb"], __th_44)
    };
    let a1 = {
        let __th_1 = xa_r5a_jenc_rgb16(a0);
        let __th_2 = cons(vec![sym("lbl"), ".Lr5a_je_nrgb"], __th_1);
        let __th_3 = cons(vec![sym("movz"), 0, 0, 0], __th_2);
        let __th_4 = cons(vec![sym("str-x"), 0, 31, 1056], __th_3);
        let __th_5 = cons(vec![sym("lbl"), ".Lr5a_jeb_lp"], __th_4);
        let __th_6 = cons(vec![sym("ldr-x"), 5, 31, 1024], __th_5);
        let __th_7 = cons(vec![sym("ldr-x"), 7, 31, 1056], __th_6);
        let __th_8 = cons(vec![sym("cbnz"), 5, ".Lr5a_jeb_y4"], __th_7);
        let __th_9 = cons(vec![sym("add-r-lsl"), 6, 20, 26, 3], __th_8);
        let __th_10 = cons(vec![sym("ldr-x"), 8, 31, 1032], __th_9);
        let __th_11 = cons(vec![sym("movz"), 0, 0, 0], __th_10);
        let __th_12 = cons(vec![sym("str-x"), 0, 31, 1064], __th_11);
        let __th_13 = cons(vec![sym("b"), ".Lr5a_jeb_ld"], __th_12);
        let __th_14 = cons(vec![sym("lbl"), ".Lr5a_jeb_y4"], __th_13);
        let __th_15 = cons(vec![sym("cmp-i"), 5, 11], __th_14);
        let __th_16 = cons(vec![sym("bcond"), "eq", ".Lr5a_jeb_r16"], __th_15);
        let __th_17 = cons(vec![sym("ldr-x"), 8, 31, 1032], __th_16);
        let __th_18 = cons(vec![sym("cmp-i"), 7, 4], __th_17);
        let __th_19 = cons(vec![sym("bcond"), "hs", ".Lr5a_jeb_s1c"], __th_18);
        let __th_20 = cons(vec![sym("add-r-lsl"), 6, 20, 26, 4], __th_19);
        let __th_21 = cons(vec![sym("ubfm"), 0, 7, 0, 0], __th_20);
        let __th_22 = cons(vec![sym("add-r-lsl"), 6, 6, 0, 3], __th_21);
        let __th_23 = cons(vec![sym("cmp-i"), 7, 2], __th_22);
        let __th_24 = cons(vec![sym("bcond"), "lo", ".Lr5a_jeb_s1y"], __th_23);
        let __th_25 = cons(vec![sym("add-r-lsl"), 6, 6, 8, 3], __th_24);
        let __th_26 = cons(vec![sym("lbl"), ".Lr5a_jeb_s1y"], __th_25);
        let __th_27 = cons(vec![sym("movz"), 0, 0, 0], __th_26);
        let __th_28 = cons(vec![sym("str-x"), 0, 31, 1064], __th_27);
        let __th_29 = cons(vec![sym("b"), ".Lr5a_jeb_ld"], __th_28);
        let __th_30 = cons(vec![sym("lbl"), ".Lr5a_jeb_s1c"], __th_29);
        let __th_31 = cons(vec![sym("add-r-lsl"), 6, 20, 26, 3], __th_30);
        let __th_32 = cons(vec![sym("add-r-lsl"), 6, 6, 8, 4], __th_31);
        let __th_33 = cons(vec![sym("cmp-i"), 7, 4], __th_32);
        let __th_34 = cons(vec![sym("bcond"), "eq", ".Lr5a_jeb_s1cb"], __th_33);
        let __th_35 = cons(vec![sym("add-r-lsl"), 6, 6, 8, 2], __th_34);
        let __th_36 = cons(vec![sym("lbl"), ".Lr5a_jeb_s1cb"], __th_35);
        let __th_37 = cons(vec![sym("ubfm"), 8, 8, 1, 63], __th_36);
        let __th_38 = cons(vec![sym("sub-i"), 0, 7, 3], __th_37);
        let __th_39 = cons(vec![sym("str-x"), 0, 31, 1064], __th_38);
        let __th_40 = cons(vec![sym("b"), ".Lr5a_jeb_ld"], __th_39);
        let __th_41 = cons(vec![sym("lbl"), ".Lr5a_jeb_r16"], __th_40);
        let __th_42 = cons(vec![sym("cmp-i"), 7, 4], __th_41);
        let __th_43 = cons(vec![sym("bcond"), "hs", ".Lr5a_jeb_r16c"], __th_42);
        let __th_44 = cons(vec![sym("add-i"), 6, 31, 640], __th_43);
        let __th_45 = cons(vec![sym("ubfm"), 0, 7, 0, 0], __th_44);
        let __th_46 = cons(vec![sym("add-r-lsl"), 6, 6, 0, 3], __th_45);
        let __th_47 = cons(vec![sym("cmp-i"), 7, 2], __th_46);
        let __th_48 = cons(vec![sym("bcond"), "lo", ".Lr5a_jeb_r16y"], __th_47);
        let __th_49 = cons(vec![sym("add-i"), 6, 6, 128], __th_48);
        let __th_50 = cons(vec![sym("lbl"), ".Lr5a_jeb_r16y"], __th_49);
        let __th_51 = cons(vec![sym("movz"), 8, 16, 0], __th_50);
        let __th_52 = cons(vec![sym("movz"), 0, 0, 0], __th_51);
        let __th_53 = cons(vec![sym("str-x"), 0, 31, 1064], __th_52);
        let __th_54 = cons(vec![sym("b"), ".Lr5a_jeb_ld"], __th_53);
        let __th_55 = cons(vec![sym("lbl"), ".Lr5a_jeb_r16c"], __th_54);
        let __th_56 = cons(vec![sym("add-i"), 6, 31, 896], __th_55);
        let __th_57 = cons(vec![sym("cmp-i"), 7, 4], __th_56);
        let __th_58 = cons(vec![sym("bcond"), "eq", ".Lr5a_jeb_r16cb"], __th_57);
        let __th_59 = cons(vec![sym("add-i"), 6, 6, 64], __th_58);
        let __th_60 = cons(vec![sym("lbl"), ".Lr5a_jeb_r16cb"], __th_59);
        let __th_61 = cons(vec![sym("movz"), 8, 8, 0], __th_60);
        let __th_62 = cons(vec![sym("sub-i"), 0, 7, 3], __th_61);
        let __th_63 = cons(vec![sym("str-x"), 0, 31, 1064], __th_62);
        let __th_64 = cons(vec![sym("lbl"), ".Lr5a_jeb_ld"], __th_63);
        let __th_65 = cons(vec![sym("movz"), 10, 0, 0], __th_64);
        let __th_66 = cons(vec![sym("lbl"), ".Lr5a_jeld_r"], __th_65);
        let __th_67 = cons(vec![sym("movz"), 11, 0, 0], __th_66);
        let __th_68 = cons(vec![sym("lbl"), ".Lr5a_jeld_c"], __th_67);
        let __th_69 = cons(vec![sym("ldr-rb"), 0, 6, 11, 0], __th_68);
        let __th_70 = cons(vec![sym("sub-i"), 0, 0, 128], __th_69);
        let __th_71 = cons(vec![sym("add-r-lsl"), 9, 10, 11, 3], __th_70);
        let __th_72 = cons(vec![sym("add-i"), 12, 31, 256], __th_71);
        let __th_73 = cons(vec![sym("add-r-lsl"), 12, 12, 9, 2], __th_72);
        let __th_74 = cons(vec![sym("str-w"), 0, 12, 0], __th_73);
        let __th_75 = cons(vec![sym("add-i"), 11, 11, 1], __th_74);
        let __th_76 = cons(vec![sym("cmp-i"), 11, 8], __th_75);
        let __th_77 = cons(vec![sym("bcond"), "lo", ".Lr5a_jeld_c"], __th_76);
        let __th_78 = cons(vec![sym("add-r"), 6, 6, 8], __th_77);
        let __th_79 = cons(vec![sym("add-i"), 10, 10, 1], __th_78);
        let __th_80 = cons(vec![sym("cmp-i"), 10, 8], __th_79);
        cons(vec![sym("bcond"), "lo", ".Lr5a_jeld_r"], __th_80)
    };
    let a2 = xa_r5a_fdct_pass_onto(a1, ".Lr5a_jfp1", 256, 0, None);
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5a_jftr"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 7, 6, 3, 5], __th_3);
        let __th_5 = cons(vec![sym("ubfm"), 8, 6, 0, 2], __th_4);
        let __th_6 = cons(vec![sym("add-i"), 10, 31, 0], __th_5);
        let __th_7 = cons(vec![sym("add-r-lsl"), 10, 10, 6, 2], __th_6);
        let __th_8 = cons(vec![sym("ldr-w"), 11, 10, 0], __th_7);
        let __th_9 = cons(vec![sym("add-r-lsl"), 12, 7, 8, 3], __th_8);
        let __th_10 = cons(vec![sym("add-i"), 10, 31, 256], __th_9);
        let __th_11 = cons(vec![sym("add-r-lsl"), 10, 10, 12, 2], __th_10);
        let __th_12 = cons(vec![sym("str-w"), 11, 10, 0], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 6, 6, 1], __th_12);
        let __th_14 = cons(vec![sym("cmp-i"), 6, 64], __th_13);
        cons(vec![sym("bcond"), "lo", ".Lr5a_jftr"], __th_14)
    };
    let a4 = xa_r5a_fdct_pass_onto(a3, ".Lr5a_jfp2", 256, 0, true);
    let a5 = {
        let __th_1 = a4;
        let __th_2 = cons(vec![sym("ldr-x"), 0, 31, 1064], __th_1);
        let __th_3 = cons(vec![sym("mov-rr"), 10, 21], __th_2);
        let __th_4 = cons(vec![sym("cbz"), 0, ".Lr5a_jeq_y"], __th_3);
        let __th_5 = cons(vec![sym("add-i"), 10, 10, 384], __th_4);
        let __th_6 = cons(vec![sym("lbl"), ".Lr5a_jeq_y"], __th_5);
        let __th_7 = cons(vec![sym("movz"), 27, 0, 0], __th_6);
        let __th_8 = cons(vec![sym("movz"), 6, 0, 0], __th_7);
        let __th_9 = cons(vec![sym("lbl"), ".Lr5a_jeq_lp"], __th_8);
        let __th_10 = cons(vec![sym("add-i"), 11, 31, 0], __th_9);
        let __th_11 = cons(vec![sym("add-r-lsl"), 11, 11, 6, 2], __th_10);
        let __th_12 = cons(vec![sym("ldr-w"), 0, 11, 0], __th_11);
        let __th_13 = cons(vec![sym("sbfm"), 0, 0, 0, 31], __th_12);
        let __th_14 = cons(vec![sym("movz"), 12, 0, 0], __th_13);
        let __th_15 = cons(vec![sym("cmp-i"), 0, 0], __th_14);
        let __th_16 = cons(vec![sym("bcond"), "ge", ".Lr5a_jeq_p"], __th_15);
        let __th_17 = cons(vec![sym("sub-r"), 0, 31, 0], __th_16);
        let __th_18 = cons(vec![sym("movz"), 12, 1, 0], __th_17);
        let __th_19 = cons(vec![sym("lbl"), ".Lr5a_jeq_p"], __th_18);
        let __th_20 = cons(vec![sym("add-r-lsl"), 11, 10, 6, 1], __th_19);
        let __th_21 = cons(vec![sym("ldr-h"), 1, 11, 0], __th_20);
        let __th_22 = cons(vec![sym("ldr-h"), 2, 11, 128], __th_21);
        let __th_23 = cons(vec![sym("ldr-h"), 13, 11, 256], __th_22);
        let __th_24 = cons(vec![sym("add-r"), 0, 0, 1], __th_23);
        let __th_25 = cons(vec![sym("ubfm"), 0, 0, 1, 63], __th_24);
        let __th_26 = cons(vec![sym("mul"), 0, 0, 2], __th_25);
        let __th_27 = cons(vec![sym("ubfm"), 0, 0, 16, 63], __th_26);
        let __th_28 = cons(vec![sym("mul"), 0, 0, 13], __th_27);
        let __th_29 = cons(vec![sym("ubfm"), 0, 0, 16, 63], __th_28);
        let __th_30 = cons(vec![sym("cbz"), 0, ".Lr5a_jeq_nx"], __th_29);
        let __th_31 = cons(vec![sym("cbz"), 12, ".Lr5a_jeq_st"], __th_30);
        let __th_32 = cons(vec![sym("sub-r"), 0, 31, 0], __th_31);
        let __th_33 = cons(vec![sym("lbl"), ".Lr5a_jeq_st"], __th_32);
        let __th_34 = cons(vec![sym("add-i"), 11, 21, 1600], __th_33);
        let __th_35 = cons(vec![sym("ldr-rb"), 14, 11, 6, 0], __th_34);
        let __th_36 = cons(vec![sym("add-i"), 11, 31, 512], __th_35);
        let __th_37 = cons(vec![sym("add-r-lsl"), 11, 11, 14, 1], __th_36);
        let __th_38 = cons(vec![sym("str-h"), 0, 11, 0], __th_37);
        let __th_39 = cons(vec![sym("movz"), 15, 1, 0], __th_38);
        let __th_40 = cons(vec![sym("lslv"), 15, 15, 14], __th_39);
        let __th_41 = cons(vec![sym("orr-r"), 27, 27, 15], __th_40);
        let __th_42 = cons(vec![sym("lbl"), ".Lr5a_jeq_nx"], __th_41);
        let __th_43 = cons(vec![sym("add-i"), 6, 6, 1], __th_42);
        let __th_44 = cons(vec![sym("cmp-i"), 6, 64], __th_43);
        cons(vec![sym("bcond"), "lo", ".Lr5a_jeq_lp"], __th_44)
    };
    let a6 = xa_r5a_jenc_huff(a5);
    let __th_1 = a6;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5a_je_bdn"], __th_1);
    let __th_3 = cons(vec![sym("ldr-x"), 5, 31, 1024], __th_2);
    let __th_4 = cons(vec![sym("cbz"), 5, ".Lr5a_jem_nx"], __th_3);
    let __th_5 = cons(vec![sym("ldr-x"), 7, 31, 1056], __th_4);
    let __th_6 = cons(vec![sym("add-i"), 7, 7, 1], __th_5);
    let __th_7 = cons(vec![sym("str-x"), 7, 31, 1056], __th_6);
    let __th_8 = cons(vec![sym("cmp-i"), 7, 6], __th_7);
    let __th_9 = cons(vec![sym("bcond"), "lo", ".Lr5a_jeb_lp"], __th_8);
    let __th_10 = cons(vec![sym("lbl"), ".Lr5a_jem_nx"], __th_9);
    let __th_11 = cons(vec![sym("add-i"), 26, 26, 1], __th_10);
    let __th_12 = cons(vec![sym("b"), ".Lr5a_jem_lp"], __th_11);
    let __th_13 = cons(vec![sym("lbl"), ".Lr5a_je_err"], __th_12);
    let __th_14 = cons(vec![sym("movz"), 0, 2, 0], __th_13);
    let __th_15 = cons(vec![sym("str-w"), 0, 19, 24], __th_14);
    let __th_16 = cons(vec![sym("lbl"), ".Lr5a_je_dn"], __th_15);
    let __th_17 = cons(vec![sym("cmp-i"), 25, 8], __th_16);
    let __th_18 = cons(vec![sym("bcond"), "lo", ".Lr5a_je_st"], __th_17);
    let __th_19 = cons(vec![sym("sub-i"), 25, 25, 8], __th_18);
    let __th_20 = cons(vec![sym("lsrv"), 0, 24, 25], __th_19);
    let __th_21 = cons(vec![sym("ubfm"), 0, 0, 0, 7], __th_20);
    let __th_22 = cons(vec![sym("str-b"), 0, 22, 0], __th_21);
    let __th_23 = cons(vec![sym("add-i"), 22, 22, 1], __th_22);
    let __th_24 = cons(vec![sym("cmp-i"), 0, 255], __th_23);
    let __th_25 = cons(vec![sym("bcond"), "ne", ".Lr5a_je_dn"], __th_24);
    let __th_26 = cons(vec![sym("str-b"), 31, 22, 0], __th_25);
    let __th_27 = cons(vec![sym("add-i"), 22, 22, 1], __th_26);
    let __th_28 = cons(vec![sym("b"), ".Lr5a_je_dn"], __th_27);
    let __th_29 = cons(vec![sym("lbl"), ".Lr5a_je_st"], __th_28);
    let __th_30 = cons(vec![sym("movz"), 0, 1, 0], __th_29);
    let __th_31 = cons(vec![sym("lslv"), 0, 0, 25], __th_30);
    let __th_32 = cons(vec![sym("sub-i"), 0, 0, 1], __th_31);
    let __th_33 = cons(vec![sym("and-r"), 24, 24, 0], __th_32);
    let __th_34 = cons(vec![sym("sub-r"), 22, 22, 19], __th_33);
    let __th_35 = cons(vec![sym("str-w"), 22, 19, 0], __th_34);
    let __th_36 = cons(vec![sym("stur-x"), 24, 19, 12], __th_35);
    let __th_37 = cons(vec![sym("str-w"), 25, 19, 20], __th_36);
    let __th_38 = cons(vec![sym("ldr-x"), 0, 31, 1072], __th_37);
    let __th_39 = cons(vec![sym("add-i"), 0, 0, 2048], __th_38);
    let __th_40 = cons(vec![sym("str-w"), 0, 19, 28], __th_39);
    let __th_41 = cons(vec![sym("ldr-x"), 0, 31, 1080], __th_40);
    let __th_42 = cons(vec![sym("add-i"), 0, 0, 2048], __th_41);
    let __th_43 = cons(vec![sym("str-w"), 0, 19, 32], __th_42);
    let __th_44 = cons(vec![sym("ldr-x"), 0, 31, 1088], __th_43);
    let __th_45 = cons(vec![sym("add-i"), 0, 0, 2048], __th_44);
    let __th_46 = cons(vec![sym("str-w"), 0, 19, 36], __th_45);
    let __th_47 = cons(vec![sym("str-w"), 26, 19, 56], __th_46);
    let __th_48 = cons(vec![sym("ldr-x"), 19, 31, 1120], __th_47);
    let __th_49 = cons(vec![sym("ldr-x"), 20, 31, 1128], __th_48);
    let __th_50 = cons(vec![sym("ldr-x"), 21, 31, 1136], __th_49);
    let __th_51 = cons(vec![sym("ldr-x"), 22, 31, 1144], __th_50);
    let __th_52 = cons(vec![sym("ldr-x"), 23, 31, 1152], __th_51);
    let __th_53 = cons(vec![sym("ldr-x"), 24, 31, 1160], __th_52);
    let __th_54 = cons(vec![sym("ldr-x"), 25, 31, 1168], __th_53);
    let __th_55 = cons(vec![sym("ldr-x"), 26, 31, 1176], __th_54);
    let __th_56 = cons(vec![sym("ldr-x"), 27, 31, 1184], __th_55);
    let __th_57 = cons(vec![sym("add-i"), 31, 31, 1216], __th_56);
    let __th_58 = cons(vec![sym("movz"), 0, 1, 0], __th_57);
    cons(vec![sym("b"), ".Lr5a_je_r"], __th_58)
}

/// NEON Up (16B/iter), bpp=1 tight loops, bpp in {2,3,4} Sub/Avg/FirstAvg/Paeth, plus flt 7/8/10/12/13/15 ARM64 kernels!
// local
fn xa_r5a_png_unfilter_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 0, 2], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr5p_up"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 5, 1], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr5p_b1"], __th_7);
            let __th_9 = cons(vec![sym("cmp-i"), 4, 4], __th_8);
            let __th_10 = cons(vec![sym("bcond"), "lo", ".Lr5p_zero"], __th_9);
            let __th_11 = cons(vec![sym("cmp-i"), 5, 2], __th_10);
            let __th_12 = cons(vec![sym("bcond"), "eq", ".Lr5p_ok"], __th_11);
            let __th_13 = cons(vec![sym("cmp-i"), 5, 3], __th_12);
            let __th_14 = cons(vec![sym("bcond"), "eq", ".Lr5p_ok"], __th_13);
            let __th_15 = cons(vec![sym("cmp-i"), 5, 4], __th_14);
            let __th_16 = cons(vec![sym("bcond"), "ne", ".Lr5p_zero"], __th_15);
            let __th_17 = cons(vec![sym("lbl"), ".Lr5p_ok"], __th_16);
            let __th_18 = cons(vec![sym("cmp-i"), 0, 4], __th_17);
            let __th_19 = cons(vec![sym("bcond"), "eq", ".Lr5p_paeth"], __th_18);
            let __th_20 = cons(vec![sym("cmp-i"), 0, 1], __th_19);
            let __th_21 = cons(vec![sym("bcond"), "eq", ".Lr5p_sub"], __th_20);
            let __th_22 = cons(vec![sym("cmp-i"), 0, 6], __th_21);
            let __th_23 = cons(vec![sym("bcond"), "eq", ".Lr5p_sub"], __th_22);
            let __th_24 = cons(vec![sym("cmp-i"), 0, 3], __th_23);
            let __th_25 = cons(vec![sym("bcond"), "eq", ".Lr5p_avg"], __th_24);
            let __th_26 = cons(vec![sym("cmp-i"), 0, 5], __th_25);
            let __th_27 = cons(vec![sym("bcond"), "eq", ".Lr5p_favg"], __th_26);
            let __th_28 = cons(vec![sym("b"), ".Lr5p_zero"], __th_27);
            let __th_29 = cons(vec![sym("lbl"), ".Lr5p_up"], __th_28);
            let __th_30 = cons(vec![sym("cmp-i"), 4, 16], __th_29);
            let __th_31 = cons(vec![sym("bcond"), "lo", ".Lr5p_zero"], __th_30);
            let __th_32 = cons(vec![sym("ubfm"), 6, 4, 4, 63], __th_31);
            let __th_33 = cons(vec![sym("ubfm"), 6, 6, 60, 59], __th_32);
            let __th_34 = cons(vec![sym("mov-rr"), 0, 6], __th_33);
            let __th_35 = cons(vec![sym("lbl"), ".Lr5p_uplp"], __th_34);
            let __th_36 = cons(xa_r5a_r2(1019282432, 0, 2), __th_35);
            let __th_37 = cons(xa_r5a_r2(1019282432, 1, 3), __th_36);
            let __th_38 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_37);
            let __th_39 = cons(xa_r5a_r2(1015088128, 0, 1), __th_38);
            let __th_40 = cons(vec![sym("sub-i"), 6, 6, 16], __th_39);
            let __th_41 = cons(vec![sym("cbnz"), 6, ".Lr5p_uplp"], __th_40);
            let __th_42 = cons(vec![sym("b"), ".Lr5p_ret"], __th_41);
            let __th_43 = cons(vec![sym("lbl"), ".Lr5p_sub"], __th_42);
            let __th_44 = cons(vec![sym("v-movi0"), 0], __th_43);
            let __th_45 = cons(vec![sym("movz"), 6, 0, 0], __th_44);
            let __th_46 = cons(vec![sym("lbl"), ".Lr5p_sublp"], __th_45);
            let __th_47 = cons(xa_r5a_r2(3175088128, 1, 2), __th_46);
            let __th_48 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_47);
            let __th_49 = cons(vec![sym("v-umov-s"), 12, 0, 0], __th_48);
            let __th_50 = xa_r5a_png_st_px(".Lr5p_sub4", ".Lr5p_subn", ".Lr5p_sublp", __th_49);
            let __th_51 = cons(vec![sym("mov-rr"), 0, 6], __th_50);
            let __th_52 = cons(vec![sym("b"), ".Lr5p_ret"], __th_51);
            let __th_53 = cons(vec![sym("lbl"), ".Lr5p_avg"], __th_52);
            let __th_54 = cons(vec![sym("v-movi0"), 0], __th_53);
            let __th_55 = cons(vec![sym("movz"), 6, 0, 0], __th_54);
            let __th_56 = cons(vec![sym("lbl"), ".Lr5p_avglp"], __th_55);
            let __th_57 = cons(xa_r5a_r2(3175088128, 1, 2), __th_56);
            let __th_58 = cons(xa_r5a_r2(3175088128, 2, 3), __th_57);
            let __th_59 = cons(xa_r5a_r3(1847591936, 0, 0, 2), __th_58);
            let __th_60 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_59);
            let __th_61 = cons(vec![sym("v-umov-s"), 12, 0, 0], __th_60);
            let __th_62 = xa_r5a_png_st_px(".Lr5p_avg4", ".Lr5p_avgn", ".Lr5p_avglp", __th_61);
            let __th_63 = cons(vec![sym("mov-rr"), 0, 6], __th_62);
            let __th_64 = cons(vec![sym("b"), ".Lr5p_ret"], __th_63);
            let __th_65 = cons(vec![sym("lbl"), ".Lr5p_favg"], __th_64);
            let __th_66 = cons(vec![sym("v-movi0"), 0], __th_65);
            let __th_67 = cons(vec![sym("v-movi0"), 2], __th_66);
            let __th_68 = cons(vec![sym("movz"), 6, 0, 0], __th_67);
            let __th_69 = cons(vec![sym("lbl"), ".Lr5p_favglp"], __th_68);
            let __th_70 = cons(xa_r5a_r2(3175088128, 1, 2), __th_69);
            let __th_71 = cons(xa_r5a_r3(1847591936, 0, 0, 2), __th_70);
            let __th_72 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_71);
            let __th_73 = cons(vec![sym("v-umov-s"), 12, 0, 0], __th_72);
            let __th_74 = xa_r5a_png_st_px(".Lr5p_favg4", ".Lr5p_favgn", ".Lr5p_favglp", __th_73);
            let __th_75 = cons(vec![sym("mov-rr"), 0, 6], __th_74);
            let __th_76 = cons(vec![sym("b"), ".Lr5p_ret"], __th_75);
            let __th_77 = cons(vec![sym("lbl"), ".Lr5p_paeth"], __th_76);
            let __th_78 = cons(vec![sym("v-movi0"), 0], __th_77);
            let __th_79 = cons(vec![sym("v-movi0"), 1], __th_78);
            let __th_80 = cons(vec![sym("movz"), 6, 0, 0], __th_79);
            let __th_81 = cons(vec![sym("lbl"), ".Lr5p_plp"], __th_80);
            let __th_82 = cons(xa_r5a_r2(3175088128, 2, 2), __th_81);
            let __th_83 = cons(xa_r5a_r2(3175088128, 3, 3), __th_82);
            let __th_84 = cons(xa_r5a_r2(789095424, 16, 2), __th_83);
            let __th_85 = cons(xa_r5a_r2(789095424, 17, 3), __th_84);
            let __th_86 = cons(vec![sym("v-sub"), sym("h8"), 4, 17, 1], __th_85);
            let __th_87 = cons(vec![sym("v-sub"), sym("h8"), 5, 0, 1], __th_86);
            let __th_88 = cons(vec![sym("v-add"), sym("h8"), 6, 4, 5], __th_87);
            let __th_89 = cons(xa_r5a_r2(1314961408, 4, 4), __th_88);
            let __th_90 = cons(xa_r5a_r2(1314961408, 5, 5), __th_89);
            let __th_91 = cons(xa_r5a_r2(1314961408, 6, 6), __th_90);
            let __th_92 = cons(vec![sym("v-smin"), sym("h8"), 7, 4, 5], __th_91);
            let __th_93 = cons(vec![sym("v-smin"), sym("h8"), 7, 7, 6], __th_92);
            let __th_94 = cons(vec![sym("v-cmeq"), sym("h8"), 18, 4, 7], __th_93);
            let __th_95 = cons(vec![sym("v-cmeq"), sym("h8"), 19, 5, 7], __th_94);
            let __th_96 = cons(vec![sym("v-bsl"), sym("b16"), 19, 17, 1], __th_95);
            let __th_97 = cons(vec![sym("v-bsl"), sym("b16"), 18, 0, 19], __th_96);
            let __th_98 = cons(vec![sym("v-add"), sym("h8"), 18, 16, 18], __th_97);
            let __th_99 = cons(xa_r5a_r2(237053952, 20, 18), __th_98);
            let __th_100 = cons(xa_r5a_r2(789095424, 0, 20), __th_99);
            let __th_101 = cons(vec![sym("v-mov"), 1, 17], __th_100);
            let __th_102 = cons(vec![sym("v-umov-s"), 12, 20, 0], __th_101);
            let __th_103 = xa_r5a_png_st_px(".Lr5p_p4", ".Lr5p_pn", ".Lr5p_plp", __th_102);
            let __th_104 = cons(vec![sym("mov-rr"), 0, 6], __th_103);
            let __th_105 = cons(vec![sym("b"), ".Lr5p_ret"], __th_104);
            let __th_106 = xa_r5a_png_bpp1_onto(__th_105);
            let __th_107 = cons(vec![sym("lbl"), ".Lr5p_zero"], __th_106);
            let __th_108 = cons(vec![sym("movz"), 0, 0, 0], __th_107);
            let __th_109 = cons(vec![sym("lbl"), ".Lr5p_ret"], __th_108);
            let __th_110 = cons(vec![sym("str-x"), 31, 28, 224], __th_109);
            cons(vec![sym("ret")], __th_110)
        }
    )
}

/// Split per-codec AArch64 NEON R5 leaves so single-codec mobile `.so`/`.dylib` builds only link their own NEON kernels.
// local
fn xa_r5a_media_ext_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 0, 12], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr5a_i32u8"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 0, 7], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr5a_pal8_rgb"], __th_7);
            let __th_9 = cons(vec![sym("cmp-i"), 0, 8], __th_8);
            let __th_10 = cons(vec![sym("bcond"), "eq", ".Lr5a_pal8_rgba"], __th_9);
            let __th_11 = cons(vec![sym("b"), ".Lr5a_ext_z"], __th_10);
            let __th_12 = xa_r5a_png_ext_onto(__th_11);
            let __th_13 = cons(vec![sym("lbl"), ".Lr5a_ext_z"], __th_12);
            let __th_14 = cons(vec![sym("movz"), 0, 0, 0], __th_13);
            let __th_15 = cons(vec![sym("lbl"), ".Lr5a_ext_r"], __th_14);
            let __th_16 = cons(vec![sym("str-x"), 31, 28, 224], __th_15);
            cons(vec![sym("ret")], __th_16)
        }
    )
}

// local
fn xa_r5a_inflate_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = xa_r5a_inflate_onto(__th_4);
            let __th_6 = cons(vec![sym("lbl"), ".Lr5a_inf_r"], __th_5);
            let __th_7 = cons(vec![sym("str-x"), 31, 28, 224], __th_6);
            cons(vec![sym("ret")], __th_7)
        }
    )
}

// local
fn xa_r5a_color_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = xa_r5a_color_onto(__th_4);
            let __th_6 = cons(vec![sym("lbl"), ".Lr5a_col_z"], __th_5);
            let __th_7 = cons(vec![sym("movz"), 0, 0, 0], __th_6);
            let __th_8 = cons(vec![sym("lbl"), ".Lr5a_col_r"], __th_7);
            let __th_9 = cons(vec![sym("str-x"), 31, 28, 224], __th_8);
            cons(vec![sym("ret")], __th_9)
        }
    )
}

// local
fn xa_r5a_jdec_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 5, 2], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "ne", ".Lr5a_jd_z"], __th_5);
            let __th_7 = xa_r5a_jdec_row_onto(__th_6);
            let __th_8 = cons(vec![sym("lbl"), ".Lr5a_jd_z"], __th_7);
            let __th_9 = cons(vec![sym("movz"), 0, 0, 0], __th_8);
            let __th_10 = cons(vec![sym("lbl"), ".Lr5a_jd_r"], __th_9);
            let __th_11 = cons(vec![sym("str-x"), 31, 28, 224], __th_10);
            cons(vec![sym("ret")], __th_11)
        }
    )
}

// local
fn xa_r5a_jenc_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 12, 63], __th_1);
            let __th_3 = cons(vec![sym("ubfm"), 5, 0, 4, 7], __th_2);
            let __th_4 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 5, 0], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 5, 1], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr5a_jenc_row"], __th_7);
            let __th_9 = cons(vec![sym("cmp-i"), 5, 11], __th_8);
            let __th_10 = cons(vec![sym("bcond"), "ne", ".Lr5a_je_z"], __th_9);
            let __th_11 = xa_r5a_jenc_row_onto(__th_10);
            let __th_12 = cons(vec![sym("lbl"), ".Lr5a_je_z"], __th_11);
            let __th_13 = cons(vec![sym("movz"), 0, 0, 0], __th_12);
            let __th_14 = cons(vec![sym("lbl"), ".Lr5a_je_r"], __th_13);
            let __th_15 = cons(vec![sym("str-x"), 31, 28, 224], __th_14);
            cons(vec![sym("ret")], __th_15)
        }
    )
}

/// Emit NEON VP8L remaining serial modes 5, 6, 10 (uhadd) and 12, 13 (uxtl + sqxtun exact clamp).
// local
fn xa_r5a_vp8l_ext_onto(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("lbl"), ".Lr5v_m5"], __th_1);
    let __th_3 = cons(vec![sym("mov-rr"), 0, 3], __th_2);
    let __th_4 = cons(vec![sym("sub-i"), 8, 1, 4], __th_3);
    let __th_5 = cons(xa_r5a_r2(3175088128, 0, 8), __th_4);
    let __th_6 = cons(vec![sym("lbl"), ".Lr5v_m5lp"], __th_5);
    let __th_7 = cons(vec![sym("add-i"), 8, 2, 8], __th_6);
    let __th_8 = cons(xa_r5a_r2(3175088128, 1, 8), __th_7);
    let __th_9 = cons(vec![sym("add-i"), 8, 2, 4], __th_8);
    let __th_10 = cons(xa_r5a_r2(3175088128, 2, 8), __th_9);
    let __th_11 = cons(xa_r5a_r2(3175088128, 3, 1), __th_10);
    let __th_12 = cons(xa_r5a_r3(1847591936, 0, 0, 1), __th_11);
    let __th_13 = cons(xa_r5a_r3(1847591936, 0, 0, 2), __th_12);
    let __th_14 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_13);
    let __th_15 = cons(xa_r5a_r2(3170893824, 0, 1), __th_14);
    let __th_16 = cons(vec![sym("add-i"), 1, 1, 4], __th_15);
    let __th_17 = cons(vec![sym("add-i"), 2, 2, 4], __th_16);
    let __th_18 = cons(vec![sym("sub-i"), 3, 3, 1], __th_17);
    let __th_19 = cons(vec![sym("cbnz"), 3, ".Lr5v_m5lp"], __th_18);
    let __th_20 = cons(vec![sym("b"), ".Lr5v_ret"], __th_19);
    let __th_21 = cons(vec![sym("lbl"), ".Lr5v_m6"], __th_20);
    let __th_22 = cons(vec![sym("mov-rr"), 0, 3], __th_21);
    let __th_23 = cons(vec![sym("sub-i"), 8, 1, 4], __th_22);
    let __th_24 = cons(xa_r5a_r2(3175088128, 0, 8), __th_23);
    let __th_25 = cons(vec![sym("lbl"), ".Lr5v_m6lp"], __th_24);
    let __th_26 = cons(xa_r5a_r2(3175088128, 1, 2), __th_25);
    let __th_27 = cons(xa_r5a_r2(3175088128, 3, 1), __th_26);
    let __th_28 = cons(xa_r5a_r3(1847591936, 0, 0, 1), __th_27);
    let __th_29 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_28);
    let __th_30 = cons(xa_r5a_r2(3170893824, 0, 1), __th_29);
    let __th_31 = cons(vec![sym("add-i"), 1, 1, 4], __th_30);
    let __th_32 = cons(vec![sym("add-i"), 2, 2, 4], __th_31);
    let __th_33 = cons(vec![sym("sub-i"), 3, 3, 1], __th_32);
    let __th_34 = cons(vec![sym("cbnz"), 3, ".Lr5v_m6lp"], __th_33);
    let __th_35 = cons(vec![sym("b"), ".Lr5v_ret"], __th_34);
    let __th_36 = cons(vec![sym("lbl"), ".Lr5v_m10"], __th_35);
    let __th_37 = cons(vec![sym("mov-rr"), 0, 3], __th_36);
    let __th_38 = cons(vec![sym("sub-i"), 8, 1, 4], __th_37);
    let __th_39 = cons(xa_r5a_r2(3175088128, 0, 8), __th_38);
    let __th_40 = cons(vec![sym("lbl"), ".Lr5v_m10lp"], __th_39);
    let __th_41 = cons(xa_r5a_r2(3175088128, 1, 2), __th_40);
    let __th_42 = cons(vec![sym("add-i"), 8, 2, 4], __th_41);
    let __th_43 = cons(xa_r5a_r2(3175088128, 2, 8), __th_42);
    let __th_44 = cons(vec![sym("add-i"), 8, 2, 8], __th_43);
    let __th_45 = cons(xa_r5a_r2(3175088128, 4, 8), __th_44);
    let __th_46 = cons(xa_r5a_r2(3175088128, 3, 1), __th_45);
    let __th_47 = cons(xa_r5a_r3(1847591936, 0, 0, 1), __th_46);
    let __th_48 = cons(xa_r5a_r3(1847591936, 2, 2, 4), __th_47);
    let __th_49 = cons(xa_r5a_r3(1847591936, 0, 0, 2), __th_48);
    let __th_50 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_49);
    let __th_51 = cons(xa_r5a_r2(3170893824, 0, 1), __th_50);
    let __th_52 = cons(vec![sym("add-i"), 1, 1, 4], __th_51);
    let __th_53 = cons(vec![sym("add-i"), 2, 2, 4], __th_52);
    let __th_54 = cons(vec![sym("sub-i"), 3, 3, 1], __th_53);
    let __th_55 = cons(vec![sym("cbnz"), 3, ".Lr5v_m10lp"], __th_54);
    let __th_56 = cons(vec![sym("b"), ".Lr5v_ret"], __th_55);
    let __th_57 = cons(vec![sym("lbl"), ".Lr5v_m12"], __th_56);
    let __th_58 = cons(vec![sym("mov-rr"), 0, 3], __th_57);
    let __th_59 = cons(vec![sym("sub-i"), 8, 1, 4], __th_58);
    let __th_60 = cons(xa_r5a_r2(3175088128, 0, 8), __th_59);
    let __th_61 = cons(vec![sym("lbl"), ".Lr5v_m12lp"], __th_60);
    let __th_62 = cons(xa_r5a_r2(3175088128, 1, 2), __th_61);
    let __th_63 = cons(vec![sym("add-i"), 8, 2, 4], __th_62);
    let __th_64 = cons(xa_r5a_r2(3175088128, 2, 8), __th_63);
    let __th_65 = cons(xa_r5a_r2(3175088128, 3, 1), __th_64);
    let __th_66 = cons(xa_r5a_r2(789095424, 0, 0), __th_65);
    let __th_67 = cons(xa_r5a_r2(789095424, 1, 1), __th_66);
    let __th_68 = cons(xa_r5a_r2(789095424, 2, 2), __th_67);
    let __th_69 = cons(vec![sym("v-add"), sym("h8"), 0, 0, 2], __th_68);
    let __th_70 = cons(vec![sym("v-sub"), sym("h8"), 0, 0, 1], __th_69);
    let __th_71 = cons(xa_r5a_r2(773924864, 0, 0), __th_70);
    let __th_72 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_71);
    let __th_73 = cons(xa_r5a_r2(3170893824, 0, 1), __th_72);
    let __th_74 = cons(vec![sym("add-i"), 1, 1, 4], __th_73);
    let __th_75 = cons(vec![sym("add-i"), 2, 2, 4], __th_74);
    let __th_76 = cons(vec![sym("sub-i"), 3, 3, 1], __th_75);
    let __th_77 = cons(vec![sym("cbnz"), 3, ".Lr5v_m12lp"], __th_76);
    let __th_78 = cons(vec![sym("b"), ".Lr5v_ret"], __th_77);
    let __th_79 = cons(vec![sym("lbl"), ".Lr5v_m13"], __th_78);
    let __th_80 = cons(vec![sym("mov-rr"), 0, 3], __th_79);
    let __th_81 = cons(vec![sym("sub-i"), 8, 1, 4], __th_80);
    let __th_82 = cons(xa_r5a_r2(3175088128, 0, 8), __th_81);
    let __th_83 = cons(vec![sym("lbl"), ".Lr5v_m13lp"], __th_82);
    let __th_84 = cons(xa_r5a_r2(3175088128, 1, 2), __th_83);
    let __th_85 = cons(vec![sym("add-i"), 8, 2, 4], __th_84);
    let __th_86 = cons(xa_r5a_r2(3175088128, 2, 8), __th_85);
    let __th_87 = cons(xa_r5a_r2(3175088128, 3, 1), __th_86);
    let __th_88 = cons(xa_r5a_r3(1847591936, 0, 0, 2), __th_87);
    let __th_89 = cons(xa_r5a_r2(789095424, 0, 0), __th_88);
    let __th_90 = cons(xa_r5a_r2(789095424, 1, 1), __th_89);
    let __th_91 = cons(vec![sym("v-sub"), sym("h8"), 4, 0, 1], __th_90);
    let __th_92 = cons(vec![sym("v-ushr"), sym("h8"), 5, 4, 15], __th_91);
    let __th_93 = cons(vec![sym("v-add"), sym("h8"), 4, 4, 5], __th_92);
    let __th_94 = cons(vec![sym("v-sshr"), sym("h8"), 4, 4, 1], __th_93);
    let __th_95 = cons(vec![sym("v-add"), sym("h8"), 0, 0, 4], __th_94);
    let __th_96 = cons(xa_r5a_r2(773924864, 0, 0), __th_95);
    let __th_97 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_96);
    let __th_98 = cons(xa_r5a_r2(3170893824, 0, 1), __th_97);
    let __th_99 = cons(vec![sym("add-i"), 1, 1, 4], __th_98);
    let __th_100 = cons(vec![sym("add-i"), 2, 2, 4], __th_99);
    let __th_101 = cons(vec![sym("sub-i"), 3, 3, 1], __th_100);
    let __th_102 = cons(vec![sym("cbnz"), 3, ".Lr5v_m13lp"], __th_101);
    cons(vec![sym("b"), ".Lr5v_ret"], __th_102)
}

/// Emit `rt_r5_vp8l_xform_hw(x0=opm, x1=dp, x2=pp, x3=px) -> x0=done`.
/// NEON op 0 (SubtractGreen), parallel ops 2/3/4/8/9 (4px/iter), and ALL serial ops 1,5,6,7,10,11,12,13.
// local
fn xa_r5a_vp8l_xform_ir(lbl: Val) -> Val {
    let a0 = {
        let __th_1 = vec![vec![sym("lbl"), lbl]];
        cons(vec![sym("sub-i"), 31, 31, 16], __th_1)
    };
    reverse(
        {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("ubfm"), 0, 0, 0, 7], __th_1);
            let __th_3 = cons(vec![sym("cmp-i"), 0, 0], __th_2);
            let __th_4 = cons(vec![sym("bcond"), "eq", ".Lr5v_g"], __th_3);
            let __th_5 = cons(vec![sym("cmp-i"), 0, 14], __th_4);
            let __th_6 = cons(vec![sym("bcond"), "eq", ".Lr5v_cc"], __th_5);
            let __th_7 = cons(vec![sym("cmp-i"), 0, 11], __th_6);
            let __th_8 = cons(vec![sym("bcond"), "eq", ".Lr5v_m11"], __th_7);
            let __th_9 = cons(vec![sym("cmp-i"), 0, 1], __th_8);
            let __th_10 = cons(vec![sym("bcond"), "eq", ".Lr5v_m1"], __th_9);
            let __th_11 = cons(vec![sym("cmp-i"), 0, 7], __th_10);
            let __th_12 = cons(vec![sym("bcond"), "eq", ".Lr5v_m7"], __th_11);
            let __th_13 = cons(vec![sym("cmp-i"), 0, 5], __th_12);
            let __th_14 = cons(vec![sym("bcond"), "eq", ".Lr5v_m5"], __th_13);
            let __th_15 = cons(vec![sym("cmp-i"), 0, 6], __th_14);
            let __th_16 = cons(vec![sym("bcond"), "eq", ".Lr5v_m6"], __th_15);
            let __th_17 = cons(vec![sym("cmp-i"), 0, 10], __th_16);
            let __th_18 = cons(vec![sym("bcond"), "eq", ".Lr5v_m10"], __th_17);
            let __th_19 = cons(vec![sym("cmp-i"), 0, 12], __th_18);
            let __th_20 = cons(vec![sym("bcond"), "eq", ".Lr5v_m12"], __th_19);
            let __th_21 = cons(vec![sym("cmp-i"), 0, 13], __th_20);
            let __th_22 = cons(vec![sym("bcond"), "eq", ".Lr5v_m13"], __th_21);
            let __th_23 = cons(vec![sym("cmp-i"), 0, 2], __th_22);
            let __th_24 = cons(vec![sym("bcond"), "eq", ".Lr5v_m2"], __th_23);
            let __th_25 = cons(vec![sym("cmp-i"), 0, 3], __th_24);
            let __th_26 = cons(vec![sym("bcond"), "eq", ".Lr5v_m3"], __th_25);
            let __th_27 = cons(vec![sym("cmp-i"), 0, 4], __th_26);
            let __th_28 = cons(vec![sym("bcond"), "eq", ".Lr5v_vec"], __th_27);
            let __th_29 = cons(vec![sym("cmp-i"), 0, 8], __th_28);
            let __th_30 = cons(vec![sym("bcond"), "eq", ".Lr5v_avg"], __th_29);
            let __th_31 = cons(vec![sym("cmp-i"), 0, 9], __th_30);
            let __th_32 = cons(vec![sym("bcond"), "eq", ".Lr5v_m9"], __th_31);
            let __th_33 = cons(vec![sym("b"), ".Lr5v_zero"], __th_32);
            let __th_34 = cons(vec![sym("lbl"), ".Lr5v_m2"], __th_33);
            let __th_35 = cons(vec![sym("add-i"), 2, 2, 4], __th_34);
            let __th_36 = cons(vec![sym("b"), ".Lr5v_vec"], __th_35);
            let __th_37 = cons(vec![sym("lbl"), ".Lr5v_m3"], __th_36);
            let __th_38 = cons(vec![sym("add-i"), 2, 2, 8], __th_37);
            let __th_39 = cons(vec![sym("b"), ".Lr5v_vec"], __th_38);
            let __th_40 = cons(vec![sym("lbl"), ".Lr5v_m9"], __th_39);
            let __th_41 = cons(vec![sym("add-i"), 2, 2, 4], __th_40);
            let __th_42 = cons(vec![sym("b"), ".Lr5v_avg"], __th_41);
            let __th_43 = cons(vec![sym("lbl"), ".Lr5v_g"], __th_42);
            let __th_44 = cons(vec![sym("cmp-i"), 3, 4], __th_43);
            let __th_45 = cons(vec![sym("bcond"), "lo", ".Lr5v_zero"], __th_44);
            let __th_46 = cons(vec![sym("movz"), 5, 65281, 0], __th_45);
            let __th_47 = cons(vec![sym("movk"), 5, 65281, 1], __th_46);
            let __th_48 = cons(vec![sym("movk"), 5, 65285, 2], __th_47);
            let __th_49 = cons(vec![sym("movk"), 5, 65285, 3], __th_48);
            let __th_50 = cons(vec![sym("movz"), 6, 65289, 0], __th_49);
            let __th_51 = cons(vec![sym("movk"), 6, 65289, 1], __th_50);
            let __th_52 = cons(vec![sym("movk"), 6, 65293, 2], __th_51);
            let __th_53 = cons(vec![sym("movk"), 6, 65293, 3], __th_52);
            let __th_54 = cons(vec![sym("str-x"), 5, 31, 0], __th_53);
            let __th_55 = cons(vec![sym("str-x"), 6, 31, 8], __th_54);
            let __th_56 = cons(vec![sym("ldr-q"), 2, 31, 0], __th_55);
            let __th_57 = cons(vec![sym("ubfm"), 7, 3, 2, 63], __th_56);
            let __th_58 = cons(vec![sym("ubfm"), 7, 7, 62, 61], __th_57);
            let __th_59 = cons(vec![sym("mov-rr"), 0, 7], __th_58);
            let __th_60 = cons(vec![sym("lbl"), ".Lr5v_glp"], __th_59);
            let __th_61 = cons(vec![sym("ldr-q"), 0, 1, 0], __th_60);
            let __th_62 = cons(xa_r5a_r3(1308622848, 1, 0, 2), __th_61);
            let __th_63 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_62);
            let __th_64 = cons(xa_r5a_r2(1015088128, 0, 1), __th_63);
            let __th_65 = cons(vec![sym("sub-i"), 7, 7, 4], __th_64);
            let __th_66 = cons(vec![sym("cbnz"), 7, ".Lr5v_glp"], __th_65);
            let __th_67 = cons(vec![sym("b"), ".Lr5v_ret"], __th_66);
            let __th_68 = cons(vec![sym("lbl"), ".Lr5v_cc"], __th_67);
            let __th_69 = cons(vec![sym("cmp-i"), 3, 4], __th_68);
            let __th_70 = cons(vec![sym("bcond"), "lo", ".Lr5v_zero"], __th_69);
            let __th_71 = cons(vec![sym("ldr-b"), 5, 2, 0], __th_70);
            let __th_72 = cons(vec![sym("sbfm"), 5, 5, 0, 7], __th_71);
            let __th_73 = cons(vec![sym("ubfm"), 5, 5, 0, 15], __th_72);
            let __th_74 = cons(xa_r5a_r2(1308888064, 3, 5), __th_73);
            let __th_75 = cons(vec![sym("ldr-b"), 5, 2, 1], __th_74);
            let __th_76 = cons(vec![sym("sbfm"), 5, 5, 0, 7], __th_75);
            let __th_77 = cons(vec![sym("ubfm"), 5, 5, 0, 15], __th_76);
            let __th_78 = cons(xa_r5a_r2(1308888064, 4, 5), __th_77);
            let __th_79 = cons(vec![sym("ldr-b"), 5, 2, 2], __th_78);
            let __th_80 = cons(vec![sym("sbfm"), 5, 5, 0, 7], __th_79);
            let __th_81 = cons(vec![sym("ubfm"), 5, 5, 0, 15], __th_80);
            let __th_82 = cons(xa_r5a_r2(1308888064, 5, 5), __th_81);
            let __th_83 = cons(vec![sym("movz"), 5, 255, 1], __th_82);
            let __th_84 = cons(xa_r5a_r2(1308888064, 6, 5), __th_83);
            let __th_85 = cons(vec![sym("movz"), 5, 255, 0], __th_84);
            let __th_86 = cons(xa_r5a_r2(1308888064, 7, 5), __th_85);
            let __th_87 = cons(vec![sym("ubfm"), 7, 3, 2, 63], __th_86);
            let __th_88 = cons(vec![sym("ubfm"), 7, 7, 62, 61], __th_87);
            let __th_89 = cons(vec![sym("mov-rr"), 0, 7], __th_88);
            let __th_90 = cons(vec![sym("lbl"), ".Lr5v_cclp"], __th_89);
            let __th_91 = cons(vec![sym("ldr-q"), 0, 1, 0], __th_90);
            let __th_92 = cons(xa_r5a_r2(1326973952, 1, 0), __th_91);
            let __th_93 = cons(xa_r5a_r3(1314954240, 2, 1, 3), __th_92);
            let __th_94 = cons(xa_r5a_r2(1327170560, 2, 2), __th_93);
            let __th_95 = cons(xa_r5a_r2(1328567296, 2, 2), __th_94);
            let __th_96 = cons(xa_r5a_r3(1310727168, 2, 2, 6), __th_95);
            let __th_97 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 2], __th_96);
            let __th_98 = cons(xa_r5a_r3(1314954240, 1, 1, 4), __th_97);
            let __th_99 = cons(xa_r5a_r2(1327170560, 1, 1), __th_98);
            let __th_100 = cons(xa_r5a_r2(1326994432, 2, 0), __th_99);
            let __th_101 = cons(xa_r5a_r2(1326973952, 2, 2), __th_100);
            let __th_102 = cons(xa_r5a_r2(1865417728, 2, 2), __th_101);
            let __th_103 = cons(xa_r5a_r3(1314954240, 2, 2, 5), __th_102);
            let __th_104 = cons(xa_r5a_r2(1327170560, 2, 2), __th_103);
            let __th_105 = cons(xa_r5a_r3(1314948096, 1, 1, 2), __th_104);
            let __th_106 = cons(xa_r5a_r3(1310727168, 1, 1, 7), __th_105);
            let __th_107 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_106);
            let __th_108 = cons(xa_r5a_r2(1015088128, 0, 1), __th_107);
            let __th_109 = cons(vec![sym("sub-i"), 7, 7, 4], __th_108);
            let __th_110 = cons(vec![sym("cbnz"), 7, ".Lr5v_cclp"], __th_109);
            let __th_111 = cons(vec![sym("b"), ".Lr5v_ret"], __th_110);
            let __th_112 = cons(vec![sym("lbl"), ".Lr5v_vec"], __th_111);
            let __th_113 = cons(vec![sym("cmp-i"), 3, 4], __th_112);
            let __th_114 = cons(vec![sym("bcond"), "lo", ".Lr5v_zero"], __th_113);
            let __th_115 = cons(vec![sym("ubfm"), 7, 3, 2, 63], __th_114);
            let __th_116 = cons(vec![sym("ubfm"), 7, 7, 62, 61], __th_115);
            let __th_117 = cons(vec![sym("mov-rr"), 0, 7], __th_116);
            let __th_118 = cons(vec![sym("lbl"), ".Lr5v_veclp"], __th_117);
            let __th_119 = cons(vec![sym("ldr-q"), 0, 1, 0], __th_118);
            let __th_120 = cons(xa_r5a_r2(1019282432, 1, 2), __th_119);
            let __th_121 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_120);
            let __th_122 = cons(xa_r5a_r2(1015088128, 0, 1), __th_121);
            let __th_123 = cons(vec![sym("sub-i"), 7, 7, 4], __th_122);
            let __th_124 = cons(vec![sym("cbnz"), 7, ".Lr5v_veclp"], __th_123);
            let __th_125 = cons(vec![sym("b"), ".Lr5v_ret"], __th_124);
            let __th_126 = cons(vec![sym("lbl"), ".Lr5v_avg"], __th_125);
            let __th_127 = cons(vec![sym("cmp-i"), 3, 4], __th_126);
            let __th_128 = cons(vec![sym("bcond"), "lo", ".Lr5v_zero"], __th_127);
            let __th_129 = cons(vec![sym("ubfm"), 7, 3, 2, 63], __th_128);
            let __th_130 = cons(vec![sym("ubfm"), 7, 7, 62, 61], __th_129);
            let __th_131 = cons(vec![sym("mov-rr"), 0, 7], __th_130);
            let __th_132 = cons(vec![sym("lbl"), ".Lr5v_avglp"], __th_131);
            let __th_133 = cons(vec![sym("ldr-q"), 0, 1, 0], __th_132);
            let __th_134 = cons(vec![sym("ldr-q"), 1, 2, 0], __th_133);
            let __th_135 = cons(vec![sym("ldur-q"), 2, 2, 4], __th_134);
            let __th_136 = cons(xa_r5a_r3(1847591936, 1, 1, 2), __th_135);
            let __th_137 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_136);
            let __th_138 = cons(xa_r5a_r2(1015088128, 0, 1), __th_137);
            let __th_139 = cons(vec![sym("add-i"), 2, 2, 16], __th_138);
            let __th_140 = cons(vec![sym("sub-i"), 7, 7, 4], __th_139);
            let __th_141 = cons(vec![sym("cbnz"), 7, ".Lr5v_avglp"], __th_140);
            let __th_142 = cons(vec![sym("b"), ".Lr5v_ret"], __th_141);
            let __th_143 = cons(vec![sym("lbl"), ".Lr5v_m11"], __th_142);
            let __th_144 = cons(vec![sym("mov-rr"), 0, 3], __th_143);
            let __th_145 = cons(vec![sym("sub-i"), 8, 1, 4], __th_144);
            let __th_146 = cons(xa_r5a_r2(3175088128, 0, 8), __th_145);
            let __th_147 = cons(vec![sym("lbl"), ".Lr5v_m11lp"], __th_146);
            let __th_148 = cons(xa_r5a_r2(3175088128, 1, 2), __th_147);
            let __th_149 = cons(vec![sym("add-i"), 8, 2, 4], __th_148);
            let __th_150 = cons(xa_r5a_r2(3175088128, 2, 8), __th_149);
            let __th_151 = cons(xa_r5a_r2(3175088128, 3, 1), __th_150);
            let __th_152 = cons(xa_r5a_r3(1847620608, 4, 2, 1), __th_151);
            let __th_153 = cons(xa_r5a_r2(774912000, 4, 4), __th_152);
            let __th_154 = cons(vec![sym("v-umov-s"), 9, 4, 0], __th_153);
            let __th_155 = cons(xa_r5a_r3(1847620608, 5, 0, 1), __th_154);
            let __th_156 = cons(xa_r5a_r2(774912000, 5, 5), __th_155);
            let __th_157 = cons(vec![sym("v-umov-s"), 10, 5, 0], __th_156);
            let __th_158 = cons(vec![sym("cmp-r"), 9, 10], __th_157);
            let __th_159 = cons(vec![sym("bcond"), "lo", ".Lr5v_m11l"], __th_158);
            let __th_160 = cons(vec![sym("v-mov"), 0, 2], __th_159);
            let __th_161 = cons(vec![sym("lbl"), ".Lr5v_m11l"], __th_160);
            let __th_162 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 3], __th_161);
            let __th_163 = cons(xa_r5a_r2(3170893824, 0, 1), __th_162);
            let __th_164 = cons(vec![sym("add-i"), 1, 1, 4], __th_163);
            let __th_165 = cons(vec![sym("add-i"), 2, 2, 4], __th_164);
            let __th_166 = cons(vec![sym("sub-i"), 3, 3, 1], __th_165);
            let __th_167 = cons(vec![sym("cbnz"), 3, ".Lr5v_m11lp"], __th_166);
            let __th_168 = cons(vec![sym("b"), ".Lr5v_ret"], __th_167);
            let __th_169 = cons(vec![sym("lbl"), ".Lr5v_m1"], __th_168);
            let __th_170 = cons(vec![sym("mov-rr"), 0, 3], __th_169);
            let __th_171 = cons(vec![sym("sub-i"), 8, 1, 4], __th_170);
            let __th_172 = cons(xa_r5a_r2(3175088128, 0, 8), __th_171);
            let __th_173 = cons(vec![sym("lbl"), ".Lr5v_m1lp"], __th_172);
            let __th_174 = cons(xa_r5a_r2(3175088128, 1, 1), __th_173);
            let __th_175 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 1], __th_174);
            let __th_176 = cons(xa_r5a_r2(3170893824, 0, 1), __th_175);
            let __th_177 = cons(vec![sym("add-i"), 1, 1, 4], __th_176);
            let __th_178 = cons(vec![sym("sub-i"), 3, 3, 1], __th_177);
            let __th_179 = cons(vec![sym("cbnz"), 3, ".Lr5v_m1lp"], __th_178);
            let __th_180 = cons(vec![sym("b"), ".Lr5v_ret"], __th_179);
            let __th_181 = cons(vec![sym("lbl"), ".Lr5v_m7"], __th_180);
            let __th_182 = cons(vec![sym("mov-rr"), 0, 3], __th_181);
            let __th_183 = cons(vec![sym("sub-i"), 8, 1, 4], __th_182);
            let __th_184 = cons(xa_r5a_r2(3175088128, 0, 8), __th_183);
            let __th_185 = cons(vec![sym("lbl"), ".Lr5v_m7lp"], __th_184);
            let __th_186 = cons(vec![sym("add-i"), 8, 2, 4], __th_185);
            let __th_187 = cons(xa_r5a_r2(3175088128, 1, 8), __th_186);
            let __th_188 = cons(xa_r5a_r2(3175088128, 2, 1), __th_187);
            let __th_189 = cons(xa_r5a_r3(1847591936, 0, 0, 1), __th_188);
            let __th_190 = cons(vec![sym("v-add"), sym("b16"), 0, 0, 2], __th_189);
            let __th_191 = cons(xa_r5a_r2(3170893824, 0, 1), __th_190);
            let __th_192 = cons(vec![sym("add-i"), 1, 1, 4], __th_191);
            let __th_193 = cons(vec![sym("add-i"), 2, 2, 4], __th_192);
            let __th_194 = cons(vec![sym("sub-i"), 3, 3, 1], __th_193);
            let __th_195 = cons(vec![sym("cbnz"), 3, ".Lr5v_m7lp"], __th_194);
            let __th_196 = cons(vec![sym("b"), ".Lr5v_ret"], __th_195);
            let __th_197 = xa_r5a_vp8l_ext_onto(__th_196);
            let __th_198 = cons(vec![sym("lbl"), ".Lr5v_zero"], __th_197);
            let __th_199 = cons(vec![sym("movz"), 0, 0, 0], __th_198);
            let __th_200 = cons(vec![sym("lbl"), ".Lr5v_ret"], __th_199);
            let __th_201 = cons(vec![sym("add-i"), 31, 31, 16], __th_200);
            let __th_202 = cons(vec![sym("str-x"), 31, 28, 224], __th_201);
            cons(vec![sym("ret")], __th_202)
        }
    )
}

/// Emit `rt_r5_idct8x8_hw(x0=dp, x1=stride4, x2=cp, x3=mode) -> x0=1` (or `x0=0` if any |c| > 1023).
/// Uses 4-col NEON v-mul/v-mla in s4 (zero 16-bit pre-adds!) with exact Loeffler dot-product matrix.
// local
fn xa_r5a_idct8x8_ir(lbl: Val) -> Val {
    let a0 = {
        let __th_1 = vec![vec![sym("lbl"), lbl]];
        let __th_2 = cons(vec![sym("sub-i"), 31, 31, 512], __th_1);
        let __th_3 = cons(vec![sym("add-i"), 4, 31, 256], __th_2);
        let __th_4 = cons(vec![sym("mov-rr"), 5, 2], __th_3);
        let __th_5 = cons(vec![sym("movz"), 6, 64, 0], __th_4);
        let __th_6 = cons(vec![sym("movz"), 8, 0, 0], __th_5);
        let __th_7 = cons(vec![sym("lbl"), ".Lr5i_ld"], __th_6);
        let __th_8 = cons(vec![sym("ldr-x"), 7, 5, 0], __th_7);
        let __th_9 = cons(vec![sym("add-i"), 9, 7, 1024], __th_8);
        let __th_10 = cons(vec![sym("orr-r"), 8, 8, 9], __th_9);
        let __th_11 = cons(vec![sym("str-w"), 7, 4, 0], __th_10);
        let __th_12 = cons(vec![sym("add-i"), 5, 5, 8], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 4, 4, 4], __th_12);
        let __th_14 = cons(vec![sym("sub-i"), 6, 6, 1], __th_13);
        let __th_15 = cons(vec![sym("cbnz"), 6, ".Lr5i_ld"], __th_14);
        let __th_16 = cons(vec![sym("ubfm"), 8, 8, 11, 63], __th_15);
        cons(vec![sym("cbnz"), 8, ".Lr5i_fail"], __th_16)
    };
    let a1 = xa_r5a_idct_pass_onto(a0, ".Lr5i_p1", 256, 0, 1024, 11);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5i_tr"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 7, 6, 3, 5], __th_3);
        let __th_5 = cons(vec![sym("ubfm"), 8, 6, 0, 2], __th_4);
        let __th_6 = cons(vec![sym("ubfm"), 9, 6, 62, 61], __th_5);
        let __th_7 = cons(vec![sym("add-i"), 10, 31, 0], __th_6);
        let __th_8 = cons(vec![sym("add-r"), 10, 10, 9], __th_7);
        let __th_9 = cons(vec![sym("ldr-w"), 11, 10, 0], __th_8);
        let __th_10 = cons(vec![sym("ubfm"), 12, 8, 61, 60], __th_9);
        let __th_11 = cons(vec![sym("add-r"), 12, 12, 7], __th_10);
        let __th_12 = cons(vec![sym("ubfm"), 12, 12, 62, 61], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 10, 31, 256], __th_12);
        let __th_14 = cons(vec![sym("add-r"), 10, 10, 12], __th_13);
        let __th_15 = cons(vec![sym("str-w"), 11, 10, 0], __th_14);
        let __th_16 = cons(vec![sym("add-i"), 6, 6, 1], __th_15);
        let __th_17 = cons(vec![sym("cmp-i"), 6, 64], __th_16);
        cons(vec![sym("bcond"), "lo", ".Lr5i_tr"], __th_17)
    };
    let a3 = xa_r5a_idct_pass_onto(a2, ".Lr5i_p2", 256, 0, 131072, 18);
    reverse(
        {
            let __th_1 = a3;
            let __th_2 = cons(vec![sym("ubfm"), 1, 1, 62, 61], __th_1);
            let __th_3 = cons(vec![sym("movz"), 6, 0, 0], __th_2);
            let __th_4 = cons(vec![sym("lbl"), ".Lr5i_st"], __th_3);
            let __th_5 = cons(vec![sym("movz"), 7, 0, 0], __th_4);
            let __th_6 = cons(vec![sym("lbl"), ".Lr5i_stc"], __th_5);
            let __th_7 = cons(vec![sym("ubfm"), 8, 7, 61, 60], __th_6);
            let __th_8 = cons(vec![sym("add-r"), 8, 8, 6], __th_7);
            let __th_9 = cons(vec![sym("ubfm"), 8, 8, 62, 61], __th_8);
            let __th_10 = cons(vec![sym("add-i"), 9, 31, 0], __th_9);
            let __th_11 = cons(vec![sym("add-r"), 9, 9, 8], __th_10);
            let __th_12 = cons(vec![sym("ldr-w"), 10, 9, 0], __th_11);
            let __th_13 = cons(vec![sym("sbfm"), 10, 10, 0, 31], __th_12);
            let __th_14 = cons(vec![sym("add-i"), 10, 10, 128], __th_13);
            let __th_15 = cons(vec![sym("cmp-i"), 10, 0], __th_14);
            let __th_16 = cons(vec![sym("bcond"), "ge", ".Lr5i_hi"], __th_15);
            let __th_17 = cons(vec![sym("movz"), 10, 0, 0], __th_16);
            let __th_18 = cons(vec![sym("lbl"), ".Lr5i_hi"], __th_17);
            let __th_19 = cons(vec![sym("cmp-i"), 10, 255], __th_18);
            let __th_20 = cons(vec![sym("bcond"), "le", ".Lr5i_ok"], __th_19);
            let __th_21 = cons(vec![sym("movz"), 10, 255, 0], __th_20);
            let __th_22 = cons(vec![sym("lbl"), ".Lr5i_ok"], __th_21);
            let __th_23 = cons(vec![sym("add-r"), 11, 0, 7], __th_22);
            let __th_24 = cons(vec![sym("str-b"), 10, 11, 0], __th_23);
            let __th_25 = cons(vec![sym("add-i"), 7, 7, 1], __th_24);
            let __th_26 = cons(vec![sym("cmp-i"), 7, 8], __th_25);
            let __th_27 = cons(vec![sym("bcond"), "lo", ".Lr5i_stc"], __th_26);
            let __th_28 = cons(vec![sym("add-r"), 0, 0, 1], __th_27);
            let __th_29 = cons(vec![sym("add-i"), 6, 6, 1], __th_28);
            let __th_30 = cons(vec![sym("cmp-i"), 6, 8], __th_29);
            let __th_31 = cons(vec![sym("bcond"), "lo", ".Lr5i_st"], __th_30);
            let __th_32 = cons(vec![sym("movz"), 0, 1, 0], __th_31);
            let __th_33 = cons(vec![sym("b"), ".Lr5i_ret"], __th_32);
            let __th_34 = cons(vec![sym("lbl"), ".Lr5i_fail"], __th_33);
            let __th_35 = cons(vec![sym("movz"), 0, 0, 0], __th_34);
            let __th_36 = cons(vec![sym("lbl"), ".Lr5i_ret"], __th_35);
            let __th_37 = cons(vec![sym("add-i"), 31, 31, 512], __th_36);
            let __th_38 = cons(vec![sym("str-x"), 31, 28, 224], __th_37);
            cons(vec![sym("ret")], __th_38)
        }
    )
}

/// Helper: load signed 16-bit immediate c into GPR x14 and broadcast to NEON v28.4s.
// local
fn xa_r5a_dup_s4(vreg: Val, c: Val, acc: Val) -> Val {
    let a0 = if (c >= 0) {
        cons(vec![sym("movz"), 14, c, 0], acc)
    } else {
        cons(vec![sym("movn"), 14, ((0 - c) - 1), 0], acc)
    };
    cons(xa_r5a_r2(1308888064, vreg, 14), a0)
}

/// Helper: compute 4-term s4 dot product dst = c0*r0 + c1*r1 + c2*r2 + c3*r3 (uses v28, x14).
// local
fn xa_r5a_s4_dot4(acc: Val, dst: Val, r0: Val, c0: Val, r1: Val, c1: Val, r2: Val, c2: Val, r3: Val, c3: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_r5a_dup_s4(28, c0, __th_1);
    let __th_3 = cons(vec![sym("v-mul"), sym("s4"), dst, r0, 28], __th_2);
    let __th_4 = xa_r5a_dup_s4(28, c1, __th_3);
    let __th_5 = cons(vec![sym("v-mla"), sym("s4"), dst, r1, 28], __th_4);
    let __th_6 = xa_r5a_dup_s4(28, c2, __th_5);
    let __th_7 = cons(vec![sym("v-mla"), sym("s4"), dst, r2, 28], __th_6);
    let __th_8 = xa_r5a_dup_s4(28, c3, __th_7);
    cons(vec![sym("v-mla"), sym("s4"), dst, r3, 28], __th_8)
}

/// Emit one NEON 8-col (2 x 4-col) exact s4 IDCT pass from [sp+in-off] to [sp+out-off] with (bias, shift).
/// Uses ARMv8 sshr.4s (0x4F200400 | (32-shift)<<16) for exact arithmetic right shift!
// local
fn xa_r5a_idct_pass_onto(acc: Val, pfx: Val, in_off: Val, out_off: Val, bias: Val, shift: Val) -> Val {
    let sshr_base = (1327498240 | al_wrap((al_wrap((32 - shift)) << 16)));
    let lhead = concat(pfx, "_h");
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), lhead], __th_2);
        let __th_4 = cons(vec![sym("add-i"), 7, 31, in_off], __th_3);
        let __th_5 = cons(vec![sym("add-r"), 7, 7, 6], __th_4);
        let __th_6 = cons(vec![sym("ldr-q"), 0, 7, 0], __th_5);
        let __th_7 = cons(vec![sym("ldr-q"), 1, 7, 32], __th_6);
        let __th_8 = cons(vec![sym("ldr-q"), 2, 7, 64], __th_7);
        let __th_9 = cons(vec![sym("ldr-q"), 3, 7, 96], __th_8);
        let __th_10 = cons(vec![sym("ldr-q"), 4, 7, 128], __th_9);
        let __th_11 = cons(vec![sym("ldr-q"), 5, 7, 160], __th_10);
        let __th_12 = cons(vec![sym("ldr-q"), 6, 7, 192], __th_11);
        let __th_13 = cons(vec![sym("ldr-q"), 7, 7, 224], __th_12);
        let __th_14 = cons(vec![sym("v-add"), sym("s4"), 16, 0, 4], __th_13);
        let __th_15 = cons(vec![sym("v-sub"), sym("s4"), 17, 0, 4], __th_14);
        let __th_16 = xa_r5a_dup_s4(28, 8192, __th_15);
        let __th_17 = cons(vec![sym("v-mul"), sym("s4"), 16, 16, 28], __th_16);
        let __th_18 = cons(vec![sym("v-mul"), sym("s4"), 17, 17, 28], __th_17);
        let __th_19 = xa_r5a_dup_s4(28, 4433, __th_18);
        let __th_20 = cons(vec![sym("v-mul"), sym("s4"), 18, 2, 28], __th_19);
        let __th_21 = cons(vec![sym("v-mul"), sym("s4"), 19, 6, 28], __th_20);
        let __th_22 = xa_r5a_dup_s4(28, -10704, __th_21);
        let __th_23 = cons(vec![sym("v-mla"), sym("s4"), 18, 6, 28], __th_22);
        let __th_24 = xa_r5a_dup_s4(28, 10703, __th_23);
        let __th_25 = cons(vec![sym("v-mla"), sym("s4"), 19, 2, 28], __th_24);
        let __th_26 = cons(vec![sym("v-add"), sym("s4"), 20, 16, 19], __th_25);
        let __th_27 = cons(vec![sym("v-sub"), sym("s4"), 21, 16, 19], __th_26);
        let __th_28 = cons(vec![sym("v-add"), sym("s4"), 22, 17, 18], __th_27);
        cons(vec![sym("v-sub"), sym("s4"), 23, 17, 18], __th_28)
    };
    let a1 = xa_r5a_s4_dot4(a0, 24, 7, -11363, 5, 9633, 3, -6436, 1, 2260);
    let a2 = xa_r5a_s4_dot4(a1, 25, 7, 9633, 5, 2261, 3, -11362, 1, 6437);
    let a3 = xa_r5a_s4_dot4(a2, 26, 7, -6436, 5, -11362, 3, -2259, 1, 9633);
    let a4 = xa_r5a_s4_dot4(a3, 27, 7, 2260, 5, 6437, 3, 9633, 1, 11363);
    let a5 = {
        let b0 = if (bias <= 65535) {
            cons(vec![sym("movz"), 14, bias, 0], a4)
        } else {
            cons(vec![sym("movz"), 14, (bias >> 16), 1], a4)
        };
        let __th_1 = b0;
        let __th_2 = cons(xa_r5a_r2(1308888064, 28, 14), __th_1);
        let __th_3 = cons(vec![sym("v-add"), sym("s4"), 20, 20, 28], __th_2);
        let __th_4 = cons(vec![sym("v-add"), sym("s4"), 21, 21, 28], __th_3);
        let __th_5 = cons(vec![sym("v-add"), sym("s4"), 22, 22, 28], __th_4);
        cons(vec![sym("v-add"), sym("s4"), 23, 23, 28], __th_5)
    };
    let __th_1 = a5;
    let __th_2 = cons(vec![sym("add-i"), 7, 31, out_off], __th_1);
    let __th_3 = cons(vec![sym("add-r"), 7, 7, 6], __th_2);
    let __th_4 = cons(vec![sym("v-add"), sym("s4"), 0, 20, 27], __th_3);
    let __th_5 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_4);
    let __th_6 = cons(vec![sym("str-q"), 0, 7, 0], __th_5);
    let __th_7 = cons(vec![sym("v-sub"), sym("s4"), 0, 20, 27], __th_6);
    let __th_8 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_7);
    let __th_9 = cons(vec![sym("str-q"), 0, 7, 224], __th_8);
    let __th_10 = cons(vec![sym("v-add"), sym("s4"), 0, 22, 26], __th_9);
    let __th_11 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_10);
    let __th_12 = cons(vec![sym("str-q"), 0, 7, 32], __th_11);
    let __th_13 = cons(vec![sym("v-sub"), sym("s4"), 0, 22, 26], __th_12);
    let __th_14 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_13);
    let __th_15 = cons(vec![sym("str-q"), 0, 7, 192], __th_14);
    let __th_16 = cons(vec![sym("v-add"), sym("s4"), 0, 23, 25], __th_15);
    let __th_17 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_16);
    let __th_18 = cons(vec![sym("str-q"), 0, 7, 64], __th_17);
    let __th_19 = cons(vec![sym("v-sub"), sym("s4"), 0, 23, 25], __th_18);
    let __th_20 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_19);
    let __th_21 = cons(vec![sym("str-q"), 0, 7, 160], __th_20);
    let __th_22 = cons(vec![sym("v-add"), sym("s4"), 0, 21, 24], __th_21);
    let __th_23 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_22);
    let __th_24 = cons(vec![sym("str-q"), 0, 7, 96], __th_23);
    let __th_25 = cons(vec![sym("v-sub"), sym("s4"), 0, 21, 24], __th_24);
    let __th_26 = cons(xa_r5a_r2(sshr_base, 0, 0), __th_25);
    let __th_27 = cons(vec![sym("str-q"), 0, 7, 128], __th_26);
    let __th_28 = cons(vec![sym("add-i"), 6, 6, 16], __th_27);
    let __th_29 = cons(vec![sym("cmp-i"), 6, 32], __th_28);
    cons(vec![sym("bcond"), "lo", lhead], __th_29)
}

/// Emit one NEON 8-col (2 x 4-col) exact s4 FDCT pass from [sp+in-off] to [sp+out-off] (Pass 1 when p2=nil, Pass 2 when p2=t).
// local
fn xa_r5a_fdct_pass_onto(acc: Val, pfx: Val, in_off: Val, out_off: Val, p2: Val) -> Val {
    let bias = (if al_truthy(&(p2)) { 16384 } else { 1024 });
    let sh = (if al_truthy(&(p2)) { 15 } else { 11 });
    let sshr_ac = (1327498240 | al_wrap((al_wrap((32 - sh)) << 16)));
    let sshr_2 = (1327498240 | al_wrap((30 << 16)));
    let shl_2 = (1327518720 | al_wrap((2 << 16)));
    let lhead = concat(pfx, "_h");
    let a0 = {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), lhead], __th_2);
        let __th_4 = cons(vec![sym("add-i"), 7, 31, in_off], __th_3);
        let __th_5 = cons(vec![sym("add-r"), 7, 7, 6], __th_4);
        let __th_6 = cons(vec![sym("ldr-q"), 0, 7, 0], __th_5);
        let __th_7 = cons(vec![sym("ldr-q"), 1, 7, 32], __th_6);
        let __th_8 = cons(vec![sym("ldr-q"), 2, 7, 64], __th_7);
        let __th_9 = cons(vec![sym("ldr-q"), 3, 7, 96], __th_8);
        let __th_10 = cons(vec![sym("ldr-q"), 4, 7, 128], __th_9);
        let __th_11 = cons(vec![sym("ldr-q"), 5, 7, 160], __th_10);
        let __th_12 = cons(vec![sym("ldr-q"), 6, 7, 192], __th_11);
        let __th_13 = cons(vec![sym("ldr-q"), 7, 7, 224], __th_12);
        let __th_14 = cons(vec![sym("v-add"), sym("s4"), 16, 0, 7], __th_13);
        let __th_15 = cons(vec![sym("v-sub"), sym("s4"), 20, 0, 7], __th_14);
        let __th_16 = cons(vec![sym("v-add"), sym("s4"), 17, 1, 6], __th_15);
        let __th_17 = cons(vec![sym("v-sub"), sym("s4"), 21, 1, 6], __th_16);
        let __th_18 = cons(vec![sym("v-add"), sym("s4"), 18, 2, 5], __th_17);
        let __th_19 = cons(vec![sym("v-sub"), sym("s4"), 22, 2, 5], __th_18);
        let __th_20 = cons(vec![sym("v-add"), sym("s4"), 19, 3, 4], __th_19);
        let __th_21 = cons(vec![sym("v-sub"), sym("s4"), 23, 3, 4], __th_20);
        let __th_22 = cons(vec![sym("v-add"), sym("s4"), 0, 16, 19], __th_21);
        let __th_23 = cons(vec![sym("v-sub"), sym("s4"), 1, 16, 19], __th_22);
        let __th_24 = cons(vec![sym("v-add"), sym("s4"), 2, 17, 18], __th_23);
        let __th_25 = cons(vec![sym("v-sub"), sym("s4"), 3, 17, 18], __th_24);
        let __th_26 = cons(vec![sym("add-i"), 7, 31, out_off], __th_25);
        let __th_27 = cons(vec![sym("add-r"), 7, 7, 6], __th_26);
        let __th_28 = cons(vec![sym("v-add"), sym("s4"), 4, 0, 2], __th_27);
        cons(vec![sym("v-sub"), sym("s4"), 5, 0, 2], __th_28)
    };
    let a1 = if al_truthy(&(p2)) {
        {
            let __th_1 = a0;
            let __th_2 = xa_r5a_dup_s4(28, 2, __th_1);
            let __th_3 = cons(vec![sym("v-add"), sym("s4"), 4, 4, 28], __th_2);
            let __th_4 = cons(vec![sym("v-add"), sym("s4"), 5, 5, 28], __th_3);
            let __th_5 = cons(xa_r5a_r2(sshr_2, 4, 4), __th_4);
            cons(xa_r5a_r2(sshr_2, 5, 5), __th_5)
        }
    } else {
        {
            let __th_1 = a0;
            let __th_2 = cons(xa_r5a_r2(shl_2, 4, 4), __th_1);
            cons(xa_r5a_r2(shl_2, 5, 5), __th_2)
        }
    };
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("str-q"), 4, 7, 0], __th_1);
        let __th_3 = cons(vec![sym("str-q"), 5, 7, 128], __th_2);
        let __th_4 = xa_r5a_dup_s4(28, 4433, __th_3);
        let __th_5 = cons(vec![sym("v-mul"), sym("s4"), 4, 3, 28], __th_4);
        let __th_6 = cons(vec![sym("v-mul"), sym("s4"), 5, 1, 28], __th_5);
        let __th_7 = xa_r5a_dup_s4(28, 10703, __th_6);
        let __th_8 = cons(vec![sym("v-mla"), sym("s4"), 4, 1, 28], __th_7);
        let __th_9 = xa_r5a_dup_s4(28, -10704, __th_8);
        let __th_10 = cons(vec![sym("v-mla"), sym("s4"), 5, 3, 28], __th_9);
        let __th_11 = xa_r5a_dup_s4(28, bias, __th_10);
        let __th_12 = cons(vec![sym("v-add"), sym("s4"), 4, 4, 28], __th_11);
        let __th_13 = cons(vec![sym("v-add"), sym("s4"), 5, 5, 28], __th_12);
        let __th_14 = cons(xa_r5a_r2(sshr_ac, 4, 4), __th_13);
        let __th_15 = cons(xa_r5a_r2(sshr_ac, 5, 5), __th_14);
        let __th_16 = cons(vec![sym("str-q"), 4, 7, 64], __th_15);
        cons(vec![sym("str-q"), 5, 7, 192], __th_16)
    };
    let a3 = xa_r5a_s4_dot4(a2, 24, 23, -11363, 22, 9633, 21, -6436, 20, 2260);
    let a4 = xa_r5a_s4_dot4(a3, 25, 23, 9633, 22, 2261, 21, -11362, 20, 6437);
    let a5 = xa_r5a_s4_dot4(a4, 26, 23, -6436, 22, -11362, 21, -2259, 20, 9633);
    let a6 = xa_r5a_s4_dot4(a5, 27, 23, 2260, 22, 6437, 21, 9633, 20, 11363);
    let __th_1 = a6;
    let __th_2 = xa_r5a_dup_s4(28, bias, __th_1);
    let __th_3 = cons(vec![sym("v-add"), sym("s4"), 24, 24, 28], __th_2);
    let __th_4 = cons(xa_r5a_r2(sshr_ac, 24, 24), __th_3);
    let __th_5 = cons(vec![sym("str-q"), 24, 7, 224], __th_4);
    let __th_6 = cons(vec![sym("v-add"), sym("s4"), 25, 25, 28], __th_5);
    let __th_7 = cons(xa_r5a_r2(sshr_ac, 25, 25), __th_6);
    let __th_8 = cons(vec![sym("str-q"), 25, 7, 160], __th_7);
    let __th_9 = cons(vec![sym("v-add"), sym("s4"), 26, 26, 28], __th_8);
    let __th_10 = cons(xa_r5a_r2(sshr_ac, 26, 26), __th_9);
    let __th_11 = cons(vec![sym("str-q"), 26, 7, 96], __th_10);
    let __th_12 = cons(vec![sym("v-add"), sym("s4"), 27, 27, 28], __th_11);
    let __th_13 = cons(xa_r5a_r2(sshr_ac, 27, 27), __th_12);
    let __th_14 = cons(vec![sym("str-q"), 27, 7, 32], __th_13);
    let __th_15 = cons(vec![sym("add-i"), 6, 6, 16], __th_14);
    let __th_16 = cons(vec![sym("cmp-i"), 6, 32], __th_15);
    cons(vec![sym("bcond"), "lo", lhead], __th_16)
}

/// Emit `rt_r5_fdct8x8_hw(x0=wsp, x1=coff, x2=sp, x3=stride, x4=qp, x5=rtab) -> x0=1` (zero divides, zero x16).
// local
fn xa_r5a_fdct8x8_ir(lbl: Val) -> Val {
    let a0 = {
        let __th_1 = vec![vec![sym("lbl"), lbl]];
        let __th_2 = cons(vec![sym("sub-i"), 31, 31, 512], __th_1);
        let __th_3 = cons(vec![sym("movz"), 6, 0, 0], __th_2);
        let __th_4 = cons(vec![sym("lbl"), ".Lr5f_ldr"], __th_3);
        let __th_5 = cons(vec![sym("movz"), 7, 0, 0], __th_4);
        let __th_6 = cons(vec![sym("lbl"), ".Lr5f_ldc"], __th_5);
        let __th_7 = cons(vec![sym("add-r"), 8, 2, 7], __th_6);
        let __th_8 = cons(vec![sym("ldr-b"), 9, 8, 0], __th_7);
        let __th_9 = cons(vec![sym("sub-i"), 9, 9, 128], __th_8);
        let __th_10 = cons(vec![sym("ubfm"), 10, 7, 61, 60], __th_9);
        let __th_11 = cons(vec![sym("add-r"), 10, 10, 6], __th_10);
        let __th_12 = cons(vec![sym("ubfm"), 10, 10, 62, 61], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 11, 31, 256], __th_12);
        let __th_14 = cons(vec![sym("add-r"), 11, 11, 10], __th_13);
        let __th_15 = cons(vec![sym("str-w"), 9, 11, 0], __th_14);
        let __th_16 = cons(vec![sym("add-i"), 7, 7, 1], __th_15);
        let __th_17 = cons(vec![sym("cmp-i"), 7, 8], __th_16);
        let __th_18 = cons(vec![sym("bcond"), "lo", ".Lr5f_ldc"], __th_17);
        let __th_19 = cons(vec![sym("add-r"), 2, 2, 3], __th_18);
        let __th_20 = cons(vec![sym("add-i"), 6, 6, 1], __th_19);
        let __th_21 = cons(vec![sym("cmp-i"), 6, 8], __th_20);
        cons(vec![sym("bcond"), "lo", ".Lr5f_ldr"], __th_21)
    };
    let a1 = xa_r5a_fdct_pass_onto(a0, ".Lr5f_p1", 256, 0, None);
    let a2 = {
        let __th_1 = a1;
        let __th_2 = cons(vec![sym("movz"), 6, 0, 0], __th_1);
        let __th_3 = cons(vec![sym("lbl"), ".Lr5f_tr"], __th_2);
        let __th_4 = cons(vec![sym("ubfm"), 7, 6, 3, 5], __th_3);
        let __th_5 = cons(vec![sym("ubfm"), 8, 6, 0, 2], __th_4);
        let __th_6 = cons(vec![sym("ubfm"), 9, 6, 62, 61], __th_5);
        let __th_7 = cons(vec![sym("add-i"), 10, 31, 0], __th_6);
        let __th_8 = cons(vec![sym("add-r"), 10, 10, 9], __th_7);
        let __th_9 = cons(vec![sym("ldr-w"), 11, 10, 0], __th_8);
        let __th_10 = cons(vec![sym("ubfm"), 12, 8, 61, 60], __th_9);
        let __th_11 = cons(vec![sym("add-r"), 12, 12, 7], __th_10);
        let __th_12 = cons(vec![sym("ubfm"), 12, 12, 62, 61], __th_11);
        let __th_13 = cons(vec![sym("add-i"), 10, 31, 256], __th_12);
        let __th_14 = cons(vec![sym("add-r"), 10, 10, 12], __th_13);
        let __th_15 = cons(vec![sym("str-w"), 11, 10, 0], __th_14);
        let __th_16 = cons(vec![sym("add-i"), 6, 6, 1], __th_15);
        let __th_17 = cons(vec![sym("cmp-i"), 6, 64], __th_16);
        cons(vec![sym("bcond"), "lo", ".Lr5f_tr"], __th_17)
    };
    let a3 = xa_r5a_fdct_pass_onto(a2, ".Lr5f_p2", 256, 0, true);
    reverse(
        {
            let __th_1 = a3;
            let __th_2 = cons(vec![sym("ubfm"), 1, 1, 61, 60], __th_1);
            let __th_3 = cons(vec![sym("add-r"), 1, 0, 1], __th_2);
            let __th_4 = cons(vec![sym("movz"), 6, 0, 0], __th_3);
            let __th_5 = cons(vec![sym("movz"), 15, 0, 0], __th_4);
            let __th_6 = cons(vec![sym("lbl"), ".Lr5f_q"], __th_5);
            let __th_7 = cons(vec![sym("ubfm"), 7, 6, 62, 61], __th_6);
            let __th_8 = cons(vec![sym("add-i"), 8, 31, 0], __th_7);
            let __th_9 = cons(vec![sym("add-r"), 8, 8, 7], __th_8);
            let __th_10 = cons(vec![sym("ldr-w"), 9, 8, 0], __th_9);
            let __th_11 = cons(vec![sym("sbfm"), 9, 9, 0, 31], __th_10);
            let __th_12 = cons(vec![sym("ubfm"), 7, 6, 61, 60], __th_11);
            let __th_13 = cons(vec![sym("add-r"), 8, 4, 7], __th_12);
            let __th_14 = cons(vec![sym("ldr-x"), 10, 8, 0], __th_13);
            let __th_15 = cons(vec![sym("movz"), 11, 0, 0], __th_14);
            let __th_16 = cons(vec![sym("cmp-i"), 9, 0], __th_15);
            let __th_17 = cons(vec![sym("bcond"), "ge", ".Lr5f_pos"], __th_16);
            let __th_18 = cons(vec![sym("sub-r"), 9, 31, 9], __th_17);
            let __th_19 = cons(vec![sym("movz"), 11, 1, 0], __th_18);
            let __th_20 = cons(vec![sym("lbl"), ".Lr5f_pos"], __th_19);
            let __th_21 = cons(vec![sym("ubfm"), 12, 10, 62, 61], __th_20);
            let __th_22 = cons(vec![sym("add-r"), 9, 9, 12], __th_21);
            let __th_23 = cons(vec![sym("ubfm"), 9, 9, 3, 63], __th_22);
            let __th_24 = cons(vec![sym("add-r"), 12, 5, 12], __th_23);
            let __th_25 = cons(vec![sym("ldr-w"), 12, 12, 0], __th_24);
            let __th_26 = cons(vec![sym("mul"), 9, 9, 12], __th_25);
            let __th_27 = cons(vec![sym("ubfm"), 9, 9, 24, 63], __th_26);
            let __th_28 = cons(vec![sym("cbz"), 11, ".Lr5f_sgn"], __th_27);
            let __th_29 = cons(vec![sym("sub-r"), 9, 31, 9], __th_28);
            let __th_30 = cons(vec![sym("lbl"), ".Lr5f_sgn"], __th_29);
            let __th_31 = cons(vec![sym("ubfm"), 12, 6, 3, 5], __th_30);
            let __th_32 = cons(vec![sym("ubfm"), 13, 6, 0, 2], __th_31);
            let __th_33 = cons(vec![sym("add-r"), 14, 12, 13], __th_32);
            let __th_34 = cons(vec![sym("cmp-i"), 14, 7], __th_33);
            let __th_35 = cons(vec![sym("bcond"), "gt", ".Lr5f_hi"], __th_34);
            let __th_36 = cons(vec![sym("add-i"), 7, 14, 1], __th_35);
            let __th_37 = cons(vec![sym("mul"), 7, 14, 7], __th_36);
            let __th_38 = cons(vec![sym("ubfm"), 7, 7, 1, 63], __th_37);
            let __th_39 = cons(vec![sym("ubfm"), 10, 14, 0, 0], __th_38);
            let __th_40 = cons(vec![sym("cbnz"), 10, ".Lr5f_lo1"], __th_39);
            let __th_41 = cons(vec![sym("add-r"), 7, 7, 13], __th_40);
            let __th_42 = cons(vec![sym("b"), ".Lr5f_zok"], __th_41);
            let __th_43 = cons(vec![sym("lbl"), ".Lr5f_lo1"], __th_42);
            let __th_44 = cons(vec![sym("add-r"), 7, 7, 12], __th_43);
            let __th_45 = cons(vec![sym("b"), ".Lr5f_zok"], __th_44);
            let __th_46 = cons(vec![sym("lbl"), ".Lr5f_hi"], __th_45);
            let __th_47 = cons(vec![sym("movz"), 7, 14, 0], __th_46);
            let __th_48 = cons(vec![sym("sub-r"), 7, 7, 14], __th_47);
            let __th_49 = cons(vec![sym("add-i"), 8, 7, 1], __th_48);
            let __th_50 = cons(vec![sym("add-i"), 10, 7, 2], __th_49);
            let __th_51 = cons(vec![sym("mul"), 8, 8, 10], __th_50);
            let __th_52 = cons(vec![sym("ubfm"), 8, 8, 1, 63], __th_51);
            let __th_53 = cons(vec![sym("movz"), 7, 64, 0], __th_52);
            let __th_54 = cons(vec![sym("sub-r"), 7, 7, 8], __th_53);
            let __th_55 = cons(vec![sym("sub-i"), 10, 14, 7], __th_54);
            let __th_56 = cons(vec![sym("ubfm"), 8, 14, 0, 0], __th_55);
            let __th_57 = cons(vec![sym("cbnz"), 8, ".Lr5f_hi1"], __th_56);
            let __th_58 = cons(vec![sym("sub-r"), 13, 13, 10], __th_57);
            let __th_59 = cons(vec![sym("add-r"), 7, 7, 13], __th_58);
            let __th_60 = cons(vec![sym("b"), ".Lr5f_zok"], __th_59);
            let __th_61 = cons(vec![sym("lbl"), ".Lr5f_hi1"], __th_60);
            let __th_62 = cons(vec![sym("sub-r"), 12, 12, 10], __th_61);
            let __th_63 = cons(vec![sym("add-r"), 7, 7, 12], __th_62);
            let __th_64 = cons(vec![sym("lbl"), ".Lr5f_zok"], __th_63);
            let __th_65 = cons(vec![sym("ubfm"), 8, 7, 61, 60], __th_64);
            let __th_66 = cons(vec![sym("add-r"), 8, 1, 8], __th_65);
            let __th_67 = cons(vec![sym("str-x"), 9, 8, 0], __th_66);
            let __th_68 = cons(vec![sym("cbz"), 9, ".Lr5f_nq"], __th_67);
            let __th_69 = cons(vec![sym("cmp-r"), 7, 15], __th_68);
            let __th_70 = cons(vec![sym("bcond"), "le", ".Lr5f_nq"], __th_69);
            let __th_71 = cons(vec![sym("mov-rr"), 15, 7], __th_70);
            let __th_72 = cons(vec![sym("lbl"), ".Lr5f_nq"], __th_71);
            let __th_73 = cons(vec![sym("add-i"), 6, 6, 1], __th_72);
            let __th_74 = cons(vec![sym("cmp-i"), 6, 64], __th_73);
            let __th_75 = cons(vec![sym("bcond"), "lo", ".Lr5f_q"], __th_74);
            let __th_76 = cons(vec![sym("str-x"), 15, 0, 0], __th_75);
            let __th_77 = cons(vec![sym("add-i"), 31, 31, 512], __th_76);
            let __th_78 = cons(vec![sym("movz"), 0, 1, 0], __th_77);
            let __th_79 = cons(vec![sym("str-x"), 31, 28, 224], __th_78);
            cons(vec![sym("ret")], __th_79)
        }
    )
}

/// Helper: apply signed saturating delta d (v20) to u8 vector reg r (via XOR 0x80 with v29): add when add-p, else sub.
// local
fn xa_r5a_lpf_apply(r: Val, d: Val, add_p: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("v-eor"), sym("b16"), r, r, 29], __th_1);
    let __th_3 = cons(xa_r5a_r3((if al_truthy(&(add_p)) { 1310723072 } else { 1310731264 }), r, r, d), __th_2);
    cons(vec![sym("v-eor"), sym("b16"), r, r, 29], __th_3)
}

/// Helper: compute MB filter delta v20 = sqxtn/2(sshr.8h(a_nh_lo/hi (v18/v19) * fac + 63 (v21), 7)).
// local
fn xa_r5a_lpf_mb_delta(fac: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("movz"), 14, fac, 0], __th_1);
    let __th_3 = cons(xa_r5a_r2(1308756992, 28, 14), __th_2);
    let __th_4 = cons(xa_r5a_r3(1314954240, 20, 18, 28), __th_3);
    let __th_5 = cons(xa_r5a_r3(1314954240, 28, 19, 28), __th_4);
    let __th_6 = cons(vec![sym("v-add"), sym("h8"), 20, 20, 21], __th_5);
    let __th_7 = cons(vec![sym("v-add"), sym("h8"), 28, 28, 21], __th_6);
    let __th_8 = cons(xa_r5a_r2(1327039488, 20, 20), __th_7);
    let __th_9 = cons(xa_r5a_r2(1327039488, 28, 28), __th_8);
    let __th_10 = cons(xa_r5a_r2(237062144, 20, 20), __th_9);
    cons(xa_r5a_r2(1310803968, 20, 28), __th_10)
}

/// Helper: transpose 8x8 u8 in v0..v7 in-place (uses v16..v23; leaves rows 0..7 in v0..v7 low 64 bits).
// local
fn xa_r5a_lpf_tr8x8(acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(xa_r5a_r3(1308633088, 16, 0, 1), __th_1);
    let __th_3 = cons(xa_r5a_r3(1308649472, 17, 0, 1), __th_2);
    let __th_4 = cons(xa_r5a_r3(1308633088, 18, 2, 3), __th_3);
    let __th_5 = cons(xa_r5a_r3(1308649472, 19, 2, 3), __th_4);
    let __th_6 = cons(xa_r5a_r3(1308633088, 20, 4, 5), __th_5);
    let __th_7 = cons(xa_r5a_r3(1308649472, 21, 4, 5), __th_6);
    let __th_8 = cons(xa_r5a_r3(1308633088, 22, 6, 7), __th_7);
    let __th_9 = cons(xa_r5a_r3(1308649472, 23, 6, 7), __th_8);
    let __th_10 = cons(xa_r5a_r3(1312827392, 0, 16, 18), __th_9);
    let __th_11 = cons(xa_r5a_r3(1312843776, 2, 16, 18), __th_10);
    let __th_12 = cons(xa_r5a_r3(1312827392, 1, 17, 19), __th_11);
    let __th_13 = cons(xa_r5a_r3(1312843776, 3, 17, 19), __th_12);
    let __th_14 = cons(xa_r5a_r3(1312827392, 4, 20, 22), __th_13);
    let __th_15 = cons(xa_r5a_r3(1312843776, 6, 20, 22), __th_14);
    let __th_16 = cons(xa_r5a_r3(1312827392, 5, 21, 23), __th_15);
    let __th_17 = cons(xa_r5a_r3(1312843776, 7, 21, 23), __th_16);
    let __th_18 = cons(xa_r5a_r3(1317021696, 16, 0, 4), __th_17);
    let __th_19 = cons(xa_r5a_r3(1317038080, 20, 0, 4), __th_18);
    let __th_20 = cons(xa_r5a_r3(1317021696, 17, 1, 5), __th_19);
    let __th_21 = cons(xa_r5a_r3(1317038080, 21, 1, 5), __th_20);
    let __th_22 = cons(xa_r5a_r3(1317021696, 18, 2, 6), __th_21);
    let __th_23 = cons(xa_r5a_r3(1317038080, 22, 2, 6), __th_22);
    let __th_24 = cons(xa_r5a_r3(1317021696, 19, 3, 7), __th_23);
    let __th_25 = cons(xa_r5a_r3(1317038080, 23, 3, 7), __th_24);
    let __th_26 = cons(vec![sym("v-mov"), 0, 16], __th_25);
    let __th_27 = cons(vec![sym("v-mov"), 1, 17], __th_26);
    let __th_28 = cons(vec![sym("v-mov"), 2, 18], __th_27);
    let __th_29 = cons(vec![sym("v-mov"), 3, 19], __th_28);
    let __th_30 = cons(vec![sym("v-mov"), 4, 20], __th_29);
    let __th_31 = cons(vec![sym("v-mov"), 5, 21], __th_30);
    let __th_32 = cons(vec![sym("v-mov"), 6, 22], __th_31);
    cons(vec![sym("v-mov"), 7, 23], __th_32)
}

/// Helper: zero upper 8 bytes of v25 (fmask) unconditionally when eight-only, else when x4 != 16.
// local
fn xa_r5a_lpf_mask8(eight_only: Val, l8: Val, acc: Val) -> Val {
    if al_truthy(&(eight_only)) {
        cons(xa_r5a_r3(1321216000, 25, 25, 30), acc)
    } else {
        let __th_1 = acc;
        let __th_2 = cons(vec![sym("cmp-i"), 4, 16], __th_1);
        let __th_3 = cons(vec![sym("bcond"), "eq", l8], __th_2);
        let __th_4 = cons(xa_r5a_r3(1321216000, 25, 25, 30), __th_3);
        cons(vec![sym("lbl"), l8], __th_4)
    }
}

/// Core NEON RFC 6386 VP8 normal filter on 16 (or 8) parallel lanes in v0..v7 (p3..q3).
/// Inputs: x5=lim, x6=thresh2, x8=hev, x10=is_mb, x4=cnt. Sets x12=nonhev_any; jumps to lskip if fmask==0.
// local
fn xa_r5a_lpf_core(pfx: Val, lskip: Val, eight_only: Val, acc: Val) -> Val {
    let l8 = concat(pfx, "_8");
    let lin = concat(pfx, "_in");
    let ldone = concat(pfx, "_dn");
    let __th_1 = acc;
    let __th_2 = cons(vec![sym("v-movi0"), 30], __th_1);
    let __th_3 = cons(vec![sym("movz"), 14, 128, 0], __th_2);
    let __th_4 = cons(xa_r5a_r2(1308691456, 29, 14), __th_3);
    let __th_5 = cons(xa_r5a_r3(1847620608, 16, 2, 3), __th_4);
    let __th_6 = cons(xa_r5a_r3(1847620608, 17, 4, 5), __th_5);
    let __th_7 = cons(xa_r5a_r3(1847616512, 18, 16, 17), __th_6);
    let __th_8 = cons(xa_r5a_r2(1308691456, 28, 8), __th_7);
    let __th_9 = cons(xa_r5a_r3(1847602176, 24, 18, 28), __th_8);
    let __th_10 = cons(vec![sym("v-cmeq"), sym("b16"), 24, 24, 30], __th_9);
    let __th_11 = cons(vec![sym("v-cmeq"), sym("b16"), 28, 30, 30], __th_10);
    let __th_12 = cons(vec![sym("v-eor"), sym("b16"), 24, 24, 28], __th_11);
    let __th_13 = cons(xa_r5a_r3(1847620608, 16, 1, 2), __th_12);
    let __th_14 = cons(xa_r5a_r3(1847616512, 18, 18, 16), __th_13);
    let __th_15 = cons(xa_r5a_r3(1847620608, 16, 5, 6), __th_14);
    let __th_16 = cons(xa_r5a_r3(1847616512, 18, 18, 16), __th_15);
    let __th_17 = cons(xa_r5a_r3(1847620608, 16, 0, 1), __th_16);
    let __th_18 = cons(xa_r5a_r3(1847616512, 18, 18, 16), __th_17);
    let __th_19 = cons(xa_r5a_r3(1847620608, 16, 6, 7), __th_18);
    let __th_20 = cons(xa_r5a_r3(1847616512, 18, 18, 16), __th_19);
    let __th_21 = cons(xa_r5a_r2(1308691456, 28, 5), __th_20);
    let __th_22 = cons(xa_r5a_r3(1847602176, 25, 18, 28), __th_21);
    let __th_23 = cons(vec![sym("v-cmeq"), sym("b16"), 25, 25, 30], __th_22);
    let __th_24 = cons(xa_r5a_r3(1847620608, 16, 3, 4), __th_23);
    let __th_25 = cons(xa_r5a_r3(1847620608, 17, 2, 5), __th_24);
    let __th_26 = cons(vec![sym("add-i"), 14, 6, 1], __th_25);
    let __th_27 = cons(xa_r5a_r2(1308756992, 28, 14), __th_26);
    let __th_28 = cons(xa_r5a_r2(789095424, 18, 16), __th_27);
    let __th_29 = cons(xa_r5a_r2(789095424, 19, 17), __th_28);
    let __th_30 = cons(xa_r5a_r2(1326601216, 18, 18), __th_29);
    let __th_31 = cons(vec![sym("v-add"), sym("h8"), 18, 18, 19], __th_30);
    let __th_32 = cons(xa_r5a_r3(1314927616, 20, 28, 18), __th_31);
    let __th_33 = cons(xa_r5a_r2(1862837248, 18, 16), __th_32);
    let __th_34 = cons(xa_r5a_r2(1862837248, 19, 17), __th_33);
    let __th_35 = cons(xa_r5a_r2(1326601216, 18, 18), __th_34);
    let __th_36 = cons(vec![sym("v-add"), sym("h8"), 18, 18, 19], __th_35);
    let __th_37 = cons(xa_r5a_r3(1314927616, 21, 28, 18), __th_36);
    let __th_38 = cons(xa_r5a_r2(237062144, 26, 20), __th_37);
    let __th_39 = cons(xa_r5a_r2(1310803968, 26, 21), __th_38);
    let __th_40 = cons(vec![sym("v-and"), sym("b16"), 25, 25, 26], __th_39);
    let __th_41 = xa_r5a_lpf_mask8(eight_only, l8, __th_40);
    let __th_42 = cons(xa_r5a_r2(1848682496, 28, 25), __th_41);
    let __th_43 = cons(vec![sym("v-umov-s"), 14, 28, 0], __th_42);
    let __th_44 = cons(vec![sym("cbz"), 14, lskip], __th_43);
    let __th_45 = cons(xa_r5a_r3(1314921472, 26, 25, 24), __th_44);
    let __th_46 = cons(xa_r5a_r2(1848682496, 28, 26), __th_45);
    let __th_47 = cons(vec![sym("v-umov-s"), 12, 28, 0], __th_46);
    let __th_48 = cons(vec![sym("v-eor"), sym("b16"), 18, 2, 29], __th_47);
    let __th_49 = cons(vec![sym("v-eor"), sym("b16"), 19, 5, 29], __th_48);
    let __th_50 = cons(xa_r5a_r3(1310731264, 20, 18, 19), __th_49);
    let __th_51 = cons(xa_r5a_r2(252224512, 18, 20), __th_50);
    let __th_52 = cons(xa_r5a_r2(1325966336, 19, 20), __th_51);
    let __th_53 = cons(vec![sym("movz"), 14, 3, 0], __th_52);
    let __th_54 = cons(xa_r5a_r2(1308756992, 28, 14), __th_53);
    let __th_55 = cons(xa_r5a_r2(789095424, 16, 4), __th_54);
    let __th_56 = cons(xa_r5a_r2(789095424, 20, 3), __th_55);
    let __th_57 = cons(vec![sym("v-sub"), sym("h8"), 16, 16, 20], __th_56);
    let __th_58 = cons(xa_r5a_r3(1314954240, 16, 16, 28), __th_57);
    let __th_59 = cons(xa_r5a_r2(1862837248, 17, 4), __th_58);
    let __th_60 = cons(xa_r5a_r2(1862837248, 20, 3), __th_59);
    let __th_61 = cons(vec![sym("v-sub"), sym("h8"), 17, 17, 20], __th_60);
    let __th_62 = cons(xa_r5a_r3(1314954240, 17, 17, 28), __th_61);
    let __th_63 = cons(vec![sym("v-add"), sym("h8"), 18, 18, 16], __th_62);
    let __th_64 = cons(vec![sym("v-add"), sym("h8"), 19, 19, 17], __th_63);
    let __th_65 = cons(xa_r5a_r2(237062144, 27, 18), __th_64);
    let __th_66 = cons(xa_r5a_r2(1310803968, 27, 19), __th_65);
    let __th_67 = cons(vec![sym("v-and"), sym("b16"), 27, 27, 25], __th_66);
    let __th_68 = cons(vec![sym("movz"), 14, 4, 0], __th_67);
    let __th_69 = cons(xa_r5a_r2(1308691456, 28, 14), __th_68);
    let __th_70 = cons(xa_r5a_r3(1310723072, 22, 27, 28), __th_69);
    let __th_71 = cons(xa_r5a_r2(1326253056, 22, 22), __th_70);
    let __th_72 = cons(vec![sym("movz"), 14, 3, 0], __th_71);
    let __th_73 = cons(xa_r5a_r2(1308691456, 28, 14), __th_72);
    let __th_74 = cons(xa_r5a_r3(1310723072, 23, 27, 28), __th_73);
    let __th_75 = cons(xa_r5a_r2(1326253056, 23, 23), __th_74);
    let __th_76 = cons(vec![sym("cbz"), 10, lin], __th_75);
    let __th_77 = cons(xa_r5a_r3(1314921472, 26, 27, 24), __th_76);
    let __th_78 = cons(xa_r5a_r2(252224512, 18, 26), __th_77);
    let __th_79 = cons(xa_r5a_r2(1325966336, 19, 26), __th_78);
    let __th_80 = cons(vec![sym("movz"), 14, 63, 0], __th_79);
    let __th_81 = cons(xa_r5a_r2(1308756992, 21, 14), __th_80);
    let __th_82 = xa_r5a_lpf_mb_delta(27, __th_81);
    let __th_83 = cons(vec![sym("v-mov"), 28, 24], __th_82);
    let __th_84 = cons(vec![sym("v-bsl"), sym("b16"), 28, 23, 20], __th_83);
    let __th_85 = xa_r5a_lpf_apply(3, 28, true, __th_84);
    let __th_86 = cons(vec![sym("v-mov"), 28, 24], __th_85);
    let __th_87 = cons(vec![sym("v-bsl"), sym("b16"), 28, 22, 20], __th_86);
    let __th_88 = xa_r5a_lpf_apply(4, 28, None, __th_87);
    let __th_89 = cons(vec![sym("cbz"), 12, ldone], __th_88);
    let __th_90 = xa_r5a_lpf_mb_delta(18, __th_89);
    let __th_91 = xa_r5a_lpf_apply(2, 20, true, __th_90);
    let __th_92 = xa_r5a_lpf_apply(5, 20, None, __th_91);
    let __th_93 = xa_r5a_lpf_mb_delta(9, __th_92);
    let __th_94 = xa_r5a_lpf_apply(1, 20, true, __th_93);
    let __th_95 = xa_r5a_lpf_apply(6, 20, None, __th_94);
    let __th_96 = cons(vec![sym("b"), ldone], __th_95);
    let __th_97 = cons(vec![sym("lbl"), lin], __th_96);
    let __th_98 = cons(xa_r5a_r2(237062144, 27, 16), __th_97);
    let __th_99 = cons(xa_r5a_r2(1310803968, 27, 17), __th_98);
    let __th_100 = cons(vec![sym("v-and"), sym("b16"), 27, 27, 26], __th_99);
    let __th_101 = cons(vec![sym("movz"), 14, 4, 0], __th_100);
    let __th_102 = cons(xa_r5a_r2(1308691456, 28, 14), __th_101);
    let __th_103 = cons(xa_r5a_r3(1310723072, 20, 27, 28), __th_102);
    let __th_104 = cons(xa_r5a_r2(1326253056, 20, 20), __th_103);
    let __th_105 = cons(vec![sym("movz"), 14, 3, 0], __th_104);
    let __th_106 = cons(xa_r5a_r2(1308691456, 28, 14), __th_105);
    let __th_107 = cons(xa_r5a_r3(1310723072, 21, 27, 28), __th_106);
    let __th_108 = cons(xa_r5a_r2(1326253056, 21, 21), __th_107);
    let __th_109 = cons(vec![sym("v-mov"), 28, 24], __th_108);
    let __th_110 = cons(vec![sym("v-bsl"), sym("b16"), 28, 23, 21], __th_109);
    let __th_111 = xa_r5a_lpf_apply(3, 28, true, __th_110);
    let __th_112 = cons(vec![sym("v-mov"), 28, 24], __th_111);
    let __th_113 = cons(vec![sym("v-bsl"), sym("b16"), 28, 22, 20], __th_112);
    let __th_114 = xa_r5a_lpf_apply(4, 28, None, __th_113);
    let __th_115 = cons(vec![sym("cbz"), 12, ldone], __th_114);
    let __th_116 = cons(vec![sym("movz"), 14, 1, 0], __th_115);
    let __th_117 = cons(xa_r5a_r2(1308756992, 28, 14), __th_116);
    let __th_118 = cons(xa_r5a_r2(252224512, 18, 20), __th_117);
    let __th_119 = cons(xa_r5a_r2(1325966336, 19, 20), __th_118);
    let __th_120 = cons(vec![sym("v-add"), sym("h8"), 18, 18, 28], __th_119);
    let __th_121 = cons(vec![sym("v-add"), sym("h8"), 19, 19, 28], __th_120);
    let __th_122 = cons(xa_r5a_r2(1327432704, 18, 18), __th_121);
    let __th_123 = cons(xa_r5a_r2(1327432704, 19, 19), __th_122);
    let __th_124 = cons(xa_r5a_r2(237062144, 20, 18), __th_123);
    let __th_125 = cons(xa_r5a_r2(1310803968, 20, 19), __th_124);
    let __th_126 = xa_r5a_lpf_apply(2, 20, true, __th_125);
    let __th_127 = xa_r5a_lpf_apply(5, 20, None, __th_126);
    cons(vec![sym("lbl"), ldone], __th_127)
}

/// Store 8 transposed V-chunk rows from v0..v7 into [x7 + r*x2]: kind 0=all-HEV (2B), 1=Inner (4B), 2=MB (6B).
// local
fn xa_r5a_lpf_vst_loop(r: Val, kind: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        let a0 = cons(xa_r5a_r2(1309162496, 14, r), acc);
        xa_r5a_lpf_vst_loop((r + 1), kind, (if (kind == 0) { {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("ubfm"), 14, 14, 24, 63], __th_1);
            let __th_3 = cons(vec![sym("sub-i"), 13, 7, 1], __th_2);
            let __th_4 = cons(vec![sym("str-h"), 14, 13, 0], __th_3);
            cons(vec![sym("add-r"), 7, 7, 2], __th_4)
        } } else { (if (kind == 1) { {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("ubfm"), 14, 14, 16, 63], __th_1);
            let __th_3 = cons(vec![sym("sub-i"), 13, 7, 2], __th_2);
            let __th_4 = cons(vec![sym("str-w"), 14, 13, 0], __th_3);
            cons(vec![sym("add-r"), 7, 7, 2], __th_4)
        } } else { {
            let __th_1 = a0;
            let __th_2 = cons(vec![sym("ubfm"), 14, 14, 8, 63], __th_1);
            let __th_3 = cons(vec![sym("sub-i"), 13, 7, 3], __th_2);
            let __th_4 = cons(vec![sym("str-w"), 14, 13, 0], __th_3);
            let __th_5 = cons(vec![sym("ubfm"), 14, 14, 32, 63], __th_4);
            let __th_6 = cons(vec![sym("add-i"), 13, 7, 1], __th_5);
            let __th_7 = cons(vec![sym("str-h"), 14, 13, 0], __th_6);
            cons(vec![sym("add-r"), 7, 7, 2], __th_7)
        } }) }))
    }
}

/// Emit `rt_r5_vp8_lpf_hw(x0=mcm, x1=dp, x2=stride, x3=blh) -> x0=cnt` (VP8-only leaf: single-MB LPF + LPF-plane + P0!).
// local
fn xa_r5a_vp8_lpf_ir(lbl: Val) -> Val {
    reverse(
        {
            let __th_1 = vec![vec![sym("lbl"), lbl]];
            let __th_2 = cons(vec![sym("ubfm"), 15, 0, 16, 19], __th_1);
            let __th_3 = cons(vec![sym("cbnz"), 15, ".Lr5l_ext"], __th_2);
            let __th_4 = cons(vec![sym("lbl"), ".Lr5l_sub"], __th_3);
            let __th_5 = cons(vec![sym("ubfm"), 4, 0, 4, 11], __th_4);
            let __th_6 = cons(vec![sym("ubfm"), 5, 3, 8, 15], __th_5);
            let __th_7 = cons(vec![sym("ubfm"), 6, 3, 16, 23], __th_6);
            let __th_8 = cons(vec![sym("ubfm"), 6, 6, 63, 62], __th_7);
            let __th_9 = cons(vec![sym("add-i"), 6, 6, 1], __th_8);
            let __th_10 = cons(vec![sym("ubfm"), 8, 3, 0, 7], __th_9);
            let __th_11 = cons(vec![sym("ubfm"), 0, 0, 0, 3], __th_10);
            let __th_12 = cons(vec![sym("movz"), 10, 0, 0], __th_11);
            let __th_13 = cons(vec![sym("cmp-i"), 0, 2], __th_12);
            let __th_14 = cons(vec![sym("bcond"), "hs", ".Lr5l_m0"], __th_13);
            let __th_15 = cons(vec![sym("movz"), 10, 1, 0], __th_14);
            let __th_16 = cons(vec![sym("lbl"), ".Lr5l_m0"], __th_15);
            let __th_17 = cons(vec![sym("ubfm"), 9, 0, 0, 0], __th_16);
            let __th_18 = cons(vec![sym("cbnz"), 9, ".Lr5l_v"], __th_17);
            let __th_19 = cons(vec![sym("sub-r"), 7, 1, 2], __th_18);
            let __th_20 = cons(vec![sym("sub-r"), 7, 7, 2], __th_19);
            let __th_21 = cons(vec![sym("sub-r"), 7, 7, 2], __th_20);
            let __th_22 = cons(vec![sym("sub-r"), 7, 7, 2], __th_21);
            let __th_23 = cons(vec![sym("cmp-i"), 4, 16], __th_22);
            let __th_24 = cons(vec![sym("bcond"), "ne", ".Lr5l_h8ld"], __th_23);
            let __th_25 = cons(vec![sym("ldr-q"), 0, 7, 0], __th_24);
            let __th_26 = cons(vec![sym("add-r"), 7, 7, 2], __th_25);
            let __th_27 = cons(vec![sym("ldr-q"), 1, 7, 0], __th_26);
            let __th_28 = cons(vec![sym("add-r"), 7, 7, 2], __th_27);
            let __th_29 = cons(vec![sym("ldr-q"), 2, 7, 0], __th_28);
            let __th_30 = cons(vec![sym("add-r"), 7, 7, 2], __th_29);
            let __th_31 = cons(vec![sym("ldr-q"), 3, 7, 0], __th_30);
            let __th_32 = cons(vec![sym("add-r"), 7, 7, 2], __th_31);
            let __th_33 = cons(vec![sym("ldr-q"), 4, 7, 0], __th_32);
            let __th_34 = cons(vec![sym("add-r"), 7, 7, 2], __th_33);
            let __th_35 = cons(vec![sym("ldr-q"), 5, 7, 0], __th_34);
            let __th_36 = cons(vec![sym("add-r"), 7, 7, 2], __th_35);
            let __th_37 = cons(vec![sym("ldr-q"), 6, 7, 0], __th_36);
            let __th_38 = cons(vec![sym("add-r"), 7, 7, 2], __th_37);
            let __th_39 = cons(vec![sym("ldr-q"), 7, 7, 0], __th_38);
            let __th_40 = cons(vec![sym("b"), ".Lr5l_hcore"], __th_39);
            let __th_41 = cons(vec![sym("lbl"), ".Lr5l_h8ld"], __th_40);
            let __th_42 = cons(xa_r5a_r2(4248829952, 0, 7), __th_41);
            let __th_43 = cons(vec![sym("add-r"), 7, 7, 2], __th_42);
            let __th_44 = cons(xa_r5a_r2(4248829952, 1, 7), __th_43);
            let __th_45 = cons(vec![sym("add-r"), 7, 7, 2], __th_44);
            let __th_46 = cons(xa_r5a_r2(4248829952, 2, 7), __th_45);
            let __th_47 = cons(vec![sym("add-r"), 7, 7, 2], __th_46);
            let __th_48 = cons(xa_r5a_r2(4248829952, 3, 7), __th_47);
            let __th_49 = cons(vec![sym("add-r"), 7, 7, 2], __th_48);
            let __th_50 = cons(xa_r5a_r2(4248829952, 4, 7), __th_49);
            let __th_51 = cons(vec![sym("add-r"), 7, 7, 2], __th_50);
            let __th_52 = cons(xa_r5a_r2(4248829952, 5, 7), __th_51);
            let __th_53 = cons(vec![sym("add-r"), 7, 7, 2], __th_52);
            let __th_54 = cons(xa_r5a_r2(4248829952, 6, 7), __th_53);
            let __th_55 = cons(vec![sym("add-r"), 7, 7, 2], __th_54);
            let __th_56 = cons(xa_r5a_r2(4248829952, 7, 7), __th_55);
            let __th_57 = cons(vec![sym("lbl"), ".Lr5l_hcore"], __th_56);
            let __th_58 = xa_r5a_lpf_core(".Lr5l_h", ".Lr5l_ret", None, __th_57);
            let __th_59 = cons(vec![sym("sub-r"), 7, 1, 2], __th_58);
            let __th_60 = cons(vec![sym("sub-r"), 7, 7, 2], __th_59);
            let __th_61 = cons(vec![sym("sub-r"), 7, 7, 2], __th_60);
            let __th_62 = cons(vec![sym("cmp-i"), 4, 16], __th_61);
            let __th_63 = cons(vec![sym("bcond"), "ne", ".Lr5l_h8st"], __th_62);
            let __th_64 = cons(vec![sym("cbz"), 12, ".Lr5l_h16hev"], __th_63);
            let __th_65 = cons(vec![sym("cbz"), 10, ".Lr5l_h16in"], __th_64);
            let __th_66 = cons(vec![sym("str-q"), 1, 7, 0], __th_65);
            let __th_67 = cons(vec![sym("lbl"), ".Lr5l_h16in"], __th_66);
            let __th_68 = cons(vec![sym("add-r"), 7, 7, 2], __th_67);
            let __th_69 = cons(vec![sym("str-q"), 2, 7, 0], __th_68);
            let __th_70 = cons(vec![sym("add-r"), 7, 7, 2], __th_69);
            let __th_71 = cons(vec![sym("str-q"), 3, 7, 0], __th_70);
            let __th_72 = cons(vec![sym("add-r"), 7, 7, 2], __th_71);
            let __th_73 = cons(vec![sym("str-q"), 4, 7, 0], __th_72);
            let __th_74 = cons(vec![sym("add-r"), 7, 7, 2], __th_73);
            let __th_75 = cons(vec![sym("str-q"), 5, 7, 0], __th_74);
            let __th_76 = cons(vec![sym("cbz"), 10, ".Lr5l_ret"], __th_75);
            let __th_77 = cons(vec![sym("add-r"), 7, 7, 2], __th_76);
            let __th_78 = cons(vec![sym("str-q"), 6, 7, 0], __th_77);
            let __th_79 = cons(vec![sym("b"), ".Lr5l_ret"], __th_78);
            let __th_80 = cons(vec![sym("lbl"), ".Lr5l_h16hev"], __th_79);
            let __th_81 = cons(vec![sym("add-r"), 7, 7, 2], __th_80);
            let __th_82 = cons(vec![sym("add-r"), 7, 7, 2], __th_81);
            let __th_83 = cons(vec![sym("str-q"), 3, 7, 0], __th_82);
            let __th_84 = cons(vec![sym("add-r"), 7, 7, 2], __th_83);
            let __th_85 = cons(vec![sym("str-q"), 4, 7, 0], __th_84);
            let __th_86 = cons(vec![sym("b"), ".Lr5l_ret"], __th_85);
            let __th_87 = cons(vec![sym("lbl"), ".Lr5l_h8st"], __th_86);
            let __th_88 = cons(vec![sym("cbz"), 12, ".Lr5l_h8hev"], __th_87);
            let __th_89 = cons(vec![sym("cbz"), 10, ".Lr5l_h8in"], __th_88);
            let __th_90 = cons(xa_r5a_r2(4244635648, 1, 7), __th_89);
            let __th_91 = cons(vec![sym("lbl"), ".Lr5l_h8in"], __th_90);
            let __th_92 = cons(vec![sym("add-r"), 7, 7, 2], __th_91);
            let __th_93 = cons(xa_r5a_r2(4244635648, 2, 7), __th_92);
            let __th_94 = cons(vec![sym("add-r"), 7, 7, 2], __th_93);
            let __th_95 = cons(xa_r5a_r2(4244635648, 3, 7), __th_94);
            let __th_96 = cons(vec![sym("add-r"), 7, 7, 2], __th_95);
            let __th_97 = cons(xa_r5a_r2(4244635648, 4, 7), __th_96);
            let __th_98 = cons(vec![sym("add-r"), 7, 7, 2], __th_97);
            let __th_99 = cons(xa_r5a_r2(4244635648, 5, 7), __th_98);
            let __th_100 = cons(vec![sym("cbz"), 10, ".Lr5l_ret"], __th_99);
            let __th_101 = cons(vec![sym("add-r"), 7, 7, 2], __th_100);
            let __th_102 = cons(xa_r5a_r2(4244635648, 6, 7), __th_101);
            let __th_103 = cons(vec![sym("b"), ".Lr5l_ret"], __th_102);
            let __th_104 = cons(vec![sym("lbl"), ".Lr5l_h8hev"], __th_103);
            let __th_105 = cons(vec![sym("add-r"), 7, 7, 2], __th_104);
            let __th_106 = cons(vec![sym("add-r"), 7, 7, 2], __th_105);
            let __th_107 = cons(xa_r5a_r2(4244635648, 3, 7), __th_106);
            let __th_108 = cons(vec![sym("add-r"), 7, 7, 2], __th_107);
            let __th_109 = cons(xa_r5a_r2(4244635648, 4, 7), __th_108);
            let __th_110 = cons(vec![sym("b"), ".Lr5l_ret"], __th_109);
            let __th_111 = cons(vec![sym("lbl"), ".Lr5l_v"], __th_110);
            let __th_112 = cons(vec![sym("ubfm"), 11, 4, 3, 63], __th_111);
            let __th_113 = cons(vec![sym("lbl"), ".Lr5l_vlp"], __th_112);
            let __th_114 = cons(vec![sym("sub-i"), 7, 1, 4], __th_113);
            let __th_115 = cons(xa_r5a_r2(4248829952, 0, 7), __th_114);
            let __th_116 = cons(vec![sym("add-r"), 7, 7, 2], __th_115);
            let __th_117 = cons(xa_r5a_r2(4248829952, 1, 7), __th_116);
            let __th_118 = cons(vec![sym("add-r"), 7, 7, 2], __th_117);
            let __th_119 = cons(xa_r5a_r2(4248829952, 2, 7), __th_118);
            let __th_120 = cons(vec![sym("add-r"), 7, 7, 2], __th_119);
            let __th_121 = cons(xa_r5a_r2(4248829952, 3, 7), __th_120);
            let __th_122 = cons(vec![sym("add-r"), 7, 7, 2], __th_121);
            let __th_123 = cons(xa_r5a_r2(4248829952, 4, 7), __th_122);
            let __th_124 = cons(vec![sym("add-r"), 7, 7, 2], __th_123);
            let __th_125 = cons(xa_r5a_r2(4248829952, 5, 7), __th_124);
            let __th_126 = cons(vec![sym("add-r"), 7, 7, 2], __th_125);
            let __th_127 = cons(xa_r5a_r2(4248829952, 6, 7), __th_126);
            let __th_128 = cons(vec![sym("add-r"), 7, 7, 2], __th_127);
            let __th_129 = cons(xa_r5a_r2(4248829952, 7, 7), __th_128);
            let __th_130 = xa_r5a_lpf_tr8x8(__th_129);
            let __th_131 = xa_r5a_lpf_core(".Lr5l_v", ".Lr5l_vnxt", true, __th_130);
            let __th_132 = xa_r5a_lpf_tr8x8(__th_131);
            let __th_133 = cons(vec![sym("mov-rr"), 7, 1], __th_132);
            let __th_134 = cons(vec![sym("cbz"), 12, ".Lr5l_vhev"], __th_133);
            let __th_135 = cons(vec![sym("cbz"), 10, ".Lr5l_vin"], __th_134);
            let __th_136 = xa_r5a_lpf_vst_loop(0, 2, __th_135);
            let __th_137 = cons(vec![sym("b"), ".Lr5l_vnxt"], __th_136);
            let __th_138 = cons(vec![sym("lbl"), ".Lr5l_vin"], __th_137);
            let __th_139 = xa_r5a_lpf_vst_loop(0, 1, __th_138);
            let __th_140 = cons(vec![sym("b"), ".Lr5l_vnxt"], __th_139);
            let __th_141 = cons(vec![sym("lbl"), ".Lr5l_vhev"], __th_140);
            let __th_142 = xa_r5a_lpf_vst_loop(0, 0, __th_141);
            let __th_143 = cons(vec![sym("lbl"), ".Lr5l_vnxt"], __th_142);
            let __th_144 = cons(vec![sym("sub-i"), 11, 11, 1], __th_143);
            let __th_145 = cons(vec![sym("cbz"), 11, ".Lr5l_ret"], __th_144);
            let __th_146 = cons(vec![sym("ubfm"), 14, 2, 61, 60], __th_145);
            let __th_147 = cons(vec![sym("add-r"), 1, 1, 14], __th_146);
            let __th_148 = cons(vec![sym("b"), ".Lr5l_vlp"], __th_147);
            let __th_149 = cons(vec![sym("lbl"), ".Lr5l_ret"], __th_148);
            let __th_150 = cons(vec![sym("mov-rr"), 0, 4], __th_149);
            let __th_151 = cons(vec![sym("str-x"), 31, 28, 224], __th_150);
            let __th_152 = cons(vec![sym("ret")], __th_151);
            let __th_153 = cons(vec![sym("lbl"), ".Lr5l_ext"], __th_152);
            let __th_154 = cons(vec![sym("cmp-i"), 15, 1], __th_153);
            let __th_155 = cons(vec![sym("bcond"), "eq", ".Lr5a_vp8_res"], __th_154);
            let __th_156 = cons(vec![sym("cmp-i"), 15, 9], __th_155);
            let __th_157 = cons(vec![sym("bcond"), "eq", ".Lr5a_vp8_p0"], __th_156);
            let __th_158 = cons(vec![sym("cmp-i"), 15, 11], __th_157);
            let __th_159 = cons(vec![sym("bcond"), "eq", ".Lr5a_vp8_lpfp"], __th_158);
            let __th_160 = cons(vec![sym("movz"), 0, 0, 0], __th_159);
            let __th_161 = cons(vec![sym("b"), ".Lr5l_exit"], __th_160);
            let __th_162 = xa_r5a_vp8_res_onto(__th_161);
            let __th_163 = xa_r5a_vp8_p0_row_onto(__th_162);
            let __th_164 = xa_r5a_vp8_lpf_plane_onto(__th_163);
            let __th_165 = cons(vec![sym("lbl"), ".Lr5l_exit"], __th_164);
            let __th_166 = cons(vec![sym("str-x"), 31, 28, 224], __th_165);
            cons(vec![sym("ret")], __th_166)
        }
    )
}

/// Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf).
pub fn xa_a64_r5_media_leaf_ir(fname: Val, lbl: Val) -> Val {
    if (fname == "rt_r5_png_unfilter_hw") {
        xa_r5a_png_unfilter_ir(lbl)
    } else if (fname == "rt_r5_media_ext_hw") {
        xa_r5a_media_ext_ir(lbl)
    } else if (fname == "rt_r5_inflate_hw") {
        xa_r5a_inflate_ir(lbl)
    } else if (fname == "rt_r5_color_hw") {
        xa_r5a_color_ir(lbl)
    } else if (fname == "rt_r5_jdec_hw") {
        xa_r5a_jdec_ir(lbl)
    } else if (fname == "rt_r5_jenc_hw") {
        xa_r5a_jenc_ir(lbl)
    } else if (fname == "rt_r5_vp8l_xform_hw") {
        xa_r5a_vp8l_xform_ir(lbl)
    } else if (fname == "rt_r5_idct8x8_hw") {
        xa_r5a_idct8x8_ir(lbl)
    } else if (fname == "rt_r5_fdct8x8_hw") {
        xa_r5a_fdct8x8_ir(lbl)
    } else if (fname == "rt_r5_vp8_lpf_hw") {
        xa_r5a_vp8_lpf_ir(lbl)
    } else {
        None
    }
}

/// Load access width in bytes for simple GPR loads usable as gap-1 `x16 -> x17` middle ops, or 0.
// local
fn xa_be_a64_g1_load_sz(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") {
        8
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") {
        4
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") {
        2
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") {
        1
    } else {
        0
    }
}

/// True when `ins` is a safe middle op writing `x16` that can be retargeted to `x17` and hoisted across `(str/stur 16 B o0)`.
// local
fn xa_be_a64_g1_x16_mid_ok_p(ins: Val, b: Val, o0: Val) -> Val {
    let op = head(ins);
    if (!(nth(1, ins) == 16)) {
        None
    } else {
        let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
        let use_ = (ud & 536870911);
        if (!((use_ & 131072) == 0)) {
            None
        } else {
            let lsz = xa_be_a64_g1_load_sz(op);
            if (lsz > 0) {
                let lb = nth(2, ins);
                let lo = nth(3, ins);
                (
                    ((lb == 29) && (b == 28)) ||
                    (
                        ((lb == 28) && (b == 29)) ||
                        ((lb == b) && ((al_wrap((lo + lsz)) <= o0) || (al_wrap((o0 + 8)) <= lo)))
                    )
                )
            } else if al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("mul") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
                    true
                } else {
                    None
                }
            })) {
                true
            } else {
                None
            }
        }
    }
}

/// Pair `(str/stur r0 B o0); mid; (str/stur r2 B o2)` via either gap-1 `x16 -> x17` rename or pure-op hoist, or nil.
pub fn xa_be_a64_pair_gap1_store(xs: Val, x17_ok: Val) -> Val {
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
            (!(al_truthy(&(nth(1, m0))))) &&
            (!(al_truthy(&(nth(1, m2))))) &&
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
            let ok_align = (if al_truthy(&((if al_truthy(&(fwd)) { fwd } else { rev }))) { ((lo & 7) == 0) } else { None });
            let q = (if al_truthy(&(ok_align)) { al_div(lo, 8) } else { 999 });
            let ok_base = if al_truthy(&(ok_align)) {
                (
                    (q >= -64) &&
                    (
                        (q <= 63) &&
                        (
                            (!(b == 16)) &&
                            ((!(b == 17)) && (((!(b == 28)) || (lo >= 232)) && (!((b == 29) && (lo >= -16) && (lo <= 8)))))
                        )
                    )
                )
            } else {
                None
            };
            if (!al_truthy(&(ok_base))) {
                None
            } else if ((r0 == 16) &&
                (r2 == 16) &&
                al_truthy(&(xa_be_a64_g1_x16_mid_ok_p(i1, b, o0))) &&
                ((al_truthy(&(x17_ok)) && al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 24)))) ||
                    (pairp(tail_2) && al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 24))))) &&
                al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 24)))) {
                let i1n = cons(head(i1), cons(17, tail(tail(i1))));
                let rlo = (if al_truthy(&(fwd)) { 16 } else { 17 });
                let rhi = (if al_truthy(&(fwd)) { 17 } else { 16 });
                cons(tail_2, vec![i1n, vec![sym("stp-off"), rlo, rhi, b, q]])
            } else if ((!(r0 == r2)) &&
                (r2 < 29) &&
                (!(r2 == b)) &&
                (nth(1, i1) == r2) &&
                (al_truthy(&(xa_be_a64_peep_pure_reg_mid_p(i1))) ||
                    al_truthy(&({
                        let lsz = xa_be_a64_g1_load_sz(head(i1));
                        if (lsz > 0) {
                            {
                                let lb = nth(2, i1);
                                let lo1 = nth(3, i1);
                                (
                                    ((lb == 29) && (b == 28)) ||
                                    (
                                        ((lb == 28) && (b == 29)) ||
                                        ((lb == b) && ((al_wrap((lo1 + lsz)) <= o0) || (al_wrap((o0 + 8)) <= lo1)))
                                    )
                                )
                            }
                        } else {
                            None
                        }
                    })))) {
                let rlo = (if al_truthy(&(fwd)) { r0 } else { r2 });
                let rhi = (if al_truthy(&(fwd)) { r2 } else { r0 });
                cons(tail_2, vec![i1, vec![sym("stp-off"), rlo, rhi, b, q]])
            } else if ((b == 29) &&
                al_eq(head(i1), sym("ldp-off")) &&
                (nth(3, i1) == 29) &&
                al_truthy(&({
                    let ra = nth(1, i1);
                    let rb = nth(2, i1);
                    let lo1 = al_wrap((nth(4, i1) * 8));
                    (
                        (!(ra == 29)) &&
                        (
                            (!(rb == 29)) &&
                            (
                                (!(ra == r2)) &&
                                ((!(rb == r2)) && ((al_wrap((lo1 + 16)) <= lo) || (al_wrap((lo + 16)) <= lo1)))
                            )
                        )
                    )
                }))) {
                let rlo = (if al_truthy(&(fwd)) { r0 } else { r2 });
                let rhi = (if al_truthy(&(fwd)) { r2 } else { r0 });
                cons(tail_2, vec![vec![sym("stp-off"), rlo, rhi, 29, q], i1])
            } else {
                None
            }
        }
    }
}

/// Adjacent + safe-slot gap-1 `ldp`/`stp` pairing pass run after `post-peep` to fuse newly exposed `xzr`, spill-reload, and CSE-cleared pairs.
// local
fn xa_be_a64_pp_re_pair_loop(xs: Val, fp_only: Val, safe_min: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if tail(xs).is_none() {
        reverse(cons(head(xs), acc))
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let m0 = (if al_truthy(&(fp_only)) { xa_be_a64_peep_mem_info(i0) } else { None });
        let p = if (al_truthy(&(fp_only)) && (m0.is_none() || (!(nth(3, m0) == 29)))) {
            None
        } else {
            xa_be_a64_peep_try_pair_ldst(i0, i1)
        };
        if (!p.is_none()) {
            xa_be_a64_pp_re_pair_loop(tail(tail(xs)), fp_only, safe_min, cons(p, acc))
        } else {
            let g1 = if tail(tail(xs)).is_none() {
                None
            } else {
                al_or(
                    (if al_truthy(&(fp_only)) { None } else { xa_be_a64_pp_gap1_safe(xs, safe_min) }),
                    || xa_be_a64_pp_gap1_load(xs, fp_only, safe_min)
                )
            };
            if (!g1.is_none()) {
                xa_be_a64_pp_re_pair_loop(head(g1), fp_only, safe_min, xa_rev_prepend(tail(g1), acc))
            } else {
                xa_be_a64_pp_re_pair_loop(tail(xs), fp_only, safe_min, cons(i0, acc))
            }
        }
    }
}

/// Safe gap-1 store pairing after `post-peep`: either middle op loads a private `[x29, safe-min..-16]` slot while
/// storing to heap `b != 29`, OR stores target private `[x29, safe-min..-16]` slots while middle op loads heap `lb < 29`.
// local
fn xa_be_a64_pp_gap1_safe(xs: Val, safe_min: Val) -> Val {
    let i0 = nth(0, xs);
    let i1 = nth(1, xs);
    let i2 = nth(2, xs);
    let tail_2 = tail(tail(tail(xs)));
    let m0 = xa_be_a64_peep_mem_info(i0);
    let m2 = xa_be_a64_peep_mem_info(i2);
    let lsz = xa_be_a64_g1_load_sz(head(i1));
    if (!((!m0.is_none()) &&
        (!m2.is_none()) &&
        (lsz > 0) &&
        al_eq(nth(0, m0), sym("x")) &&
        al_eq(nth(0, m2), sym("x")) &&
        (!(al_truthy(&(nth(1, m0))))) &&
        (!(al_truthy(&(nth(1, m2))))) &&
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
        let ok_align = (if al_truthy(&((if al_truthy(&(fwd)) { fwd } else { rev }))) { ((lo & 7) == 0) } else { None });
        let q = (if al_truthy(&(ok_align)) { al_div(lo, 8) } else { 999 });
        let lb = nth(2, i1);
        let lo1 = nth(3, i1);
        let disj_a = (
            (b < 29) &&
            ((lb == 29) && ((lo1 >= safe_min) && ((lo1 < -8) && ((!(b == 28)) || (lo >= 232)))))
        );
        let disj_b = (
            (b == 29) &&
            ((lo >= safe_min) && ((lo < -16) && ((lb < 29) && ((!(lb == 16)) && (!(lb == 17))))))
        );
        let ok_base = if al_truthy(&(ok_align)) {
            if (q >= -64) {
                if (q <= 63) {
                    if (!(b == 16)) {
                        (if (!(b == 17)) { (if al_truthy(&(disj_a)) { disj_a } else { disj_b }) } else { None })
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
        if (!al_truthy(&(ok_base))) {
            None
        } else if ((r0 == 16) &&
            (r2 == 16) &&
            (nth(1, i1) == 16) &&
            (!(lb == 17)) &&
            pairp(tail_2) &&
            al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 17, 24))) &&
            al_truthy(&(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 24)))) {
            let i1n = cons(head(i1), cons(17, tail(tail(i1))));
            let rlo = (if al_truthy(&(fwd)) { 16 } else { 17 });
            let rhi = (if al_truthy(&(fwd)) { 17 } else { 16 });
            cons(tail_2, vec![i1n, vec![sym("stp-off"), rlo, rhi, b, q]])
        } else if ((!(r0 == r2)) && (r2 < 29) && (!(r2 == b)) && (nth(1, i1) == r2)) {
            let rlo = (if al_truthy(&(fwd)) { r0 } else { r2 });
            let rhi = (if al_truthy(&(fwd)) { r2 } else { r0 });
            cons(tail_2, vec![i1, vec![sym("stp-off"), rlo, rhi, b, q]])
        } else {
            None
        }
    }
}

/// Run lightweight adjacent + safe-slot gap-1 `ldp`/`stp` pairing after `post-peep` rules.
pub fn xa_be_a64_pp_re_pair(xs: Val, fp_only: Val, safe_min: Val) -> Val {
    xa_be_a64_pp_re_pair_loop(xs, fp_only, safe_min, None)
}

/// True when opcode `op` is a pure single-GPR-def whose operand 1 can be retargeted to an immediately following `mov-rr`.
// local
fn xa_be_a64_pp_retgt_ok_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("add-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("add-r-lsl") || __xar_case_k == sym("add-r-lsr") || __xar_case_k == sym("add-r-asr") || __xar_case_k == sym("sub-r-lsl") || __xar_case_k == sym("sub-r-lsr") || __xar_case_k == sym("sub-r-asr") || __xar_case_k == sym("and-r") || __xar_case_k == sym("bic-r") || __xar_case_k == sym("orr-r") || __xar_case_k == sym("eor-r") || __xar_case_k == sym("orn-r") || __xar_case_k == sym("and-r-lsl") || __xar_case_k == sym("and-r-lsr") || __xar_case_k == sym("and-r-asr") || __xar_case_k == sym("orr-r-lsl") || __xar_case_k == sym("orr-r-lsr") || __xar_case_k == sym("orr-r-asr") || __xar_case_k == sym("eor-r-lsl") || __xar_case_k == sym("eor-r-lsr") || __xar_case_k == sym("eor-r-asr") || __xar_case_k == sym("mul") || __xar_case_k == sym("smulh") || __xar_case_k == sym("umulh") || __xar_case_k == sym("sdiv") || __xar_case_k == sym("udiv") || __xar_case_k == sym("udiv32") || __xar_case_k == sym("madd") || __xar_case_k == sym("msub") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("lslv") || __xar_case_k == sym("lsrv") || __xar_case_k == sym("asrv") || __xar_case_k == sym("rorv") || __xar_case_k == sym("rorv32") || __xar_case_k == sym("ror-i32") || __xar_case_k == sym("ror-i64") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("rbit") || __xar_case_k == sym("clz") || __xar_case_k == sym("rev") || __xar_case_k == sym("rev32") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") || __xar_case_k == sym("cset") || __xar_case_k == sym("csel") || __xar_case_k == sym("csinc") || __xar_case_k == sym("csinv") || __xar_case_k == sym("csneg") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("fmov-xd") || __xar_case_k == sym("fmov-xs") || __xar_case_k == sym("fcvtzs-xd") || __xar_case_k == sym("v-umov-b") || __xar_case_k == sym("v-umov-h") || __xar_case_k == sym("v-umov-s") || __xar_case_k == sym("v-umov-d") || __xar_case_k == sym("v-smov-b") || __xar_case_k == sym("v-smov-h") || __xar_case_k == sym("v-smov-s") || __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        true
    } else {
        None
    }
}

/// Fold `(orr-bm/orr-bm0 r 31 immr imms)` + `(and-r/orr-r/eor-r/tst-r ...)` using `r` into 1-insn `*-bm`/`*-bm0`.
// local
fn xa_be_a64_pp_fold_bm(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let op = head(ins);
    let r = nth(1, ins);
    let immr = nth(3, ins);
    let imms = nth(4, ins);
    let bm0 = al_eq(op, sym("orr-bm0"));
    let op1 = head(i1);
    if ((al_eq(op1, sym("and-r")) || al_eq(op1, sym("orr-r")) || al_eq(op1, sym("eor-r"))) &&
        (nth(1, i1) < 31) &&
        (nth(2, i1) < 31) &&
        (nth(3, i1) < 31)) {
        let d = nth(1, i1);
        let a = nth(2, i1);
        let b = nth(3, i1);
        let other = (if ((b == r) && (!(a == r))) { a } else { (if ((a == r) && (!(b == r))) { b } else { -1 }) });
        if ((other >= 0) &&
            ((d == r) ||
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
            let nop = {
                let __xar_case_k = op1;
                if __xar_case_k == sym("and-r") {
                    if al_truthy(&(bm0)) {
                        sym("and-bm0")
                    } else {
                        sym("and-bm")
                    }
                } else if __xar_case_k == sym("orr-r") {
                    if al_truthy(&(bm0)) {
                        sym("orr-bm0")
                    } else {
                        sym("orr-bm")
                    }
                } else {
                    if al_truthy(&(bm0)) {
                        sym("eor-bm0")
                    } else {
                        sym("eor-bm")
                    }
                }
            };
            cons(vec![nop, d, other, immr, imms], tail_2)
        } else {
            None
        }
    } else if (al_eq(op1, sym("tst-r")) && (nth(1, i1) < 31) && (nth(2, i1) < 31)) {
        let a = nth(1, i1);
        let b = nth(2, i1);
        let other = (if ((b == r) && (!(a == r))) { a } else { (if ((a == r) && (!(b == r))) { b } else { -1 }) });
        if ((other >= 0) &&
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
                vec![(if al_truthy(&(bm0)) { sym("tst-bm0") } else { sym("tst-bm") }), other, immr, imms],
                tail_2
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Fold CFG-dead `ubfm`/`sbfm` shift + ALU/cmp/tst/`and-bm`/`sbfm` or 3-insn `lsr+lsl+orr` -> `ror-i64`.
// local
fn xa_be_a64_pp_fold_shift(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let d = nth(1, ins);
    let rn = nth(2, ins);
    let op1 = head(i1);
    let sk = xa_be_a64_peep_shift_kind(ins);
    if (sk.is_none() || (!(rn < 31)) || (!(d < 31))) {
        None
    } else if (al_eq(head(ins), sym("ubfm")) &&
        al_eq(op1, sym("ubfm")) &&
        pairp(tail_2) &&
        al_eq(head(head(tail_2)), sym("orr-r")) &&
        (nth(2, i1) == rn) &&
        (!(d == rn)) &&
        (!(nth(1, i1) == rn)) &&
        (!(d == nth(1, i1)))) {
        let t2 = nth(1, i1);
        let i2 = head(tail_2);
        let tail2 = tail(tail_2);
        let dst = nth(1, i2);
        let a = nth(2, i2);
        let b = nth(3, i2);
        let s = (if ((nth(4, ins) == 63) &&
            (nth(3, ins) > 0) &&
            (nth(3, i1) == nth(3, ins)) &&
            (nth(4, i1) == al_wrap((nth(3, ins) - 1)))) { nth(3, ins) } else { (if ((nth(4, i1) == 63) &&
            (nth(3, i1) > 0) &&
            (nth(3, ins) == nth(3, i1)) &&
            (nth(4, ins) == al_wrap((nth(3, i1) - 1)))) { nth(3, i1) } else { 0 }) });
        if ((s > 0) &&
            (dst < 31) &&
            (((a == d) && (b == t2)) || ((a == t2) && (b == d))) &&
            ((dst == d) ||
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
                )))) &&
            ((dst == t2) ||
                al_truthy(&(xa_be_a64_pp_dead_after_p(
                    t2,
                    tail2,
                    lbl_m,
                    lin_m,
                    call_use_m,
                    single_ret_p,
                    single_ret_p,
                    raw_mv_p,
                    32
                ))))) {
            cons(vec![sym("ror-i64"), dst, rn, s], tail2)
        } else {
            None
        }
    } else if ((al_eq(head(sk), sym("lsr")) || al_eq(head(sk), sym("asr"))) &&
        al_eq(op1, sym("and-bm")) &&
        (nth(2, i1) == d) &&
        (nth(3, i1) == 0) &&
        (al_wrap((tail(sk) + nth(4, i1))) <= 63) &&
        (nth(1, i1) < 31) &&
        ((nth(1, i1) == d) ||
            al_truthy(&(xa_be_a64_pp_dead_after_p(
                d,
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            ))))) {
        cons(vec![sym("ubfm"), nth(1, i1), rn, tail(sk), al_wrap((tail(sk) + nth(4, i1)))], tail_2)
    } else if (al_eq(head(sk), sym("asr")) &&
        al_eq(op1, sym("sbfm")) &&
        (nth(2, i1) == d) &&
        (nth(3, i1) == 0) &&
        (al_wrap((tail(sk) + nth(4, i1))) <= 63) &&
        (nth(1, i1) < 31) &&
        ((nth(1, i1) == d) ||
            al_truthy(&(xa_be_a64_pp_dead_after_p(
                d,
                tail_2,
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            ))))) {
        cons(vec![sym("sbfm"), nth(1, i1), rn, tail(sk), al_wrap((tail(sk) + nth(4, i1)))], tail_2)
    } else if (al_eq(op1, sym("cmp-r")) &&
        (nth(2, i1) == d) &&
        (!(nth(1, i1) == d)) &&
        (nth(1, i1) < 31) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            d,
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
                {
                    let __xar_case_k = head(sk);
                    if __xar_case_k == sym("lsl") {
                        sym("cmp-r-lsl")
                    } else if __xar_case_k == sym("lsr") {
                        sym("cmp-r-lsr")
                    } else {
                        sym("cmp-r-asr")
                    }
                },
                nth(1, i1),
                rn,
                tail(sk)
            ],
            tail_2
        )
    } else if (al_eq(op1, sym("tst-r")) &&
        al_truthy(&(xa_be_a64_pp_dead_after_p(
            d,
            tail_2,
            lbl_m,
            lin_m,
            call_use_m,
            single_ret_p,
            single_ret_p,
            raw_mv_p,
            32
        )))) {
        let a = nth(1, i1);
        let b = nth(2, i1);
        let top = {
            let __xar_case_k = head(sk);
            if __xar_case_k == sym("lsl") {
                sym("tst-r-lsl")
            } else if __xar_case_k == sym("lsr") {
                sym("tst-r-lsr")
            } else {
                sym("tst-r-asr")
            }
        };
        if ((b == d) && (!(a == d)) && (a < 31)) {
            cons(vec![top, a, rn, tail(sk)], tail_2)
        } else if ((a == d) && (!(b == d)) && (b < 31)) {
            cons(vec![top, b, rn, tail(sk)], tail_2)
        } else {
            None
        }
    } else {
        let mop = xa_be_a64_peep_sh_op(op1, head(sk));
        if (mop.is_none() ||
            (!(nth(1, i1) < 31)) ||
            (!((nth(1, i1) == d) ||
                al_truthy(&(xa_be_a64_pp_dead_after_p(
                    d,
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
            let dst = nth(1, i1);
            let a = nth(2, i1);
            let b = nth(3, i1);
            if ((b == d) && (!(a == d)) && (a < 31)) {
                cons(vec![mop, dst, a, rn, tail(sk)], tail_2)
            } else if ((!(al_eq(op1, sym("sub-r")))) && (a == d) && (!(b == d)) && (b < 31)) {
                cons(vec![mop, dst, b, rn, tail(sk)], tail_2)
            } else {
                None
            }
        }
    }
}

/// True when `ins` is a pure non-flag-touching op safe to cross for `cset r cc; <1..3 ops>; cmp-i r 0; csel`.
// local
fn xa_be_a64_pp_noflag_mid_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("movz") || __xar_case_k == sym("movn") || __xar_case_k == sym("movk") || __xar_case_k == sym("mov-rr") || __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") || __xar_case_k == sym("and-bm") || __xar_case_k == sym("and-bm0") || __xar_case_k == sym("eor-bm") || __xar_case_k == sym("eor-bm0") || __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") || __xar_case_k == sym("add-i12") || __xar_case_k == sym("sub-i12") || __xar_case_k == sym("add-r") || __xar_case_k == sym("sub-r") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("neg-r") || __xar_case_k == sym("mvn-r") {
                true
            } else {
                None
            }
        })) {
        {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let rb = al_wrap((1 << (r & 63)));
            (
                ((ud & rb) == 0) &&
                ((((ud >> 29) & rb) == 0) && (!(al_eq(op, sym("movk")) && (nth(1, ins) == r))))
            )
        }
    } else {
        None
    }
}

/// Scan across 1..3 flag-preserving ops after `(cset r cc)` for `(cmp-i r 0); (csel dst a b ne/eq)`, returning `(out-xs . tail)` or nil.
// local
fn xa_be_a64_pp_fold_cset_gap(r: Val, cc: Val, xs: Val, mids: Val, rem: i64, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        None
    } else {
        let i0 = head(xs);
        let i1 = head(tail(xs));
        let tail_2 = tail(tail(xs));
        if (pairp(mids) &&
            al_eq(head(i0), sym("cmp-i")) &&
            (nth(1, i0) == r) &&
            (nth(2, i0) == 0) &&
            al_eq(head(i1), sym("csel")) &&
            (!(nth(2, i1) == r)) &&
            (!(nth(3, i1) == r)) &&
            ((nth(4, i1) == "ne") || (nth(4, i1) == "eq") || (nth(4, i1) == "e")) &&
            ((nth(1, i1) == r) ||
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
                )))) &&
            (!flag_m.is_none()) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16)))) {
            let eff = (if (nth(4, i1) == "ne") { cc } else { xa_be_a64_invert_cc(cc) });
            cons(
                xa_append_fast(reverse(mids), vec![vec![sym("csel"), nth(1, i1), nth(2, i1), nth(3, i1), eff]]),
                tail_2
            )
        } else if ((rem > 0) && al_truthy(&(xa_be_a64_pp_noflag_mid_p(i0, r)))) {
            xa_be_a64_pp_fold_cset_gap(r, cc, tail(xs), cons(i0, mids), al_wrap((rem - 1)), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
        } else {
            None
        }
    }
}

/// Public entry to `xa-be-a64-pp-fold-shift` for gap-1 shift fusion in `xa_be_a64_media_leaf.aln`.
pub fn xa_be_a64_pp_fold_shift_pub(ins: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    xa_be_a64_pp_fold_shift(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
}

/// Fold `(mov-rr r s)` into immediately following register-offset load/store `(ldr/str-r* rt rn rm sbit)`.
// local
fn xa_be_a64_pp_fold_mov_ldrx(r: Val, s: Val, i1: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    xa_be_a64_pp_fold_mov_memrx(r, s, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
}

/// CFG-liveness post-peephole extension: bitmask fold, shift-ALU/ubfx/sbfx/ror, mul->madd/msub, tst->tbz/tbnz, mov retarget/ldrx.
pub fn xa_be_a64_pp_ext_rule(ins: Val, r1: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if r1.is_none() {
        None
    } else {
        let op = head(ins);
        let i1 = head(r1);
        let tail_2 = tail(r1);
        if ((al_eq(op, sym("orr-bm")) || al_eq(op, sym("orr-bm0"))) &&
            (nth(2, ins) == 31) &&
            (nth(1, ins) < 31) &&
            (!((xa_be_a64_pp_fold_bm(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            xa_be_a64_pp_fold_bm(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
            (!((xa_be_a64_pp_fold_shift(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            xa_be_a64_pp_fold_shift(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        } else if (al_eq(op, sym("mul")) &&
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
                ))))) {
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
        } else if (al_eq(op, sym("tst-bm")) &&
            (nth(3, ins) == 0) &&
            (nth(1, ins) < 31) &&
            al_eq(head(i1), sym("bcond")) &&
            ((nth(1, i1) == "eq") || (nth(1, i1) == "e") || (nth(1, i1) == "ne")) &&
            (!flag_m.is_none()) &&
            al_truthy(&(xa_be_a64_peep_flags_dead_both_p(tail_2, nth(2, i1), flag_m)))) {
            let bit = (al_wrap((64 - nth(2, ins))) & 63);
            cons(
                vec![(if (nth(1, i1) == "ne") { sym("tbnz") } else { sym("tbz") }), nth(1, ins), bit, nth(2, i1)],
                tail_2
            )
        } else if (al_eq(head(i1), sym("mov-rr")) &&
            al_truthy(&(xa_be_a64_pp_retgt_ok_op_p(op))) &&
            (nth(1, ins) < 29) &&
            (nth(1, i1) < 29) &&
            (nth(2, i1) == nth(1, ins)) &&
            (!(nth(1, i1) == nth(1, ins))) &&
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
            cons(cons(op, cons(nth(1, i1), tail(tail(ins)))), tail_2)
        } else if (al_eq(op, sym("mov-rr")) &&
            (nth(1, ins) < 29) &&
            (nth(2, ins) < 29) &&
            (!(nth(1, ins) == nth(2, ins))) &&
            (!((xa_be_a64_pp_fold_mov_ldrx(nth(1, ins), nth(2, ins), i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)).is_none()))) {
            xa_be_a64_pp_fold_mov_ldrx(nth(1, ins), nth(2, ins), i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        } else {
            xa_be_a64_pp_ext_rule_w2(ins, i1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
        }
    }
}

/// Try non-adjacent `cset r cc; <1..3 non-flag ops>; cmp-i r 0; csel` fold, returning `(out-xs . tail)` or nil.
pub fn xa_be_a64_pp_try_cset_gap(ins: Val, r1: Val, lbl_m: Val, lin_m: Val, flag_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (al_eq(head(ins), sym("cset")) && (nth(1, ins) < 29) && (xa_be_a64_cc_code(nth(2, ins)) < 14)) {
        xa_be_a64_pp_fold_cset_gap(nth(1, ins), nth(2, ins), r1, None, 3, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
    } else {
        None
    }
}

/// Remove every entry `(k -> expr)` in `vm` where `k` or `expr`'s source reg is overwritten by bitmask `dm`.
// local
fn xa_be_a64_vcse_kill(ks: Val, dm: Val, vm: Val) -> Val {
    if ks.is_none() {
        vm
    } else {
        let k = head(ks);
        let e = vm.get(k);
        let hit = if (!((dm & al_wrap((1 << (k & 63)))) == 0)) {
            true
        } else {
            if pairp(e) {
                {
                    let t0 = head(e);
                    (
                        (
                            al_eq(t0, sym("add-i")) ||
                            (al_eq(t0, sym("sub-i")) || (al_eq(t0, sym("sbfm")) || al_eq(t0, sym("ubfm"))))
                        ) &&
                        (!((dm & al_wrap((1 << (nth(1, e) & 63)))) == 0))
                    )
                }
            } else {
                None
            }
        };
        xa_be_a64_vcse_kill(tail(ks), dm, (if al_truthy(&(hit)) { map_del(vm, k) } else { vm }))
    }
}

/// Extract trackable pure value-number expression `(tag ...)` for GPR def `ins`, or nil.
// local
fn xa_be_a64_vcse_expr(ins: Val) -> Val {
    let op = head(ins);
    let __xar_case_k = op;
    if __xar_case_k == sym("add-i") || __xar_case_k == sym("sub-i") {
        if ((nth(1, ins) < 29) && (nth(2, ins) < 29) && (!(nth(1, ins) == nth(2, ins)))) {
            vec![op, nth(2, ins), nth(3, ins)]
        } else {
            None
        }
    } else if __xar_case_k == sym("movz") || __xar_case_k == sym("movn") {
        if (nth(1, ins) < 29) {
            vec![op, nth(2, ins), nth(3, ins)]
        } else {
            None
        }
    } else if __xar_case_k == sym("orr-bm") || __xar_case_k == sym("orr-bm0") {
        if ((nth(1, ins) < 29) && (nth(2, ins) == 31)) {
            vec![op, nth(3, ins), nth(4, ins)]
        } else {
            None
        }
    } else if __xar_case_k == sym("sbfm") || __xar_case_k == sym("ubfm") {
        if ((nth(1, ins) < 29) && (nth(2, ins) < 29) && (!(nth(1, ins) == nth(2, ins)))) {
            vec![op, nth(2, ins), nth(3, ins), nth(4, ins)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Fold `and-r`/`orr-r`/`eor-r`/`tst-r` when one operand is tracked in `vm` as an `orr-bm`/`orr-bm0` bitmask constant.
// local
fn xa_be_a64_vcse_bm_fold(ins: Val, vm: Val) -> Val {
    let op = head(ins);
    if ((al_eq(op, sym("and-r")) || al_eq(op, sym("orr-r")) || al_eq(op, sym("eor-r"))) &&
        (nth(1, ins) < 31) &&
        (nth(2, ins) < 31) &&
        (nth(3, ins) < 31)) {
        let d = nth(1, ins);
        let a = nth(2, ins);
        let b = nth(3, ins);
        let eb = (if vm.contains_key(b) { vm.get(b) } else { None });
        let ea = if ((eb.is_none() || (!(al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))))) &&
                vm.contains_key(a)) {
            vm.get(a)
        } else {
            None
        };
        let use_b = (
            pairp(eb) &&
            ((al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))) && (!(a == b)))
        );
        let use_a = (
            (!al_truthy(&(use_b))) &&
            (
                pairp(ea) &&
                ((al_eq(head(ea), sym("orr-bm")) || al_eq(head(ea), sym("orr-bm0"))) && (!(a == b)))
            )
        );
        if al_truthy(&(use_b)) {
            let bm0 = al_eq(head(eb), sym("orr-bm0"));
            vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("and-r") {
                        if al_truthy(&(bm0)) {
                            sym("and-bm0")
                        } else {
                            sym("and-bm")
                        }
                    } else if __xar_case_k == sym("orr-r") {
                        if al_truthy(&(bm0)) {
                            sym("orr-bm0")
                        } else {
                            sym("orr-bm")
                        }
                    } else {
                        if al_truthy(&(bm0)) {
                            sym("eor-bm0")
                        } else {
                            sym("eor-bm")
                        }
                    }
                },
                d,
                a,
                nth(1, eb),
                nth(2, eb)
            ]
        } else if al_truthy(&(use_a)) {
            let bm0 = al_eq(head(ea), sym("orr-bm0"));
            vec![
                {
                    let __xar_case_k = op;
                    if __xar_case_k == sym("and-r") {
                        if al_truthy(&(bm0)) {
                            sym("and-bm0")
                        } else {
                            sym("and-bm")
                        }
                    } else if __xar_case_k == sym("orr-r") {
                        if al_truthy(&(bm0)) {
                            sym("orr-bm0")
                        } else {
                            sym("orr-bm")
                        }
                    } else {
                        if al_truthy(&(bm0)) {
                            sym("eor-bm0")
                        } else {
                            sym("eor-bm")
                        }
                    }
                },
                d,
                b,
                nth(1, ea),
                nth(2, ea)
            ]
        } else {
            None
        }
    } else if (al_eq(op, sym("tst-r")) && (nth(1, ins) < 31) && (nth(2, ins) < 31)) {
        let a = nth(1, ins);
        let b = nth(2, ins);
        let eb = (if vm.contains_key(b) { vm.get(b) } else { None });
        let ea = if ((eb.is_none() || (!(al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))))) &&
                vm.contains_key(a)) {
            vm.get(a)
        } else {
            None
        };
        if (pairp(eb) &&
            (al_eq(head(eb), sym("orr-bm")) || al_eq(head(eb), sym("orr-bm0"))) &&
            (!(a == b))) {
            vec![
                (if al_eq(head(eb), sym("orr-bm0")) { sym("tst-bm0") } else { sym("tst-bm") }),
                a,
                nth(1, eb),
                nth(2, eb)
            ]
        } else if (pairp(ea) &&
            (al_eq(head(ea), sym("orr-bm")) || al_eq(head(ea), sym("orr-bm0"))) &&
            (!(a == b))) {
            vec![
                (if al_eq(head(ea), sym("orr-bm0")) { sym("tst-bm0") } else { sym("tst-bm") }),
                b,
                nth(1, ea),
                nth(2, ea)
            ]
        } else {
            None
        }
    } else {
        None
    }
}

/// Intersect two available-expression maps (`'top` is the lattice identity element).
// local
fn xa_be_a64_acse_meet_keys(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let v = m1.get(k);
        xa_be_a64_acse_meet_keys(tail(ks), m1, m2, (if (m2.contains_key(k) && (m2.get(k) == v)) { map_put(acc, k, v) } else { acc }))
    }
}

/// Lattice meet `m1 ^ m2` for forward available-expression dataflow.
// local
fn xa_be_a64_acse_meet(m1: Val, m2: Val) -> Val {
    if al_eq(m1, sym("top")) {
        m2
    } else if al_eq(m2, sym("top")) {
        m1
    } else if ((m1.len() == 0) || (m2.len() == 0)) {
        HashMap::new()
    } else {
        xa_be_a64_acse_meet_keys(map_keys(m1), m1, m2, HashMap::new())
    }
}

/// True when two available-expression maps have identical key/value bindings.
// local
fn xa_be_a64_acse_eq_keys(ks: Val, m1: Val, m2: Val) -> Val {
    if ks.is_none() {
        true
    } else if (m2.contains_key(head(ks)) && (m1.get(head(ks)) == m2.get(head(ks)))) {
        xa_be_a64_acse_eq_keys(tail(ks), m1, m2)
    } else {
        None
    }
}

/// Compare two available-expression states (`'top` or map) for fixpoint convergence.
// local
fn xa_be_a64_acse_state_eq_p(a: Val, b: Val) -> Val {
    if al_eq(a, b) {
        true
    } else if (al_eq(a, sym("top")) || al_eq(b, sym("top"))) {
        None
    } else if (!(a.len() == b.len())) {
        None
    } else {
        xa_be_a64_acse_eq_keys(map_keys(a), a, b)
    }
}

/// Split AArch64 IR list `xs` into basic blocks `(vec-of (list insns-list succ-lbls ft-p))` + `lbl -> bid` map, or nil if `br`.
// local
fn xa_be_a64_acse_split(xs: Val, bid: i64, cur_rev: Val, lbl_m: Val, blks_rev: Val) -> Val {
    if xs.is_none() {
        let all = (if pairp(cur_rev) { cons(vec![reverse(cur_rev), None, None], blks_rev) } else { blks_rev });
        cons(xa_air_list_to_vec(reverse(all)), lbl_m)
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if al_eq(op, sym("br")) {
            None
        } else if al_eq(op, sym("lbl")) {
            if cur_rev.is_none() {
                xa_be_a64_acse_split(r1, bid, vec![ins], map_put(lbl_m, head(tail(ins)), bid), blks_rev)
            } else {
                let nb = al_wrap((bid + 1));
                xa_be_a64_acse_split(r1, nb, vec![ins], map_put(lbl_m, head(tail(ins)), nb), cons(vec![reverse(cur_rev), None, true], blks_rev))
            }
        } else if (al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) {
            xa_be_a64_acse_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![reverse(cons(ins, cur_rev)), vec![head(tail(ins))], None], blks_rev))
        } else if (al_eq(op, sym("ret")) || al_eq(op, sym("brk"))) {
            xa_be_a64_acse_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![reverse(cons(ins, cur_rev)), None, None], blks_rev))
        } else if al_truthy(&({
            let tgt = xa_be_a64_lh_jmp_tgt(ins);
            (!tgt.is_none())
        })) {
            xa_be_a64_acse_split(r1, al_wrap((bid + 1)), None, lbl_m, cons(vec![reverse(cons(ins, cur_rev)), vec![xa_be_a64_lh_jmp_tgt(ins)], true], blks_rev))
        } else {
            xa_be_a64_acse_split(r1, bid, cons(ins, cur_rev), lbl_m, blks_rev)
        }
    }
}

/// Transfer one basic block's instruction list `insns` through available-expression map `vm`, returning `out-vm`.
// local
fn xa_be_a64_acse_xfer(insns: Val, vm: Val) -> Val {
    if insns.is_none() {
        vm
    } else {
        let ins = head(insns);
        let op = head(ins);
        let r1 = tail(insns);
        if (al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_eq(op, sym("svc"))) {
            xa_be_a64_acse_xfer(r1, HashMap::new())
        } else if al_truthy(&({
            let e = xa_be_a64_vcse_expr(ins);
            (!e.is_none())
        })) {
            let e = xa_be_a64_vcse_expr(ins);
            let d = nth(1, ins);
            if (vm.contains_key(d) && (vm.get(d) == e)) {
                xa_be_a64_acse_xfer(r1, vm)
            } else {
                xa_be_a64_acse_xfer(r1, map_put(xa_be_a64_vcse_kill(map_keys(vm), al_wrap((1 << (d & 63))), vm), d, e))
            }
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let dm0 = (ud >> 29);
            let dm = if (al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
                (dm0 | al_wrap((1 << (nth(1, ins) & 63))))
            } else {
                dm0
            };
            let vm1 = (if (ud == 536870911) { HashMap::new() } else { (if (dm == 0) { vm } else { xa_be_a64_vcse_kill(map_keys(vm), dm, vm) }) });
            xa_be_a64_acse_xfer(r1, vm1)
        }
    }
}

/// Propagate `out-vm` across a basic-block boundary into `tbid`, stripping `x16`/`x17` (AArch64 veneer/A-CSP discipline).
// local
fn xa_be_a64_acse_prop_edge(tbid: i64, nb: i64, out_vm: Val, in_m: Val, chg: Val) -> Val {
    if ((tbid < 0) || (tbid >= nb)) {
        cons(chg, in_m)
    } else {
        let safe_vm = if (out_vm.len() == 0) {
            out_vm
        } else {
            xa_be_a64_vcse_kill(map_keys(out_vm), 196608, out_vm)
        };
        let old = (if in_m.contains_key(tbid) { in_m.get(tbid) } else { sym("top") });
        let nw = xa_be_a64_acse_meet(old, safe_vm);
        if al_truthy(&(xa_be_a64_acse_state_eq_p(old, nw))) {
            cons(chg, in_m)
        } else {
            cons(true, map_put(in_m, tbid, nw))
        }
    }
}

/// One forward sweep of Kildall available-expression dataflow over `bvec[0..nb)`.
// local
fn xa_be_a64_acse_sweep(bvec: Val, i: i64, nb: i64, lbl_m: Val, in_m: Val, chg: Val) -> Val {
    if (i >= nb) {
        cons(chg, in_m)
    } else {
        let st = (if in_m.contains_key(i) { in_m.get(i) } else { sym("top") });
        if al_eq(st, sym("top")) {
            xa_be_a64_acse_sweep(bvec, al_wrap((i + 1)), nb, lbl_m, in_m, chg)
        } else {
            let blk = al_vec_ref(bvec, i);
            let out_vm = xa_be_a64_acse_xfer(nth(0, blk), st);
            let succs = nth(1, blk);
            let ft_p = nth(2, blk);
            let r1 = if (pairp(succs) && lbl_m.contains_key(head(succs))) {
                xa_be_a64_acse_prop_edge(lbl_m.get(head(succs)), nb, out_vm, in_m, chg)
            } else {
                cons(chg, in_m)
            };
            let r2 = if al_truthy(&(ft_p)) {
                xa_be_a64_acse_prop_edge(al_wrap((i + 1)), nb, out_vm, tail(r1), head(r1))
            } else {
                r1
            };
            xa_be_a64_acse_sweep(bvec, al_wrap((i + 1)), nb, lbl_m, tail(r2), head(r2))
        }
    }
}

/// Iterate available-expression dataflow to exact fixpoint (`<= rem` sweeps), returning `in-m` or nil if unconverged.
// local
fn xa_be_a64_acse_solve(bvec: Val, nb: i64, lbl_m: Val, in_m: Val, rem: i64) -> Val {
    if (rem <= 0) {
        None
    } else {
        let r = xa_be_a64_acse_sweep(bvec, 0, nb, lbl_m, in_m, None);
        if (!al_truthy(&(head(r)))) {
            tail(r)
        } else {
            xa_be_a64_acse_solve(bvec, nb, lbl_m, tail(r), al_wrap((rem - 1)))
        }
    }
}

/// Rewrite one basic block using converged entry available-expression map `vm`, appending reversed output onto `acc`.
// local
fn xa_be_a64_acse_rw_blk(insns: Val, vm: Val, acc: Val) -> Val {
    if insns.is_none() {
        acc
    } else {
        let ins = head(insns);
        let op = head(ins);
        let r1 = tail(insns);
        if (al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || al_eq(op, sym("svc"))) {
            xa_be_a64_acse_rw_blk(r1, HashMap::new(), cons(ins, acc))
        } else if al_truthy(&({
            let e = xa_be_a64_vcse_expr(ins);
            (!e.is_none())
        })) {
            let e = xa_be_a64_vcse_expr(ins);
            let d = nth(1, ins);
            if (vm.contains_key(d) && (vm.get(d) == e)) {
                xa_be_a64_acse_rw_blk(r1, vm, acc)
            } else {
                xa_be_a64_acse_rw_blk(r1, map_put(xa_be_a64_vcse_kill(map_keys(vm), al_wrap((1 << (d & 63))), vm), d, e), cons(ins, acc))
            }
        } else if al_truthy(&({
            let bf = xa_be_a64_vcse_bm_fold(ins, vm);
            (!bf.is_none())
        })) {
            let bf = xa_be_a64_vcse_bm_fold(ins, vm);
            let dm = (xa_be_a64_peep_live_ud(bf, 0, 0, None) >> 29);
            let vm1 = (if (dm == 0) { vm } else { xa_be_a64_vcse_kill(map_keys(vm), dm, vm) });
            xa_be_a64_acse_rw_blk(r1, vm1, cons(bf, acc))
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let dm0 = (ud >> 29);
            let dm = if (al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
                (dm0 | al_wrap((1 << (nth(1, ins) & 63))))
            } else {
                dm0
            };
            let vm1 = (if (ud == 536870911) { HashMap::new() } else { (if (dm == 0) { vm } else { xa_be_a64_vcse_kill(map_keys(vm), dm, vm) }) });
            xa_be_a64_acse_rw_blk(r1, vm1, cons(ins, acc))
        }
    }
}

/// Emit rewritten IR across all blocks `bvec[0..nb)` using converged `in-m`.
// local
fn xa_be_a64_acse_rw_all(bvec: Val, i: i64, nb: i64, in_m: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let blk = al_vec_ref(bvec, i);
        let st = (if in_m.contains_key(i) { in_m.get(i) } else { sym("top") });
        let vm = (if al_eq(st, sym("top")) { HashMap::new() } else { st });
        xa_be_a64_acse_rw_all(bvec, al_wrap((i + 1)), nb, in_m, xa_be_a64_acse_rw_blk(nth(0, blk), vm, acc))
    }
}

/// Seed `in-m` with empty `(map)` for every local label whose address is taken via `adr-lbl`/`adr-lbl-add` (e.g. catch handlers).
// local
fn xa_be_a64_acse_seed_adr(xs: Val, lbl_m: Val, in_m: Val) -> Val {
    if xs.is_none() {
        in_m
    } else {
        let ins = head(xs);
        let op = head(ins);
        let in1 = if ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add"))) &&
                lbl_m.contains_key(nth(2, ins))) {
            map_put(in_m, lbl_m.get(nth(2, ins)), HashMap::new())
        } else {
            in_m
        };
        xa_be_a64_acse_seed_adr(tail(xs), lbl_m, in1)
    }
}

/// CFG-wide Kildall available-expression CSE (`add-i`/`sub-i`/`movz`/`orr-bm`/`sbfm`/`ubfm`) + bitmask immediate folding.
/// Eliminates redundant `add x16, base, #disp` across negative-index cold diamonds and loops, failing closed if unconverged.
pub fn xa_be_a64_pp_val_cse(xs: Val) -> Val {
    let sp = xa_be_a64_acse_split(xs, 0, None, HashMap::new(), None);
    if sp.is_none() {
        xs
    } else {
        let bvec = head(sp);
        let lbl_m = tail(sp);
        let nb = bvec.len();
        if ((nb == 0) || (nb > 800)) {
            xs
        } else {
            let in0 = xa_be_a64_acse_seed_adr(xs, lbl_m, map_put(HashMap::new(), 0, HashMap::new()));
            let in_m = xa_be_a64_acse_solve(bvec, nb, lbl_m, in0, 8);
            if in_m.is_none() {
                xs
            } else {
                xa_be_a64_acse_rw_all(bvec, 0, nb, in_m, None)
            }
        }
    }
}

/// Collect referenced branch/address-target labels into a map, or return `nil` if indirect `br` exists.
// local
fn xa_be_a64_pp_ref_lbls(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let ins = head(xs);
        let op = head(ins);
        if al_eq(op, sym("br")) {
            None
        } else {
            let tgt = {
                let __xar_case_k = op;
                if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
                    head(tail(ins))
                } else if __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") {
                    nth(2, ins)
                } else if __xar_case_k == sym("adr-str-x") {
                    nth(3, ins)
                } else {
                    xa_be_a64_lh_jmp_tgt(ins)
                }
            };
            xa_be_a64_pp_ref_lbls(tail(xs), (if tgt.is_none() { m } else { map_put(m, tgt, true) }))
        }
    }
}

/// Remove all `[x29, off] -> reg` entries whose mapped reg is in bitmask `def-m`.
// local
fn xa_be_a64_fp_kill_mask(ks: Val, def_m: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else if al_truthy(&({
        let r = m.get(head(ks));
        (numberp(r) && (!((def_m & al_wrap((1 << (r & 63)))) == 0)))
    })) {
        xa_be_a64_fp_kill_mask(tail(ks), def_m, map_del(m, head(ks)))
    } else {
        xa_be_a64_fp_kill_mask(tail(ks), def_m, m)
    }
}

/// Intra-block `[x29, off]` spill/root slot reload forwarding across conditional branches and unreferenced labels (`safe-min <= off < -8`).
// local
fn xa_be_a64_pp_fwd_fp_loop(xs: Val, refl: Val, safe_min: Val, fm: Val, acc: Val, chg: Val) -> Val {
    if xs.is_none() {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let ins = head(xs);
        let op = head(ins);
        let r1 = tail(xs);
        if (al_eq(op, sym("lbl")) && (!refl.is_none()) && (!refl.contains_key(head(tail(ins))))) {
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm, cons(ins, acc), chg)
        } else if (al_eq(op, sym("lbl")) ||
            al_eq(op, sym("bl")) ||
            al_eq(op, sym("blr")) ||
            al_eq(op, sym("svc")) ||
            al_eq(op, sym("b")) ||
            al_eq(op, sym("b-far")) ||
            al_eq(op, sym("ret")) ||
            al_eq(op, sym("br")) ||
            al_eq(op, sym("brk"))) {
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, HashMap::new(), cons(ins, acc), chg)
        } else if ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
            (nth(2, ins) == 29) &&
            (nth(3, ins) >= safe_min) &&
            (nth(3, ins) < -8) &&
            (nth(1, ins) < 29)) {
            let rd = nth(1, ins);
            let off = nth(3, ins);
            let hit = (if fm.contains_key(off) { fm.get(off) } else { -1 });
            if (hit == rd) {
                xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm, acc, true)
            } else if (hit >= 0) {
                let fm1 = xa_be_a64_fp_kill_mask(map_keys(fm), al_wrap((1 << (rd & 63))), fm);
                xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, map_put(fm1, off, hit), cons(vec![sym("mov-rr"), rd, hit], acc), true)
            } else {
                let fm1 = xa_be_a64_fp_kill_mask(map_keys(fm), al_wrap((1 << (rd & 63))), fm);
                xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, (if ((rd == 16) || (rd == 17)) { fm1 } else { map_put(fm1, off, rd) }), cons(ins, acc), chg)
            }
        } else if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) && (nth(2, ins) == 29)) {
            let rv = nth(1, ins);
            let off = nth(3, ins);
            let fm1 = (if (!((off & 7) == 0)) { HashMap::new() } else { map_del(fm, off) });
            let fm2 = if (((off & 7) == 0) &&
                    (off >= safe_min) &&
                    (off < -8) &&
                    (rv < 29) &&
                    (!(rv == 16)) &&
                    (!(rv == 17))) {
                map_put(fm1, off, rv)
            } else {
                fm1
            };
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm2, cons(ins, acc), chg)
        } else if (al_eq(op, sym("stp-off")) && (nth(3, ins) == 29)) {
            let rt1 = nth(1, ins);
            let rt2 = nth(2, ins);
            let o1 = al_wrap((nth(4, ins) * 8));
            let o2 = al_wrap((o1 + 8));
            let fm1 = map_del(map_del(fm, o1), o2);
            let fm2 = if ((o1 >= safe_min) && (o1 < -8) && (rt1 < 29) && (!(rt1 == 16)) && (!(rt1 == 17))) {
                map_put(fm1, o1, rt1)
            } else {
                fm1
            };
            let fm3 = if ((o2 >= safe_min) && (o2 < -8) && (rt2 < 29) && (!(rt2 == 16)) && (!(rt2 == 17))) {
                map_put(fm2, o2, rt2)
            } else {
                fm2
            };
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm3, cons(ins, acc), chg)
        } else if (al_eq(op, sym("ldp-off")) && (nth(3, ins) == 29)) {
            let rt1 = nth(1, ins);
            let rt2 = nth(2, ins);
            let o1 = al_wrap((nth(4, ins) * 8));
            let o2 = al_wrap((o1 + 8));
            let dm = ((if (rt1 < 29) { al_wrap((1 << (rt1 & 63))) } else { 0 }) | (if (rt2 < 29) { al_wrap((1 << (rt2 & 63))) } else { 0 }));
            let fm1 = if ((rt1 == 29) || (rt2 == 29)) {
                HashMap::new()
            } else {
                xa_be_a64_fp_kill_mask(map_keys(fm), dm, fm)
            };
            let fm2 = if ((o1 >= safe_min) && (o1 < -8) && (rt1 < 29) && (!(rt1 == 16)) && (!(rt1 == 17))) {
                map_put(fm1, o1, rt1)
            } else {
                fm1
            };
            let fm3 = if ((o2 >= safe_min) && (o2 < -8) && (rt2 < 29) && (!(rt2 == 16)) && (!(rt2 == 17))) {
                map_put(fm2, o2, rt2)
            } else {
                fm2
            };
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm3, cons(ins, acc), chg)
        } else if ((al_truthy(&({
                    let __xar_case_k = op;
                    if __xar_case_k == sym("stur-x") || __xar_case_k == sym("str-x") || __xar_case_k == sym("stur-w") || __xar_case_k == sym("str-w") || __xar_case_k == sym("stur-h") || __xar_case_k == sym("str-h") || __xar_case_k == sym("stur-b") || __xar_case_k == sym("str-b") || __xar_case_k == sym("stur-d") || __xar_case_k == sym("str-d") || __xar_case_k == sym("stur-s") || __xar_case_k == sym("str-s") || __xar_case_k == sym("stur-q") || __xar_case_k == sym("str-q") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") || __xar_case_k == sym("stlr-x") || __xar_case_k == sym("stlr-w") || __xar_case_k == sym("stlr-h") || __xar_case_k == sym("stlr-b") {
                        true
                    } else {
                        None
                    }
                })) &&
                ((nth(2, ins) == 29) || (nth(2, ins) == 31))) ||
            (al_truthy(&({
                    let __xar_case_k = op;
                    if __xar_case_k == sym("stp-off") || __xar_case_k == sym("stp-d-off") || __xar_case_k == sym("stp-q-off") || __xar_case_k == sym("stp-pre") || __xar_case_k == sym("ldp-post") {
                        true
                    } else {
                        None
                    }
                })) &&
                ((nth(3, ins) == 29) || (nth(3, ins) == 31))) ||
            al_truthy(&({
                let __xar_case_k = op;
                if __xar_case_k == sym("stlxr-x") || __xar_case_k == sym("stlxr-w") || __xar_case_k == sym("stlxr-h") || __xar_case_k == sym("stlxr-b") || __xar_case_k == sym("casal-x") || __xar_case_k == sym("casal-w") || __xar_case_k == sym("casal-h") || __xar_case_k == sym("casal-b") || __xar_case_k == sym("ldaddal-x") || __xar_case_k == sym("ldaddal-w") || __xar_case_k == sym("ldaddal-h") || __xar_case_k == sym("ldaddal-b") || __xar_case_k == sym("swpal-x") || __xar_case_k == sym("swpal-w") || __xar_case_k == sym("swpal-h") || __xar_case_k == sym("swpal-b") || __xar_case_k == sym("ldsetal-x") || __xar_case_k == sym("ldsetal-w") || __xar_case_k == sym("ldclral-x") || __xar_case_k == sym("ldclral-w") || __xar_case_k == sym("adr-str-x") {
                    true
                } else {
                    None
                }
            }))) {
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, HashMap::new(), cons(ins, acc), chg)
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let dm0 = (ud >> 29);
            let dm = if (al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
                (dm0 | al_wrap((1 << (nth(1, ins) & 63))))
            } else {
                dm0
            };
            let fm1 = (if (ud == 536870911) { HashMap::new() } else { (if ((al_eq(op, sym("movk")) || al_truthy(&(xa_be_a64_peep_single_gpr_def_p(op)))) &&
                (nth(1, ins) == 29)) { HashMap::new() } else { (if (dm == 0) { fm } else { xa_be_a64_fp_kill_mask(map_keys(fm), dm, fm) }) }) });
            xa_be_a64_pp_fwd_fp_loop(r1, refl, safe_min, fm1, cons(ins, acc), chg)
        }
    }
}

/// Run intra-block `[x29, off]` frame reload forwarding when `safe-min < -8` (returns `xs` eq-identical if unchanged).
pub fn xa_be_a64_pp_fwd_fp_reloads(xs: Val, safe_min: Val) -> Val {
    if (safe_min >= -8) {
        xs
    } else {
        let r = xa_be_a64_pp_fwd_fp_loop(xs, xa_be_a64_pp_ref_lbls(xs, HashMap::new()), safe_min, HashMap::new(), None, None);
        if r.is_none() {
            xs
        } else {
            r
        }
    }
}

/// True when `op` is an AArch64 register-offset load or store `(op rt rn rm sbit)`.
pub fn xa_be_a64_lh_regoff_op_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") || __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rs") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        true
    } else {
        None
    }
}

/// True when `op` is a register-offset store (reads `rt` as well as `rn` and `rm`).
pub fn xa_be_a64_lh_regoff_st_p(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("str-rx") || __xar_case_k == sym("str-rw") || __xar_case_k == sym("str-rh") || __xar_case_k == sym("str-rb") || __xar_case_k == sym("str-rd") || __xar_case_k == sym("str-rs") || __xar_case_k == sym("str-rq") {
        true
    } else {
        None
    }
}

/// Local jump target of any direct branch (`b`/`b-far` and every conditional or `-far` form), or nil.
/// Unlike `xa-be-a64-peep-br-tgt`, unconditional jumps count, so a cold path re-entering a loop is seen.
pub fn xa_be_a64_lh_jmp_tgt(ins: Val) -> Val {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") {
        head(tail(ins))
    } else if __xar_case_k == sym("bcond") || __xar_case_k == sym("bcond-far") || __xar_case_k == sym("cbz") || __xar_case_k == sym("cbnz") || __xar_case_k == sym("cbz-far") || __xar_case_k == sym("cbnz-far") {
        nth(2, ins)
    } else if __xar_case_k == sym("tbz") || __xar_case_k == sym("tbnz") || __xar_case_k == sym("tbz-far") || __xar_case_k == sym("tbnz-far") {
        nth(3, ins)
    } else {
        None
    }
}

/// Index labels (`lbl -> idx`) and jump target counts (`lbl -> count`) across IR vector `v`.
// local
fn xa_be_a64_lh_index(v: Val, i: i64, n: i64, lpos: Val, jcnt: Val) -> Val {
    if (i >= n) {
        cons(lpos, jcnt)
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if al_eq(op, sym("lbl")) {
            xa_be_a64_lh_index(v, al_wrap((i + 1)), n, map_put(lpos, head(tail(ins)), i), jcnt)
        } else {
            let tgt = xa_be_a64_lh_jmp_tgt(ins);
            if (!tgt.is_none()) {
                xa_be_a64_lh_index(v, al_wrap((i + 1)), n, lpos, map_put(jcnt, tgt, al_wrap(((if jcnt.contains_key(tgt) { jcnt.get(tgt) } else { 0 }) + 1))))
            } else {
                xa_be_a64_lh_index(v, al_wrap((i + 1)), n, lpos, jcnt)
            }
        }
    }
}

/// Find the last backedge index `j > h` targeting `lbl`, or -1.
// local
fn xa_be_a64_lh_last_be(v: Val, i: i64, n: i64, lbl: Val, best: i64) -> Val {
    if (i >= n) {
        best
    } else {
        let tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
        xa_be_a64_lh_last_be(v, al_wrap((i + 1)), n, lbl, (if (tgt == lbl) { i } else { best }))
    }
}

/// Return live-in GPR bitmask at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map), failing closed to all-live.
pub fn xa_be_a64_lh_live_at(lbl: Val, lbl_m: Val, lin_m: Val) -> Val {
    if (!lbl_m.contains_key(lbl)) {
        536870911
    } else {
        let bid = lbl_m.get(lbl);
        if (!mapp(lin_m)) {
            if ((bid >= 0) && (bid < lin_m.len())) {
                al_vec_ref(lin_m, bid)
            } else {
                536870911
            }
        } else if lin_m.contains_key(bid) {
            lin_m.get(bid)
        } else {
            536870911
        }
    }
}

/// Public entry to `xa-be-a64-lh-index` for cold-diamond segment base hoisting.
pub fn xa_be_a64_lh_index_pub(v: Val, i: Val, n: Val, lpos: Val, jcnt: Val) -> Val {
    xa_be_a64_lh_index(v, i, n, lpos, jcnt)
}

/// Scan natural loop slice `v[h..be]`: verify call-free, single-entry (or pure cold diamonds), collect `(def-m touch-m exit-live cands)`.
// local
fn xa_be_a64_lh_scan_loop(v: Val, i: i64, h: i64, be: i64, n: i64, lpos: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, def_m: i64, tch_m: i64, ex_m: i64, in_jcnt: Val, llist: Val, cands: Val) -> Val {
    if (i > be) {
        if (!pairp(cands)) {
            None
        } else if al_truthy(&(xa_be_a64_lh_single_entry_p(llist, jcnt, in_jcnt))) {
            vec![def_m, tch_m, ex_m, cands]
        } else {
            let cd = xa_be_a64_lh_check_entries(v, llist, n, h, be, jcnt, jsrc, lbl_m, lin_m, 0, 0, 0);
            if cd.is_none() {
                None
            } else {
                vec![(def_m | nth(1, cd)), (tch_m | (nth(0, cd) | nth(1, cd))), (ex_m | nth(2, cd)), cands]
            }
        }
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if al_truthy(&({
            let __xar_case_k = op;
            if __xar_case_k == sym("bl") || __xar_case_k == sym("blr") || __xar_case_k == sym("svc") || __xar_case_k == sym("brk") || __xar_case_k == sym("br") || __xar_case_k == sym("ret") || __xar_case_k == sym("adr-lbl") || __xar_case_k == sym("adr-lbl-add") || __xar_case_k == sym("adr-ldr-x") || __xar_case_k == sym("adr-str-x") || __xar_case_k == sym("b-far") {
                true
            } else {
                None
            }
        })) {
            None
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let u = (ud & 536870911);
            let d0 = (ud >> 29);
            let d = if (al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
                (d0 | al_wrap((1 << (nth(1, ins) & 63))))
            } else {
                d0
            };
            if (ud == 536870911) {
                None
            } else {
                let dm1 = (def_m | d);
                let tm1 = (tch_m | (u | d));
                let ll1 = (if al_eq(op, sym("lbl")) { cons(head(tail(ins)), llist) } else { llist });
                let tgt = xa_be_a64_lh_jmp_tgt(ins);
                let tpos = (if ((!tgt.is_none()) && lpos.contains_key(tgt)) { lpos.get(tgt) } else { -1 });
                let in_tgt = ((tpos >= h) && (tpos <= be));
                let ij1 = if al_truthy(&(in_tgt)) {
                    map_put(in_jcnt, tgt, al_wrap(((if in_jcnt.contains_key(tgt) { in_jcnt.get(tgt) } else { 0 }) + 1)))
                } else {
                    in_jcnt
                };
                let ex1 = if ((!tgt.is_none()) && (!al_truthy(&(in_tgt)))) {
                    (ex_m | xa_be_a64_lh_live_at(tgt, lbl_m, lin_m))
                } else {
                    ex_m
                };
                let c1 = if ((al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) &&
                        (nth(1, ins) == 16) &&
                        (nth(2, ins) < 29) &&
                        (!(nth(2, ins) == 16)) &&
                        (!(nth(2, ins) == 17)) &&
                        (i < be) &&
                        al_truthy(&({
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
                                                    let t16 = xa_be_a64_lh_vec_tail(v, p2, e2, None);
                                                    xa_be_a64_pp_dead_after_p(
                                                        16,
                                                        t16,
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
                        }))) {
                    cons(vec![i, op, nth(2, ins), nth(3, ins)], cands)
                } else {
                    cands
                };
                xa_be_a64_lh_scan_loop(v, al_wrap((i + 1)), h, be, n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, dm1, tm1, ex1, ij1, ll1, c1)
            }
        }
    }
}

/// True when every label inside `[h..be]` receives 100% of its incoming jumps from inside `[h..be]` (single-entry loop).
// local
fn xa_be_a64_lh_single_entry_p(llist: Val, jcnt: Val, in_jcnt: Val) -> Val {
    if llist.is_none() {
        true
    } else if al_truthy(&({
        let l = head(llist);
        ((if jcnt.contains_key(l) { jcnt.get(l) } else { 0 }) == (if in_jcnt.contains_key(l) { in_jcnt.get(l) } else { 0 }))
    })) {
        xa_be_a64_lh_single_entry_p(tail(llist), jcnt, in_jcnt)
    } else {
        None
    }
}

/// Build `(key -> reg)` and preheader insns for loop-invariant `(op base disp)` pairs using dead caller-saved GPRs.
// local
fn xa_be_a64_lh_assign(cands: Val, def_m: Val, h_lin: Val, busy_m: Val, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, r: i64, lim: i64, km: Val, pins: Val) -> Val {
    if (cands.is_none() || (lim <= 0) || (r >= 16)) {
        cons(km, reverse(pins))
    } else {
        let c = head(cands);
        let op = nth(1, c);
        let base = nth(2, c);
        let disp = nth(3, c);
        let k = concat((if al_eq(op, sym("add-i")) { "+" } else { "-" }), concat(base.to_string(), concat(":", disp.to_string())));
        if ((!((def_m & al_wrap((1 << (base & 63)))) == 0)) ||
            ((h_lin & al_wrap((1 << (base & 63)))) == 0) ||
            km.contains_key(k)) {
            xa_be_a64_lh_assign(tail(cands), def_m, h_lin, busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, r, lim, km, pins)
        } else {
            let fr = xa_be_a64_lh_find_free(r, busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p);
            if (fr < 0) {
                cons(km, reverse(pins))
            } else {
                xa_be_a64_lh_assign(tail(cands), def_m, h_lin, (busy_m | al_wrap((1 << (fr & 63)))), tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, al_wrap((fr + 1)), al_wrap((lim - 1)), map_put(km, k, fr), cons(vec![op, fr, base, disp], pins))
            }
        }
    }
}

/// Find next free caller-saved GPR `r in [r0..15]` not in `busy-m` and proven dead at loop fallthrough `tail`.
// local
fn xa_be_a64_lh_find_free(r: i64, busy_m: i64, tail_2: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    if (r >= 16) {
        -1
    } else if (((busy_m & al_wrap((1 << (r & 63)))) == 0) &&
        (tail_2.is_none() ||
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
        r
    } else {
        xa_be_a64_lh_find_free(al_wrap((r + 1)), busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
    }
}

/// Rewrite loop slice `v[i..be]` replacing hoisted `(add-i/sub-i 16 base disp); (ldr/str-r* rt 16 rm sbit)` in `pos-m` with `xT`.
// local
fn xa_be_a64_lh_rw_slice(v: Val, i: i64, be: i64, km: Val, pos_m: Val, acc: Val) -> Val {
    if (i > be) {
        acc
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if (pos_m.contains_key(i) && (i < be)) {
            let k = concat((if al_eq(op, sym("add-i")) { "+" } else { "-" }), concat((nth(2, ins)).to_string(), concat(":", (nth(3, ins)).to_string())));
            let nx = al_vec_ref(v, al_wrap((i + 1)));
            if km.contains_key(k) {
                xa_be_a64_lh_rw_slice(v, al_wrap((i + 2)), be, km, pos_m, cons(vec![head(nx), nth(1, nx), km.get(k), nth(3, nx), nth(4, nx)], acc))
            } else {
                xa_be_a64_lh_rw_slice(v, al_wrap((i + 1)), be, km, pos_m, cons(ins, acc))
            }
        } else {
            xa_be_a64_lh_rw_slice(v, al_wrap((i + 1)), be, km, pos_m, cons(ins, acc))
        }
    }
}

/// Record verified candidate instruction indices into a fast lookup map.
// local
fn xa_be_a64_lh_pos_map(cands: Val, m: Val) -> Val {
    if cands.is_none() {
        m
    } else {
        xa_be_a64_lh_pos_map(tail(cands), map_put(m, nth(0, head(cands)), true))
    }
}

/// Build tail instruction list `v[i..e)` for exact fallthrough liveness checks (`e - i >= 34` when not at end of function).
pub fn xa_be_a64_lh_vec_tail(v: Val, i: i64, e: i64, acc: Val) -> Val {
    if (i >= e) {
        reverse(acc)
    } else {
        xa_be_a64_lh_vec_tail(v, al_wrap((i + 1)), e, cons(al_vec_ref(v, i), acc))
    }
}

/// Walk AArch64 IR vector `v`, hoisting loop-invariant `add/sub x16, base, #disp` out of call-free single-entry loops.
// local
fn xa_be_a64_lh_walk(v: Val, i: i64, n: i64, lpos: Val, jcnt: Val, jsrc: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        if al_truthy(&(chg)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if (al_eq(op, sym("lbl")) &&
            (i > 0) &&
            jcnt.contains_key(head(tail(ins))) &&
            (!(al_truthy(&({
                let __xar_case_k = head(al_vec_ref(v, al_wrap((i - 1))));
                if __xar_case_k == sym("b") || __xar_case_k == sym("b-far") || __xar_case_k == sym("ret") || __xar_case_k == sym("br") || __xar_case_k == sym("brk") {
                    true
                } else {
                    None
                }
            }))))) {
            let lbl = head(tail(ins));
            let be = xa_be_a64_lh_last_be(v, al_wrap((i + 1)), n, lbl, -1);
            let sc = if (be > i) {
                xa_be_a64_lh_scan_loop(v, i, i, be, n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, 0, 0, 0, HashMap::new(), None, None)
            } else {
                None
            };
            if sc.is_none() {
                xa_be_a64_lh_walk(v, al_wrap((i + 1)), n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, cons(ins, acc), chg)
            } else {
                let def_m = nth(0, sc);
                let tch_m = nth(1, sc);
                let ex_m = nth(2, sc);
                let cands = nth(3, sc);
                let h_lin = xa_be_a64_lh_live_at(lbl, lbl_m, lin_m);
                let busy_m = (h_lin | (tch_m | ex_m));
                let ft_p = (!(al_eq(head(al_vec_ref(v, be)), sym("b"))));
                let tail_2 = if (al_truthy(&(ft_p)) && (al_wrap((be + 1)) < n)) {
                    xa_be_a64_lh_vec_tail(v, al_wrap((be + 1)), (if (al_wrap((be + 36)) < n) { al_wrap((be + 36)) } else { n }), None)
                } else {
                    None
                };
                let as_ = xa_be_a64_lh_assign(reverse(cands), def_m, h_lin, busy_m, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, 0, 4, HashMap::new(), None);
                let km = head(as_);
                let pins = tail(as_);
                if pins.is_none() {
                    xa_be_a64_lh_walk(v, al_wrap((i + 1)), n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, cons(ins, acc), chg)
                } else {
                    let acc1 = xa_rev_prepend(pins, acc);
                    let acc2 = xa_be_a64_lh_rw_slice(v, i, be, km, xa_be_a64_lh_pos_map(cands, HashMap::new()), acc1);
                    xa_be_a64_lh_walk(v, al_wrap((be + 1)), n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, acc2, true)
                }
            }
        } else {
            xa_be_a64_lh_walk(v, al_wrap((i + 1)), n, lpos, jcnt, jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, cons(ins, acc), chg)
        }
    }
}

/// Hoist loop-invariant `(add-i/sub-i 16 base disp)` out of call-free single-entry AArch64 loops into dead caller-saved GPRs.
pub fn xa_be_a64_pp_hoist_base_off(ir: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let v = xa_air_list_to_vec(ir);
    let n = v.len();
    if (n < 6) {
        ir
    } else {
        let ix = xa_be_a64_lh_index(v, 0, n, HashMap::new(), HashMap::new());
        let jsrc = xa_be_a64_cd_jsrc(v, 0, n, HashMap::new());
        let rw = xa_be_a64_lh_walk(v, 0, n, head(ix), tail(ix), jsrc, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, None, None);
        if rw.is_none() {
            ir
        } else {
            rw
        }
    }
}

/// True when `tgt` is a fatal non-returning exit trap (never returns or triggers GC recovery in caller).
pub fn xa_be_a64_ab_trap_p(tgt: Val) -> Val {
    (
        stringp(tgt) &&
        (
            (tgt == "rt_prim_oob") ||
            (
                (tgt == "rt_prim_oob_val") ||
                (
                    (tgt == "rt_div_zero") ||
                    (
                        (tgt == "rt_fx_ovf") ||
                        (
                            (tgt == "rt_err_i64raw_ovf") ||
                            (
                                (tgt == "rt_err_type") ||
                                (
                                    (tgt == "rt_err_pair") ||
                                    (
                                        (tgt == "rt_err_not_num") ||
                                        (
                                            (tgt == "rt_err_i64_val") ||
                                            (
                                                (tgt == "rt_err_arity") ||
                                                (
                                                    (tgt == "rt_sb_stack_err") ||
                                                    ((tgt == "rt_sb_cap_err") || ((tgt == "rt_sandbox_fuel_err") || (tgt == "rt_gc_oom")))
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
}

/// Scan call-free function `v[0..n)` for `(add-i/sub-i 16 base disp); (ldr/str-r* ... 16 ...)` on incoming arg `base < 8`.
/// Returns `(list tch-m first-def-m last-use-m cnt-m pos-m cands)` or nil if any non-trap call/indirect-branch exists.
// local
fn xa_be_a64_ab_scan(v: Val, i: i64, n: i64, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val, tch_m: i64, fdef: Val, luse: Val, cnt_m: Val, pos_m: Val, cands: Val) -> Val {
    if (i >= n) {
        if pairp(cands) {
            vec![tch_m, fdef, luse, cnt_m, pos_m, cands]
        } else {
            None
        }
    } else {
        let ins = al_vec_ref(v, i);
        let op = head(ins);
        if (al_eq(op, sym("blr")) ||
            al_eq(op, sym("svc")) ||
            al_eq(op, sym("br")) ||
            (al_eq(op, sym("bl")) && (!al_truthy(&(xa_be_a64_ab_trap_p(head(tail(ins)))))))) {
            None
        } else {
            let ud = xa_be_a64_peep_live_ud(ins, 0, 0, None);
            let u = (ud & 536870911);
            let d0 = (ud >> 29);
            let d = if (al_eq(op, sym("movk")) && (nth(1, ins) < 29)) {
                (d0 | al_wrap((1 << (nth(1, ins) & 63))))
            } else {
                d0
            };
            if (ud == 536870911) {
                None
            } else {
                let tm1 = (tch_m | (u | d));
                let fd1 = xa_be_a64_ab_rec_fdef(0, d, i, fdef);
                let hit = if (al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) {
                    if (nth(1, ins) == 16) {
                        if (nth(2, ins) >= 0) {
                            if (nth(2, ins) < 8) {
                                if (al_wrap((i + 1)) < n) {
                                    if al_truthy(&({
                                            let nx = al_vec_ref(v, al_wrap((i + 1)));
                                            if al_truthy(&(xa_be_a64_lh_regoff_op_p(head(nx)))) {
                                                (
                                                    (nth(2, nx) == 16) &&
                                                    (
                                                        (!(nth(3, nx) == 16)) &&
                                                        ((!al_truthy(&(xa_be_a64_lh_regoff_st_p(head(nx))))) || (!(nth(1, nx) == 16)))
                                                    )
                                                )
                                            } else {
                                                None
                                            }
                                        })) {
                                        {
                                            let p2 = al_wrap((i + 2));
                                            let e2 = (if (al_wrap((p2 + 130)) < n) { al_wrap((p2 + 130)) } else { n });
                                            let t16 = xa_be_a64_lh_vec_tail(v, p2, e2, None);
                                            xa_be_a64_pp_dead_after_p(
                                                16,
                                                t16,
                                                lbl_m,
                                                lin_m,
                                                call_use_m,
                                                single_ret_p,
                                                single_ret_p,
                                                raw_mv_p,
                                                128
                                            )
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
                let k = if al_truthy(&(hit)) {
                    concat((if al_eq(op, sym("add-i")) { "+" } else { "-" }), concat((nth(2, ins)).to_string(), concat(":", (nth(3, ins)).to_string())))
                } else {
                    None
                };
                let lu1 = (if al_truthy(&(hit)) { map_put(luse, nth(2, ins), i) } else { luse });
                let cm1 = if al_truthy(&(hit)) {
                    map_put(cnt_m, k, al_wrap(((if cnt_m.contains_key(k) { cnt_m.get(k) } else { 0 }) + 1)))
                } else {
                    cnt_m
                };
                let pm1 = (if al_truthy(&(hit)) { map_put(pos_m, i, k) } else { pos_m });
                let c1 = if (al_truthy(&(hit)) && (cm1.get(k) == 2)) {
                    cons(vec![k, op, nth(2, ins), nth(3, ins)], cands)
                } else {
                    cands
                };
                xa_be_a64_ab_scan(v, al_wrap((i + 1)), n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, tm1, fd1, lu1, cm1, pm1, c1)
            }
        }
    }
}

/// Record first write index `i` for every arg register `0..7` present in def-mask `d`.
// local
fn xa_be_a64_ab_rec_fdef(r: i64, d: i64, i: i64, fdef: Val) -> Val {
    if (r >= 8) {
        fdef
    } else if ((!((d & al_wrap((1 << (r & 63)))) == 0)) && (!fdef.contains_key(r))) {
        xa_be_a64_ab_rec_fdef(al_wrap((r + 1)), d, i, map_put(fdef, r, i))
    } else {
        xa_be_a64_ab_rec_fdef(al_wrap((r + 1)), d, i, fdef)
    }
}

/// True when no branch at index `>= cut` in `v[cut..n)` targets any label at index `< cut`.
// local
fn xa_be_a64_ab_no_backedge_p(v: Val, i: i64, n: i64, cut: i64, lpos: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let tgt = xa_be_a64_lh_jmp_tgt(al_vec_ref(v, i));
        if ((!tgt.is_none()) && lpos.contains_key(tgt) && (lpos.get(tgt) < cut)) {
            None
        } else {
            xa_be_a64_ab_no_backedge_p(v, al_wrap((i + 1)), n, cut, lpos)
        }
    }
}

/// Insertion index right after entry label (and optional 3-insn stack-check prologue), only for frameless entries.
// local
fn xa_be_a64_ab_ins_pos(v: Val, n: i64) -> Val {
    let p = (if ((n >= 5) &&
        al_eq(head(v[0]), sym("lbl")) &&
        al_eq(head(v[1]), sym("ldr-x")) &&
        (nth(1, v[1]) == 16) &&
        (nth(2, v[1]) == 28) &&
        al_eq(head(v[2]), sym("cmp-sp")) &&
        al_eq(head(v[3]), sym("bcond"))) { 4 } else { (if ((n >= 2) && al_eq(head(v[0]), sym("lbl"))) { 1 } else { -1 }) });
    if ((p >= 0) &&
        (!(al_eq(head(al_vec_ref(v, p)), sym("stp-pre")))) &&
        (!(al_eq(head(al_vec_ref(v, p)), sym("sub-i"))))) {
        p
    } else {
        -1
    }
}

/// Assign free AAPCS64 temporary GPRs `x9..x15` to repeated unmodified arg-base pairs `(op base disp)`.
// local
fn xa_be_a64_ab_assign(cands: Val, tch_m: i64, fdef: Val, luse: Val, v: Val, n: i64, lpos: Val, r: i64, km: Val, pins: Val) -> Val {
    if (cands.is_none() || (r >= 16)) {
        cons(km, reverse(pins))
    } else if (!((tch_m & al_wrap((1 << (r & 63)))) == 0)) {
        xa_be_a64_ab_assign(cands, tch_m, fdef, luse, v, n, lpos, al_wrap((r + 1)), km, pins)
    } else {
        let c = head(cands);
        let k = nth(0, c);
        let op = nth(1, c);
        let base = nth(2, c);
        let disp = nth(3, c);
        let fd = (if fdef.contains_key(base) { fdef.get(base) } else { n });
        let lu = (if luse.contains_key(base) { luse.get(base) } else { -1 });
        let ok = if (fd > lu) {
            (if (fd >= n) { true } else { xa_be_a64_ab_no_backedge_p(v, fd, n, fd, lpos) })
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            xa_be_a64_ab_assign(tail(cands), tch_m, fdef, luse, v, n, lpos, r, km, pins)
        } else {
            xa_be_a64_ab_assign(tail(cands), (tch_m | al_wrap((1 << (r & 63)))), fdef, luse, v, n, lpos, al_wrap((r + 1)), map_put(km, k, r), cons(vec![op, r, base, disp], pins))
        }
    }
}

/// Emit rewritten call-free function `v[0..n)` inserting hoisted `pins` at `ins-pos` and replacing `pos-m` uses.
// local
fn xa_be_a64_ab_emit(v: Val, i: i64, n: i64, ins_pos: i64, pins: Val, km: Val, pos_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let a0 = (if (i == ins_pos) { xa_rev_prepend(pins, acc) } else { acc });
        if (pos_m.contains_key(i) && km.contains_key(pos_m.get(i)) && (al_wrap((i + 1)) < n)) {
            let nx = al_vec_ref(v, al_wrap((i + 1)));
            let rt = km.get(pos_m.get(i));
            xa_be_a64_ab_emit(v, al_wrap((i + 2)), n, ins_pos, pins, km, pos_m, cons(vec![head(nx), nth(1, nx), rt, nth(3, nx), nth(4, nx)], a0))
        } else {
            xa_be_a64_ab_emit(v, al_wrap((i + 1)), n, ins_pos, pins, km, pos_m, cons(al_vec_ref(v, i), a0))
        }
    }
}

/// Hoist repeated `add/sub x16, arg, #disp` in frameless call-free functions into unused caller-saved `x9..x15` (100% veneer-safe).
pub fn xa_be_a64_pp_hoist_arg_base(ir: Val, lbl_m: Val, lin_m: Val, call_use_m: Val, single_ret_p: Val, raw_mv_p: Val) -> Val {
    let v = xa_air_list_to_vec(ir);
    let n = v.len();
    let ipos = xa_be_a64_ab_ins_pos(v, n);
    if ((n < 8) || (ipos < 0)) {
        ir
    } else {
        let sc = xa_be_a64_ab_scan(v, 0, n, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p, 0, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None);
        if sc.is_none() {
            ir
        } else {
            let ix = xa_be_a64_lh_index(v, 0, n, HashMap::new(), HashMap::new());
            let as_ = xa_be_a64_ab_assign(reverse(nth(5, sc)), nth(0, sc), nth(1, sc), nth(2, sc), v, n, head(ix), 9, HashMap::new(), None);
            let km = head(as_);
            let pins = tail(as_);
            if pins.is_none() {
                ir
            } else {
                xa_be_a64_ab_emit(v, 0, n, ipos, pins, km, nth(4, sc), None)
            }
        }
    }
}

/// Unit selftest covering positive and hostile-negative IR cases for gap-1 pairing, CFG avail-CSE, FP reload forwarding,
/// the cset-gap fold (never drops a `cset` a `csel` still reads), `br` liveness (unknown jump-table successors), and
/// loop base hoisting (never across a cold call path that re-enters the loop through an unconditional `b`).
pub fn xa_be_a64_opt_trackb_selftest() -> Val {
    let g1_ok = xa_be_a64_pair_gap1_store(vec![
        vec![sym("stur-x"), 16, 0, 8],
        vec![sym("movz"), 16, 9, 0],
        vec![sym("stur-x"), 16, 0, 16],
        vec![sym("ret")]
    ], true);
    let g1_live16 = xa_be_a64_pair_gap1_store(vec![
        vec![sym("stur-x"), 16, 0, 8],
        vec![sym("movz"), 16, 9, 0],
        vec![sym("stur-x"), 16, 0, 16],
        vec![sym("add-r"), 0, 0, 16],
        vec![sym("ret")]
    ], true);
    let g1_live17 = xa_be_a64_pair_gap1_store(vec![
        vec![sym("stur-x"), 16, 0, 8],
        vec![sym("movz"), 16, 9, 0],
        vec![sym("stur-x"), 16, 0, 16],
        vec![sym("add-r"), 0, 0, 17],
        vec![sym("ret")]
    ], None);
    let g1_tls = xa_be_a64_pair_gap1_store(vec![
        vec![sym("str-x"), 16, 28, 216],
        vec![sym("ldr-x"), 16, 29, 0],
        vec![sym("str-x"), 16, 28, 224],
        vec![sym("ret")]
    ], true);
    let g1_ldp = xa_be_a64_pair_gap1_store(vec![
        vec![sym("stur-x"), 24, 29, -72],
        vec![sym("ldp-off"), 24, 25, 29, -14],
        vec![sym("stur-x"), 23, 29, -80],
        vec![sym("ret")]
    ], true);
    let g1_ldp_haz = xa_be_a64_pair_gap1_store(vec![
        vec![sym("stur-x"), 24, 29, -72],
        vec![sym("ldp-off"), 23, 25, 29, -14],
        vec![sym("stur-x"), 23, 29, -80],
        vec![sym("ret")]
    ], true);
    let cse_diam = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("add-i"), 8, 0, 11],
        vec![sym("ldrsw-rx"), 3, 8, 1, 1],
        vec![sym("cmp-r"), 2, 4],
        vec![sym("bcond"), "hs", ".Lc"],
        vec![sym("lbl"), ".Lj"],
        vec![sym("add-i"), 8, 0, 11],
        vec![sym("ldrsw-rx"), 5, 8, 2, 1],
        vec![sym("mov-rr"), 0, 5],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lc"],
        vec![sym("add-r"), 2, 2, 4],
        vec![sym("cmp-r"), 2, 4],
        vec![sym("bcond"), "lo", ".Lj"],
        vec![sym("brk"), 0]
    ]);
    let cse_x16_lbl = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldrsw-rx"), 3, 16, 1, 1],
        vec![sym("cmp-r"), 2, 4],
        vec![sym("bcond"), "hs", ".Lc"],
        vec![sym("lbl"), ".Lj"],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldrsw-rx"), 5, 16, 2, 1],
        vec![sym("mov-rr"), 0, 5],
        vec![sym("ret")],
        vec![sym("lbl"), ".Lc"],
        vec![sym("add-r"), 2, 2, 4],
        vec![sym("cmp-r"), 2, 4],
        vec![sym("bcond"), "lo", ".Lj"],
        vec![sym("brk"), 0]
    ]);
    let cse_loop = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("sbfm"), 4, 3, 0, 31],
        vec![sym("cmn-i"), 4, 1],
        vec![sym("bcond"), "ne", ".Le"],
        vec![sym("lbl"), ".Lh"],
        vec![sym("sbfm"), 4, 3, 0, 31],
        vec![sym("cmn-i"), 4, 1],
        vec![sym("bcond"), "ne", ".Le"],
        vec![sym("ldur-x"), 3, 0, 3],
        vec![sym("b"), ".Lh"],
        vec![sym("lbl"), ".Le"],
        vec![sym("mov-rr"), 0, 4],
        vec![sym("ret")]
    ]);
    let cse_bm = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("orr-bm"), 4, 31, 61, 31],
        vec![sym("and-r"), 5, 2, 4],
        vec![sym("and-r"), 6, 3, 4],
        vec![sym("add-r"), 0, 5, 6],
        vec![sym("ret")]
    ]);
    let cse_br = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("br"), 1],
        vec![sym("lbl"), ".Lj"],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ret")]
    ]);
    let cse_adr = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("adr-lbl"), 16, 10],
        vec![sym("movz"), 19, 42, 0],
        vec![sym("bl"), "rt_b_error"],
        vec![sym("movz"), 19, 7, 0],
        vec![sym("b"), 10],
        vec![sym("lbl"), 10],
        vec![sym("movz"), 19, 7, 0],
        vec![sym("mov-rr"), 0, 19],
        vec![sym("ret")]
    ]);
    let fp_ok = xa_be_a64_pp_fwd_fp_reloads(vec![
        vec![sym("lbl"), "f"],
        vec![sym("stur-x"), 1, 29, -24],
        vec![sym("cmp-i"), 2, 0],
        vec![sym("bcond"), "eq", ".Le"],
        vec![sym("ldur-x"), 1, 29, -24],
        vec![sym("lbl"), ".Le"],
        vec![sym("ret")]
    ], -64);
    let fp_alloca = xa_be_a64_pp_fwd_fp_reloads(vec![
        vec![sym("lbl"), "f"],
        vec![sym("stur-x"), 1, 29, -80],
        vec![sym("str-x"), 2, 0, 0],
        vec![sym("ldur-x"), 1, 29, -80],
        vec![sym("ret")]
    ], -64);
    let fp_call = xa_be_a64_pp_fwd_fp_reloads(vec![
        vec![sym("lbl"), "f"],
        vec![sym("stur-x"), 1, 29, -24],
        vec![sym("bl"), "rt_gc_run"],
        vec![sym("ldur-x"), 1, 29, -24],
        vec![sym("ret")]
    ], -64);
    let fp_movk = xa_be_a64_pp_fwd_fp_reloads(vec![
        vec![sym("lbl"), "f"],
        vec![sym("stur-x"), 1, 29, -24],
        vec![sym("movk"), 1, 4660, 16],
        vec![sym("ldur-x"), 1, 29, -24],
        vec![sym("ret")]
    ], -64);
    let fp_strrx = xa_be_a64_pp_fwd_fp_reloads(vec![
        vec![sym("lbl"), "f"],
        vec![sym("stur-x"), 1, 29, -24],
        vec![sym("str-rx"), 2, 29, 3, 0],
        vec![sym("ldur-x"), 1, 29, -24],
        vec![sym("ret")]
    ], -64);
    let cse_unk = xa_be_a64_pp_val_cse(vec![
        vec![sym("lbl"), "f"],
        vec![sym("movz"), 4, 7, 0],
        vec![sym("unknown-a64-op"), 4, 5],
        vec![sym("movz"), 4, 7, 0],
        vec![sym("ret")]
    ]);
    let cg_ok = xa_be_a64_pp_try_cset_gap(vec![sym("cset"), 2, "lt"], vec![
        vec![sym("movz"), 3, 5, 0],
        vec![sym("cmp-i"), 2, 0],
        vec![sym("csel"), 0, 4, 3, "ne"],
        vec![sym("ret")]
    ], HashMap::new(), HashMap::new(), HashMap::new(), None, true, None);
    let cg_reads_r = xa_be_a64_pp_try_cset_gap(vec![sym("cset"), 2, "lt"], vec![
        vec![sym("movz"), 3, 5, 0],
        vec![sym("cmp-i"), 2, 0],
        vec![sym("csel"), 0, 2, 3, "ne"],
        vec![sym("ret")]
    ], HashMap::new(), HashMap::new(), HashMap::new(), None, true, None);
    let dead_br = xa_be_a64_pp_dead_after_p(
        3,
        vec![vec![sym("br"), 16], vec![sym("lbl"), 1], vec![sym("movz"), 3, 0, 0], vec![sym("ret")]],
        HashMap::new(),
        HashMap::new(),
        None,
        true,
        true,
        None,
        16
    );
    let hb_reent = xa_be_a64_lh_selftest_run(vec![
        vec![sym("lbl"), "f"],
        vec![sym("ldur-x"), 5, 0, 3],
        vec![sym("cmp-r"), 1, 2],
        vec![sym("bcond"), "ge", 92],
        vec![sym("lbl"), 91],
        vec![sym("cmp-r"), 1, 5],
        vec![sym("bcond"), "cs", 96],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 6, 16, 1, 0],
        vec![sym("tst-bm"), 6, 0, 2],
        vec![sym("bcond"), "ne", 96],
        vec![sym("lbl"), 97],
        vec![sym("add-r"), 3, 3, 6],
        vec![sym("add-i"), 1, 1, 8],
        vec![sym("cmp-r"), 1, 2],
        vec![sym("bcond"), "lt", 91],
        vec![sym("b"), 92],
        vec![sym("lbl"), 92],
        vec![sym("mov-rr"), 0, 3],
        vec![sym("ret")],
        vec![sym("lbl"), 96],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("bl"), "rt_b_at"],
        vec![sym("mov-rr"), 6, 0],
        vec![sym("ldp-post"), 29, 30, 31, 2],
        vec![sym("b"), 97]
    ]);
    let hb_movk = xa_be_a64_lh_selftest_run(vec![
        vec![sym("lbl"), "f"],
        vec![sym("cmp-r"), 2, 3],
        vec![sym("bcond"), "ge", 92],
        vec![sym("lbl"), 91],
        vec![sym("add-i"), 16, 1, 11],
        vec![sym("ldr-rx"), 6, 16, 2, 0],
        vec![sym("add-r"), 4, 4, 6],
        vec![sym("movk"), 1, 4660, 16],
        vec![sym("add-i"), 2, 2, 8],
        vec![sym("cmp-r"), 2, 3],
        vec![sym("bcond"), "lt", 91],
        vec![sym("b"), 92],
        vec![sym("lbl"), 92],
        vec![sym("mov-rr"), 0, 4],
        vec![sym("ret")]
    ]);
    let hb_trap = xa_be_a64_lh_selftest_run(vec![
        vec![sym("lbl"), "f"],
        vec![sym("ldur-x"), 5, 0, 3],
        vec![sym("cmp-r"), 1, 2],
        vec![sym("bcond"), "ge", 92],
        vec![sym("lbl"), 91],
        vec![sym("cmp-r"), 1, 5],
        vec![sym("bcond"), "cs", 96],
        vec![sym("add-i"), 16, 0, 11],
        vec![sym("ldr-rx"), 6, 16, 1, 0],
        vec![sym("add-r"), 3, 3, 6],
        vec![sym("add-i"), 1, 1, 8],
        vec![sym("cmp-r"), 1, 2],
        vec![sym("bcond"), "lt", 91],
        vec![sym("b"), 92],
        vec![sym("lbl"), 92],
        vec![sym("mov-rr"), 0, 3],
        vec![sym("ret")],
        vec![sym("lbl"), 96],
        vec![sym("stp-pre"), 29, 30, 31, -2],
        vec![sym("mov-rr"), 29, 31],
        vec![sym("bl"), "rt_prim_oob"],
        vec![sym("brk"), 0]
    ]);
    if (tail(g1_ok) == vec![vec![sym("movz"), 17, 9, 0], vec![sym("stp-off"), 16, 17, 0, 1]]) {
        if g1_live16.is_none() {
            if g1_live17.is_none() {
                if g1_tls.is_none() {
                    if (tail(g1_ldp) == vec![vec![sym("stp-off"), 23, 24, 29, -10], vec![sym("ldp-off"), 24, 25, 29, -14]]) {
                        if g1_ldp_haz.is_none() {
                            if (xa_list_len(cse_diam) == 14) {
                                if (xa_list_len(cse_x16_lbl) == 15) {
                                    if (xa_list_len(cse_loop) == 13) {
                                        if (cse_bm == vec![
                                                vec![sym("lbl"), "f"],
                                                vec![sym("orr-bm"), 4, 31, 61, 31],
                                                vec![sym("and-bm"), 5, 2, 61, 31],
                                                vec![sym("and-bm"), 6, 3, 61, 31],
                                                vec![sym("add-r"), 0, 5, 6],
                                                vec![sym("ret")]
                                            ]) {
                                            if (xa_list_len(cse_br) == 6) {
                                                if (xa_list_len(cse_adr) == 10) {
                                                    if (fp_ok == vec![
                                                            vec![sym("lbl"), "f"],
                                                            vec![sym("stur-x"), 1, 29, -24],
                                                            vec![sym("cmp-i"), 2, 0],
                                                            vec![sym("bcond"), "eq", ".Le"],
                                                            vec![sym("lbl"), ".Le"],
                                                            vec![sym("ret")]
                                                        ]) {
                                                        if (xa_list_len(fp_alloca) == 5) {
                                                            if (xa_list_len(fp_call) == 5) {
                                                                if (xa_list_len(fp_movk) == 5) {
                                                                    if (xa_list_len(fp_strrx) == 5) {
                                                                        if (xa_list_len(cse_unk) == 5) {
                                                                            if (!cg_ok.is_none()) {
                                                                                if cg_reads_r.is_none() {
                                                                                    if dead_br.is_none() {
                                                                                        if hb_reent.is_none() {
                                                                                            if hb_movk.is_none() {
                                                                                                (if (!hb_trap.is_none()) { xa_be_a64_wave2_selftest() } else { None })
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

/// Selftest helper: run `xa-be-a64-pp-hoist-base-off` on `ir` with fresh liveness, returning the rewrite or nil if unchanged.
// local
fn xa_be_a64_lh_selftest_run(ir: Val) -> Val {
    let sp = xa_be_a64_peep_split_blks_ex(
        ir,
        0,
        None,
        None,
        None,
        0,
        0,
        477630463,
        477626369,
        None,
        None,
        None,
        HashMap::new(),
        None
    );
    let lin = xa_be_a64_peep_live_solve(nth(0, sp), nth(1, sp), HashMap::new(), 477626369, None, 8);
    let rw = xa_be_a64_pp_hoist_base_off(ir, nth(1, sp), lin, None, None, None);
    if al_eq(rw, ir) {
        None
    } else {
        rw
    }
}

/// Fold paired `movz`/`movn` constants (`a`, `b` differing by `-a`, `~a`, or `a+1`) + `csel` into `csneg`/`csinv`/`csinc`, or nil.
// local
fn xa_be_a64_peep_fold_csel_imm_op(ins: Val, o0: Val, csel: Val) -> Val {
    let op0 = head(ins);
    let op1 = head(o0);
    let a = nth(1, ins);
    let v = nth(2, ins);
    let sh0 = nth(3, ins);
    let b = nth(1, o0);
    let v2 = nth(2, o0);
    let sh1 = nth(3, o0);
    let dst = nth(1, csel);
    let r1 = nth(2, csel);
    let r2 = nth(3, csel);
    let cc = nth(4, csel);
    if (!((a >= 0) &&
        (a <= 25) &&
        (b >= 0) &&
        (b <= 25) &&
        (!(a == b)) &&
        (sh0 == 0) &&
        (sh1 == 0) &&
        (xa_be_a64_cc_code(cc) < 14))) {
        None
    } else {
        let cop = (if (al_eq(op0, sym("movz")) && al_eq(op1, sym("movn")) && (v > 0) && (v2 == al_wrap((v - 1)))) { sym("csneg") } else { (if (al_eq(op0, sym("movz")) && al_eq(op1, sym("movn")) && (v2 == v)) { sym("csinv") } else { (if (al_eq(op0, sym("movz")) && al_eq(op1, sym("movz")) && (v2 == al_wrap((v + 1)))) { sym("csinc") } else { (if (al_eq(op0, sym("movn")) && al_eq(op1, sym("movz")) && (v2 == al_wrap((v + 1)))) { sym("csneg") } else { (if (al_eq(op0, sym("movn")) && al_eq(op1, sym("movz")) && (v2 == v)) { sym("csinv") } else { (if (al_eq(op0, sym("movn")) && al_eq(op1, sym("movn")) && (v > 0) && (v2 == al_wrap((v - 1)))) { sym("csinc") } else { None }) }) }) }) }) });
        if cop.is_none() {
            None
        } else if ((r1 == a) && (r2 == b)) {
            vec![cop, dst, a, a, cc]
        } else if ((r1 == b) && (r2 == a)) {
            vec![cop, dst, a, a, xa_be_a64_invert_cc(cc)]
        } else {
            None
        }
    }
}

/// Fold 3/4-insn `neg-r`/`mvn-r`/`add-i 1` + pure `cmp` + `csel` and paired `movz`/`movn` + `[pure cmp]` + `csel` into `csneg`/`csinv`/`csinc`.
pub fn xa_be_a64_peep_fold_csel_fuse3(ins: Val, out: Val, lout: Val) -> Val {
    let op = head(ins);
    let o0 = head(out);
    let o1 = head(tail(out));
    let tail_out = tail(tail(out));
    let tail_lout = tail(tail(lout));
    let laft = head(tail(lout));
    if (al_eq(op, sym("neg-r")) || al_eq(op, sym("mvn-r")) || al_eq(op, sym("add-i"))) {
        let d = nth(1, ins);
        if ((d >= 0) &&
            (d <= 25) &&
            al_truthy(&(xa_be_a64_peep_pure_cmp_p(head(o0)))) &&
            al_eq(head(o1), sym("csel")) &&
            ((xa_be_a64_peep_live_ud(o0, 0, 0, None) & xa_be_a64_peep_gbit(d)) == 0) &&
            ((nth(1, o1) == d) || ((laft & xa_be_a64_peep_gbit(d)) == 0))) {
            let fused = xa_be_a64_peep_fold_csel_op(ins, o1);
            if fused.is_none() {
                None
            } else {
                vec![sym("cselcmp"), o0, fused, tail_out, tail_lout, laft]
            }
        } else {
            None
        }
    } else if ((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
        (al_eq(head(o0), sym("movz")) || al_eq(head(o0), sym("movn")))) {
        let b = nth(1, o0);
        if ((b >= 0) &&
            (b <= 25) &&
            al_eq(head(o1), sym("csel")) &&
            ((nth(1, o1) == b) || ((laft & xa_be_a64_peep_gbit(b)) == 0))) {
            let fused = xa_be_a64_peep_fold_csel_imm_op(ins, o0, o1);
            if fused.is_none() {
                None
            } else {
                vec![sym("cselimm"), ins, fused, tail_out, tail_lout, laft]
            }
        } else if ((b >= 0) &&
            (b <= 25) &&
            al_truthy(&(xa_be_a64_peep_pure_cmp_p(head(o1)))) &&
            pairp(tail_out) &&
            al_eq(head(head(tail_out)), sym("csel")) &&
            ((xa_be_a64_peep_live_ud(o1, 0, 0, None) & xa_be_a64_peep_gbit(b)) == 0) &&
            al_truthy(&({
                let o2 = head(tail_out);
                let l_aft2 = head(tail_lout);
                ((nth(1, o2) == b) || ((l_aft2 & xa_be_a64_peep_gbit(b)) == 0))
            }))) {
            let o2 = head(tail_out);
            let fused = xa_be_a64_peep_fold_csel_imm_op(ins, o0, o2);
            if fused.is_none() {
                None
            } else {
                let l_aft2 = head(tail_lout);
                let ud2 = xa_be_a64_peep_live_ud(fused, 0, 0, None);
                let l_bef2 = ((l_aft2 & (536870911 ^ (ud2 >> 29))) | (ud2 & 536870911));
                vec![sym("cselimm4"), ins, o1, cons(fused, tail(tail_out)), tail_lout, l_bef2]
            }
        } else {
            None
        }
    } else {
        None
    }
}

