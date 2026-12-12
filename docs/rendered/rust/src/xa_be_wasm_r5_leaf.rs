// [Alien pure view (rust) | 103 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Emit a 0xFD-prefixed SIMD128 memory instruction with (align, offset) memarg.
// local
fn xa_r5w_vmem(sub: Val, align: Val, off: Val, acc: Val) -> Val {
    xa_obj_wasm_uleb(off, xa_obj_wasm_uleb(align, xa_obj_wasm_simd(sub, acc)))
}

/// Emit v128.load align=0 offset=off.
// local
fn xa_r5w_vld(off: Val, acc: Val) -> Val {
    xa_r5w_vmem(0, 0, off, acc)
}

/// Emit v128.store align=0 offset=off.
// local
fn xa_r5w_vst(off: Val, acc: Val) -> Val {
    xa_r5w_vmem(11, 0, off, acc)
}

/// Emit v128.load32_zero align=0 offset=off (sub=92).
// local
fn xa_r5w_vld32z(off: Val, acc: Val) -> Val {
    xa_r5w_vmem(92, 0, off, acc)
}

/// Emit v128.load64_zero align=0 offset=off (sub=93).
// local
fn xa_r5w_vld64z(off: Val, acc: Val) -> Val {
    xa_r5w_vmem(93, 0, off, acc)
}

/// Emit v128.store16/32/64_lane (sub=89/90/91) align=0 offset=off lane=lane.
// local
fn xa_r5w_vst_lane(sub: Val, off: Val, lane: Val, acc: Val) -> Val {
    cons(lane, xa_r5w_vmem(sub, 0, off, acc))
}

/// Emit i8x16.shuffle (sub=13) with 16 lane bytes.
// local
fn xa_r5w_shuf(lanes: Val, acc: Val) -> Val {
    xa_obj_wasm_simd_bytes(13, lanes, acc)
}

/// Emit v128.const with 16 raw immediate bytes.
// local
fn xa_r5w_vconst(bs: Val, acc: Val) -> Val {
    xa_obj_wasm_simd_bytes(12, bs, acc)
}

/// Emit local.set dst (i32.wrap_i64 (local.get src)).
// local
fn xa_r5w_wrap(src: Val, dst: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, lget(src), op(167), lset(dst))
}

/// Emit local.set loc (i32.add (local.get loc) (i32.const imm)).
// local
fn xa_r5w_add32(loc: Val, imm: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, lget(loc), i32(imm), op(106), lset(loc))
}

/// Emit a list of n repeated valtype bytes onto acc.
// local
fn xa_r5w_rep(n: Val, vt: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_r5w_rep(al_wrap((n - 1)), vt, cons(vt, acc))
    }
}

/// Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of i32 local `vloc` to [dp=local 6].
/// Params/locals: 6=dp, 7=rp, 8=pp, 9=rb, 10=bpp, 11=done, vloc=pixel i32.
// local
fn xa_r5w_png_st_px(vloc: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(10),
        i32(4),
        op(70),
        if_(64),
        lget(6),
        lget(vloc),
        op(54),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        else_(),
        lget(6),
        lget(vloc),
        op(59),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(0),
        lget(10),
        i32(3),
        op(70),
        if_(64),
        lget(6),
        lget(vloc),
        i32(16),
        op(118),
        op(58),
        xa_obj_wasm_uleb(0),
        xa_obj_wasm_uleb(2),
        end(),
        end(),
        lget(6),
        lget(10),
        op(106),
        lset(6),
        lget(7),
        lget(10),
        op(106),
        lset(7),
        lget(8),
        lget(10),
        op(106),
        lset(8),
        lget(11),
        lget(10),
        op(106),
        ltee(11),
        i32(4),
        op(106),
        lget(9),
        op(77),
        xa_obj_wasm_br_if(0)
    )
}

/// Emit tight Wasm32 bpp=1 PNG unfilter loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, no pp load), Paeth (4).
/// Uses i32 locals: 5=flt, 6=dp, 7=rp, 8=pp, 9=rb, 11=done, 12=cnt, 22=a, 23=c, 24=b, 25=pa/min, 26=pb, 27=pc, 28=pr.
// local
fn xa_r5w_png_bpp1(acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(9),
        i32(0),
        op(74),
        if_(64),
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        lget(8),
        mem(45, 0, 0),
        op(106),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(5),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(22),
        i32(1),
        op(118),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(5),
        i32(4),
        op(70),
        if_(64),
        i32(0),
        lset(22),
        i32(0),
        lset(23),
        lget(9),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(8),
        mem(45, 0, 0),
        ltee(24),
        lget(23),
        op(107),
        ltee(25),
        lget(22),
        lget(23),
        op(107),
        ltee(26),
        op(106),
        lset(27),
        lget(25),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(25),
        op(107),
        lset(25),
        end(),
        lget(26),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(26),
        op(107),
        lset(26),
        end(),
        lget(27),
        i32(0),
        op(72),
        if_(64),
        i32(0),
        lget(27),
        op(107),
        lset(27),
        end(),
        lget(22),
        lset(28),
        lget(26),
        lget(25),
        op(72),
        if_(64),
        lget(26),
        lset(25),
        lget(24),
        lset(28),
        end(),
        lget(27),
        lget(25),
        op(72),
        if_(64),
        lget(23),
        lset(28),
        end(),
        lget(6),
        lget(28),
        lget(7),
        mem(45, 0, 0),
        op(106),
        i32(255),
        op(113),
        ltee(22),
        mem(58, 0, 0),
        lget(24),
        lset(23),
        xa_r5w_add32(6, 1),
        xa_r5w_add32(7, 1),
        xa_r5w_add32(8, 1),
        lget(12),
        i32(1),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        end(),
        end(),
        end(),
        end()
    )
}

/// Emit SIMD128 `rt_r5_png_unfilter_hw(fbm, dp, rp, pp, rb) -> done`.
/// Accelerates Up (16B/iter across all bpp), bpp=1 tight loops, and bpp in {2, 3, 4} SIMD loops.
// local
fn xa_r5w_png_unfilter_rec() -> Val {
    let body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 5),
        xa_r5w_wrap(1, 6),
        xa_r5w_wrap(2, 7),
        xa_r5w_wrap(3, 8),
        xa_r5w_wrap(4, 9),
        lget(5),
        i32(4),
        op(118),
        i32(15),
        op(113),
        lset(10),
        lget(5),
        i32(15),
        op(113),
        lset(5),
        i32(0),
        lset(11),
        lget(5),
        i32(2),
        op(70),
        if_(64),
        lget(9),
        i32(16),
        op(79),
        if_(64),
        lget(9),
        i32(-16),
        op(113),
        ltee(11),
        lset(12),
        xa_obj_wasm_loop(64),
        lget(6),
        lget(7),
        xa_r5w_vld(0),
        lget(8),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(6, 16),
        xa_r5w_add32(7, 16),
        xa_r5w_add32(8, 16),
        lget(12),
        i32(16),
        op(107),
        ltee(12),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(10),
        i32(1),
        op(70),
        if_(64),
        xa_r5w_png_bpp1(),
        else_(),
        lget(9),
        i32(4),
        op(79),
        lget(10),
        i32(2),
        op(70),
        lget(10),
        i32(3),
        op(70),
        op(114),
        lget(10),
        i32(4),
        op(70),
        op(114),
        op(113),
        if_(64),
        lget(5),
        i32(4),
        op(70),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(14),
        i32(255),
        xa_obj_wasm_simd(16),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(15),
        lget(8),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        lset(16),
        lget(16),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(17),
        lget(13),
        lget(14),
        xa_obj_wasm_simd(145),
        ltee(18),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(128),
        lset(19),
        lget(17),
        xa_obj_wasm_simd(128),
        lset(17),
        lget(18),
        xa_obj_wasm_simd(128),
        lset(18),
        lget(17),
        lget(18),
        xa_obj_wasm_simd(150),
        lget(19),
        xa_obj_wasm_simd(150),
        lset(20),
        lget(13),
        lget(16),
        lget(14),
        lget(18),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(17),
        lget(20),
        xa_obj_wasm_simd(45),
        xa_obj_wasm_simd(82),
        lget(15),
        xa_obj_wasm_simd(142),
        lget(21),
        xa_obj_wasm_simd(78),
        ltee(13),
        lget(13),
        xa_obj_wasm_simd(102),
        xa_obj_wasm_simd_bytes(27, vec![0]),
        lset(12),
        lget(16),
        lset(14),
        xa_r5w_png_st_px(12),
        end(),
        else_(),
        lget(5),
        i32(1),
        op(70),
        lget(5),
        i32(6),
        op(70),
        op(114),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(13),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, vec![0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end(),
        else_(),
        lget(5),
        i32(3),
        op(70),
        lget(5),
        i32(5),
        op(70),
        op(114),
        if_(64),
        i32(0),
        xa_obj_wasm_simd(17),
        ltee(13),
        lset(16),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(21),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(3),
        op(70),
        if_(64),
        lget(8),
        xa_r5w_vld32z(0),
        lset(16),
        end(),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(123),
        lget(13),
        lget(16),
        xa_obj_wasm_simd(81),
        lget(21),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        lget(7),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(13),
        xa_obj_wasm_simd_bytes(27, vec![0]),
        lset(12),
        xa_r5w_png_st_px(12),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        lget(11),
        op(173)
    );
    vec![
        "rt_r5_png_unfilter_hw",
        xa_r5w_rep(5, 126, None),
        vec![126],
        xa_r5w_rep(8, 127, xa_r5w_rep(9, 123, xa_r5w_rep(7, 127, None))),
        body
    ]
}

/// Emit SIMD128 VP8L serial modes 5, 6, 10 (exact floor ~avgr_u(~a,~b)) and 12, 13 (exact ClampAddSubtract Full/Half).
/// Locals: 4=op, 5=dp, 6=pp, 7=px, 8=done, 9=cnt, 10=v_ff/v_L, 11=v_L/v_TL, 12=v_T, 13=v_TR/v_df, 14=v_tmp.
// local
fn xa_r5w_vp8l_ext(acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(4),
        i32(5),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(6),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(10),
        op(70),
        if_(64),
        i32(-1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(0),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        lget(6),
        xa_r5w_vld32z(4),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(6),
        xa_r5w_vld32z(8),
        lget(10),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(123),
        xa_obj_wasm_simd(123),
        lget(10),
        xa_obj_wasm_simd(81),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(12),
        op(70),
        if_(64),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(12),
        lget(12),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        else_(),
        lget(4),
        i32(13),
        op(70),
        if_(64),
        lget(5),
        i32(4),
        op(107),
        xa_r5w_vld32z(0),
        lset(11),
        lget(7),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(11),
        xa_obj_wasm_simd(137),
        lget(6),
        xa_r5w_vld32z(4),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(141),
        ltee(12),
        lget(6),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        ltee(13),
        lget(13),
        i32(15),
        xa_obj_wasm_simd(141),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(12),
        xa_obj_wasm_simd(142),
        lset(14),
        lget(5),
        lget(14),
        lget(14),
        xa_obj_wasm_simd(102),
        lget(5),
        xa_r5w_vld32z(0),
        xa_obj_wasm_simd(110),
        ltee(11),
        xa_r5w_vst_lane(90, 0, 0),
        xa_r5w_add32(5, 4),
        xa_r5w_add32(6, 4),
        lget(9),
        i32(1),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        end(),
        end(),
        end(),
        end()
    )
}

/// Emit SIMD128 `rt_r5_vp8l_xform_hw(opm, dp, pp, px) -> done`.
/// Accelerates op 0, parallel ops 2/3/4/8/9 (4px/iter), and serial ops 5/6/10/12/13.
// local
fn xa_r5w_vp8l_xform_rec() -> Val {
    let body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 7),
        lget(4),
        i32(255),
        op(113),
        lset(4),
        i32(0),
        lset(8),
        lget(4),
        op(69),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        xa_r5w_vconst(vec![1, 255, 1, 255, 5, 255, 5, 255, 9, 255, 9, 255, 13, 255, 13, 255]),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        ltee(11),
        lget(11),
        lget(10),
        xa_obj_wasm_simd(14),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(14),
        op(70),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(6),
        op(44),
        op(0),
        op(0),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(10),
        lget(6),
        op(44),
        op(0),
        op(1),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(11),
        lget(6),
        op(44),
        op(0),
        op(2),
        i32(65535),
        op(113),
        xa_obj_wasm_simd(17),
        lset(12),
        i32(16711680),
        xa_obj_wasm_simd(17),
        lset(13),
        i32(255),
        xa_obj_wasm_simd(17),
        lset(14),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        xa_r5w_vld(0),
        ltee(15),
        i32(8),
        xa_obj_wasm_simd(140),
        ltee(16),
        lget(10),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(171),
        lget(13),
        xa_obj_wasm_simd(78),
        lget(15),
        xa_obj_wasm_simd(110),
        lset(15),
        lget(5),
        lget(15),
        lget(16),
        lget(11),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        lget(15),
        i32(8),
        xa_obj_wasm_simd(139),
        i32(8),
        xa_obj_wasm_simd(140),
        i32(16),
        xa_obj_wasm_simd(173),
        lget(12),
        xa_obj_wasm_simd(149),
        i32(5),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(142),
        lget(14),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(2),
        op(70),
        lget(4),
        i32(3),
        op(70),
        op(114),
        lget(4),
        i32(4),
        op(70),
        op(114),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(4),
        i32(2),
        op(70),
        if_(64),
        xa_r5w_add32(6, 4),
        else_(),
        lget(4),
        i32(3),
        op(70),
        if_(64),
        xa_r5w_add32(6, 8),
        end(),
        end(),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(6),
        xa_r5w_vld(0),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        lget(4),
        i32(8),
        op(70),
        lget(4),
        i32(9),
        op(70),
        op(114),
        if_(64),
        lget(7),
        i32(4),
        op(79),
        if_(64),
        lget(4),
        i32(9),
        op(70),
        if_(64),
        xa_r5w_add32(6, 4),
        end(),
        i32(1),
        xa_obj_wasm_simd(15),
        lset(10),
        lget(7),
        i32(-4),
        op(113),
        ltee(8),
        lset(9),
        xa_obj_wasm_loop(64),
        lget(6),
        xa_r5w_vld(0),
        lset(11),
        lget(6),
        xa_r5w_vld(4),
        lset(12),
        lget(5),
        lget(5),
        xa_r5w_vld(0),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(123),
        lget(11),
        lget(12),
        xa_obj_wasm_simd(81),
        lget(10),
        xa_obj_wasm_simd(78),
        xa_obj_wasm_simd(113),
        xa_obj_wasm_simd(110),
        xa_r5w_vst(0),
        xa_r5w_add32(5, 16),
        xa_r5w_add32(6, 16),
        lget(9),
        i32(4),
        op(107),
        ltee(9),
        i32(0),
        op(74),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        else_(),
        xa_r5w_vp8l_ext(),
        end(),
        end(),
        end(),
        end(),
        lget(8),
        op(173)
    );
    vec![
        "rt_r5_vp8l_xform_hw",
        xa_r5w_rep(4, 126, None),
        vec![126],
        xa_r5w_rep(6, 127, xa_r5w_rep(7, 123, None)),
        body
    ]
}

/// Pack two signed 16-bit constants into one 32-bit word for i32x4.splat.
// local
fn xa_r5w_p16(a: Val, b: Val) -> Val {
    (al_mod((a + 65536), 65536) + (al_mod((b + 65536), 65536) * 65536))
}

/// Emit 8x8 i16 in-register transpose on v128 locals [base..base+7] using scratch [tmp..tmp+7].
// local
fn xa_r5w_tr8x8_i16(base: Val, tmp: Val, acc: Val) -> Val {
    let lo16 = vec![0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23];
    let hi16 = vec![8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31];
    let lo32 = vec![0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23];
    let hi32 = vec![8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31];
    let lo64 = vec![0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23];
    let hi64 = vec![8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31];
    let r0 = base;
    let r1 = (base + 1);
    let r2 = (base + 2);
    let r3 = (base + 3);
    let r4 = (base + 4);
    let r5 = (base + 5);
    let r6 = (base + 6);
    let r7 = (base + 7);
    let t0 = tmp;
    let t1 = (tmp + 1);
    let t2 = (tmp + 2);
    let t3 = (tmp + 3);
    let t4 = (tmp + 4);
    let t5 = (tmp + 5);
    let t6 = (tmp + 6);
    let t7 = (tmp + 7);
    xa_be_wasm_asm(
        acc,
        lget(r0),
        lget(r1),
        xa_r5w_shuf(lo16),
        lset(t0),
        lget(r0),
        lget(r1),
        xa_r5w_shuf(hi16),
        lset(t1),
        lget(r2),
        lget(r3),
        xa_r5w_shuf(lo16),
        lset(t2),
        lget(r2),
        lget(r3),
        xa_r5w_shuf(hi16),
        lset(t3),
        lget(r4),
        lget(r5),
        xa_r5w_shuf(lo16),
        lset(t4),
        lget(r4),
        lget(r5),
        xa_r5w_shuf(hi16),
        lset(t5),
        lget(r6),
        lget(r7),
        xa_r5w_shuf(lo16),
        lset(t6),
        lget(r6),
        lget(r7),
        xa_r5w_shuf(hi16),
        lset(t7),
        lget(t0),
        lget(t2),
        xa_r5w_shuf(lo32),
        lset(r0),
        lget(t0),
        lget(t2),
        xa_r5w_shuf(hi32),
        lset(r1),
        lget(t1),
        lget(t3),
        xa_r5w_shuf(lo32),
        lset(r2),
        lget(t1),
        lget(t3),
        xa_r5w_shuf(hi32),
        lset(r3),
        lget(t4),
        lget(t6),
        xa_r5w_shuf(lo32),
        lset(r4),
        lget(t4),
        lget(t6),
        xa_r5w_shuf(hi32),
        lset(r5),
        lget(t5),
        lget(t7),
        xa_r5w_shuf(lo32),
        lset(r6),
        lget(t5),
        lget(t7),
        xa_r5w_shuf(hi32),
        lset(r7),
        lget(r0),
        lget(r4),
        xa_r5w_shuf(lo64),
        lset(t0),
        lget(r0),
        lget(r4),
        xa_r5w_shuf(hi64),
        lset(t1),
        lget(r1),
        lget(r5),
        xa_r5w_shuf(lo64),
        lset(t2),
        lget(r1),
        lget(r5),
        xa_r5w_shuf(hi64),
        lset(t3),
        lget(r2),
        lget(r6),
        xa_r5w_shuf(lo64),
        lset(t4),
        lget(r2),
        lget(r6),
        xa_r5w_shuf(hi64),
        lset(t5),
        lget(r3),
        lget(r7),
        xa_r5w_shuf(lo64),
        lset(t6),
        lget(r3),
        lget(r7),
        xa_r5w_shuf(hi64),
        lset(t7),
        lget(t0),
        lset(r0),
        lget(t1),
        lset(r1),
        lget(t2),
        lset(r2),
        lget(t3),
        lset(r3),
        lget(t4),
        lset(r4),
        lget(t5),
        lset(r5),
        lget(t6),
        lset(r6),
        lget(t7),
        lset(r7)
    )
}

/// Push i32x4.dot_i16x8_s(pA, splat(cA)) + i32x4.dot_i16x8_s(pB, splat(cB)) onto Wasm stack.
// local
fn xa_r5w_dot4(pa: Val, ca: Val, pb: Val, cb: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(pa),
        i32(ca),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lget(pb),
        i32(cb),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        xa_obj_wasm_simd(174)
    )
}

/// Store one IDCT 4-col half output lane k: hi-p=nil stores to t_k (18+k), hi-p=t narrows (t_k, hi_k) to r_k (10+k).
// local
fn xa_r5w_idct_st(hi_p: Val, shift: Val, k: Val, tloc: Val, op_sign: Val, sloc: Val, a: Val) -> Val {
    if al_truthy(&(hi_p)) {
        xa_be_wasm_asm(
            a,
            lget((18 + k)),
            lget(tloc),
            lget(sloc),
            xa_obj_wasm_simd(op_sign),
            i32(shift),
            xa_obj_wasm_simd(172),
            xa_obj_wasm_simd(133),
            lset((10 + k))
        )
    } else {
        xa_be_wasm_asm(
            a,
            lget(tloc),
            lget(sloc),
            xa_obj_wasm_simd(op_sign),
            i32(shift),
            xa_obj_wasm_simd(172),
            lset((18 + k))
        )
    }
}

/// Emit one 4-col IDCT half (hi-p=nil stores 8 i32x4 into t0..t7; hi-p=t narrows (t_k, hi_k) into r0..r7).
/// Locals: r0..r7 at base (10..17), t0..t7 at tmp (18..25), e0..e7 at 26..33, p0..p3 at 34..37.
// local
fn xa_r5w_idct_half(hi_p: Val, bias: Val, shift: Val, acc: Val) -> Val {
    let shf = if al_truthy(&(hi_p)) {
        vec![8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
    } else {
        vec![0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    };
    let a0 = xa_be_wasm_asm(
        acc,
        lget(10),
        lget(14),
        xa_r5w_shuf(shf),
        lset(34),
        lget(12),
        lget(16),
        xa_r5w_shuf(shf),
        lset(35),
        lget(17),
        lget(15),
        xa_r5w_shuf(shf),
        lset(36),
        lget(13),
        lget(11),
        xa_r5w_shuf(shf),
        lset(37),
        lget(34),
        i32(xa_r5w_p16(8192, 8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(30),
        lget(34),
        i32(xa_r5w_p16(8192, -8192)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(31),
        lget(35),
        i32(xa_r5w_p16(4433, -10704)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(32),
        lget(35),
        i32(xa_r5w_p16(10703, 4433)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        lset(33),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(174),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(26),
        lget(30),
        lget(33),
        xa_obj_wasm_simd(177),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(27),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(174),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(28),
        lget(31),
        lget(32),
        xa_obj_wasm_simd(177),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        lset(29),
        xa_r5w_dot4(36, xa_r5w_p16(-11363, 9633), 37, xa_r5w_p16(-6436, 2260)),
        lset(30),
        xa_r5w_dot4(36, xa_r5w_p16(9633, 2261), 37, xa_r5w_p16(-11362, 6437)),
        lset(31),
        xa_r5w_dot4(36, xa_r5w_p16(-6436, -11362), 37, xa_r5w_p16(-2259, 9633)),
        lset(32),
        xa_r5w_dot4(36, xa_r5w_p16(2260, 6437), 37, xa_r5w_p16(9633, 11363)),
        lset(33)
    );
    xa_r5w_idct_st(hi_p, shift, 7, 26, 177, 33, xa_r5w_idct_st(hi_p, shift, 6, 28, 177, 32, xa_r5w_idct_st(hi_p, shift, 5, 29, 177, 31, xa_r5w_idct_st(hi_p, shift, 4, 27, 177, 30, xa_r5w_idct_st(hi_p, shift, 3, 27, 174, 30, xa_r5w_idct_st(hi_p, shift, 2, 29, 174, 31, xa_r5w_idct_st(hi_p, shift, 1, 28, 174, 32, xa_r5w_idct_st(hi_p, shift, 0, 26, 174, 33, a0))))))))
}

/// Load 8 i64 coefficients of row `r` from `[cp + r*64]`, OR (cv+1024) into local 8, pack 8 i16s into local (10+r).
// local
fn xa_r5w_idct_ld_row(r: Val, c: Val, acc: Val) -> Val {
    if (c >= 8) {
        acc
    } else {
        xa_r5w_idct_ld_row(r, al_wrap((c + 1)), xa_be_wasm_asm(
            acc,
            lget(6),
            mem(41, 3, al_wrap((al_wrap((al_wrap((r * 8)) + c)) * 8))),
            ltee(9),
            i64(1024),
            op(124),
            lget(8),
            op(132),
            lset(8),
            lget(9),
            op(167),
            xa_obj_wasm_simd_bytes(26, vec![c])
        ))
    }
}

/// Load all 8 rows of i64 coefficients into v128 locals 10..17 with single-pass [-1024, 1023] range accumulator.
// local
fn xa_r5w_idct_ld_all(r: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5w_idct_ld_all(al_wrap((r + 1)), xa_be_wasm_asm(
            xa_r5w_idct_ld_row(r, 0, xa_be_wasm_asm(acc, i32(0), xa_obj_wasm_simd(17))),
            lset((10 + r))
        ))
    }
}

/// Store 8 rows of 8 clamped u8 pixels from v128 locals 10..17 into [dp + r * stride_b].
// local
fn xa_r5w_idct_st_all(r: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5w_idct_st_all(al_wrap((r + 1)), xa_be_wasm_asm(
            acc,
            lget(4),
            lget((10 + r)),
            i32(128),
            xa_obj_wasm_simd(16),
            xa_obj_wasm_simd(142),
            ltee(18),
            lget(18),
            xa_obj_wasm_simd(102),
            xa_r5w_vst_lane(91, 0, 0),
            lget(4),
            lget(5),
            op(106),
            lset(4)
        ))
    }
}

/// Emit SIMD128 `rt_r5_idct8x8_hw(dp, stride4, cp, mode) -> 1` (returns 0 if any |c| > 1023).
// local
fn xa_r5w_idct8x8_rec() -> Val {
    let body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        lget(5),
        i32(2),
        op(116),
        lset(5),
        i64(0),
        lset(8),
        xa_r5w_idct_ld_all(0),
        lget(8),
        i64(-2048),
        op(131),
        op(80),
        if_(126),
        xa_r5w_idct_half(None, 1024, 11),
        xa_r5w_idct_half(true, 1024, 11),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_half(None, 131072, 18),
        xa_r5w_idct_half(true, 131072, 18),
        xa_r5w_tr8x8_i16(10, 18),
        xa_r5w_idct_st_all(0),
        i64(1),
        else_(),
        i64(0),
        end()
    );
    vec![
        "rt_r5_idct8x8_hw",
        xa_r5w_rep(4, 126, None),
        vec![126],
        xa_r5w_rep(4, 127, xa_r5w_rep(2, 126, xa_r5w_rep(28, 123, None))),
        body
    ]
}

/// Store one FDCT 4-col half output lane k: hi-p=nil stores to t_k (26+k), hi-p=t narrows (t_k, hi_k) to r_k (18+k).
// local
fn xa_r5w_fdct_st(hi_p: Val, k: Val, a: Val) -> Val {
    if al_truthy(&(hi_p)) {
        xa_be_wasm_asm(a, lset(42), lget((26 + k)), lget(42), xa_obj_wasm_simd(133), lset((18 + k)))
    } else {
        xa_be_wasm_asm(a, lset((26 + k)))
    }
}

/// Emit one 4-col FDCT half on v128 locals 18..25 (hi-p=nil -> t0..t7 at 26..33; hi-p=t -> narrow into 18..25).
/// Scratch: b0..b3 at 34..37 (t10,t13,t11,t12 / t4..t7), p0..p3 at 38..41.
// local
fn xa_r5w_fdct_half(hi_p: Val, p2: Val, acc: Val) -> Val {
    let shf = if al_truthy(&(hi_p)) {
        vec![8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31]
    } else {
        vec![0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23]
    };
    let bias = (if al_truthy(&(p2)) { 16384 } else { 1024 });
    let sh = (if al_truthy(&(p2)) { 15 } else { 11 });
    let a0 = xa_be_wasm_asm(
        acc,
        lget(18),
        lget(25),
        xa_obj_wasm_simd(142),
        lset(34),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(142),
        lset(35),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(142),
        lset(36),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(142),
        lset(37),
        lget(18),
        lget(25),
        xa_obj_wasm_simd(145),
        lset(38),
        lget(19),
        lget(24),
        xa_obj_wasm_simd(145),
        lset(39),
        lget(20),
        lget(23),
        xa_obj_wasm_simd(145),
        lset(40),
        lget(21),
        lget(22),
        xa_obj_wasm_simd(145),
        lset(41),
        lget(41),
        lget(40),
        xa_r5w_shuf(shf),
        lset(42),
        lget(39),
        lget(38),
        xa_r5w_shuf(shf),
        lset(39),
        lget(42),
        lset(38),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(142),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(142),
        xa_r5w_shuf(shf),
        lset(40),
        lget(35),
        lget(36),
        xa_obj_wasm_simd(145),
        lget(34),
        lget(37),
        xa_obj_wasm_simd(145),
        xa_r5w_shuf(shf),
        lset(41)
    );
    let a1 = xa_r5w_fdct_st(hi_p, 0, if al_truthy(&(p2)) {
        xa_be_wasm_asm(
            a0,
            lget(40),
            i32(xa_r5w_p16(1, 1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(2),
            xa_obj_wasm_simd(172)
        )
    } else {
        xa_be_wasm_asm(
            a0,
            lget(40),
            i32(xa_r5w_p16(1, 1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(171)
        )
    });
    let a2 = xa_r5w_fdct_st(hi_p, 4, if al_truthy(&(p2)) {
        xa_be_wasm_asm(
            a1,
            lget(40),
            i32(xa_r5w_p16(1, -1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(174),
            i32(2),
            xa_obj_wasm_simd(172)
        )
    } else {
        xa_be_wasm_asm(
            a1,
            lget(40),
            i32(xa_r5w_p16(1, -1)),
            xa_obj_wasm_simd(17),
            xa_obj_wasm_simd(186),
            i32(2),
            xa_obj_wasm_simd(171)
        )
    });
    let a3 = xa_r5w_fdct_st(hi_p, 2, xa_be_wasm_asm(
        a2,
        lget(41),
        i32(xa_r5w_p16(4433, 10703)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ));
    let a4 = xa_r5w_fdct_st(hi_p, 6, xa_be_wasm_asm(
        a3,
        lget(41),
        i32(xa_r5w_p16(-10704, 4433)),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(186),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ));
    let a5 = xa_r5w_fdct_st(hi_p, 7, xa_be_wasm_asm(
        a4,
        xa_r5w_dot4(38, xa_r5w_p16(-11363, 9633), 39, xa_r5w_p16(-6436, 2260)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ));
    let a6 = xa_r5w_fdct_st(hi_p, 5, xa_be_wasm_asm(
        a5,
        xa_r5w_dot4(38, xa_r5w_p16(9633, 2261), 39, xa_r5w_p16(-11362, 6437)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ));
    let a7 = xa_r5w_fdct_st(hi_p, 3, xa_be_wasm_asm(
        a6,
        xa_r5w_dot4(38, xa_r5w_p16(-6436, -11362), 39, xa_r5w_p16(-2259, 9633)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ));
    xa_r5w_fdct_st(hi_p, 1, xa_be_wasm_asm(
        a7,
        xa_r5w_dot4(38, xa_r5w_p16(2260, 6437), 39, xa_r5w_p16(9633, 11363)),
        i32(bias),
        xa_obj_wasm_simd(17),
        xa_obj_wasm_simd(174),
        i32(sh),
        xa_obj_wasm_simd(172)
    ))
}

/// Load 8 rows of 8 u8s - 128 from [sp + r*stride] into v128 locals 18..25.
// local
fn xa_r5w_fdct_ld_all(r: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5w_fdct_ld_all(al_wrap((r + 1)), xa_be_wasm_asm(
            acc,
            lget(8),
            xa_r5w_vld64z(0),
            xa_obj_wasm_simd(137),
            i32(128),
            xa_obj_wasm_simd(16),
            xa_obj_wasm_simd(145),
            lset((18 + r)),
            lget(8),
            lget(9),
            op(106),
            lset(8)
        ))
    }
}

/// Quantize + zigzag scatter 8 lanes (c=0..7) of current row `v42` at row index `local 12`.
/// Uses divide-free 24-bit reciprocal table at `local 11` (`rtab`); updates `local 13` (`lnz`).
// local
fn xa_r5w_fdct_quant_cols(c: Val, acc: Val) -> Val {
    if (c >= 8) {
        acc
    } else {
        xa_r5w_fdct_quant_cols(al_wrap((c + 1)), xa_be_wasm_asm(
            acc,
            lget(42),
            xa_obj_wasm_simd_bytes(24, vec![c]),
            ltee(14),
            i32(31),
            op(117),
            ltee(16),
            lget(14),
            op(115),
            lget(16),
            op(107),
            lset(14),
            lget(10),
            lget(12),
            i32(3),
            op(116),
            i32(c),
            op(106),
            i32(3),
            op(116),
            op(106),
            mem(40, 2, 0),
            lset(15),
            lget(14),
            lget(15),
            i32(2),
            op(116),
            op(106),
            i32(3),
            op(118),
            op(173),
            lget(11),
            lget(15),
            i32(2),
            op(116),
            op(106),
            mem(53, 2, 0),
            op(126),
            i64(24),
            op(136),
            lset(17),
            lget(16),
            if_(64),
            i64(0),
            lget(17),
            op(125),
            lset(17),
            end(),
            lget(12),
            i32(c),
            op(106),
            ltee(15),
            i32(7),
            op(76),
            if_(127),
            lget(15),
            lget(15),
            i32(1),
            op(106),
            op(108),
            i32(1),
            op(118),
            lget(15),
            i32(1),
            op(113),
            if_(127),
            lget(12),
            else_(),
            i32(c),
            end(),
            op(106),
            else_(),
            i32(14),
            lget(15),
            op(107),
            lset(14),
            i32(64),
            lget(14),
            i32(1),
            op(106),
            lget(14),
            i32(2),
            op(106),
            op(108),
            i32(1),
            op(118),
            op(107),
            lget(15),
            i32(1),
            op(113),
            if_(127),
            lget(12),
            else_(),
            i32(c),
            end(),
            lget(15),
            i32(7),
            op(107),
            op(107),
            op(106),
            end(),
            lset(14),
            lget(7),
            lget(14),
            i32(3),
            op(116),
            op(106),
            lget(17),
            mem(55, 3, 0),
            lget(17),
            i64(0),
            op(82),
            lget(14),
            lget(13),
            op(74),
            op(113),
            if_(64),
            lget(14),
            lset(13),
            end()
        ))
    }
}

/// Emit SIMD128 `rt_r5_fdct8x8_hw(wsp, coff, sp, stride, qp, rtab) -> 1`.
// local
fn xa_r5w_fdct8x8_rec() -> Val {
    let body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 6),
        xa_r5w_wrap(1, 7),
        xa_r5w_wrap(2, 8),
        xa_r5w_wrap(3, 9),
        xa_r5w_wrap(4, 10),
        xa_r5w_wrap(5, 11),
        lget(6),
        lget(7),
        i32(3),
        op(116),
        op(106),
        lset(7),
        xa_r5w_fdct_ld_all(0),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(None, None),
        xa_r5w_fdct_half(true, None),
        xa_r5w_tr8x8_i16(18, 26),
        xa_r5w_fdct_half(None, true),
        xa_r5w_fdct_half(true, true),
        i32(0),
        lset(12),
        i32(0),
        lset(13),
        xa_obj_wasm_loop(64),
        lget(12),
        op(69),
        if_(123),
        lget(18),
        else_(),
        lget(12),
        i32(1),
        op(70),
        if_(123),
        lget(19),
        else_(),
        lget(12),
        i32(2),
        op(70),
        if_(123),
        lget(20),
        else_(),
        lget(12),
        i32(3),
        op(70),
        if_(123),
        lget(21),
        else_(),
        lget(12),
        i32(4),
        op(70),
        if_(123),
        lget(22),
        else_(),
        lget(12),
        i32(5),
        op(70),
        if_(123),
        lget(23),
        else_(),
        lget(12),
        i32(6),
        op(70),
        if_(123),
        lget(24),
        else_(),
        lget(25),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        end(),
        lset(42),
        xa_r5w_fdct_quant_cols(0),
        lget(12),
        i32(1),
        op(106),
        ltee(12),
        i32(8),
        op(72),
        xa_obj_wasm_br_if(0),
        end(),
        lget(6),
        lget(13),
        op(173),
        mem(55, 3, 0),
        i64(1)
    );
    vec![
        "rt_r5_fdct8x8_hw",
        xa_r5w_rep(6, 126, None),
        vec![126],
        xa_r5w_rep(11, 127, xa_r5w_rep(1, 126, xa_r5w_rep(25, 123, None))),
        body
    ]
}

/// Push unsigned byte |a - b| of two v128 locals onto Wasm stack.
// local
fn xa_r5w_lpf_adiff(a: Val, b: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(a),
        lget(b),
        xa_obj_wasm_simd(115),
        lget(b),
        lget(a),
        xa_obj_wasm_simd(115),
        xa_obj_wasm_simd(80)
    )
}

/// Apply signed saturating delta dloc to u8 v128 local rloc via XOR 0x80 (local 29): add-p -> add_sat_s else sub_sat_s.
// local
fn xa_r5w_lpf_apply(rloc: Val, dloc: Val, add_p: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(rloc),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(dloc),
        xa_obj_wasm_simd((if al_truthy(&(add_p)) { 111 } else { 114 })),
        lget(29),
        xa_obj_wasm_simd(81),
        lset(rloc)
    )
}

/// Compute MB delta (a_nh_lo/hi in 30/31, 63 in 32) * fac + 63 >> 7 -> narrow_s into local 27.
// local
fn xa_r5w_lpf_mb_delta(fac: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(30),
        i32(fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        lget(31),
        i32(fac),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lget(32),
        xa_obj_wasm_simd(142),
        i32(7),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27)
    )
}

/// Emit 8x8 u8 in-register transpose on v128 locals 14..21 (p3..q3) using scratch 22..25.
// local
fn xa_r5w_lpf_tr8x8(acc: Val) -> Val {
    let lo8 = vec![0, 16, 1, 17, 2, 18, 3, 19, 4, 20, 5, 21, 6, 22, 7, 23];
    let lo16 = vec![0, 1, 16, 17, 2, 3, 18, 19, 4, 5, 20, 21, 6, 7, 22, 23];
    let hi16 = vec![8, 9, 24, 25, 10, 11, 26, 27, 12, 13, 28, 29, 14, 15, 30, 31];
    let lo32 = vec![0, 1, 2, 3, 16, 17, 18, 19, 4, 5, 6, 7, 20, 21, 22, 23];
    let hi32 = vec![8, 9, 10, 11, 24, 25, 26, 27, 12, 13, 14, 15, 28, 29, 30, 31];
    let hi64 = vec![8, 9, 10, 11, 12, 13, 14, 15, 8, 9, 10, 11, 12, 13, 14, 15];
    xa_be_wasm_asm(
        acc,
        lget(14),
        lget(15),
        xa_r5w_shuf(lo8),
        lset(22),
        lget(16),
        lget(17),
        xa_r5w_shuf(lo8),
        lset(23),
        lget(18),
        lget(19),
        xa_r5w_shuf(lo8),
        lset(24),
        lget(20),
        lget(21),
        xa_r5w_shuf(lo8),
        lset(25),
        lget(22),
        lget(23),
        xa_r5w_shuf(lo16),
        lset(14),
        lget(22),
        lget(23),
        xa_r5w_shuf(hi16),
        lset(15),
        lget(24),
        lget(25),
        xa_r5w_shuf(lo16),
        lset(16),
        lget(24),
        lget(25),
        xa_r5w_shuf(hi16),
        lset(17),
        lget(14),
        lget(16),
        xa_r5w_shuf(lo32),
        lset(22),
        lget(14),
        lget(16),
        xa_r5w_shuf(hi32),
        lset(23),
        lget(15),
        lget(17),
        xa_r5w_shuf(lo32),
        lset(24),
        lget(15),
        lget(17),
        xa_r5w_shuf(hi32),
        lset(25),
        lget(22),
        lset(14),
        lget(22),
        lget(22),
        xa_r5w_shuf(hi64),
        lset(15),
        lget(23),
        lset(16),
        lget(23),
        lget(23),
        xa_r5w_shuf(hi64),
        lset(17),
        lget(24),
        lset(18),
        lget(24),
        lget(24),
        xa_r5w_shuf(hi64),
        lset(19),
        lget(25),
        lset(20),
        lget(25),
        lget(25),
        xa_r5w_shuf(hi64),
        lset(21)
    )
}

/// Mask upper 8 bytes of v128 local 25 (fmask) when eight-only or when local 7 == 8.
// local
fn xa_r5w_lpf_mask8(eight_only: Val, acc: Val) -> Val {
    if al_truthy(&(eight_only)) {
        xa_be_wasm_asm(
            acc,
            lget(25),
            xa_r5w_vconst(vec![255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
            xa_obj_wasm_simd(78),
            lset(25)
        )
    } else {
        xa_be_wasm_asm(
            acc,
            lget(7),
            i32(8),
            op(70),
            if_(64),
            lget(25),
            xa_r5w_vconst(vec![255, 255, 255, 255, 255, 255, 255, 255, 0, 0, 0, 0, 0, 0, 0, 0]),
            xa_obj_wasm_simd(78),
            lset(25),
            end()
        )
    }
}

/// Emit v128.load64_zero when ld64-p else v128.load.
// local
fn xa_r5w_vld_sel(ld64_p: Val, acc: Val) -> Val {
    if al_truthy(&(ld64_p)) {
        xa_r5w_vld64z(0, acc)
    } else {
        xa_r5w_vld(0, acc)
    }
}

/// Emit v128.store64_lane 0 when st64-p else v128.store.
// local
fn xa_r5w_vst_sel(st64_p: Val, acc: Val) -> Val {
    if al_truthy(&(st64_p)) {
        xa_r5w_vst_lane(91, 0, 0, acc)
    } else {
        xa_r5w_vst(0, acc)
    }
}

/// Core SIMD128 VP8 normal filter on v128 locals 14..21 (p3..q3).
/// Inputs: i32 locals 7=cnt, 8=thresh2, 9=lim, 10=hev, 11=is_mb.
/// Sets i32 local 12 = any_filtered (0/1), local 13 = nonhev_any (0/1).
// local
fn xa_r5w_lpf_core(eight_only: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        i32(0),
        xa_obj_wasm_simd(17),
        lset(28),
        i32(128),
        xa_obj_wasm_simd(15),
        lset(29),
        xa_r5w_lpf_adiff(16, 17),
        xa_r5w_lpf_adiff(18, 19),
        xa_obj_wasm_simd(121),
        ltee(22),
        lget(10),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        xa_obj_wasm_simd(77),
        lset(24),
        lget(22),
        xa_r5w_lpf_adiff(15, 16),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(19, 20),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(14, 15),
        xa_obj_wasm_simd(121),
        xa_r5w_lpf_adiff(20, 21),
        xa_obj_wasm_simd(121),
        lget(9),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(115),
        lget(28),
        xa_obj_wasm_simd(35),
        lset(25),
        xa_r5w_lpf_adiff(17, 18),
        lset(22),
        xa_r5w_lpf_adiff(16, 19),
        lset(23),
        lget(8),
        i32(1),
        op(106),
        xa_obj_wasm_simd(16),
        ltee(26),
        lget(22),
        xa_obj_wasm_simd(137),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        lget(26),
        lget(22),
        xa_obj_wasm_simd(138),
        i32(2),
        xa_obj_wasm_simd(139),
        lget(23),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(49),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        lset(25),
        xa_r5w_lpf_mask8(eight_only),
        lget(25),
        xa_obj_wasm_simd(83),
        ltee(12),
        if_(64),
        lget(25),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(26),
        xa_obj_wasm_simd(83),
        lset(13),
        lget(18),
        xa_obj_wasm_simd(137),
        lget(17),
        xa_obj_wasm_simd(137),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(30),
        lget(18),
        xa_obj_wasm_simd(138),
        lget(17),
        xa_obj_wasm_simd(138),
        xa_obj_wasm_simd(145),
        i32(3),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(149),
        lset(31),
        lget(16),
        lget(29),
        xa_obj_wasm_simd(81),
        lget(19),
        lget(29),
        xa_obj_wasm_simd(81),
        xa_obj_wasm_simd(114),
        lset(27),
        lget(30),
        lget(27),
        xa_obj_wasm_simd(135),
        xa_obj_wasm_simd(142),
        lget(31),
        lget(27),
        xa_obj_wasm_simd(136),
        xa_obj_wasm_simd(142),
        xa_obj_wasm_simd(101),
        lget(25),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(22),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(23),
        lget(11),
        if_(64),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(79),
        ltee(27),
        xa_obj_wasm_simd(135),
        lset(30),
        lget(27),
        xa_obj_wasm_simd(136),
        lset(31),
        i32(63),
        xa_obj_wasm_simd(16),
        lset(32),
        xa_r5w_lpf_mb_delta(27),
        lget(23),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(17, 33, true),
        lget(22),
        lget(27),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(33),
        xa_r5w_lpf_apply(18, 33, None),
        lget(13),
        if_(64),
        xa_r5w_lpf_mb_delta(18),
        xa_r5w_lpf_apply(16, 27, true),
        xa_r5w_lpf_apply(19, 27, None),
        xa_r5w_lpf_mb_delta(9),
        xa_r5w_lpf_apply(15, 27, true),
        xa_r5w_lpf_apply(20, 27, None),
        end(),
        else_(),
        lget(30),
        lget(31),
        xa_obj_wasm_simd(101),
        lget(26),
        xa_obj_wasm_simd(78),
        ltee(27),
        i32(4),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(32),
        lget(27),
        i32(3),
        xa_obj_wasm_simd(15),
        xa_obj_wasm_simd(111),
        i32(3),
        xa_obj_wasm_simd(108),
        lset(33),
        lget(23),
        lget(33),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(17, 27, true),
        lget(22),
        lget(32),
        lget(24),
        xa_obj_wasm_simd(82),
        lset(27),
        xa_r5w_lpf_apply(18, 27, None),
        lget(13),
        if_(64),
        lget(32),
        xa_obj_wasm_simd(135),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        lget(32),
        xa_obj_wasm_simd(136),
        i32(1),
        xa_obj_wasm_simd(16),
        xa_obj_wasm_simd(142),
        i32(1),
        xa_obj_wasm_simd(140),
        xa_obj_wasm_simd(101),
        lset(27),
        xa_r5w_lpf_apply(16, 27, true),
        xa_r5w_lpf_apply(19, 27, None),
        end(),
        end(),
        end()
    )
}

/// Load 8 rows of 16B (or 8B when ld64-p) at [ptr=local 4] advancing by stride (local 6) into v128 locals 14..21.
// local
fn xa_r5w_lpf_ld8(r: Val, ld64_p: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5w_lpf_ld8(al_wrap((r + 1)), ld64_p, xa_be_wasm_asm(
            acc,
            lget(4),
            xa_r5w_vld_sel(ld64_p),
            lset((14 + r)),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ))
    }
}

/// Store 8 transposed V-chunk rows from v128 locals 14..21 into [local 4 + r*stride]: kind 0=2B, 1=4B, 2=6B.
// local
fn xa_r5w_lpf_vst8(r: Val, kind: Val, acc: Val) -> Val {
    if (r >= 8) {
        acc
    } else {
        xa_r5w_lpf_vst8(al_wrap((r + 1)), kind, (if (kind == 0) { xa_be_wasm_asm(
            acc,
            lget(4),
            i32(1),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, vec![0]),
            i64(24),
            op(136),
            op(167),
            mem(59, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ) } else { (if (kind == 1) { xa_be_wasm_asm(
            acc,
            lget(4),
            i32(2),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, vec![0]),
            i64(16),
            op(136),
            op(167),
            mem(54, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ) } else { xa_be_wasm_asm(
            acc,
            lget(4),
            i32(3),
            op(107),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, vec![0]),
            i64(8),
            op(136),
            op(167),
            mem(54, 0, 0),
            lget(4),
            i32(1),
            op(106),
            lget((14 + r)),
            xa_obj_wasm_simd_bytes(29, vec![0]),
            i64(40),
            op(136),
            op(167),
            mem(59, 0, 0),
            lget(4),
            lget(6),
            op(106),
            lset(4)
        ) }) }))
    }
}

/// Store one H-16 or H-8 LPF row v into [local 4].
// local
fn xa_r5w_lpf_hst1(st64_p: Val, v: Val, acc: Val) -> Val {
    xa_be_wasm_asm(acc, lget(4), lget(v), xa_r5w_vst_sel(st64_p))
}

/// Emit H-16 or H-8 store (st64-p=nil -> v128.store; st64-p=t -> v128.store64_lane 0) for p2..q2 respecting HEV/inner.
// local
fn xa_r5w_lpf_hst(st64_p: Val, acc: Val) -> Val {
    xa_be_wasm_asm(
        acc,
        lget(5),
        lget(6),
        i32(3),
        op(108),
        op(107),
        lset(4),
        lget(13),
        if_(64),
        lget(11),
        if_(64),
        xa_r5w_lpf_hst1(st64_p, 15),
        end(),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 16),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 18),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 19),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        lget(11),
        if_(64),
        xa_r5w_lpf_hst1(st64_p, 20),
        end(),
        else_(),
        lget(4),
        lget(6),
        i32(2),
        op(108),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 17),
        lget(4),
        lget(6),
        op(106),
        lset(4),
        xa_r5w_lpf_hst1(st64_p, 18),
        end()
    )
}

/// Emit SIMD128 `rt_r5_vp8_lpf_hw(mcm, dp, stride, blh) -> cnt` (full H-16/H-8/V-16/V-8 MB & inner).
// local
fn xa_r5w_vp8_lpf_rec() -> Val {
    let body = xa_be_wasm_asm(
        None,
        xa_r5w_wrap(0, 4),
        xa_r5w_wrap(1, 5),
        xa_r5w_wrap(2, 6),
        xa_r5w_wrap(3, 8),
        lget(4),
        i32(4),
        op(118),
        i32(255),
        op(113),
        lset(7),
        lget(4),
        i32(15),
        op(113),
        ltee(4),
        i32(2),
        op(72),
        lset(11),
        lget(8),
        i32(255),
        op(113),
        lset(10),
        lget(8),
        i32(8),
        op(118),
        i32(255),
        op(113),
        lset(9),
        lget(8),
        i32(16),
        op(118),
        i32(255),
        op(113),
        i32(1),
        op(116),
        i32(1),
        op(106),
        lset(8),
        lget(4),
        i32(1),
        op(113),
        op(69),
        if_(64),
        lget(5),
        lget(6),
        i32(2),
        op(116),
        op(107),
        lset(4),
        lget(7),
        i32(16),
        op(70),
        if_(64),
        xa_r5w_lpf_ld8(0, None),
        else_(),
        xa_r5w_lpf_ld8(0, true),
        end(),
        xa_r5w_lpf_core(None),
        lget(12),
        if_(64),
        lget(7),
        i32(16),
        op(70),
        if_(64),
        xa_r5w_lpf_hst(None),
        else_(),
        xa_r5w_lpf_hst(true),
        end(),
        end(),
        else_(),
        lget(7),
        i32(3),
        op(118),
        op(173),
        lset(0),
        xa_obj_wasm_loop(64),
        lget(5),
        i32(4),
        op(107),
        lset(4),
        xa_r5w_lpf_ld8(0, true),
        xa_r5w_lpf_tr8x8(),
        xa_r5w_lpf_core(true),
        lget(12),
        if_(64),
        xa_r5w_lpf_tr8x8(),
        lget(5),
        lset(4),
        lget(13),
        if_(64),
        lget(11),
        if_(64),
        xa_r5w_lpf_vst8(0, 2),
        else_(),
        xa_r5w_lpf_vst8(0, 1),
        end(),
        else_(),
        xa_r5w_lpf_vst8(0, 0),
        end(),
        end(),
        lget(5),
        lget(6),
        i32(3),
        op(116),
        op(106),
        lset(5),
        lget(0),
        i64(1),
        op(125),
        ltee(0),
        i64(0),
        op(82),
        xa_obj_wasm_br_if(0),
        end(),
        end(),
        lget(7),
        op(173)
    );
    vec![
        "rt_r5_vp8_lpf_hw",
        xa_r5w_rep(4, 126, None),
        vec![126],
        xa_r5w_rep(10, 127, xa_r5w_rep(20, 123, None)),
        body
    ]
}

/// Dispatch Wasm32 SIMD128 R5 media leaf routines by name (never called when --wasm-no-simd is active).
pub fn xa_be_wasm_r5_media_leaf_rec(nm: Val) -> Val {
    if (nm == "rt_r5_png_unfilter_hw") {
        xa_r5w_png_unfilter_rec()
    } else if (nm == "rt_r5_vp8l_xform_hw") {
        xa_r5w_vp8l_xform_rec()
    } else if (nm == "rt_r5_idct8x8_hw") {
        xa_r5w_idct8x8_rec()
    } else if (nm == "rt_r5_fdct8x8_hw") {
        xa_r5w_fdct8x8_rec()
    } else if (nm == "rt_r5_vp8_lpf_hw") {
        xa_r5w_vp8_lpf_rec()
    } else {
        None
    }
}

/// True when any instruction in `insts[i..n)` is an `f64` `l.loadx` (candidates for SIMD128 f64x2 pre-loop).
// local
fn xa_be_wasm_blk_has_f64_loadx_p(insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.loadx") &&
            pairp(ds) &&
            (xa_air_v_dst_type(head(ds)).to_string() == "f64")) {
            true
        } else {
            xa_be_wasm_blk_has_f64_loadx_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when any block in `blks[bi..nb)` contains an `f64` `l.loadx`.
pub fn xa_be_wasm_fn_has_f64_loadx_p(blks: Val, bi: Val, nb: Val) -> Val {
    if (bi >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        if al_truthy(&(xa_be_wasm_blk_has_f64_loadx_p(insts, 0, xa_air_v_ninsts(insts)))) {
            true
        } else {
            xa_be_wasm_fn_has_f64_loadx_p(blks, al_wrap((bi + 1)), nb)
        }
    }
}

/// True when block named `bnm` in `blks[0..nb)` is a 0-param, 0-inst block returning `(var iv-nm)` directly.
// local
fn xa_be_wasm_f64x2_ret_iv_blk_p(blks: Val, i: Val, nb: Val, bnm: Val, iv_nm: Val) -> Val {
    if (i >= nb) {
        None
    } else {
        let b = xa_air_v_blk_at(blks, i);
        if (xa_air_blk_name(b).to_string() == bnm) {
            let tm = xa_air_blk_term(b);
            (
                xa_air_blk_params(b).is_none() &&
                (
                    (xa_air_v_ninsts(xa_air_blk_insts(b)) == 0) &&
                    (
                        (!tm.is_none()) &&
                        (
                            (xa_air_term_op(tm).to_string() == "ret") &&
                            (
                                (xa_list_len(xa_air_term_args(tm)) == 1) &&
                                (
                                    al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")) &&
                                    (xa_air_v_op_arg1(head(xa_air_term_args(tm))).to_string() == iv_nm)
                                )
                            )
                        )
                    )
                )
            )
        } else {
            xa_be_wasm_f64x2_ret_iv_blk_p(blks, al_wrap((i + 1)), nb, bnm, iv_nm)
        }
    }
}

/// True when `ins` matches `(= (d f64) (l.loadx (type f64) base iv (i 1) (i off)))` with `iv` matching `iv-nm` and `base` in `bm`.
// local
fn xa_be_wasm_f64x2_ld_p(ins: Val, iv_nm: Val, bm: Val, tiv32: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if ((op == "l.loadx") &&
        pairp(ds) &&
        (xa_air_v_dst_type(head(ds)).to_string() == "f64") &&
        (xa_list_len(as_) == 5) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) &&
        ((xa_air_v_op_arg1(nth(2, as_))).to_string() == iv_nm) &&
        al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(3, as_)) == 1) &&
        al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) &&
        (xa_air_v_op_arg1(nth(4, as_)) >= 0) &&
        (xa_air_v_op_arg1(nth(4, as_)) <= 4294967295)) {
        let bnm = (xa_air_v_op_arg1(nth(1, as_))).to_string();
        let bloc = bm.get(bnm);
        if (bloc.is_none() || ((!tiv32.is_none()) && (bloc == tiv32))) {
            None
        } else {
            vec![xa_air_v_dst_name(head(ds)).to_string(), bloc, xa_air_v_op_arg1(nth(4, as_))]
        }
    } else {
        None
    }
}

/// True when `ins` matches `(= (d f64) (l.fsub (var src-nm) (var rhs)))` returning `(dst-nm . rhs-op)`.
// local
fn xa_be_wasm_f64x2_sub_p(ins: Val, src_nm: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if ((xa_air_inst_op(ins).to_string() == "l.fsub") &&
        pairp(ds) &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == src_nm) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        cons(xa_air_v_dst_name(head(ds)).to_string(), nth(1, as_))
    } else {
        None
    }
}

/// True when `ins` matches `(= (d f64) (l.fmul (var v) (var v)))` returning `dst-nm`.
// local
fn xa_be_wasm_f64x2_sq_p(ins: Val, vnm: Val) -> Val {
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if ((xa_air_inst_op(ins).to_string() == "l.fmul") &&
        pairp(ds) &&
        (xa_list_len(as_) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
        ((xa_air_v_op_arg1(nth(0, as_))).to_string() == vnm) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
        ((xa_air_v_op_arg1(nth(1, as_))).to_string() == vnm)) {
        xa_air_v_dst_name(head(ds)).to_string()
    } else {
        None
    }
}

/// Verify `b2`'s `jump b0` args: `iv-nm` receives `step-dst`, and every other `b0` param is passed unchanged to itself.
// local
fn xa_be_wasm_f64x2_b2_args_ok_p(bps: Val, jargs: Val, iv_nm: Val, step_dst: Val) -> Val {
    if (bps.is_none() && jargs.is_none()) {
        true
    } else if (bps.is_none() || jargs.is_none()) {
        None
    } else {
        let pnm = xa_air_v_param_name(head(bps)).to_string();
        let a = head(jargs);
        let want = (if (pnm == iv_nm) { step_dst } else { pnm });
        if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a).to_string() == want)) {
            xa_be_wasm_f64x2_b2_args_ok_p(tail(bps), tail(jargs), iv_nm, step_dst)
        } else {
            None
        }
    }
}

/// True when variable name `vnm` is not defined by any instruction in `insts[i..n)`.
// local
fn xa_be_wasm_f64x2_not_def_in_p(vnm: Val, insts: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i));
        if (pairp(ds) && (xa_air_v_dst_name(head(ds)).to_string() == vnm)) {
            None
        } else {
            xa_be_wasm_f64x2_not_def_in_p(vnm, insts, al_wrap((i + 1)), n)
        }
    }
}

/// True when `op` is a loop-invariant variable (not `iv-nm` and not defined in `b0`, `b1`, or `b2`).
// local
fn xa_be_wasm_f64x2_inv_var_p(op: Val, iv_nm: Val, i0: Val, n0: Val, i1: Val, n1: Val, i2: Val, n2: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        None
    } else {
        let nm = xa_air_v_op_arg1(op).to_string();
        if (!(nm == iv_nm)) {
            if al_truthy(&(xa_be_wasm_f64x2_not_def_in_p(nm, i0, 0, n0))) {
                if al_truthy(&(xa_be_wasm_f64x2_not_def_in_p(nm, i1, 0, n1))) {
                    xa_be_wasm_f64x2_not_def_in_p(nm, i2, 0, n2)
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
}

/// Match canonical 3-block read-only early-exit 2D f64 distance search loop `bi..bi+2` safe for f64x2 SIMD128 pre-loop.
/// Returns `(list iv-loc end-op bx-loc by-loc off xi-op yi-op thr-op dir-ret)` or nil.
pub fn xa_be_wasm_f64x2_match_dist(blks: Val, bi: Val, le: Val, iv_sym: Val, bm: Val, fx: Val) -> Val {
    if ((!(al_wrap((le - bi)) == 2)) || iv_sym.is_none() || bm.is_none()) {
        None
    } else {
        let iv_nm = iv_sym.to_string();
        let iv_loc = fx.get("loc").get(iv_nm);
        let iv_slot = fx.get("slots").get(iv_nm);
        let b0 = xa_air_v_blk_at(blks, bi);
        let b1 = xa_air_v_blk_at(blks, al_wrap((bi + 1)));
        let b2 = xa_air_v_blk_at(blks, al_wrap((bi + 2)));
        let i0 = xa_air_blk_insts(b0);
        let n0 = xa_air_v_ninsts(i0);
        let i1 = xa_air_blk_insts(b1);
        let n1 = xa_air_v_ninsts(i1);
        let i2 = xa_air_blk_insts(b2);
        let n2 = xa_air_v_ninsts(i2);
        let t0 = xa_air_blk_term(b0);
        let t1 = xa_air_blk_term(b1);
        let t2 = xa_air_blk_term(b2);
        if (iv_loc.is_none() ||
            (!iv_slot.is_none()) ||
            (n0 < 2) ||
            (n0 > 3) ||
            (!(n1 == 8)) ||
            (n2 < 1) ||
            (n2 > 2) ||
            (!xa_air_blk_params(b1).is_none()) ||
            (!xa_air_blk_params(b2).is_none()) ||
            (!(xa_air_term_op(t0).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(t0)) == 3)) ||
            (!(xa_air_term_op(t1).to_string() == "br")) ||
            (!(xa_list_len(xa_air_term_args(t1)) == 3)) ||
            (!(xa_air_term_op(t2).to_string() == "jump")) ||
            (!(xa_list_len(xa_air_term_args(t2)) == 1))) {
            None
        } else {
            let in00 = xa_air_v_inst_at(i0, 0);
            let ivb_ok = (
                (xa_air_inst_op(in00).to_string() == "l.val.bits") &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in00))), sym("var")) &&
                    ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in00)))).to_string() == iv_nm)
                )
            );
            let ivb_nm = if al_truthy(&(ivb_ok)) {
                xa_air_v_dst_name(head(xa_air_inst_dsts(in00))).to_string()
            } else {
                ""
            };
            let in0c = xa_air_v_inst_at(i0, al_wrap((n0 - 1)));
            let end_r = (if (n0 == 3) { {
                let in01 = xa_air_v_inst_at(i0, 1);
                let eok = (xa_air_inst_op(in01).to_string() == "l.val.bits");
                let enm = if al_truthy(&(eok)) {
                    xa_air_v_dst_name(head(xa_air_inst_dsts(in01))).to_string()
                } else {
                    ""
                };
                if (al_truthy(&(eok)) &&
                    (xa_air_inst_op(in0c).to_string() == "l.lt") &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in0c))), sym("var")) &&
                    ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in0c)))).to_string() == ivb_nm) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in0c))), sym("var")) &&
                    ((xa_air_v_op_arg1(nth(1, xa_air_inst_args(in0c)))).to_string() == enm)) {
                    nth(0, xa_air_inst_args(in01))
                } else {
                    None
                }
            } } else { (if ((xa_air_inst_op(in0c).to_string() == "l.lt") &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in0c))), sym("var")) &&
                ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in0c)))).to_string() == ivb_nm) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in0c))), sym("imm-i"))) { nth(1, xa_air_inst_args(in0c)) } else { None }) });
            let c0_dst = if (al_truthy(&(ivb_ok)) && pairp(xa_air_inst_dsts(in0c))) {
                xa_air_v_dst_name(head(xa_air_inst_dsts(in0c))).to_string()
            } else {
                ""
            };
            let t0_cond = nth(0, xa_air_term_args(t0));
            let cmp0_ok = if al_truthy(&(ivb_ok)) {
                (
                    (!end_r.is_none()) &&
                    (
                        al_eq(xa_air_v_op_tag(t0_cond), sym("var")) &&
                        (
                            (xa_air_v_op_arg1(t0_cond).to_string() == c0_dst) &&
                            (xa_air_v_op_arg2(nth(1, xa_air_term_args(t0)))).is_none()
                        )
                    )
                )
            } else {
                None
            };
            let end_op = end_r;
            let b0_thn = (xa_air_v_op_arg1(nth(1, xa_air_term_args(t0)))).to_string();
            let b1_els = (xa_air_v_op_arg1(nth(2, xa_air_term_args(t1)))).to_string();
            let b2_tgt = (xa_air_v_op_arg1(nth(0, xa_air_term_args(t2)))).to_string();
            let tiv32 = fx.get("tiv32");
            let ld0 = if al_truthy(&(cmp0_ok)) {
                xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, 0), ivb_nm, bm, tiv32)
            } else {
                None
            };
            let sub0 = if ld0.is_none() {
                None
            } else {
                xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, 1), nth(0, ld0))
            };
            let ld1 = if sub0.is_none() {
                None
            } else {
                xa_be_wasm_f64x2_ld_p(xa_air_v_inst_at(i1, 2), ivb_nm, bm, tiv32)
            };
            let sub1 = if ld1.is_none() {
                None
            } else {
                xa_be_wasm_f64x2_sub_p(xa_air_v_inst_at(i1, 3), nth(0, ld1))
            };
            let sq0 = (if sub1.is_none() { None } else { xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, 4), head(sub0)) });
            let sq1 = (if sq0.is_none() { None } else { xa_be_wasm_f64x2_sq_p(xa_air_v_inst_at(i1, 5), head(sub1)) });
            let in16 = xa_air_v_inst_at(i1, 6);
            let in17 = xa_air_v_inst_at(i1, 7);
            let add_ok = (
                (!sq1.is_none()) &&
                (
                    (xa_air_inst_op(in16).to_string() == "l.fadd") &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in16))), sym("var")) &&
                        (
                            ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in16)))).to_string() == sq0) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in16))), sym("var")) &&
                                ((xa_air_v_op_arg1(nth(1, xa_air_inst_args(in16)))).to_string() == sq1)
                            )
                        )
                    )
                )
            );
            let sum_nm = if al_truthy(&(add_ok)) {
                xa_air_v_dst_name(head(xa_air_inst_dsts(in16))).to_string()
            } else {
                ""
            };
            let t1_cond = nth(0, xa_air_term_args(t1));
            let fcmp_ok = if al_truthy(&(add_ok)) {
                (
                    (xa_air_inst_op(in17).to_string() == "l.fcmp") &&
                    (
                        pairp(xa_air_inst_dsts(in17)) &&
                        (
                            (xa_list_len(xa_air_inst_args(in17)) == 3) &&
                            (
                                ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in17)))).to_string() == "olt") &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in17))), sym("var")) &&
                                    (
                                        ((xa_air_v_op_arg1(nth(1, xa_air_inst_args(in17)))).to_string() == sum_nm) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(in17))), sym("var")) &&
                                            (
                                                al_eq(xa_air_v_op_tag(t1_cond), sym("var")) &&
                                                (
                                                    (xa_air_v_op_arg1(t1_cond).to_string() == xa_air_v_dst_name(head(xa_air_inst_dsts(in17))).to_string()) &&
                                                    (xa_air_v_op_arg2(nth(2, xa_air_term_args(t1)))).is_none()
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            } else {
                None
            };
            let in20 = xa_air_v_inst_at(i2, 0);
            let step_ok = (
                (xa_air_inst_op(in20).to_string() == "l.add") &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in20))), sym("var")) &&
                    (
                        ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in20)))).to_string() == ivb_nm) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(in20))), sym("imm-i")) &&
                            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(in20))) == 8)
                        )
                    )
                )
            );
            let step_add_nm = if (al_truthy(&(step_ok)) && pairp(xa_air_inst_dsts(in20))) {
                xa_air_v_dst_name(head(xa_air_inst_dsts(in20))).to_string()
            } else {
                ""
            };
            let step_dst = (if (!al_truthy(&(step_ok))) { None } else { (if (n2 == 1) { step_add_nm } else { {
                let in21 = xa_air_v_inst_at(i2, 1);
                if ((xa_air_inst_op(in21).to_string() == "l.fix.word") &&
                    al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(in21))), sym("var")) &&
                    ((xa_air_v_op_arg1(nth(0, xa_air_inst_args(in21)))).to_string() == step_add_nm) &&
                    pairp(xa_air_inst_dsts(in21))) {
                    xa_air_v_dst_name(head(xa_air_inst_dsts(in21))).to_string()
                } else {
                    None
                }
            } }) });
            let b2_jargs = xa_air_v_op_arg2(nth(0, xa_air_term_args(t2)));
            let b2_ok = if (!step_dst.is_none()) {
                xa_be_wasm_f64x2_b2_args_ok_p(xa_air_blk_params(b0), b2_jargs, iv_nm, step_dst)
            } else {
                None
            };
            if (al_truthy(&(fcmp_ok)) &&
                al_truthy(&(b2_ok)) &&
                (b0_thn == xa_air_blk_name(b1).to_string()) &&
                (b1_els == xa_air_blk_name(b2).to_string()) &&
                (b2_tgt == xa_air_blk_name(b0).to_string()) &&
                (nth(2, ld0) == nth(2, ld1)) &&
                al_truthy(&(xa_be_wasm_f64x2_inv_var_p(tail(sub0), iv_nm, i0, n0, i1, n1, i2, n2))) &&
                al_truthy(&(xa_be_wasm_f64x2_inv_var_p(tail(sub1), iv_nm, i0, n0, i1, n1, i2, n2))) &&
                al_truthy(&(xa_be_wasm_f64x2_inv_var_p(nth(2, xa_air_inst_args(in17)), iv_nm, i0, n0, i1, n1, i2, n2))) &&
                (al_eq(xa_air_v_op_tag(end_op), sym("imm-i")) ||
                    al_truthy(&(xa_be_wasm_f64x2_inv_var_p(end_op, iv_nm, i0, n0, i1, n1, i2, n2)))) &&
                (!fx.get("tv3").is_none())) {
                let hit_nm = (xa_air_v_op_arg1(nth(1, xa_air_term_args(t1)))).to_string();
                let dir_ret = if (!al_truthy(&(fx.get("framed")))) {
                    if (!al_truthy(&(fx.get("cold-wrap")))) {
                        if (!al_truthy(&(fx.get("has-hnd")))) {
                            if (al_or(fx.get("nat"), || 0) == 0) {
                                if (fx.get("res") == vec![126]) {
                                    if (xa_air_v_op_arg2(nth(1, xa_air_term_args(t1)))).is_none() {
                                        xa_be_wasm_f64x2_ret_iv_blk_p(blks, 0, fx.get("nb"), hit_nm, iv_nm)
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
                vec![
                    iv_loc,
                    end_op,
                    nth(1, ld0),
                    nth(1, ld1),
                    nth(2, ld0),
                    tail(sub0),
                    tail(sub1),
                    nth(2, xa_air_inst_args(in17)),
                    dir_ret
                ]
            } else {
                None
            }
        }
    }
}

/// Emit `f64x2.lt(dx*dx + dy*dy, tv2)` for two contiguous f64 lanes at `bx+tiv+off` / `by+tiv+off` using `tmp`.
// local
fn xa_be_wasm_f64x2_pair_lt(bx: Val, by: Val, tiv: Val, off: Val, tv0: Val, tv1: Val, tv2: Val, tmp: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_wasm_local_get(bx, __th_1);
    let __th_3 = xa_obj_wasm_local_get(tiv, __th_2);
    let __th_4 = xa_obj_wasm_op(106, __th_3);
    let __th_5 = xa_obj_wasm_simd(0, __th_4);
    let __th_6 = xa_obj_wasm_uleb(3, __th_5);
    let __th_7 = xa_obj_wasm_uleb(off, __th_6);
    let __th_8 = xa_obj_wasm_local_get(tv0, __th_7);
    let __th_9 = xa_obj_wasm_simd(241, __th_8);
    let __th_10 = xa_obj_wasm_local_tee(tmp, __th_9);
    let __th_11 = xa_obj_wasm_local_get(tmp, __th_10);
    let __th_12 = xa_obj_wasm_simd(242, __th_11);
    let __th_13 = xa_obj_wasm_local_get(by, __th_12);
    let __th_14 = xa_obj_wasm_local_get(tiv, __th_13);
    let __th_15 = xa_obj_wasm_op(106, __th_14);
    let __th_16 = xa_obj_wasm_simd(0, __th_15);
    let __th_17 = xa_obj_wasm_uleb(3, __th_16);
    let __th_18 = xa_obj_wasm_uleb(off, __th_17);
    let __th_19 = xa_obj_wasm_local_get(tv1, __th_18);
    let __th_20 = xa_obj_wasm_simd(241, __th_19);
    let __th_21 = xa_obj_wasm_local_tee(tmp, __th_20);
    let __th_22 = xa_obj_wasm_local_get(tmp, __th_21);
    let __th_23 = xa_obj_wasm_simd(242, __th_22);
    let __th_24 = xa_obj_wasm_simd(240, __th_23);
    let __th_25 = xa_obj_wasm_local_get(tv2, __th_24);
    xa_obj_wasm_simd(73, __th_25)
}

/// Emit exact hit-offset exit: `hit = tiv + (((tmsk & 1) == 0) << 3)` -> set `$mvn = 1` + `return`, or `br br-depth`.
// local
fn xa_be_wasm_f64x2_hit_exit(tiv: Val, tmsk: Val, dir_ret: Val, br_depth: Val, acc: Val) -> Val {
    let ah = xa_obj_wasm_op(
        106,
        xa_obj_wasm_op(
            116,
            xa_obj_wasm_i32_const(
                3,
                xa_obj_wasm_op(
                    69,
                    xa_obj_wasm_op(
                        113,
                        xa_obj_wasm_i32_const(1, xa_obj_wasm_local_get(tmsk, xa_obj_wasm_local_get(tiv, acc)))
                    )
                )
            )
        )
    );
    if al_truthy(&(dir_ret)) {
        xa_obj_wasm_op(
            15,
            xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), xa_obj_wasm_i32_const(1, xa_obj_wasm_op(173, ah)))
        )
    } else {
        xa_obj_wasm_br(br_depth, xa_obj_wasm_local_set(tiv, ah))
    }
}

/// Emit hoisted v128-local f64x2 SIMD128 2-wide pre-loop with i64x2.bitmask exact hit index for early-exit 2D search.
pub fn xa_be_wasm_emit_f64x2_dist_preloop(m: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let iv_loc = nth(0, m);
    let end_op = nth(1, m);
    let bx = nth(2, m);
    let by = nth(3, m);
    let off = nth(4, m);
    let xi_op = nth(5, m);
    let yi_op = nth(6, m);
    let thr_op = nth(7, m);
    let dir_ret = nth(8, m);
    let tiv = fx.get("tiv32");
    let tend = fx.get("ti2");
    let tmsk = fx.get("ti");
    let tv0 = fx.get("tv0");
    let tv1 = fx.get("tv1");
    let tv2 = fx.get("tv2");
    let tv3 = fx.get("tv3");
    let r_end = xa_be_wasm_op(end_op, 126, None, fx, mc, acc);
    let g0 = xa_obj_wasm_op(
        88,
        xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_tee(fx.get("ta"), head(r_end)))
    );
    let g1 = xa_obj_wasm_op(
        113,
        xa_obj_wasm_op(88, xa_obj_wasm_i64_const(2147483632, xa_obj_wasm_local_get(iv_loc, g0)))
    );
    let a0 = xa_obj_wasm_if(64, g1);
    let a1 = xa_obj_wasm_local_set(tend, xa_obj_wasm_op(167, xa_obj_wasm_local_get(fx.get("ta"), a0)));
    let a2 = xa_obj_wasm_local_set(tiv, xa_obj_wasm_op(167, xa_obj_wasm_local_get(iv_loc, a1)));
    let a2b = xa_obj_wasm_if(
        64,
        xa_obj_wasm_op(
            77,
            xa_obj_wasm_local_get(
                tend,
                xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tiv, a2)))
            )
        )
    );
    let a2c = xa_obj_wasm_local_set(
        tend,
        xa_obj_wasm_op(107, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tend, a2b)))
    );
    let r_xi = xa_be_wasm_op(xi_op, 124, None, fx, tail(r_end), a2c);
    let a_xi = xa_obj_wasm_local_set(tv0, xa_obj_wasm_simd(20, head(r_xi)));
    let r_yi = xa_be_wasm_op(yi_op, 124, None, fx, tail(r_xi), a_xi);
    let a_yi = xa_obj_wasm_local_set(tv1, xa_obj_wasm_simd(20, head(r_yi)));
    let r_th = xa_be_wasm_op(thr_op, 124, None, fx, tail(r_yi), a_yi);
    let a_th = xa_obj_wasm_local_set(tv2, xa_obj_wasm_simd(20, head(r_th)));
    let a3 = xa_obj_wasm_loop(64, xa_obj_wasm_block(64, a_th));
    let a4 = xa_obj_wasm_br_if(
        1,
        xa_obj_wasm_op(75, xa_obj_wasm_local_get(tend, xa_obj_wasm_local_get(tiv, a3)))
    );
    let a7 = xa_obj_wasm_if(
        64,
        xa_obj_wasm_local_tee(
            tmsk,
            xa_obj_wasm_simd(196, xa_be_wasm_f64x2_pair_lt(bx, by, tiv, off, tv0, tv1, tv2, tv3, a4))
        )
    );
    let a8 = xa_obj_wasm_end(xa_be_wasm_f64x2_hit_exit(tiv, tmsk, dir_ret, 2, a7));
    let a10 = xa_obj_wasm_end(
        xa_obj_wasm_end(
            xa_obj_wasm_br(
                0,
                xa_obj_wasm_local_set(
                    tiv,
                    xa_obj_wasm_op(106, xa_obj_wasm_i32_const(16, xa_obj_wasm_local_get(tiv, a8)))
                )
            )
        )
    );
    let a11 = xa_obj_wasm_end(xa_obj_wasm_end(xa_obj_wasm_local_set(iv_loc, xa_obj_wasm_op(173, xa_obj_wasm_local_get(tiv, a10)))));
    cons(a11, tail(r_th))
}

/// Emit SIMD128 (when `not ns`) or scalar 4x-unrolled unchecked 64-bit word fill loop for `rt_w1x_fill64`.
/// Params: 0=dp, 1=nw, 2=w64, 3=res; Locals: 6=p32 (i32), 7=cnt32 (i32), 8=v (v128 when `not ns`).
// local
fn xa_be_wasm_fill64_loop(ns: Val, acc: Val) -> Val {
    if al_truthy(&(ns)) {
        xa_be_wasm_asm(
            acc,
            lget(7),
            i32(4),
            op(79),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            lget(6),
            lget(2),
            mem(55, 3, 8),
            lget(6),
            lget(2),
            mem(55, 3, 16),
            lget(6),
            lget(2),
            mem(55, 3, 24),
            lget(6),
            i32(32),
            op(106),
            lset(6),
            lget(7),
            i32(4),
            op(107),
            ltee(7),
            i32(4),
            op(79),
            xa_obj_wasm_br_if(0),
            end(),
            end(),
            lget(7),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            lget(6),
            i32(8),
            op(106),
            lset(6),
            lget(7),
            i32(1),
            op(107),
            ltee(7),
            xa_obj_wasm_br_if(0),
            end(),
            end()
        )
    } else {
        xa_be_wasm_asm(
            acc,
            lget(2),
            xa_obj_wasm_simd(18),
            lset(8),
            lget(7),
            i32(4),
            op(79),
            if_(64),
            xa_obj_wasm_loop(64),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 0),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 16),
            lget(6),
            i32(32),
            op(106),
            lset(6),
            lget(7),
            i32(4),
            op(107),
            ltee(7),
            i32(4),
            op(79),
            xa_obj_wasm_br_if(0),
            end(),
            end(),
            lget(7),
            i32(2),
            op(79),
            if_(64),
            lget(6),
            lget(8),
            xa_r5w_vmem(11, 3, 0),
            lget(6),
            i32(16),
            op(106),
            lset(6),
            lget(7),
            i32(2),
            op(107),
            lset(7),
            end(),
            lget(7),
            if_(64),
            lget(6),
            lget(2),
            mem(55, 3, 0),
            end()
        )
    }
}

/// Native Wasm32 bulk-memory leaf for `rt_w1x_fill64`: single bounds check, `memory.fill` for 0/-1, and unchecked
/// SIMD128 (or scalar under `--wasm-no-simd`) stores for arbitrary 64-bit words.
pub fn xa_be_wasm_fill64_rec(ns: Val) -> Val {
    let body = xa_be_wasm_asm(
        None,
        lget(1),
        i64(0),
        op(87),
        if_(64),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end(),
        lget(1),
        i64(536870911),
        op(86),
        xa_be_wasm_oob_br(),
        lget(1),
        i64(3),
        op(134),
        ltee(4),
        gget(xa_be_wasm_g_memlim()),
        ltee(5),
        op(86),
        xa_be_wasm_oob_br(),
        lget(0),
        i64(4096),
        op(125),
        lget(5),
        lget(4),
        op(125),
        op(86),
        xa_be_wasm_oob_br(),
        lget(2),
        op(80),
        lget(2),
        i64(-1),
        op(81),
        op(114),
        if_(64),
        lget(0),
        op(167),
        lget(2),
        op(167),
        lget(4),
        op(167),
        mfill(),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3),
        op(15),
        end(),
        lget(0),
        op(167),
        lset(6),
        lget(1),
        op(167),
        lset(7),
        xa_be_wasm_fill64_loop(ns),
        i32(1),
        gset(xa_be_wasm_g_mvn()),
        lget(3)
    );
    vec![
        "rt_w1x_fill64",
        vec![126, 126, 126, 126],
        vec![126],
        (if al_truthy(&(ns)) { vec![126, 126, 127, 127] } else { vec![126, 126, 127, 127, 123] }),
        body
    ]
}

/// Bulk-memory Wasm32 overrides for strbuf/string/GC copy routines (replaces per-16B `__wasm_chk16` SIMD copy ladders
/// with single hardware `memory.copy` ops; compatible with default, `--wasm-compact`, and `--wasm-embedded`).
pub fn xa_be_wasm_bulk_rt_overrides() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_reserve",
            vec![vec![sym("sb"), sym("val")], vec![sym("extra"), sym("i64")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                            208
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call"), "rt_w1d_strbuf_err", sym("sb")],
                        vec![sym("ret"), vec![None], 0]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sb")]]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("n"), sym("extra")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("need"), 268435456],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None], 0]]
                ],
                vec![sym("if"), vec![sym("=="), sym("extra"), 0], vec![sym("ret"), sym("sb"), sym("n")]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("unique"), 0],
                        vec![sym("<="), sym("need"), sym("cap")],
                        vec![sym("!="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                    ],
                    vec![sym("ret"), sym("sb"), sym("n")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("next"), sym("i64"), sym("cap")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("next"), sym("need")],
                        vec![
                            sym("set!"),
                            sym("next"),
                            vec![sym("if"), vec![sym(">"), sym("next"), 134217728], 268435456, vec![sym("shl"), sym("next"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1d_strbuf_alloc", sym("next"), sym("n")]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 19]],
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sb")], 19]],
                                sym("n")
                            ]
                        ],
                        vec![sym("ret"), sym("out"), sym("n")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_copy_long",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("src_i"), sym("i64")],
                vec![sym("dst_i"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("new_n"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), sym("dst_i")],
                vec![sym("i64->ptr"), sym("src_i")],
                sym("count")
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sb")]],
                3,
                sym("new_n")
            ],
            vec![sym("ret"), sym("sb")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_to_str_slow",
            vec![vec![sym("sb"), sym("val")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("n")]]],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]],
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sb")], 19]],
                    sym("n")
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_fill_long",
            vec![vec![sym("dst"), sym("i64")], vec![sym("src_i"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), 16]],
                vec![sym("i64->ptr"), sym("src_i")],
                sym("n")
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_gc_copy_2gen",
            vec![
                vec![sym("v"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ne"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("to_slot"), sym("i64")],
                vec![sym("is_maj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("v"), 7]]],
                vec![sym("if"), vec![sym("u>="), vec![sym("-"), sym("tg"), 1], 6], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("v"), sym("tg")]],
                        vec![
                            sym("nsz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                                vec![sym("-"), sym("ne"), sym("ns")],
                                0
                            ]
                        ],
                        vec![
                            sym("osz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("is_maj"), 0],
                                    vec![sym("!="), sym("os"), 0],
                                    vec![sym("u>"), sym("oe"), sym("os")]
                                ],
                                vec![sym("-"), sym("oe"), sym("os")],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("os")], sym("osz")],
                                vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], sym("nsz")]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                                    vec![sym("or"), vec![sym("!="), sym("is_maj"), 0], vec![sym("=="), sym("os"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 69648]],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0],
                                                vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144]
                                            ],
                                            vec![sym("call-void"), "rt_w1s_sbin_mark", vec![sym("-"), sym("obj"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("v")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1], 0],
                            vec![sym("ret"), vec![sym("or"), vec![sym("-"), sym("hdr"), 1], sym("tg")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("is_maj"), 0], vec![sym("u>="), sym("totb"), 262144]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("lv"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1s_los_try_promote", sym("obj"), sym("hdr"), sym("tg"), 1]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("lv"), 0], vec![sym("ret"), sym("lv")]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("dst"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("to_slot")], 0]
                                    ],
                                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("to_slot")],
                                    0,
                                    vec![sym("+"), sym("dst"), sym("totb")]
                                ],
                                vec![sym("store"), sym("i64"), sym("dp"), 0, sym("hdr")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("totb"), 24],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("totb"), 16],
                                        vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("totb"), 32],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("dp"), 8, vec![sym("load"), sym("i64"), sym("op"), 8]],
                                                vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("op"), 16]],
                                                vec![sym("store"), sym("i64"), sym("dp"), 24, vec![sym("load"), sym("i64"), sym("op"), 24]]
                                            ],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), 8]],
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                                                vec![sym("-"), sym("totb"), 8]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), sym("dst"), 1]],
                                vec![sym("ret"), vec![sym("or"), sym("dst"), sym("tg")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked Wasm32 no-HW fallback for x86-64-only R5 filter modes 13..17 (inflate/jpeg_emit/jpeg_enc_row/jpeg_dec/vp8l_dec).
/// Preserves tag/bounds validation, sandbox fuel, copy-on-write aliasing, and status-zeroing without pulling x86-64 routines.
// local
fn xa_be_wasm_r5_noop_ext_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1r5_wasm_noop_ext",
        vec![
            vec![sym("flt_v"), sym("val")],
            vec![sym("bpp_v"), sym("val")],
            vec![sym("dst"), sym("val")],
            vec![sym("doff_v"), sym("val")],
            vec![sym("raw"), sym("val")],
            vec![sym("roff_v"), sym("val")],
            vec![sym("prev"), sym("val")],
            vec![sym("poff_v"), sym("val")],
            vec![sym("rb_v"), sym("val")],
            vec![sym("affine"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                        248
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("doff_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("roff_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                        vec![
                            sym("rhdr"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rtg"), 5],
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                0
                            ]
                        ],
                        vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                        vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 15],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rhdr"), 248],
                            vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("rw")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("flt"), 14],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("rhdr"), 248], vec![sym("!="), sym("rhdr"), 184]],
                                vec![sym("tailcall"), "rt_err_type_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 17],
                                vec![sym("if"), vec![sym("!="), sym("rtg"), 2], vec![sym("tailcall"), "rt_err_type_val"]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("rtg"), 2], vec![sym("!="), sym("rhdr"), 248]],
                                    vec![sym("tailcall"), "rt_err_type_val"]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("flt"), 13],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("doff"), sym("dlen")],
                                vec![sym("u<"), vec![sym("-"), sym("dlen"), sym("doff")], 40]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("flt"), 14], vec![sym("=="), sym("flt"), 15]],
                            vec![sym("if"), vec![sym("<"), sym("dlen"), 64], vec![sym("tailcall"), "rt_prim_oob_val"]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 16],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("poff"), sym("dlen")],
                                        vec![sym("u<"), vec![sym("-"), sym("dlen"), sym("poff")], 64]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("doff"), sym("dlen")],
                                        vec![sym("u<"), vec![sym("-"), sym("dlen"), sym("doff")], 80]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_w1d_sb_charge", 1]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("in_p"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("affine"), 0],
                                        vec![sym("!="), sym("sb"), 2],
                                        vec![sym("!="), sym("dw"), sym("pw")],
                                        vec![sym("or"), vec![sym("!="), sym("rtg"), 5], vec![sym("!="), sym("dw"), sym("rw")]],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            vec![sym("dp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("flt"), 13],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 32], 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 14],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("dp")],
                                    56,
                                    vec![sym("trunc"), sym("i32"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("flt"), 15],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            56,
                                            vec![sym("trunc"), sym("i32"), 0]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), sym("dp")],
                                            60,
                                            vec![sym("trunc"), sym("i32"), 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("flt"), 16],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("poff"), 48], 0],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("poff"), 56], 0]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], vec![sym("+"), sym("doff"), 72], 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Wasm32 override for `rt_w1r5_png_unfilter` routing x86-64-only modes 13..17 to `rt_w1r5_wasm_noop_ext` so decode-only
/// Wasm32 builds never retain `rt_w1r5_jpeg_enc_row_ext` or other dead x86-64-only AVX2/SWAR helpers.
pub fn xa_be_wasm_r5_png_overrides() -> Val {
    vec![
        xa_be_wasm_r5_noop_ext_routine(),
        vec![
            sym("routine"),
            "rt_w1r5_png_unfilter",
            vec![
                vec![sym("flt_v"), sym("val")],
                vec![sym("bpp_v"), sym("val")],
                vec![sym("dst"), sym("val")],
                vec![sym("doff_v"), sym("val")],
                vec![sym("raw"), sym("val")],
                vec![sym("roff_v"), sym("val")],
                vec![sym("prev"), sym("val")],
                vec![sym("poff_v"), sym("val")],
                vec![sym("rb_v"), sym("val")],
                vec![sym("affine"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("flt_v")], 7], 0],
                    vec![sym("u>"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3], 6]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("f0"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">="), sym("f0"), 13], vec![sym("<="), sym("f0"), 17]],
                        vec![
                            sym("tailcall"),
                            "rt_w1r5_wasm_noop_ext",
                            sym("flt_v"),
                            sym("bpp_v"),
                            sym("dst"),
                            sym("doff_v"),
                            sym("raw"),
                            sym("roff_v"),
                            sym("prev"),
                            sym("poff_v"),
                            sym("rb_v"),
                            sym("affine")
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("f0"), 18],
                            vec![
                                sym("tailcall"),
                                "rt_w1r5_vp8l_xform_u8_ext",
                                sym("flt_v"),
                                sym("bpp_v"),
                                sym("dst"),
                                sym("doff_v"),
                                sym("raw"),
                                sym("roff_v"),
                                sym("prev"),
                                sym("poff_v"),
                                sym("rb_v"),
                                sym("affine")
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("f0"), 19],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1r5_jpeg_prog_ext",
                                    sym("flt_v"),
                                    sym("bpp_v"),
                                    sym("dst"),
                                    sym("doff_v"),
                                    sym("raw"),
                                    sym("roff_v"),
                                    sym("prev"),
                                    sym("poff_v"),
                                    sym("rb_v"),
                                    sym("affine")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("f0"), 20],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1r5_vp8_ext",
                                        sym("flt_v"),
                                        sym("bpp_v"),
                                        sym("dst"),
                                        sym("doff_v"),
                                        sym("raw"),
                                        sym("roff_v"),
                                        sym("prev"),
                                        sym("poff_v"),
                                        sym("rb_v"),
                                        sym("affine")
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("f0"), 9], vec![sym("<="), sym("f0"), 11]],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1r5_color_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1r5_media_ext",
                                            sym("flt_v"),
                                            sym("bpp_v"),
                                            sym("dst"),
                                            sym("doff_v"),
                                            sym("raw"),
                                            sym("roff_v"),
                                            sym("prev"),
                                            sym("poff_v"),
                                            sym("rb_v"),
                                            sym("affine")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                    vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("raw")]],
                    vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("prev")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("pw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("pw")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("rw"), 7]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("rtg"), 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("rtg"), 5],
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 248],
                                    248
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_err_type_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("val->i64"), sym("flt_v")], vec![sym("val->i64"), sym("bpp_v")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("doff_v")],
                                    vec![
                                        sym("or"),
                                        vec![sym("val->i64"), sym("roff_v")],
                                        vec![sym("or"), vec![sym("val->i64"), sym("poff_v")], vec![sym("val->i64"), sym("rb_v")]]
                                    ]
                                ],
                                7
                            ],
                            0
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("flt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("flt_v")], 3]],
                            vec![sym("bpp"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("bpp_v")], 3]],
                            vec![sym("doff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("doff_v")], 3]],
                            vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("roff_v")], 3]],
                            vec![sym("poff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("poff_v")], 3]],
                            vec![sym("rb"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rb_v")], 3]],
                            vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                            vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pw")], 3]],
                            vec![
                                sym("rlen"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rtg"), 2],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 6],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]
                                ]
                            ],
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                            vec![
                                sym("bpp_ok"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("bpp"), 1],
                                        vec![sym("=="), sym("bpp"), 2],
                                        vec![sym("=="), sym("bpp"), 3],
                                        vec![sym("=="), sym("bpp"), 4],
                                        vec![sym("=="), sym("bpp"), 6],
                                        vec![sym("=="), sym("bpp"), 8]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            vec![
                                sym("uprev"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("flt"), 2], vec![sym("<="), sym("flt"), 4]],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("flt"), 6],
                                vec![sym("=="), sym("bpp_ok"), 0],
                                vec![sym("u>"), sym("doff"), sym("dlen")],
                                vec![sym("u>"), sym("rb"), vec![sym("-"), sym("dlen"), sym("doff")]],
                                vec![sym("u>"), sym("roff"), sym("rlen")],
                                vec![sym("u>"), sym("rb"), vec![sym("-"), sym("rlen"), sym("roff")]],
                                vec![sym("u>"), sym("poff"), sym("plen")],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("uprev"), 0],
                                    vec![sym("u>"), sym("rb"), vec![sym("-"), sym("plen"), sym("poff")]]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rb"), 0], vec![sym("ret"), sym("dst")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sb"), 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("rb"), 5]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("p_ov"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("uprev"), 0],
                                            vec![sym("=="), sym("dw"), sym("pw")],
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<"), sym("poff"), sym("doff")],
                                                    vec![sym("u<"), vec![sym("-"), sym("doff"), sym("poff")], sym("rb")]
                                                ],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<="), sym("doff"), sym("poff")],
                                                    vec![sym("u<"), vec![sym("-"), sym("poff"), sym("doff")], sym("rb")]
                                                ]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("r_bwd"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("rtg"), 5],
                                            vec![sym("=="), sym("dw"), sym("rw")],
                                            vec![sym("u<"), sym("roff"), sym("doff")],
                                            vec![sym("u<"), vec![sym("-"), sym("doff"), sym("roff")], sym("rb")]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("in_p"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("affine"), 0],
                                            vec![sym("!="), sym("sb"), 2],
                                            vec![sym("=="), sym("p_ov"), 0],
                                            vec![sym("=="), sym("r_bwd"), 0],
                                            vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("dw"), 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                vec![
                                    sym("out"),
                                    sym("val"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        vec![sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                    ]
                                ],
                                vec![
                                    sym("dp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 11], sym("doff")]
                                ],
                                vec![
                                    sym("rp"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![sym("val->i64"), sym("raw")],
                                            vec![sym("if"), vec![sym("=="), sym("rtg"), 2], 14, 11]
                                        ],
                                        sym("roff")
                                    ]
                                ],
                                vec![
                                    sym("pp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("prev")], 11], sym("poff")]
                                ],
                                vec![sym("done"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("flt"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("dp"), sym("rp")],
                                    vec![sym("set!"), sym("done"), sym("rb")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), vec![sym("val->i64"), sym("out")], vec![sym("val->i64"), sym("raw")]],
                                            vec![sym("u<="), vec![sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                            vec![sym("u<="), vec![sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("rp")], sym("rb")],
                                            vec![sym("set!"), sym("done"), sym("rb")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("disj"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("rtg"), 2],
                                                    vec![sym("!="), vec![sym("val->i64"), sym("out")], vec![sym("val->i64"), sym("raw")]],
                                                    vec![sym("u<="), vec![sym("+"), sym("doff"), sym("rb")], sym("roff")],
                                                    vec![sym("u<="), vec![sym("+"), sym("roff"), sym("rb")], sym("doff")]
                                                ],
                                                4096,
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("fb"),
                                            sym("i64"),
                                            vec![sym("or"), sym("flt"), vec![sym("or"), vec![sym("shl"), sym("bpp"), 4], sym("disj")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("hd"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_r5_png_unfilter_hw",
                                                        vec![sym("or"), sym("fb"), 256],
                                                        sym("dp"),
                                                        sym("rp"),
                                                        sym("pp"),
                                                        sym("rb")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("hd"), 0], vec![sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("done"), sym("rb")],
                                vec![
                                    sym("call-void"),
                                    "rt_w1r5_png_unfilter_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    sym("done")
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Map Wasm valtype byte to canonical declaration group rank (`i64` first so hottest 64-bit locals take `np+0..`).
// local
fn xa_be_wasm_rf_vt_rank(vt: Val) -> Val {
    if (vt == 126) {
        0
    } else if (vt == 127) {
        1
    } else if (vt == 124) {
        2
    } else if (vt == 125) {
        3
    } else {
        4
    }
}

/// Scan forward `(loc/call/dbg/byte)` stream counting loop-weighted (`8x` inside `loop`) accesses per local.
// local
fn xa_be_wasm_rf_count(xs: Val, cstk: Val, ldepth: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let x = head(xs);
        if pairp(x) {
            if al_eq(head(x), sym("loc")) {
                let v = nth(2, x);
                let w = (if (ldepth > 0) { 8 } else { 1 });
                let cur = m.get(v);
                let nv = al_wrap(((if cur.is_none() { 0 } else { cur }) + w));
                xa_be_wasm_rf_count(tail(xs), cstk, ldepth, map_put(m, v, (if (nv > 500000) { 500000 } else { nv })))
            } else {
                xa_be_wasm_rf_count(tail(xs), cstk, ldepth, m)
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(x, tail(xs), None);
            let cstk2 = (if (x == 3) { cons(true, cstk) } else { (if ((x == 2) || (x == 4) || (x == 6)) { cons(None, cstk) } else { (if ((x == 11) || (x == 24)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) }) });
            let ld2 = (if (x == 3) { al_wrap((ldepth + 1)) } else { (if (((x == 11) || (x == 24)) && pairp(cstk) && al_truthy(&(head(cstk)))) { al_wrap((ldepth - 1)) } else { ldepth }) });
            xa_be_wasm_rf_count(head(cp), cstk2, ld2, m)
        }
    }
}

/// Build `(sort-key . (neg-w idx vt))` entries for used locals sorted by descending loop-weighted frequency.
// local
fn xa_be_wasm_rf_ents(ls: Val, i: Val, cnt: Val, acc: Val) -> Val {
    if ls.is_none() {
        reverse(acc)
    } else {
        let w = cnt.get(i);
        xa_be_wasm_rf_ents(tail(ls), al_wrap((i + 1)), cnt, (if w.is_none() { acc } else { cons(vec![al_wrap((0 - w)), i, head(ls)], acc) }))
    }
}

/// Re-key `(neg-w idx vt)` entries by `(vt-rank * 1000000 - w) * 65536 + idx` for grouped descending-frequency ordering.
// local
fn xa_be_wasm_rf_bytype(es: Val, acc: Val) -> Val {
    if es.is_none() {
        reverse(acc)
    } else {
        let e = head(es);
        let nw = nth(0, e);
        let idx = nth(1, e);
        let vt = nth(2, e);
        let k = al_wrap((al_wrap((al_wrap((al_wrap((xa_be_wasm_rf_vt_rank(vt) * 1000000)) + nw)) * 65536)) + idx));
        xa_be_wasm_rf_bytype(tail(es), cons(cons(k, e), acc))
    }
}

/// Loop-weighted frequency-sorted local relocalizer: top `128 - np` locals in 1-byte ULEB128 indices, `i64` first,
/// descending frequency within each valtype run for both raw LEB128 savings and cross-function gzip LZ77 uniformity.
pub fn xa_be_wasm_relocal_freq(rev: Val, np: Val, locals: Val) -> Val {
    let cnt = xa_be_wasm_rf_count(reverse(rev), None, 0, HashMap::new());
    let es = xa_air_ra_sort_car(xa_be_wasm_rf_ents(locals, np, cnt, None));
    let sp = xa_obj_wasm_pp_split(es, al_wrap((128 - np)), None);
    let hot = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(head(sp), None));
    let cold = xa_air_ra_sort_car(xa_be_wasm_rf_bytype(tail(sp), None));
    let a1 = xa_obj_wasm_pp_lassign(hot, np, None, HashMap::new());
    let a2 = xa_obj_wasm_pp_lassign(cold, al_wrap((np + xa_obj_wasm_len(hot))), head(a1), tail(a1));
    cons(reverse(head(a2)), tail(a2))
}

/// Tokenize resolved forward Wasm byte stream `xs` into a list of single-instruction token lists (or nil if EH ops exist).
// local
fn xa_be_wasm_hs_tok(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(head(xs)) {
        xa_be_wasm_hs_tok(tail(xs), cons(vec![head(xs)], acc))
    } else {
        let op = head(xs);
        if ((op == 6) || (op == 7) || (op == 8) || (op == 9) || (op == 24) || (op == 25)) {
            None
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), vec![op]);
            xa_be_wasm_hs_tok(head(cp), cons(reverse(tail(cp)), acc))
        }
    }
}

/// True when instruction `ins` is a pure 0-arity push (`local.get`, `global.get`, or scalar `*.const`).
// local
fn xa_be_wasm_hs_push_p(ins: Val) -> Val {
    if pairp(ins) {
        if (!pairp(head(ins))) {
            {
                let op = head(ins);
                ((op == 32) || ((op == 35) || ((op >= 65) && (op <= 68))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when instruction `ins` is `local.set D` (`33 ...`).
// local
fn xa_be_wasm_hs_set_p(ins: Val) -> Val {
    (pairp(ins) && ((!pairp(head(ins))) && (head(ins) == 33)))
}

/// True when instruction `ins` is an unconditional control transfer (`unreachable`/`br`/`br_table`/`return`/`return_call*`).
// local
fn xa_be_wasm_hs_uncond_p(ins: Val) -> Val {
    if pairp(ins) {
        if (!pairp(head(ins))) {
            {
                let op = head(ins);
                ((op == 0) || ((op == 12) || ((op == 14) || ((op == 15) || ((op == 18) || (op == 19))))))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when every index in `ends` has a matching `(push; local.set D)` pair at offset `-2*k` equal to `p-ref`/`s-ref`.
// local
fn xa_be_wasm_hs_all_eq_p(iv: Val, ends: Val, start: Val, k: Val, p_ref: Val, s_ref: Val, touched: Val) -> Val {
    if ends.is_none() {
        true
    } else {
        let e = al_wrap((head(ends) - al_wrap((2 * k))));
        let p = al_wrap((e - 1));
        if ((p > start) &&
            touched.get(e).is_none() &&
            touched.get(p).is_none() &&
            (al_vec_ref(iv, e) == s_ref) &&
            (al_vec_ref(iv, p) == p_ref)) {
            xa_be_wasm_hs_all_eq_p(iv, tail(ends), start, k, p_ref, s_ref, touched)
        } else {
            None
        }
    }
}

/// Count maximal number of matching trailing `(push; local.set D)` copy units across `ends`, returning `(cnt . rev-units)`.
// local
fn xa_be_wasm_hs_match_suf(iv: Val, ends: Val, start: Val, k: Val, touched: Val, acc: Val) -> Val {
    let e0 = al_wrap((head(ends) - al_wrap((2 * k))));
    let p0 = al_wrap((e0 - 1));
    if (!((p0 > start) && touched.get(e0).is_none() && touched.get(p0).is_none())) {
        cons(k, acc)
    } else {
        let s_ref = al_vec_ref(iv, e0);
        let p_ref = al_vec_ref(iv, p0);
        if (al_truthy(&(xa_be_wasm_hs_set_p(s_ref))) &&
            al_truthy(&(xa_be_wasm_hs_push_p(p_ref))) &&
            al_truthy(&(xa_be_wasm_hs_all_eq_p(iv, tail(ends), start, k, p_ref, s_ref, touched)))) {
            xa_be_wasm_hs_match_suf(iv, ends, start, al_wrap((k + 1)), touched, cons(p_ref, cons(s_ref, acc)))
        } else {
            cons(k, acc)
        }
    }
}

/// Mark deleted indices `[e - 2*m + 1 .. e]` for every `e` in `ends` into `del-m` and `touched`.
// local
fn xa_be_wasm_hs_mark_one(e: Val, rem: Val, del_m: Val, touched: Val) -> Val {
    if (rem <= 0) {
        cons(del_m, touched)
    } else {
        xa_be_wasm_hs_mark_one(al_wrap((e - 1)), al_wrap((rem - 1)), map_put(del_m, e, true), map_put(touched, e, true))
    }
}

/// Mark all `m` hoisted copy units across every exit index in `ends`.
// local
fn xa_be_wasm_hs_mark_ends(ends: Val, nins: Val, del_m: Val, touched: Val) -> Val {
    if ends.is_none() {
        cons(del_m, touched)
    } else {
        let r = xa_be_wasm_hs_mark_one(head(ends), nins, del_m, touched);
        xa_be_wasm_hs_mark_ends(tail(ends), nins, head(r), tail(r))
    }
}

/// Update stack frame at depth `d`: when `is-br` add `pos` to `br-list`, else mark `has-brif = t`.
// local
fn xa_be_wasm_hs_stk_mark(stk: Val, d: Val, pos: Val, is_br: Val, prev: Val) -> Val {
    if stk.is_none() {
        xa_rev_prepend(prev, stk)
    } else if (d == 0) {
        let f = head(stk);
        let f2 = if al_truthy(&(is_br)) {
            vec![nth(0, f), nth(1, f), nth(2, f), cons(pos, nth(3, f)), nth(4, f), nth(5, f)]
        } else {
            vec![nth(0, f), nth(1, f), nth(2, f), nth(3, f), true, nth(5, f)]
        };
        xa_rev_prepend(prev, cons(f2, tail(stk)))
    } else {
        xa_be_wasm_hs_stk_mark(tail(stk), al_wrap((d - 1)), pos, is_br, cons(head(stk), prev))
    }
}

/// Mark all `rem` target depths of a `br_table` instruction on `stk` as `has-brif = t`.
// local
fn xa_be_wasm_hs_mark_brt(bs: Val, rem: Val, stk: Val) -> Val {
    if (rem <= 0) {
        stk
    } else {
        let r = xa_obj_wasm_pp_uleb(bs, 0, 1);
        xa_be_wasm_hs_mark_brt(tail(r), al_wrap((rem - 1)), xa_be_wasm_hs_stk_mark(stk, head(r), 0, None, None))
    }
}

/// Map branch positions `bs` to their immediately preceding instruction indices `(b - 1)`.
// local
fn xa_be_wasm_hs_br_prevs(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        acc
    } else {
        xa_be_wasm_hs_br_prevs(tail(bs), cons(al_wrap((head(bs) - 1)), acc))
    }
}

/// Try hoisting common trailing `(push; local.set D)` units out of closed frame `fr` at `end-idx`.
// local
fn xa_be_wasm_hs_try_end(iv: Val, fr: Val, end_idx: Val, del_m: Val, ins_m: Val, touched: Val) -> Val {
    let kind = nth(0, fr);
    let bt = nth(1, fr);
    let st = nth(2, fr);
    let brs = nth(3, fr);
    let bad = nth(4, fr);
    let el = nth(5, fr);
    let ends = (if (al_truthy(&(bad)) || (!touched.get(end_idx).is_none()) || (!(bt == 64))) { None } else { (if ((kind == 2) && pairp(brs)) { {
        let ft_ok = (
            (al_wrap((end_idx - 1)) > st) &&
            (!(al_truthy(&(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((end_idx - 1))))))))
        );
        xa_be_wasm_hs_br_prevs(brs, (if al_truthy(&(ft_ok)) { vec![al_wrap((end_idx - 1))] } else { None }))
    } } else { (if ((kind == 4) &&
        brs.is_none() &&
        (el > st) &&
        (al_wrap((el - 1)) > st) &&
        (al_wrap((end_idx - 1)) > el) &&
        (!(al_truthy(&(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((el - 1)))))))) &&
        (!(al_truthy(&(xa_be_wasm_hs_uncond_p(al_vec_ref(iv, al_wrap((end_idx - 1))))))))) { vec![al_wrap((el - 1)), al_wrap((end_idx - 1))] } else { None }) }) });
    if (ends.is_none() || tail(ends).is_none()) {
        vec![del_m, ins_m, touched, None]
    } else {
        let m = xa_be_wasm_hs_match_suf(iv, ends, st, 0, touched, None);
        let cnt = head(m);
        if (cnt <= 0) {
            vec![del_m, ins_m, touched, None]
        } else {
            let mk = xa_be_wasm_hs_mark_ends(ends, al_wrap((2 * cnt)), del_m, map_put(touched, end_idx, true));
            vec![head(mk), map_put(ins_m, end_idx, tail(m)), tail(mk), true]
        }
    }
}

/// Forward structured scan over instruction vector `iv[i..n)` collecting common-suffix hoists.
// local
fn xa_be_wasm_hs_scan(iv: Val, i: Val, n: Val, stk: Val, del_m: Val, ins_m: Val, touched: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![del_m, ins_m, chg]
    } else {
        let ins = al_vec_ref(iv, i);
        let op = (if pairp(head(ins)) { -1 } else { head(ins) });
        if ((op == 2) || (op == 3) || (op == 4)) {
            let bt = (if pairp(tail(ins)) { head(tail(ins)) } else { 0 });
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, cons(vec![op, bt, i, None, None, -1], stk), del_m, ins_m, touched, chg)
        } else if ((op == 5) && pairp(stk)) {
            let f = head(stk);
            let f2 = vec![nth(0, f), nth(1, f), nth(2, f), nth(3, f), nth(4, f), i];
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, cons(f2, tail(stk)), del_m, ins_m, touched, chg)
        } else if (op == 12) {
            let d = head(xa_obj_wasm_pp_uleb(tail(ins), 0, 1));
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, xa_be_wasm_hs_stk_mark(stk, d, i, true, None), del_m, ins_m, touched, chg)
        } else if (op == 13) {
            let d = head(xa_obj_wasm_pp_uleb(tail(ins), 0, 1));
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, xa_be_wasm_hs_stk_mark(stk, d, i, None, None), del_m, ins_m, touched, chg)
        } else if (op == 14) {
            let rn = xa_obj_wasm_pp_uleb(tail(ins), 0, 1);
            let stk2 = xa_be_wasm_hs_mark_brt(tail(rn), al_wrap((head(rn) + 1)), stk);
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, stk2, del_m, ins_m, touched, chg)
        } else if ((op == 11) && pairp(stk)) {
            let r = xa_be_wasm_hs_try_end(iv, head(stk), i, del_m, ins_m, touched);
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, tail(stk), nth(0, r), nth(1, r), nth(2, r), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
        } else {
            xa_be_wasm_hs_scan(iv, al_wrap((i + 1)), n, stk, del_m, ins_m, touched, chg)
        }
    }
}

/// Flatten a list of single-instruction token lists onto reversed accumulator `acc`.
// local
fn xa_be_wasm_hs_emit_list(insns: Val, acc: Val) -> Val {
    if insns.is_none() {
        acc
    } else {
        xa_be_wasm_hs_emit_list(tail(insns), xa_rev_prepend(head(insns), acc))
    }
}

/// Rebuild flat forward byte stream from `iv[i..n)` applying `del-m` deletions and `ins-m` post-`end` insertions.
// local
fn xa_be_wasm_hs_rebuild(iv: Val, i: Val, n: Val, del_m: Val, ins_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let a1 = (if (!del_m.get(i).is_none()) { acc } else { xa_rev_prepend(al_vec_ref(iv, i), acc) });
        let ex = ins_m.get(i);
        let a2 = (if ex.is_none() { a1 } else { xa_be_wasm_hs_emit_list(ex, a1) });
        xa_be_wasm_hs_rebuild(iv, al_wrap((i + 1)), n, del_m, ins_m, a2)
    }
}

/// Run up to `fuel` passes of `block 64` & `if 64 .. else .. end` common-suffix `(push; local.set)` hoisting.
// local
fn xa_be_wasm_hoist_blk_suf_fix(xs: Val, fuel: Val) -> Val {
    if (fuel <= 0) {
        xs
    } else {
        let toks = xa_be_wasm_hs_tok(xs, None);
        if toks.is_none() {
            xs
        } else {
            let iv = xa_air_list_to_vec(toks);
            let n = iv.len();
            let sc = xa_be_wasm_hs_scan(iv, 0, n, None, HashMap::new(), HashMap::new(), HashMap::new(), None);
            if (!(al_truthy(&(nth(2, sc))))) {
                xs
            } else {
                xa_be_wasm_hoist_blk_suf_fix(xa_be_wasm_hs_rebuild(iv, 0, n, nth(0, sc), nth(1, sc), None), al_wrap((fuel - 1)))
            }
        }
    }
}

/// Hoist identical trailing `(push; local.set D)` edge copies out of `block 64` and `if 64 .. else .. end` frames.
pub fn xa_be_wasm_hoist_blk_suf(xs: Val) -> Val {
    xa_be_wasm_hoist_blk_suf_fix(xs, 2)
}

/// Body of multi-value 2-slot shadow-stack reload `__wasm_r{a}{b}` `() -> (i64, i64)`.
pub fn xa_be_wasm_rslot2_body(a: Val, b: Val) -> Val {
    vec![
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * b)))
        )
    ]
}

/// Body of multi-value 3-slot shadow-stack reload `__wasm_r012` `() -> (i64, i64, i64)`.
pub fn xa_be_wasm_rslot3_body(a: Val, b: Val, c: Val) -> Val {
    vec![
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * b))),
            gget(xa_be_wasm_g_tsb()),
            mem(41, 3, al_wrap((8 * c)))
        )
    ]
}

/// Body of 2-slot shadow-stack spill `__wasm_w{a}{b}` `(i64, i64) -> ()`.
pub fn xa_be_wasm_wslot2_body(a: Val, b: Val) -> Val {
    vec![
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * b)))
        )
    ]
}

/// Body of 3-slot shadow-stack spill `__wasm_w012` `(i64, i64, i64) -> ()`.
pub fn xa_be_wasm_wslot3_body(a: Val, b: Val, c: Val) -> Val {
    vec![
        None,
        xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_tsb()),
            lget(0),
            mem(55, 3, al_wrap((8 * a))),
            gget(xa_be_wasm_g_tsb()),
            lget(1),
            mem(55, 3, al_wrap((8 * b))),
            gget(xa_be_wasm_g_tsb()),
            lget(2),
            mem(55, 3, al_wrap((8 * c)))
        )
    ]
}

/// Register paired reload/spill stub targets into `stub-m` when `--wasm-compact` is active.
pub fn xa_be_wasm_stub_peep_map_ext(mc: Val, m: Val) -> Val {
    if (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) {
        m
    } else {
        let r0 = xa_be_wasm_fn_info("__wasm_r0", mc);
        let r1 = xa_be_wasm_fn_info("__wasm_r1", mc);
        let r2 = xa_be_wasm_fn_info("__wasm_r2", mc);
        let r3 = xa_be_wasm_fn_info("__wasm_r3", mc);
        let w0 = xa_be_wasm_fn_info("__wasm_w0", mc);
        let w1 = xa_be_wasm_fn_info("__wasm_w1", mc);
        let w2 = xa_be_wasm_fn_info("__wasm_w2", mc);
        let w3 = xa_be_wasm_fn_info("__wasm_w3", mc);
        let r01 = xa_be_wasm_fn_info("__wasm_r01", mc);
        let r012 = xa_be_wasm_fn_info("__wasm_r012", mc);
        let r23 = xa_be_wasm_fn_info("__wasm_r23", mc);
        let w01 = xa_be_wasm_fn_info("__wasm_w01", mc);
        let w012 = xa_be_wasm_fn_info("__wasm_w012", mc);
        let w23 = xa_be_wasm_fn_info("__wasm_w23", mc);
        let m1 = if (al_truthy(&(r0)) && al_truthy(&(r1)) && al_truthy(&(r01))) {
            map_put(m, nth(0, r0), vec![
                sym("rpair"),
                nth(0, r1),
                nth(0, r01),
                (if al_truthy(&(r2)) { nth(0, r2) } else { -1 }),
                (if al_truthy(&(r012)) { nth(0, r012) } else { -1 })
            ])
        } else {
            m
        };
        let m2 = if (al_truthy(&(r2)) && al_truthy(&(r3)) && al_truthy(&(r23))) {
            map_put(m1, nth(0, r2), vec![sym("rpair"), nth(0, r3), nth(0, r23), -1, -1])
        } else {
            m1
        };
        let m3 = if (al_truthy(&(w0)) && al_truthy(&(w1)) && al_truthy(&(w01))) {
            map_put(m2, nth(0, w0), vec![
                sym("wpair"),
                nth(0, w1),
                nth(0, w01),
                (if al_truthy(&(w2)) { nth(0, w2) } else { -1 }),
                (if al_truthy(&(w012)) { nth(0, w012) } else { -1 })
            ])
        } else {
            m2
        };
        let m4 = if (al_truthy(&(w2)) && al_truthy(&(w3)) && al_truthy(&(w23))) {
            map_put(m3, nth(0, w2), vec![sym("wpair"), nth(0, w3), nth(0, w23), -1, -1])
        } else {
            m3
        };
        let m5 = (if al_truthy(&(r01)) { map_put(m4, sym("r01"), nth(0, r01)) } else { m4 });
        let m6 = (if al_truthy(&(r012)) { map_put(m5, sym("r012"), nth(0, r012)) } else { m5 });
        let m7 = (if al_truthy(&(r23)) { map_put(m6, sym("r23"), nth(0, r23)) } else { m6 });
        let m8 = (if al_truthy(&(w01)) { map_put(m7, sym("w01"), nth(0, w01)) } else { m7 });
        let m9 = (if al_truthy(&(w012)) { map_put(m8, sym("w012"), nth(0, w012)) } else { m8 });
        if al_truthy(&(w23)) {
            map_put(m9, sym("w23"), nth(0, w23))
        } else {
            m9
        }
    }
}

/// Match `local.set L` at head of forward byte stream `xs`, returning `(list L rest dbg-rev)` or nil.
// local
fn xa_be_wasm_match_lset(xs: Val, d0: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(xs, d0);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 33)) {
        let u = xa_obj_wasm_pp_uleb(tail(r), 0, 1);
        vec![head(u), tail(u), tail(sk)]
    } else {
        None
    }
}

/// Match `call target` at head of forward byte stream `xs`, returning `(rest . dbg-rev)` or nil.
// local
fn xa_be_wasm_match_call_fi(xs: Val, target: Val, d0: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(xs, d0);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 16)) {
        let u = xa_obj_wasm_pp_uleb(tail(r), 0, 1);
        if (head(u) == target) {
            cons(tail(u), tail(sk))
        } else {
            None
        }
    } else {
        None
    }
}

/// Fold `call __wasm_r0; lset A; call __wasm_r1; lset B [; call __wasm_r2; lset C]` -> multi-value `r01`/`r012` (distinct locals).
pub fn xa_be_wasm_peep_rslot_pair(ent: Val, rest: Val, acc: Val) -> Val {
    let ma = xa_be_wasm_match_lset(rest, None);
    if ma.is_none() {
        None
    } else {
        let la = nth(0, ma);
        let mc1 = xa_be_wasm_match_call_fi(nth(1, ma), nth(1, ent), nth(2, ma));
        if mc1.is_none() {
            None
        } else {
            let mb = xa_be_wasm_match_lset(head(mc1), tail(mc1));
            if (mb.is_none() || (nth(0, mb) == la)) {
                None
            } else {
                let lb = nth(0, mb);
                let f2 = nth(3, ent);
                let f012 = nth(4, ent);
                let mc2 = if ((f2 >= 0) && (f012 >= 0)) {
                    xa_be_wasm_match_call_fi(nth(1, mb), f2, nth(2, mb))
                } else {
                    None
                };
                let mc3 = (if mc2.is_none() { None } else { xa_be_wasm_match_lset(head(mc2), tail(mc2)) });
                if ((!mc3.is_none()) && (!(nth(0, mc3) == la)) && (!(nth(0, mc3) == lb))) {
                    let lc = nth(0, mc3);
                    let a1 = {
                        let __th_1 = acc;
                        let __th_2 = xa_obj_wasm_call(f012, __th_1);
                        let __th_3 = xa_obj_wasm_pp_revcat(reverse(nth(2, mc3)), __th_2);
                        let __th_4 = xa_obj_wasm_local_set(lc, __th_3);
                        let __th_5 = xa_obj_wasm_local_set(lb, __th_4);
                        xa_obj_wasm_local_set(la, __th_5)
                    };
                    cons(nth(1, mc3), a1)
                } else {
                    let a1 = {
                        let __th_1 = acc;
                        let __th_2 = xa_obj_wasm_call(nth(2, ent), __th_1);
                        let __th_3 = xa_obj_wasm_pp_revcat(reverse(nth(2, mb)), __th_2);
                        let __th_4 = xa_obj_wasm_local_set(lb, __th_3);
                        xa_obj_wasm_local_set(la, __th_4)
                    };
                    cons(nth(1, mb), a1)
                }
            }
        }
    }
}

/// Fold `call __wasm_w0; <push1>; call __wasm_w1 [; <push2>; call __wasm_w2]` -> `<push1> [<push2>]; call __wasm_w01/w012`.
pub fn xa_be_wasm_peep_wslot_pair(ent: Val, rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, None);
    let r = head(sk);
    if (!(pairp(r) && (!pairp(head(r))) && ((head(r) == 32) || (head(r) == 66) || (head(r) == 35)))) {
        None
    } else {
        let op = head(r);
        let cp = xa_obj_wasm_pp_copy_imm(op, tail(r), vec![op]);
        let mc1 = xa_be_wasm_match_call_fi(head(cp), nth(1, ent), tail(sk));
        if mc1.is_none() {
            None
        } else {
            let f2 = nth(3, ent);
            let f012 = nth(4, ent);
            let sk2 = (if ((f2 >= 0) && (f012 >= 0)) { xa_obj_wasm_pp_skip_dbg(head(mc1), tail(mc1)) } else { None });
            let r2 = (if sk2.is_none() { None } else { head(sk2) });
            let cp2 = if (pairp(r2) && (!pairp(head(r2))) && ((head(r2) == 32) || (head(r2) == 66) || (head(r2) == 35))) {
                xa_obj_wasm_pp_copy_imm(head(r2), tail(r2), vec![head(r2)])
            } else {
                None
            };
            let mc2 = (if cp2.is_none() { None } else { xa_be_wasm_match_call_fi(head(cp2), f2, tail(sk2)) });
            if (!mc2.is_none()) {
                let a1 = xa_obj_wasm_pp_revcat(reverse(tail(mc2)), acc);
                let a2 = xa_obj_wasm_pp_revcat(reverse(tail(cp)), a1);
                let a3 = xa_obj_wasm_pp_revcat(reverse(tail(cp2)), a2);
                cons(head(mc2), xa_obj_wasm_call(f012, a3))
            } else {
                let a1 = xa_obj_wasm_pp_revcat(reverse(tail(mc1)), acc);
                let a2 = xa_obj_wasm_pp_revcat(reverse(tail(cp)), a1);
                cons(head(mc1), xa_obj_wasm_call(nth(2, ent), a2))
            }
        }
    }
}

/// Fold `i32.wrap_i64 (167); i64.extend_i32_s (172)` -> 1-byte `i64.extend32_s (196)`, preserving `(dbg src)`.
/// Defers when followed by `167`, `80`, or `66 0` so downstream `peep-ext-dup`/`peep-ext-z` folds still fire.
pub fn xa_be_wasm_peep_wrap_ext(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 172)) {
        let r2 = tail(r);
        let nx = (if (pairp(r2) && (!pairp(head(r2)))) { head(r2) } else { -1 });
        let defer = (
            (nx == 167) ||
            (
                (nx == 80) ||
                ((nx == 66) && (pairp(tail(r2)) && ((!pairp(head(tail(r2)))) && (head(tail(r2)) == 0))))
            )
        );
        if al_truthy(&(defer)) {
            None
        } else {
            vec![r2, None, cons(196, tail(sk))]
        }
    } else {
        None
    }
}

/// True when frame at depth `d` on `cstk` is a void `block` (0) or void `loop` (1).
// local
fn xa_be_wasm_cstk_void_p(cstk: Val, d: Val) -> Val {
    if cstk.is_none() {
        None
    } else if (d == 0) {
        ((head(cstk) == 0) || (head(cstk) == 1))
    } else {
        xa_be_wasm_cstk_void_p(tail(cstk), al_wrap((d - 1)))
    }
}

/// Post-coloring `i32.eqz` folds: `i32.eqz; if A else B end` -> `if B else A end`, `i32.eqz; br_if L1; br L2` -> `br_if L2; br L1`,
/// and `i32.eqz; i32.eqz; (br_if|if)` -> `(br_if|if)`. Returns `(rest . acc)` or nil.
pub fn xa_be_wasm_pcp_eqz(rest: Val, cstk: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(rest, None);
    if (nx1.is_none() || pairp(head(head(nx1)))) {
        None
    } else {
        let op1 = head(head(nx1));
        let r1 = tail(head(nx1));
        let d1 = tail(nx1);
        if ((op1 == 4) && pairp(r1) && (!pairp(head(r1)))) {
            let sp = xa_be_wasm_peep_split_if(tail(r1), 0, None, None, None);
            if sp.is_none() {
                None
            } else {
                let reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))));
                cons(cons(4, cons(head(r1), reord)), xa_be_wasm_pcp_emit_dbg(reverse(d1), acc))
            }
        } else if (op1 == 13) {
            let u1 = xa_obj_wasm_pp_uleb(r1, 0, 1);
            let l1 = head(u1);
            let nx2 = xa_be_wasm_pcp_next(tail(u1), d1);
            if ((!nx2.is_none()) && (!pairp(head(head(nx2)))) && (head(head(nx2)) == 12)) {
                let u2 = xa_obj_wasm_pp_uleb(tail(head(nx2)), 0, 1);
                let l2 = head(u2);
                if (al_truthy(&(xa_be_wasm_cstk_void_p(cstk, l1))) &&
                    al_truthy(&(xa_be_wasm_cstk_void_p(cstk, l2)))) {
                    let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), acc);
                    cons(tail(u2), xa_obj_wasm_br(l1, xa_obj_wasm_br_if(l2, a1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if (op1 == 69) {
            let nx2 = xa_be_wasm_pcp_next(r1, d1);
            if ((!nx2.is_none()) &&
                (!pairp(head(head(nx2)))) &&
                ((head(head(nx2)) == 13) || (head(head(nx2)) == 4))) {
                cons(head(nx2), xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), acc))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Post-coloring 2-push sinking: `p-rev; (loc 33 X); <push Y>; <push Z>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; <push Z>; p-rev`.
pub fn xa_be_wasm_pcp_sink2(p_rev: Val, after: Val, np: Val, gcnt: Val, stub_m: Val, acc: Val) -> Val {
    let nx1 = xa_be_wasm_pcp_next(after, None);
    if (!((!nx1.is_none()) &&
        pairp(head(head(nx1))) &&
        al_eq(head(head(head(nx1))), sym("loc")) &&
        (nth(1, head(head(nx1))) == 33))) {
        None
    } else {
        let x = nth(2, head(head(nx1)));
        if (!((x >= np) && (gcnt.get(x) == 1))) {
            None
        } else {
            let nx2 = xa_be_wasm_pcp_next(tail(head(nx1)), None);
            if nx2.is_none() {
                None
            } else {
                let py = xa_be_wasm_pcp_push(head(nx2), x, stub_m);
                if py.is_none() {
                    None
                } else {
                    let nx3 = xa_be_wasm_pcp_next(head(py), None);
                    if nx3.is_none() {
                        None
                    } else {
                        let pz = xa_be_wasm_pcp_push(head(nx3), x, stub_m);
                        if pz.is_none() {
                            None
                        } else {
                            let nx4 = xa_be_wasm_pcp_next(head(pz), None);
                            if ((!nx4.is_none()) &&
                                pairp(head(head(nx4))) &&
                                al_eq(head(head(head(nx4))), sym("loc")) &&
                                (nth(1, head(head(nx4))) == 32) &&
                                (nth(2, head(head(nx4))) == x)) {
                                let a1 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx1)), acc);
                                let a2 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx2)), a1);
                                let a3 = xa_be_wasm_pcp_emit_dbg(reverse(tail(py)), a2);
                                let a4 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx3)), a3);
                                let a5 = xa_be_wasm_pcp_emit_dbg(reverse(tail(pz)), a4);
                                let a6 = xa_be_wasm_pcp_emit_dbg(reverse(tail(nx4)), a5);
                                cons(tail(head(nx4)), xa_be_wasm_pcp_emit_dbg(reverse(p_rev), a6))
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// True when `cond-op` is a treed `(l.not b1)` or `(l.ne x 0)` whose inverted form emits fewer bytes (`i64.eqz` vs `i64.eqz; i32.eqz`).
pub fn xa_be_wasm_br_prefer_inv_p(cond_op: Val, fx: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(cond_op), sym("var")))) {
        None
    } else {
        let tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(cond_op), fx);
        if tr.is_none() {
            None
        } else {
            let op = xa_air_inst_op(tr).to_string();
            let as_ = xa_air_inst_args(tr);
            (
                (op == "l.not") ||
                (
                    (op == "l.ne") &&
                    (
                        pairp(as_) &&
                        (
                            pairp(tail(as_)) &&
                            (
                                (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 0)) ||
                                (al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(0, as_)) == 0))
                            )
                        )
                    )
                )
            )
        }
    }
}

/// Emit branchless `select` when `br c bt bf` targets the same block `j` with 1 non-`v128` block param, or return nil.
pub fn xa_be_wasm_emit_br_select(c0: Val, bt: Val, bf: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ti = xa_be_wasm_edge_idx(bt, fx);
    let fi = xa_be_wasm_edge_idx(bf, fx);
    if (!(ti == fi)) {
        None
    } else {
        let ps = fx.get("bparams").get(ti);
        let ta = xa_air_v_op_arg2(bt);
        let fa = xa_air_v_op_arg2(bf);
        if (!(pairp(ps) &&
            tail(ps).is_none() &&
            pairp(ta) &&
            tail(ta).is_none() &&
            pairp(fa) &&
            tail(fa).is_none())) {
            None
        } else {
            let p = head(ps);
            let sk = xa_be_wasm_slot_of(p, fx);
            let vt = (if sk.is_none() { xa_be_wasm_lvt(p, fx) } else { 126 });
            if (vt == 123) {
                None
            } else {
                let inv = xa_be_wasm_br_prefer_inv_p(c0, fx);
                let v1 = (if al_truthy(&(inv)) { head(fa) } else { head(ta) });
                let v2 = (if al_truthy(&(inv)) { head(ta) } else { head(fa) });
                let a0 = xa_be_wasm_slot_pre(sk, fx, acc);
                let r1 = xa_be_wasm_op(v1, vt, None, fx, mc, a0);
                let r2 = xa_be_wasm_op(v2, vt, None, fx, tail(r1), head(r1));
                let r3 = xa_be_wasm_push_br_cond(c0, inv, fx, tail(r2), head(r2));
                let a1 = xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3)));
                cons(
                    (if (ti == al_wrap((bi + 1))) { a1 } else { (if (ti > bi) { xa_obj_wasm_br(xa_be_wasm_fwd_depth(bi, ti, 0, fx), a1) } else { xa_be_wasm_back_edge(bi, ti, 0, fx, a1) }) }),
                    tail(r3)
                )
            }
        }
    }
}

/// True when block `b` is a single-pred param-free non-loop block ending in `(jump (join ...))`.
// local
fn xa_be_wasm_inlif2_arm_p(blks1: Val, bidx1: Val, preds1: Val, lend: Val, ends: Val, bi: Val, arm: Val, join: Val) -> Val {
    let b = xa_air_v_blk_at(blks1, arm);
    let tm = xa_air_blk_term(b);
    (
        (preds1.get(arm) == vec![bi]) &&
        (
            xa_air_blk_params(b).is_none() &&
            (
                lend.get(arm).is_none() &&
                (
                    ends.get(arm).is_none() &&
                    (
                        (!tm.is_none()) &&
                        (
                            (xa_air_term_op(tm).to_string() == "jump") &&
                            (bidx1.get(xa_air_v_op_arg1(head(xa_air_term_args(tm)))) == join)
                        )
                    )
                )
            )
        )
    )
}

/// Detect 2-arm acyclic `if-else` diamond `(bi -> (bi+1, bi+2) -> bi+3)`, returning `(list t-blk join f-blk inv-p 'sel2)` or nil.
pub fn xa_be_wasm_scfg_inlif2_try(blks1: Val, bidx1: Val, preds1: Val, lend: Val, ends: Val, bi: Val, nr: Val) -> Val {
    if (al_wrap((bi + 3)) >= nr) {
        None
    } else {
        let b1 = al_wrap((bi + 1));
        let b2 = al_wrap((bi + 2));
        let join = al_wrap((bi + 3));
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi));
        if (!((!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "br") &&
            ends.get(bi).is_none() &&
            lend.get(join).is_none() &&
            al_truthy(&(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b1, join))) &&
            al_truthy(&(xa_be_wasm_inlif2_arm_p(blks1, bidx1, preds1, lend, ends, bi, b2, join))))) {
            None
        } else {
            let args = xa_air_term_args(tm);
            let bt = nth(1, args);
            let bf = nth(2, args);
            let ti = bidx1.get(xa_air_v_op_arg1(bt));
            let fi = bidx1.get(xa_air_v_op_arg1(bf));
            if ((ti == b1) && (fi == b2) && xa_air_v_op_arg2(bt).is_none() && xa_air_v_op_arg2(bf).is_none()) {
                vec![b1, join, b2, None, sym("sel2")]
            } else if ((ti == b2) && (fi == b1) && xa_air_v_op_arg2(bt).is_none() && xa_air_v_op_arg2(bf).is_none()) {
                vec![b1, join, b2, true, sym("sel2")]
            } else {
                None
            }
        }
    }
}

/// Emit 2-arm diamond `(bi -> (b1, b2) -> join)` as branchless `select` when pure 1-param, else `if 64 ... else ... end`.
pub fn xa_be_wasm_scfg_emit_inlif2(blks: Val, bi: Val, il: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let b1 = nth(0, il);
    let join = nth(1, il);
    let b2 = nth(2, il);
    let inv_p = nth(3, il);
    let b0 = xa_air_v_blk_at(blks, bi);
    let i0 = xa_air_blk_insts(b0);
    let r0 = xa_be_wasm_emit_insts(i0, 0, xa_air_v_ninsts(i0), bi, fx, mc, acc);
    let c0 = nth(0, xa_air_term_args(xa_air_blk_term(b0)));
    let ba = xa_air_v_blk_at(blks, b1);
    let bb = xa_air_v_blk_at(blks, b2);
    let ia = xa_air_blk_insts(ba);
    let ib = xa_air_blk_insts(bb);
    let jp = fx.get("bparams").get(join);
    let ea = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(ba))));
    let eb = xa_air_v_op_arg2(head(xa_air_term_args(xa_air_blk_term(bb))));
    if (pairp(jp) &&
        tail(jp).is_none() &&
        pairp(ea) &&
        tail(ea).is_none() &&
        pairp(eb) &&
        tail(eb).is_none() &&
        al_truthy(&(xa_be_wasm_inlif_all_skipped_p(ia, 0, xa_air_v_ninsts(ia), fx))) &&
        al_truthy(&(xa_be_wasm_inlif_all_skipped_p(ib, 0, xa_air_v_ninsts(ib), fx))) &&
        (!({
            let sk = xa_be_wasm_slot_of(head(jp), fx);
            if sk.is_none() {
                xa_be_wasm_lvt(head(jp), fx)
            } else {
                126
            }
        } == 123))) {
        let p = head(jp);
        let sk = xa_be_wasm_slot_of(p, fx);
        let vt = (if sk.is_none() { xa_be_wasm_lvt(p, fx) } else { 126 });
        let a0 = xa_be_wasm_slot_pre(sk, fx, head(r0));
        let r1 = xa_be_wasm_op(head(ea), vt, None, fx, tail(r0), a0);
        let r2 = xa_be_wasm_op(head(eb), vt, None, fx, tail(r1), head(r1));
        let r3 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r2), head(r2));
        cons(xa_be_wasm_set_pre(p, sk, vt, fx, cons(27, head(r3))), tail(r3))
    } else {
        let r1 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r0), head(r0));
        let ra0 = xa_be_wasm_emit_insts(
            ia,
            0,
            xa_air_v_ninsts(ia),
            b1,
            map_put(fx, "cur-bi", b1),
            tail(r1),
            xa_obj_wasm_if(64, head(r1))
        );
        let ra1 = xa_be_wasm_edge_copy(
            head(xa_air_term_args(xa_air_blk_term(ba))),
            join,
            map_put(fx, "cur-bi", b1),
            tail(ra0),
            head(ra0)
        );
        let rb0 = xa_be_wasm_emit_insts(
            ib,
            0,
            xa_air_v_ninsts(ib),
            b2,
            map_put(fx, "cur-bi", b2),
            tail(ra1),
            xa_obj_wasm_else(head(ra1))
        );
        let rb1 = xa_be_wasm_edge_copy(
            head(xa_air_term_args(xa_air_blk_term(bb))),
            join,
            map_put(fx, "cur-bi", b2),
            tail(rb0),
            head(rb0)
        );
        cons(xa_obj_wasm_end(head(rb1)), tail(rb1))
    }
}

/// Unit self-test for Wave-2 Wasm32 passes (positive + hostile-negative: relocal, hoist, wrap-ext, eqz, pairs, sink2).
pub fn xa_be_wasm_wave2_selftest() -> Val {
    let rf_fwd = vec![
        3,
        64,
        vec![sym("loc"), 32, 2],
        vec![sym("loc"), 33, 2],
        11,
        vec![sym("loc"), 32, 1],
        vec![sym("loc"), 33, 1],
        11
    ];
    let rf = xa_be_wasm_relocal_freq(reverse(rf_fwd), 1, vec![126, 126]);
    let hs_ok = xa_be_wasm_hoist_blk_suf(vec![2, 64, 32, 0, 4, 64, 32, 1, 33, 5, 12, 1, 11, 32, 1, 33, 5, 11, 11]);
    let hs_neg = xa_be_wasm_hoist_blk_suf(vec![2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11]);
    let we_ok = xa_be_wasm_peep_wrap_ext(vec![172, 11], None);
    let we_def = xa_be_wasm_peep_wrap_ext(vec![172, 167, 11], None);
    let eq_ok = xa_be_wasm_pcp_eqz(vec![13, 0, 12, 1, 11], vec![0, 0], None);
    let eq_nv = xa_be_wasm_pcp_eqz(vec![13, 0, 12, 1, 11], vec![2, 0], None);
    let sm = map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), 100, vec![sym("rpair"), 101, 105, -1, -1]), 101, cons(sym("rslot"), 1)), 102, vec![sym("wpair"), 103, 106, -1, -1]), 103, cons(sym("wslot"), 1)), sym("r01"), 105), sym("w01"), 106);
    let rp_ok = xa_be_wasm_peep_rslot_pair(vec![sym("rpair"), 101, 105, -1, -1], vec![33, 5, 16, 101, 33, 6, 11], None);
    let rp_al = xa_be_wasm_peep_rslot_pair(vec![sym("rpair"), 101, 105, -1, -1], vec![33, 5, 16, 101, 33, 5, 11], None);
    let wp_ok = xa_be_wasm_peep_wslot_pair(vec![sym("wpair"), 103, 106, -1, -1], vec![32, 6, 16, 103, 11], None);
    let gc = map_put(HashMap::new(), 5, 1);
    let s2_ok = xa_be_wasm_pcp_sink2(vec![vec![sym("loc"), 32, 1]], vec![
        vec![sym("loc"), 33, 5],
        vec![sym("loc"), 32, 2],
        vec![sym("loc"), 32, 3],
        vec![sym("loc"), 32, 5],
        11
    ], 1, gc, sm, None);
    let s2_al = xa_be_wasm_pcp_sink2(vec![vec![sym("loc"), 32, 1]], vec![
        vec![sym("loc"), 33, 5],
        vec![sym("loc"), 32, 5],
        vec![sym("loc"), 32, 3],
        vec![sym("loc"), 32, 5],
        11
    ], 1, gc, sm, None);
    (
        (tail(rf).get(2) == 1) &&
        (
            (tail(rf).get(1) == 2) &&
            (
                (hs_ok == vec![2, 64, 32, 0, 4, 64, 12, 1, 11, 11, 32, 1, 33, 5, 11]) &&
                (
                    (hs_neg == vec![2, 64, 32, 0, 13, 0, 32, 1, 33, 5, 11, 11]) &&
                    (
                        (!we_ok.is_none()) &&
                        (
                            (nth(2, we_ok) == vec![196]) &&
                            (
                                we_def.is_none() &&
                                (
                                    (!eq_ok.is_none()) &&
                                    (
                                        (reverse(tail(eq_ok)) == vec![13, 1, 12, 0]) &&
                                        (
                                            eq_nv.is_none() &&
                                            (
                                                (!rp_ok.is_none()) &&
                                                (
                                                    (reverse(tail(rp_ok)) == vec![16, 105, 33, 6, 33, 5]) &&
                                                    (
                                                        rp_al.is_none() &&
                                                        (
                                                            (!wp_ok.is_none()) &&
                                                            (
                                                                (reverse(tail(wp_ok)) == vec![32, 6, 16, 106]) &&
                                                                (
                                                                    (!s2_ok.is_none()) &&
                                                                    (
                                                                        (reverse(tail(s2_ok)) == vec![vec![sym("loc"), 32, 2], vec![sym("loc"), 32, 3], vec![sym("loc"), 32, 1]]) &&
                                                                        s2_al.is_none()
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
}

